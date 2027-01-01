// BSStaticArray<TESFile *>: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct TESFile;

struct BSStaticArray_TESFile
{
    TESFile** pElements;   // 0x00
    char pad08[0x8];
};   // 0x10
}
