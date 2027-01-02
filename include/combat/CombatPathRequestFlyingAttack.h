// CombatPathRequestFlyingAttack: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "BSPointerHandle.h"
#include "combat/CombatObjectBase.h"
#include "combat/PathingRequestFlyAction.h"
#include "CombatPathRequest.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class CombatPath;
class TESObjectREFR;

class CombatPathRequestFlyingAttack : public CombatPathRequestAdapter<PathingRequestFlyAction>
{
public:
    CombatPathRequestFlyingAttack(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>);
    CombatPathRequestFlyingAttack();
    void SetupRequest(CombatPath *);
    static const char *GetRequestType() { return "CombatPathRequestFlyingAttack"; }
    static unsigned int GetClassType()
    {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType(GetRequestType());
        return uiclassType;
    }
    void SaveGame(BGSSaveGameBuffer *) const;
    void LoadGame(BGSLoadGameBuffer *);

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> hTarget;   // 0x8
};   // 0x10
