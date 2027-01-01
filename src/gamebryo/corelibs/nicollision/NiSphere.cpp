// Functions of gamebryo/corelibs/nicollision/NiSphere in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include "NiPoint3.h"
#include "types/NiSphere.h"

// @f4 0x141c02630  gamebryo/corelibs/nicollision/NiSphere.cpp:22
extern "C" bool NiSphere_operator_eq(const NiSphere* self, const NiSphere* kSphere)
{
    if (self->m_kCenter.x == kSphere->m_kCenter.x &&
        self->m_kCenter.y == kSphere->m_kCenter.y &&
        self->m_kCenter.z == kSphere->m_kCenter.z &&
        self->m_fRadius == kSphere->m_fRadius)
    {
        return true;
    }
    return false;
}

// @f4 0x141c02670  gamebryo/corelibs/nicollision/NiSphere.cpp:27
// A four-float vector.  src: reasoned name
struct Vec4 {
    float m_kCenter_x, m_kCenter_y, m_kCenter_z, m_fRadius;
};

// Tells whether the two vectors differ.  src: reasoned name
bool NiSphere_operator_ne(const Vec4* a, const Vec4* kSphere)
{
    int nEqual = a->m_kCenter_x == kSphere->m_kCenter_x && a->m_kCenter_y == kSphere->m_kCenter_y &&
                 a->m_kCenter_z == kSphere->m_kCenter_z && a->m_fRadius == kSphere->m_fRadius;

    return (uint8_t)nEqual == 0;
}
