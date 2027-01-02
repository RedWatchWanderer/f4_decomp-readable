// CombatPositionTracker: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "BSPointerHandle.h"
#include "combat/CombatObject.h"

class Actor;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class CombatController;
class CombatMovementEvent;
class CombatPathStateChangeEvent;

class CombatPositionTracker : public CombatObject
{
public:
    CombatPositionTracker(CombatController *);
    CombatPositionTracker();
    virtual ~CombatPositionTracker();
    void ProcessEvent(const CombatMovementEvent &);
    void ProcessEvent(const CombatPathStateChangeEvent &);
    virtual void SaveGame(BGSSaveGameBuffer *) const;
    virtual void LoadGame(BGSLoadGameBuffer *);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType();

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> hActor;   // 0x10
};   // 0x18
