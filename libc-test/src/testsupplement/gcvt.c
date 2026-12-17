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

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "functionalext.h"

#define GCVT_BUF_SIZE 64

/**
 * @tc.name      : gcvt_0100
 * @tc.desc      : convert a regular floating point number to a string
 * @tc.level     : Level 0
 */
void gcvt_0100(void)
{
    char buf[GCVT_BUF_SIZE];
    char *ret = gcvt(123.456, 8, buf);
    EXPECT_STREQ("gcvt_0100", buf, "123.456");
    EXPECT_PTREQ("gcvt_0100", ret, buf);
}

/**
 * @tc.name      : gcvt_0200
 * @tc.desc      : low precision applies rounding to the string
 * @tc.level     : Level 0
 */
void gcvt_0200(void)
{
    char buf[GCVT_BUF_SIZE];
    (void)gcvt(123.456, 4, buf);
    EXPECT_STREQ("gcvt_0200", buf, "123.5");
}

/**
 * @tc.name      : gcvt_0300
 * @tc.desc      : more precision digits reproduce the input value
 * @tc.level     : Level 0
 */
void gcvt_0300(void)
{
    char buf[GCVT_BUF_SIZE];
    (void)gcvt(123.456, 12, buf);
    EXPECT_STREQ("gcvt_0300", buf, "123.456");
}

/**
 * @tc.name      : gcvt_0400
 * @tc.desc      : small values keep decimal notation when precision allows
 * @tc.level     : Level 1
 */
void gcvt_0400(void)
{
    char buf[GCVT_BUF_SIZE];
    (void)gcvt(0.000123456, 8, buf);
    EXPECT_STREQ("gcvt_0400", buf, "0.000123456");

    (void)gcvt(0.000123456, 4, buf);
    EXPECT_STREQ("gcvt_0400", buf, "0.0001235");
}

/**
 * @tc.name      : gcvt_0500
 * @tc.desc      : very large values switch to scientific notation
 * @tc.level     : Level 1
 */
void gcvt_0500(void)
{
    char buf[GCVT_BUF_SIZE];
    (void)gcvt(123456789012345.0, 4, buf);
    EXPECT_STREQ("gcvt_0500", buf, "1.235e+14");

    (void)gcvt(123456789012345.0, 8, buf);
    EXPECT_STREQ("gcvt_0500", buf, "1.2345679e+14");

    (void)gcvt(123456789012345.0, 12, buf);
    EXPECT_STREQ("gcvt_0500", buf, "1.23456789012e+14");
}

/**
 * @tc.name      : gcvt_0600
 * @tc.desc      : negative values keep the sign in the string
 * @tc.level     : Level 0
 */
void gcvt_0600(void)
{
    char buf[GCVT_BUF_SIZE];
    (void)gcvt(-3.14159265358979, 4, buf);
    EXPECT_STREQ("gcvt_0600", buf, "-3.142");

    (void)gcvt(-3.14159265358979, 8, buf);
    EXPECT_STREQ("gcvt_0600", buf, "-3.1415927");

    (void)gcvt(-3.14159265358979, 12, buf);
    EXPECT_STREQ("gcvt_0600", buf, "-3.14159265359");
}

/**
 * @tc.name      : gcvt_0700
 * @tc.desc      : extreme magnitudes use exponent notation
 * @tc.level     : Level 1
 */
void gcvt_0700(void)
{
    char buf[GCVT_BUF_SIZE];
    (void)gcvt(1e15, 4, buf);
    EXPECT_STREQ("gcvt_0700", buf, "1e+15");

    (void)gcvt(1e-14, 8, buf);
    EXPECT_STREQ("gcvt_0700", buf, "1e-14");
}

/**
 * @tc.name      : gcvt_0800
 * @tc.desc      : integral values render without exponent or fraction
 * @tc.level     : Level 0
 */
void gcvt_0800(void)
{
    char buf[GCVT_BUF_SIZE];
    (void)gcvt(42.0, 4, buf);
    EXPECT_STREQ("gcvt_0800", buf, "42");

    (void)gcvt(42.0, 8, buf);
    EXPECT_STREQ("gcvt_0800", buf, "42");

    (void)gcvt(42.0, 12, buf);
    EXPECT_STREQ("gcvt_0800", buf, "42");
}

/**
 * @tc.name      : gcvt_0900
 * @tc.desc      : zero renders as a single zero character
 * @tc.level     : Level 1
 */
void gcvt_0900(void)
{
    char buf[GCVT_BUF_SIZE];
    (void)gcvt(0.0, 4, buf);
    EXPECT_STREQ("gcvt_0900", buf, "0");

    (void)gcvt(0.0, 8, buf);
    EXPECT_STREQ("gcvt_0900", buf, "0");

    (void)gcvt(0.0, 12, buf);
    EXPECT_STREQ("gcvt_0900", buf, "0");
}

/**
 * @tc.name      : gcvt_1000
 * @tc.desc      : return value is the caller provided buffer
 * @tc.level     : Level 0
 */
void gcvt_1000(void)
{
    char buf[GCVT_BUF_SIZE];
    char *ret = gcvt(2.718281828, 9, buf);
    EXPECT_PTREQ("gcvt_1000", ret, buf);
}

/**
 * @tc.name      : gcvt_1100
 * @tc.desc      : buffer is nul terminated after conversion
 * @tc.level     : Level 1
 */
void gcvt_1100(void)
{
    char buf[GCVT_BUF_SIZE];
    memset(buf, 'z', sizeof(buf));
    (void)gcvt(1.5, 6, buf);
    size_t len = strlen(buf);
    EXPECT_EQ("gcvt_1100", (int)len, 3);
    EXPECT_EQ("gcvt_1100", buf[len], '\0');
}

/**
 * @tc.name      : gcvt_1200
 * @tc.desc      : successive conversions reuse the same buffer safely
 * @tc.level     : Level 1
 */
void gcvt_1200(void)
{
    char buf[GCVT_BUF_SIZE];
    (void)gcvt(123.456, 8, buf);
    EXPECT_STREQ("gcvt_1200", buf, "123.456");
    (void)gcvt(0.000123456, 8, buf);
    EXPECT_STREQ("gcvt_1200", buf, "0.000123456");
    (void)gcvt(-9.5, 4, buf);
    EXPECT_STREQ("gcvt_1200", buf, "-9.5");
}

/**
 * @tc.name      : gcvt_1300
 * @tc.desc      : rounding behaviour across several precisions
 * @tc.level     : Level 1
 */
void gcvt_1300(void)
{
    char buf[GCVT_BUF_SIZE];
    static const char *expected[] = {
        "123.5", "123.46", "123.456", "123.456", "123.456",
    };
    for (int i = 0; i < 5; i++) {
        (void)gcvt(123.456, 4 + i, buf);
        EXPECT_STREQ("gcvt_1300", buf, expected[i]);
    }
}

/**
 * @tc.name      : gcvt_1400
 * @tc.desc      : table driven conversions verify the formatted result
 * @tc.level     : Level 0
 */
void gcvt_1400(void)
{
    struct gcvt_case {
        double value;
        int ndigit;
        const char *expect;
    };
    static const struct gcvt_case cases[] = {
        {123.456, 4, "123.5"},
        {123.456, 8, "123.456"},
        {123.456, 12, "123.456"},
        {0.000123456, 4, "0.0001235"},
        {0.000123456, 8, "0.000123456"},
        {0.000123456, 12, "0.000123456"},
        {123456789012345.0, 4, "1.235e+14"},
        {123456789012345.0, 8, "1.2345679e+14"},
        {123456789012345.0, 12, "1.23456789012e+14"},
        {-3.14159265358979, 4, "-3.142"},
        {-3.14159265358979, 8, "-3.1415927"},
        {-3.14159265358979, 12, "-3.14159265359"},
        {1e15, 4, "1e+15"},
        {1e15, 8, "1e+15"},
        {1e15, 12, "1e+15"},
        {1e-14, 4, "1e-14"},
        {1e-14, 8, "1e-14"},
        {1e-14, 12, "1e-14"},
        {42.0, 4, "42"},
        {42.0, 8, "42"},
        {42.0, 12, "42"},
        {0.0, 4, "0"},
        {0.0, 8, "0"},
        {0.0, 12, "0"},
    };
    const int total = sizeof(cases) / sizeof(cases[0]);
    for (int i = 0; i < total; i++) {
        char buf[GCVT_BUF_SIZE];
        (void)gcvt(cases[i].value, cases[i].ndigit, buf);
        EXPECT_STREQ("gcvt_1400", buf, cases[i].expect);
    }
}

/**
 * @tc.name      : gcvt_1500
 * @tc.desc      : output round trips through strtod within precision
 * @tc.level     : Level 1
 */
void gcvt_1500(void)
{
    char buf[GCVT_BUF_SIZE];
    static const double values[] = {
        123.456, 0.000123456, -6543.219, 0.25, 999999.0, 2.5e-9,
    };
    const int total = sizeof(values) / sizeof(values[0]);
    for (int i = 0; i < total; i++) {
        (void)gcvt(values[i], 12, buf);
        double back = strtod(buf, NULL);
        double diff = back - values[i];
        if (diff < 0) {
            diff = -diff;
        }
        EXPECT_TRUE("gcvt_1500", diff < 1e-6 * (values[i] < 0 ? -values[i] : values[i]));
    }
}

int main(int argc, char *argv[])
{
    gcvt_0100();
    gcvt_0200();
    gcvt_0300();
    gcvt_0400();
    gcvt_0500();
    gcvt_0600();
    gcvt_0700();
    gcvt_0800();
    gcvt_0900();
    gcvt_1000();
    gcvt_1100();
    gcvt_1200();
    gcvt_1300();
    gcvt_1400();
    gcvt_1500();
    return t_status;
}
