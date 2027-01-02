// CombatTrackTargetAimController: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "combat/CombatAimController.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class CombatController;

class CombatTrackTargetAimController : public CombatAimController
{
public:
    CombatTrackTargetAimController(CombatController *, CombatAimController::PRIORITY, float, bool);
    CombatTrackTargetAimController();
    virtual void Update();
    virtual CombatTrackTargetAimController *Clone() const;
    virtual void SaveGame(BGSSaveGameBuffer *) const;
    virtual void LoadGame(BGSLoadGameBuffer *);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType();

    float fMaxDistance;   // 0x40
    bool bTrackLastSeen;   // 0x44
};   // 0x48
