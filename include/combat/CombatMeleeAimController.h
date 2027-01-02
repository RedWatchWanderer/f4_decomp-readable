// CombatMeleeAimController: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "combat/CombatAimController.h"
#include "combat/CombatTrackTargetAimController.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class CombatController;
class NiPoint3;

class CombatMeleeAimController : public CombatTrackTargetAimController
{
public:
    CombatMeleeAimController(CombatController *, CombatAimController::PRIORITY, float, float);
    CombatMeleeAimController();
    virtual void Update();
    virtual bool CheckAim(const NiPoint3 &);
    virtual bool CheckAim(const NiPoint3 &, const NiPoint3 &);
    virtual CombatMeleeAimController *Clone() const;
    virtual void SaveGame(BGSSaveGameBuffer *) const;
    virtual void LoadGame(BGSLoadGameBuffer *);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType();

    float fMinDistance;   // 0x48
};   // 0x50
