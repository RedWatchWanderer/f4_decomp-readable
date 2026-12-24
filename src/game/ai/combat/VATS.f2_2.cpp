// Functions of game/ai/combat/VATS in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <immintrin.h>
#include "TESForm.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSimpleList.h"
#include <math.h>

// @f4 0x140fe6840
namespace ns_VATS_DoVATSRangedKillCamera {
extern const __m128 DirectX_g_XMInfinity;
struct NiPoint3A {
  __m128 value;
  float Distance(const NiPoint3A &other) const {
    __m128 d = _mm_sub_ps(value, other.value), prod = _mm_mul_ps(d, d);
    __m128 zx = _mm_shuffle_ps(prod, prod, 0x66);
    prod = _mm_add_ss(prod, zx);
    zx = _mm_shuffle_ps(zx, zx, 0x55);
    __m128 sum = _mm_add_ss(prod, zx);
    __m128 len = _mm_sqrt_ps(_mm_shuffle_ps(sum, sum, 0));
    __m128 inf = DirectX_g_XMInfinity;
    return _mm_cvtss_f32(_mm_and_ps(_mm_cmpneq_ps(inf, len), len));
  }
};
class TESObjectREFR {
public:
  char referenceState[0xd0];
  NiPoint3A position;
};
class TESRace {
public:
  char raceData[0x1ac];
  unsigned eSize;
};
class Actor : public TESObjectREFR {
public:
  char actorData[0x338];
  TESRace *pRace;
};
class TESObjectWEAP {
public:
  char weaponData[0x2cf];
  signed char eType;
};
class BGSEquipIndex {
public:
  unsigned index;
};
extern BGSEquipIndex BGSEquipIndex_INVALID;
extern float fVATSRangedLongDistance_uValue_str, fVATSRangedLowHealthPercent_uValue_str, fVATSRangedPercentSneakKill_uValue_str, fVATSRangedPercentTargetNoThreat_uValue_str,
    fVATSRangedTargetLowLevelMult_uValue_str, fVATSRangedPercentMin_uValue_str;
extern bool Actor_ShouldAttackKillActor(Actor *self, class Actor *apTarget);
extern unsigned short Actor_GetLevel(Actor const *self);
extern float Actor_GetHealthPercentage_void(Actor const *self);
extern bool BGSLocation_IsBoss(class TESObjectREFR const &arRef);
extern bool Actor_IsSneaking(Actor const *self);
extern int Actor_RequestDetectionLevel(Actor *self, class Actor *apTarget, int aePriority);
extern bool Actor_IsInCombatWithActor(Actor const *self, class Actor *apActor);
extern bool Actor_IsAttacking(Actor const *self, class BGSEquipIndex aEquipIndex);
extern float CombatFormulas_GetRandomBetween(float afMin, float afMax);
static inline bool Healthy(Actor *actor, float threshold) {
  return Actor_GetHealthPercentage_void(actor) * 100.f >= threshold;
}
class VATS {
protected:
  bool DoVATSRangedKillCamera(Actor *, Actor *, TESObjectWEAP *);
};
// src: PC_PDB_2019 0x140fe6840
bool VATS::DoVATSRangedKillCamera(Actor *apAttacker, Actor *apTarget,
                                  TESObjectWEAP *apWeapon) {
  if (!apAttacker || !apTarget)
    return false;
  float distance = apAttacker->position.Distance(apTarget->position);
  if (distance < fVATSRangedLongDistance_uValue_str && !Actor_ShouldAttackKillActor(apTarget, apAttacker) &&
      Actor_GetLevel(apAttacker) >= Actor_GetLevel(apTarget) &&
      Healthy(apAttacker, fVATSRangedLowHealthPercent_uValue_str) &&
      !(apTarget->pRace && apTarget->pRace->eSize >= 2 &&
        apTarget->pRace->eSize <= 3) &&
      !BGSLocation_IsBoss(*apTarget)) {
    int type = apWeapon ? apWeapon->eType : 0;
    bool sneak = Actor_IsSneaking(apAttacker) && type == 7 &&
                 Actor_RequestDetectionLevel(apTarget, apAttacker, 3) <= 0;
    bool attacking = Actor_IsInCombatWithActor(apTarget, apAttacker) &&
                     Actor_IsAttacking(apTarget, BGSEquipIndex_INVALID);
    float bonus = sneak ? fVATSRangedPercentSneakKill_uValue_str : (!attacking ? fVATSRangedPercentTargetNoThreat_uValue_str : 0.f);
    float multiplier = fVATSRangedTargetLowLevelMult_uValue_str;
    if (Actor_GetLevel(apTarget) < Actor_GetLevel(apAttacker) * multiplier)
      bonus += fVATSRangedPercentTargetNoThreat_uValue_str;
    float roll = CombatFormulas_GetRandomBetween(0.f, 100.f);
    float percent = distance / (fVATSRangedLongDistance_uValue_str * .01f);
    if (roll > (fVATSRangedPercentMin_uValue_str > percent ? fVATSRangedPercentMin_uValue_str : percent) - bonus)
      return false;
  }
  return true;
}
}   // namespace ns_VATS_DoVATSRangedKillCamera

// @f4 0x140feb2a0
namespace ns_IdentifyNearestCombatantFunctor_operator_call {
class HandleManager;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (adds one reference)
    void IncRefCount()
    {
        _InterlockedIncrement(&m_uiRefCount);
    }

    // src: reasoned name (drops one reference, as DecRefCount does on the engine's other counted classes;
    // the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

class TESObjectCELL;

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t unk68;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t unk80;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t unk98;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a 16-byte rotation and a 16-byte position)
    TESObjectCELL* parentCell;              // b8
    NiPoint3 angle;                         // c0
    float unkcc;                            // cc
    NiPoint3 location;                      // d0
};

// src: RTTI (Actor: its TESObjectREFR base is at 0; its own members are not used here)
class Actor : public TESObjectREFR
{
};

// src: PC_PDB_2019 (NiPointer<Actor>)
// Holds the pointer only: the reference a lookup adds is dropped by the caller.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator>: the heap block at 00, then the count at 10)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t auiIndex) const { return static_cast<T*>(data)[auiIndex]; }
};

// src: PC_PDB_2019 (CombatMember, 0x18 bytes; only the member's handle is used here)
class CombatMember
{
public:
    BSPointerHandle<Actor> hActor;              // 00
    uint32_t unk04;                             // 04
    uint64_t unk08;                             // 08
    uint64_t unk10;                             // 10
};

class CombatTarget;

// src: PC_PDB_2019 (CombatGroup; only the members up to MemberArray are used here)
class CombatGroup
{
public:
    uint32_t uiGroupID;                         // 00
    uint32_t uiGroupNum;                        // 04
    BSTArray<CombatTarget> TargetArray;         // 08
    BSTArray<CombatMember> MemberArray;         // 20
};

// src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        FER_STOP = 0,
        FER_CONTINUE = 1
    };
}

// src: reasoned name (the player character)
extern "C" Actor* pPlayer_2;

namespace
{
    // src: PC_PDB_2019 (`anonymous namespace'::IdentifyNearestCombatantFunctor)
    // src: reasoned layout (the nearest actor found so far, held counted, and its squared distance to the player)
    struct IdentifyNearestCombatantFunctor
    {
        BSContainer::ForEachResult operator()(CombatGroup* apGroup);

        Actor* pNearest;                        // 00
        float fNearestDistanceSq;               // 08
    };
}

// src: PC_PDB_2019 0x140feb2a0
BSContainer::ForEachResult IdentifyNearestCombatantFunctor::operator()(CombatGroup* apGroup)
{
    for (uint32_t i = 0; i < apGroup->MemberArray.GetSize(); ++i)
    {
        // Look the member up; members that no longer resolve are skipped.
        BSPointerHandle<Actor> hActor = apGroup->MemberArray[i].hActor;
        // Q14: the looked-up pointer lives in a block of its own; declared directly in the loop body, its
        // clearing moves after the handle copy.
        {
            NiPointer<Actor> spactor;
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActor, spactor);
            if (spactor)
            {
                // Squared distance from the player to this member.
                __m128 vDelta = _mm_sub_ps(_mm_load_ps(&pPlayer_2->location.x),
                                           _mm_load_ps(&spactor->location.x));
                // Q14: the difference is also kept as four floats; without that copy the frame shrinks and the
                // squaring is scheduled differently.
                __declspec(align(16)) float afDelta[4];
                _mm_store_ps(afDelta, vDelta);
                __m128 vDistanceSq = _mm_mul_ss(vDelta, vDelta);
                __m128 vY = _mm_shuffle_ps(vDelta, vDelta, 0x55);
                vDelta = _mm_shuffle_ps(vDelta, vDelta, 0xaa);
                vY = _mm_mul_ss(vY, vY);
                vDelta = _mm_mul_ss(vDelta, vDelta);
                vDistanceSq = _mm_add_ss(vDistanceSq, vY);
                vDistanceSq = _mm_add_ss(vDistanceSq, vDelta);

                // Keep the nearest member seen so far: hold the new one, drop the old one.
                if (_mm_cvtss_f32(vDistanceSq) < fNearestDistanceSq)
                {
                    // Q14: stored from the vector; a float local assigned here makes the old pointer load move
                    // ahead of this store.
                    _mm_store_ss(&fNearestDistanceSq, vDistanceSq);
                    Actor* pOld = pNearest;
                    if (pOld != spactor)
                    {
                        spactor->IncRefCount();
                        pNearest = spactor;
                        if (pOld)
                            pOld->DecRefCount();
                    }
                }

                // Drop the reference the lookup added.
                spactor->DecRefCount();
            }
        }
    }
    return BSContainer::FER_CONTINUE;
}
}   // namespace ns_IdentifyNearestCombatantFunctor_operator_call

// @f4 0x140fee850
namespace ns_VATSCameraContext_UpdateCurrentCameraAction {
// src: PC_PDB_2019 0x140fee850

enum ATTACK_STATE_ENUM {
    ATTACK_STATE_NONE = 0,
    ATTACK_STATE_SWING = 3
};

namespace ActionPoints {
    enum Action {
        kAction_None = 0
    };
}

extern bool ActionPoints_IsAttackAction(ActionPoints::Action aeAction);
extern bool ActionPoints_IsMeleeAttackAction(ActionPoints::Action aeAction);
extern bool bVATSCriticalDeathPlayback_uValue_str;
extern int32_t iVATSCameraHitDist_uValue_str;

struct __declspec(align(16)) NiPoint3A : public NiPoint3 {
    float w;

    NiPoint3A operator-(const NiPoint3A& arOther) const {
        NiPoint3A result;
        _mm_store_ps(&result.x, _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&arOther.x)));
        return result;
    }

    float Length() const {
        return sqrtf(x * x + y * y + z * z);
    }
};

struct BSHandleRefObject {
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount() {
        if (((_InterlockedExchangeAdd(&uiRefCount, -1) - 1) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    long uiRefCount;
};

class TESObjectREFR {
public:
    virtual void vf000(); virtual void vf008(); virtual void vf010(); virtual void vf018();
    virtual void vf020(); virtual void vf028(); virtual void vf030(); virtual void vf038();
    virtual void vf040(); virtual void vf048(); virtual void vf050(); virtual void vf058();
    virtual void vf060(); virtual void vf068(); virtual void vf070(); virtual void vf078();
    virtual void vf080(); virtual void vf088(); virtual void vf090(); virtual void vf098();
    virtual void vf0a0(); virtual void vf0a8(); virtual void vf0b0(); virtual void vf0b8();
    virtual void vf0c0(); virtual void vf0c8(); virtual void vf0d0(); virtual void vf0d8();
    virtual void vf0e0(); virtual void vf0e8(); virtual void vf0f0(); virtual void vf0f8();
    virtual void vf100(); virtual void vf108(); virtual void vf110(); virtual void vf118();
    virtual void vf120(); virtual void vf128(); virtual void vf130(); virtual void vf138();
    virtual void vf140(); virtual void vf148(); virtual void vf150(); virtual void vf158();
    virtual void vf160(); virtual void vf168(); virtual void vf170(); virtual void vf178();
    virtual void vf180(); virtual void vf188(); virtual void vf190(); virtual void vf198();
    virtual void vf1a0(); virtual void vf1a8(); virtual void vf1b0(); virtual void vf1b8();
    virtual void vf1c0(); virtual void vf1c8(); virtual void vf1d0(); virtual void vf1d8();
    virtual void vf1e0(); virtual void vf1e8(); virtual void vf1f0(); virtual void vf1f8();
    virtual void vf200(); virtual void vf208(); virtual void vf210(); virtual void vf218();
    virtual void vf220(); virtual void vf228(); virtual void vf230(); virtual void vf238();
    virtual void vf240(); virtual void vf248(); virtual void vf250(); virtual void vf258();
    virtual void vf260(); virtual void vf268(); virtual void vf270(); virtual void vf278();
    virtual void vf280(); virtual void vf288(); virtual void vf290(); virtual void vf298();
    virtual void vf2a0(); virtual void vf2a8(); virtual void vf2b0(); virtual void vf2b8();
    virtual void vf2c0(); virtual void vf2c8(); virtual void vf2d0(); virtual void vf2d8();
    virtual void vf2e0(); virtual void vf2e8(); virtual void vf2f0(); virtual void vf2f8();
    virtual void vf300(); virtual void vf308(); virtual void vf310(); virtual void vf318();
    virtual void vf320(); virtual void vf328(); virtual void vf330(); virtual void vf338();
    virtual void vf340(); virtual void vf348(); virtual void vf350(); virtual void vf358();
    virtual void vf360(); virtual void vf368(); virtual void vf370(); virtual void vf378();
    virtual void vf380(); virtual void vf388(); virtual void vf390(); virtual void vf398();
    virtual void vf3a0(); virtual void vf3a8(); virtual void vf3b0(); virtual void vf3b8();
    virtual void vf3c0(); virtual void vf3c8(); virtual void vf3d0(); virtual void vf3d8();
    virtual void vf3e0(); virtual void vf3e8(); virtual void vf3f0(); virtual void vf3f8();
    virtual void vf400(); virtual void vf408(); virtual void vf410(); virtual void vf418();
    virtual void vf420(); virtual void vf428(); virtual void vf430(); virtual void vf438();
    virtual void vf440(); virtual void vf448(); virtual void vf450(); virtual void vf458();
    virtual void vf460(); virtual void vf468(); virtual void vf470(); virtual void vf478();
    virtual void vf480(); virtual void vf488(); virtual void vf490(); virtual void vf498();
    virtual NiPoint3 GetBoundHalfExtents() const;
    virtual void vf4a8(); virtual void vf4b0(); virtual void vf4b8();
    virtual void vf4c0(); virtual void vf4c8(); virtual void vf4d0(); virtual void vf4d8();
    virtual void vf4e0(); virtual void vf4e8(); virtual void vf4f0(); virtual void vf4f8();
    virtual void vf500(); virtual void vf508(); virtual void vf510(); virtual void vf518();
    virtual void vf520(); virtual void vf528(); virtual void vf530(); virtual void vf538();
    virtual void vf540(); virtual void vf548(); virtual void vf550(); virtual void vf558();
    virtual void vf560(); virtual void vf568(); virtual void vf570(); virtual void vf578();
    virtual void vf580(); virtual void vf588(); virtual void vf590(); virtual void vf598();
    virtual void vf5a0(); virtual void vf5a8(); virtual void vf5b0(); virtual void vf5b8();
    virtual void vf5c0(); virtual void vf5c8(); virtual void vf5d0(); virtual void vf5d8();
    virtual void vf5e0(); virtual void vf5e8(); virtual void vf5f0(); virtual void vf5f8();
    virtual bool IsDead(bool abNotEssential) const;

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    BSHandleRefObject handleRef;
    uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48;
    uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68;
    uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    uint64_t unk90; uint64_t unk98; uint64_t unka0; uint64_t unka8;
    uint64_t unkb0; uint64_t unkb8; uint64_t unkc0; uint64_t unkc8;
    NiPoint3A position;
};

class Projectile : public TESObjectREFR {
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    void Release() {
        if (m_pObject) {
            m_pObject->handleRef.DecRefCount();
        }
    }

    T* m_pObject;
};

struct HandleEntry {
    uint32_t uiFlags;
    BSHandleRefObject* pObject;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

struct SmartPtr {
    SmartPtr() : m_pObject(0) {}
    void Release() {
        if (m_pObject) {
            m_pObject->handleRef.DecRefCount();
        }
    }
    void Assign(TESObjectREFR* apNew) {
        TESObjectREFR* old = m_pObject;
        if (old != apNew) {
            if (apNew) {
                _InterlockedIncrement(&apNew->handleRef.uiRefCount);
            }
            m_pObject = apNew;
            if (old) {
                old->handleRef.DecRefCount();
            }
        }
    }

    TESObjectREFR* m_pObject;
};

inline bool ResolveHandle(const unsigned int* apHandle, SmartPtr& arOut) {
    const unsigned int handle = *apHandle;
    if (handle == 0) {
        arOut.Assign(0);
        return false;
    }
    const unsigned int index = handle & 0x1fffff;
    const unsigned int age = handle & 0x3e00000;
    HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
    TESObjectREFR* obj = entry.pObject
        ? reinterpret_cast<TESObjectREFR*>(reinterpret_cast<char*>(entry.pObject) - 0x20)
        : 0;
    arOut.Assign(obj);
    if ((entry.uiFlags & 0x3e00000) == age && (entry.uiFlags & 0x4000000) != 0) {
        return arOut.m_pObject != 0;
    }
    arOut.Assign(0);
    return false;
}

class BGSCameraPath;
class ImageSpaceModifierInstanceForm;
class ImageSpaceModifierInstanceRB;

class BGSCameraShot {
public:
    enum CAM_ACTION {
        kAction_Shoot = 0,
        kAction_Fly = 1,
        kAction_Hit = 2
    };

    uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58;
    CAM_ACTION eAction;
};

class VATSCommand {
public:
    uint32_t uiRefCount;
    ActionPoints::Action eAction;
    unsigned int hTarget;
    int32_t eLimb;
    void* spAimAtObj;
    uint64_t unk18;
    uint64_t hitData[28];
    void* pMeleeImpactEffect;
    float fActionPointCost;
    float fMinActionTime;
    float fActionExecuteDelay;
    float fFakeShotFrequency;
    float fDamageMult;
    unsigned int uiLoadedAmmoCount;
    unsigned char ucFireShots;
    bool bStranger : 1;
    bool bParalyzingPalm : 1;
    bool bLeftHandCast : 1;
    bool bExecuteAction : 1;
    bool bActionExecuteSuccess : 1;
    bool bNextShotCausesCritical : 1;
    bool bSpendCriticalCharge : 1;
    bool bAttackChanceHit : 1;
    bool bShotFired : 1;
    bool bCriticalAttack : 1;
    bool bSyncedAnim : 1;
    bool bAttemptChain : 1;
    bool bAllowWarp : 1;
    bool bMeleeSneakAttack : 1;
};

class VATSCameraContext {
public:
    void UpdateCurrentCameraAction(
        const VATSCommand& arCommand,
        ATTACK_STATE_ENUM aeAttackerState,
        const NiPointer<Projectile>& aspFirstProjectile,
        const NiPointer<Projectile>& aspLastProjectile);

    BGSCameraPath* pForceCameraPath;
    BGSCameraPath* pCameraPath;
    BSSimpleList<BGSCameraShot*>* pCameraList;
    BGSCameraShot* pCamera;
    ImageSpaceModifierInstanceForm* pImagespaceMod;
    ImageSpaceModifierInstanceRB* pTransitionImagespaceMod;
    BGSCameraShot::CAM_ACTION eCameraAction;
    VATSCommand* spCameraCommand;
    VATSCommand* spPreviousCommand;
    float fCameraTimer;
    float fCameraMinTimer;
    float fDynamicCamCutTime;
    float fDynamicCamShotTimer;
    float fDynamicCamActionTime;
    float fDynamicCamIntroTime;
    float fDynamicCamOutroTime;
    float fNextHitFrameSec;
    bool bAdvanceCameraShot;
    bool bHasFollowCamera;
    bool bHasHitCamera;
    bool bDynamicCameraTimes;
    bool bCalculateHitFrame;
    bool bForce1stPerson;
    bool bCameraPathFinished;
    NiPoint3 DollyStartingPos;
    float fDollyStartTime;
    float fDollyPercentage;
    float fDollyTime;
    bool bDollyToNewPos;
    bool bPlayCameraZoomSounds;
};

void VATSCameraContext::UpdateCurrentCameraAction(
    const VATSCommand& arCommand,
    ATTACK_STATE_ENUM aeAttackerState,
    const NiPointer<Projectile>& aspFirstProjectile,
    const NiPointer<Projectile>& aspLastProjectile) {
    SmartPtr spref;
    ResolveHandle(&arCommand.hTarget, spref);

    if (ActionPoints_IsMeleeAttackAction(arCommand.eAction)) {
        if (eCameraAction == BGSCameraShot::kAction_Shoot) {
            if (aeAttackerState >= ATTACK_STATE_SWING || (spref.m_pObject && spref.m_pObject->IsDead(false))) {
                eCameraAction = BGSCameraShot::kAction_Hit;
            }
            if (eCameraAction == BGSCameraShot::kAction_Hit && fCameraMinTimer == 0.0f) {
                bAdvanceCameraShot = true;
            }
        }
    } else if (bVATSCriticalDeathPlayback_uValue_str && ActionPoints_IsAttackAction(arCommand.eAction) && arCommand.bShotFired && arCommand.ucFireShots == 0) {
        eCameraAction = BGSCameraShot::kAction_Hit;
    } else if (bDynamicCameraTimes) {
        if (aspFirstProjectile.m_pObject && bHasFollowCamera) {
            eCameraAction = BGSCameraShot::kAction_Fly;
        } else if (!arCommand.bShotFired) {
            eCameraAction = BGSCameraShot::kAction_Shoot;
        } else if (bHasHitCamera) {
            eCameraAction = BGSCameraShot::kAction_Hit;
        }
    } else {
        if (aspFirstProjectile.m_pObject && eCameraAction == BGSCameraShot::kAction_Shoot) {
            eCameraAction = BGSCameraShot::kAction_Fly;
        }
        if (!aspFirstProjectile.m_pObject && !aspLastProjectile.m_pObject) {
            if (eCameraAction == BGSCameraShot::kAction_Fly) {
                eCameraAction = BGSCameraShot::kAction_Hit;
            }
        } else if (!aspFirstProjectile.m_pObject) {
            eCameraAction = BGSCameraShot::kAction_Hit;
        } else if (aspLastProjectile.m_pObject && (!pCamera || pCamera->eAction == BGSCameraShot::kAction_Hit)) {
            eCameraAction = BGSCameraShot::kAction_Hit;
        } else if (spref.m_pObject) {
            int32_t hitDist1 = iVATSCameraHitDist_uValue_str;
            float dist1 = (spref.m_pObject->position - aspFirstProjectile.m_pObject->position).Length();
            if (dist1 < static_cast<float>(hitDist1) + spref.m_pObject->GetBoundHalfExtents().y) {
                eCameraAction = BGSCameraShot::kAction_Hit;
            } else if (aspLastProjectile.m_pObject) {
                int32_t hitDist2 = iVATSCameraHitDist_uValue_str;
                float dist2 = (spref.m_pObject->position - aspLastProjectile.m_pObject->position).Length();
                if (dist2 < static_cast<float>(hitDist2) + spref.m_pObject->GetBoundHalfExtents().y) {
                    eCameraAction = BGSCameraShot::kAction_Hit;
                }
            }
        }
    }

    spref.Release();
}
}   // namespace ns_VATSCameraContext_UpdateCurrentCameraAction
