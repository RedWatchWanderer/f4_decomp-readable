// Functions of Havok/animation/animation/motion/parameterized/hkaDirectionalReferenceFrame in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141f9fb00
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkaDirectionalReferenceFrame_getDistanceCovered {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
// src: PC_PDB_2019 0x141f9fb00
// src: Havok 2014.1 SDK (hk2014_1_0_r1), Source/Animation/Animation/Motion/Parameterized/hkaDirectionalReferenceFrame.h
// (declaration only; the SDK has no body). Length via hkVector4f::length3 from the shared prelude.
// ref: Ghidra decompile of the Havok 2014 prebuilt hkaAnimation (release), used for logic only.

class hkaParameterizedReferenceFrame
{
public:
    virtual ~hkaParameterizedReferenceFrame();
    virtual hkReal getDistanceCovered() const = 0;

protected:
    unsigned char m_base[88];
};

class hkaDirectionalReferenceFrame : public hkaParameterizedReferenceFrame
{
public:
    virtual hkReal getDistanceCovered() const;

public:
    hkVector4f m_movementDir;
};

hkReal hkaDirectionalReferenceFrame::getDistanceCovered() const
{
    hkSimdFloat32 l = m_movementDir.length3();
    return _mm_cvtss_f32(_mm_add_ps(l.m_real, g_vectorfConstants[HK_QUADREAL_1]));
}
}   // namespace ns_hkaDirectionalReferenceFrame_getDistanceCovered
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
