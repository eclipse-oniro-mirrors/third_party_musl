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

#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <sys/wait.h>

#include "functionalext.h"

/**
 * @tc.name      : abort_0100
 * @tc.desc      : Verify a child process calling abort terminates with SIGABRT.
 * @tc.level     : Level 0
 */
void abort_0100(void)
{
    pid_t pid = fork();
    int status = 0;

    if (pid == 0) {
        abort();
        _exit(0);
    }
    EXPECT_EQ("abort_0100", waitpid(pid, &status, 0), pid);
    EXPECT_TRUE("abort_0100", WIFSIGNALED(status));
    EXPECT_EQ("abort_0100", WTERMSIG(status), SIGABRT);
}

/**
 * @tc.name      : abort_0200
 * @tc.desc      : Verify abort still terminates with SIGABRT after SIGABRT is ignored.
 * @tc.level     : Level 1
 */
void abort_0200(void)
{
    pid_t pid = fork();
    int status = 0;

    if (pid == 0) {
        signal(SIGABRT, SIG_IGN);
        abort();
        _exit(0);
    }
    EXPECT_EQ("abort_0200", waitpid(pid, &status, 0), pid);
    EXPECT_TRUE("abort_0200", WIFSIGNALED(status));
    EXPECT_EQ("abort_0200", WTERMSIG(status), SIGABRT);
}

/**
 * @tc.name      : abort_0300
 * @tc.desc      : Verify abort still terminates with SIGABRT when SIGABRT is blocked.
 * @tc.level     : Level 1
 */
void abort_0300(void)
{
    pid_t pid = fork();
    int status = 0;
    sigset_t set;

    if (pid == 0) {
        sigemptyset(&set);
        sigaddset(&set, SIGABRT);
        sigprocmask(SIG_BLOCK, &set, NULL);
        abort();
        _exit(0);
    }
    EXPECT_EQ("abort_0300", waitpid(pid, &status, 0), pid);
    EXPECT_TRUE("abort_0300", WIFSIGNALED(status));
    EXPECT_EQ("abort_0300", WTERMSIG(status), SIGABRT);
}

int main(void)
{
    abort_0100();
    abort_0200();
    abort_0300();

    return t_status;
}
