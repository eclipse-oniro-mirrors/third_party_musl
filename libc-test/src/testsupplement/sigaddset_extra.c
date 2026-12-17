/*
 * Copyright (c) 2026 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *   http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include <errno.h>
#include <signal.h>

#include "functionalext.h"

/**
 * @tc.name      : sigaddset_extra_0100
 * @tc.desc      : Verify sigaddset adds every standard signal without touching errno.
 * @tc.level     : Level 0
 */
void sigaddset_extra_0100(void)
{
    sigset_t set;
    int s;

    for (s = 1; s <= 31; s++) {
        sigemptyset(&set);
        errno = 0;
        EXPECT_EQ("sigaddset_extra_0100", sigaddset(&set, s), 0);
        EXPECT_EQ("sigaddset_extra_0100", sigismember(&set, s), 1);
        EXPECT_EQ("sigaddset_extra_0100", errno, 0);
    }
}

/**
 * @tc.name      : sigaddset_extra_0200
 * @tc.desc      : Verify sigaddset adds every realtime signal of the extended range.
 * @tc.level     : Level 0
 */
void sigaddset_extra_0200(void)
{
    sigset_t set;
    int s;

    for (s = 35; s <= 64; s++) {
        sigemptyset(&set);
        EXPECT_EQ("sigaddset_extra_0200", sigaddset(&set, s), 0);
        EXPECT_EQ("sigaddset_extra_0200", sigismember(&set, s), 1);
    }
}

/**
 * @tc.name      : sigaddset_extra_0300
 * @tc.desc      : Verify sigaddset rejects out of range signal numbers with EINVAL.
 * @tc.level     : Level 0
 */
void sigaddset_extra_0300(void)
{
    static const int bad[] = {0, 32, 33, 34, 65, 100, -1, -100};
    sigset_t set;
    size_t i;
    int s;

    sigemptyset(&set);
    for (i = 0; i < sizeof(bad) / sizeof(bad[0]); i++) {
        errno = 0;
        EXPECT_EQ("sigaddset_extra_0300", sigaddset(&set, bad[i]), -1);
        EXPECT_EQ("sigaddset_extra_0300", errno, EINVAL);
    }
    for (s = 1; s <= 31; s++) {
        EXPECT_EQ("sigaddset_extra_0300", sigismember(&set, s), 0);
    }
}

/**
 * @tc.name      : sigaddset_extra_0400
 * @tc.desc      : Verify sigaddset only modifies the requested member of an empty set.
 * @tc.level     : Level 0
 */
void sigaddset_extra_0400(void)
{
    sigset_t set;
    int s;

    sigemptyset(&set);
    EXPECT_EQ("sigaddset_extra_0400", sigaddset(&set, 9), 0);
    EXPECT_EQ("sigaddset_extra_0400", sigismember(&set, 9), 1);
    EXPECT_EQ("sigaddset_extra_0400", sigismember(&set, 8), 0);
    EXPECT_EQ("sigaddset_extra_0400", sigismember(&set, 10), 0);
    for (s = 1; s <= 31; s++) {
        if (s != 9) {
            EXPECT_EQ("sigaddset_extra_0400", sigismember(&set, s), 0);
        }
    }
    for (s = 35; s <= 64; s++) {
        EXPECT_EQ("sigaddset_extra_0400", sigismember(&set, s), 0);
    }
}

/**
 * @tc.name      : sigaddset_extra_0500
 * @tc.desc      : Verify sigaddset is idempotent when adding the same signal twice.
 * @tc.level     : Level 1
 */
void sigaddset_extra_0500(void)
{
    sigset_t set;

    sigemptyset(&set);
    EXPECT_EQ("sigaddset_extra_0500", sigaddset(&set, 7), 0);
    EXPECT_EQ("sigaddset_extra_0500", sigaddset(&set, 7), 0);
    EXPECT_EQ("sigaddset_extra_0500", sigismember(&set, 7), 1);
}

/**
 * @tc.name      : sigaddset_extra_0600
 * @tc.desc      : Verify sigaddset keeps every member of an already filled set.
 * @tc.level     : Level 1
 */
void sigaddset_extra_0600(void)
{
    sigset_t set;
    int s;

    sigfillset(&set);
    EXPECT_EQ("sigaddset_extra_0600", sigaddset(&set, 5), 0);
    for (s = 1; s <= 31; s++) {
        EXPECT_EQ("sigaddset_extra_0600", sigismember(&set, s), 1);
    }
    for (s = 35; s <= 64; s++) {
        EXPECT_EQ("sigaddset_extra_0600", sigismember(&set, s), 1);
    }
}

/**
 * @tc.name      : sigaddset_extra_0700
 * @tc.desc      : Verify sigaddset reports success for boundary signal numbers.
 * @tc.level     : Level 0
 */
void sigaddset_extra_0700(void)
{
    static const int good[] = {1, 2, 31, 35, 64};
    sigset_t set;
    size_t i;

    sigemptyset(&set);
    for (i = 0; i < sizeof(good) / sizeof(good[0]); i++) {
        EXPECT_EQ("sigaddset_extra_0700", sigaddset(&set, good[i]), 0);
    }
    for (i = 0; i < sizeof(good) / sizeof(good[0]); i++) {
        EXPECT_EQ("sigaddset_extra_0700", sigismember(&set, good[i]), 1);
    }
}

/**
 * @tc.name      : sigaddset_extra_0800
 * @tc.desc      : Verify a signal can be readded after being removed from the set.
 * @tc.level     : Level 1
 */
void sigaddset_extra_0800(void)
{
    sigset_t set;

    sigemptyset(&set);
    EXPECT_EQ("sigaddset_extra_0800", sigaddset(&set, 7), 0);
    EXPECT_EQ("sigaddset_extra_0800", sigdelset(&set, 7), 0);
    EXPECT_EQ("sigaddset_extra_0800", sigismember(&set, 7), 0);
    EXPECT_EQ("sigaddset_extra_0800", sigaddset(&set, 7), 0);
    EXPECT_EQ("sigaddset_extra_0800", sigismember(&set, 7), 1);
}

/**
 * @tc.name      : sigaddset_extra_0900
 * @tc.desc      : Verify sigaddset builds the exact membership for a mixed signal selection.
 * @tc.level     : Level 0
 */
void sigaddset_extra_0900(void)
{
    static const int chosen[] = {1, 2, 31, 35, 64};
    sigset_t set;
    size_t i;
    int s;

    sigemptyset(&set);
    for (i = 0; i < sizeof(chosen) / sizeof(chosen[0]); i++) {
        EXPECT_EQ("sigaddset_extra_0900", sigaddset(&set, chosen[i]), 0);
    }
    for (s = 1; s <= 31; s++) {
        EXPECT_EQ("sigaddset_extra_0900", sigismember(&set, s),
            (s == 1 || s == 2 || s == 31) ? 1 : 0);
    }
    for (s = 35; s <= 64; s++) {
        EXPECT_EQ("sigaddset_extra_0900", sigismember(&set, s),
            (s == 35 || s == 64) ? 1 : 0);
    }
}

/**
 * @tc.name      : sigaddset_extra_1000
 * @tc.desc      : Verify sigaddset accumulates members across successive calls.
 * @tc.level     : Level 1
 */
void sigaddset_extra_1000(void)
{
    sigset_t set;
    int s;
    int expect;

    sigemptyset(&set);
    for (s = 1; s <= 31; s++) {
        EXPECT_EQ("sigaddset_extra_1000", sigaddset(&set, s), 0);
        expect = 1;
        while (expect <= s) {
            EXPECT_EQ("sigaddset_extra_1000", sigismember(&set, expect), 1);
            expect++;
        }
        while (expect <= 31) {
            EXPECT_EQ("sigaddset_extra_1000", sigismember(&set, expect), 0);
            expect++;
        }
    }
}

int main(void)
{
    sigaddset_extra_0100();
    sigaddset_extra_0200();
    sigaddset_extra_0300();
    sigaddset_extra_0400();
    sigaddset_extra_0500();
    sigaddset_extra_0600();
    sigaddset_extra_0700();
    sigaddset_extra_0800();
    sigaddset_extra_0900();
    sigaddset_extra_1000();

    return t_status;
}
