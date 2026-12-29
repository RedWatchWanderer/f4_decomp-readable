// CombatCoverSearchData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "shared/CombatRange.h"

class ActorStance;
class BGSSaveGameBuffer;
class CombatAimController;
class CombatCoverData;
class CombatCoverEdgeSegment;
class NiPoint3;

class CombatCoverSearchData
{
public:
    bool QFlag(int) const;
    float QActorRadius() const;
    float QActorWidth() const;
    float QActorAttackOffset(int) const;
    unsigned char GetCoverHeight(int) const;
    int GetCoverType(unsigned char, float) const;
    int GetActorStance(const CombatCoverEdgeSegment &, float) const;
    float GetEdgeOffset(const CombatCoverEdgeSegment &, unsigned int) const;
    static float GetCoverOffset(const CombatCoverEdgeSegment &, unsigned int, float, float, float);
    bool CheckUseEdges(const CombatCoverData &) const;
    bool CheckUseEdgeMiddle(const CombatCoverData &) const;
    bool CheckUseCoverType(int) const;
    bool CheckRange(const NiPoint3 &, float) const;
    bool CheckSecondaryThreatDistance(const NiPoint3 &, float) const;
    bool CheckAim(const ActorStance &, float, const NiPoint3 &) const;
    void SaveGame(BGSSaveGameBuffer *) const;

    __declspec(align(4)) uint8_t hActor[0x4];   // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >, 0x0
    __declspec(align(4)) uint8_t Flags[0x4];   // CombatFlagsT<int>, 0x4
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
    BSTArray<NiPoint3,BSTArrayHeapAllocator> SecondaryThreatArray;   // 0x58
    NiPointer<CombatAimController> spAimController;   // 0x70
};   // 0x78
