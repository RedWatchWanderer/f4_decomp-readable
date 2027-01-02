// CombatTargetSelectorPreferred: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "BSPointerHandle.h"
#include "combat/CombatTargetSelector.h"
#include "combat/CombatTargetSelectorStandard.h"

class Actor;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class CombatController;
class CombatTarget;
class CombatTargetSelectorData;

class CombatTargetSelectorPreferred : public CombatTargetSelectorStandard
{
public:
    CombatTargetSelectorPreferred(CombatController *, Actor *, CombatTargetSelector::PRIORITY);
    CombatTargetSelectorPreferred();
    virtual void SaveGame(BGSSaveGameBuffer *) const;
    virtual void LoadGame(BGSLoadGameBuffer *);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType();
protected:
    virtual float CalculateTargetScore(Actor *, const CombatTarget *, const CombatTargetSelectorData &) const;

public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> hPreferredTarget;   // 0x30
};   // 0x38
