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

#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <signal.h>
#include <time.h>
#include <sys/time.h>
#include "functionalext.h"

#define UALARM_TEST_USEC 500000
#define UALARM_TEST_USEC_LOW 400000

/**
 * @tc.name      : ualarm_0100
 * @tc.desc      : cancelling a pending alarm with zero returns zero
 * @tc.level     : Level 0
 */
void ualarm_0100(void)
{
    unsigned int ret = ualarm(0, 0);
    EXPECT_EQ("ualarm_0100", ret, 0);
}

/**
 * @tc.name      : ualarm_0200
 * @tc.desc      : arming the first alarm returns zero remaining time
 * @tc.level     : Level 0
 */
void ualarm_0200(void)
{
    (void)ualarm(0, 0);
    unsigned int ret = ualarm(UALARM_TEST_USEC, 0);
    EXPECT_EQ("ualarm_0200", ret, 0);
    (void)ualarm(0, 0);
}

/**
 * @tc.name      : ualarm_0300
 * @tc.desc      : cancelling reports the pending amount within tolerance
 * @tc.level     : Level 0
 */
void ualarm_0300(void)
{
    (void)ualarm(0, 0);
    (void)ualarm(UALARM_TEST_USEC, 0);
    unsigned int ret = ualarm(0, 0);
    EXPECT_GT("ualarm_0300", (int)ret, UALARM_TEST_USEC_LOW);
    EXPECT_TRUE("ualarm_0300", ret <= UALARM_TEST_USEC);
}

/**
 * @tc.name      : ualarm_0400
 * @tc.desc      : rearming reports remaining time of the previous alarm
 * @tc.level     : Level 1
 */
void ualarm_0400(void)
{
    (void)ualarm(0, 0);
    (void)ualarm(UALARM_TEST_USEC, 0);
    unsigned int ret = ualarm(300000, 0);
    EXPECT_GT("ualarm_0400", (int)ret, UALARM_TEST_USEC_LOW);
    EXPECT_TRUE("ualarm_0400", ret <= UALARM_TEST_USEC);
    (void)ualarm(0, 0);
}

/**
 * @tc.name      : ualarm_0500
 * @tc.desc      : a second cancel of an idle timer returns zero
 * @tc.level     : Level 0
 */
void ualarm_0500(void)
{
    (void)ualarm(0, 0);
    (void)ualarm(UALARM_TEST_USEC, 0);
    (void)ualarm(0, 0);
    unsigned int ret = ualarm(0, 0);
    EXPECT_EQ("ualarm_0500", ret, 0);
}

/**
 * @tc.name      : ualarm_0600
 * @tc.desc      : the return value decreases after short waiting slices
 * @tc.level     : Level 1
 */
void ualarm_0600(void)
{
    (void)ualarm(0, 0);
    (void)ualarm(900000, 0);
    unsigned int first = ualarm(0, 0);
    (void)ualarm(900000, 0);
    struct timespec ts = {0, 10000000};
    (void)nanosleep(&ts, NULL);
    unsigned int second = ualarm(0, 0);
    EXPECT_GT("ualarm_0600", (int)first, 800000);
    EXPECT_GT("ualarm_0600", (int)second, 800000);
    EXPECT_LT("ualarm_0600", (int)second, (int)first);
    (void)ualarm(0, 0);
}

/**
 * @tc.name      : ualarm_0700
 * @tc.desc      : interval argument is accepted and can be cancelled
 * @tc.level     : Level 1
 */
void ualarm_0700(void)
{
    (void)ualarm(0, 0);
    unsigned int ret = ualarm(UALARM_TEST_USEC, 200000);
    EXPECT_EQ("ualarm_0700", ret, 0);
    unsigned int cancel = ualarm(0, 0);
    EXPECT_GT("ualarm_0700", (int)cancel, UALARM_TEST_USEC_LOW);
    (void)ualarm(0, 0);
}

/**
 * @tc.name      : ualarm_0800
 * @tc.desc      : arming with interval then fully clearing the timer
 * @tc.level     : Level 1
 */
void ualarm_0800(void)
{
    (void)ualarm(0, 0);
    (void)ualarm(UALARM_TEST_USEC, 200000);
    unsigned int ret = ualarm(0, 0);
    EXPECT_GT("ualarm_0800", (int)ret, UALARM_TEST_USEC_LOW);
    unsigned int again = ualarm(0, 0);
    EXPECT_EQ("ualarm_0800", again, 0);
}

/**
 * @tc.name      : ualarm_0900
 * @tc.desc      : consecutive cancels after interval arming stay zero
 * @tc.level     : Level 1
 */
void ualarm_0900(void)
{
    (void)ualarm(0, 0);
    (void)ualarm(UALARM_TEST_USEC, 300000);
    (void)ualarm(0, 0);
    (void)ualarm(0, 0);
    unsigned int ret = ualarm(0, 0);
    EXPECT_EQ("ualarm_0900", ret, 0);
}

/**
 * @tc.name      : ualarm_1000
 * @tc.desc      : subsecond values below one second are supported
 * @tc.level     : Level 1
 */
void ualarm_1000(void)
{
    static const unsigned int values[] = {1, 100, 1000, 10000, 100000, 999999};
    const int total = sizeof(values) / sizeof(values[0]);
    for (int i = 0; i < total; i++) {
        (void)ualarm(0, 0);
        unsigned int ret = ualarm(values[i], 0);
        EXPECT_EQ("ualarm_1000", ret, 0);
        (void)ualarm(0, 0);
    }
}

/**
 * @tc.name      : ualarm_1100
 * @tc.desc      : the real interval timer is empty after all operations
 * @tc.level     : Level 1
 */
void ualarm_1100(void)
{
    (void)ualarm(0, 0);
    struct itimerval current;
    memset(&current, 0, sizeof(current));
    int ret = getitimer(ITIMER_REAL, &current);
    EXPECT_EQ("ualarm_1100", ret, 0);
    EXPECT_EQ("ualarm_1100", current.it_value.tv_sec, 0);
    EXPECT_EQ("ualarm_1100", current.it_value.tv_usec, 0);
    EXPECT_EQ("ualarm_1100", current.it_interval.tv_sec, 0);
    EXPECT_EQ("ualarm_1100", current.it_interval.tv_usec, 0);
}

/**
 * @tc.name      : ualarm_1200
 * @tc.desc      : arming twice then reading keeps values within bounds
 * @tc.level     : Level 1
 */
void ualarm_1200(void)
{
    (void)ualarm(0, 0);
    (void)ualarm(400000, 0);
    (void)ualarm(600000, 0);
    unsigned int ret = ualarm(0, 0);
    EXPECT_GT("ualarm_1200", (int)ret, 500000);
    EXPECT_TRUE("ualarm_1200", ret <= 600000);
    (void)ualarm(0, 0);
}

/**
 * @tc.name      : ualarm_1300
 * @tc.desc      : a short armed alarm fires SIGALRM within the window
 * @tc.level     : Level 2
 */
void ualarm_1300(void)
{
    sigset_t set;
    int pending = 0;
    (void)sigemptyset(&set);
    (void)sigaddset(&set, SIGALRM);
    (void)sigprocmask(SIG_BLOCK, &set, NULL);
    (void)ualarm(0, 0);
    (void)ualarm(10000, 0);
    struct timespec ts = {0, 30000000};
    (void)nanosleep(&ts, NULL);
    sigpending(&set);
    pending = sigismember(&set, SIGALRM);
    EXPECT_EQ("ualarm_1300", pending, 1);
    int consumed = sigtimedwait(&set, NULL, &(struct timespec){0, 0});
    EXPECT_NE("ualarm_1300", consumed, -1);
    (void)sigprocmask(SIG_UNBLOCK, &set, NULL);
}

/**
 * @tc.name      : ualarm_1400
 * @tc.desc      : the largest subsecond value arms and cancels cleanly
 * @tc.level     : Level 1
 */
void ualarm_1400(void)
{
    (void)ualarm(0, 0);
    unsigned int ret = ualarm(999999, 0);
    EXPECT_EQ("ualarm_1400", ret, 0);
    unsigned int cancel = ualarm(0, 0);
    EXPECT_GT("ualarm_1400", (int)cancel, 900000);
    EXPECT_TRUE("ualarm_1400", cancel <= 999999);
    (void)ualarm(0, 0);
}

/**
 * @tc.name      : ualarm_1500
 * @tc.desc      : repeated arm and cancel cycles stay consistent
 * @tc.level     : Level 1
 */
void ualarm_1500(void)
{
    (void)ualarm(0, 0);
    for (int i = 0; i < 5; i++) {
        unsigned int ret = ualarm(700000, 0);
        EXPECT_EQ("ualarm_1500", ret, 0);
        unsigned int cancel = ualarm(0, 0);
        EXPECT_GT("ualarm_1500", (int)cancel, 600000);
        EXPECT_TRUE("ualarm_1500", cancel <= 700000);
    }
    unsigned int final = ualarm(0, 0);
    EXPECT_EQ("ualarm_1500", final, 0);
}

/**
 * @tc.name      : ualarm_1600
 * @tc.desc      : the interval timer holds no residue after cancels
 * @tc.level     : Level 1
 */
void ualarm_1600(void)
{
    (void)ualarm(0, 0);
    (void)ualarm(500000, 100000);
    (void)ualarm(0, 0);
    (void)ualarm(200000, 50000);
    (void)ualarm(0, 0);
    struct itimerval current;
    memset(&current, 0, sizeof(current));
    int ret = getitimer(ITIMER_REAL, &current);
    EXPECT_EQ("ualarm_1600", ret, 0);
    EXPECT_EQ("ualarm_1600", current.it_value.tv_sec, 0);
    EXPECT_EQ("ualarm_1600", current.it_value.tv_usec, 0);
    EXPECT_EQ("ualarm_1600", current.it_interval.tv_sec, 0);
    EXPECT_EQ("ualarm_1600", current.it_interval.tv_usec, 0);
}

/**
 * @tc.name      : ualarm_1700
 * @tc.desc      : an expired alarm cancels to zero remaining time
 * @tc.level     : Level 2
 */
void ualarm_1700(void)
{
    sigset_t set;
    (void)sigemptyset(&set);
    (void)sigaddset(&set, SIGALRM);
    (void)sigprocmask(SIG_BLOCK, &set, NULL);
    (void)ualarm(0, 0);
    (void)ualarm(1, 0);
    struct timespec ts = {0, 20000000};
    (void)nanosleep(&ts, NULL);
    unsigned int ret = ualarm(0, 0);
    EXPECT_EQ("ualarm_1700", ret, 0);
    (void)sigtimedwait(&set, NULL, &(struct timespec){0, 0});
    (void)sigprocmask(SIG_UNBLOCK, &set, NULL);
}

int main(int argc, char *argv[])
{
    ualarm_0100();
    ualarm_0200();
    ualarm_0300();
    ualarm_0400();
    ualarm_0500();
    ualarm_0600();
    ualarm_0700();
    ualarm_0800();
    ualarm_0900();
    ualarm_1000();
    ualarm_1100();
    ualarm_1200();
    ualarm_1300();
    ualarm_1400();
    ualarm_1500();
    ualarm_1600();
    ualarm_1700();
    return t_status;
}
