// CombatSuppressiveFireBehavior: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods, enumerations)
#pragma once
#include "f4_common.h"
#include "AITimer.h"
#include "BSPointerHandle.h"
#include "combat/CombatSharedObject.h"
#include "shared/CombatFlagsT.h"
#include "NiPoint3.h"

class Actor;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class NiPoint3;

class CombatSuppressiveFireBehavior : public CombatSharedObject
{
public:
    enum FLAGS
    {
        IMMEDIATE = 1,
        ORDERED,
        REQUESTED = 4,
        STARTED = 8,
        SUPPRESSING = 0x10,
        START = 0x20000000,
        CONTINUE = 0x40000000,
        CHECK_AVAILABLE = -2147483648,
    };

    enum TYPE
    {
        NONE,
        ADVANCE,
        FLANK,
        FALLBACK,
        TAKE_COVER,
        TYPE_COUNT,
    };

    bool QFlag(int) const;
    bool QFlags(int) const;
    void SetFlag(int, bool);
    CombatSuppressiveFireBehavior(Actor *, Actor *, const NiPoint3 &, TYPE, CombatFlagsT<int>);
    CombatSuppressiveFireBehavior();
    virtual ~CombatSuppressiveFireBehavior();
    bool QValid() const;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> QSuppressor() const;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> QRequester() const;
    unsigned int QRequesterCount() const;
    const NiPoint3 &QThreatLocation() const;
    void ClearSuppressor();
    bool CheckReady() const;
    void StartedSuppression();
    bool QUseDialogue() const;
    bool QSelfSuppression() const;
    TYPE QType() const;
    virtual void SaveGame(BGSSaveGameBuffer *) const;
    virtual void LoadGame(BGSLoadGameBuffer *);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType();

    NiPoint3 ThreatLocation;   // 0x10
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> hSuppressor;   // 0x1c
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> hRequester;   // 0x20
    AITimer WaitTimer;   // 0x24
    TYPE eType;   // 0x2c
    CombatFlagsT<int> Flags;   // 0x30
};   // 0x38
