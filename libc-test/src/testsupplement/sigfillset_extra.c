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
 * @tc.name      : sigfillset_extra_0100
 * @tc.desc      : Verify sigfillset sets every signal in the 1 to 31 range.
 * @tc.level     : Level 0
 */
void sigfillset_extra_0100(void)
{
    sigset_t set;
    int sig;

    EXPECT_EQ("sigfillset_extra_0100", sigemptyset(&set), 0);
    EXPECT_EQ("sigfillset_extra_0100", sigfillset(&set), 0);
    for (sig = 1; sig <= 31; sig++) {
        EXPECT_EQ("sigfillset_extra_0100", sigismember(&set, sig), 1);
    }
}

/**
 * @tc.name      : sigfillset_extra_0200
 * @tc.desc      : Verify sigfillset sets every real time signal in the 35 to 64 range.
 * @tc.level     : Level 0
 */
void sigfillset_extra_0200(void)
{
    sigset_t set;
    int sig;

    EXPECT_EQ("sigfillset_extra_0200", sigemptyset(&set), 0);
    EXPECT_EQ("sigfillset_extra_0200", sigfillset(&set), 0);
    for (sig = 35; sig <= 64; sig++) {
        EXPECT_EQ("sigfillset_extra_0200", sigismember(&set, sig), 1);
    }
}

/**
 * @tc.name      : sigfillset_extra_0300
 * @tc.desc      : Verify sigfillset leaves the reserved 32 to 34 range and out of range signals unset.
 * @tc.level     : Level 1
 */
void sigfillset_extra_0300(void)
{
    sigset_t set;
    int sig;
    static const int gaps[] = {32, 33, 34, 65, 70, 100};
    size_t i;

    EXPECT_EQ("sigfillset_extra_0300", sigemptyset(&set), 0);
    EXPECT_EQ("sigfillset_extra_0300", sigfillset(&set), 0);
    for (i = 0; i < sizeof(gaps) / sizeof(gaps[0]); i++) {
        EXPECT_EQ("sigfillset_extra_0300", sigismember(&set, gaps[i]), 0);
    }
    for (sig = 66; sig <= 72; sig++) {
        EXPECT_EQ("sigfillset_extra_0300", sigismember(&set, sig), 0);
    }
}

/**
 * @tc.name      : sigfillset_extra_0400
 * @tc.desc      : Verify sigfillset returns zero and can be repeated after sigemptyset.
 * @tc.level     : Level 1
 */
void sigfillset_extra_0400(void)
{
    sigset_t set;

    EXPECT_EQ("sigfillset_extra_0400", sigemptyset(&set), 0);
    EXPECT_EQ("sigfillset_extra_0400", sigfillset(&set), 0);
    EXPECT_EQ("sigfillset_extra_0400", sigismember(&set, SIGSEGV), 1);
    EXPECT_EQ("sigfillset_extra_0400", sigemptyset(&set), 0);
    EXPECT_EQ("sigfillset_extra_0400", sigismember(&set, SIGSEGV), 0);
    EXPECT_EQ("sigfillset_extra_0400", sigfillset(&set), 0);
    EXPECT_EQ("sigfillset_extra_0400", sigismember(&set, SIGSEGV), 1);
}

/**
 * @tc.name      : sigfillset_extra_0500
 * @tc.desc      : Verify filled and empty sets are complements over the whole valid signal range.
 * @tc.level     : Level 0
 */
void sigfillset_extra_0500(void)
{
    sigset_t filled;
    sigset_t empty;
    int sig;

    EXPECT_EQ("sigfillset_extra_0500", sigemptyset(&empty), 0);
    EXPECT_EQ("sigfillset_extra_0500", sigemptyset(&filled), 0);
    EXPECT_EQ("sigfillset_extra_0500", sigfillset(&filled), 0);
    for (sig = 1; sig <= 64; sig++) {
        if (sig >= 32 && sig <= 34) {
            continue;
        }
        EXPECT_EQ("sigfillset_extra_0500", sigismember(&filled, sig), 1);
        EXPECT_EQ("sigfillset_extra_0500", sigismember(&empty, sig), 0);
    }
}

/**
 * @tc.name      : sigfillset_extra_0600
 * @tc.desc      : Verify deleting one signal from a filled set leaves the other members intact.
 * @tc.level     : Level 1
 */
void sigfillset_extra_0600(void)
{
    sigset_t set;

    EXPECT_EQ("sigfillset_extra_0600", sigemptyset(&set), 0);
    EXPECT_EQ("sigfillset_extra_0600", sigfillset(&set), 0);
    EXPECT_EQ("sigfillset_extra_0600", sigdelset(&set, 5), 0);
    EXPECT_EQ("sigfillset_extra_0600", sigismember(&set, 5), 0);
    EXPECT_EQ("sigfillset_extra_0600", sigismember(&set, 4), 1);
    EXPECT_EQ("sigfillset_extra_0600", sigismember(&set, 6), 1);
    EXPECT_EQ("sigfillset_extra_0600", sigismember(&set, 1), 1);
    EXPECT_EQ("sigfillset_extra_0600", sigismember(&set, 31), 1);
    EXPECT_EQ("sigfillset_extra_0600", sigismember(&set, 35), 1);
    EXPECT_EQ("sigfillset_extra_0600", sigismember(&set, 64), 1);
}

/**
 * @tc.name      : sigfillset_extra_0700
 * @tc.desc      : Verify sigaddset on a filled set is a successful no-op for membership.
 * @tc.level     : Level 2
 */
void sigfillset_extra_0700(void)
{
    sigset_t set;
    int sig;

    EXPECT_EQ("sigfillset_extra_0700", sigemptyset(&set), 0);
    EXPECT_EQ("sigfillset_extra_0700", sigfillset(&set), 0);
    EXPECT_EQ("sigfillset_extra_0700", sigaddset(&set, 9), 0);
    for (sig = 1; sig <= 31; sig++) {
        EXPECT_EQ("sigfillset_extra_0700", sigismember(&set, sig), 1);
    }
    for (sig = 35; sig <= 64; sig++) {
        EXPECT_EQ("sigfillset_extra_0700", sigismember(&set, sig), 1);
    }
}

/**
 * @tc.name      : sigfillset_extra_0800
 * @tc.desc      : Verify sigemptyset clears every bit that sigfillset previously set.
 * @tc.level     : Level 1
 */
void sigfillset_extra_0800(void)
{
    sigset_t set;
    int sig;

    EXPECT_EQ("sigfillset_extra_0800", sigemptyset(&set), 0);
    EXPECT_EQ("sigfillset_extra_0800", sigfillset(&set), 0);
    EXPECT_EQ("sigfillset_extra_0800", sigemptyset(&set), 0);
    for (sig = 1; sig <= 64; sig++) {
        EXPECT_EQ("sigfillset_extra_0800", sigismember(&set, sig), 0);
    }
}

/**
 * @tc.name      : sigfillset_extra_0900
 * @tc.desc      : Verify successful set operations leave errno untouched.
 * @tc.level     : Level 2
 */
void sigfillset_extra_0900(void)
{
    sigset_t set;

    errno = 0;
    EXPECT_EQ("sigfillset_extra_0900", sigemptyset(&set), 0);
    EXPECT_EQ("sigfillset_extra_0900", sigfillset(&set), 0);
    EXPECT_EQ("sigfillset_extra_0900", sigemptyset(&set), 0);
    EXPECT_EQ("sigfillset_extra_0900", sigaddset(&set, 5), 0);
    EXPECT_EQ("sigfillset_extra_0900", sigdelset(&set, 5), 0);
    EXPECT_EQ("sigfillset_extra_0900", errno, 0);
}

int main(void)
{
    sigfillset_extra_0100();
    sigfillset_extra_0200();
    sigfillset_extra_0300();
    sigfillset_extra_0400();
    sigfillset_extra_0500();
    sigfillset_extra_0600();
    sigfillset_extra_0700();
    sigfillset_extra_0800();
    sigfillset_extra_0900();

    return t_status;
}
