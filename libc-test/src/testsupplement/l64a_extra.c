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
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "functionalext.h"

static const char g_alphabet[] =
    "./0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";

static const struct {
    long value;
    const char *expected;
} g_map[] = {
    {0, ""}, {1, "/"}, {2, "0"}, {3, "1"}, {64, "./"}, {65, "//"},
    {100, "Y/"}, {1000, "cF"}, {4096, "../"}, {262144, ".../"},
    {16777216, "..../"}, {12345, "t.1"}, {54321, "lEB"},
    {INT_MAX, "zzzzz/"}, {INT_MIN, ".....0"}, {-1, "zzzzz1"},
    {-1000, "Okzzz1"},
};

/**
 * @tc.name      : l64a_extra_0100
 * @tc.desc      : Verify l64a produces the documented base-64 mappings for representative values.
 * @tc.level     : Level 0
 */
void l64a_extra_0100(void)
{
    size_t i;

    for (i = 0; i < sizeof(g_map) / sizeof(g_map[0]); i++) {
        EXPECT_STREQ("l64a_extra_0100", l64a(g_map[i].value), g_map[i].expected);
    }
}

/**
 * @tc.name      : l64a_extra_0200
 * @tc.desc      : Verify a64l(l64a(x)) round-trips representative values across the int32 range.
 * @tc.level     : Level 0
 */
void l64a_extra_0200(void)
{
    static const long values[] = {
        0, 1, 63, 64, 65, 4095, 4096, 12345, 54321, 100000, 1000000,
        1048576, 16777216, 1073741823, 1073741824, 2147483647,
        -2, -63, -64, -1000, -65536, -1073741824, -2147483647,
    };
    size_t i;

    for (i = 0; i < sizeof(values) / sizeof(values[0]); i++) {
        EXPECT_EQ("l64a_extra_0200", a64l(l64a(values[i])), values[i]);
    }
}

/**
 * @tc.name      : l64a_extra_0300
 * @tc.desc      : Verify a64l(l64a(x)) round-trips a dense low-value sweep.
 * @tc.level     : Level 1
 */
void l64a_extra_0300(void)
{
    int32_t i;

    for (i = 0; i < 4096; i++) {
        EXPECT_EQ("l64a_extra_0300", a64l(l64a(i)), i);
    }
}

/**
 * @tc.name      : l64a_extra_0400
 * @tc.desc      : Verify every character emitted by l64a belongs to the base-64 alphabet.
 * @tc.level     : Level 1
 */
void l64a_extra_0400(void)
{
    static const long values[] = {
        1, 2, 63, 64, 65, 4096, 12345, 54321, 1000000, -1000, -65536,
        2147483647, -2147483648,
    };
    size_t i;

    for (i = 0; i < sizeof(values) / sizeof(values[0]); i++) {
        const char *s = l64a(values[i]);
        const char *p;

        for (p = s; *p != '\0'; p++) {
            EXPECT_TRUE("l64a_extra_0400", strchr(g_alphabet, *p) != NULL);
        }
    }
}

/**
 * @tc.name      : l64a_extra_0500
 * @tc.desc      : Verify the l64a output length grows one digit per six bits and never exceeds six.
 * @tc.level     : Level 1
 */
void l64a_extra_0500(void)
{
    static const struct {
        long value;
        size_t len;
    } table[] = {
        {0, 0}, {1, 1}, {64, 2}, {4096, 3}, {262144, 4},
        {16777216, 5}, {1073741824, 6}, {-2147483648L, 6},
    };
    size_t i;

    for (i = 0; i < sizeof(table) / sizeof(table[0]); i++) {
        const char *s = l64a(table[i].value);
        size_t len = 0;

        while (s[len] != '\0') {
            len++;
        }
        EXPECT_EQ("l64a_extra_0500", len, table[i].len);
    }
}

/**
 * @tc.name      : l64a_extra_0600
 * @tc.desc      : Verify a64l decodes documented single and multi character encodings.
 * @tc.level     : Level 0
 */
void l64a_extra_0600(void)
{
    EXPECT_EQ("l64a_extra_0600", a64l(""), 0);
    EXPECT_EQ("l64a_extra_0600", a64l("."), 0);
    EXPECT_EQ("l64a_extra_0600", a64l("/"), 1);
    EXPECT_EQ("l64a_extra_0600", a64l("./"), 64);
    EXPECT_EQ("l64a_extra_0600", a64l("//"), 65);
    EXPECT_EQ("l64a_extra_0600", a64l("z"), 63);
    EXPECT_EQ("l64a_extra_0600", a64l("!"), 0);
    EXPECT_EQ("l64a_extra_0600", a64l("/!"), 1);
    EXPECT_EQ("l64a_extra_0600", a64l("zzzzz1"), -1L);
    EXPECT_EQ("l64a_extra_0600", a64l("zzzzz/"), (long)INT_MAX);
}

/**
 * @tc.name      : l64a_extra_0700
 * @tc.desc      : Verify l64a returns a shared static buffer that is overwritten by later calls.
 * @tc.level     : Level 2
 */
void l64a_extra_0700(void)
{
    char *first = l64a(-1);
    char *second = l64a(1);

    EXPECT_PTREQ("l64a_extra_0700", first, second);
    EXPECT_STREQ("l64a_extra_0700", first, "/");
}

/**
 * @tc.name      : l64a_extra_0800
 * @tc.desc      : Verify a64l consumes at most six characters and ignores any trailing input.
 * @tc.level     : Level 2
 */
void l64a_extra_0800(void)
{
    EXPECT_EQ("l64a_extra_0800", a64l("zzzzz1zz"), -1L);
    EXPECT_EQ("l64a_extra_0800", a64l("zzzzz1pppppppp"), -1L);
    EXPECT_EQ("l64a_extra_0800", a64l("//xxxxxx"), 65);
    EXPECT_EQ("l64a_extra_0800", a64l("zzzzz1"), a64l("zzzzz1zz"));
}

/**
 * @tc.name      : l64a_extra_0900
 * @tc.desc      : Verify a64l(l64a(x)) round-trips a deterministic pseudo-random value sweep.
 * @tc.level     : Level 1
 */
void l64a_extra_0900(void)
{
    unsigned long seed = 12345;
    int i;

    for (i = 0; i < 200; i++) {
        int32_t v = (int32_t)(seed & 0xffffffffUL);

        EXPECT_EQ("l64a_extra_0900", a64l(l64a(v)), v);
        seed = seed * 1103515245UL + 12345UL;
    }
}

/**
 * @tc.name      : l64a_extra_1000
 * @tc.desc      : Verify a64l(l64a(x)) round-trips every power of two and its negation.
 * @tc.level     : Level 1
 */
void l64a_extra_1000(void)
{
    int k;

    for (k = 0; k < 31; k++) {
        long v = 1L << k;
        int32_t n = -(1 << k);

        EXPECT_EQ("l64a_extra_1000", a64l(l64a(v)), v);
        EXPECT_EQ("l64a_extra_1000", a64l(l64a(n)), n);
    }
    EXPECT_EQ("l64a_extra_1000", a64l(l64a(INT32_MIN)), INT32_MIN);
    EXPECT_EQ("l64a_extra_1000", a64l(l64a(INT32_MAX)), INT32_MAX);
}

/**
 * @tc.name      : l64a_extra_1100
 * @tc.desc      : Verify a64l decodes every documented mapping back to its original value.
 * @tc.level     : Level 0
 */
void l64a_extra_1100(void)
{
    size_t i;

    for (i = 0; i < sizeof(g_map) / sizeof(g_map[0]); i++) {
        EXPECT_EQ("l64a_extra_1100", a64l(g_map[i].expected), g_map[i].value);
    }
}

int main(void)
{
    l64a_extra_0100();
    l64a_extra_0200();
    l64a_extra_0300();
    l64a_extra_0400();
    l64a_extra_0500();
    l64a_extra_0600();
    l64a_extra_0700();
    l64a_extra_0800();
    l64a_extra_0900();
    l64a_extra_1000();
    l64a_extra_1100();

    return t_status;
}
