// NiTMapBase<NiTPointerAllocator<unsigned __int64>,char const *,NiPointer<NiSequence> >: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct NiTMapItem_char;

struct NiTMapBase_NiTPointerAllocator_unsigned_int64_char_NiSequence
{
    char pad00[0x8];
    unsigned int m_uiHashSize;   // 0x08
    char pad0c[0x4];
    NiTMapItem_char** m_ppkHashTable;   // 0x10
    char pad18[0x8];
};   // 0x20
}
