// NiTLargeObjectArray<NiPointer<NiObject> >: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct NiPointer_NiObject;

struct NiTLargeObjectArray_NiObject
{
    char pad00[0x8];
    NiPointer_NiObject* m_pBase;   // 0x08
    char pad10[0x4];
    unsigned int m_uiSize;   // 0x14
    char pad18[0x8];
};   // 0x20
}
