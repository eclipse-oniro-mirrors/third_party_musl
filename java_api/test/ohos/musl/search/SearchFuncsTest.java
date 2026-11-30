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

package ohos.musl.search;

import ohos.musl.Assert;

/**
 * {@link SearchFuncs}（search.h：lfind/lsearch）的测试套件。
 */
public final class SearchFuncsTest {

    private static int failures = 0;

    private SearchFuncsTest() {
    }

    private static void check(Runnable r) {
        try {
            r.run();
        } catch (AssertionError e) {
            failures++;
            System.err.println("  FAIL " + e.getMessage());
        }
    }

    private static void testLfind() {
        Integer[] a = {5, 3, 8, 1};
        Assert.assertEquals(1, SearchFuncs.lfind(3, a, 4, Integer::compareTo), "lfind found");
        Assert.assertEquals(0, SearchFuncs.lfind(5, a, 4, Integer::compareTo), "lfind first");
        Assert.assertEquals(3, SearchFuncs.lfind(1, a, 4, Integer::compareTo), "lfind last");
        Assert.assertEquals(-1, SearchFuncs.lfind(9, a, 4, Integer::compareTo), "lfind miss");
        Assert.assertEquals(-1, SearchFuncs.lfind(8, a, 2, Integer::compareTo), "lfind count bounds");
        Assert.assertEquals(-1, SearchFuncs.lfind(3, new Integer[0], 0, Integer::compareTo), "lfind empty");
        Integer[] dup = {7, 7, 7};
        Assert.assertEquals(0, SearchFuncs.lfind(7, dup, 3, Integer::compareTo), "lfind first duplicate");
        String[] s = {"cat", "dog", "bird"};
        Assert.assertEquals(1, SearchFuncs.lfind("dog", s, 3, String::compareTo), "lfind string");
    }

    private static void testLsearch() {
        Integer[] a = {5, 3, 8, 1};
        Assert.assertEquals(2, SearchFuncs.lsearch(8, a, 4, Integer::compareTo), "lsearch found");
        Assert.assertEquals(1, SearchFuncs.lsearch(3, a, 4, Integer::compareTo), "lsearch found again");

        Integer[] b = {5, 3, 8, 1, null, null};
        Assert.assertEquals(4, SearchFuncs.lsearch(9, b, 4, Integer::compareTo), "lsearch append");
        Assert.assertTrue(b[4] == 9, "lsearch appended value");
        Assert.assertEquals(5, SearchFuncs.lsearch(11, b, 5, Integer::compareTo), "lsearch append 2nd");
        Assert.assertTrue(b[5] == 11, "lsearch appended 2nd value");

        Integer[] full = {1, 2};
        Assert.assertEquals(-1, SearchFuncs.lsearch(3, full, 2, Integer::compareTo), "lsearch full miss");
        Assert.assertEquals(0, SearchFuncs.lsearch(1, full, 2, Integer::compareTo), "lsearch full hit");
        Assert.assertEquals(-1, SearchFuncs.lsearch(2, new Integer[0], 0, Integer::compareTo),
                "lsearch empty miss");
    }

    public static int run() {
        failures = 0;
        System.out.println("== SearchFuncsTest ==");
        check(SearchFuncsTest::testLfind);
        check(SearchFuncsTest::testLsearch);
        System.out.println("  " + (failures == 0 ? "PASS" : failures + " FAILURE(S)"));
        return failures;
    }
}
