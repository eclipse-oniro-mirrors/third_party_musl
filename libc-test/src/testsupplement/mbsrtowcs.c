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

#include <locale.h>
#include <wchar.h>

#include "functionalext.h"

/**
 * @tc.name      : mbsrtowcs_0100
 * @tc.desc      : Verify mbsrtowcs converts a string and sets *src to NULL on completion.
 * @tc.level     : Level 0
 */
void mbsrtowcs_0100(void)
{
    const char *src = "hello";
    wchar_t wcs[16];
    size_t r;

    memset(wcs, 0, sizeof(wcs));
    r = mbsrtowcs(wcs, &src, 16, NULL);
    EXPECT_LONGEQ("mbsrtowcs_0100", (long)r, 5);
    EXPECT_TRUE("mbsrtowcs_0100", wcscmp(wcs, L"hello") == 0);
    EXPECT_PTREQ("mbsrtowcs_0100", src, NULL);
}

/**
 * @tc.name      : mbsrtowcs_0200
 * @tc.desc      : Verify mbsrtowcs with a NULL dst returns the required wide character count and leaves *src unchanged.
 * @tc.level     : Level 0
 */
void mbsrtowcs_0200(void)
{
    const char *orig = "hello";
    const char *src = orig;
    size_t r;

    r = mbsrtowcs(NULL, &src, 0, NULL);
    EXPECT_LONGEQ("mbsrtowcs_0200", (long)r, 5);
    EXPECT_PTREQ("mbsrtowcs_0200", src, orig);
}

/**
 * @tc.name      : mbsrtowcs_0300
 * @tc.desc      : Verify mbsrtowcs stops when the destination is full and a resumed call finishes the conversion.
 * @tc.level     : Level 1
 */
void mbsrtowcs_0300(void)
{
    const char *src = "hello";
    wchar_t wcs[16];
    size_t r;

    memset(wcs, 0, sizeof(wcs));
    r = mbsrtowcs(wcs, &src, 3, NULL);
    EXPECT_LONGEQ("mbsrtowcs_0300", (long)r, 3);
    EXPECT_TRUE("mbsrtowcs_0300", wcsncmp(wcs, L"hel", 3) == 0);
    EXPECT_TRUE("mbsrtowcs_0300", strcmp(src, "lo") == 0);

    r = mbsrtowcs(wcs, &src, 16, NULL);
    EXPECT_LONGEQ("mbsrtowcs_0300", (long)r, 2);
    EXPECT_TRUE("mbsrtowcs_0300", wcscmp(wcs, L"lo") == 0);
    EXPECT_PTREQ("mbsrtowcs_0300", src, NULL);
}

/**
 * @tc.name      : mbsrtowcs_0400
 * @tc.desc      : Verify mbsrtowcs decodes a multi-byte UTF-8 sequence in the C.UTF-8 locale.
 * @tc.level     : Level 0
 */
void mbsrtowcs_0400(void)
{
    const char *prev = setlocale(LC_CTYPE, NULL);
    const char *src = "\xc3\xa9";
    wchar_t wcs[8];
    size_t r;

    if (setlocale(LC_CTYPE, "C.UTF-8") == NULL) {
        return;
    }
    memset(wcs, 0, sizeof(wcs));
    r = mbsrtowcs(wcs, &src, 8, NULL);
    EXPECT_LONGEQ("mbsrtowcs_0400", (long)r, 1);
    EXPECT_EQ("mbsrtowcs_0400", wcs[0], 0xe9);
    EXPECT_PTREQ("mbsrtowcs_0400", src, NULL);
    setlocale(LC_CTYPE, prev);
}

/**
 * @tc.name      : mbsrtowcs_0500
 * @tc.desc      : Verify mbsrtowcs returns (size_t)-1 and sets errno to EILSEQ for an invalid sequence.
 * @tc.level     : Level 2
 */
void mbsrtowcs_0500(void)
{
    const char *prev = setlocale(LC_CTYPE, NULL);
    const char *src = "\x80";
    wchar_t wcs[8];
    size_t r;

    if (setlocale(LC_CTYPE, "C.UTF-8") == NULL) {
        return;
    }
    errno = 0;
    r = mbsrtowcs(wcs, &src, 8, NULL);
    EXPECT_LONGEQ("mbsrtowcs_0500", (long)r, -1);
    EXPECT_EQ("mbsrtowcs_0500", errno, EILSEQ);
    setlocale(LC_CTYPE, prev);
}

int main(void)
{
    mbsrtowcs_0100();
    mbsrtowcs_0200();
    mbsrtowcs_0300();
    mbsrtowcs_0400();
    mbsrtowcs_0500();

    return t_status;
}
