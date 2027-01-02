// CombatPathDestinationRef: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "AITimer.h"
#include "BSPointerHandle.h"
#include "combat/CombatObjectBase.h"
#include "combat/CombatPathDestination.h"
#include "combat/CombatPathDestinationLocation.h"

class Actor;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BGSWorldLocation;
class CombatPath;
class TESObjectREFR;

class CombatPathDestinationRef : public CombatPathDestinationLocation
{
public:
    CombatPathDestinationRef(TESObjectREFR *, float);
    CombatPathDestinationRef() {}
    void SetupRequest(CombatPath *);
    CombatPathDestination::UPDATE_RESULT Update(CombatPath *);
    static unsigned int GetClassType()
    {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatPathDestinationRef");
        return uiclassType;
    }
    void SaveGame(BGSSaveGameBuffer *) const;
    void LoadGame(BGSLoadGameBuffer *);
protected:
    virtual void CalculateRefLocation(const Actor &, TESObjectREFR &, BGSWorldLocation &);
    virtual bool UpdateRef(CombatPath *, TESObjectREFR &);

public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> hRef;   // 0x28
    AITimer UpdateRefTimer;   // 0x2c
};   // 0x38
