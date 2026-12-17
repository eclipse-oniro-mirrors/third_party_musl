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
#include <errno.h>

#include "functionalext.h"

/**
 * @tc.name      : sigdelset_0100
 * @tc.desc      : Verify sigdelset removes one signal from a full set while other members survive.
 * @tc.level     : Level 0
 */
void sigdelset_0100(void)
{
    sigset_t set;

    EXPECT_EQ("sigdelset_0100", sigfillset(&set), 0);
    EXPECT_EQ("sigdelset_0100", sigdelset(&set, SIGUSR1), 0);
    EXPECT_EQ("sigdelset_0100", sigismember(&set, SIGUSR1), 0);
    EXPECT_EQ("sigdelset_0100", sigismember(&set, SIGUSR2), 1);
    EXPECT_EQ("sigdelset_0100", sigismember(&set, SIGTERM), 1);
}

/**
 * @tc.name      : sigdelset_0200
 * @tc.desc      : Verify sigdelset on a signal that is not a member returns 0 and leaves the set empty.
 * @tc.level     : Level 1
 */
void sigdelset_0200(void)
{
    sigset_t set;

    EXPECT_EQ("sigdelset_0200", sigemptyset(&set), 0);
    EXPECT_EQ("sigdelset_0200", sigdelset(&set, SIGUSR1), 0);
    EXPECT_EQ("sigdelset_0200", sigismember(&set, SIGUSR1), 0);
}

/**
 * @tc.name      : sigdelset_0300
 * @tc.desc      : Verify deleting several boundary signals from a full set leaves unrelated members intact.
 * @tc.level     : Level 1
 */
void sigdelset_0300(void)
{
    sigset_t set;
    const int removed[] = {1, 31, 35, 64};
    size_t i;

    EXPECT_EQ("sigdelset_0300", sigfillset(&set), 0);
    for (i = 0; i < sizeof(removed) / sizeof(removed[0]); i++) {
        EXPECT_EQ("sigdelset_0300", sigdelset(&set, removed[i]), 0);
        EXPECT_EQ("sigdelset_0300", sigismember(&set, removed[i]), 0);
    }
    EXPECT_EQ("sigdelset_0300", sigismember(&set, SIGUSR2), 1);
    EXPECT_EQ("sigdelset_0300", sigismember(&set, SIGTERM), 1);
    EXPECT_EQ("sigdelset_0300", sigismember(&set, SIGCHLD), 1);
}

/**
 * @tc.name      : sigdelset_0400
 * @tc.desc      : Verify sigdelset rejects invalid signal numbers with -1 and errno EINVAL.
 * @tc.level     : Level 2
 */
void sigdelset_0400(void)
{
    sigset_t set;
    const int invalid[] = {0, 32, 33, 34, 65, -1};
    size_t i;

    EXPECT_EQ("sigdelset_0400", sigfillset(&set), 0);
    for (i = 0; i < sizeof(invalid) / sizeof(invalid[0]); i++) {
        errno = 0;
        EXPECT_EQ("sigdelset_0400", sigdelset(&set, invalid[i]), -1);
        EXPECT_EQ("sigdelset_0400", errno, EINVAL);
    }
}

int main(void)
{
    sigdelset_0100();
    sigdelset_0200();
    sigdelset_0300();
    sigdelset_0400();

    return t_status;
}
