// hkbInternal::hks::Method::Array<hkbInternal::HksObject>: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct hkbInternal_HksObject;

struct Method_Array_HksObject
{
    char pad00[0x8];
    hkbInternal_HksObject* data;   // 0x08
};   // 0x10
}
