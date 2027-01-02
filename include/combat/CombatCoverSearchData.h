// CombatCoverSearchData: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods, enumerations)
#pragma once
#include "f4_common.h"
#include "BSPointerHandle.h"
#include "BSTArray_inst.h"
#include "combat/CombatRange.h"
#include "shared/CombatFlagsT.h"
#include "enums/ACTOR_STANCE.h"
#include "enums/COVER_TYPE.h"
#include "NiPoint3.h"
#include "NiPointer.h"

class Actor;
class ActorStance;
class BGSEquipIndex;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class CombatAimController;
class CombatController;
class CombatCoverData;
class CombatCoverEdgeSegment;
class NiPoint3;

class CombatCoverSearchData
{
public:
    enum FLAGS
    {
        ATTACK = 1,
        HIDE,
        PEEK = 4,
        DISABLE_ENTER_COVER = 0x100,
        FIND_MULTIPLE_RESVERATIONS = 0x200,
        STAND = 0x800,
        CAN_ENTER_COVER = 0x10000,
        TARGET_UNKNOWN = 0x20000,
        ALTERNATE_THREAT = 0x40000,
        DEBUG = -2147483648,
    };

    bool QFlag(int) const;
    bool QFlags(int) const;
    void SetFlag(int, bool);
    CombatCoverSearchData(CombatController *, CombatFlagsT<int>, const CombatRange &, const CombatRange &);
    CombatCoverSearchData();
    ~CombatCoverSearchData();
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> QActor() const;
    float QActorRadius() const;
    float QActorWidth() const;
    float QActorAttackOffset(COVER_TYPE) const;
    float QActorSpeed() const;
    const CombatRange &QOptimalRange() const;
    const CombatRange &QMaximumRange() const;
    const NiPoint3 QActorLocation() const;
    const NiPoint3 &QThreatLocation() const;
    const NiPoint3 &QThreatAimLocation() const;
    const BSTArray<NiPoint3, BSTArrayHeapAllocator> &QSecondaryThreatArray() const;
    bool QCanCrouch() const;
    unsigned char QMinCoverHeight() const;
    unsigned char QVeryLowCoverHeight() const;
    unsigned char QLowCoverHeight() const;
    unsigned char QLowNarrowCoverHeight() const;
    unsigned char QMidCoverHeight() const;
    unsigned char QHighCoverHeight() const;
    unsigned char QCrouchCoverHeight() const;
    unsigned char QStandCoverHeight() const;
    unsigned char GetCoverHeight(COVER_TYPE) const;
    const NiPointer<CombatAimController> &QAimController() const;
    COVER_TYPE GetCoverType(unsigned char, float) const;
    ACTOR_STANCE GetActorStance(const CombatCoverEdgeSegment &, float) const;
    float GetEdgeOffset(const CombatCoverEdgeSegment &, unsigned int) const;
    static float GetCoverOffset(const CombatCoverEdgeSegment &, unsigned int, float, float, float);
    float GetAttackOffset(const Actor &, ACTOR_STANCE, const BGSEquipIndex &) const;
    bool CheckUseEdges(const CombatCoverData &) const;
    bool CheckUseEdgeMiddle(const CombatCoverData &) const;
    bool CheckUseCoverType(COVER_TYPE) const;
    bool CheckCrouch(const CombatCoverData &) const;
    bool CheckRange(const NiPoint3 &, float) const;
    bool CheckSecondaryThreatDistance(const NiPoint3 &, float) const;
    bool ShouldCheckAim() const;
    bool CheckAim(const ActorStance &, float, const NiPoint3 &) const;
    void ClearAimController();
    void SetThreatLocation(const NiPoint3 &);
    void SaveGame(BGSSaveGameBuffer *) const;
    void LoadGame(BGSLoadGameBuffer *);

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> hActor;   // 0x0
    CombatFlagsT<int> Flags;   // 0x4
    CombatRange OptimalRange;   // 0x8
    CombatRange MaximumRange;   // 0x10
    float fActorRadius;   // 0x18
    float fActorHighAttackOffset;   // 0x1c
    float fActorLowAttackOffset;   // 0x20
    float fActorSpeed;   // 0x24
    unsigned char ucActorMinCoverHeight;   // 0x28
    unsigned char ucActorVeryLowCoverHeight;   // 0x29
    unsigned char ucActorLowCoverHeight;   // 0x2a
    unsigned char ucActorLowNarrowCoverHeight;   // 0x2b
    unsigned char ucActorMidCoverHeight;   // 0x2c
    unsigned char ucActorHighCoverHeight;   // 0x2d
    unsigned char ucActorStandCoverHeight;   // 0x2e
    unsigned char ucActorCrouchCoverHeight;   // 0x2f
    NiPoint3 ActorLocation;   // 0x30
    NiPoint3 ThreatLocation;   // 0x3c
    NiPoint3 ThreatAimLocation;   // 0x48
    BSTArray<NiPoint3, BSTArrayHeapAllocator> SecondaryThreatArray;   // 0x58
    NiPointer<CombatAimController> spAimController;   // 0x70
};   // 0x78
