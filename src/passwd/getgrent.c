/*
 * Copyright (c) 2026 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "pwf.h"
#include "lock.h"

static FILE *f;
static char *line, **mem;
static struct group gr;
static int grent_lock[1];
#ifdef MUSL_EXTERNAL_FUNCTION
#define SRC_PRIMARY (0) /* 未打开，或当前 f 指向主文件 */
#define SRC_EXT     (1) /* 当前 f 指向已打开的副文件 */
#define SRC_DONE    (2) /* 枚举已结束 */

static int grent_src;

static int __grent_next(struct group *g, char **buf, size_t *sz,
	char ***m, size_t *nm, struct group **res, long *offset)
{
	int rv = 0, orig_errno = errno, saved_errno = 0;
	*res = 0;

	/* 阶段一：打开并读取主文件；主文件打不开或读完则交给阶段二。 */
	if (!f) {
		grent_src = SRC_PRIMARY;
		f = fopen("/etc/group", "rbe");
		if (!f) {
			saved_errno = errno;
		}
	}
	if (grent_src == SRC_PRIMARY && f) {
		if (offset) {
			*offset = ftell(f);
		}
		rv = __getgrent_a(f, g, buf, sz, m, nm, res);
		if (*res || rv) {
			return rv; /* 主文件读到条目 / 主文件读错误（透传） */
		}
	}

	/* 枚举已结束：副文件读完/读错/打不开后的终态 */
	if (grent_src == SRC_DONE) {
		return 0;
	}
	
	/* 阶段二：主文件已读完、主文件打不开，或当前已在副文件阶段。 */
	if (grent_src != SRC_EXT) {
		FILE *ext = fopen("/etc/group_ext", "rbe");
		if (!ext) {
			if (!saved_errno) {
				grent_src = SRC_DONE;
			}
			errno = saved_errno ? saved_errno : orig_errno;
			return 0;
		}
		if (f) {
			(void)fclose(f);
		}
		f = ext;
		grent_src = SRC_EXT;
		errno = orig_errno;
	}
	if (offset) {
		*offset = ftell(f);
	}
	rv = __getgrent_a(f, g, buf, sz, m, nm, res);
	if (!*res) {
		if (saved_errno) {
			/* 主文件打不开且副文件首读无果：关闭并复位，下次调用重试打开序列 */
			(void)fclose(f);
			f = 0;
			grent_src = SRC_PRIMARY;
			errno = saved_errno;
			return 0;
		}
		/* 副文件正常 EOF 或读错误（不透传）：均按结束处理，保持 f 非空 */
		grent_src = SRC_DONE;
		if (rv) {
			errno = orig_errno;
			rv = 0;
		}
	}
	return rv;
}
#endif

void setgrent()
{
	if (f) fclose(f);
	f = 0;
#ifdef MUSL_EXTERNAL_FUNCTION
	grent_src = SRC_PRIMARY;
#endif
}

weak_alias(setgrent, endgrent);

struct group *getgrent()
{
	struct group *res;
	size_t size=0, nmem=0;
#ifdef MUSL_EXTERNAL_FUNCTION
	(void)__grent_next(&gr, &line, &size, &mem, &nmem, &res, 0);
	return res;
#else
	if (!f) f = fopen("/etc/group", "rbe");
	if (!f) return 0;
	__getgrent_a(f, &gr, &line, &size, &mem, &nmem, &res);
	return res;
#endif
}

struct group *getgrgid(gid_t gid)
{
	struct group *res;
	size_t size=0, nmem=0;
	__getgr_a(0, gid, &gr, &line, &size, &mem, &nmem, &res);
	return res;
}

struct group *getgrnam(const char *name)
{
	struct group *res;
	size_t size=0, nmem=0;
	__getgr_a(name, 0, &gr, &line, &size, &mem, &nmem, &res);
	return res;
}

int getgrent_r(struct group *gr, char *buf, size_t size, struct group **res)
{
	char *rline = 0;
	size_t len = 0;
	char **rmem = 0;
	size_t nmem = 0;
	struct group *tmp;
	int rv = 0;

	LOCK(grent_lock);

#ifdef MUSL_EXTERNAL_FUNCTION
	long orig_offset = 0;
	rv = __grent_next(gr, &rline, &len, &rmem, &nmem, &tmp, &orig_offset);
#else
	if (!f) {
		f = fopen("/etc/group", "rbe");
		if (!f) {
			rv = ENOENT;
			*res = 0;
			goto done;
		}
	}

	long orig_offset = ftell(f);
	rv = __getgrent_a(f, gr, &rline, &len, &rmem, &nmem, &tmp);
#endif
	if (!tmp) {
		*res = 0;
		if (rv == 0) {
			rv = ENOENT;
		}
		goto done;
	}
	rv = __getgrent_a_r(gr, buf, size, rline, len, rmem, nmem);
	if (rv == ERANGE) {
		*res = 0;
		free(rmem);
		free(rline);
		if (orig_offset < 0 || fseek(f, orig_offset, SEEK_SET) != 0) {
			rv = ESPIPE;
		}
		goto done;
	}
	*res = gr;
	free(rmem);
	free(rline);
done:
	UNLOCK(grent_lock);
	if (rv) {
		errno = rv;
	}
	return rv;
}
