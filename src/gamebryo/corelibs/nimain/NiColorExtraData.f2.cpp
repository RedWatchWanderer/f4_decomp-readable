// Functions of gamebryo/corelibs/nimain/NiColorExtraData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x141bd0f60  gamebryo/corelibs/nimain/NiColorExtraData.cpp:89
struct TargetStruct
{
    uint8_t unk00[0x18];
    float m_kColorA_r;
    float m_kColorA_g;
    float m_kColorA_b;
    float m_kColorA_a;
};

extern "C" bool NiColorExtraData_IsEqual(const TargetStruct* self, const TargetStruct* pObject)
{
    if (pObject != nullptr &&
        self->m_kColorA_r == pObject->m_kColorA_r &&
        self->m_kColorA_g == pObject->m_kColorA_g &&
        self->m_kColorA_b == pObject->m_kColorA_b &&
        self->m_kColorA_a == pObject->m_kColorA_a)
    {
        return true;
    }
    return false;
}
