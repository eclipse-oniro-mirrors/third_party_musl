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

#include "functionalext.h"

static const int table[] = {10, 20, 30, 40, 50};

static int cmp_int(const void *a, const void *b)
{
    return *(const int *)a - *(const int *)b;
}

/**
 * @tc.name      : bsearch_edge_0100
 * @tc.desc      : Verify bsearch returns NULL when the key is smaller than every element.
 * @tc.level     : Level 1
 */
void bsearch_edge_0100(void)
{
    int key = 5;
    const int *result;

    result = bsearch(&key, table, sizeof(table) / sizeof(table[0]), sizeof(int), cmp_int);
    EXPECT_PTREQ("bsearch_edge_0100", result, NULL);
}

/**
 * @tc.name      : bsearch_edge_0200
 * @tc.desc      : Verify bsearch returns NULL when the key falls between two elements.
 * @tc.level     : Level 1
 */
void bsearch_edge_0200(void)
{
    int key = 25;
    const int *result;

    result = bsearch(&key, table, sizeof(table) / sizeof(table[0]), sizeof(int), cmp_int);
    EXPECT_PTREQ("bsearch_edge_0200", result, NULL);
}

/**
 * @tc.name      : bsearch_edge_0300
 * @tc.desc      : Verify bsearch returns NULL when the key is larger than every element.
 * @tc.level     : Level 1
 */
void bsearch_edge_0300(void)
{
    int key = 55;
    const int *result;

    result = bsearch(&key, table, sizeof(table) / sizeof(table[0]), sizeof(int), cmp_int);
    EXPECT_PTREQ("bsearch_edge_0300", result, NULL);
}

/**
 * @tc.name      : bsearch_edge_0400
 * @tc.desc      : Verify bsearch finds the first element of the array.
 * @tc.level     : Level 0
 */
void bsearch_edge_0400(void)
{
    int key = 10;
    const int *result;

    result = bsearch(&key, table, sizeof(table) / sizeof(table[0]), sizeof(int), cmp_int);
    EXPECT_PTREQ("bsearch_edge_0400", result, &table[0]);
    EXPECT_EQ("bsearch_edge_0400", *result, 10);
}

/**
 * @tc.name      : bsearch_edge_0500
 * @tc.desc      : Verify bsearch finds the last element of the array.
 * @tc.level     : Level 0
 */
void bsearch_edge_0500(void)
{
    int key = 50;
    const int *result;

    result = bsearch(&key, table, sizeof(table) / sizeof(table[0]), sizeof(int), cmp_int);
    EXPECT_PTREQ("bsearch_edge_0500", result, &table[4]);
    EXPECT_EQ("bsearch_edge_0500", *result, 50);
}

/**
 * @tc.name      : bsearch_edge_0600
 * @tc.desc      : Verify bsearch finds a middle element of the array.
 * @tc.level     : Level 0
 */
void bsearch_edge_0600(void)
{
    int key = 30;
    const int *result;

    result = bsearch(&key, table, sizeof(table) / sizeof(table[0]), sizeof(int), cmp_int);
    EXPECT_PTREQ("bsearch_edge_0600", result, &table[2]);
    EXPECT_EQ("bsearch_edge_0600", *result, 30);
}

int main(void)
{
    bsearch_edge_0100();
    bsearch_edge_0200();
    bsearch_edge_0300();
    bsearch_edge_0400();
    bsearch_edge_0500();
    bsearch_edge_0600();

    return t_status;
}
