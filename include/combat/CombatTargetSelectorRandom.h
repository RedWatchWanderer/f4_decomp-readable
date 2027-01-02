// CombatTargetSelectorRandom: class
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

class CombatTargetSelectorRandom : public CombatTargetSelector
{
public:
    CombatTargetSelectorRandom(CombatController *, CombatTargetSelector::PRIORITY, float, float);
    CombatTargetSelectorRandom();
    virtual BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> SelectTarget();
    virtual void SaveGame(BGSSaveGameBuffer *) const;
    virtual void LoadGame(BGSLoadGameBuffer *);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType();
private:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> PickRandomTarget() const;

public:
    AITimer UpdateTimer;   // 0x28
    float Chance;   // 0x30
    float Interval;   // 0x34
};   // 0x38
