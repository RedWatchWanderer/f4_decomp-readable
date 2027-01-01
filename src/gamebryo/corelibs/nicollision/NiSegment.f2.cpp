// Functions of gamebryo/corelibs/nicollision/NiSegment in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141c076a0  gamebryo/corelibs/nicollision/NiSegment.cpp:27
namespace ns_NiSegment_operator_eq {
struct NiPoint3 { float x; float y; float z; };   // the members used here
struct NiSegment { NiPoint3 m_kOrigin; NiPoint3 m_kDirection; };   // the members used here

extern "C" bool NiSegment_operator_eq(const NiSegment* self, const NiSegment* kSegment)
{
    if (self->m_kOrigin.x == kSegment->m_kOrigin.x &&
        self->m_kOrigin.y == kSegment->m_kOrigin.y &&
        self->m_kOrigin.z == kSegment->m_kOrigin.z &&
        self->m_kDirection.x == kSegment->m_kDirection.x &&
        self->m_kDirection.y == kSegment->m_kDirection.y &&
        self->m_kDirection.z == kSegment->m_kDirection.z)
    {
        return true;
    }
    return false;
}
}   // namespace ns_NiSegment_operator_eq

// @f4 0x141c076f0  gamebryo/corelibs/nicollision/NiSegment.cpp:33
class NiPoint3 {
public:
    float x, y, z;

    bool operator==(const NiPoint3& rhs) const
    {
        return x == rhs.x && y == rhs.y && z == rhs.z;
    }
};

class NiSegment {
public:
    NiPoint3 m_kOrigin;
    NiPoint3 m_kDirection;

    bool operator==(const NiSegment& rhs) const
    {
        return m_kOrigin == rhs.m_kOrigin && m_kDirection == rhs.m_kDirection;
    }
    bool operator!=(const NiSegment& rhs) const;
};

// src: PC_PDB_2019 0x141c076f0
bool NiSegment::operator!=(const NiSegment& kSegment) const
{
    return !(*this == kSegment);
}
