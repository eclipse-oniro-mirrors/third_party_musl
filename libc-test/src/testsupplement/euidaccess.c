/*
 * Copyright (c) 2026 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#define _GNU_SOURCE
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include "functionalext.h"

#ifndef EUIDACCESS_TEST_DIR
#define EUIDACCESS_TEST_DIR "/data/local/tmp/euidaccess_test_dir"
#endif
#define EUIDACCESS_FILE_RW EUIDACCESS_TEST_DIR "/rw_file.txt"
#define EUIDACCESS_FILE_RO EUIDACCESS_TEST_DIR "/ro_file.txt"
#define EUIDACCESS_FILE_NONE EUIDACCESS_TEST_DIR "/no_such_file.txt"

static int prepare_test_dir(void)
{
    if (mkdir(EUIDACCESS_TEST_DIR, 0777) != 0 && errno != EEXIST) {
        return -1;
    }
    int fd = open(EUIDACCESS_FILE_RW, O_CREAT | O_TRUNC | O_WRONLY, 0666);
    if (fd < 0) {
        return -1;
    }
    if (write(fd, "content", sizeof("content")) < 0) {
        close(fd);
        return -1;
    }
    close(fd);
    fd = open(EUIDACCESS_FILE_RO, O_CREAT | O_TRUNC | O_WRONLY, 0444);
    if (fd < 0) {
        return -1;
    }
    close(fd);
    if (chmod(EUIDACCESS_FILE_RO, 0444) != 0) {
        return -1;
    }
    return 0;
}

static void cleanup_test_dir(void)
{
    (void)unlink(EUIDACCESS_FILE_RW);
    (void)unlink(EUIDACCESS_FILE_RO);
    (void)rmdir(EUIDACCESS_TEST_DIR);
}

/**
 * @tc.name      : euidaccess_0100
 * @tc.desc      : an existing file is accessible for reading and writing
 * @tc.level     : Level 0
 */
void euidaccess_0100(void)
{
    int ret = euidaccess(EUIDACCESS_FILE_RW, R_OK);
    EXPECT_EQ("euidaccess_0100", ret, 0);
    ret = euidaccess(EUIDACCESS_FILE_RW, W_OK);
    EXPECT_EQ("euidaccess_0100", ret, 0);
    ret = euidaccess(EUIDACCESS_FILE_RW, R_OK | W_OK);
    EXPECT_EQ("euidaccess_0100", ret, 0);
}

/**
 * @tc.name      : euidaccess_0200
 * @tc.desc      : file existence check succeeds for an existing file
 * @tc.level     : Level 0
 */
void euidaccess_0200(void)
{
    int ret = euidaccess(EUIDACCESS_FILE_RW, F_OK);
    EXPECT_EQ("euidaccess_0200", ret, 0);
}

/**
 * @tc.name      : euidaccess_0300
 * @tc.desc      : a missing file fails with ENOENT
 * @tc.level     : Level 2
 */
void euidaccess_0300(void)
{
    errno = 0;
    int ret = euidaccess(EUIDACCESS_FILE_NONE, R_OK);
    EXPECT_EQ("euidaccess_0300", ret, -1);
    EXPECT_EQ("euidaccess_0300", errno, ENOENT);
}

/**
 * @tc.name      : euidaccess_0400
 * @tc.desc      : a missing file fails existence check with ENOENT
 * @tc.level     : Level 2
 */
void euidaccess_0400(void)
{
    errno = 0;
    int ret = euidaccess(EUIDACCESS_FILE_NONE, F_OK);
    EXPECT_EQ("euidaccess_0400", ret, -1);
    EXPECT_EQ("euidaccess_0400", errno, ENOENT);
}

/**
 * @tc.name      : euidaccess_0500
 * @tc.desc      : a directory is accessible for reading and writing
 * @tc.level     : Level 0
 */
void euidaccess_0500(void)
{
    int ret = euidaccess(EUIDACCESS_TEST_DIR, R_OK);
    EXPECT_EQ("euidaccess_0500", ret, 0);
    ret = euidaccess(EUIDACCESS_TEST_DIR, W_OK);
    EXPECT_EQ("euidaccess_0500", ret, 0);
    ret = euidaccess(EUIDACCESS_TEST_DIR, X_OK);
    EXPECT_EQ("euidaccess_0500", ret, 0);
}

/**
 * @tc.name      : euidaccess_0600
 * @tc.desc      : write permission on a read only file depends on the user
 * @tc.level     : Level 1
 */
void euidaccess_0600(void)
{
    struct stat st;
    if (stat(EUIDACCESS_FILE_RO, &st) != 0) {
        t_error("euidaccess_0600 cannot stat the read only file\n");
        return;
    }
    if ((st.st_mode & 0777) != 0444) {
        return;
    }
    errno = 0;
    int ret = euidaccess(EUIDACCESS_FILE_RO, W_OK);
    if (geteuid() == 0) {
        EXPECT_EQ("euidaccess_0600", ret, 0);
    } else {
        EXPECT_EQ("euidaccess_0600", ret, -1);
        EXPECT_EQ("euidaccess_0600", errno, EACCES);
    }
}

/**
 * @tc.name      : euidaccess_0700
 * @tc.desc      : the read only file remains readable
 * @tc.level     : Level 0
 */
void euidaccess_0700(void)
{
    int ret = euidaccess(EUIDACCESS_FILE_RO, R_OK);
    EXPECT_EQ("euidaccess_0700", ret, 0);
}

/**
 * @tc.name      : euidaccess_0800
 * @tc.desc      : execute permission is denied for a plain data file
 * @tc.level     : Level 1
 */
void euidaccess_0800(void)
{
    struct stat st;
    if (stat(EUIDACCESS_FILE_RW, &st) != 0) {
        t_error("euidaccess_0800 cannot stat the writable file\n");
        return;
    }
    if ((st.st_mode & 0111) != 0) {
        return;
    }
    errno = 0;
    int ret = euidaccess(EUIDACCESS_FILE_RW, X_OK);
    if (geteuid() == 0) {
        EXPECT_EQ("euidaccess_0800", ret, 0);
    } else {
        EXPECT_EQ("euidaccess_0800", ret, -1);
        EXPECT_EQ("euidaccess_0800", errno, EACCES);
    }
}

/**
 * @tc.name      : euidaccess_0900
 * @tc.desc      : mode combinations on the same existing file
 * @tc.level     : Level 1
 */
void euidaccess_0900(void)
{
    static const int modes[] = {R_OK, W_OK, R_OK | W_OK, F_OK};
    const int total = sizeof(modes) / sizeof(modes[0]);
    for (int i = 0; i < total; i++) {
        errno = 0;
        int ret = euidaccess(EUIDACCESS_FILE_RW, modes[i]);
        EXPECT_EQ("euidaccess_0900", ret, 0);
    }
}

/**
 * @tc.name      : euidaccess_1000
 * @tc.desc      : missing file reports ENOENT for every mode
 * @tc.level     : Level 2
 */
void euidaccess_1000(void)
{
    static const int modes[] = {R_OK, W_OK, X_OK, F_OK, R_OK | W_OK};
    const int total = sizeof(modes) / sizeof(modes[0]);
    for (int i = 0; i < total; i++) {
        errno = 0;
        int ret = euidaccess(EUIDACCESS_FILE_NONE, modes[i]);
        EXPECT_EQ("euidaccess_1000", ret, -1);
        EXPECT_EQ("euidaccess_1000", errno, ENOENT);
    }
}

/**
 * @tc.name      : euidaccess_1100
 * @tc.desc      : result agrees with the eaccess alias on the same file
 * @tc.level     : Level 1
 */
void euidaccess_1100(void)
{
    int a = euidaccess(EUIDACCESS_FILE_RW, R_OK);
    int b = eaccess(EUIDACCESS_FILE_RW, R_OK);
    EXPECT_EQ("euidaccess_1100", a, b);
    a = euidaccess(EUIDACCESS_FILE_NONE, F_OK);
    b = eaccess(EUIDACCESS_FILE_NONE, F_OK);
    EXPECT_EQ("euidaccess_1100", a, -1);
    EXPECT_EQ("euidaccess_1100", b, -1);
}

/**
 * @tc.name      : euidaccess_1200
 * @tc.desc      : a relative path from the current directory works
 * @tc.level     : Level 1
 */
void euidaccess_1200(void)
{
    char saved[512];
    char *cwd = getcwd(saved, sizeof(saved));
    EXPECT_PTRNE("euidaccess_1200", cwd, NULL);
    if (chdir(EUIDACCESS_TEST_DIR) != 0) {
        t_error("euidaccess_1200 cannot enter the test directory\n");
        return;
    }
    int ret = euidaccess("rw_file.txt", R_OK);
    EXPECT_EQ("euidaccess_1200", ret, 0);
    errno = 0;
    ret = euidaccess("no_such_file.txt", F_OK);
    EXPECT_EQ("euidaccess_1200", ret, -1);
    EXPECT_EQ("euidaccess_1200", errno, ENOENT);
    if (chdir(saved) != 0) {
        t_error("euidaccess_1200 cannot restore the working directory\n");
    }
}

/**
 * @tc.name      : euidaccess_1300
 * @tc.desc      : empty path fails with ENOENT
 * @tc.level     : Level 2
 */
void euidaccess_1300(void)
{
    errno = 0;
    int ret = euidaccess("", R_OK);
    EXPECT_EQ("euidaccess_1300", ret, -1);
    EXPECT_EQ("euidaccess_1300", errno, ENOENT);
}

/**
 * @tc.name      : euidaccess_1400
 * @tc.desc      : a deeply nested missing path fails with ENOENT
 * @tc.level     : Level 2
 */
void euidaccess_1400(void)
{
    errno = 0;
    const char *deep = EUIDACCESS_TEST_DIR "/a/b/c/d/missing.txt";
    int ret = euidaccess(deep, R_OK);
    EXPECT_EQ("euidaccess_1400", ret, -1);
    EXPECT_EQ("euidaccess_1400", errno, ENOENT);
}

int main(int argc, char *argv[])
{
    int rc = prepare_test_dir();
    EXPECT_EQ("euidaccess_prepare", rc, 0);
    euidaccess_0100();
    euidaccess_0200();
    euidaccess_0300();
    euidaccess_0400();
    euidaccess_0500();
    euidaccess_0600();
    euidaccess_0700();
    euidaccess_0800();
    euidaccess_0900();
    euidaccess_1000();
    euidaccess_1100();
    euidaccess_1200();
    euidaccess_1300();
    euidaccess_1400();
    cleanup_test_dir();
    return t_status;
}
