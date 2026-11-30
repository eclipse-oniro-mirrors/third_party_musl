/*
 * Copyright (C) 2026 Huawei Device Co., Ltd.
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

// __pthread_release_signal_stack UAF fix: address check (method A)
// 1. SS_DISABLE before exit: musl should skip munmap, signal stack still mapped
// 2. App replaces signal stack: musl must not munmap app's memory
#define _GNU_SOURCE
#include <signal.h>
#include <string.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <sys/mman.h>
#include <unistd.h>
#include "test.h"

#define T(f) ((f)==0 || (t_error(#f " failed: %s\n", strerror(errno)),0))

static int in_maps(void *p, size_t n)
{
	char line[512];
	FILE *f = fopen("/proc/self/maps", "r");
	if (f == NULL) {
		return -1;
	}
	int r = 0;
	while (r == 0) {
		if (fgets(line, sizeof(line), f) == NULL) {
			break;
		}
		unsigned long a, b;
		char *dash = strchr(line, '-');
		if (dash == NULL) {
			continue;
		}
		a = strtoul(line, NULL, 16);
		b = strtoul(dash + 1, NULL, 16);
		if (a < (unsigned long)p + n && b > (unsigned long)p) {
			r = 1;
		}
	}
	if (fclose(f) != 0) {
		t_error("in_maps: fclose failed: %s\n", strerror(errno));
	}
	return r;
}

// Scenario 1: SS_DISABLE before exit (ASan-like)
static void *ss_disable_fn(void *arg)
{
	stack_t ss;
	if (sigaltstack(0, &ss) != 0) {
		return (void *)1;
	}
	if ((ss.ss_flags & SS_DISABLE) != 0 || ss.ss_sp == NULL) {
		return (void *)1;
	}
	*(void **)arg = ss.ss_sp;
	*(size_t *)((char *)arg + sizeof(void *)) = ss.ss_size;
	stack_t d = { .ss_flags = SS_DISABLE };
	if (sigaltstack(&d, 0) != 0) {
		return (void *)1;
	}
	return 0;
}

static void test_ss_disable(void)
{
	pthread_t td;
	char buf[sizeof(void *) + sizeof(size_t)] = {0};

	T(pthread_create(&td, 0, ss_disable_fn, buf));
	T(pthread_join(td, 0));
	if (*(void **)buf == NULL) {
		return;
	}
	void *sp = *(void **)buf;
	size_t sz = *(size_t *)(buf + sizeof(void *));
	if (in_maps(sp, sz) != 1) {
		t_error("SS_DISABLE: signal stack freed by musl (double-munmap risk)\n");
	}
}

// Scenario 2: App replaces signal stack
static void *app_replace_fn(void *arg)
{
	void *p = mmap(0, SIGSTKSZ, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
	if (p == MAP_FAILED) {
		return (void *)1;
	}
	stack_t ss = { .ss_sp = p, .ss_size = SIGSTKSZ };
	if (sigaltstack(&ss, 0) != 0) {
		munmap(p, SIGSTKSZ);
		return (void *)1;
	}
	*(void **)arg = p;
	return 0;
}

static void test_app_replace(void)
{
	pthread_t td;
	void *p = NULL;

	T(pthread_create(&td, 0, app_replace_fn, &p));
	T(pthread_join(td, 0));
	if (p == NULL) {
		return;
	}
	if (in_maps(p, SIGSTKSZ) != 1) {
		t_error("app replace: app stack freed by musl (UAF)\n");
	}
	munmap(p, SIGSTKSZ);
}

int main(void)
{
	test_ss_disable();
	test_app_replace();
	return t_status;
}
