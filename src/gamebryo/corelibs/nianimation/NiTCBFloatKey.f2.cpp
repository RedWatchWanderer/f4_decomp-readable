// Functions of gamebryo/corelibs/nianimation/NiTCBFloatKey in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141c529b0
namespace ns_NiTCBFloatKey_Equal {
// src: PC_PDB_2019 0x141c529b0

class NiAnimationKey
{
public:
    float m_fTime;
};

class NiFloatKey : public NiAnimationKey
{
public:
    float m_fValue;

protected:
    static bool Equal(const NiAnimationKey& key0, const NiAnimationKey& key1);
};

class NiTCBFloatKey : public NiFloatKey
{
public:
    float m_fTension;
    float m_fContinuity;
    float m_fBias;
    float m_fDS;
    float m_fDD;

protected:
    static bool Equal(const NiAnimationKey& key0, const NiAnimationKey& key1);
};

// Two TCB float keys are equal when the base float key matches and every
// tension/continuity/bias parameter and derived tangent matches.
bool NiTCBFloatKey::Equal(const NiAnimationKey& key0, const NiAnimationKey& key1)
{
    if (!NiFloatKey::Equal(key0, key1))
        return false;

    const NiTCBFloatKey& tcb0 = static_cast<const NiTCBFloatKey&>(key0);
    const NiTCBFloatKey& tcb1 = static_cast<const NiTCBFloatKey&>(key1);

    return tcb0.m_fTension == tcb1.m_fTension
        && tcb0.m_fContinuity == tcb1.m_fContinuity
        && tcb0.m_fBias == tcb1.m_fBias
        && tcb0.m_fDS == tcb1.m_fDS
        && tcb0.m_fDD == tcb1.m_fDD;
}
}   // namespace ns_NiTCBFloatKey_Equal
