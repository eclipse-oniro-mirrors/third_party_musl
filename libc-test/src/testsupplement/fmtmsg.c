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
#include <fmtmsg.h>
#include "functionalext.h"

#ifndef FMTMSG_CAP_PATH
#define FMTMSG_CAP_PATH "/data/local/tmp/fmtmsg_capture.txt"
#endif

static void capture_start(int *saved_fd)
{
    *saved_fd = dup(2);
    (void)freopen(FMTMSG_CAP_PATH, "w", stderr);
}

static void capture_end(int saved_fd)
{
    (void)fflush(stderr);
    dup2(saved_fd, 2);
    close(saved_fd);
}

static int capture_read(char *buf, size_t size)
{
    int fd = open(FMTMSG_CAP_PATH, O_RDONLY);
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

static int run_captured(long class_, const char *label, int sev,
    const char *text, const char *action, const char *tag, char *out, size_t size)
{
    int saved = -1;
    capture_start(&saved);
    int ret = fmtmsg(class_, label, sev, text, action, tag);
    (void)fflush(stderr);
    capture_end(saved);
    if (capture_read(out, size) < 0) {
        out[0] = '\0';
    }
    return ret;
}

/**
 * @tc.name      : fmtmsg_0100
 * @tc.desc      : all components print with the HALT severity
 * @tc.level     : Level 0
 */
void fmtmsg_0100(void)
{
    char out[512];
    int ret = run_captured(MM_PRINT, "LABEL", MM_HALT, "TEXT", "ACTION", "TAG", out, sizeof(out));
    EXPECT_EQ("fmtmsg_0100", ret, MM_OK);
    EXPECT_STREQ("fmtmsg_0100", out, "LABEL: HALT: TEXT\nTO FIX: ACTION TAG\n");
}

/**
 * @tc.name      : fmtmsg_0200
 * @tc.desc      : null components print only the trailing newline
 * @tc.level     : Level 1
 */
void fmtmsg_0200(void)
{
    char out[512];
    int ret = run_captured(MM_PRINT, MM_NULLLBL, MM_NULLSEV,
        MM_NULLTXT, MM_NULLACT, MM_NULLTAG, out, sizeof(out));
    EXPECT_EQ("fmtmsg_0200", ret, MM_OK);
    EXPECT_STREQ("fmtmsg_0200", out, "\n");
}

/**
 * @tc.name      : fmtmsg_0300
 * @tc.desc      : INFO severity prints the INFO prefix
 * @tc.level     : Level 0
 */
void fmtmsg_0300(void)
{
    char out[512];
    int ret = run_captured(MM_PRINT, "L", MM_INFO, "T", MM_NULLACT, MM_NULLTAG, out, sizeof(out));
    EXPECT_EQ("fmtmsg_0300", ret, MM_OK);
    EXPECT_STREQ("fmtmsg_0300", out, "L: INFO: T\n");
}

/**
 * @tc.name      : fmtmsg_0400
 * @tc.desc      : ERROR severity prints the ERROR prefix
 * @tc.level     : Level 0
 */
void fmtmsg_0400(void)
{
    char out[512];
    int ret = run_captured(MM_PRINT, "L", MM_ERROR, "T", MM_NULLACT, MM_NULLTAG, out, sizeof(out));
    EXPECT_EQ("fmtmsg_0400", ret, MM_OK);
    EXPECT_STREQ("fmtmsg_0400", out, "L: ERROR: T\n");
}

/**
 * @tc.name      : fmtmsg_0500
 * @tc.desc      : WARNING severity prints the WARNING prefix
 * @tc.level     : Level 0
 */
void fmtmsg_0500(void)
{
    char out[512];
    int ret = run_captured(MM_PRINT, "L", MM_WARNING, "T", MM_NULLACT, MM_NULLTAG, out, sizeof(out));
    EXPECT_EQ("fmtmsg_0500", ret, MM_OK);
    EXPECT_STREQ("fmtmsg_0500", out, "L: WARNING: T\n");
}

/**
 * @tc.name      : fmtmsg_0600
 * @tc.desc      : null classification writes nothing and returns MM_OK
 * @tc.level     : Level 1
 */
void fmtmsg_0600(void)
{
    char out[512];
    int ret = run_captured(MM_NULLMC, "L", MM_ERROR, "T", MM_NULLACT, MM_NULLTAG, out, sizeof(out));
    EXPECT_EQ("fmtmsg_0600", ret, MM_OK);
    EXPECT_STREQ("fmtmsg_0600", out, "");
}

/**
 * @tc.name      : fmtmsg_0700
 * @tc.desc      : MSGVERB filters output to label and tag only
 * @tc.level     : Level 1
 */
void fmtmsg_0700(void)
{
    char out[512];
    (void)setenv("MSGVERB", "label:tag", 1);
    int ret = run_captured(MM_PRINT, "LABEL", MM_HALT, "TEXT", "ACTION", "TAG", out, sizeof(out));
    (void)unsetenv("MSGVERB");
    EXPECT_EQ("fmtmsg_0700", ret, MM_OK);
    EXPECT_STREQ("fmtmsg_0700", out, "LABEL: TAG\n");
}

/**
 * @tc.name      : fmtmsg_0800
 * @tc.desc      : MSGVERB filtering keeps only the text component
 * @tc.level     : Level 1
 */
void fmtmsg_0800(void)
{
    char out[512];
    (void)setenv("MSGVERB", "text", 1);
    int ret = run_captured(MM_PRINT, "LABEL", MM_HALT, "TEXT", "ACTION", "TAG", out, sizeof(out));
    (void)unsetenv("MSGVERB");
    EXPECT_EQ("fmtmsg_0800", ret, MM_OK);
    EXPECT_STREQ("fmtmsg_0800", out, "TEXT\n");
}

/**
 * @tc.name      : fmtmsg_0900
 * @tc.desc      : unrecognized MSGVERB falls back to all components
 * @tc.level     : Level 2
 */
void fmtmsg_0900(void)
{
    char out[512];
    (void)setenv("MSGVERB", "junk", 1);
    int ret = run_captured(MM_PRINT, "LABEL", MM_HALT, "TEXT", "ACTION", "TAG", out, sizeof(out));
    (void)unsetenv("MSGVERB");
    EXPECT_EQ("fmtmsg_0900", ret, MM_OK);
    EXPECT_STREQ("fmtmsg_0900", out, "LABEL: HALT: TEXT\nTO FIX: ACTION TAG\n");
}

/**
 * @tc.name      : fmtmsg_1000
 * @tc.desc      : MSGVERB severity and text keep prefix plus text
 * @tc.level     : Level 1
 */
void fmtmsg_1000(void)
{
    char out[512];
    (void)setenv("MSGVERB", "severity:text", 1);
    int ret = run_captured(MM_PRINT, "LABEL", MM_HALT, "TEXT", "ACTION", "TAG", out, sizeof(out));
    (void)unsetenv("MSGVERB");
    EXPECT_EQ("fmtmsg_1000", ret, MM_OK);
    EXPECT_STREQ("fmtmsg_1000", out, "HALT: TEXT\n");
}

/**
 * @tc.name      : fmtmsg_1100
 * @tc.desc      : NOSEV severity prints the message without prefix
 * @tc.level     : Level 1
 */
void fmtmsg_1100(void)
{
    char out[512];
    int ret = run_captured(MM_PRINT, "L", MM_NOSEV, "T", MM_NULLACT, MM_NULLTAG, out, sizeof(out));
    EXPECT_EQ("fmtmsg_1100", ret, MM_OK);
    EXPECT_STREQ("fmtmsg_1100", out, "L: T\n");
}

/**
 * @tc.name      : fmtmsg_1200
 * @tc.desc      : console classification may succeed or report no console
 * @tc.level     : Level 2
 */
void fmtmsg_1200(void)
{
    int ret = fmtmsg(MM_CONSOLE, "L", MM_ERROR, "T", MM_NULLACT, MM_NULLTAG);
    EXPECT_TRUE("fmtmsg_1200", ret == MM_OK || ret == MM_NOCON);
}

/**
 * @tc.name      : fmtmsg_1300
 * @tc.desc      : print and console together tolerate a missing console
 * @tc.level     : Level 2
 */
void fmtmsg_1300(void)
{
    char out[512];
    int ret = run_captured(MM_PRINT | MM_CONSOLE, "L", MM_ERROR, "T",
        MM_NULLACT, MM_NULLTAG, out, sizeof(out));
    EXPECT_TRUE("fmtmsg_1300", ret == MM_OK || ret == MM_NOCON);
    EXPECT_STREQ("fmtmsg_1300", out, "L: ERROR: T\n");
}

/**
 * @tc.name      : fmtmsg_1400
 * @tc.desc      : null text and action print label and tag only
 * @tc.level     : Level 1
 */
void fmtmsg_1400(void)
{
    char out[512];
    int ret = run_captured(MM_PRINT, "L", MM_NULLSEV, MM_NULLTXT,
        MM_NULLACT, "G", out, sizeof(out));
    EXPECT_EQ("fmtmsg_1400", ret, MM_OK);
    EXPECT_STREQ("fmtmsg_1400", out, "L: G\n");
}

/**
 * @tc.name      : fmtmsg_1500
 * @tc.desc      : severity prefixes map to the documented strings
 * @tc.level     : Level 0
 */
void fmtmsg_1500(void)
{
    struct sev_case {
        int severity;
        const char *prefix;
    };
    static const struct sev_case cases[] = {
        {MM_HALT, "HALT: "},
        {MM_ERROR, "ERROR: "},
        {MM_WARNING, "WARNING: "},
        {MM_INFO, "INFO: "},
    };
    const int total = sizeof(cases) / sizeof(cases[0]);
    for (int i = 0; i < total; i++) {
        char out[512];
        int ret = run_captured(MM_PRINT, "L", cases[i].severity, "T",
            MM_NULLACT, MM_NULLTAG, out, sizeof(out));
        EXPECT_EQ("fmtmsg_1500", ret, MM_OK);
        char expect[64];
        snprintf(expect, sizeof(expect), "L: %sT\n", cases[i].prefix);
        EXPECT_STREQ("fmtmsg_1500", out, expect);
    }
}

/**
 * @tc.name      : fmtmsg_1600
 * @tc.desc      : action without tag prints the TO FIX hint alone
 * @tc.level     : Level 1
 */
void fmtmsg_1600(void)
{
    char out[512];
    int ret = run_captured(MM_PRINT, MM_NULLLBL, MM_NULLSEV,
        MM_NULLTXT, "ACT", MM_NULLTAG, out, sizeof(out));
    EXPECT_EQ("fmtmsg_1600", ret, MM_OK);
    EXPECT_STREQ("fmtmsg_1600", out, "\nTO FIX: ACT \n");
}

/**
 * @tc.name      : fmtmsg_1700
 * @tc.desc      : MSGVERB action shows only the action component
 * @tc.level     : Level 1
 */
void fmtmsg_1700(void)
{
    char out[512];
    (void)setenv("MSGVERB", "action", 1);
    int ret = run_captured(MM_PRINT, "LABEL", MM_HALT, "TEXT", "ACTION", "TAG", out, sizeof(out));
    (void)unsetenv("MSGVERB");
    EXPECT_EQ("fmtmsg_1700", ret, MM_OK);
    EXPECT_STREQ("fmtmsg_1700", out, "\nTO FIX: ACTION \n");
}

/**
 * @tc.name      : fmtmsg_1800
 * @tc.desc      : clearing MSGVERB prints all components again
 * @tc.level     : Level 1
 */
void fmtmsg_1800(void)
{
    char out[512];
    (void)setenv("MSGVERB", "label", 1);
    (void)run_captured(MM_PRINT, "LABEL", MM_HALT, "TEXT", "ACTION", "TAG", out, sizeof(out));
    (void)unsetenv("MSGVERB");
    int ret = run_captured(MM_PRINT, "LABEL", MM_HALT, "TEXT", "ACTION", "TAG", out, sizeof(out));
    EXPECT_EQ("fmtmsg_1800", ret, MM_OK);
    EXPECT_STREQ("fmtmsg_1800", out, "LABEL: HALT: TEXT\nTO FIX: ACTION TAG\n");
}

int main(int argc, char *argv[])
{
    fmtmsg_0100();
    fmtmsg_0200();
    fmtmsg_0300();
    fmtmsg_0400();
    fmtmsg_0500();
    fmtmsg_0600();
    fmtmsg_0700();
    fmtmsg_0800();
    fmtmsg_0900();
    fmtmsg_1000();
    fmtmsg_1100();
    fmtmsg_1200();
    fmtmsg_1300();
    fmtmsg_1400();
    fmtmsg_1500();
    fmtmsg_1600();
    fmtmsg_1700();
    fmtmsg_1800();
    return t_status;
}
