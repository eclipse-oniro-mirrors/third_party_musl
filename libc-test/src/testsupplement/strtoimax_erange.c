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

#include <inttypes.h>

#include "functionalext.h"

/**
 * @tc.name      : strtoimax_erange_0100
 * @tc.desc      : Verify strtoimax saturates to INTMAX_MAX and sets errno to ERANGE on positive overflow.
 * @tc.level     : Level 2
 */
void strtoimax_erange_0100(void)
{
    intmax_t result;
    char *end = NULL;

    errno = 0;
    result = strtoimax("9223372036854775808", &end, 10);
    EXPECT_LONGLONGEQ("strtoimax_erange_0100", (long long)result, (long long)INTMAX_MAX);
    EXPECT_EQ("strtoimax_erange_0100", errno, ERANGE);
    EXPECT_EQ("strtoimax_erange_0100", *end, '\0');
}

/**
 * @tc.name      : strtoimax_erange_0200
 * @tc.desc      : Verify strtoimax saturates to INTMAX_MIN and sets errno to ERANGE on negative overflow.
 * @tc.level     : Level 2
 */
void strtoimax_erange_0200(void)
{
    intmax_t result;
    char *end = NULL;

    errno = 0;
    result = strtoimax("-9223372036854775809", &end, 10);
    EXPECT_LONGLONGEQ("strtoimax_erange_0200", (long long)result, (long long)INTMAX_MIN);
    EXPECT_EQ("strtoimax_erange_0200", errno, ERANGE);
    EXPECT_EQ("strtoimax_erange_0200", *end, '\0');
}

/**
 * @tc.name      : strtoimax_erange_0300
 * @tc.desc      : Verify strtoimax saturates to INTMAX_MAX and sets errno to ERANGE on hexadecimal overflow.
 * @tc.level     : Level 2
 */
void strtoimax_erange_0300(void)
{
    intmax_t result;
    char *end = NULL;

    errno = 0;
    result = strtoimax("0x10000000000000000", &end, 16);
    EXPECT_LONGLONGEQ("strtoimax_erange_0300", (long long)result, (long long)INTMAX_MAX);
    EXPECT_EQ("strtoimax_erange_0300", errno, ERANGE);
    EXPECT_EQ("strtoimax_erange_0300", *end, '\0');
}

/**
 * @tc.name      : strtoimax_erange_0400
 * @tc.desc      : Verify strtoimax parses the exact INTMAX_MAX and INTMAX_MIN boundaries without setting ERANGE.
 * @tc.level     : Level 0
 */
void strtoimax_erange_0400(void)
{
    intmax_t result;
    char *end = NULL;

    errno = 0;
    result = strtoimax("9223372036854775807", &end, 10);
    EXPECT_LONGLONGEQ("strtoimax_erange_0400", (long long)result, (long long)INTMAX_MAX);
    EXPECT_EQ("strtoimax_erange_0400", errno, 0);
    EXPECT_EQ("strtoimax_erange_0400", *end, '\0');

    errno = 0;
    result = strtoimax("-9223372036854775808", &end, 10);
    EXPECT_LONGLONGEQ("strtoimax_erange_0400", (long long)result, (long long)INTMAX_MIN);
    EXPECT_EQ("strtoimax_erange_0400", errno, 0);
    EXPECT_EQ("strtoimax_erange_0400", *end, '\0');
}

/**
 * @tc.name      : strtoumax_erange_0500
 * @tc.desc      : Verify strtoumax saturates to UINTMAX_MAX and sets errno to ERANGE on overflow.
 * @tc.level     : Level 2
 */
void strtoumax_erange_0500(void)
{
    uintmax_t result;
    char *end = NULL;

    errno = 0;
    result = strtoumax("18446744073709551616", &end, 10);
    EXPECT_LONGLONGEQ("strtoumax_erange_0500", (long long)result, (long long)UINTMAX_MAX);
    EXPECT_EQ("strtoumax_erange_0500", errno, ERANGE);
    EXPECT_EQ("strtoumax_erange_0500", *end, '\0');
}

/**
 * @tc.name      : strtoumax_erange_0600
 * @tc.desc      : Verify strtoumax parses the exact UINTMAX_MAX boundary without setting ERANGE.
 * @tc.level     : Level 0
 */
void strtoumax_erange_0600(void)
{
    uintmax_t result;
    char *end = NULL;

    errno = 0;
    result = strtoumax("18446744073709551615", &end, 10);
    EXPECT_LONGLONGEQ("strtoumax_erange_0600", (long long)result, (long long)UINTMAX_MAX);
    EXPECT_EQ("strtoumax_erange_0600", errno, 0);
    EXPECT_EQ("strtoumax_erange_0600", *end, '\0');
}

int main(void)
{
    strtoimax_erange_0100();
    strtoimax_erange_0200();
    strtoimax_erange_0300();
    strtoimax_erange_0400();
    strtoumax_erange_0500();
    strtoumax_erange_0600();

    return t_status;
}
