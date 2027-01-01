// NiTObjectArray<NiPointer<NiAVObject> >: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct NiPointer_NiAVObject;

struct NiTObjectArray_NiAVObject
{
    char pad00[0x8];
    NiPointer_NiAVObject* m_pBase;   // 0x08
    char pad10[0x2];
    unsigned short m_usSize;   // 0x12
    unsigned short m_usESize;   // 0x14
    char pad16[0x2];
};   // 0x18
}
