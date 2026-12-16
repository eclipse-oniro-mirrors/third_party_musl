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
#include <errno.h>
#include <unistd.h>

#include "functionalext.h"

/**
 * @tc.name      : fileno_0100
 * @tc.desc      : Verify fileno returns 0, 1 and 2 for stdin, stdout and stderr.
 * @tc.level     : Level 0
 */
void fileno_0100(void)
{
    EXPECT_EQ("fileno_0100", fileno(stdin), 0);
    EXPECT_EQ("fileno_0100", fileno(stdout), 1);
    EXPECT_EQ("fileno_0100", fileno(stderr), 2);
}

/**
 * @tc.name      : fileno_0200
 * @tc.desc      : Verify fileno returns a new usable descriptor for a file opened by fopen.
 * @tc.level     : Level 0
 */
void fileno_0200(void)
{
    const char *path = "fileno_t.tmp";
    FILE *fp = fopen(path, "w");
    int fd;

    EXPECT_PTRNE("fileno_0200", fp, NULL);
    if (fp == NULL) {
        return;
    }
    fd = fileno(fp);
    EXPECT_GT("fileno_0200", fd, 2);
    EXPECT_EQ("fileno_0200", write(fd, "x", 1), 1);
    fclose(fp);
    unlink(path);
}

/**
 * @tc.name      : fileno_0300
 * @tc.desc      : Verify fileno returns -1 with errno EBADF for a memory stream that holds no descriptor.
 * @tc.level     : Level 2
 */
void fileno_0300(void)
{
    char buf[32];
    FILE *fp = fmemopen(buf, sizeof(buf), "w+");

    EXPECT_PTRNE("fileno_0300", fp, NULL);
    if (fp == NULL) {
        return;
    }
    errno = 0;
    EXPECT_EQ("fileno_0300", fileno(fp), -1);
    EXPECT_EQ("fileno_0300", errno, EBADF);
    fclose(fp);
}

int main(void)
{
    fileno_0100();
    fileno_0200();
    fileno_0300();

    return t_status;
}
