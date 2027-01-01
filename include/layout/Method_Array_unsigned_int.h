// hkbInternal::hks::Method::Array<unsigned int>: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct Method_Array_unsigned_int
{
    unsigned int size;   // 0x00
    char pad04[0x4];
    unsigned int* data;   // 0x08
};   // 0x10
}
