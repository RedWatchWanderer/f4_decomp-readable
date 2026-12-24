// Functions of game/ai/PowerArmor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "TESForm.h"
#include "NiPoint3.h"

// @f4 0x1409cfa50
namespace ns_PowerArmor_BatteryModifiedCallback {
template <int A, int B> class BSUntypedPointerHandle {
  public:
    unsigned handle;
};
template <class T, class U> class BSPointerHandle {
  public:
    unsigned handle;
    BSPointerHandle() : handle(0) {}
    BSPointerHandle(const BSPointerHandle &o) : handle(o.handle) {}
};
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class TESForm;
class TESObject;
class TESBoundObject;
class BGSKeyword;
class BGSSoundDescriptorForm;
class ExtraDataList;
class PlayerCharacter;
class ActorValueInfo;
class BSScrapArrayAllocator;
class BSTSmallArrayHeapAllocatorCore;

extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *self);
extern void BSTArrayBase_ctor(BSTArrayBase *self);
extern void BSTArrayBase_dtor(BSTArrayBase *self);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *self, BSTArrayAllocatorFunctor<BSScrapArrayAllocator> &arFunctor,
                          unsigned auiReserveSize, unsigned auiElemSize);
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(BSTSmallArrayHeapAllocatorCore *self);

class BSScrapArrayAllocator {
  public:
    void *heap;
    void *data;
    unsigned capacity;
    void Deallocate() { BSScrapArrayAllocator_Deallocate(this); }
};
template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
  public:
    BSScrapArray(unsigned reserve, unsigned elemSize) {
        heap = 0;
        data = 0;
        capacity = 0;
        BSTArrayBase_ctor(this);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        BSTArrayBase_InitialReserve(this, functor, reserve, elemSize);
    }
    ~BSScrapArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    T &operator[](unsigned i) { return static_cast<T *>(data)[i]; }
};

class ActorValueOwner {
  public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual float GetValue(const ActorValueInfo &arInfo);
    virtual void v4();
    virtual void v5();
    virtual void ModifyValue(int aeModifier, const ActorValueInfo &arInfo, float afDelta);
    virtual void v7();
    virtual void v8();
    virtual void SetBaseValue(const ActorValueInfo &arInfo, float afValue);
};

template <unsigned Bytes> class BSTSmallArrayHeapAllocator {
  public:
    unsigned capacity : 31;
    unsigned local : 1;
    union {
        void *heap;
        char buffer[Bytes];
    };
    void Deallocate() { BSTSmallArrayHeapAllocatorCore_Deallocate(reinterpret_cast<BSTSmallArrayHeapAllocatorCore *>(this)); }
};
struct SmallArray {
    BSTSmallArrayHeapAllocator<16> alloc;
    BSTArrayBase base;
    SmallArray() {
        alloc.capacity = 0;
        alloc.local = 1;
        BSTArrayBase_ctor(&base);
    }
    ~SmallArray() {
        if (alloc.local || alloc.heap) {
            alloc.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }
    void push(unsigned value) {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> > functor(&alloc);
        unsigned index = base.AddUninitialized(functor, alloc.capacity, 4);
        if (index != 0xFFFFFFFF) {
            unsigned *p = (alloc.local ? reinterpret_cast<unsigned *>(alloc.buffer) : static_cast<unsigned *>(alloc.heap)) + index;
            if (p)
                *p = value;
        }
    }
};
struct RemoveItemData {
    SmallArray stackData;
    TESBoundObject *object;
    int count;
    int reason;
    TESObjectREFR *otherContainer;
    void *dropLoc;
    void *rotate;
    RemoveItemData(TESBoundObject *apObject, int aiCount, int aeReason, TESObjectREFR *apOther)
        : object(apObject), count(aiCount), reason(aeReason), otherContainer(apOther), dropLoc(0), rotate(0) {}
};

class Actor {
  public:
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual void a8();
    virtual void a9();
    virtual void a10();
    virtual void a11();
    virtual void a12();
    virtual void a13();
    virtual void a14();
    virtual void a15();
    virtual void a16();
    virtual void a17();
    virtual void a18();
    virtual void a19();
    virtual void a20();
    virtual void a21();
    virtual void a22();
    virtual void a23();
    virtual void a24();
    virtual void a25();
    virtual void a26();
    virtual void a27();
    virtual void a28();
    virtual void a29();
    virtual void a30();
    virtual void a31();
    virtual void a32();
    virtual void a33();
    virtual void a34();
    virtual void a35();
    virtual void a36();
    virtual void a37();
    virtual void a38();
    virtual void a39();
    virtual void a40();
    virtual void a41();
    virtual void a42();
    virtual void a43();
    virtual void a44();
    virtual void a45();
    virtual void a46();
    virtual void a47();
    virtual void a48();
    virtual void a49();
    virtual void a50();
    virtual void a51();
    virtual void a52();
    virtual void a53();
    virtual void a54();
    virtual void a55();
    virtual void a56();
    virtual void a57();
    virtual void a58();
    virtual void a59();
    virtual void a60();
    virtual void a61();
    virtual void a62();
    virtual void a63();
    virtual void a64();
    virtual void a65();
    virtual void a66();
    virtual void a67();
    virtual void a68();
    virtual void a69();
    virtual void a70();
    virtual void a71();
    virtual void a72();
    virtual void a73();
    virtual void a74();
    virtual void a75();
    virtual void a76();
    virtual void a77();
    virtual void a78();
    virtual void a79();
    virtual void a80();
    virtual void a81();
    virtual void a82();
    virtual void a83();
    virtual void a84();
    virtual void a85();
    virtual void a86();
    virtual void a87();
    virtual void a88();
    virtual void a89();
    virtual void a90();
    virtual void a91();
    virtual void a92();
    virtual void a93();
    virtual void a94();
    virtual void a95();
    virtual void a96();
    virtual void a97();
    virtual void a98();
    virtual void a99();
    virtual void a100();
    virtual void a101();
    virtual void a102();
    virtual void a103();
    virtual void a104();
    virtual void a105();
    virtual void a106();
    virtual void a107();
    virtual void a108();
    virtual ObjectRefHandle RemoveItem(RemoveItemData &arData);
    char padData[0x58 - 8];
    ActorValueOwner avOwner;
};

class BGSInventoryItem {
  public:
    TESBoundObject *object;
};
class ActorValue {
  public:
    char pad[0x190];
    ActorValueInfo *pBatteryInfo;
};

extern ActorValue &BSTSingletonImplicit_ActorValue_QInstance();
extern void FusionCoreConsumed_NotifyOfFusionCoreConsumed();
extern BGSSoundDescriptorForm *PowerArmor_GetBatteryDepletedSound();
extern void PowerArmor_PlaySoundAtPlayer(BGSSoundDescriptorForm &arSoundDescriptor);
extern BGSKeyword *PowerArmor_GetBatteryKeyword();
extern unsigned TESObjectREFR_GetKeywordItemCount(Actor *self, BGSKeyword const *apKeyword, int aeFilterType, bool abEquippedOnly,
                              BSScrapArray<TESForm *> *apOutObjects);
extern BGSInventoryItem const *TESObjectREFR_GetInventoryItem(Actor *self, TESBoundObject const *apObject);
extern ExtraDataList const *BGSInventoryItem_GetExtraDataAt(BGSInventoryItem const *self, unsigned auiIndex);
extern float ExtraDataList_GetHealthPerc(ExtraDataList const *self);
extern void Actor_DeleteModifiers(Actor *self, ActorValueInfo const &arInfo);
extern void PlayerCharacter_AddPlayerRemoveItemEvent(PlayerCharacter *self, TESObject *pObject, TESObjectREFR *apRef, TESObjectREFR *apOwner,
                          int aeType);
extern BGSSoundDescriptorForm *PowerArmor_GetBatteryAutoLoadSound();
extern BGSSoundDescriptorForm *PowerArmor_GetBatteryMaximumSound();
extern void PowerArmor_AddRemoveBatteryMod(Actor &arWearer, bool abAdd);
extern BGSSoundDescriptorForm *PowerArmor_GetBatteryCriticalSound();
extern void Actor_ForceUpdateCachedMovementType(Actor *self);
extern Actor *TESObjectREFR_pPlayerRefr;
extern PlayerCharacter *pPlayer_2;
extern float PowerArmor_fNewBatteryCapacity_uValue_str;
extern float fPowerArmorLowBatterySoundThreshold_uValue_str;

namespace PowerArmor {
// src: PC_PDB_2019 0x1409cfa50
void BatteryModifiedCallback(Actor *apActor, const ActorValueInfo &, float afOriginalValue, float afDelta,
                             const ActorValueInfo &) {
    if (!apActor)
        return;
    const ActorValueInfo &battery = *BSTSingletonImplicit_ActorValue_QInstance().pBatteryInfo;
    float current = apActor->avOwner.GetValue(battery);
    bool bUpdate = false;
    float afNewValue = afOriginalValue + afDelta;
    if (afOriginalValue >= 0.0f && afNewValue <= 0.01f && current > 0.0f) {
        FusionCoreConsumed_NotifyOfFusionCoreConsumed();
        if (apActor == TESObjectREFR_pPlayerRefr) {
            if (PowerArmor_GetBatteryDepletedSound())
                PowerArmor_PlaySoundAtPlayer(*PowerArmor_GetBatteryDepletedSound());
        }
        BSScrapArray<TESForm *> items(1, 8);
        unsigned count = TESObjectREFR_GetKeywordItemCount(apActor, PowerArmor_GetBatteryKeyword(), 0, false, &items);
        if (count) {
            const BGSInventoryItem *item = TESObjectREFR_GetInventoryItem(apActor, reinterpret_cast<TESBoundObject *>(items[0]));
            if (item) {
                const ExtraDataList *extra = BGSInventoryItem_GetExtraDataAt(item, 0);
                float healthPerc = extra ? ExtraDataList_GetHealthPerc(extra) : -1.0f;
                Actor_DeleteModifiers(apActor, *BSTSingletonImplicit_ActorValue_QInstance().pBatteryInfo);
                float base = PowerArmor_fNewBatteryCapacity_uValue_str;
                const ActorValueInfo &setInfo = *BSTSingletonImplicit_ActorValue_QInstance().pBatteryInfo;
                apActor->avOwner.SetBaseValue(setInfo, base);
                if (healthPerc >= 0.0f) {
                    float full = PowerArmor_fNewBatteryCapacity_uValue_str;
                    const ActorValueInfo &modInfo = *BSTSingletonImplicit_ActorValue_QInstance().pBatteryInfo;
                    apActor->avOwner.ModifyValue(2, modInfo, full * healthPerc - full);
                }
                if (apActor == TESObjectREFR_pPlayerRefr) {
                    PlayerCharacter_AddPlayerRemoveItemEvent(pPlayer_2, reinterpret_cast<TESObject *>(item->object), 0, 0, 2);
                    if (PowerArmor_GetBatteryAutoLoadSound())
                        PowerArmor_PlaySoundAtPlayer(*PowerArmor_GetBatteryAutoLoadSound());
                    if (PowerArmor_GetBatteryMaximumSound())
                        PowerArmor_PlaySoundAtPlayer(*PowerArmor_GetBatteryMaximumSound());
                }
                RemoveItemData data(item->object, 1, 0, 0);
                data.stackData.push(0);
                apActor->RemoveItem(data);
            }
        } else {
            PowerArmor_AddRemoveBatteryMod(*apActor, false);
            bUpdate = true;
        }
    } else if (apActor == TESObjectREFR_pPlayerRefr && afDelta < 0.0f && afNewValue < fPowerArmorLowBatterySoundThreshold_uValue_str &&
               afOriginalValue > fPowerArmorLowBatterySoundThreshold_uValue_str) {
        if (PowerArmor_GetBatteryCriticalSound())
            PowerArmor_PlaySoundAtPlayer(*PowerArmor_GetBatteryCriticalSound());
    }
    if (bUpdate || (!(afOriginalValue > -1.0f) && afNewValue != -1.0f))
        Actor_ForceUpdateCachedMovementType(apActor);
    if (afNewValue < -1.0f)
        Actor_DeleteModifiers(apActor, *BSTSingletonImplicit_ActorValue_QInstance().pBatteryInfo);
}
} // namespace PowerArmor
}   // namespace ns_PowerArmor_BatteryModifiedCallback

// @f4 0x1409d2c70
namespace ns_lambda_8b84efe2_operator_call {
class HandleManager;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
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

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: RTTI (TESBoundObject: TESForm at 0; the base object a reference is made from)
// src: reasoned name (the members up to the flags at 130 that this callback tests)
class TESBoundObject : public TESForm
{
public:
    uint64_t unk20;                         // 20
    uint64_t unk28;                         // 28
    uint64_t unk30;                         // 30
    uint64_t unk38;                         // 38
    uint64_t unk40;                         // 40
    uint64_t unk48;                         // 48
    uint64_t unk50;                         // 50
    uint64_t unk58;                         // 58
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
    uint64_t unkb8;                         // b8
    uint64_t unkc0;                         // c0
    uint64_t unkc8;                         // c8
    uint64_t unkd0;                         // d0
    uint64_t unkd8;                         // d8
    uint64_t unke0;                         // e0
    uint64_t unke8;                         // e8
    uint64_t unkf0;                         // f0
    uint64_t unkf8;                         // f8
    uint64_t unk100;                        // 100
    uint64_t unk108;                        // 108
    uint64_t unk110;                        // 110
    uint64_t unk118;                        // 118
    uint64_t unk120;                        // 120
    uint64_t unk128;                        // 128
    uint8_t uiObjectFlags;                  // 130  bit 1 tested here
};

class TESObjectCELL;

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30
    void* animationGraphEventSink;          // 38
    void* inventoryListEventSink;           // 40
    void* animationGraphManagerHolder;      // 48
    void* keywordFormBase;                  // 50
    void* actorValueOwner;                  // 58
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
    // src: modding-community layout (the parent cell, then a rotation, a position and the base object)
    TESObjectCELL* parentCell;              // b8
    NiPoint3 angle;                         // c0
    float unkcc;                            // cc
    NiPoint3 location;                      // d0
    float unkdc;                            // dc
    TESBoundObject* pObjectReference;       // e0

    // src: PC_PDB_2019 0x1403f8540
    float GetScale() const;
    // src: PC_PDB_2019 0x14040f5b0
    float GetDistanceSqFromPoint(const NiPoint3& arPoint) const;
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

extern const float fAutoDoorActivateDistance_uValue_str;

// src: PC_PDB_2019 (BSContainer::ForEachResult, the answer of a for-each callback)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (the closure of a lambda in Game/AI/PowerArmor.cpp: the point searched around and the found flag,
// both captured by reference)
struct lambda_8b84efe274851cdef829927212ac9d4d
{
    const NiPoint3& kPoint;
    bool& bFound;

    BSContainer::ForEachResult operator()(const uint32_t& __formal, BSPointerHandle<TESObjectREFR>& ahRef) const;
};


// src: PC_PDB_2019 0x1409d2c70
// Sets the found flag once a reference whose base object has flag bit 1 lies within its scaled radius of the
// point; the search stops as soon as the flag is set.
BSContainer::ForEachResult lambda_8b84efe274851cdef829927212ac9d4d::operator()(const uint32_t&,
    BSPointerHandle<TESObjectREFR>& ahRef) const
{
    // Look the reference up by its handle and read its base object.
    // Q14: the lookup fills a plain pointer and a second holder takes over the release; the base object is read
    // from the plain pointer before that holder is declared. With the holder declared first (or one holder handed
    // straight to the lookup) the missing reference skips straight to the end, and the code differs from the game's.
    NiPointer<TESObjectREFR> pref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, pref);
    TESBoundObject* pBase = pref ? pref->pObjectReference : 0;
    BSScopedHandleRef<TESObjectREFR> spref(pref);
    if (pBase && (pBase->uiObjectFlags & 2)) {
        // The radius grows with the reference's scale; compare squared distances.
        float fFactor = fAutoDoorActivateDistance_uValue_str;
        float fRadiusSq = spref->GetScale() * fFactor * fFactor;
        float fDistanceSq = spref->GetDistanceSqFromPoint(kPoint);
        if (fDistanceSq < spref->GetScale() * fRadiusSq)
            bFound = true;
    }
    // Go on searching until one is found.
    return bFound ? BSContainer::kStop : BSContainer::kContinue;
}
}   // namespace ns_lambda_8b84efe2_operator_call
