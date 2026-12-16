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

#include <unistd.h>

#include "functionalext.h"

/**
 * @tc.name      : confstr_0100
 * @tc.desc      : Verify confstr(_CS_PATH, NULL, 0) returns the full length including the terminating NUL.
 * @tc.level     : Level 0
 */
void confstr_0100(void)
{
    EXPECT_LONGEQ("confstr_0100", (long)confstr(_CS_PATH, NULL, 0), 14);
}

/**
 * @tc.name      : confstr_0200
 * @tc.desc      : Verify confstr(_CS_PATH) returns "/bin:/usr/bin" when the buffer is large enough.
 * @tc.level     : Level 0
 */
void confstr_0200(void)
{
    char buf[64];

    memset(buf, 0, sizeof(buf));
    EXPECT_LONGEQ("confstr_0200", (long)confstr(_CS_PATH, buf, sizeof(buf)), 14);
    EXPECT_STREQ("confstr_0200", buf, "/bin:/usr/bin");
}

/**
 * @tc.name      : confstr_0300
 * @tc.desc      : Verify confstr truncates the content but still returns the full required length.
 * @tc.level     : Level 1
 */
void confstr_0300(void)
{
    char buf[4];

    memset(buf, 0, sizeof(buf));
    EXPECT_LONGEQ("confstr_0300", (long)confstr(_CS_PATH, buf, sizeof(buf)), 14);
    EXPECT_EQ("confstr_0300", buf[0], '/');
    EXPECT_EQ("confstr_0300", buf[3], '\0');
}

/**
 * @tc.name      : confstr_0400
 * @tc.desc      : Verify confstr returns 0 and sets errno to EINVAL for an invalid name.
 * @tc.level     : Level 2
 */
void confstr_0400(void)
{
    char buf[64];

    errno = 0;
    EXPECT_LONGEQ("confstr_0400", (long)confstr(999, buf, sizeof(buf)), 0);
    EXPECT_EQ("confstr_0400", errno, EINVAL);
}

int main(void)
{
    confstr_0100();
    confstr_0200();
    confstr_0300();
    confstr_0400();

    return t_status;
}
