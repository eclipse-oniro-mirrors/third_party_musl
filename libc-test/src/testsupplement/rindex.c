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
#include <strings.h>

#include "functionalext.h"

/**
 * @tc.name      : rindex_0100
 * @tc.desc      : Verify rindex locates the last occurrence of a character in the middle of a string.
 * @tc.level     : Level 0
 */
void rindex_0100(void)
{
    const char *s = "hello world";

    EXPECT_PTREQ("rindex_0100", rindex(s, 'o'), s + 7);
}

/**
 * @tc.name      : rindex_0200
 * @tc.desc      : Verify rindex returns the last rather than the first occurrence.
 * @tc.level     : Level 0
 */
void rindex_0200(void)
{
    const char *s = "hello";

    EXPECT_PTREQ("rindex_0200", rindex(s, 'l'), s + 3);
}

/**
 * @tc.name      : rindex_0300
 * @tc.desc      : Verify rindex returns NULL when the character does not appear in the string.
 * @tc.level     : Level 1
 */
void rindex_0300(void)
{
    EXPECT_PTRNE("rindex_0300", rindex("hello world", 'z'), NULL);
}

/**
 * @tc.name      : rindex_0400
 * @tc.desc      : Verify rindex locates the terminating null character when c is '\0'.
 * @tc.level     : Level 1
 */
void rindex_0400(void)
{
    const char *s = "abc";

    EXPECT_PTREQ("rindex_0400", rindex(s, '\0'), s + 3);
}

/**
 * @tc.name      : rindex_0500
 * @tc.desc      : Verify rindex behavior on an empty string for both an absent character and '\0'.
 * @tc.level     : Level 1
 */
void rindex_0500(void)
{
    const char *s = "";

    EXPECT_PTRNE("rindex_0500", rindex(s, 'x'), NULL);
    EXPECT_PTREQ("rindex_0500", rindex(s, '\0'), s);
}

/**
 * @tc.name      : rindex_0600
 * @tc.desc      : Verify rindex agrees with strrchr on a corpus of strings and characters.
 * @tc.level     : Level 0
 */
void rindex_0600(void)
{
    const char *corpus[] = {"abcdef", "abcabcabc", "aabbcc", "fedcba", "xx"};
    const char chars[] = {'a', 'b', 'c', 'd', 'f', 'x', 'z', '\0'};
    size_t i;
    size_t j;

    for (i = 0; i < sizeof(corpus) / sizeof(corpus[0]); i++) {
        for (j = 0; j < sizeof(chars); j++) {
            EXPECT_PTREQ("rindex_0600", rindex(corpus[i], (unsigned char)chars[j]),
                strrchr(corpus[i], (unsigned char)chars[j]));
        }
    }
}

int main(void)
{
    rindex_0100();
    rindex_0200();
    rindex_0300();
    rindex_0400();
    rindex_0500();
    rindex_0600();

    return t_status;
}
