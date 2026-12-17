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
 * @tc.name      : sigismember_extra_0100
 * @tc.desc      : Verify sigismember reports zero for every signal of an empty set.
 * @tc.level     : Level 0
 */
void sigismember_extra_0100(void)
{
    sigset_t set;
    int sig;

    EXPECT_EQ("sigismember_extra_0100", sigemptyset(&set), 0);
    for (sig = 1; sig <= 64; sig++) {
        EXPECT_EQ("sigismember_extra_0100", sigismember(&set, sig), 0);
    }
}

/**
 * @tc.name      : sigismember_extra_0200
 * @tc.desc      : Verify sigismember distinguishes members and gaps of a filled set.
 * @tc.level     : Level 0
 */
void sigismember_extra_0200(void)
{
    sigset_t set;
    int sig;

    EXPECT_EQ("sigismember_extra_0200", sigemptyset(&set), 0);
    EXPECT_EQ("sigismember_extra_0200", sigfillset(&set), 0);
    for (sig = 1; sig <= 64; sig++) {
        if (sig >= 32 && sig <= 34) {
            EXPECT_EQ("sigismember_extra_0200", sigismember(&set, sig), 0);
        } else {
            EXPECT_EQ("sigismember_extra_0200", sigismember(&set, sig), 1);
        }
    }
}

/**
 * @tc.name      : sigismember_extra_0300
 * @tc.desc      : Verify a single added signal reads back as a member while neighbours stay unset.
 * @tc.level     : Level 0
 */
void sigismember_extra_0300(void)
{
    sigset_t set;

    EXPECT_EQ("sigismember_extra_0300", sigemptyset(&set), 0);
    EXPECT_EQ("sigismember_extra_0300", sigaddset(&set, 7), 0);
    EXPECT_EQ("sigismember_extra_0300", sigismember(&set, 7), 1);
    EXPECT_EQ("sigismember_extra_0300", sigismember(&set, 6), 0);
    EXPECT_EQ("sigismember_extra_0300", sigismember(&set, 8), 0);
    EXPECT_EQ("sigismember_extra_0300", sigaddset(&set, 64), 0);
    EXPECT_EQ("sigismember_extra_0300", sigismember(&set, 64), 1);
    EXPECT_EQ("sigismember_extra_0300", sigismember(&set, 63), 0);
    EXPECT_EQ("sigismember_extra_0300", sigaddset(&set, 35), 0);
    EXPECT_EQ("sigismember_extra_0300", sigismember(&set, 35), 1);
    EXPECT_EQ("sigismember_extra_0300", sigismember(&set, 36), 0);
}

/**
 * @tc.name      : sigismember_extra_0400
 * @tc.desc      : Verify sigismember returns zero without errno changes for out of range signals.
 * @tc.level     : Level 1
 */
void sigismember_extra_0400(void)
{
    sigset_t set;
    static const int invalid[] = {0, 65, 70, 100, 1000, -1, -100};
    size_t i;

    EXPECT_EQ("sigismember_extra_0400", sigemptyset(&set), 0);
    errno = 0;
    for (i = 0; i < sizeof(invalid) / sizeof(invalid[0]); i++) {
        EXPECT_EQ("sigismember_extra_0400", sigismember(&set, invalid[i]), 0);
    }
    EXPECT_EQ("sigismember_extra_0400", errno, 0);
}

/**
 * @tc.name      : sigismember_extra_0500
 * @tc.desc      : Verify add, delete and re-add cycles toggle membership exactly.
 * @tc.level     : Level 0
 */
void sigismember_extra_0500(void)
{
    sigset_t set;

    EXPECT_EQ("sigismember_extra_0500", sigemptyset(&set), 0);
    EXPECT_EQ("sigismember_extra_0500", sigaddset(&set, 5), 0);
    EXPECT_EQ("sigismember_extra_0500", sigismember(&set, 5), 1);
    EXPECT_EQ("sigismember_extra_0500", sigdelset(&set, 5), 0);
    EXPECT_EQ("sigismember_extra_0500", sigismember(&set, 5), 0);
    EXPECT_EQ("sigismember_extra_0500", sigaddset(&set, 5), 0);
    EXPECT_EQ("sigismember_extra_0500", sigismember(&set, 5), 1);
    EXPECT_EQ("sigismember_extra_0500", sigdelset(&set, 5), 0);
    EXPECT_EQ("sigismember_extra_0500", sigdelset(&set, 5), 0);
    EXPECT_EQ("sigismember_extra_0500", sigismember(&set, 5), 0);
}

/**
 * @tc.name      : sigismember_extra_0600
 * @tc.desc      : Verify adding each signal in the 1 to 31 range affects only that bit.
 * @tc.level     : Level 1
 */
void sigismember_extra_0600(void)
{
    int sig;

    for (sig = 1; sig <= 31; sig++) {
        sigset_t set;
        int before = (sig == 1) ? 2 : sig - 1;
        int after = (sig == 31) ? 30 : sig + 1;

        EXPECT_EQ("sigismember_extra_0600", sigemptyset(&set), 0);
        EXPECT_EQ("sigismember_extra_0600", sigaddset(&set, sig), 0);
        EXPECT_EQ("sigismember_extra_0600", sigismember(&set, sig), 1);
        EXPECT_EQ("sigismember_extra_0600", sigismember(&set, before), 0);
        EXPECT_EQ("sigismember_extra_0600", sigismember(&set, after), 0);
    }
}

/**
 * @tc.name      : sigismember_extra_0700
 * @tc.desc      : Verify membership of one set is independent from mutations of another set.
 * @tc.level     : Level 1
 */
void sigismember_extra_0700(void)
{
    sigset_t left;
    sigset_t right;
    int sig;

    EXPECT_EQ("sigismember_extra_0700", sigemptyset(&left), 0);
    EXPECT_EQ("sigismember_extra_0700", sigemptyset(&right), 0);
    EXPECT_EQ("sigismember_extra_0700", sigfillset(&left), 0);
    EXPECT_EQ("sigismember_extra_0700", sigaddset(&right, 1), 0);
    for (sig = 2; sig <= 64; sig++) {
        EXPECT_EQ("sigismember_extra_0700", sigismember(&right, sig), 0);
    }
    EXPECT_EQ("sigismember_extra_0700", sigdelset(&right, 1), 0);
    EXPECT_EQ("sigismember_extra_0700", sigismember(&right, 1), 0);
    EXPECT_EQ("sigismember_extra_0700", sigismember(&left, 1), 1);
}

/**
 * @tc.name      : sigismember_extra_0800
 * @tc.desc      : Verify deleting the real time range from a filled set keeps 1 to 31 members.
 * @tc.level     : Level 1
 */
void sigismember_extra_0800(void)
{
    sigset_t set;
    int sig;

    EXPECT_EQ("sigismember_extra_0800", sigemptyset(&set), 0);
    EXPECT_EQ("sigismember_extra_0800", sigfillset(&set), 0);
    for (sig = 35; sig <= 64; sig++) {
        EXPECT_EQ("sigismember_extra_0800", sigdelset(&set, sig), 0);
    }
    for (sig = 35; sig <= 64; sig++) {
        EXPECT_EQ("sigismember_extra_0800", sigismember(&set, sig), 0);
    }
    for (sig = 1; sig <= 31; sig++) {
        EXPECT_EQ("sigismember_extra_0800", sigismember(&set, sig), 1);
    }
}

int main(void)
{
    sigismember_extra_0100();
    sigismember_extra_0200();
    sigismember_extra_0300();
    sigismember_extra_0400();
    sigismember_extra_0500();
    sigismember_extra_0600();
    sigismember_extra_0700();
    sigismember_extra_0800();

    return t_status;
}
