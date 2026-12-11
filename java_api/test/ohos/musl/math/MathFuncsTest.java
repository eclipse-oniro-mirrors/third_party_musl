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

package ohos.musl.math;

import ohos.musl.Assert;

/**
 * {@link MathFuncs}（math.h：sqrt/pow/floor/fabs/fmod/remainder/round/trunc/fmin/fmax/copysign/log2 等）的测试套件。
 */
public final class MathFuncsTest {

    private static final double EPS = 1e-12;

    private static int failures = 0;

    private MathFuncsTest() {
    }

    private static void check(Runnable r) {
        try {
            r.run();
        } catch (AssertionError e) {
            failures++;
            System.err.println("  FAIL " + e.getMessage());
        }
    }

    private static void testSqrt() {
        Assert.assertEquals(0.0, MathFuncs.sqrt(0.0), EPS, "sqrt(0)");
        Assert.assertEquals(1.0, MathFuncs.sqrt(1.0), EPS, "sqrt(1)");
        Assert.assertEquals(2.0, MathFuncs.sqrt(4.0), EPS, "sqrt(4)");
        Assert.assertEquals(3.0, MathFuncs.sqrt(9.0), EPS, "sqrt(9)");
        Assert.assertEquals(1.4142135623730951, MathFuncs.sqrt(2.0), 1e-15, "sqrt(2)");
        Assert.assertIsNaN(MathFuncs.sqrt(-1.0), "sqrt(-1) -> NaN");
        Assert.assertTrue(Double.isInfinite(MathFuncs.sqrt(Double.POSITIVE_INFINITY)),
                "sqrt(+inf) -> +inf");
        double negZero = MathFuncs.sqrt(-0.0);
        Assert.assertTrue(1.0 / negZero == Double.NEGATIVE_INFINITY, "sqrt(-0.0) -> -0.0");
    }

    private static void testPow() {
        Assert.assertEquals(1024.0, MathFuncs.pow(2.0, 10.0), EPS, "pow(2,10)");
        Assert.assertEquals(1.0, MathFuncs.pow(2.0, 0.0), EPS, "pow(2,0)");
        Assert.assertEquals(1.0, MathFuncs.pow(0.0, 0.0), EPS, "pow(0,0)");
        Assert.assertEquals(0.5, MathFuncs.pow(2.0, -1.0), EPS, "pow(2,-1)");
        Assert.assertEquals(4.0, MathFuncs.pow(-2.0, 2.0), EPS, "pow(-2,2)");
        Assert.assertEquals(2.0, MathFuncs.pow(4.0, 0.5), EPS, "pow(4,0.5)");
    }

    private static void testFloor() {
        Assert.assertEquals(3.0, MathFuncs.floor(3.7), EPS, "floor(3.7)");
        Assert.assertEquals(-4.0, MathFuncs.floor(-3.7), EPS, "floor(-3.7)");
        Assert.assertEquals(0.0, MathFuncs.floor(0.0), EPS, "floor(0.0)");
        Assert.assertEquals(3.0, MathFuncs.floor(3.0), EPS, "floor(3.0)");
        Assert.assertEquals(-1.0, MathFuncs.floor(-0.5), EPS, "floor(-0.5)");
    }

    private static void testFabs() {
        Assert.assertEquals(3.5, MathFuncs.fabs(-3.5), EPS, "fabs(-3.5)");
        Assert.assertEquals(3.5, MathFuncs.fabs(3.5), EPS, "fabs(3.5)");
        Assert.assertEquals(0.0, MathFuncs.fabs(-0.0), EPS, "fabs(-0.0)");
        Assert.assertIsNaN(MathFuncs.fabs(Double.NaN), "fabs(NaN) -> NaN");
        Assert.assertTrue(Double.isInfinite(MathFuncs.fabs(Double.NEGATIVE_INFINITY)),
                "fabs(-inf) -> +inf");
    }

    private static void testTrig() {
        Assert.assertEquals(0.0, MathFuncs.sin(0.0), EPS, "sin(0)");
        Assert.assertEquals(1.0, MathFuncs.sin(Math.PI / 2), EPS, "sin(pi/2)");
        Assert.assertEquals(1.0, MathFuncs.cos(0.0), EPS, "cos(0)");
        Assert.assertEquals(0.0, MathFuncs.tan(0.0), EPS, "tan(0)");
        Assert.assertEquals(Math.PI / 2, MathFuncs.asin(1.0), EPS, "asin(1)");
        Assert.assertEquals(0.0, MathFuncs.acos(1.0), EPS, "acos(1)");
        Assert.assertEquals(0.0, MathFuncs.atan(0.0), EPS, "atan(0)");
        Assert.assertEquals(Math.PI / 4, MathFuncs.atan(1.0), EPS, "atan(1)");
        Assert.assertEquals(Math.PI / 4, MathFuncs.atan2(1.0, 1.0), EPS, "atan2(1,1)");
        Assert.assertEquals(0.0, MathFuncs.atan2(0.0, 1.0), EPS, "atan2(0,1)");
    }

    private static void testExpLog() {
        Assert.assertEquals(1.0, MathFuncs.exp(0.0), EPS, "exp(0)");
        Assert.assertEquals(Math.E, MathFuncs.exp(1.0), EPS, "exp(1)");
        Assert.assertEquals(0.0, MathFuncs.log(1.0), EPS, "log(1)");
        Assert.assertEquals(1.0, MathFuncs.log(Math.E), EPS, "log(e)");
        Assert.assertEquals(0.0, MathFuncs.log10(1.0), EPS, "log10(1)");
        Assert.assertEquals(3.0, MathFuncs.log10(1000.0), EPS, "log10(1000)");
        Assert.assertEquals(0.0, MathFuncs.sinh(0.0), EPS, "sinh(0)");
    }

    private static void testCeilCbrtHypot() {
        Assert.assertEquals(3.0, MathFuncs.ceil(2.1), EPS, "ceil(2.1)");
        Assert.assertEquals(-2.0, MathFuncs.ceil(-2.9), EPS, "ceil(-2.9)");
        Assert.assertEquals(2.0, MathFuncs.ceil(2.0), EPS, "ceil(2.0)");
        Assert.assertEquals(3.0, MathFuncs.cbrt(27.0), EPS, "cbrt(27)");
        Assert.assertEquals(-3.0, MathFuncs.cbrt(-27.0), EPS, "cbrt(-27)");
        Assert.assertEquals(5.0, MathFuncs.hypot(3.0, 4.0), EPS, "hypot(3,4)");
    }

    private static void testFmod() {
        Assert.assertEquals(1.0, MathFuncs.fmod(5.0, 2.0), EPS, "fmod(5,2)");
        Assert.assertEquals(-1.0, MathFuncs.fmod(-5.0, 2.0), EPS, "fmod(-5,2)");
        Assert.assertEquals(1.0, MathFuncs.fmod(5.0, -2.0), EPS, "fmod(5,-2)");
        Assert.assertEquals(-1.0, MathFuncs.fmod(-5.0, -2.0), EPS, "fmod(-5,-2)");
        Assert.assertEquals(1.5, MathFuncs.fmod(5.5, 2.0), EPS, "fmod(5.5,2)");
        Assert.assertEquals(2.0, MathFuncs.fmod(7.0, 2.5), EPS, "fmod(7,2.5)");
        Assert.assertEquals(0.0, MathFuncs.fmod(0.0, 3.0), EPS, "fmod(0,3)");
        Assert.assertIsNaN(MathFuncs.fmod(5.0, 0.0), "fmod(x,0) -> NaN");
        Assert.assertEquals(5.0, MathFuncs.fmod(5.0, Double.POSITIVE_INFINITY), EPS, "fmod(x,inf)");
        Assert.assertIsNaN(MathFuncs.fmod(Double.POSITIVE_INFINITY, 2.0), "fmod(inf,x) -> NaN");
        double negZero = MathFuncs.fmod(-0.0, 3.0);
        Assert.assertTrue(1.0 / negZero == Double.NEGATIVE_INFINITY, "fmod(-0,3) -> -0.0");
    }

    private static void testRemainder() {
        Assert.assertEquals(1.0, MathFuncs.remainder(5.0, 2.0), EPS, "remainder(5,2)");
        Assert.assertEquals(1.0, MathFuncs.remainder(5.0, 4.0), EPS, "remainder(5,4)");
        Assert.assertEquals(-1.0, MathFuncs.remainder(5.0, 6.0), EPS, "remainder(5,6)");
        Assert.assertEquals(-1.0, MathFuncs.remainder(-5.0, 2.0), EPS, "remainder(-5,2)");
        Assert.assertEquals(0.0, MathFuncs.remainder(4.0, 2.0), EPS, "remainder(4,2)");
        // 商为半值时平局取偶：3/2 = 1.5 -> n=2
        Assert.assertEquals(-1.0, MathFuncs.remainder(3.0, 2.0), EPS, "remainder(3,2) ties-to-even");
        // 2/4 = 0.5 -> n=0（偶数）
        Assert.assertEquals(2.0, MathFuncs.remainder(2.0, 4.0), EPS, "remainder(2,4) ties-to-even");
        Assert.assertIsNaN(MathFuncs.remainder(5.0, 0.0), "remainder(x,0) -> NaN");
        Assert.assertEquals(5.0, MathFuncs.remainder(5.0, Double.POSITIVE_INFINITY), EPS, "remainder(x,inf)");
    }

    private static void testRound() {
        Assert.assertEquals(3.0, MathFuncs.round(3.2), EPS, "round(3.2)");
        Assert.assertEquals(3.0, MathFuncs.round(2.5), EPS, "round(2.5) half up");
        Assert.assertEquals(4.0, MathFuncs.round(3.5), EPS, "round(3.5) half up");
        Assert.assertEquals(-3.0, MathFuncs.round(-2.5), EPS, "round(-2.5) half away");
        Assert.assertEquals(-3.0, MathFuncs.round(-3.2), EPS, "round(-3.2)");
        Assert.assertEquals(-2.0, MathFuncs.round(-2.4), EPS, "round(-2.4)");
        Assert.assertEquals(0.0, MathFuncs.round(0.0), EPS, "round(0)");
        Assert.assertEquals(1.0, MathFuncs.round(0.5), EPS, "round(0.5) half up");
        Assert.assertEquals(-1.0, MathFuncs.round(-0.5), EPS, "round(-0.5) half away");
        Assert.assertEquals(1.0e300, MathFuncs.round(1.0e300), EPS, "round big");
        Assert.assertTrue(Double.isInfinite(MathFuncs.round(Double.POSITIVE_INFINITY)), "round(inf)");
        Assert.assertIsNaN(MathFuncs.round(Double.NaN), "round(NaN)");
    }

    private static void testTrunc() {
        Assert.assertEquals(3.0, MathFuncs.trunc(3.7), EPS, "trunc(3.7)");
        Assert.assertEquals(-3.0, MathFuncs.trunc(-3.7), EPS, "trunc(-3.7)");
        Assert.assertEquals(0.0, MathFuncs.trunc(0.0), EPS, "trunc(0)");
        Assert.assertEquals(0.0, MathFuncs.trunc(0.5), EPS, "trunc(0.5)");
        Assert.assertEquals(3.0, MathFuncs.trunc(3.0), EPS, "trunc(3.0)");
        double negZero = MathFuncs.trunc(-0.5);
        Assert.assertTrue(1.0 / negZero == Double.NEGATIVE_INFINITY, "trunc(-0.5) -> -0.0");
        Assert.assertTrue(Double.isInfinite(MathFuncs.trunc(Double.POSITIVE_INFINITY)), "trunc(inf)");
        Assert.assertIsNaN(MathFuncs.trunc(Double.NaN), "trunc(NaN)");
    }

    private static void testFminFmax() {
        Assert.assertEquals(2.0, MathFuncs.fmin(2.0, 5.0), EPS, "fmin(2,5)");
        Assert.assertEquals(-3.0, MathFuncs.fmin(2.0, -3.0), EPS, "fmin(2,-3)");
        Assert.assertEquals(5.0, MathFuncs.fmax(2.0, 5.0), EPS, "fmax(2,5)");
        Assert.assertEquals(2.0, MathFuncs.fmax(-3.0, 2.0), EPS, "fmax(-3,2)");
        // NaN 语义：任一为 NaN 返回另一值
        Assert.assertEquals(5.0, MathFuncs.fmin(Double.NaN, 5.0), EPS, "fmin(NaN,5)");
        Assert.assertEquals(5.0, MathFuncs.fmin(5.0, Double.NaN), EPS, "fmin(5,NaN)");
        Assert.assertEquals(5.0, MathFuncs.fmax(Double.NaN, 5.0), EPS, "fmax(NaN,5)");
        Assert.assertEquals(5.0, MathFuncs.fmax(5.0, Double.NaN), EPS, "fmax(5,NaN)");
        // ±0：fmin 取 -0，fmax 取 +0
        double negZero = MathFuncs.fmin(0.0, -0.0);
        Assert.assertTrue(1.0 / negZero == Double.NEGATIVE_INFINITY, "fmin(+0,-0) -> -0.0");
        double maxZero = MathFuncs.fmax(-0.0, 0.0);
        Assert.assertTrue(1.0 / maxZero == Double.POSITIVE_INFINITY, "fmax(-0,+0) -> +0.0");
        Assert.assertEquals(Double.NEGATIVE_INFINITY, MathFuncs.fmin(Double.NEGATIVE_INFINITY, 5.0),
                EPS, "fmin(-inf,5)");
        Assert.assertEquals(Double.POSITIVE_INFINITY, MathFuncs.fmax(Double.POSITIVE_INFINITY, 5.0),
                EPS, "fmax(inf,5)");
    }

    private static void testCopysign() {
        Assert.assertEquals(3.0, MathFuncs.copysign(3.0, 2.0), EPS, "copysign(3,2)");
        Assert.assertEquals(-3.0, MathFuncs.copysign(3.0, -2.0), EPS, "copysign(3,-2)");
        Assert.assertEquals(-3.0, MathFuncs.copysign(-3.0, -2.0), EPS, "copysign(-3,-2)");
        Assert.assertEquals(3.0, MathFuncs.copysign(-3.0, 2.0), EPS, "copysign(-3,2)");
        Assert.assertEquals(-3.0, MathFuncs.copysign(3.0, -0.0), EPS, "copysign(3,-0)");
        Assert.assertEquals(3.0, MathFuncs.copysign(3.0, Double.NaN), EPS, "copysign(3,NaN)");
        double negZero = MathFuncs.copysign(0.0, -1.0);
        Assert.assertTrue(1.0 / negZero == Double.NEGATIVE_INFINITY, "copysign(+0,-1) -> -0.0");
        double posZero = MathFuncs.copysign(-0.0, 1.0);
        Assert.assertTrue(1.0 / posZero == Double.POSITIVE_INFINITY, "copysign(-0,1) -> +0.0");
    }

    private static void testLog2() {
        Assert.assertEquals(0.0, MathFuncs.log2(1.0), EPS, "log2(1)");
        Assert.assertEquals(1.0, MathFuncs.log2(2.0), EPS, "log2(2)");
        Assert.assertEquals(3.0, MathFuncs.log2(8.0), EPS, "log2(8)");
        Assert.assertEquals(-1.0, MathFuncs.log2(0.5), EPS, "log2(0.5)");
        Assert.assertEquals(10.0, MathFuncs.log2(1024.0), EPS, "log2(1024)");
        Assert.assertEquals(Double.NEGATIVE_INFINITY, MathFuncs.log2(0.0), EPS, "log2(0) -> -inf");
        Assert.assertEquals(Double.POSITIVE_INFINITY, MathFuncs.log2(Double.POSITIVE_INFINITY),
                EPS, "log2(inf) -> +inf");
        Assert.assertIsNaN(MathFuncs.log2(-1.0), "log2(-1) -> NaN");
    }

    private static void testExpM1Log1pExp2() {
        Assert.assertEquals(0.0, MathFuncs.expm1(0.0), EPS, "expm1(0)");
        Assert.assertEquals(Math.E - 1.0, MathFuncs.expm1(1.0), EPS, "expm1(1)");
        Assert.assertEquals(0.0, MathFuncs.log1p(0.0), EPS, "log1p(0)");
        Assert.assertEquals(1.0, MathFuncs.log1p(Math.E - 1.0), EPS, "log1p(e-1)");
        Assert.assertEquals(Double.NEGATIVE_INFINITY, MathFuncs.log1p(-1.0), EPS, "log1p(-1) -> -inf");
        Assert.assertIsNaN(MathFuncs.log1p(-2.0), "log1p(-2) -> NaN");
        Assert.assertEquals(1.0, MathFuncs.exp2(0.0), EPS, "exp2(0)");
        Assert.assertEquals(2.0, MathFuncs.exp2(1.0), EPS, "exp2(1)");
        Assert.assertEquals(1024.0, MathFuncs.exp2(10.0), EPS, "exp2(10)");
        Assert.assertEquals(0.5, MathFuncs.exp2(-1.0), EPS, "exp2(-1)");
    }

    private static void testFma() {
        Assert.assertEquals(10.0, MathFuncs.fma(2.0, 3.0, 4.0), EPS, "fma(2,3,4)");
        Assert.assertEquals(7.0, MathFuncs.fma(2.0, 3.0, 1.0), EPS, "fma(2,3,1)");
        Assert.assertEquals(-1.5, MathFuncs.fma(-1.0, 2.0, 0.5), EPS, "fma(-1,2,0.5)");
        Assert.assertEquals(0.0, MathFuncs.fma(0.0, 1.0, 0.0), EPS, "fma(0,1,0)");
    }

    private static void testNextAfter() {
        Assert.assertEquals(Math.nextUp(1.0), MathFuncs.nextafter(1.0, 2.0), 0.0, "nextafter(1,2)");
        Assert.assertEquals(Math.nextDown(1.0), MathFuncs.nextafter(1.0, 0.0), 0.0, "nextafter(1,0)");
        Assert.assertEquals(Double.MIN_VALUE, MathFuncs.nextafter(0.0, 1.0), 0.0, "nextafter(0,+1)");
        Assert.assertEquals(-Double.MIN_VALUE, MathFuncs.nextafter(0.0, -1.0), 0.0, "nextafter(0,-1)");
        Assert.assertEquals(1.0, MathFuncs.nextafter(1.0, 1.0), 0.0, "nextafter(x,x)");
        Assert.assertEquals(Double.POSITIVE_INFINITY, MathFuncs.nextUp(Double.POSITIVE_INFINITY),
                0.0, "nextUp(inf)");
        Assert.assertEquals(Double.MIN_VALUE, MathFuncs.nextUp(0.0), 0.0, "nextUp(0)");
        Assert.assertEquals(-Double.MIN_VALUE, MathFuncs.nextDown(0.0), 0.0, "nextDown(0)");
        Assert.assertEquals(0.9999999999999999, MathFuncs.nextDown(1.0), 0.0, "nextDown(1)");
    }

    private static void testScalbn() {
        Assert.assertEquals(1.0, MathFuncs.scalbn(1.0, 0), EPS, "scalbn(1,0)");
        Assert.assertEquals(1024.0, MathFuncs.scalbn(1.0, 10), EPS, "scalbn(1,10)");
        Assert.assertEquals(3.0, MathFuncs.scalbn(1.5, 1), EPS, "scalbn(1.5,1)");
        Assert.assertEquals(0.5, MathFuncs.scalbn(1.0, -1), EPS, "scalbn(1,-1)");
    }

    private static void testIlogbLogb() {
        Assert.assertEquals(Integer.MIN_VALUE, MathFuncs.ilogb(0.0), "ilogb(0)");
        Assert.assertEquals(Integer.MAX_VALUE, MathFuncs.ilogb(Double.NaN), "ilogb(NaN)");
        Assert.assertEquals(Integer.MAX_VALUE, MathFuncs.ilogb(Double.POSITIVE_INFINITY), "ilogb(inf)");
        Assert.assertEquals(0, MathFuncs.ilogb(1.0), "ilogb(1)");
        Assert.assertEquals(1, MathFuncs.ilogb(2.0), "ilogb(2)");
        Assert.assertEquals(3, MathFuncs.ilogb(8.0), "ilogb(8)");
        Assert.assertEquals(-1, MathFuncs.ilogb(0.5), "ilogb(0.5)");
        Assert.assertEquals(-1022, MathFuncs.ilogb(Double.MIN_NORMAL), "ilogb(MIN_NORMAL)");
        Assert.assertEquals(-1074, MathFuncs.ilogb(Double.MIN_VALUE), "ilogb(MIN_VALUE)");

        Assert.assertEquals(0.0, MathFuncs.logb(1.0), EPS, "logb(1)");
        Assert.assertEquals(3.0, MathFuncs.logb(8.0), EPS, "logb(8)");
        Assert.assertEquals(3.0, MathFuncs.logb(-8.0), EPS, "logb(-8)");
        Assert.assertEquals(-1.0, MathFuncs.logb(0.5), EPS, "logb(0.5)");
        Assert.assertEquals(-1074.0, MathFuncs.logb(Double.MIN_VALUE), EPS, "logb(MIN_VALUE)");
        Assert.assertEquals(Double.NEGATIVE_INFINITY, MathFuncs.logb(0.0), EPS, "logb(0) -> -inf");
        Assert.assertEquals(Double.POSITIVE_INFINITY, MathFuncs.logb(Double.POSITIVE_INFINITY),
                EPS, "logb(inf) -> +inf");
        Assert.assertIsNaN(MathFuncs.logb(Double.NaN), "logb(NaN) -> NaN");
    }

    private static void testFdim() {
        Assert.assertEquals(1.0, MathFuncs.fdim(3.0, 2.0), EPS, "fdim(3,2)");
        Assert.assertEquals(0.0, MathFuncs.fdim(2.0, 3.0), EPS, "fdim(2,3)");
        Assert.assertEquals(0.0, MathFuncs.fdim(3.0, 3.0), EPS, "fdim(3,3)");
        Assert.assertEquals(0.0, MathFuncs.fdim(-3.0, -2.0), EPS, "fdim(-3,-2)");
        Assert.assertEquals(1.0, MathFuncs.fdim(-2.0, -3.0), EPS, "fdim(-2,-3)");
        Assert.assertEquals(Double.POSITIVE_INFINITY, MathFuncs.fdim(Double.POSITIVE_INFINITY, 2.0),
                EPS, "fdim(inf,2)");
        Assert.assertEquals(0.0, MathFuncs.fdim(2.0, Double.POSITIVE_INFINITY), EPS, "fdim(2,inf)");
        Assert.assertIsNaN(MathFuncs.fdim(Double.NaN, 2.0), "fdim(NaN,2) -> NaN");
        Assert.assertIsNaN(MathFuncs.fdim(2.0, Double.NaN), "fdim(2,NaN) -> NaN");
    }

    private static void testRintRoundL() {
        Assert.assertEquals(2.0, MathFuncs.rint(2.5), EPS, "rint(2.5) ties-to-even");
        Assert.assertEquals(4.0, MathFuncs.rint(3.5), EPS, "rint(3.5) ties-to-even");
        Assert.assertEquals(2.0, MathFuncs.rint(2.4), EPS, "rint(2.4)");
        Assert.assertEquals(-2.0, MathFuncs.rint(-2.5), EPS, "rint(-2.5) ties-to-even");

        Assert.assertEquals(3L, MathFuncs.lround(2.5), "lround(2.5)");
        Assert.assertEquals(-3L, MathFuncs.lround(-2.5), "lround(-2.5)");
        Assert.assertEquals(2L, MathFuncs.lround(2.4), "lround(2.4)");
        Assert.assertEquals(3L, MathFuncs.llround(2.6), "llround(2.6)");

        Assert.assertEquals(2L, MathFuncs.lrint(2.5), "lrint(2.5) ties-to-even");
        Assert.assertEquals(4L, MathFuncs.lrint(3.5), "lrint(3.5) ties-to-even");
        Assert.assertEquals(-2L, MathFuncs.lrint(-2.5), "lrint(-2.5) ties-to-even");
        Assert.assertEquals(4L, MathFuncs.llrint(3.5), "llrint(3.5)");
    }

    private static void testFrexpLdexpModf() {
        MathFuncs.Frexp f = MathFuncs.frexp(1.0);
        Assert.assertEquals(0.5, f.mantissa, EPS, "frexp(1).mantissa");
        Assert.assertEquals(1, f.exp, "frexp(1).exp");
        f = MathFuncs.frexp(8.0);
        Assert.assertEquals(0.5, f.mantissa, EPS, "frexp(8).mantissa");
        Assert.assertEquals(4, f.exp, "frexp(8).exp");
        f = MathFuncs.frexp(0.5);
        Assert.assertEquals(0.5, f.mantissa, EPS, "frexp(0.5).mantissa");
        Assert.assertEquals(0, f.exp, "frexp(0.5).exp");
        f = MathFuncs.frexp(-8.0);
        Assert.assertEquals(-0.5, f.mantissa, EPS, "frexp(-8).mantissa");
        Assert.assertEquals(4, f.exp, "frexp(-8).exp");
        f = MathFuncs.frexp(0.0);
        Assert.assertEquals(0.0, f.mantissa, EPS, "frexp(0).mantissa");
        Assert.assertEquals(0, f.exp, "frexp(0).exp");
        f = MathFuncs.frexp(Double.POSITIVE_INFINITY);
        Assert.assertTrue(Double.isInfinite(f.mantissa), "frexp(inf).mantissa");
        Assert.assertEquals(0, f.exp, "frexp(inf).exp");
        Assert.assertIsNaN(MathFuncs.frexp(Double.NaN).mantissa, "frexp(NaN).mantissa");

        Assert.assertEquals(1.0, MathFuncs.ldexp(0.5, 1), EPS, "ldexp(0.5,1)");
        Assert.assertEquals(1024.0, MathFuncs.ldexp(1.0, 10), EPS, "ldexp(1,10)");
        Assert.assertEquals(1.5, MathFuncs.ldexp(3.0, -1), EPS, "ldexp(3,-1)");

        MathFuncs.Modf m = MathFuncs.modf(3.7);
        Assert.assertEquals(3.0, m.integral, EPS, "modf(3.7).integral");
        Assert.assertEquals(0.7, m.frac, 1e-12, "modf(3.7).frac");
        m = MathFuncs.modf(-3.7);
        Assert.assertEquals(-3.0, m.integral, EPS, "modf(-3.7).integral");
        Assert.assertEquals(-0.7, m.frac, 1e-12, "modf(-3.7).frac");
        m = MathFuncs.modf(0.0);
        Assert.assertEquals(0.0, m.integral, EPS, "modf(0).integral");
        Assert.assertEquals(0.0, m.frac, EPS, "modf(0).frac");
        m = MathFuncs.modf(Double.POSITIVE_INFINITY);
        Assert.assertTrue(Double.isInfinite(m.integral), "modf(inf).integral");
        Assert.assertTrue(Double.isInfinite(m.frac), "modf(inf).frac");
    }

    private static void testPredicates() {
        Assert.assertTrue(MathFuncs.isnan(Double.NaN), "isnan(NaN)");
        Assert.assertTrue(!MathFuncs.isnan(1.0), "isnan(1.0) false");
        Assert.assertTrue(MathFuncs.isinf(Double.POSITIVE_INFINITY), "isinf(+inf)");
        Assert.assertTrue(MathFuncs.isinf(Double.NEGATIVE_INFINITY), "isinf(-inf)");
        Assert.assertTrue(!MathFuncs.isinf(1.0), "isinf(1.0) false");
        Assert.assertTrue(MathFuncs.isfinite(1.0), "isfinite(1.0)");
        Assert.assertTrue(!MathFuncs.isfinite(Double.POSITIVE_INFINITY), "isfinite(inf) false");
        Assert.assertTrue(!MathFuncs.isfinite(Double.NaN), "isfinite(NaN) false");
        Assert.assertTrue(MathFuncs.isnormal(1.0), "isnormal(1.0)");
        Assert.assertTrue(MathFuncs.isnormal(Double.MIN_NORMAL), "isnormal(MIN_NORMAL)");
        Assert.assertTrue(!MathFuncs.isnormal(0.0), "isnormal(0) false");
        Assert.assertTrue(!MathFuncs.isnormal(Double.MIN_VALUE), "isnormal(MIN_VALUE) false");
        Assert.assertTrue(!MathFuncs.isnormal(Double.POSITIVE_INFINITY), "isnormal(inf) false");
        Assert.assertTrue(!MathFuncs.isnormal(Double.NaN), "isnormal(NaN) false");
        Assert.assertTrue(MathFuncs.signbit(-1.0), "signbit(-1)");
        Assert.assertTrue(MathFuncs.signbit(-0.0), "signbit(-0)");
        Assert.assertTrue(MathFuncs.signbit(Double.NEGATIVE_INFINITY), "signbit(-inf)");
        Assert.assertTrue(!MathFuncs.signbit(1.0), "signbit(+1) false");
        Assert.assertTrue(!MathFuncs.signbit(0.0), "signbit(+0) false");
    }

    private static void testCompareMacros() {
        Assert.assertTrue(MathFuncs.isgreater(3.0, 2.0), "isgreater(3,2)");
        Assert.assertTrue(!MathFuncs.isgreater(2.0, 3.0), "isgreater(2,3) false");
        Assert.assertTrue(!MathFuncs.isgreater(Double.NaN, 2.0), "isgreater(NaN,2) false");
        Assert.assertTrue(MathFuncs.isgreaterequal(3.0, 3.0), "isgreaterequal(3,3)");
        Assert.assertTrue(!MathFuncs.isgreaterequal(2.0, 3.0), "isgreaterequal(2,3) false");
        Assert.assertTrue(MathFuncs.isless(2.0, 3.0), "isless(2,3)");
        Assert.assertTrue(!MathFuncs.isless(Double.NaN, 3.0), "isless(NaN,3) false");
        Assert.assertTrue(MathFuncs.islessequal(2.0, 2.0), "islessequal(2,2)");
        Assert.assertTrue(MathFuncs.islessgreater(2.0, 3.0), "islessgreater(2,3)");
        Assert.assertTrue(!MathFuncs.islessgreater(2.0, 2.0), "islessgreater(2,2) false");
        Assert.assertTrue(!MathFuncs.islessgreater(Double.NaN, 2.0), "islessgreater(NaN,2) false");
        Assert.assertTrue(MathFuncs.isunordered(Double.NaN, 2.0), "isunordered(NaN,2)");
        Assert.assertTrue(MathFuncs.isunordered(2.0, Double.NaN), "isunordered(2,NaN)");
        Assert.assertTrue(!MathFuncs.isunordered(2.0, 3.0), "isunordered(2,3) false");

        Assert.assertEquals(MathFuncs.FP_NAN, MathFuncs.fpclassify(Double.NaN), "fpclassify NaN");
        Assert.assertEquals(MathFuncs.FP_INFINITE, MathFuncs.fpclassify(Double.POSITIVE_INFINITY),
                "fpclassify inf");
        Assert.assertEquals(MathFuncs.FP_ZERO, MathFuncs.fpclassify(0.0), "fpclassify 0");
        Assert.assertEquals(MathFuncs.FP_ZERO, MathFuncs.fpclassify(-0.0), "fpclassify -0");
        Assert.assertEquals(MathFuncs.FP_SUBNORMAL, MathFuncs.fpclassify(Double.MIN_VALUE),
                "fpclassify subnormal");
        Assert.assertEquals(MathFuncs.FP_NORMAL, MathFuncs.fpclassify(1.0), "fpclassify normal");
    }

    private static void testScalblnNanRemquoExp10() {
        Assert.assertEquals(1024.0, MathFuncs.scalbln(1.0, 10), EPS, "scalbln(1,10)");
        Assert.assertEquals(0.5, MathFuncs.scalbln(1.0, -1), EPS, "scalbln(1,-1)");
        Assert.assertIsNaN(MathFuncs.nan(""), "nan(\"\")");
        Assert.assertEquals(100.0, MathFuncs.exp10(2.0), EPS, "exp10(2)");
        Assert.assertEquals(0.001, MathFuncs.exp10(-3.0), EPS, "exp10(-3)");

        MathFuncs.Remquo r = MathFuncs.remquo(5.0, 2.0);
        Assert.assertEquals(1.0, r.rem, EPS, "remquo(5,2).rem");
        Assert.assertEquals(2, r.quo, "remquo(5,2).quo");
        r = MathFuncs.remquo(3.0, 2.0);
        Assert.assertEquals(-1.0, r.rem, EPS, "remquo(3,2).rem");
        Assert.assertEquals(2, r.quo, "remquo(3,2).quo");
    }

    private static void testFloatVariants() {
        Assert.assertEquals(2.0f, MathFuncs.sqrtf(4.0f), 1e-6f, "sqrtf(4)");
        Assert.assertEquals(1024.0f, MathFuncs.powf(2.0f, 10.0f), 1e-3f, "powf(2,10)");
        Assert.assertEquals(3.5f, MathFuncs.fabsf(-3.5f), 1e-6f, "fabsf(-3.5)");
        Assert.assertEquals(3.0f, MathFuncs.floorf(3.7f), 1e-6f, "floorf(3.7)");
        Assert.assertEquals(3.0f, MathFuncs.ceilf(2.1f), 1e-6f, "ceilf(2.1)");
        Assert.assertEquals(1.0f, MathFuncs.fmodf(5.0f, 2.0f), 1e-6f, "fmodf(5,2)");
        Assert.assertEquals(2.0f, MathFuncs.fminf(2.0f, 5.0f), 1e-6f, "fminf(2,5)");
        Assert.assertEquals(5.0f, MathFuncs.fmaxf(2.0f, 5.0f), 1e-6f, "fmaxf(2,5)");
        Assert.assertEquals(-3.0f, MathFuncs.copysignf(3.0f, -2.0f), 1e-6f, "copysignf(3,-2)");
        Assert.assertEquals(5.0f, MathFuncs.hypotf(3.0f, 4.0f), 1e-6f, "hypotf(3,4)");
        Assert.assertEquals(3.0f, MathFuncs.cbrtf(27.0f), 1e-6f, "cbrtf(27)");
        Assert.assertEquals(3.0f, MathFuncs.roundf(2.5f), 1e-6f, "roundf(2.5)");
        Assert.assertEquals(3.0f, MathFuncs.truncf(3.7f), 1e-6f, "truncf(3.7)");
        Assert.assertEquals(Math.E, MathFuncs.expf(1.0f), 1e-6f, "expf(1)");
        Assert.assertEquals(4.0f, MathFuncs.exp2f(2.0f), 1e-6f, "exp2f(2)");
        Assert.assertEquals(0.0f, MathFuncs.expm1f(0.0f), 1e-6f, "expm1f(0)");
        Assert.assertEquals(1.0f, MathFuncs.logf((float) Math.E), 1e-6f, "logf(e)");
        Assert.assertEquals(3.0f, MathFuncs.log2f(8.0f), 1e-6f, "log2f(8)");
        Assert.assertEquals(3.0f, MathFuncs.log10f(1000.0f), 1e-6f, "log10f(1000)");
        Assert.assertEquals(0.0f, MathFuncs.log1pf(0.0f), 1e-6f, "log1pf(0)");
        Assert.assertEquals(0.0f, MathFuncs.sinf(0.0f), 1e-6f, "sinf(0)");
        Assert.assertEquals(1.0f, MathFuncs.cosf(0.0f), 1e-6f, "cosf(0)");
        Assert.assertEquals(0.0f, MathFuncs.tanf(0.0f), 1e-6f, "tanf(0)");
        Assert.assertEquals(0.0f, MathFuncs.sinhf(0.0f), 1e-6f, "sinhf(0)");
        Assert.assertEquals(1.0f, MathFuncs.coshf(0.0f), 1e-6f, "coshf(0)");
        Assert.assertEquals(0.0f, MathFuncs.tanhf(0.0f), 1e-6f, "tanhf(0)");
        Assert.assertEquals(Math.PI / 2, MathFuncs.asinf(1.0f), 1e-6f, "asinf(1)");
        Assert.assertEquals(0.0f, MathFuncs.acosf(1.0f), 1e-6f, "acosf(1)");
        Assert.assertEquals(0.0f, MathFuncs.atanf(0.0f), 1e-6f, "atanf(0)");
        Assert.assertEquals(Math.PI / 4, MathFuncs.atan2f(1.0f, 1.0f), 1e-6f, "atan2f(1,1)");
        Assert.assertEquals(2.0f, MathFuncs.rintf(2.5f), 1e-6f, "rintf(2.5)");
        Assert.assertEquals(1.0f, MathFuncs.fdimf(3.0f, 2.0f), 1e-6f, "fdimf(3,2)");
        Assert.assertEquals(0.0f, MathFuncs.fdimf(2.0f, 3.0f), 1e-6f, "fdimf(2,3)");
        Assert.assertEquals(Math.nextUp(1.0f), MathFuncs.nextafterf(1.0f, 2.0f), 0.0f,
                "nextafterf(1,2)");
        Assert.assertEquals(1.0f, MathFuncs.remainderf(5.0f, 2.0f), 1e-6f, "remainderf(5,2)");
        Assert.assertEquals(10.0f, MathFuncs.fmaf(2.0f, 3.0f, 4.0f), 1e-6f, "fmaf(2,3,4)");
        Assert.assertEquals(1024.0f, MathFuncs.scalbnf(1.0f, 10), 1e-6f, "scalbnf(1,10)");
        Assert.assertEquals(0.5f, MathFuncs.ldexpf(1.0f, -1), 1e-6f, "ldexpf(1,-1)");
        Assert.assertEquals(2.0f, MathFuncs.nearbyintf(2.5f), 1e-6f, "nearbyintf(2.5)");
        Assert.assertEquals(1, MathFuncs.ilogbf(2.0f), "ilogbf(2)");
        Assert.assertEquals(Integer.MIN_VALUE, MathFuncs.ilogbf(0.0f), "ilogbf(0)");
        Assert.assertEquals(3.0f, MathFuncs.logbf(8.0f), 1e-6f, "logbf(8)");
        Assert.assertEquals(1024.0f, MathFuncs.scalblnf(1.0f, 10), 1e-6f, "scalblnf(1,10)");
        Assert.assertEquals(100.0f, MathFuncs.exp10f(2.0f), 1e-5f, "exp10f(2)");
        Assert.assertIsNaN(MathFuncs.nanf(""), "nanf(\"\")");
        Assert.assertEquals(Math.nextUp(1.0f), MathFuncs.nextupf(1.0f), 0.0f, "nextupf(1)");
        Assert.assertEquals(Math.nextDown(1.0f), MathFuncs.nextdownf(1.0f), 0.0f, "nextdownf(1)");

        MathFuncs.Frexp f = MathFuncs.frexpf(8.0f);
        Assert.assertEquals(0.5f, f.mantissa, 1e-6f, "frexpf(8).mantissa");
        Assert.assertEquals(4, f.exp, "frexpf(8).exp");
        MathFuncs.Modf m = MathFuncs.modff(3.7f);
        Assert.assertEquals(3.0f, m.integral, 1e-6f, "modff(3.7).integral");
        MathFuncs.Remquo r = MathFuncs.remquof(5.0f, 2.0f);
        Assert.assertEquals(1.0f, r.rem, 1e-6f, "remquof(5,2).rem");
        Assert.assertEquals(2, r.quo, "remquof(5,2).quo");
        Assert.assertEquals(2.0, MathFuncs.nearbyint(2.5), EPS, "nearbyint(2.5)");
    }

    private static void testFrexpRoundTrip() {
        java.util.Random rnd = new java.util.Random(20261123);
        for (int t = 0; t < 500; t++) {
            double x = Math.scalb(rnd.nextDouble() * 2.0 - 1.0, rnd.nextInt(200) - 100);
            if (x == 0.0) {
                x = 1.0;
            }
            MathFuncs.Frexp f = MathFuncs.frexp(x);
            double back = MathFuncs.ldexp(f.mantissa, f.exp);
            Assert.assertEquals(1.0, back / x, 1e-12, "frexp roundtrip");
        }
    }

    private static void testModfRoundTrip() {
        java.util.Random rnd = new java.util.Random(20261125);
        for (int t = 0; t < 500; t++) {
            double x = Math.scalb(rnd.nextDouble() * 200.0 - 100.0, rnd.nextInt(40) - 20);
            MathFuncs.Modf m = MathFuncs.modf(x);
            Assert.assertEquals(x, m.frac + m.integral, 1e-9, "modf roundtrip");
            Assert.assertEquals(MathFuncs.trunc(x), m.integral, 1e-9, "modf integral == trunc");
        }
    }

    private static void testSpecialFunctions() {
        Assert.assertEquals(0.0, MathFuncs.erf(0.0), EPS, "erf(0)");
        Assert.assertEquals(0.8427007929497149, MathFuncs.erf(1.0), 1e-6, "erf(1)");
        Assert.assertEquals(0.9953222650189527, MathFuncs.erf(2.0), 1e-6, "erf(2)");
        Assert.assertEquals(-MathFuncs.erf(1.0), MathFuncs.erf(-1.0), EPS, "erf(-1) odd");
        Assert.assertEquals(1.0, MathFuncs.erf(Double.POSITIVE_INFINITY), EPS, "erf(inf)");
        Assert.assertIsNaN(MathFuncs.erf(Double.NaN), "erf(NaN)");

        Assert.assertEquals(1.0, MathFuncs.erfc(0.0), EPS, "erfc(0)");
        Assert.assertEquals(0.15729920705028513, MathFuncs.erfc(1.0), 1e-6, "erfc(1)");
        Assert.assertEquals(0.004677734981047266, MathFuncs.erfc(2.0), 1e-6, "erfc(2)");
        Assert.assertEquals(2.0, MathFuncs.erfc(Double.NEGATIVE_INFINITY), EPS, "erfc(-inf)");

        Assert.assertEquals(1.0, MathFuncs.tgamma(1.0), 1e-6, "tgamma(1)");
        Assert.assertEquals(1.0, MathFuncs.tgamma(2.0), 1e-6, "tgamma(2)");
        Assert.assertEquals(24.0, MathFuncs.tgamma(5.0), 1e-5, "tgamma(5)");
        Assert.assertEquals(Math.sqrt(Math.PI), MathFuncs.tgamma(0.5), 1e-6, "tgamma(0.5)");
        Assert.assertEquals(-2.0 * Math.sqrt(Math.PI), MathFuncs.tgamma(-0.5), 1e-6, "tgamma(-0.5)");
        Assert.assertEquals(Double.POSITIVE_INFINITY, MathFuncs.tgamma(0.0), EPS, "tgamma(+0)");
        Assert.assertIsNaN(MathFuncs.tgamma(-1.0), "tgamma(-1) pole");

        Assert.assertEquals(0.0, MathFuncs.lgamma(1.0), 1e-6, "lgamma(1)");
        Assert.assertEquals(0.0, MathFuncs.lgamma(2.0), 1e-6, "lgamma(2)");
        Assert.assertEquals(Math.log(24.0), MathFuncs.lgamma(5.0), 1e-5, "lgamma(5)");
        Assert.assertEquals(Math.log(Math.sqrt(Math.PI)), MathFuncs.lgamma(0.5), 1e-6, "lgamma(0.5)");
        Assert.assertEquals(Double.POSITIVE_INFINITY, MathFuncs.lgamma(0.0), EPS, "lgamma(0)");

        Assert.assertEquals((float) MathFuncs.erf(1.0), MathFuncs.erff(1.0f), 1e-6f, "erff(1)");
        Assert.assertEquals((float) MathFuncs.erfc(1.0), MathFuncs.erfcf(1.0f), 1e-6f, "erfcf(1)");
        Assert.assertEquals(24.0f, MathFuncs.tgammaf(5.0f), 1e-3f, "tgammaf(5)");
        Assert.assertEquals((float) Math.log(24.0), MathFuncs.lgammaf(5.0f), 1e-4f, "lgammaf(5)");
    }

    private static void testAsinhAcoshAtanh() {
        Assert.assertEquals(0.0, MathFuncs.asinh(0.0), EPS, "asinh(0)");
        Assert.assertEquals(0.48121182505960347, MathFuncs.asinh(0.5), EPS, "asinh(0.5)");
        Assert.assertEquals(1.4436354751788103, MathFuncs.asinh(2.0), EPS, "asinh(2)");
        Assert.assertEquals(5.298342365610589, MathFuncs.asinh(100.0), EPS, "asinh(100)");
        Assert.assertEquals(-1.8184464592320668, MathFuncs.asinh(-3.0), EPS, "asinh(-3)");
        Assert.assertEquals(1e-10, MathFuncs.asinh(1e-10), 1e-20, "asinh(1e-10) 小量级");
        Assert.assertEquals(691.4686750787737, MathFuncs.asinh(1e300), 1e-9, "asinh(1e300) 大量级");
        Assert.assertEquals(Double.POSITIVE_INFINITY, MathFuncs.asinh(Double.POSITIVE_INFINITY), EPS, "asinh(+inf)");
        Assert.assertEquals(Double.NEGATIVE_INFINITY, MathFuncs.asinh(Double.NEGATIVE_INFINITY), EPS, "asinh(-inf)");
        double asinhNegZero = MathFuncs.asinh(-0.0);
        Assert.assertTrue(1.0 / asinhNegZero == Double.NEGATIVE_INFINITY, "asinh(-0) -> -0");
        Assert.assertIsNaN(MathFuncs.asinh(Double.NaN), "asinh(NaN)");

        Assert.assertEquals(0.0, MathFuncs.acosh(1.0), EPS, "acosh(1)");
        Assert.assertEquals(0.9624236501192069, MathFuncs.acosh(1.5), EPS, "acosh(1.5)");
        Assert.assertEquals(1.3169578969248168, MathFuncs.acosh(2.0), EPS, "acosh(2)");
        Assert.assertEquals(2.9932228461263808, MathFuncs.acosh(10.0), EPS, "acosh(10)");
        Assert.assertEquals(691.4686750787737, MathFuncs.acosh(1e300), 1e-9, "acosh(1e300) 大量级");
        Assert.assertEquals(Double.POSITIVE_INFINITY, MathFuncs.acosh(Double.POSITIVE_INFINITY), EPS, "acosh(+inf)");
        Assert.assertIsNaN(MathFuncs.acosh(0.5), "acosh(0.5<1) -> NaN");
        Assert.assertIsNaN(MathFuncs.acosh(-1.0), "acosh(-1) -> NaN");
        Assert.assertIsNaN(MathFuncs.acosh(Double.NaN), "acosh(NaN)");

        Assert.assertEquals(0.0, MathFuncs.atanh(0.0), EPS, "atanh(0)");
        Assert.assertEquals(0.5493061443340549, MathFuncs.atanh(0.5), EPS, "atanh(0.5)");
        Assert.assertEquals(-0.5493061443340549, MathFuncs.atanh(-0.5), EPS, "atanh(-0.5)");
        Assert.assertEquals(1.4722194895832204, MathFuncs.atanh(0.9), EPS, "atanh(0.9)");
        Assert.assertEquals(1.0000000000333334e-05, MathFuncs.atanh(1e-5), 1e-17, "atanh(1e-5) 小量级");
        Assert.assertEquals(Double.POSITIVE_INFINITY, MathFuncs.atanh(1.0), EPS, "atanh(1) -> +inf");
        Assert.assertEquals(Double.NEGATIVE_INFINITY, MathFuncs.atanh(-1.0), EPS, "atanh(-1) -> -inf");
        double atanhNegZero = MathFuncs.atanh(-0.0);
        Assert.assertTrue(1.0 / atanhNegZero == Double.NEGATIVE_INFINITY, "atanh(-0) -> -0");
        Assert.assertIsNaN(MathFuncs.atanh(2.0), "atanh(2) -> NaN");
        Assert.assertIsNaN(MathFuncs.atanh(-2.0), "atanh(-2) -> NaN");
        Assert.assertIsNaN(MathFuncs.atanh(Double.NaN), "atanh(NaN)");

        Assert.assertEquals((float) MathFuncs.asinh(0.5), MathFuncs.asinhf(0.5f), 1e-7, "asinhf(0.5)");
        Assert.assertEquals((float) MathFuncs.acosh(1.5), MathFuncs.acoshf(1.5f), 1e-7, "acoshf(1.5)");
        Assert.assertEquals((float) MathFuncs.atanh(0.5), MathFuncs.atanhf(0.5f), 1e-7, "atanhf(0.5)");
    }

    private static void testSincos() {
        MathFuncs.Sincos s = MathFuncs.sincos(1.0);
        Assert.assertEquals(Math.sin(1.0), s.sin, EPS, "sincos(1).sin");
        Assert.assertEquals(Math.cos(1.0), s.cos, EPS, "sincos(1).cos");
        MathFuncs.Sincos zero = MathFuncs.sincos(0.0);
        Assert.assertEquals(0.0, zero.sin, EPS, "sincos(0).sin");
        Assert.assertEquals(1.0, zero.cos, EPS, "sincos(0).cos");
        MathFuncs.Sincos inf = MathFuncs.sincos(Double.POSITIVE_INFINITY);
        Assert.assertIsNaN(inf.sin, "sincos(+inf).sin -> NaN");
        Assert.assertIsNaN(inf.cos, "sincos(+inf).cos -> NaN");
        MathFuncs.Sincos nan = MathFuncs.sincos(Double.NaN);
        Assert.assertIsNaN(nan.sin, "sincos(NaN).sin -> NaN");
        Assert.assertIsNaN(nan.cos, "sincos(NaN).cos -> NaN");
        MathFuncs.Sincos sf = MathFuncs.sincosf(1.0f);
        Assert.assertEquals((float) Math.sin(1.0), sf.sin, 1e-7, "sincosf(1).sin");
        Assert.assertEquals((float) Math.cos(1.0), sf.cos, 1e-7, "sincosf(1).cos");
    }

    public static int run() {
        failures = 0;
        System.out.println("== MathFuncsTest ==");
        check(MathFuncsTest::testSqrt);
        check(MathFuncsTest::testPow);
        check(MathFuncsTest::testFloor);
        check(MathFuncsTest::testFabs);
        check(MathFuncsTest::testTrig);
        check(MathFuncsTest::testExpLog);
        check(MathFuncsTest::testCeilCbrtHypot);
        check(MathFuncsTest::testFmod);
        check(MathFuncsTest::testRemainder);
        check(MathFuncsTest::testRound);
        check(MathFuncsTest::testTrunc);
        check(MathFuncsTest::testFminFmax);
        check(MathFuncsTest::testCopysign);
        check(MathFuncsTest::testLog2);
        check(MathFuncsTest::testExpM1Log1pExp2);
        check(MathFuncsTest::testFma);
        check(MathFuncsTest::testNextAfter);
        check(MathFuncsTest::testScalbn);
        check(MathFuncsTest::testIlogbLogb);
        check(MathFuncsTest::testFdim);
        check(MathFuncsTest::testRintRoundL);
        check(MathFuncsTest::testFrexpLdexpModf);
        check(MathFuncsTest::testPredicates);
        check(MathFuncsTest::testCompareMacros);
        check(MathFuncsTest::testScalblnNanRemquoExp10);
        check(MathFuncsTest::testFloatVariants);
        check(MathFuncsTest::testSpecialFunctions);
        check(MathFuncsTest::testFrexpRoundTrip);
        check(MathFuncsTest::testModfRoundTrip);
        check(MathFuncsTest::testAsinhAcoshAtanh);
        check(MathFuncsTest::testSincos);
        System.out.println("  " + (failures == 0 ? "PASS" : failures + " FAILURE(S)"));
        return failures;
    }
}