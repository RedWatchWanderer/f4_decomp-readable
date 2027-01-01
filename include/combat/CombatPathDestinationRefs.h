// CombatPathDestinationRefs: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "BSPointerHandle.h"
#include "BSTArray_inst.h"
#include "combat/CombatObjectBase.h"
#include "combat/CombatPathDestination.h"
#include "combat/CombatPathDestinationRef.h"
#include "shared/BSTTuple.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class CombatPath;
class TESObjectREFR;
template<class T0> class BSScrapArray;

class CombatPathDestinationRefs : public CombatPathDestinationRef
{
public:
    CombatPathDestinationRefs(const BSScrapArray<BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, float>> &);
    CombatPathDestinationRefs();
    void SetupRequest(CombatPath *);
    CombatPathDestination::UPDATE_RESULT Update(CombatPath *);
    static unsigned int GetClassType()
    {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatPathDestinationRefs");
        return uiclassType;
    }
    void SaveGame(BGSSaveGameBuffer *) const;
    void LoadGame(BGSLoadGameBuffer *);

    BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, float>, BSTArrayHeapAllocator> ReferenceArray;   // 0x38
};   // 0x50
