// hkbInternal::hks::Method::Array<hkbInternal::hksInstruction const >: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct hkbInternal_hksInstruction;

struct Method_Array_hksInstruction
{
    unsigned int size;   // 0x00
    char pad04[0x4];
    const hkbInternal_hksInstruction* data;   // 0x08
};   // 0x10
}
