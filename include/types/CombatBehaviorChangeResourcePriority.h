// CombatBehaviorChangeResourcePriority: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "types/CombatBehaviorBranch.h"

class BGSLoadFormBuffer;
class CombatBehaviorResource;

class CombatBehaviorChangeResourcePriority : public CombatBehaviorBranch
{
public:
    void Exit();
    void LoadGame(BGSLoadFormBuffer *);

    NiPointer<CombatBehaviorResource> spResource;   // 0x0
    unsigned int uiPriority;   // 0x8
    unsigned int uiPreviousPriority;   // 0xc
};   // 0x10
