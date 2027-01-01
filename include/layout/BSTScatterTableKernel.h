// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,void (__cdecl*)(BGSKeywordFunc::KeywordFunctionParameters const &),BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,void (__cdecl*)(BGSKeywordFunc::KeywordFunctionParameters const &),BSTScatterTableDefaultKVStorage> >,8> >: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct BSTScatterTableKernel
{
    char pad00[0x4];
    unsigned int uiSize;   // 0x04
    char pad08[0x10];
};   // 0x18
}
