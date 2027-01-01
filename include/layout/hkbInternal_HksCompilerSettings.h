// hkbInternal::HksCompilerSettings: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct hkbInternal_HksCompilerSettings
{
    int m_emitStructCode;   // 0x00
    char pad04[0x4];
    const char** m_stripNames;   // 0x08
    char pad10[0x18];
};   // 0x28
}
