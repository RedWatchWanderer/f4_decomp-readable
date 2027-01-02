#include "Actor.h"
#include "BSPointerHandle.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "TESObjectREFR.h"
#include "types/ActorCause.h"
#include "types/BGSEquipSlot.h"

extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContext() { etMemContextS = previous; }
};
class Projectile;
struct RefrMethods {
    void *formMethods[101];
    void (*setActorCause)(TESObjectREFR *, ActorCause *);
    ActorCause *(*GetActorCause)(const TESObjectREFR *);
    void *refrMethods[124];
    void (*handleExisting)(Projectile *);
};
// The primary table also carries the reference and projectile virtual methods.
static inline const RefrMethods &ReferenceMethods(const TESObjectREFR *ref) {
    return **reinterpret_cast<const RefrMethods *const *>(ref);
}
template <class T> class NiPointer {
  public:
    T *ptr;
    NiPointer() : ptr(0) {}
    NiPointer(const NiPointer &other) : ptr(other.ptr) {
        if (ptr)
            ptr->BSHandleRefObject::IncRefCount();
    }
    ~NiPointer() {
        if (ptr)
            ptr->BSHandleRefObject::DecRefCount();
    }
    NiPointer &operator=(const NiPointer &other) { return *this = other.ptr; }
    NiPointer &operator=(T *object) {
        if (ptr != object) {
            T *previous = ptr;
            ptr = object;
            if (ptr)
                ptr->BSHandleRefObject::IncRefCount();
            if (previous)
                previous->BSHandleRefObject::DecRefCount();
        }
        return *this;
    }
    operator T *() const { return ptr; }
    T *operator->() const { return ptr; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
typedef BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>> ProjectileHandle;
extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;
extern RefHandle BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(TESObjectREFR *apPtr);
extern ProjectileHandle BSPointerHandleManagerInterface_Projectile_HandleManager_CreateHandle(Projectile *apPtr);
class BGSExplosion;
class EffectSetting {
  public:
    char effectData[0xe8];
    BGSExplosion *pExplosion;
};
struct BGSProjectile {
    char form[0xc0];
    unsigned Data_iFlags;
    char data[0x24];
    BGSExplosion *Data_pExplosionType;
    char data2[0x58];
    unsigned char Data_ucTracerFrequency;
    int GetType() const { return Data_iFlags & 0x7f0000; }
    bool TestFlag(unsigned bit) const { return ((Data_iFlags >> bit) & 1) != 0; }
};
class TBO_InstanceData {
  public:
    virtual void *Destroy(unsigned flags);
    long refCount;
    void DecRef() {
        long remaining = _InterlockedDecrement(&refCount);
        if (remaining == 0)
            Destroy(1);
    }
};
struct WeaponInstanceData : TBO_InstanceData {
    char data[0xec];
    float minPowerPerShot;
    char data2[0x10];
    unsigned flags;
    bool TestFlag(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
};
class TESObjectWEAP {
  public:
    typedef WeaponInstanceData InstanceData;
    char form[0x294];
    float minPowerPerShot;
    char data[0x10];
    unsigned flags;
    char data2[0x23];
    unsigned char type;
    bool TestFlag(const WeaponInstanceData *apData, unsigned bit) const {
        if (apData)
            return apData->TestFlag(bit);
        return ((flags >> bit) & 1) != 0;
    }
};
extern bool TESObjectWEAP_IsVariablePowerWeapon(const TESObjectWEAP *self, const TESObjectWEAP::InstanceData *apData);
struct BGSObjectInstance;
// The copy and initialization calls receive the embedded instance as their destination.
extern BGSObjectInstance *BGSObjectInstance_ctor(BGSObjectInstance *self, const BGSObjectInstance &other);
extern BGSObjectInstance *BGSObjectInstance_ctor_TESForm(BGSObjectInstance *self, void *apForm, void *apData);
struct BGSObjectInstance {
    TESObjectWEAP *pObject;
    WeaponInstanceData *spInstanceData;
    BGSObjectInstance(const BGSObjectInstance &other) { BGSObjectInstance_ctor(this, other); }
    BGSObjectInstance(void *apForm, void *apData) { BGSObjectInstance_ctor_TESForm(this, apForm, apData); }
    ~BGSObjectInstance() {
        if (spInstanceData)
            spInstanceData->DecRef();
    }
};
struct EquippedItemData {
    virtual ~EquippedItemData();
    virtual void DeleteThis();
    long m_uiRefCount;
    void DecRef() {
        if (_InterlockedDecrement(&m_uiRefCount) == 0)
            DeleteThis();
    }
};
class BGSEquipIndex {
  public:
    unsigned uiIndex;
};
struct BGSEquipIndexDefault : BGSEquipIndex {
    BGSEquipIndexDefault() { uiIndex = ~0u; }
};
class EquippedWeapon {
  public:
    BGSObjectInstance Item;
    BGSEquipSlot* pEquipSlot;
    BGSEquipIndexDefault EquipIndex;
    EquippedItemData *spData;
    EquippedWeapon() : Item(0, 0), pEquipSlot(0), spData(0) {}
    ~EquippedWeapon() {
        if (spData)
            spData->DecRef();
    }
};
class CombatController;
class TESObjectCELL;
class MagicItem;
class TESAmmo;
class ProjectileLaunchData {
  public:
    char origin[0x18];
    BGSProjectile *pProjectileBase;
    TESObjectREFR *pShooter;
    CombatController *pShooterCombatController;
    BGSObjectInstance FromWeapon;
    TESAmmo* pFromAmmo;
    BGSEquipIndex EquipIndex;
    char angles[0xc];
    TESObjectREFR *pHomingTarget;
    TESObjectCELL *pParentCell;
    MagicItem *pSpell;
    char casting[0x10];
    int iArea;
    float fPower;
    float fScale;
    char launchOptions[8];
    bool bAlwaysHit;
    bool bNoDamageOutsideCombat;
    bool bAutoAim;
    bool bUseOrigin;
    bool bDeferInitialization;
    bool bTracer;
    bool bForceConeOfFire;
    bool bIntentionalMiss;
    bool bAllow3D;
    bool bPenetrates;
    bool bIgnoreNearCollisions;
};
class Projectile : public TESObjectREFR {
  public:
    char refrData[0x9c];
    RefHandle hDesiredTarget;
    char soundHandles[0x10];
    BGSExplosion *pExplosion;
    MagicItem *pSpell;
    int eCastingSource;
    EffectSetting *pAVEffect;
    char visualEffects[0x38];
    float fPower;
    float fSpeedMult;
    float fRange;
    float fAge;
    char damageAndSource[0x34];
    float fScale;
    unsigned __int64 uiFlags;
    void SetFlag(unsigned __int64 aFlag, bool abSet) {
        if (abSet)
            uiFlags |= aFlag;
        else
            uiFlags &= ~aFlag;
    }
    void HandleExisting() { ReferenceMethods(this).handleExisting(this); }
    struct Manager;
    class FindMatchingProjectileFunctor {};
    static ProjectileHandle Launch(const ProjectileLaunchData &arData);
};
struct Projectile::Manager {
    NiPointer<Projectile> Find(const ProjectileLaunchData &arData,
                                        const Projectile::FindMatchingProjectileFunctor &arFunctor);
};
extern Projectile::Manager *BSTSingletonSDMBase_pinstanceS_Projectile;
extern TESObjectREFR *TESObjectREFR_pPlayerRefr;
class PlayerControls;
extern PlayerControls *BSTSingletonSDMBase_pinstanceS_PlayerControls;
extern void *TESObjectREFR_operator_new(unsigned __int64 blocksize);
// The expiration call takes the existing object directly, without a base adjustment.
extern void FlameProjectile_ResetExpirationTimer(Projectile *self);
// These constructors receive allocated storage and return the base pointer used by the handle.
extern Projectile *BeamProjectile_ctor(void *self, const ProjectileLaunchData &);
extern Projectile *GrenadeProjectile_ctor(void *self, const ProjectileLaunchData &);
extern Projectile *ArrowProjectile_ctor_ProjectileLaunchData(void *self, const ProjectileLaunchData &);
extern Projectile *MissileProjectile_ctor_ProjectileLaunchData(void *self, const ProjectileLaunchData &);
extern Projectile *FlameProjectile_ctor_ProjectileLaunchData(void *self, const ProjectileLaunchData &);
extern Projectile *BarrierProjectile_ctor(void *self, const ProjectileLaunchData &, int);
extern Projectile *ConeProjectile_ctor(void *self, const ProjectileLaunchData &);
extern unsigned char AIProcess_GetTracerCounter(const AIProcess *self);
extern void AIProcess_SetTracerCounter(AIProcess *self, unsigned char aucCounter);
extern float BSRandom_Float0To1();
extern void *operator_new(unsigned __int64 aSize);
// The constructor returns the newly allocated object to the caller.
extern ActorCause *ActorCause_ctor_Actor(void *self, Actor *apActor);
class BGSDefaultObjectManager {
  public:
    char form[0x50];
    TESForm *playerFaction;
};
extern BGSDefaultObjectManager &BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
extern void TESObjectREFR_SetOwner(TESObjectREFR *self, TESForm *apOwner);
extern bool AIProcess_GetEquippedWeapon(const AIProcess *self, BGSEquipIndex aEquipIndex,
                          EquippedWeapon &arWeapon);
extern float CombatFormulas_CalcWeaponPower(const EquippedWeapon &arEquippedWeapon, const Actor &arFiringActor,
                           bool abPreviousPower);
extern void PlayerControls_ResetRightAttackHeldSeconds(PlayerControls *self);
extern void CombatController_FiredProjectile(CombatController *self, Projectile *apProjectile);
extern void TESObjectCELL_AddReference_TESObjectCELL_Reference(TESObjectCELL *self, TESObjectREFR *apRef, bool abOnTop);
extern bool Actor_GetIsDualCasting(const Actor *self);
extern unsigned int AIProcess_GetCurrentAmmoCount(const AIProcess *self, BGSEquipIndex aEquipIndex);
extern void Projectile_Initialize(Projectile *self);
static __forceinline Actor *AsActor(TESObjectREFR *apRef) {
    return apRef->cFormType == ACHR_ID ? static_cast<Actor *>(apRef) : 0;
}
static __forceinline RefHandle GetHandle(TESObjectREFR *apRef) {
    if (apRef && !(apRef->BSHandleRefObject::GetRefCount() & 0x3ff)) {
        RefHandle invalid;
        invalid.iBits = BSUntypedPointerHandle_21_5_hNull.iBits;
        return invalid;
    }
    return BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(apRef);
}
static __forceinline ProjectileHandle GetHandle(Projectile *apRef) {
    if (apRef && !(apRef->BSHandleRefObject::GetRefCount() & 0x3ff)) {
        ProjectileHandle invalid;
        invalid.iBits = BSUntypedPointerHandle_21_5_hNull.iBits;
        return invalid;
    }
    return BSPointerHandleManagerInterface_Projectile_HandleManager_CreateHandle(apRef);
}
// src: PC_PDB_2019 0x140fca260
ProjectileHandle Projectile::Launch(const ProjectileLaunchData &arData) {
    MemoryContext context(0x6a);
    NiPointer<Projectile> spProjectile;
    bool binitialize = true;
    FindMatchingProjectileFunctor functor;
    if (arData.pProjectileBase) {
        switch (arData.pProjectileBase->GetType()) {
        case 0x10000:
            if (arData.FromWeapon.pObject && arData.FromWeapon.pObject->type == 7) {
                void *storage = TESObjectREFR_operator_new(0x2d0);
                spProjectile = storage ? ArrowProjectile_ctor_ProjectileLaunchData(storage, arData) : 0;
            } else {
                void *storage = TESObjectREFR_operator_new(0x2c0);
                spProjectile = storage ? MissileProjectile_ctor_ProjectileLaunchData(storage, arData) : 0;
            }
            break;
        case 0x20000: {
            void *storage = TESObjectREFR_operator_new(0x280);
            spProjectile = storage ? GrenadeProjectile_ctor(storage, arData) : 0;
            break;
        }
        case 0x40000: {
            if (arData.pProjectileBase->TestFlag(12)) {
                spProjectile = BSTSingletonSDMBase_pinstanceS_Projectile->Find(arData, functor);
                if (spProjectile) {
                    spProjectile->fAge = 0.0f;
                    spProjectile->HandleExisting();
                    binitialize = false;
                    break;
                }
            }
            void *storage = TESObjectREFR_operator_new(0x380);
            Projectile *beam = storage ? BeamProjectile_ctor(storage, arData) : 0;
            if (spProjectile.ptr != beam) {
                Projectile *previous = spProjectile.ptr;
                if (beam)
                    beam->BSHandleRefObject::IncRefCount();
                spProjectile.ptr = beam;
                if (previous)
                    previous->BSHandleRefObject::DecRefCount();
            }
            break;
        }
        case 0x80000: {
            spProjectile = BSTSingletonSDMBase_pinstanceS_Projectile->Find(arData, functor);
            if (spProjectile) {
                FlameProjectile_ResetExpirationTimer(spProjectile);
                binitialize = false;
            } else {
                void *storage = TESObjectREFR_operator_new(0x280);
                spProjectile = storage ? FlameProjectile_ctor_ProjectileLaunchData(storage, arData) : 0;
            }
            break;
        }
        case 0x100000: {
            void *storage = MemoryManager::Instance().Allocate(0x2b0, 0x10, true);
            spProjectile = storage ? ConeProjectile_ctor(storage, arData) : 0;
            break;
        }
        case 0x200000: {
            void *storage = TESObjectREFR_operator_new(0x290);
            spProjectile = storage ? BarrierProjectile_ctor(storage, arData, arData.iArea) : 0;
            break;
        }
        case 0x400000: {
            void *storage = TESObjectREFR_operator_new(0x2d0);
            spProjectile = storage ? ArrowProjectile_ctor_ProjectileLaunchData(storage, arData) : 0;
            break;
        }
        }
    }
    if (spProjectile) {
        spProjectile->SetFlag(2, !arData.bAllow3D);
        spProjectile->SetFlag(0x200000000, arData.bNoDamageOutsideCombat);
        spProjectile->SetFlag(0x400000000, arData.bIntentionalMiss);
        spProjectile->SetFlag(0x4000000000, arData.bPenetrates);
        spProjectile->SetFlag(0x20000000000, arData.bIgnoreNearCollisions);
        bool player = arData.pShooter && arData.pShooter == TESObjectREFR_pPlayerRefr;
        if (arData.pShooter && player)
            spProjectile->SetFlag(0x200000, arData.bAutoAim);
        Actor *pshooterActor = arData.pShooter ? AsActor(arData.pShooter) : 0;
        AIProcess *pshooterProcess = pshooterActor ? pshooterActor->pCurrentProcess : 0;
        if (arData.bTracer) {
            spProjectile->uiFlags |= 0x10;
        } else if (pshooterProcess) {
            unsigned char frequency = arData.pProjectileBase->Data_ucTracerFrequency;
            unsigned char counter = AIProcess_GetTracerCounter(pshooterProcess) + 1;
            spProjectile->SetFlag(0x10, frequency && counter >= frequency);
            if (frequency)
                AIProcess_SetTracerCounter(pshooterProcess, counter % frequency);
            else
                AIProcess_SetTracerCounter(pshooterProcess, 0);
        } else if (arData.pProjectileBase) {
            unsigned char frequency = arData.pProjectileBase->Data_ucTracerFrequency;
            if (frequency)
                spProjectile->SetFlag(0x10, BSRandom_Float0To1() <= 1.0f / frequency);
        }
        if (arData.pHomingTarget)
            spProjectile->hDesiredTarget = ::GetHandle(arData.pHomingTarget);
        if (binitialize) {
            Actor *pactor = 0;
            if (arData.pShooter) {
                pactor = AsActor(arData.pShooter);
                ActorCause *cause =
                    ReferenceMethods(arData.pShooter).GetActorCause(arData.pShooter);
                if (!cause && pactor) {
                    void *storage = operator_new(0x18);
                    cause = storage ? ActorCause_ctor_Actor(storage, pactor) : 0;
                }
                if (cause)
                    ReferenceMethods(spProjectile).setActorCause(spProjectile, cause);
            }
            if (player) {
                TESForm *owner = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance().playerFaction;
                if (owner)
                    TESObjectREFR_SetOwner(spProjectile, owner);
            }
            if (pshooterProcess) {
                BGSObjectInstance weapon(arData.FromWeapon);
                if (weapon.pObject && weapon.pObject->type >= 7 && weapon.pObject->type <= 9 &&
                    TESObjectWEAP_IsVariablePowerWeapon(weapon.pObject, weapon.spInstanceData)) {
                    EquippedWeapon equippedWeap;
                    float power = AIProcess_GetEquippedWeapon(pshooterProcess, arData.EquipIndex, equippedWeap)
                                      ? CombatFormulas_CalcWeaponPower(equippedWeap, *pactor, true)
                                      : 1.0f;
                    float minPower = weapon.spInstanceData ? weapon.spInstanceData->minPowerPerShot
                                                         : weapon.pObject->minPowerPerShot;
                    if (power > 1.0f)
                        power = 1.0f;
                    else if (power < minPower)
                        power = minPower;
                    spProjectile->fPower = power * spProjectile->fPower;
                    if (player)
                        PlayerControls_ResetRightAttackHeldSeconds(BSTSingletonSDMBase_pinstanceS_PlayerControls);
                }
            }
            if (arData.pShooterCombatController)
                CombatController_FiredProjectile(arData.pShooterCombatController, spProjectile);
            if (arData.bAlwaysHit)
                spProjectile->uiFlags |= 0x1000;
            TESObjectCELL_AddReference_TESObjectCELL_Reference(arData.pParentCell, spProjectile, false);
            spProjectile->fScale = arData.fScale;
            if (arData.pSpell) {
                spProjectile->fPower *= arData.fPower;
                if (pactor)
                    spProjectile->SetFlag(0x10000000, Actor_GetIsDualCasting(pactor));
            }
            if (spProjectile->pAVEffect && arData.iArea > 0)
                spProjectile->pExplosion = spProjectile->pAVEffect->pExplosion;
            else
                spProjectile->pExplosion = arData.pProjectileBase->Data_pExplosionType;
            if (pactor) {
                const TESObjectWEAP *weapon = arData.FromWeapon.pObject;
                if (weapon && (weapon->type == 7 || weapon->type == 9) &&
                    weapon->TestFlag(arData.FromWeapon.spInstanceData, 3) && pactor->pCurrentProcess)
                    spProjectile->fPower *= static_cast<float>(
                        AIProcess_GetCurrentAmmoCount(pactor->pCurrentProcess, arData.EquipIndex));
            }
            if (!arData.bDeferInitialization)
                Projectile_Initialize(spProjectile);
        }
    }
    return ::GetHandle(spProjectile.ptr);
}
