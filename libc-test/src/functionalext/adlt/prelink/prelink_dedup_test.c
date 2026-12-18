/*
* Copyright (C) 2026 Huawei Device Co., Ltd.
* Licensed under the Apache License, Version 2.0 (the "License");
* you may not use this file except in compliance with the License.
* You may obtain a copy of the License at
*
*	http://www.apache.org/licenses/LICENSE-2.0
*
* Unless required by applicable law or agreed to in writing, software
* distributed under the License is distributed on an "AS IS" BASIS,
* WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
* See the License for the specific language governing permissions and
* limitations under the License.
*/

/*
 * Functional test for per-nDSO RELRO sharing inside one merged adlt library
 * (ldso/linux/dynlink.c, do_prelink_adlt()):
 *
 *   1. record: one merged library still yields exactly one relro cache entry,
 *      and that entry now snapshots the whole PT_GNU_RELRO (offset != 0);
 *   2. consume: every loaded nDSO shares its own relro sub-range, so a page
 *      holding one of its .data.rel.ro objects comes from memfd:relro_cache;
 *   3. subset: loading only one nDSO shares fewer pages than loading both;
 *   4. randomdata: .ohos.randomdata stays random per process, the adlt
 *      snapshot is never replayed.
 *
 * The test needs real merged adlt libraries (built with ld.lld --adlt), so it
 * can only run on an OHOS device with an adlt enabled build.
 */

#include <dlfcn.h>
#include <elf.h>
#include <errno.h>
#include <link.h>
#include <fcntl.h>
#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>

#include "functionalext.h"

#ifndef PT_OHOS_RANDOMDATA
#define PT_OHOS_RANDOMDATA 0x6788fc60
#endif

#define LIST_PATH "/data/local/tmp/prelink_dedup_list"
/*
 * The nDSO symlinks must be used: the loader derives the nDSO index from the
 * opened name. runtest_linux.sh copies libc-test-lib and hdc follows symlinks,
 * so that copy holds standalone nDSOs, and with "-rpath=./:..." a bare name
 * would resolve there. Use absolute paths and verify (dev, ino) up front.
 */
#define LIB_DIR "/data/local/tmp/libc-test-lib/"
#define PAGE_SIZE_ (0x1000ULL)
#define MERGED_LIB "libadlt_prelink_dedup.so"
#define NDSO_A_LIB "libadlt_prelink_dedup_a.so"
#define NDSO_B_LIB "libadlt_prelink_dedup_b.so"
#define MERGED_PREFIX "libadlt_prelink_dedup"
#define RANDOM_BYTES 32

/* Layout of the relro_cache memfd written by do_dlprelink_record(). */
struct relro_cache_header {
	uint64_t interp_base;
	uint64_t vdso_base;
	uint64_t reserve_base;
	uint64_t dso_nr;
	uint64_t cache_size;
};

struct relro_cache_entry {
	dev_t dev;
	ino_t ino;
	void *base;
	size_t offset;
};

struct lib_range {
	const char *name_prefix;
	int found;
	unsigned long long base;
	unsigned long long relro_lo;
	unsigned long long relro_hi;
	unsigned long long random_addr;
	unsigned long long random_len;
};

struct random_blob {
	size_t len;
	unsigned char buf[RANDOM_BYTES];
};

static int write_list(const char *list_path, const char *const *paths, size_t nr)
{
	int fd = open(list_path, O_RDWR | O_CREAT | O_TRUNC, 0600);
	if (fd < 0) {
		return -1;
	}
	for (size_t i = 0; i < nr; i++) {
		size_t len = strlen(paths[i]);
		if (write(fd, paths[i], len) != (ssize_t)len ||
		    write(fd, "\n", 1) != 1) {
			close(fd);
			return -1;
		}
	}
	close(fd);
	return 0;
}

static int record_in_child(int memfd, const char *list_path)
{
	int ws = 0;
	pid_t pid;

	(void)fflush(stdout);
	pid = fork();
	if (pid < 0) {
		return -1;
	}
	if (pid == 0) {
		int ret = dlprelink_record(memfd, list_path);
		if (ret != 0) {
			t_error("dlprelink_record failed: %d (%s)\n", ret, dlerror());
		}
		_exit(ret == 0 ? 0 : 1);
	}
	if (waitpid(pid, &ws, 0) != pid || !WIFEXITED(ws) || WEXITSTATUS(ws) != 0) {
		return -1;
	}
	return 0;
}

/*
 * Collect the entries of the merged library. Returns the number of entries,
 * stores the first one in *first.
 */
static size_t find_entries(int fd, const struct stat *st, struct relro_cache_entry *first)
{
	struct relro_cache_header hdr;
	struct relro_cache_entry entry;
	size_t found = 0;

	if (pread(fd, &hdr, sizeof(hdr), 0) != sizeof(hdr) || hdr.dso_nr == 0) {
		return 0;
	}
	for (uint64_t i = 0; i < hdr.dso_nr; i++) {
		off_t off = (off_t)sizeof(hdr) + (off_t)i * (off_t)sizeof(entry);
		if (pread(fd, &entry, sizeof(entry), off) != sizeof(entry)) {
			return 0;
		}
		if (entry.dev == st->st_dev && entry.ino == st->st_ino) {
			if (found == 0) {
				*first = entry;
			}
			found++;
		}
	}
	return found;
}

static int read_header(int fd, struct relro_cache_header *hdr)
{
	return pread(fd, hdr, sizeof(*hdr), 0) == sizeof(*hdr) ? 0 : -1;
}

static int lib_range_cb(struct dl_phdr_info *info, size_t size, void *data)
{
	struct lib_range *range = data;
	unsigned long long page_mask = ~(PAGE_SIZE_ - 1);

	(void)size;
	if (!info->dlpi_name || !strstr(info->dlpi_name, range->name_prefix)) {
		return 0;
	}
	for (ElfW(Half) i = 0; i < info->dlpi_phnum; i++) {
		const ElfW(Phdr) *ph = &info->dlpi_phdr[i];
		unsigned long long vaddr = (unsigned long long)info->dlpi_addr + ph->p_vaddr;

		if (ph->p_type == PT_GNU_RELRO) {
			/* Same page rounding as the loader. */
			range->relro_lo = vaddr & page_mask;
			range->relro_hi = (vaddr + ph->p_memsz) & page_mask;
		} else if (ph->p_type == PT_OHOS_RANDOMDATA) {
			range->random_addr = vaddr;
			range->random_len = ph->p_memsz;
		}
	}
	/* nDSOs of one merged library share the same program headers. */
	if (!range->found) {
		range->found = 1;
		range->base = (unsigned long long)info->dlpi_addr;
	}
	return 1;
}

static void get_lib_range(const char *name_prefix, struct lib_range *range)
{
	memset(range, 0, sizeof(*range));
	range->name_prefix = name_prefix;
	dl_iterate_phdr(lib_range_cb, range);
}

/* Number of 4K pages of memfd:relro_cache overlapping [lo, hi). */
static unsigned long long count_shared_pages(unsigned long long lo, unsigned long long hi)
{
	char line[1024];
	unsigned long long pages = 0;

	FILE *fp = fopen("/proc/self/maps", "r");
	if (!fp) {
		return 0;
	}
	while (fgets(line, sizeof(line), fp) != NULL) {
		unsigned long long mlo;
		unsigned long long mhi;
		unsigned long long ilo;
		unsigned long long ihi;

		if (!strstr(line, "memfd:relro_cache")) {
			continue;
		}
		if (sscanf(line, "%llx-%llx", &mlo, &mhi) != 2) {
			continue;
		}
		ilo = mlo > lo ? mlo : lo;
		ihi = mhi < hi ? mhi : hi;
		if (ihi > ilo) {
			pages += (ihi - ilo) / PAGE_SIZE_;
		}
	}
	(void)fclose(fp);
	return pages;
}

/* Is the page containing addr mapped from memfd:relro_cache? */
static int page_is_shared(unsigned long long addr)
{
	char line[1024];
	unsigned long long page = addr & ~(PAGE_SIZE_ - 1);
	int shared = 0;

	FILE *fp = fopen("/proc/self/maps", "r");
	if (!fp) {
		return 0;
	}
	while (!shared && fgets(line, sizeof(line), fp) != NULL) {
		unsigned long long mlo;
		unsigned long long mhi;

		if (!strstr(line, "memfd:relro_cache")) {
			continue;
		}
		if (sscanf(line, "%llx-%llx", &mlo, &mhi) != 2) {
			continue;
		}
		shared = mlo <= page && mhi >= page + PAGE_SIZE_;
	}
	(void)fclose(fp);
	return shared;
}

/*
 * Fork a child that loads the given nDSOs and reports how many relro pages it
 * shares from the cache. Children inherit the registered cache from the parent.
 */
static int child_shared_pages(const char *const *libs, size_t nr,
	unsigned long long *out)
{
	int pfd[2];
	int ws = 0;
	pid_t pid;
	unsigned long long pages = 0;
	ssize_t rd;

	if (pipe(pfd) != 0) {
		return -1;
	}
	(void)fflush(stdout);
	pid = fork();
	if (pid < 0) {
		close(pfd[0]);
		close(pfd[1]);
		return -1;
	}
	if (pid == 0) {
		struct lib_range range;

		close(pfd[0]);
		for (size_t i = 0; i < nr; i++) {
			if (!dlopen(libs[i], RTLD_LAZY | RTLD_LOCAL)) {
				_exit(2);
			}
		}
		get_lib_range(MERGED_PREFIX, &range);
		if (!range.found || range.relro_hi <= range.relro_lo) {
			_exit(3);
		}
		pages = count_shared_pages(range.relro_lo, range.relro_hi);
		if (write(pfd[1], &pages, sizeof(pages)) != sizeof(pages)) {
			_exit(4);
		}
		_exit(0);
	}
	close(pfd[1]);
	rd = read(pfd[0], &pages, sizeof(pages));
	close(pfd[0]);
	if (waitpid(pid, &ws, 0) != pid || !WIFEXITED(ws) || WEXITSTATUS(ws) != 0 ||
	    rd != sizeof(pages)) {
		return -1;
	}
	*out = pages;
	return 0;
}

/* Fork a child that loads one nDSO and reports its .ohos.randomdata bytes. */
static int child_random(const char *lib, struct random_blob *out)
{
	int pfd[2];
	int ws = 0;
	pid_t pid;
	struct random_blob blob;
	ssize_t rd;

	memset(&blob, 0, sizeof(blob));
	if (pipe(pfd) != 0) {
		return -1;
	}
	(void)fflush(stdout);
	pid = fork();
	if (pid < 0) {
		close(pfd[0]);
		close(pfd[1]);
		return -1;
	}
	if (pid == 0) {
		struct lib_range range;

		close(pfd[0]);
		if (!dlopen(lib, RTLD_LAZY | RTLD_LOCAL)) {
			_exit(2);
		}
		get_lib_range(MERGED_PREFIX, &range);
		if (range.found && range.random_addr && range.random_len) {
			blob.len = range.random_len < RANDOM_BYTES ? range.random_len : RANDOM_BYTES;
			memcpy(blob.buf, (void *)(uintptr_t)range.random_addr, blob.len);
		}
		if (write(pfd[1], &blob, sizeof(blob)) != sizeof(blob)) {
			_exit(3);
		}
		_exit(0);
	}
	close(pfd[1]);
	rd = read(pfd[0], &blob, sizeof(blob));
	close(pfd[0]);
	if (waitpid(pid, &ws, 0) != pid || !WIFEXITED(ws) || WEXITSTATUS(ws) != 0 ||
	    rd != sizeof(blob)) {
		return -1;
	}
	*out = blob;
	return 0;
}

static int run_ndso(const char *path, const char *sym, int expect)
{
	int (*fn)(void);
	void *handle = dlopen(path, RTLD_LAZY | RTLD_LOCAL);

	if (!handle) {
		t_error("dlopen %s failed: %s\n", path, dlerror());
		return -1;
	}
	fn = (int (*)(void))dlsym(handle, sym);
	if (!fn) {
		t_error("dlsym %s failed: %s\n", sym, dlerror());
		dlclose(handle);
		return -1;
	}
	int ret = fn();
	if (ret != expect) {
		t_error("%s returned %d, want %d\n", sym, ret, expect);
		dlclose(handle);
		return -1;
	}
	return 0;
}

static int check_lib_paths(const char *merged, const char *const *ndsos, size_t nr)
{
	struct stat st_merged;
	struct stat st;

	if (stat(merged, &st_merged) != 0) {
		t_error("stat %s failed: %s\n", merged, strerror(errno));
		return -1;
	}
	for (size_t i = 0; i < nr; i++) {
		if (access(ndsos[i], R_OK) != 0) {
			t_error("adlt test library is missing: %s\n"
				"  build with musl_use_adlt=true, then on the device run:\n"
				"    sh /data/local/tmp/libc-test-lib/libadlt_prelink_dedup.sh\n",
				ndsos[i]);
			return -1;
		}
		/* A standalone nDSO here would (dev, ino) mismatch and silently skip prelink. */
		if (stat(ndsos[i], &st) != 0) {
			t_error("stat %s failed: %s\n", ndsos[i], strerror(errno));
			return -1;
		}
		if (st.st_dev != st_merged.st_dev || st.st_ino != st_merged.st_ino) {
			t_error("nDSO path does not resolve to the merged library.\n"
				"  %s -> dev=%llu ino=%llu\n"
				"  %s -> dev=%llu ino=%llu\n"
				"  ensure adlt_tools.py created the symlinks in %s\n",
				ndsos[i], (unsigned long long)st.st_dev,
				(unsigned long long)st.st_ino,
				merged, (unsigned long long)st_merged.st_dev,
				(unsigned long long)st_merged.st_ino, LIB_DIR);
			return -1;
		}
	}
	return 0;
}

int main(int argc, char *argv[])
{
	char path_a[PATH_MAX];
	char path_b[PATH_MAX];
	char merged[PATH_MAX];
	const char *paths[2];
	const char *ndsos[2];
	const char *libs_a[1];
	const char *libs_ab[2];
	struct stat st_merged;
	struct relro_cache_header hdr;
	struct relro_cache_entry entry;
	struct lib_range range;
	struct random_blob rand1;
	struct random_blob rand2;
	unsigned long long subset_pages = 0;
	unsigned long long full_pages = 0;
	unsigned long long relro_size;
	unsigned long long a_ptr;
	unsigned long long b_ptr;
	size_t nr_merged;
	int memfd;

	(void)argc;
	(void)argv;

	if (snprintf(path_a, sizeof(path_a), "%s%s", LIB_DIR, NDSO_A_LIB) >= (int)sizeof(path_a) ||
	    snprintf(path_b, sizeof(path_b), "%s%s", LIB_DIR, NDSO_B_LIB) >= (int)sizeof(path_b) ||
	    snprintf(merged, sizeof(merged), "%s%s", LIB_DIR, MERGED_LIB) >= (int)sizeof(merged)) {
		t_error("library path too long\n");
		return 1;
	}
	ndsos[0] = path_a;
	ndsos[1] = path_b;
	if (check_lib_paths(merged, ndsos, 2) != 0) {
		return 1;
	}
	if (stat(merged, &st_merged) != 0) {
		t_error("stat merged library failed: %s\n", strerror(errno));
		return 1;
	}
	paths[0] = path_a;
	paths[1] = path_b;
	libs_a[0] = path_a;
	libs_ab[0] = path_a;
	libs_ab[1] = path_b;
	printf("merged library: %s\n", merged);
	printf("nDSO paths: %s , %s\n", path_a, path_b);

	if (dlprelink_reserve_mem() != 0) {
		t_error("dlprelink_reserve_mem failed: %s\n", dlerror());
		return 1;
	}
	memfd = memfd_create("relro_cache", MFD_ALLOW_SEALING);
	if (memfd < 0) {
		t_error("memfd_create failed: %s\n", strerror(errno));
		return 1;
	}
	if (write_list(LIST_PATH, paths, 2) != 0) {
		t_error("write list failed: %s\n", strerror(errno));
		remove(LIST_PATH);
		close(memfd);
		return 1;
	}
	if (record_in_child(memfd, LIST_PATH) != 0) {
		t_error("prelink record failed\n");
		remove(LIST_PATH);
		close(memfd);
		return 1;
	}
	remove(LIST_PATH);

	/* Case 1 (record): one entry per merged file, whole relro snapshotted. */
	nr_merged = find_entries(memfd, &st_merged, &entry);
	if (nr_merged != 1) {
		t_error("[record] merged library recorded %zu times, want 1\n", nr_merged);
		close(memfd);
		return 1;
	}
	if (entry.offset == 0) {
		t_error("[record] merged library relro was not snapshotted (offset=0)\n");
		close(memfd);
		return 1;
	}
	if (entry.base == NULL) {
		t_error("[record] merged library has no recorded load address\n");
		close(memfd);
		return 1;
	}
	if (read_header(memfd, &hdr) != 0) {
		t_error("[record] cannot read relro cache header\n");
		close(memfd);
		return 1;
	}

	if (fcntl(memfd, F_ADD_SEALS,
		F_SEAL_SEAL | F_SEAL_GROW | F_SEAL_SHRINK | F_SEAL_FUTURE_WRITE) != 0) {
		t_error("F_ADD_SEALS failed: %s\n", strerror(errno));
		close(memfd);
		return 1;
	}
	if (dlprelink_register(memfd) != 0) {
		t_error("dlprelink_register failed: %s\n", dlerror());
		close(memfd);
		return 1;
	}

	/* Case 3 (subset): loading one nDSO shares fewer pages than both. */
	if (child_shared_pages(libs_a, 1, &subset_pages) != 0 ||
	    child_shared_pages(libs_ab, 2, &full_pages) != 0) {
		t_error("[subset] failed to measure shared relro pages in a child\n");
	} else {
		printf("[subset] shared relro pages: one nDSO=%llu, both=%llu\n",
			subset_pages, full_pages);
		if (subset_pages == 0) {
			t_error("[subset] loading one nDSO shared no relro page\n");
		}
		if (full_pages <= subset_pages) {
			t_error("[subset] loading both nDSOs did not add shared pages "
				"(one=%llu, both=%llu)\n", subset_pages, full_pages);
		}
	}

	/* Case 4 (randomdata): two processes must get different random bytes. */
	if (child_random(path_a, &rand1) != 0 ||
	    child_random(path_a, &rand2) != 0) {
		t_error("[randomdata] failed to read .ohos.randomdata in a child\n");
	} else if (rand1.len == 0 || rand2.len == 0) {
		t_error("[randomdata] merged library has no PT_OHOS_RANDOMDATA\n");
	} else if (memcmp(rand1.buf, rand2.buf, rand1.len) == 0) {
		t_error("[randomdata] two processes got identical randomdata\n");
	}

	/* Case 2 (consume): each loaded nDSO shares its own relro sub-range. */
	if (run_ndso(path_a, "prelink_dedup_a", 100) != 0 ||
	    run_ndso(path_b, "prelink_dedup_b", 200) != 0) {
		close(memfd);
		return 1;
	}
	get_lib_range(MERGED_PREFIX, &range);
	if (!range.found || range.relro_hi <= range.relro_lo) {
		t_error("[consume] merged library relro range not found\n");
		close(memfd);
		return 1;
	}
	relro_size = range.relro_hi - range.relro_lo;
	if (entry.offset + relro_size > hdr.cache_size) {
		t_error("[record] snapshot overflows the cache "
			"(offset=%zu, relro=%llu, cache=%llu)\n",
			entry.offset, relro_size, (unsigned long long)hdr.cache_size);
	}

	void *handle_a = dlopen(path_a, RTLD_LAZY | RTLD_LOCAL);
	void *handle_b = dlopen(path_b, RTLD_LAZY | RTLD_LOCAL);
	void *sym_a = handle_a ? dlsym(handle_a, "prelink_dedup_a_relro_ptr") : NULL;
	void *sym_b = handle_b ? dlsym(handle_b, "prelink_dedup_b_relro_ptr") : NULL;
	if (!sym_a || !sym_b) {
		t_error("[consume] cannot find relro pointer symbols: %s\n", dlerror());
		close(memfd);
		return 1;
	}
	a_ptr = (unsigned long long)(uintptr_t)sym_a;
	b_ptr = (unsigned long long)(uintptr_t)sym_b;
	if (a_ptr < range.relro_lo || a_ptr >= range.relro_hi ||
	    b_ptr < range.relro_lo || b_ptr >= range.relro_hi) {
		t_error("[consume] relro pointers outside merged RELRO "
			"(a=0x%llx b=0x%llx relro=0x%llx-0x%llx)\n",
			a_ptr, b_ptr, range.relro_lo, range.relro_hi);
	} else {
		if (!page_is_shared(a_ptr)) {
			t_error("[consume] nDSO a relro page 0x%llx is not shared\n",
				a_ptr & ~(PAGE_SIZE_ - 1));
		}
		if (!page_is_shared(b_ptr)) {
			t_error("[consume] nDSO b relro page 0x%llx is not shared\n",
				b_ptr & ~(PAGE_SIZE_ - 1));
		}
		if ((a_ptr & ~(PAGE_SIZE_ - 1)) == (b_ptr & ~(PAGE_SIZE_ - 1))) {
			t_error("[consume] nDSO a and b relro pointers share one page, "
				"sub-range split is not observable\n");
		}
	}

	close(memfd);
	return t_status ? 1 : 0;
}
