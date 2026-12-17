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

#include <stdio.h>
#include <unistd.h>

#include "functionalext.h"

static FILE *make_file(const char *path, const char *mode, const char *content)
{
    FILE *fp = fopen(path, "w");

    if (fp != NULL && content != NULL) {
        fputs(content, fp);
    }
    if (fp != NULL) {
        fclose(fp);
    }
    return fopen(path, mode);
}

/**
 * @tc.name      : feof_0100
 * @tc.desc      : Verify the EOF flag stays clear while data remains and is set only after reading past the end.
 * @tc.level     : Level 0
 */
void feof_0100(void)
{
    const char *path = "feof_t.tmp";
    FILE *fp = make_file(path, "r", "ab");

    EXPECT_PTRNE("feof_0100", fp, NULL);
    if (fp == NULL) {
        return;
    }
    EXPECT_EQ("feof_0100", feof(fp), 0);
    EXPECT_EQ("feof_0100", fgetc(fp), 'a');
    EXPECT_EQ("feof_0100", feof(fp), 0);
    EXPECT_EQ("feof_0100", fgetc(fp), 'b');
    EXPECT_EQ("feof_0100", feof(fp), 0);
    EXPECT_EQ("feof_0100", fgetc(fp), EOF);
    EXPECT_NE("feof_0100", feof(fp), 0);
    fclose(fp);
    unlink(path);
}

/**
 * @tc.name      : feof_0200
 * @tc.desc      : Verify clearerr clears a set EOF flag.
 * @tc.level     : Level 1
 */
void feof_0200(void)
{
    const char *path = "feof_t.tmp";
    FILE *fp = make_file(path, "r", "ab");

    EXPECT_PTRNE("feof_0200", fp, NULL);
    if (fp == NULL) {
        return;
    }
    EXPECT_EQ("feof_0200", fgetc(fp), 'a');
    EXPECT_EQ("feof_0200", fgetc(fp), 'b');
    EXPECT_EQ("feof_0200", fgetc(fp), EOF);
    EXPECT_NE("feof_0200", feof(fp), 0);
    clearerr(fp);
    EXPECT_EQ("feof_0200", feof(fp), 0);
    fclose(fp);
    unlink(path);
}

/**
 * @tc.name      : feof_0300
 * @tc.desc      : Verify a successful fseek clears a set EOF flag.
 * @tc.level     : Level 1
 */
void feof_0300(void)
{
    const char *path = "feof_t.tmp";
    FILE *fp = make_file(path, "r", "ab");

    EXPECT_PTRNE("feof_0300", fp, NULL);
    if (fp == NULL) {
        return;
    }
    EXPECT_EQ("feof_0300", fgetc(fp), 'a');
    EXPECT_EQ("feof_0300", fgetc(fp), 'b');
    EXPECT_EQ("feof_0300", fgetc(fp), EOF);
    EXPECT_NE("feof_0300", feof(fp), 0);
    EXPECT_EQ("feof_0300", fseek(fp, 0, SEEK_SET), 0);
    EXPECT_EQ("feof_0300", feof(fp), 0);
    EXPECT_EQ("feof_0300", fgetc(fp), 'a');
    fclose(fp);
    unlink(path);
}

/**
 * @tc.name      : feof_0400
 * @tc.desc      : Verify the EOF flag is set by the first read on an empty file.
 * @tc.level     : Level 1
 */
void feof_0400(void)
{
    const char *path = "feof_t.tmp";
    FILE *fp = make_file(path, "r", "");

    EXPECT_PTRNE("feof_0400", fp, NULL);
    if (fp == NULL) {
        return;
    }
    EXPECT_EQ("feof_0400", feof(fp), 0);
    EXPECT_EQ("feof_0400", fgetc(fp), EOF);
    EXPECT_NE("feof_0400", feof(fp), 0);
    fclose(fp);
    unlink(path);
}

/**
 * @tc.name      : feof_0500
 * @tc.desc      : Verify the EOF flag never becomes set on a write-only stream.
 * @tc.level     : Level 2
 */
void feof_0500(void)
{
    const char *path = "feof_t.tmp";
    FILE *fp = make_file(path, "w", NULL);

    EXPECT_PTRNE("feof_0500", fp, NULL);
    if (fp == NULL) {
        return;
    }
    EXPECT_EQ("feof_0500", feof(fp), 0);
    fputs("abc", fp);
    fflush(fp);
    EXPECT_EQ("feof_0500", feof(fp), 0);
    fclose(fp);
    unlink(path);
}

int main(void)
{
    feof_0100();
    feof_0200();
    feof_0300();
    feof_0400();
    feof_0500();

    return t_status;
}
