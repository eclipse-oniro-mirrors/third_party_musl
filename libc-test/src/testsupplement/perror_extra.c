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
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#include "functionalext.h"

static const char *capture_perror(const char *msg, int err)
{
    static char out[512];
    int saved_stderr;
    int tmp;
    FILE *fp;
    size_t n;

    out[0] = '\0';
    saved_stderr = dup(STDERR_FILENO);
    tmp = open("perror_t.tmp", O_RDWR | O_CREAT | O_TRUNC, 0666);
    if (saved_stderr < 0 || tmp < 0) {
        if (saved_stderr >= 0) {
            close(saved_stderr);
        }
        if (tmp >= 0) {
            close(tmp);
        }
        return out;
    }
    dup2(tmp, STDERR_FILENO);
    close(tmp);
    errno = err;
    perror(msg);
    fflush(stderr);
    dup2(saved_stderr, STDERR_FILENO);
    close(saved_stderr);
    fp = fopen("perror_t.tmp", "r");
    if (fp == NULL) {
        return out;
    }
    n = fread(out, 1, sizeof(out) - 1, fp);
    out[n] = '\0';
    fclose(fp);
    unlink("perror_t.tmp");
    return out;
}

static void expect_line(const char *tc, const char *msg, int err, const char *text)
{
    char expected[512];

    if (msg == NULL || msg[0] == '\0') {
        snprintf(expected, sizeof(expected), "%s\n", text);
    } else {
        snprintf(expected, sizeof(expected), "%s: %s\n", msg, text);
    }
    EXPECT_STREQ(tc, capture_perror(msg, err), expected);
}

/**
 * @tc.name      : perror_extra_0100
 * @tc.desc      : Verify perror prints the exact message and text for common errnos.
 * @tc.level     : Level 0
 */
void perror_extra_0100(void)
{
    expect_line("perror_extra_0100", "tag", ENOENT, "No such file or directory");
    expect_line("perror_extra_0100", "tag", EACCES, "Permission denied");
    expect_line("perror_extra_0100", "tag", EPERM, "Operation not permitted");
    expect_line("perror_extra_0100", "tag", ESRCH, "No such process");
    expect_line("perror_extra_0100", "tag", EEXIST, "File exists");
    expect_line("perror_extra_0100", "tag", EINTR, "Interrupted system call");
    expect_line("perror_extra_0100", "tag", EIO, "I/O error");
    expect_line("perror_extra_0100", "tag", EAGAIN, "Resource temporarily unavailable");
}

/**
 * @tc.name      : perror_extra_0200
 * @tc.desc      : Verify perror prints the exact text for further standard errnos.
 * @tc.level     : Level 0
 */
void perror_extra_0200(void)
{
    expect_line("perror_extra_0200", "tag", ENOMEM, "Out of memory");
    expect_line("perror_extra_0200", "tag", EINVAL, "Invalid argument");
    expect_line("perror_extra_0200", "tag", ERANGE, "Result not representable");
    expect_line("perror_extra_0200", "tag", EDOM, "Domain error");
    expect_line("perror_extra_0200", "tag", ENOSPC, "No space left on device");
    expect_line("perror_extra_0200", "tag", EPIPE, "Broken pipe");
    expect_line("perror_extra_0200", "tag", ECHILD, "No child process");
    expect_line("perror_extra_0200", "tag", EMFILE, "No file descriptors available");
    expect_line("perror_extra_0200", "tag", ENFILE, "Too many open files in system");
    expect_line("perror_extra_0200", "tag", E2BIG, "Argument list too long");
    expect_line("perror_extra_0200", "tag", EISDIR, "Is a directory");
    expect_line("perror_extra_0200", "tag", ENOTDIR, "Not a directory");
}

/**
 * @tc.name      : perror_extra_0300
 * @tc.desc      : Verify perror omits the colon when the message pointer is NULL.
 * @tc.level     : Level 0
 */
void perror_extra_0300(void)
{
    expect_line("perror_extra_0300", NULL, ENOENT, "No such file or directory");
    expect_line("perror_extra_0300", NULL, EACCES, "Permission denied");
    expect_line("perror_extra_0300", NULL, EIO, "I/O error");
}

/**
 * @tc.name      : perror_extra_0400
 * @tc.desc      : Verify perror omits the colon when the message is an empty string.
 * @tc.level     : Level 0
 */
void perror_extra_0400(void)
{
    expect_line("perror_extra_0400", "", ENOENT, "No such file or directory");
    expect_line("perror_extra_0400", "", EDOM, "Domain error");
}

/**
 * @tc.name      : perror_extra_0500
 * @tc.desc      : Verify perror reports no error information for errno zero.
 * @tc.level     : Level 1
 */
void perror_extra_0500(void)
{
    expect_line("perror_extra_0500", "tag", 0, "No error information");
}

/**
 * @tc.name      : perror_extra_0600
 * @tc.desc      : Verify perror falls back for an unknown errno value.
 * @tc.level     : Level 1
 */
void perror_extra_0600(void)
{
    expect_line("perror_extra_0600", "tag", 9999, "No error information");
    expect_line("perror_extra_0600", "tag", 20000, "No error information");
}

/**
 * @tc.name      : perror_extra_0700
 * @tc.desc      : Verify perror output ends with the strerror text of the errno.
 * @tc.level     : Level 0
 */
void perror_extra_0700(void)
{
    static const int errs[] = {ENOENT, EACCES, EAGAIN, EIO, EPIPE, EDOM, ERANGE, ECHILD};
    char expected[512];
    size_t i;

    for (i = 0; i < sizeof(errs) / sizeof(errs[0]); i++) {
        snprintf(expected, sizeof(expected), "cross: %s\n", strerror(errs[i]));
        EXPECT_STREQ("perror_extra_0700", capture_perror("cross", errs[i]), expected);
    }
}

/**
 * @tc.name      : perror_extra_0800
 * @tc.desc      : Verify perror keeps a long message intact before the errno text.
 * @tc.level     : Level 1
 */
void perror_extra_0800(void)
{
    char msg[101];
    char expected[512];

    memset(msg, 'M', sizeof(msg) - 1);
    msg[sizeof(msg) - 1] = '\0';
    snprintf(expected, sizeof(expected), "%s: %s\n", msg, strerror(ENOMEM));
    EXPECT_STREQ("perror_extra_0800", capture_perror(msg, ENOMEM), expected);
}

/**
 * @tc.name      : perror_extra_0900
 * @tc.desc      : Verify consecutive perror calls print the errno passed each time.
 * @tc.level     : Level 1
 */
void perror_extra_0900(void)
{
    char first[512];
    char expected[512];
    const char *second;

    snprintf(first, sizeof(first), "%s", capture_perror("first", ENOENT));
    snprintf(expected, sizeof(expected), "first: %s\n", "No such file or directory");
    EXPECT_STREQ("perror_extra_0900", first, expected);
    second = capture_perror("second", EACCES);
    snprintf(expected, sizeof(expected), "second: %s\n", "Permission denied");
    EXPECT_STREQ("perror_extra_0900", second, expected);
    EXPECT_STRNE("perror_extra_0900", first, second);
    second = capture_perror("first", ENOENT);
    EXPECT_STREQ("perror_extra_0900", second, first);
}

/**
 * @tc.name      : perror_extra_1000
 * @tc.desc      : Verify perror writes exactly one line ending in a newline character.
 * @tc.level     : Level 1
 */
void perror_extra_1000(void)
{
    const char *out = capture_perror("tail", EDOM);
    size_t len = strlen(out);

    EXPECT_TRUE("perror_extra_1000", len > 0);
    EXPECT_EQ("perror_extra_1000", out[len - 1], '\n');
    EXPECT_TRUE("perror_extra_1000", strchr(out, '\n') == out + len - 1);
}

int main(void)
{
    perror_extra_0100();
    perror_extra_0200();
    perror_extra_0300();
    perror_extra_0400();
    perror_extra_0500();
    perror_extra_0600();
    perror_extra_0700();
    perror_extra_0800();
    perror_extra_0900();
    perror_extra_1000();

    return t_status;
}
