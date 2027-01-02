// CombatCoverLocation: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods, enumerations)
#pragma once
#include "f4_common.h"
#include "BSPointerHandle.h"
#include "combat/CombatObject.h"
#include "shared/CombatFlagsT.h"
#include "enums/ACTOR_STANCE.h"
#include "enums/COVER_TYPE.h"
#include "NiPoint3.h"
#include "types/CombatCoverEdge.h"
#include "types/CombatCoverEdgeSegment.h"

class Actor;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class CombatCoverSearchData;
class CombatDebugText;
class NiPoint3;

class CombatCoverLocation : public CombatObject
{
public:
    enum FLAGS
    {
        CROUCH = 1,
        LEDGE,
        COVER_DIRECTION = 8,
        ON_EDGE = 0x10,
        VERY_LOW_COVER = 0x20,
        LOW_COVER = 0x40,
        HIGH_COVER = 0x80,
        CAN_CHANGE_STANCE = 0x100,
        DYNAMIC = 0x200,
        PARTIAL_COVER = 0x400,
        CAN_ATTACK = 0x800,
        RESERVED = 0x1000,
        ACTIVE = 0x2000,
        ALTERNATE_THREAT = 0x4000,
        INVALID = 0x8000,
    };

    CombatCoverLocation(const CombatCoverEdge &, const CombatCoverEdgeSegment &, const CombatCoverSearchData &, float);
    CombatCoverLocation();
    virtual ~CombatCoverLocation();
    bool QFlag(int) const;
    bool QFlags(int) const;
    void SetFlag(int, bool);
    const CombatCoverEdge &QCoverEdge() const;
    const CombatCoverEdgeSegment &QCoverEdgeSegment() const;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> QActor() const;
    const NiPoint3 &QCoverLocation() const;
    const NiPoint3 &QAttackLocation() const;
    const NiPoint3 &QCurrentCoverLocation() const;
    const NiPoint3 &QThreatLocation() const;
    NiPoint3 GetCoverEdgeLocation(float) const;
    float GetCoverEdgeOffset(const NiPoint3 &) const;
    unsigned int QCoverKey() const;
    float QCoverOffset() const;
    float QAttackOffset() const;
    ACTOR_STANCE QActorStance() const;
    bool QActive() const;
    bool HasCoverStance() const;
    bool QHasAttackLocation() const;
    bool QNarrowCover() const;
    bool QPartialCover() const;
    bool QPartialNarrowCover() const;
    bool QPartialExposedCover() const;
    COVER_TYPE QCoverType() const;
    unsigned char QMinHeight() const;
    unsigned char QMaxHeight() const;
    unsigned char GetCoverHeight() const;
    float GetCoverWorldHeight() const;
    float GetHeadingDelta(const NiPoint3 &) const;
    void Initialize(const CombatCoverSearchData &, const NiPoint3 &, const NiPoint3 &, float, ACTOR_STANCE);
    void SetCoverLocation(const NiPoint3 &, float);
    void SetAttackLocation(const NiPoint3 &, float);
    void SetCoverEdge(const CombatCoverEdge &);
    bool CheckValid() const;
    bool ReserveCoverLocation();
    void UnreserveCoverLocation();
    void DisplayDebugText(const CombatDebugText &) const;
    virtual void SaveGame(BGSSaveGameBuffer *) const;
    virtual void LoadGame(BGSLoadGameBuffer *);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType();

    CombatCoverEdge CoverEdge;   // 0x10
    CombatCoverEdgeSegment CoverEdgeSegment;   // 0x68
    NiPoint3 CoverLocation;   // 0x80
    NiPoint3 AttackLocation;   // 0x8c
    NiPoint3 ThreatLocation;   // 0x98
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> hActor;   // 0xa4
    ACTOR_STANCE eActorStance;   // 0xa8
    CombatFlagsT<int> Flags;   // 0xac
    float fCoverOffset;   // 0xb0
    float fAttackOffset;   // 0xb4
    unsigned char ucMinHeight;   // 0xb8
    unsigned char ucMaxHeight;   // 0xb9
};   // 0xc0
