// CombatViewControllerStandard: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "shared/CombatViewController.h"

class CombatController;

class CombatViewControllerStandard : public CombatViewController
{
public:
    CombatViewControllerStandard(CombatController *, CombatViewController::PRIORITY);
    CombatViewControllerStandard();
    virtual void Update();
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType();
};   // 0x30
