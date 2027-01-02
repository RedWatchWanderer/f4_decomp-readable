// CombatTargetSelectorStandard: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "AITimer.h"
#include "BSPointerHandle.h"
#include "combat/CombatTargetSelector.h"

class Actor;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class CombatController;
class CombatTarget;
class CombatTargetSelectorData;
class CombatUnreachableTargetAddedEvent;

class CombatTargetSelectorStandard : public CombatTargetSelector
{
public:
    CombatTargetSelectorStandard(CombatController *, CombatTargetSelector::PRIORITY);
    CombatTargetSelectorStandard();
    virtual ~CombatTargetSelectorStandard();
    virtual BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> SelectTarget();
    virtual void ClearCombatController();
    virtual void SaveGame(BGSSaveGameBuffer *) const;
    virtual void LoadGame(BGSLoadGameBuffer *);
    virtual void FinishLoadGame(BGSLoadGameBuffer *);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType();
protected:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> FindBestTarget() const;
    virtual float CalculateTargetScore(Actor *, const CombatTarget *, const CombatTargetSelectorData &) const;
    bool CheckAcquiringTargetDetection(Actor &) const;
    void ProcessEvent(const CombatUnreachableTargetAddedEvent &);

public:
    AITimer UpdateTimer;   // 0x28
};   // 0x30
