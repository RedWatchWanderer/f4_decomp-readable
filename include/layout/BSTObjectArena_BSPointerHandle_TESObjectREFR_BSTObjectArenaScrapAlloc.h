// BSTObjectArena<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTObjectArenaScrapAlloc,32>: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct BSTObjectArena_BSPointerHandle_TESObjectREFR_BSTObjectArenaScrapAlloc
{
    char pad00[0x8];
    void* pHead;   // 0x08
    char pad10[0x8];
    void* pCurr;   // 0x18
    char pad20[0x8];
    char* pCurrAddPos;   // 0x28
    char* pCurrHeadPos;   // 0x30
    unsigned int Size;   // 0x38
    char pad3c[0x4];
};   // 0x40
}
