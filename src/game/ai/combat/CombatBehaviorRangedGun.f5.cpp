// Functions of game/ai/combat/CombatBehaviorRangedGun in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Actor.h"
#include "AITimer.h"
#include "AITimeStamp.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "NiPointer.h"
#include <math.h>
#include <float.h>

// @f4 0x14088f050
namespace ns_CombatBehaviorContextGun_GetDesiredGunState {
// The states a gun can be in.  // src: PC_PDB_2019 GUN_STATE (enumerator names not in the facts)
enum GUN_STATE
{
    GUN_STATE_0 = 0,
    GUN_STATE_1 = 1,
    GUN_STATE_2 = 2,
    GUN_STATE_3 = 3,
    GUN_STATE_4 = 4,
    GUN_STATE_5 = 5,
    GUN_STATE_6 = 6,
    GUN_STATE_7 = 7,
    GUN_STATE_8 = 8
};

// The weapon slot a weapon is equipped in.  // src: PC_PDB_2019 BGSEquipIndex
struct BGSEquipIndex
{
    unsigned int uiIndex;
};

class BGSAimModel;
class CombatProjectileAimController;
class TESObjectWEAP;
class TBO_InstanceData;

// A form together with its instance data.  // src: PC_PDB_2019 BGSObjectInstanceT<TESObjectWEAP>
template <class T>
struct BGSObjectInstanceT
{
    T* pObject;                       // 0x0
    TBO_InstanceData* pInstanceData;  // 0x8
};

// The table of objects that handles point at.  // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager
{
public:
    struct Entry
    {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
{
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// BSUntypedPointerHandle<21,5>::hNull
extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;

// Turns handles into objects.  // src: PC_PDB_2019 BSPointerHandleManagerInterface<Actor,HandleManager>, 0x140023870
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits)
    {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (static_cast<T*>(spSmartPointerOut)->m_uiRefCount >> 11) != iIndex)
        {
            spSmartPointerOut = nullptr;
        }
    }
    else
    {
        spSmartPointerOut = nullptr;
    }
    return static_cast<T*>(spSmartPointerOut) != nullptr;
}

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

// A cached actor pointer together with the handle to resolve when it is null.
struct CombatHandlePtrProxy
{
    Actor* pObject;            // 0x0
    ActorHandle hObject;       // 0x8

    CombatHandlePtrProxy(const NiPointer<Actor>& aspObject, ActorHandle ahObject)
        : pObject(aspObject)
    {
        hObject.iBits = (aspObject ? static_cast<const ActorHandle&>(BSUntypedPointerHandle_21_5_hNull) : ahObject).iBits;
    }
};

// Holds the resolved reference for the scope of the local.
struct CombatHandlePtr
{
    NiPointer<Actor> spObject;   // 0x0
    Actor* pObject;              // 0x8

    CombatHandlePtr(const CombatHandlePtrProxy& arProxy)
    {
        if (arProxy.hObject.iBits != 0)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
            pObject = spObject;
        }
        else
        {
            pObject = arProxy.pObject;
        }
    }
};

// The combat behaviour thread running on this thread; only two links of it are read here, by offset.
class CombatBehaviorThread;
extern "C" __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;


template <class T>
class CombatBehaviorContext
{
};

// src: PC_PDB_2019 CombatBehaviorContextGun (game/ai/combat/combatbehaviorrangedgun.h)
class CombatBehaviorContextGun : public CombatBehaviorContext<CombatBehaviorContextGun>
{
public:
    GUN_STATE GetDesiredGunState() const;

    AITimer TargetUpdateTimer;                                          // 0x00
    AITimer GunStateUpdateTimer;                                        // 0x08
    NiPointer<CombatProjectileAimController> spAimController;           // 0x10
    NiPointer<CombatProjectileAimController> spSuppressionAimController; // 0x18
    CombatProjectileAimController* pCurrentAimController;               // 0x20
    BGSObjectInstanceT<TESObjectWEAP> Weapon;                           // 0x28
    BGSEquipIndex EquipIndex;                                           // 0x38
};

// GetAngleDelta
float GetAngleDelta_float_float(float afAngle1, float afAngle2);
// Actor::GetLookAtHeading
float Actor_GetLookAtHeading(Actor* apActor);
// Actor::GetAimHeading
float Actor_GetAimHeading(Actor* apActor);
// Actor::GetActualAimHeading
float Actor_GetActualAimHeading(Actor* apActor);
// Actor::GetAimModel
BGSAimModel* Actor_GetAimModel(Actor* apActor, BGSEquipIndex aEquipIndex);
// CombatUtilities::CalculateDistanceSquared
float CombatUtilities_CalculateDistanceSquared_TESObjectREFR_TESObjectREFR(Actor* apActorA, Actor* apActorB);
// CombatPathUtilities::GetDesiredSpeed
int CombatPathUtilities_GetDesiredSpeed(Actor* apActor);

// Combat settings (float values) and constants.
extern float fCombatRangedGunReadyHeadingAngleMin_uValue_str;        // heading limit in degrees, gun states 1-3
extern float fCombatRangedGunReadyHeadingAngleMax_uValue_str;        // heading limit in degrees, other gun states
extern float fCombatRangedGunSightedLastSeenTime_uValue_str;        // longest time since the target was last seen
extern float fCombatRangedGunSightedDistanceMin_uValue_str;        // distance limit, gun states 6 and 8
extern float fCombatRangedGunSightedDistanceMax_uValue_str;        // distance limit, other gun states
extern const float DEG_1_CombatBehaviorRangedGun;  // DEG_1, one degree in radians
extern float AITimer_fTimer;        // the AI timer's current time

// src: PC_PDB_2019 0x14088f050
GUN_STATE CombatBehaviorContextGun::GetDesiredGunState() const
{
    GUN_STATE eState = GUN_STATE_3;

    const char* pController = *reinterpret_cast<char* const*>(*reinterpret_cast<char* const*>(
        reinterpret_cast<const char*>(CombatBehaviorController_pCurrentThread) + 0x158) + 0x68);
    CombatHandlePtr spattacker(CombatHandlePtrProxy(
        *reinterpret_cast<const NiPointer<Actor>*>(pController + 0x178),     // cached attacker
        *reinterpret_cast<const ActorHandle*>(pController + 0x68)));         // attacker handle

    Actor* pAttacker = spattacker.pObject;
    float fLookAtHeading = Actor_GetLookAtHeading(pAttacker);
    if (fLookAtHeading < FLT_MAX)
    {
        float fAngle;
        if (pAttacker->nGunState - 1 <= 2)
        {
            float fAimAngle = fabsf(GetAngleDelta_float_float(Actor_GetAimHeading(pAttacker), fLookAtHeading));
            float fActualAimAngle = fabsf(GetAngleDelta_float_float(Actor_GetActualAimHeading(pAttacker), fLookAtHeading));
            fAngle = fActualAimAngle + (fabsf(fLookAtHeading) - fabsf(fLookAtHeading)) < fAimAngle ? fActualAimAngle : fAimAngle;
        }
        else
        {
            fAngle = fabsf(GetAngleDelta_float_float(Actor_GetAimHeading(pAttacker), fLookAtHeading));
        }

        float fMaxAngle = (pAttacker->nGunState - 1 <= 2 ? fCombatRangedGunReadyHeadingAngleMin_uValue_str : fCombatRangedGunReadyHeadingAngleMax_uValue_str) * DEG_1_CombatBehaviorRangedGun;
        if (!(fAngle > fMaxAngle))
        {
            eState = GUN_STATE_5;
            pController = *reinterpret_cast<char* const*>(*reinterpret_cast<char* const*>(
                reinterpret_cast<const char*>(CombatBehaviorController_pCurrentThread) + 0x158) + 0x68);
            const char* pCombatState = *reinterpret_cast<char* const*>(pController + 0x48);
            AITimeStamp kTargetLastSeen = *reinterpret_cast<const AITimeStamp*>(pCombatState + 0x48);
            if (AITimer_fTimer - kTargetLastSeen.fTimeStamp < fCombatRangedGunSightedLastSeenTime_uValue_str)
            {
                const BGSAimModel* pAimModel = Actor_GetAimModel(pAttacker, EquipIndex);
                if (pAimModel != nullptr
                    && !(1.0f > *reinterpret_cast<const float*>(reinterpret_cast<const char*>(pAimModel) + 0x28)))
                {
                    pController = *reinterpret_cast<char* const*>(*reinterpret_cast<char* const*>(
                        reinterpret_cast<const char*>(CombatBehaviorController_pCurrentThread) + 0x158) + 0x68);
                    CombatHandlePtr sptarget(CombatHandlePtrProxy(
                        *reinterpret_cast<const NiPointer<Actor>*>(pController + 0x180),   // cached target
                        *reinterpret_cast<const ActorHandle*>(pController + 0x6c)));       // target handle

                    const bool bSighted = pAttacker->nGunState == 6 || pAttacker->nGunState == 8;
                    float fDistance = bSighted ? fCombatRangedGunSightedDistanceMin_uValue_str : fCombatRangedGunSightedDistanceMax_uValue_str;
                    if (CombatUtilities_CalculateDistanceSquared_TESObjectREFR_TESObjectREFR(pAttacker, sptarget.pObject) > fDistance * fDistance)
                        eState = CombatPathUtilities_GetDesiredSpeed(pAttacker) < 4 ? GUN_STATE_6 : GUN_STATE_5;
                }
            }
        }
    }

    return eState;
}
}   // namespace ns_CombatBehaviorContextGun_GetDesiredGunState
