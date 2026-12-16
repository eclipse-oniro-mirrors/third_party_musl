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

#include <stdlib.h>
#include <unistd.h>

#include "functionalext.h"

#define LARGE_LINE_LEN 200000

/**
 * @tc.name      : getline_edge_0100
 * @tc.desc      : Verify getline reads a line far larger than the initial buffer and keeps its content intact.
 * @tc.level     : Level 1
 */
void getline_edge_0100(void)
{
    char name[64];
    FILE *f;
    char *line = NULL;
    size_t n = 0;
    long r;
    int i;

    snprintf(name, sizeof(name), "gline_%ld.tmp", (long)getpid());
    f = fopen(name, "w+");
    EXPECT_PTRNE("getline_edge_0100", f, NULL);
    if (!f) {
        return;
    }
    for (i = 0; i < LARGE_LINE_LEN; i++) {
        fputc('x', f);
    }
    fputc('\n', f);
    fputs("tail\n", f);
    rewind(f);

    r = getline(&line, &n, f);
    EXPECT_LONGEQ("getline_edge_0100", r, LARGE_LINE_LEN + 1);
    EXPECT_LONGEQ("getline_edge_0100", (long)strlen(line), LARGE_LINE_LEN + 1);
    EXPECT_EQ("getline_edge_0100", line[0], 'x');
    EXPECT_EQ("getline_edge_0100", line[LARGE_LINE_LEN - 1], 'x');
    EXPECT_EQ("getline_edge_0100", line[LARGE_LINE_LEN], '\n');

    r = getline(&line, &n, f);
    EXPECT_LONGEQ("getline_edge_0100", r, 5);
    EXPECT_STREQ("getline_edge_0100", line, "tail\n");

    free(line);
    fclose(f);
    remove(name);
}

/**
 * @tc.name      : getline_edge_0200
 * @tc.desc      : Verify getline returns -1 on an empty file.
 * @tc.level     : Level 2
 */
void getline_edge_0200(void)
{
    char name[64];
    FILE *f;
    char *line = NULL;
    size_t n = 0;

    snprintf(name, sizeof(name), "gline_%ld.tmp", (long)getpid());
    f = fopen(name, "w+");
    EXPECT_PTRNE("getline_edge_0200", f, NULL);
    if (!f) {
        return;
    }
    EXPECT_LONGEQ("getline_edge_0200", getline(&line, &n, f), -1);

    free(line);
    fclose(f);
    remove(name);
}

/**
 * @tc.name      : getline_edge_0300
 * @tc.desc      : Verify getline returns the trailing content without a delimiter and then -1 on the next call.
 * @tc.level     : Level 1
 */
void getline_edge_0300(void)
{
    char name[64];
    FILE *f;
    char *line = NULL;
    size_t n = 0;

    snprintf(name, sizeof(name), "gline_%ld.tmp", (long)getpid());
    f = fopen(name, "w+");
    EXPECT_PTRNE("getline_edge_0300", f, NULL);
    if (!f) {
        return;
    }
    fputs("aa\nbb\ncc", f);
    rewind(f);

    EXPECT_LONGEQ("getline_edge_0300", getline(&line, &n, f), 3);
    EXPECT_STREQ("getline_edge_0300", line, "aa\n");
    EXPECT_LONGEQ("getline_edge_0300", getline(&line, &n, f), 3);
    EXPECT_STREQ("getline_edge_0300", line, "bb\n");
    EXPECT_LONGEQ("getline_edge_0300", getline(&line, &n, f), 2);
    EXPECT_STREQ("getline_edge_0300", line, "cc");
    EXPECT_LONGEQ("getline_edge_0300", getline(&line, &n, f), -1);

    free(line);
    fclose(f);
    remove(name);
}

/**
 * @tc.name      : getdelim_edge_0400
 * @tc.desc      : Verify getdelim returns the trailing content without the delimiter and then -1 on the next call.
 * @tc.level     : Level 1
 */
void getdelim_edge_0400(void)
{
    char name[64];
    FILE *f;
    char *line = NULL;
    size_t n = 0;

    snprintf(name, sizeof(name), "gline_%ld.tmp", (long)getpid());
    f = fopen(name, "w+");
    EXPECT_PTRNE("getdelim_edge_0400", f, NULL);
    if (!f) {
        return;
    }
    fputs("a,b,c", f);
    rewind(f);

    EXPECT_LONGEQ("getdelim_edge_0400", getdelim(&line, &n, ',', f), 2);
    EXPECT_STREQ("getdelim_edge_0400", line, "a,");
    EXPECT_LONGEQ("getdelim_edge_0400", getdelim(&line, &n, ',', f), 2);
    EXPECT_STREQ("getdelim_edge_0400", line, "b,");
    EXPECT_LONGEQ("getdelim_edge_0400", getdelim(&line, &n, ',', f), 1);
    EXPECT_STREQ("getdelim_edge_0400", line, "c");
    EXPECT_LONGEQ("getdelim_edge_0400", getdelim(&line, &n, ',', f), -1);

    free(line);
    fclose(f);
    remove(name);
}

/**
 * @tc.name      : getdelim_edge_0500
 * @tc.desc      : Verify getdelim with '\n' behaves like getline over multiple lines.
 * @tc.level     : Level 1
 */
void getdelim_edge_0500(void)
{
    char name[64];
    FILE *f;
    char *line = NULL;
    size_t n = 0;

    snprintf(name, sizeof(name), "gline_%ld.tmp", (long)getpid());
    f = fopen(name, "w+");
    EXPECT_PTRNE("getdelim_edge_0500", f, NULL);
    if (!f) {
        return;
    }
    fputs("x\ny\nz", f);
    rewind(f);

    EXPECT_LONGEQ("getdelim_edge_0500", getdelim(&line, &n, '\n', f), 2);
    EXPECT_STREQ("getdelim_edge_0500", line, "x\n");
    EXPECT_LONGEQ("getdelim_edge_0500", getdelim(&line, &n, '\n', f), 2);
    EXPECT_STREQ("getdelim_edge_0500", line, "y\n");
    EXPECT_LONGEQ("getdelim_edge_0500", getdelim(&line, &n, '\n', f), 1);
    EXPECT_STREQ("getdelim_edge_0500", line, "z");
    EXPECT_LONGEQ("getdelim_edge_0500", getdelim(&line, &n, '\n', f), -1);

    free(line);
    fclose(f);
    remove(name);
}

int main(void)
{
    getline_edge_0100();
    getline_edge_0200();
    getline_edge_0300();
    getdelim_edge_0400();
    getdelim_edge_0500();

    return t_status;
}
