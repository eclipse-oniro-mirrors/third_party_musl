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
#include <fcntl.h>

#include "functionalext.h"

static void capture_perror(const char *msg, int err, char *out, size_t cap)
{
    const char *path = "perror_t.tmp";
    int origin = dup(STDERR_FILENO);
    FILE *fp;

    out[0] = '\0';
    fflush(stderr);
    close(STDERR_FILENO);
    open(path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    errno = err;
    perror(msg);
    fflush(stderr);
    close(STDERR_FILENO);
    dup2(origin, STDERR_FILENO);
    close(origin);

    fp = fopen(path, "r");
    if (fp == NULL) {
        return;
    }
    if (fgets(out, (int)cap, fp) == NULL) {
        out[0] = '\0';
    }
    fclose(fp);
    unlink(path);
}

/**
 * @tc.name      : perror_0100
 * @tc.desc      : Verify perror writes "msg: strerror(errno)" to stderr for a non-empty message.
 * @tc.level     : Level 0
 */
void perror_0100(void)
{
    char out[128];

    capture_perror("open failed", ENOENT, out, sizeof(out));
    EXPECT_STREQ("perror_0100", out, "open failed: No such file or directory\n");
}

/**
 * @tc.name      : perror_0200
 * @tc.desc      : Verify perror omits the message prefix when msg is NULL.
 * @tc.level     : Level 1
 */
void perror_0200(void)
{
    char out[128];

    capture_perror(NULL, EPERM, out, sizeof(out));
    EXPECT_STREQ("perror_0200", out, "Operation not permitted\n");
}

/**
 * @tc.name      : perror_0300
 * @tc.desc      : Verify perror omits the message prefix when msg is an empty string.
 * @tc.level     : Level 1
 */
void perror_0300(void)
{
    char out[128];

    capture_perror("", EPERM, out, sizeof(out));
    EXPECT_STREQ("perror_0300", out, "Operation not permitted\n");
}

/**
 * @tc.name      : perror_0400
 * @tc.desc      : Verify perror reports the no-error text when errno is 0.
 * @tc.level     : Level 2
 */
void perror_0400(void)
{
    char out[128];

    capture_perror("zero", 0, out, sizeof(out));
    EXPECT_STREQ("perror_0400", out, "zero: No error information\n");
}

int main(void)
{
    perror_0100();
    perror_0200();
    perror_0300();
    perror_0400();

    return t_status;
}
