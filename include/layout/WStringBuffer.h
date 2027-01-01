// Scaleform::WStringBuffer: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/WStringBuffer_ReserveHeader.h"

namespace layout {
struct WStringBuffer
{
    wchar_t* pText;   // 0x00
    unsigned __int64 Length;   // 0x08
    WStringBuffer_ReserveHeader Reserved;   // 0x10
};   // 0x20
}
