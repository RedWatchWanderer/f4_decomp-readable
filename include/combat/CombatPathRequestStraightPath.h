// CombatPathRequestStraightPath: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "combat/CombatObjectBase.h"
#include "combat/CombatPathingRequestStandard.h"
#include "CombatPathRequest.h"

class CombatPath;

class CombatPathRequestStraightPath : public CombatPathRequest<CombatPathingRequestStandard>
{
public:
    bool Start(CombatPath *);
    bool Queue(CombatPath *apPath) { return Build(apPath); }
    bool Build(CombatPath *);
    static const char *GetRequestType() { return "CombatPathRequestStraightPath"; }
    static unsigned int GetClassType()
    {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType(GetRequestType());
        return uiclassType;
    }
};   // 0x8
