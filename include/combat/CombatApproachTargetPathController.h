// CombatApproachTargetPathController: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods, enumerations)
#pragma once
#include "f4_common.h"
#include "AITimer.h"
#include "BSPointerHandle.h"
#include "combat/CombatPath.h"
#include "combat/CombatPathController.h"
#include "shared/CombatFlagsT.h"

class Actor;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;

class CombatApproachTargetPathController : public CombatPathController
{
public:
    enum FLAGS
    {
        SLOWDOWN = 1,
        CHECK_LOS,
    };

    CombatApproachTargetPathController(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, float, float, CombatPath::SPEED, CombatFlagsT<int>);
    CombatApproachTargetPathController();
    virtual void Update(CombatPath *);
    bool QFlag(int) const;
    bool QFlags(int) const;
    void SetFlag(int, bool);
    virtual void SaveGame(BGSSaveGameBuffer *) const;
    virtual void LoadGame(BGSLoadGameBuffer *);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType();

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> hTarget;   // 0x18
    float fInnerRadius;   // 0x1c
    float fOuterRadius;   // 0x20
    float fPathingDistance;   // 0x24
    CombatPath::SPEED eSpeed;   // 0x28
    AITimer UpdateTimer;   // 0x2c
    CombatFlagsT<int> Flags;   // 0x34
};   // 0x38
