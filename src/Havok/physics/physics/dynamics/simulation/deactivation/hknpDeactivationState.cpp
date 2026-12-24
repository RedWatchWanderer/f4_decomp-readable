// Functions of Havok/physics/physics/dynamics/simulation/deactivation/hknpDeactivationState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141771ba0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpDeactivationState_initDeactivationState {
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif
struct hknpDeactivationState
{
    void initDeactivationState(int random, bool enableDeactivation);
    unsigned int m_referencePosition;
    unsigned int m_referenceOrientation;
    short m_accumVelocityDiff;
    unsigned char m_frameCounter;
    unsigned char m_numDeactivationChecks;
    unsigned char m_velocityScaleSquared[2];
};
// src: PDB 1.10.155
void hknpDeactivationState::initDeactivationState(int random, bool enableDeactivation)
{
    m_frameCounter = (unsigned char)(random & 3);
    m_numDeactivationChecks = enableDeactivation ? 0 : 0xff;
    hkSimdFloat32 scale;
    scale.setFromFloat(1024.0f);
    hkVector4f pos;
    pos.setAll(scale);
    pos.mul(hkVector4f::getConstant<HK_QUADREAL_1>());
    pos.mul(hkVector4f::getZero());
    hkIntVector iv; iv.setConvertF32toS32(pos);
    hkIntVector m; m.setAll(0x3ff);
    hkIntVector a; a.setAnd(iv, m);
    hkIntVector s1; s1.setShiftLeft32<10>(a);
    hkIntVector s2; s2.setShiftLeft32<20>(a);
    hkIntVector r; r.setPermutation<hkVectorPermutation::YZWX>(s1);
    hkIntVector t; t.setPermutation<hkVectorPermutation::ZWXY>(s2);
    r.setOr(r, a); r.setOr(r, t);
    r.store<1>(&m_referencePosition);
    hkVector4f q(1.1f,1.1f,1.1f,1.1f);
    hkVector4f k; k.setAll(128.0f);
    hkVector4f inv; inv.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(k, q);
    inv.mul(hkVector4f::getConstant<HK_QUADREAL_0001>());
    hkIntVector i2; i2.setConvertF32toS32(inv);
    hkIntVector c; c.setAll(0x7f);
    i2.setAddU32(i2, c);
    i2.setConvertSaturateS32ToS16(i2, i2);
    i2.setConvertSaturateS16ToU8(i2, i2);
    i2.store<1>(&m_referenceOrientation);
}
}   // namespace ns_hknpDeactivationState_initDeactivationState
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
