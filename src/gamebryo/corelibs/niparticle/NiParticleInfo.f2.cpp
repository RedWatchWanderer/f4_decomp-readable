// Functions of gamebryo/corelibs/niparticle/NiParticleInfo in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141c7fe60
namespace ns_NiParticleInfo_IsEqual {
// One entry of the particle data array of a NiPSysData object: six floats followed by two
// 16-bit values, laid out as the save/load code for the same array writes them.
// src: RTTI (the only caller is a NiPSysData virtual, which walks this array)
struct NiParticleInfo {
    float m_kVelocity_x;
    float m_kVelocity_y;
    float m_kVelocity_z;
    float m_fAge;
    float m_fLifeSpan;
    float m_fLastUpdate;
    uint16_t m_usGeneration;
    uint16_t m_usCode;
};

bool NiParticleInfo_IsEqual(const NiParticleInfo& lhs, const NiParticleInfo& rhs)
{
    return lhs.m_kVelocity_x == rhs.m_kVelocity_x && lhs.m_kVelocity_y == rhs.m_kVelocity_y && lhs.m_kVelocity_z == rhs.m_kVelocity_z &&
           lhs.m_fAge == rhs.m_fAge && lhs.m_fLifeSpan == rhs.m_fLifeSpan && lhs.m_fLastUpdate == rhs.m_fLastUpdate &&
           lhs.m_usGeneration == rhs.m_usGeneration && lhs.m_usCode == rhs.m_usCode;
}
}   // namespace ns_NiParticleInfo_IsEqual
