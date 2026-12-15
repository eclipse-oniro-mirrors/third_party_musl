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

/* 验证启用 MUSL_EXTERNAL_FUNCTION 时的 ext 回退行为 */
#include "passwd_ext_test_common.h"

static void passwd_query_first_ok_001(void)
{
    static const char *const test = "passwd_query_first_ok_001";
    struct outcome o;

    MAKE_SANDBOX(test, FIX_BOTH);
    o = Run(root, OP_PWUID, NULL, NORMAL_UID);
    if (Prepare(test, &o)) {
        CheckUser(test, &o, NORMAL_UID, "normal");
        CheckErr(test, &o, 0);
    }
    o = Run(root, OP_PWNAM, "normal", 0);
    if (Prepare(test, &o)) {
        CheckUser(test, &o, NORMAL_UID, "normal");
        CheckErr(test, &o, 0);
    }
    o = Run(root, OP_PWUIDR, NULL, NORMAL_UID);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, 0);
        CheckUser(test, &o, NORMAL_UID, "normal");
        CheckErr(test, &o, 0);
    }
    o = Run(root, OP_PWNAMR, "normal", 0);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, 0);
        CheckUser(test, &o, NORMAL_UID, "normal");
        CheckErr(test, &o, 0);
    }
    o = Run(root, OP_PWNAM, "fallback", 0);
    if (Prepare(test, &o)) {
        CheckUser(test, &o, FALLBACK_UID, "fallback");
        CheckErr(test, &o, 0);
    }
    o = Run(root, OP_PWUID, NULL, FALLBACK_UID);
    if (Prepare(test, &o)) {
        CheckUser(test, &o, FALLBACK_UID, "fallback");
        CheckErr(test, &o, 0);
    }
    o = Run(root, OP_PWUIDR, NULL, FALLBACK_UID);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, 0);
        CheckUser(test, &o, FALLBACK_UID, "fallback");
        CheckErr(test, &o, 0);
    }
    o = Run(root, OP_PWNAMR, "fallback", 0);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, 0);
        CheckUser(test, &o, FALLBACK_UID, "fallback");
        CheckErr(test, &o, 0);
    }
    SandboxDestroy(root);
}

static void passwd_query_fallback_002(void)
{
    static const char *const test = "passwd_query_fallback_002";
    struct outcome o;

    MAKE_SANDBOX(test, FIX_SECOND_ONLY);
    o = Run(root, OP_PWUID, NULL, FALLBACK_UID);
    if (Prepare(test, &o)) {
        CheckUser(test, &o, FALLBACK_UID, "fallback");
        CheckErr(test, &o, 0);
    }
    o = Run(root, OP_PWNAM, "fallback", 0);
    if (Prepare(test, &o)) {
        CheckUser(test, &o, FALLBACK_UID, "fallback");
        CheckErr(test, &o, 0);
    }
    o = Run(root, OP_PWUIDR, NULL, FALLBACK_UID);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, 0);
        CheckUser(test, &o, FALLBACK_UID, "fallback");
        CheckErr(test, &o, 0);
    }
    o = Run(root, OP_PWNAMR, "fallback", 0);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, 0);
        CheckUser(test, &o, FALLBACK_UID, "fallback");
        CheckErr(test, &o, 0);
    }
    o = Run(root, OP_PWUID, NULL, NORMAL_UID);
    if (Prepare(test, &o)) {
        CheckMissing(test, &o, ENOENT);
    }
    o = Run(root, OP_PWUIDR, NULL, NORMAL_UID);
    if (Prepare(test, &o)) {
        CheckMissing(test, &o, ENOENT);
        CheckRc(test, &o, ENOENT);
    }
    SandboxDestroy(root);
}

static void passwd_query_both_fail_003(void)
{
    static const char *const test = "passwd_query_both_fail_003";
    struct outcome o;

    MAKE_SANDBOX(test, FIX_NONE);
    o = Run(root, OP_PWUID, NULL, NORMAL_UID);
    if (Prepare(test, &o)) {
        CheckMissing(test, &o, ENOENT);
    }
    o = Run(root, OP_PWNAM, "normal", 0);
    if (Prepare(test, &o)) {
        CheckMissing(test, &o, ENOENT);
    }
    o = Run(root, OP_PWUIDR, NULL, NORMAL_UID);
    if (Prepare(test, &o)) {
        CheckMissing(test, &o, ENOENT);
        CheckRc(test, &o, ENOENT);
    }
    o = Run(root, OP_PWNAMR, "normal", 0);
    if (Prepare(test, &o)) {
        CheckMissing(test, &o, ENOENT);
        CheckRc(test, &o, ENOENT);
    }
    SandboxDestroy(root);
}

static void passwd_query_errno_restore_004(void)
{
    static const char *const test = "passwd_query_errno_restore_004";
    struct outcome o;

    MAKE_SANDBOX(test, FIX_FIRST_LOOP);
    o = Run(root, OP_PWUID, NULL, NORMAL_UID);
    if (Prepare(test, &o)) {
        CheckMissing(test, &o, ELOOP);
    }
    o = Run(root, OP_PWUIDR, NULL, NORMAL_UID);
    if (Prepare(test, &o)) {
        CheckMissing(test, &o, ELOOP);
        CheckRc(test, &o, ELOOP);
    }
    o = Run(root, OP_PWNAM, "normal", 0);
    if (Prepare(test, &o)) {
        CheckMissing(test, &o, ELOOP);
    }
    SandboxDestroy(root);
}

static void passwd_iter_first_ok_005(void)
{
    static const char *const test = "passwd_iter_first_ok_005";
    struct outcome o;

    MAKE_SANDBOX(test, FIX_BOTH);
    o = Run(root, OP_PWENT, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 3);
        CheckErr(test, &o, 0);
    }
    o = Run(root, OP_PWENTR, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 3);
        CheckRc(test, &o, ENOENT);
        CheckErr(test, &o, ENOENT);
    }
    SandboxDestroy(root);
}

static void passwd_iter_fallback_006(void)
{
    static const char *const test = "passwd_iter_fallback_006";
    struct outcome o;

    MAKE_SANDBOX(test, FIX_SECOND_ONLY);
    o = Run(root, OP_PWENT, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 2);
        CheckErr(test, &o, 0);
    }
    o = Run(root, OP_PWENTR, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 2);
        CheckRc(test, &o, ENOENT);
        CheckErr(test, &o, ENOENT);
    }
    SandboxDestroy(root);
}

static void passwd_iter_both_fail_007(void)
{
    static const char *const test = "passwd_iter_both_fail_007";
    struct outcome o;

    MAKE_SANDBOX(test, FIX_NONE);
    o = Run(root, OP_PWENT, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 0);
        CheckErr(test, &o, ENOENT);
    }
    o = Run(root, OP_PWENTR, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 0);
        CheckRc(test, &o, ENOENT);
        CheckErr(test, &o, ENOENT);
    }
    SandboxDestroy(root);
}

static void passwd_iter_errno_restore_008(void)
{
    static const char *const test = "passwd_iter_errno_restore_008";
    struct outcome o;

    MAKE_SANDBOX(test, FIX_FIRST_LOOP);
    o = Run(root, OP_PWENT, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 0);
        CheckErr(test, &o, ELOOP);
    }
    o = Run(root, OP_PWENTR, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 0);
        CheckRc(test, &o, ENOENT);
        CheckErr(test, &o, ENOENT);
    }
    SandboxDestroy(root);
}

static void group_query_first_ok_009(void)
{
    static const char *const test = "group_query_first_ok_009";
    struct outcome o;

    MAKE_SANDBOX(test, FIX_BOTH);
    o = Run(root, OP_GRGID, NULL, NORMAL_GID);
    if (Prepare(test, &o)) {
        CheckGroup(test, &o, NORMAL_GID, "gnormal");
        CheckErr(test, &o, 0);
    }
    o = Run(root, OP_GRNAM, "gnormal", 0);
    if (Prepare(test, &o)) {
        CheckGroup(test, &o, NORMAL_GID, "gnormal");
        CheckErr(test, &o, 0);
    }
    o = Run(root, OP_GRGIDR, NULL, NORMAL_GID);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, 0);
        CheckGroup(test, &o, NORMAL_GID, "gnormal");
        CheckErr(test, &o, 0);
    }
    o = Run(root, OP_GRNAMR, "gnormal", 0);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, 0);
        CheckGroup(test, &o, NORMAL_GID, "gnormal");
        CheckErr(test, &o, 0);
    }
    o = Run(root, OP_GRNAM, "gfallback", 0);
    if (Prepare(test, &o)) {
        CheckGroup(test, &o, FALLBACK_GID, "gfallback");
        CheckErr(test, &o, 0);
    }
    o = Run(root, OP_GRGID, NULL, FALLBACK_GID);
    if (Prepare(test, &o)) {
        CheckGroup(test, &o, FALLBACK_GID, "gfallback");
        CheckErr(test, &o, 0);
    }
    o = Run(root, OP_GRGIDR, NULL, FALLBACK_GID);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, 0);
        CheckGroup(test, &o, FALLBACK_GID, "gfallback");
        CheckErr(test, &o, 0);
    }
    o = Run(root, OP_GRNAMR, "gfallback", 0);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, 0);
        CheckGroup(test, &o, FALLBACK_GID, "gfallback");
        CheckErr(test, &o, 0);
    }
    SandboxDestroy(root);
}

static void group_query_fallback_010(void)
{
    static const char *const test = "group_query_fallback_010";
    struct outcome o;

    MAKE_SANDBOX(test, FIX_SECOND_ONLY);
    o = Run(root, OP_GRGID, NULL, FALLBACK_GID);
    if (Prepare(test, &o)) {
        CheckGroup(test, &o, FALLBACK_GID, "gfallback");
        CheckErr(test, &o, 0);
    }
    o = Run(root, OP_GRNAM, "gfallback", 0);
    if (Prepare(test, &o)) {
        CheckGroup(test, &o, FALLBACK_GID, "gfallback");
        CheckErr(test, &o, 0);
    }
    o = Run(root, OP_GRGIDR, NULL, FALLBACK_GID);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, 0);
        CheckGroup(test, &o, FALLBACK_GID, "gfallback");
        CheckErr(test, &o, 0);
    }
    o = Run(root, OP_GRNAMR, "gfallback", 0);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, 0);
        CheckGroup(test, &o, FALLBACK_GID, "gfallback");
        CheckErr(test, &o, 0);
    }
    o = Run(root, OP_GRGID, NULL, NORMAL_GID);
    if (Prepare(test, &o)) {
        CheckMissing(test, &o, ENOENT);
    }
    o = Run(root, OP_GRGIDR, NULL, NORMAL_GID);
    if (Prepare(test, &o)) {
        CheckMissing(test, &o, ENOENT);
        CheckRc(test, &o, ENOENT);
    }
    SandboxDestroy(root);
}

static void group_query_both_fail_011(void)
{
    static const char *const test = "group_query_both_fail_011";
    struct outcome o;

    MAKE_SANDBOX(test, FIX_NONE);
    o = Run(root, OP_GRGID, NULL, NORMAL_GID);
    if (Prepare(test, &o)) {
        CheckMissing(test, &o, ENOENT);
    }
    o = Run(root, OP_GRNAM, "gnormal", 0);
    if (Prepare(test, &o)) {
        CheckMissing(test, &o, ENOENT);
    }
    o = Run(root, OP_GRGIDR, NULL, NORMAL_GID);
    if (Prepare(test, &o)) {
        CheckMissing(test, &o, ENOENT);
        CheckRc(test, &o, ENOENT);
    }
    o = Run(root, OP_GRNAMR, "gnormal", 0);
    if (Prepare(test, &o)) {
        CheckMissing(test, &o, ENOENT);
        CheckRc(test, &o, ENOENT);
    }
    SandboxDestroy(root);
}

static void group_query_errno_restore_012(void)
{
    static const char *const test = "group_query_errno_restore_012";
    struct outcome o;

    MAKE_SANDBOX(test, FIX_FIRST_LOOP);
    o = Run(root, OP_GRGID, NULL, NORMAL_GID);
    if (Prepare(test, &o)) {
        CheckMissing(test, &o, ELOOP);
    }
    o = Run(root, OP_GRGIDR, NULL, NORMAL_GID);
    if (Prepare(test, &o)) {
        CheckMissing(test, &o, ELOOP);
        CheckRc(test, &o, ELOOP);
    }
    SandboxDestroy(root);
}

static void group_iter_first_ok_013(void)
{
    static const char *const test = "group_iter_first_ok_013";
    struct outcome o;

    MAKE_SANDBOX(test, FIX_BOTH);
    o = Run(root, OP_GRENT, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 2);
        CheckErr(test, &o, 0);
    }
    o = Run(root, OP_GRENTR, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 2);
        CheckRc(test, &o, ENOENT);
        CheckErr(test, &o, ENOENT);
    }
    SandboxDestroy(root);
}

static void group_iter_fallback_014(void)
{
    static const char *const test = "group_iter_fallback_014";
    struct outcome o;

    MAKE_SANDBOX(test, FIX_SECOND_ONLY);
    o = Run(root, OP_GRENT, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 1);
        CheckErr(test, &o, 0);
    }
    o = Run(root, OP_GRENTR, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 1);
        CheckRc(test, &o, ENOENT);
        CheckErr(test, &o, ENOENT);
    }
    SandboxDestroy(root);
}

static void group_iter_both_fail_015(void)
{
    static const char *const test = "group_iter_both_fail_015";
    struct outcome o;

    MAKE_SANDBOX(test, FIX_NONE);
    o = Run(root, OP_GRENT, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 0);
        CheckErr(test, &o, ENOENT);
    }
    o = Run(root, OP_GRENTR, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 0);
        CheckRc(test, &o, ENOENT);
        CheckErr(test, &o, ENOENT);
    }
    SandboxDestroy(root);
}

static void group_iter_errno_restore_016(void)
{
    static const char *const test = "group_iter_errno_restore_016";
    struct outcome o;

    MAKE_SANDBOX(test, FIX_FIRST_LOOP);
    o = Run(root, OP_GRENT, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 0);
        CheckErr(test, &o, ELOOP);
    }
    o = Run(root, OP_GRENTR, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 0);
        CheckRc(test, &o, ENOENT);
        CheckErr(test, &o, ENOENT);
    }
    SandboxDestroy(root);
}

static void grouplist_first_ok_017(void)
{
    static const char *const test = "grouplist_first_ok_017";
    struct outcome o;

    MAKE_SANDBOX(test, FIX_BOTH);
    o = Run(root, OP_GROUPLIST, "guser", BASE_GID);
    if (Prepare(test, &o)) {
        CheckList(test, &o, 2, 2, BASE_GID, NORMAL_GID);
        CheckErr(test, &o, 0);
    }
    SandboxDestroy(root);
}

static void grouplist_fallback_018(void)
{
    static const char *const test = "grouplist_fallback_018";
    struct outcome o;

    MAKE_SANDBOX(test, FIX_SECOND_ONLY);
    o = Run(root, OP_GROUPLIST, "guser", BASE_GID);
    if (Prepare(test, &o)) {
        CheckList(test, &o, 2, 2, BASE_GID, FALLBACK_GID);
        CheckErr(test, &o, 0);
    }
    o = Run(root, OP_GROUPLIST, "other", BASE_GID);
    if (Prepare(test, &o)) {
        CheckList(test, &o, 1, 1, BASE_GID, 0);
        CheckErr(test, &o, 0);
    }
    SandboxDestroy(root);
}

static void grouplist_both_fail_019(void)
{
    static const char *const test = "grouplist_both_fail_019";
    struct outcome o;

    MAKE_SANDBOX(test, FIX_NONE);
    o = Run(root, OP_GROUPLIST, "guser", BASE_GID);
    if (Prepare(test, &o)) {
        CheckList(test, &o, 1, 1, BASE_GID, 0);
        CheckErr(test, &o, 0);
    }
    SandboxDestroy(root);
}

static void grouplist_errno_restore_020(void)
{
    static const char *const test = "grouplist_errno_restore_020";
    struct outcome o;

    MAKE_SANDBOX(test, FIX_FIRST_LOOP);
    o = Run(root, OP_GROUPLIST, "guser", BASE_GID);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, -1);
        CheckErr(test, &o, ELOOP);
    }
    SandboxDestroy(root);
}

static void fallback_stability_021(void)
{
    static const char *const test = "fallback_stability_021";
    struct outcome o;

    MAKE_SANDBOX(test, FIX_SECOND_ONLY);
    o = Run(root, OP_STRESS_FALLBACK, "fallback", FALLBACK_UID);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, STRESS_ROUNDS);
    }
    SandboxDestroy(root);
}

static void normal_stability_022(void)
{
    static const char *const test = "normal_stability_022";
    struct outcome o;

    MAKE_SANDBOX(test, FIX_BOTH);
    o = Run(root, OP_STRESS_FIRST, "normal", NORMAL_UID);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, STRESS_ROUNDS);
    }
    SandboxDestroy(root);
}

/* 第一路径为空、ext 存在：查询回退 ext */
static void passwd_query_empty_first_023(void)
{
    static const char *const test = "passwd_query_empty_first_023";
    struct outcome o;

    MAKE_SANDBOX(test, FIX_EMPTY_FIRST_SECOND);
    o = Run(root, OP_PWUID, NULL, FALLBACK_UID);
    if (Prepare(test, &o)) {
        CheckUser(test, &o, FALLBACK_UID, "fallback");
        CheckErr(test, &o, 0);
    }
    o = Run(root, OP_PWNAM, "fallback", 0);
    if (Prepare(test, &o)) {
        CheckUser(test, &o, FALLBACK_UID, "fallback");
        CheckErr(test, &o, 0);
    }
    o = Run(root, OP_PWUIDR, NULL, FALLBACK_UID);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, 0);
        CheckUser(test, &o, FALLBACK_UID, "fallback");
        CheckErr(test, &o, 0);
    }
    o = Run(root, OP_PWNAMR, "fallback", 0);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, 0);
        CheckUser(test, &o, FALLBACK_UID, "fallback");
        CheckErr(test, &o, 0);
    }
    o = Run(root, OP_PWNAM, "normal", 0);
    if (Prepare(test, &o)) {
        CheckMissing(test, &o, 0);
    }
    SandboxDestroy(root);
}

/* 第一路径全为非法行、ext 存在：查询回退 ext */
static void passwd_query_invalid_first_024(void)
{
    static const char *const test = "passwd_query_invalid_first_024";
    struct outcome o;

    MAKE_SANDBOX(test, FIX_INVALID_FIRST_SECOND);
    o = Run(root, OP_PWUID, NULL, FALLBACK_UID);
    if (Prepare(test, &o)) {
        CheckUser(test, &o, FALLBACK_UID, "fallback");
        CheckErr(test, &o, 0);
    }
    o = Run(root, OP_PWUIDR, NULL, FALLBACK_UID);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, 0);
        CheckUser(test, &o, FALLBACK_UID, "fallback");
        CheckErr(test, &o, 0);
    }
    SandboxDestroy(root);
}

/* 第一路径为空、ext 存在：迭代回退 ext */
static void passwd_iter_empty_first_025(void)
{
    static const char *const test = "passwd_iter_empty_first_025";
    struct outcome o;

    MAKE_SANDBOX(test, FIX_EMPTY_FIRST_SECOND);
    o = Run(root, OP_PWENT, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 2);
        CheckErr(test, &o, 0);
    }
    o = Run(root, OP_PWENTR, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 2);
        CheckRc(test, &o, ENOENT);
        CheckErr(test, &o, ENOENT);
    }
    SandboxDestroy(root);
}

/* 第一路径全为非法行、ext 存在：迭代回退 ext */
static void passwd_iter_invalid_first_026(void)
{
    static const char *const test = "passwd_iter_invalid_first_026";
    struct outcome o;

    MAKE_SANDBOX(test, FIX_INVALID_FIRST_SECOND);
    o = Run(root, OP_PWENT, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 2);
        CheckErr(test, &o, 0);
    }
    o = Run(root, OP_PWENTR, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 2);
        CheckRc(test, &o, ENOENT);
        CheckErr(test, &o, ENOENT);
    }
    SandboxDestroy(root);
}

/* 第一路径为空、ext 不存在：保持空文件语义，不崩溃 */
static void passwd_empty_first_no_second_027(void)
{
    static const char *const test = "passwd_empty_first_no_second_027";
    struct outcome o;

    MAKE_SANDBOX(test, FIX_FIRST_EMPTY);
    o = Run(root, OP_PWUID, NULL, NORMAL_UID);
    if (Prepare(test, &o)) {
        CheckMissing(test, &o, 0);
    }
    o = Run(root, OP_PWUIDR, NULL, NORMAL_UID);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, 0);
        CheckMissing(test, &o, 0);
    }
    o = Run(root, OP_PWENT, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 0);
        CheckErr(test, &o, 0);
    }
    o = Run(root, OP_PWENTR, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 0);
        CheckRc(test, &o, ENOENT);
        CheckErr(test, &o, ENOENT);
    }
    SandboxDestroy(root);
}

/* 第一路径为空、group ext 存在：查询回退 ext */
static void group_query_empty_first_028(void)
{
    static const char *const test = "group_query_empty_first_028";
    struct outcome o;

    MAKE_SANDBOX(test, FIX_EMPTY_FIRST_SECOND);
    o = Run(root, OP_GRGID, NULL, FALLBACK_GID);
    if (Prepare(test, &o)) {
        CheckGroup(test, &o, FALLBACK_GID, "gfallback");
        CheckErr(test, &o, 0);
    }
    o = Run(root, OP_GRNAM, "gfallback", 0);
    if (Prepare(test, &o)) {
        CheckGroup(test, &o, FALLBACK_GID, "gfallback");
        CheckErr(test, &o, 0);
    }
    o = Run(root, OP_GRGIDR, NULL, FALLBACK_GID);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, 0);
        CheckGroup(test, &o, FALLBACK_GID, "gfallback");
        CheckErr(test, &o, 0);
    }
    SandboxDestroy(root);
}

/* 第一路径全为非法行、group ext 存在：查询回退 ext */
static void group_query_invalid_first_029(void)
{
    static const char *const test = "group_query_invalid_first_029";
    struct outcome o;

    MAKE_SANDBOX(test, FIX_INVALID_FIRST_SECOND);
    o = Run(root, OP_GRGID, NULL, FALLBACK_GID);
    if (Prepare(test, &o)) {
        CheckGroup(test, &o, FALLBACK_GID, "gfallback");
        CheckErr(test, &o, 0);
    }
    o = Run(root, OP_GRGIDR, NULL, FALLBACK_GID);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, 0);
        CheckGroup(test, &o, FALLBACK_GID, "gfallback");
        CheckErr(test, &o, 0);
    }
    SandboxDestroy(root);
}

/* 第一路径为空、group ext 存在：迭代回退 ext */
static void group_iter_empty_first_030(void)
{
    static const char *const test = "group_iter_empty_first_030";
    struct outcome o;

    MAKE_SANDBOX(test, FIX_EMPTY_FIRST_SECOND);
    o = Run(root, OP_GRENT, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 1);
        CheckErr(test, &o, 0);
    }
    o = Run(root, OP_GRENTR, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 1);
        CheckRc(test, &o, ENOENT);
        CheckErr(test, &o, ENOENT);
    }
    SandboxDestroy(root);
}

/* 第一路径全为非法行、group ext 存在：迭代回退 ext */
static void group_iter_invalid_first_031(void)
{
    static const char *const test = "group_iter_invalid_first_031";
    struct outcome o;

    MAKE_SANDBOX(test, FIX_INVALID_FIRST_SECOND);
    o = Run(root, OP_GRENT, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 1);
        CheckErr(test, &o, 0);
    }
    o = Run(root, OP_GRENTR, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 1);
        CheckRc(test, &o, ENOENT);
        CheckErr(test, &o, ENOENT);
    }
    SandboxDestroy(root);
}

/* 第一路径为空、group ext 不存在：保持空文件语义，不崩溃 */
static void group_empty_first_no_second_032(void)
{
    static const char *const test = "group_empty_first_no_second_032";
    struct outcome o;

    MAKE_SANDBOX(test, FIX_FIRST_EMPTY);
    o = Run(root, OP_GRGID, NULL, NORMAL_GID);
    if (Prepare(test, &o)) {
        CheckMissing(test, &o, 0);
    }
    o = Run(root, OP_GRGIDR, NULL, NORMAL_GID);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, 0);
        CheckMissing(test, &o, 0);
    }
    o = Run(root, OP_GRENT, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 0);
        CheckErr(test, &o, 0);
    }
    o = Run(root, OP_GRENTR, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 0);
        CheckRc(test, &o, ENOENT);
        CheckErr(test, &o, ENOENT);
    }
    o = Run(root, OP_GROUPLIST, "guser", BASE_GID);
    if (Prepare(test, &o)) {
        CheckList(test, &o, 1, 1, BASE_GID, 0);
        CheckErr(test, &o, 0);
    }
    SandboxDestroy(root);
}

/* 第一路径为空、group ext 存在：getgrouplist 使用 ext 数据 */
static void grouplist_empty_first_033(void)
{
    static const char *const test = "grouplist_empty_first_033";
    struct outcome o;

    MAKE_SANDBOX(test, FIX_EMPTY_FIRST_SECOND);
    o = Run(root, OP_GROUPLIST, "guser", BASE_GID);
    if (Prepare(test, &o)) {
        CheckList(test, &o, 2, 2, BASE_GID, FALLBACK_GID);
        CheckErr(test, &o, 0);
    }
    SandboxDestroy(root);
}

/* 第一路径全为非法行、group ext 存在：getgrouplist 使用 ext 数据 */
static void grouplist_invalid_first_034(void)
{
    static const char *const test = "grouplist_invalid_first_034";
    struct outcome o;

    MAKE_SANDBOX(test, FIX_INVALID_FIRST_SECOND);
    o = Run(root, OP_GROUPLIST, "guser", BASE_GID);
    if (Prepare(test, &o)) {
        CheckList(test, &o, 2, 2, BASE_GID, FALLBACK_GID);
        CheckErr(test, &o, 0);
    }
    SandboxDestroy(root);
}

/* 稳定性压测：第一路径为空、ext 存在，2000 轮持续回退成功 */
static void empty_first_stability_035(void)
{
    static const char *const test = "empty_first_stability_035";
    struct outcome o;

    MAKE_SANDBOX(test, FIX_EMPTY_FIRST_SECOND);
    o = Run(root, OP_STRESS_FALLBACK, "fallback", FALLBACK_UID);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, STRESS_ROUNDS);
    }
    SandboxDestroy(root);
}

/* 第一路径有组但无该用户成员关系：getgrouplist 继续扫描 ext */
static void grouplist_primary_miss_036(void)
{
    static const char *const test = "grouplist_primary_miss_036";
    struct outcome o;

    MAKE_SANDBOX(test, FIX_GROUPLIST_MISS_SECOND);
    o = Run(root, OP_GROUPLIST, "guser", BASE_GID);
    if (Prepare(test, &o)) {
        CheckList(test, &o, 2, 2, BASE_GID, FALLBACK_GID);
        CheckErr(test, &o, 0);
    }
    SandboxDestroy(root);
}

/* 仅第一路径存在、ext 不存在时查询不存在条目：不得污染 errno */
static void query_first_only_miss_errno_037(void)
{
    static const char *const test = "query_first_only_miss_errno_037";
    struct outcome o;

    MAKE_SANDBOX(test, FIX_FIRST_ONLY);
    o = Run(root, OP_PWUID, NULL, FALLBACK_UID);
    if (Prepare(test, &o)) {
        CheckMissing(test, &o, 0);
    }
    o = Run(root, OP_PWNAM, "fallback", 0);
    if (Prepare(test, &o)) {
        CheckMissing(test, &o, 0);
    }
    o = Run(root, OP_PWUIDR, NULL, FALLBACK_UID);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, 0);
        CheckMissing(test, &o, 0);
    }
    o = Run(root, OP_PWNAMR, "fallback", 0);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, 0);
        CheckMissing(test, &o, 0);
    }
    o = Run(root, OP_GRGID, NULL, FALLBACK_GID);
    if (Prepare(test, &o)) {
        CheckMissing(test, &o, 0);
    }
    o = Run(root, OP_GRNAM, "gfallback", 0);
    if (Prepare(test, &o)) {
        CheckMissing(test, &o, 0);
    }
    o = Run(root, OP_GRGIDR, NULL, FALLBACK_GID);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, 0);
        CheckMissing(test, &o, 0);
    }
    o = Run(root, OP_GRNAMR, "gfallback", 0);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, 0);
        CheckMissing(test, &o, 0);
    }
    o = Run(root, OP_PWENT, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 1);
        CheckErr(test, &o, 0);
    }
    o = Run(root, OP_PWENTR, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 1);
        CheckRc(test, &o, ENOENT);
        CheckErr(test, &o, ENOENT);
    }
    o = Run(root, OP_GRENT, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 1);
        CheckErr(test, &o, 0);
    }
    o = Run(root, OP_GRENTR, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 1);
        CheckRc(test, &o, ENOENT);
        CheckErr(test, &o, ENOENT);
    }
    o = Run(root, OP_GROUPLIST, "other", BASE_GID);
    if (Prepare(test, &o)) {
        CheckList(test, &o, 1, 1, BASE_GID, 0);
        CheckErr(test, &o, 0);
    }
    SandboxDestroy(root);
}

/* 主文件打开失败（ELOOP），扩展文件读成功：命中忽略主文件错误，未命中返回主文件 ELOOP */
static void primary_open_fail_ext_hit_and_miss_038(void)
{
    static const char *const test = "primary_open_fail_ext_hit_and_miss_038";
    struct outcome o;

    MAKE_SANDBOX(test, FIX_FIRST_LOOP_SECOND_OK);
    o = Run(root, OP_PWUID, NULL, FALLBACK_UID);
    if (Prepare(test, &o)) {
        CheckUser(test, &o, FALLBACK_UID, "fallback");
        CheckErr(test, &o, 0);
    }
    o = Run(root, OP_PWNAM, "fallback", 0);
    if (Prepare(test, &o)) {
        CheckUser(test, &o, FALLBACK_UID, "fallback");
        CheckErr(test, &o, 0);
    }
    o = Run(root, OP_PWUIDR, NULL, FALLBACK_UID);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, 0);
        CheckUser(test, &o, FALLBACK_UID, "fallback");
        CheckErr(test, &o, 0);
    }
    o = Run(root, OP_PWNAMR, "fallback", 0);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, 0);
        CheckUser(test, &o, FALLBACK_UID, "fallback");
        CheckErr(test, &o, 0);
    }
    o = Run(root, OP_PWUID, NULL, NORMAL_UID);
    if (Prepare(test, &o)) {
        CheckMissing(test, &o, ELOOP);
    }
    o = Run(root, OP_PWNAM, "normal", 0);
    if (Prepare(test, &o)) {
        CheckMissing(test, &o, ELOOP);
    }
    o = Run(root, OP_PWUIDR, NULL, NORMAL_UID);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, ELOOP);
        CheckMissing(test, &o, ELOOP);
    }
    o = Run(root, OP_PWNAMR, "normal", 0);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, ELOOP);
        CheckMissing(test, &o, ELOOP);
    }
    o = Run(root, OP_GRGID, NULL, FALLBACK_GID);
    if (Prepare(test, &o)) {
        CheckGroup(test, &o, FALLBACK_GID, "gfallback");
        CheckErr(test, &o, 0);
    }
    o = Run(root, OP_GRNAM, "gfallback", 0);
    if (Prepare(test, &o)) {
        CheckGroup(test, &o, FALLBACK_GID, "gfallback");
        CheckErr(test, &o, 0);
    }
    o = Run(root, OP_GRGIDR, NULL, FALLBACK_GID);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, 0);
        CheckGroup(test, &o, FALLBACK_GID, "gfallback");
        CheckErr(test, &o, 0);
    }
    o = Run(root, OP_GRNAMR, "gfallback", 0);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, 0);
        CheckGroup(test, &o, FALLBACK_GID, "gfallback");
        CheckErr(test, &o, 0);
    }
    o = Run(root, OP_GRGID, NULL, NORMAL_GID);
    if (Prepare(test, &o)) {
        CheckMissing(test, &o, ELOOP);
    }
    o = Run(root, OP_GRNAM, "gnormal", 0);
    if (Prepare(test, &o)) {
        CheckMissing(test, &o, ELOOP);
    }
    o = Run(root, OP_GRGIDR, NULL, NORMAL_GID);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, ELOOP);
        CheckMissing(test, &o, ELOOP);
    }
    o = Run(root, OP_GRNAMR, "gnormal", 0);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, ELOOP);
        CheckMissing(test, &o, ELOOP);
    }
    o = Run(root, OP_PWENT, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 2);
        CheckErr(test, &o, 0);
    }
    o = Run(root, OP_PWENTR, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 2);
        CheckRc(test, &o, ENOENT);
        CheckErr(test, &o, ENOENT);
    }
    o = Run(root, OP_GRENT, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 1);
        CheckErr(test, &o, 0);
    }
    o = Run(root, OP_GRENTR, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 1);
        CheckRc(test, &o, ENOENT);
        CheckErr(test, &o, ENOENT);
    }
    o = Run(root, OP_GROUPLIST, "guser", BASE_GID);
    if (Prepare(test, &o)) {
        CheckList(test, &o, 2, 2, BASE_GID, FALLBACK_GID);
        CheckErr(test, &o, 0);
    }
    o = Run(root, OP_GROUPLIST, "other", BASE_GID);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, -1);
        CheckErr(test, &o, ELOOP);
    }
    SandboxDestroy(root);
}

/* 主文件打开失败（ELOOP），扩展文件为空：查询/非 _r 迭代/getgrouplist 返回主文件 ELOOP，get*ent_r 返回 ENOENT */
static void primary_open_fail_ext_empty_039(void)
{
    static const char *const test = "primary_open_fail_ext_empty_039";
    struct outcome o;

    MAKE_SANDBOX(test, FIX_FIRST_LOOP_SECOND_EMPTY);
    o = Run(root, OP_PWUID, NULL, FALLBACK_UID);
    if (Prepare(test, &o)) {
        CheckMissing(test, &o, ELOOP);
    }
    o = Run(root, OP_PWUIDR, NULL, FALLBACK_UID);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, ELOOP);
        CheckMissing(test, &o, ELOOP);
    }
    o = Run(root, OP_GRGID, NULL, FALLBACK_GID);
    if (Prepare(test, &o)) {
        CheckMissing(test, &o, ELOOP);
    }
    o = Run(root, OP_GRGIDR, NULL, FALLBACK_GID);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, ELOOP);
        CheckMissing(test, &o, ELOOP);
    }
    o = Run(root, OP_PWENT, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 0);
        CheckErr(test, &o, ELOOP);
    }
    o = Run(root, OP_PWENTR, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 0);
        CheckRc(test, &o, ENOENT);
        CheckErr(test, &o, ENOENT);
    }
    o = Run(root, OP_GRENT, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 0);
        CheckErr(test, &o, ELOOP);
    }
    o = Run(root, OP_GRENTR, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 0);
        CheckRc(test, &o, ENOENT);
        CheckErr(test, &o, ENOENT);
    }
    o = Run(root, OP_GROUPLIST, "guser", BASE_GID);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, -1);
        CheckErr(test, &o, ELOOP);
    }
    SandboxDestroy(root);
}

/* 主文件打开失败（ELOOP），扩展文件读失败（目录 EISDIR）：查询/非 _r 迭代/getgrouplist 返回主文件 ELOOP，get*ent_r 返回 ENOENT */
static void primary_open_fail_ext_read_fail_040(void)
{
    static const char *const test = "primary_open_fail_ext_read_fail_040";
    struct outcome o;

    MAKE_SANDBOX(test, FIX_FIRST_LOOP_SECOND_DIR);
    o = Run(root, OP_PWUID, NULL, FALLBACK_UID);
    if (Prepare(test, &o)) {
        CheckMissing(test, &o, ELOOP);
    }
    o = Run(root, OP_PWUIDR, NULL, FALLBACK_UID);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, ELOOP);
        CheckMissing(test, &o, ELOOP);
    }
    o = Run(root, OP_GRGID, NULL, FALLBACK_GID);
    if (Prepare(test, &o)) {
        CheckMissing(test, &o, ELOOP);
    }
    o = Run(root, OP_GRGIDR, NULL, FALLBACK_GID);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, ELOOP);
        CheckMissing(test, &o, ELOOP);
    }
    o = Run(root, OP_PWENT, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 0);
        CheckErr(test, &o, ELOOP);
    }
    o = Run(root, OP_PWENTR, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 0);
        CheckRc(test, &o, ENOENT);
        CheckErr(test, &o, ENOENT);
    }
    o = Run(root, OP_GRENT, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 0);
        CheckErr(test, &o, ELOOP);
    }
    o = Run(root, OP_GRENTR, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 0);
        CheckRc(test, &o, ENOENT);
        CheckErr(test, &o, ENOENT);
    }
    o = Run(root, OP_GROUPLIST, "guser", BASE_GID);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, -1);
        CheckErr(test, &o, ELOOP);
    }
    SandboxDestroy(root);
}

/* 主文件正常，扩展文件为目录（读出错）：按未找到 / 枚举结束处理（不透传 EISDIR），主文件命中不受影响 */
static void primary_ok_ext_read_fail_041(void)
{
    static const char *const test = "primary_ok_ext_read_fail_041";
    struct outcome o;

    MAKE_SANDBOX(test, FIX_FIRST_OK_SECOND_DIR);
    o = Run(root, OP_PWUID, NULL, NORMAL_UID);
    if (Prepare(test, &o)) {
        CheckUser(test, &o, NORMAL_UID, "normal");
        CheckErr(test, &o, 0);
    }
    o = Run(root, OP_PWNAM, "normal", 0);
    if (Prepare(test, &o)) {
        CheckUser(test, &o, NORMAL_UID, "normal");
        CheckErr(test, &o, 0);
    }
    o = Run(root, OP_PWUID, NULL, FALLBACK_UID);
    if (Prepare(test, &o)) {
        CheckMissing(test, &o, 0);
    }
    o = Run(root, OP_PWNAM, "fallback", 0);
    if (Prepare(test, &o)) {
        CheckMissing(test, &o, 0);
    }
    o = Run(root, OP_PWUIDR, NULL, FALLBACK_UID);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, 0);
        CheckMissing(test, &o, 0);
    }
    o = Run(root, OP_PWNAMR, "fallback", 0);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, 0);
        CheckMissing(test, &o, 0);
    }
    o = Run(root, OP_GRGID, NULL, NORMAL_GID);
    if (Prepare(test, &o)) {
        CheckGroup(test, &o, NORMAL_GID, "gnormal");
        CheckErr(test, &o, 0);
    }
    o = Run(root, OP_GRNAM, "gnormal", 0);
    if (Prepare(test, &o)) {
        CheckGroup(test, &o, NORMAL_GID, "gnormal");
        CheckErr(test, &o, 0);
    }
    o = Run(root, OP_GRGID, NULL, FALLBACK_GID);
    if (Prepare(test, &o)) {
        CheckMissing(test, &o, 0);
    }
    o = Run(root, OP_GRNAM, "gfallback", 0);
    if (Prepare(test, &o)) {
        CheckMissing(test, &o, 0);
    }
    o = Run(root, OP_GRGIDR, NULL, FALLBACK_GID);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, 0);
        CheckMissing(test, &o, 0);
    }
    o = Run(root, OP_GRNAMR, "gfallback", 0);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, 0);
        CheckMissing(test, &o, 0);
    }
    o = Run(root, OP_PWENT, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 1);
        CheckErr(test, &o, 0);
    }
    o = Run(root, OP_PWENTR, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 1);
        CheckRc(test, &o, ENOENT);
        CheckErr(test, &o, ENOENT);
    }
    o = Run(root, OP_GRENT, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 1);
        CheckErr(test, &o, 0);
    }
    o = Run(root, OP_GRENTR, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 1);
        CheckRc(test, &o, ENOENT);
        CheckErr(test, &o, ENOENT);
    }
    o = Run(root, OP_GROUPLIST, "guser", BASE_GID);
    if (Prepare(test, &o)) {
        CheckList(test, &o, 2, 2, BASE_GID, NORMAL_GID);
        CheckErr(test, &o, 0);
    }
    o = Run(root, OP_GROUPLIST, "other", BASE_GID);
    if (Prepare(test, &o)) {
        CheckList(test, &o, 1, 1, BASE_GID, 0);
        CheckErr(test, &o, 0);
    }
    SandboxDestroy(root);
}

/* 主文件缺失（ENOENT），扩展文件为目录（读出错）：按未找到处理，查询/迭代返回 ENOENT，getgrouplist 返回基础 gid */
static void primary_missing_ext_read_fail_042(void)
{
    static const char *const test = "primary_missing_ext_read_fail_042";
    struct outcome o;

    MAKE_SANDBOX(test, FIX_MISSING_FIRST_SECOND_DIR);
    o = Run(root, OP_PWUID, NULL, FALLBACK_UID);
    if (Prepare(test, &o)) {
        CheckMissing(test, &o, ENOENT);
    }
    o = Run(root, OP_PWUIDR, NULL, FALLBACK_UID);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, ENOENT);
        CheckMissing(test, &o, ENOENT);
    }
    o = Run(root, OP_GRGID, NULL, FALLBACK_GID);
    if (Prepare(test, &o)) {
        CheckMissing(test, &o, ENOENT);
    }
    o = Run(root, OP_GRGIDR, NULL, FALLBACK_GID);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, ENOENT);
        CheckMissing(test, &o, ENOENT);
    }
    o = Run(root, OP_PWENT, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 0);
        CheckErr(test, &o, ENOENT);
    }
    o = Run(root, OP_PWENTR, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 0);
        CheckRc(test, &o, ENOENT);
        CheckErr(test, &o, ENOENT);
    }
    o = Run(root, OP_GRENT, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 0);
        CheckErr(test, &o, ENOENT);
    }
    o = Run(root, OP_GRENTR, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 0);
        CheckRc(test, &o, ENOENT);
        CheckErr(test, &o, ENOENT);
    }
    o = Run(root, OP_GROUPLIST, "guser", BASE_GID);
    if (Prepare(test, &o)) {
        CheckList(test, &o, 1, 1, BASE_GID, 0);
        CheckErr(test, &o, 0);
    }
    SandboxDestroy(root);
}

/* 主文件为目录（读错误 EISDIR），ext 正常：不得回退 ext，直接透传 EISDIR */
static void primary_read_fail_no_fallback_043(void)
{
    static const char *const test = "primary_read_fail_no_fallback_043";
    struct outcome o;

    MAKE_SANDBOX(test, FIX_FIRST_DIR_SECOND_OK);
    o = Run(root, OP_PWUID, NULL, FALLBACK_UID);
    if (Prepare(test, &o)) {
        CheckMissing(test, &o, EISDIR);
    }
    o = Run(root, OP_PWNAM, "fallback", 0);
    if (Prepare(test, &o)) {
        CheckMissing(test, &o, EISDIR);
    }
    o = Run(root, OP_PWUIDR, NULL, FALLBACK_UID);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, EISDIR);
        CheckMissing(test, &o, EISDIR);
    }
    o = Run(root, OP_PWNAMR, "fallback", 0);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, EISDIR);
        CheckMissing(test, &o, EISDIR);
    }
    o = Run(root, OP_GRGID, NULL, FALLBACK_GID);
    if (Prepare(test, &o)) {
        CheckMissing(test, &o, EISDIR);
    }
    o = Run(root, OP_GRNAM, "gfallback", 0);
    if (Prepare(test, &o)) {
        CheckMissing(test, &o, EISDIR);
    }
    o = Run(root, OP_GRGIDR, NULL, FALLBACK_GID);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, EISDIR);
        CheckMissing(test, &o, EISDIR);
    }
    o = Run(root, OP_GRNAMR, "gfallback", 0);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, EISDIR);
        CheckMissing(test, &o, EISDIR);
    }
    o = Run(root, OP_PWENT, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 0);
        CheckErr(test, &o, EISDIR);
    }
    o = Run(root, OP_PWENTR, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 0);
        CheckRc(test, &o, EISDIR);
        CheckErr(test, &o, EISDIR);
    }
    o = Run(root, OP_GRENT, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 0);
        CheckErr(test, &o, EISDIR);
    }
    o = Run(root, OP_GRENTR, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 0);
        CheckRc(test, &o, EISDIR);
        CheckErr(test, &o, EISDIR);
    }
    o = Run(root, OP_GROUPLIST, "guser", BASE_GID);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, -1);
        CheckErr(test, &o, EISDIR);
    }
    SandboxDestroy(root);
}

/* 主文件正常，ext 打开失败（ELOOP）：命中成功；未命中/EOF 保持 orig_errno，不残留 ELOOP */
static void primary_ok_ext_open_fail_loop_044(void)
{
    static const char *const test = "primary_ok_ext_open_fail_loop_044";
    struct outcome o;

    MAKE_SANDBOX(test, FIX_FIRST_OK_SECOND_LOOP);
    o = Run(root, OP_PWUID, NULL, NORMAL_UID);
    if (Prepare(test, &o)) {
        CheckUser(test, &o, NORMAL_UID, "normal");
        CheckErr(test, &o, 0);
    }
    o = Run(root, OP_PWUID, NULL, FALLBACK_UID);
    if (Prepare(test, &o)) {
        CheckMissing(test, &o, 0);
    }
    o = Run(root, OP_PWNAM, "fallback", 0);
    if (Prepare(test, &o)) {
        CheckMissing(test, &o, 0);
    }
    o = Run(root, OP_PWUIDR, NULL, FALLBACK_UID);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, 0);
        CheckMissing(test, &o, 0);
    }
    o = Run(root, OP_PWNAMR, "fallback", 0);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, 0);
        CheckMissing(test, &o, 0);
    }
    o = Run(root, OP_GRGID, NULL, NORMAL_GID);
    if (Prepare(test, &o)) {
        CheckGroup(test, &o, NORMAL_GID, "gnormal");
        CheckErr(test, &o, 0);
    }
    o = Run(root, OP_GRGID, NULL, FALLBACK_GID);
    if (Prepare(test, &o)) {
        CheckMissing(test, &o, 0);
    }
    o = Run(root, OP_GRNAM, "gfallback", 0);
    if (Prepare(test, &o)) {
        CheckMissing(test, &o, 0);
    }
    o = Run(root, OP_GRGIDR, NULL, FALLBACK_GID);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, 0);
        CheckMissing(test, &o, 0);
    }
    o = Run(root, OP_GRNAMR, "gfallback", 0);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, 0);
        CheckMissing(test, &o, 0);
    }
    o = Run(root, OP_PWENT, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 1);
        CheckErr(test, &o, 0);
    }
    o = Run(root, OP_PWENTR, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 1);
        CheckRc(test, &o, ENOENT);
        CheckErr(test, &o, ENOENT);
    }
    o = Run(root, OP_GRENT, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 1);
        CheckErr(test, &o, 0);
    }
    o = Run(root, OP_GRENTR, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 1);
        CheckRc(test, &o, ENOENT);
        CheckErr(test, &o, ENOENT);
    }
    o = Run(root, OP_GROUPLIST, "other", BASE_GID);
    if (Prepare(test, &o)) {
        CheckList(test, &o, 1, 1, BASE_GID, 0);
        CheckErr(test, &o, 0);
    }
    SandboxDestroy(root);
}

/* 主文件打开失败（ENOENT / ELOOP）且 ext 打开失败（ELOOP）：返回主文件错误，不被 ext ELOOP 覆盖 */
static void primary_fail_ext_open_fail_loop_045(void)
{
    static const char *const test = "primary_fail_ext_open_fail_loop_045";
    static const enum fixture fixtures[2] = {
        FIX_MISSING_FIRST_SECOND_LOOP,
        FIX_FIRST_LOOP_SECOND_LOOP,
    };
    static const int errs[2] = { ENOENT, ELOOP };
    size_t idx;

    for (idx = 0; idx < 2; idx++) {
        struct outcome o;
        int exp_err = errs[idx];

        MAKE_SANDBOX(test, fixtures[idx]);
        o = Run(root, OP_PWUID, NULL, FALLBACK_UID);
        if (Prepare(test, &o)) {
            CheckMissing(test, &o, exp_err);
        }
        o = Run(root, OP_PWUIDR, NULL, FALLBACK_UID);
        if (Prepare(test, &o)) {
            CheckRc(test, &o, exp_err);
            CheckMissing(test, &o, exp_err);
        }
        o = Run(root, OP_GRGID, NULL, FALLBACK_GID);
        if (Prepare(test, &o)) {
            CheckMissing(test, &o, exp_err);
        }
        o = Run(root, OP_GRGIDR, NULL, FALLBACK_GID);
        if (Prepare(test, &o)) {
            CheckRc(test, &o, exp_err);
            CheckMissing(test, &o, exp_err);
        }
        o = Run(root, OP_PWENT, NULL, 0);
        if (Prepare(test, &o)) {
            CheckCount(test, &o, 0);
            CheckErr(test, &o, exp_err);
        }
        o = Run(root, OP_PWENTR, NULL, 0);
        if (Prepare(test, &o)) {
            CheckCount(test, &o, 0);
            CheckRc(test, &o, ENOENT);
            CheckErr(test, &o, ENOENT);
        }
        o = Run(root, OP_GRENT, NULL, 0);
        if (Prepare(test, &o)) {
            CheckCount(test, &o, 0);
            CheckErr(test, &o, exp_err);
        }
        o = Run(root, OP_GRENTR, NULL, 0);
        if (Prepare(test, &o)) {
            CheckCount(test, &o, 0);
            CheckRc(test, &o, ENOENT);
            CheckErr(test, &o, ENOENT);
        }
        o = Run(root, OP_GROUPLIST, "guser", BASE_GID);
        if (Prepare(test, &o)) {
            if (exp_err == ENOENT) {
                CheckList(test, &o, 1, 1, BASE_GID, 0);
                CheckErr(test, &o, 0);
            } else {
                CheckRc(test, &o, -1);
                CheckErr(test, &o, exp_err);
            }
        }
        SandboxDestroy(root);
    }
}

/* 主文件正常，ext 为空或全非法行：未命中与 EOF 保持 orig_errno，getgrouplist 返回基础 gid */
static void primary_ok_ext_empty_and_invalid_046(void)
{
    static const char *const test = "primary_ok_ext_empty_and_invalid_046";
    static const enum fixture fixtures[2] = {
        FIX_FIRST_OK_SECOND_EMPTY,
        FIX_FIRST_OK_SECOND_INVALID,
    };
    size_t idx;

    for (idx = 0; idx < 2; idx++) {
        struct outcome o;

        MAKE_SANDBOX(test, fixtures[idx]);
        o = Run(root, OP_PWUID, NULL, FALLBACK_UID);
        if (Prepare(test, &o)) {
            CheckMissing(test, &o, 0);
        }
        o = Run(root, OP_PWNAM, "fallback", 0);
        if (Prepare(test, &o)) {
            CheckMissing(test, &o, 0);
        }
        o = Run(root, OP_PWUIDR, NULL, FALLBACK_UID);
        if (Prepare(test, &o)) {
            CheckRc(test, &o, 0);
            CheckMissing(test, &o, 0);
        }
        o = Run(root, OP_PWNAMR, "fallback", 0);
        if (Prepare(test, &o)) {
            CheckRc(test, &o, 0);
            CheckMissing(test, &o, 0);
        }
        o = Run(root, OP_GRGID, NULL, FALLBACK_GID);
        if (Prepare(test, &o)) {
            CheckMissing(test, &o, 0);
        }
        o = Run(root, OP_GRNAM, "gfallback", 0);
        if (Prepare(test, &o)) {
            CheckMissing(test, &o, 0);
        }
        o = Run(root, OP_GRGIDR, NULL, FALLBACK_GID);
        if (Prepare(test, &o)) {
            CheckRc(test, &o, 0);
            CheckMissing(test, &o, 0);
        }
        o = Run(root, OP_GRNAMR, "gfallback", 0);
        if (Prepare(test, &o)) {
            CheckRc(test, &o, 0);
            CheckMissing(test, &o, 0);
        }
        o = Run(root, OP_PWENT, NULL, 0);
        if (Prepare(test, &o)) {
            CheckCount(test, &o, 1);
            CheckErr(test, &o, 0);
        }
        o = Run(root, OP_PWENTR, NULL, 0);
        if (Prepare(test, &o)) {
            CheckCount(test, &o, 1);
            CheckRc(test, &o, ENOENT);
            CheckErr(test, &o, ENOENT);
        }
        o = Run(root, OP_GRENT, NULL, 0);
        if (Prepare(test, &o)) {
            CheckCount(test, &o, 1);
            CheckErr(test, &o, 0);
        }
        o = Run(root, OP_GRENTR, NULL, 0);
        if (Prepare(test, &o)) {
            CheckCount(test, &o, 1);
            CheckRc(test, &o, ENOENT);
            CheckErr(test, &o, ENOENT);
        }
        o = Run(root, OP_GROUPLIST, "other", BASE_GID);
        if (Prepare(test, &o)) {
            CheckList(test, &o, 1, 1, BASE_GID, 0);
            CheckErr(test, &o, 0);
        }
        SandboxDestroy(root);
    }
}

/* 主文件缺失（ENOENT），ext 为空或全非法行：查询/迭代返回 ENOENT，getgrouplist 返回基础 gid */
static void primary_missing_ext_empty_and_invalid_047(void)
{
    static const char *const test = "primary_missing_ext_empty_and_invalid_047";
    static const enum fixture fixtures[2] = {
        FIX_MISSING_FIRST_SECOND_EMPTY,
        FIX_MISSING_FIRST_SECOND_INVALID,
    };
    size_t idx;

    for (idx = 0; idx < 2; idx++) {
        struct outcome o;

        MAKE_SANDBOX(test, fixtures[idx]);
        o = Run(root, OP_PWUID, NULL, FALLBACK_UID);
        if (Prepare(test, &o)) {
            CheckMissing(test, &o, ENOENT);
        }
        o = Run(root, OP_PWNAM, "fallback", 0);
        if (Prepare(test, &o)) {
            CheckMissing(test, &o, ENOENT);
        }
        o = Run(root, OP_PWUIDR, NULL, FALLBACK_UID);
        if (Prepare(test, &o)) {
            CheckRc(test, &o, ENOENT);
            CheckMissing(test, &o, ENOENT);
        }
        o = Run(root, OP_PWNAMR, "fallback", 0);
        if (Prepare(test, &o)) {
            CheckRc(test, &o, ENOENT);
            CheckMissing(test, &o, ENOENT);
        }
        o = Run(root, OP_GRGID, NULL, FALLBACK_GID);
        if (Prepare(test, &o)) {
            CheckMissing(test, &o, ENOENT);
        }
        o = Run(root, OP_GRNAM, "gfallback", 0);
        if (Prepare(test, &o)) {
            CheckMissing(test, &o, ENOENT);
        }
        o = Run(root, OP_GRGIDR, NULL, FALLBACK_GID);
        if (Prepare(test, &o)) {
            CheckRc(test, &o, ENOENT);
            CheckMissing(test, &o, ENOENT);
        }
        o = Run(root, OP_GRNAMR, "gfallback", 0);
        if (Prepare(test, &o)) {
            CheckRc(test, &o, ENOENT);
            CheckMissing(test, &o, ENOENT);
        }
        o = Run(root, OP_PWENT, NULL, 0);
        if (Prepare(test, &o)) {
            CheckCount(test, &o, 0);
            CheckErr(test, &o, ENOENT);
        }
        o = Run(root, OP_PWENTR, NULL, 0);
        if (Prepare(test, &o)) {
            CheckCount(test, &o, 0);
            CheckRc(test, &o, ENOENT);
            CheckErr(test, &o, ENOENT);
        }
        o = Run(root, OP_GRENT, NULL, 0);
        if (Prepare(test, &o)) {
            CheckCount(test, &o, 0);
            CheckErr(test, &o, ENOENT);
        }
        o = Run(root, OP_GRENTR, NULL, 0);
        if (Prepare(test, &o)) {
            CheckCount(test, &o, 0);
            CheckRc(test, &o, ENOENT);
            CheckErr(test, &o, ENOENT);
        }
        o = Run(root, OP_GROUPLIST, "guser", BASE_GID);
        if (Prepare(test, &o)) {
            CheckList(test, &o, 1, 1, BASE_GID, 0);
            CheckErr(test, &o, 0);
        }
        SandboxDestroy(root);
    }
}

/* /etc 为普通文件（ENOTDIR）：查询与非 _r 迭代返回 ENOTDIR，getgrouplist 豁免 ENOTDIR 并保留 orig_errno */
static void primary_enotdir_both_fail_048(void)
{
    static const char *const test = "primary_enotdir_both_fail_048";
    struct outcome o;

    MAKE_SANDBOX(test, FIX_ETC_FILE);
    o = Run(root, OP_PWUID, NULL, NORMAL_UID);
    if (Prepare(test, &o)) {
        CheckMissing(test, &o, ENOTDIR);
    }
    o = Run(root, OP_PWUIDR, NULL, NORMAL_UID);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, ENOTDIR);
        CheckMissing(test, &o, ENOTDIR);
    }
    o = Run(root, OP_GRGID, NULL, NORMAL_GID);
    if (Prepare(test, &o)) {
        CheckMissing(test, &o, ENOTDIR);
    }
    o = Run(root, OP_GRGIDR, NULL, NORMAL_GID);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, ENOTDIR);
        CheckMissing(test, &o, ENOTDIR);
    }
    o = Run(root, OP_PWENT, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 0);
        CheckErr(test, &o, ENOTDIR);
    }
    o = Run(root, OP_PWENTR, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 0);
        CheckRc(test, &o, ENOENT);
        CheckErr(test, &o, ENOENT);
    }
    o = Run(root, OP_GRENT, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 0);
        CheckErr(test, &o, ENOTDIR);
    }
    o = Run(root, OP_GRENTR, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 0);
        CheckRc(test, &o, ENOENT);
        CheckErr(test, &o, ENOENT);
    }
    o = Run(root, OP_GROUPLIST, "guser", BASE_GID);
    if (Prepare(test, &o)) {
        CheckList(test, &o, 1, 1, BASE_GID, 0);
        CheckErr(test, &o, 0);
    }
    o = RunWithErrno(root, OP_GROUPLIST, "guser", BASE_GID, EAGAIN);
    if (Prepare(test, &o)) {
        CheckList(test, &o, 1, 1, BASE_GID, 0);
        CheckErr(test, &o, EAGAIN);
    }
    SandboxDestroy(root);
}

/* 调用前 errno != 0（EAGAIN）：验证正常命中、单级未命中/EOF 与主文件失败但 ext 命中均恢复 orig_errno */
static void orig_errno_preserved_nonzero_049(void)
{
    static const char *const test = "orig_errno_preserved_nonzero_049";
    struct outcome o;

    MAKE_SANDBOX(test, FIX_FIRST_ONLY);
    o = RunWithErrno(root, OP_PWUID, NULL, NORMAL_UID, EAGAIN);
    if (Prepare(test, &o)) {
        CheckUser(test, &o, NORMAL_UID, "normal");
        CheckErr(test, &o, EAGAIN);
    }
    o = RunWithErrno(root, OP_GRGID, NULL, NORMAL_GID, EAGAIN);
    if (Prepare(test, &o)) {
        CheckGroup(test, &o, NORMAL_GID, "gnormal");
        CheckErr(test, &o, EAGAIN);
    }
    o = RunWithErrno(root, OP_GROUPLIST, "guser", BASE_GID, EAGAIN);
    if (Prepare(test, &o)) {
        CheckList(test, &o, 2, 2, BASE_GID, NORMAL_GID);
        CheckErr(test, &o, EAGAIN);
    }
    o = RunWithErrno(root, OP_PWUID, NULL, FALLBACK_UID, EAGAIN);
    if (Prepare(test, &o)) {
        CheckMissing(test, &o, EAGAIN);
    }
    o = RunWithErrno(root, OP_PWUIDR, NULL, FALLBACK_UID, EAGAIN);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, 0);
        CheckMissing(test, &o, EAGAIN);
    }
    o = RunWithErrno(root, OP_GRGID, NULL, FALLBACK_GID, EAGAIN);
    if (Prepare(test, &o)) {
        CheckMissing(test, &o, EAGAIN);
    }
    o = RunWithErrno(root, OP_GRGIDR, NULL, FALLBACK_GID, EAGAIN);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, 0);
        CheckMissing(test, &o, EAGAIN);
    }
    o = RunWithErrno(root, OP_PWENT, NULL, 0, EAGAIN);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 1);
        CheckErr(test, &o, EAGAIN);
    }
    o = RunWithErrno(root, OP_GRENT, NULL, 0, EAGAIN);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 1);
        CheckErr(test, &o, EAGAIN);
    }
    o = RunWithErrno(root, OP_GROUPLIST, "other", BASE_GID, EAGAIN);
    if (Prepare(test, &o)) {
        CheckList(test, &o, 1, 1, BASE_GID, 0);
        CheckErr(test, &o, EAGAIN);
    }
    SandboxDestroy(root);

    {
        char root2[64];
        if (SandboxCreate(root2, sizeof root2, FIX_FIRST_LOOP_SECOND_OK)) {
            t_error("[%s] failed to create loop sandbox\n", test);
            return;
        }
        o = RunWithErrno(root2, OP_PWUID, NULL, FALLBACK_UID, EAGAIN);
        if (Prepare(test, &o)) {
            CheckUser(test, &o, FALLBACK_UID, "fallback");
            CheckErr(test, &o, EAGAIN);
        }
        o = RunWithErrno(root2, OP_PWUIDR, NULL, FALLBACK_UID, EAGAIN);
        if (Prepare(test, &o)) {
            CheckRc(test, &o, 0);
            CheckUser(test, &o, FALLBACK_UID, "fallback");
            CheckErr(test, &o, EAGAIN);
        }
        o = RunWithErrno(root2, OP_GRGID, NULL, FALLBACK_GID, EAGAIN);
        if (Prepare(test, &o)) {
            CheckGroup(test, &o, FALLBACK_GID, "gfallback");
            CheckErr(test, &o, EAGAIN);
        }
        o = RunWithErrno(root2, OP_GRGIDR, NULL, FALLBACK_GID, EAGAIN);
        if (Prepare(test, &o)) {
            CheckRc(test, &o, 0);
            CheckGroup(test, &o, FALLBACK_GID, "gfallback");
            CheckErr(test, &o, EAGAIN);
        }
        o = RunWithErrno(root2, OP_PWENT, NULL, 0, EAGAIN);
        if (Prepare(test, &o)) {
            CheckCount(test, &o, 2);
            CheckErr(test, &o, EAGAIN);
        }
        o = RunWithErrno(root2, OP_GRENT, NULL, 0, EAGAIN);
        if (Prepare(test, &o)) {
            CheckCount(test, &o, 1);
            CheckErr(test, &o, EAGAIN);
        }
        o = RunWithErrno(root2, OP_GROUPLIST, "guser", BASE_GID, EAGAIN);
        if (Prepare(test, &o)) {
            CheckList(test, &o, 2, 2, BASE_GID, FALLBACK_GID);
            CheckErr(test, &o, EAGAIN);
        }
        SandboxDestroy(root2);
    }

    {
        char root3[64];
        if (SandboxCreate(root3, sizeof root3, FIX_NONE)) {
            t_error("[%s] failed to create none sandbox\n", test);
            return;
        }
        o = RunWithErrno(root3, OP_GROUPLIST, "guser", BASE_GID, EAGAIN);
        if (Prepare(test, &o)) {
            CheckList(test, &o, 1, 1, BASE_GID, 0);
            CheckErr(test, &o, EAGAIN);
        }
        SandboxDestroy(root3);
    }
}

/* 降权验证：主文件无读权限（EACCES）、ext 不存在，返回主文件 EACCES（get*ent_r 返回 ENOENT） */
static void primary_eacces_ext_missing_050(void)
{
    static const char *const test = "primary_eacces_ext_missing_050";
    struct outcome o;

    MAKE_SANDBOX(test, FIX_FIRST_EACCES);
    o = RunUnpriv(root, OP_PWUID, NULL, NORMAL_UID);
    if (Prepare(test, &o)) {
        CheckMissing(test, &o, EACCES);
    }
    o = RunUnpriv(root, OP_PWNAM, "normal", 0);
    if (Prepare(test, &o)) {
        CheckMissing(test, &o, EACCES);
    }
    o = RunUnpriv(root, OP_PWUIDR, NULL, NORMAL_UID);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, EACCES);
        CheckMissing(test, &o, EACCES);
    }
    o = RunUnpriv(root, OP_PWNAMR, "normal", 0);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, EACCES);
        CheckMissing(test, &o, EACCES);
    }
    o = RunUnpriv(root, OP_GRGID, NULL, NORMAL_GID);
    if (Prepare(test, &o)) {
        CheckMissing(test, &o, EACCES);
    }
    o = RunUnpriv(root, OP_GRNAM, "gnormal", 0);
    if (Prepare(test, &o)) {
        CheckMissing(test, &o, EACCES);
    }
    o = RunUnpriv(root, OP_GRGIDR, NULL, NORMAL_GID);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, EACCES);
        CheckMissing(test, &o, EACCES);
    }
    o = RunUnpriv(root, OP_GRNAMR, "gnormal", 0);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, EACCES);
        CheckMissing(test, &o, EACCES);
    }
    o = RunUnpriv(root, OP_PWENT, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 0);
        CheckErr(test, &o, EACCES);
    }
    o = RunUnpriv(root, OP_PWENTR, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 0);
        CheckRc(test, &o, ENOENT);
        CheckErr(test, &o, ENOENT);
    }
    o = RunUnpriv(root, OP_GRENT, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 0);
        CheckErr(test, &o, EACCES);
    }
    o = RunUnpriv(root, OP_GRENTR, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 0);
        CheckRc(test, &o, ENOENT);
        CheckErr(test, &o, ENOENT);
    }
    o = RunUnpriv(root, OP_GROUPLIST, "guser", BASE_GID);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, -1);
        CheckErr(test, &o, EACCES);
    }
    SandboxDestroy(root);
}

/* 降权验证：主文件无读权限（EACCES）、ext 正常：命中 ext 忽略 EACCES（保留 orig_errno）；未命中返回 EACCES */
static void primary_eacces_ext_ok_051(void)
{
    static const char *const test = "primary_eacces_ext_ok_051";
    struct outcome o;

    MAKE_SANDBOX(test, FIX_FIRST_EACCES_SECOND_OK);
    o = RunUnpriv(root, OP_PWUID, NULL, FALLBACK_UID);
    if (Prepare(test, &o)) {
        CheckUser(test, &o, FALLBACK_UID, "fallback");
        CheckErr(test, &o, 0);
    }
    o = RunUnpriv(root, OP_PWNAM, "fallback", 0);
    if (Prepare(test, &o)) {
        CheckUser(test, &o, FALLBACK_UID, "fallback");
        CheckErr(test, &o, 0);
    }
    o = RunUnpriv(root, OP_PWUIDR, NULL, FALLBACK_UID);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, 0);
        CheckUser(test, &o, FALLBACK_UID, "fallback");
        CheckErr(test, &o, 0);
    }
    o = RunUnpriv(root, OP_PWNAMR, "fallback", 0);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, 0);
        CheckUser(test, &o, FALLBACK_UID, "fallback");
        CheckErr(test, &o, 0);
    }
    o = RunUnprivWithErrno(root, OP_PWUID, NULL, FALLBACK_UID, EAGAIN);
    if (Prepare(test, &o)) {
        CheckUser(test, &o, FALLBACK_UID, "fallback");
        CheckErr(test, &o, EAGAIN);
    }
    o = RunUnpriv(root, OP_PWUID, NULL, NORMAL_UID);
    if (Prepare(test, &o)) {
        CheckMissing(test, &o, EACCES);
    }
    o = RunUnpriv(root, OP_PWNAM, "normal", 0);
    if (Prepare(test, &o)) {
        CheckMissing(test, &o, EACCES);
    }
    o = RunUnpriv(root, OP_PWUIDR, NULL, NORMAL_UID);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, EACCES);
        CheckMissing(test, &o, EACCES);
    }
    o = RunUnpriv(root, OP_PWNAMR, "normal", 0);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, EACCES);
        CheckMissing(test, &o, EACCES);
    }
    o = RunUnpriv(root, OP_GRGID, NULL, FALLBACK_GID);
    if (Prepare(test, &o)) {
        CheckGroup(test, &o, FALLBACK_GID, "gfallback");
        CheckErr(test, &o, 0);
    }
    o = RunUnpriv(root, OP_GRNAM, "gfallback", 0);
    if (Prepare(test, &o)) {
        CheckGroup(test, &o, FALLBACK_GID, "gfallback");
        CheckErr(test, &o, 0);
    }
    o = RunUnpriv(root, OP_GRGIDR, NULL, FALLBACK_GID);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, 0);
        CheckGroup(test, &o, FALLBACK_GID, "gfallback");
        CheckErr(test, &o, 0);
    }
    o = RunUnpriv(root, OP_GRNAMR, "gfallback", 0);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, 0);
        CheckGroup(test, &o, FALLBACK_GID, "gfallback");
        CheckErr(test, &o, 0);
    }
    o = RunUnpriv(root, OP_GRGID, NULL, NORMAL_GID);
    if (Prepare(test, &o)) {
        CheckMissing(test, &o, EACCES);
    }
    o = RunUnpriv(root, OP_GRNAM, "gnormal", 0);
    if (Prepare(test, &o)) {
        CheckMissing(test, &o, EACCES);
    }
    o = RunUnpriv(root, OP_GRGIDR, NULL, NORMAL_GID);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, EACCES);
        CheckMissing(test, &o, EACCES);
    }
    o = RunUnpriv(root, OP_GRNAMR, "gnormal", 0);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, EACCES);
        CheckMissing(test, &o, EACCES);
    }
    o = RunUnpriv(root, OP_PWENT, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 2);
        CheckErr(test, &o, 0);
    }
    o = RunUnpriv(root, OP_PWENTR, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 2);
        CheckRc(test, &o, ENOENT);
        CheckErr(test, &o, ENOENT);
    }
    o = RunUnpriv(root, OP_GRENT, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 1);
        CheckErr(test, &o, 0);
    }
    o = RunUnpriv(root, OP_GRENTR, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 1);
        CheckRc(test, &o, ENOENT);
        CheckErr(test, &o, ENOENT);
    }
    o = RunUnpriv(root, OP_GROUPLIST, "guser", BASE_GID);
    if (Prepare(test, &o)) {
        CheckList(test, &o, 2, 2, BASE_GID, FALLBACK_GID);
        CheckErr(test, &o, 0);
    }
    o = RunUnprivWithErrno(root, OP_GROUPLIST, "guser", BASE_GID, EAGAIN);
    if (Prepare(test, &o)) {
        CheckList(test, &o, 2, 2, BASE_GID, FALLBACK_GID);
        CheckErr(test, &o, EAGAIN);
    }
    o = RunUnpriv(root, OP_GROUPLIST, "other", BASE_GID);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, -1);
        CheckErr(test, &o, EACCES);
    }
    SandboxDestroy(root);
}

/* 降权验证：两文件均存在有效内容但均无读权限（EACCES） */
static void primary_eacces_ext_eacces_052(void)
{
    static const char *const test = "primary_eacces_ext_eacces_052";
    struct outcome o;

    MAKE_SANDBOX(test, FIX_FIRST_EACCES_SECOND_EACCES);
    o = RunUnpriv(root, OP_PWUID, NULL, FALLBACK_UID);
    if (Prepare(test, &o)) {
        CheckMissing(test, &o, EACCES);
    }
    o = RunUnpriv(root, OP_PWUIDR, NULL, FALLBACK_UID);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, EACCES);
        CheckMissing(test, &o, EACCES);
    }
    o = RunUnpriv(root, OP_GRGID, NULL, FALLBACK_GID);
    if (Prepare(test, &o)) {
        CheckMissing(test, &o, EACCES);
    }
    o = RunUnpriv(root, OP_GRGIDR, NULL, FALLBACK_GID);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, EACCES);
        CheckMissing(test, &o, EACCES);
    }
    o = RunUnpriv(root, OP_PWENT, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 0);
        CheckErr(test, &o, EACCES);
    }
    o = RunUnpriv(root, OP_PWENTR, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 0);
        CheckRc(test, &o, ENOENT);
        CheckErr(test, &o, ENOENT);
    }
    o = RunUnpriv(root, OP_GRENT, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 0);
        CheckErr(test, &o, EACCES);
    }
    o = RunUnpriv(root, OP_GRENTR, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 0);
        CheckRc(test, &o, ENOENT);
        CheckErr(test, &o, ENOENT);
    }
    o = RunUnpriv(root, OP_GROUPLIST, "guser", BASE_GID);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, -1);
        CheckErr(test, &o, EACCES);
    }
    SandboxDestroy(root);
}

/* 降权验证：主文件无读权限（EACCES）、ext 可读为空 */
static void primary_eacces_ext_empty_053(void)
{
    static const char *const test = "primary_eacces_ext_empty_053";
    struct outcome o;

    MAKE_SANDBOX(test, FIX_FIRST_EACCES_SECOND_EMPTY);
    o = RunUnpriv(root, OP_PWUID, NULL, FALLBACK_UID);
    if (Prepare(test, &o)) {
        CheckMissing(test, &o, EACCES);
    }
    o = RunUnpriv(root, OP_PWUIDR, NULL, FALLBACK_UID);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, EACCES);
        CheckMissing(test, &o, EACCES);
    }
    o = RunUnpriv(root, OP_GRGID, NULL, FALLBACK_GID);
    if (Prepare(test, &o)) {
        CheckMissing(test, &o, EACCES);
    }
    o = RunUnpriv(root, OP_GRGIDR, NULL, FALLBACK_GID);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, EACCES);
        CheckMissing(test, &o, EACCES);
    }
    o = RunUnpriv(root, OP_PWENT, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 0);
        CheckErr(test, &o, EACCES);
    }
    o = RunUnpriv(root, OP_PWENTR, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 0);
        CheckRc(test, &o, ENOENT);
        CheckErr(test, &o, ENOENT);
    }
    o = RunUnpriv(root, OP_GRENT, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 0);
        CheckErr(test, &o, EACCES);
    }
    o = RunUnpriv(root, OP_GRENTR, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 0);
        CheckRc(test, &o, ENOENT);
        CheckErr(test, &o, ENOENT);
    }
    o = RunUnpriv(root, OP_GROUPLIST, "guser", BASE_GID);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, -1);
        CheckErr(test, &o, EACCES);
    }
    SandboxDestroy(root);
}

/* 降权验证（选项 3.1）：主文件 EACCES 且 ext 为目录（EISDIR）时，均返回主文件 EACCES 而非 EISDIR */
static void primary_eacces_ext_dir_054(void)
{
    static const char *const test = "primary_eacces_ext_dir_054";
    struct outcome o;

    MAKE_SANDBOX(test, FIX_FIRST_EACCES_SECOND_DIR);
    o = RunUnpriv(root, OP_PWUID, NULL, FALLBACK_UID);
    if (Prepare(test, &o)) {
        CheckMissing(test, &o, EACCES);
    }
    o = RunUnpriv(root, OP_PWUIDR, NULL, FALLBACK_UID);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, EACCES);
        CheckMissing(test, &o, EACCES);
    }
    o = RunUnpriv(root, OP_GRGID, NULL, FALLBACK_GID);
    if (Prepare(test, &o)) {
        CheckMissing(test, &o, EACCES);
    }
    o = RunUnpriv(root, OP_GRGIDR, NULL, FALLBACK_GID);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, EACCES);
        CheckMissing(test, &o, EACCES);
    }
    o = RunUnpriv(root, OP_PWENT, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 0);
        CheckErr(test, &o, EACCES);
    }
    o = RunUnpriv(root, OP_PWENTR, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 0);
        CheckRc(test, &o, ENOENT);
        CheckErr(test, &o, ENOENT);
    }
    o = RunUnpriv(root, OP_GRENT, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 0);
        CheckErr(test, &o, EACCES);
    }
    o = RunUnpriv(root, OP_GRENTR, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 0);
        CheckRc(test, &o, ENOENT);
        CheckErr(test, &o, ENOENT);
    }
    o = RunUnpriv(root, OP_GROUPLIST, "guser", BASE_GID);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, -1);
        CheckErr(test, &o, EACCES);
    }
    SandboxDestroy(root);
}

/* 降权验证：主文件正常、ext 无读权限（EACCES）：不得泄露 ext 的 EACCES，保持 orig_errno */
static void primary_ok_ext_eacces_055(void)
{
    static const char *const test = "primary_ok_ext_eacces_055";
    struct outcome o;

    MAKE_SANDBOX(test, FIX_FIRST_OK_SECOND_EACCES);
    o = RunUnpriv(root, OP_PWUID, NULL, NORMAL_UID);
    if (Prepare(test, &o)) {
        CheckUser(test, &o, NORMAL_UID, "normal");
        CheckErr(test, &o, 0);
    }
    o = RunUnpriv(root, OP_PWUID, NULL, FALLBACK_UID);
    if (Prepare(test, &o)) {
        CheckMissing(test, &o, 0);
    }
    o = RunUnpriv(root, OP_PWNAM, "fallback", 0);
    if (Prepare(test, &o)) {
        CheckMissing(test, &o, 0);
    }
    o = RunUnpriv(root, OP_PWUIDR, NULL, FALLBACK_UID);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, 0);
        CheckMissing(test, &o, 0);
    }
    o = RunUnpriv(root, OP_PWNAMR, "fallback", 0);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, 0);
        CheckMissing(test, &o, 0);
    }
    o = RunUnprivWithErrno(root, OP_PWUID, NULL, FALLBACK_UID, EAGAIN);
    if (Prepare(test, &o)) {
        CheckMissing(test, &o, EAGAIN);
    }
    o = RunUnpriv(root, OP_GRGID, NULL, NORMAL_GID);
    if (Prepare(test, &o)) {
        CheckGroup(test, &o, NORMAL_GID, "gnormal");
        CheckErr(test, &o, 0);
    }
    o = RunUnpriv(root, OP_GRGID, NULL, FALLBACK_GID);
    if (Prepare(test, &o)) {
        CheckMissing(test, &o, 0);
    }
    o = RunUnpriv(root, OP_GRNAM, "gfallback", 0);
    if (Prepare(test, &o)) {
        CheckMissing(test, &o, 0);
    }
    o = RunUnpriv(root, OP_GRGIDR, NULL, FALLBACK_GID);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, 0);
        CheckMissing(test, &o, 0);
    }
    o = RunUnpriv(root, OP_GRNAMR, "gfallback", 0);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, 0);
        CheckMissing(test, &o, 0);
    }
    o = RunUnpriv(root, OP_PWENT, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 1);
        CheckErr(test, &o, 0);
    }
    o = RunUnpriv(root, OP_PWENTR, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 1);
        CheckRc(test, &o, ENOENT);
        CheckErr(test, &o, ENOENT);
    }
    o = RunUnpriv(root, OP_GRENT, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 1);
        CheckErr(test, &o, 0);
    }
    o = RunUnpriv(root, OP_GRENTR, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 1);
        CheckRc(test, &o, ENOENT);
        CheckErr(test, &o, ENOENT);
    }
    o = RunUnpriv(root, OP_GROUPLIST, "other", BASE_GID);
    if (Prepare(test, &o)) {
        CheckList(test, &o, 1, 1, BASE_GID, 0);
        CheckErr(test, &o, 0);
    }
    SandboxDestroy(root);
}

/* 降权验证：主文件缺失（ENOENT）、ext 无读权限（EACCES）：返回 ENOENT，getgrouplist 返回基础 gid */
static void primary_missing_ext_eacces_056(void)
{
    static const char *const test = "primary_missing_ext_eacces_056";
    struct outcome o;

    MAKE_SANDBOX(test, FIX_MISSING_FIRST_SECOND_EACCES);
    o = RunUnpriv(root, OP_PWUID, NULL, FALLBACK_UID);
    if (Prepare(test, &o)) {
        CheckMissing(test, &o, ENOENT);
    }
    o = RunUnpriv(root, OP_PWUIDR, NULL, FALLBACK_UID);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, ENOENT);
        CheckMissing(test, &o, ENOENT);
    }
    o = RunUnpriv(root, OP_GRGID, NULL, FALLBACK_GID);
    if (Prepare(test, &o)) {
        CheckMissing(test, &o, ENOENT);
    }
    o = RunUnpriv(root, OP_GRGIDR, NULL, FALLBACK_GID);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, ENOENT);
        CheckMissing(test, &o, ENOENT);
    }
    o = RunUnpriv(root, OP_PWENT, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 0);
        CheckErr(test, &o, ENOENT);
    }
    o = RunUnpriv(root, OP_PWENTR, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 0);
        CheckRc(test, &o, ENOENT);
        CheckErr(test, &o, ENOENT);
    }
    o = RunUnpriv(root, OP_GRENT, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 0);
        CheckErr(test, &o, ENOENT);
    }
    o = RunUnpriv(root, OP_GRENTR, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 0);
        CheckRc(test, &o, ENOENT);
        CheckErr(test, &o, ENOENT);
    }
    o = RunUnpriv(root, OP_GROUPLIST, "guser", BASE_GID);
    if (Prepare(test, &o)) {
        CheckList(test, &o, 1, 1, BASE_GID, 0);
        CheckErr(test, &o, 0);
    }
    SandboxDestroy(root);
}

/* ext 读失败时保持调用前非 0 errno（EAGAIN），不得残留 EISDIR */
static void ext_read_fail_errno_preserved_057(void)
{
    static const char *const test = "ext_read_fail_errno_preserved_057";
    struct outcome o;

    MAKE_SANDBOX(test, FIX_FIRST_OK_SECOND_DIR);
    o = RunWithErrno(root, OP_PWUID, NULL, FALLBACK_UID, EAGAIN);
    if (Prepare(test, &o)) {
        CheckMissing(test, &o, EAGAIN);
    }
    o = RunWithErrno(root, OP_PWUIDR, NULL, FALLBACK_UID, EAGAIN);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, 0);
        CheckMissing(test, &o, EAGAIN);
    }
    o = RunWithErrno(root, OP_GRGID, NULL, FALLBACK_GID, EAGAIN);
    if (Prepare(test, &o)) {
        CheckMissing(test, &o, EAGAIN);
    }
    o = RunWithErrno(root, OP_GRGIDR, NULL, FALLBACK_GID, EAGAIN);
    if (Prepare(test, &o)) {
        CheckRc(test, &o, 0);
        CheckMissing(test, &o, EAGAIN);
    }
    o = RunWithErrno(root, OP_PWENT, NULL, 0, EAGAIN);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 1);
        CheckErr(test, &o, EAGAIN);
    }
    o = RunWithErrno(root, OP_GRENT, NULL, 0, EAGAIN);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 1);
        CheckErr(test, &o, EAGAIN);
    }
    o = RunWithErrno(root, OP_GROUPLIST, "other", BASE_GID, EAGAIN);
    if (Prepare(test, &o)) {
        CheckList(test, &o, 1, 1, BASE_GID, 0);
        CheckErr(test, &o, EAGAIN);
    }
    SandboxDestroy(root);

    {
        char root2[64];
        if (SandboxCreate(root2, sizeof root2, FIX_MISSING_FIRST_SECOND_DIR)) {
            t_error("[%s] failed to create missing-first dir sandbox\n", test);
            return;
        }
        o = RunWithErrno(root2, OP_GROUPLIST, "guser", BASE_GID, EAGAIN);
        if (Prepare(test, &o)) {
            CheckList(test, &o, 1, 1, BASE_GID, 0);
            CheckErr(test, &o, EAGAIN);
        }
        SandboxDestroy(root2);
    }
}

/*
 * ext 读失败触发枚举结束后，再次调用 getpwent_r/getgrent_r 必须继续返回 ENOENT，直到 set*ent/end*ent 为止。
 * 注："ext 读到一半出错"和 getgrouplist 扫描 ext 中途失败回滚路径无法用普通文件稳定构造，靠代码检视覆盖。
 */
static void ext_read_fail_iter_repeat_058(void)
{
    static const char *const test = "ext_read_fail_iter_repeat_058";
    struct outcome o;

    MAKE_SANDBOX(test, FIX_FIRST_OK_SECOND_DIR);
    o = Run(root, OP_PWENTR_REPEAT, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 1);
        CheckRc(test, &o, ENOENT);
        CheckErr(test, &o, ENOENT);
    }
    o = Run(root, OP_GRENTR_REPEAT, NULL, 0);
    if (Prepare(test, &o)) {
        CheckCount(test, &o, 1);
        CheckRc(test, &o, ENOENT);
        CheckErr(test, &o, ENOENT);
    }
    SandboxDestroy(root);
}

int main(void)
{
    passwd_query_first_ok_001();
    passwd_query_fallback_002();
    passwd_query_both_fail_003();
    passwd_query_errno_restore_004();
    passwd_iter_first_ok_005();
    passwd_iter_fallback_006();
    passwd_iter_both_fail_007();
    passwd_iter_errno_restore_008();
    group_query_first_ok_009();
    group_query_fallback_010();
    group_query_both_fail_011();
    group_query_errno_restore_012();
    group_iter_first_ok_013();
    group_iter_fallback_014();
    group_iter_both_fail_015();
    group_iter_errno_restore_016();
    grouplist_first_ok_017();
    grouplist_fallback_018();
    grouplist_both_fail_019();
    grouplist_errno_restore_020();
    fallback_stability_021();
    normal_stability_022();
    passwd_query_empty_first_023();
    passwd_query_invalid_first_024();
    passwd_iter_empty_first_025();
    passwd_iter_invalid_first_026();
    passwd_empty_first_no_second_027();
    group_query_empty_first_028();
    group_query_invalid_first_029();
    group_iter_empty_first_030();
    group_iter_invalid_first_031();
    group_empty_first_no_second_032();
    grouplist_empty_first_033();
    grouplist_invalid_first_034();
    empty_first_stability_035();
    grouplist_primary_miss_036();
    query_first_only_miss_errno_037();
    primary_open_fail_ext_hit_and_miss_038();
    primary_open_fail_ext_empty_039();
    primary_open_fail_ext_read_fail_040();
    primary_ok_ext_read_fail_041();
    primary_missing_ext_read_fail_042();
    primary_read_fail_no_fallback_043();
    primary_ok_ext_open_fail_loop_044();
    primary_fail_ext_open_fail_loop_045();
    primary_ok_ext_empty_and_invalid_046();
    primary_missing_ext_empty_and_invalid_047();
    primary_enotdir_both_fail_048();
    orig_errno_preserved_nonzero_049();
    primary_eacces_ext_missing_050();
    primary_eacces_ext_ok_051();
    primary_eacces_ext_eacces_052();
    primary_eacces_ext_empty_053();
    primary_eacces_ext_dir_054();
    primary_ok_ext_eacces_055();
    primary_missing_ext_eacces_056();
    ext_read_fail_errno_preserved_057();
    ext_read_fail_iter_repeat_058();

    if (g_env_unsupported) {
        (void)printf("WARNING: chroot is not permitted, fallback cases were skipped\n");
    }
    if (g_priv_drop_unsupported) {
        (void)printf("WARNING: privilege drop is not permitted, EACCES cases were skipped\n");
    }
    return t_status;
}
