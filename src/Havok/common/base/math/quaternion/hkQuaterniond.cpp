// Functions of Havok/common/base/math/quaternion/hkQuaterniond in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <emmintrin.h>

// @f4 0x141aad000
namespace ns_hkQuaterniond_setAxisAngle_hkVector4d_hkSimdDouble64 {
extern const __m128i hkMath_hkSse_intOne;
extern const __m128d hkMath_hkSse_D_sinCoeff0;
extern const __m128d hkMath_hkSse_D_sinCoeff1;
extern const __m128d hkMath_hkSse_D_sinCoeff2;
extern const __m128d hkMath_hkSse_D_sinCoeff3;
extern const __m128d hkMath_hkSse_D_sinCoeff4;
extern const __m128d hkMath_hkSse_D_sinCoeff5;
extern const __m128d hkMath_hkSse_D_cosCoeff0;
extern const __m128d hkMath_hkSse_D_cosCoeff1;
extern const __m128d hkMath_hkSse_D_cosCoeff2;
extern const __m128d hkMath_hkSse_D_cosCoeff3;
extern const __m128d hkMath_hkSse_D_cosCoeff4;
extern const __m128d hkMath_hkSse_D_cosCoeff5;
extern const __m128d hkMath_hkSse_D_fourOverPi;
extern const __m128d hkMath_hkSse_D_DP1;
extern const __m128d hkMath_hkSse_D_DP2;
extern const __m128d hkMath_hkSse_D_DP3;
extern const __m128d hkMath_hkSse_doubleHalf;
extern const __m128d hkMath_hkSse_doubleOne;
extern const __m128d hkMath_hkSse_D_signMask;
extern const __m128d g_vectordConstants_18_xy_m128d_f64_0;

__forceinline static void __cdecl axisSinCos(const __m128d& inX, __m128d& s, __m128d& c)
    {

        __m128d x = _mm_andnot_pd( hkMath_hkSse_D_signMask, inX);
        __m128d sign_bit_sin = _mm_and_pd( hkMath_hkSse_D_signMask, inX);

        __m128d y = _mm_mul_pd(x, hkMath_hkSse_D_fourOverPi);

        __m128i one = hkMath_hkSse_intOne;
        __m128i two = _mm_add_epi32(one,one);
        __m128i four = _mm_add_epi32(two,two);

        __m128i emm2 = _mm_cvttpd_epi32(y);

        emm2 = _mm_add_epi32(emm2, one);
        emm2 = _mm_andnot_si128(one, emm2);
        y = _mm_cvtepi32_pd(emm2);

        __m128i emm4 = emm2;
        emm4 = _mm_sub_epi32(emm4, two);
        emm4 = _mm_andnot_si128(emm4, four);
        emm4 = _mm_slli_epi32(emm4, 29);
        emm4 = _mm_move_epi64(emm4);
        emm4 = _mm_shuffle_epi32(emm4, (((1) << 6) | ((3) << 4) | ((0) << 2) | ((2))));
        __m128d sign_bit_cos = _mm_castsi128_pd(emm4);

        __m128i emm0 = _mm_and_si128(emm2, four);
        emm0 = _mm_slli_epi32(emm0, 29);
        emm0 = _mm_move_epi64(emm0);
        emm0 = _mm_shuffle_epi32(emm0, (((1) << 6) | ((3) << 4) | ((0) << 2) | ((2))));
        sign_bit_sin = _mm_xor_pd(sign_bit_sin, _mm_castsi128_pd(emm0));

        __m128d xmm1 = hkMath_hkSse_D_DP1;
        __m128d xmm2 = hkMath_hkSse_D_DP2;
        __m128d xmm3 = hkMath_hkSse_D_DP3;
        xmm1 = _mm_mul_pd(y, xmm1);
        xmm2 = _mm_mul_pd(y, xmm2);
        xmm3 = _mm_mul_pd(y, xmm3);
        x = _mm_add_pd(x, xmm1);
        x = _mm_add_pd(x, xmm2);
        x = _mm_add_pd(x, xmm3);

        __m128d z = _mm_mul_pd(x,x);

        y = hkMath_hkSse_D_cosCoeff0;
        y = _mm_mul_pd(y, z);
        y = _mm_add_pd(y, hkMath_hkSse_D_cosCoeff1);
        y = _mm_mul_pd(y, z);
        y = _mm_add_pd(y, hkMath_hkSse_D_cosCoeff2);
        y = _mm_mul_pd(y, z);
        y = _mm_add_pd(y, hkMath_hkSse_D_cosCoeff3);
        y = _mm_mul_pd(y, z);
        y = _mm_add_pd(y, hkMath_hkSse_D_cosCoeff4);
        y = _mm_mul_pd(y, z);
        y = _mm_add_pd(y, hkMath_hkSse_D_cosCoeff5);
        y = _mm_mul_pd(y, z);
        y = _mm_mul_pd(y, z);
        __m128d tmp = _mm_mul_pd(z, hkMath_hkSse_doubleHalf);
        y = _mm_sub_pd(y, tmp);
        y = _mm_add_pd(y, hkMath_hkSse_doubleOne);

        __m128d y2 = hkMath_hkSse_D_sinCoeff0;
        y2 = _mm_mul_pd(y2, z);
        y2 = _mm_add_pd(y2, hkMath_hkSse_D_sinCoeff1);
        y2 = _mm_mul_pd(y2, z);
        y2 = _mm_add_pd(y2, hkMath_hkSse_D_sinCoeff2);
        y2 = _mm_mul_pd(y2, z);
        y2 = _mm_add_pd(y2, hkMath_hkSse_D_sinCoeff3);
        y2 = _mm_mul_pd(y2, z);
        y2 = _mm_add_pd(y2, hkMath_hkSse_D_sinCoeff4);
        y2 = _mm_mul_pd(y2, z);
        y2 = _mm_add_pd(y2, hkMath_hkSse_D_sinCoeff5);
        y2 = _mm_mul_pd(y2, z);
        y2 = _mm_mul_pd(y2, x);
        y2 = _mm_add_pd(y2, x);

        emm2 = _mm_and_si128(emm2, two);
        emm2 = _mm_cmpeq_epi32(emm2, _mm_setzero_si128());
        emm2 = _mm_shuffle_epi32(emm2, (((1) << 6) | ((1) << 4) | ((0) << 2) | ((0))));
        __m128d poly_mask = _mm_castsi128_pd(emm2);

        __m128d ysin2 = _mm_and_pd(poly_mask, y2);
        __m128d ysin1 = _mm_andnot_pd(poly_mask, y);
        y2 = _mm_sub_pd(y2,ysin2);
        y = _mm_sub_pd(y, ysin1);

        xmm1 = _mm_add_pd(ysin1,ysin2);
        xmm2 = _mm_add_pd(y,y2);

        xmm1 = _mm_min_pd(xmm1, hkMath_hkSse_doubleOne);
        xmm2 = _mm_min_pd(xmm2, hkMath_hkSse_doubleOne);

        s = _mm_xor_pd(xmm1, sign_bit_sin);
        c = _mm_xor_pd(xmm2, sign_bit_cos);
    }

// src: PC_PDB_2019 0x141aad000
void setQuaternionAxisAngle(hkQuaterniond& rotation, hkVector4dParameter axis, hkSimdDouble64Parameter angle)
{
    const hkSimdDouble64 halfAngle = hkSimdDouble64::convert(_mm_mul_pd(angle.m_real, g_vectordConstants_18_xy_m128d_f64_0));
    hkSimdDouble64 sine, cosine;
    axisSinCos(halfAngle.m_real, sine.m_real, cosine.m_real);
    hkVector4d scaled;
    scaled.setMul(axis, sine);
    rotation.m_vec.setXYZ_W(scaled, cosine);
}
}   // namespace ns_hkQuaterniond_setAxisAngle_hkVector4d_hkSimdDouble64

// @f4 0x141aad310
namespace ns_hkQuaterniond_setFromEulerAngles_double_double_double {
class hkSimdDouble64
{
public:
    explicit hkSimdDouble64(double value)
    {
        m_real = _mm_load1_pd(&value);
    }

    __m128d m_real;
};

struct hkQuadDouble64
{
    __m128d xy;
    __m128d zw;
};

class hkVector4d
{
public:
    hkQuadDouble64 m_quad;
};

class hkQuaterniond
{
public:
    void setFromEulerAngles(double roll, double pitch, double yaw);
    void setFromEulerAngles(const hkSimdDouble64& roll, const hkSimdDouble64& pitch,
                            const hkSimdDouble64& yaw);

    hkVector4d m_vec;
};

// src: PC_PDB_2019 0x141aad310
void hkQuaterniond::setFromEulerAngles(double roll, double pitch, double yaw)
{
    setFromEulerAngles(hkSimdDouble64(roll), hkSimdDouble64(pitch), hkSimdDouble64(yaw));
}
}   // namespace ns_hkQuaterniond_setFromEulerAngles_double_double_double

// @f4 0x141aadd90
namespace ns_hkQuaterniond_set_hkQuaterniond {
// src: PC_PDB_2019 0x141aadd90


struct __declspec(align(16)) hkVector4d {
    double m_xy[2];
    double m_zw[2];

    __forceinline const double& at(int32_t i) const {
        return (i < 2) ? m_xy[i] : m_zw[i - 2];
    }
};

struct hkRotationd {
    hkVector4d m_col[3];

    __forceinline const double& operator()(int32_t r, int32_t c) const {
        return m_col[c].at(r);
    }
};

struct __declspec(align(32)) hkQuaterniond {
    __m128d m_xy;
    __m128d m_zw;

    void set_141aadd90(const hkRotationd& r);
};

static __forceinline double sqrt_d(double v) {
    return _mm_cvtsd_f64(_mm_sqrt_sd(_mm_setzero_pd(), _mm_load_sd(&v)));
}

void hkQuaterniond::set_141aadd90(const hkRotationd& r)
{
    double trace = r.m_col[0].m_xy[0] + r.m_col[1].m_xy[1] + r.m_col[2].m_zw[0];
    __declspec(align(32)) double q[4];

    if (trace > 0.0) {
        double s = sqrt_d(trace + 1.0);
        double t = 0.5 / s;
        q[0] = (r.m_col[1].m_zw[0] - r.m_col[2].m_xy[1]) * t;
        q[1] = (r.m_col[2].m_xy[0] - r.m_col[0].m_zw[0]) * t;
        q[2] = (r.m_col[0].m_xy[1] - r.m_col[1].m_xy[0]) * t;
        q[3] = s * 0.5;
    } else {
        const int32_t next[3] = { 1, 2, 0 };
        int32_t i = 0;
        if (r.m_col[1].m_xy[1] > r.m_col[0].m_xy[0]) {
            i = 1;
        }
        if (r.m_col[2].m_zw[0] > r(i, i)) {
            i = 2;
        }
        int32_t j = next[i];
        int32_t k = next[j];

        double s = sqrt_d(r(i, i) - (r(j, j) + r(k, k)) + 1.0);
        double t = 0.5 / s;
        q[i] = s * 0.5;
        q[3] = (r(k, j) - r(j, k)) * t;
        q[j] = (r(j, i) + r(i, j)) * t;
        q[k] = (r(k, i) + r(i, k)) * t;
    }

    m_xy = _mm_load_pd(&q[0]);
    m_zw = _mm_load_pd(&q[2]);
}
}   // namespace ns_hkQuaterniond_set_hkQuaterniond

// @f4 0x141aaf230
namespace ns_hkQuaterniond_getAngleSr {
extern __declspec(align(16)) const long long linearLimit_hkQuaterniond[2];
extern __declspec(align(16)) const long long limit_hkQuaterniond[2];
extern __declspec(align(16)) const long long morebits_hkQuaterniond[2];
extern __declspec(align(16)) const long long R0_hkQuaterniond[2];
extern __declspec(align(16)) const long long R1_hkQuaterniond[2];
extern __declspec(align(16)) const long long R2_hkQuaterniond[2];
extern __declspec(align(16)) const long long R3_hkQuaterniond[2];
extern __declspec(align(16)) const long long R4_hkQuaterniond[2];
extern __declspec(align(16)) const long long S1_hkQuaterniond[2];
extern __declspec(align(16)) const long long S2_hkQuaterniond[2];
extern __declspec(align(16)) const long long S3_hkQuaterniond[2];
extern __declspec(align(16)) const long long S4_hkQuaterniond[2];
extern __declspec(align(16)) const long long P0_hkQuaterniond[2];
extern __declspec(align(16)) const long long P1_hkQuaterniond[2];
extern __declspec(align(16)) const long long P2_hkQuaterniond[2];
extern __declspec(align(16)) const long long P3_hkQuaterniond[2];
extern __declspec(align(16)) const long long P4_hkQuaterniond[2];
extern __declspec(align(16)) const long long P5_hkQuaterniond[2];
extern __declspec(align(16)) const long long Q1_hkQuaterniond[2];
extern __declspec(align(16)) const long long Q2_hkQuaterniond[2];
extern __declspec(align(16)) const long long Q3_hkQuaterniond[2];
extern __declspec(align(16)) const long long Q4_hkQuaterniond[2];
extern __declspec(align(16)) const long long Q5_hkQuaterniond[2];
extern __declspec(align(16)) const long long hkMath_hkSse_doubleOne[2];
extern __declspec(align(16)) const long long hkMath_hkSse_D_signMask[2];
extern __declspec(align(16)) const long long hkMath_hkSse_D_piOver4[2];
extern __declspec(align(16)) const long long hkMath_hkSse_D_piOver2[2];

struct hkSimdDouble64 {
    __m128d m_real;
    __forceinline hkSimdDouble64 abs() const {
        hkSimdDouble64 r;
        r.m_real = _mm_castsi128_pd(_mm_srli_epi64(_mm_slli_epi64(_mm_castpd_si128(m_real), 1), 1));
        return r;
    }
};

struct hkVector4d {
    __m128d xy;
    __m128d zw;
    __forceinline hkSimdDouble64 getComponent3() const {
        hkSimdDouble64 r;
        r.m_real = _mm_unpackhi_pd(zw, zw);
        return r;
    }
};

static __forceinline __m128d twoAsin(__m128d xx)
{
    __m128d a = _mm_andnot_pd(*(const __m128d*)hkMath_hkSse_D_signMask, xx);
    a = _mm_min_pd(*(const __m128d*)hkMath_hkSse_doubleOne, a);
    __m128d sign = _mm_and_pd(*(const __m128d*)hkMath_hkSse_D_signMask, xx);
    __m128d lessLimit = _mm_cmplt_pd(a, *(const __m128d*)linearLimit_hkQuaterniond);
    __m128d selectGT = _mm_cmpgt_pd(a, *(const __m128d*)limit_hkQuaterniond);

    __m128d zGT;
    {
        __m128d zz = _mm_sub_pd(*(const __m128d*)hkMath_hkSse_doubleOne, a);
        __m128d polR = _mm_mul_pd(*(const __m128d*)R0_hkQuaterniond, zz);
        polR = _mm_add_pd(polR, *(const __m128d*)R1_hkQuaterniond);
        polR = _mm_mul_pd(polR, zz);
        polR = _mm_add_pd(polR, *(const __m128d*)R2_hkQuaterniond);
        polR = _mm_mul_pd(polR, zz);
        polR = _mm_add_pd(polR, *(const __m128d*)R3_hkQuaterniond);
        polR = _mm_mul_pd(polR, zz);
        polR = _mm_add_pd(polR, *(const __m128d*)R4_hkQuaterniond);
        polR = _mm_mul_pd(polR, zz);
        __m128d polS = zz;
        polS = _mm_add_pd(polS, *(const __m128d*)S1_hkQuaterniond);
        polS = _mm_mul_pd(polS, zz);
        polS = _mm_add_pd(polS, *(const __m128d*)S2_hkQuaterniond);
        polS = _mm_mul_pd(polS, zz);
        polS = _mm_add_pd(polS, *(const __m128d*)S3_hkQuaterniond);
        polS = _mm_mul_pd(polS, zz);
        polS = _mm_add_pd(polS, *(const __m128d*)S4_hkQuaterniond);
        __m128d p = _mm_div_pd(polR, polS);
        zz = _mm_sqrt_pd(_mm_add_pd(zz, zz));
        zGT = _mm_sub_pd(*(const __m128d*)hkMath_hkSse_D_piOver4, zz);
        zz = _mm_sub_pd(_mm_mul_pd(zz, p), *(const __m128d*)morebits_hkQuaterniond);
        zGT = _mm_sub_pd(zGT, zz);
        zGT = _mm_add_pd(zGT, *(const __m128d*)hkMath_hkSse_D_piOver4);
    }

    __m128d zLT;
    {
        __m128d zz = _mm_mul_pd(a, a);
        __m128d polP = _mm_mul_pd(*(const __m128d*)P0_hkQuaterniond, zz);
        polP = _mm_add_pd(polP, *(const __m128d*)P1_hkQuaterniond);
        polP = _mm_mul_pd(polP, zz);
        polP = _mm_add_pd(polP, *(const __m128d*)P2_hkQuaterniond);
        polP = _mm_mul_pd(polP, zz);
        polP = _mm_add_pd(polP, *(const __m128d*)P3_hkQuaterniond);
        polP = _mm_mul_pd(polP, zz);
        polP = _mm_add_pd(polP, *(const __m128d*)P4_hkQuaterniond);
        polP = _mm_mul_pd(polP, zz);
        polP = _mm_add_pd(polP, *(const __m128d*)P5_hkQuaterniond);
        polP = _mm_mul_pd(polP, zz);
        __m128d polQ = zz;
        polQ = _mm_add_pd(polQ, *(const __m128d*)Q1_hkQuaterniond);
        polQ = _mm_mul_pd(polQ, zz);
        polQ = _mm_add_pd(polQ, *(const __m128d*)Q2_hkQuaterniond);
        polQ = _mm_mul_pd(polQ, zz);
        polQ = _mm_add_pd(polQ, *(const __m128d*)Q3_hkQuaterniond);
        polQ = _mm_mul_pd(polQ, zz);
        polQ = _mm_add_pd(polQ, *(const __m128d*)Q4_hkQuaterniond);
        polQ = _mm_mul_pd(polQ, zz);
        polQ = _mm_add_pd(polQ, *(const __m128d*)Q5_hkQuaterniond);
        zLT = _mm_div_pd(polP, polQ);
        zLT = _mm_mul_pd(a, zLT);
        zLT = _mm_add_pd(a, zLT);
    }

    __m128d z = _mm_or_pd(_mm_andnot_pd(selectGT, zLT), _mm_and_pd(selectGT, zGT));
    z = _mm_or_pd(_mm_andnot_pd(lessLimit, z), _mm_and_pd(lessLimit, a));
    return _mm_xor_pd(z, sign);
}

static __forceinline __m128d twoAcos(__m128d xx)
{
    __m128d x = _mm_sub_pd(*(const __m128d*)hkMath_hkSse_D_piOver2, twoAsin(xx));
    return x;
}

struct hkQuaterniond {
    hkVector4d m_vec;
    hkSimdDouble64 getAngleSr() const;
};

// src: PC_PDB_2019 0x141aaf230
hkSimdDouble64 hkQuaterniond::getAngleSr() const
{
    hkSimdDouble64 w = m_vec.getComponent3().abs();
    __m128d acos = twoAcos(w.m_real);
    hkSimdDouble64 r;
    r.m_real = _mm_add_pd(acos, acos);
    return r;
}
}   // namespace ns_hkQuaterniond_getAngleSr

// @f4 0x141aaf4e0
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkQuaterniond_setFlippedRotation {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

// src: PC_PDB_2019 0x141aaf4e0
void setQuaterniondFlippedRotation(hkQuaterniond& rotation, hkVector4dParameter axis)
{
    hkVector4d perpendicular;
    hkVector4dUtil::calculatePerpendicularVector(axis, perpendicular);
    perpendicular.normalize<3>();
    perpendicular.setXYZ_0(perpendicular);
    rotation.m_vec = perpendicular;
}
}   // namespace ns_hkQuaterniond_setFlippedRotation
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141aaf730
namespace ns_hkVector4d_getIndexOfMaxComponent_3 {
extern "C" const unsigned char hkVector4Comparison_maskToLastIndex_2[16];
extern "C" const __declspec(align(16)) __int64 hkVector4dComparison_maskToComparison_2[2];

struct Quad4d
{
    __m128d xy;
    __m128d zw;
};

struct Cmp4d
{
    Quad4d m_mask;

    __forceinline void setAnd(const Cmp4d& a, const Cmp4d& b)
    {
        m_mask.xy = _mm_and_pd(a.m_mask.xy, b.m_mask.xy);
        m_mask.zw = _mm_and_pd(a.m_mask.zw, b.m_mask.zw);
    }

    __forceinline void setXyz()
    {
        const __m128d zeros = _mm_setzero_pd();
        const __m128d ones = _mm_castsi128_pd(_mm_cmpeq_epi32(_mm_setzero_si128(), _mm_setzero_si128()));
        (void)zeros;
        m_mask.xy = ones;
        m_mask.zw = _mm_load_pd(reinterpret_cast<const double*>(hkVector4dComparison_maskToComparison_2));
    }

    __forceinline int getIndexOfLastComponentSet() const
    {
        int yx = _mm_movemask_pd(m_mask.xy);
        int wz = _mm_movemask_pd(m_mask.zw);
        int xyzw = yx | (wz << 2);
        return hkVector4Comparison_maskToLastIndex_2[xyzw];
    }
};

struct Vec4d
{
    __declspec(align(32)) Quad4d m_quad;

    __forceinline __m128d horizontalMax3() const
    {
        const __m128d xy = _mm_max_pd(_mm_shuffle_pd(m_quad.xy, m_quad.xy, 1), m_quad.xy);
        const __m128d xyz = _mm_max_pd(xy, m_quad.zw);
        return _mm_shuffle_pd(xyz, xyz, 0);
    }

    __forceinline void setHorizontalMax3(const Vec4d& v)
    {
        __m128d a = v.horizontalMax3();
        m_quad.xy = a;
        m_quad.zw = a;
    }

    __forceinline Cmp4d greaterEqual(const Vec4d& a) const
    {
        Cmp4d comp;
        comp.m_mask.xy = _mm_cmpge_pd(m_quad.xy, a.m_quad.xy);
        comp.m_mask.zw = _mm_cmpge_pd(m_quad.zw, a.m_quad.zw);
        return comp;
    }

    int getIndexOfMaxComponent3() const;
};

// src: PC_PDB_2019 0x141aaf730
int Vec4d::getIndexOfMaxComponent3() const
{
    Vec4d ma;
    ma.setHorizontalMax3(*this);
    Cmp4d isMax = greaterEqual(ma);
    Cmp4d xyzMask;
    xyzMask.setXyz();
    isMax.setAnd(isMax, xyzMask);
    return isMax.getIndexOfLastComponentSet();
}
}   // namespace ns_hkVector4d_getIndexOfMaxComponent_3

// @f4 0x141ab06b0
#pragma push_macro("K")
namespace ns_hkVector4UtilImpl_double_sinCos {
extern const __declspec(align(16)) double hkMath_hkSse_D_signMask[2];
extern const __declspec(align(16)) double hkMath_hkSse_D_fourOverPi[2];
extern const __declspec(align(16)) double hkMath_hkSse_intOne[2];
extern const __declspec(align(16)) double hkMath_hkSse_D_DP1[2];
extern const __declspec(align(16)) double hkMath_hkSse_D_DP2[2];
extern const __declspec(align(16)) double hkMath_hkSse_D_DP3[2];
extern const __declspec(align(16)) double hkMath_hkSse_doubleHalf[2];
extern const __declspec(align(16)) double hkMath_hkSse_doubleOne[2];
extern const __declspec(align(16)) double hkMath_hkSse_D_sinCoeff0[2];
extern const __declspec(align(16)) double hkMath_hkSse_D_sinCoeff1[2];
extern const __declspec(align(16)) double hkMath_hkSse_D_sinCoeff2[2];
extern const __declspec(align(16)) double hkMath_hkSse_D_sinCoeff3[2];
extern const __declspec(align(16)) double hkMath_hkSse_D_sinCoeff4[2];
extern const __declspec(align(16)) double hkMath_hkSse_D_sinCoeff5[2];
extern const __declspec(align(16)) double hkMath_hkSse_D_cosCoeff0[2];
extern const __declspec(align(16)) double hkMath_hkSse_D_cosCoeff1[2];
extern const __declspec(align(16)) double hkMath_hkSse_D_cosCoeff2[2];
extern const __declspec(align(16)) double hkMath_hkSse_D_cosCoeff3[2];
extern const __declspec(align(16)) double hkMath_hkSse_D_cosCoeff4[2];
extern const __declspec(align(16)) double hkMath_hkSse_D_cosCoeff5[2];

#define K(n) (*(const __m128d *)n)

struct hkSimdDouble64 {
    __m128d m_real;
};

template <typename T> struct hkVector4UtilImpl;

template <> struct hkVector4UtilImpl<double> {
    static void sinCos(const hkSimdDouble64 &r, hkSimdDouble64 &s, hkSimdDouble64 &c);
};

// src: reasoned name, from the constant pools and the class layout
void hkVector4UtilImpl<double>::sinCos(const hkSimdDouble64 &r, hkSimdDouble64 &s, hkSimdDouble64 &c) {
    const __m128d &inX = r.m_real;
    __m128d x = _mm_andnot_pd(K(hkMath_hkSse_D_signMask), inX);
    __m128d sign_bit_sin = _mm_and_pd(K(hkMath_hkSse_D_signMask), inX);
    __m128d y = _mm_mul_pd(x, K(hkMath_hkSse_D_fourOverPi));

    __m128i one = *(const __m128i *)hkMath_hkSse_intOne;
    __m128i two = _mm_add_epi32(one, one);
    __m128i four = _mm_add_epi32(two, two);
    __m128i emm2 = _mm_cvttpd_epi32(y);
    emm2 = _mm_add_epi32(emm2, one);
    emm2 = _mm_andnot_si128(one, emm2);
    y = _mm_cvtepi32_pd(emm2);

    __m128i emm4 = emm2;
    emm4 = _mm_sub_epi32(emm4, two);
    emm4 = _mm_andnot_si128(emm4, four);
    emm4 = _mm_slli_epi32(emm4, 29);
    emm4 = _mm_move_epi64(emm4);
    emm4 = _mm_shuffle_epi32(emm4, _MM_SHUFFLE(1, 3, 0, 2));
    __m128d sign_bit_cos = _mm_castsi128_pd(emm4);

    __m128i emm0 = _mm_and_si128(emm2, four);
    emm0 = _mm_slli_epi32(emm0, 29);
    emm0 = _mm_move_epi64(emm0);
    emm0 = _mm_shuffle_epi32(emm0, _MM_SHUFFLE(1, 3, 0, 2));
    sign_bit_sin = _mm_xor_pd(sign_bit_sin, _mm_castsi128_pd(emm0));

    __m128d xmm1 = K(hkMath_hkSse_D_DP1);
    __m128d xmm2 = K(hkMath_hkSse_D_DP2);
    __m128d xmm3 = K(hkMath_hkSse_D_DP3);
    xmm1 = _mm_mul_pd(y, xmm1);
    xmm2 = _mm_mul_pd(y, xmm2);
    xmm3 = _mm_mul_pd(y, xmm3);
    x = _mm_add_pd(x, xmm1);
    x = _mm_add_pd(x, xmm2);
    x = _mm_add_pd(x, xmm3);

    __m128d z = _mm_mul_pd(x, x);

    y = K(hkMath_hkSse_D_cosCoeff0);
    y = _mm_mul_pd(y, z);
    y = _mm_add_pd(y, K(hkMath_hkSse_D_cosCoeff1));
    y = _mm_mul_pd(y, z);
    y = _mm_add_pd(y, K(hkMath_hkSse_D_cosCoeff2));
    y = _mm_mul_pd(y, z);
    y = _mm_add_pd(y, K(hkMath_hkSse_D_cosCoeff3));
    y = _mm_mul_pd(y, z);
    y = _mm_add_pd(y, K(hkMath_hkSse_D_cosCoeff4));
    y = _mm_mul_pd(y, z);
    y = _mm_add_pd(y, K(hkMath_hkSse_D_cosCoeff5));
    y = _mm_mul_pd(y, z);
    y = _mm_mul_pd(y, z);
    __m128d tmp = _mm_mul_pd(z, K(hkMath_hkSse_doubleHalf));
    y = _mm_sub_pd(y, tmp);
    y = _mm_add_pd(y, K(hkMath_hkSse_doubleOne));

    __m128d y2 = K(hkMath_hkSse_D_sinCoeff0);
    y2 = _mm_mul_pd(y2, z);
    y2 = _mm_add_pd(y2, K(hkMath_hkSse_D_sinCoeff1));
    y2 = _mm_mul_pd(y2, z);
    y2 = _mm_add_pd(y2, K(hkMath_hkSse_D_sinCoeff2));
    y2 = _mm_mul_pd(y2, z);
    y2 = _mm_add_pd(y2, K(hkMath_hkSse_D_sinCoeff3));
    y2 = _mm_mul_pd(y2, z);
    y2 = _mm_add_pd(y2, K(hkMath_hkSse_D_sinCoeff4));
    y2 = _mm_mul_pd(y2, z);
    y2 = _mm_add_pd(y2, K(hkMath_hkSse_D_sinCoeff5));
    y2 = _mm_mul_pd(y2, z);
    y2 = _mm_mul_pd(y2, x);
    y2 = _mm_add_pd(y2, x);

    emm2 = _mm_and_si128(emm2, two);
    emm2 = _mm_cmpeq_epi32(emm2, _mm_setzero_si128());
    emm2 = _mm_shuffle_epi32(emm2, _MM_SHUFFLE(1, 1, 0, 0));
    __m128d poly_mask = _mm_castsi128_pd(emm2);

    __m128d ysin2 = _mm_and_pd(poly_mask, y2);
    __m128d ysin1 = _mm_andnot_pd(poly_mask, y);
    y2 = _mm_sub_pd(y2, ysin2);
    y = _mm_sub_pd(y, ysin1);

    xmm1 = _mm_add_pd(ysin1, ysin2);
    xmm2 = _mm_add_pd(y, y2);

    xmm1 = _mm_min_pd(xmm1, K(hkMath_hkSse_doubleOne));
    xmm2 = _mm_min_pd(xmm2, K(hkMath_hkSse_doubleOne));

    s.m_real = _mm_xor_pd(xmm1, sign_bit_sin);
    c.m_real = _mm_xor_pd(xmm2, sign_bit_cos);
}
}   // namespace ns_hkVector4UtilImpl_double_sinCos
#pragma pop_macro("K")
