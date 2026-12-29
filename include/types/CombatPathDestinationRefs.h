// CombatPathDestinationRefs: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/CombatPathDestinationRef.h"

class BGSLoadGameBuffer;
class CombatPath;

class CombatPathDestinationRefs : public CombatPathDestinationRef
{
public:
    void SetupRequest(CombatPath *);
    int Update(CombatPath *);
    void LoadGame(BGSLoadGameBuffer *);

    __declspec(align(8)) uint8_t ReferenceArray[0x18];   // BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,float>,BSTA, 0x38
};   // 0x50
