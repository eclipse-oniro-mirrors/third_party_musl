#define _GNU_SOURCE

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
#include <stdio.h>

#include "functionalext.h"

/**
 * @tc.name      : getw_extra_0100
 * @tc.desc      : Verify getw reads back every word written by putw.
 * @tc.level     : Level 0
 */
void getw_extra_0100(void)
{
    static const int vals[] = {0, 1, -1, 2, -7, 100, -100, 255, 256, 65535, 65536,
        1234567, -1234567, INT_MAX, INT_MIN, -2};
    FILE *f = tmpfile();
    size_t i;

    if (f == NULL) {
        t_error("[%s] failed to create stream\n", "getw_extra_0100");
        return;
    }
    for (i = 0; i < sizeof(vals) / sizeof(vals[0]); i++) {
        EXPECT_EQ("getw_extra_0100", putw(vals[i], f), 0);
    }
    rewind(f);
    for (i = 0; i < sizeof(vals) / sizeof(vals[0]); i++) {
        EXPECT_EQ("getw_extra_0100", getw(f), vals[i]);
        EXPECT_EQ("getw_extra_0100", feof(f), 0);
    }
    fclose(f);
}

/**
 * @tc.name      : getw_extra_0200
 * @tc.desc      : Verify getw reports EOF on an empty stream.
 * @tc.level     : Level 0
 */
void getw_extra_0200(void)
{
    FILE *f = tmpfile();

    if (f == NULL) {
        t_error("[%s] failed to create stream\n", "getw_extra_0200");
        return;
    }
    EXPECT_EQ("getw_extra_0200", getw(f), EOF);
    EXPECT_NE("getw_extra_0200", feof(f), 0);
    fclose(f);
}

/**
 * @tc.name      : getw_extra_0300
 * @tc.desc      : Verify a written minus one word is distinguishable from EOF.
 * @tc.level     : Level 0
 */
void getw_extra_0300(void)
{
    FILE *f = tmpfile();

    if (f == NULL) {
        t_error("[%s] failed to create stream\n", "getw_extra_0300");
        return;
    }
    EXPECT_EQ("getw_extra_0300", putw(-1, f), 0);
    rewind(f);
    EXPECT_EQ("getw_extra_0300", getw(f), -1);
    EXPECT_EQ("getw_extra_0300", feof(f), 0);
    EXPECT_EQ("getw_extra_0300", getw(f), EOF);
    EXPECT_NE("getw_extra_0300", feof(f), 0);
    fclose(f);
}

/**
 * @tc.name      : getw_extra_0400
 * @tc.desc      : Verify fseek positions getw at any word boundary.
 * @tc.level     : Level 0
 */
void getw_extra_0400(void)
{
    FILE *f = tmpfile();

    if (f == NULL) {
        t_error("[%s] failed to create stream\n", "getw_extra_0400");
        return;
    }
    EXPECT_EQ("getw_extra_0400", putw(10, f), 0);
    EXPECT_EQ("getw_extra_0400", putw(20, f), 0);
    EXPECT_EQ("getw_extra_0400", putw(30, f), 0);
    EXPECT_EQ("getw_extra_0400", fseek(f, 0, SEEK_SET), 0);
    EXPECT_EQ("getw_extra_0400", getw(f), 10);
    EXPECT_EQ("getw_extra_0400", fseek(f, 8, SEEK_SET), 0);
    EXPECT_EQ("getw_extra_0400", getw(f), 30);
    EXPECT_EQ("getw_extra_0400", fseek(f, 4, SEEK_SET), 0);
    EXPECT_EQ("getw_extra_0400", getw(f), 20);
    fclose(f);
}

/**
 * @tc.name      : getw_extra_0500
 * @tc.desc      : Verify rewind resets the stream so words read again.
 * @tc.level     : Level 1
 */
void getw_extra_0500(void)
{
    FILE *f = tmpfile();

    if (f == NULL) {
        t_error("[%s] failed to create stream\n", "getw_extra_0500");
        return;
    }
    EXPECT_EQ("getw_extra_0500", putw(7, f), 0);
    EXPECT_EQ("getw_extra_0500", putw(8, f), 0);
    rewind(f);
    EXPECT_EQ("getw_extra_0500", getw(f), 7);
    EXPECT_EQ("getw_extra_0500", getw(f), 8);
    rewind(f);
    EXPECT_EQ("getw_extra_0500", getw(f), 7);
    fclose(f);
}

/**
 * @tc.name      : getw_extra_0600
 * @tc.desc      : Verify alternating write and read cycles around seeks.
 * @tc.level     : Level 1
 */
void getw_extra_0600(void)
{
    FILE *f = tmpfile();

    if (f == NULL) {
        t_error("[%s] failed to create stream\n", "getw_extra_0600");
        return;
    }
    EXPECT_EQ("getw_extra_0600", putw(11, f), 0);
    EXPECT_EQ("getw_extra_0600", fflush(f), 0);
    EXPECT_EQ("getw_extra_0600", fseek(f, 0, SEEK_SET), 0);
    EXPECT_EQ("getw_extra_0600", getw(f), 11);
    EXPECT_EQ("getw_extra_0600", fseek(f, 0, SEEK_CUR), 0);
    EXPECT_EQ("getw_extra_0600", putw(22, f), 0);
    EXPECT_EQ("getw_extra_0600", fflush(f), 0);
    EXPECT_EQ("getw_extra_0600", fseek(f, 4, SEEK_SET), 0);
    EXPECT_EQ("getw_extra_0600", getw(f), 22);
    EXPECT_EQ("getw_extra_0600", fseek(f, 0, SEEK_CUR), 0);
    EXPECT_EQ("getw_extra_0600", putw(33, f), 0);
    EXPECT_EQ("getw_extra_0600", fflush(f), 0);
    EXPECT_EQ("getw_extra_0600", fseek(f, 8, SEEK_SET), 0);
    EXPECT_EQ("getw_extra_0600", getw(f), 33);
    fclose(f);
}

/**
 * @tc.name      : getw_extra_0700
 * @tc.desc      : Verify writing resumes after clearing the end of file state.
 * @tc.level     : Level 1
 */
void getw_extra_0700(void)
{
    FILE *f = tmpfile();

    if (f == NULL) {
        t_error("[%s] failed to create stream\n", "getw_extra_0700");
        return;
    }
    EXPECT_EQ("getw_extra_0700", putw(5, f), 0);
    rewind(f);
    EXPECT_EQ("getw_extra_0700", getw(f), 5);
    EXPECT_EQ("getw_extra_0700", getw(f), EOF);
    EXPECT_NE("getw_extra_0700", feof(f), 0);
    clearerr(f);
    EXPECT_EQ("getw_extra_0700", fseek(f, 0, SEEK_SET), 0);
    EXPECT_EQ("getw_extra_0700", putw(7, f), 0);
    rewind(f);
    EXPECT_EQ("getw_extra_0700", getw(f), 7);
    fclose(f);
}

/**
 * @tc.name      : getw_extra_0800
 * @tc.desc      : Verify a long sequence of words survives a roundtrip.
 * @tc.level     : Level 1
 */
void getw_extra_0800(void)
{
    FILE *f = tmpfile();
    int i;

    if (f == NULL) {
        t_error("[%s] failed to create stream\n", "getw_extra_0800");
        return;
    }
    for (i = 0; i < 100; i++) {
        EXPECT_EQ("getw_extra_0800", putw(i * 3, f), 0);
    }
    rewind(f);
    for (i = 0; i < 100; i++) {
        EXPECT_EQ("getw_extra_0800", getw(f), i * 3);
    }
    EXPECT_EQ("getw_extra_0800", getw(f), EOF);
    fclose(f);
}

/**
 * @tc.name      : getw_extra_0900
 * @tc.desc      : Verify the extreme boundary values roundtrip intact.
 * @tc.level     : Level 1
 */
void getw_extra_0900(void)
{
    FILE *f = tmpfile();

    if (f == NULL) {
        t_error("[%s] failed to create stream\n", "getw_extra_0900");
        return;
    }
    EXPECT_EQ("getw_extra_0900", putw(INT_MAX, f), 0);
    EXPECT_EQ("getw_extra_0900", putw(INT_MIN, f), 0);
    rewind(f);
    EXPECT_EQ("getw_extra_0900", getw(f), INT_MAX);
    EXPECT_EQ("getw_extra_0900", getw(f), INT_MIN);
    fclose(f);
}

/**
 * @tc.name      : getw_extra_1000
 * @tc.desc      : Verify the zero word roundtrips without signalling EOF.
 * @tc.level     : Level 1
 */
void getw_extra_1000(void)
{
    FILE *f = tmpfile();

    if (f == NULL) {
        t_error("[%s] failed to create stream\n", "getw_extra_1000");
        return;
    }
    EXPECT_EQ("getw_extra_1000", putw(0, f), 0);
    rewind(f);
    EXPECT_EQ("getw_extra_1000", getw(f), 0);
    EXPECT_EQ("getw_extra_1000", feof(f), 0);
    EXPECT_EQ("getw_extra_1000", getw(f), EOF);
    fclose(f);
}

int main(void)
{
    getw_extra_0100();
    getw_extra_0200();
    getw_extra_0300();
    getw_extra_0400();
    getw_extra_0500();
    getw_extra_0600();
    getw_extra_0700();
    getw_extra_0800();
    getw_extra_0900();
    getw_extra_1000();

    return t_status;
}
