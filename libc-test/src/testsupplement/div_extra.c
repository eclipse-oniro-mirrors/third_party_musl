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

#include <limits.h>
#include <stdlib.h>

#include "functionalext.h"

static const int g_num[] = {-100, -7, -1, 0, 1, 7, 100};
static const int g_den[] = {-13, -3, -2, -1, 1, 2, 3, 13};

static void check_invariants(const char *name, int n, int d, int q, int r)
{
    EXPECT_EQ(name, q * d + r, n);
    EXPECT_TRUE(name, r > -abs(d) && r < abs(d));
    EXPECT_TRUE(name, r == 0 || ((r < 0) == (n < 0)));
}

/**
 * @tc.name      : div_extra_0100
 * @tc.desc      : Verify div satisfies the quotient and remainder invariants over a sign matrix.
 * @tc.level     : Level 0
 */
void div_extra_0100(void)
{
    size_t i;
    size_t j;

    for (i = 0; i < sizeof(g_num) / sizeof(g_num[0]); i++) {
        for (j = 0; j < sizeof(g_den) / sizeof(g_den[0]); j++) {
            div_t d = div(g_num[i], g_den[j]);

            check_invariants("div_extra_0100", g_num[i], g_den[j], d.quot, d.rem);
        }
    }
}

/**
 * @tc.name      : div_extra_0200
 * @tc.desc      : Verify div produces the documented truncating quotient and remainder pairs.
 * @tc.level     : Level 0
 */
void div_extra_0200(void)
{
    static const struct {
        int num;
        int den;
        int quot;
        int rem;
    } table[] = {
        {7, 2, 3, 1}, {-7, 2, -3, -1}, {7, -2, -3, 1}, {-7, -2, 3, -1},
        {100, 7, 14, 2}, {-100, 7, -14, -2}, {100, -7, -14, 2},
        {-100, -7, 14, 2}, {1, 3, 0, 1}, {-1, 3, 0, -1},
        {0, 5, 0, 0}, {INT_MIN, 3, -715827882, -2}, {INT_MIN + 1, 3, -715827882, -1},
        {INT_MAX, 3, 715827882, 1},
    };
    size_t i;

    for (i = 0; i < sizeof(table) / sizeof(table[0]); i++) {
        div_t d = div(table[i].num, table[i].den);

        EXPECT_EQ("div_extra_0200", d.quot, table[i].quot);
        EXPECT_EQ("div_extra_0200", d.rem, table[i].rem);
    }
}

/**
 * @tc.name      : div_extra_0300
 * @tc.desc      : Verify div handles the int range corners without overflow.
 * @tc.level     : Level 1
 */
void div_extra_0300(void)
{
    div_t d;

    d = div(INT_MAX, 1);
    EXPECT_EQ("div_extra_0300", d.quot, INT_MAX);
    EXPECT_EQ("div_extra_0300", d.rem, 0);
    d = div(INT_MIN, 1);
    EXPECT_EQ("div_extra_0300", d.quot, INT_MIN);
    EXPECT_EQ("div_extra_0300", d.rem, 0);
    d = div(INT_MAX, 2);
    EXPECT_EQ("div_extra_0300", d.quot, 1073741823);
    EXPECT_EQ("div_extra_0300", d.rem, 1);
    d = div(INT_MIN, 2);
    EXPECT_EQ("div_extra_0300", d.quot, -1073741824);
    EXPECT_EQ("div_extra_0300", d.rem, 0);
    d = div(INT_MAX, INT_MAX);
    EXPECT_EQ("div_extra_0300", d.quot, 1);
    EXPECT_EQ("div_extra_0300", d.rem, 0);
    d = div(INT_MIN, INT_MIN);
    EXPECT_EQ("div_extra_0300", d.quot, 1);
    EXPECT_EQ("div_extra_0300", d.rem, 0);
}

/**
 * @tc.name      : div_extra_0400
 * @tc.desc      : Verify ldiv agrees with div and honours the same invariants on long operands.
 * @tc.level     : Level 0
 */
void div_extra_0400(void)
{
    size_t i;
    size_t j;

    for (i = 0; i < sizeof(g_num) / sizeof(g_num[0]); i++) {
        for (j = 0; j < sizeof(g_den) / sizeof(g_den[0]); j++) {
            div_t di = div(g_num[i], g_den[j]);
            ldiv_t dl = ldiv(g_num[i], g_den[j]);

            EXPECT_EQ("div_extra_0400", (int)dl.quot, di.quot);
            EXPECT_EQ("div_extra_0400", (int)dl.rem, di.rem);
            EXPECT_EQ("div_extra_0400", (int)(dl.quot * g_den[j] + dl.rem), g_num[i]);
            EXPECT_TRUE("div_extra_0400", dl.rem == 0 ||
                ((dl.rem < 0) == (g_num[i] < 0)));
        }
    }
}

/**
 * @tc.name      : div_extra_0500
 * @tc.desc      : Verify div returns a zero quotient and remainder for a zero numerator.
 * @tc.level     : Level 0
 */
void div_extra_0500(void)
{
    size_t j;

    for (j = 0; j < sizeof(g_den) / sizeof(g_den[0]); j++) {
        div_t d = div(0, g_den[j]);

        EXPECT_EQ("div_extra_0500", d.quot, 0);
        EXPECT_EQ("div_extra_0500", d.rem, 0);
    }
}

/**
 * @tc.name      : div_extra_0600
 * @tc.desc      : Verify div returns a zero remainder for exact multiples.
 * @tc.level     : Level 0
 */
void div_extra_0600(void)
{
    int d;

    for (d = 1; d <= 10; d++) {
        int n = 5 * d;

        EXPECT_EQ("div_extra_0600", div(n, d).quot, 5);
        EXPECT_EQ("div_extra_0600", div(n, d).rem, 0);
        EXPECT_EQ("div_extra_0600", div(-n, d).quot, -5);
        EXPECT_EQ("div_extra_0600", div(-n, d).rem, 0);
        EXPECT_EQ("div_extra_0600", div(n, -d).quot, -5);
        EXPECT_EQ("div_extra_0600", div(n, -d).rem, 0);
        EXPECT_EQ("div_extra_0600", div(-n, -d).quot, 5);
        EXPECT_EQ("div_extra_0600", div(-n, -d).rem, 0);
    }
}

/**
 * @tc.name      : div_extra_0700
 * @tc.desc      : Verify div by one and minus one acts as identity and negation.
 * @tc.level     : Level 0
 */
void div_extra_0700(void)
{
    static const int values[] = {-100, -7, -1, 1, 7, 100, 12345};
    size_t i;

    for (i = 0; i < sizeof(values) / sizeof(values[0]); i++) {
        div_t d = div(values[i], 1);

        EXPECT_EQ("div_extra_0700", d.quot, values[i]);
        EXPECT_EQ("div_extra_0700", d.rem, 0);
        d = div(values[i], -1);
        EXPECT_EQ("div_extra_0700", d.quot, -values[i]);
        EXPECT_EQ("div_extra_0700", d.rem, 0);
    }
}

/**
 * @tc.name      : div_extra_0800
 * @tc.desc      : Verify div invariants hold over an exhaustive small value sweep.
 * @tc.level     : Level 1
 */
void div_extra_0800(void)
{
    int n;
    int d;

    for (n = -9; n <= 9; n++) {
        for (d = -9; d <= 9; d++) {
            div_t r;

            if (d == 0) {
                continue;
            }
            r = div(n, d);
            check_invariants("div_extra_0800", n, d, r.quot, r.rem);
        }
    }
}

/**
 * @tc.name      : div_extra_0900
 * @tc.desc      : Verify div remainder agrees with the C remainder operator over a small sweep.
 * @tc.level     : Level 1
 */
void div_extra_0900(void)
{
    int n;
    int d;

    for (n = -20; n <= 20; n++) {
        for (d = -6; d <= 6; d++) {
            div_t r;

            if (d == 0) {
                continue;
            }
            r = div(n, d);
            EXPECT_EQ("div_extra_0900", r.quot, n / d);
            EXPECT_EQ("div_extra_0900", r.rem, n % d);
        }
    }
}

/**
 * @tc.name      : div_extra_1000
 * @tc.desc      : Verify div quotients support reconstructing the floor rounded division.
 * @tc.level     : Level 1
 */
void div_extra_1000(void)
{
    size_t i;
    size_t j;

    for (i = 0; i < sizeof(g_num) / sizeof(g_num[0]); i++) {
        for (j = 0; j < sizeof(g_den) / sizeof(g_den[0]); j++) {
            div_t r = div(g_num[i], g_den[j]);
            int floorq = r.quot;

            if (r.rem != 0 && ((r.rem < 0) != (g_den[j] < 0))) {
                floorq -= 1;
            }
            EXPECT_TRUE("div_extra_1000", g_den[j] > 0 ? floorq * g_den[j] <= g_num[i] :
                floorq * g_den[j] >= g_num[i]);
        }
    }
}

/**
 * @tc.name      : div_extra_1100
 * @tc.desc      : Verify lldiv honours the quotient and remainder invariants on long long operands.
 * @tc.level     : Level 0
 */
void div_extra_1100(void)
{
    static const long long num[] = {-1000000000000LL, -777, -1, 0, 1, 777,
        1000000000000LL, LLONG_MIN, LLONG_MAX};
    static const long long den[] = {-999999999999LL, -3, -1, 1, 3, 999999999999LL};
    size_t i;
    size_t j;

    for (i = 0; i < sizeof(num) / sizeof(num[0]); i++) {
        for (j = 0; j < sizeof(den) / sizeof(den[0]); j++) {
            lldiv_t r = lldiv(num[i], den[j]);

            if (num[i] == LLONG_MIN && den[j] == -1) {
                continue;
            }
            EXPECT_LONGLONGEQ("div_extra_1100", r.quot * den[j] + r.rem, num[i]);
            EXPECT_TRUE("div_extra_1100", r.rem == 0 ||
                ((r.rem < 0) == (num[i] < 0)));
            EXPECT_TRUE("div_extra_1100", r.rem > -den[j] && r.rem < den[j]);
        }
    }
}

/**
 * @tc.name      : div_extra_1200
 * @tc.desc      : Verify div produces exact quotients and remainders for a documented value table.
 * @tc.level     : Level 0
 */
void div_extra_1200(void)
{
    static const struct {
        int num;
        int den;
        int quot;
        int rem;
    } table[] = {
        {17, 5, 3, 2}, {-17, 5, -3, -2}, {17, -5, -3, 2}, {-17, -5, 3, -2},
        {1000, 3, 333, 1}, {999, 3, 333, 0}, {-999, 3, -333, 0},
        {-1000, 3, -333, -1}, {250, 4, 62, 2}, {-250, 4, -62, -2},
        {100, 6, 16, 4}, {-100, 6, -16, -4}, {12345, 10, 1234, 5},
        {-12345, 10, -1234, -5}, {365, 12, 30, 5}, {-365, 12, -30, -5},
        {720, 30, 24, 0}, {10000, 7, 1428, 4}, {-10000, 7, -1428, -4},
        {1, 4, 0, 1}, {-1, 4, 0, -1}, {60, 60, 1, 0}, {-60, 60, -1, 0},
        {86, 9, 9, 5},
        {-86, 9, -9, -5},
        {300, 7, 42, 6},
        {-300, 7, -42, -6},
        {55, 11, 5, 0},
        {2048, 100, 20, 48},
        {-2048, 100, -20, -48},
    };
    size_t i;

    for (i = 0; i < sizeof(table) / sizeof(table[0]); i++) {
        div_t d = div(table[i].num, table[i].den);

        EXPECT_EQ("div_extra_1200", d.quot, table[i].quot);
        EXPECT_EQ("div_extra_1200", d.rem, table[i].rem);
    }
}

/**
 * @tc.name      : div_extra_1300
 * @tc.desc      : Verify div supports successive halving of a value down to zero.
 * @tc.level     : Level 1
 */
void div_extra_1300(void)
{
    int value = 1000;
    int count = 0;

    while (value > 0) {
        div_t d = div(value, 2);

        EXPECT_TRUE("div_extra_1300", d.rem == 0 || d.rem == 1);
        EXPECT_EQ("div_extra_1300", d.quot * 2 + d.rem, value);
        value = d.quot;
        count++;
    }
    EXPECT_EQ("div_extra_1300", value, 0);
    EXPECT_EQ("div_extra_1300", count, 10);
}

/**
 * @tc.name      : div_extra_1400
 * @tc.desc      : Verify div extracts decimal digits from least to most significant.
 * @tc.level     : Level 1
 */
void div_extra_1400(void)
{
    static const int value = 9437;
    int v = value;
    int digits[4];
    int i;

    for (i = 0; i < 4; i++) {
        div_t d = div(v, 10);

        digits[i] = d.rem;
        v = d.quot;
    }
    EXPECT_EQ("div_extra_1400", v, 0);
    EXPECT_EQ("div_extra_1400", digits[0], 7);
    EXPECT_EQ("div_extra_1400", digits[1], 3);
    EXPECT_EQ("div_extra_1400", digits[2], 4);
    EXPECT_EQ("div_extra_1400", digits[3], 9);
}

/**
 * @tc.name      : div_extra_1500
 * @tc.desc      : Verify div yields plus and minus one quotients when dividing a value by itself.
 * @tc.level     : Level 1
 */
void div_extra_1500(void)
{
    static const int values[] = {-1234, -17, -1, 1, 17, 1234, 65535};
    size_t i;

    for (i = 0; i < sizeof(values) / sizeof(values[0]); i++) {
        int n = values[i];
        div_t pos = div(n, n);
        div_t neg = div(n, -n);

        EXPECT_EQ("div_extra_1500", pos.quot, 1);
        EXPECT_EQ("div_extra_1500", pos.rem, 0);
        EXPECT_EQ("div_extra_1500", neg.quot, -1);
        EXPECT_EQ("div_extra_1500", neg.rem, 0);
    }
}

int main(void)
{
    div_extra_0100();
    div_extra_0200();
    div_extra_0300();
    div_extra_0400();
    div_extra_0500();
    div_extra_0600();
    div_extra_0700();
    div_extra_0800();
    div_extra_0900();
    div_extra_1000();
    div_extra_1100();
    div_extra_1200();
    div_extra_1300();
    div_extra_1400();
    div_extra_1500();

    return t_status;
}
