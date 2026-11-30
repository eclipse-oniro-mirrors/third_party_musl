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

/**
 * Java 版本的 {@code <complex.h>} 纯函数接口。
 *
 * <p>对应 musl {@code src/complex/} 目录下的复数运算函数。C99 的 {@code double complex}
 * / {@code float complex} 在 Java 中没有内建类型，故以嵌套不可变值类 {@link Complex}
 * 表达复数，其 {@code re}/{@code im} 均为 {@code double}。</p>
 *
 * <ul>
 *   <li>{@code cabs}/{@code carg}/{@code creal}/{@code cimag} 为标量函数，返回
 *       {@code double}。</li>
 *   <li>复数入参/出参统一使用 {@link Complex}；{@code conj}/{@code cproj} 等返回
 *       新的不可变实例。</li>
 *   <li>{@code float} 变体（{@code cabsf} 等）以 {@code float} 精度表达：标量结果
 *       收窄为 {@code float}，复数结果的实/虚部各收窄为 {@code float} 后存回
 *       {@code double} 字段。与 C 单次舍入到 {@code float} 相比存在两次舍入的
 *       极微小差异（与仓库内 {@code expf} 等 float 变体的既定约定一致）。</li>
 * </ul>
 *
 * <p>特殊值（NaN、±Inf、±0）遵循 C99 附录 G 的约定，符号位尽量以
 * {@link Math#copySign(double, double)} 复刻。</p>
 */
public final class ComplexFuncs {

    private ComplexFuncs() {
        // 工具类，禁止实例化。
    }

    /**
     * 复数不可变值类，承载 C 的 {@code double complex}。
     *
     * <p>字段 {@link #re} / {@link #im} 分别为实部与虚部。</p>
     */
    public static final class Complex {
        /** 实部。 */
        public final double re;
        /** 虚部。 */
        public final double im;

        /**
         * 构造复数 {@code re + im * i}。
         *
         * @param re 实部
         * @param im 虚部
         */
        public Complex(double re, double im) {
            this.re = re;
            this.im = im;
        }

        @Override
        public String toString() {
            return re + (im < 0 ? " - " : " + ") + Math.abs(im) + "i";
        }
    }

    private static final double INF = Double.POSITIVE_INFINITY;
    /** {@code 2^1023}，用于 {@code csinh}/{@code ccosh} 大参数溢出路径。 */
    private static final double HUGE = 0x1p1023;
    /** {@code csqrt} 缩放阈值 {@code DBL_MAX / (1 + sqrt(2))}。 */
    private static final double THRESH = 0x1.a827999fcef32p+1022;
    /** {@code cexp} 缩放常数 {@code k}。 */
    private static final int CEXP_K = 1799;
    /** {@code cexp} 缩放常数 {@code k * ln(2)}。 */
    private static final double CEXP_KLN2 = 1246.97177782734161156;
    /** {@code M_PI / 2}。 */
    private static final double PI_2 = Math.PI / 2;
    /** {@code catan} 的 π 分段常数 1。 */
    private static final double DP1 = 3.14159265160560607910E0;
    /** {@code catan} 的 π 分段常数 2。 */
    private static final double DP2 = 1.98418714791870343106E-9;
    /** {@code catan} 的 π 分段常数 3。 */
    private static final double DP3 = 1.14423774522196636802E-17;

    // ------------------------------------------------------------------
    // 基础：cabs / carg / creal / cimag / conj / cproj
    // ------------------------------------------------------------------

    /**
     * {@code double cabs(double complex z)}：返回复数模长 {@code sqrt(x*x + y*y)}。
     *
     * <p>musl 复用 {@code hypot} 以避免中间溢出。</p>
     *
     * @param z 输入复数
     * @return 模长
     */
    public static double cabs(Complex z) {
        return Math.hypot(z.re, z.im);
    }

    /**
     * {@code double carg(double complex z)}：返回相位角 {@code atan2(y, x)}，范围
     * {@code [-pi, pi]}。
     *
     * @param z 输入复数
     * @return 相位角（弧度）
     */
    public static double carg(Complex z) {
        return Math.atan2(z.im, z.re);
    }

    /**
     * {@code double creal(double complex z)}：返回实部。
     *
     * @param z 输入复数
     * @return 实部
     */
    public static double creal(Complex z) {
        return z.re;
    }

    /**
     * {@code double cimag(double complex z)}：返回虚部。
     *
     * @param z 输入复数
     * @return 虚部
     */
    public static double cimag(Complex z) {
        return z.im;
    }

    /**
     * {@code double complex conj(double complex z)}：返回共轭复数 {@code re - im*i}。
     *
     * @param z 输入复数
     * @return 共轭复数
     */
    public static Complex conj(Complex z) {
        return new Complex(z.re, -z.im);
    }

    /**
     * {@code double complex cproj(double complex z)}：将无穷投影到黎曼球面。
     *
     * <p>若实部或虚部为无穷，返回 {@code (INFINITY, copysign(0, im))}；否则原样返回。</p>
     *
     * @param z 输入复数
     * @return 投影结果
     */
    public static Complex cproj(Complex z) {
        if (Double.isInfinite(z.re) || Double.isInfinite(z.im)) {
            return new Complex(INF, Math.copySign(0.0, z.im));
        }
        return z;
    }

    // ------------------------------------------------------------------
    // 指数 / 对数 / 平方根 / 幂
    // ------------------------------------------------------------------

    /**
     * {@code double complex cexp(double complex z)}：复数指数 {@code e^x (cos y + i sin y)}。
     *
     * <p>对 {@code y == 0}、{@code x == 0} 及大实部（{@code x >= ln(DBL_MAX)}）做特判，
     * 大实部通过 {@link #ldexpCexp} 缩放避免中间溢出。</p>
     *
     * @param z 输入复数
     * @return {@code exp(z)}
     */
    public static Complex cexp(Complex z) {
        double x = z.re;
        double y = z.im;
        if (y == 0.0) {
            return new Complex(Math.exp(x), y);
        }
        if (x == 0.0) {
            return new Complex(Math.cos(y), Math.sin(y));
        }
        if (!Double.isFinite(y)) {
            if (Double.isInfinite(x)) {
                if (x < 0) {
                    return new Complex(0.0, 0.0);
                }
                return new Complex(x, y - y);
            }
            return new Complex(y - y, y - y);
        }
        double expX = Math.exp(x);
        if (Double.isInfinite(expX) && Double.isFinite(x)) {
            return ldexpCexp(z, 0);
        }
        return new Complex(expX * Math.cos(y), expX * Math.sin(y));
    }

    /**
     * 计算 {@code exp(x) * 2^expt}，用于实部很大、直接计算会溢出的场景。
     *
     * <p>将 {@code exp(x - k*ln2)} 拆为尾数与指数，再整体缩放 {@code 2^(e+k+expt)}，
     * 语义对齐 musl {@code __ldexp_cexp}。</p>
     *
     * @param z    输入复数
     * @param expt 额外二进制指数
     * @return {@code exp(z) * 2^expt}
     */
    private static Complex ldexpCexp(Complex z, int expt) {
        double y = z.im;
        double e2 = Math.exp(z.re - CEXP_KLN2);
        int e = Math.getExponent(e2);
        double mant = Math.scalb(e2, -e);
        int total = e + CEXP_K + expt;
        return new Complex(Math.scalb(mant * Math.cos(y), total),
                Math.scalb(mant * Math.sin(y), total));
    }

    /**
     * {@code double complex clog(double complex z)}：复数对数
     * {@code ln|z| + i arg(z)}。
     *
     * @param z 输入复数
     * @return {@code log(z)}
     */
    public static Complex clog(Complex z) {
        return new Complex(Math.log(cabs(z)), carg(z));
    }

    /**
     * {@code double complex csqrt(double complex z)}：复数平方根，按 CACM 算法 312 实现。
     *
     * <p>遵循 C99 分支切割：主值平方根的实部非负。大分量先缩放 0.25 避免中间溢出。</p>
     *
     * @param z 输入复数
     * @return {@code sqrt(z)}（主值）
     */
    public static Complex csqrt(Complex z) {
        double a = z.re;
        double b = z.im;
        if (a == 0.0 && b == 0.0) {
            return new Complex(0.0, b);
        }
        if (Double.isInfinite(b)) {
            return new Complex(INF, b);
        }
        if (Double.isNaN(a)) {
            double t = (b - b) / (b - b);
            return new Complex(a, t);
        }
        if (Double.isInfinite(a)) {
            if (signbit(a)) {
                return new Complex(Math.abs(b - b), Math.copySign(a, b));
            }
            return new Complex(a, Math.copySign(b - b, b));
        }
        double scale = 1.0;
        if (Math.abs(a) >= THRESH || Math.abs(b) >= THRESH) {
            a *= 0.25;
            b *= 0.25;
            scale = 2.0;
        }
        double t;
        Complex result;
        if (a >= 0.0) {
            t = Math.sqrt((a + Math.hypot(a, b)) * 0.5);
            result = new Complex(t, b / (2 * t));
        } else {
            t = Math.sqrt((-a + Math.hypot(a, b)) * 0.5);
            result = new Complex(Math.abs(b) / (2 * t), Math.copySign(t, b));
        }
        if (scale != 1.0) {
            result = new Complex(result.re * scale, result.im * scale);
        }
        return result;
    }

    /**
     * {@code double complex cpow(double complex z, double complex c)}：复数幂，
     * 按 C99 G.6.4.1 实现为 {@code exp(c * log(z))}。
     *
     * @param z 底数
     * @param c 指数
     * @return {@code z^c}
     */
    public static Complex cpow(Complex z, Complex c) {
        return cexp(cmul(c, clog(z)));
    }

    // ------------------------------------------------------------------
    // 三角：csin / ccos / ctan / casin / cacos / catan
    // ------------------------------------------------------------------

    /**
     * {@code double complex csin(double complex z)}：复数正弦，等价于
     * {@code -i * sinh(i z)}。
     *
     * @param z 输入复数
     * @return {@code sin(z)}
     */
    public static Complex csin(Complex z) {
        Complex w = csinh(new Complex(-z.im, z.re));
        return new Complex(w.im, -w.re);
    }

    /**
     * {@code double complex ccos(double complex z)}：复数余弦，等价于
     * {@code cosh(i z)}。
     *
     * @param z 输入复数
     * @return {@code cos(z)}
     */
    public static Complex ccos(Complex z) {
        return ccosh(new Complex(-z.im, z.re));
    }

    /**
     * {@code double complex ctan(double complex z)}：复数正切，等价于
     * {@code -i * tanh(i z)}。
     *
     * @param z 输入复数
     * @return {@code tan(z)}
     */
    public static Complex ctan(Complex z) {
        Complex w = ctanh(new Complex(-z.im, z.re));
        return new Complex(w.im, -w.re);
    }

    /**
     * {@code double complex casin(double complex z)}：复数反正弦，
     * {@code asin(z) = -i * log(i z + sqrt(1 - z*z))}。
     *
     * @param z 输入复数
     * @return {@code asin(z)}
     */
    public static Complex casin(Complex z) {
        double x = z.re;
        double y = z.im;
        Complex w = new Complex(1.0 - (x - y) * (x + y), -2.0 * x * y);
        Complex r = clog(cadd(new Complex(-y, x), csqrt(w)));
        return new Complex(r.im, -r.re);
    }

    /**
     * {@code double complex cacos(double complex z)}：复数反余弦，
     * {@code acos(z) = pi/2 - asin(z)}。
     *
     * @param z 输入复数
     * @return {@code acos(z)}
     */
    public static Complex cacos(Complex z) {
        Complex w = casin(z);
        return new Complex(PI_2 - w.re, -w.im);
    }

    /**
     * {@code double complex catan(double complex z)}：复数反正切（Moshier/OpenBSD 实现）。
     *
     * @param z 输入复数
     * @return {@code atan(z)}
     */
    public static Complex catan(Complex z) {
        double x = z.re;
        double y = z.im;
        double x2 = x * x;
        double a = 1.0 - x2 - (y * y);
        double t = 0.5 * Math.atan2(2.0 * x, a);
        double w = redupi(t);
        double ym = y - 1.0;
        a = x2 + ym * ym;
        double yp = y + 1.0;
        a = (x2 + yp * yp) / a;
        return new Complex(w, 0.25 * Math.log(a));
    }

    /**
     * 把角度 {@code x} 归约到 {@code [-pi/2, pi/2]} 附近，消除大整数倍 π 的误差。
     *
     * @param x 输入角度
     * @return 归约后的角度
     */
    private static double redupi(double x) {
        double t = x / Math.PI;
        t += (t >= 0.0) ? 0.5 : -0.5;
        long i = (long) t;
        double ti = i;
        return ((x - ti * DP1) - ti * DP2) - ti * DP3;
    }

    // ------------------------------------------------------------------
    // 双曲：csinh / ccosh / ctanh / casinh / cacosh / catanh
    // ------------------------------------------------------------------

    /**
     * {@code double complex csinh(double complex z)}：复数双曲正弦。
     *
     * <p>{@code sinh(x + iy) = sinh x cos y + i cosh x sin y}；对 {@code |x| >= 22}
     * 走 {@code cosh x ~= exp|x|/2} 近似，对超大参数走缩放或溢出路径。</p>
     *
     * @param z 输入复数
     * @return {@code sinh(z)}
     */
    public static Complex csinh(Complex z) {
        double x = z.re;
        double y = z.im;
        if (Double.isFinite(x) && Double.isFinite(y)) {
            if (y == 0.0) {
                return new Complex(Math.sinh(x), y);
            }
            if (Math.abs(x) < 22.0) {
                return new Complex(Math.sinh(x) * Math.cos(y), Math.cosh(x) * Math.sin(y));
            }
            if (Math.abs(x) < 710.0) {
                double h = Math.exp(Math.abs(x)) * 0.5;
                return new Complex(Math.copySign(h, x) * Math.cos(y), h * Math.sin(y));
            }
            if (Math.abs(x) < 1455.0) {
                Complex q = ldexpCexp(new Complex(Math.abs(x), y), -1);
                return new Complex(q.re * Math.copySign(1.0, x), q.im);
            }
            double h = HUGE * x;
            return new Complex(h * Math.cos(y), h * h * Math.sin(y));
        }
        if (x == 0.0 && !Double.isFinite(y)) {
            return new Complex(Math.copySign(0.0, x * (y - y)), y - y);
        }
        if (y == 0.0 && !Double.isFinite(x)) {
            if (Double.isInfinite(x)) {
                return new Complex(x, y);
            }
            return new Complex(x, Math.copySign(0.0, y));
        }
        if (Double.isFinite(x) && !Double.isFinite(y)) {
            return new Complex(y - y, x * (y - y));
        }
        if (Double.isInfinite(x)) {
            if (!Double.isFinite(y)) {
                return new Complex(x * x, x * (y - y));
            }
            return new Complex(x * Math.cos(y), INF * Math.sin(y));
        }
        return new Complex((x * x) * (y - y), (x + x) * (y - y));
    }

    /**
     * {@code double complex ccosh(double complex z)}：复数双曲余弦。
     *
     * <p>{@code cosh(x + iy) = cosh x cos y + i sinh x sin y}。</p>
     *
     * @param z 输入复数
     * @return {@code cosh(z)}
     */
    public static Complex ccosh(Complex z) {
        double x = z.re;
        double y = z.im;
        if (Double.isFinite(x) && Double.isFinite(y)) {
            if (y == 0.0) {
                return new Complex(Math.cosh(x), x * y);
            }
            if (Math.abs(x) < 22.0) {
                return new Complex(Math.cosh(x) * Math.cos(y), Math.sinh(x) * Math.sin(y));
            }
            if (Math.abs(x) < 710.0) {
                double h = Math.exp(Math.abs(x)) * 0.5;
                return new Complex(h * Math.cos(y), Math.copySign(h, x) * Math.sin(y));
            }
            if (Math.abs(x) < 1455.0) {
                Complex q = ldexpCexp(new Complex(Math.abs(x), y), -1);
                return new Complex(q.re, q.im * Math.copySign(1.0, x));
            }
            double h = HUGE * x;
            return new Complex(h * h * Math.cos(y), h * Math.sin(y));
        }
        if (x == 0.0 && !Double.isFinite(y)) {
            return new Complex(y - y, Math.copySign(0.0, x * (y - y)));
        }
        if (y == 0.0 && !Double.isFinite(x)) {
            if (Double.isInfinite(x)) {
                return new Complex(x * x, Math.copySign(0.0, x) * y);
            }
            return new Complex(x * x, Math.copySign(0.0, (x + x) * y));
        }
        if (Double.isFinite(x) && !Double.isFinite(y)) {
            return new Complex(y - y, x * (y - y));
        }
        if (Double.isInfinite(x)) {
            if (!Double.isFinite(y)) {
                return new Complex(x * x, x * (y - y));
            }
            return new Complex((x * x) * Math.cos(y), x * Math.sin(y));
        }
        return new Complex((x * x) * (y - y), (x + x) * (y - y));
    }

    /**
     * {@code double complex ctanh(double complex z)}：复数双曲正切（Kahan 算法）。
     *
     * @param z 输入复数
     * @return {@code tanh(z)}
     */
    public static Complex ctanh(Complex z) {
        double x = z.re;
        double y = z.im;
        if (!Double.isFinite(x)) {
            if (Double.isNaN(x)) {
                return new Complex(x, (y == 0.0) ? y : x * y);
            }
            double sx = Math.copySign(1.0, x);
            double phase = Double.isInfinite(y) ? y : Math.sin(y) * Math.cos(y);
            return new Complex(sx, Math.copySign(0.0, phase));
        }
        if (!Double.isFinite(y)) {
            return new Complex(x != 0.0 ? y - y : x, y - y);
        }
        if (Math.abs(x) >= 22.0) {
            double expMx = Math.exp(-Math.abs(x));
            return new Complex(Math.copySign(1.0, x), 4 * Math.sin(y) * Math.cos(y) * expMx * expMx);
        }
        double t = Math.tan(y);
        double beta = 1.0 + t * t;
        double s = Math.sinh(x);
        double rho = Math.sqrt(1 + s * s);
        double denom = 1 + beta * s * s;
        return new Complex((beta * rho * s) / denom, t / denom);
    }

    /**
     * {@code double complex casinh(double complex z)}：复数反双曲正弦，
     * 等价于 {@code -i * asin(i z)}。
     *
     * @param z 输入复数
     * @return {@code asinh(z)}
     */
    public static Complex casinh(Complex z) {
        Complex w = casin(new Complex(-z.im, z.re));
        return new Complex(w.im, -w.re);
    }

    /**
     * {@code double complex cacosh(double complex z)}：复数反双曲余弦，
     * 等价于 {@code i * acos(z)}，分支符号由虚部符号决定。
     *
     * @param z 输入复数
     * @return {@code acosh(z)}
     */
    public static Complex cacosh(Complex z) {
        boolean zineg = signbit(z.im);
        Complex w = cacos(z);
        if (zineg) {
            return new Complex(w.im, -w.re);
        }
        return new Complex(-w.im, w.re);
    }

    /**
     * {@code double complex catanh(double complex z)}：复数反双曲正切，
     * 等价于 {@code -i * atan(i z)}。
     *
     * @param z 输入复数
     * @return {@code atanh(z)}
     */
    public static Complex catanh(Complex z) {
        Complex w = catan(new Complex(-z.im, z.re));
        return new Complex(w.im, -w.re);
    }

    // ------------------------------------------------------------------
    // float 变体：double 结果收窄到 float 精度（两次舍入）
    // ------------------------------------------------------------------

    /**
     * {@code float cabsf(float complex z)}：{@code float} 版模长。
     *
     * @param z 输入复数
     * @return 模长（收窄为 {@code float}）
     */
    public static float cabsf(Complex z) {
        return (float) cabs(z);
    }

    /**
     * {@code float cargf(float complex z)}：{@code float} 版相位角。
     *
     * @param z 输入复数
     * @return 相位角（收窄为 {@code float}）
     */
    public static float cargf(Complex z) {
        return (float) carg(z);
    }

    /**
     * {@code float crealf(float complex z)}：返回实部（收窄为 {@code float}）。
     *
     * @param z 输入复数
     * @return 实部
     */
    public static float crealf(Complex z) {
        return (float) z.re;
    }

    /**
     * {@code float cimagf(float complex z)}：返回虚部（收窄为 {@code float}）。
     *
     * @param z 输入复数
     * @return 虚部
     */
    public static float cimagf(Complex z) {
        return (float) z.im;
    }

    /**
     * {@code float complex conjf(float complex z)}：{@code float} 版共轭。
     *
     * @param z 输入复数
     * @return 共轭复数（分量收窄为 {@code float}）
     */
    public static Complex conjf(Complex z) {
        return narrow(conj(z));
    }

    /**
     * {@code float complex cprojf(float complex z)}：{@code float} 版黎曼球投影。
     *
     * @param z 输入复数
     * @return 投影结果（分量收窄为 {@code float}）
     */
    public static Complex cprojf(Complex z) {
        return narrow(cproj(z));
    }

    /**
     * {@code float complex cexpf(float complex z)}：{@code float} 版指数。
     *
     * @param z 输入复数
     * @return {@code exp(z)}（分量收窄为 {@code float}）
     */
    public static Complex cexpf(Complex z) {
        return narrow(cexp(z));
    }

    /**
     * {@code float complex clogf(float complex z)}：{@code float} 版对数。
     *
     * @param z 输入复数
     * @return {@code log(z)}（分量收窄为 {@code float}）
     */
    public static Complex clogf(Complex z) {
        return narrow(clog(z));
    }

    /**
     * {@code float complex csqrtf(float complex z)}：{@code float} 版平方根。
     *
     * @param z 输入复数
     * @return {@code sqrt(z)}（分量收窄为 {@code float}）
     */
    public static Complex csqrtf(Complex z) {
        return narrow(csqrt(z));
    }

    /**
     * {@code float complex cpowf(float complex z, float complex c)}：{@code float} 版幂。
     *
     * @param z 底数
     * @param c 指数
     * @return {@code z^c}（分量收窄为 {@code float}）
     */
    public static Complex cpowf(Complex z, Complex c) {
        return narrow(cpow(z, c));
    }

    /**
     * {@code float complex csinf(float complex z)}：{@code float} 版正弦。
     *
     * @param z 输入复数
     * @return {@code sin(z)}（分量收窄为 {@code float}）
     */
    public static Complex csinf(Complex z) {
        return narrow(csin(z));
    }

    /**
     * {@code float complex ccosf(float complex z)}：{@code float} 版余弦。
     *
     * @param z 输入复数
     * @return {@code cos(z)}（分量收窄为 {@code float}）
     */
    public static Complex ccosf(Complex z) {
        return narrow(ccos(z));
    }

    /**
     * {@code float complex ctanf(float complex z)}：{@code float} 版正切。
     *
     * @param z 输入复数
     * @return {@code tan(z)}（分量收窄为 {@code float}）
     */
    public static Complex ctanf(Complex z) {
        return narrow(ctan(z));
    }

    /**
     * {@code float complex casinf(float complex z)}：{@code float} 版反正弦。
     *
     * @param z 输入复数
     * @return {@code asin(z)}（分量收窄为 {@code float}）
     */
    public static Complex casinf(Complex z) {
        return narrow(casin(z));
    }

    /**
     * {@code float complex cacosf(float complex z)}：{@code float} 版反余弦。
     *
     * @param z 输入复数
     * @return {@code acos(z)}（分量收窄为 {@code float}）
     */
    public static Complex cacosf(Complex z) {
        return narrow(cacos(z));
    }

    /**
     * {@code float complex catanf(float complex z)}：{@code float} 版反正切。
     *
     * @param z 输入复数
     * @return {@code atan(z)}（分量收窄为 {@code float}）
     */
    public static Complex catanf(Complex z) {
        return narrow(catan(z));
    }

    /**
     * {@code float complex csinhf(float complex z)}：{@code float} 版双曲正弦。
     *
     * @param z 输入复数
     * @return {@code sinh(z)}（分量收窄为 {@code float}）
     */
    public static Complex csinhf(Complex z) {
        return narrow(csinh(z));
    }

    /**
     * {@code float complex ccoshf(float complex z)}：{@code float} 版双曲余弦。
     *
     * @param z 输入复数
     * @return {@code cosh(z)}（分量收窄为 {@code float}）
     */
    public static Complex ccoshf(Complex z) {
        return narrow(ccosh(z));
    }

    /**
     * {@code float complex ctanhf(float complex z)}：{@code float} 版双曲正切。
     *
     * @param z 输入复数
     * @return {@code tanh(z)}（分量收窄为 {@code float}）
     */
    public static Complex ctanhf(Complex z) {
        return narrow(ctanh(z));
    }

    /**
     * {@code float complex casinhf(float complex z)}：{@code float} 版反双曲正弦。
     *
     * @param z 输入复数
     * @return {@code asinh(z)}（分量收窄为 {@code float}）
     */
    public static Complex casinhf(Complex z) {
        return narrow(casinh(z));
    }

    /**
     * {@code float complex cacoshf(float complex z)}：{@code float} 版反双曲余弦。
     *
     * @param z 输入复数
     * @return {@code acosh(z)}（分量收窄为 {@code float}）
     */
    public static Complex cacoshf(Complex z) {
        return narrow(cacosh(z));
    }

    /**
     * {@code float complex catanhf(float complex z)}：{@code float} 版反双曲正切。
     *
     * @param z 输入复数
     * @return {@code atanh(z)}（分量收窄为 {@code float}）
     */
    public static Complex catanhf(Complex z) {
        return narrow(catanh(z));
    }

    // ------------------------------------------------------------------
    // 内部辅助
    // ------------------------------------------------------------------

    /**
     * 复数乘法 {@code a * b}。
     *
     * @param a 左操作数
     * @param b 右操作数
     * @return 乘积
     */
    private static Complex cmul(Complex a, Complex b) {
        return new Complex(a.re * b.re - a.im * b.im, a.re * b.im + a.im * b.re);
    }

    /**
     * 复数加法 {@code a + b}。
     *
     * @param a 左操作数
     * @param b 右操作数
     * @return 和
     */
    private static Complex cadd(Complex a, Complex b) {
        return new Complex(a.re + b.re, a.im + b.im);
    }

    /**
     * 将复数各分量收窄为 {@code float} 后存回 {@code double} 字段。
     *
     * @param z 输入复数
     * @return 收窄后的复数
     */
    private static Complex narrow(Complex z) {
        return new Complex((float) z.re, (float) z.im);
    }

    /**
     * 判断 {@code x} 的符号位是否为负（含 {@code -0.0}）。
     *
     * @param x 输入值
     * @return 符号位为负返回 {@code true}
     */
    private static boolean signbit(double x) {
        return Math.copySign(1.0, x) < 0;
    }
}
