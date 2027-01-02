#pragma once
#include "f4_common.h"
#include "shared/CombatPathDestinationRef.h"

// src: RTTI (CombatPathDestinationActor)
class Actor;
class BGSLoadGameBuffer;
class BGSWorldLocation;
class BGSSaveGameBuffer;
class CombatPath;
class TESObjectREFR;
class CombatPathDestinationActor : public CombatPathDestinationRef {
public:
    virtual void CalculateRefLocation(const Actor& arActor, TESObjectREFR& arRef, BGSWorldLocation& arLocation);
    uint32_t actorHandle;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void LoadGame(BGSLoadGameBuffer *);
    void CalculateActorLocation(Actor &, BGSWorldLocation &);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetupRequest(CombatPath *);
    static unsigned int GetClassType();
    void SaveGame(BGSSaveGameBuffer *) const;
};
