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

/*
 * 移植自 musl libc src/math/j0.c / j1.c / jn.c。
 * 原实现基于 FreeBSD /usr/src/lib/msun/src/e_j0.c / e_j1.c / e_jn.c：
 *
 *   Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 *
 *   Developed at SunSoft, a Sun Microsystems, Inc. business.
 *   Permission to use, copy, modify, and distribute this software is freely
 *   granted, provided that this notice is preserved.
 *
 * BSD 式许可证与仓库 Apache-2.0 兼容，此处保留以上版权声明。
 */

package ohos.musl.math;

/**
 * Java 版本的 {@code <math.h>} Bessel 函数（第一/第二类，整数阶）。
 *
 * <p>移植 musl {@code src/math/} 的 {@code j0/j1/jn/y0/y1/yn} 实现（源自 Sun
 * msun 系数表算法），含各分段的 p/q 有理逼近表与连分式后向递推。</p>
 *
 * <ul>
 *   <li>C 的 {@code GET_HIGH_WORD/EXTRACT_WORDS} 位操作以
 *       {@link Double#doubleToRawLongBits(double)} 复刻。</li>
 *   <li>特殊值沿用 musl：{@code j(±inf)=0}、{@code j(nan)=nan}、
 *       {@code y(0)=-inf}、{@code y(x<0)=NaN}、{@code y(+inf)=0}。</li>
 *   <li>无 fenv：不做 inexact/下溢标志，精度与 musl 一致（约 1~2 ulp）。</li>
 * </ul>
 */
public final class BesselFuncs {

    private BesselFuncs() {
        // 工具类，禁止实例化。
    }

    /** {@code 1/sqrt(pi)}，用于 |x|>=2 的渐近展开。 */
    private static final double INV_SQRT_PI = 5.64189583547756279280e-01;

    /** {@code 2/pi}，用于第二类函数的对数项。 */
    private static final double TWO_OVER_PI = 6.36619772367581382433e-01;

    // ------------------------------------------------------------------
    // j0：第一类 0 阶
    // ------------------------------------------------------------------

    /** {@code R(x)} 系数（|x| < 2 分段），对齐 musl j0.c 的 R0 组。 */
    private static final double R02 = 1.56249999999999947958e-02;
    private static final double R03 = -1.89979294238854721751e-04;
    private static final double R04 = 1.82954049532700665670e-06;
    private static final double R05 = -4.61832688532103189199e-09;
    /** {@code S(x)} 系数（|x| < 2 分段），对齐 musl j0.c 的 S0 组。 */
    private static final double S01 = 1.56191029464890010492e-02;
    private static final double S02 = 1.16926784663337450260e-04;
    private static final double S03 = 5.13546550207318111446e-07;
    private static final double S04 = 1.16614003333790000205e-09;

    /** 第二类小量级有理逼近系数 U(z)，对齐 musl j0.c 的 u0 组。 */
    private static final double U00 = -7.38042951086872317523e-02;
    private static final double U01 = 1.76666452509181115538e-01;
    private static final double U02 = -1.38185671945596898896e-02;
    private static final double U03 = 3.47453432093683650238e-04;
    private static final double U04 = -3.81407053724364161125e-06;
    private static final double U05 = 1.95590137035022920206e-08;
    private static final double U06 = -3.98205194132103398453e-11;
    /** 第二类小量级有理逼近系数 V(z)，对齐 musl j0.c 的 v0 组。 */
    private static final double V01 = 1.27304834834123699328e-02;
    private static final double V02 = 7.60068627350353253702e-05;
    private static final double V03 = 2.59150851840457805467e-07;
    private static final double V04 = 4.41110311332675467403e-10;

    /** pzero 各分段 R 系数（x ∈ [inf,8]/[8,4.545]/[4.547,2.857]/[2.857,2]）。 */
    private static final double[] P_R8 = {0.0, -7.03124999999900357484e-02, -8.08167041275349795626e+00,
            -2.57063105679704847262e+02, -2.48521641009428822144e+03, -5.25304380490729545272e+03};
    private static final double[] P_S8 = {1.16534364619668181717e+02, 3.83374475364121826715e+03,
            4.05978572648472545552e+04, 1.16752972564375915681e+05, 4.76277284146730962675e+04};
    private static final double[] P_R5 = {-1.14125464691894502584e-11, -7.03124940873599280078e-02,
            -4.15961064470587782438e+00, -6.76747652265167261021e+01, -3.31231299649172967747e+02,
            -3.46433388365604912451e+02};
    private static final double[] P_S5 = {6.07539382692300335975e+01, 1.05125230595704579173e+03,
            5.97897094333855784498e+03, 9.62544514357774460223e+03, 2.40605815922939109441e+03};
    private static final double[] P_R3 = {-2.54704601771951915620e-09, -7.03119616381481654654e-02,
            -2.40903221549529611423e+00, -2.19659774734883086467e+01, -5.80791704701737572236e+01,
            -3.14479470594888503854e+01};
    private static final double[] P_S3 = {3.58560338055209726349e+01, 3.61513983050303863820e+02,
            1.19360783792111533330e+03, 1.12799679856907414432e+03, 1.73580930813335754692e+02};
    private static final double[] P_R2 = {-8.87534333032526411254e-08, -7.03030995483624743247e-02,
            -1.45073846780952986357e+00, -7.63569613823527770791e+00, -1.11931668860356747786e+01,
            -3.23364579351335335033e+00};
    private static final double[] P_S2 = {2.22202997532088808441e+01, 1.36206794218215208048e+02,
            2.70470278658083486789e+02, 1.53875394208320329881e+02, 1.46576176948256193810e+01};

    /** qzero 各分段 R 系数。 */
    private static final double[] Q_R8 = {0.0, 7.32421874999935051953e-02, 1.17682064682252693899e+01,
            5.57673380256401856059e+02, 8.85919720756468632317e+03, 3.70146267776887834771e+04};
    private static final double[] Q_S8 = {1.63776026895689824414e+02, 8.09834494656449805916e+03,
            1.42538291419120476348e+05, 8.03309257119514397345e+05, 8.40501579819060512818e+05,
            -3.43899293537866615225e+05};
    private static final double[] Q_R5 = {1.84085963594515531381e-11, 7.32421766612684765896e-02,
            5.83563508962056953777e+00, 1.35111577286449829671e+02, 1.02724376596164097464e+03,
            1.98997785864605384631e+03};
    private static final double[] Q_S5 = {8.27766102236537761883e+01, 2.07781416421392987104e+03,
            1.88472887785718085070e+04, 5.67511122894947329769e+04, 3.59767538425114471465e+04,
            -5.35434275601944773371e+03};
    private static final double[] Q_R3 = {4.37741014089738620906e-09, 7.32411180042911447163e-02,
            3.34423137516170720929e+00, 4.26218440745412650017e+01, 1.70808091340565596283e+02,
            1.66733948696651168575e+02};
    private static final double[] Q_S3 = {4.87588729724587182091e+01, 7.09689221056606015736e+02,
            3.70414822620111362994e+03, 6.46042516752568917582e+03, 2.51633368920368957333e+03,
            -1.49247451836156386662e+02};
    private static final double[] Q_R2 = {1.50444444886983272379e-07, 7.32234265963079278272e-02,
            1.99819174093815998816e+00, 1.44956029347885735348e+01, 3.16662317504781540833e+01,
            1.62527075710929267416e+01};
    private static final double[] Q_S2 = {3.03655848355219184498e+01, 2.69348118608049844624e+02,
            8.44783757595320139444e+02, 8.82935845112488550512e+02, 2.12666388511798828631e+02,
            -5.31095493882666946917e+00};

    /** 取 {@code double} 的高 32 位（符号 + 指数 + 高位尾数），对齐 musl GET_HIGH_WORD。 */
    private static int highWord(double x) {
        return (int) (Double.doubleToRawLongBits(x) >>> 32);
    }

    /** 取 {@code double} 的低 32 位（低位尾数），对齐 musl EXTRACT_WORDS 的 lx。 */
    private static int lowWord(double x) {
        return (int) (Double.doubleToRawLongBits(x) & 0xffffffffL);
    }

    /** j0/y0 在 |x|>=2 的共用渐近计算，对齐 musl j0.c 的 common()。 */
    private static double common0(int ix, double x, boolean y0) {
        double s = Math.sin(x);
        double c = Math.cos(x);
        if (y0) {
            c = -c;
        }
        double cc = s + c;
        if (ix < 0x7fe00000) {
            double ss = s - c;
            double z = -Math.cos(2 * x);
            if (s * c < 0) {
                cc = z / ss;
            } else {
                ss = z / cc;
            }
            if (ix < 0x48000000) {
                if (y0) {
                    ss = -ss;
                }
                cc = pzero(x) * cc - qzero(x) * ss;
            }
        }
        return INV_SQRT_PI * cc / Math.sqrt(x);
    }

    /**
     * {@code double j0(double x)}：第一类 0 阶 Bessel 函数。特殊值：{@code j0(0)=1}、
     * {@code j0(±inf)=0}、{@code j0(nan)=nan}。
     *
     * @param x 输入值
     * @return {@code j0(x)}
     */
    public static double j0(double x) {
        int ix = highWord(x) & 0x7fffffff;
        if (ix >= 0x7ff00000) {
            return 1 / (x * x);
        }
        x = Math.abs(x);
        if (ix >= 0x40000000) {
            return common0(ix, x, false);
        }
        if (ix >= 0x3f200000) {
            double z = x * x;
            double r = z * (R02 + z * (R03 + z * (R04 + z * R05)));
            double s = 1 + z * (S01 + z * (S02 + z * (S03 + z * S04)));
            return (1 + x / 2) * (1 - x / 2) + z * (r / s);
        }
        if (ix >= 0x38000000) {
            x = 0.25 * x * x;
        }
        return 1 - x;
    }

    /**
     * {@code double y0(double x)}：第二类 0 阶 Bessel 函数。特殊值：{@code y0(0)=-inf}、
     * {@code y0(x<0)=NaN}、{@code y0(+inf)=0}。
     *
     * @param x 输入值
     * @return {@code y0(x)}
     */
    public static double y0(double x) {
        int ix = highWord(x);
        int lx = lowWord(x);
        if ((ix << 1 | lx) == 0) {
            return -1.0 / 0.0;
        }
        if ((ix >>> 31) != 0) {
            return 0.0 / 0.0;
        }
        if (ix >= 0x7ff00000) {
            return 1 / x;
        }
        if (ix >= 0x40000000) {
            return common0(ix, x, true);
        }
        if (ix >= 0x3e400000) {
            double z = x * x;
            double u = U00 + z * (U01 + z * (U02 + z * (U03 + z * (U04 + z * (U05 + z * U06)))));
            double v = 1.0 + z * (V01 + z * (V02 + z * (V03 + z * V04)));
            return u / v + TWO_OVER_PI * (j0(x) * Math.log(x));
        }
        return U00 + TWO_OVER_PI * Math.log(x);
    }

    /** j0 的渐近有理逼近（x>=2，取 {8,4.545,2.857} 分段），对齐 musl j0.c 的 pzero()。 */
    private static double pzero(double x) {
        int ix = highWord(x) & 0x7fffffff;
        final double[] p;
        final double[] q;
        if (ix >= 0x40200000) {
            p = P_R8;
            q = P_S8;
        } else if (ix >= 0x40122E8B) {
            p = P_R5;
            q = P_S5;
        } else if (ix >= 0x4006DB6D) {
            p = P_R3;
            q = P_S3;
        } else {
            p = P_R2;
            q = P_S2;
        }
        double z = 1.0 / (x * x);
        double r = p[0] + z * (p[1] + z * (p[2] + z * (p[3] + z * (p[4] + z * p[5]))));
        double s = 1.0 + z * (q[0] + z * (q[1] + z * (q[2] + z * (q[3] + z * q[4]))));
        return 1.0 + r / s;
    }

    /** y0 的渐近有理逼近（x>=2），对齐 musl j0.c 的 qzero()。 */
    private static double qzero(double x) {
        int ix = highWord(x) & 0x7fffffff;
        final double[] p;
        final double[] q;
        if (ix >= 0x40200000) {
            p = Q_R8;
            q = Q_S8;
        } else if (ix >= 0x40122E8B) {
            p = Q_R5;
            q = Q_S5;
        } else if (ix >= 0x4006DB6D) {
            p = Q_R3;
            q = Q_S3;
        } else {
            p = Q_R2;
            q = Q_S2;
        }
        double z = 1.0 / (x * x);
        double r = p[0] + z * (p[1] + z * (p[2] + z * (p[3] + z * (p[4] + z * p[5]))));
        double s = 1.0 + z * (q[0] + z * (q[1] + z * (q[2] + z * (q[3] + z * (q[4] + z * q[5])))));
        return (-.125 + r / s) / x;
    }

    // ------------------------------------------------------------------
    // j1：第一类 1 阶
    // ------------------------------------------------------------------

    /** {@code R(x)} 系数（|x| < 2 分段），对齐 musl j1.c 的 r0 组。 */
    private static final double R00 = -6.25000000000000000000e-02;
    private static final double R01 = 1.40705666955189706048e-03;
    private static final double R02_1 = -1.59955631084035597520e-05;
    private static final double R03_1 = 4.96727999609584448412e-08;
    /** {@code S(x)} 系数（|x| < 2 分段），对齐 musl j1.c 的 s0 组。 */
    private static final double S01_1 = 1.91537599538363460805e-02;
    private static final double S02_1 = 1.85946785588630915560e-04;
    private static final double S03_1 = 1.17718464042623683263e-06;
    private static final double S04_1 = 5.04636257076217042715e-09;
    private static final double S05_1 = 1.23542274426137913908e-11;

    /** 第二类小量级有理逼近系数 U(z)，对齐 musl j1.c 的 U0 组。 */
    private static final double[] U0 = {-1.96057090646238940668e-01, 5.04438716639811282616e-02,
            -1.91256895875763547298e-03, 2.35252600561610495928e-05, -9.19099158039878874504e-08};
    /** 第二类小量级有理逼近系数 V(z)，对齐 musl j1.c 的 V0 组。 */
    private static final double[] V0 = {1.99167318236649903973e-02, 2.02552581025135171496e-04,
            1.35608801097516229404e-06, 6.22741452364621501295e-09, 1.66559246207992079114e-11};

    /** pone 各分段 R 系数，对齐 musl j1.c 的 pr 组。 */
    private static final double[] P_R8_1 = {0.0, 1.17187499999988647970e-01, 1.32394806593073575129e+01,
            4.12051854307378562225e+02, 3.87474538913960532227e+03, 7.91447954031891731574e+03};
    private static final double[] P_S8_1 = {1.14207370375678408436e+02, 3.65093083420853463394e+03,
            3.69562060269033463555e+04, 9.76027935934950801311e+04, 3.08042720627888811578e+04};
    private static final double[] P_R5_1 = {1.31990519556243522749e-11, 1.17187493190614097638e-01,
            6.80275127868432871736e+00, 1.08308182990189109773e+02, 5.17636139533199752805e+02,
            5.28715201363337541807e+02};
    private static final double[] P_S5_1 = {5.92805987221131331921e+01, 9.91401418733614377743e+02,
            5.35326695291487976647e+03, 7.84469031749551231769e+03, 1.50404688810361062679e+03};
    private static final double[] P_R3_1 = {3.02503916137373618024e-09, 1.17186865567253592491e-01,
            3.93297750033315640650e+00, 3.51194035591636932736e+01, 9.10550110750781271918e+01,
            4.85590685197364919645e+01};
    private static final double[] P_S3_1 = {3.47913095001251519989e+01, 3.36762458747825746741e+02,
            1.04687139975775130551e+03, 8.90811346398256432622e+02, 1.03787932439639277504e+02};
    private static final double[] P_R2_1 = {1.07710830106873743082e-07, 1.17176219462683348094e-01,
            2.36851496667608785174e+00, 1.22426109148261232917e+01, 1.76939711271687727390e+01,
            5.07352312588818499250e+00};
    private static final double[] P_S2_1 = {2.14364859363821409488e+01, 1.25290227168402751090e+02,
            2.32276469057162813669e+02, 1.17679373287147100768e+02, 8.36463893371618283368e+00};

    /** qone 各分段 R 系数，对齐 musl j1.c 的 qr 组。 */
    private static final double[] Q_R8_1 = {0.0, -1.02539062499992714161e-01, -1.62717534544589987888e+01,
            -7.59601722513950107896e+02, -1.18498066702429587167e+04, -4.84385124285750353010e+04};
    private static final double[] Q_S8_1 = {1.61395369700722909556e+02, 7.82538599923348465381e+03,
            1.33875336287249578163e+05, 7.19657723683240939863e+05, 6.66601232617776375264e+05,
            -2.94490264303834643215e+05};
    private static final double[] Q_R5_1 = {-2.08979931141764104297e-11, -1.02539050241375426231e-01,
            -8.05644828123936029840e+00, -1.83669607474888380239e+02, -1.37319376065508163265e+03,
            -2.61244440453215656817e+03};
    private static final double[] Q_S5_1 = {8.12765501384335777857e+01, 1.99179873460485964642e+03,
            1.74684851924908907677e+04, 4.98514270910352279316e+04, 2.79480751638918118260e+04,
            -4.71918354795128470869e+03};
    private static final double[] Q_R3_1 = {-5.07831226461766561369e-09, -1.02537829820837089745e-01,
            -4.61011581139473403113e+00, -5.78472216562783643212e+01, -2.28244540737631695038e+02,
            -2.19210128478909325622e+02};
    private static final double[] Q_S3_1 = {4.76651550323729509273e+01, 6.73865112676699709482e+02,
            3.38015286679526343505e+03, 5.54772909720722782367e+03, 1.90311919338810798763e+03,
            -1.35201191444307340817e+02};
    private static final double[] Q_R2_1 = {-1.78381727510958865572e-07, -1.02517042607985553460e-01,
            -2.75220568278187460720e+00, -1.96636162643703720221e+01, -4.23253133372830490089e+01,
            -2.13719211703704061733e+01};
    private static final double[] Q_S2_1 = {2.95333629060523854548e+01, 2.52981549982190529136e+02,
            7.57502834868645436472e+02, 7.39393205320467245656e+02, 1.55949003336666123687e+02,
            -4.95949898822628210127e+00};

    /** j1/y1 在 |x|>=2 的共用渐近计算，对齐 musl j1.c 的 common()。 */
    private static double common1(int ix, double x, boolean y1, int sign) {
        double s = Math.sin(x);
        if (y1) {
            s = -s;
        }
        double c = Math.cos(x);
        double cc = s - c;
        if (ix < 0x7fe00000) {
            double ss = -s - c;
            double z = Math.cos(2 * x);
            if (s * c > 0) {
                cc = z / ss;
            } else {
                ss = z / cc;
            }
            if (ix < 0x48000000) {
                if (y1) {
                    ss = -ss;
                }
                cc = pone(x) * cc - qone(x) * ss;
            }
        }
        if (sign != 0) {
            cc = -cc;
        }
        return INV_SQRT_PI * cc / Math.sqrt(x);
    }

    /**
     * {@code double j1(double x)}：第一类 1 阶 Bessel 函数。特殊值：{@code j1(0)=0}、
     * {@code j1(±inf)=0}、{@code j1(nan)=nan}。
     *
     * @param x 输入值
     * @return {@code j1(x)}
     */
    public static double j1(double x) {
        int ix = highWord(x);
        int sign = ix >>> 31;
        ix &= 0x7fffffff;
        if (ix >= 0x7ff00000) {
            return 1 / (x * x);
        }
        if (ix >= 0x40000000) {
            return common1(ix, Math.abs(x), false, sign);
        }
        double z;
        if (ix >= 0x38000000) {
            z = x * x;
            double r = z * (R00 + z * (R01 + z * (R02_1 + z * R03_1)));
            double s = 1 + z * (S01_1 + z * (S02_1 + z * (S03_1 + z * (S04_1 + z * S05_1))));
            z = r / s;
        } else {
            z = x;
        }
        return (0.5 + z) * x;
    }

    /**
     * {@code double y1(double x)}：第二类 1 阶 Bessel 函数。特殊值：{@code y1(0)=-inf}、
     * {@code y1(x<0)=NaN}、{@code y1(+inf)=0}。
     *
     * @param x 输入值
     * @return {@code y1(x)}
     */
    public static double y1(double x) {
        int ix = highWord(x);
        int lx = lowWord(x);
        if ((ix << 1 | lx) == 0) {
            return -1.0 / 0.0;
        }
        if ((ix >>> 31) != 0) {
            return 0.0 / 0.0;
        }
        if (ix >= 0x7ff00000) {
            return 1 / x;
        }
        if (ix >= 0x40000000) {
            return common1(ix, x, true, 0);
        }
        if (ix < 0x3c900000) {
            return -TWO_OVER_PI / x;
        }
        double z = x * x;
        double u = U0[0] + z * (U0[1] + z * (U0[2] + z * (U0[3] + z * U0[4])));
        double v = 1 + z * (V0[0] + z * (V0[1] + z * (V0[2] + z * (V0[3] + z * V0[4]))));
        return x * (u / v) + TWO_OVER_PI * (j1(x) * Math.log(x) - 1 / x);
    }

    /** j1 的渐近有理逼近（x>=2），对齐 musl j1.c 的 pone()。 */
    private static double pone(double x) {
        int ix = highWord(x) & 0x7fffffff;
        final double[] p;
        final double[] q;
        if (ix >= 0x40200000) {
            p = P_R8_1;
            q = P_S8_1;
        } else if (ix >= 0x40122E8B) {
            p = P_R5_1;
            q = P_S5_1;
        } else if (ix >= 0x4006DB6D) {
            p = P_R3_1;
            q = P_S3_1;
        } else {
            p = P_R2_1;
            q = P_S2_1;
        }
        double z = 1.0 / (x * x);
        double r = p[0] + z * (p[1] + z * (p[2] + z * (p[3] + z * (p[4] + z * p[5]))));
        double s = 1.0 + z * (q[0] + z * (q[1] + z * (q[2] + z * (q[3] + z * q[4]))));
        return 1.0 + r / s;
    }

    /** y1 的渐近有理逼近（x>=2），对齐 musl j1.c 的 qone()。 */
    private static double qone(double x) {
        int ix = highWord(x) & 0x7fffffff;
        final double[] p;
        final double[] q;
        if (ix >= 0x40200000) {
            p = Q_R8_1;
            q = Q_S8_1;
        } else if (ix >= 0x40122E8B) {
            p = Q_R5_1;
            q = Q_S5_1;
        } else if (ix >= 0x4006DB6D) {
            p = Q_R3_1;
            q = Q_S3_1;
        } else {
            p = Q_R2_1;
            q = Q_S2_1;
        }
        double z = 1.0 / (x * x);
        double r = p[0] + z * (p[1] + z * (p[2] + z * (p[3] + z * (p[4] + z * p[5]))));
        double s = 1.0 + z * (q[0] + z * (q[1] + z * (q[2] + z * (q[3] + z * (q[4] + z * q[5])))));
        return (.375 + r / s) / x;
    }

    // ------------------------------------------------------------------
    // jn / yn：第一/第二类 n 阶
    // ------------------------------------------------------------------

    /**
     * {@code double jn(int n, double x)}：第一类 n 阶 Bessel 函数。对齐 musl jn.c：
     * n<=x 用前向递推，n>x 用连分式求 J(n)/J(n-1) 后做后向递推；超大 x 用渐近式。
     * 特殊值：{@code jn(n,±inf)=0}、{@code jn(n,nan)=nan}。
     *
     * @param n 阶数（可为负）
     * @param x 输入值
     * @return {@code jn(n, x)}
     */
    public static double jn(int n, double x) {
        int ix = highWord(x);
        int lx = lowWord(x);
        int sign = ix >>> 31;
        ix &= 0x7fffffff;
        if ((ix | (lx | -lx) >>> 31) > 0x7ff00000) {
            return x;
        }
        if (n == 0) {
            return j0(x);
        }
        int nm1;
        if (n < 0) {
            nm1 = -(n + 1);
            x = -x;
            sign ^= 1;
        } else {
            nm1 = n - 1;
        }
        if (nm1 == 0) {
            return j1(x);
        }
        sign &= n;
        x = Math.abs(x);
        double a;
        double b;
        if ((ix | lx) == 0 || ix == 0x7ff00000) {
            b = 0.0;
        } else if (nm1 < x) {
            double temp;
            if (ix >= 0x52d00000) {
                switch (nm1 & 3) {
                    case 0: temp = -Math.cos(x) + Math.sin(x); break;
                    case 1: temp = -Math.cos(x) - Math.sin(x); break;
                    case 2: temp = Math.cos(x) - Math.sin(x); break;
                    default:
                    case 3: temp = Math.cos(x) + Math.sin(x); break;
                }
                b = INV_SQRT_PI * temp / Math.sqrt(x);
            } else {
                a = j0(x);
                b = j1(x);
                for (int i = 0; i < nm1; ) {
                    i++;
                    double temp2 = b;
                    b = b * (2.0 * i / x) - a;
                    a = temp2;
                }
            }
        } else {
            if (ix < 0x3e100000) {
                if (nm1 > 32) {
                    b = 0.0;
                } else {
                    double temp = x * 0.5;
                    b = temp;
                    a = 1.0;
                    for (int i = 2; i <= nm1 + 1; i++) {
                        a *= i;
                        b *= temp;
                    }
                    b = b / a;
                }
            } else {
                double t = 0.0;
                double nf = nm1 + 1.0;
                double w = 2 * nf / x;
                double h = 2 / x;
                double z = w + h;
                double q0 = w;
                double q1 = w * z - 1.0;
                int k = 1;
                while (q1 < 1.0e9) {
                    k += 1;
                    z += h;
                    double tmp = z * q1 - q0;
                    q0 = q1;
                    q1 = tmp;
                }
                for (int i = k; i >= 0; i--) {
                    t = 1 / (2 * (i + nf) / x - t);
                }
                a = t;
                b = 1.0;
                double tmp = nf * Math.log(Math.abs(w));
                if (tmp < 7.09782712893383973096e+02) {
                    for (int i = nm1; i > 0; i--) {
                        double temp = b;
                        b = b * (2.0 * i) / x - a;
                        a = temp;
                    }
                } else {
                    for (int i = nm1; i > 0; i--) {
                        double temp = b;
                        b = b * (2.0 * i) / x - a;
                        a = temp;
                        if (b > 0x1p500) {
                            a /= b;
                            t /= b;
                            b = 1.0;
                        }
                    }
                }
                double j0x = j0(x);
                double j1x = j1(x);
                if (Math.abs(j0x) >= Math.abs(j1x)) {
                    b = t * j0x / b;
                } else {
                    b = t * j1x / a;
                }
            }
        }
        return sign != 0 ? -b : b;
    }

    /**
     * {@code double yn(int n, double x)}：第二类 n 阶 Bessel 函数。对齐 musl yn.c：
     * n>1 一律前向递推；超大 x 用渐近式。特殊值：{@code yn(n,0)=-inf}、
     * {@code yn(n,x<0)=NaN}、{@code yn(n,+inf)=0}。
     *
     * @param n 阶数（可为负）
     * @param x 输入值
     * @return {@code yn(n, x)}
     */
    public static double yn(int n, double x) {
        int ix = highWord(x);
        int lx = lowWord(x);
        int sign = ix >>> 31;
        ix &= 0x7fffffff;
        if ((ix | (lx | -lx) >>> 31) > 0x7ff00000) {
            return x;
        }
        if (sign != 0 && (ix | lx) != 0) {
            return 0.0 / 0.0;
        }
        if (ix == 0x7ff00000) {
            return 0.0;
        }
        if (n == 0) {
            return y0(x);
        }
        int nm1;
        if (n < 0) {
            nm1 = -(n + 1);
            sign = n & 1;
        } else {
            nm1 = n - 1;
            sign = 0;
        }
        if (nm1 == 0) {
            return sign != 0 ? -y1(x) : y1(x);
        }
        double b;
        if (ix >= 0x52d00000) {
            double temp;
            switch (nm1 & 3) {
                case 0: temp = -Math.sin(x) - Math.cos(x); break;
                case 1: temp = -Math.sin(x) + Math.cos(x); break;
                case 2: temp = Math.sin(x) + Math.cos(x); break;
                default:
                case 3: temp = Math.sin(x) - Math.cos(x); break;
            }
            b = INV_SQRT_PI * temp / Math.sqrt(x);
        } else {
            double a = y0(x);
            b = y1(x);
            int ib = highWord(b);
            for (int i = 0; i < nm1 && ib != 0xfff00000; ) {
                i++;
                double temp = b;
                b = (2.0 * i / x) * b - a;
                ib = highWord(b);
                a = temp;
            }
        }
        return sign != 0 ? -b : b;
    }

    // ------------------------------------------------------------------
    // float Bessel：j0f / j1f / jnf / y0f / y1f / ynf
    // （对齐 musl src/math/j0f.c、j1f.c、jnf.c，Ian Lance Taylor 转 float）
    // ------------------------------------------------------------------

    /** 取 float 的原始 32 位位模式，对齐 musl GET_FLOAT_WORD。 */
    private static int floatWord(float x) {
        return Float.floatToRawIntBits(x);
    }

    /** float 版 {@code 1/sqrt(pi)}。 */
    private static final float F_INV_SQRT_PI = 5.6418961287e-01f;

    /** float 版 {@code 2/pi}。 */
    private static final float F_TWO_OVER_PI = 6.3661974669e-01f;

    /** j0f 的 R/S 系数（|x| < 2 分段），对齐 musl j0f.c。 */
    private static final float FR02 = 1.5625000000e-02f;
    private static final float FR03 = -1.8997929874e-04f;
    private static final float FR04 = 1.8295404516e-06f;
    private static final float FR05 = -4.6183270541e-09f;
    private static final float FS01 = 1.5619102865e-02f;
    private static final float FS02 = 1.1692678527e-04f;
    private static final float FS03 = 5.1354652442e-07f;
    private static final float FS04 = 1.1661400734e-09f;

    /** y0f 的 U/V 系数，对齐 musl j0f.c。 */
    private static final float FU00 = -7.3804296553e-02f;
    private static final float FU01 = 1.7666645348e-01f;
    private static final float FU02 = -1.3818567619e-02f;
    private static final float FU03 = 3.4745343146e-04f;
    private static final float FU04 = -3.8140706238e-06f;
    private static final float FU05 = 1.9559013964e-08f;
    private static final float FU06 = -3.9820518410e-11f;
    private static final float FV01 = 1.2730483897e-02f;
    private static final float FV02 = 7.6006865129e-05f;
    private static final float FV03 = 2.5915085189e-07f;
    private static final float FV04 = 4.4111031494e-10f;

    /** pzerof 各分段 R/S 系数（float）。 */
    private static final float[] P_R8_F = {0.0f, -7.0312500000e-02f, -8.0816707611e+00f, -2.5706311035e+02f,
            -2.4852163086e+03f, -5.2530439453e+03f};
    private static final float[] P_S8_F = {1.1653436279e+02f, 3.8337448730e+03f, 4.0597855469e+04f,
            1.1675296875e+05f, 4.7627726562e+04f};
    private static final float[] P_R5_F = {-1.1412546255e-11f, -7.0312492549e-02f, -4.1596107483e+00f,
            -6.7674766541e+01f, -3.3123129272e+02f, -3.4643338013e+02f};
    private static final float[] P_S5_F = {6.0753936768e+01f, 1.0512523193e+03f, 5.9789707031e+03f,
            9.6254453125e+03f, 2.4060581055e+03f};
    private static final float[] P_R3_F = {-2.5470459075e-09f, -7.0311963558e-02f, -2.4090321064e+00f,
            -2.1965976715e+01f, -5.8079170227e+01f, -3.1447946548e+01f};
    private static final float[] P_S3_F = {3.5856033325e+01f, 3.6151397705e+02f, 1.1936077881e+03f,
            1.1279968262e+03f, 1.7358093262e+02f};
    private static final float[] P_R2_F = {-8.8753431271e-08f, -7.0303097367e-02f, -1.4507384300e+00f,
            -7.6356959343e+00f, -1.1193166733e+01f, -3.2336456776e+00f};
    private static final float[] P_S2_F = {2.2220300674e+01f, 1.3620678711e+02f, 2.7047027588e+02f,
            1.5387539673e+02f, 1.4657617569e+01f};

    /** qzerof 各分段 R/S 系数（float）。 */
    private static final float[] Q_R8_F = {0.0f, 7.3242187500e-02f, 1.1768206596e+01f, 5.5767340088e+02f,
            8.8591972656e+03f, 3.7014625000e+04f};
    private static final float[] Q_S8_F = {1.6377603149e+02f, 8.0983447266e+03f, 1.4253829688e+05f,
            8.0330925000e+05f, 8.4050156250e+05f, -3.4389928125e+05f};
    private static final float[] Q_R5_F = {1.8408595828e-11f, 7.3242180049e-02f, 5.8356351852e+00f,
            1.3511157227e+02f, 1.0272437744e+03f, 1.9899779053e+03f};
    private static final float[] Q_S5_F = {8.2776611328e+01f, 2.0778142090e+03f, 1.8847289062e+04f,
            5.6751113281e+04f, 3.5976753906e+04f, -5.3543427734e+03f};
    private static final float[] Q_R3_F = {4.3774099900e-09f, 7.3241114616e-02f, 3.3442313671e+00f,
            4.2621845245e+01f, 1.7080809021e+02f, 1.6673394775e+02f};
    private static final float[] Q_S3_F = {4.8758872986e+01f, 7.0968920898e+02f, 3.7041481934e+03f,
            6.4604252930e+03f, 2.5163337402e+03f, -1.4924745178e+02f};
    private static final float[] Q_R2_F = {1.5044444979e-07f, 7.3223426938e-02f, 1.9981917143e+00f,
            1.4495602608e+01f, 3.1666231155e+01f, 1.6252708435e+01f};
    private static final float[] Q_S2_F = {3.0365585327e+01f, 2.6934811401e+02f, 8.4478375244e+02f,
            8.8293585205e+02f, 2.1266638184e+02f, -5.3109550476e+00f};

    /** j0f/y0f 在 |x|>=2 的共用渐近计算，对齐 musl j0f.c 的 common()。 */
    private static float common0f(int ix, float x, boolean y0) {
        float s = (float) Math.sin(x);
        float c = (float) Math.cos(x);
        if (y0) {
            c = -c;
        }
        float cc = s + c;
        if (ix < 0x7f000000) {
            float ss = s - c;
            float z = (float) -Math.cos(2 * x);
            if (s * c < 0) {
                cc = z / ss;
            } else {
                ss = z / cc;
            }
            if (ix < 0x58800000) {
                if (y0) {
                    ss = -ss;
                }
                cc = pzerof(x) * cc - qzerof(x) * ss;
            }
        }
        return (float) (F_INV_SQRT_PI * cc / Math.sqrt(x));
    }

    /**
     * {@code float j0f(float x)}：第一类 0 阶 Bessel 函数（float）。特殊值同
     * {@link #j0(double)}：{@code j0f(0)=1}、{@code j0f(±inf)=0}。
     *
     * @param x 输入值
     * @return {@code j0f(x)}
     */
    public static float j0f(float x) {
        int ix = floatWord(x) & 0x7fffffff;
        if (ix >= 0x7f800000) {
            return (float) (1 / (double) (x * x));
        }
        x = Math.abs(x);
        if (ix >= 0x40000000) {
            return common0f(ix, x, false);
        }
        if (ix >= 0x3a000000) {
            float z = x * x;
            double r = z * (FR02 + z * (FR03 + z * (FR04 + z * FR05)));
            double s = 1 + z * (FS01 + z * (FS02 + z * (FS03 + z * FS04)));
            return (float) ((1 + x / 2) * (1 - x / 2) + z * (r / s));
        }
        if (ix >= 0x21800000) {
            x = 0.25f * x * x;
        }
        return 1 - x;
    }

    /**
     * {@code float y0f(float x)}：第二类 0 阶 Bessel 函数（float）。特殊值同
     * {@link #y0(double)}：{@code y0f(0)=-inf}、{@code y0f(x<0)=NaN}。
     *
     * @param x 输入值
     * @return {@code y0f(x)}
     */
    public static float y0f(float x) {
        int ix = floatWord(x);
        if ((ix & 0x7fffffff) == 0) {
            return -1.0f / 0.0f;
        }
        if ((ix >>> 31) != 0) {
            return 0.0f / 0.0f;
        }
        if (ix >= 0x7f800000) {
            return 1 / x;
        }
        if (ix >= 0x40000000) {
            return common0f(ix, x, true);
        }
        if (ix >= 0x39000000) {
            float z = x * x;
            double u = FU00 + z * (FU01 + z * (FU02 + z * (FU03 + z * (FU04 + z * (FU05 + z * FU06)))));
            double v = 1 + z * (FV01 + z * (FV02 + z * (FV03 + z * FV04)));
            return (float) (u / v + F_TWO_OVER_PI * (j0f(x) * Math.log(x)));
        }
        return (float) (FU00 + F_TWO_OVER_PI * Math.log(x));
    }

    /** j0f 的渐近有理逼近（x>=2），对齐 musl j0f.c 的 pzerof()。 */
    private static float pzerof(float x) {
        int ix = floatWord(x) & 0x7fffffff;
        final float[] p;
        final float[] q;
        if (ix >= 0x41000000) {
            p = P_R8_F;
            q = P_S8_F;
        } else if (ix >= 0x409173eb) {
            p = P_R5_F;
            q = P_S5_F;
        } else if (ix >= 0x4036d917) {
            p = P_R3_F;
            q = P_S3_F;
        } else {
            p = P_R2_F;
            q = P_S2_F;
        }
        double z = 1.0 / (x * x);
        double r = p[0] + z * (p[1] + z * (p[2] + z * (p[3] + z * (p[4] + z * p[5]))));
        double s = 1.0 + z * (q[0] + z * (q[1] + z * (q[2] + z * (q[3] + z * q[4]))));
        return (float) (1.0 + r / s);
    }

    /** y0f 的渐近有理逼近（x>=2），对齐 musl j0f.c 的 qzerof()。 */
    private static float qzerof(float x) {
        int ix = floatWord(x) & 0x7fffffff;
        final float[] p;
        final float[] q;
        if (ix >= 0x41000000) {
            p = Q_R8_F;
            q = Q_S8_F;
        } else if (ix >= 0x409173eb) {
            p = Q_R5_F;
            q = Q_S5_F;
        } else if (ix >= 0x4036d917) {
            p = Q_R3_F;
            q = Q_S3_F;
        } else {
            p = Q_R2_F;
            q = Q_S2_F;
        }
        double z = 1.0 / (x * x);
        double r = p[0] + z * (p[1] + z * (p[2] + z * (p[3] + z * (p[4] + z * p[5]))));
        double s = 1.0 + z * (q[0] + z * (q[1] + z * (q[2] + z * (q[3] + z * (q[4] + z * q[5])))));
        return (float) ((-.125 + r / s) / x);
    }

    /** j1f/y1f 各分段 R/S 系数，对齐 musl j1f.c。 */
    private static final float FR00_F = -6.2500000000e-02f;
    private static final float FR01_F = 1.4070566976e-03f;
    private static final float FR02_F = -1.5995563444e-05f;
    private static final float FR03_F = 4.9672799207e-08f;
    private static final float FS01_F = 1.9153760746e-02f;
    private static final float FS02_F = 1.8594678841e-04f;
    private static final float FS03_F = 1.1771846857e-06f;
    private static final float FS04_F = 5.0463624390e-09f;
    private static final float FS05_F = 1.2354227016e-11f;

    /** y1f 的 U/V 系数，对齐 musl j1f.c。 */
    private static final float[] FU0_F = {-1.9605709612e-01f, 5.0443872809e-02f, -1.9125689287e-03f,
            2.3525259166e-05f, -9.1909917899e-08f};
    private static final float[] FV0_F = {1.9916731864e-02f, 2.0255257550e-04f, 1.3560879779e-06f,
            6.2274145840e-09f, 1.6655924903e-11f};

    /** ponef 各分段 R/S 系数（float）。 */
    private static final float[] PR8_F = {0.0f, 1.1718750000e-01f, 1.3239480972e+01f, 4.1205184937e+02f,
            3.8747453613e+03f, 7.9144794922e+03f};
    private static final float[] PS8_F = {1.1420736694e+02f, 3.6509309082e+03f, 3.6956207031e+04f,
            9.7602796875e+04f, 3.0804271484e+04f};
    private static final float[] PR5_F = {1.3199052094e-11f, 1.1718749255e-01f, 6.8027510643e+00f,
            1.0830818176e+02f, 5.1763616943e+02f, 5.2871520996e+02f};
    private static final float[] PS5_F = {5.9280597687e+01f, 9.9140142822e+02f, 5.3532670898e+03f,
            7.8446904297e+03f, 1.5040468750e+03f};
    private static final float[] PR3_F = {3.0250391081e-09f, 1.1718686670e-01f, 3.9329774380e+00f,
            3.5119403839e+01f, 9.1055007935e+01f, 4.8559066772e+01f};
    private static final float[] PS3_F = {3.4791309357e+01f, 3.3676245117e+02f, 1.0468714600e+03f,
            8.9081134033e+02f, 1.0378793335e+02f};
    private static final float[] PR2_F = {1.0771083225e-07f, 1.1717621982e-01f, 2.3685150146e+00f,
            1.2242610931e+01f, 1.7693971634e+01f, 5.0735230446e+00f};
    private static final float[] PS2_F = {2.1436485291e+01f, 1.2529022980e+02f, 2.3227647400e+02f,
            1.1767937469e+02f, 8.3646392822e+00f};

    /** qonef 各分段 R/S 系数（float）。 */
    private static final float[] QR8_F = {0.0f, -1.0253906250e-01f, -1.6271753311e+01f, -7.5960174561e+02f,
            -1.1849806641e+04f, -4.8438511719e+04f};
    private static final float[] QS8_F = {1.6139537048e+02f, 7.8253862305e+03f, 1.3387534375e+05f,
            7.1965775000e+05f, 6.6660125000e+05f, -2.9449025000e+05f};
    private static final float[] QR5_F = {-2.0897993405e-11f, -1.0253904760e-01f, -8.0564479828e+00f,
            -1.8366960144e+02f, -1.3731937256e+03f, -2.6124443359e+03f};
    private static final float[] QS5_F = {8.1276550293e+01f, 1.9917987061e+03f, 1.7468484375e+04f,
            4.9851425781e+04f, 2.7948074219e+04f, -4.7191835938e+03f};
    private static final float[] QR3_F = {-5.0783124372e-09f, -1.0253783315e-01f, -4.6101160049e+00f,
            -5.7847221375e+01f, -2.2824453735e+02f, -2.1921012878e+02f};
    private static final float[] QS3_F = {4.7665153503e+01f, 6.7386511230e+02f, 3.3801528320e+03f,
            5.5477290039e+03f, 1.9031191406e+03f, -1.3520118713e+02f};
    private static final float[] QR2_F = {-1.7838172539e-07f, -1.0251704603e-01f, -2.7522056103e+00f,
            -1.9663616180e+01f, -4.2325313568e+01f, -2.1371921539e+01f};
    private static final float[] QS2_F = {2.9533363342e+01f, 2.5298155212e+02f, 7.5750280762e+02f,
            7.3939318848e+02f, 1.5594900513e+02f, -4.9594988823e+00f};

    /** j1f/y1f 在 |x|>=2 的共用渐近计算，对齐 musl j1f.c 的 common()（内部用 double）。 */
    private static float common1f(int ix, float x, boolean y1, int sign) {
        double s = Math.sin(x);
        if (y1) {
            s = -s;
        }
        double c = Math.cos(x);
        double cc = s - c;
        if (ix < 0x7f000000) {
            double ss = -s - c;
            double z = Math.cos(2 * x);
            if (s * c > 0) {
                cc = z / ss;
            } else {
                ss = z / cc;
            }
            if (ix < 0x58800000) {
                if (y1) {
                    ss = -ss;
                }
                cc = ponef(x) * cc - qonef(x) * ss;
            }
        }
        if (sign != 0) {
            cc = -cc;
        }
        return (float) (F_INV_SQRT_PI * cc / Math.sqrt(x));
    }

    /**
     * {@code float j1f(float x)}：第一类 1 阶 Bessel 函数（float）。特殊值同
     * {@link #j1(double)}：{@code j1f(0)=0}、{@code j1f(±inf)=0}。
     *
     * @param x 输入值
     * @return {@code j1f(x)}
     */
    public static float j1f(float x) {
        int ix = floatWord(x);
        int sign = ix >>> 31;
        ix &= 0x7fffffff;
        if (ix >= 0x7f800000) {
            return (float) (1 / (double) (x * x));
        }
        if (ix >= 0x40000000) {
            return common1f(ix, Math.abs(x), false, sign);
        }
        float z;
        if (ix >= 0x39000000) {
            z = x * x;
            double r = z * (FR00_F + z * (FR01_F + z * (FR02_F + z * FR03_F)));
            double s = 1 + z * (FS01_F + z * (FS02_F + z * (FS03_F + z * (FS04_F + z * FS05_F))));
            z = (float) (0.5 + r / s);
        } else {
            z = 0.5f;
        }
        return z * x;
    }

    /**
     * {@code float y1f(float x)}：第二类 1 阶 Bessel 函数（float）。特殊值同
     * {@link #y1(double)}：{@code y1f(0)=-inf}、{@code y1f(x<0)=NaN}。
     *
     * @param x 输入值
     * @return {@code y1f(x)}
     */
    public static float y1f(float x) {
        int ix = floatWord(x);
        if ((ix & 0x7fffffff) == 0) {
            return -1.0f / 0.0f;
        }
        if ((ix >>> 31) != 0) {
            return 0.0f / 0.0f;
        }
        if (ix >= 0x7f800000) {
            return 1 / x;
        }
        if (ix >= 0x40000000) {
            return common1f(ix, x, true, 0);
        }
        if (ix < 0x33000000) {
            return -F_TWO_OVER_PI / x;
        }
        float z = x * x;
        double u = FU0_F[0] + z * (FU0_F[1] + z * (FU0_F[2] + z * (FU0_F[3] + z * FU0_F[4])));
        double v = 1.0 + z * (FV0_F[0] + z * (FV0_F[1] + z * (FV0_F[2] + z * (FV0_F[3] + z * FV0_F[4]))));
        return (float) (x * (u / v) + F_TWO_OVER_PI * (j1f(x) * Math.log(x) - 1.0 / x));
    }

    /** j1f 的渐近有理逼近（x>=2），对齐 musl j1f.c 的 ponef()。 */
    private static float ponef(float x) {
        int ix = floatWord(x) & 0x7fffffff;
        final float[] p;
        final float[] q;
        if (ix >= 0x41000000) {
            p = PR8_F;
            q = PS8_F;
        } else if (ix >= 0x409173eb) {
            p = PR5_F;
            q = PS5_F;
        } else if (ix >= 0x4036d917) {
            p = PR3_F;
            q = PS3_F;
        } else {
            p = PR2_F;
            q = PS2_F;
        }
        double z = 1.0 / (x * x);
        double r = p[0] + z * (p[1] + z * (p[2] + z * (p[3] + z * (p[4] + z * p[5]))));
        double s = 1.0 + z * (q[0] + z * (q[1] + z * (q[2] + z * (q[3] + z * q[4]))));
        return (float) (1.0 + r / s);
    }

    /** y1f 的渐近有理逼近（x>=2），对齐 musl j1f.c 的 qonef()。 */
    private static float qonef(float x) {
        int ix = floatWord(x) & 0x7fffffff;
        final float[] p;
        final float[] q;
        if (ix >= 0x41000000) {
            p = QR8_F;
            q = QS8_F;
        } else if (ix >= 0x409173eb) {
            p = QR5_F;
            q = QS5_F;
        } else if (ix >= 0x4036d917) {
            p = QR3_F;
            q = QS3_F;
        } else {
            p = QR2_F;
            q = QS2_F;
        }
        double z = 1.0 / (x * x);
        double r = p[0] + z * (p[1] + z * (p[2] + z * (p[3] + z * (p[4] + z * p[5]))));
        double s = 1.0 + z * (q[0] + z * (q[1] + z * (q[2] + z * (q[3] + z * (q[4] + z * q[5])))));
        return (float) ((.375 + r / s) / x);
    }

    /**
     * {@code float jnf(int n, float x)}：第一类 n 阶 Bessel 函数（float）。对齐 musl jnf.c：
     * n<=x 前向递推、n>x 连分式后向递推；float 版连分式门限为 {@code 1e4}、下溢缩放门限
     * {@code 0x1p60}。特殊值同 {@link #jn(int, double)}。
     *
     * @param n 阶数（可为负）
     * @param x 输入值
     * @return {@code jnf(n, x)}
     */
    public static float jnf(int n, float x) {
        int ix = floatWord(x);
        int sign = ix >>> 31;
        ix &= 0x7fffffff;
        if (ix > 0x7f800000) {
            return x;
        }
        if (n == 0) {
            return j0f(x);
        }
        int nm1;
        if (n < 0) {
            nm1 = -(n + 1);
            x = -x;
            sign ^= 1;
        } else {
            nm1 = n - 1;
        }
        if (nm1 == 0) {
            return j1f(x);
        }
        sign &= n;
        x = Math.abs(x);
        float a;
        float b;
        if (ix == 0 || ix == 0x7f800000) {
            b = 0.0f;
        } else if (nm1 < x) {
            a = j0f(x);
            b = j1f(x);
            for (int i = 0; i < nm1; ) {
                i++;
                float temp = b;
                b = b * (2.0f * i / x) - a;
                a = temp;
            }
        } else {
            if (ix < 0x35800000) {
                int nm = nm1 > 8 ? 8 : nm1;
                float temp = 0.5f * x;
                b = temp;
                a = 1.0f;
                for (int i = 2; i <= nm + 1; i++) {
                    a *= (float) i;
                    b *= temp;
                }
                b = b / a;
            } else {
                float t = 0.0f;
                float nf = nm1 + 1.0f;
                float w = 2 * nf / x;
                float h = 2 / x;
                float z = w + h;
                float q0 = w;
                float q1 = w * z - 1.0f;
                int k = 1;
                while (q1 < 1.0e4f) {
                    k += 1;
                    z += h;
                    float tmp = z * q1 - q0;
                    q0 = q1;
                    q1 = tmp;
                }
                for (int i = k; i >= 0; i--) {
                    t = 1.0f / (2 * (i + nf) / x - t);
                }
                a = t;
                b = 1.0f;
                float tmp = nf * (float) Math.log(Math.abs(w));
                if (tmp < 88.721679688f) {
                    for (int i = nm1; i > 0; i--) {
                        float temp = b;
                        b = 2.0f * i * b / x - a;
                        a = temp;
                    }
                } else {
                    for (int i = nm1; i > 0; i--) {
                        float temp = b;
                        b = 2.0f * i * b / x - a;
                        a = temp;
                        if (b > 0x1p60f) {
                            a /= b;
                            t /= b;
                            b = 1.0f;
                        }
                    }
                }
                float j0x = j0f(x);
                float j1x = j1f(x);
                if (Math.abs(j0x) >= Math.abs(j1x)) {
                    b = t * j0x / b;
                } else {
                    b = t * j1x / a;
                }
            }
        }
        return sign != 0 ? -b : b;
    }

    /**
     * {@code float ynf(int n, float x)}：第二类 n 阶 Bessel 函数（float）。对齐 musl ynf.c：
     * 一律前向递推（无超大 x 渐近分支，与 double 版不同）。特殊值同
     * {@link #yn(int, double)}：{@code ynf(n,0)=-inf}、{@code ynf(n,x<0)=NaN}。
     *
     * @param n 阶数（可为负）
     * @param x 输入值
     * @return {@code ynf(n, x)}
     */
    public static float ynf(int n, float x) {
        int ix = floatWord(x);
        int sign = ix >>> 31;
        ix &= 0x7fffffff;
        if (ix > 0x7f800000) {
            return x;
        }
        if (sign != 0 && ix != 0) {
            return 0.0f / 0.0f;
        }
        if (ix == 0x7f800000) {
            return 0.0f;
        }
        if (n == 0) {
            return y0f(x);
        }
        int nm1;
        if (n < 0) {
            nm1 = -(n + 1);
            sign = n & 1;
        } else {
            nm1 = n - 1;
            sign = 0;
        }
        if (nm1 == 0) {
            return sign != 0 ? -y1f(x) : y1f(x);
        }
        float a = y0f(x);
        float b = y1f(x);
        int ib = floatWord(b);
        for (int i = 0; i < nm1 && ib != 0xff800000; ) {
            i++;
            float temp = b;
            b = (2.0f * i / x) * b - a;
            ib = floatWord(b);
            a = temp;
        }
        return sign != 0 ? -b : b;
    }
}
