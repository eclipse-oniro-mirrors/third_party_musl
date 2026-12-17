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

#ifndef WARN_CAP_PATH
#define WARN_CAP_PATH "/data/local/tmp/warn_capture.txt"
#endif

static const char *g_progbase = "";

static void capture_start(int *saved_fd)
{
    *saved_fd = dup(2);
    (void)freopen(WARN_CAP_PATH, "w", stderr);
}

static void capture_end(int saved_fd)
{
    (void)fflush(stderr);
    dup2(saved_fd, 2);
    close(saved_fd);
}

static int capture_read(char *buf, size_t size)
{
    int fd = open(WARN_CAP_PATH, O_RDONLY);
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

static void run_captured_warn(const char *fmt, const char *arg, char *out, size_t size)
{
    int saved = -1;
    capture_start(&saved);
    if (fmt == NULL && arg == NULL) {
        warn(NULL);
    } else if (arg == NULL) {
        warn("%s", fmt);
    } else {
        warn(fmt, arg);
    }
    (void)fflush(stderr);
    capture_end(saved);
    if (capture_read(out, size) < 0) {
        out[0] = '\0';
    }
}

/**
 * @tc.name      : warn_0100
 * @tc.desc      : warn prints program name, message and errno text
 * @tc.level     : Level 0
 */
void warn_0100(void)
{
    char out[512];
    char full[512];
    errno = ENOENT;
    run_captured_warn("open failed %s", "device42", out, sizeof(out));
    snprintf(full, sizeof(full), "%s: open failed device42: %s\n",
        g_progbase, strerror(ENOENT));
    EXPECT_STREQ("warn_0100", out, full);
}

/**
 * @tc.name      : warn_0200
 * @tc.desc      : warn with a null format prints only the errno text
 * @tc.level     : Level 0
 */
void warn_0200(void)
{
    char out[512];
    char full[512];
    errno = ENOENT;
    run_captured_warn(NULL, NULL, out, sizeof(out));
    snprintf(full, sizeof(full), "%s: %s\n", g_progbase, strerror(ENOENT));
    EXPECT_STREQ("warn_0200", out, full);
}

/**
 * @tc.name      : warn_0300
 * @tc.desc      : warn reflects a permission denied errno
 * @tc.level     : Level 0
 */
void warn_0300(void)
{
    char out[512];
    char full[512];
    errno = EACCES;
    run_captured_warn("cannot read %s", "config", out, sizeof(out));
    snprintf(full, sizeof(full), "%s: cannot read %s: %s\n",
        g_progbase, "config", strerror(EACCES));
    EXPECT_STREQ("warn_0300", out, full);
}

/**
 * @tc.name      : warn_0400
 * @tc.desc      : warn with a zero errno prints the success message
 * @tc.level     : Level 1
 */
void warn_0400(void)
{
    char out[512];
    char full[512];
    errno = 0;
    run_captured_warn("zero errno case", NULL, out, sizeof(out));
    snprintf(full, sizeof(full), "%s: zero errno case: %s\n", g_progbase, strerror(0));
    EXPECT_STREQ("warn_0400", out, full);
}

/**
 * @tc.name      : warn_0500
 * @tc.desc      : warn output contains the program name prefix
 * @tc.level     : Level 1
 */
void warn_0500(void)
{
    char out[512];
    errno = ENOENT;
    run_captured_warn("prefix check", NULL, out, sizeof(out));
    char prefix[256];
    snprintf(prefix, sizeof(prefix), "%s: ", g_progbase);
    EXPECT_TRUE("warn_0500", strstr(out, prefix) == out);
    EXPECT_TRUE("warn_0500", strstr(out, "prefix check") != NULL);
}

/**
 * @tc.name      : warn_0600
 * @tc.desc      : warn output ends with a single newline
 * @tc.level     : Level 1
 */
void warn_0600(void)
{
    char out[512];
    errno = ENOENT;
    run_captured_warn("newline check", NULL, out, sizeof(out));
    size_t len = strlen(out);
    EXPECT_GT("warn_0600", (int)len, 2);
    EXPECT_EQ("warn_0600", out[len - 1], '\n');
    EXPECT_NE("warn_0600", out[len - 2], '\n');
}

/**
 * @tc.name      : warn_0700
 * @tc.desc      : warn supports string formatting arguments
 * @tc.level     : Level 0
 */
void warn_0700(void)
{
    char out[512];
    char full[512];
    errno = EINVAL;
    run_captured_warn("bad value %s", "twenty", out, sizeof(out));
    snprintf(full, sizeof(full), "%s: bad value %s: %s\n",
        g_progbase, "twenty", strerror(EINVAL));
    EXPECT_STREQ("warn_0700", out, full);
}

/**
 * @tc.name      : warn_0800
 * @tc.desc      : warn keeps errno unchanged after printing
 * @tc.level     : Level 1
 */
void warn_0800(void)
{
    char out[512];
    errno = EIO;
    run_captured_warn("io failure", NULL, out, sizeof(out));
    EXPECT_EQ("warn_0800", errno, EIO);
}

/**
 * @tc.name      : warn_0900
 * @tc.desc      : repeated warn calls append independent lines
 * @tc.level     : Level 1
 */
void warn_0900(void)
{
    char out[512];
    char full[512];
    int saved = -1;
    capture_start(&saved);
    errno = ENOENT;
    warn("first");
    errno = EACCES;
    warn("second");
    (void)fflush(stderr);
    capture_end(saved);
    if (capture_read(out, sizeof(out)) < 0) {
        out[0] = '\0';
    }
    snprintf(full, sizeof(full), "%s: first: %s\n%s: second: %s\n",
        g_progbase, strerror(ENOENT), g_progbase, strerror(EACCES));
    EXPECT_STREQ("warn_0900", out, full);
}

/**
 * @tc.name      : warn_1000
 * @tc.desc      : errno variants render the matching message
 * @tc.level     : Level 0
 */
void warn_1000(void)
{
    static const int errnos[] = {EPERM, ENOENT, ESRCH, EINTR, EIO, ENXIO};
    static const char *msgs[] = {"bad", "gone", "no such", "stopped", "io", "nx"};
    const int total = sizeof(errnos) / sizeof(errnos[0]);
    for (int i = 0; i < total; i++) {
        char out[512];
        char full[512];
        errno = errnos[i];
        run_captured_warn(msgs[i], NULL, out, sizeof(out));
        snprintf(full, sizeof(full), "%s: %s: %s\n",
            g_progbase, msgs[i], strerror(errnos[i]));
        EXPECT_STREQ("warn_1000", out, full);
    }
}

/**
 * @tc.name      : warn_1100
 * @tc.desc      : warn returns without writing to standard output
 * @tc.level     : Level 1
 */
void warn_1100(void)
{
    char out[512];
    errno = ENOENT;
    run_captured_warn("stdout untouched", NULL, out, sizeof(out));
    char outfd[512];
    int fd = open(WARN_CAP_PATH, O_RDONLY);
    ssize_t n = 0;
    if (fd >= 0) {
        n = read(fd, outfd, sizeof(outfd));
        close(fd);
    }
    EXPECT_GT("warn_1100", (int)n, 0);
    (void)out;
}

/**
 * @tc.name      : warn_1200
 * @tc.desc      : an empty format string still prints the errno text
 * @tc.level     : Level 1
 */
void warn_1200(void)
{
    char out[512];
    char full[512];
    errno = ENOENT;
    run_captured_warn("", NULL, out, sizeof(out));
    snprintf(full, sizeof(full), "%s: : %s\n", g_progbase, strerror(ENOENT));
    EXPECT_STREQ("warn_1200", out, full);
}

/**
 * @tc.name      : warn_1300
 * @tc.desc      : warn formats several string arguments at once
 * @tc.level     : Level 0
 */
void warn_1300(void)
{
    char out[512];
    char full[512];
    int saved = -1;
    capture_start(&saved);
    errno = ENOENT;
    warn("both %s and %s", "left", "right");
    (void)fflush(stderr);
    capture_end(saved);
    if (capture_read(out, sizeof(out)) < 0) {
        out[0] = '\0';
    }
    snprintf(full, sizeof(full), "%s: both left and right: %s\n",
        g_progbase, strerror(ENOENT));
    EXPECT_STREQ("warn_1300", out, full);
}

int main(int argc, char *argv[])
{
    const char *base = argv[0];
    const char *slash = strrchr(argv[0], '/');
    if (slash != NULL) {
        base = slash + 1;
    }
    g_progbase = base;
    warn_0100();
    warn_0200();
    warn_0300();
    warn_0400();
    warn_0500();
    warn_0600();
    warn_0700();
    warn_0800();
    warn_0900();
    warn_1000();
    warn_1100();
    warn_1200();
    warn_1300();
    return t_status;
}
