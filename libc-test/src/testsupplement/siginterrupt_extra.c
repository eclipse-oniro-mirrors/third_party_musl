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
#include <stddef.h>
#include <string.h>

#include "functionalext.h"

static void dummy_handler(int sig)
{
    (void)sig;
}

static int install_restart(int sig)
{
    struct sigaction sa;

    memset(&sa, 0, sizeof(sa));
    sa.sa_handler = dummy_handler;
    sa.sa_flags = SA_RESTART;
    sigemptyset(&sa.sa_mask);
    return sigaction(sig, &sa, NULL);
}

/**
 * @tc.name      : siginterrupt_extra_0100
 * @tc.desc      : Verify siginterrupt clears SA_RESTART while keeping the installed handler.
 * @tc.level     : Level 0
 */
void siginterrupt_extra_0100(void)
{
    struct sigaction old;

    EXPECT_EQ("siginterrupt_extra_0100", install_restart(SIGUSR1), 0);
    EXPECT_EQ("siginterrupt_extra_0100", siginterrupt(SIGUSR1, 1), 0);
    EXPECT_EQ("siginterrupt_extra_0100", sigaction(SIGUSR1, NULL, &old), 0);
    EXPECT_TRUE("siginterrupt_extra_0100", (old.sa_flags & SA_RESTART) == 0);
    EXPECT_PTREQ("siginterrupt_extra_0100", old.sa_handler, dummy_handler);
}

/**
 * @tc.name      : siginterrupt_extra_0200
 * @tc.desc      : Verify siginterrupt with a zero flag sets SA_RESTART again.
 * @tc.level     : Level 0
 */
void siginterrupt_extra_0200(void)
{
    struct sigaction old;

    EXPECT_EQ("siginterrupt_extra_0200", install_restart(SIGUSR2), 0);
    EXPECT_EQ("siginterrupt_extra_0200", siginterrupt(SIGUSR2, 1), 0);
    EXPECT_EQ("siginterrupt_extra_0200", siginterrupt(SIGUSR2, 0), 0);
    EXPECT_EQ("siginterrupt_extra_0200", sigaction(SIGUSR2, NULL, &old), 0);
    EXPECT_TRUE("siginterrupt_extra_0200", (old.sa_flags & SA_RESTART) != 0);
    EXPECT_PTREQ("siginterrupt_extra_0200", old.sa_handler, dummy_handler);
}

/**
 * @tc.name      : siginterrupt_extra_0300
 * @tc.desc      : Verify siginterrupt clears SA_RESTART across a matrix of catchable signals.
 * @tc.level     : Level 0
 */
void siginterrupt_extra_0300(void)
{
    static const int sigs[] = {SIGUSR1, SIGUSR2, SIGHUP, SIGTERM, SIGCHLD};
    struct sigaction saved;
    struct sigaction old;
    size_t i;

    for (i = 0; i < sizeof(sigs) / sizeof(sigs[0]); i++) {
        int sig = sigs[i];

        EXPECT_EQ("siginterrupt_extra_0300", sigaction(sig, NULL, &saved), 0);
        EXPECT_EQ("siginterrupt_extra_0300", install_restart(sig), 0);
        EXPECT_EQ("siginterrupt_extra_0300", siginterrupt(sig, 1), 0);
        EXPECT_EQ("siginterrupt_extra_0300", sigaction(sig, NULL, &old), 0);
        EXPECT_TRUE("siginterrupt_extra_0300", (old.sa_flags & SA_RESTART) == 0);
        EXPECT_PTREQ("siginterrupt_extra_0300", old.sa_handler, dummy_handler);
        EXPECT_EQ("siginterrupt_extra_0300", sigaction(sig, &saved, NULL), 0);
    }
}

/**
 * @tc.name      : siginterrupt_extra_0400
 * @tc.desc      : Verify the handler survives repeated flag flips in both directions.
 * @tc.level     : Level 1
 */
void siginterrupt_extra_0400(void)
{
    struct sigaction old;

    EXPECT_EQ("siginterrupt_extra_0400", install_restart(SIGUSR1), 0);
    EXPECT_EQ("siginterrupt_extra_0400", siginterrupt(SIGUSR1, 1), 0);
    EXPECT_EQ("siginterrupt_extra_0400", siginterrupt(SIGUSR1, 0), 0);
    EXPECT_EQ("siginterrupt_extra_0400", siginterrupt(SIGUSR1, 1), 0);
    EXPECT_EQ("siginterrupt_extra_0400", sigaction(SIGUSR1, NULL, &old), 0);
    EXPECT_TRUE("siginterrupt_extra_0400", (old.sa_flags & SA_RESTART) == 0);
    EXPECT_PTREQ("siginterrupt_extra_0400", old.sa_handler, dummy_handler);
}

/**
 * @tc.name      : siginterrupt_extra_0500
 * @tc.desc      : Verify siginterrupt rejects out of range signal numbers with EINVAL.
 * @tc.level     : Level 0
 */
void siginterrupt_extra_0500(void)
{
    static const int bad[] = {0, 32, 33, 34, 65, 100, -1};
    size_t i;

    for (i = 0; i < sizeof(bad) / sizeof(bad[0]); i++) {
        errno = 0;
        EXPECT_EQ("siginterrupt_extra_0500", siginterrupt(bad[i], 1), -1);
        EXPECT_EQ("siginterrupt_extra_0500", errno, EINVAL);
    }
}

/**
 * @tc.name      : siginterrupt_extra_0600
 * @tc.desc      : Verify the original disposition can be restored after flag changes.
 * @tc.level     : Level 1
 */
void siginterrupt_extra_0600(void)
{
    struct sigaction saved;
    struct sigaction restored;

    EXPECT_EQ("siginterrupt_extra_0600", sigaction(SIGUSR2, NULL, &saved), 0);
    EXPECT_EQ("siginterrupt_extra_0600", install_restart(SIGUSR2), 0);
    EXPECT_EQ("siginterrupt_extra_0600", siginterrupt(SIGUSR2, 1), 0);
    EXPECT_EQ("siginterrupt_extra_0600", sigaction(SIGUSR2, &saved, NULL), 0);
    EXPECT_EQ("siginterrupt_extra_0600", sigaction(SIGUSR2, NULL, &restored), 0);
    EXPECT_PTREQ("siginterrupt_extra_0600", restored.sa_handler, saved.sa_handler);
    EXPECT_TRUE("siginterrupt_extra_0600",
        (restored.sa_flags & SA_RESTART) == (saved.sa_flags & SA_RESTART));
}

/**
 * @tc.name      : siginterrupt_extra_0700
 * @tc.desc      : Verify any nonzero flag value clears SA_RESTART like the value one.
 * @tc.level     : Level 1
 */
void siginterrupt_extra_0700(void)
{
    struct sigaction old;

    EXPECT_EQ("siginterrupt_extra_0700", install_restart(SIGTERM), 0);
    EXPECT_EQ("siginterrupt_extra_0700", siginterrupt(SIGTERM, 2), 0);
    EXPECT_EQ("siginterrupt_extra_0700", sigaction(SIGTERM, NULL, &old), 0);
    EXPECT_TRUE("siginterrupt_extra_0700", (old.sa_flags & SA_RESTART) == 0);
    EXPECT_PTREQ("siginterrupt_extra_0700", old.sa_handler, dummy_handler);
}

/**
 * @tc.name      : siginterrupt_extra_0800
 * @tc.desc      : Verify siginterrupt keeps returning success across repeated toggles.
 * @tc.level     : Level 1
 */
void siginterrupt_extra_0800(void)
{
    int i;

    EXPECT_EQ("siginterrupt_extra_0800", install_restart(SIGHUP), 0);
    for (i = 0; i < 3; i++) {
        EXPECT_EQ("siginterrupt_extra_0800", siginterrupt(SIGHUP, 1), 0);
        EXPECT_EQ("siginterrupt_extra_0800", siginterrupt(SIGHUP, 0), 0);
    }
}

/**
 * @tc.name      : siginterrupt_extra_0900
 * @tc.desc      : Verify siginterrupt leaves a default disposition handler untouched.
 * @tc.level     : Level 1
 */
void siginterrupt_extra_0900(void)
{
    struct sigaction def;
    struct sigaction old;

    memset(&def, 0, sizeof(def));
    def.sa_handler = SIG_DFL;
    sigemptyset(&def.sa_mask);
    EXPECT_EQ("siginterrupt_extra_0900", sigaction(SIGUSR1, &def, NULL), 0);
    EXPECT_EQ("siginterrupt_extra_0900", siginterrupt(SIGUSR1, 1), 0);
    EXPECT_EQ("siginterrupt_extra_0900", sigaction(SIGUSR1, NULL, &old), 0);
    EXPECT_PTREQ("siginterrupt_extra_0900", old.sa_handler, SIG_DFL);
    EXPECT_TRUE("siginterrupt_extra_0900", (old.sa_flags & SA_RESTART) == 0);
}

int main(void)
{
    siginterrupt_extra_0100();
    siginterrupt_extra_0200();
    siginterrupt_extra_0300();
    siginterrupt_extra_0400();
    siginterrupt_extra_0500();
    siginterrupt_extra_0600();
    siginterrupt_extra_0700();
    siginterrupt_extra_0800();
    siginterrupt_extra_0900();

    return t_status;
}
