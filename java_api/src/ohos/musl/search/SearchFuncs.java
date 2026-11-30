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

import java.util.Comparator;

/**
 * Java 版本的 {@code <search.h>} 线性查找接口。
 *
 * <p>对应 musl {@code src/search/lsearch.c} 的 {@code lfind} / {@code lsearch}。
 * C 版本通过 {@code void *base + size_t *nelp + size_t width} 操作未排序的一段
 * 内存，比较函数为函数指针；Java 侧映射为泛型数组 {@code T[] base} + 显式元素计数
 * {@code count} + {@link Comparator}。</p>
 *
 * <p>返回值统一为命中元素的下标；未找到时 {@code lfind} 返回 {@code -1}，
 * {@code lsearch} 在容量允许时追加并返回新元素下标，否则返回 {@code -1}。</p>
 */
public final class SearchFuncs {

    private SearchFuncs() {
        // 工具类，禁止实例化。
    }

    /**
     * {@code void *lfind(const void *key, const void *base, size_t *nelp,
     * size_t width, int (*compar)(const void *, const void *))}：在 {@code base[0..count)}
     * 中线性查找等于 {@code key} 的首个元素，不修改数组。
     *
     * <p>C 返回指向命中元素的指针、未命中返回 {@code NULL}；Java 返回下标，
     * 未命中返回 {@code -1}。</p>
     *
     * @param key   查找键
     * @param base  元素数组
     * @param count 参与查找的元素个数（从下标 0 起）
     * @param cmp   相等比较器（{@code compare == 0} 视为命中）
     * @param <T>   元素类型
     * @return 命中元素下标；未命中返回 {@code -1}
     */
    public static <T> int lfind(T key, T[] base, int count, Comparator<? super T> cmp) {
        for (int i = 0; i < count; i++) {
            if (cmp.compare(key, base[i]) == 0) {
                return i;
            }
        }
        return -1;
    }

    /**
     * {@code void *lsearch(const void *key, void *base, size_t *nelp,
     * size_t width, int (*compar)(const void *, const void *))}：线性查找；
     * 未命中时把 {@code key} 追加到末尾并令 {@code *nelp} 自增。
     *
     * <p>语义差异：musl 通过 {@code realloc} 扩展调用方内存，而 Java 数组长度固定，
     * 故此处接收显式 {@code count}，当 {@code count < base.length} 时写入
     * {@code base[count]} 并返回 {@code count}；数组已满时无法追加，返回 {@code -1}，
     * 由调用方负责扩容后重试。</p>
     *
     * @param key   查找键
     * @param base  元素数组（可能被就地写入一个追加元素）
     * @param count 当前有效元素个数
     * @param cmp   相等比较器
     * @param <T>   元素类型
     * @return 命中或追加元素的下标；数组已满返回 {@code -1}
     */
    public static <T> int lsearch(T key, T[] base, int count, Comparator<? super T> cmp) {
        int found = lfind(key, base, count, cmp);
        if (found >= 0) {
            return found;
        }
        if (count < base.length) {
            base[count] = key;
            return count;
        }
        return -1;
    }
}
