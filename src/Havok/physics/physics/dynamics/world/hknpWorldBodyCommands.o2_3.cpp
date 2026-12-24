// Functions of Havok/physics/physics/dynamics/world/hknpWorldBodyCommands in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <windows.h>
#include <xmmintrin.h>

// @f4 0x1414b2b20
namespace ns_hkMath_quadAsin_hknpWorldBodyCommands {
// src: PC_PDB_2019 0x1414b2b20 (hkMath::quadAsin, a copy inlined into hknpWorldBodyCommands.cpp; named after its
// address like the other per-unit copies). Four-lane asin: |x| clamped to 1; near 0 it returns x itself, above 0.5
// it uses asin(x) = pi/2 - 2*asin(sqrt((1-x)/2)), otherwise the polynomial in x^2; the sign is put back at the end.

extern const __m128 hkMath_hkSse_signMask;   // sign mask (0x80000000)
extern const __m128 hkMath_hkSse_piOver2;   // pi / 2
extern const __m128 hkMath_hkSse_floatOne;   // 1.0f
extern const __m128 hkMath_hkSse_floatHalf;   // 0.5f
extern const __m128 linearLimit_hknpWorldBodyCommands;   // linearLimit
extern const __m128 coeff4_hknpWorldBodyCommands;   // coeff4
extern const __m128 coeff3_hknpWorldBodyCommands;   // coeff3
extern const __m128 coeff2_hknpWorldBodyCommands;   // coeff2
extern const __m128 coeff1_hknpWorldBodyCommands;   // coeff1
extern const __m128 coeff0_hknpWorldBodyCommands;   // coeff0

namespace hkMath
{
    __m128 quadAsin_1414b2b20(__m128 xx);
}

__m128 hkMath::quadAsin_1414b2b20(__m128 xx)
{
    __m128 x = _mm_andnot_ps(hkMath_hkSse_signMask, xx);
    const __m128 sign = _mm_and_ps(xx, hkMath_hkSse_signMask);
    x = _mm_min_ps(hkMath_hkSse_floatOne, x);

    const __m128 linearMask = _mm_cmplt_ps(x, linearLimit_hknpWorldBodyCommands);
    const __m128 z = _mm_mul_ps(_mm_sub_ps(hkMath_hkSse_floatOne, x), hkMath_hkSse_floatHalf);
    const __m128 bigMask = _mm_cmplt_ps(hkMath_hkSse_floatHalf, x);

    const __m128 s = _mm_or_ps(_mm_and_ps(_mm_sqrt_ps(z), bigMask), _mm_andnot_ps(bigMask, x));
    const __m128 z2 = _mm_or_ps(_mm_andnot_ps(bigMask, _mm_mul_ps(x, x)), _mm_and_ps(bigMask, z));

    __m128 poly = _mm_mul_ps(coeff4_hknpWorldBodyCommands, z2);
    poly = _mm_mul_ps(_mm_add_ps(poly, coeff3_hknpWorldBodyCommands), z2);
    poly = _mm_mul_ps(_mm_add_ps(poly, coeff2_hknpWorldBodyCommands), z2);
    poly = _mm_mul_ps(_mm_add_ps(poly, coeff1_hknpWorldBodyCommands), z2);
    poly = _mm_mul_ps(_mm_add_ps(poly, coeff0_hknpWorldBodyCommands), z2);
    const __m128 res = _mm_add_ps(_mm_mul_ps(poly, s), s);

    const __m128 big = _mm_sub_ps(hkMath_hkSse_piOver2, _mm_add_ps(res, res));
    const __m128 sel = _mm_or_ps(_mm_and_ps(big, bigMask), _mm_andnot_ps(bigMask, res));
    const __m128 result = _mm_or_ps(_mm_andnot_ps(linearMask, sel), _mm_and_ps(linearMask, x));
    return _mm_xor_ps(result, sign);
}
}   // namespace ns_hkMath_quadAsin_hknpWorldBodyCommands

// @f4 0x1414b2c20
namespace ns_hkMath_asin_hknpWorldBodyCommands {
extern const __m128 hkMath_hkSse_signMask;
extern const __m128 hkMath_hkSse_piOver2;
extern const __m128 hkMath_hkSse_floatOne;
extern const __m128 hkMath_hkSse_floatHalf;
extern const __m128 linearLimit_hknpWorldBodyCommands;
extern const __m128 coeff4_hknpWorldBodyCommands;
extern const __m128 coeff3_hknpWorldBodyCommands;
extern const __m128 coeff2_hknpWorldBodyCommands;
extern const __m128 coeff1_hknpWorldBodyCommands;
extern const __m128 coeff0_hknpWorldBodyCommands;

// hkMath::asin  // src: PC_PDB_2019 0x1414b2c20
float hkMath_asin_hknpWorldBodyCommands(float r)
{
    __m128 rr = _mm_load_ss(&r);
    __m128 a = _mm_andnot_ps(hkMath_hkSse_signMask, rr);
    a = _mm_min_ps(hkMath_hkSse_floatOne, a);
    __m128 sign = _mm_and_ps(hkMath_hkSse_signMask, rr);

    __m128 lessLimit = _mm_cmplt_ps(a, linearLimit_hknpWorldBodyCommands);

    __m128 zGT = _mm_mul_ps(hkMath_hkSse_floatHalf, _mm_sub_ps(hkMath_hkSse_floatOne, a));
    __m128 xGT = _mm_sqrt_ps(zGT);

    __m128 xLE = a;
    __m128 zLE = _mm_mul_ps(xLE, xLE);

    __m128 rangeMask = _mm_cmpgt_ps(a, hkMath_hkSse_floatHalf);

    __m128 x = _mm_or_ps(_mm_andnot_ps(rangeMask, xLE), _mm_and_ps(rangeMask, xGT));
    __m128 z = _mm_or_ps(_mm_andnot_ps(rangeMask, zLE), _mm_and_ps(rangeMask, zGT));

    __m128 zz = _mm_mul_ps(coeff4_hknpWorldBodyCommands, z);
    zz = _mm_add_ps(coeff3_hknpWorldBodyCommands, zz);
    zz = _mm_mul_ps(zz, z);
    zz = _mm_add_ps(coeff2_hknpWorldBodyCommands, zz);
    zz = _mm_mul_ps(zz, z);
    zz = _mm_add_ps(coeff1_hknpWorldBodyCommands, zz);
    zz = _mm_mul_ps(zz, z);
    zz = _mm_add_ps(coeff0_hknpWorldBodyCommands, zz);
    zz = _mm_mul_ps(zz, z);

    zz = _mm_mul_ps(zz, x);
    zz = _mm_add_ps(zz, x);

    __m128 zzGT = _mm_add_ps(zz, zz);
    zzGT = _mm_sub_ps(hkMath_hkSse_piOver2, zzGT);

    zz = _mm_or_ps(_mm_andnot_ps(rangeMask, zz), _mm_and_ps(rangeMask, zzGT));
    zz = _mm_or_ps(_mm_andnot_ps(lessLimit, zz), _mm_and_ps(lessLimit, a));
    return _mm_cvtss_f32(_mm_xor_ps(zz, sign));
}
}   // namespace ns_hkMath_asin_hknpWorldBodyCommands

// @f4 0x1414b2d30
namespace ns_hknpWorld_getBodyAabb {
class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();
    uint64_t unk00;
};

struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : public hkHandle<unsigned int, 0x7fffffff, hknpBodyIdBaseDiscriminant> {
};

struct hkAabb16 {
    hkUint16 m_min[3];
    hkUint16 m_key;
    hkUint16 m_max[3];
    hkUint16 m_key1;
};

struct hknpBody {
    hkVector4 unk00;
    hkVector4 unk10;
    hkVector4 unk20;
    hkVector4 unk30;
    hkVector4 unk40;
    hkAabb16 m_aabb;
    __m128 unk60;
    __m128 unk70;
    __m128 unk80;
};

struct hknpBodyManager {
    uint64_t unk00; uint64_t unk08;
    hknpBody* m_bodies;
    const hknpBody& getBody(hknpBodyId id) const { return m_bodies[(int)id.value()]; }
};

class hkIntSpaceUtil {
public:
    hkVector4 m_bitOffsetLow;
    hkVector4 m_bitOffsetHigh;
    hkVector4 m_bitScale;
    hkVector4 m_bitScaleInv;
    hkAabb m_aabb;
    void restoreAabb(const hkAabb16& aabbIn, hkAabb& aabbOut) const {
        hkIntVector zero; zero.setZero();
        hkIntVector iv; iv.load<4>((const hkUint32*)&aabbIn);
        hkIntVector lo; lo.setCombineHead16To32(zero, iv);
        hkIntVector hi; hi.setCombineTail16To32(zero, iv);
        hkVector4 fmin; lo.convertS32ToF32(fmin);
        hkVector4 fmax; hi.convertS32ToF32(fmax);
        fmin.mul(m_bitScaleInv);
        fmax.mul(m_bitScaleInv);
        fmin.sub(m_bitOffsetLow);
        fmax.sub(m_bitOffsetLow);
        aabbOut.m_min = fmin;
        aabbOut.m_max = fmax;
    }
};

struct hknpReadAccessScope {
    hknpReadAccessScope(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
    ~hknpReadAccessScope() { m_check.releaseReadAccess(); }
    hknpThreadSafetyCheck& m_check;
};

class hknpWorld {
public:
    void* vtbl00;
    uint64_t unk08;
    hknpBodyManager m_bodyManager;
    uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60;
    uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88; uint64_t unk90; uint64_t unk98; uint64_t unka0;
    uint64_t unka8; uint64_t unkb0; uint64_t unkb8; uint64_t unkc0; uint64_t unkc8; uint64_t unkd0; uint64_t unkd8; uint64_t unke0;
    uint64_t unke8; uint64_t unkf0; uint64_t unkf8; uint64_t unk100; uint64_t unk108; uint64_t unk110; uint64_t unk118; uint64_t unk120;
    uint64_t unk128; uint64_t unk130; uint64_t unk138; uint64_t unk140; uint64_t unk148; uint64_t unk150; uint64_t unk158; uint64_t unk160;
    uint64_t unk168; uint64_t unk170; uint64_t unk178;
    hkIntSpaceUtil m_intSpaceUtil;
    uint64_t unk1e0; uint64_t unk1e8; uint64_t unk1f0; uint64_t unk1f8; uint64_t unk200; uint64_t unk208; uint64_t unk210; uint64_t unk218;
    uint64_t unk220; uint64_t unk228; uint64_t unk230; uint64_t unk238; uint64_t unk240; uint64_t unk248; uint64_t unk250; uint64_t unk258;
    uint64_t unk260; uint64_t unk268; uint64_t unk270; uint64_t unk278; uint64_t unk280; uint64_t unk288; uint64_t unk290; uint64_t unk298;
    uint64_t unk2a0; uint64_t unk2a8; uint64_t unk2b0; uint64_t unk2b8; uint64_t unk2c0; uint64_t unk2c8; uint64_t unk2d0; uint64_t unk2d8;
    uint64_t unk2e0; uint64_t unk2e8; uint64_t unk2f0; uint64_t unk2f8; uint64_t unk300; uint64_t unk308; uint64_t unk310; uint64_t unk318;
    uint64_t unk320; uint64_t unk328; uint64_t unk330; uint64_t unk338; uint64_t unk340; uint64_t unk348; uint64_t unk350; uint64_t unk358;
    uint64_t unk360; uint64_t unk368; uint64_t unk370; uint64_t unk378; uint64_t unk380; uint64_t unk388; uint64_t unk390; uint64_t unk398;
    uint64_t unk3a0; uint64_t unk3a8; uint64_t unk3b0; uint64_t unk3b8; uint64_t unk3c0; uint64_t unk3c8; uint64_t unk3d0; uint64_t unk3d8;
    uint64_t unk3e0; uint64_t unk3e8; uint64_t unk3f0; uint64_t unk3f8; uint64_t unk400; uint64_t unk408; uint64_t unk410; uint64_t unk418;
    uint64_t unk420; uint64_t unk428; uint64_t unk430; uint64_t unk438; uint64_t unk440; uint64_t unk448; uint64_t unk450; uint64_t unk458;
    uint64_t unk460; uint64_t unk468; uint64_t unk470; uint64_t unk478; uint64_t unk480; uint64_t unk488; uint64_t unk490; uint64_t unk498;
    uint64_t unk4a0; uint64_t unk4a8; uint64_t unk4b0; uint64_t unk4b8; uint64_t unk4c0; uint64_t unk4c8; uint64_t unk4d0; uint64_t unk4d8;
    uint64_t unk4e0; uint64_t unk4e8; uint64_t unk4f0; uint64_t unk4f8; uint64_t unk500; uint64_t unk508; uint64_t unk510; uint64_t unk518;
    uint64_t unk520; uint64_t unk528; uint64_t unk530; uint64_t unk538; uint64_t unk540; uint64_t unk548; uint64_t unk550; uint64_t unk558;
    uint64_t unk560; uint64_t unk568; uint64_t unk570; uint64_t unk578; uint64_t unk580; uint64_t unk588; uint64_t unk590; uint64_t unk598;
    uint64_t unk5a0; uint64_t unk5a8; uint64_t unk5b0; uint64_t unk5b8; uint64_t unk5c0; uint64_t unk5c8; uint64_t unk5d0; uint64_t unk5d8;
    uint64_t unk5e0; uint64_t unk5e8; uint64_t unk5f0; uint64_t unk5f8; uint64_t unk600; uint64_t unk608; uint64_t unk610; uint64_t unk618;
    uint64_t unk620; uint64_t unk628; uint64_t unk630; uint64_t unk638; uint64_t unk640; uint64_t unk648; uint64_t unk650; uint64_t unk658;
    uint64_t unk660; uint64_t unk668; uint64_t unk670; uint64_t unk678; uint64_t unk680; uint64_t unk688;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
    void getBodyAabb(hknpBodyId bodyId, hkAabb& aabbOut) const;
};

// src: PC_PDB_2019 0x1414b2d30
void hknpWorld::getBodyAabb(hknpBodyId bodyId, hkAabb& aabbOut) const {
    hknpReadAccessScope scope(m_threadSafetyCheck);
    const hknpBody& body = m_bodyManager.getBody(bodyId);
    m_intSpaceUtil.restoreAabb(body.m_aabb, aabbOut);
}
}   // namespace ns_hknpWorld_getBodyAabb
