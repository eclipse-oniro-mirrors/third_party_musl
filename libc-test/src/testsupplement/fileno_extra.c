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
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include "functionalext.h"

/**
 * @tc.name      : fileno_extra_0100
 * @tc.desc      : Verify fileno returns distinct descriptors for distinct files.
 * @tc.level     : Level 0
 */
void fileno_extra_0100(void)
{
    FILE *a = fopen("fileno_a.tmp", "w");
    FILE *b = fopen("fileno_b.tmp", "w");
    FILE *c = fopen("fileno_c.tmp", "w");
    FILE *d = fopen("fileno_d.tmp", "w");

    EXPECT_TRUE("fileno_extra_0100", fileno(a) >= 0);
    EXPECT_TRUE("fileno_extra_0100", fileno(b) >= 0);
    EXPECT_NE("fileno_extra_0100", fileno(a), fileno(b));
    EXPECT_NE("fileno_extra_0100", fileno(b), fileno(c));
    EXPECT_NE("fileno_extra_0100", fileno(c), fileno(d));
    EXPECT_NE("fileno_extra_0100", fileno(a), fileno(d));
    fclose(a);
    fclose(b);
    fclose(c);
    fclose(d);
    unlink("fileno_a.tmp");
    unlink("fileno_b.tmp");
    unlink("fileno_c.tmp");
    unlink("fileno_d.tmp");
}

/**
 * @tc.name      : fileno_extra_0200
 * @tc.desc      : Verify two handles on the same path get separate descriptors.
 * @tc.level     : Level 0
 */
void fileno_extra_0200(void)
{
    FILE *a = fopen("fileno_t.tmp", "w");
    FILE *b = fopen("fileno_t.tmp", "w");

    EXPECT_TRUE("fileno_extra_0200", fileno(a) >= 0);
    EXPECT_TRUE("fileno_extra_0200", fileno(b) >= 0);
    EXPECT_NE("fileno_extra_0200", fileno(a), fileno(b));
    fclose(a);
    fclose(b);
    unlink("fileno_t.tmp");
}

/**
 * @tc.name      : fileno_extra_0300
 * @tc.desc      : Verify the standard streams map to descriptors zero through two.
 * @tc.level     : Level 0
 */
void fileno_extra_0300(void)
{
    EXPECT_EQ("fileno_extra_0300", fileno(stdin), 0);
    EXPECT_EQ("fileno_extra_0300", fileno(stdout), 1);
    EXPECT_EQ("fileno_extra_0300", fileno(stderr), 2);
}

/**
 * @tc.name      : fileno_extra_0400
 * @tc.desc      : Verify fdopen hands back the exact descriptor it was given.
 * @tc.level     : Level 0
 */
void fileno_extra_0400(void)
{
    int fds[2];
    FILE *f;

    EXPECT_EQ("fileno_extra_0400", pipe(fds), 0);
    f = fdopen(fds[0], "r");
    EXPECT_TRUE("fileno_extra_0400", f != NULL);
    EXPECT_EQ("fileno_extra_0400", fileno(f), fds[0]);
    fclose(f);
    close(fds[1]);
}

/**
 * @tc.name      : fileno_extra_0500
 * @tc.desc      : Verify freopen keeps the handle attached to a valid descriptor.
 * @tc.level     : Level 1
 */
void fileno_extra_0500(void)
{
    FILE *f = fopen("fileno_t.tmp", "w");

    EXPECT_TRUE("fileno_extra_0500", f != NULL);
    f = freopen("fileno_t.tmp", "w+", f);
    EXPECT_TRUE("fileno_extra_0500", f != NULL);
    EXPECT_TRUE("fileno_extra_0500", fileno(f) >= 0);
    fclose(f);
    unlink("fileno_t.tmp");
}

/**
 * @tc.name      : fileno_extra_0600
 * @tc.desc      : Verify open_memstream has no descriptor and fileno reports EBADF.
 * @tc.level     : Level 1
 */
void fileno_extra_0600(void)
{
    char *buf = NULL;
    size_t len = 0;
    FILE *f = open_memstream(&buf, &len);

    EXPECT_TRUE("fileno_extra_0600", f != NULL);
    fprintf(f, "data");
    fflush(f);
    errno = 0;
    EXPECT_EQ("fileno_extra_0600", fileno(f), -1);
    EXPECT_EQ("fileno_extra_0600", errno, EBADF);
    fclose(f);
    free(buf);
}

/**
 * @tc.name      : fileno_extra_0700
 * @tc.desc      : Verify a duplicated descriptor is reported through the new handle.
 * @tc.level     : Level 1
 */
void fileno_extra_0700(void)
{
    FILE *f = fopen("fileno_t.tmp", "w");
    int dup_fd;
    FILE *g;

    EXPECT_TRUE("fileno_extra_0700", f != NULL);
    dup_fd = dup(fileno(f));
    EXPECT_TRUE("fileno_extra_0700", dup_fd >= 0);
    g = fdopen(dup_fd, "w");
    EXPECT_TRUE("fileno_extra_0700", g != NULL);
    EXPECT_EQ("fileno_extra_0700", fileno(g), dup_fd);
    fclose(f);
    fclose(g);
    unlink("fileno_t.tmp");
}

/**
 * @tc.name      : fileno_extra_0800
 * @tc.desc      : Verify eight concurrent streams receive eight distinct descriptors.
 * @tc.level     : Level 1
 */
void fileno_extra_0800(void)
{
    static const char *names[] = {"fileno_0.tmp", "fileno_1.tmp", "fileno_2.tmp",
        "fileno_3.tmp", "fileno_4.tmp", "fileno_5.tmp", "fileno_6.tmp", "fileno_7.tmp"};
    FILE *files[8];
    int i;
    int j;

    for (i = 0; i < 8; i++) {
        files[i] = fopen(names[i], "w");
        EXPECT_TRUE("fileno_extra_0800", files[i] != NULL);
        EXPECT_TRUE("fileno_extra_0800", fileno(files[i]) >= 0);
    }
    for (i = 0; i < 8; i++) {
        for (j = i + 1; j < 8; j++) {
            EXPECT_NE("fileno_extra_0800", fileno(files[i]), fileno(files[j]));
        }
    }
    for (i = 0; i < 8; i++) {
        fclose(files[i]);
        unlink(names[i]);
    }
}

/**
 * @tc.name      : fileno_extra_0900
 * @tc.desc      : Verify fileno returns the same descriptor on repeated calls.
 * @tc.level     : Level 0
 */
void fileno_extra_0900(void)
{
    FILE *f = fopen("fileno_t.tmp", "w");

    EXPECT_TRUE("fileno_extra_0900", f != NULL);
    EXPECT_EQ("fileno_extra_0900", fileno(f), fileno(f));
    fprintf(f, "x");
    EXPECT_EQ("fileno_extra_0900", fileno(f), fileno(f));
    fclose(f);
    unlink("fileno_t.tmp");
}

/**
 * @tc.name      : fileno_extra_1000
 * @tc.desc      : Verify fileno reports the descriptor of an explicitly opened file.
 * @tc.level     : Level 0
 */
void fileno_extra_1000(void)
{
    int fd = open("fileno_t.tmp", O_RDWR | O_CREAT | O_TRUNC, 0666);
    FILE *f;

    EXPECT_TRUE("fileno_extra_1000", fd >= 0);
    f = fdopen(fd, "w+");
    EXPECT_TRUE("fileno_extra_1000", f != NULL);
    EXPECT_EQ("fileno_extra_1000", fileno(f), fd);
    fclose(f);
    unlink("fileno_t.tmp");
}

int main(void)
{
    fileno_extra_0100();
    fileno_extra_0200();
    fileno_extra_0300();
    fileno_extra_0400();
    fileno_extra_0500();
    fileno_extra_0600();
    fileno_extra_0700();
    fileno_extra_0800();
    fileno_extra_0900();
    fileno_extra_1000();

    return t_status;
}
