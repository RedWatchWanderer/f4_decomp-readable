// NiStream: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/NiTLargeObjectArray_NiObject.h"

class NiBinaryStream;

namespace layout {
struct NiStream
{
    char pad00[0x318];
    NiTLargeObjectArray_NiObject m_kObjects;   // 0x318
    char pad338[0x60];
    ::NiBinaryStream* m_pkIstr;   // 0x398
    ::NiBinaryStream* m_pkOstr;   // 0x3a0
    char pad3a8[0x4];
    unsigned int m_uiLinkBlockIndex;   // 0x3ac
    char pad3b0[0x348];
};   // 0x6f8
}
