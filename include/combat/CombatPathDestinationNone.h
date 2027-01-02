// CombatPathDestinationNone: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "combat/CombatObjectBase.h"
#include "combat/CombatPathDestination.h"

class CombatPath;

class CombatPathDestinationNone : public CombatPathDestination
{
public:
    void SetupRequest(CombatPath *) const;
    static unsigned int GetClassType()
    {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatPathDestinationNone");
        return uiclassType;
    }
};   // 0x1
