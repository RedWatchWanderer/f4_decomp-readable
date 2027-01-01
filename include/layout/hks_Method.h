// hkbInternal::hks::Method: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/Method_Array_HksObject.h"
#include "layout/Method_Array_Method.h"
#include "layout/Method_Array_hksInstruction.h"

namespace layout {
struct Method_DebugInfo;

struct hks_Method
{
    unsigned __int64 m_flags;   // 0x00
    char pad08[0x10];
    Method_Array_hksInstruction instructions;   // 0x18
    Method_Array_HksObject constants;   // 0x28
    Method_Array_Method children;   // 0x38
    Method_DebugInfo* m_debug;   // 0x48
};   // 0x50
}
