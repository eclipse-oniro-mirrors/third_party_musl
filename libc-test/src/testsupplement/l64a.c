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

/**
 * @tc.name      : l64a_0100
 * @tc.desc      : Verify l64a(0) returns an empty string.
 * @tc.level     : Level 1
 */
void l64a_0100(void)
{
    EXPECT_STREQ("l64a_0100", l64a(0), "");
}

/**
 * @tc.name      : l64a_0200
 * @tc.desc      : Verify l64a maps known values to the POSIX radix-64 alphabet "./0-9A-Za-z".
 * @tc.level     : Level 0
 */
void l64a_0200(void)
{
    EXPECT_STREQ("l64a_0200", l64a(1), "/");
    EXPECT_STREQ("l64a_0200", l64a(2), "0");
    EXPECT_STREQ("l64a_0200", l64a(63), "z");
    EXPECT_STREQ("l64a_0200", l64a(64), "./");
    EXPECT_STREQ("l64a_0200", l64a(128), ".0");
    EXPECT_STREQ("l64a_0200", l64a(4095), "zz");
    EXPECT_STREQ("l64a_0200", l64a(4096), "../");
    EXPECT_STREQ("l64a_0200", l64a(65535), "zzD");
}

/**
 * @tc.name      : l64a_0300
 * @tc.desc      : Verify a64l(l64a(x)) round-trips back to x for int32 range values including negatives.
 * @tc.level     : Level 1
 */
void l64a_0300(void)
{
    long table[] = {0, 1, 2, 63, 64, 4095, 4096, 65535, 65536, 2097151, 2147483647L,
                    -1L, -2147483647L - 1};
    size_t i;

    for (i = 0; i < sizeof(table) / sizeof(table[0]); i++) {
        EXPECT_LONGEQ("l64a_0300", a64l(l64a(table[i])), table[i]);
    }
}

int main(void)
{
    l64a_0100();
    l64a_0200();
    l64a_0300();

    return t_status;
}
