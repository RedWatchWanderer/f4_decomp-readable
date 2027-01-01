// hkbInternal::hks::Method::DebugInfo: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/Method_Array_InternString.h"
#include "layout/Method_Array_LocalInfo.h"
#include "layout/Method_Array_unsigned_int.h"

namespace layout {
struct hks_InternString;

struct Method_DebugInfo
{
    char pad00[0x8];
    Method_Array_unsigned_int lineInfo;   // 0x08
    Method_Array_InternString upvalInfo;   // 0x18
    hks_InternString* source;   // 0x28
    hks_InternString* name;   // 0x30
    Method_Array_LocalInfo localInfo;   // 0x38
};   // 0x48
}
