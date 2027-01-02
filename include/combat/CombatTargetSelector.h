// CombatTargetSelector: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods, enumerations)
#pragma once
#include "f4_common.h"
#include "BSPointerHandle.h"
#include "combat/CombatObject.h"
#include "shared/CombatFlagsT.h"

class Actor;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class CombatController;

class CombatTargetSelector : public CombatObject
{
public:
    enum FLAGS
    {
        ACTIVE = 1,
        DISABLED,
    };

    enum PRIORITY
    {
        NONE,
        LOW,
        MEDIUM,
        HIGH,
        PRIORITY_COUNT,
    };

    bool QFlag(int) const;
    bool QFlags(int) const;
    void SetFlag(int, bool);
    CombatTargetSelector(CombatController *, PRIORITY);
    CombatTargetSelector();
    virtual ~CombatTargetSelector();
    virtual void Update();
    virtual BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> SelectTarget() = 0;
    void Start();
    unsigned int QPriority() const;
    bool QActive() const;
    void Enable();
    void Disable();
    bool QEnabled() const;
    void SetCombatController(CombatController *);
    virtual void ClearCombatController();
    static bool IsValidTarget(Actor *, Actor *);
    virtual void SaveGame(BGSSaveGameBuffer *) const;
    virtual void LoadGame(BGSLoadGameBuffer *);
    virtual void FinishLoadGame(BGSLoadGameBuffer *);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType();

    CombatController *pCombatController;   // 0x10
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> hTarget;   // 0x18
    PRIORITY ePriority;   // 0x1c
    CombatFlagsT<int> Flags;   // 0x20
};   // 0x28
