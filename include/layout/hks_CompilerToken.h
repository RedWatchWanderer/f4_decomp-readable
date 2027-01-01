// hkbInternal::hks::CompilerToken: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct hks_CompilerToken
{
    int m_id;   // 0x00
    char pad04[0xc];
};   // 0x10
}
