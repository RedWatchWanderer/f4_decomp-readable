// CombatBehaviorContextAcquireObject: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "shared/CombatBehaviorContext.h"
#include "types/CombatAcquireObject.h"

class BGSLoadFormBuffer;
class CombatAcquireObject;
class CombatPath;

class CombatBehaviorContextAcquireObject : public CombatBehaviorContext<CombatBehaviorContextAcquireObject>
{
public:
    void Enter();
    void Update();
    void Exit();
    bool IsFurniture();
    bool AcquireObject(const CombatAcquireObject &);
    NiPointer<CombatPath> RetrievePath();
    void LoadGame(BGSLoadFormBuffer *);
    bool CheckObject(const CombatAcquireObject &) const;

    CombatAcquireObject Object;   // 0x0
    CombatAcquireObject SecondaryObject;   // 0x30
    NiPointer<CombatPath> spPath;   // 0x60
};   // 0x68
