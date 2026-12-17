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

#define ECVT_DIGITS_MAX 15

/**
 * @tc.name      : ecvt_0100
 * @tc.desc      : convert a positive floating point number with n=2
 * @tc.level     : Level 0
 */
void ecvt_0100(void)
{
    int dp = 0;
    int sign = 0;
    char *digits = ecvt(123.456, 2, &dp, &sign);
    EXPECT_STREQ("ecvt_0100", digits, "12");
    EXPECT_EQ("ecvt_0100", dp, 3);
    EXPECT_EQ("ecvt_0100", sign, 0);
}

/**
 * @tc.name      : ecvt_0200
 * @tc.desc      : convert a positive floating point number with n=5
 * @tc.level     : Level 0
 */
void ecvt_0200(void)
{
    int dp = 0;
    int sign = 0;
    char *digits = ecvt(123.456, 5, &dp, &sign);
    EXPECT_STREQ("ecvt_0200", digits, "12346");
    EXPECT_EQ("ecvt_0200", dp, 3);
    EXPECT_EQ("ecvt_0200", sign, 0);
}

/**
 * @tc.name      : ecvt_0300
 * @tc.desc      : convert a positive floating point number with n=8
 * @tc.level     : Level 0
 */
void ecvt_0300(void)
{
    int dp = 0;
    int sign = 0;
    char *digits = ecvt(123.456, 8, &dp, &sign);
    EXPECT_STREQ("ecvt_0300", digits, "12345600");
    EXPECT_EQ("ecvt_0300", dp, 3);
    EXPECT_EQ("ecvt_0300", sign, 0);
}

/**
 * @tc.name      : ecvt_0400
 * @tc.desc      : sign flag is set for negative values
 * @tc.level     : Level 0
 */
void ecvt_0400(void)
{
    int dp = 0;
    int sign = 0;
    char *digits = ecvt(-123.456, 5, &dp, &sign);
    EXPECT_STREQ("ecvt_0400", digits, "12346");
    EXPECT_EQ("ecvt_0400", dp, 3);
    EXPECT_EQ("ecvt_0400", sign, 1);
}

/**
 * @tc.name      : ecvt_0500
 * @tc.desc      : sign flag is set for small negative values
 * @tc.level     : Level 0
 */
void ecvt_0500(void)
{
    int dp = 0;
    int sign = 0;
    char *digits = ecvt(-7.5, 5, &dp, &sign);
    EXPECT_STREQ("ecvt_0500", digits, "75000");
    EXPECT_EQ("ecvt_0500", dp, 1);
    EXPECT_EQ("ecvt_0500", sign, 1);
}

/**
 * @tc.name      : ecvt_0600
 * @tc.desc      : convert zero with several precisions
 * @tc.level     : Level 1
 */
void ecvt_0600(void)
{
    int dp = 0;
    int sign = 0;
    char *digits = ecvt(0.0, 2, &dp, &sign);
    EXPECT_STREQ("ecvt_0600", digits, "00");
    EXPECT_EQ("ecvt_0600", dp, 1);
    EXPECT_EQ("ecvt_0600", sign, 0);

    digits = ecvt(0.0, 5, &dp, &sign);
    EXPECT_STREQ("ecvt_0600", digits, "00000");
    EXPECT_EQ("ecvt_0600", dp, 1);
    EXPECT_EQ("ecvt_0600", sign, 0);

    digits = ecvt(0.0, 8, &dp, &sign);
    EXPECT_STREQ("ecvt_0600", digits, "00000000");
    EXPECT_EQ("ecvt_0600", dp, 1);
    EXPECT_EQ("ecvt_0600", sign, 0);
}

/**
 * @tc.name      : ecvt_0700
 * @tc.desc      : decimal point position is negative for small values
 * @tc.level     : Level 1
 */
void ecvt_0700(void)
{
    int dp = 0;
    int sign = 0;
    char *digits = ecvt(0.000123456, 5, &dp, &sign);
    EXPECT_STREQ("ecvt_0700", digits, "12346");
    EXPECT_EQ("ecvt_0700", dp, -3);
    EXPECT_EQ("ecvt_0700", sign, 0);
}

/**
 * @tc.name      : ecvt_0800
 * @tc.desc      : rounding crosses a decade boundary
 * @tc.level     : Level 1
 */
void ecvt_0800(void)
{
    int dp = 0;
    int sign = 0;
    char *digits = ecvt(9.995, 2, &dp, &sign);
    EXPECT_STREQ("ecvt_0800", digits, "10");
    EXPECT_EQ("ecvt_0800", dp, 2);
    EXPECT_EQ("ecvt_0800", sign, 0);

    digits = ecvt(9.995, 5, &dp, &sign);
    EXPECT_STREQ("ecvt_0800", digits, "99950");
    EXPECT_EQ("ecvt_0800", dp, 1);
    EXPECT_EQ("ecvt_0800", sign, 0);
}

/**
 * @tc.name      : ecvt_0900
 * @tc.desc      : very small values keep negative decimal point position
 * @tc.level     : Level 1
 */
void ecvt_0900(void)
{
    int dp = 0;
    int sign = 0;
    char *digits = ecvt(1e-10, 5, &dp, &sign);
    EXPECT_STREQ("ecvt_0900", digits, "10000");
    EXPECT_EQ("ecvt_0900", dp, -9);
    EXPECT_EQ("ecvt_0900", sign, 0);
}

/**
 * @tc.name      : ecvt_1000
 * @tc.desc      : large values have large decimal point position
 * @tc.level     : Level 0
 */
void ecvt_1000(void)
{
    int dp = 0;
    int sign = 0;
    char *digits = ecvt(123456789.123, 5, &dp, &sign);
    EXPECT_STREQ("ecvt_1000", digits, "12346");
    EXPECT_EQ("ecvt_1000", dp, 9);
    EXPECT_EQ("ecvt_1000", sign, 0);

    digits = ecvt(123456789.123, 8, &dp, &sign);
    EXPECT_STREQ("ecvt_1000", digits, "12345679");
    EXPECT_EQ("ecvt_1000", dp, 9);
    EXPECT_EQ("ecvt_1000", sign, 0);
}

/**
 * @tc.name      : ecvt_1100
 * @tc.desc      : pi is converted with rounding at each precision
 * @tc.level     : Level 0
 */
void ecvt_1100(void)
{
    int dp = 0;
    int sign = 0;
    char *digits = ecvt(3.141592653589793, 2, &dp, &sign);
    EXPECT_STREQ("ecvt_1100", digits, "31");
    EXPECT_EQ("ecvt_1100", dp, 1);
    EXPECT_EQ("ecvt_1100", sign, 0);

    digits = ecvt(3.141592653589793, 5, &dp, &sign);
    EXPECT_STREQ("ecvt_1100", digits, "31416");
    EXPECT_EQ("ecvt_1100", dp, 1);
    EXPECT_EQ("ecvt_1100", sign, 0);

    digits = ecvt(3.141592653589793, 8, &dp, &sign);
    EXPECT_STREQ("ecvt_1100", digits, "31415927");
    EXPECT_EQ("ecvt_1100", dp, 1);
    EXPECT_EQ("ecvt_1100", sign, 0);
}

/**
 * @tc.name      : ecvt_1200
 * @tc.desc      : request larger than supported precision is clamped to 15
 * @tc.level     : Level 1
 */
void ecvt_1200(void)
{
    int dp = 0;
    int sign = 0;
    char *digits = ecvt(123.456, 20, &dp, &sign);
    EXPECT_STREQ("ecvt_1200", digits, "123456000000000");
    EXPECT_EQ("ecvt_1200", dp, 3);
    EXPECT_EQ("ecvt_1200", sign, 0);
}

/**
 * @tc.name      : ecvt_1300
 * @tc.desc      : non positive n is clamped to 15 digits
 * @tc.level     : Level 1
 */
void ecvt_1300(void)
{
    int dp = 0;
    int sign = 0;
    char *digits = ecvt(123.456, 0, &dp, &sign);
    EXPECT_STREQ("ecvt_1300", digits, "123456000000000");
    EXPECT_EQ("ecvt_1300", dp, 3);
    EXPECT_EQ("ecvt_1300", sign, 0);

    digits = ecvt(123.456, -3, &dp, &sign);
    EXPECT_STREQ("ecvt_1300", digits, "123456000000000");
    EXPECT_EQ("ecvt_1300", dp, 3);
    EXPECT_EQ("ecvt_1300", sign, 0);
}

/**
 * @tc.name      : ecvt_1400
 * @tc.desc      : clamped precision equals an explicit 15 digit request
 * @tc.level     : Level 1
 */
void ecvt_1400(void)
{
    int dp1 = 0;
    int dp2 = 0;
    int sign1 = 0;
    int sign2 = 0;
    char *digits1 = ecvt(3.141592653589793, ECVT_DIGITS_MAX, &dp1, &sign1);
    char *digits2 = ecvt(3.141592653589793, ECVT_DIGITS_MAX + 5, &dp2, &sign2);
    EXPECT_STREQ("ecvt_1400", digits1, digits2);
    EXPECT_EQ("ecvt_1400", dp1, dp2);
    EXPECT_EQ("ecvt_1400", sign1, sign2);
}

/**
 * @tc.name      : ecvt_1500
 * @tc.desc      : returned pointer is a shared static buffer across calls
 * @tc.level     : Level 1
 */
void ecvt_1500(void)
{
    int dp = 0;
    int sign = 0;
    char *first = ecvt(123.456, 5, &dp, &sign);
    char *second = ecvt(654.321, 5, &dp, &sign);
    EXPECT_PTREQ("ecvt_1500", first, second);
    EXPECT_STREQ("ecvt_1500", second, "65432");
    EXPECT_EQ("ecvt_1500", dp, 3);
    EXPECT_EQ("ecvt_1500", sign, 0);
}

/**
 * @tc.name      : ecvt_1600
 * @tc.desc      : successive calls overwrite the shared buffer content
 * @tc.level     : Level 1
 */
void ecvt_1600(void)
{
    int dp = 0;
    int sign = 0;
    char keep[32];
    char *digits = ecvt(123456.789, 5, &dp, &sign);
    strcpy(keep, digits);
    EXPECT_STREQ("ecvt_1600", keep, "12346");
    digits = ecvt(2.5, 5, &dp, &sign);
    EXPECT_STREQ("ecvt_1600", digits, "25000");
    EXPECT_STRNE("ecvt_1600", digits, keep);
}

/**
 * @tc.name      : ecvt_1700
 * @tc.desc      : digit string length matches the requested precision
 * @tc.level     : Level 1
 */
void ecvt_1700(void)
{
    int dp = 0;
    int sign = 0;
    for (int n = 1; n <= ECVT_DIGITS_MAX; n++) {
        char *digits = ecvt(123.456, n, &dp, &sign);
        EXPECT_EQ("ecvt_1700", (int)strlen(digits), n);
        EXPECT_EQ("ecvt_1700", dp, 3);
        EXPECT_EQ("ecvt_1700", sign, 0);
    }
}

/**
 * @tc.name      : ecvt_1800
 * @tc.desc      : table driven conversions verify digits, dp and sign
 * @tc.level     : Level 0
 */
void ecvt_1800(void)
{
    struct ecvt_case {
        double value;
        int ndigit;
        const char *digits;
        int dp;
        int sign;
    };
    static const struct ecvt_case cases[] = {
        {123.456, 2, "12", 3, 0},
        {123.456, 5, "12346", 3, 0},
        {123.456, 8, "12345600", 3, 0},
        {-123.456, 5, "12346", 3, 1},
        {0.0, 5, "00000", 1, 0},
        {0.000123456, 5, "12346", -3, 0},
        {9.995, 2, "10", 2, 0},
        {9.995, 5, "99950", 1, 0},
        {1e-10, 5, "10000", -9, 0},
        {123456789.123, 8, "12345679", 9, 0},
        {3.141592653589793, 8, "31415927", 1, 0},
        {-7.5, 5, "75000", 1, 1},
        {1.0, 5, "10000", 1, 0},
        {0.1, 5, "10000", 0, 0},
        {-0.00025, 3, "250", -3, 1},
        {999999.5, 6, "100000", 7, 0},
    };
    const int total = sizeof(cases) / sizeof(cases[0]);
    for (int i = 0; i < total; i++) {
        int dp = 0;
        int sign = 0;
        char *digits = ecvt(cases[i].value, cases[i].ndigit, &dp, &sign);
        EXPECT_STREQ("ecvt_1800", digits, cases[i].digits);
        EXPECT_EQ("ecvt_1800", dp, cases[i].dp);
        EXPECT_EQ("ecvt_1800", sign, cases[i].sign);
    }
}

/**
 * @tc.name      : ecvt_1900
 * @tc.desc      : negative zero reports sign flag with zero digits
 * @tc.level     : Level 2
 */
void ecvt_1900(void)
{
    int dp = 0;
    int sign = 0;
    char *digits = ecvt(-0.0, 5, &dp, &sign);
    EXPECT_STREQ("ecvt_1900", digits, "00000");
    EXPECT_EQ("ecvt_1900", dp, 1);
    EXPECT_EQ("ecvt_1900", sign, 1);
}

int main(int argc, char *argv[])
{
    ecvt_0100();
    ecvt_0200();
    ecvt_0300();
    ecvt_0400();
    ecvt_0500();
    ecvt_0600();
    ecvt_0700();
    ecvt_0800();
    ecvt_0900();
    ecvt_1000();
    ecvt_1100();
    ecvt_1200();
    ecvt_1300();
    ecvt_1400();
    ecvt_1500();
    ecvt_1600();
    ecvt_1700();
    ecvt_1800();
    ecvt_1900();
    return t_status;
}
