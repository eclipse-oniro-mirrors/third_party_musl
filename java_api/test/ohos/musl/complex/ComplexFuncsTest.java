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

package ohos.musl.complex;

import ohos.musl.Assert;
import ohos.musl.complex.ComplexFuncs.Complex;

/**
 * {@link ComplexFuncs} 的测试套件。期望值对照 musl {@code src/complex/} 语义推演，
 * 覆盖常规值、共轭、指数/对数恒等式、分支切割与 NaN/±Inf/±0 等边界。
 */
public final class ComplexFuncsTest {

    private static int failures = 0;

    private ComplexFuncsTest() {
    }

    private static void check(Runnable r) {
        try {
            r.run();
        } catch (AssertionError e) {
            failures++;
            System.err.println("  FAIL " + e.getMessage());
        }
    }

    private static void assertComplex(Complex expected, Complex actual, double eps, String msg) {
        Assert.assertEquals(expected.re, actual.re, eps, msg + " (re)");
        Assert.assertEquals(expected.im, actual.im, eps, msg + " (im)");
    }

    private static void assertNaN(Complex actual, String msg) {
        Assert.assertTrue(Double.isNaN(actual.re), msg + " (re NaN)");
        Assert.assertTrue(Double.isNaN(actual.im), msg + " (im NaN)");
    }

    private static Complex mul(Complex a, Complex b) {
        return new Complex(a.re * b.re - a.im * b.im, a.re * b.im + a.im * b.re);
    }

    private static Complex div(Complex a, Complex b) {
        double d = b.re * b.re + b.im * b.im;
        return new Complex((a.re * b.re + a.im * b.im) / d, (a.im * b.re - a.re * b.im) / d);
    }

    private static void testBasic() {
        Assert.assertEquals(5.0, ComplexFuncs.cabs(new Complex(3, 4)), 1e-12, "cabs(3+4i)");
        Assert.assertEquals(0.0, ComplexFuncs.cabs(new Complex(0, 0)), 1e-12, "cabs(0)");
        Assert.assertEquals(5.0, ComplexFuncs.cabs(new Complex(-3, -4)), 1e-12, "cabs(-3-4i)");
        Assert.assertEquals(0.0, ComplexFuncs.carg(new Complex(1, 0)), 1e-12, "carg(1)");
        Assert.assertEquals(Math.PI / 2, ComplexFuncs.carg(new Complex(0, 1)), 1e-12, "carg(i)");
        Assert.assertEquals(Math.PI, ComplexFuncs.carg(new Complex(-1, 0)), 1e-12, "carg(-1)");
        Assert.assertEquals(-Math.PI / 2, ComplexFuncs.carg(new Complex(0, -1)), 1e-12, "carg(-i)");
        Assert.assertEquals(Math.PI / 4, ComplexFuncs.carg(new Complex(1, 1)), 1e-12, "carg(1+i)");
        Assert.assertEquals(2.0, ComplexFuncs.creal(new Complex(2, 3)), 1e-12, "creal");
        Assert.assertEquals(3.0, ComplexFuncs.cimag(new Complex(2, 3)), 1e-12, "cimag");
    }

    private static void testConjProj() {
        assertComplex(new Complex(2, -3), ComplexFuncs.conj(new Complex(2, 3)), 0, "conj(2+3i)");
        assertComplex(new Complex(2, 3), ComplexFuncs.conj(new Complex(2, -3)), 0, "conj(2-3i)");
        Complex same = new Complex(2, 3);
        Assert.assertTrue(ComplexFuncs.cproj(same) == same, "cproj finite passthrough");
        Complex p = ComplexFuncs.cproj(new Complex(Double.POSITIVE_INFINITY, 3));
        Assert.assertTrue(Double.isInfinite(p.re) && p.re > 0, "cproj inf re");
        Assert.assertEquals(0.0, p.im, 0, "cproj inf im 0");
        Complex q = ComplexFuncs.cproj(new Complex(1, Double.NEGATIVE_INFINITY));
        Assert.assertTrue(Double.isInfinite(q.re) && q.re > 0, "cproj im-inf re inf");
        Assert.assertTrue(Math.copySign(1.0, q.im) < 0, "cproj im-inf im -0");
    }

    private static void testExp() {
        assertComplex(new Complex(1, 0), ComplexFuncs.cexp(new Complex(0, 0)), 1e-12, "cexp(0)");
        assertComplex(new Complex(Math.E, 0), ComplexFuncs.cexp(new Complex(1, 0)), 1e-12, "cexp(1)");
        assertComplex(new Complex(-1, 0), ComplexFuncs.cexp(new Complex(0, Math.PI)), 1e-12, "cexp(i pi)");
        assertComplex(new Complex(0, 1), ComplexFuncs.cexp(new Complex(0, Math.PI / 2)), 1e-12, "cexp(i pi/2)");
        assertComplex(new Complex(0, Math.E), ComplexFuncs.cexp(new Complex(1, Math.PI / 2)), 1e-9, "cexp(1+i pi/2)");
        assertComplex(new Complex(0, 0), ComplexFuncs.cexp(new Complex(Double.NEGATIVE_INFINITY, 0)), 1e-12, "cexp(-inf)");
        Assert.assertTrue(Double.isInfinite(ComplexFuncs.cexp(new Complex(Double.POSITIVE_INFINITY, 0)).re),
                "cexp(+inf) re inf");
    }

    private static void testLog() {
        assertComplex(new Complex(0, 0), ComplexFuncs.clog(new Complex(1, 0)), 1e-12, "clog(1)");
        assertComplex(new Complex(1, 0), ComplexFuncs.clog(new Complex(Math.E, 0)), 1e-12, "clog(e)");
        assertComplex(new Complex(0, Math.PI / 2), ComplexFuncs.clog(new Complex(0, 1)), 1e-12, "clog(i)");
        assertComplex(new Complex(0, Math.PI), ComplexFuncs.clog(new Complex(-1, 0)), 1e-12, "clog(-1)");
        assertComplex(new Complex(0.5 * Math.log(2), Math.PI / 4),
                ComplexFuncs.clog(new Complex(1, 1)), 1e-12, "clog(1+i)");
    }

    private static void testSqrt() {
        assertComplex(new Complex(2, 0), ComplexFuncs.csqrt(new Complex(4, 0)), 1e-12, "csqrt(4)");
        assertComplex(new Complex(0, 2), ComplexFuncs.csqrt(new Complex(-4, 0)), 1e-12, "csqrt(-4)");
        assertComplex(new Complex(2, 1), ComplexFuncs.csqrt(new Complex(3, 4)), 1e-12, "csqrt(3+4i)");
        assertComplex(new Complex(0, 0), ComplexFuncs.csqrt(new Complex(0, 0)), 1e-12, "csqrt(0)");
        assertComplex(new Complex(0, 1), ComplexFuncs.csqrt(new Complex(-1, 0)), 1e-12, "csqrt(-1)");
        Complex s = ComplexFuncs.csqrt(new Complex(3, 4));
        assertComplex(new Complex(3, 4), mul(s, s), 1e-12, "csqrt(3+4i)^2");
        Complex ninf = ComplexFuncs.csqrt(new Complex(Double.NEGATIVE_INFINITY, 0));
        Assert.assertEquals(0.0, ninf.re, 0, "csqrt(-inf) re 0");
        Assert.assertTrue(Double.isInfinite(ninf.im) && ninf.im > 0, "csqrt(-inf) im +inf");
    }

    private static void testPow() {
        assertComplex(new Complex(0, 2), ComplexFuncs.cpow(new Complex(1, 1), new Complex(2, 0)),
                1e-9, "cpow((1+i),2)");
        assertComplex(new Complex(8, 0), ComplexFuncs.cpow(new Complex(2, 0), new Complex(3, 0)),
                1e-9, "cpow(2,3)");
        assertComplex(new Complex(1, 0), ComplexFuncs.cpow(new Complex(1, 0), new Complex(5, 7)),
                1e-9, "cpow(1,anything)");
    }

    private static void testTrig() {
        assertComplex(new Complex(0, 0), ComplexFuncs.csin(new Complex(0, 0)), 1e-12, "csin(0)");
        assertComplex(new Complex(0, Math.sinh(1)), ComplexFuncs.csin(new Complex(0, 1)),
                1e-12, "csin(i)");
        assertComplex(new Complex(Math.sin(1), 0), ComplexFuncs.csin(new Complex(1, 0)),
                1e-12, "csin(1)");
        assertComplex(new Complex(1, 0), ComplexFuncs.ccos(new Complex(0, 0)), 1e-12, "ccos(0)");
        assertComplex(new Complex(Math.cosh(1), 0), ComplexFuncs.ccos(new Complex(0, 1)),
                1e-12, "ccos(i)");
        assertComplex(new Complex(Math.cos(1), 0), ComplexFuncs.ccos(new Complex(1, 0)),
                1e-12, "ccos(1)");
        Complex z = new Complex(0.5, 0.3);
        Complex s = ComplexFuncs.csin(z);
        Complex c = ComplexFuncs.ccos(z);
        Complex one = new Complex(1, 0);
        assertComplex(one, add(mul(s, s), mul(c, c)), 1e-9, "sin^2+cos^2=1");
    }

    private static Complex add(Complex a, Complex b) {
        return new Complex(a.re + b.re, a.im + b.im);
    }

    private static void testTan() {
        assertComplex(new Complex(0, 0), ComplexFuncs.ctan(new Complex(0, 0)), 1e-12, "ctan(0)");
        assertComplex(new Complex(Math.tan(1), 0), ComplexFuncs.ctan(new Complex(1, 0)),
                1e-12, "ctan(1)");
        Complex z = new Complex(0.3, 0.2);
        Complex ratio = div(ComplexFuncs.csin(z), ComplexFuncs.ccos(z));
        assertComplex(ratio, ComplexFuncs.ctan(z), 1e-9, "ctan = sin/cos");
    }

    private static void testInverseTrig() {
        assertComplex(new Complex(0, 0), ComplexFuncs.casin(new Complex(0, 0)), 1e-12, "casin(0)");
        assertComplex(new Complex(Math.PI / 2, 0), ComplexFuncs.casin(new Complex(1, 0)),
                1e-12, "casin(1)");
        assertComplex(new Complex(Math.asin(0.5), 0), ComplexFuncs.casin(new Complex(0.5, 0)),
                1e-12, "casin(0.5)");
        assertComplex(new Complex(0, 0), ComplexFuncs.cacos(new Complex(1, 0)), 1e-12, "cacos(1)");
        assertComplex(new Complex(Math.PI / 2, 0), ComplexFuncs.cacos(new Complex(0, 0)),
                1e-12, "cacos(0)");
        assertComplex(new Complex(0, 0), ComplexFuncs.catan(new Complex(0, 0)), 1e-12, "catan(0)");
        assertComplex(new Complex(Math.PI / 4, 0), ComplexFuncs.catan(new Complex(1, 0)),
                1e-12, "catan(1)");
    }

    private static void testHyperbolic() {
        assertComplex(new Complex(0, 0), ComplexFuncs.csinh(new Complex(0, 0)), 1e-12, "csinh(0)");
        assertComplex(new Complex(Math.sinh(1), 0), ComplexFuncs.csinh(new Complex(1, 0)),
                1e-12, "csinh(1)");
        assertComplex(new Complex(1, 0), ComplexFuncs.ccosh(new Complex(0, 0)), 1e-12, "ccosh(0)");
        assertComplex(new Complex(Math.cosh(1), 0), ComplexFuncs.ccosh(new Complex(1, 0)),
                1e-12, "ccosh(1)");
        assertComplex(new Complex(0, 0), ComplexFuncs.ctanh(new Complex(0, 0)), 1e-12, "ctanh(0)");
        assertComplex(new Complex(Math.tanh(1), 0), ComplexFuncs.ctanh(new Complex(1, 0)),
                1e-12, "ctanh(1)");
        Complex z = new Complex(0.4, 0.2);
        Complex sh = ComplexFuncs.csinh(z);
        Complex ch = ComplexFuncs.ccosh(z);
        assertComplex(new Complex(1, 0), sub(mul(ch, ch), mul(sh, sh)), 1e-9, "cosh^2-sinh^2=1");
    }

    private static Complex sub(Complex a, Complex b) {
        return new Complex(a.re - b.re, a.im - b.im);
    }

    private static void testInverseHyperbolic() {
        assertComplex(new Complex(0, 0), ComplexFuncs.casinh(new Complex(0, 0)), 1e-12, "casinh(0)");
        assertComplex(new Complex(Math.log(1 + Math.sqrt(2)), 0),
                ComplexFuncs.casinh(new Complex(1, 0)), 1e-12, "casinh(1)");
        assertComplex(new Complex(0, 0), ComplexFuncs.cacosh(new Complex(1, 0)), 1e-12, "cacosh(1)");
        assertComplex(new Complex(Math.log(2 + Math.sqrt(3)), 0),
                ComplexFuncs.cacosh(new Complex(2, 0)), 1e-12, "cacosh(2)");
        assertComplex(new Complex(0, 0), ComplexFuncs.catanh(new Complex(0, 0)), 1e-12, "catanh(0)");
        assertComplex(new Complex(0.5 * Math.log(3), 0),
                ComplexFuncs.catanh(new Complex(0.5, 0)), 1e-12, "catanh(0.5)");
    }

    private static void testFloatVariants() {
        Assert.assertEquals(5.0, ComplexFuncs.cabsf(new Complex(3, 4)), 1e-6, "cabsf(3+4i)");
        Assert.assertEquals((double) (float) (Math.PI / 2), ComplexFuncs.cargf(new Complex(0, 1)),
                1e-6, "cargf(i)");
        Assert.assertEquals(2.0, ComplexFuncs.crealf(new Complex(2, 3)), 1e-6, "crealf");
        Assert.assertEquals(3.0, ComplexFuncs.cimagf(new Complex(2, 3)), 1e-6, "cimagf");
        assertComplex(new Complex(1, 0), ComplexFuncs.cexpf(new Complex(0, 0)), 1e-6f, "cexpf(0)");
        assertComplex(new Complex(0, 2), ComplexFuncs.csqrtf(new Complex(-4, 0)), 1e-6, "csqrtf(-4)");
        assertComplex(new Complex(0, 0), ComplexFuncs.csinf(new Complex(0, 0)), 1e-6, "csinf(0)");
        assertComplex(new Complex(2, -3), ComplexFuncs.conjf(new Complex(2, 3)), 0, "conjf");
        assertComplex(new Complex((float) (Math.PI / 4), 0), ComplexFuncs.catanf(new Complex(1, 0)),
                1e-6, "catanf(1)");
    }

    private static void testSpecialValues() {
        Assert.assertTrue(Double.isInfinite(ComplexFuncs.cabs(new Complex(Double.POSITIVE_INFINITY, 2))),
                "cabs(inf)");
        Complex t1 = ComplexFuncs.ctanh(new Complex(1, Double.POSITIVE_INFINITY));
        assertNaN(t1, "ctanh(1 + i inf)");
        Complex t2 = ComplexFuncs.ctanh(new Complex(Double.POSITIVE_INFINITY, 0));
        Assert.assertEquals(1.0, t2.re, 1e-12, "ctanh(inf+0i) re 1");
        Assert.assertEquals(0.0, t2.im, 0, "ctanh(inf+0i) im 0");
        Complex e = ComplexFuncs.cexp(new Complex(Double.NaN, 0));
        Assert.assertTrue(Double.isNaN(e.re), "cexp(NaN+0i) re NaN");
        Assert.assertEquals(0.0, e.im, 0, "cexp(NaN+0i) im 0");
        Complex sinhInf = ComplexFuncs.csinh(new Complex(0, Double.POSITIVE_INFINITY));
        Assert.assertEquals(0.0, sinhInf.re, 0, "csinh(0 + i inf) re 0");
        Assert.assertTrue(Double.isNaN(sinhInf.im), "csinh(0 + i inf) im NaN");
    }

    public static int run() {
        failures = 0;
        System.out.println("== ComplexFuncsTest ==");
        check(ComplexFuncsTest::testBasic);
        check(ComplexFuncsTest::testConjProj);
        check(ComplexFuncsTest::testExp);
        check(ComplexFuncsTest::testLog);
        check(ComplexFuncsTest::testSqrt);
        check(ComplexFuncsTest::testPow);
        check(ComplexFuncsTest::testTrig);
        check(ComplexFuncsTest::testTan);
        check(ComplexFuncsTest::testInverseTrig);
        check(ComplexFuncsTest::testHyperbolic);
        check(ComplexFuncsTest::testInverseHyperbolic);
        check(ComplexFuncsTest::testFloatVariants);
        check(ComplexFuncsTest::testSpecialValues);
        System.out.println("  " + (failures == 0 ? "PASS" : failures + " FAILURE(S)"));
        return failures;
    }
}
