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

#include <signal.h>

#include "functionalext.h"

/**
 * @tc.name      : sigismember_0100
 * @tc.desc      : Verify sigismember returns 0 for any signal after sigemptyset.
 * @tc.level     : Level 0
 */
void sigismember_0100(void)
{
    sigset_t set;

    EXPECT_EQ("sigismember_0100", sigemptyset(&set), 0);
    EXPECT_EQ("sigismember_0100", sigismember(&set, SIGUSR1), 0);
    EXPECT_EQ("sigismember_0100", sigismember(&set, SIGSEGV), 0);
    EXPECT_EQ("sigismember_0100", sigismember(&set, SIGKILL), 0);
    EXPECT_EQ("sigismember_0100", sigismember(&set, SIGTERM), 0);
}

/**
 * @tc.name      : sigismember_0200
 * @tc.desc      : Verify sigismember returns 1 only for the signal added by sigaddset.
 * @tc.level     : Level 0
 */
void sigismember_0200(void)
{
    sigset_t set;

    EXPECT_EQ("sigismember_0200", sigemptyset(&set), 0);
    EXPECT_EQ("sigismember_0200", sigaddset(&set, SIGUSR1), 0);
    EXPECT_EQ("sigismember_0200", sigismember(&set, SIGUSR1), 1);
    EXPECT_EQ("sigismember_0200", sigismember(&set, SIGUSR2), 0);
    EXPECT_EQ("sigismember_0200", sigismember(&set, SIGSEGV), 0);
}

/**
 * @tc.name      : sigismember_0300
 * @tc.desc      : Verify sigismember returns 1 for every signal added by multiple sigaddset calls.
 * @tc.level     : Level 0
 */
void sigismember_0300(void)
{
    sigset_t set;

    EXPECT_EQ("sigismember_0300", sigemptyset(&set), 0);
    EXPECT_EQ("sigismember_0300", sigaddset(&set, SIGUSR1), 0);
    EXPECT_EQ("sigismember_0300", sigaddset(&set, SIGSEGV), 0);
    EXPECT_EQ("sigismember_0300", sigaddset(&set, SIGALRM), 0);
    EXPECT_EQ("sigismember_0300", sigismember(&set, SIGUSR1), 1);
    EXPECT_EQ("sigismember_0300", sigismember(&set, SIGSEGV), 1);
    EXPECT_EQ("sigismember_0300", sigismember(&set, SIGALRM), 1);
}

/**
 * @tc.name      : sigismember_0400
 * @tc.desc      : Verify sigismember returns 0 for out-of-range signal numbers (0, _NSIG and above).
 * @tc.level     : Level 2
 */
void sigismember_0400(void)
{
    sigset_t set;

    EXPECT_EQ("sigismember_0400", sigemptyset(&set), 0);
    EXPECT_EQ("sigismember_0400", sigaddset(&set, SIGUSR1), 0);
    EXPECT_EQ("sigismember_0400", sigismember(&set, 0), 0);
    EXPECT_EQ("sigismember_0400", sigismember(&set, _NSIG), 0);
    EXPECT_EQ("sigismember_0400", sigismember(&set, _NSIG + 1), 0);
}

int main(void)
{
    sigismember_0100();
    sigismember_0200();
    sigismember_0300();
    sigismember_0400();

    return t_status;
}
