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
 * @tc.name      : sigaddset_0100
 * @tc.desc      : Verify sigaddset adds a regular signal to an empty set and sigismember reports it.
 * @tc.level     : Level 0
 */
void sigaddset_0100(void)
{
    sigset_t set;

    EXPECT_EQ("sigaddset_0100", sigemptyset(&set), 0);
    EXPECT_EQ("sigaddset_0100", sigaddset(&set, SIGUSR1), 0);
    EXPECT_EQ("sigaddset_0100", sigismember(&set, SIGUSR1), 1);
}

/**
 * @tc.name      : sigaddset_0200
 * @tc.desc      : Verify multiple signals added to the same set coexist.
 * @tc.level     : Level 0
 */
void sigaddset_0200(void)
{
    sigset_t set;

    EXPECT_EQ("sigaddset_0200", sigemptyset(&set), 0);
    EXPECT_EQ("sigaddset_0200", sigaddset(&set, SIGUSR1), 0);
    EXPECT_EQ("sigaddset_0200", sigaddset(&set, SIGUSR2), 0);
    EXPECT_EQ("sigaddset_0200", sigaddset(&set, SIGTERM), 0);
    EXPECT_EQ("sigaddset_0200", sigaddset(&set, SIGCHLD), 0);
    EXPECT_EQ("sigaddset_0200", sigismember(&set, SIGUSR1), 1);
    EXPECT_EQ("sigaddset_0200", sigismember(&set, SIGUSR2), 1);
    EXPECT_EQ("sigaddset_0200", sigismember(&set, SIGTERM), 1);
    EXPECT_EQ("sigaddset_0200", sigismember(&set, SIGCHLD), 1);
    EXPECT_EQ("sigaddset_0200", sigismember(&set, SIGHUP), 0);
}

/**
 * @tc.name      : sigaddset_0300
 * @tc.desc      : Verify sigaddset accepts the valid signal range boundaries (1, 2, 31 and realtime signals).
 * @tc.level     : Level 1
 */
void sigaddset_0300(void)
{
    sigset_t set;
    const int valid[] = {1, 2, 31, 35, 64};
    size_t i;

    EXPECT_EQ("sigaddset_0300", sigemptyset(&set), 0);
    for (i = 0; i < sizeof(valid) / sizeof(valid[0]); i++) {
        EXPECT_EQ("sigaddset_0300", sigaddset(&set, valid[i]), 0);
        EXPECT_EQ("sigaddset_0300", sigismember(&set, valid[i]), 1);
    }
}

/**
 * @tc.name      : sigaddset_0400
 * @tc.desc      : Verify sigaddset rejects invalid signal numbers with -1 and errno EINVAL.
 * @tc.level     : Level 2
 */
void sigaddset_0400(void)
{
    sigset_t set;
    const int invalid[] = {0, 32, 33, 34, 65, -1};
    size_t i;

    EXPECT_EQ("sigaddset_0400", sigemptyset(&set), 0);
    for (i = 0; i < sizeof(invalid) / sizeof(invalid[0]); i++) {
        errno = 0;
        EXPECT_EQ("sigaddset_0400", sigaddset(&set, invalid[i]), -1);
        EXPECT_EQ("sigaddset_0400", errno, EINVAL);
    }
}

/**
 * @tc.name      : sigaddset_0500
 * @tc.desc      : Verify adding an already present signal keeps returning 0 and the membership unchanged.
 * @tc.level     : Level 1
 */
void sigaddset_0500(void)
{
    sigset_t set;

    EXPECT_EQ("sigaddset_0500", sigemptyset(&set), 0);
    EXPECT_EQ("sigaddset_0500", sigaddset(&set, SIGUSR1), 0);
    EXPECT_EQ("sigaddset_0500", sigaddset(&set, SIGUSR1), 0);
    EXPECT_EQ("sigaddset_0500", sigismember(&set, SIGUSR1), 1);
}

int main(void)
{
    sigaddset_0100();
    sigaddset_0200();
    sigaddset_0300();
    sigaddset_0400();
    sigaddset_0500();

    return t_status;
}
