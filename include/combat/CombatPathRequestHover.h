// CombatPathRequestHover: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "combat/CombatObjectBase.h"
#include "combat/PathingRequestFlyHover.h"
#include "CombatPathRequest.h"
#include "types/BSPathingGoal.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class CombatPath;
template<class T0> class BSScrapArray;

class CombatPathRequestHover : public CombatPathRequestAdapter<PathingRequestFlyHover>
{
public:
    CombatPathRequestHover(const BSScrapArray<BSPathingGoal> &);
    CombatPathRequestHover();
    void SetupRequest(CombatPath *);
    static const char *GetRequestType() { return "CombatPathRequestHover"; }
    static unsigned int GetClassType()
    {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType(GetRequestType());
        return uiclassType;
    }
    void SaveGame(BGSSaveGameBuffer *) const;
    void LoadGame(BGSLoadGameBuffer *);

    BSTArray<BSPathingGoal, BSTArrayHeapAllocator> DestinationArray;   // 0x8
};   // 0x20
