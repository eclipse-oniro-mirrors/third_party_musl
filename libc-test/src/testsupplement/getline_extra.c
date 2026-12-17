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
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>

#include "functionalext.h"

#define GL_PATH "getline_t.tmp"

static int write_bytes(const char *path, const void *data, size_t len)
{
    FILE *fp = fopen(path, "w");

    if (fp == NULL) {
        return -1;
    }
    if (fwrite(data, 1, len, fp) != len) {
        fclose(fp);
        return -1;
    }
    fclose(fp);
    return 0;
}

static FILE *open_read(const char *path)
{
    return fopen(path, "r");
}

/**
 * @tc.name      : getline_extra_0100
 * @tc.desc      : Verify getline returns each line with its delimiter across growing lengths.
 * @tc.level     : Level 0
 */
void getline_extra_0100(void)
{
    static const size_t lens[] = {1, 2, 3, 5, 8, 13, 21, 34, 55, 89, 144, 233};
    char data[512];
    size_t i;

    for (i = 0; i < sizeof(lens) / sizeof(lens[0]); i++) {
        FILE *fp;
        char *line = NULL;
        size_t n = 0;
        size_t j;

        memset(data, 'a', lens[i]);
        data[lens[i]] = '\n';
        EXPECT_EQ("getline_extra_0100", write_bytes(GL_PATH, data, lens[i] + 1), 0);
        fp = open_read(GL_PATH);
        EXPECT_TRUE("getline_extra_0100", fp != NULL);
        EXPECT_LONGEQ("getline_extra_0100", getline(&line, &n, fp), (long)(lens[i] + 1));
        EXPECT_EQ("getline_extra_0100", strlen(line), lens[i] + 1);
        EXPECT_TRUE("getline_extra_0100", line[lens[i]] == '\n');
        for (j = 0; j < lens[i]; j++) {
            EXPECT_TRUE("getline_extra_0100", line[j] == 'a');
        }
        EXPECT_LONGEQ("getline_extra_0100", getline(&line, &n, fp), -1L);
        free(line);
        fclose(fp);
    }
    unlink(GL_PATH);
}

/**
 * @tc.name      : getline_extra_0200
 * @tc.desc      : Verify getline returns the last line even when it lacks a trailing delimiter.
 * @tc.level     : Level 0
 */
void getline_extra_0200(void)
{
    FILE *fp;
    char *line = NULL;
    size_t n = 0;

    EXPECT_EQ("getline_extra_0200", write_bytes(GL_PATH, "first\nsecond\nlast", 17), 0);
    fp = open_read(GL_PATH);
    EXPECT_TRUE("getline_extra_0200", fp != NULL);
    EXPECT_LONGEQ("getline_extra_0200", getline(&line, &n, fp), 6L);
    EXPECT_STREQ("getline_extra_0200", line, "first\n");
    EXPECT_LONGEQ("getline_extra_0200", getline(&line, &n, fp), 7L);
    EXPECT_STREQ("getline_extra_0200", line, "second\n");
    EXPECT_LONGEQ("getline_extra_0200", getline(&line, &n, fp), 4L);
    EXPECT_STREQ("getline_extra_0200", line, "last");
    EXPECT_LONGEQ("getline_extra_0200", getline(&line, &n, fp), -1L);
    free(line);
    fclose(fp);
    unlink(GL_PATH);
}

/**
 * @tc.name      : getline_extra_0300
 * @tc.desc      : Verify getline reports failure at end of file for an empty input.
 * @tc.level     : Level 0
 */
void getline_extra_0300(void)
{
    FILE *fp;
    char *line = NULL;
    size_t n = 0;

    EXPECT_EQ("getline_extra_0300", write_bytes(GL_PATH, "", 0), 0);
    fp = open_read(GL_PATH);
    EXPECT_TRUE("getline_extra_0300", fp != NULL);
    EXPECT_LONGEQ("getline_extra_0300", getline(&line, &n, fp), -1L);
    free(line);
    fclose(fp);
    unlink(GL_PATH);
}

/**
 * @tc.name      : getline_extra_0400
 * @tc.desc      : Verify getline counts embedded null bytes as ordinary line content.
 * @tc.level     : Level 1
 */
void getline_extra_0400(void)
{
    static const char data[] = {'a', '\0', 'b', '\n'};
    FILE *fp;
    char *line = NULL;
    size_t n = 0;

    EXPECT_EQ("getline_extra_0400", write_bytes(GL_PATH, data, sizeof(data)), 0);
    fp = open_read(GL_PATH);
    EXPECT_TRUE("getline_extra_0400", fp != NULL);
    EXPECT_LONGEQ("getline_extra_0400", getline(&line, &n, fp), 4L);
    EXPECT_EQ("getline_extra_0400", memcmp(line, data, sizeof(data)), 0);
    EXPECT_LONGEQ("getline_extra_0400", getline(&line, &n, fp), -1L);
    free(line);
    fclose(fp);
    unlink(GL_PATH);
}

/**
 * @tc.name      : getline_extra_0500
 * @tc.desc      : Verify getdelim splits input on a custom semicolon delimiter.
 * @tc.level     : Level 0
 */
void getline_extra_0500(void)
{
    FILE *fp;
    char *line = NULL;
    size_t n = 0;

    EXPECT_EQ("getline_extra_0500", write_bytes(GL_PATH, "aa;bb;cc", 8), 0);
    fp = open_read(GL_PATH);
    EXPECT_TRUE("getline_extra_0500", fp != NULL);
    EXPECT_LONGEQ("getline_extra_0500", getdelim(&line, &n, ';', fp), 3L);
    EXPECT_STREQ("getline_extra_0500", line, "aa;");
    EXPECT_LONGEQ("getline_extra_0500", getdelim(&line, &n, ';', fp), 3L);
    EXPECT_STREQ("getline_extra_0500", line, "bb;");
    EXPECT_LONGEQ("getline_extra_0500", getdelim(&line, &n, ';', fp), 2L);
    EXPECT_STREQ("getline_extra_0500", line, "cc");
    EXPECT_LONGEQ("getline_extra_0500", getdelim(&line, &n, ';', fp), -1L);
    free(line);
    fclose(fp);
    unlink(GL_PATH);
}

/**
 * @tc.name      : getline_extra_0600
 * @tc.desc      : Verify getline grows a null buffer automatically for a long line.
 * @tc.level     : Level 0
 */
void getline_extra_0600(void)
{
    char data[400];
    FILE *fp;
    char *line = NULL;
    size_t n = 0;

    memset(data, 'x', 300);
    data[300] = '\n';
    EXPECT_EQ("getline_extra_0600", write_bytes(GL_PATH, data, 301), 0);
    fp = open_read(GL_PATH);
    EXPECT_TRUE("getline_extra_0600", fp != NULL);
    EXPECT_LONGEQ("getline_extra_0600", getline(&line, &n, fp), 301L);
    EXPECT_EQ("getline_extra_0600", strlen(line), 301);
    EXPECT_TRUE("getline_extra_0600", n >= 302);
    EXPECT_TRUE("getline_extra_0600", line[300] == '\n');
    free(line);
    fclose(fp);
    unlink(GL_PATH);
}

/**
 * @tc.name      : getline_extra_0700
 * @tc.desc      : Verify getline returns every blank line as a single newline character.
 * @tc.level     : Level 1
 */
void getline_extra_0700(void)
{
    FILE *fp;
    char *line = NULL;
    size_t n = 0;
    int i;

    EXPECT_EQ("getline_extra_0700", write_bytes(GL_PATH, "\n\n\n", 3), 0);
    fp = open_read(GL_PATH);
    EXPECT_TRUE("getline_extra_0700", fp != NULL);
    for (i = 0; i < 3; i++) {
        EXPECT_LONGEQ("getline_extra_0700", getline(&line, &n, fp), 1L);
        EXPECT_STREQ("getline_extra_0700", line, "\n");
    }
    EXPECT_LONGEQ("getline_extra_0700", getline(&line, &n, fp), -1L);
    free(line);
    fclose(fp);
    unlink(GL_PATH);
}

/**
 * @tc.name      : getline_extra_0800
 * @tc.desc      : Verify getline returns the exact byte count for each line of a corpus.
 * @tc.level     : Level 0
 */
void getline_extra_0800(void)
{
    FILE *fp;
    char *line = NULL;
    size_t n = 0;
    int i;

    EXPECT_EQ("getline_extra_0800", write_bytes(GL_PATH,
        "alpha\nb\n1234567890\n\nend\n", 25), 0);
    fp = open_read(GL_PATH);
    EXPECT_TRUE("getline_extra_0800", fp != NULL);
    for (i = 0; i < 5; i++) {
        EXPECT_LONGEQ("getline_extra_0800", getline(&line, &n, fp), strlen(line));
        EXPECT_EQ("getline_extra_0800", line[strlen(line) - 1], '\n');
    }
    EXPECT_LONGEQ("getline_extra_0800", getline(&line, &n, fp), -1L);
    free(line);
    fclose(fp);
    unlink(GL_PATH);
}

/**
 * @tc.name      : getline_extra_0900
 * @tc.desc      : Verify getline keeps reporting failure once end of file has been reached.
 * @tc.level     : Level 1
 */
void getline_extra_0900(void)
{
    FILE *fp;
    char *line = NULL;
    size_t n = 0;

    EXPECT_EQ("getline_extra_0900", write_bytes(GL_PATH, "one\n", 4), 0);
    fp = open_read(GL_PATH);
    EXPECT_TRUE("getline_extra_0900", fp != NULL);
    EXPECT_LONGEQ("getline_extra_0900", getline(&line, &n, fp), 4L);
    EXPECT_LONGEQ("getline_extra_0900", getline(&line, &n, fp), -1L);
    EXPECT_LONGEQ("getline_extra_0900", getline(&line, &n, fp), -1L);
    free(line);
    fclose(fp);
    unlink(GL_PATH);
}

/**
 * @tc.name      : getline_extra_1000
 * @tc.desc      : Verify getline reuses and grows a caller supplied small buffer.
 * @tc.level     : Level 1
 */
void getline_extra_1000(void)
{
    char data[200];
    FILE *fp;
    char *line;
    size_t n = 4;

    line = (char *)malloc(n);
    EXPECT_TRUE("getline_extra_1000", line != NULL);
    memset(data, 'y', 100);
    data[100] = '\n';
    EXPECT_EQ("getline_extra_1000", write_bytes(GL_PATH, data, 101), 0);
    fp = open_read(GL_PATH);
    EXPECT_TRUE("getline_extra_1000", fp != NULL);
    EXPECT_LONGEQ("getline_extra_1000", getline(&line, &n, fp), 101L);
    EXPECT_EQ("getline_extra_1000", strlen(line), 101);
    EXPECT_TRUE("getline_extra_1000", n >= 102);
    EXPECT_TRUE("getline_extra_1000", line[100] == '\n');
    free(line);
    fclose(fp);
    unlink(GL_PATH);
}

/**
 * @tc.name      : getline_extra_1100
 * @tc.desc      : Verify getline preserves a carriage return as ordinary line content.
 * @tc.level     : Level 1
 */
void getline_extra_1100(void)
{
    FILE *fp;
    char *line = NULL;
    size_t n = 0;

    EXPECT_EQ("getline_extra_1100", write_bytes(GL_PATH, "ok\r\nnext\r\n", 10), 0);
    fp = open_read(GL_PATH);
    EXPECT_TRUE("getline_extra_1100", fp != NULL);
    EXPECT_LONGEQ("getline_extra_1100", getline(&line, &n, fp), 3L);
    EXPECT_STREQ("getline_extra_1100", line, "ok\r\n");
    EXPECT_LONGEQ("getline_extra_1100", getline(&line, &n, fp), 5L);
    EXPECT_STREQ("getline_extra_1100", line, "next\r\n");
    EXPECT_LONGEQ("getline_extra_1100", getline(&line, &n, fp), -1L);
    free(line);
    fclose(fp);
    unlink(GL_PATH);
}

/**
 * @tc.name      : getline_extra_1200
 * @tc.desc      : Verify getline reads successive single character lines.
 * @tc.level     : Level 1
 */
void getline_extra_1200(void)
{
    FILE *fp;
    char *line = NULL;
    size_t n = 0;
    int i;

    EXPECT_EQ("getline_extra_1200", write_bytes(GL_PATH, "a\nb\nc\n", 6), 0);
    fp = open_read(GL_PATH);
    EXPECT_TRUE("getline_extra_1200", fp != NULL);
    for (i = 0; i < 3; i++) {
        EXPECT_LONGEQ("getline_extra_1200", getline(&line, &n, fp), 2L);
        EXPECT_EQ("getline_extra_1200", strlen(line), 2);
        EXPECT_EQ("getline_extra_1200", line[0], 'a' + i);
        EXPECT_EQ("getline_extra_1200", line[1], '\n');
    }
    EXPECT_LONGEQ("getline_extra_1200", getline(&line, &n, fp), -1L);
    free(line);
    fclose(fp);
    unlink(GL_PATH);
}

/**
 * @tc.name      : getline_extra_1300
 * @tc.desc      : Verify getline keeps a large enough caller buffer without reallocating.
 * @tc.level     : Level 1
 */
void getline_extra_1300(void)
{
    FILE *fp;
    char *line;
    size_t n = 256;

    line = (char *)malloc(n);
    EXPECT_TRUE("getline_extra_1300", line != NULL);
    EXPECT_EQ("getline_extra_1300", write_bytes(GL_PATH, "tiny\n", 5), 0);
    fp = open_read(GL_PATH);
    EXPECT_TRUE("getline_extra_1300", fp != NULL);
    EXPECT_LONGEQ("getline_extra_1300", getline(&line, &n, fp), 5L);
    EXPECT_STREQ("getline_extra_1300", line, "tiny\n");
    EXPECT_LONGEQ("getline_extra_1300", n, 256L);
    free(line);
    fclose(fp);
    unlink(GL_PATH);
}

int main(void)
{
    getline_extra_0100();
    getline_extra_0200();
    getline_extra_0300();
    getline_extra_0400();
    getline_extra_0500();
    getline_extra_0600();
    getline_extra_0700();
    getline_extra_0800();
    getline_extra_0900();
    getline_extra_1000();
    getline_extra_1100();
    getline_extra_1200();
    getline_extra_1300();

    return t_status;
}
