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

#ifndef PASSWD_EXT_TEST_COMMON_H
#define PASSWD_EXT_TEST_COMMON_H

#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif

#include <errno.h>
#include <fcntl.h>
#include <grp.h>
#include <pwd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>
#ifdef __linux__
#include <sys/capability.h>
#endif

#include "test.h"

#define ROOT_TEMPLATE "/data/local/tmp/passwd-ext-XXXXXX"
#define FALLBACK_ROOT_TEMPLATE "/tmp/passwd-ext-XXXXXX"
#define STRESS_ROUNDS (2000)
#define ITER_LIMIT (8)
#define UNPRIV_UID (65534)
#define UNPRIV_GID (65534)

/* 第一路径 /etc/passwd、/etc/group；第二路径为对应的 _ext 文件 */
enum fixture {
    FIX_BOTH,
    FIX_FIRST_ONLY,
    FIX_SECOND_ONLY,
    FIX_NONE,
    FIX_FIRST_LOOP,               /* 第一路径为自环符号链接，open 返回 ELOOP */
    FIX_FIRST_EMPTY,              /* 第一路径为空文件，第二路径不存在 */
    FIX_EMPTY_FIRST_SECOND,       /* 第一路径为空文件，第二路径存在 */
    FIX_INVALID_FIRST_SECOND,     /* 第一路径全为非法行，第二路径存在 */
    FIX_GROUPLIST_MISS_SECOND,    /* group 第一路径有条目但无该用户成员关系，第二路径存在 */
    FIX_FIRST_LOOP_SECOND_OK,     /* 第一路径 ELOOP，第二路径正常 */
    FIX_FIRST_LOOP_SECOND_EMPTY,  /* 第一路径 ELOOP，第二路径为空 */
    FIX_FIRST_LOOP_SECOND_DIR,    /* 第一路径 ELOOP，第二路径为目录（读取失败 EISDIR） */
    FIX_FIRST_OK_SECOND_DIR,      /* 第一路径正常，第二路径为目录（读取失败 EISDIR） */
    FIX_MISSING_FIRST_SECOND_DIR, /* 第一路径缺失（ENOENT），第二路径为目录（EISDIR） */
    FIX_FIRST_DIR_SECOND_OK,      /* 第一路径为目录（EISDIR），第二路径正常 */
    FIX_FIRST_OK_SECOND_LOOP,     /* 第一路径正常，第二路径为自环符号链接（ELOOP） */
    FIX_MISSING_FIRST_SECOND_LOOP,/* 第一路径缺失（ENOENT），第二路径为自环符号链接（ELOOP） */
    FIX_FIRST_LOOP_SECOND_LOOP,   /* 两路径均为自环符号链接（ELOOP） */
    FIX_FIRST_OK_SECOND_EMPTY,    /* 第一路径正常，第二路径为空文件 */
    FIX_FIRST_OK_SECOND_INVALID,  /* 第一路径正常，第二路径全为非法行 */
    FIX_MISSING_FIRST_SECOND_EMPTY,   /* 第一路径缺失（ENOENT），第二路径为空文件 */
    FIX_MISSING_FIRST_SECOND_INVALID, /* 第一路径缺失（ENOENT），第二路径全为非法行 */
    FIX_ETC_FILE,                 /* /etc 为普通文件，两路径打开均返回 ENOTDIR */
    FIX_FIRST_EACCES,             /* 第一路径有效但无读权限（0000，EACCES），第二路径缺失 */
    FIX_FIRST_EACCES_SECOND_OK,   /* 第一路径无读权限（0000，EACCES），第二路径正常 */
    FIX_FIRST_EACCES_SECOND_EACCES, /* 两路径均存在有效内容但均无读权限（0000，EACCES） */
    FIX_FIRST_EACCES_SECOND_EMPTY, /* 第一路径无读权限（0000，EACCES），第二路径为空 */
    FIX_FIRST_EACCES_SECOND_DIR,  /* 第一路径无读权限（0000，EACCES），第二路径为目录（EISDIR） */
    FIX_FIRST_OK_SECOND_EACCES,   /* 第一路径正常，第二路径存在有效内容但无读权限（0000，EACCES） */
    FIX_MISSING_FIRST_SECOND_EACCES, /* 第一路径缺失（ENOENT），第二路径无读权限（0000，EACCES） */
};

enum op {
    OP_PWUID,
    OP_PWNAM,
    OP_PWUIDR,
    OP_PWNAMR,
    OP_PWENT,
    OP_PWENTR,
    OP_PWENTR_REPEAT,
    OP_GRGID,
    OP_GRNAM,
    OP_GRGIDR,
    OP_GRNAMR,
    OP_GRENT,
    OP_GRENTR,
    OP_GRENTR_REPEAT,
    OP_GROUPLIST,
    OP_STRESS_FALLBACK,
    OP_STRESS_FIRST,
    OP_STRESS_DISABLED,
    OP_STRESS_FIRST_UNCHANGED,
};

enum {
    NORMAL_UID = 1000,
    FALLBACK_UID = 2000,
    NORMAL_GID = 1000,
    FALLBACK_GID = 2001,
    BASE_GID = 999,
};

static const char kPasswdFile[] = "normal:x:1000:1000:Normal:/home/normal:/bin/sh\n";
static const char kPasswdExtFile[] =
    "fallback:x:2000:2000:Fallback:/home/fallback:/bin/sh\n"
    "second:x:2001:2001:Second:/home/second:/bin/sh\n";
static const char kGroupFile[] = "gnormal:x:1000:guser\n";
static const char kGroupNoMatchFile[] = "gnormal:x:1000:other\n";
static const char kGroupExtFile[] = "gfallback:x:2001:guser\n";
static const char kInvalidFile[] = "not-a-valid-line\nstill-not-valid\n";

struct outcome {
    int ran;     /* 子进程完整返回 */
    int env;     /* chroot 成功 */
    int found;   /* 查询是否有结果 */
    int count;   /* 迭代条数或压测成功轮数 */
    int rc;      /* _r 接口返回值或 getgrouplist 返回值 */
    int err;     /* 调用后 errno */
    unsigned id; /* 条目 uid/gid */
    char name[32];
    int groups[4];
    int ngroups;
    enum op op;
    unsigned req_id;
    char req_name[32];
    int init_errno;
    int drop_priv;
    int env_err;
    int wait_status;
    size_t pipe_got;
    unsigned uid;
    unsigned euid;
    unsigned cap_eff;
    int cap_valid;
    char diag[96];
};

static int g_env_unsupported;
static int g_priv_drop_unsupported;

static const char *OpName(enum op op)
{
    switch (op) {
        case OP_PWUID: return "OP_PWUID";
        case OP_PWNAM: return "OP_PWNAM";
        case OP_PWUIDR: return "OP_PWUIDR";
        case OP_PWNAMR: return "OP_PWNAMR";
        case OP_PWENT: return "OP_PWENT";
        case OP_PWENTR: return "OP_PWENTR";
        case OP_PWENTR_REPEAT: return "OP_PWENTR_REPEAT";
        case OP_GRGID: return "OP_GRGID";
        case OP_GRNAM: return "OP_GRNAM";
        case OP_GRGIDR: return "OP_GRGIDR";
        case OP_GRNAMR: return "OP_GRNAMR";
        case OP_GRENT: return "OP_GRENT";
        case OP_GRENTR: return "OP_GRENTR";
        case OP_GRENTR_REPEAT: return "OP_GRENTR_REPEAT";
        case OP_GROUPLIST: return "OP_GROUPLIST";
        case OP_STRESS_FALLBACK: return "OP_STRESS_FALLBACK";
        case OP_STRESS_FIRST: return "OP_STRESS_FIRST";
        case OP_STRESS_DISABLED: return "OP_STRESS_DISABLED";
        case OP_STRESS_FIRST_UNCHANGED: return "OP_STRESS_FIRST_UNCHANGED";
    }
    return "OP_UNKNOWN";
}

static const char *FixtureName(enum fixture fixture)
{
    switch (fixture) {
        case FIX_BOTH: return "FIX_BOTH";
        case FIX_FIRST_ONLY: return "FIX_FIRST_ONLY";
        case FIX_SECOND_ONLY: return "FIX_SECOND_ONLY";
        case FIX_NONE: return "FIX_NONE";
        case FIX_FIRST_LOOP: return "FIX_FIRST_LOOP";
        case FIX_FIRST_EMPTY: return "FIX_FIRST_EMPTY";
        case FIX_EMPTY_FIRST_SECOND: return "FIX_EMPTY_FIRST_SECOND";
        case FIX_INVALID_FIRST_SECOND: return "FIX_INVALID_FIRST_SECOND";
        case FIX_GROUPLIST_MISS_SECOND: return "FIX_GROUPLIST_MISS_SECOND";
        case FIX_FIRST_LOOP_SECOND_OK: return "FIX_FIRST_LOOP_SECOND_OK";
        case FIX_FIRST_LOOP_SECOND_EMPTY: return "FIX_FIRST_LOOP_SECOND_EMPTY";
        case FIX_FIRST_LOOP_SECOND_DIR: return "FIX_FIRST_LOOP_SECOND_DIR";
        case FIX_FIRST_OK_SECOND_DIR: return "FIX_FIRST_OK_SECOND_DIR";
        case FIX_MISSING_FIRST_SECOND_DIR: return "FIX_MISSING_FIRST_SECOND_DIR";
        case FIX_FIRST_DIR_SECOND_OK: return "FIX_FIRST_DIR_SECOND_OK";
        case FIX_FIRST_OK_SECOND_LOOP: return "FIX_FIRST_OK_SECOND_LOOP";
        case FIX_MISSING_FIRST_SECOND_LOOP: return "FIX_MISSING_FIRST_SECOND_LOOP";
        case FIX_FIRST_LOOP_SECOND_LOOP: return "FIX_FIRST_LOOP_SECOND_LOOP";
        case FIX_FIRST_OK_SECOND_EMPTY: return "FIX_FIRST_OK_SECOND_EMPTY";
        case FIX_FIRST_OK_SECOND_INVALID: return "FIX_FIRST_OK_SECOND_INVALID";
        case FIX_MISSING_FIRST_SECOND_EMPTY: return "FIX_MISSING_FIRST_SECOND_EMPTY";
        case FIX_MISSING_FIRST_SECOND_INVALID: return "FIX_MISSING_FIRST_SECOND_INVALID";
        case FIX_ETC_FILE: return "FIX_ETC_FILE";
        case FIX_FIRST_EACCES: return "FIX_FIRST_EACCES";
        case FIX_FIRST_EACCES_SECOND_OK: return "FIX_FIRST_EACCES_SECOND_OK";
        case FIX_FIRST_EACCES_SECOND_EACCES: return "FIX_FIRST_EACCES_SECOND_EACCES";
        case FIX_FIRST_EACCES_SECOND_EMPTY: return "FIX_FIRST_EACCES_SECOND_EMPTY";
        case FIX_FIRST_EACCES_SECOND_DIR: return "FIX_FIRST_EACCES_SECOND_DIR";
        case FIX_FIRST_OK_SECOND_EACCES: return "FIX_FIRST_OK_SECOND_EACCES";
        case FIX_MISSING_FIRST_SECOND_EACCES: return "FIX_MISSING_FIRST_SECOND_EACCES";
    }
    return "FIX_UNKNOWN";
}

static int WriteFileMode(const char *root, const char *name, const char *content, mode_t mode)
{
    char path[128];
    size_t len = strlen(content);
    size_t done = 0;

    (void)snprintf(path, sizeof path, "%s/etc/%s", root, name);
    int fd = open(path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0) {
        int err = errno;
        t_error("WriteFileMode open(%s) failed: errno=%d(%s)\n", path, err, strerror(err));
        return -1;
    }
    while (done < len) {
        ssize_t n = write(fd, content + done, len - done);
        if (n <= 0) {
            int err = n < 0 ? errno : EIO;
            t_error("WriteFileMode write(%s) failed: errno=%d(%s)\n", path, err, strerror(err));
            (void)close(fd);
            return -1;
        }
        done += (size_t)n;
    }
    if (close(fd) != 0) {
        int err = errno;
        t_error("WriteFileMode close(%s) failed: errno=%d(%s)\n", path, err, strerror(err));
        return -1;
    }
    if (chmod(path, mode) != 0) {
        int err = errno;
        t_error("WriteFileMode chmod(%s, %#o) failed: errno=%d(%s)\n",
            path, (unsigned)mode, err, strerror(err));
        return -1;
    }
    return 0;
}

static int WriteFile(const char *root, const char *name, const char *content)
{
    return WriteFileMode(root, name, content, 0644);
}

static int MakeSymlink(const char *root, const char *name, const char *target)
{
    char path[128];

    (void)snprintf(path, sizeof path, "%s/etc/%s", root, name);
    if (symlink(target, path) != 0) {
        int err = errno;
        t_error("MakeSymlink(%s -> %s) failed: errno=%d(%s)\n",
            path, target, err, strerror(err));
        return -1;
    }
    return 0;
}

static int MakeDir(const char *root, const char *name)
{
    char path[128];

    (void)snprintf(path, sizeof path, "%s/etc/%s", root, name);
    if (mkdir(path, 0755) != 0) {
        int err = errno;
        t_error("MakeDir(%s) failed: errno=%d(%s)\n", path, err, strerror(err));
        return -1;
    }
    if (chmod(path, 0755) != 0) {
        int err = errno;
        t_error("MakeDir chmod(%s, 0755) failed: errno=%d(%s)\n", path, err, strerror(err));
        return -1;
    }
    return 0;
}

static int SandboxCreate(char *root, size_t size, enum fixture fixture)
{
    char dir[128];

    (void)snprintf(root, size, "%s", ROOT_TEMPLATE);
    if (mkdtemp(root) == NULL) {
        int err = errno;
        if (err != ENOENT) {
            t_error("SandboxCreate(%s) mkdtemp(%s) failed: errno=%d(%s)\n",
                FixtureName(fixture), root, err, strerror(err));
            return -1;
        }
        (void)snprintf(root, size, "%s", FALLBACK_ROOT_TEMPLATE);
        if (mkdtemp(root) == NULL) {
            err = errno;
            t_error("SandboxCreate(%s) fallback mkdtemp(%s) failed: errno=%d(%s)\n",
                FixtureName(fixture), root, err, strerror(err));
            return -1;
        }
    }
    if (chmod(root, 0755) != 0) {
        int err = errno;
        t_error("SandboxCreate(%s) chmod(%s) failed: errno=%d(%s)\n",
            FixtureName(fixture), root, err, strerror(err));
        (void)rmdir(root);
        return -1;
    }
    (void)snprintf(dir, sizeof dir, "%s/etc", root);
    if (fixture == FIX_ETC_FILE) {
        int fd = open(dir, O_WRONLY | O_CREAT | O_TRUNC, 0644);
        if (fd < 0) {
            int err = errno;
            t_error("SandboxCreate(%s) open(%s) failed: errno=%d(%s)\n",
                FixtureName(fixture), dir, err, strerror(err));
            return -1;
        }
        if (close(fd) != 0) {
            int err = errno;
            t_error("SandboxCreate(%s) close(%s) failed: errno=%d(%s)\n",
                FixtureName(fixture), dir, err, strerror(err));
            return -1;
        }
        if (chmod(dir, 0644) != 0) {
            int err = errno;
            t_error("SandboxCreate(%s) chmod(%s) failed: errno=%d(%s)\n",
                FixtureName(fixture), dir, err, strerror(err));
            return -1;
        }
        return 0;
    }
    if (mkdir(dir, 0755) || chmod(dir, 0755)) {
        int err = errno;
        t_error("SandboxCreate(%s) mkdir/chmod(%s) failed: errno=%d(%s)\n",
            FixtureName(fixture), dir, err, strerror(err));
        return -1;
    }
    switch (fixture) {
        case FIX_BOTH:
            return WriteFile(root, "passwd", kPasswdFile) ||
                   WriteFile(root, "passwd_ext", kPasswdExtFile) ||
                   WriteFile(root, "group", kGroupFile) ||
                   WriteFile(root, "group_ext", kGroupExtFile) ? -1 : 0;
        case FIX_FIRST_ONLY:
            return WriteFile(root, "passwd", kPasswdFile) ||
                   WriteFile(root, "group", kGroupFile) ? -1 : 0;
        case FIX_SECOND_ONLY:
            return WriteFile(root, "passwd_ext", kPasswdExtFile) ||
                   WriteFile(root, "group_ext", kGroupExtFile) ? -1 : 0;
        case FIX_NONE:
            return 0;
        case FIX_FIRST_LOOP:
            return MakeSymlink(root, "passwd", "passwd") ||
                   MakeSymlink(root, "group", "group") ? -1 : 0;
        case FIX_FIRST_EMPTY:
            return WriteFile(root, "passwd", "") ||
                   WriteFile(root, "group", "") ? -1 : 0;
        case FIX_EMPTY_FIRST_SECOND:
            return WriteFile(root, "passwd", "") ||
                   WriteFile(root, "group", "") ||
                   WriteFile(root, "passwd_ext", kPasswdExtFile) ||
                   WriteFile(root, "group_ext", kGroupExtFile) ? -1 : 0;
        case FIX_INVALID_FIRST_SECOND:
            return WriteFile(root, "passwd", kInvalidFile) ||
                   WriteFile(root, "group", kInvalidFile) ||
                   WriteFile(root, "passwd_ext", kPasswdExtFile) ||
                   WriteFile(root, "group_ext", kGroupExtFile) ? -1 : 0;
        case FIX_GROUPLIST_MISS_SECOND:
            return WriteFile(root, "group", kGroupNoMatchFile) ||
                   WriteFile(root, "group_ext", kGroupExtFile) ? -1 : 0;
        case FIX_FIRST_LOOP_SECOND_OK:
            return MakeSymlink(root, "passwd", "passwd") ||
                   MakeSymlink(root, "group", "group") ||
                   WriteFile(root, "passwd_ext", kPasswdExtFile) ||
                   WriteFile(root, "group_ext", kGroupExtFile) ? -1 : 0;
        case FIX_FIRST_LOOP_SECOND_EMPTY:
            return MakeSymlink(root, "passwd", "passwd") ||
                   MakeSymlink(root, "group", "group") ||
                   WriteFile(root, "passwd_ext", "") ||
                   WriteFile(root, "group_ext", "") ? -1 : 0;
        case FIX_FIRST_LOOP_SECOND_DIR:
            return MakeSymlink(root, "passwd", "passwd") ||
                   MakeSymlink(root, "group", "group") ||
                   MakeDir(root, "passwd_ext") ||
                   MakeDir(root, "group_ext") ? -1 : 0;
        case FIX_FIRST_OK_SECOND_DIR:
            return WriteFile(root, "passwd", kPasswdFile) ||
                   WriteFile(root, "group", kGroupFile) ||
                   MakeDir(root, "passwd_ext") ||
                   MakeDir(root, "group_ext") ? -1 : 0;
        case FIX_MISSING_FIRST_SECOND_DIR:
            return MakeDir(root, "passwd_ext") ||
                   MakeDir(root, "group_ext") ? -1 : 0;
        case FIX_FIRST_DIR_SECOND_OK:
            return MakeDir(root, "passwd") ||
                   MakeDir(root, "group") ||
                   WriteFile(root, "passwd_ext", kPasswdExtFile) ||
                   WriteFile(root, "group_ext", kGroupExtFile) ? -1 : 0;
        case FIX_FIRST_OK_SECOND_LOOP:
            return WriteFile(root, "passwd", kPasswdFile) ||
                   WriteFile(root, "group", kGroupFile) ||
                   MakeSymlink(root, "passwd_ext", "passwd_ext") ||
                   MakeSymlink(root, "group_ext", "group_ext") ? -1 : 0;
        case FIX_MISSING_FIRST_SECOND_LOOP:
            return MakeSymlink(root, "passwd_ext", "passwd_ext") ||
                   MakeSymlink(root, "group_ext", "group_ext") ? -1 : 0;
        case FIX_FIRST_LOOP_SECOND_LOOP:
            return MakeSymlink(root, "passwd", "passwd") ||
                   MakeSymlink(root, "group", "group") ||
                   MakeSymlink(root, "passwd_ext", "passwd_ext") ||
                   MakeSymlink(root, "group_ext", "group_ext") ? -1 : 0;
        case FIX_FIRST_OK_SECOND_EMPTY:
            return WriteFile(root, "passwd", kPasswdFile) ||
                   WriteFile(root, "group", kGroupFile) ||
                   WriteFile(root, "passwd_ext", "") ||
                   WriteFile(root, "group_ext", "") ? -1 : 0;
        case FIX_FIRST_OK_SECOND_INVALID:
            return WriteFile(root, "passwd", kPasswdFile) ||
                   WriteFile(root, "group", kGroupFile) ||
                   WriteFile(root, "passwd_ext", kInvalidFile) ||
                   WriteFile(root, "group_ext", kInvalidFile) ? -1 : 0;
        case FIX_MISSING_FIRST_SECOND_EMPTY:
            return WriteFile(root, "passwd_ext", "") ||
                   WriteFile(root, "group_ext", "") ? -1 : 0;
        case FIX_MISSING_FIRST_SECOND_INVALID:
            return WriteFile(root, "passwd_ext", kInvalidFile) ||
                   WriteFile(root, "group_ext", kInvalidFile) ? -1 : 0;
        case FIX_ETC_FILE:
            return 0;
        case FIX_FIRST_EACCES:
            return WriteFileMode(root, "passwd", kPasswdFile, 0000) ||
                   WriteFileMode(root, "group", kGroupFile, 0000) ? -1 : 0;
        case FIX_FIRST_EACCES_SECOND_OK:
            return WriteFileMode(root, "passwd", kPasswdFile, 0000) ||
                   WriteFileMode(root, "group", kGroupFile, 0000) ||
                   WriteFile(root, "passwd_ext", kPasswdExtFile) ||
                   WriteFile(root, "group_ext", kGroupExtFile) ? -1 : 0;
        case FIX_FIRST_EACCES_SECOND_EACCES:
            return WriteFileMode(root, "passwd", kPasswdFile, 0000) ||
                   WriteFileMode(root, "group", kGroupFile, 0000) ||
                   WriteFileMode(root, "passwd_ext", kPasswdExtFile, 0000) ||
                   WriteFileMode(root, "group_ext", kGroupExtFile, 0000) ? -1 : 0;
        case FIX_FIRST_EACCES_SECOND_EMPTY:
            return WriteFileMode(root, "passwd", kPasswdFile, 0000) ||
                   WriteFileMode(root, "group", kGroupFile, 0000) ||
                   WriteFile(root, "passwd_ext", "") ||
                   WriteFile(root, "group_ext", "") ? -1 : 0;
        case FIX_FIRST_EACCES_SECOND_DIR:
            return WriteFileMode(root, "passwd", kPasswdFile, 0000) ||
                   WriteFileMode(root, "group", kGroupFile, 0000) ||
                   MakeDir(root, "passwd_ext") ||
                   MakeDir(root, "group_ext") ? -1 : 0;
        case FIX_FIRST_OK_SECOND_EACCES:
            return WriteFile(root, "passwd", kPasswdFile) ||
                   WriteFile(root, "group", kGroupFile) ||
                   WriteFileMode(root, "passwd_ext", kPasswdExtFile, 0000) ||
                   WriteFileMode(root, "group_ext", kGroupExtFile, 0000) ? -1 : 0;
        case FIX_MISSING_FIRST_SECOND_EACCES:
            return WriteFileMode(root, "passwd_ext", kPasswdExtFile, 0000) ||
                   WriteFileMode(root, "group_ext", kGroupExtFile, 0000) ? -1 : 0;
    }
    return -1;
}

static void SandboxDestroy(const char *root)
{
    static const char *const files[] = {"passwd", "passwd_ext", "group", "group_ext"};
    char path[128];
    size_t i;

    for (i = 0; i < sizeof(files) / sizeof(files[0]); i++) {
        (void)snprintf(path, sizeof path, "%s/etc/%s", root, files[i]);
        if (unlink(path) != 0) {
            (void)rmdir(path);
        }
    }
    (void)snprintf(path, sizeof path, "%s/.eacces_probe", root);
    (void)unlink(path);
    (void)snprintf(path, sizeof path, "%s/etc", root);
    if (unlink(path) != 0) {
        (void)rmdir(path);
    }
    (void)rmdir(root);
}

static void CopyName(char *dst, size_t size, const char *src)
{
    (void)snprintf(dst, size, "%s", src == NULL ? "" : src);
}

static void Lookup(enum op op, const char *name, unsigned id, int init_errno, struct outcome *out)
{
    /* A failed _r lookup must clear a non-NULL result independently of rc. */
    struct passwd pw = {0};
    struct passwd *pwr = &pw;
    struct group gr = {0};
    struct group *grr = &gr;
    char buf[512];
    gid_t groups[4];
    int ngroups;
    int i;

    errno = init_errno;
    switch (op) {
        case OP_PWUID: {
            struct passwd *res = getpwuid((uid_t)id);
            out->found = res != NULL;
            if (res != NULL) {
                out->id = res->pw_uid;
                CopyName(out->name, sizeof out->name, res->pw_name);
            }
            break;
        }
        case OP_PWNAM: {
            struct passwd *res = getpwnam(name);
            out->found = res != NULL;
            if (res != NULL) {
                out->id = res->pw_uid;
                CopyName(out->name, sizeof out->name, res->pw_name);
            }
            break;
        }
        case OP_PWUIDR:
            out->rc = getpwuid_r((uid_t)id, &pw, buf, sizeof buf, &pwr);
            out->found = pwr != NULL;
            if (out->rc == 0 && pwr != NULL) {
                out->id = pwr->pw_uid;
                CopyName(out->name, sizeof out->name, pwr->pw_name);
            }
            break;
        case OP_PWNAMR:
            out->rc = getpwnam_r(name, &pw, buf, sizeof buf, &pwr);
            out->found = pwr != NULL;
            if (out->rc == 0 && pwr != NULL) {
                out->id = pwr->pw_uid;
                CopyName(out->name, sizeof out->name, pwr->pw_name);
            }
            break;
        case OP_PWENT: {
            int saved_err;
            setpwent();
            while (getpwent() != NULL) {
                if (++out->count > ITER_LIMIT) {
                    break;
                }
            }
            saved_err = errno;
            endpwent();
            errno = saved_err;
            break;
        }
        case OP_PWENTR: {
            int saved_err;
            setpwent();
            for (;;) {
                out->rc = getpwent_r(&pw, buf, sizeof buf, &pwr);
                if (out->rc != 0 || pwr == NULL) {
                    break;
                }
                if (++out->count > ITER_LIMIT) {
                    break;
                }
            }
            saved_err = errno;
            endpwent();
            errno = saved_err;
            break;
        }
        case OP_PWENTR_REPEAT: {
            int saved_err;
            setpwent();
            for (;;) {
                out->rc = getpwent_r(&pw, buf, sizeof buf, &pwr);
                if (out->rc != 0 || pwr == NULL) {
                    break;
                }
                if (++out->count > ITER_LIMIT) {
                    break;
                }
            }
            if (out->rc == ENOENT && pwr == NULL) {
                for (i = 0; i < 2; i++) {
                    int rrc = getpwent_r(&pw, buf, sizeof buf, &pwr);
                    if (rrc == 0 && pwr != NULL) {
                        out->count++;
                    }
                    out->rc = rrc;
                    if (rrc != ENOENT || pwr != NULL) {
                        break;
                    }
                }
            }
            saved_err = errno;
            endpwent();
            errno = saved_err;
            break;
        }
        case OP_GRGID: {
            struct group *res = getgrgid((gid_t)id);
            out->found = res != NULL;
            if (res != NULL) {
                out->id = res->gr_gid;
                CopyName(out->name, sizeof out->name, res->gr_name);
            }
            break;
        }
        case OP_GRNAM: {
            struct group *res = getgrnam(name);
            out->found = res != NULL;
            if (res != NULL) {
                out->id = res->gr_gid;
                CopyName(out->name, sizeof out->name, res->gr_name);
            }
            break;
        }
        case OP_GRGIDR:
            out->rc = getgrgid_r((gid_t)id, &gr, buf, sizeof buf, &grr);
            out->found = grr != NULL;
            if (out->rc == 0 && grr != NULL) {
                out->id = grr->gr_gid;
                CopyName(out->name, sizeof out->name, grr->gr_name);
            }
            break;
        case OP_GRNAMR:
            out->rc = getgrnam_r(name, &gr, buf, sizeof buf, &grr);
            out->found = grr != NULL;
            if (out->rc == 0 && grr != NULL) {
                out->id = grr->gr_gid;
                CopyName(out->name, sizeof out->name, grr->gr_name);
            }
            break;
        case OP_GRENT: {
            int saved_err;
            setgrent();
            while (getgrent() != NULL) {
                if (++out->count > ITER_LIMIT) {
                    break;
                }
            }
            saved_err = errno;
            endgrent();
            errno = saved_err;
            break;
        }
        case OP_GRENTR: {
            int saved_err;
            setgrent();
            for (;;) {
                out->rc = getgrent_r(&gr, buf, sizeof buf, &grr);
                if (out->rc != 0 || grr == NULL) {
                    break;
                }
                if (++out->count > ITER_LIMIT) {
                    break;
                }
            }
            saved_err = errno;
            endgrent();
            errno = saved_err;
            break;
        }
        case OP_GRENTR_REPEAT: {
            int saved_err;
            setgrent();
            for (;;) {
                out->rc = getgrent_r(&gr, buf, sizeof buf, &grr);
                if (out->rc != 0 || grr == NULL) {
                    break;
                }
                if (++out->count > ITER_LIMIT) {
                    break;
                }
            }
            if (out->rc == ENOENT && grr == NULL) {
                for (i = 0; i < 2; i++) {
                    int rrc = getgrent_r(&gr, buf, sizeof buf, &grr);
                    if (rrc == 0 && grr != NULL) {
                        out->count++;
                    }
                    out->rc = rrc;
                    if (rrc != ENOENT || grr != NULL) {
                        break;
                    }
                }
            }
            saved_err = errno;
            endgrent();
            errno = saved_err;
            break;
        }
        case OP_GROUPLIST:
            ngroups = 4;
            out->rc = getgrouplist(name, (gid_t)id, groups, &ngroups);
            out->ngroups = ngroups < 4 ? ngroups : 4;
            for (i = 0; i < out->ngroups; i++) {
                out->groups[i] = (int)groups[i];
            }
            break;
        case OP_STRESS_FALLBACK:
        case OP_STRESS_FIRST: {
            int second = op == OP_STRESS_FALLBACK;
            uid_t uid = second ? FALLBACK_UID : NORMAL_UID;
            gid_t gid = second ? FALLBACK_GID : NORMAL_GID;
            const char *uname = second ? "fallback" : "normal";
            const char *gname = second ? "gfallback" : "gnormal";
            for (i = 0; i < STRESS_ROUNDS; i++) {
                struct passwd *p = getpwuid(uid);
                struct group *g = getgrgid(gid);
                if (p == NULL || g == NULL || strcmp(p->pw_name, uname) != 0 ||
                    strcmp(g->gr_name, gname) != 0) {
                    int err = errno;
                    (void)snprintf(out->diag, sizeof out->diag,
                        "round %d: query mismatch (p=%d g=%d errno=%d)",
                        i, p != NULL, g != NULL, err);
                    errno = err;
                    break;
                }
                int n = 0;
                setpwent();
                while (getpwent() != NULL) {
                    if (++n > ITER_LIMIT) {
                        break;
                    }
                }
                {
                    int err = errno;
                    endpwent();
                    errno = err;
                }
                if (n != (second ? 2 : 3)) {
                    int err = errno;
                    (void)snprintf(out->diag, sizeof out->diag,
                        "round %d: getpwent count=%d expected=%d (errno=%d)",
                        i, n, second ? 2 : 3, err);
                    errno = err;
                    break;
                }
                n = 0;
                setgrent();
                while (getgrent() != NULL) {
                    if (++n > ITER_LIMIT) {
                        break;
                    }
                }
                {
                    int err = errno;
                    endgrent();
                    errno = err;
                }
                if (n != (second ? 1 : 2)) {
                    int err = errno;
                    (void)snprintf(out->diag, sizeof out->diag,
                        "round %d: getgrent count=%d expected=%d (errno=%d)",
                        i, n, second ? 1 : 2, err);
                    errno = err;
                    break;
                }
                ngroups = 4;
                {
                    int grc = getgrouplist("guser", BASE_GID, groups, &ngroups);
                    if (grc != 2) {
                        int err = errno;
                        (void)snprintf(out->diag, sizeof out->diag,
                            "round %d: getgrouplist rc=%d ngroups=%d (errno=%d)",
                            i, grc, ngroups, err);
                        errno = err;
                        break;
                    }
                }
                out->count++;
            }
            break;
        }
        case OP_STRESS_DISABLED:
            for (i = 0; i < STRESS_ROUNDS; i++) {
                struct passwd *p;
                struct group *g;
                int err;
                int grc;

                errno = 0;
                p = getpwuid(FALLBACK_UID);
                err = errno;
                if (p != NULL || err != ENOENT) {
                    (void)snprintf(out->diag, sizeof out->diag,
                        "round %d: getpwuid found=%d errno=%d", i, p != NULL, err);
                    errno = err;
                    break;
                }
                errno = 0;
                g = getgrgid(FALLBACK_GID);
                err = errno;
                if (g != NULL || err != ENOENT) {
                    (void)snprintf(out->diag, sizeof out->diag,
                        "round %d: getgrgid found=%d errno=%d", i, g != NULL, err);
                    errno = err;
                    break;
                }
                errno = 0;
                setpwent();
                p = getpwent();
                err = errno;
                if (p != NULL || err != ENOENT) {
                    (void)snprintf(out->diag, sizeof out->diag,
                        "round %d: getpwent found=%d errno=%d", i, p != NULL, err);
                    endpwent();
                    errno = err;
                    break;
                }
                endpwent();
                errno = 0;
                setgrent();
                g = getgrent();
                err = errno;
                if (g != NULL || err != ENOENT) {
                    (void)snprintf(out->diag, sizeof out->diag,
                        "round %d: getgrent found=%d errno=%d", i, g != NULL, err);
                    endgrent();
                    errno = err;
                    break;
                }
                endgrent();
                ngroups = 4;
                grc = getgrouplist("guser", BASE_GID, groups, &ngroups);
                if (grc != 1 || ngroups != 1 || groups[0] != (gid_t)BASE_GID) {
                    err = errno;
                    (void)snprintf(out->diag, sizeof out->diag,
                        "round %d: getgrouplist rc=%d ng=%d g0=%d (errno=%d)",
                        i, grc, ngroups, ngroups > 0 ? (int)groups[0] : -1, err);
                    errno = err;
                    break;
                }
                out->count++;
            }
            break;
        case OP_STRESS_FIRST_UNCHANGED:
            for (i = 0; i < STRESS_ROUNDS; i++) {
                struct passwd *p = getpwuid(NORMAL_UID);
                struct group *g = getgrgid(NORMAL_GID);
                if (p == NULL || g == NULL || strcmp(p->pw_name, "normal") != 0 ||
                    strcmp(g->gr_name, "gnormal") != 0) {
                    int err = errno;
                    (void)snprintf(out->diag, sizeof out->diag,
                        "round %d: query mismatch (p=%d g=%d errno=%d)",
                        i, p != NULL, g != NULL, err);
                    errno = err;
                    break;
                }
                int n = 0;
                setpwent();
                while (getpwent() != NULL) {
                    if (++n > ITER_LIMIT) {
                        break;
                    }
                }
                {
                    int err = errno;
                    endpwent();
                    errno = err;
                }
                if (n != 1) {
                    int err = errno;
                    (void)snprintf(out->diag, sizeof out->diag,
                        "round %d: getpwent count=%d expected=1 (errno=%d)", i, n, err);
                    errno = err;
                    break;
                }
                n = 0;
                setgrent();
                while (getgrent() != NULL) {
                    if (++n > ITER_LIMIT) {
                        break;
                    }
                }
                {
                    int err = errno;
                    endgrent();
                    errno = err;
                }
                if (n != 1) {
                    int err = errno;
                    (void)snprintf(out->diag, sizeof out->diag,
                        "round %d: getgrent count=%d expected=1 (errno=%d)", i, n, err);
                    errno = err;
                    break;
                }
                ngroups = 4;
                {
                    int grc = getgrouplist("guser", BASE_GID, groups, &ngroups);
                    if (grc != 2) {
                        int err = errno;
                        (void)snprintf(out->diag, sizeof out->diag,
                            "round %d: getgrouplist rc=%d ngroups=%d (errno=%d)",
                            i, grc, ngroups, err);
                        errno = err;
                        break;
                    }
                }
                out->count++;
            }
            break;
    }
    out->err = errno;
}

static void ReadCapEff(unsigned *cap_eff, int *cap_valid)
{
#ifdef __linux__
    struct __user_cap_header_struct hdr = {0};
    struct __user_cap_data_struct data[2];

    (void)memset(data, 0, sizeof data);
    hdr.pid = 0;
#ifdef _LINUX_CAPABILITY_VERSION_3
    hdr.version = _LINUX_CAPABILITY_VERSION_3;
    if (capget(&hdr, data) == 0) {
        *cap_eff = (unsigned)data[0].effective;
        *cap_valid = 1;
        return;
    }
    if (errno != EINVAL) {
        *cap_eff = 0;
        *cap_valid = 0;
        return;
    }
#endif
    hdr.version = _LINUX_CAPABILITY_VERSION_1;
    if (capget(&hdr, data) == 0) {
        *cap_eff = (unsigned)data[0].effective;
        *cap_valid = 1;
        return;
    }
#endif
    *cap_eff = 0;
    *cap_valid = 0;
}

static void FormatOutcomeCtx(const struct outcome *o, char *buf, size_t size)
{
    char name_buf[40];
    char init_buf[24];
    char cap_buf[16];

    if (o->req_name[0] != '\0') {
        (void)snprintf(name_buf, sizeof name_buf, ",name=%s", o->req_name);
    } else {
        name_buf[0] = '\0';
    }
    if (o->init_errno != 0) {
        (void)snprintf(init_buf, sizeof init_buf, ",init=%d", o->init_errno);
    } else {
        init_buf[0] = '\0';
    }
    if (o->cap_valid) {
        (void)snprintf(cap_buf, sizeof cap_buf, "0x%x", o->cap_eff);
    } else {
        (void)snprintf(cap_buf, sizeof cap_buf, "n/a");
    }
    (void)snprintf(buf, size, "op=%s(id=%u%s%s%s,uid=%u,euid=%u,cap=%s)",
        OpName(o->op), o->req_id, name_buf, init_buf,
        o->drop_priv ? ",unpriv=1" : "", o->uid, o->euid, cap_buf);
}

static int DropCapabilities(void)
{
#ifdef __linux__
    struct __user_cap_header_struct hdr = {0};
    struct __user_cap_data_struct data[2];

    (void)memset(data, 0, sizeof data);
    hdr.pid = 0;
#ifdef _LINUX_CAPABILITY_VERSION_3
    hdr.version = _LINUX_CAPABILITY_VERSION_3;
    if (capset(&hdr, data) == 0) {
        return 0;
    }
    if (errno != EINVAL) {
        return -1;
    }
#endif
    hdr.version = _LINUX_CAPABILITY_VERSION_1;
    return capset(&hdr, data) == 0 ? 0 : -1;
#else
    return 0;
#endif
}

static int DropPrivilegesForEacces(struct outcome *out)
{
    int sg_err = 0;
    int sgid_err = 0;
    int suid_err = 0;
    int cap_err = 0;
    int fd;

    if (geteuid() == 0 || getuid() == 0) {
        if (setgroups(0, NULL) != 0) {
            sg_err = errno;
        }
        if (setresgid(UNPRIV_GID, UNPRIV_GID, UNPRIV_GID) != 0) {
            sgid_err = errno;
        }
        if (setresuid(UNPRIV_UID, UNPRIV_UID, UNPRIV_UID) != 0) {
            suid_err = errno;
        }
    }
    if (DropCapabilities() != 0) {
        cap_err = errno;
    }
    out->uid = (unsigned)getuid();
    out->euid = (unsigned)geteuid();
    ReadCapEff(&out->cap_eff, &out->cap_valid);
    fd = open("/.eacces_probe", O_RDONLY);
    if (fd >= 0) {
        (void)close(fd);
        out->env_err = 0;
        (void)snprintf(out->diag, sizeof out->diag,
            "probe readable (sg=%d sgid=%d suid=%d cap=%d)",
            sg_err, sgid_err, suid_err, cap_err);
        return -1;
    }
    if (errno != EACCES) {
        out->env_err = errno;
        (void)snprintf(out->diag, sizeof out->diag,
            "probe open err (sg=%d sgid=%d suid=%d cap=%d)",
            sg_err, sgid_err, suid_err, cap_err);
        return -1;
    }
    return 0;
}

static struct outcome RunEx(const char *root, enum op op, const char *name, unsigned id,
    int init_errno, int drop_priv)
{
    struct outcome out = {0};
    char probe[128];
    int has_probe = 0;
    int pfd[2];
    int status = 0;
    ssize_t n;
    size_t got = 0;
    pid_t pid;

    out.op = op;
    out.req_id = id;
    CopyName(out.req_name, sizeof out.req_name, name);
    out.init_errno = init_errno;
    out.drop_priv = drop_priv;
    if (drop_priv) {
        int fd;
        (void)snprintf(probe, sizeof probe, "%s/.eacces_probe", root);
        fd = open(probe, O_WRONLY | O_CREAT | O_TRUNC, 0644);
        if (fd < 0) {
            out.env_err = errno;
            out.ran = 1;
            out.env = -1;
            out.uid = (unsigned)getuid();
            out.euid = (unsigned)geteuid();
            (void)snprintf(out.diag, sizeof out.diag, "create %s failed", probe);
            ReadCapEff(&out.cap_eff, &out.cap_valid);
            return out;
        }
        if (close(fd) != 0 || chmod(probe, 0000) != 0) {
            out.env_err = errno;
            (void)unlink(probe);
            out.ran = 1;
            out.env = -1;
            out.uid = (unsigned)getuid();
            out.euid = (unsigned)geteuid();
            (void)snprintf(out.diag, sizeof out.diag, "chmod %s failed", probe);
            ReadCapEff(&out.cap_eff, &out.cap_valid);
            return out;
        }
        has_probe = 1;
    }
    if (pipe(pfd)) {
        out.env_err = errno;
        (void)snprintf(out.diag, sizeof out.diag, "pipe failed");
        if (has_probe) {
            (void)unlink(probe);
        }
        return out;
    }
    pid = fork();
    if (pid < 0) {
        out.env_err = errno;
        (void)snprintf(out.diag, sizeof out.diag, "fork failed");
        (void)close(pfd[0]);
        (void)close(pfd[1]);
        if (has_probe) {
            (void)unlink(probe);
        }
        return out;
    }
    if (pid == 0) {
        (void)close(pfd[0]);
        if (chroot(root) || chdir("/")) {
            out.env = 0;
            out.env_err = errno;
            out.uid = (unsigned)getuid();
            out.euid = (unsigned)geteuid();
            (void)snprintf(out.diag, sizeof out.diag, "chroot/chdir(%s) failed", root);
            ReadCapEff(&out.cap_eff, &out.cap_valid);
            (void)write(pfd[1], &out, sizeof out);
            _exit(0);
        }
        if (drop_priv && DropPrivilegesForEacces(&out) != 0) {
            out.env = -1;
            (void)write(pfd[1], &out, sizeof out);
            _exit(0);
        }
        out.env = 1;
        out.uid = (unsigned)getuid();
        out.euid = (unsigned)geteuid();
        ReadCapEff(&out.cap_eff, &out.cap_valid);
        Lookup(op, name, id, init_errno, &out);
        n = write(pfd[1], &out, sizeof out);
        _exit(n == (ssize_t)sizeof out ? 0 : 1);
    }
    (void)close(pfd[1]);
    while (got < sizeof out) {
        n = read(pfd[0], (char *)&out + got, sizeof out - got);
        if (n < 0 && errno == EINTR) {
            continue;
        }
        if (n <= 0) {
            break;
        }
        got += (size_t)n;
    }
    (void)close(pfd[0]);
    while (waitpid(pid, &status, 0) < 0 && errno == EINTR) {
    }
    if (has_probe) {
        (void)unlink(probe);
    }
    out.pipe_got = got;
    out.wait_status = status;
    out.ran = got == sizeof out && WIFEXITED(status) && WEXITSTATUS(status) == 0;
    return out;
}

static struct outcome Run(const char *root, enum op op, const char *name, unsigned id)
{
    return RunEx(root, op, name, id, 0, 0);
}

static struct outcome RunUnpriv(const char *root, enum op op, const char *name, unsigned id)
{
    return RunEx(root, op, name, id, 0, 1);
}

static struct outcome RunWithErrno(const char *root, enum op op, const char *name, unsigned id, int init_errno)
{
    return RunEx(root, op, name, id, init_errno, 0);
}

static struct outcome RunUnprivWithErrno(const char *root, enum op op, const char *name, unsigned id, int init_errno)
{
    return RunEx(root, op, name, id, init_errno, 1);
}

static void LogDiagIfAny(const char *test, const struct outcome *o)
{
    if (o->diag[0] != '\0') {
        t_error("[%s] detail: %s\n", test, o->diag);
    }
}

static int Prepare(const char *test, const struct outcome *o)
{
    if (!o->ran) {
        char ctx[160];
        char wait_buf[48];

        FormatOutcomeCtx(o, ctx, sizeof ctx);
        if (WIFEXITED(o->wait_status)) {
            (void)snprintf(wait_buf, sizeof wait_buf, "exit=%d", WEXITSTATUS(o->wait_status));
        } else if (WIFSIGNALED(o->wait_status)) {
            (void)snprintf(wait_buf, sizeof wait_buf, "sig=%d", WTERMSIG(o->wait_status));
        } else {
            (void)snprintf(wait_buf, sizeof wait_buf, "raw=0x%x", (unsigned)o->wait_status);
        }
        t_error("[%s] sandbox child did not run (%s, got=%lu/%lu, %s, env_err=%d(%s))\n",
            test, ctx, (unsigned long)o->pipe_got, (unsigned long)sizeof *o,
            wait_buf, o->env_err, strerror(o->env_err));
        LogDiagIfAny(test, o);
        return 0;
    }
    if (o->env == 0) {
        if (!g_env_unsupported) {
            char ctx[160];
            FormatOutcomeCtx(o, ctx, sizeof ctx);
            (void)printf("[%s] skip (chroot unsupported): %s diag=%s errno=%d(%s)\n",
                test, ctx, o->diag[0] != '\0' ? o->diag : "-", o->env_err, strerror(o->env_err));
            (void)fflush(stdout);
        }
        g_env_unsupported = 1;
        return 0;
    }
    if (o->env < 0) {
        if (!g_priv_drop_unsupported) {
            char ctx[160];
            FormatOutcomeCtx(o, ctx, sizeof ctx);
            (void)printf("[%s] skip (unpriv EACCES unsupported): %s diag=%s errno=%d(%s)\n",
                test, ctx, o->diag[0] != '\0' ? o->diag : "-", o->env_err, strerror(o->env_err));
            (void)fflush(stdout);
        }
        g_priv_drop_unsupported = 1;
        return 0;
    }
    return 1;
}

static void CheckUser(const char *test, const struct outcome *o, unsigned uid, const char *name)
{
    char ctx[160];

    if (!o->found) {
        FormatOutcomeCtx(o, ctx, sizeof ctx);
        t_error("[%s] expected user %s(uid=%u), got none (%s) [rc=%d err=%d(%s)]\n",
            test, name, uid, ctx, o->rc, o->err, strerror(o->err));
        return;
    }
    if (o->id != uid) {
        FormatOutcomeCtx(o, ctx, sizeof ctx);
        t_error("[%s] expected uid %u, got %u (%s) [name=%s err=%d(%s)]\n",
            test, uid, o->id, ctx, o->name, o->err, strerror(o->err));
    }
    if (strcmp(o->name, name)) {
        FormatOutcomeCtx(o, ctx, sizeof ctx);
        t_error("[%s] expected name %s, got %s (%s) [id=%u err=%d(%s)]\n",
            test, name, o->name, ctx, o->id, o->err, strerror(o->err));
    }
}

static void CheckGroup(const char *test, const struct outcome *o, unsigned gid, const char *name)
{
    char ctx[160];

    if (!o->found) {
        FormatOutcomeCtx(o, ctx, sizeof ctx);
        t_error("[%s] expected group %s(gid=%u), got none (%s) [rc=%d err=%d(%s)]\n",
            test, name, gid, ctx, o->rc, o->err, strerror(o->err));
        return;
    }
    if (o->id != gid) {
        FormatOutcomeCtx(o, ctx, sizeof ctx);
        t_error("[%s] expected gid %u, got %u (%s) [name=%s err=%d(%s)]\n",
            test, gid, o->id, ctx, o->name, o->err, strerror(o->err));
    }
    if (strcmp(o->name, name)) {
        FormatOutcomeCtx(o, ctx, sizeof ctx);
        t_error("[%s] expected name %s, got %s (%s) [id=%u err=%d(%s)]\n",
            test, name, o->name, ctx, o->id, o->err, strerror(o->err));
    }
}

static void CheckMissing(const char *test, const struct outcome *o, int err)
{
    char ctx[160];

    if (o->found) {
        FormatOutcomeCtx(o, ctx, sizeof ctx);
        t_error("[%s] expected no entry, got id=%u name=%s (%s) [rc=%d err=%d(%s)]\n",
            test, o->id, o->name, ctx, o->rc, o->err, strerror(o->err));
    }
    if (o->err != err) {
        FormatOutcomeCtx(o, ctx, sizeof ctx);
        t_error("[%s] expected errno %d(%s), got %d(%s) (%s) [found=%d rc=%d]\n",
            test, err, strerror(err), o->err, strerror(o->err), ctx, o->found, o->rc);
    }
}

static void CheckRc(const char *test, const struct outcome *o, int rc)
{
    if (o->rc != rc) {
        char ctx[160];
        FormatOutcomeCtx(o, ctx, sizeof ctx);
        t_error("[%s] expected rc %d, got %d (%s) [found=%d count=%d err=%d(%s)]\n",
            test, rc, o->rc, ctx, o->found, o->count, o->err, strerror(o->err));
    }
}

static void CheckErr(const char *test, const struct outcome *o, int err)
{
    if (o->err != err) {
        char ctx[160];
        FormatOutcomeCtx(o, ctx, sizeof ctx);
        t_error("[%s] expected errno %d(%s), got %d(%s) (%s) [found=%d rc=%d count=%d]\n",
            test, err, strerror(err), o->err, strerror(o->err), ctx, o->found, o->rc, o->count);
    }
}

static void CheckCount(const char *test, const struct outcome *o, int count)
{
    if (o->count != count) {
        char ctx[160];
        FormatOutcomeCtx(o, ctx, sizeof ctx);
        t_error("[%s] expected %d entries, got %d (%s) [rc=%d err=%d(%s)]\n",
            test, count, o->count, ctx, o->rc, o->err, strerror(o->err));
        LogDiagIfAny(test, o);
    }
}

static void CheckList(const char *test, const struct outcome *o, int rc, int ngroups, int g0, int g1)
{
    char ctx[160];

    if (o->rc != rc) {
        FormatOutcomeCtx(o, ctx, sizeof ctx);
        t_error("[%s] expected rc %d, got %d (%s) [ngroups=%d err=%d(%s)]\n",
            test, rc, o->rc, ctx, o->ngroups, o->err, strerror(o->err));
    }
    if (o->ngroups != ngroups) {
        FormatOutcomeCtx(o, ctx, sizeof ctx);
        t_error("[%s] expected ngroups %d, got %d (%s) [rc=%d g0=%d g1=%d err=%d(%s)]\n",
            test, ngroups, o->ngroups, ctx, o->rc, o->groups[0], o->groups[1],
            o->err, strerror(o->err));
    }
    if (ngroups >= 1 && o->groups[0] != g0) {
        FormatOutcomeCtx(o, ctx, sizeof ctx);
        t_error("[%s] expected groups[0] %d, got %d (%s) [rc=%d ngroups=%d err=%d(%s)]\n",
            test, g0, o->groups[0], ctx, o->rc, o->ngroups, o->err, strerror(o->err));
    }
    if (ngroups >= 2 && o->groups[1] != g1) {
        FormatOutcomeCtx(o, ctx, sizeof ctx);
        t_error("[%s] expected groups[1] %d, got %d (%s) [rc=%d ngroups=%d err=%d(%s)]\n",
            test, g1, o->groups[1], ctx, o->rc, o->ngroups, o->err, strerror(o->err));
    }
}

#define MAKE_SANDBOX(test, fixture)                                          \
    char root[64];                                                           \
    if (SandboxCreate(root, sizeof root, (fixture))) {                       \
        t_error("[%s] failed to create sandbox (%s)\n",                      \
            (test), FixtureName(fixture));                                   \
        return;                                                              \
    }

#endif
