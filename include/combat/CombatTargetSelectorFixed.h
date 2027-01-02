// CombatTargetSelectorFixed: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "BSPointerHandle.h"
#include "combat/CombatTargetSelector.h"

class Actor;
class CombatController;

class CombatTargetSelectorFixed : public CombatTargetSelector
{
public:
    CombatTargetSelectorFixed(CombatController *, Actor *, CombatTargetSelector::PRIORITY);
    CombatTargetSelectorFixed();
    virtual void Update();
    virtual BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> SelectTarget();
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType();
};   // 0x28
