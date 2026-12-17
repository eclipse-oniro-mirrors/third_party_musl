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
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <pwd.h>
#include "functionalext.h"

#define CUSERID_BUF_LEN (L_cuserid + 8)

static int query_current_user(char *name, size_t size)
{
    struct passwd pw;
    struct passwd *result = NULL;
    char buf[1024];
    int ret = getpwuid_r(geteuid(), &pw, buf, sizeof(buf), &result);
    if (ret != 0 || result == NULL) {
        return -1;
    }
    if (strlen(pw.pw_name) >= size) {
        return -1;
    }
    strcpy(name, pw.pw_name);
    return 0;
}

/**
 * @tc.name      : cuserid_0100
 * @tc.desc      : cuserid writes the effective user name into the buffer
 * @tc.level     : Level 0
 */
void cuserid_0100(void)
{
    char expected[CUSERID_BUF_LEN];
    char buf[CUSERID_BUF_LEN];
    if (query_current_user(expected, sizeof(expected)) != 0) {
        t_error("cuserid_0100 cannot prepare the reference user name\n");
        return;
    }
    char *ret = cuserid(buf);
    EXPECT_PTREQ("cuserid_0100", ret, buf);
    EXPECT_STREQ("cuserid_0100", buf, expected);
}

/**
 * @tc.name      : cuserid_0200
 * @tc.desc      : cuserid without a buffer uses an internal static buffer
 * @tc.level     : Level 0
 */
void cuserid_0200(void)
{
    char expected[CUSERID_BUF_LEN];
    if (query_current_user(expected, sizeof(expected)) != 0) {
        t_error("cuserid_0200 cannot prepare the reference user name\n");
        return;
    }
    char *ret = cuserid(NULL);
    EXPECT_PTRNE("cuserid_0200", ret, NULL);
    EXPECT_STREQ("cuserid_0200", ret, expected);
}

/**
 * @tc.name      : cuserid_0300
 * @tc.desc      : static buffer and caller buffer return the same content
 * @tc.level     : Level 1
 */
void cuserid_0300(void)
{
    char buf[CUSERID_BUF_LEN];
    char *frombuf = cuserid(buf);
    char *fromstatic = cuserid(NULL);
    EXPECT_STRNE("cuserid_0300", frombuf, "");
    EXPECT_STREQ("cuserid_0300", frombuf, fromstatic);
}

/**
 * @tc.name      : cuserid_0400
 * @tc.desc      : repeated calls without a buffer return the same pointer
 * @tc.level     : Level 1
 */
void cuserid_0400(void)
{
    char *first = cuserid(NULL);
    char *second = cuserid(NULL);
    EXPECT_PTRNE("cuserid_0400", first, NULL);
    EXPECT_PTREQ("cuserid_0400", first, second);
}

/**
 * @tc.name      : cuserid_0500
 * @tc.desc      : user name length stays within the documented limit
 * @tc.level     : Level 1
 */
void cuserid_0500(void)
{
    char *ret = cuserid(NULL);
    EXPECT_PTRNE("cuserid_0500", ret, NULL);
    EXPECT_LT("cuserid_0500", (int)strlen(ret), L_cuserid);
}

/**
 * @tc.name      : cuserid_0600
 * @tc.desc      : returned name matches the passwd entry for the effective uid
 * @tc.level     : Level 0
 */
void cuserid_0600(void)
{
    struct passwd pw;
    struct passwd *result = NULL;
    char buf[1024];
    char *ret = cuserid(NULL);
    int rc = getpwuid_r(geteuid(), &pw, buf, sizeof(buf), &result);
    EXPECT_EQ("cuserid_0600", rc, 0);
    EXPECT_PTRNE("cuserid_0600", result, NULL);
    EXPECT_STREQ("cuserid_0600", ret, pw.pw_name);
    EXPECT_EQ("cuserid_0600", pw.pw_uid, (int)geteuid());
}

/**
 * @tc.name      : cuserid_0700
 * @tc.desc      : repeated calls are stable for the same effective user
 * @tc.level     : Level 1
 */
void cuserid_0700(void)
{
    char first[CUSERID_BUF_LEN];
    char *one = cuserid(NULL);
    strncpy(first, one, sizeof(first) - 1);
    first[sizeof(first) - 1] = '\0';
    for (int i = 0; i < 5; i++) {
        char *again = cuserid(NULL);
        EXPECT_STREQ("cuserid_0700", again, first);
    }
}

/**
 * @tc.name      : cuserid_0800
 * @tc.desc      : caller buffer content is preserved by the copy semantics
 * @tc.level     : Level 1
 */
void cuserid_0800(void)
{
    char expected[CUSERID_BUF_LEN];
    char keep[CUSERID_BUF_LEN];
    if (query_current_user(expected, sizeof(expected)) != 0) {
        t_error("cuserid_0800 cannot prepare the reference user name\n");
        return;
    }
    char buf[CUSERID_BUF_LEN];
    (void)cuserid(buf);
    strcpy(keep, buf);
    (void)cuserid(NULL);
    EXPECT_STREQ("cuserid_0800", keep, expected);
}

/**
 * @tc.name      : cuserid_0900
 * @tc.desc      : a larger buffer is filled with the same user name
 * @tc.level     : Level 1
 */
void cuserid_0900(void)
{
    char expected[CUSERID_BUF_LEN];
    char bigbuf[128];
    if (query_current_user(expected, sizeof(expected)) != 0) {
        t_error("cuserid_0900 cannot prepare the reference user name\n");
        return;
    }
    memset(bigbuf, 'x', sizeof(bigbuf));
    char *ret = cuserid(bigbuf);
    EXPECT_PTREQ("cuserid_0900", ret, bigbuf);
    EXPECT_STREQ("cuserid_0900", bigbuf, expected);
}

/**
 * @tc.name      : cuserid_1000
 * @tc.desc      : the USER environment variable does not affect the result
 * @tc.level     : Level 2
 */
void cuserid_1000(void)
{
    char expected[CUSERID_BUF_LEN];
    if (query_current_user(expected, sizeof(expected)) != 0) {
        t_error("cuserid_1000 cannot prepare the reference user name\n");
        return;
    }
    char saved[64] = {0};
    char *old = getenv("USER");
    if (old != NULL) {
        strncpy(saved, old, sizeof(saved) - 1);
    }
    int rc = setenv("USER", "nobody-at-all", 1);
    EXPECT_EQ("cuserid_1000", rc, 0);
    char *ret = cuserid(NULL);
    EXPECT_STREQ("cuserid_1000", ret, expected);
    if (old != NULL) {
        (void)setenv("USER", saved, 1);
    } else {
        (void)unsetenv("USER");
    }
}

/**
 * @tc.name      : cuserid_1100
 * @tc.desc      : buffer and static results agree over repeated calls
 * @tc.level     : Level 1
 */
void cuserid_1100(void)
{
    for (int i = 0; i < 5; i++) {
        char buf[CUSERID_BUF_LEN];
        char *frombuf = cuserid(buf);
        char *fromstatic = cuserid(NULL);
        EXPECT_PTREQ("cuserid_1100", frombuf, buf);
        EXPECT_STREQ("cuserid_1100", frombuf, fromstatic);
    }
}

/**
 * @tc.name      : cuserid_1200
 * @tc.desc      : returned name is nul terminated
 * @tc.level     : Level 1
 */
void cuserid_1200(void)
{
    char buf[CUSERID_BUF_LEN];
    memset(buf, 'a', sizeof(buf));
    char *ret = cuserid(buf);
    EXPECT_PTREQ("cuserid_1200", ret, buf);
    size_t len = strlen(buf);
    EXPECT_LT("cuserid_1200", (int)len, (int)sizeof(buf));
    EXPECT_EQ("cuserid_1200", buf[len], '\0');
}

/**
 * @tc.name      : cuserid_1300
 * @tc.desc      : repeated passwd lookups still agree with cuserid
 * @tc.level     : Level 1
 */
void cuserid_1300(void)
{
    char expected[CUSERID_BUF_LEN];
    if (query_current_user(expected, sizeof(expected)) != 0) {
        t_error("cuserid_1300 cannot prepare the reference user name\n");
        return;
    }
    for (int i = 0; i < 4; i++) {
        char again[CUSERID_BUF_LEN];
        if (query_current_user(again, sizeof(again)) != 0) {
            t_error("cuserid_1300 cannot repeat the lookup\n");
            return;
        }
        EXPECT_STREQ("cuserid_1300", again, expected);
        char *ret = cuserid(NULL);
        EXPECT_STREQ("cuserid_1300", ret, expected);
    }
}

/**
 * @tc.name      : cuserid_1400
 * @tc.desc      : cuserid does not disturb errno on the success path
 * @tc.level     : Level 1
 */
void cuserid_1400(void)
{
    errno = 0;
    char buf[CUSERID_BUF_LEN];
    (void)cuserid(buf);
    EXPECT_EQ("cuserid_1400", errno, 0);
}

/**
 * @tc.name      : cuserid_1500
 * @tc.desc      : provided buffer content equals the static result
 * @tc.level     : Level 0
 */
void cuserid_1500(void)
{
    char buf[CUSERID_BUF_LEN];
    char *frombuf = cuserid(buf);
    char *fromstatic = cuserid(NULL);
    EXPECT_PTRNE("cuserid_1500", frombuf, NULL);
    EXPECT_PTRNE("cuserid_1500", fromstatic, NULL);
    EXPECT_PTRNE("cuserid_1500", frombuf, fromstatic);
    EXPECT_STREQ("cuserid_1500", frombuf, fromstatic);
}

int main(int argc, char *argv[])
{
    cuserid_0100();
    cuserid_0200();
    cuserid_0300();
    cuserid_0400();
    cuserid_0500();
    cuserid_0600();
    cuserid_0700();
    cuserid_0800();
    cuserid_0900();
    cuserid_1000();
    cuserid_1100();
    cuserid_1200();
    cuserid_1300();
    cuserid_1400();
    cuserid_1500();
    return t_status;
}
