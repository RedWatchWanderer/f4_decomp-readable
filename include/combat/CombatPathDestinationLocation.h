// CombatPathDestinationLocation: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "combat/CombatObjectBase.h"
#include "combat/CombatPath.h"
#include "combat/CombatPathDestination.h"
#include "types/BGSWorldLocation.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;

class CombatPathDestinationLocation : public CombatPathDestination
{
public:
    CombatPathDestinationLocation(const BGSWorldLocation &, float);
    CombatPathDestinationLocation() : fRadius(CombatPath::DEFAULT_RADIUS) {}
    void SetupRequest(CombatPath *) const;
    void SetLocation(const BGSWorldLocation &);
    static unsigned int GetClassType()
    {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatPathDestinationLocation");
        return uiclassType;
    }
    void SaveGame(BGSSaveGameBuffer *) const;
    void LoadGame(BGSLoadGameBuffer *);

    BGSWorldLocation Destination;   // 0x0
    float fRadius;   // 0x18
};   // 0x20
