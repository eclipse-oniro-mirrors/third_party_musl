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

#ifndef MUSL_HISYSEVENT_REPORT_H
#define MUSL_HISYSEVENT_REPORT_H

#include <features.h>

enum {
	MUSL_REPORT_NONE = 0,
	MUSL_REPORT_PROCESS_NAME = 1U << 0,
};

enum {
	MUSL_REPORT_OK = 0,
	MUSL_REPORT_SKIPPED = 1,
	MUSL_REPORT_FAILED = -1,
};

/* Call outside resource locks. A rate of N samples 1/N, zero disables.
 * MUSL_REPORT_PROCESS_NAME prepends "process=<name>," to the payload.
 * Pass dynamic strings as "%s" arguments. All paths preserve errno. */
hidden int __musl_hisysevent_report(unsigned int sample_rate,
	const char *event_name, unsigned int flags, const char *fmt, ...)
	__attribute__((format(printf, 4, 5)));

#endif
