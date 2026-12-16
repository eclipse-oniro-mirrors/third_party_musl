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
 * @tc.name      : div_edge_0100
 * @tc.desc      : Verify div(-17, 5) truncates the quotient towards zero and the remainder keeps the dividend sign.
 * @tc.level     : Level 0
 */
void div_edge_0100(void)
{
    div_t result = div(-17, 5);

    EXPECT_EQ("div_edge_0100", result.quot, -3);
    EXPECT_EQ("div_edge_0100", result.rem, -2);
}

/**
 * @tc.name      : div_edge_0200
 * @tc.desc      : Verify div(17, -5) truncates the quotient towards zero and the remainder keeps the dividend sign.
 * @tc.level     : Level 0
 */
void div_edge_0200(void)
{
    div_t result = div(17, -5);

    EXPECT_EQ("div_edge_0200", result.quot, -3);
    EXPECT_EQ("div_edge_0200", result.rem, 2);
}

/**
 * @tc.name      : div_edge_0300
 * @tc.desc      : Verify div(-17, -5) truncates the quotient towards zero and the remainder keeps the dividend sign.
 * @tc.level     : Level 0
 */
void div_edge_0300(void)
{
    div_t result = div(-17, -5);

    EXPECT_EQ("div_edge_0300", result.quot, 3);
    EXPECT_EQ("div_edge_0300", result.rem, -2);
}

/**
 * @tc.name      : div_edge_0400
 * @tc.desc      : Verify div(0, 5) gives a zero quotient and a zero remainder.
 * @tc.level     : Level 1
 */
void div_edge_0400(void)
{
    div_t result = div(0, 5);

    EXPECT_EQ("div_edge_0400", result.quot, 0);
    EXPECT_EQ("div_edge_0400", result.rem, 0);
}

/**
 * @tc.name      : div_edge_0500
 * @tc.desc      : Verify div agrees with ldiv and lldiv for the same signed operands.
 * @tc.level     : Level 0
 */
void div_edge_0500(void)
{
    int num[] = {17, -17, 5, -5, 0, 123, -123};
    int den[] = {5, -5, 7, -7, 123, -123};
    size_t i;
    size_t j;

    for (i = 0; i < sizeof(num) / sizeof(num[0]); i++) {
        for (j = 0; j < sizeof(den) / sizeof(den[0]); j++) {
            div_t d = div(num[i], den[j]);
            ldiv_t l = ldiv(num[i], den[j]);
            lldiv_t ll = lldiv(num[i], den[j]);
            EXPECT_EQ("div_edge_0500", d.quot, (int)l.quot);
            EXPECT_EQ("div_edge_0500", d.rem, (int)l.rem);
            EXPECT_EQ("div_edge_0500", d.quot, (int)ll.quot);
            EXPECT_EQ("div_edge_0500", d.rem, (int)ll.rem);
        }
    }
}

int main(void)
{
    div_edge_0100();
    div_edge_0200();
    div_edge_0300();
    div_edge_0400();
    div_edge_0500();

    return t_status;
}
