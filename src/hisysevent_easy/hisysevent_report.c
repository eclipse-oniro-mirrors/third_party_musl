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

#include <errno.h>
#include <fcntl.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/random.h>
#include <time.h>
#include <unistd.h>
#include "atomic.h"
#include "easy_def.h"
#include "hisysevent_easy.h"
#include "hisysevent_report.h"
#include "pthread_impl.h"

#define PROCESS_NAME_SIZE 256
#define EVENT_DATA_SIZE 320
#define REPORT_STACK_RESERVE (6 * 1024)

static int sampled(unsigned int rate)
{
	if (rate <= 1) {
		return rate;
	}

	unsigned int value;
	ssize_t len = getrandom(&value, sizeof value, GRND_NONBLOCK);
	if (len != (ssize_t)sizeof value) {
		static volatile int sample_count;
		struct timespec ts;
		unsigned int count = (unsigned int)a_fetch_add(&sample_count, 1);
		unsigned int seed = (count + 1U) * 0x9e3779b9U;

		if (!__clock_gettime(CLOCK_MONOTONIC, &ts)) {
			seed ^= (unsigned int)ts.tv_sec ^ (unsigned int)ts.tv_nsec;
		}
		value = (unsigned int)rand_r(&seed);
	}
	return value % rate == 0;
}

static size_t process_name(char *buf)
{
	int fd = open("/proc/self/cmdline", O_RDONLY | O_CLOEXEC);
	if (fd < 0) {
		return 0;
	}

	size_t pos = 0;
	int complete = 0;
	while (pos < PROCESS_NAME_SIZE) {
		ssize_t n = read(fd, buf + pos, PROCESS_NAME_SIZE - pos);
		if (n < 0 && errno == EINTR) {
			continue;
		}
		if (n <= 0) {
			break;
		}
		if (memchr(buf + pos, 0, n)) {
			complete = 1;
			break;
		}
		pos += n;
	}
	close(fd);
	if (!complete) {
		return 0;
	}

	char *name = strrchr(buf, '/');
	name = name ? name + 1 : buf;
	size_t len = strcspn(name, ":");
	if (!len) {
		return 0;
	}
	memmove(buf, name, len);
	for (size_t i = 0; i < len; i++) {
		if (strchr(",=\r\n", buf[i])) {
			buf[i] = '_';
		}
	}
	return len;
}

static int has_report_stack(uintptr_t sp)
{
	pthread_t self = __pthread_self();
	uintptr_t top = (uintptr_t)self->stack;
	size_t size = self->stack_size;

	/* The initial thread may have a recorded stack address but no size. */
	if (!top || !size) {
		return 1;
	}
	return sp <= top && size >= REPORT_STACK_RESERVE &&
		top - sp <= size - REPORT_STACK_RESERVE;
}

/* Keep the data buffer off the sampling and small-stack paths. */
static __attribute__((noinline)) int write_event(const char *name,
	unsigned int flags, const char *fmt, va_list ap)
{
	char data[EVENT_DATA_SIZE];
	size_t pos = 0;
	if (flags & MUSL_REPORT_PROCESS_NAME) {
		pos = sizeof "process=" - 1;
		memcpy(data, "process=", pos);
		size_t name_len = process_name(data + pos);
		if (!name_len) {
			name_len = sizeof "unknown" - 1;
			memcpy(data + pos, "unknown", name_len);
		}
		pos += name_len;
		data[pos++] = ',';
	}

	int len = vsnprintf(data + pos, sizeof data - pos, fmt, ap);
	if (len <= 0 || (size_t)len >= sizeof data - pos ||
	    memchr(data + pos, 0, len)) {
		return MUSL_REPORT_FAILED;
	}

	return HiSysEventEasyWrite("MUSL", name, EASY_EVENT_TYPE_STATISTIC,
		data) ? MUSL_REPORT_FAILED : MUSL_REPORT_OK;
}

int __musl_hisysevent_report(unsigned int rate, const char *name,
	unsigned int flags, const char *fmt, ...)
{
	if (!rate) {
		return MUSL_REPORT_SKIPPED;
	}

	int saved_errno = errno;
	int result = MUSL_REPORT_SKIPPED;
	if (!name || !*name || strnlen(name, MAX_EVENT_NAME_LENGTH + 1) >
	    MAX_EVENT_NAME_LENGTH || !fmt || !*fmt) {
		result = MUSL_REPORT_FAILED;
	} else if (sampled(rate) && has_report_stack((uintptr_t)&result)) {
		va_list ap;
		va_start(ap, fmt);
		result = write_event(name, flags, fmt, ap);
		va_end(ap);
	}

	errno = saved_errno;
	return result;
}
