// CombatPathDestinationFollowActor: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "combat/CombatObjectBase.h"
#include "combat/CombatPathDestinationActor.h"

class Actor;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BGSWorldLocation;
class CombatPath;
class TESObjectREFR;

class CombatPathDestinationFollowActor : public CombatPathDestinationActor
{
public:
    CombatPathDestinationFollowActor(Actor *, float);
    CombatPathDestinationFollowActor() : fAimHeading(0.0f) {}
    static unsigned int GetClassType()
    {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatPathDestinationFollowActor");
        return uiclassType;
    }
    void SaveGame(BGSSaveGameBuffer *) const;
    void LoadGame(BGSLoadGameBuffer *);
protected:
    virtual void CalculateRefLocation(const Actor &, TESObjectREFR &, BGSWorldLocation &);
    virtual bool UpdateRef(CombatPath *, TESObjectREFR &);

public:
    float fAimHeading;   // 0x40
};   // 0x48
