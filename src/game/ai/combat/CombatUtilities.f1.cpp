// Functions of game/ai/combat/CombatUtilities in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include <xmmintrin.h>
#include "types/CombatUtilities.h"

// @f4 0x1410b1800  game/ai/combat/CombatUtilities.cpp:791
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
// Line of sight between two references: each side aims from its head when it is an actor and
// from the centre of its bounding box otherwise, offset from the caller's start points.
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS


enum ACTOR_LOS_LOCATION
{
    ACTOR_LOS_LOCATION_HEAD = 2
};

enum
{
    kFormType_Actor = 0x41
};

class LOSActor : public Actor
{
public:
};
__forceinline NiPoint3 GetLOSOffset(TESObjectREFR* apRef)
{
    LOSActor* pRef = static_cast<LOSActor*>(apRef);
    LOSActor* pActor = pRef->cFormType == kFormType_Actor ? pRef : 0;
    NiPoint3 aimPoint;
    if (pActor)
        aimPoint = pActor->CalculateLOSLocation(ACTOR_LOS_LOCATION_HEAD);
    else
    {
        __declspec(align(16)) NiPoint3A center((pRef->GetBoundMax() + pRef->GetBoundMin()) * 0.5f);
        aimPoint = NiPoint3A(_mm_add_ps(pRef->data.Location, center));
    }
    return aimPoint - pRef->data.Location;
}


__forceinline NiPoint3 GetLOSLocation(TESObjectREFR* apRef, const NiPoint3& arLocation)
{
    NiPoint3 location = (apRef ? GetLOSOffset(apRef) : NiPoint3::ZERO) + arLocation;
    return location;
}
__forceinline NiPoint3 GetLOSLocation2(TESObjectREFR* apRef, const NiPoint3& arLocation)
{
    NiPoint3 location = arLocation + (apRef ? GetLOSOffset(apRef) : NiPoint3::ZERO);
    return location;
}


void CombatUtilities_CheckLOS_part(float afX, float afY, float afZ, int aiLayer);
float CombatUtilities_CheckLOS_part_2(int aiIndex);

// @f4-second-body 0x1410b1af0
bool CombatUtilities::CalculateExactLOS(Actor* apAttacker, TESObjectREFR* apTarget, const NiPoint3& arAttackerLocation, const NiPoint3& arTargetLocation, int aiCollisionLayer)
{
    float fTotal = 0.0f;

    for (int i0 = 0; i0 < aiCollisionLayer; ++i0)
    {
        fTotal += CombatUtilities_CheckLOS_part_2(i0 + 0) * arAttackerLocation.x;
        CombatUtilities_CheckLOS_part(arAttackerLocation.x + fTotal, arAttackerLocation.y * 1.0f, arAttackerLocation.z, i0);
        if (fTotal > arTargetLocation.z)
        {
            CombatUtilities_CheckLOS_part(arTargetLocation.x, arTargetLocation.y - fTotal, arTargetLocation.z, 0);
            break;
        }
    }
    for (int i1 = 0; i1 < aiCollisionLayer; ++i1)
    {
        fTotal += CombatUtilities_CheckLOS_part_2(i1 + 1) * arAttackerLocation.x;
        CombatUtilities_CheckLOS_part(arAttackerLocation.x + fTotal, arAttackerLocation.y * 2.0f, arAttackerLocation.z, i1);
        if (fTotal > arTargetLocation.z)
        {
            CombatUtilities_CheckLOS_part(arTargetLocation.x, arTargetLocation.y - fTotal, arTargetLocation.z, 1);
            break;
        }
    }
    for (int i2 = 0; i2 < aiCollisionLayer; ++i2)
    {
        fTotal += CombatUtilities_CheckLOS_part_2(i2 + 2) * arAttackerLocation.x;
        CombatUtilities_CheckLOS_part(arAttackerLocation.x + fTotal, arAttackerLocation.y * 3.0f, arAttackerLocation.z, i2);
        if (fTotal > arTargetLocation.z)
        {
            CombatUtilities_CheckLOS_part(arTargetLocation.x, arTargetLocation.y - fTotal, arTargetLocation.z, 2);
            break;
        }
    }
    for (int i3 = 0; i3 < aiCollisionLayer; ++i3)
    {
        fTotal += CombatUtilities_CheckLOS_part_2(i3 + 3) * arAttackerLocation.x;
        CombatUtilities_CheckLOS_part(arAttackerLocation.x + fTotal, arAttackerLocation.y * 4.0f, arAttackerLocation.z, i3);
        if (fTotal > arTargetLocation.z)
        {
            CombatUtilities_CheckLOS_part(arTargetLocation.x, arTargetLocation.y - fTotal, arTargetLocation.z, 3);
            break;
        }
    }
    for (int i4 = 0; i4 < aiCollisionLayer; ++i4)
    {
        fTotal += CombatUtilities_CheckLOS_part_2(i4 + 4) * arAttackerLocation.x;
        CombatUtilities_CheckLOS_part(arAttackerLocation.x + fTotal, arAttackerLocation.y * 5.0f, arAttackerLocation.z, i4);
        if (fTotal > arTargetLocation.z)
        {
            CombatUtilities_CheckLOS_part(arTargetLocation.x, arTargetLocation.y - fTotal, arTargetLocation.z, 4);
            break;
        }
    }
    for (int i5 = 0; i5 < aiCollisionLayer; ++i5)
    {
        fTotal += CombatUtilities_CheckLOS_part_2(i5 + 5) * arAttackerLocation.x;
        CombatUtilities_CheckLOS_part(arAttackerLocation.x + fTotal, arAttackerLocation.y * 6.0f, arAttackerLocation.z, i5);
        if (fTotal > arTargetLocation.z)
        {
            CombatUtilities_CheckLOS_part(arTargetLocation.x, arTargetLocation.y - fTotal, arTargetLocation.z, 5);
            break;
        }
    }
    for (int i6 = 0; i6 < aiCollisionLayer; ++i6)
    {
        fTotal += CombatUtilities_CheckLOS_part_2(i6 + 6) * arAttackerLocation.x;
        CombatUtilities_CheckLOS_part(arAttackerLocation.x + fTotal, arAttackerLocation.y * 7.0f, arAttackerLocation.z, i6);
        if (fTotal > arTargetLocation.z)
        {
            CombatUtilities_CheckLOS_part(arTargetLocation.x, arTargetLocation.y - fTotal, arTargetLocation.z, 6);
            break;
        }
    }
    for (int i7 = 0; i7 < aiCollisionLayer; ++i7)
    {
        fTotal += CombatUtilities_CheckLOS_part_2(i7 + 7) * arAttackerLocation.x;
        CombatUtilities_CheckLOS_part(arAttackerLocation.x + fTotal, arAttackerLocation.y * 8.0f, arAttackerLocation.z, i7);
        if (fTotal > arTargetLocation.z)
        {
            CombatUtilities_CheckLOS_part(arTargetLocation.x, arTargetLocation.y - fTotal, arTargetLocation.z, 7);
            break;
        }
    }
    return fTotal > arAttackerLocation.y;
}

// src: PC_PDB_2019 0x1410b1800
bool CombatUtilities::CalculateLOS(Actor* apAttacker, TESObjectREFR* apTarget, const NiPoint3& arAttackerLocation, const NiPoint3& arTargetLocation, int aiCollisionLayer)
{

    NiPoint3 attackerLOSLocation = GetLOSLocation(apAttacker, arAttackerLocation);
    NiPoint3 targetLOSLocation = GetLOSLocation2(apTarget, arTargetLocation);
    return CalculateExactLOS(apAttacker, apTarget, attackerLOSLocation, targetLOSLocation, aiCollisionLayer);
}
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
