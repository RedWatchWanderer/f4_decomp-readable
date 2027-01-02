// CombatPathRequestFlight: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "combat/CombatObjectBase.h"
#include "combat/PathingRequestFly.h"
#include "CombatPathRequest.h"

class CombatPath;

class CombatPathRequestFlight : public CombatPathRequestAdapter<PathingRequestFly>
{
public:
    CombatPathRequestFlight();
    void SetupRequest(CombatPath *);
    static const char *GetRequestType() { return "CombatPathRequestFlight"; }
    static unsigned int GetClassType()
    {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType(GetRequestType());
        return uiclassType;
    }
};   // 0x8
