// CombatPathRequestRotatePath: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "combat/CombatObjectBase.h"
#include "combat/CombatPathRequestStraightPath.h"

class CombatPathRequestRotatePath : public CombatPathRequestStraightPath
{
public:
    static const char *GetRequestType() { return "CombatPathRequestRotatePath"; }
    static unsigned int GetClassType()
    {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType(GetRequestType());
        return uiclassType;
    }
};   // 0x8
