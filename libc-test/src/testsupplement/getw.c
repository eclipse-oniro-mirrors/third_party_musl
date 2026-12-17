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

#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

#include "functionalext.h"

/**
 * @tc.name      : getw_0100
 * @tc.desc      : Verify getw reads back the integers written by putw in the same order.
 * @tc.level     : Level 0
 */
void getw_0100(void)
{
    const char *path = "getw_t.tmp";
    FILE *fp = fopen(path, "w+");

    EXPECT_PTRNE("getw_0100", fp, NULL);
    if (fp == NULL) {
        return;
    }
    EXPECT_EQ("getw_0100", putw(42, fp), 0);
    EXPECT_EQ("getw_0100", putw(-7, fp), 0);
    EXPECT_EQ("getw_0100", putw(0, fp), 0);
    rewind(fp);
    EXPECT_EQ("getw_0100", getw(fp), 42);
    EXPECT_EQ("getw_0100", getw(fp), -7);
    EXPECT_EQ("getw_0100", getw(fp), 0);
    fclose(fp);
    unlink(path);
}

/**
 * @tc.name      : getw_0200
 * @tc.desc      : Verify getw returns EOF on a stream with no data.
 * @tc.level     : Level 1
 */
void getw_0200(void)
{
    const char *path = "getw_t.tmp";
    FILE *fp = fopen(path, "w+");

    EXPECT_PTRNE("getw_0200", fp, NULL);
    if (fp == NULL) {
        return;
    }
    EXPECT_EQ("getw_0200", getw(fp), EOF);
    fclose(fp);
    unlink(path);
}

/**
 * @tc.name      : getw_0300
 * @tc.desc      : Verify getw aborts when the stream pointer is NULL.
 * @tc.level     : Level 2
 */
void getw_0300(void)
{
    pid_t pid = fork();
    int status = 0;

    if (pid == 0) {
        getw(NULL);
        _exit(0);
    }
    EXPECT_EQ("getw_0300", waitpid(pid, &status, 0), pid);
    EXPECT_TRUE("getw_0300", WIFSIGNALED(status));
    EXPECT_EQ("getw_0300", WTERMSIG(status), SIGABRT);
}

int main(void)
{
    getw_0100();
    getw_0200();
    getw_0300();

    return t_status;
}
