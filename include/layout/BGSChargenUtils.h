// BGSChargenUtils: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BGSChargenUtils_UndoData.h"
#include "layout/BSTArray_BSTArray_Entry.h"
#include "layout/BSTArray_Group.h"

class Actor;
class TESNPC;

namespace layout {
struct BGSChargenUtils
{
    char pad00[0x58];
    ::Actor* rTargetActor;   // 0x58
    char pad60[0x8];
    ::TESNPC* pCacheNPC;   // 0x68
    char pad70[0x2b0];
    BSTArray_Group FacePartCustomizationGroupsA;   // 0x320
    BSTArray_BSTArray_Entry FacePartCustomizationGroupEntriesA;   // 0x338
    char pad350[0xb0];
    BGSChargenUtils_UndoData kSaveData;   // 0x400
    char pad470[0xa8];
    bool bNeedsFullUpdate;   // 0x518
    char pad519[0x2f];
};   // 0x548
}
