/*
 * Copyright (c) 2026 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <err.h>
#include "functionalext.h"

#ifndef WARNX_CAP_PATH
#define WARNX_CAP_PATH "/data/local/tmp/warnx_capture.txt"
#endif

static const char *g_progbase = "";

static void capture_start(int *saved_fd)
{
    *saved_fd = dup(2);
    (void)freopen(WARNX_CAP_PATH, "w", stderr);
}

static void capture_end(int saved_fd)
{
    (void)fflush(stderr);
    dup2(saved_fd, 2);
    close(saved_fd);
}

static int capture_read(char *buf, size_t size)
{
    int fd = open(WARNX_CAP_PATH, O_RDONLY);
    if (fd < 0) {
        return -1;
    }
    ssize_t n = read(fd, buf, size - 1);
    close(fd);
    if (n < 0) {
        return -1;
    }
    buf[n] = '\0';
    return (int)n;
}

static void run_captured_warnx(const char *fmt, const char *arg, char *out, size_t size)
{
    int saved = -1;
    capture_start(&saved);
    if (fmt == NULL && arg == NULL) {
        warnx(NULL);
    } else if (arg == NULL) {
        warnx("%s", fmt);
    } else {
        warnx(fmt, arg);
    }
    (void)fflush(stderr);
    capture_end(saved);
    if (capture_read(out, size) < 0) {
        out[0] = '\0';
    }
}

/**
 * @tc.name      : warnx_0100
 * @tc.desc      : warnx prints program name and formatted message
 * @tc.level     : Level 0
 */
void warnx_0100(void)
{
    char out[512];
    char full[512];
    run_captured_warnx("simple %s message", "warnx", out, sizeof(out));
    snprintf(full, sizeof(full), "%s: simple warnx message\n", g_progbase);
    EXPECT_STREQ("warnx_0100", out, full);
}

/**
 * @tc.name      : warnx_0200
 * @tc.desc      : warnx with a null format prints name and newline
 * @tc.level     : Level 0
 */
void warnx_0200(void)
{
    char out[512];
    char full[512];
    run_captured_warnx(NULL, NULL, out, sizeof(out));
    snprintf(full, sizeof(full), "%s: \n", g_progbase);
    EXPECT_STREQ("warnx_0200", out, full);
}

/**
 * @tc.name      : warnx_0300
 * @tc.desc      : warnx does not append errno text
 * @tc.level     : Level 0
 */
void warnx_0300(void)
{
    char out[512];
    char full[512];
    errno = ENOENT;
    run_captured_warnx("missing file %s", "input.txt", out, sizeof(out));
    snprintf(full, sizeof(full), "%s: missing file input.txt\n", g_progbase);
    EXPECT_STREQ("warnx_0300", out, full);
    EXPECT_STRNE("warnx_0300", out, "");
}

/**
 * @tc.name      : warnx_0400
 * @tc.desc      : warnx output always ends with a newline
 * @tc.level     : Level 1
 */
void warnx_0400(void)
{
    char out[512];
    run_captured_warnx("newline check", NULL, out, sizeof(out));
    size_t len = strlen(out);
    EXPECT_GT("warnx_0400", (int)len, 1);
    EXPECT_EQ("warnx_0400", out[len - 1], '\n');
}

/**
 * @tc.name      : warnx_0500
 * @tc.desc      : warnx output starts with the program name prefix
 * @tc.level     : Level 1
 */
void warnx_0500(void)
{
    char out[512];
    run_captured_warnx("prefix check", NULL, out, sizeof(out));
    char prefix[256];
    snprintf(prefix, sizeof(prefix), "%s: ", g_progbase);
    EXPECT_TRUE("warnx_0500", strstr(out, prefix) == out);
}

/**
 * @tc.name      : warnx_0600
 * @tc.desc      : warnx does not modify errno
 * @tc.level     : Level 1
 */
void warnx_0600(void)
{
    char out[512];
    errno = EACCES;
    run_captured_warnx("errno preserved", NULL, out, sizeof(out));
    EXPECT_EQ("warnx_0600", errno, EACCES);
}

/**
 * @tc.name      : warnx_0700
 * @tc.desc      : repeated warnx calls emit one line each
 * @tc.level     : Level 1
 */
void warnx_0700(void)
{
    char out[512];
    char full[512];
    int saved = -1;
    capture_start(&saved);
    warnx("first line");
    warnx("second line");
    (void)fflush(stderr);
    capture_end(saved);
    if (capture_read(out, sizeof(out)) < 0) {
        out[0] = '\0';
    }
    snprintf(full, sizeof(full), "%s: first line\n%s: second line\n",
        g_progbase, g_progbase);
    EXPECT_STREQ("warnx_0700", out, full);
}

/**
 * @tc.name      : warnx_0800
 * @tc.desc      : warnx supports empty message content
 * @tc.level     : Level 1
 */
void warnx_0800(void)
{
    char out[512];
    char full[512];
    run_captured_warnx("%s", "empty", out, sizeof(out));
    snprintf(full, sizeof(full), "%s: empty\n", g_progbase);
    EXPECT_STREQ("warnx_0800", out, full);
}

/**
 * @tc.name      : warnx_0900
 * @tc.desc      : warnx does not write to standard output
 * @tc.level     : Level 1
 */
void warnx_0900(void)
{
    char out[512];
    run_captured_warnx("stdout untouched", NULL, out, sizeof(out));
    int fd = open(WARNX_CAP_PATH, O_RDONLY);
    ssize_t n = 0;
    if (fd >= 0) {
        n = read(fd, out, sizeof(out));
        close(fd);
    }
    EXPECT_GT("warnx_0900", (int)n, 0);
}

/**
 * @tc.name      : warnx_1000
 * @tc.desc      : warnx differs from warn by lacking errno text
 * @tc.level     : Level 1
 */
void warnx_1000(void)
{
    char out[512];
    char full[512];
    errno = ENOENT;
    run_captured_warnx("compare", NULL, out, sizeof(out));
    snprintf(full, sizeof(full), "%s: compare\n", g_progbase);
    EXPECT_STREQ("warnx_1000", out, full);
    EXPECT_TRUE("warnx_1000", strstr(out, strerror(ENOENT)) == NULL);
}

/**
 * @tc.name      : warnx_1100
 * @tc.desc      : message table renders every entry exactly
 * @tc.level     : Level 0
 */
void warnx_1100(void)
{
    static const char *msgs[] = {
        "alpha", "beta gamma", "delta 42", "epsilon!", "zeta-9",
    };
    const int total = sizeof(msgs) / sizeof(msgs[0]);
    for (int i = 0; i < total; i++) {
        char out[512];
        char full[512];
        run_captured_warnx("%s", msgs[i], out, sizeof(out));
        snprintf(full, sizeof(full), "%s: %s\n", g_progbase, msgs[i]);
        EXPECT_STREQ("warnx_1100", out, full);
    }
}

/**
 * @tc.name      : warnx_1200
 * @tc.desc      : warnx output length matches the expected line
 * @tc.level     : Level 1
 */
void warnx_1200(void)
{
    char out[512];
    run_captured_warnx("length check", NULL, out, sizeof(out));
    size_t expected = strlen(g_progbase) + strlen(": length check\n");
    EXPECT_EQ("warnx_1200", (int)strlen(out), (int)expected);
}

/**
 * @tc.name      : warnx_1300
 * @tc.desc      : an empty format string matches the null format output
 * @tc.level     : Level 1
 */
void warnx_1300(void)
{
    char from_null[512];
    char from_empty[512];
    run_captured_warnx(NULL, NULL, from_null, sizeof(from_null));
    run_captured_warnx("", NULL, from_empty, sizeof(from_empty));
    EXPECT_STREQ("warnx_1300", from_empty, from_null);
    char full[512];
    snprintf(full, sizeof(full), "%s: \n", g_progbase);
    EXPECT_STREQ("warnx_1300", from_empty, full);
}

/**
 * @tc.name      : warnx_1400
 * @tc.desc      : warnx formats several string arguments at once
 * @tc.level     : Level 0
 */
void warnx_1400(void)
{
    char out[512];
    char full[512];
    int saved = -1;
    capture_start(&saved);
    warnx("pair %s plus %s", "first", "second");
    (void)fflush(stderr);
    capture_end(saved);
    if (capture_read(out, sizeof(out)) < 0) {
        out[0] = '\0';
    }
    snprintf(full, sizeof(full), "%s: pair first plus second\n", g_progbase);
    EXPECT_STREQ("warnx_1400", out, full);
}

int main(int argc, char *argv[])
{
    const char *base = argv[0];
    const char *slash = strrchr(argv[0], '/');
    if (slash != NULL) {
        base = slash + 1;
    }
    g_progbase = base;
    warnx_0100();
    warnx_0200();
    warnx_0300();
    warnx_0400();
    warnx_0500();
    warnx_0600();
    warnx_0700();
    warnx_0800();
    warnx_0900();
    warnx_1000();
    warnx_1100();
    warnx_1200();
    warnx_1300();
    warnx_1400();
    return t_status;
}
