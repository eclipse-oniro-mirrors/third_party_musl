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

#include "functionalext.h"

static FILE *make_stream(const char *data, size_t n)
{
    FILE *f = tmpfile();

    if (f == NULL) {
        return NULL;
    }
    fwrite(data, 1, n, f);
    rewind(f);
    return f;
}

/**
 * @tc.name      : feof_extra_0100
 * @tc.desc      : Verify feof stays clear after reading exactly the available bytes.
 * @tc.level     : Level 0
 */
void feof_extra_0100(void)
{
    char buf[4];
    FILE *f = make_stream("abc", 3);

    EXPECT_EQ("feof_extra_0100", fread(buf, 1, 3, f), 3);
    EXPECT_EQ("feof_extra_0100", feof(f), 0);
    fclose(f);
}

/**
 * @tc.name      : feof_extra_0200
 * @tc.desc      : Verify feof sets when a short read hits the end of the file.
 * @tc.level     : Level 0
 */
void feof_extra_0200(void)
{
    char buf[8];
    FILE *f = make_stream("abc", 3);

    EXPECT_EQ("feof_extra_0200", fread(buf, 1, 8, f), 3);
    EXPECT_NE("feof_extra_0200", feof(f), 0);
    EXPECT_EQ("feof_extra_0200", fread(buf, 1, 8, f), 0);
    EXPECT_NE("feof_extra_0200", feof(f), 0);
    fclose(f);
}

/**
 * @tc.name      : feof_extra_0300
 * @tc.desc      : Verify clearerr clears the end of file indicator.
 * @tc.level     : Level 0
 */
void feof_extra_0300(void)
{
    char buf[8];
    FILE *f = make_stream("abc", 3);

    EXPECT_EQ("feof_extra_0300", fread(buf, 1, 8, f), 3);
    EXPECT_EQ("feof_extra_0300", fread(buf, 1, 8, f), 0);
    EXPECT_NE("feof_extra_0300", feof(f), 0);
    clearerr(f);
    EXPECT_EQ("feof_extra_0300", feof(f), 0);
    fclose(f);
}

/**
 * @tc.name      : feof_extra_0400
 * @tc.desc      : Verify feof only sets after the last character is consumed.
 * @tc.level     : Level 1
 */
void feof_extra_0400(void)
{
    FILE *f = make_stream("xyz", 3);

    EXPECT_EQ("feof_extra_0400", fgetc(f), 'x');
    EXPECT_EQ("feof_extra_0400", feof(f), 0);
    EXPECT_EQ("feof_extra_0400", fgetc(f), 'y');
    EXPECT_EQ("feof_extra_0400", feof(f), 0);
    EXPECT_EQ("feof_extra_0400", fgetc(f), 'z');
    EXPECT_EQ("feof_extra_0400", feof(f), 0);
    EXPECT_EQ("feof_extra_0400", fgetc(f), EOF);
    EXPECT_NE("feof_extra_0400", feof(f), 0);
    fclose(f);
}

/**
 * @tc.name      : feof_extra_0500
 * @tc.desc      : Verify a read after clearerr sets the indicator again.
 * @tc.level     : Level 1
 */
void feof_extra_0500(void)
{
    char buf[8];
    FILE *f = make_stream("abc", 3);

    EXPECT_EQ("feof_extra_0500", fread(buf, 1, 8, f), 3);
    EXPECT_EQ("feof_extra_0500", fread(buf, 1, 8, f), 0);
    EXPECT_NE("feof_extra_0500", feof(f), 0);
    clearerr(f);
    EXPECT_EQ("feof_extra_0500", feof(f), 0);
    EXPECT_EQ("feof_extra_0500", fread(buf, 1, 8, f), 0);
    EXPECT_NE("feof_extra_0500", feof(f), 0);
    fclose(f);
}

/**
 * @tc.name      : feof_extra_0600
 * @tc.desc      : Verify ungetc clears the end of file indicator.
 * @tc.level     : Level 1
 */
void feof_extra_0600(void)
{
    FILE *f = make_stream("ab", 2);

    EXPECT_EQ("feof_extra_0600", fgetc(f), 'a');
    EXPECT_EQ("feof_extra_0600", fgetc(f), 'b');
    EXPECT_EQ("feof_extra_0600", fgetc(f), EOF);
    EXPECT_NE("feof_extra_0600", feof(f), 0);
    EXPECT_EQ("feof_extra_0600", ungetc('b', f), 'b');
    EXPECT_EQ("feof_extra_0600", feof(f), 0);
    EXPECT_EQ("feof_extra_0600", fgetc(f), 'b');
    fclose(f);
}

/**
 * @tc.name      : feof_extra_0700
 * @tc.desc      : Verify fseek clears the end of file indicator.
 * @tc.level     : Level 1
 */
void feof_extra_0700(void)
{
    FILE *f = make_stream("abc", 3);

    EXPECT_EQ("feof_extra_0700", fseek(f, 0, SEEK_END), 0);
    EXPECT_EQ("feof_extra_0700", fgetc(f), EOF);
    EXPECT_NE("feof_extra_0700", feof(f), 0);
    EXPECT_EQ("feof_extra_0700", fseek(f, 0, SEEK_SET), 0);
    EXPECT_EQ("feof_extra_0700", feof(f), 0);
    EXPECT_EQ("feof_extra_0700", fgetc(f), 'a');
    fclose(f);
}

/**
 * @tc.name      : feof_extra_0800
 * @tc.desc      : Verify feof stays clear on a fresh write stream.
 * @tc.level     : Level 0
 */
void feof_extra_0800(void)
{
    FILE *f = tmpfile();

    if (f == NULL) {
        t_error("[%s] failed to create stream\n", "feof_extra_0800");
        return;
    }
    fwrite("data", 1, 4, f);
    EXPECT_EQ("feof_extra_0800", feof(f), 0);
    fclose(f);
}

/**
 * @tc.name      : feof_extra_0900
 * @tc.desc      : Verify rewind clears the end of file indicator.
 * @tc.level     : Level 1
 */
void feof_extra_0900(void)
{
    FILE *f = make_stream("q", 1);

    EXPECT_EQ("feof_extra_0900", fgetc(f), 'q');
    EXPECT_EQ("feof_extra_0900", fgetc(f), EOF);
    EXPECT_NE("feof_extra_0900", feof(f), 0);
    rewind(f);
    EXPECT_EQ("feof_extra_0900", feof(f), 0);
    EXPECT_EQ("feof_extra_0900", fgetc(f), 'q');
    fclose(f);
}

/**
 * @tc.name      : feof_extra_1000
 * @tc.desc      : Verify the indicator tracks an empty stream from creation.
 * @tc.level     : Level 1
 */
void feof_extra_1000(void)
{
    FILE *f = make_stream("", 0);

    EXPECT_EQ("feof_extra_1000", feof(f), 0);
    EXPECT_EQ("feof_extra_1000", fgetc(f), EOF);
    EXPECT_NE("feof_extra_1000", feof(f), 0);
    clearerr(f);
    EXPECT_EQ("feof_extra_1000", feof(f), 0);
    EXPECT_EQ("feof_extra_1000", fgetc(f), EOF);
    EXPECT_NE("feof_extra_1000", feof(f), 0);
    fclose(f);
}

int main(void)
{
    feof_extra_0100();
    feof_extra_0200();
    feof_extra_0300();
    feof_extra_0400();
    feof_extra_0500();
    feof_extra_0600();
    feof_extra_0700();
    feof_extra_0800();
    feof_extra_0900();
    feof_extra_1000();

    return t_status;
}
