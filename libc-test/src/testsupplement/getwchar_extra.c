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

#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <wchar.h>

#include "functionalext.h"

#define GL_PATH "getwchar_t.tmp"

static int feed_stdin(const char *bytes, size_t n)
{
    FILE *fp = fopen(GL_PATH, "wb");
    int fd;

    if (fp == NULL) {
        return -1;
    }
    fwrite(bytes, 1, n, fp);
    fclose(fp);
    close(STDIN_FILENO);
    fd = open(GL_PATH, O_RDONLY);
    if (fd != STDIN_FILENO) {
        return -1;
    }
    return fseek(stdin, 0, SEEK_SET);
}

/**
 * @tc.name      : getwchar_extra_0100
 * @tc.desc      : Verify getwchar reads a single redirected letter.
 * @tc.level     : Level 0
 */
void getwchar_extra_0100(void)
{
    EXPECT_EQ("getwchar_extra_0100", feed_stdin("A", 1), 0);
    EXPECT_EQ("getwchar_extra_0100", getwchar(), 'A');
    EXPECT_EQ("getwchar_extra_0100", getwchar(), WEOF);
}

/**
 * @tc.name      : getwchar_extra_0200
 * @tc.desc      : Verify getwchar reads a short lowercase word.
 * @tc.level     : Level 0
 */
void getwchar_extra_0200(void)
{
    EXPECT_EQ("getwchar_extra_0200", feed_stdin("hello", 5), 0);
    EXPECT_EQ("getwchar_extra_0200", getwchar(), 'h');
    EXPECT_EQ("getwchar_extra_0200", getwchar(), 'e');
    EXPECT_EQ("getwchar_extra_0200", getwchar(), 'l');
    EXPECT_EQ("getwchar_extra_0200", getwchar(), 'l');
    EXPECT_EQ("getwchar_extra_0200", getwchar(), 'o');
    EXPECT_EQ("getwchar_extra_0200", getwchar(), WEOF);
}

/**
 * @tc.name      : getwchar_extra_0300
 * @tc.desc      : Verify getwchar reads each letter of the alphabet in order.
 * @tc.level     : Level 0
 */
void getwchar_extra_0300(void)
{
    static const char letters[] = "abcdefghijklmnopqrstuvwxyz";
    int i;

    EXPECT_EQ("getwchar_extra_0300", feed_stdin(letters, 26), 0);
    for (i = 0; i < 26; i++) {
        EXPECT_EQ("getwchar_extra_0300", getwchar(), 'a' + i);
    }
    EXPECT_EQ("getwchar_extra_0300", getwchar(), WEOF);
}

/**
 * @tc.name      : getwchar_extra_0400
 * @tc.desc      : Verify getwchar reads the decimal digits.
 * @tc.level     : Level 0
 */
void getwchar_extra_0400(void)
{
    static const char digits[] = "0123456789";
    int i;

    EXPECT_EQ("getwchar_extra_0400", feed_stdin(digits, 10), 0);
    for (i = 0; i < 10; i++) {
        EXPECT_EQ("getwchar_extra_0400", getwchar(), '0' + i);
    }
    EXPECT_EQ("getwchar_extra_0400", getwchar(), WEOF);
}

/**
 * @tc.name      : getwchar_extra_0500
 * @tc.desc      : Verify getwchar reads punctuation characters.
 * @tc.level     : Level 0
 */
void getwchar_extra_0500(void)
{
    static const char syms[] = "!@#$%^&*()";
    int i;

    EXPECT_EQ("getwchar_extra_0500", feed_stdin(syms, 10), 0);
    for (i = 0; i < 10; i++) {
        EXPECT_EQ("getwchar_extra_0500", getwchar(), syms[i]);
    }
    EXPECT_EQ("getwchar_extra_0500", getwchar(), WEOF);
}

/**
 * @tc.name      : getwchar_extra_0600
 * @tc.desc      : Verify getwchar reads whitespace characters as single units.
 * @tc.level     : Level 0
 */
void getwchar_extra_0600(void)
{
    EXPECT_EQ("getwchar_extra_0600", feed_stdin(" \t\n", 3), 0);
    EXPECT_EQ("getwchar_extra_0600", getwchar(), ' ');
    EXPECT_EQ("getwchar_extra_0600", getwchar(), '\t');
    EXPECT_EQ("getwchar_extra_0600", getwchar(), '\n');
    EXPECT_EQ("getwchar_extra_0600", getwchar(), WEOF);
}

/**
 * @tc.name      : getwchar_extra_0700
 * @tc.desc      : Verify getwchar reads an alternating pattern of letters and digits.
 * @tc.level     : Level 0
 */
void getwchar_extra_0700(void)
{
    EXPECT_EQ("getwchar_extra_0700", feed_stdin("a1b2c3", 6), 0);
    EXPECT_EQ("getwchar_extra_0700", getwchar(), 'a');
    EXPECT_EQ("getwchar_extra_0700", getwchar(), '1');
    EXPECT_EQ("getwchar_extra_0700", getwchar(), 'b');
    EXPECT_EQ("getwchar_extra_0700", getwchar(), '2');
    EXPECT_EQ("getwchar_extra_0700", getwchar(), 'c');
    EXPECT_EQ("getwchar_extra_0700", getwchar(), '3');
    EXPECT_EQ("getwchar_extra_0700", getwchar(), WEOF);
}

/**
 * @tc.name      : getwchar_extra_0800
 * @tc.desc      : Verify getwchar decodes one UTF-8 encoded CJK character.
 * @tc.level     : Level 0
 */
void getwchar_extra_0800(void)
{
    EXPECT_EQ("getwchar_extra_0800", feed_stdin("\xe6\x96\x87", 3), 0);
    EXPECT_EQ("getwchar_extra_0800", getwchar(), 0x6587);
    EXPECT_EQ("getwchar_extra_0800", getwchar(), WEOF);
}

/**
 * @tc.name      : getwchar_extra_0900
 * @tc.desc      : Verify getwchar decodes a table of CJK characters.
 * @tc.level     : Level 0
 */
void getwchar_extra_0900(void)
{
    static const char *rows[] = {
        "\xe4\xb8\xad", "\xe5\x9b\xbd", "\xe4\xba\xba",
        "\xe5\xa4\xa7", "\xe5\xb0\x8f", "\xe5\xad\xa6",
        "\xe6\x97\xa5", "\xe6\x9c\xac", "\xe8\xaf\xad",
        "\xe6\x96\x87", "\xe5\xad\x97",
    };
    static const wint_t want[] = {
        0x4E2D, 0x56FD, 0x4EBA, 0x5927, 0x5C0F, 0x5B66,
        0x65E5, 0x672C, 0x8BED, 0x6587, 0x5B57,
    };
    char buf[64];
    size_t n = 0;
    size_t i;

    for (i = 0; i < sizeof(rows) / sizeof(rows[0]); i++) {
        size_t len = strlen(rows[i]);

        memcpy(buf + n, rows[i], len);
        n += len;
    }
    EXPECT_EQ("getwchar_extra_0900", feed_stdin(buf, n), 0);
    for (i = 0; i < sizeof(want) / sizeof(want[0]); i++) {
        EXPECT_EQ("getwchar_extra_0900", getwchar(), want[i]);
    }
    EXPECT_EQ("getwchar_extra_0900", getwchar(), WEOF);
}

/**
 * @tc.name      : getwchar_extra_1000
 * @tc.desc      : Verify getwchar decodes Latin-1 supplement characters.
 * @tc.level     : Level 0
 */
void getwchar_extra_1000(void)
{
    EXPECT_EQ("getwchar_extra_1000", feed_stdin("\xc2\xa9" "\xc2\xb1" "\xc3\x9f" "\xc3\xa9", 8), 0);
    EXPECT_EQ("getwchar_extra_1000", getwchar(), 0xA9);
    EXPECT_EQ("getwchar_extra_1000", getwchar(), 0xB1);
    EXPECT_EQ("getwchar_extra_1000", getwchar(), 0xDF);
    EXPECT_EQ("getwchar_extra_1000", getwchar(), 0xE9);
    EXPECT_EQ("getwchar_extra_1000", getwchar(), WEOF);
}

/**
 * @tc.name      : getwchar_extra_1100
 * @tc.desc      : Verify getwchar decodes a four byte UTF-8 character.
 * @tc.level     : Level 0
 */
void getwchar_extra_1100(void)
{
    EXPECT_EQ("getwchar_extra_1100", feed_stdin("\xf0\x9f\x98\x8a", 4), 0);
    EXPECT_EQ("getwchar_extra_1100", getwchar(), 0x1F60A);
    EXPECT_EQ("getwchar_extra_1100", getwchar(), WEOF);
}

/**
 * @tc.name      : getwchar_extra_1200
 * @tc.desc      : Verify getwchar returns WEOF for an empty redirect.
 * @tc.level     : Level 0
 */
void getwchar_extra_1200(void)
{
    EXPECT_EQ("getwchar_extra_1200", feed_stdin("", 0), 0);
    EXPECT_EQ("getwchar_extra_1200", getwchar(), WEOF);
}

/**
 * @tc.name      : getwchar_extra_1300
 * @tc.desc      : Verify getwchar reports WEOF repeatedly at the end of input.
 * @tc.level     : Level 0
 */
void getwchar_extra_1300(void)
{
    EXPECT_EQ("getwchar_extra_1300", feed_stdin("xy", 2), 0);
    EXPECT_EQ("getwchar_extra_1300", getwchar(), 'x');
    EXPECT_EQ("getwchar_extra_1300", getwchar(), 'y');
    EXPECT_EQ("getwchar_extra_1300", getwchar(), WEOF);
    EXPECT_EQ("getwchar_extra_1300", getwchar(), WEOF);
    EXPECT_EQ("getwchar_extra_1300", getwchar(), WEOF);
}

/**
 * @tc.name      : getwchar_extra_1400
 * @tc.desc      : Verify input can be reread after seeking back and clearing state.
 * @tc.level     : Level 1
 */
void getwchar_extra_1400(void)
{
    EXPECT_EQ("getwchar_extra_1400", feed_stdin("openharmony", 11), 0);
    EXPECT_EQ("getwchar_extra_1400", getwchar(), 'o');
    EXPECT_EQ("getwchar_extra_1400", getwchar(), 'p');
    EXPECT_EQ("getwchar_extra_1400", getwchar(), WEOF);
    clearerr(stdin);
    EXPECT_EQ("getwchar_extra_1400", fseek(stdin, 0, SEEK_SET), 0);
    EXPECT_EQ("getwchar_extra_1400", getwchar(), 'o');
    EXPECT_EQ("getwchar_extra_1400", getwchar(), 'p');
    EXPECT_EQ("getwchar_extra_1400", getwchar(), 'e');
}

/**
 * @tc.name      : getwchar_extra_1500
 * @tc.desc      : Verify getwchar reads a greeting with punctuation and spaces.
 * @tc.level     : Level 1
 */
void getwchar_extra_1500(void)
{
    static const char text[] = "Hello, world!";
    size_t i;

    EXPECT_EQ("getwchar_extra_1500", feed_stdin(text, strlen(text)), 0);
    for (i = 0; i < strlen(text); i++) {
        EXPECT_EQ("getwchar_extra_1500", getwchar(), text[i]);
    }
    EXPECT_EQ("getwchar_extra_1500", getwchar(), WEOF);
}

/**
 * @tc.name      : getwchar_extra_1600
 * @tc.desc      : Verify getwchar decodes a two character Chinese word.
 * @tc.level     : Level 1
 */
void getwchar_extra_1600(void)
{
    EXPECT_EQ("getwchar_extra_1600", feed_stdin("\xe4\xbd\xa0" "\xe5\xa5\xbd", 6), 0);
    EXPECT_EQ("getwchar_extra_1600", getwchar(), 0x4F60);
    EXPECT_EQ("getwchar_extra_1600", getwchar(), 0x597D);
    EXPECT_EQ("getwchar_extra_1600", getwchar(), WEOF);
}

/**
 * @tc.name      : getwchar_extra_1700
 * @tc.desc      : Verify getwchar agrees with fgetwc on the same input.
 * @tc.level     : Level 1
 */
void getwchar_extra_1700(void)
{
    EXPECT_EQ("getwchar_extra_1700", feed_stdin("abcdef", 6), 0);
    EXPECT_EQ("getwchar_extra_1700", getwchar(), 'a');
    EXPECT_EQ("getwchar_extra_1700", fgetwc(stdin), 'b');
    EXPECT_EQ("getwchar_extra_1700", getwchar(), 'c');
    EXPECT_EQ("getwchar_extra_1700", fgetwc(stdin), 'd');
    EXPECT_EQ("getwchar_extra_1700", getwchar(), 'e');
    EXPECT_EQ("getwchar_extra_1700", fgetwc(stdin), 'f');
    EXPECT_EQ("getwchar_extra_1700", getwchar(), WEOF);
    EXPECT_EQ("getwchar_extra_1700", fgetwc(stdin), WEOF);
}

/**
 * @tc.name      : getwchar_extra_1800
 * @tc.desc      : Verify getwchar reads one hundred repeated characters.
 * @tc.level     : Level 1
 */
void getwchar_extra_1800(void)
{
    char buf[101];
    int i;

    for (i = 0; i < 50; i++) {
        buf[i * 2] = 'a';
        buf[i * 2 + 1] = 'b';
    }
    buf[100] = '\0';
    EXPECT_EQ("getwchar_extra_1800", feed_stdin(buf, 100), 0);
    for (i = 0; i < 50; i++) {
        EXPECT_EQ("getwchar_extra_1800", getwchar(), 'a');
        EXPECT_EQ("getwchar_extra_1800", getwchar(), 'b');
    }
    EXPECT_EQ("getwchar_extra_1800", ftell(stdin), 100);
    EXPECT_EQ("getwchar_extra_1800", getwchar(), WEOF);
}

/**
 * @tc.name      : getwchar_extra_1900
 * @tc.desc      : Verify getwchar reads every printable ASCII character.
 * @tc.level     : Level 0
 */
void getwchar_extra_1900(void)
{
    char buf[95];
    int c;
    int n = 0;

    for (c = 33; c <= 126; c++) {
        buf[n] = c;
        n++;
    }
    EXPECT_EQ("getwchar_extra_1900", feed_stdin(buf, n), 0);
    for (c = 33; c <= 126; c++) {
        EXPECT_EQ("getwchar_extra_1900", getwchar(), c);
    }
    EXPECT_EQ("getwchar_extra_1900", ftell(stdin), 94);
    EXPECT_EQ("getwchar_extra_1900", getwchar(), WEOF);
}

/**
 * @tc.name      : getwchar_extra_2000
 * @tc.desc      : Verify getwchar counts newline characters as separate units.
 * @tc.level     : Level 1
 */
void getwchar_extra_2000(void)
{
    EXPECT_EQ("getwchar_extra_2000", feed_stdin("\n\n\n", 3), 0);
    EXPECT_EQ("getwchar_extra_2000", getwchar(), '\n');
    EXPECT_EQ("getwchar_extra_2000", getwchar(), '\n');
    EXPECT_EQ("getwchar_extra_2000", getwchar(), '\n');
    EXPECT_EQ("getwchar_extra_2000", getwchar(), WEOF);
}

/**
 * @tc.name      : getwchar_extra_2100
 * @tc.desc      : Verify getwchar reads a mixed ASCII and CJK sentence.
 * @tc.level     : Level 1
 */
void getwchar_extra_2100(void)
{
    static const char text[] = "v" "\x30" "\xe4\xb8\xad" "e" "\x2f" "\xe6\x96\x87";

    EXPECT_EQ("getwchar_extra_2100", feed_stdin(text, strlen(text)), 0);
    EXPECT_EQ("getwchar_extra_2100", getwchar(), 'v');
    EXPECT_EQ("getwchar_extra_2100", getwchar(), '0');
    EXPECT_EQ("getwchar_extra_2100", getwchar(), 0x4E2D);
    EXPECT_EQ("getwchar_extra_2100", getwchar(), 'e');
    EXPECT_EQ("getwchar_extra_2100", getwchar(), '/');
    EXPECT_EQ("getwchar_extra_2100", getwchar(), 0x6587);
    EXPECT_EQ("getwchar_extra_2100", getwchar(), WEOF);
}

/**
 * @tc.name      : getwchar_extra_2200
 * @tc.desc      : Verify getwchar reads the test vocabulary word exactly.
 * @tc.level     : Level 1
 */
void getwchar_extra_2200(void)
{
    static const char text[] = "verification";
    size_t i;

    EXPECT_EQ("getwchar_extra_2200", feed_stdin(text, strlen(text)), 0);
    for (i = 0; i < strlen(text); i++) {
        EXPECT_EQ("getwchar_extra_2200", getwchar(), text[i]);
    }
    EXPECT_EQ("getwchar_extra_2200", getwchar(), WEOF);
}

/**
 * @tc.name      : getwchar_extra_2300
 * @tc.desc      : Verify getwchar continues after ungetwc pushes a character back.
 * @tc.level     : Level 1
 */
void getwchar_extra_2300(void)
{
    EXPECT_EQ("getwchar_extra_2300", feed_stdin("st", 2), 0);
    EXPECT_EQ("getwchar_extra_2300", getwchar(), 's');
    EXPECT_EQ("getwchar_extra_2300", ungetwc('s', stdin), 's');
    EXPECT_EQ("getwchar_extra_2300", getwchar(), 's');
    EXPECT_EQ("getwchar_extra_2300", getwchar(), 't');
    EXPECT_EQ("getwchar_extra_2300", getwchar(), WEOF);
}

/**
 * @tc.name      : getwchar_extra_2400
 * @tc.desc      : Verify getwchar tracks the input position across reads.
 * @tc.level     : Level 1
 */
void getwchar_extra_2400(void)
{
    EXPECT_EQ("getwchar_extra_2400", feed_stdin("musl libc", 9), 0);
    EXPECT_EQ("getwchar_extra_2400", getwchar(), 'm');
    EXPECT_EQ("getwchar_extra_2400", ftell(stdin), 1);
    EXPECT_EQ("getwchar_extra_2400", getwchar(), 'u');
    EXPECT_EQ("getwchar_extra_2400", ftell(stdin), 2);
    EXPECT_EQ("getwchar_extra_2400", getwchar(), 's');
    EXPECT_EQ("getwchar_extra_2400", getwchar(), 'l');
    EXPECT_EQ("getwchar_extra_2400", ftell(stdin), 4);
}

/**
 * @tc.name      : getwchar_extra_2500
 * @tc.desc      : Verify getwchar decodes CJK characters mixed with digits.
 * @tc.level     : Level 1
 */
void getwchar_extra_2500(void)
{
    EXPECT_EQ("getwchar_extra_2500", feed_stdin("1" "\xe4\xb8\xad" "2" "\xe6\x96\x87" "3", 9), 0);
    EXPECT_EQ("getwchar_extra_2500", getwchar(), '1');
    EXPECT_EQ("getwchar_extra_2500", getwchar(), 0x4E2D);
    EXPECT_EQ("getwchar_extra_2500", getwchar(), '2');
    EXPECT_EQ("getwchar_extra_2500", getwchar(), 0x6587);
    EXPECT_EQ("getwchar_extra_2500", getwchar(), '3');
    EXPECT_EQ("getwchar_extra_2500", getwchar(), WEOF);
}

/**
 * @tc.name      : getwchar_extra_2600
 * @tc.desc      : Verify getwchar reads vowels and digits interleaved.
 * @tc.level     : Level 1
 */
void getwchar_extra_2600(void)
{
    EXPECT_EQ("getwchar_extra_2600", feed_stdin("aeiou01234", 10), 0);
    EXPECT_EQ("getwchar_extra_2600", getwchar(), 'a');
    EXPECT_EQ("getwchar_extra_2600", getwchar(), 'e');
    EXPECT_EQ("getwchar_extra_2600", getwchar(), 'i');
    EXPECT_EQ("getwchar_extra_2600", getwchar(), 'o');
    EXPECT_EQ("getwchar_extra_2600", getwchar(), 'u');
    EXPECT_EQ("getwchar_extra_2600", getwchar(), '0');
    EXPECT_EQ("getwchar_extra_2600", getwchar(), '1');
    EXPECT_EQ("getwchar_extra_2600", getwchar(), '2');
    EXPECT_EQ("getwchar_extra_2600", getwchar(), '3');
    EXPECT_EQ("getwchar_extra_2600", getwchar(), '4');
    EXPECT_EQ("getwchar_extra_2600", getwchar(), WEOF);
}

/**
 * @tc.name      : getwchar_extra_2700
 * @tc.desc      : Verify getwchar consumes the redirect file byte by byte count.
 * @tc.level     : Level 1
 */
void getwchar_extra_2700(void)
{
    static const char text[] = "stdinput";
    size_t i;
    size_t n = strlen(text);

    EXPECT_EQ("getwchar_extra_2700", feed_stdin(text, n), 0);
    for (i = 0; i < n; i++) {
        EXPECT_EQ("getwchar_extra_2700", ftell(stdin), i);
        EXPECT_EQ("getwchar_extra_2700", getwchar(), text[i]);
    }
    EXPECT_EQ("getwchar_extra_2700", ftell(stdin), n);
    EXPECT_EQ("getwchar_extra_2700", getwchar(), WEOF);
}

/**
 * @tc.name      : getwchar_extra_2800
 * @tc.desc      : Verify getwchar reads a two byte Latin character after ASCII.
 * @tc.level     : Level 1
 */
void getwchar_extra_2800(void)
{
    EXPECT_EQ("getwchar_extra_2800", feed_stdin("a" "\xc3\xa9" "z", 4), 0);
    EXPECT_EQ("getwchar_extra_2800", getwchar(), 'a');
    EXPECT_EQ("getwchar_extra_2800", getwchar(), 0xE9);
    EXPECT_EQ("getwchar_extra_2800", getwchar(), 'z');
    EXPECT_EQ("getwchar_extra_2800", getwchar(), WEOF);
}

/**
 * @tc.name      : getwchar_extra_2900
 * @tc.desc      : Verify getwchar handles a long run of a single character.
 * @tc.level     : Level 1
 */
void getwchar_extra_2900(void)
{
    char buf[80];
    int i;

    memset(buf, 'k', sizeof(buf));
    EXPECT_EQ("getwchar_extra_2900", feed_stdin(buf, sizeof(buf)), 0);
    for (i = 0; i < (int)sizeof(buf); i++) {
        EXPECT_EQ("getwchar_extra_2900", getwchar(), 'k');
    }
    EXPECT_EQ("getwchar_extra_2900", ftell(stdin), 80);
    EXPECT_EQ("getwchar_extra_2900", getwchar(), WEOF);
}

/**
 * @tc.name      : getwchar_extra_3000
 * @tc.desc      : Verify getwchar decodes the euro sign.
 * @tc.level     : Level 1
 */
void getwchar_extra_3000(void)
{
    EXPECT_EQ("getwchar_extra_3000", feed_stdin("\xe2\x82\xac", 3), 0);
    EXPECT_EQ("getwchar_extra_3000", getwchar(), 0x20AC);
    EXPECT_EQ("getwchar_extra_3000", getwchar(), WEOF);
}

/**
 * @tc.name      : getwchar_extra_3100
 * @tc.desc      : Verify getwchar decodes Greek letters.
 * @tc.level     : Level 1
 */
void getwchar_extra_3100(void)
{
    EXPECT_EQ("getwchar_extra_3100", feed_stdin("\xce\xb1" "\xce\xb2" "\xce\xb3", 6), 0);
    EXPECT_EQ("getwchar_extra_3100", getwchar(), 0x3B1);
    EXPECT_EQ("getwchar_extra_3100", getwchar(), 0x3B2);
    EXPECT_EQ("getwchar_extra_3100", getwchar(), 0x3B3);
    EXPECT_EQ("getwchar_extra_3100", getwchar(), WEOF);
}

/**
 * @tc.name      : getwchar_extra_3200
 * @tc.desc      : Verify getwchar decodes Cyrillic letters.
 * @tc.level     : Level 1
 */
void getwchar_extra_3200(void)
{
    EXPECT_EQ("getwchar_extra_3200", feed_stdin("\xd0\xb4" "\xd0\xb6", 4), 0);
    EXPECT_EQ("getwchar_extra_3200", getwchar(), 0x434);
    EXPECT_EQ("getwchar_extra_3200", getwchar(), 0x436);
    EXPECT_EQ("getwchar_extra_3200", getwchar(), WEOF);
}

/**
 * @tc.name      : getwchar_extra_3300
 * @tc.desc      : Verify getwchar decodes the two byte UTF-8 boundary code points.
 * @tc.level     : Level 1
 */
void getwchar_extra_3300(void)
{
    EXPECT_EQ("getwchar_extra_3300", feed_stdin("\xc2\x80" "\xdf\xbf", 4), 0);
    EXPECT_EQ("getwchar_extra_3300", getwchar(), 0x80);
    EXPECT_EQ("getwchar_extra_3300", getwchar(), 0x7FF);
    EXPECT_EQ("getwchar_extra_3300", getwchar(), WEOF);
}

/**
 * @tc.name      : getwchar_extra_3400
 * @tc.desc      : Verify getwchar decodes the three byte UTF-8 boundary code points.
 * @tc.level     : Level 1
 */
void getwchar_extra_3400(void)
{
    EXPECT_EQ("getwchar_extra_3400", feed_stdin("\xe0\xa0\x80" "\xef\xbf\xbf", 6), 0);
    EXPECT_EQ("getwchar_extra_3400", getwchar(), 0x800);
    EXPECT_EQ("getwchar_extra_3400", getwchar(), 0xFFFF);
    EXPECT_EQ("getwchar_extra_3400", getwchar(), WEOF);
}

/**
 * @tc.name      : getwchar_extra_3500
 * @tc.desc      : Verify getwchar decodes the four byte UTF-8 boundary code point.
 * @tc.level     : Level 1
 */
void getwchar_extra_3500(void)
{
    EXPECT_EQ("getwchar_extra_3500", feed_stdin("\xf0\x90\x80\x80", 4), 0);
    EXPECT_EQ("getwchar_extra_3500", getwchar(), 0x10000);
    EXPECT_EQ("getwchar_extra_3500", getwchar(), WEOF);
}

/**
 * @tc.name      : getwchar_extra_3600
 * @tc.desc      : Verify getwchar decodes a mixed multilingual table.
 * @tc.level     : Level 1
 */
void getwchar_extra_3600(void)
{
    static const char *rows[] = {
        "\xc2\xa9", "\xc3\x9f", "\xe4\xb8\xad", "\xe2\x82\xac", "\xf0\x9f\x98\x8a",
    };
    static const wint_t want[] = {0xA9, 0xDF, 0x4E2D, 0x20AC, 0x1F60A};
    char buf[32];
    size_t n = 0;
    size_t i;

    for (i = 0; i < sizeof(rows) / sizeof(rows[0]); i++) {
        size_t len = strlen(rows[i]);

        memcpy(buf + n, rows[i], len);
        n += len;
    }
    EXPECT_EQ("getwchar_extra_3600", feed_stdin(buf, n), 0);
    for (i = 0; i < sizeof(want) / sizeof(want[0]); i++) {
        EXPECT_EQ("getwchar_extra_3600", getwchar(), want[i]);
    }
    EXPECT_EQ("getwchar_extra_3600", getwchar(), WEOF);
}

/**
 * @tc.name      : getwchar_extra_3700
 * @tc.desc      : Verify getwchar reads a pangram through the loop boundary.
 * @tc.level     : Level 1
 */
void getwchar_extra_3700(void)
{
    static const char text[] = "the quick brown fox";
    size_t i;

    EXPECT_EQ("getwchar_extra_3700", feed_stdin(text, strlen(text)), 0);
    for (i = 0; i < strlen(text); i++) {
        EXPECT_EQ("getwchar_extra_3700", getwchar(), text[i]);
    }
    EXPECT_EQ("getwchar_extra_3700", getwchar(), WEOF);
}

/**
 * @tc.name      : getwchar_extra_3800
 * @tc.desc      : Verify getwchar keeps returning WEOF at a long exhausted input.
 * @tc.level     : Level 1
 */
void getwchar_extra_3800(void)
{
    int i;

    EXPECT_EQ("getwchar_extra_3800", feed_stdin("z", 1), 0);
    EXPECT_EQ("getwchar_extra_3800", getwchar(), 'z');
    for (i = 0; i < 5; i++) {
        EXPECT_EQ("getwchar_extra_3800", getwchar(), WEOF);
    }
}

/**
 * @tc.name      : getwchar_extra_3900
 * @tc.desc      : Verify getwchar decodes a Hangul syllable.
 * @tc.level     : Level 1
 */
void getwchar_extra_3900(void)
{
    EXPECT_EQ("getwchar_extra_3900", feed_stdin("\xed\x95\x9c", 3), 0);
    EXPECT_EQ("getwchar_extra_3900", getwchar(), 0xD55C);
    EXPECT_EQ("getwchar_extra_3900", getwchar(), WEOF);
}

/**
 * @tc.name      : getwchar_extra_4000
 * @tc.desc      : Verify getwchar reads arithmetic symbols between letters.
 * @tc.level     : Level 1
 */
void getwchar_extra_4000(void)
{
    EXPECT_EQ("getwchar_extra_4000", feed_stdin("a+b=c/d", 7), 0);
    EXPECT_EQ("getwchar_extra_4000", getwchar(), 'a');
    EXPECT_EQ("getwchar_extra_4000", getwchar(), '+');
    EXPECT_EQ("getwchar_extra_4000", getwchar(), 'b');
    EXPECT_EQ("getwchar_extra_4000", getwchar(), '=');
    EXPECT_EQ("getwchar_extra_4000", getwchar(), 'c');
    EXPECT_EQ("getwchar_extra_4000", getwchar(), '/');
    EXPECT_EQ("getwchar_extra_4000", getwchar(), 'd');
    EXPECT_EQ("getwchar_extra_4000", getwchar(), WEOF);
}

/**
 * @tc.name      : getwchar_extra_4100
 * @tc.desc      : Verify getwchar decodes a run of the same CJK character.
 * @tc.level     : Level 1
 */
void getwchar_extra_4100(void)
{
    EXPECT_EQ("getwchar_extra_4100", feed_stdin("\xe4\xb8\xad" "\xe4\xb8\xad" "\xe4\xb8\xad" "\xe4\xb8\xad", 12), 0);
    EXPECT_EQ("getwchar_extra_4100", getwchar(), 0x4E2D);
    EXPECT_EQ("getwchar_extra_4100", getwchar(), 0x4E2D);
    EXPECT_EQ("getwchar_extra_4100", getwchar(), 0x4E2D);
    EXPECT_EQ("getwchar_extra_4100", getwchar(), 0x4E2D);
    EXPECT_EQ("getwchar_extra_4100", getwchar(), WEOF);
}

/**
 * @tc.name      : getwchar_extra_4200
 * @tc.desc      : Verify getwchar reads a mixed case identifier.
 * @tc.level     : Level 1
 */
void getwchar_extra_4200(void)
{
    static const char text[] = "OpenHarmony";
    size_t i;

    EXPECT_EQ("getwchar_extra_4200", feed_stdin(text, strlen(text)), 0);
    for (i = 0; i < strlen(text); i++) {
        EXPECT_EQ("getwchar_extra_4200", getwchar(), text[i]);
    }
    EXPECT_EQ("getwchar_extra_4200", getwchar(), WEOF);
}

int main(void)
{
    getwchar_extra_0100();
    getwchar_extra_0200();
    getwchar_extra_0300();
    getwchar_extra_0400();
    getwchar_extra_0500();
    getwchar_extra_0600();
    getwchar_extra_0700();
    getwchar_extra_0800();
    getwchar_extra_0900();
    getwchar_extra_1000();
    getwchar_extra_1100();
    getwchar_extra_1200();
    getwchar_extra_1300();
    getwchar_extra_1400();
    getwchar_extra_1500();
    getwchar_extra_1600();
    getwchar_extra_1700();
    getwchar_extra_1800();
    getwchar_extra_1900();
    getwchar_extra_2000();
    getwchar_extra_2100();
    getwchar_extra_2200();
    getwchar_extra_2300();
    getwchar_extra_2400();
    getwchar_extra_2500();
    getwchar_extra_2600();
    getwchar_extra_2700();
    getwchar_extra_2800();
    getwchar_extra_2900();
    getwchar_extra_3000();
    getwchar_extra_3100();
    getwchar_extra_3200();
    getwchar_extra_3300();
    getwchar_extra_3400();
    getwchar_extra_3500();
    getwchar_extra_3600();
    getwchar_extra_3700();
    getwchar_extra_3800();
    getwchar_extra_3900();
    getwchar_extra_4000();
    getwchar_extra_4100();
    getwchar_extra_4200();

    return t_status;
}
