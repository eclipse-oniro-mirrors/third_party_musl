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
 * @tc.name      : siginterrupt_0100
 * @tc.desc      : Verify siginterrupt clears and sets SA_RESTART and the original disposition is restored.
 * @tc.level     : Level 0
 */
void siginterrupt_0100(void)
{
    struct sigaction old;
    struct sigaction cur;

    EXPECT_EQ("siginterrupt_0100", sigaction(SIGUSR1, NULL, &old), 0);
    EXPECT_EQ("siginterrupt_0100", siginterrupt(SIGUSR1, 1), 0);
    EXPECT_EQ("siginterrupt_0100", sigaction(SIGUSR1, NULL, &cur), 0);
    EXPECT_EQ("siginterrupt_0100", (cur.sa_flags & SA_RESTART) != 0, 0);
    EXPECT_EQ("siginterrupt_0100", siginterrupt(SIGUSR1, 0), 0);
    EXPECT_EQ("siginterrupt_0100", sigaction(SIGUSR1, NULL, &cur), 0);
    EXPECT_NE("siginterrupt_0100", cur.sa_flags & SA_RESTART, 0);
    EXPECT_EQ("siginterrupt_0100", sigaction(SIGUSR1, &old, NULL), 0);
}

/**
 * @tc.name      : siginterrupt_0200
 * @tc.desc      : Verify siginterrupt rejects invalid signal numbers with -1 and errno EINVAL.
 * @tc.level     : Level 2
 */
void siginterrupt_0200(void)
{
    const int invalid[] = {0, 32, 33, 34, 65, -1};
    size_t i;

    for (i = 0; i < sizeof(invalid) / sizeof(invalid[0]); i++) {
        errno = 0;
        EXPECT_EQ("siginterrupt_0200", siginterrupt(invalid[i], 1), -1);
        EXPECT_EQ("siginterrupt_0200", errno, EINVAL);
    }
}

int main(void)
{
    siginterrupt_0100();
    siginterrupt_0200();

    return t_status;
}
