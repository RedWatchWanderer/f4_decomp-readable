// hkbInternal::hks::Method::Array<hkbInternal::hks::Method *>: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct hks_Method;

struct Method_Array_Method
{
    unsigned int size;   // 0x00
    char pad04[0x4];
    hks_Method** data;   // 0x08
};   // 0x10
}
