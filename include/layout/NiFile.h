// NiFile: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BSSystemFile.h"

namespace layout {
struct NiFile
{
    char pad00[0x28];
    unsigned __int64 m_uiCurrentFilePos;   // 0x28
    char pad30[0x8];
    BSSystemFile m_kSystemFile;   // 0x38
    char pad48[0x8];
};   // 0x50
}
