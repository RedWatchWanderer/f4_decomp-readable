// CombatPathRequestLanding: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "BSPointerHandle.h"
#include "combat/CombatObjectBase.h"
#include "combat/PathingRequestFlyLand.h"
#include "CombatPathRequest.h"
#include "enums/LANDING_TYPE.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class CombatPath;
class TESObjectREFR;

class CombatPathRequestLanding : public CombatPathRequestAdapter<PathingRequestFlyLand>
{
public:
    CombatPathRequestLanding(TESObjectREFR *, float, LANDING_TYPE, float);
    CombatPathRequestLanding();
    void SetupRequest(CombatPath *);
    static const char *GetRequestType() { return "CombatPathRequestLanding"; }
    static unsigned int GetClassType()
    {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType(GetRequestType());
        return uiclassType;
    }
    void SaveGame(BGSSaveGameBuffer *) const;
    void LoadGame(BGSLoadGameBuffer *);

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> hLandingRef;   // 0x8
    float fHeading;   // 0xc
    LANDING_TYPE eLandingType;   // 0x10
    float fSearchRadius;   // 0x14
};   // 0x18
