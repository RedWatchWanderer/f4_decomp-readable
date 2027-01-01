// Scaleform::WStringBuffer::ReserveHeader: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct WStringBuffer_ReserveHeader
{
    wchar_t* pBuffer;   // 0x00
    unsigned __int64 Size;   // 0x08
};   // 0x10
}
