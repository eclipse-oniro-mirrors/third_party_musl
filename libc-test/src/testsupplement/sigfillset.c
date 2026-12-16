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
 * @tc.name      : sigfillset_0100
 * @tc.desc      : Verify sigfillset returns 0 on success.
 * @tc.level     : Level 0
 */
void sigfillset_0100(void)
{
    sigset_t set;

    EXPECT_EQ("sigfillset_0100", sigfillset(&set), 0);
}

/**
 * @tc.name      : sigfillset_0200
 * @tc.desc      : Verify all application-visible signals are members after sigfillset (32 and 33 are reserved for internal use).
 * @tc.level     : Level 0
 */
void sigfillset_0200(void)
{
    sigset_t set;
    int sig;

    EXPECT_EQ("sigfillset_0200", sigfillset(&set), 0);
    for (sig = 1; sig < _NSIG; sig++) {
        if (sig == 32 || sig == 33) {
            continue;
        }
        EXPECT_EQ("sigfillset_0200", sigismember(&set, sig), 1);
    }
}

/**
 * @tc.name      : sigfillset_0300
 * @tc.desc      : Verify sigemptyset clears a previously filled set as a cross check.
 * @tc.level     : Level 1
 */
void sigfillset_0300(void)
{
    sigset_t set;

    EXPECT_EQ("sigfillset_0300", sigfillset(&set), 0);
    EXPECT_EQ("sigfillset_0300", sigemptyset(&set), 0);
    EXPECT_EQ("sigfillset_0300", sigismember(&set, SIGUSR1), 0);
    EXPECT_EQ("sigfillset_0300", sigismember(&set, SIGSEGV), 0);
    EXPECT_EQ("sigfillset_0300", sigismember(&set, SIGTERM), 0);
}

int main(void)
{
    sigfillset_0100();
    sigfillset_0200();
    sigfillset_0300();

    return t_status;
}
