// hkbInternal::hks::DebugHook: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct hks_DebugHook
{
    char pad00[0x14];
    bool m_inuse;   // 0x14
    char pad15[0xb];
};   // 0x20
}
