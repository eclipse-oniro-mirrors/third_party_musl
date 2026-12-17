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

#define _GNU_SOURCE
#include <time.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include "functionalext.h"

#ifndef GETDATE_MSK1_PATH
#define GETDATE_MSK1_PATH "/data/local/tmp/getdate_msk1.txt"
#endif
#ifndef GETDATE_MSK2_PATH
#define GETDATE_MSK2_PATH "/data/local/tmp/getdate_msk2.txt"
#endif
#define GETDATE_ERR_NO_MSK 1
#define GETDATE_ERR_NO_FILE 2
#define GETDATE_ERR_NO_MATCH 7

static int write_template_file(const char *path, const char *lines)
{
    FILE *f = fopen(path, "w");
    if (f == NULL) {
        return -1;
    }
    int rc = fputs(lines, f);
    if (rc == EOF) {
        fclose(f);
        return -1;
    }
    if (fclose(f) != 0) {
        return -1;
    }
    return 0;
}

/**
 * @tc.name      : getdate_0100
 * @tc.desc      : full date and time template is parsed into the result
 * @tc.level     : Level 0
 */
void getdate_0100(void)
{
    const char *template = "%Y-%m-%d %H:%M:%S\n";
    int rc = write_template_file(GETDATE_MSK1_PATH, template);
    EXPECT_EQ("getdate_0100", rc, 0);
    setenv("DATEMSK", GETDATE_MSK1_PATH, 1);
    struct tm *result = getdate("2026-06-15 14:30:45");
    EXPECT_PTRNE("getdate_0100", result, NULL);
    EXPECT_EQ("getdate_0100", result->tm_year, 126);
    EXPECT_EQ("getdate_0100", result->tm_mon, 5);
    EXPECT_EQ("getdate_0100", result->tm_mday, 15);
    EXPECT_EQ("getdate_0100", result->tm_hour, 14);
    EXPECT_EQ("getdate_0100", result->tm_min, 30);
    EXPECT_EQ("getdate_0100", result->tm_sec, 45);
}

/**
 * @tc.name      : getdate_0200
 * @tc.desc      : a day month year template fills the date fields
 * @tc.level     : Level 0
 */
void getdate_0200(void)
{
    const char *template = "%d/%m/%Y\n";
    int rc = write_template_file(GETDATE_MSK2_PATH, template);
    EXPECT_EQ("getdate_0200", rc, 0);
    setenv("DATEMSK", GETDATE_MSK2_PATH, 1);
    struct tm *result = getdate("25/12/2026");
    EXPECT_PTRNE("getdate_0200", result, NULL);
    EXPECT_EQ("getdate_0200", result->tm_mday, 25);
    EXPECT_EQ("getdate_0200", result->tm_mon, 11);
    EXPECT_EQ("getdate_0200", result->tm_year, 126);
}

/**
 * @tc.name      : getdate_0300
 * @tc.desc      : a month name template is parsed for the date fields
 * @tc.level     : Level 0
 */
void getdate_0300(void)
{
    const char *template = "%B %d %Y\n";
    int rc = write_template_file(GETDATE_MSK1_PATH, template);
    EXPECT_EQ("getdate_0300", rc, 0);
    setenv("DATEMSK", GETDATE_MSK1_PATH, 1);
    struct tm *result = getdate("June 15 2026");
    EXPECT_PTRNE("getdate_0300", result, NULL);
    EXPECT_EQ("getdate_0300", result->tm_mon, 5);
    EXPECT_EQ("getdate_0300", result->tm_mday, 15);
    EXPECT_EQ("getdate_0300", result->tm_year, 126);
}

/**
 * @tc.name      : getdate_0400
 * @tc.desc      : compact year month day template is parsed
 * @tc.level     : Level 0
 */
void getdate_0400(void)
{
    const char *template = "%Y%m%d\n";
    int rc = write_template_file(GETDATE_MSK1_PATH, template);
    EXPECT_EQ("getdate_0400", rc, 0);
    setenv("DATEMSK", GETDATE_MSK1_PATH, 1);
    struct tm *result = getdate("20260704");
    EXPECT_PTRNE("getdate_0400", result, NULL);
    EXPECT_EQ("getdate_0400", result->tm_year, 126);
    EXPECT_EQ("getdate_0400", result->tm_mon, 6);
    EXPECT_EQ("getdate_0400", result->tm_mday, 4);
}

/**
 * @tc.name      : getdate_0500
 * @tc.desc      : no template match reports error 7 and returns NULL
 * @tc.level     : Level 2
 */
void getdate_0500(void)
{
    const char *template = "%Y-%m-%d\n";
    int rc = write_template_file(GETDATE_MSK1_PATH, template);
    EXPECT_EQ("getdate_0500", rc, 0);
    setenv("DATEMSK", GETDATE_MSK1_PATH, 1);
    struct tm *result = getdate("not a date at all");
    EXPECT_PTREQ("getdate_0500", result, NULL);
    EXPECT_EQ("getdate_0500", getdate_err, GETDATE_ERR_NO_MATCH);
}

/**
 * @tc.name      : getdate_0600
 * @tc.desc      : missing DATEMSK environment reports error 1
 * @tc.level     : Level 2
 */
void getdate_0600(void)
{
    unsetenv("DATEMSK");
    struct tm *result = getdate("2026-06-15");
    EXPECT_PTREQ("getdate_0600", result, NULL);
    EXPECT_EQ("getdate_0600", getdate_err, GETDATE_ERR_NO_MSK);
}

/**
 * @tc.name      : getdate_0700
 * @tc.desc      : unreadable template file reports error 2
 * @tc.level     : Level 2
 */
void getdate_0700(void)
{
    setenv("DATEMSK", "/data/local/tmp/getdate_no_such_file.txt", 1);
    struct tm *result = getdate("2026-06-15");
    EXPECT_PTREQ("getdate_0700", result, NULL);
    EXPECT_EQ("getdate_0700", getdate_err, GETDATE_ERR_NO_FILE);
}

/**
 * @tc.name      : getdate_0800
 * @tc.desc      : trailing input after a full parse is not a match
 * @tc.level     : Level 2
 */
void getdate_0800(void)
{
    const char *template = "%Y-%m-%d\n";
    int rc = write_template_file(GETDATE_MSK1_PATH, template);
    EXPECT_EQ("getdate_0800", rc, 0);
    setenv("DATEMSK", GETDATE_MSK1_PATH, 1);
    struct tm *result = getdate("2026-06-15 trailing junk");
    EXPECT_PTREQ("getdate_0800", result, NULL);
    EXPECT_EQ("getdate_0800", getdate_err, GETDATE_ERR_NO_MATCH);
}

/**
 * @tc.name      : getdate_0900
 * @tc.desc      : truncated input does not satisfy the time template
 * @tc.level     : Level 2
 */
void getdate_0900(void)
{
    const char *template = "%H:%M:%S\n";
    int rc = write_template_file(GETDATE_MSK1_PATH, template);
    EXPECT_EQ("getdate_0900", rc, 0);
    setenv("DATEMSK", GETDATE_MSK1_PATH, 1);
    struct tm *result = getdate("14:30");
    EXPECT_PTREQ("getdate_0900", result, NULL);
    EXPECT_EQ("getdate_0900", getdate_err, GETDATE_ERR_NO_MATCH);
}

/**
 * @tc.name      : getdate_1000
 * @tc.desc      : a time only template fills the time of day fields
 * @tc.level     : Level 0
 */
void getdate_1000(void)
{
    const char *template = "%H:%M:%S\n";
    int rc = write_template_file(GETDATE_MSK1_PATH, template);
    EXPECT_EQ("getdate_1000", rc, 0);
    setenv("DATEMSK", GETDATE_MSK1_PATH, 1);
    struct tm *result = getdate("08:05:59");
    EXPECT_PTRNE("getdate_1000", result, NULL);
    EXPECT_EQ("getdate_1000", result->tm_hour, 8);
    EXPECT_EQ("getdate_1000", result->tm_min, 5);
    EXPECT_EQ("getdate_1000", result->tm_sec, 59);
}

/**
 * @tc.name      : getdate_1100
 * @tc.desc      : later template lines are used when earlier ones fail
 * @tc.level     : Level 1
 */
void getdate_1100(void)
{
    const char *template = "%H:%M:%S\n%d/%m/%Y\n";
    int rc = write_template_file(GETDATE_MSK1_PATH, template);
    EXPECT_EQ("getdate_1100", rc, 0);
    setenv("DATEMSK", GETDATE_MSK1_PATH, 1);
    struct tm *result = getdate("17/03/2026");
    EXPECT_PTRNE("getdate_1100", result, NULL);
    EXPECT_EQ("getdate_1100", result->tm_mday, 17);
    EXPECT_EQ("getdate_1100", result->tm_mon, 2);
    EXPECT_EQ("getdate_1100", result->tm_year, 126);
}

/**
 * @tc.name      : getdate_1200
 * @tc.desc      : a leading template that fails falls through to a match
 * @tc.level     : Level 1
 */
void getdate_1200(void)
{
    const char *template = "%Y-%m-%d\n%d/%m/%y\n";
    int rc = write_template_file(GETDATE_MSK1_PATH, template);
    EXPECT_EQ("getdate_1200", rc, 0);
    setenv("DATEMSK", GETDATE_MSK1_PATH, 1);
    struct tm *result = getdate("05/11/27");
    EXPECT_PTRNE("getdate_1200", result, NULL);
    EXPECT_EQ("getdate_1200", result->tm_mday, 5);
    EXPECT_EQ("getdate_1200", result->tm_mon, 10);
    EXPECT_EQ("getdate_1200", result->tm_year, 127);
}

/**
 * @tc.name      : getdate_1300
 * @tc.desc      : results come from one static buffer across calls
 * @tc.level     : Level 1
 */
void getdate_1300(void)
{
    const char *template = "%Y-%m-%d\n";
    int rc = write_template_file(GETDATE_MSK1_PATH, template);
    EXPECT_EQ("getdate_1300", rc, 0);
    setenv("DATEMSK", GETDATE_MSK1_PATH, 1);
    struct tm *first = getdate("2026-06-15");
    struct tm *second = getdate("2027-07-16");
    EXPECT_PTRNE("getdate_1300", first, NULL);
    EXPECT_PTRNE("getdate_1300", second, NULL);
    EXPECT_PTREQ("getdate_1300", first, second);
    EXPECT_EQ("getdate_1300", second->tm_year, 127);
    EXPECT_EQ("getdate_1300", second->tm_mon, 6);
    EXPECT_EQ("getdate_1300", second->tm_mday, 16);
}

/**
 * @tc.name      : getdate_1400
 * @tc.desc      : month names are case insensitive in the input
 * @tc.level     : Level 1
 */
void getdate_1400(void)
{
    const char *template = "%B %d %Y\n";
    int rc = write_template_file(GETDATE_MSK1_PATH, template);
    EXPECT_EQ("getdate_1400", rc, 0);
    setenv("DATEMSK", GETDATE_MSK1_PATH, 1);
    struct tm *result = getdate("SEPTEMBER 01 2026");
    EXPECT_PTRNE("getdate_1400", result, NULL);
    EXPECT_EQ("getdate_1400", result->tm_mon, 8);
    EXPECT_EQ("getdate_1400", result->tm_mday, 1);
    EXPECT_EQ("getdate_1400", result->tm_year, 126);
}

/**
 * @tc.name      : getdate_1500
 * @tc.desc      : several template lines match their own inputs
 * @tc.level     : Level 1
 */
void getdate_1500(void)
{
    const char *template = "%Y-%m-%d\n%H:%M:%S\n%d/%m/%Y\n";
    int rc = write_template_file(GETDATE_MSK1_PATH, template);
    EXPECT_EQ("getdate_1500", rc, 0);
    setenv("DATEMSK", GETDATE_MSK1_PATH, 1);
    static const char *inputs[] = {"2026-01-02", "23:59:01", "31/01/1999"};
    static const int years[] = {126, -1, 99};
    static const int months[] = {0, -1, 0};
    static const int days[] = {2, -1, 31};
    static const int hours[] = {-1, 23, -1};
    static const int mins[] = {-1, 59, -1};
    static const int secs[] = {-1, 1, -1};
    const int total = sizeof(inputs) / sizeof(inputs[0]);
    for (int i = 0; i < total; i++) {
        struct tm *result = getdate(inputs[i]);
        EXPECT_PTRNE("getdate_1500", result, NULL);
        if (years[i] >= 0) {
            EXPECT_EQ("getdate_1500", result->tm_year, years[i]);
        }
        if (months[i] >= 0) {
            EXPECT_EQ("getdate_1500", result->tm_mon, months[i]);
        }
        if (days[i] >= 0) {
            EXPECT_EQ("getdate_1500", result->tm_mday, days[i]);
        }
        if (hours[i] >= 0) {
            EXPECT_EQ("getdate_1500", result->tm_hour, hours[i]);
        }
        if (mins[i] >= 0) {
            EXPECT_EQ("getdate_1500", result->tm_min, mins[i]);
        }
        if (secs[i] >= 0) {
            EXPECT_EQ("getdate_1500", result->tm_sec, secs[i]);
        }
    }
}

/**
 * @tc.name      : getdate_1600
 * @tc.desc      : empty template lines do not match any input
 * @tc.level     : Level 2
 */
void getdate_1600(void)
{
    const char *template = "\n\n";
    int rc = write_template_file(GETDATE_MSK1_PATH, template);
    EXPECT_EQ("getdate_1600", rc, 0);
    setenv("DATEMSK", GETDATE_MSK1_PATH, 1);
    struct tm *result = getdate("2026-06-15");
    EXPECT_PTREQ("getdate_1600", result, NULL);
    EXPECT_EQ("getdate_1600", getdate_err, GETDATE_ERR_NO_MATCH);
}

/**
 * @tc.name      : getdate_1700
 * @tc.desc      : DATEMSK can be switched between template files
 * @tc.level     : Level 1
 */
void getdate_1700(void)
{
    const char *template1 = "%Y-%m-%d\n";
    const char *template2 = "%d/%m/%Y\n";
    int rc = write_template_file(GETDATE_MSK1_PATH, template1);
    EXPECT_EQ("getdate_1700", rc, 0);
    rc = write_template_file(GETDATE_MSK2_PATH, template2);
    EXPECT_EQ("getdate_1700", rc, 0);
    setenv("DATEMSK", GETDATE_MSK1_PATH, 1);
    struct tm *from1 = getdate("2026-06-15");
    EXPECT_PTRNE("getdate_1700", from1, NULL);
    EXPECT_EQ("getdate_1700", from1->tm_mday, 15);
    setenv("DATEMSK", GETDATE_MSK2_PATH, 1);
    struct tm *from2 = getdate("05/11/2026");
    EXPECT_PTRNE("getdate_1700", from2, NULL);
    EXPECT_EQ("getdate_1700", from2->tm_mday, 5);
    EXPECT_EQ("getdate_1700", from2->tm_mon, 10);
}

int main(int argc, char *argv[])
{
    getdate_0100();
    getdate_0200();
    getdate_0300();
    getdate_0400();
    getdate_0500();
    getdate_0600();
    getdate_0700();
    getdate_0800();
    getdate_0900();
    getdate_1000();
    getdate_1100();
    getdate_1200();
    getdate_1300();
    getdate_1400();
    getdate_1500();
    getdate_1600();
    getdate_1700();
    return t_status;
}
