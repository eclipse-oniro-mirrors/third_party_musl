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
#include <stdlib.h>
#include <string.h>
#include <wchar.h>

#include "functionalext.h"

/**
 * @tc.name      : mbsrtowcs_extra_0100
 * @tc.desc      : Verify mbsrtowcs converts an ASCII string and stores a null wide character.
 * @tc.level     : Level 0
 */
void mbsrtowcs_extra_0100(void)
{
    const char *src = "hello";
    wchar_t dst[16];
    mbstate_t st = {0};

    EXPECT_EQ("mbsrtowcs_extra_0100", (long)mbsrtowcs(dst, &src, 15, &st), 5);
    EXPECT_EQ("mbsrtowcs_extra_0100", dst[0], L'h');
    EXPECT_EQ("mbsrtowcs_extra_0100", dst[1], L'e');
    EXPECT_EQ("mbsrtowcs_extra_0100", dst[2], L'l');
    EXPECT_EQ("mbsrtowcs_extra_0100", dst[3], L'l');
    EXPECT_EQ("mbsrtowcs_extra_0100", dst[4], L'o');
    EXPECT_EQ("mbsrtowcs_extra_0100", dst[5], L'\0');
    EXPECT_PTREQ("mbsrtowcs_extra_0100", src, NULL);
}

/**
 * @tc.name      : mbsrtowcs_extra_0200
 * @tc.desc      : Verify mbsrtowcs truncates at the limit and advances src to the remainder.
 * @tc.level     : Level 1
 */
void mbsrtowcs_extra_0200(void)
{
    const char *src = "abcdef";
    wchar_t dst[16];
    mbstate_t st = {0};

    EXPECT_EQ("mbsrtowcs_extra_0200", (long)mbsrtowcs(dst, &src, 3, &st), 3);
    EXPECT_EQ("mbsrtowcs_extra_0200", dst[0], L'a');
    EXPECT_EQ("mbsrtowcs_extra_0200", dst[1], L'b');
    EXPECT_EQ("mbsrtowcs_extra_0200", dst[2], L'c');
    EXPECT_STREQ("mbsrtowcs_extra_0200", src, "def");
}

/**
 * @tc.name      : mbsrtowcs_extra_0300
 * @tc.desc      : Verify mbsrtowcs counts the full length when dst is a null pointer.
 * @tc.level     : Level 1
 */
void mbsrtowcs_extra_0300(void)
{
    const char *src = "hello world";
    mbstate_t st = {0};

    EXPECT_EQ("mbsrtowcs_extra_0300", (long)mbsrtowcs(NULL, &src, 32, &st), 11);
}

/**
 * @tc.name      : mbsrtowcs_extra_0400
 * @tc.desc      : Verify mbsrtowcs converts an empty string to a single null wide character.
 * @tc.level     : Level 0
 */
void mbsrtowcs_extra_0400(void)
{
    const char *src = "";
    wchar_t dst[4];
    mbstate_t st = {0};

    EXPECT_EQ("mbsrtowcs_extra_0400", (long)mbsrtowcs(dst, &src, 3, &st), 0);
    EXPECT_EQ("mbsrtowcs_extra_0400", dst[0], L'\0');
    EXPECT_PTREQ("mbsrtowcs_extra_0400", src, NULL);
}

/**
 * @tc.name      : mbsrtowcs_extra_0500
 * @tc.desc      : Verify mbsrtowcs reports EILSEQ for an invalid multibyte sequence.
 * @tc.level     : Level 1
 */
void mbsrtowcs_extra_0500(void)
{
    const char *src = "ab\xff\xff";
    wchar_t dst[8];
    mbstate_t st = {0};

    errno = 0;
    EXPECT_EQ("mbsrtowcs_extra_0500", (long)mbsrtowcs(dst, &src, 7, &st), -1L);
    EXPECT_EQ("mbsrtowcs_extra_0500", errno, EILSEQ);
}

/**
 * @tc.name      : mbsrtowcs_extra_0600
 * @tc.desc      : Verify mbsrtowcs decodes multibyte UTF-8 text into the expected wide characters.
 * @tc.level     : Level 0
 */
void mbsrtowcs_extra_0600(void)
{
    const char *src = "a\xe6\x96\x87" "b";
    wchar_t dst[16];
    mbstate_t st = {0};

    EXPECT_EQ("mbsrtowcs_extra_0600", (long)mbsrtowcs(dst, &src, 15, &st), 3);
    EXPECT_EQ("mbsrtowcs_extra_0600", dst[0], L'a');
    EXPECT_EQ("mbsrtowcs_extra_0600", dst[1], 0x6587);
    EXPECT_EQ("mbsrtowcs_extra_0600", dst[2], L'b');
    EXPECT_EQ("mbsrtowcs_extra_0600", dst[3], L'\0');
    EXPECT_PTREQ("mbsrtowcs_extra_0600", src, NULL);
}

/**
 * @tc.name      : mbsrtowcs_extra_0700
 * @tc.desc      : Verify counting mode and converting mode agree on the corpus lengths.
 * @tc.level     : Level 1
 */
void mbsrtowcs_extra_0700(void)
{
    static const char *corpus[] = {
        "", "a", "ab", "hello world", "0123456789",
        "a\xe6\x96\x87" "b\xe6\x96\x87" "c",
    };
    size_t i;

    for (i = 0; i < sizeof(corpus) / sizeof(corpus[0]); i++) {
        const char *s1 = corpus[i];
        const char *s2 = corpus[i];
        wchar_t buf[64];
        mbstate_t st1 = {0};
        mbstate_t st2 = {0};

        EXPECT_EQ("mbsrtowcs_extra_0700", mbsrtowcs(NULL, &s1, 64, &st1),
                  mbsrtowcs(buf, &s2, 63, &st2));
        EXPECT_PTREQ("mbsrtowcs_extra_0700", s2, NULL);
    }
}

/**
 * @tc.name      : mbsrtowcs_extra_0800
 * @tc.desc      : Verify mbsrtowcs converts nothing when the limit is zero.
 * @tc.level     : Level 2
 */
void mbsrtowcs_extra_0800(void)
{
    const char *src = "abc";
    wchar_t dst[8];
    mbstate_t st = {0};

    dst[0] = L'X';
    EXPECT_EQ("mbsrtowcs_extra_0800", (long)mbsrtowcs(dst, &src, 0, &st), 0);
    EXPECT_EQ("mbsrtowcs_extra_0800", dst[0], L'X');
    EXPECT_STREQ("mbsrtowcs_extra_0800", src, "abc");
}

/**
 * @tc.name      : mbsrtowcs_extra_0900
 * @tc.desc      : Verify mbsrtowcs converts a one hundred byte generated string.
 * @tc.level     : Level 1
 */
void mbsrtowcs_extra_0900(void)
{
    char bytes[101];
    wchar_t dst[128];
    mbstate_t st = {0};
    const char *src = bytes;
    int i;

    for (i = 0; i < 100; i++) {
        bytes[i] = (char)('a' + i % 26);
    }
    bytes[100] = '\0';
    EXPECT_EQ("mbsrtowcs_extra_0900", (long)mbsrtowcs(dst, &src, 127, &st), 100);
    EXPECT_EQ("mbsrtowcs_extra_0900", dst[0], L'a');
    EXPECT_EQ("mbsrtowcs_extra_0900", dst[9], L'j');
    EXPECT_EQ("mbsrtowcs_extra_0900", dst[99], L'v');
    EXPECT_PTREQ("mbsrtowcs_extra_0900", src, NULL);
}

/**
 * @tc.name      : mbsrtowcs_extra_1000
 * @tc.desc      : Verify a truncated conversion can be resumed with the remaining input.
 * @tc.level     : Level 2
 */
void mbsrtowcs_extra_1000(void)
{
    const char *src = "abcdefg";
    wchar_t first[4];
    wchar_t second[8];
    mbstate_t st = {0};

    EXPECT_EQ("mbsrtowcs_extra_1000", (long)mbsrtowcs(first, &src, 3, &st), 3);
    EXPECT_STREQ("mbsrtowcs_extra_1000", src, "defg");
    EXPECT_EQ("mbsrtowcs_extra_1000", (long)mbsrtowcs(second, &src, 7, &st), 4);
    EXPECT_EQ("mbsrtowcs_extra_1000", second[0], L'd');
    EXPECT_EQ("mbsrtowcs_extra_1000", second[3], L'g');
    EXPECT_PTREQ("mbsrtowcs_extra_1000", src, NULL);
}

int main(void)
{
    mbsrtowcs_extra_0100();
    mbsrtowcs_extra_0200();
    mbsrtowcs_extra_0300();
    mbsrtowcs_extra_0400();
    mbsrtowcs_extra_0500();
    mbsrtowcs_extra_0600();
    mbsrtowcs_extra_0700();
    mbsrtowcs_extra_0800();
    mbsrtowcs_extra_0900();
    mbsrtowcs_extra_1000();

    return t_status;
}
