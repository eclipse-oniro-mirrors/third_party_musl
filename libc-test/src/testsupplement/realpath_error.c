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
#include <limits.h>
#include <sys/stat.h>

#include "functionalext.h"

#define DEEP_LEVELS 22
#define DEEP_NAME_LEN 200

/**
 * @tc.name      : realpath_error_0100
 * @tc.desc      : Verify realpath returns NULL and sets errno to ENAMETOOLONG for an existing path longer than PATH_MAX.
 * @tc.level     : Level 2
 */
void realpath_error_0100(void)
{
    char path[PATH_MAX * 2];
    char resolved[PATH_MAX];
    size_t lens[DEEP_LEVELS + 1];
    char *result;
    size_t l;
    int i;

    strcpy(path, "rltdeep");
    lens[0] = strlen(path);
    mkdir(path, 0777);
    for (i = 0; i < DEEP_LEVELS; i++) {
        l = strlen(path);
        path[l] = '/';
        memset(path + l + 1, 'a', DEEP_NAME_LEN);
        path[l + 1 + DEEP_NAME_LEN] = '\0';
        lens[i + 1] = l + 1 + DEEP_NAME_LEN;
        mkdir(path, 0777);
    }

    errno = 0;
    result = realpath(path, resolved);
    EXPECT_PTREQ("realpath_error_0100", result, NULL);
    EXPECT_EQ("realpath_error_0100", errno, ENAMETOOLONG);

    for (i = DEEP_LEVELS; i >= 1; i--) {
        path[lens[i]] = '\0';
        rmdir(path);
    }
    rmdir("rltdeep");
}

/**
 * @tc.name      : realpath_error_0200
 * @tc.desc      : Verify realpath returns NULL and sets errno to ELOOP for two symlinks pointing at each other.
 * @tc.level     : Level 2
 */
void realpath_error_0200(void)
{
    char name1[64];
    char name2[64];
    char resolved[PATH_MAX];
    char *result;

    snprintf(name1, sizeof(name1), "rltloop_a_%ld", (long)getpid());
    snprintf(name2, sizeof(name2), "rltloop_b_%ld", (long)getpid());
    EXPECT_EQ("realpath_error_0200", symlink(name2, name1), 0);
    EXPECT_EQ("realpath_error_0200", symlink(name1, name2), 0);

    errno = 0;
    result = realpath(name1, resolved);
    EXPECT_PTREQ("realpath_error_0200", result, NULL);
    EXPECT_EQ("realpath_error_0200", errno, ELOOP);

    unlink(name1);
    unlink(name2);
}

int main(void)
{
    realpath_error_0100();
    realpath_error_0200();

    return t_status;
}
