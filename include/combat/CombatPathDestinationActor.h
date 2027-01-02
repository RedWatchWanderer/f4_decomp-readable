// CombatPathDestinationActor: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "combat/CombatObjectBase.h"
#include "combat/CombatPathDestinationRef.h"

class Actor;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BGSWorldLocation;
class CombatPath;
class TESObjectREFR;

class CombatPathDestinationActor : public CombatPathDestinationRef
{
public:
    CombatPathDestinationActor(Actor *, float);
    CombatPathDestinationActor() : fHeight(0.0f) {}
    void SetupRequest(CombatPath *);
    static unsigned int GetClassType()
    {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatPathDestinationActor");
        return uiclassType;
    }
    void SaveGame(BGSSaveGameBuffer *) const;
    void LoadGame(BGSLoadGameBuffer *);
protected:
    virtual void CalculateRefLocation(const Actor &, TESObjectREFR &, BGSWorldLocation &);
    void CalculateActorLocation(Actor &, BGSWorldLocation &);

public:
    float fHeight;   // 0x38
};   // 0x40
