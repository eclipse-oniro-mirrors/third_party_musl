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
#include <inttypes.h>
#include <stdlib.h>
#include <string.h>

#include "functionalext.h"

/**
 * @tc.name      : strtoimax_extra_0100
 * @tc.desc      : Verify strtoimax parses the string "10" in every base from 2 to 36.
 * @tc.level     : Level 0
 */
void strtoimax_extra_0100(void)
{
    int base;

    for (base = 2; base <= 36; base++) {
        char *end = NULL;
        intmax_t r = strtoimax("10", &end, base);

        EXPECT_EQ("strtoimax_extra_0100", r, (intmax_t)base);
        EXPECT_EQ("strtoimax_extra_0100", *end, '\0');
    }
}

/**
 * @tc.name      : strtoimax_extra_0200
 * @tc.desc      : Verify strtoimax honours the 0x and leading zero prefixes with base 16, 8 and 0.
 * @tc.level     : Level 0
 */
void strtoimax_extra_0200(void)
{
    char *end = NULL;

    EXPECT_EQ("strtoimax_extra_0200", strtoimax("0x1F", &end, 16), 31);
    EXPECT_EQ("strtoimax_extra_0200", strtoimax("0X1f", &end, 16), 31);
    EXPECT_EQ("strtoimax_extra_0200", strtoimax("1F", &end, 16), 31);
    EXPECT_EQ("strtoimax_extra_0200", strtoimax("0x10", &end, 0), 16);
    EXPECT_EQ("strtoimax_extra_0200", strtoimax("010", &end, 8), 8);
    EXPECT_EQ("strtoimax_extra_0200", strtoimax("010", &end, 10), 10);
    EXPECT_EQ("strtoimax_extra_0200", strtoimax("0", &end, 0), 0);
    EXPECT_EQ("strtoimax_extra_0200", strtoimax("07", &end, 0), 7);
    EXPECT_EQ("strtoimax_extra_0200", strtoimax("10", &end, 0), 10);
}

/**
 * @tc.name      : strtoimax_extra_0300
 * @tc.desc      : Verify strtoimax accepts upper and lower case letters up to base 36.
 * @tc.level     : Level 1
 */
void strtoimax_extra_0300(void)
{
    char *end = NULL;

    EXPECT_EQ("strtoimax_extra_0300", strtoimax("z", &end, 36), 35);
    EXPECT_EQ("strtoimax_extra_0300", strtoimax("Z", &end, 36), 35);
    EXPECT_EQ("strtoimax_extra_0300", strtoimax("zz", &end, 36), 1295);
    EXPECT_EQ("strtoimax_extra_0300", strtoimax("Zz", &end, 36), 1295);
    EXPECT_EQ("strtoimax_extra_0300", strtoimax("10", &end, 36), 36);
    EXPECT_EQ("strtoimax_extra_0300", strtoimax("y", &end, 36), 34);
    EXPECT_EQ("strtoimax_extra_0300", strtoimax("Y", &end, 36), 34);
}

/**
 * @tc.name      : strtoimax_extra_0400
 * @tc.desc      : Verify strtoimax skips each leading whitespace character of the C standard.
 * @tc.level     : Level 1
 */
void strtoimax_extra_0400(void)
{
    static const char wss[] = " \t\n\v\f\r";
    size_t i;

    for (i = 0; i < sizeof(wss) / sizeof(wss[0]) - 1; i++) {
        char buf[16];
        char *end = NULL;

        buf[0] = wss[i];
        buf[1] = ' ';
        buf[2] = ' ';
        buf[3] = '\0';
        strcat(buf, "42");
        EXPECT_EQ("strtoimax_extra_0400", strtoimax(buf, &end, 10), 42);
        EXPECT_EQ("strtoimax_extra_0400", *end, '\0');
    }
}

/**
 * @tc.name      : strtoimax_extra_0500
 * @tc.desc      : Verify strtoimax handles plus and minus signs and rejects combined signs.
 * @tc.level     : Level 0
 */
void strtoimax_extra_0500(void)
{
    char *end = NULL;

    EXPECT_EQ("strtoimax_extra_0500", strtoimax("+42", &end, 10), 42);
    EXPECT_EQ("strtoimax_extra_0500", strtoimax("-42", &end, 10), -42);
    EXPECT_EQ("strtoimax_extra_0500", strtoimax("  +7", &end, 10), 7);
    EXPECT_EQ("strtoimax_extra_0500", strtoimax("  -7", &end, 10), -7);
    EXPECT_EQ("strtoimax_extra_0500", strtoimax("+-1", &end, 10), 0);
    EXPECT_EQ("strtoimax_extra_0500", strtoimax("-+1", &end, 10), 0);
    EXPECT_EQ("strtoimax_extra_0500", strtoimax("+", &end, 10), 0);
    EXPECT_EQ("strtoimax_extra_0500", strtoimax("-", &end, 10), 0);
}

/**
 * @tc.name      : strtoimax_extra_0600
 * @tc.desc      : Verify strtoimax clamps to INTMAX_MAX and INTMAX_MIN and sets ERANGE.
 * @tc.level     : Level 0
 */
void strtoimax_extra_0600(void)
{
    char *end = NULL;

    errno = 0;
    EXPECT_EQ("strtoimax_extra_0600", strtoimax("9223372036854775808", &end, 10), INTMAX_MAX);
    EXPECT_EQ("strtoimax_extra_0600", errno, ERANGE);
    errno = 0;
    EXPECT_EQ("strtoimax_extra_0600", strtoimax("-9223372036854775809", &end, 10), INTMAX_MIN);
    EXPECT_EQ("strtoimax_extra_0600", errno, ERANGE);
    errno = 0;
    EXPECT_EQ("strtoimax_extra_0600", strtoimax("99999999999999999999999", &end, 10), INTMAX_MAX);
    EXPECT_EQ("strtoimax_extra_0600", errno, ERANGE);
    errno = 0;
    EXPECT_EQ("strtoimax_extra_0600", strtoimax("-99999999999999999999999", &end, 10), INTMAX_MIN);
    EXPECT_EQ("strtoimax_extra_0600", errno, ERANGE);
}

/**
 * @tc.name      : strtoimax_extra_0700
 * @tc.desc      : Verify strtoimax parses the exact INTMAX boundaries without ERANGE.
 * @tc.level     : Level 0
 */
void strtoimax_extra_0700(void)
{
    char *end = NULL;

    errno = 0;
    EXPECT_EQ("strtoimax_extra_0700", strtoimax("9223372036854775807", &end, 10), INTMAX_MAX);
    EXPECT_EQ("strtoimax_extra_0700", errno, 0);
    errno = 0;
    EXPECT_EQ("strtoimax_extra_0700", strtoimax("-9223372036854775808", &end, 10), INTMAX_MIN);
    EXPECT_EQ("strtoimax_extra_0700", errno, 0);
}

/**
 * @tc.name      : strtoimax_extra_0800
 * @tc.desc      : Verify endptr reports the first unconsumed character for mixed input.
 * @tc.level     : Level 1
 */
void strtoimax_extra_0800(void)
{
    const char *nptr = "12abc";
    const char *letters = "abc";
    char *end = NULL;

    EXPECT_EQ("strtoimax_extra_0800", strtoimax(nptr, &end, 10), 12);
    EXPECT_EQ("strtoimax_extra_0800", *end, 'a');
    EXPECT_EQ("strtoimax_extra_0800", end - nptr, 2);
    EXPECT_EQ("strtoimax_extra_0800", strtoimax(letters, &end, 10), 0);
    EXPECT_PTREQ("strtoimax_extra_0800", end, letters);
    EXPECT_EQ("strtoimax_extra_0800", strtoimax("", &end, 10), 0);
    EXPECT_EQ("strtoimax_extra_0800", strtoimax("  7x", &end, 10), 7);
    EXPECT_EQ("strtoimax_extra_0800", *end, 'x');
    EXPECT_EQ("strtoimax_extra_0800", strtoimax("7!", &end, 10), 7);
    EXPECT_EQ("strtoimax_extra_0800", *end, '!');
}

/**
 * @tc.name      : strtoimax_extra_0900
 * @tc.desc      : Verify strtoimax parses the string "100" as base squared for every base.
 * @tc.level     : Level 1
 */
void strtoimax_extra_0900(void)
{
    int base;

    for (base = 2; base <= 36; base++) {
        char *end = NULL;

        EXPECT_EQ("strtoimax_extra_0900", strtoimax("100", &end, base),
                  (intmax_t)base * base);
        EXPECT_EQ("strtoimax_extra_0900", *end, '\0');
    }
}

/**
 * @tc.name      : strtoimax_extra_1000
 * @tc.desc      : Verify strtoimax and strtol agree on long representable corpus values.
 * @tc.level     : Level 1
 */
void strtoimax_extra_1000(void)
{
    static const char *corpus[] = {
        "0", "1", "-1", "42", "-42", "12345", "-12345", "2147483647",
        "-2147483648", "4294967295",
    };
    size_t i;

    for (i = 0; i < sizeof(corpus) / sizeof(corpus[0]); i++) {
        char *e1 = NULL;
        char *e2 = NULL;

        EXPECT_EQ("strtoimax_extra_1000", strtoimax(corpus[i], &e1, 10),
                  (intmax_t)strtol(corpus[i], &e2, 10));
    }
}

int main(void)
{
    strtoimax_extra_0100();
    strtoimax_extra_0200();
    strtoimax_extra_0300();
    strtoimax_extra_0400();
    strtoimax_extra_0500();
    strtoimax_extra_0600();
    strtoimax_extra_0700();
    strtoimax_extra_0800();
    strtoimax_extra_0900();
    strtoimax_extra_1000();

    return t_status;
}
