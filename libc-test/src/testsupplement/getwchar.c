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

#include <wchar.h>
#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>

#include "functionalext.h"

static int redirect_stdin(const char *path)
{
    int fd;

    close(STDIN_FILENO);
    fd = open(path, O_RDONLY);
    if (fd != STDIN_FILENO) {
        return -1;
    }
    return fseek(stdin, 0, SEEK_SET);
}

static void restore_stdin(int origin)
{
    close(STDIN_FILENO);
    dup2(origin, STDIN_FILENO);
    close(origin);
}

static int make_wide_file(const char *path, const wchar_t *ws)
{
    FILE *fp = fopen(path, "w");

    if (fp == NULL) {
        return -1;
    }
    if (fwrite(ws, sizeof(wchar_t), wcslen(ws), fp) != wcslen(ws)) {
        fclose(fp);
        return -1;
    }
    fclose(fp);
    return 0;
}

/**
 * @tc.name      : getwchar_0100
 * @tc.desc      : Verify getwchar reads the wide characters of redirected stdin and returns WEOF at the end.
 * @tc.level     : Level 0
 */
void getwchar_0100(void)
{
    const char *path = "getwchar_t.tmp";
    int origin = dup(STDIN_FILENO);

    EXPECT_EQ("getwchar_0100", make_wide_file(path, L"AB"), 0);
    EXPECT_EQ("getwchar_0100", redirect_stdin(path), 0);
    EXPECT_EQ("getwchar_0100", getwchar(), L'A');
    EXPECT_EQ("getwchar_0100", getwchar(), L'B');
    EXPECT_EQ("getwchar_0100", getwchar(), WEOF);
    restore_stdin(origin);
    unlink(path);
}

/**
 * @tc.name      : getwchar_0200
 * @tc.desc      : Verify getwchar returns WEOF immediately when stdin is an empty file.
 * @tc.level     : Level 1
 */
void getwchar_0200(void)
{
    const char *path = "getwchar_t.tmp";
    int origin = dup(STDIN_FILENO);

    EXPECT_EQ("getwchar_0200", make_wide_file(path, L""), 0);
    EXPECT_EQ("getwchar_0200", redirect_stdin(path), 0);
    EXPECT_EQ("getwchar_0200", getwchar(), WEOF);
    restore_stdin(origin);
    unlink(path);
}

/**
 * @tc.name      : getwchar_0300
 * @tc.desc      : Verify getwchar and fgetwc(stdin) report the same character for the same input.
 * @tc.level     : Level 0
 */
void getwchar_0300(void)
{
    const char *path = "getwchar_t.tmp";
    int origin = dup(STDIN_FILENO);

    EXPECT_EQ("getwchar_0300", make_wide_file(path, L"X"), 0);
    EXPECT_EQ("getwchar_0300", redirect_stdin(path), 0);
    EXPECT_EQ("getwchar_0300", getwchar(), L'X');
    EXPECT_EQ("getwchar_0300", fseek(stdin, 0, SEEK_SET), 0);
    EXPECT_EQ("getwchar_0300", fgetwc(stdin), L'X');
    restore_stdin(origin);
    unlink(path);
}

int main(void)
{
    getwchar_0100();
    getwchar_0200();
    getwchar_0300();

    return t_status;
}
