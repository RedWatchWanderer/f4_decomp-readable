// CombatPathRequestOrbit: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "combat/CombatObjectBase.h"
#include "combat/PathingRequestFlyOrbit.h"
#include "CombatPathRequest.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class CombatPath;

class CombatPathRequestOrbit : public CombatPathRequestAdapter<PathingRequestFlyOrbit>
{
public:
    CombatPathRequestOrbit(float);
    CombatPathRequestOrbit();
    void SetupRequest(CombatPath *);
    static const char *GetRequestType() { return "CombatPathRequestOrbit"; }
    static unsigned int GetClassType()
    {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType(GetRequestType());
        return uiclassType;
    }
    void SaveGame(BGSSaveGameBuffer *) const;
    void LoadGame(BGSLoadGameBuffer *);

    float fOrbitRadius;   // 0x8
};   // 0x10
