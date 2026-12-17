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

#include <strings.h>
#include <string.h>
#include <locale.h>
#include "functionalext.h"

static int sign_of(int value)
{
    if (value > 0) {
        return 1;
    }
    if (value < 0) {
        return -1;
    }
    return 0;
}

/**
 * @tc.name      : strcasecmp_l_0100
 * @tc.desc      : equal strings compare to zero in the C locale
 * @tc.level     : Level 0
 */
void strcasecmp_l_0100(void)
{
    locale_t loc = newlocale(LC_ALL_MASK, "C", (locale_t)0);
    EXPECT_PTRNE("strcasecmp_l_0100", loc, (locale_t)0);
    int ret = strcasecmp_l("hello", "hello", loc);
    EXPECT_EQ("strcasecmp_l_0100", ret, 0);
    freelocale(loc);
}

/**
 * @tc.name      : strcasecmp_l_0200
 * @tc.desc      : case differences are ignored for equal letters
 * @tc.level     : Level 0
 */
void strcasecmp_l_0200(void)
{
    locale_t loc = newlocale(LC_ALL_MASK, "C", (locale_t)0);
    EXPECT_PTRNE("strcasecmp_l_0200", loc, (locale_t)0);
    EXPECT_EQ("strcasecmp_l_0200", strcasecmp_l("HELLO", "hello", loc), 0);
    EXPECT_EQ("strcasecmp_l_0200", strcasecmp_l("hello", "HELLO", loc), 0);
    EXPECT_EQ("strcasecmp_l_0200", strcasecmp_l("HeLLo", "hElLo", loc), 0);
    freelocale(loc);
}

/**
 * @tc.name      : strcasecmp_l_0300
 * @tc.desc      : earlier letters compare less than later ones
 * @tc.level     : Level 0
 */
void strcasecmp_l_0300(void)
{
    locale_t loc = newlocale(LC_ALL_MASK, "C", (locale_t)0);
    EXPECT_PTRNE("strcasecmp_l_0300", loc, (locale_t)0);
    int ret = strcasecmp_l("apple", "banana", loc);
    EXPECT_EQ("strcasecmp_l_0300", sign_of(ret), -1);
    ret = strcasecmp_l("banana", "apple", loc);
    EXPECT_EQ("strcasecmp_l_0300", sign_of(ret), 1);
    freelocale(loc);
}

/**
 * @tc.name      : strcasecmp_l_0400
 * @tc.desc      : sign follows the first differing character
 * @tc.level     : Level 0
 */
void strcasecmp_l_0400(void)
{
    locale_t loc = newlocale(LC_ALL_MASK, "C", (locale_t)0);
    EXPECT_PTRNE("strcasecmp_l_0400", loc, (locale_t)0);
    EXPECT_EQ("strcasecmp_l_0400", sign_of(strcasecmp_l("a", "b", loc)), -1);
    EXPECT_EQ("strcasecmp_l_0400", sign_of(strcasecmp_l("A", "b", loc)), -1);
    EXPECT_EQ("strcasecmp_l_0400", sign_of(strcasecmp_l("a", "B", loc)), -1);
    EXPECT_EQ("strcasecmp_l_0400", sign_of(strcasecmp_l("b", "a", loc)), 1);
    EXPECT_EQ("strcasecmp_l_0400", sign_of(strcasecmp_l("B", "a", loc)), 1);
    EXPECT_EQ("strcasecmp_l_0400", sign_of(strcasecmp_l("b", "A", loc)), 1);
    freelocale(loc);
}

/**
 * @tc.name      : strcasecmp_l_0500
 * @tc.desc      : a prefix compares less than its longer string
 * @tc.level     : Level 1
 */
void strcasecmp_l_0500(void)
{
    locale_t loc = newlocale(LC_ALL_MASK, "C", (locale_t)0);
    EXPECT_PTRNE("strcasecmp_l_0500", loc, (locale_t)0);
    EXPECT_EQ("strcasecmp_l_0500", sign_of(strcasecmp_l("abc", "abcd", loc)), -1);
    EXPECT_EQ("strcasecmp_l_0500", sign_of(strcasecmp_l("abcd", "abc", loc)), 1);
    EXPECT_EQ("strcasecmp_l_0500", strcasecmp_l("abc", "abc", loc), 0);
    freelocale(loc);
}

/**
 * @tc.name      : strcasecmp_l_0600
 * @tc.desc      : empty strings compare equal to each other
 * @tc.level     : Level 1
 */
void strcasecmp_l_0600(void)
{
    locale_t loc = newlocale(LC_ALL_MASK, "C", (locale_t)0);
    EXPECT_PTRNE("strcasecmp_l_0600", loc, (locale_t)0);
    EXPECT_EQ("strcasecmp_l_0600", strcasecmp_l("", "", loc), 0);
    EXPECT_EQ("strcasecmp_l_0600", sign_of(strcasecmp_l("", "a", loc)), -1);
    EXPECT_EQ("strcasecmp_l_0600", sign_of(strcasecmp_l("a", "", loc)), 1);
    freelocale(loc);
}

/**
 * @tc.name      : strcasecmp_l_0700
 * @tc.desc      : digits and symbols compare by their ASCII value
 * @tc.level     : Level 1
 */
void strcasecmp_l_0700(void)
{
    locale_t loc = newlocale(LC_ALL_MASK, "C", (locale_t)0);
    EXPECT_PTRNE("strcasecmp_l_0700", loc, (locale_t)0);
    EXPECT_EQ("strcasecmp_l_0700", sign_of(strcasecmp_l("0", "9", loc)), -1);
    EXPECT_EQ("strcasecmp_l_0700", sign_of(strcasecmp_l("!", "/", loc)), -1);
    EXPECT_EQ("strcasecmp_l_0700", strcasecmp_l("123", "123", loc), 0);
    EXPECT_EQ("strcasecmp_l_0700", sign_of(strcasecmp_l("42a", "42b", loc)), -1);
    freelocale(loc);
}

/**
 * @tc.name      : strcasecmp_l_0800
 * @tc.desc      : the global locale object is accepted
 * @tc.level     : Level 1
 */
void strcasecmp_l_0800(void)
{
    int ret = strcasecmp_l("same", "SAME", LC_GLOBAL_LOCALE);
    EXPECT_EQ("strcasecmp_l_0800", ret, 0);
    ret = strcasecmp_l("AFTER", "before", LC_GLOBAL_LOCALE);
    EXPECT_EQ("strcasecmp_l_0800", sign_of(ret), -1);
}

/**
 * @tc.name      : strcasecmp_l_0900
 * @tc.desc      : results agree with strcasecmp on the same inputs
 * @tc.level     : Level 0
 */
void strcasecmp_l_0900(void)
{
    static const char *left[] = {"Alpha", "BETA", "gamma", "delta1", "EPSILON"};
    static const char *right[] = {"alpha", "beta", "GAMMA", "delta2", "zeta"};
    const int total = sizeof(left) / sizeof(left[0]);
    for (int i = 0; i < total; i++) {
        int a = strcasecmp(left[i], right[i]);
        int b = strcasecmp_l(left[i], right[i], LC_GLOBAL_LOCALE);
        EXPECT_EQ("strcasecmp_l_0900", sign_of(a), sign_of(b));
    }
}

/**
 * @tc.name      : strcasecmp_l_1000
 * @tc.desc      : a long mixed case string compares equal to its other case
 * @tc.level     : Level 1
 */
void strcasecmp_l_1000(void)
{
    locale_t loc = newlocale(LC_ALL_MASK, "C", (locale_t)0);
    EXPECT_PTRNE("strcasecmp_l_1000", loc, (locale_t)0);
    const char *a = "the Quick brown fox jumps over the lazy Dog 1234";
    const char *b = "THE qUICK BROWN FOX JUMPS OVER THE LAZY dOG 1234";
    EXPECT_EQ("strcasecmp_l_1000", strcasecmp_l(a, b, loc), 0);
    const char *c = "the Quick brown fox jumps over the lazy Dog 1235";
    EXPECT_EQ("strcasecmp_l_1000", sign_of(strcasecmp_l(a, c, loc)), -1);
    freelocale(loc);
}

/**
 * @tc.name      : strcasecmp_l_1100
 * @tc.desc      : locale created with duplocale behaves the same
 * @tc.level     : Level 1
 */
void strcasecmp_l_1100(void)
{
    locale_t first = newlocale(LC_ALL_MASK, "C", (locale_t)0);
    EXPECT_PTRNE("strcasecmp_l_1100", first, (locale_t)0);
    locale_t dup = duplocale(first);
    EXPECT_PTRNE("strcasecmp_l_1100", dup, (locale_t)0);
    int a = strcasecmp_l("sample", "SAMPLE", first);
    int b = strcasecmp_l("sample", "SAMPLE", dup);
    EXPECT_EQ("strcasecmp_l_1100", a, b);
    EXPECT_EQ("strcasecmp_l_1100", a, 0);
    freelocale(dup);
    freelocale(first);
}

/**
 * @tc.name      : strcasecmp_l_1200
 * @tc.desc      : uselocale switch keeps comparison results consistent
 * @tc.level     : Level 1
 */
void strcasecmp_l_1200(void)
{
    locale_t loc = newlocale(LC_ALL_MASK, "C", (locale_t)0);
    EXPECT_PTRNE("strcasecmp_l_1200", loc, (locale_t)0);
    locale_t old = uselocale(loc);
    EXPECT_PTRNE("strcasecmp_l_1200", old, (locale_t)0);
    int a = strcasecmp_l("mixed", "MIXED", loc);
    int b = strcasecmp("mixed", "MIXED");
    EXPECT_EQ("strcasecmp_l_1200", a, 0);
    EXPECT_EQ("strcasecmp_l_1200", b, 0);
    (void)uselocale(old);
    freelocale(loc);
}

/**
 * @tc.name      : strcasecmp_l_1300
 * @tc.desc      : sign matrix over the whole alphabet pairs
 * @tc.level     : Level 1
 */
void strcasecmp_l_1300(void)
{
    locale_t loc = newlocale(LC_ALL_MASK, "C", (locale_t)0);
    EXPECT_PTRNE("strcasecmp_l_1300", loc, (locale_t)0);
    for (char c = 'a'; c < 'z'; c++) {
        char left[2] = {c, '\0'};
        char right[2] = {(char)(c + 1), '\0'};
        EXPECT_EQ("strcasecmp_l_1300", sign_of(strcasecmp_l(left, right, loc)), -1);
        EXPECT_EQ("strcasecmp_l_1300", sign_of(strcasecmp_l(right, left, loc)), 1);
        char upper[2] = {(char)(c - 'a' + 'A'), '\0'};
        EXPECT_EQ("strcasecmp_l_1300", strcasecmp_l(left, upper, loc), 0);
    }
    freelocale(loc);
}

/**
 * @tc.name      : strcasecmp_l_1400
 * @tc.desc      : mixed case table driven sign assertions
 * @tc.level     : Level 0
 */
void strcasecmp_l_1400(void)
{
    struct cmp_case {
        const char *left;
        const char *right;
        int expect;
    };
    static const struct cmp_case cases[] = {
        {"same", "SAME", 0},
        {"apple", "Apple", 0},
        {"apple", "BANANA", -1},
        {"BANANA", "apple", 1},
        {"abc", "abd", -1},
        {"abd", "abc", 1},
        {"", "", 0},
        {"a", "", 1},
        {"", "a", -1},
        {"z1", "z2", -1},
        {"z2", "z1", 1},
        {"0x10", "0x2F", -1},
        {"HELLO WORLD", "hello world", 0},
        {"A", "a", 0},
        {"Z", "a", 1},
        {"a", "Z", -1},
        {"SAME-42", "same-42", 0},
    };
    const int total = sizeof(cases) / sizeof(cases[0]);
    for (int i = 0; i < total; i++) {
        int ret = strcasecmp_l(cases[i].left, cases[i].right, LC_GLOBAL_LOCALE);
        EXPECT_EQ("strcasecmp_l_1400", sign_of(ret), cases[i].expect);
    }
}

int main(int argc, char *argv[])
{
    strcasecmp_l_0100();
    strcasecmp_l_0200();
    strcasecmp_l_0300();
    strcasecmp_l_0400();
    strcasecmp_l_0500();
    strcasecmp_l_0600();
    strcasecmp_l_0700();
    strcasecmp_l_0800();
    strcasecmp_l_0900();
    strcasecmp_l_1000();
    strcasecmp_l_1100();
    strcasecmp_l_1200();
    strcasecmp_l_1300();
    strcasecmp_l_1400();
    return t_status;
}
