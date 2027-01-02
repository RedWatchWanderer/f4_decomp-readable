// CombatPathDestinationLocations: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "combat/CombatObjectBase.h"
#include "combat/CombatPathDestination.h"
#include "shared/BSTTuple.h"
#include "types/BGSWorldLocation.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class CombatPath;
template<class T0> class BSScrapArray;

class CombatPathDestinationLocations : public CombatPathDestination
{
public:
    CombatPathDestinationLocations(const BSScrapArray<BSTTuple<BGSWorldLocation, float>> &);
    CombatPathDestinationLocations() {}
    void SetupRequest(CombatPath *) const;
    static unsigned int GetClassType()
    {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatPathDestinationLocations");
        return uiclassType;
    }
    void SaveGame(BGSSaveGameBuffer *) const;
    void LoadGame(BGSLoadGameBuffer *);

    BSTArray<BSTTuple<BGSWorldLocation, float>, BSTArrayHeapAllocator> DestinationArray;   // 0x0
};   // 0x18
