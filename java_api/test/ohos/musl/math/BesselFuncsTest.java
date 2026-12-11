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
 * {@link BesselFuncs}（j0/j1/jn/y0/y1/yn）的测试套件。
 *
 * <p>期望值对照 musl / glibc libm 语义推演（两者精度约 1~2 ulp，容差取绝对 1e-12），
 * 覆盖正常值、零点、负参、±inf、NaN、正负零、各递推分支与下溢/渐近情形。</p>
 */
public final class BesselFuncsTest {

    private static final double EPS = 1e-12;

    private static int failures = 0;

    private BesselFuncsTest() {
    }

    private static void check(Runnable r) {
        try {
            r.run();
        } catch (AssertionError e) {
            failures++;
            System.err.println("  FAIL " + e.getMessage());
        }
    }

    private static void testJ0() {
        Assert.assertEquals(1.0, BesselFuncs.j0(0.0), EPS, "j0(0)");
        Assert.assertEquals(0.9384698072408129, BesselFuncs.j0(0.5), EPS, "j0(0.5)");
        Assert.assertEquals(0.7651976865579666, BesselFuncs.j0(1.0), EPS, "j0(1)");
        Assert.assertEquals(0.22389077914123567, BesselFuncs.j0(2.0), EPS, "j0(2)");
        Assert.assertEquals(-0.2600519549019335, BesselFuncs.j0(3.0), EPS, "j0(3)");
        Assert.assertEquals(-0.4027593957025529, BesselFuncs.j0(3.8317059702075125), EPS, "j0(3.83) 近零点");
        Assert.assertEquals(-0.1775967713143383, BesselFuncs.j0(5.0), EPS, "j0(5)");
        Assert.assertEquals(0.1716508071375539, BesselFuncs.j0(8.0), EPS, "j0(8)");
        Assert.assertEquals(-0.2459357644513483, BesselFuncs.j0(10.0), EPS, "j0(10)");
        Assert.assertEquals(0.16702466434058313, BesselFuncs.j0(20.0), EPS, "j0(20)");
        Assert.assertEquals(0.22389077914123567, BesselFuncs.j0(-2.0), EPS, "j0(-2) 偶函数");
        Assert.assertTrue(Math.abs(BesselFuncs.j0(5.5200781102863106)) < 1e-10, "j0(5.52) 近似零点");
        Assert.assertEquals(1.0, BesselFuncs.j0(-0.0), EPS, "j0(-0)");
        Assert.assertEquals(1.0, BesselFuncs.j0(1e-10), 1e-15, "j0(1e-10) 小量级");
        Assert.assertEquals(0.0, BesselFuncs.j0(Double.POSITIVE_INFINITY), EPS, "j0(+inf)");
        Assert.assertEquals(0.0, BesselFuncs.j0(Double.NEGATIVE_INFINITY), EPS, "j0(-inf)");
        Assert.assertIsNaN(BesselFuncs.j0(Double.NaN), "j0(NaN)");
    }

    private static void testJ1() {
        Assert.assertEquals(0.0, BesselFuncs.j1(0.0), EPS, "j1(0)");
        Assert.assertEquals(0.2422684576748739, BesselFuncs.j1(0.5), EPS, "j1(0.5)");
        Assert.assertEquals(0.4400505857449335, BesselFuncs.j1(1.0), EPS, "j1(1)");
        Assert.assertEquals(0.5767248077568733, BesselFuncs.j1(2.0), EPS, "j1(2)");
        Assert.assertEquals(0.33905895852593637, BesselFuncs.j1(3.0), EPS, "j1(3)");
        Assert.assertEquals(-0.3275791375914652, BesselFuncs.j1(5.0), EPS, "j1(5)");
        Assert.assertEquals(0.2346363468539146, BesselFuncs.j1(8.0), EPS, "j1(8)");
        Assert.assertEquals(0.04347274616886144, BesselFuncs.j1(10.0), EPS, "j1(10)");
        Assert.assertEquals(0.06683312417585004, BesselFuncs.j1(20.0), EPS, "j1(20)");
        Assert.assertEquals(-0.5767248077568733, BesselFuncs.j1(-2.0), EPS, "j1(-2) 奇函数");
        double negZero = BesselFuncs.j1(-0.0);
        Assert.assertTrue(1.0 / negZero == Double.NEGATIVE_INFINITY, "j1(-0) -> -0");
        Assert.assertEquals(0.0, BesselFuncs.j1(Double.POSITIVE_INFINITY), EPS, "j1(+inf)");
        Assert.assertEquals(0.0, BesselFuncs.j1(Double.NEGATIVE_INFINITY), EPS, "j1(-inf) -> +0（musl 语义）");
        Assert.assertIsNaN(BesselFuncs.j1(Double.NaN), "j1(NaN)");
    }

    private static void testY0() {
        double y0Zero = BesselFuncs.y0(0.0);
        Assert.assertTrue(Double.isInfinite(y0Zero) && y0Zero < 0, "y0(0) -> -inf");
        Assert.assertEquals(-0.44451873350670656, BesselFuncs.y0(0.5), EPS, "y0(0.5)");
        Assert.assertEquals(0.08825696421567698, BesselFuncs.y0(1.0), EPS, "y0(1)");
        Assert.assertEquals(0.5103756726497452, BesselFuncs.y0(2.0), EPS, "y0(2)");
        Assert.assertEquals(0.3768500100127904, BesselFuncs.y0(3.0), EPS, "y0(3)");
        Assert.assertEquals(-0.30851762524903376, BesselFuncs.y0(5.0), EPS, "y0(5)");
        Assert.assertEquals(0.2235214893875662, BesselFuncs.y0(8.0), EPS, "y0(8)");
        Assert.assertEquals(0.055671167283599395, BesselFuncs.y0(10.0), EPS, "y0(10)");
        Assert.assertEquals(0.062640596809383817, BesselFuncs.y0(20.0), EPS, "y0(20)");
        Assert.assertIsNaN(BesselFuncs.y0(-1.0), "y0(<0) -> NaN");
        double y0NegZero = BesselFuncs.y0(-0.0);
        Assert.assertTrue(Double.isInfinite(y0NegZero) && y0NegZero < 0, "y0(-0) -> -inf");
        Assert.assertEquals(0.0, BesselFuncs.y0(Double.POSITIVE_INFINITY), EPS, "y0(+inf)");
    }

    private static void testY1() {
        double y1Zero = BesselFuncs.y1(0.0);
        Assert.assertTrue(Double.isInfinite(y1Zero) && y1Zero < 0, "y1(0) -> -inf");
        Assert.assertEquals(-1.4714723926702433, BesselFuncs.y1(0.5), EPS, "y1(0.5)");
        Assert.assertEquals(-0.7812128213002887, BesselFuncs.y1(1.0), EPS, "y1(1)");
        Assert.assertEquals(-0.10703243154093756, BesselFuncs.y1(2.0), EPS, "y1(2)");
        Assert.assertEquals(0.3246744247917999, BesselFuncs.y1(3.0), EPS, "y1(3)");
        Assert.assertEquals(0.1478631433912268, BesselFuncs.y1(5.0), EPS, "y1(5)");
        Assert.assertEquals(-0.15806046173124752, BesselFuncs.y1(8.0), EPS, "y1(8)");
        Assert.assertEquals(0.2490154242069538, BesselFuncs.y1(10.0), EPS, "y1(10)");
        Assert.assertEquals(-0.16551161436252132, BesselFuncs.y1(20.0), EPS, "y1(20)");
        Assert.assertIsNaN(BesselFuncs.y1(-1.0), "y1(<0) -> NaN");
        Assert.assertEquals(0.0, BesselFuncs.y1(Double.POSITIVE_INFINITY), EPS, "y1(+inf)");
    }

    private static void testJn() {
        Assert.assertEquals(BesselFuncs.j0(2.0), BesselFuncs.jn(0, 2.0), EPS, "jn(0,x)=j0(x)");
        Assert.assertEquals(BesselFuncs.j1(2.0), BesselFuncs.jn(1, 2.0), EPS, "jn(1,x)=j1(x)");
        Assert.assertEquals(0.12894324947440206, BesselFuncs.jn(3, 2.0), EPS, "jn(3,2) 前向递推");
        Assert.assertEquals(-0.12894324947440206, BesselFuncs.jn(-3, 2.0), EPS, "jn(-3,2) 负阶");
        Assert.assertEquals(0.3528340286156376, BesselFuncs.jn(2, -2.0), EPS, "jn(2,-2) 偶函数");
        Assert.assertEquals(-0.12894324947440206, BesselFuncs.jn(3, -2.0), EPS, "jn(3,-2) 奇函数");
        Assert.assertEquals(2.6131773608228033e-13, BesselFuncs.jn(10, 0.5), 1e-24, "jn(10,0.5) 后向递推");
        Assert.assertEquals(2.9201425690996437e-130, BesselFuncs.jn(50, 0.1), 1e-140, "jn(50,0.1) 下溢量级");
        Assert.assertEquals(3.2552083333333338e-31, BesselFuncs.jn(3, 2.5e-10), 1e-40, "jn(3,2.5e-10) Taylor");
        Assert.assertEquals(2.083333333333333e-62, BesselFuncs.jn(3, 1e-20), 1e-70, "jn(3,1e-20)");
        Assert.assertEquals(-1.3681360450342481e-151, BesselFuncs.jn(5, 1e300), 1e-160, "jn(5,1e300) 渐近");
        Assert.assertEquals(0.0, BesselFuncs.jn(1000, 100.0), EPS, "jn(1000,100) 下溢为 0");
        Assert.assertEquals(0.0, BesselFuncs.jn(3, 0.0), EPS, "jn(n,0)");
        Assert.assertEquals(0.0, BesselFuncs.jn(3, Double.POSITIVE_INFINITY), EPS, "jn(n,+inf)");
        Assert.assertEquals(0.0, BesselFuncs.jn(3, Double.NEGATIVE_INFINITY), EPS, "jn(n,-inf)");
        Assert.assertIsNaN(BesselFuncs.jn(3, Double.NaN), "jn(n,NaN)");
    }

    private static void testYn() {
        Assert.assertEquals(BesselFuncs.y0(2.0), BesselFuncs.yn(0, 2.0), EPS, "yn(0,x)=y0(x)");
        Assert.assertEquals(BesselFuncs.y1(2.0), BesselFuncs.yn(1, 2.0), EPS, "yn(1,x)=y1(x)");
        Assert.assertEquals(-0.1604003934849238, BesselFuncs.yn(2, 3.0), EPS, "yn(2,3) 前向递推");
        Assert.assertEquals(-0.16040039348492374, BesselFuncs.yn(-2, 3.0), EPS, "yn(-2,3) 负阶");
        Assert.assertEquals(-0.6174081041906827, BesselFuncs.yn(2, 2.0), EPS, "yn(2,2)");
        Assert.assertEquals(-5.441370837174267, BesselFuncs.yn(2, 0.5), EPS, "yn(2,0.5)");
        Assert.assertEquals(0.3676628826055245, BesselFuncs.yn(2, 5.0), EPS, "yn(2,5)");
        Assert.assertEquals(-0.26303660482037805, BesselFuncs.yn(2, 8.0), EPS, "yn(2,8)");
        Assert.assertEquals(-0.0058680824422086345, BesselFuncs.yn(2, 10.0), 1e-13, "yn(2,10)");
        Assert.assertEquals(-0.07919175824563596, BesselFuncs.yn(2, 20.0), EPS, "yn(2,20)");
        double ynZero = BesselFuncs.yn(2, 0.0);
        Assert.assertTrue(Double.isInfinite(ynZero) && ynZero < 0, "yn(n,0) -> -inf");
        double ynNegZero = BesselFuncs.yn(0, -0.0);
        Assert.assertTrue(Double.isInfinite(ynNegZero) && ynNegZero < 0, "yn(0,-0) -> -inf");
        Assert.assertIsNaN(BesselFuncs.yn(2, -1.0), "yn(n,<0) -> NaN");
        Assert.assertEquals(0.0, BesselFuncs.yn(2, Double.POSITIVE_INFINITY), EPS, "yn(n,+inf)");
        Assert.assertIsNaN(BesselFuncs.yn(2, Double.NaN), "yn(n,NaN)");
    }

    /**
     * float 版与 double 真值（已对齐 glibc double 至 1e-15）比较，容差 32 个 float ulp。
     *
     * <p>fdlibm float Bessel（musl/glibc 同源）本身存在数 ulp 量级的固有误差（递推会累积），
     * 故以真值为基准而非逐位相等。</p>
     */
    private static void checkF(String msg, float actual, double truth) {
        float exp = (float) truth;
        if (Float.isNaN(exp)) {
            Assert.assertTrue(Float.isNaN(actual), msg + " (expected NaN)");
            return;
        }
        if (Float.isInfinite(exp)) {
            Assert.assertTrue(actual == exp, msg + " (expected ±inf)");
            return;
        }
        if (Float.isNaN(actual)) {
            Assert.assertTrue(false, msg + " (got NaN)");
            return;
        }
        double tol = exp == 0.0f ? 1e-6 : 32.0 * Math.ulp(exp);
        Assert.assertEquals(exp, actual, tol, msg);
    }

    private static void testJ0F() {
        double[] xs = {0.5, 1.0, 1.5, 2.0, 2.5, 3.0, 3.5, 4.0, 5.0, 6.0, 8.0, 10.0, 20.0, 100.0};
        for (double x : xs) {
            checkF("j0f(" + x + ")", BesselFuncs.j0f((float) x), BesselFuncs.j0(x));
        }
        Assert.assertEquals(1.0, BesselFuncs.j0f(0.0f), EPS, "j0f(0)");
        Assert.assertEquals(1.0, BesselFuncs.j0f(-0.0f), EPS, "j0f(-0)");
        Assert.assertEquals(0.0, BesselFuncs.j0f(Float.POSITIVE_INFINITY), EPS, "j0f(+inf)");
        Assert.assertEquals(0.0, BesselFuncs.j0f(Float.NEGATIVE_INFINITY), EPS, "j0f(-inf)");
        Assert.assertTrue(Float.isNaN(BesselFuncs.j0f(Float.NaN)), "j0f(NaN)");
    }

    private static void testJ1F() {
        double[] xs = {0.5, 1.0, 1.5, 2.0, 2.5, 3.0, 3.5, 4.0, 5.0, 6.0, 8.0, 10.0, 20.0, 100.0};
        for (double x : xs) {
            checkF("j1f(" + x + ")", BesselFuncs.j1f((float) x), BesselFuncs.j1(x));
        }
        Assert.assertEquals(0.0, BesselFuncs.j1f(0.0f), EPS, "j1f(0)");
        float j1NegZero = BesselFuncs.j1f(-0.0f);
        Assert.assertTrue(1.0f / j1NegZero == Float.NEGATIVE_INFINITY, "j1f(-0) -> -0");
        Assert.assertEquals(0.0, BesselFuncs.j1f(Float.POSITIVE_INFINITY), EPS, "j1f(+inf)");
        Assert.assertEquals(0.0, BesselFuncs.j1f(Float.NEGATIVE_INFINITY), EPS, "j1f(-inf) -> +0（musl 语义）");
        Assert.assertTrue(Float.isNaN(BesselFuncs.j1f(Float.NaN)), "j1f(NaN)");
    }

    private static void testY0F() {
        double[] xs = {0.5, 1.0, 1.5, 2.0, 2.5, 3.0, 3.5, 4.0, 5.0, 6.0, 8.0, 10.0, 20.0, 100.0};
        for (double x : xs) {
            checkF("y0f(" + x + ")", BesselFuncs.y0f((float) x), BesselFuncs.y0(x));
        }
        float y0Zero = BesselFuncs.y0f(0.0f);
        Assert.assertTrue(Float.isInfinite(y0Zero) && y0Zero < 0, "y0f(0) -> -inf");
        float y0NegZero = BesselFuncs.y0f(-0.0f);
        Assert.assertTrue(Float.isInfinite(y0NegZero) && y0NegZero < 0, "y0f(-0) -> -inf");
        Assert.assertTrue(Float.isNaN(BesselFuncs.y0f(-1.0f)), "y0f(<0) -> NaN");
        Assert.assertEquals(0.0, BesselFuncs.y0f(Float.POSITIVE_INFINITY), EPS, "y0f(+inf)");
    }

    private static void testY1F() {
        double[] xs = {0.5, 1.0, 1.5, 2.0, 2.5, 3.0, 3.5, 4.0, 5.0, 6.0, 8.0, 10.0, 20.0, 100.0};
        for (double x : xs) {
            checkF("y1f(" + x + ")", BesselFuncs.y1f((float) x), BesselFuncs.y1(x));
        }
        float y1Zero = BesselFuncs.y1f(0.0f);
        Assert.assertTrue(Float.isInfinite(y1Zero) && y1Zero < 0, "y1f(0) -> -inf");
        Assert.assertTrue(Float.isNaN(BesselFuncs.y1f(-1.0f)), "y1f(<0) -> NaN");
        Assert.assertEquals(0.0, BesselFuncs.y1f(Float.POSITIVE_INFINITY), EPS, "y1f(+inf)");
    }

    private static void testJnF() {
        double[] xs = {0.5, 1.0, 2.0, 3.0, 5.0, 8.0, 10.0, 20.0};
        for (double x : xs) {
            checkF("jnf(2," + x + ")", BesselFuncs.jnf(2, (float) x), BesselFuncs.jn(2, x));
        }
        checkF("jnf(3,2)", BesselFuncs.jnf(3, 2.0f), BesselFuncs.jn(3, 2.0));
        checkF("jnf(-3,2)", BesselFuncs.jnf(-3, 2.0f), BesselFuncs.jn(-3, 2.0));
        checkF("jnf(10,0.5)", BesselFuncs.jnf(10, 0.5f), BesselFuncs.jn(10, 0.5));
        checkF("jnf(50,0.1)", BesselFuncs.jnf(50, 0.1f), BesselFuncs.jn(50, 0.1));
        checkF("jnf(100,100)", BesselFuncs.jnf(100, 100.0f), BesselFuncs.jn(100, 100.0));
        Assert.assertEquals(BesselFuncs.j0f(2.0f), BesselFuncs.jnf(0, 2.0f), EPS, "jnf(0,x)=j0f(x)");
        Assert.assertEquals(BesselFuncs.j1f(2.0f), BesselFuncs.jnf(1, 2.0f), EPS, "jnf(1,x)=j1f(x)");
        Assert.assertEquals(0.0, BesselFuncs.jnf(3, 0.0f), EPS, "jnf(n,0)");
        Assert.assertEquals(0.0, BesselFuncs.jnf(3, Float.POSITIVE_INFINITY), EPS, "jnf(n,+inf)");
        Assert.assertTrue(Float.isNaN(BesselFuncs.jnf(3, Float.NaN)), "jnf(n,NaN)");
    }

    private static void testYnF() {
        double[] xs = {0.5, 1.0, 2.0, 3.0, 5.0, 8.0, 10.0, 20.0};
        for (double x : xs) {
            checkF("ynf(2," + x + ")", BesselFuncs.ynf(2, (float) x), BesselFuncs.yn(2, x));
        }
        checkF("ynf(-2,3)", BesselFuncs.ynf(-2, 3.0f), BesselFuncs.yn(-2, 3.0));
        Assert.assertEquals(BesselFuncs.y0f(2.0f), BesselFuncs.ynf(0, 2.0f), EPS, "ynf(0,x)=y0f(x)");
        Assert.assertEquals(BesselFuncs.y1f(2.0f), BesselFuncs.ynf(1, 2.0f), EPS, "ynf(1,x)=y1f(x)");
        float ynZero = BesselFuncs.ynf(2, 0.0f);
        Assert.assertTrue(Float.isInfinite(ynZero) && ynZero < 0, "ynf(n,0) -> -inf");
        Assert.assertTrue(Float.isNaN(BesselFuncs.ynf(2, -1.0f)), "ynf(n,<0) -> NaN");
        Assert.assertEquals(0.0, BesselFuncs.ynf(2, Float.POSITIVE_INFINITY), EPS, "ynf(n,+inf)");
    }

    public static int run() {
        failures = 0;
        System.out.println("== BesselFuncsTest ==");
        check(BesselFuncsTest::testJ0);
        check(BesselFuncsTest::testJ1);
        check(BesselFuncsTest::testY0);
        check(BesselFuncsTest::testY1);
        check(BesselFuncsTest::testJn);
        check(BesselFuncsTest::testYn);
        check(BesselFuncsTest::testJ0F);
        check(BesselFuncsTest::testJ1F);
        check(BesselFuncsTest::testY0F);
        check(BesselFuncsTest::testY1F);
        check(BesselFuncsTest::testJnF);
        check(BesselFuncsTest::testYnF);
        System.out.println("  " + (failures == 0 ? "PASS" : failures + " FAILURE(S)"));
        return failures;
    }
}
