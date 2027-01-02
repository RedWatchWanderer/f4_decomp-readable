// CombatMatchTargetAimController: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "BSPointerHandle.h"
#include "combat/CombatAimController.h"

class Actor;
class CombatController;

class CombatMatchTargetAimController : public CombatAimController
{
public:
    CombatMatchTargetAimController(CombatController *, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, CombatAimController::PRIORITY);
    CombatMatchTargetAimController();
    virtual void Update();
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType();
};   // 0x40
