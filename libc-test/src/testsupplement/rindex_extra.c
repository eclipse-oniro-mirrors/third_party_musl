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

#include <string.h>

#include "functionalext.h"

/**
 * @tc.name      : rindex_extra_0100
 * @tc.desc      : Verify rindex finds the rightmost occurrence of each repeated character.
 * @tc.level     : Level 0
 */
void rindex_extra_0100(void)
{
    static char s[] = "abcabc";

    EXPECT_PTREQ("rindex_extra_0100", rindex(s, 'a'), &s[3]);
    EXPECT_PTREQ("rindex_extra_0100", rindex(s, 'b'), &s[4]);
    EXPECT_PTREQ("rindex_extra_0100", rindex(s, 'c'), &s[5]);
}

/**
 * @tc.name      : rindex_extra_0200
 * @tc.desc      : Verify rindex returns NULL when the character does not occur.
 * @tc.level     : Level 0
 */
void rindex_extra_0200(void)
{
    EXPECT_TRUE("rindex_extra_0200", rindex("hello", 'x') == NULL);
    EXPECT_TRUE("rindex_extra_0200", rindex("", 'a') == NULL);
    EXPECT_TRUE("rindex_extra_0200", rindex("abc", 'd') == NULL);
    EXPECT_TRUE("rindex_extra_0200", rindex("aabbcc", 'z') == NULL);
    EXPECT_TRUE("rindex_extra_0200", rindex("123", '9') == NULL);
}

/**
 * @tc.name      : rindex_extra_0300
 * @tc.desc      : Verify rindex matches the terminating null byte of a non empty or empty string.
 * @tc.level     : Level 1
 */
void rindex_extra_0300(void)
{
    static char s[] = "abc";
    static char empty[] = "";

    EXPECT_PTREQ("rindex_extra_0300", rindex(s, '\0'), &s[3]);
    EXPECT_PTREQ("rindex_extra_0300", rindex(empty, '\0'), &empty[0]);
}

/**
 * @tc.name      : rindex_extra_0400
 * @tc.desc      : Verify rindex and strrchr agree on every character of a corpus.
 * @tc.level     : Level 0
 */
void rindex_extra_0400(void)
{
    static const char *corpus[] = {"a", "ab", "abc", "aab", "zzyx", "banana", "mississippi"};
    size_t i;
    int c;

    for (i = 0; i < sizeof(corpus) / sizeof(corpus[0]); i++) {
        for (c = 1; c < 128; c++) {
            EXPECT_PTREQ("rindex_extra_0400", rindex(corpus[i], c),
                strrchr(corpus[i], c));
        }
    }
}

/**
 * @tc.name      : rindex_extra_0500
 * @tc.desc      : Verify rindex resolves the only character of a single character string.
 * @tc.level     : Level 0
 */
void rindex_extra_0500(void)
{
    static char s[] = "x";

    EXPECT_PTREQ("rindex_extra_0500", rindex(s, 'x'), &s[0]);
    EXPECT_TRUE("rindex_extra_0500", rindex(s, 'y') == NULL);
}

/**
 * @tc.name      : rindex_extra_0600
 * @tc.desc      : Verify rindex picks the last position when every character matches.
 * @tc.level     : Level 1
 */
void rindex_extra_0600(void)
{
    static char s[] = "aaaa";

    EXPECT_PTREQ("rindex_extra_0600", rindex(s, 'a'), &s[3]);
    EXPECT_PTREQ("rindex_extra_0600", rindex(s, '\0'), &s[4]);
}

/**
 * @tc.name      : rindex_extra_0700
 * @tc.desc      : Verify rindex locates each character of an ordered alphabet string.
 * @tc.level     : Level 0
 */
void rindex_extra_0700(void)
{
    static char s[] = "abcdef";
    int i;

    for (i = 0; i < 6; i++) {
        EXPECT_PTREQ("rindex_extra_0700", rindex(s, 'a' + i), &s[i]);
    }
    EXPECT_TRUE("rindex_extra_0700", rindex(s, 'g') == NULL);
}

/**
 * @tc.name      : rindex_extra_0800
 * @tc.desc      : Verify rindex prefers a later occurrence over the first one.
 * @tc.level     : Level 1
 */
void rindex_extra_0800(void)
{
    static char s[] = "xabx";

    EXPECT_PTREQ("rindex_extra_0800", rindex(s, 'x'), &s[3]);
    EXPECT_PTREQ("rindex_extra_0800", rindex(s, 'a'), &s[1]);
    EXPECT_PTREQ("rindex_extra_0800", rindex(s, 'b'), &s[2]);
    EXPECT_TRUE("rindex_extra_0800", rindex(s, 'z') == NULL);
}

/**
 * @tc.name      : rindex_extra_0900
 * @tc.desc      : Verify rindex finds the last copy of each letter in a tripled alphabet.
 * @tc.level     : Level 1
 */
void rindex_extra_0900(void)
{
    static char s[79];
    int i;

    for (i = 0; i < 3; i++) {
        memcpy(s + i * 26, "abcdefghijklmnopqrstuvwxyz", 26);
    }
    s[78] = '\0';
    for (i = 0; i < 26; i++) {
        EXPECT_PTREQ("rindex_extra_0900", rindex(s, 'a' + i), &s[52 + i]);
    }
}

/**
 * @tc.name      : rindex_extra_1000
 * @tc.desc      : Verify rindex returns a pointer inside the searched string for any hit.
 * @tc.level     : Level 1
 */
void rindex_extra_1000(void)
{
    static const char *corpus[] = {"haystack", "needle", "ababab", "xyz"};
    size_t i;
    int c;

    for (i = 0; i < sizeof(corpus) / sizeof(corpus[0]); i++) {
        const char *s = corpus[i];

        for (c = 'a'; c <= 'z'; c++) {
            const char *p = rindex(s, c);

            if (p != NULL) {
                EXPECT_TRUE("rindex_extra_1000", p >= s && p <= s + strlen(s));
                EXPECT_EQ("rindex_extra_1000", *p, c);
            }
        }
    }
}

int main(void)
{
    rindex_extra_0100();
    rindex_extra_0200();
    rindex_extra_0300();
    rindex_extra_0400();
    rindex_extra_0500();
    rindex_extra_0600();
    rindex_extra_0700();
    rindex_extra_0800();
    rindex_extra_0900();
    rindex_extra_1000();

    return t_status;
}
