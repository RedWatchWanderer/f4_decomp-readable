// Functions of game/ai/Actor_Combat in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSUntypedPointerHandle_21_5.h"
#include <intrin.h>

// @f4 0x140e05a30
#pragma push_macro("SLOT")
#pragma push_macro("SLOTS10")
namespace ns_Actor_CombatHit {
class Actor;
class PlayerCharacter;
class Projectile;
class EnchantmentItem;
class AlchemyItem;

#define SLOT(n) virtual void unresolved_vfunc_##n();
#define SLOTS10(n) SLOT(n##0) SLOT(n##1) SLOT(n##2) SLOT(n##3) SLOT(n##4) SLOT(n##5) SLOT(n##6) SLOT(n##7) SLOT(n##8) SLOT(n##9)

class TESBoundObject : public TESForm {};
class MagicItem : public TESBoundObject {};
class AlchemyItem : public MagicItem {};
class EnchantmentItem : public MagicItem {};

template <class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
    T *begin() { if (!size) return 0; else return static_cast<T *>(this->data); }
    T *end() { return size ? static_cast<T *>(this->data) + size : 0; }
};

class BGSEquipIndex {
public:
    unsigned int uiIndex;
};

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    volatile long iRefCount;
};

template <class T> struct BSTSmartPointerIntrusiveRefCount {
    static void Release(T *apPtr);
};
template <class T, template <class> class R> class BSTSmartPointer;

template <> class BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> {
public:
    ~BSTSmartPointer()
    {
        TBO_InstanceData *p = pPtr;
        if (p && !_InterlockedDecrement(&p->iRefCount))
            delete p;
    }
    TBO_InstanceData *pPtr;
};

class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm *apObject, TBO_InstanceData *apInstanceData);
    BGSObjectInstance &operator=(const BGSObjectInstance &arCopy);
    TESForm *pObject;
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;
};

template <class T> class BGSObjectInstanceT : public BGSObjectInstance {};

class TESObjectWEAP : public TESBoundObject {
public:
    class InstanceData : public TBO_InstanceData {
    public:
        virtual void GetKeywordData();
        virtual void DeleteKeywordData();
        virtual void CreateKeywordData();
        virtual void GetBlockBashData();
        virtual void DeleteBlockBashData();
        virtual void CreateBlockBashData();
        virtual BSTArray<EnchantmentItem *, BSTArrayHeapAllocator> *GetEnchantmentArray() const;
    };
    char pad020[0x2cf - 0x20];
    char eType;
};

class TESEnchantableForm {
public:
    virtual ~TESEnchantableForm();
    EnchantmentItem *pFormEnchanting;
};

class TESRace : public TESForm {
public:
    char pad020[0x5f8 - 0x20];
    TESObjectWEAP *pUnarmedWeapon;
};

template <class T> class NiPointer {
public:
    NiPointer() : pObject(0) {}
    void Set(T *apObject)
    {
        T *pOld = pObject;
        if (pOld != apObject) {
            if (apObject)
                apObject->IncRefCount();
            pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
    }
    ~NiPointer()
    {
        if (pObject)
            pObject->DecRefCount();
    }
    T *pObject;
};

template <class T, class H> class BSPointerHandle : public H {
public:
    BSPointerHandle(const BSPointerHandle &arCopy) { this->iBits = arCopy.iBits; }
};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

struct HandleEntry {
    unsigned int uiState;
    BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

class HandleManager;
template <class T, class M> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &arHandle,
                                NiPointer<T> &arSmartPointerOut)
    {
        if (arHandle.iBits) {
            unsigned int uiindex = arHandle.iBits & 0x1fffff;
            unsigned int uiage = arHandle.iBits & 0x3e00000;
            HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiindex];
            arSmartPointerOut.Set(static_cast<T *>(entry.pObject));
            if (!(entry.uiState & 0x4000000) || (entry.uiState & 0x3e00000) != uiage ||
                (arSmartPointerOut.pObject->m_uiRefCount >> 11) != uiindex) {
                arSmartPointerOut.Set(0);
                arHandle.iBits = 0;
            }
        } else
            arSmartPointerOut.Set(0);
        return arSmartPointerOut.pObject != 0;
    }
};

class BGSInventoryList {
public:
    void ProcessWeaponStrikeMagic(TESBoundObject *apWeapon, EnchantmentItem *&arpEnchantmentOUT,
                                  AlchemyItem *&arpPoisonOUT);
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    SLOTS10(8) SLOTS10(9) SLOTS10(10) SLOTS10(11)
    SLOT(74) SLOT(75) SLOT(76) SLOT(77) SLOT(78) SLOT(79)
    SLOT(120) SLOT(121) SLOT(122) SLOT(123) SLOT(124) SLOT(125)
    virtual bool IsChild() const;
    SLOT(127) SLOT(128) SLOT(129) SLOTS10(13) SLOT(140) SLOT(141) SLOT(142) SLOT(143) SLOT(144)
    virtual TESRace *GetVisualsRace() const;

    void QuickRelease(MagicItem *apSpell, TESObjectREFR *apTarget, TESBoundObject *apSource);
    ObjectRefHandle GetHandle();
    bool IsDisabled() const { return ((iFormFlags >> 11) & 1) != 0; }
    bool IsDeleted() const { return ((iFormFlags >> 5) & 1) != 0; }

    char pad030[0xf8 - 0x30];
    BGSInventoryList *pInventoryList;
    char pad100[0x10];
};

class CombatGroup {
public:
    bool IsTarget(Actor *apActor) const;
};

class CombatController {
public:
    bool IsActoraCombatTarget(Actor *apActor) const;
};

class AIProcess;

class Actor : public TESObjectREFR {
public:
    SLOT(146) SLOT(147) SLOT(148) SLOT(149) SLOTS10(15) SLOTS10(16) SLOTS10(17) SLOTS10(18)
    SLOTS10(19) SLOTS10(20) SLOTS10(21) SLOTS10(22) SLOTS10(23) SLOT(240) SLOT(241)
    virtual CombatGroup *GetCombatGroup() const;

    bool GetGhost() const;
    bool IsInActiveCombat() const;
    bool QIgnoresHitEvents() const { return ((uiFlags >> 14) & 1) != 0; }
    bool DoDamage(float afHealthDamage, Actor *apSource);
    template <class T, int TYPE> BGSObjectInstanceT<T> GetCurrentItem(BGSEquipIndex aEquipIndex) const;
    __forceinline bool IsTargetOfCombatGroup(Actor *apActor) const
    {
        CombatGroup *pGroup = GetCombatGroup();
        return pGroup && pGroup->IsTarget(apActor);
    }

protected:
    void CombatHit(Actor *apTarget, BGSEquipIndex aEquipIndex, Projectile *apProjectile);

public:
    char magicTarget[0x20];
    unsigned int nMoveMode : 14;
    unsigned int nFlyState : 3;
    unsigned int nLifeState : 4;
    unsigned int nKnockState : 4;
    unsigned int nMeleeAttackState : 3;
    char pad134[0x300 - 0x134];
    AIProcess *pCurrentProcess;
    char pad308[0x20];
    CombatController *pCombatController;
    char pad330[0x43c - 0x330];
    unsigned int uiFlags;
};

template <class T> inline T Max(T aA, T aB) { return aA > aB ? aA : aB; }

class PlayerCharacter : public Actor {
public:
    void SetVATSCriticalCharge(float afCharge);
    void AddActorToPlayerCombatList(Actor *apActor);
    char pad440[0xd48 - 0x440];
    float fVATSCriticalCharge;
};

class Projectile : public TESObjectREFR {
public:
    char pad110[0x260 - 0x110];
    unsigned __int64 uiFlags;
    bool QNoDamage() const { return ((uiFlags >> 17) & 1) != 0; }
    bool QOnlyDamagesInCombat() const { return ((uiFlags >> 33) & 1) != 0; }
};

class VATSCommand {
public:
    char pad000[0x60];
    ActorHandle hAggressor;
    ActorHandle hTarget;
};

template <> class BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> {
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { BSTSmartPointerIntrusiveRefCount<VATSCommand>::Release(pPtr); }
    VATSCommand *operator->() const { return pPtr; }
    VATSCommand *pPtr;
};

class VATS {
public:
    bool GetCurrentAction(BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> &arspCommand) const;
    char pad000[0x40];
    int eMode;
};

class __declspec(align(16)) HitData {
public:
    HitData();
    ~HitData();
    void InitializeHitData(Actor *apAggressor, Actor *apTarget, Projectile *apProjectile);
    void InitializeHitData(Actor *apAggressor, Actor *apTarget,
                           const BGSObjectInstanceT<TESObjectWEAP> &arWeapon, BGSEquipIndex aEquipIndex,
                           bool abMeleeAttack);
    void SetAllDamageToZero();
    bool QRicochet() const { return ((uiFlags >> 19) & 1) != 0; }
    char pad000[0x90];
    float fHealthDamage;
    char pad094[0x28];
    float fReflectedDamage;
    float fCriticalDamageMult;
    unsigned int uiFlags;
    char pad0c8[0x18];

protected:
    void SetVATSCommand(const BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> &arspVATSCommand);
    friend class Actor;
};

class BGSEntryPoint {
public:
    enum ENTRY_POINT {
        APPLY_COMBAT_HIT_SPELL = 0x33,
        APPLY_BASHING_SPELL = 0x34,
        MOD_VATS_CRITICAL_CHARGE_ON_RICOCHET = 0x59
    };
    static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor *apActor, ...);
};

struct HitImpactEvent {
    HitData *pHitData;
};
struct ImpactManagerBase {
    virtual ~ImpactManagerBase();
};
struct HitImpactEventSink {
    virtual ~HitImpactEventSink();
    virtual int ProcessEvent(const HitImpactEvent &arEvent, void *apSource);
};
class BGSImpactManager : public ImpactManagerBase, public HitImpactEventSink {};

class TaskQueueInterface {
public:
    void QueueActorHitMe(Actor *__restrict apTarget, const HitData &arHitData);
};

namespace RicochetHit {
void NotifyOfRicochetHit();
}

class BGSSynchronizedAnimationManager {
public:
    bool IsReferenceInSynchronizedScene(ObjectRefHandle ahRef) const;
};

class TESImageSpaceModifier;
class NiAVObject;
class ImageSpaceModifierInstanceForm {
public:
    static ImageSpaceModifierInstanceForm *Trigger(TESImageSpaceModifier *apMod, float afStrength,
                                                   NiAVObject *apTarget);
    char pad000[0x24];
    unsigned int uiFlags;
};

struct CastEnchantmentClosure {
    Actor *pThis;
    BGSEquipIndex &rEquipIndex;
    Actor *&rpTarget;
    BGSObjectInstanceT<TESObjectWEAP> &rCurrentWeapon;
};
extern int lambda_bfc5a609_operator_call(CastEnchantmentClosure *apClosure, EnchantmentItem *apEnch);

extern TESObjectWEAP *pDefaultUnarmedWeapon_2;
extern VATS *BSTSingletonSDMBase_pinstanceS_57;
extern Actor *TESObjectREFR_pPlayerRefr;
extern PlayerCharacter *pPlayer_2;
extern BGSImpactManager *BSTSingletonSDMBase_pinstanceS_79;
extern TaskQueueInterface *TaskQueueInterface_pInstance;
extern BGSSynchronizedAnimationManager *BSTSingletonSDMBase_pinstanceS_73;
extern TESImageSpaceModifier *CombatGunButtImageSpaceModifier_DO_pForm;
extern float fVATSCriticalChargeLimit_uValue_str;
extern float real_3f800000;

// src: PC_PDB_2019 0x140e05a30
void Actor::CombatHit(Actor *apTarget, BGSEquipIndex aEquipIndex, Projectile *apProjectile)
{
    if (!apTarget || apTarget->GetGhost() || apTarget->IsDisabled() || apTarget->IsDeleted() || !pCurrentProcess)
        return;

    BGSObjectInstanceT<TESObjectWEAP> currentWeapon = GetCurrentItem<TESObjectWEAP, 43>(aEquipIndex);
    if (!currentWeapon.pObject) {
        TESRace *pRace = GetVisualsRace();
        TESObjectWEAP *pUnarmed = pRace->pUnarmedWeapon ? pRace->pUnarmedWeapon : pDefaultUnarmedWeapon_2;
        BGSObjectInstance unarmedInstance(pUnarmed, 0);
        static_cast<BGSObjectInstance &>(currentWeapon) = unarmedInstance;
    }

    HitData hitData;
    {
        BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> spcommand;
        if (BSTSingletonSDMBase_pinstanceS_57->eMode == 1 && BSTSingletonSDMBase_pinstanceS_57->GetCurrentAction(spcommand)) {
            NiPointer<Actor> spvatsAggressor;
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(spcommand->hAggressor,
                                                                                  spvatsAggressor);
            NiPointer<Actor> spvatsTarget;
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(spcommand->hTarget,
                                                                                  spvatsTarget);
            if (spvatsAggressor.pObject && spvatsTarget.pObject && spvatsAggressor.pObject == this &&
                spvatsTarget.pObject == apTarget)
                hitData.SetVATSCommand(spcommand);
        }
    }

    if (apProjectile) {
        hitData.InitializeHitData(this, apTarget, apProjectile);
        if (apProjectile->QNoDamage() || (apProjectile->QOnlyDamagesInCombat() && !IsInActiveCombat()))
            hitData.SetAllDamageToZero();
    } else {
        hitData.InitializeHitData(this, apTarget, currentWeapon, aEquipIndex, true);
    }

    if (this == TESObjectREFR_pPlayerRefr && hitData.QRicochet() && !apTarget->IsChild() &&
        hitData.fHealthDamage > 0.0f) {
        float mult = 0.0f;
        BGSObjectInstance targetInstance(apTarget, 0);
        BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::MOD_VATS_CRITICAL_CHARGE_ON_RICOCHET, pPlayer_2,
                                        &targetInstance, &mult);
        if (mult != 0.0f) {
            PlayerCharacter *pPlayer = pPlayer_2;
            pPlayer->SetVATSCriticalCharge(Max(mult * fVATSCriticalChargeLimit_uValue_str, pPlayer->fVATSCriticalCharge));
        }
        RicochetHit::NotifyOfRicochetHit();
    }

    if (!QIgnoresHitEvents()) {
        HitImpactEvent impactEvent = {&hitData};
        BSTSingletonSDMBase_pinstanceS_79->ProcessEvent(impactEvent, 0);
    }

    if (this == TESObjectREFR_pPlayerRefr || !IsInActiveCombat() ||
        (pCombatController && pCombatController->IsActoraCombatTarget(apTarget))) {
        TaskQueueInterface_pInstance->QueueActorHitMe(apTarget, hitData);
        if (hitData.fReflectedDamage > 0.0f)
            DoDamage(hitData.fReflectedDamage, apTarget);
        if (this == TESObjectREFR_pPlayerRefr && apTarget->IsTargetOfCombatGroup(pPlayer_2))
            pPlayer_2->AddActorToPlayerCombatList(apTarget);

        {
            MagicItem *pspell = 0;
            BGSObjectInstance targetInstance(apTarget, 0);
            if (nMeleeAttackState == 6)
                BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::APPLY_BASHING_SPELL, this, &targetInstance, &pspell);
            else
                BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::APPLY_COMBAT_HIT_SPELL, this, &currentWeapon,
                                                &targetInstance, &pspell);
            if (pspell)
                QuickRelease(pspell, apTarget, static_cast<TESBoundObject *>(currentWeapon.pObject));
        }

        if (currentWeapon.pObject && !apProjectile) {
            if (static_cast<TESObjectWEAP *>(currentWeapon.pObject)->eType != 9) {
                CastEnchantmentClosure castenchfunc = {this, aEquipIndex, apTarget, currentWeapon};
                if (pInventoryList) {
                    EnchantmentItem *penchantment = 0;
                    AlchemyItem *ppoison = 0;
                    pInventoryList->ProcessWeaponStrikeMagic(
                        static_cast<TESBoundObject *>(currentWeapon.pObject), penchantment, ppoison);
                    if (penchantment)
                        lambda_bfc5a609_operator_call(&castenchfunc, penchantment);
                    if (ppoison)
                        QuickRelease(ppoison, apTarget, static_cast<TESBoundObject *>(currentWeapon.pObject));
                }
                TESObjectWEAP::InstanceData *pInstanceData =
                    static_cast<TESObjectWEAP::InstanceData *>(currentWeapon.spInstanceData.pPtr);
                TESEnchantableForm *pEnchantable = dynamic_cast<TESEnchantableForm *>(currentWeapon.pObject);
                if (pEnchantable) {
                    if (pInstanceData) {
                        BSTArray<EnchantmentItem *, BSTArrayHeapAllocator> *pArray =
                            pInstanceData->GetEnchantmentArray();
                        if (pArray) {
                            for (EnchantmentItem **it = pArray->begin(), **itEnd = pArray->end(); it != itEnd; ++it) {
                                if (lambda_bfc5a609_operator_call(&castenchfunc, *it) != 1)
                                    break;
                            }
                        }
                    }
                    lambda_bfc5a609_operator_call(&castenchfunc, pEnchantable->pFormEnchanting);
                }
            } else if (this == TESObjectREFR_pPlayerRefr) {
                BGSSynchronizedAnimationManager *pSyncManager = BSTSingletonSDMBase_pinstanceS_73;
                if (!pSyncManager->IsReferenceInSynchronizedScene(pPlayer_2->GetHandle())) {
                    ImageSpaceModifierInstanceForm *pInstance =
                        ImageSpaceModifierInstanceForm::Trigger(CombatGunButtImageSpaceModifier_DO_pForm, real_3f800000, 0);
                    if (pInstance)
                        pInstance->uiFlags |= 8;
                }
            }
        }
    }
}
}   // namespace ns_Actor_CombatHit
#pragma pop_macro("SLOT")
#pragma pop_macro("SLOTS10")

// @f4 0x140e0d250
namespace ns_GetCurrentWeaponHealthPctFunctor_operator_call_BGSInventoryItem_Stack {
namespace BSContainer
{
    enum ForEachResult
    {
        FER_STOP = 0,
        FER_CONTINUE = 1
    };
}

class TESForm;
class TESBoundObject;
class BGSEquipSlot;

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiWriterThread;
    volatile int32_t iLock;
};

class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (TBO_InstanceData: virtual destructor, then the intrusive count)
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }

    T* pPtr;
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

class BGSEquipType
{
public:
    static unsigned int GetEquipSlotIndex(const BGSObjectInstance& arInstance, const BGSEquipSlot* apSlot);
};

class BaseExtraList
{
public:
    bool HasExtra(uint8_t aeType) const;
    uint8_t pad00[0x18];
};

class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const;
    float GetHealthPerc() const;
    bool HasExtraLocked(uint8_t aeType) const
    {
        BSAutoReadLock lock(&ExtraRWLock);
        return BaseList.HasExtra(aeType);
    }

    uint8_t pad00[8];
    BaseExtraList BaseList;                  // +0x08
    mutable BSReadWriteLock ExtraRWLock;     // +0x20
};

class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        uint8_t pad00[0x10];
        Stack* pNextStack;            // +0x10
        ExtraDataList* pExtra;        // +0x18
        uint32_t uiCount;             // +0x20
        uint16_t usFlags;             // +0x24
    };
};

template <class T> inline T TMax(T a, T b) { return (a < b) ? b : a; }
template <class T> inline T TMin(T a, T b) { return (a > b) ? b : a; }
inline float ClampHealth(float afValue, float afMin, float afMax)
{
    return TMax(TMin(afValue, afMax), afMin);
}

class GetCurrentWeaponHealthPctFunctor
{
public:
    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack);

    TESBoundObject* pCurrentObject;
    const BGSEquipSlot* pEquipSlot;
    float fHealth;
    BSContainer::ForEachResult eResult;
};

// src: PC_PDB_2019 0x140e0d250
BSContainer::ForEachResult GetCurrentWeaponHealthPctFunctor::operator()(const BGSInventoryItem::Stack& arStack)
{
    if (arStack.usFlags & 7)
    {
        // Q14: the slot index is kept as a 64-bit value and narrowed at the bit test; a 32-bit local changes the
        // register the temporary's release uses for the virtual table
        const size_t uiSlot = BGSEquipType::GetEquipSlotIndex(BGSObjectInstance((TESForm*)pCurrentObject, arStack.pExtra->GetInstanceData()), pEquipSlot);
        if (arStack.usFlags & (1 << static_cast<unsigned int>(uiSlot)))
        {
            fHealth = arStack.pExtra->HasExtraLocked(0x25) ? ClampHealth(arStack.pExtra->GetHealthPerc(), 0.0f, 1.0f) : 1.0f;
            eResult = BSContainer::FER_STOP;
        }
    }
    return eResult;
}
}   // namespace ns_GetCurrentWeaponHealthPctFunctor_operator_call_BGSInventoryItem_Stack
