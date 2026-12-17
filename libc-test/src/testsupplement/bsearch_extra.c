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
#include <stddef.h>
#include <stdlib.h>

#include "functionalext.h"

struct rec {
    int key;
    int val;
};

static int cmp_int(const void *a, const void *b)
{
    int x = *(const int *)a;
    int y = *(const int *)b;

    return (x > y) - (x < y);
}

static int cmp_rec(const void *a, const void *b)
{
    const struct rec *x = (const struct rec *)a;
    const struct rec *y = (const struct rec *)b;

    return (x->key > y->key) - (x->key < y->key);
}

/**
 * @tc.name      : bsearch_extra_0100
 * @tc.desc      : Verify bsearch finds every present key and rejects every absent key for small arrays.
 * @tc.level     : Level 0
 */
void bsearch_extra_0100(void)
{
    int a[21];
    int n;
    int i;

    for (n = 1; n <= 21; n++) {
        for (i = 0; i < n; i++) {
            a[i] = i * 3;
        }
        for (i = 0; i < n; i++) {
            int *p = (int *)bsearch(&a[i], a, n, sizeof(int), cmp_int);

            EXPECT_TRUE("bsearch_extra_0100", p == &a[i]);
        }
        for (i = 0; i < n; i++) {
            int missing = a[i] + 1;

            EXPECT_TRUE("bsearch_extra_0100",
                bsearch(&missing, a, n, sizeof(int), cmp_int) == NULL);
        }
    }
}

/**
 * @tc.name      : bsearch_extra_0200
 * @tc.desc      : Verify bsearch resolves boundary and interior positions of a larger array.
 * @tc.level     : Level 0
 */
void bsearch_extra_0200(void)
{
    int a[100];
    int i;

    for (i = 0; i < 100; i++) {
        a[i] = i * 3;
    }
    EXPECT_TRUE("bsearch_extra_0200", bsearch(&a[0], a, 100, sizeof(int), cmp_int) == &a[0]);
    EXPECT_TRUE("bsearch_extra_0200", bsearch(&a[25], a, 100, sizeof(int), cmp_int) == &a[25]);
    EXPECT_TRUE("bsearch_extra_0200", bsearch(&a[50], a, 100, sizeof(int), cmp_int) == &a[50]);
    EXPECT_TRUE("bsearch_extra_0200", bsearch(&a[75], a, 100, sizeof(int), cmp_int) == &a[75]);
    EXPECT_TRUE("bsearch_extra_0200", bsearch(&a[99], a, 100, sizeof(int), cmp_int) == &a[99]);
    EXPECT_TRUE("bsearch_extra_0200", bsearch(&a[0], a, 0, sizeof(int), cmp_int) == NULL);
}

/**
 * @tc.name      : bsearch_extra_0300
 * @tc.desc      : Verify bsearch handles arrays of two to five elements including gaps.
 * @tc.level     : Level 0
 */
void bsearch_extra_0300(void)
{
    static const int base[] = {0, 10, 20, 30, 40};
    int n;

    for (n = 2; n <= 5; n++) {
        int i;

        for (i = 0; i < n; i++) {
            EXPECT_TRUE("bsearch_extra_0300",
                bsearch(&base[i], base, n, sizeof(int), cmp_int) == &base[i]);
        }
    }
    EXPECT_TRUE("bsearch_extra_0300", bsearch(&((int){5}), base, 2, sizeof(int), cmp_int) == NULL);
    EXPECT_TRUE("bsearch_extra_0300", bsearch(&((int){15}), base, 3, sizeof(int), cmp_int) == NULL);
    EXPECT_TRUE("bsearch_extra_0300", bsearch(&((int){25}), base, 4, sizeof(int), cmp_int) == NULL);
    EXPECT_TRUE("bsearch_extra_0300", bsearch(&((int){35}), base, 5, sizeof(int), cmp_int) == NULL);
    EXPECT_TRUE("bsearch_extra_0300", bsearch(&((int){45}), base, 5, sizeof(int), cmp_int) == NULL);
    EXPECT_TRUE("bsearch_extra_0300", bsearch(&((int){-1}), base, 5, sizeof(int), cmp_int) == NULL);
}

/**
 * @tc.name      : bsearch_extra_0400
 * @tc.desc      : Verify bsearch returns one of the duplicate elements when keys repeat.
 * @tc.level     : Level 1
 */
void bsearch_extra_0400(void)
{
    static int a[] = {1, 2, 2, 2, 3};
    int key = 2;
    int *p = (int *)bsearch(&key, a, 5, sizeof(int), cmp_int);
    int i;

    EXPECT_TRUE("bsearch_extra_0400", p != NULL);
    EXPECT_EQ("bsearch_extra_0400", *p, 2);
    for (i = 0; i < 5; i++) {
        if (&a[i] == p) {
            break;
        }
    }
    EXPECT_TRUE("bsearch_extra_0400", i < 5);
    key = 1;
    EXPECT_TRUE("bsearch_extra_0400",
        bsearch(&key, a, 5, sizeof(int), cmp_int) == &a[0]);
    key = 3;
    EXPECT_TRUE("bsearch_extra_0400",
        bsearch(&key, a, 5, sizeof(int), cmp_int) == &a[4]);
    key = 4;
    EXPECT_TRUE("bsearch_extra_0400", bsearch(&key, a, 5, sizeof(int), cmp_int) == NULL);
    key = 0;
    EXPECT_TRUE("bsearch_extra_0400", bsearch(&key, a, 5, sizeof(int), cmp_int) == NULL);
}

/**
 * @tc.name      : bsearch_extra_0500
 * @tc.desc      : Verify bsearch searches a struct array with a member based comparator.
 * @tc.level     : Level 0
 */
void bsearch_extra_0500(void)
{
    static struct rec table[] = {
        {1, 10}, {5, 50}, {9, 90}, {13, 130}, {21, 210},
    };
    struct rec key;
    struct rec *p;

    key.key = 5;
    key.val = 0;
    p = (struct rec *)bsearch(&key, table, 5, sizeof(struct rec), cmp_rec);
    EXPECT_TRUE("bsearch_extra_0500", p != NULL);
    EXPECT_EQ("bsearch_extra_0500", p->val, 50);
    key.key = 1;
    p = (struct rec *)bsearch(&key, table, 5, sizeof(struct rec), cmp_rec);
    EXPECT_TRUE("bsearch_extra_0500", p != NULL);
    EXPECT_EQ("bsearch_extra_0500", p->val, 10);
    key.key = 21;
    p = (struct rec *)bsearch(&key, table, 5, sizeof(struct rec), cmp_rec);
    EXPECT_TRUE("bsearch_extra_0500", p != NULL);
    EXPECT_EQ("bsearch_extra_0500", p->val, 210);
    key.key = 7;
    EXPECT_TRUE("bsearch_extra_0500",
        bsearch(&key, table, 5, sizeof(struct rec), cmp_rec) == NULL);
    key.key = 0;
    EXPECT_TRUE("bsearch_extra_0500",
        bsearch(&key, table, 5, sizeof(struct rec), cmp_rec) == NULL);
}

/**
 * @tc.name      : bsearch_extra_0600
 * @tc.desc      : Verify bsearch works on a single element array.
 * @tc.level     : Level 0
 */
void bsearch_extra_0600(void)
{
    static int a[] = {42};
    int key = 42;

    EXPECT_TRUE("bsearch_extra_0600", bsearch(&key, a, 1, sizeof(int), cmp_int) == &a[0]);
    key = 41;
    EXPECT_TRUE("bsearch_extra_0600", bsearch(&key, a, 1, sizeof(int), cmp_int) == NULL);
    key = 43;
    EXPECT_TRUE("bsearch_extra_0600", bsearch(&key, a, 1, sizeof(int), cmp_int) == NULL);
}

/**
 * @tc.name      : bsearch_extra_0700
 * @tc.desc      : Verify bsearch searches arrays holding negative values.
 * @tc.level     : Level 0
 */
void bsearch_extra_0700(void)
{
    static int a[] = {-5, -3, 0, 2, 4};
    int keys[] = {-5, -3, 0, 2, 4};
    int missing[] = {-6, -4, -1, 1, 3, 5};
    size_t i;

    for (i = 0; i < sizeof(keys) / sizeof(keys[0]); i++) {
        EXPECT_TRUE("bsearch_extra_0700",
            bsearch(&keys[i], a, 5, sizeof(int), cmp_int) == &a[i]);
    }
    for (i = 0; i < sizeof(missing) / sizeof(missing[0]); i++) {
        EXPECT_TRUE("bsearch_extra_0700",
            bsearch(&missing[i], a, 5, sizeof(int), cmp_int) == NULL);
    }
}

/**
 * @tc.name      : bsearch_extra_0800
 * @tc.desc      : Verify bsearch agrees with a linear scan on every key of a dense probe range.
 * @tc.level     : Level 1
 */
void bsearch_extra_0800(void)
{
    int a[17];
    int i;
    int probe;

    for (i = 0; i < 17; i++) {
        a[i] = i * 3;
    }
    for (probe = -2; probe <= 53; probe++) {
        int *linear = NULL;
        int *found;

        for (i = 0; i < 17; i++) {
            if (a[i] == probe) {
                linear = &a[i];
                break;
            }
        }
        found = (int *)bsearch(&probe, a, 17, sizeof(int), cmp_int);
        EXPECT_TRUE("bsearch_extra_0800", (linear == NULL) == (found == NULL));
        if (linear != NULL) {
            EXPECT_EQ("bsearch_extra_0800", *found, probe);
        }
    }
}

/**
 * @tc.name      : bsearch_extra_0900
 * @tc.desc      : Verify bsearch returns a stable result when the same key is searched repeatedly.
 * @tc.level     : Level 1
 */
void bsearch_extra_0900(void)
{
    static int a[] = {2, 4, 6, 8, 10, 12, 14, 16};
    int key = 10;
    int *first = (int *)bsearch(&key, a, 8, sizeof(int), cmp_int);
    int i;

    EXPECT_TRUE("bsearch_extra_0900", first == &a[4]);
    for (i = 0; i < 10; i++) {
        int *again = (int *)bsearch(&key, a, 8, sizeof(int), cmp_int);

        EXPECT_PTREQ("bsearch_extra_0900", again, first);
        EXPECT_EQ("bsearch_extra_0900", *again, 10);
    }
}

/**
 * @tc.name      : bsearch_extra_1000
 * @tc.desc      : Verify bsearch resolves power of two boundaries in a larger array.
 * @tc.level     : Level 1
 */
void bsearch_extra_1000(void)
{
    static int a[200];
    int i;

    for (i = 0; i < 200; i++) {
        a[i] = i * 7;
    }
    EXPECT_TRUE("bsearch_extra_1000", bsearch(&a[0], a, 200, sizeof(int), cmp_int) == &a[0]);
    EXPECT_TRUE("bsearch_extra_1000", bsearch(&a[63], a, 200, sizeof(int), cmp_int) == &a[63]);
    EXPECT_TRUE("bsearch_extra_1000", bsearch(&a[64], a, 200, sizeof(int), cmp_int) == &a[64]);
    EXPECT_TRUE("bsearch_extra_1000", bsearch(&a[127], a, 200, sizeof(int), cmp_int) == &a[127]);
    EXPECT_TRUE("bsearch_extra_1000", bsearch(&a[128], a, 200, sizeof(int), cmp_int) == &a[128]);
    EXPECT_TRUE("bsearch_extra_1000", bsearch(&a[199], a, 200, sizeof(int), cmp_int) == &a[199]);
}

/**
 * @tc.name      : bsearch_extra_1100
 * @tc.desc      : Verify bsearch rejects probes below the minimum and above the maximum key.
 * @tc.level     : Level 0
 */
void bsearch_extra_1100(void)
{
    static int a[] = {10, 20, 30, 40, 50};
    int low = 9;
    int high = 51;

    EXPECT_TRUE("bsearch_extra_1100", bsearch(&low, a, 5, sizeof(int), cmp_int) == NULL);
    EXPECT_TRUE("bsearch_extra_1100", bsearch(&high, a, 5, sizeof(int), cmp_int) == NULL);
    EXPECT_TRUE("bsearch_extra_1100",
        bsearch(&((int){INT_MIN}), a, 5, sizeof(int), cmp_int) == NULL);
    EXPECT_TRUE("bsearch_extra_1100",
        bsearch(&((int){INT_MAX}), a, 5, sizeof(int), cmp_int) == NULL);
}

int main(void)
{
    bsearch_extra_0100();
    bsearch_extra_0200();
    bsearch_extra_0300();
    bsearch_extra_0400();
    bsearch_extra_0500();
    bsearch_extra_0600();
    bsearch_extra_0700();
    bsearch_extra_0800();
    bsearch_extra_0900();
    bsearch_extra_1000();
    bsearch_extra_1100();

    return t_status;
}
