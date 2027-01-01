// hkbInternal::hks::Method::Array<hkbInternal::hks::InternString *>: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct hks_InternString;

struct Method_Array_InternString
{
    char pad00[0x8];
    hks_InternString** data;   // 0x08
};   // 0x10
}
