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
 * @tc.name      : sigdelset_extra_0100
 * @tc.desc      : Verify sigdelset removes each standard signal while preserving all others.
 * @tc.level     : Level 0
 */
void sigdelset_extra_0100(void)
{
    sigset_t set;
    int s;
    int other;

    for (s = 1; s <= 31; s++) {
        sigfillset(&set);
        EXPECT_EQ("sigdelset_extra_0100", sigdelset(&set, s), 0);
        EXPECT_EQ("sigdelset_extra_0100", sigismember(&set, s), 0);
        for (other = 1; other <= 31; other++) {
            if (other != s) {
                EXPECT_EQ("sigdelset_extra_0100", sigismember(&set, other), 1);
            }
        }
    }
}

/**
 * @tc.name      : sigdelset_extra_0200
 * @tc.desc      : Verify sigdelset removes each realtime signal while preserving all others.
 * @tc.level     : Level 0
 */
void sigdelset_extra_0200(void)
{
    sigset_t set;
    int s;
    int other;

    for (s = 35; s <= 64; s++) {
        sigfillset(&set);
        EXPECT_EQ("sigdelset_extra_0200", sigdelset(&set, s), 0);
        EXPECT_EQ("sigdelset_extra_0200", sigismember(&set, s), 0);
        for (other = 35; other <= 64; other++) {
            if (other != s) {
                EXPECT_EQ("sigdelset_extra_0200", sigismember(&set, other), 1);
            }
        }
    }
}

/**
 * @tc.name      : sigdelset_extra_0300
 * @tc.desc      : Verify sigdelset on an empty set succeeds without creating members.
 * @tc.level     : Level 0
 */
void sigdelset_extra_0300(void)
{
    sigset_t set;
    int s;

    sigemptyset(&set);
    for (s = 1; s <= 31; s++) {
        EXPECT_EQ("sigdelset_extra_0300", sigdelset(&set, s), 0);
    }
    for (s = 1; s <= 31; s++) {
        EXPECT_EQ("sigdelset_extra_0300", sigismember(&set, s), 0);
    }
    for (s = 35; s <= 64; s++) {
        EXPECT_EQ("sigdelset_extra_0300", sigismember(&set, s), 0);
    }
}

/**
 * @tc.name      : sigdelset_extra_0400
 * @tc.desc      : Verify sigdelset rejects out of range signal numbers with EINVAL.
 * @tc.level     : Level 0
 */
void sigdelset_extra_0400(void)
{
    static const int bad[] = {0, 32, 33, 34, 65, 100, -1, -100};
    sigset_t set;
    size_t i;

    sigfillset(&set);
    for (i = 0; i < sizeof(bad) / sizeof(bad[0]); i++) {
        errno = 0;
        EXPECT_EQ("sigdelset_extra_0400", sigdelset(&set, bad[i]), -1);
        EXPECT_EQ("sigdelset_extra_0400", errno, EINVAL);
    }
    EXPECT_EQ("sigdelset_extra_0400", sigismember(&set, 1), 1);
    EXPECT_EQ("sigdelset_extra_0400", sigismember(&set, 31), 1);
    EXPECT_EQ("sigdelset_extra_0400", sigismember(&set, 35), 1);
    EXPECT_EQ("sigdelset_extra_0400", sigismember(&set, 64), 1);
}

/**
 * @tc.name      : sigdelset_extra_0500
 * @tc.desc      : Verify a deleted signal can be added back and removed again.
 * @tc.level     : Level 1
 */
void sigdelset_extra_0500(void)
{
    sigset_t set;

    sigemptyset(&set);
    EXPECT_EQ("sigdelset_extra_0500", sigaddset(&set, 7), 0);
    EXPECT_EQ("sigdelset_extra_0500", sigdelset(&set, 7), 0);
    EXPECT_EQ("sigdelset_extra_0500", sigismember(&set, 7), 0);
    EXPECT_EQ("sigdelset_extra_0500", sigaddset(&set, 7), 0);
    EXPECT_EQ("sigdelset_extra_0500", sigdelset(&set, 7), 0);
    EXPECT_EQ("sigdelset_extra_0500", sigismember(&set, 7), 0);
}

/**
 * @tc.name      : sigdelset_extra_0600
 * @tc.desc      : Verify sigdelset leaves errno untouched on success.
 * @tc.level     : Level 1
 */
void sigdelset_extra_0600(void)
{
    sigset_t set;
    int s;

    sigfillset(&set);
    for (s = 1; s <= 31; s++) {
        errno = 0;
        EXPECT_EQ("sigdelset_extra_0600", sigdelset(&set, s), 0);
        EXPECT_EQ("sigdelset_extra_0600", errno, 0);
    }
}

/**
 * @tc.name      : sigdelset_extra_0700
 * @tc.desc      : Verify sigdelset can wipe a fully populated set one signal at a time.
 * @tc.level     : Level 1
 */
void sigdelset_extra_0700(void)
{
    sigset_t set;
    int s;

    sigfillset(&set);
    for (s = 1; s <= 31; s++) {
        EXPECT_EQ("sigdelset_extra_0700", sigdelset(&set, s), 0);
    }
    for (s = 35; s <= 64; s++) {
        EXPECT_EQ("sigdelset_extra_0700", sigdelset(&set, s), 0);
    }
    for (s = 1; s <= 31; s++) {
        EXPECT_EQ("sigdelset_extra_0700", sigismember(&set, s), 0);
    }
    for (s = 35; s <= 64; s++) {
        EXPECT_EQ("sigdelset_extra_0700", sigismember(&set, s), 0);
    }
}

/**
 * @tc.name      : sigdelset_extra_0800
 * @tc.desc      : Verify sigdelset reports success for boundary signal numbers.
 * @tc.level     : Level 0
 */
void sigdelset_extra_0800(void)
{
    static const int good[] = {1, 2, 31, 35, 64};
    sigset_t set;
    size_t i;

    sigfillset(&set);
    for (i = 0; i < sizeof(good) / sizeof(good[0]); i++) {
        EXPECT_EQ("sigdelset_extra_0800", sigdelset(&set, good[i]), 0);
    }
    for (i = 0; i < sizeof(good) / sizeof(good[0]); i++) {
        EXPECT_EQ("sigdelset_extra_0800", sigismember(&set, good[i]), 0);
    }
}

/**
 * @tc.name      : sigdelset_extra_0900
 * @tc.desc      : Verify sigdelset on one set leaves an identical copy untouched.
 * @tc.level     : Level 1
 */
void sigdelset_extra_0900(void)
{
    sigset_t one;
    sigset_t two;

    sigfillset(&one);
    sigfillset(&two);
    EXPECT_EQ("sigdelset_extra_0900", sigdelset(&two, 5), 0);
    EXPECT_EQ("sigdelset_extra_0900", sigismember(&two, 5), 0);
    EXPECT_EQ("sigdelset_extra_0900", sigismember(&one, 5), 1);
    EXPECT_EQ("sigdelset_extra_0900", sigismember(&one, 1), 1);
    EXPECT_EQ("sigdelset_extra_0900", sigismember(&one, 64), 1);
}

/**
 * @tc.name      : sigdelset_extra_1000
 * @tc.desc      : Verify sigdelset removes exactly one member from a sparse populated set.
 * @tc.level     : Level 1
 */
void sigdelset_extra_1000(void)
{
    static const int chosen[] = {3, 6, 9, 40, 44};
    sigset_t set;
    size_t i;
    int s;

    sigemptyset(&set);
    for (i = 0; i < sizeof(chosen) / sizeof(chosen[0]); i++) {
        EXPECT_EQ("sigdelset_extra_1000", sigaddset(&set, chosen[i]), 0);
    }
    EXPECT_EQ("sigdelset_extra_1000", sigdelset(&set, 6), 0);
    for (s = 1; s <= 31; s++) {
        EXPECT_EQ("sigdelset_extra_1000", sigismember(&set, s),
            (s == 3 || s == 9) ? 1 : 0);
    }
    for (s = 35; s <= 64; s++) {
        EXPECT_EQ("sigdelset_extra_1000", sigismember(&set, s),
            (s == 40 || s == 44) ? 1 : 0);
    }
}

int main(void)
{
    sigdelset_extra_0100();
    sigdelset_extra_0200();
    sigdelset_extra_0300();
    sigdelset_extra_0400();
    sigdelset_extra_0500();
    sigdelset_extra_0600();
    sigdelset_extra_0700();
    sigdelset_extra_0800();
    sigdelset_extra_0900();
    sigdelset_extra_1000();

    return t_status;
}
