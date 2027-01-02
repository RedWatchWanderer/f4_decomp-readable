// CombatAreaReference: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "AITimer.h"
#include "BSPointerHandle.h"
#include "combat/CombatAreaShape.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class CombatController;
class TESForm;
class TESObjectREFR;
namespace CombatMathUtilities { class GenericShape; }

class CombatAreaReference : public CombatAreaShape
{
public:
    CombatAreaReference(CombatController *, TESForm *, const CombatMathUtilities::GenericShape &);
    CombatAreaReference();
    virtual void Update();
    virtual void SaveGame(BGSSaveGameBuffer *) const;
    virtual void LoadGame(BGSLoadGameBuffer *);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType();

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> hRef;   // 0xd8
    AITimer UpdateRefTimer;   // 0xdc
};   // 0xe8
