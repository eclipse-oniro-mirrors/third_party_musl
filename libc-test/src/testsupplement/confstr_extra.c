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
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#include "functionalext.h"

/**
 * @tc.name      : confstr_extra_0100
 * @tc.desc      : Verify confstr returns the stable POSIX path value across repeated calls.
 * @tc.level     : Level 0
 */
void confstr_extra_0100(void)
{
    char buf[64];
    int i;

    for (i = 0; i < 3; i++) {
        memset(buf, 'Z', sizeof(buf));
        EXPECT_LONGEQ("confstr_extra_0100", confstr(_CS_PATH, buf, sizeof(buf)), 14L);
        EXPECT_STREQ("confstr_extra_0100", buf, "/bin:/usr/bin");
    }
}

/**
 * @tc.name      : confstr_extra_0200
 * @tc.desc      : Verify confstr reports the full value for an exact fit and truncates one byte short.
 * @tc.level     : Level 0
 */
void confstr_extra_0200(void)
{
    char buf[64];

    memset(buf, 'Z', sizeof(buf));
    EXPECT_LONGEQ("confstr_extra_0200", confstr(_CS_PATH, buf, 14), 14L);
    EXPECT_STREQ("confstr_extra_0200", buf, "/bin:/usr/bin");
    memset(buf, 'Z', sizeof(buf));
    EXPECT_LONGEQ("confstr_extra_0200", confstr(_CS_PATH, buf, 13), 14L);
    EXPECT_STREQ("confstr_extra_0200", buf, "/bin:/usr/bi");
    EXPECT_EQ("confstr_extra_0200", buf[12], '\0');
}

/**
 * @tc.name      : confstr_extra_0300
 * @tc.desc      : Verify confstr truncation preserves a null terminator and a value prefix.
 * @tc.level     : Level 1
 */
void confstr_extra_0300(void)
{
    static const size_t lens[] = {1, 2, 3, 5, 8};
    size_t i;

    for (i = 0; i < sizeof(lens) / sizeof(lens[0]); i++) {
        char buf[64];
        size_t len = lens[i];

        memset(buf, 'Z', sizeof(buf));
        EXPECT_LONGEQ("confstr_extra_0300", confstr(_CS_PATH, buf, len), 14L);
        EXPECT_EQ("confstr_extra_0300", buf[len - 1], '\0');
        EXPECT_EQ("confstr_extra_0300",
            strncmp(buf, "/bin:/usr/bin", len - 1), 0);
    }
}

/**
 * @tc.name      : confstr_extra_0400
 * @tc.desc      : Verify confstr rejects out of range names with EINVAL and a zero length.
 * @tc.level     : Level 0
 */
void confstr_extra_0400(void)
{
    static const int names[] = {-1, 37, 998, 999, 1000, 10000};
    char buf[64];
    size_t i;

    for (i = 0; i < sizeof(names) / sizeof(names[0]); i++) {
        size_t ret;

        errno = 0;
        ret = confstr(names[i], buf, sizeof(buf));
        EXPECT_LONGEQ("confstr_extra_0400", ret, 0L);
        EXPECT_EQ("confstr_extra_0400", errno, EINVAL);
    }
}

/**
 * @tc.name      : confstr_extra_0500
 * @tc.desc      : Verify confstr yields an empty string for a valid non path configuration name.
 * @tc.level     : Level 1
 */
void confstr_extra_0500(void)
{
    char buf[64];

    memset(buf, 'Z', sizeof(buf));
    EXPECT_LONGEQ("confstr_extra_0500",
        confstr(_CS_POSIX_V6_ILP32_OFF32_CFLAGS, buf, sizeof(buf)), 1L);
    EXPECT_EQ("confstr_extra_0500", buf[0], '\0');
}

/**
 * @tc.name      : confstr_extra_0600
 * @tc.desc      : Verify confstr leaves buffer bytes beyond the value untouched.
 * @tc.level     : Level 1
 */
void confstr_extra_0600(void)
{
    char buf[256];

    memset(buf, 'Z', sizeof(buf));
    EXPECT_LONGEQ("confstr_extra_0600", confstr(_CS_PATH, buf, sizeof(buf)), 14L);
    EXPECT_EQ("confstr_extra_0600", buf[14], 'Z');
    EXPECT_LONGEQ("confstr_extra_0600", confstr(_CS_PATH, buf, sizeof(buf)), 14L);
    EXPECT_EQ("confstr_extra_0600", buf[14], 'Z');
    EXPECT_STREQ("confstr_extra_0600", buf, "/bin:/usr/bin");
}

/**
 * @tc.name      : confstr_extra_0700
 * @tc.desc      : Verify confstr leaves errno unchanged on a successful query.
 * @tc.level     : Level 1
 */
void confstr_extra_0700(void)
{
    char buf[64];

    errno = 0;
    EXPECT_LONGEQ("confstr_extra_0700", confstr(_CS_PATH, buf, sizeof(buf)), 14L);
    EXPECT_EQ("confstr_extra_0700", errno, 0);
}

/**
 * @tc.name      : confstr_extra_0800
 * @tc.desc      : Verify confstr with a one byte buffer returns only the null terminator.
 * @tc.level     : Level 1
 */
void confstr_extra_0800(void)
{
    char buf[8];

    memset(buf, 'Z', sizeof(buf));
    EXPECT_LONGEQ("confstr_extra_0800", confstr(_CS_PATH, buf, 1), 14L);
    EXPECT_EQ("confstr_extra_0800", buf[0], '\0');
    EXPECT_EQ("confstr_extra_0800", buf[1], 'Z');
}

/**
 * @tc.name      : confstr_extra_0900
 * @tc.desc      : Verify confstr with a zero length buffer returns the required size without writing.
 * @tc.level     : Level 1
 */
void confstr_extra_0900(void)
{
    char buf[8];

    memset(buf, 'Z', sizeof(buf));
    EXPECT_LONGEQ("confstr_extra_0900", confstr(_CS_PATH, buf, 0), 14L);
    EXPECT_EQ("confstr_extra_0900", buf[0], 'Z');
}

/**
 * @tc.name      : confstr_extra_1000
 * @tc.desc      : Verify confstr accepts the small valid name range with an empty string value.
 * @tc.level     : Level 1
 */
void confstr_extra_1000(void)
{
    static const int names[] = {1, 5};
    char buf[64];
    size_t i;

    for (i = 0; i < sizeof(names) / sizeof(names[0]); i++) {
        memset(buf, 'Z', sizeof(buf));
        EXPECT_LONGEQ("confstr_extra_1000", confstr(names[i], buf, sizeof(buf)), 1L);
        EXPECT_EQ("confstr_extra_1000", buf[0], '\0');
    }
}

/**
 * @tc.name      : confstr_extra_1100
 * @tc.desc      : Verify confstr accepts names across the extended valid configuration window.
 * @tc.level     : Level 1
 */
void confstr_extra_1100(void)
{
    static const int names[] = {1116, 1120, 1130, 1140, 1150, 1151};
    char buf[64];
    size_t i;

    for (i = 0; i < sizeof(names) / sizeof(names[0]); i++) {
        memset(buf, 'Z', sizeof(buf));
        EXPECT_LONGEQ("confstr_extra_1100", confstr(names[i], buf, sizeof(buf)), 1L);
        EXPECT_EQ("confstr_extra_1100", buf[0], '\0');
    }
}

/**
 * @tc.name      : confstr_extra_1200
 * @tc.desc      : Verify confstr truncates a twelve byte request to eleven value characters.
 * @tc.level     : Level 1
 */
void confstr_extra_1200(void)
{
    char buf[64];

    memset(buf, 'Z', sizeof(buf));
    EXPECT_LONGEQ("confstr_extra_1200", confstr(_CS_PATH, buf, 12), 14L);
    EXPECT_STREQ("confstr_extra_1200", buf, "/bin:/usr/b");
    EXPECT_EQ("confstr_extra_1200", buf[11], '\0');
}

int main(void)
{
    confstr_extra_0100();
    confstr_extra_0200();
    confstr_extra_0300();
    confstr_extra_0400();
    confstr_extra_0500();
    confstr_extra_0600();
    confstr_extra_0700();
    confstr_extra_0800();
    confstr_extra_0900();
    confstr_extra_1000();
    confstr_extra_1100();
    confstr_extra_1200();

    return t_status;
}
