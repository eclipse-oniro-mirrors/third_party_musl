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

#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

#include "functionalext.h"

#define RP_DIR "rp_extra.d"

static int write_file(const char *path, const char *content)
{
    FILE *fp = fopen(path, "w");

    if (fp == NULL) {
        return -1;
    }
    fputs(content, fp);
    fclose(fp);
    return 0;
}

static int build_tree(void)
{
    if (mkdir(RP_DIR, 0777) != 0 && errno != EEXIST) {
        return -1;
    }
    if (mkdir(RP_DIR "/sub", 0777) != 0 && errno != EEXIST) {
        return -1;
    }
    if (write_file(RP_DIR "/a", "A") != 0) {
        return -1;
    }
    if (write_file(RP_DIR "/sub/b", "B") != 0) {
        return -1;
    }
    return 0;
}

static void clear_tree(void)
{
    unlink(RP_DIR "/a");
    unlink(RP_DIR "/sub/b");
    rmdir(RP_DIR "/sub");
    rmdir(RP_DIR);
}

/**
 * @tc.name      : realpath_extra_0100
 * @tc.desc      : Verify realpath resolves the current working directory to the canonical path.
 * @tc.level     : Level 0
 */
void realpath_extra_0100(void)
{
    char buf[PATH_MAX];
    char cwd[PATH_MAX];

    EXPECT_TRUE("realpath_extra_0100", getcwd(cwd, sizeof(cwd)) != NULL);
    EXPECT_TRUE("realpath_extra_0100", realpath(".", buf) != NULL);
    EXPECT_STREQ("realpath_extra_0100", buf, cwd);
}

/**
 * @tc.name      : realpath_extra_0200
 * @tc.desc      : Verify realpath resolves the root directory to itself.
 * @tc.level     : Level 0
 */
void realpath_extra_0200(void)
{
    char buf[PATH_MAX];

    EXPECT_TRUE("realpath_extra_0200", realpath("/", buf) != NULL);
    EXPECT_STREQ("realpath_extra_0200", buf, "/");
}

/**
 * @tc.name      : realpath_extra_0300
 * @tc.desc      : Verify realpath canonicalizes dot, double slash and dotdot components.
 * @tc.level     : Level 0
 */
void realpath_extra_0300(void)
{
    static const char *variants[] = {
        RP_DIR "/a",
        "./" RP_DIR "/a",
        RP_DIR "//a",
        RP_DIR "/sub/../a",
        RP_DIR "/././a",
        "./" RP_DIR "/./sub/../a",
    };
    char buf[PATH_MAX];
    char expected[PATH_MAX];
    size_t i;

    EXPECT_EQ("realpath_extra_0300", build_tree(), 0);
    EXPECT_TRUE("realpath_extra_0300", getcwd(expected, sizeof(expected)) != NULL);
    strcat(expected, "/" RP_DIR "/a");
    for (i = 0; i < sizeof(variants) / sizeof(variants[0]); i++) {
        EXPECT_TRUE("realpath_extra_0300", realpath(variants[i], buf) == buf);
        EXPECT_STREQ("realpath_extra_0300", buf, expected);
    }
    clear_tree();
}

/**
 * @tc.name      : realpath_extra_0400
 * @tc.desc      : Verify realpath reports ENOENT for a missing leaf or intermediate component.
 * @tc.level     : Level 0
 */
void realpath_extra_0400(void)
{
    static const char *paths[] = {
        RP_DIR "/missing",
        RP_DIR "/sub/missing",
        "missing_root_extra",
    };
    char buf[PATH_MAX];
    size_t i;

    EXPECT_EQ("realpath_extra_0400", build_tree(), 0);
    for (i = 0; i < sizeof(paths) / sizeof(paths[0]); i++) {
        char *r;
        int saved;

        errno = 0;
        r = realpath(paths[i], buf);
        saved = errno;
        EXPECT_TRUE("realpath_extra_0400", r == NULL);
        EXPECT_EQ("realpath_extra_0400", saved, ENOENT);
    }
    clear_tree();
}

/**
 * @tc.name      : realpath_extra_0500
 * @tc.desc      : Verify realpath reports ENOTDIR when a path traverses through a regular file.
 * @tc.level     : Level 1
 */
void realpath_extra_0500(void)
{
    char buf[PATH_MAX];
    char *r;
    int saved;

    EXPECT_EQ("realpath_extra_0500", build_tree(), 0);
    errno = 0;
    r = realpath(RP_DIR "/a/x", buf);
    saved = errno;
    EXPECT_TRUE("realpath_extra_0500", r == NULL);
    EXPECT_EQ("realpath_extra_0500", saved, ENOTDIR);
    clear_tree();
}

/**
 * @tc.name      : realpath_extra_0600
 * @tc.desc      : Verify realpath reports ENAMETOOLONG for a component beyond NAME_MAX.
 * @tc.level     : Level 1
 */
void realpath_extra_0600(void)
{
    char longpath[PATH_MAX];
    char buf[PATH_MAX];
    char *r;
    int saved;

    EXPECT_EQ("realpath_extra_0600", build_tree(), 0);
    strcpy(longpath, RP_DIR "/");
    memset(longpath + strlen(RP_DIR) + 1, 'q', 300);
    longpath[strlen(RP_DIR) + 1 + 300] = '\0';
    errno = 0;
    r = realpath(longpath, buf);
    saved = errno;
    EXPECT_TRUE("realpath_extra_0600", r == NULL);
    EXPECT_EQ("realpath_extra_0600", saved, ENAMETOOLONG);
    clear_tree();
}

/**
 * @tc.name      : realpath_extra_0700
 * @tc.desc      : Verify realpath strips a trailing slash from a directory reference.
 * @tc.level     : Level 1
 */
void realpath_extra_0700(void)
{
    char buf[PATH_MAX];
    char expected[PATH_MAX];

    EXPECT_EQ("realpath_extra_0700", build_tree(), 0);
    EXPECT_TRUE("realpath_extra_0700", getcwd(expected, sizeof(expected)) != NULL);
    strcat(expected, "/" RP_DIR "/sub");
    EXPECT_TRUE("realpath_extra_0700", realpath(RP_DIR "/sub/", buf) == buf);
    EXPECT_STREQ("realpath_extra_0700", buf, expected);
    clear_tree();
}

/**
 * @tc.name      : realpath_extra_0800
 * @tc.desc      : Verify realpath allocates a result buffer when resolved is NULL.
 * @tc.level     : Level 0
 */
void realpath_extra_0800(void)
{
    char expected[PATH_MAX];
    char *r;

    EXPECT_EQ("realpath_extra_0800", build_tree(), 0);
    EXPECT_TRUE("realpath_extra_0800", getcwd(expected, sizeof(expected)) != NULL);
    strcat(expected, "/" RP_DIR "/a");
    r = realpath("./" RP_DIR "/a", NULL);
    EXPECT_TRUE("realpath_extra_0800", r != NULL);
    EXPECT_STREQ("realpath_extra_0800", r, expected);
    free(r);
    clear_tree();
}

/**
 * @tc.name      : realpath_extra_0900
 * @tc.desc      : Verify realpath collapses dotdot components that stay inside the tree.
 * @tc.level     : Level 0
 */
void realpath_extra_0900(void)
{
    char buf[PATH_MAX];
    char expected_sub[PATH_MAX];
    char expected_file[PATH_MAX];

    EXPECT_EQ("realpath_extra_0900", build_tree(), 0);
    EXPECT_TRUE("realpath_extra_0900", getcwd(expected_sub, sizeof(expected_sub)) != NULL);
    strcpy(expected_file, expected_sub);
    strcat(expected_sub, "/" RP_DIR "/sub/b");
    strcat(expected_file, "/" RP_DIR "/a");
    EXPECT_TRUE("realpath_extra_0900", realpath(RP_DIR "/sub/../sub/b", buf) == buf);
    EXPECT_STREQ("realpath_extra_0900", buf, expected_sub);
    EXPECT_TRUE("realpath_extra_0900", realpath(RP_DIR "/../" RP_DIR "/a", buf) == buf);
    EXPECT_STREQ("realpath_extra_0900", buf, expected_file);
    clear_tree();
}

/**
 * @tc.name      : realpath_extra_1000
 * @tc.desc      : Verify realpath accepts an absolute input and reproduces it canonically.
 * @tc.level     : Level 0
 */
void realpath_extra_1000(void)
{
    char absolute[PATH_MAX];
    char buf[PATH_MAX];
    char expected[PATH_MAX];

    EXPECT_EQ("realpath_extra_1000", build_tree(), 0);
    EXPECT_TRUE("realpath_extra_1000", getcwd(expected, sizeof(expected)) != NULL);
    strcat(expected, "/" RP_DIR "/a");
    strcpy(absolute, expected);
    EXPECT_TRUE("realpath_extra_1000", realpath(absolute, buf) == buf);
    EXPECT_STREQ("realpath_extra_1000", buf, expected);
    clear_tree();
}

/**
 * @tc.name      : realpath_extra_1100
 * @tc.desc      : Verify realpath rejects an empty path and a null path argument.
 * @tc.level     : Level 1
 */
void realpath_extra_1100(void)
{
    char buf[PATH_MAX];
    char *r;
    int saved;

    errno = 0;
    r = realpath("", buf);
    saved = errno;
    EXPECT_TRUE("realpath_extra_1100", r == NULL);
    EXPECT_EQ("realpath_extra_1100", saved, ENOENT);
    errno = 0;
    r = realpath(NULL, buf);
    saved = errno;
    EXPECT_TRUE("realpath_extra_1100", r == NULL);
    EXPECT_EQ("realpath_extra_1100", saved, EINVAL);
}

/**
 * @tc.name      : realpath_extra_1200
 * @tc.desc      : Verify realpath resolves a trailing dot component on a directory.
 * @tc.level     : Level 1
 */
void realpath_extra_1200(void)
{
    char buf[PATH_MAX];
    char expected[PATH_MAX];

    EXPECT_EQ("realpath_extra_1200", build_tree(), 0);
    EXPECT_TRUE("realpath_extra_1200", getcwd(expected, sizeof(expected)) != NULL);
    strcat(expected, "/" RP_DIR "/sub");
    EXPECT_TRUE("realpath_extra_1200", realpath(RP_DIR "/sub/.", buf) == buf);
    EXPECT_STREQ("realpath_extra_1200", buf, expected);
    clear_tree();
}

/**
 * @tc.name      : realpath_extra_1300
 * @tc.desc      : Verify realpath resolves a trailing dotdot component back to the parent directory.
 * @tc.level     : Level 1
 */
void realpath_extra_1300(void)
{
    char buf[PATH_MAX];
    char expected[PATH_MAX];

    EXPECT_EQ("realpath_extra_1300", build_tree(), 0);
    EXPECT_TRUE("realpath_extra_1300", getcwd(expected, sizeof(expected)) != NULL);
    strcat(expected, "/" RP_DIR);
    EXPECT_TRUE("realpath_extra_1300", realpath(RP_DIR "/sub/..", buf) == buf);
    EXPECT_STREQ("realpath_extra_1300", buf, expected);
    clear_tree();
}

/**
 * @tc.name      : realpath_extra_1400
 * @tc.desc      : Verify realpath canonicalizes a deeply redundant relative path.
 * @tc.level     : Level 1
 */
void realpath_extra_1400(void)
{
    char buf[PATH_MAX];
    char expected[PATH_MAX];

    EXPECT_EQ("realpath_extra_1400", build_tree(), 0);
    EXPECT_TRUE("realpath_extra_1400", getcwd(expected, sizeof(expected)) != NULL);
    strcat(expected, "/" RP_DIR "/sub/b");
    EXPECT_TRUE("realpath_extra_1400",
        realpath("./" RP_DIR "/./sub/.././sub/./b", buf) == buf);
    EXPECT_STREQ("realpath_extra_1400", buf, expected);
    clear_tree();
}

int main(void)
{
    realpath_extra_0100();
    realpath_extra_0200();
    realpath_extra_0300();
    realpath_extra_0400();
    realpath_extra_0500();
    realpath_extra_0600();
    realpath_extra_0700();
    realpath_extra_0800();
    realpath_extra_0900();
    realpath_extra_1000();
    realpath_extra_1100();
    realpath_extra_1200();
    realpath_extra_1300();
    realpath_extra_1400();

    return t_status;
}
