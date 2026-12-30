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

#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <semaphore.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "test.h"

/* Unlink the name but keep the mapping alive for this slot. */
static sem_t *open_slot(const char *name)
{
    sem_t *sem = sem_open(name, O_CREAT | O_EXCL, 0600, 1U);
    if (sem == SEM_FAILED) {
        t_error("sem_open: %s\n", strerror(errno));
        return SEM_FAILED;
    }
    sem_t *again = sem_open(name, 0);
    if (again != sem) {
        t_error("reopen did not reuse the mapping\n");
    }
    if (again != SEM_FAILED && sem_close(again)) {
        t_error("close second reference: %s\n", strerror(errno));
    }
    if (sem_unlink(name)) {
        t_error("sem_unlink: %s\n", strerror(errno));
    }
    return sem;
}

/**
 * @tc.name:      sem_nsems_max
 * @tc.desc:      Verify EMFILE at SEM_NSEMS_MAX and slot reuse after sem_close.
 * @tc.level:     Level 1
 */
int main(void)
{
    char name[64];
    sem_t *slots[SEM_NSEMS_MAX];
    int count = 0;
    int len = snprintf(name, sizeof name, "/sem-usage-%d", (int)getpid());
    if (len < 0 || (size_t)len >= sizeof name) {
        t_error("snprintf failed or truncated the semaphore name (returned %d)\n", len);
        return t_status;
    }

    /* Refill the table to cross the reporting threshold a second time. */
    for (int pass = 0; pass < 2 && !t_status; pass++) {
        while (count < SEM_NSEMS_MAX - 1 && !t_status) {
            sem_t *sem = open_slot(name);
            if (sem == SEM_FAILED) {
                break;
            }
            slots[count++] = sem;
        }
        if (t_status) {
            break;
        }
        /* Reopening a semaphore requires a spare slot. */
        sem_t *last = sem_open(name, O_CREAT | O_EXCL, 0600, 1U);
        if (last == SEM_FAILED) {
            t_error("last slot: %s\n", strerror(errno));
            break;
        }
        slots[count++] = last;
        if (sem_unlink(name)) {
            t_error("sem_unlink: %s\n", strerror(errno));
        }
        errno = 0;
        sem_t *extra = sem_open(name, 0);
        if (extra != SEM_FAILED || errno != EMFILE) {
            t_error("expected EMFILE at full capacity, got %d\n", errno);
        }
        if (extra != SEM_FAILED) {
            sem_close(extra);
        }
        while (count > SEM_NSEMS_MAX / 2) {
            if (sem_close(slots[--count])) {
                t_error("release slot: %s\n", strerror(errno));
            }
        }
    }
    while (count) {
        if (sem_close(slots[--count])) {
            t_error("sem_close: %s\n", strerror(errno));
        }
    }
    return t_status;
}
