// CombatFollowTargetPathController: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods, enumerations)
#pragma once
#include "f4_common.h"
#include "AITimer.h"
#include "BSPointerHandle.h"
#include "combat/CombatPathController.h"
#include "shared/CombatFlagsT.h"
#include "NiPointer.h"

class Actor;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class CombatAimController;
class CombatPath;

class CombatFollowTargetPathController : public CombatPathController
{
public:
    enum FLAGS
    {
        LEADER = 1,
        MATCHING_AIM,
        MATCHING_STANCE = 4,
    };

    CombatFollowTargetPathController(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float, CombatFlagsT<int>);
    CombatFollowTargetPathController();
    bool QFlag(int) const;
    bool QFlags(int) const;
    void SetFlag(int, bool);
    virtual void Start(CombatPath *);
    virtual void Update(CombatPath *);
    virtual void Shutdown(CombatPath *);
    virtual void SaveGame(BGSSaveGameBuffer *) const;
    virtual void LoadGame(BGSLoadGameBuffer *);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType();

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> hTarget;   // 0x18
    float fDistance;   // 0x1c
    AITimer UpdateTimer;   // 0x20
    NiPointer<CombatAimController> spAimController;   // 0x28
    CombatFlagsT<int> Flags;   // 0x30
};   // 0x38
