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
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

#include "functionalext.h"

static void returning_handler(int sig)
{
    (void)sig;
}

static void exiting_handler(int sig)
{
    (void)sig;
    _exit(42);
}

static void printing_handler(int sig)
{
    (void)sig;
    fprintf(stderr, "handler entered\n");
}

/**
 * @tc.name      : abort_extra_0100
 * @tc.desc      : Verify abort raises SIGABRT under the default disposition.
 * @tc.level     : Level 0
 */
void abort_extra_0100(void)
{
    pid_t pid = fork();
    int st = 0;

    if (pid == 0) {
        abort();
    }
    EXPECT_NE("abort_extra_0100", waitpid(pid, &st, 0), -1);
    EXPECT_TRUE("abort_extra_0100", WIFSIGNALED(st));
    EXPECT_EQ("abort_extra_0100", WTERMSIG(st), SIGABRT);
}

/**
 * @tc.name      : abort_extra_0200
 * @tc.desc      : Verify abort still terminates after a handler returns.
 * @tc.level     : Level 0
 */
void abort_extra_0200(void)
{
    pid_t pid = fork();
    struct sigaction sa;
    int st = 0;

    if (pid == 0) {
        memset(&sa, 0, sizeof(sa));
        sa.sa_handler = returning_handler;
        sigemptyset(&sa.sa_mask);
        sigaction(SIGABRT, &sa, NULL);
        abort();
    }
    EXPECT_NE("abort_extra_0200", waitpid(pid, &st, 0), -1);
    EXPECT_TRUE("abort_extra_0200", WIFSIGNALED(st));
    EXPECT_EQ("abort_extra_0200", WTERMSIG(st), SIGABRT);
}

/**
 * @tc.name      : abort_extra_0300
 * @tc.desc      : Verify abort overrides SIG_IGN and still dies from SIGABRT.
 * @tc.level     : Level 0
 */
void abort_extra_0300(void)
{
    pid_t pid = fork();
    struct sigaction sa;
    int st = 0;

    if (pid == 0) {
        memset(&sa, 0, sizeof(sa));
        sa.sa_handler = SIG_IGN;
        sigemptyset(&sa.sa_mask);
        sigaction(SIGABRT, &sa, NULL);
        abort();
    }
    EXPECT_NE("abort_extra_0300", waitpid(pid, &st, 0), -1);
    EXPECT_TRUE("abort_extra_0300", WIFSIGNALED(st));
    EXPECT_EQ("abort_extra_0300", WTERMSIG(st), SIGABRT);
}

/**
 * @tc.name      : abort_extra_0400
 * @tc.desc      : Verify abort unblocks a blocked SIGABRT and terminates.
 * @tc.level     : Level 0
 */
void abort_extra_0400(void)
{
    pid_t pid = fork();
    sigset_t set;
    int st = 0;

    if (pid == 0) {
        sigemptyset(&set);
        sigaddset(&set, SIGABRT);
        sigprocmask(SIG_BLOCK, &set, NULL);
        abort();
    }
    EXPECT_NE("abort_extra_0400", waitpid(pid, &st, 0), -1);
    EXPECT_TRUE("abort_extra_0400", WIFSIGNALED(st));
    EXPECT_EQ("abort_extra_0400", WTERMSIG(st), SIGABRT);
}

/**
 * @tc.name      : abort_extra_0500
 * @tc.desc      : Verify abort first delivers SIGABRT to the installed handler.
 * @tc.level     : Level 1
 */
void abort_extra_0500(void)
{
    pid_t pid = fork();
    struct sigaction sa;
    int st = 0;

    if (pid == 0) {
        memset(&sa, 0, sizeof(sa));
        sa.sa_handler = exiting_handler;
        sigemptyset(&sa.sa_mask);
        sigaction(SIGABRT, &sa, NULL);
        abort();
    }
    EXPECT_NE("abort_extra_0500", waitpid(pid, &st, 0), -1);
    EXPECT_TRUE("abort_extra_0500", WIFEXITED(st));
    EXPECT_EQ("abort_extra_0500", WEXITSTATUS(st), 42);
}

/**
 * @tc.name      : abort_extra_0600
 * @tc.desc      : Verify a handler that prints and returns cannot stop abort.
 * @tc.level     : Level 1
 */
void abort_extra_0600(void)
{
    pid_t pid = fork();
    struct sigaction sa;
    int st = 0;

    if (pid == 0) {
        memset(&sa, 0, sizeof(sa));
        sa.sa_handler = printing_handler;
        sigemptyset(&sa.sa_mask);
        sigaction(SIGABRT, &sa, NULL);
        abort();
    }
    EXPECT_NE("abort_extra_0600", waitpid(pid, &st, 0), -1);
    EXPECT_TRUE("abort_extra_0600", WIFSIGNALED(st));
    EXPECT_EQ("abort_extra_0600", WTERMSIG(st), SIGABRT);
}

/**
 * @tc.name      : abort_extra_0700
 * @tc.desc      : Verify several aborting children all report the same signal.
 * @tc.level     : Level 1
 */
void abort_extra_0700(void)
{
    int i;

    for (i = 0; i < 3; i++) {
        pid_t pid = fork();
        int st = 0;

        if (pid == 0) {
            abort();
        }
        EXPECT_NE("abort_extra_0700", waitpid(pid, &st, 0), -1);
        EXPECT_TRUE("abort_extra_0700", WIFSIGNALED(st));
        EXPECT_EQ("abort_extra_0700", WTERMSIG(st), SIGABRT);
    }
}

/**
 * @tc.name      : abort_extra_0800
 * @tc.desc      : Verify the parent process survives a child that aborts.
 * @tc.level     : Level 1
 */
void abort_extra_0800(void)
{
    pid_t before = getpid();
    pid_t pid = fork();
    int st = 0;

    if (pid == 0) {
        abort();
    }
    EXPECT_NE("abort_extra_0800", waitpid(pid, &st, 0), -1);
    EXPECT_TRUE("abort_extra_0800", WIFSIGNALED(st));
    EXPECT_EQ("abort_extra_0800", getpid(), before);
}

/**
 * @tc.name      : abort_extra_0900
 * @tc.desc      : Verify abort raises SIGABRT rather than any other handled signal.
 * @tc.level     : Level 1
 */
void abort_extra_0900(void)
{
    pid_t pid = fork();
    struct sigaction sa;
    int st = 0;

    if (pid == 0) {
        memset(&sa, 0, sizeof(sa));
        sa.sa_handler = returning_handler;
        sigemptyset(&sa.sa_mask);
        sigaction(SIGINT, &sa, NULL);
        abort();
    }
    EXPECT_NE("abort_extra_0900", waitpid(pid, &st, 0), -1);
    EXPECT_TRUE("abort_extra_0900", WIFSIGNALED(st));
    EXPECT_EQ("abort_extra_0900", WTERMSIG(st), SIGABRT);
}

/**
 * @tc.name      : abort_extra_1000
 * @tc.desc      : Verify abort terminates when SIGABRT is both handled and blocked.
 * @tc.level     : Level 1
 */
void abort_extra_1000(void)
{
    pid_t pid = fork();
    struct sigaction sa;
    sigset_t set;
    int st = 0;

    if (pid == 0) {
        memset(&sa, 0, sizeof(sa));
        sa.sa_handler = returning_handler;
        sigemptyset(&sa.sa_mask);
        sigaction(SIGABRT, &sa, NULL);
        sigemptyset(&set);
        sigaddset(&set, SIGABRT);
        sigprocmask(SIG_BLOCK, &set, NULL);
        abort();
    }
    EXPECT_NE("abort_extra_1000", waitpid(pid, &st, 0), -1);
    EXPECT_TRUE("abort_extra_1000", WIFSIGNALED(st));
    EXPECT_EQ("abort_extra_1000", WTERMSIG(st), SIGABRT);
}

int main(void)
{
    abort_extra_0100();
    abort_extra_0200();
    abort_extra_0300();
    abort_extra_0400();
    abort_extra_0500();
    abort_extra_0600();
    abort_extra_0700();
    abort_extra_0800();
    abort_extra_0900();
    abort_extra_1000();

    return t_status;
}
