// hkbInternal::hks::Method::Array<hkbInternal::hks::Method::LocalInfo>: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct Method_Array_LocalInfo
{
    unsigned int size;   // 0x00
    char pad04[0xc];
};   // 0x10
}
