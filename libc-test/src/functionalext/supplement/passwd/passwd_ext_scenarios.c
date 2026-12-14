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

#include "passwd_ext_test_common.h"
#include <dlfcn.h>
#include <pthread.h>
#include <sys/socket.h>

#ifdef MUSL_EXTERNAL_FUNCTION
static const bool kExtended = true;
#else
static const bool kExtended = false;
#endif

/* Duplicate keys deliberately have different payloads in the two files. */
static const char *const users[] = {
    "base:x:1101:4101:Primary:/home/base:/bin/sh",
    "same:x:1102:4102:Original:/home/original:/bin/sh",
    "extra:x:2101:5101:Extra:/home/extra:/bin/sh",
    "middle:x:2102:5102:Middle:/home/middle:/bin/ash",
    "same:!:1102:5103:Duplicate:/home/duplicate:/bin/ash",
};
static const char *const groups[] = {
    "staff:x:2100:alice,bob",
    "other:x:2200:carol",
    "shared:x:2300:dan,erin",
    "shared:!:2300:bob,frank",
    "extra:x:2400:grace",
};
static const char badRows[] = "bad line\nonly:two\nbad:x:no-number\n";

/* These helpers run only after the child has entered a fresh chroot. */
static void Fail(const char *check, int line, int err)
{
    t_error("line %d: %s (errno=%d)\n", line, check, err);
    _exit(1);
}

#define REQUIRE(expr) do { if (!(expr)) Fail(#expr, __LINE__, errno); } while (0)

static void WriteRows(const char *file, const char *const *rows, int count, bool mixed)
{
    char data[1024] = {0};
    size_t used = 0;
    for (int i = 0; i < count; i++) {
        int n = snprintf(data + used, sizeof data - used, "%s%s\n", mixed ? badRows : "", rows[i]);
        REQUIRE(n > 0 && (size_t)n < sizeof data - used);
        used += n;
    }
    REQUIRE(WriteFile("", file, data) == 0);
}

static void BothFiles(void)
{
    WriteRows("passwd", users, 2, false);
    WriteRows("passwd_ext", users + 2, 3, false);
    WriteRows("group", groups, 3, false);
    WriteRows("group_ext", groups + 3, 2, false);
}

static void CheckPasswd(const struct passwd *p, const char *expected, int err)
{
    int actual = errno;
    char row[256];
    REQUIRE(actual == err);
    if (!expected) {
        REQUIRE(p == NULL);
        return;
    }
    REQUIRE(p && p->pw_name && p->pw_passwd && p->pw_gecos && p->pw_dir && p->pw_shell);
    int len = snprintf(row, sizeof row, "%s:%s:%u:%u:%s:%s:%s", p->pw_name, p->pw_passwd,
        (unsigned)p->pw_uid, (unsigned)p->pw_gid, p->pw_gecos, p->pw_dir, p->pw_shell);
    REQUIRE(len > 0 && (size_t)len < sizeof row);
    if (strcmp(row, expected)) {
        t_error("passwd: expected <%s>, got <%s>\n", expected, row);
        _exit(1);
    }
}

static void CheckGroupRow(const struct group *g, const char *expected, int err)
{
    int actual = errno;
    char row[256];
    REQUIRE(actual == err);
    if (!expected) {
        REQUIRE(g == NULL);
        return;
    }
    REQUIRE(g && g->gr_name && g->gr_passwd && g->gr_mem && g->gr_mem[0]);
    const char *second = g->gr_mem[1];
    REQUIRE((second != NULL) == (strchr(expected, ',') != NULL));
    REQUIRE(!second || !g->gr_mem[2]);
    int len = snprintf(row, sizeof row, "%s:%s:%u:%s%s%s", g->gr_name, g->gr_passwd,
        (unsigned)g->gr_gid, g->gr_mem[0], second ? "," : "", second ? second : "");
    REQUIRE(len > 0 && (size_t)len < sizeof row);
    if (strcmp(row, expected)) {
        t_error("group: expected <%s>, got <%s>\n", expected, row);
        _exit(1);
    }
}

static void CheckMembership(const char *user, gid_t extra)
{
    gid_t list[8];
    int count = 8;
    int expected = extra ? 2 : 1;
    int rc = getgrouplist(user, BASE_GID, list, &count);
    REQUIRE(rc == expected && count == expected);
    REQUIRE(list[0] == BASE_GID && (!extra || list[1] == extra));
}

/* TC-US1-001..003,010,011 and TC-US2-007,008,013,014,019,028,032. */
static void QueryOrder(void)
{
    BothFiles();
    for (int i = 0; i < 2; i++) {
        errno = 42;
        CheckPasswd(getpwuid(1102), users[1], 42);
        errno = 42;
        CheckPasswd(getpwnam("same"), users[1], 42);
        errno = 42;
        CheckGroupRow(getgrgid(2300), groups[2], 42);
        errno = 42;
        CheckGroupRow(getgrnam("shared"), groups[2], 42);
        CheckMembership("bob", 2100);
        CheckMembership("grace", kExtended ? 2400 : 0);
        CheckMembership("absent", 0);
    }
    const gid_t order[] = {2100, 2400, 2400, 2100};
    for (size_t i = 0; i < sizeof order / sizeof order[0]; i++) {
        errno = 0;
        const char *row = order[i] == 2100 ? groups[0] : (kExtended ? groups[4] : NULL);
        CheckGroupRow(getgrgid(order[i]), row, 0);
    }
    errno = 0;
    CheckGroupRow(getgrnam(""), NULL, 0);
    errno = 0;
    CheckGroupRow(getgrgid((gid_t)-2), NULL, 0);
    errno = 0;
    CheckGroupRow(getgrnam("staff"), groups[0], 0);
    errno = 0;
    CheckPasswd(getpwuid(9999), NULL, 0);
    errno = 0;
    CheckGroupRow(getgrgid(9999), NULL, 0);
}

/* TC-US1-004..010,017 and TC-US2-001..007,022. */
static void FallbackQueries(int primaryError)
{
    int expected = !kExtended && primaryError ? primaryError : EAGAIN;
    for (int i = 0; i < 2; i++) {
        errno = EAGAIN;
        CheckPasswd(getpwuid(2101), kExtended ? users[2] : NULL, expected);
        errno = EAGAIN;
        CheckPasswd(getpwnam("extra"), kExtended ? users[2] : NULL, expected);
        errno = EAGAIN;
        CheckPasswd(getpwnam("middle"), kExtended ? users[3] : NULL, expected);
        errno = EAGAIN;
        CheckGroupRow(getgrgid(2300), kExtended ? groups[3] : NULL, expected);
        errno = EAGAIN;
        CheckGroupRow(getgrnam("shared"), kExtended ? groups[3] : NULL, expected);
        errno = EAGAIN;
        CheckGroupRow(getgrnam("extra"), kExtended ? groups[4] : NULL, expected);
    }
    for (int initial = 0; initial <= 1; initial++) {
        int sentinel = initial ? ENOTDIR : 0;
        int miss = primaryError ? primaryError : sentinel;
        errno = sentinel;
        CheckPasswd(getpwnam("absent"), NULL, miss);
        errno = sentinel;
        CheckGroupRow(getgrgid(9999), NULL, miss);
        errno = sentinel;
        CheckGroupRow(getgrnam("absent"), NULL, miss);
    }
}

static void FallbackMatrix(void)
{
    WriteRows("passwd_ext", users + 2, 3, false);
    WriteRows("group_ext", groups + 3, 2, false);
    FallbackQueries(ENOENT);
    REQUIRE(MakeSymlink("", "passwd", "passwd") == 0);
    REQUIRE(MakeSymlink("", "group", "group") == 0);
    FallbackQueries(ELOOP);
    REQUIRE(unlink("/etc/passwd") == 0 && unlink("/etc/group") == 0);
    WriteRows("passwd", users, 0, false);
    WriteRows("group", groups, 0, false);
    FallbackQueries(0);
    REQUIRE(WriteFile("", "passwd", badRows) == 0);
    REQUIRE(WriteFile("", "group", badRows) == 0);
    FallbackQueries(0);
    WriteRows("passwd", users, 2, false);
    WriteRows("group", groups, 2, false);
    FallbackQueries(0);
}

static void PermissionDenied(void)
{
    struct outcome out = {0};
    WriteRows("passwd_ext", users + 2, 3, false);
    WriteRows("group_ext", groups + 3, 2, false);
    REQUIRE(WriteFileMode("", "passwd", kPasswdFile, 0000) == 0);
    REQUIRE(WriteFileMode("", "group", kGroupFile, 0000) == 0);
    int fd = open("/.eacces_probe", O_WRONLY | O_CREAT | O_EXCL, 0000);
    REQUIRE(fd >= 0 && close(fd) == 0);
    if (DropPrivilegesForEacces(&out)) {
        t_error("cannot verify EACCES: %s\n", out.diag);
        _exit(77);
    }
    FallbackQueries(EACCES);
}

/* TC-US1-020 and TC-US2-023,028,031. Keep all transitions in one process. */
static void QueryTransitions(void)
{
    errno = EAGAIN;
    CheckPasswd(getpwuid(1102), NULL, ENOENT);
    errno = EAGAIN;
    CheckGroupRow(getgrgid(2100), NULL, ENOENT);
    const char *const unrelated[] = {users[0], users[2]};
    WriteRows("passwd", unrelated, 2, false);
    REQUIRE(chdir("/etc/passwd") == -1 && errno == ENOTDIR);
    CheckPasswd(getpwuid(1102), NULL, ENOTDIR);
    errno = 0;
    CheckPasswd(getpwuid(1102), NULL, 0);
    WriteRows("passwd", users + 1, 1, false);
    errno = 0;
    CheckPasswd(getpwuid(1102), users[1], 0);
    REQUIRE(unlink("/etc/passwd") == 0);
    errno = EAGAIN;
    CheckPasswd(getpwuid(1102), NULL, ENOENT);
    errno = 0;
    CheckGroupRow(getgrgid(2100), NULL, ENOENT);
    CheckGroupRow(getgrnam("staff"), NULL, ENOENT);
    WriteRows("group", groups, 1, false);
    errno = 0;
    CheckGroupRow(getgrgid(2100), groups[0], 0);
    CheckGroupRow(getgrnam("staff"), groups[0], 0);
    WriteRows("group", groups + 1, 2, false);
    const int sentinels[] = {0x5a5a, 42};
    for (int i = 0; i < 2; i++) {
        errno = sentinels[i];
        CheckGroupRow(getgrgid(2100), NULL, sentinels[i]);
        errno = sentinels[i];
        CheckGroupRow(getgrnam("staff"), NULL, sentinels[i]);
    }
}

static void ReadUsers(const char *const *rows, int n, bool reentrant, int sentinel)
{
    struct passwd p;
    char buf[4096];
    for (int i = 0; i <= n; i++) {
        const char *expected = i < n ? rows[i] : NULL;
        errno = sentinel;
        if (reentrant) {
            struct passwd *result = expected ? NULL : &p;
            int rc = getpwent_r(&p, buf, sizeof buf, &result);
            REQUIRE(rc == (expected ? 0 : ENOENT));
            REQUIRE(result == (expected ? &p : NULL));
            CheckPasswd(result, expected, expected ? sentinel : ENOENT);
        } else {
            CheckPasswd(getpwent(), expected, sentinel);
        }
    }
}

static void ReadGroups(const char *const *rows, int n, bool reentrant, int sentinel)
{
    struct group g;
    char buf[4096];
    for (int i = 0; i <= n; i++) {
        const char *expected = i < n ? rows[i] : NULL;
        errno = sentinel;
        if (reentrant) {
            struct group *result = expected ? NULL : &g;
            int rc = getgrent_r(&g, buf, sizeof buf, &result);
            REQUIRE(rc == (expected ? 0 : ENOENT));
            REQUIRE(result == (expected ? &g : NULL));
            CheckGroupRow(result, expected, expected ? sentinel : ENOENT);
        } else {
            CheckGroupRow(getgrent(), expected, sentinel);
        }
    }
}

/* TC-US1-022,026, TC-US2-009,010,026,027 and TC-ADD-001. */
static void Enumeration(void)
{
    BothFiles();
    for (int round = 0; round < 2; round++) {
        setpwent();
        ReadUsers(users, kExtended ? 5 : 2, false, 0);
        endpwent();
    }
    setpwent();
    ReadUsers(users, kExtended ? 5 : 2, true, 0);
    endpwent();
    setgrent();
    ReadGroups(groups, kExtended ? 5 : 3, false, 0);
    endgrent();
    WriteRows("group", groups, 2, false);
    WriteRows("group_ext", groups + 2, 3, false);
    for (int round = 0; round < 3; round++) {
        setgrent();
        ReadGroups(groups, kExtended ? 5 : 2, round == 1, 0);
        endgrent();
    }

    /* Move into the second file, then rewind before EOF. */
    int partial = kExtended ? 3 : 1;
    const char *const unique[] = {users[0], users[1], users[2], users[3],
        "last:x:2103:5103:Last:/home/last:/bin/sh"};
    WriteRows("passwd_ext", unique + 2, 3, false);
    setpwent();
    for (int i = 0; i < partial; i++) {
        errno = 0;
        CheckPasswd(getpwent(), users[i], 0);
    }
    setpwent();
    ReadUsers(unique, kExtended ? 5 : 2, false, 0);
    endpwent();
    errno = 0;
    CheckPasswd(getpwent(), users[0], 0);
    endpwent();

    const char *const seq[] = {groups[0], groups[1], groups[3], groups[4]};
    WriteRows("group_ext", seq + 2, 2, false);
    setgrent();
    for (int i = 0; i < partial; i++) {
        errno = 0;
        CheckGroupRow(getgrent(), seq[i], 0);
    }
    for (int round = 0; round < 2; round++) {
        setgrent();
        ReadGroups(seq, kExtended ? 4 : 2, false, 0);
        endgrent();
    }
    setgrent();
    ReadGroups(seq, kExtended ? 4 : 2, true, 0);
    endgrent();
    WriteRows("group", seq, 2, true);
    WriteRows("group_ext", seq + 2, 2, true);
    setgrent();
    ReadGroups(seq, kExtended ? 4 : 2, false, 0);
    endgrent();
}

/* TC-US1-023..025,027,028 and TC-US2-011,012,015. */
static void EnumerationEdges(void)
{
    WriteRows("passwd_ext", users + 2, 2, false);
    WriteRows("group_ext", groups + 3, 2, false);
    const char *const contents[] = {NULL, "", badRows};
    for (int i = 0; i < 3; i++) {
        if (contents[i]) {
            REQUIRE(WriteFile("", "passwd", contents[i]) == 0);
            REQUIRE(WriteFile("", "group", contents[i]) == 0);
        }
        int err = !kExtended && !contents[i] ? ENOENT : 0;
        setpwent();
        ReadUsers(users + 2, kExtended ? 2 : 0, false, err);
        endpwent();
        setgrent();
        ReadGroups(groups + 3, kExtended ? 2 : 0, false, err);
        endgrent();
    }
    WriteRows("passwd", users, 2, false);
    WriteRows("group", groups, 2, false);
    REQUIRE(unlink("/etc/passwd_ext") == 0 && unlink("/etc/group_ext") == 0);
    for (int i = 0; i < 2; i++) {
        if (i) {
            WriteRows("passwd_ext", users, 0, false);
            WriteRows("group_ext", groups, 0, false);
        }
        setpwent();
        ReadUsers(users, 2, false, ENOTDIR);
        endpwent();
        setgrent();
        ReadGroups(groups, 2, false, 42);
        endgrent();
    }
    REQUIRE(unlink("/etc/passwd") == 0 && unlink("/etc/group") == 0);
    for (int i = 1; i < 3; i++) {
        REQUIRE(WriteFile("", "passwd_ext", contents[i]) == 0);
        REQUIRE(WriteFile("", "group_ext", contents[i]) == 0);
        errno = ENOTDIR;
        CheckPasswd(getpwuid(2101), NULL, ENOENT);
        errno = ENOTDIR;
        CheckPasswd(getpwnam("middle"), NULL, ENOENT);
        errno = 0;
        CheckGroupRow(getgrgid(2300), NULL, ENOENT);
        errno = 0;
        CheckGroupRow(getgrnam("extra"), NULL, ENOENT);
        setgrent();
        errno = 0;
        CheckGroupRow(getgrent(), NULL, ENOENT);
        endgrent();
        CheckMembership("grace", 0);
        errno = 0;
        CheckGroupRow(getgrnam("extra"), NULL, ENOENT);
    }
}

static pthread_barrier_t phase;
static int peer;

static void NextPhase(void)
{
    int rc = pthread_barrier_wait(&phase);
    REQUIRE(rc == 0 || rc == PTHREAD_BARRIER_SERIAL_THREAD);
}

/* Non-reentrant calls share result storage. Consume each result before
 * allowing another thread to call the same family (TC-US1-021, US2-029). */
static void *QueryWorker(void *arg)
{
    int id = *(int *)arg;
    int sentinel = id ? 42 + id : ENOTDIR;
    for (int round = 0; round < 3; round++) {
        errno = sentinel;
        NextPhase();
        if (id == 0) {
            REQUIRE(write(peer, &round, sizeof round) == sizeof round);
            errno = sentinel;
            CheckPasswd(getpwuid(1102), NULL, sentinel);
            errno = 42;
            CheckGroupRow(getgrgid(9999), NULL, 42);
        }
        NextPhase();
        if (id == 1) {
            REQUIRE(errno == sentinel);
            CheckGroupRow(getgrgid(2100), groups[0], sentinel);
            int ack;
            REQUIRE(read(peer, &ack, sizeof ack) == sizeof ack && ack == round);
            WriteRows("passwd", users + 1, 1, false);
            errno = sentinel;
            CheckPasswd(getpwuid(1102), users[1], sentinel);
            REQUIRE(unlink("/etc/passwd") == 0 && unlink("/etc/group") == 0);
            REQUIRE(unlink("/etc/group_ext") == 0);
        }
        NextPhase();
        if (id == 2) {
            REQUIRE(errno == sentinel);
            CheckPasswd(getpwnam("absent"), NULL, ENOENT);
            errno = sentinel;
            CheckGroupRow(getgrgid(2100), NULL, ENOENT);
        }
        NextPhase();
        if (id == 0) {
            REQUIRE(errno == 42);
            WriteRows("passwd", users, 1, false);
            WriteRows("group", groups, 1, false);
            WriteRows("group_ext", groups + 4, 1, false);
        }
        NextPhase();

        /* During concurrent lookups each thread owns its result buffer. */
        struct group g;
        struct group *res = id ? NULL : &g;
        char buf[512];
        errno = sentinel;
        int rc = getgrgid_r(id ? 2100 : 9999, &g, buf, sizeof buf, &res);
        REQUIRE(rc == 0 && res == (id ? &g : NULL));
        CheckGroupRow(res, id ? groups[0] : NULL, sentinel);
    }
    return NULL;
}

/* TC-US1-026 and TC-US2-030: one cursor per database, independent
 * result buffers. Give thread 0 one turn and thread 1 two turns. */
static void *CursorWorker(void *arg)
{
    int id = *(int *)arg;
    struct passwd p;
    struct group g;
    char pbuf[512], gbuf[512];
    int userCount = kExtended ? 5 : 2;
    int groupCount = kExtended ? 4 : 2;
    for (int i = 0; i < userCount + 3; i++) {
        if (id == (i % 3 != 0)) {
            struct passwd *pr = i < userCount ? NULL : &p;
            struct group *gr = i < groupCount ? NULL : &g;
            errno = 0;
            int rc = getpwent_r(&p, pbuf, sizeof pbuf, &pr);
            REQUIRE(rc == (i < userCount ? 0 : ENOENT));
            REQUIRE(pr == (i < userCount ? &p : NULL));
            CheckPasswd(pr, i < userCount ? users[i] : NULL, rc);
            errno = 0;
            rc = getgrent_r(&g, gbuf, sizeof gbuf, &gr);
            REQUIRE(rc == (i < groupCount ? 0 : ENOENT));
            REQUIRE(gr == (i < groupCount ? &g : NULL));
            CheckGroupRow(gr, i < groupCount ? groups[i] : NULL, rc);
        }
        NextPhase();
    }
    return NULL;
}

static void RunThreads(void *(*worker)(void *), int count)
{
    pthread_t threads[3];
    int ids[] = {0, 1, 2};
    REQUIRE(pthread_barrier_init(&phase, NULL, count) == 0);
    for (int i = 0; i < count; i++) {
        REQUIRE(pthread_create(&threads[i], NULL, worker, &ids[i]) == 0);
    }
    for (int i = 0; i < count; i++) {
        REQUIRE(pthread_join(threads[i], NULL) == 0);
    }
    REQUIRE(pthread_barrier_destroy(&phase) == 0);
}

static void Threads(void)
{
    WriteRows("passwd", users, 1, false);
    WriteRows("group", groups, 1, false);
    WriteRows("group_ext", groups + 4, 1, false);
    /* The second process sees neither group file, regardless of the
     * transitions made by the workers. Synchronize each round with it. */
    int pair[2];
    REQUIRE(socketpair(AF_UNIX, SOCK_DGRAM, 0, pair) == 0);
    pid_t missing = fork();
    REQUIRE(missing >= 0);
    if (!missing) {
        alarm(30);
        REQUIRE(close(pair[0]) == 0);
        REQUIRE(chroot("/etc") == 0 && chdir("/") == 0);
        for (int i = 0; i < 3; i++) {
            int request;
            REQUIRE(read(pair[1], &request, sizeof request) == sizeof request && request == i);
            errno = 42;
            CheckGroupRow(getgrgid(2100), NULL, ENOENT);
            REQUIRE(write(pair[1], &i, sizeof i) == sizeof i);
        }
        _exit(0);
    }
    REQUIRE(close(pair[1]) == 0);
    peer = pair[0];
    RunThreads(QueryWorker, 3);
    REQUIRE(close(peer) == 0);
    int status;
    REQUIRE(waitpid(missing, &status, 0) == missing);
    REQUIRE(WIFEXITED(status) && WEXITSTATUS(status) == 0);
    BothFiles();
    WriteRows("group", groups, 2, false);
    WriteRows("group_ext", groups + 2, 2, false);
    setpwent();
    setgrent();
    RunThreads(CursorWorker, 2);
    endgrent();
    endpwent();
}

/* Only trace the call between the markers, excluding loader and fixture I/O. */
static void Trace(const char *name)
{
    BothFiles();
    if (!strcmp(name, "empty")) {
        REQUIRE(unlink("/etc/group") == 0);
        REQUIRE(WriteFile("", "group_ext", "") == 0);
    } else if (!strcmp(name, "invalid")) {
        WriteRows("group", groups, 2, false);
        REQUIRE(WriteFile("", "group_ext", badRows) == 0);
    } else if (!strcmp(name, "badpwuid") || !strcmp(name, "badpwnam")) {
        REQUIRE(unlink("/etc/passwd") == 0);
        REQUIRE(WriteFile("", "passwd_ext", badRows) == 0);
    } else if (!strcmp(name, "pwempty")) {
        REQUIRE(WriteFile("", "passwd_ext", "") == 0);
    }
    REQUIRE(write(1, "PW_BEGIN\n", 9) == 9);
    errno = 0;
    if (!strcmp(name, "getpwuid")) {
        CheckPasswd(getpwuid(1102), users[1], 0);
    } else if (!strcmp(name, "getpwnam")) {
        CheckPasswd(getpwnam("same"), users[1], 0);
    } else if (!strcmp(name, "getgrgid")) {
        CheckGroupRow(getgrgid(2300), groups[2], 0);
    } else if (!strcmp(name, "getgrnam")) {
        CheckGroupRow(getgrnam("shared"), groups[2], 0);
    } else if (!strcmp(name, "getgrouplist")) {
        CheckMembership("bob", 2100);
    } else if (!strcmp(name, "miss") || !strcmp(name, "pwdisabled")) {
        CheckPasswd(getpwnam("middle"), kExtended ? users[3] : NULL, 0);
    } else if (!strcmp(name, "grdisabled")) {
        CheckGroupRow(getgrnam("extra"), NULL, 0);
    } else if (!strcmp(name, "badpwuid") || !strcmp(name, "badpwnam")) {
        errno = ENOTDIR;
        CheckPasswd(!strcmp(name, "badpwuid") ? getpwuid(2101) : getpwnam("middle"), NULL, ENOENT);
    } else if (!strcmp(name, "pwempty")) {
        setpwent();
        ReadUsers(users, 2, false, ENOTDIR);
        endpwent();
    } else if (!strcmp(name, "empty") || !strcmp(name, "invalid")) {
        setgrent();
        if (!strcmp(name, "empty")) {
            CheckGroupRow(getgrent(), NULL, ENOENT);
        } else {
            ReadGroups(groups, 2, false, 0);
        }
        endgrent();
    } else {
        Fail("unknown trace case", __LINE__, EINVAL);
    }
    REQUIRE(write(1, "PW_END\n", 7) == 7);
}

/* Dynamically linked probe for TC-US3-014,015. The baseline executable
 * can exercise the new runtime without inheriting its build flags. */
static void CheckAbi(bool checkFallback)
{
    static const char *const symbols[] = {
        "getpwuid", "getpwnam", "setpwent", "getpwent", "endpwent", "getpwent_r",
        "getgrgid", "getgrnam", "setgrent", "getgrent", "endgrent", "getgrent_r", "getgrouplist",
    };
    for (size_t i = 0; i < sizeof symbols / sizeof symbols[0]; i++) {
        if (!dlsym(RTLD_DEFAULT, symbols[i])) {
            t_error("missing symbol %s\n", symbols[i]);
            _exit(1);
        }
        printf("dlsym %s PASS\n", symbols[i]);
    }
    WriteRows("passwd", users, 2, false);
    WriteRows("group", groups, 2, false);
    errno = 0;
    CheckPasswd(getpwuid(1101), users[0], 0);
    errno = 0;
    CheckPasswd(getpwnam("base"), users[0], 0);
    errno = 0;
    CheckGroupRow(getgrgid(2100), groups[0], 0);
    errno = 0;
    CheckGroupRow(getgrnam("staff"), groups[0], 0);
    CheckMembership("alice", 2100);
    for (int i = 0; i < 2; i++) {
        setpwent();
        ReadUsers(users, 2, i, 0);
        endpwent();
        setgrent();
        ReadGroups(groups, 2, i, 0);
        endgrent();
    }
    if (checkFallback) {
        REQUIRE(unlink("/etc/passwd") == 0);
        WriteRows("passwd_ext", users + 2, 1, false);
        errno = 0;
        CheckPasswd(getpwuid(2101), users[2], 0);
        errno = 0;
        CheckPasswd(getpwnam("extra"), users[2], 0);
    }
    REQUIRE(fflush(stdout) == 0);
}

static int RunScenario(const char *name, void (*scenario)(void), const char *trace)
{
    char root[64];
    if (SandboxCreate(root, sizeof root, FIX_NONE)) {
        return 1;
    }
    pid_t pid = fork();
    if (pid == 0) {
        t_status = 0;
        alarm(30);
        if (chroot(root)) {
            REQUIRE(errno == EPERM || errno == EACCES || errno == ENOSYS);
            fprintf(stderr, "%s: chroot failed: %s\n", name, strerror(errno));
            _exit(77);
        }
        REQUIRE(chdir("/") == 0);
        if (scenario) {
            scenario();
        } else if (trace) {
            Trace(trace);
        } else {
            CheckAbi(!strcmp(name, "--compat"));
        }
        _exit(t_status);
    }
    int status = 0;
    pid_t waited = -1;
    if (pid > 0) {
        do {
            waited = waitpid(pid, &status, 0);
        } while (waited == -1 && errno == EINTR);
    }
    int err = errno;
    SandboxDestroy(root);
    if (waited < 0) {
        t_error("%s: fork/waitpid failed: %s\n", name, strerror(err));
        return 1;
    }
    if (!WIFEXITED(status) || WEXITSTATUS(status)) {
        if (WIFEXITED(status) && WEXITSTATUS(status) == 77) {
            printf("SKIP %s (chroot or privilege drop unavailable)\n", name);
            return 77;
        }
        t_error("%s: child status %#x\n", name, status);
        return 1;
    }
    return 0;
}

int main(int argc, char **argv)
{
    static const struct {
        const char *name;
        void (*run)(void);
    } cases[] = {
        {"query_order", QueryOrder},
        {"fallback_matrix", FallbackMatrix},
        {"permission_denied", PermissionDenied},
        {"query_transitions", QueryTransitions},
        {"enumeration", Enumeration},
        {"enumeration_edges", EnumerationEdges},
        {"threads", Threads},
    };
    if (argc == 3 && !strcmp(argv[1], "--trace")) {
        return RunScenario(argv[2], NULL, argv[2]);
    }
    if (argc == 2 && (!strcmp(argv[1], "--abi") || !strcmp(argv[1], "--compat"))) {
        return RunScenario(argv[1], NULL, NULL);
    }
    bool strict = argc == 2 && !strcmp(argv[1], "--strict");
    if (argc != 1 && !strict) {
        t_error("usage: %s [--strict | --trace CASE | --abi | --compat]\n", argv[0]);
        return 1;
    }
    printf("musl_extended_function=%s\n", kExtended ? "true" : "false");
    int result = 0;
    for (size_t i = 0; i < sizeof cases / sizeof cases[0]; i++) {
        int rc = RunScenario(cases[i].name, cases[i].run, NULL);
        if (!rc) {
            printf("PASS %s\n", cases[i].name);
        }
        if (rc == 1 || (strict && rc == 77 && !result)) {
            result = rc;
        }
    }
    return result;
}
