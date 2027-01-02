// CombatDisableAimController: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods, enumerations)
#pragma once
#include "f4_common.h"
#include "combat/CombatAimController.h"
#include "shared/CombatFlagsT.h"

class CombatController;

class CombatDisableAimController : public CombatAimController
{
public:
    enum FLAGS
    {
        DISABLE_WHILE_ATTACKING = 0x40000000,
        DISABLE_ATTACKING = -2147483648,
    };

    CombatDisableAimController(CombatController *, CombatAimController::PRIORITY, CombatFlagsT<int>);
    CombatDisableAimController();
    virtual ~CombatDisableAimController();
    virtual void Update();
    void SetAttackingDisabled(bool);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType();
};   // 0x40
