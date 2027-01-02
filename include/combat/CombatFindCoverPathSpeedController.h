// CombatFindCoverPathSpeedController: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "combat/CombatPathController.h"

class CombatPath;

class CombatFindCoverPathSpeedController : public CombatPathController
{
public:
    virtual void Update(CombatPath *);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType();
};   // 0x18
