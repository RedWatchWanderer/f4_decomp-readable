// Functions of game/magic/PeakValueModifierEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <typeinfo>
#include "BSTArray.h"
#include "TESForm.h"
#include "BSSimpleList.h"

// @f4 0x140c79800
namespace ns_PeakValueModifierEffect_ctor {
struct Object
{
	void** pVtable;
	char pad08[0xa0];
	volatile unsigned __int64 uiValue;
};
extern void* PeakValueModifierEffect_vftable[];
void ValueModifierEffect_ctor(Object* apThis);

Object* PeakValueModifierEffect_ctor(Object* apThis)
{
	ValueModifierEffect_ctor(apThis);
	apThis->pVtable = PeakValueModifierEffect_vftable;
	apThis->uiValue = 0;
	return apThis;
}
}   // namespace ns_PeakValueModifierEffect_ctor

// @f4 0x140c79840
namespace ns_PeakValueModifierEffect_dtor {
// A reference-counted engine object: the vtable, then the shared count.  src: reasoned name
class RefObject {
public:
    virtual void Destroy(int32_t flag);

    volatile long refCount;   // 0x08
};

// A strong reference that releases the object when the last reference goes away.  src: reasoned name
struct SmartRef {
    RefObject* object;

    ~SmartRef()
    {
        RefObject* obj = object;
        if (obj && _InterlockedDecrement(&obj->refCount) == 0)
            obj->Destroy(1);
    }
};

// The effect object; the reference is the last member.   src: RTTI (??_7PeakValueModifierEffect@@6B@)
struct PeakValueModifierEffect {
    void* vtable;            // 0x00
    uint8_t unknown08[0xa0];
    SmartRef peakValue;      // 0xa8
};

void ActiveEffect_ClearTarget(void* self);
void ActiveEffect_dtor(void* self);
extern uint8_t PeakValueModifierEffect_vftable[];   // vtable of PeakValueModifierEffect

// Destroying the effect releases its detach point, drops the peak value reference, then destroys the base.
// src: RTTI (??_7PeakValueModifierEffect@@6B@)
void destroyPeakValueModifierEffect(PeakValueModifierEffect* self)
{
    self->vtable = PeakValueModifierEffect_vftable;
    ActiveEffect_ClearTarget(self);
    self->peakValue.~SmartRef();
    ActiveEffect_dtor(self);
}
}   // namespace ns_PeakValueModifierEffect_dtor

// @f4 0x140c79890
namespace ns_PeakValueModifierEffect_ClearTargetImpl {
template <class T>
class BSTSmartPointer
{
public:
    __forceinline BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        T* pNew = arOther.pPtr;
        T* pOld = pPtr;
        if (pNew != pOld)
        {
            if (pNew)
                _InterlockedIncrement(&pNew->uiRefCount);
            pPtr = pNew;
            if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
                delete pOld;
        }
        return *this;
    }
    bool operator==(const T* apOther) const { return pPtr == apOther; }

    T* pPtr;
};

template <class T>
struct BSTArrayIterator
{
    BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++() { ++pCurrent; return *this; }
    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }

    T* pCurrent;
};

class ActiveEffect;

class ActiveEffectList
{
public:
    typedef BSTArrayIterator<ActiveEffect*> iterator;
    iterator begin() { return iterator(uiSize == 0 ? 0 : pData); }
    iterator end() { return iterator(uiSize == 0 ? 0 : pData + uiSize); }

    ActiveEffect** pData;          // +00
    unsigned int uiCapacity;       // +08
    char pad0C[0x10 - 0x0c];
    unsigned int uiSize;           // +10
    char pad14[0x18 - 0x14];
    char cIterating;               // +18
};

class MagicTarget
{
public:
    virtual ~MagicTarget();
    virtual void Vf08();
    virtual void Vf10();
    virtual void Vf18();
    virtual void Vf20();
    virtual void Vf28();
    virtual void Vf30();
    virtual ActiveEffectList* GetActiveEffects();
};

class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    volatile long uiRefCount;      // +08
    char pad0C[0x58 - 0x0c];
    MagicTarget* pTarget;          // +58
};

class ValueModifierEffect : public ActiveEffect
{
public:
    virtual void ClearTargetImpl();
    char pad60[0xa8 - 0x60];
};

class PeakValueModifierEffect : public ValueModifierEffect
{
public:
    virtual void ClearTargetImpl();

    BSTSmartPointer<ActiveEffect> spPeakOwner;   // +A8
};

// src: PC_PDB_2019 0x140c79890
void PeakValueModifierEffect::ClearTargetImpl()
{
    if (pTarget)
    {
        ActiveEffectList* pList = pTarget->GetActiveEffects();
        if (pList)
        {
            ++pList->cIterating;
            for (ActiveEffectList::iterator it = pList->begin(), itEnd = pList->end(); it != itEnd; ++it)
            {
                PeakValueModifierEffect* pPeak = 0;
                auto Matches = [&]() -> bool
                {
                    pPeak = dynamic_cast<PeakValueModifierEffect*>(*it);
                    return pPeak && pPeak->spPeakOwner == this;
                };
                if (Matches())
                {
                    pPeak->spPeakOwner = spPeakOwner;
                    break;
                }
            }
            --pList->cIterating;
        }
    }
    ValueModifierEffect::ClearTargetImpl();
}
}   // namespace ns_PeakValueModifierEffect_ClearTargetImpl

// @f4 0x140c799b0
namespace ns_PeakValueModifierEffect_Instantiate {
struct PeakValueModifierEffect {
    void* volatile vtable;
    uint8_t pad8[0xa0];
    void* volatile ma8;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern char PeakValueModifierEffect_vftable[];
extern __declspec(thread) int etMemContextS;
void ValueModifierEffect_ctor(void*, void*, void*, void*) throw();
void MemoryManager_UpdateInitState(void*, void*) throw();
void* MemoryManager_Allocate(void*, size_t, uint32_t, bool) throw();

struct ContextGuard {
    int saved;
    ContextGuard(int value) { saved = etMemContextS; etMemContextS = value; }
    ~ContextGuard() { etMemContextS = saved; }
};

PeakValueModifierEffect* PeakValueModifierEffect_Instantiate(void* apActor, void* apMagicItem, void* apEffectItem)
{
    ContextGuard guard(0x5c);
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    PeakValueModifierEffect* obj = (PeakValueModifierEffect*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    if (obj)
    {
        ValueModifierEffect_ctor(obj, apActor, apMagicItem, apEffectItem);
        obj->vtable = PeakValueModifierEffect_vftable;
        obj->ma8 = 0;
        return obj;
    }
    return obj;
}
}   // namespace ns_PeakValueModifierEffect_Instantiate

// @f4 0x140c79a80
namespace ns_PeakValueModifierEffect_OnAdd {
void PeakValueModifierEffect_FindListPosition(void*, void*);
void ValueModifierEffect_OnAdd(void*, void*);

void PeakValueModifierEffect_OnAdd(void* apArg1, void* apArg2)
{
    PeakValueModifierEffect_FindListPosition(apArg1, apArg2);
    ValueModifierEffect_OnAdd(apArg1, apArg2);
}
}   // namespace ns_PeakValueModifierEffect_OnAdd

// @f4 0x140c79ab0
namespace ns_PeakValueModifierEffect_OnRemove {
class ActiveEffect;
class EffectSetting;
class PeakValueModifierEffect;
class TESObjectREFR;

// Intrusive reference-counted smart pointer; the count lives in the pointee.
template <class T, class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer& operator=(const BSTSmartPointer& rhs)
    {
        T* newPtr = rhs.ptr;
        T* old = ptr;
        if (newPtr != old) {
            if (newPtr) {
                newPtr->IncRef();
            }
            ptr = newPtr;
            if (old) {
                old->DecRef();
            }
        }
        return *this;
    }

    void reset()
    {
        T* old = ptr;
        if (old) {
            ptr = nullptr;
            old->DecRef();
        }
    }

    T* get() const { return ptr; }
    T* operator->() const { return ptr; }
    operator bool() const { return ptr != nullptr; }

    T* ptr;
};

struct BSTSmartPointerIntrusiveRefCount;

typedef BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> ActiveEffectPtr;

// The effects currently applied to a magic target.  src: RTTI
class ActiveEffectList {
public:
    BSTArrayHeapAllocator allocator;   // block of ActiveEffectPtr
    BSTArrayBase base;
    uint32_t pad14;
    uint8_t iterating;   // nonzero while a pass over the list is running
};

// src: RTTI; virtual function names src: modding community
class MagicTarget {
public:
    virtual ~MagicTarget();
    virtual bool AddTarget(void* data);
    virtual TESObjectREFR* GetTargetStatsObject();
    virtual bool MagicTargetIsActor();
    virtual bool IsInvulnerable();
    virtual void InvalidateCommandedActorEffect(ActiveEffect* effect);
    virtual bool CanAddActiveEffect();
    virtual ActiveEffectList* GetActiveEffectList();
};

// src: RTTI; layout src: PC_PDB_2019
class ActiveEffect {
public:
    enum {
        kFlag_PeakHolder = 1 << 10,   // this effect currently holds the peak value
    };

    virtual ~ActiveEffect();

    bool IsPeakHolder() const { return (flags >> 10) & 1; }

    void IncRef() { _InterlockedIncrement(&refCount); }
    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }

    EffectSetting* QEffectSetting() const;

protected:
    void UpdateEffect(float elapsedSeconds);

    friend class PeakValueModifierEffect;

    volatile long refCount;
    uint32_t pad0C;
    uint8_t unk10[0x58 - 0x10];
    MagicTarget* target;
    uint8_t unk60[0x84 - 0x60];
    uint32_t flags;
    uint8_t unk88[0xa8 - 0x88];
};

// src: RTTI; layout src: PC_PDB_2019
class ValueModifierEffect : public ActiveEffect {
};

// The search OnRemove runs over its target's effects: finds the effect whose chain leads to self.
struct FindPeakRelative {
    bool operator()(const ActiveEffectPtr& effect) const;

    PeakValueModifierEffect* self;
    PeakValueModifierEffect** prelative;
};

// ActiveEffectList ForEach, instantiated for FindPeakRelative.
bool BSTArray_ForEach_lambda_0ee65758(ActiveEffectList* list, FindPeakRelative& functor);

// src: PC_PDB_2019
class PeakValueModifierEffect : public ValueModifierEffect {
public:
    virtual void OnRemove();

    bool IsPeakValueMatch(PeakValueModifierEffect* other);

    ActiveEffectPtr spNext;
};

// src: PC_PDB_2019 0x140c79ab0
void PeakValueModifierEffect::OnRemove()
{
    if (IsPeakHolder()) {
        // Hand the peak to the next effect in the chain and refresh it.
        flags &= ~kFlag_PeakHolder;
        ActiveEffect* next = spNext.get();
        if (!next) {
            return;
        }
        next->flags |= kFlag_PeakHolder;
        next->UpdateEffect(0.0f);
        spNext.reset();
    } else {
        if (!target) {
            return;
        }
        PeakValueModifierEffect* prelative = nullptr;
        FindPeakRelative findRelative = { this, &prelative };
        ActiveEffectList* list = target->GetActiveEffectList();
        if (list) {
            ++list->iterating;
            BSTArray_ForEach_lambda_0ee65758(list, findRelative);
            --list->iterating;
        }
        // Unlink this effect from the chain of the effect that points at it.
        while (prelative) {
            if (prelative->spNext.get() == this) {
                prelative->spNext = spNext;
                spNext.reset();
                return;
            }
            prelative = static_cast<PeakValueModifierEffect*>(prelative->spNext.get());
        }
    }
}
}   // namespace ns_PeakValueModifierEffect_OnRemove

// @f4 0x140c79be0
namespace ns_PeakValueModifierEffect_FinishLoadGame {
void ActiveEffect_FinishLoadGame(void*, void*);
void PeakValueModifierEffect_FindListPosition(void*, void*);

void PeakValueModifierEffect_FinishLoadGame(void* apArg1, void* apArg2)
{
    PeakValueModifierEffect_FindListPosition(apArg1, apArg2);
    ActiveEffect_FinishLoadGame(apArg1, apArg2);
}
}   // namespace ns_PeakValueModifierEffect_FinishLoadGame

// @f4 0x140c79c10
namespace ns_PeakValueModifierEffect_Compare {
// src: reasoned layout from this function: the effect's setting (its archetype at +0xD0; 0x22 is peak value)
struct PeakValueEffectSetting {
    uint8_t unk00[0xd0];
    uint32_t archetype;   // D0
};

class ActiveEffect;
PeakValueEffectSetting* ActiveEffect_QEffectSetting(ActiveEffect* effect);              // the effect's setting
float ActiveEffect_GetMagnitude(ActiveEffect* effect);                                // the effect's magnitude
bool PeakValueModifierEffect_IsPeakValueMatch(ActiveEffect* effect, ActiveEffect* other);            // whether the two compare
int32_t ActiveEffect_Compare(ActiveEffect* effect, ActiveEffect* other);         // the base comparison

// src: RTTI (slot 15 of PeakValueModifierEffect's vtable); the function's name is not known. Compares two peak-value
// effects by magnitude (the other's minus this one's, truncated); other effects use the base comparison.
int32_t PeakValueModifierEffect_Compare(ActiveEffect* effect, ActiveEffect* other)
{
    if (ActiveEffect_QEffectSetting(other)->archetype == 0x22 && PeakValueModifierEffect_IsPeakValueMatch(effect, other)) {
        return static_cast<int32_t>(ActiveEffect_GetMagnitude(other) - ActiveEffect_GetMagnitude(effect));
    }
    return ActiveEffect_Compare(effect, other);
}
}   // namespace ns_PeakValueModifierEffect_Compare

// @f4 0x140c79c90
namespace ns_PeakValueModifierEffect_EvaluateActiveStatus {
class ActiveEffect;

class MagicTarget
{
public:
    virtual ~MagicTarget();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void EffectActiveStatusChanged(ActiveEffect* apEffect);
};

class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void EvaluateConditions(float afTimeDelta, bool abForceUpdate);

    enum
    {
        kFlag_Dispelled = 0x400,
        kFlag_PeakSuppressed = 0x800,
        kFlag_Inactive = 0x8000,
        kFlag_HasRecovered = 0x10000,
        kFlag_RecoverPending = 0x20000,
    };

    bool GetFlag(uint32_t auiBit) const { return ((uiFlags >> auiBit) & 1) != 0; }
    bool IsInactive() const { return GetFlag(15); }
    bool IsActive() const { return !IsInactive(); }

    uint8_t uiHeader[0x50];
    MagicTarget* pTarget;
    uint8_t uiTiming[0x24];
    uint32_t uiFlags;
    int32_t iConditionCount;
};

class ValueModifierEffect : public ActiveEffect
{
public:
    uint8_t uiValueData[0x18];
};

class PeakValueModifierEffect : public ValueModifierEffect
{
public:
    virtual void EvaluateActiveStatus(float afTimeDelta, bool abForceUpdate);

    PeakValueModifierEffect* spNext;
};

// src: PC_PDB_2019 0x140c79c90
void PeakValueModifierEffect::EvaluateActiveStatus(float afTimeDelta, bool abForceUpdate)
{
    const bool bWasActive = IsActive();
    EvaluateConditions(afTimeDelta, abForceUpdate);
    const bool bSuppressed = (uiFlags & (kFlag_Dispelled | kFlag_PeakSuppressed)) != 0;
    PeakValueModifierEffect* pNext = spNext;
    if (bSuppressed && iConditionCount == 0 && pNext)
        pNext->uiFlags |= kFlag_PeakSuppressed;
    if (bSuppressed && iConditionCount != 0)
    {
        if (!IsActive())
        {
            for (PeakValueModifierEffect* pEffect = pNext; pEffect; pEffect = pEffect->spNext)
                pEffect->uiFlags &= ~kFlag_PeakSuppressed;
            if (GetFlag(17) && !GetFlag(18))
                uiFlags &= ~(kFlag_HasRecovered | kFlag_RecoverPending);
        }
        uiFlags &= ~kFlag_Inactive;
    }
    else
    {
        uiFlags |= kFlag_Inactive;
    }
    if (pTarget && IsActive() != bWasActive)
        pTarget->EffectActiveStatusChanged(this);
}
}   // namespace ns_PeakValueModifierEffect_EvaluateActiveStatus

// @f4 0x140c79d90
namespace ns_PeakValueModifierEffect_GetKeyword {
struct Arg;
struct Result;
Result* ActiveEffect_QEffectSetting(Arg* arg);
void EffectSetting_GetAssociatedKeyword(Result* result);

// Passes what the first helper finds for the argument to the second.
void PeakValueModifierEffect_GetKeyword(Arg* arg)
{
    EffectSetting_GetAssociatedKeyword(ActiveEffect_QEffectSetting(arg));
}
}   // namespace ns_PeakValueModifierEffect_GetKeyword

// @f4 0x140c79db0
namespace ns_PeakValueModifierEffect_HasMatchingKeyword {
void* EffectSetting_GetAssociatedKeyword(void*);
void* ActiveEffect_QEffectSetting(void*);

bool PeakValueModifierEffect_HasMatchingKeyword(void* object, void* object2)
{
    if (object2 != 0) {
        void* result = EffectSetting_GetAssociatedKeyword(ActiveEffect_QEffectSetting(object2));
        if (result != 0) {
            if (result == EffectSetting_GetAssociatedKeyword(ActiveEffect_QEffectSetting(object))) {
                return true;
            }
        }
    }
    return false;
}
}   // namespace ns_PeakValueModifierEffect_HasMatchingKeyword

// @f4 0x140c79e10
namespace ns_PeakValueModifierEffect_IsPeakValueMatch {
extern "C" void* ActiveEffect_QEffectSetting(void* self);
extern "C" void* EffectSetting_GetAssociatedKeyword(void* self);

struct Cls {
    uint8_t unk00[0x98];
    void* unk98;
};

extern "C" bool PeakValueModifierEffect_IsPeakValueMatch(Cls* self, Cls* other)
{
    if (other != nullptr) {
        void* rsi = EffectSetting_GetAssociatedKeyword(ActiveEffect_QEffectSetting(other));
        if (rsi != nullptr) {
            void* rax = EffectSetting_GetAssociatedKeyword(ActiveEffect_QEffectSetting(self));
            if (rsi == rax && self->unk98 == other->unk98) {
                return true;
            }
        }
    }
    return false;
}
}   // namespace ns_PeakValueModifierEffect_IsPeakValueMatch

// @f4 0x140c7a120
namespace ns_PeakValueModifierEffect_lambda_3101fc7c_operator_call {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class ActiveEffect;

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(const NiPointer& arOther)
    {
        T* pNew = arOther.m_pObject;
        T* pOld = m_pObject;
        if (pNew != pOld)
        {
            if (pNew)
                pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    bool operator==(const T* apObject) const { return m_pObject == apObject; }

    T* m_pObject;
};

class ActiveEffect
{
public:
    virtual ~ActiveEffect();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&m_uiRefCount) == 0)
            delete this;
    }

    volatile long m_uiRefCount;            // 0x08
    char unknown010[0xa8 - 0x10];
    NiPointer<ActiveEffect> spSourceEffect;  // 0xa8
};

class PeakValueModifierEffect : public ActiveEffect
{
};

// Lambda: finds the peak value modifier driven by this effect and hands it this effect's source.
struct FindPeakValueModifierFromSource
{
    PeakValueModifierEffect*& rpFound;
    ActiveEffect* pThis;

    BSContainer::ForEachResult PeakValueModifierEffect_lambda_3101fc7c_operator_call(ActiveEffect* const& arpEffect) const;
};

// src: PC_PDB_2019 0x140c7a120 (<lambda>::operator(), PeakValueModifierEffect.cpp)
BSContainer::ForEachResult FindPeakValueModifierFromSource::PeakValueModifierEffect_lambda_3101fc7c_operator_call(ActiveEffect* const& arpEffect) const
{
    ActiveEffect* pEffect = arpEffect;
    rpFound = dynamic_cast<PeakValueModifierEffect*>(pEffect);
    if (rpFound)
    {
        if (rpFound->spSourceEffect == pThis)
            rpFound->spSourceEffect = pThis->spSourceEffect;
        else
            rpFound = 0;
    }
    return static_cast<BSContainer::ForEachResult>(rpFound == 0);
}
}   // namespace ns_PeakValueModifierEffect_lambda_3101fc7c_operator_call

// @f4 0x140c7a2d0
namespace ns_PeakValueModifierEffect_lambda_0ee65758_operator_call {
// addr: 0x140c7a2d0
// src: public symbol name, PC_PDB_2019 0x140c7a2d0
// Predicate applied to each active effect: records a peak value modifier
// effect that either has the same owner field or matches the peak value.
struct EffectSetting {
    char pad0[0xd0];
    int archetype;
};
struct ActiveEffect {
    char pad0[0x84];
    unsigned int flags;
    char pad88[0x20];
    void* target;
    bool CheckFlag(unsigned int f) const // inlined accessor
    {
        return (flags >> f) & 1;
    }
};
extern "C" EffectSetting* ActiveEffect_QEffectSetting(ActiveEffect*);
extern "C" bool PeakValueModifierEffect_IsPeakValueMatch(void*, ActiveEffect*);
struct PeakLambda {
    void* self;
    ActiveEffect** result;
};
enum ForEachResult { kStop, kContinue };
struct Ptr {
    ActiveEffect* p;
    ActiveEffect* get() const // inlined accessor
    {
        return p;
    }
    operator bool() const // inlined accessor
    {
        return p != 0;
    }
};
ForEachResult PeakValueModifierEffect_lambda_0ee65758_operator_call(PeakLambda* l, const Ptr& arspEffect) {
    if (arspEffect && ActiveEffect_QEffectSetting(arspEffect.get())->archetype == 0x22) {
        ActiveEffect* e = arspEffect.get();
        bool found = e->target == l->self;
        found |= (e->CheckFlag(10) && PeakValueModifierEffect_IsPeakValueMatch(l->self, e));
        if (found) *l->result = e;
    }
    return (ForEachResult)(*l->result == 0);
}
}   // namespace ns_PeakValueModifierEffect_lambda_0ee65758_operator_call

// @f4 0x140c7a380
namespace ns_PeakValueModifierEffect_lambda_d6de77e8_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool PeakValueModifierEffect_lambda_d6de77e8_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_PeakValueModifierEffect_lambda_d6de77e8_operator_call

// @f4 0x140c7a400
namespace ns_PeakValueModifierEffect_lambda_312f44d8_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool PeakValueModifierEffect_lambda_312f44d8_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_PeakValueModifierEffect_lambda_312f44d8_operator_call

// @f4 0x140c7a480
namespace ns_PeakValueModifierEffect_lambda_d112c100_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool PeakValueModifierEffect_lambda_d112c100_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_PeakValueModifierEffect_lambda_d112c100_operator_call

// @f4 0x140c7a510
namespace ns_PeakValueModifierEffect_lambda_5e19e354_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PeakValueModifierEffect_lambda_5e19e354_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_PeakValueModifierEffect_lambda_5e19e354_operator_call

// @f4 0x140c7a560
namespace ns_PeakValueModifierEffect_lambda_5e19e354_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PeakValueModifierEffect_lambda_5e19e354_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_PeakValueModifierEffect_lambda_5e19e354_helper_func_cdecl

// @f4 0x140c7a5e0
namespace ns_PeakValueModifierEffect_lambda_27f99532_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool PeakValueModifierEffect_lambda_27f99532_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_PeakValueModifierEffect_lambda_27f99532_operator_call

// @f4 0x140c7a600
namespace ns_PeakValueModifierEffect_lambda_27f99532_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool PeakValueModifierEffect_lambda_27f99532_helper_func_cdecl(EventSink* sink)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, sink);
    return true;
}
}   // namespace ns_PeakValueModifierEffect_lambda_27f99532_helper_func_cdecl

// @f4 0x140c7a630
namespace ns_PeakValueModifierEffect_lambda_e0310581_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool PeakValueModifierEffect_lambda_e0310581_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_PeakValueModifierEffect_lambda_e0310581_operator_call

// @f4 0x140c7a680
namespace ns_PeakValueModifierEffect_lambda_e0310581_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PeakValueModifierEffect_lambda_e0310581_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_PeakValueModifierEffect_lambda_e0310581_helper_func_cdecl

// @f4 0x140c7a6f0
namespace ns_BSTArray_ForEach_lambda_0ee65758 {
namespace BSContainer {
// src: PC_PDB_2019 for the type, reasoned names for the results.
enum ForEachResult {
    Stop,
    Continue
};
}

class Actor;
class ActorValueInfo;
class EffectItem;
class MagicItem;
class MagicTarget;
class NiNode;
class ReferenceEffect;
class TESBoundObject;
class BGSKeyword;

// src: modding community for the effect archetype.
namespace EffectArchetypes {
enum ArchetypeID {
    PeakValueModifier = 34
};
}

class TESFullName {
public:
    virtual ~TESFullName();

    const char* fullName;
};

class BGSMenuDisplayObject {
public:
    virtual ~BGSMenuDisplayObject();

    TESForm* menuDisplayObject;
};

class BGSKeywordForm {
public:
    virtual ~BGSKeywordForm();

    BGSKeyword** keywords;
    uint32_t keywordCount;
    const BGSKeywordForm* keywordBase;
};

// src: modding community for the form layout and reasoned names for the effect data.
class EffectSetting : public TESForm, public TESFullName, public BGSMenuDisplayObject, public BGSKeywordForm {
public:
    bool (*conditionFilter)(const EffectSetting*, void*);
    void* conditionFilterData;

    struct EffectSettingData {
        uint32_t flags;
        float baseCost;
        TESForm* associatedForm;
        ActorValueInfo* magicSkill;
        ActorValueInfo* resistance;
        uint16_t counterEffectCount;
        TESForm* light;
        float taperWeight;
        TESForm* hitShader;
        TESForm* enchantShader;
        uint32_t minimumSkill;
        uint32_t spellmakingArea;
        float spellmakingCastingTime;
        float taperCurve;
        float taperDuration;
        float secondaryValueWeight;
        EffectArchetypes::ArchetypeID archetype;
    };

    EffectSettingData effectData;
};

class ActiveEffect;

// src: modding-community type names and reasoned names for the sound and hit-effect state.
class ActiveEffectReferenceEffectController {
public:
    virtual ~ActiveEffectReferenceEffectController();

    ActiveEffect* activeEffect;
    NiNode* attachRoot;
    ReferenceEffect* hitEffect;
};

struct BSSoundHandle {
    uint32_t soundID;
    bool assumeSuccess;
    uint32_t state;
};

// src: PC_PDB_2019 0x140c4eb80 for QEffectSetting, modding-community layout.
class ActiveEffect {
public:
    virtual ~ActiveEffect();

    EffectSetting* QEffectSetting() const;

    ActiveEffectReferenceEffectController hitEffectController;
    BSSoundHandle persistentSound;
    uint32_t casterHandle;
    NiNode* magicNode;
    MagicItem* spell;
    EffectItem* effect;
    MagicTarget* target;
    TESBoundObject* source;
    BSSimpleList<ReferenceEffect*> hitEffects;
    MagicItem* displacementSpell;
    float elapsedSeconds;
    float duration;
    float magnitude;
    uint32_t flags;
    uint32_t conditionStatus;
    uint16_t uniqueID;
    uint16_t castingSource;
};

// src: PC_PDB_2019 type in the array's element declaration.
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy>
class BSTSmartPointer {
public:
    T* get() const { return pointer; }

private:
    T* pointer;
};

// src: PC_PDB_2019 0x140c8a820 for the type, reasoned names for the actor-value state.
class ValueModifierEffect : public ActiveEffect {
public:
    Actor* targetActor;
    ActorValueInfo* actorValue;
    float appliedMagnitude;
};

// src: PC_PDB_2019 0x140c79e10 for IsPeakValueMatch, reasoned name for the chain link.
class PeakValueModifierEffect : public ValueModifierEffect {
public:
    BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> nextPeak;

    bool IsPeakValueMatch(PeakValueModifierEffect* candidate);
};

// src: reasoned name for the predicate that finds a match in the peak effect chain.
struct FindMatchingPeakEffect {
    PeakValueModifierEffect* source;
    PeakValueModifierEffect*& match;

    BSContainer::ForEachResult operator()(
        const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>& entry) const
    {
        ActiveEffect* effect = entry.get();
        if (effect && effect->QEffectSetting()->effectData.archetype == EffectArchetypes::PeakValueModifier) {
            PeakValueModifierEffect* peak = static_cast<PeakValueModifierEffect*>(entry.get());
            const bool linksToSource = peak->nextPeak.get() == source;
            // Q14: Test the low byte after shifting the flag into place.
            const unsigned int peakMatchFlagBit = 10;
            const uint8_t shiftedFlags = static_cast<uint8_t>(peak->flags >> peakMatchFlagBit);
            const int matchesSource = (shiftedFlags & 1) && source->IsPeakValueMatch(peak) ? 1 : 0;
            if (static_cast<uint8_t>(linksToSource) | static_cast<uint8_t>(matchesSource)) {
                match = peak;
            }
        }
        return static_cast<BSContainer::ForEachResult>(match == nullptr);
    }
};

// src: PC_PDB_2019 for BSTArray and ForEach, reasoned iterator names.
template <class T>
class BSTArrayConstIterator {
public:
    BSTArrayConstIterator() : item(nullptr) {}
    explicit BSTArrayConstIterator(const T* item) : item(item) {}

    const T& operator*() const { return *item; }
    bool operator!=(const T* end) const { return item != end; }
    BSTArrayConstIterator& operator++()
    {
        ++item;
        return *this;
    }

private:
    const T* item;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayConstIterator<T> begin() const
    {
        if (!size) {
            return BSTArrayConstIterator<T>();
        }
        return BSTArrayConstIterator<T>(static_cast<const T*>(this->data));
    }

    const T* end() const
    {
        if (!size) {
            return nullptr;
        }
        return static_cast<const T*>(this->data) + size;
    }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor);
};

// src: PC_PDB_2019 0x140c7a6f0
template <>
template <>
BSContainer::ForEachResult
BSTArray<BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::
    ForEach<FindMatchingPeakEffect>(const FindMatchingPeakEffect& functor)
{
    const BSTArrayConstIterator<BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> > first = begin();
    const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>* const finish = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (auto current = first; current != finish; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_0ee65758

// @f4 0x140c7a7e0
namespace ns_ActiveEffectList_ForEach_lambda_0ee65758 {
class TESObjectREFR;

void BSTArray_ForEach_lambda_0ee65758(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_lambda_0ee65758();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_lambda_0ee65758()
{
    unk18++;
    BSTArray_ForEach_lambda_0ee65758(this);
    unk18--;
}
}   // namespace ns_ActiveEffectList_ForEach_lambda_0ee65758

// @f4 0x140c7a800
namespace ns_BSTArray_ForEach_lambda_3101fc7c {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int PeakValueModifierEffect_lambda_3101fc7c_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_lambda_3101fc7c(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = PeakValueModifierEffect_lambda_3101fc7c_operator_call(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_3101fc7c

// @f4 0x140c7a870
namespace ns_ActiveEffectList_ForEach_lambda_3101fc7c {
class TESObjectREFR;

void BSTArray_ForEach_lambda_3101fc7c(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_lambda_3101fc7c();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_lambda_3101fc7c()
{
    unk18++;
    BSTArray_ForEach_lambda_3101fc7c(this);
    unk18--;
}
}   // namespace ns_ActiveEffectList_ForEach_lambda_3101fc7c

// @f4 0x140c7a890
namespace ns_BSTArray_ForEach_lambda_6dce7675 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int PeakValueModifierEffect_lambda_6dce7675_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_lambda_6dce7675(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = PeakValueModifierEffect_lambda_6dce7675_operator_call(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_6dce7675

// @f4 0x140c7a900
namespace ns_ActiveEffectList_ForEach_lambda_6dce7675 {
class TESObjectREFR;

void BSTArray_ForEach_lambda_6dce7675(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_lambda_6dce7675();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_lambda_6dce7675()
{
    unk18++;
    BSTArray_ForEach_lambda_6dce7675(this);
    unk18--;
}
}   // namespace ns_ActiveEffectList_ForEach_lambda_6dce7675

// @f4 0x140c7a920
namespace ns_MagicTarget_ForEachActiveEffect_lambda_0ee65758 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void BSTArray_ForEach_lambda_0ee65758(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget_ForEachActiveEffect_lambda_0ee65758(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        BSTArray_ForEach_lambda_0ee65758(node, arg);
        --node->busy;
    }
}
}   // namespace ns_MagicTarget_ForEachActiveEffect_lambda_0ee65758

// @f4 0x140c7a960
namespace ns_MagicTarget_ForEachActiveEffect_lambda_3101fc7c {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void BSTArray_ForEach_lambda_3101fc7c(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget_ForEachActiveEffect_lambda_3101fc7c(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        BSTArray_ForEach_lambda_3101fc7c(node, arg);
        --node->busy;
    }
}
}   // namespace ns_MagicTarget_ForEachActiveEffect_lambda_3101fc7c

// @f4 0x140c7a9a0
namespace ns_MagicTarget_ForEachActiveEffect_lambda_6dce7675 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void BSTArray_ForEach_lambda_6dce7675(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget_ForEachActiveEffect_lambda_6dce7675(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        BSTArray_ForEach_lambda_6dce7675(node, arg);
        --node->busy;
    }
}
}   // namespace ns_MagicTarget_ForEachActiveEffect_lambda_6dce7675

// @f4 0x140c7a9e0
namespace ns_PeakValueModifierEffect_scalar_deleting_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0xa0];
    Object2* ma8; // +0xa8
};

struct Object2
{
    virtual void* vf0(int);
    int m8; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char PeakValueModifierEffect_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* ActiveEffect_dtor(void*);
void* ActiveEffect_ClearTarget(Object*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* PeakValueModifierEffect_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = PeakValueModifierEffect_vftable;
    ActiveEffect_ClearTarget(apArg1, apArg2);
    if (apArg1->ma8 != 0)
    {
        Object2* value2 = apArg1->ma8;
        if (_InterlockedDecrement((long*)&apArg1->ma8->m8) == 0)
        {
            value2->vf0(1);
        }
    }
    ActiveEffect_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_PeakValueModifierEffect_scalar_deleting_dtor

// @f4 0x142a979e0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PeakValueModifierEffect {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PeakValueModifierEffect();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PeakValueModifierEffect() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PeakValueModifierEffect);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PeakValueModifierEffect

// @f4 0x142a97a10
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_PeakValueModifierEffect {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_PeakValueModifierEffect()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_PeakValueModifierEffect

// @f4 0x142a97a20
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PeakValueModifierEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PeakValueModifierEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PeakValueModifierEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PeakValueModifierEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PeakValueModifierEffect

// @f4 0x142a97a30
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PeakValueModifierEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PeakValueModifierEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PeakValueModifierEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PeakValueModifierEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PeakValueModifierEffect

// @f4 0x142a97a40
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PeakValueModifierEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PeakValueModifierEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PeakValueModifierEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PeakValueModifierEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PeakValueModifierEffect

// @f4 0x142a97a50
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_PeakValueModifierEffect {
extern unsigned char EmptyIdentifierSC_PeakValueModifierEffect[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_PeakValueModifierEffect()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_PeakValueModifierEffect, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_PeakValueModifierEffect

// @f4 0x142a97a60
namespace ns_init_peakValueRegistrar {
extern unsigned char peakValueRegistrar[];

void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());
void PeakValueModifierEffect_Instantiate();
void ValueModifierEffect_CheckTarget();

void init_peakValueRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(peakValueRegistrar, 34, PeakValueModifierEffect_Instantiate, 0, ValueModifierEffect_CheckTarget);
}
}   // namespace ns_init_peakValueRegistrar

// @f4 0x142bd5bb0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PeakValueModifierEffect {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PeakValueModifierEffect()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PeakValueModifierEffect

// @f4 0x142bd5c10
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PeakValueModifierEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PeakValueModifierEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PeakValueModifierEffect

// @f4 0x142bd5c20
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PeakValueModifierEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PeakValueModifierEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PeakValueModifierEffect

// @f4 0x142bd5c30
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PeakValueModifierEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PeakValueModifierEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PeakValueModifierEffect
