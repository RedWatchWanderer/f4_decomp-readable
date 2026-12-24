// Functions of game/magic/MagicTarget in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include "BSTArray.h"
#include <new>
#include "Actor.h"

// @f4 0x140c6ac60
namespace ns_ActiveEffectList_Insert {
// src: PC_PDB_2019 0x140c6ac60
class ActiveEffect
{
public:
    virtual void* Fn00(unsigned int auiFlags);
    virtual void Fn01(); virtual void Fn02(); virtual void Fn03(); virtual void Fn04();
    virtual void Fn05(); virtual void Fn06(); virtual void Fn07(); virtual void Fn08();
    virtual void Fn09(); virtual void Fn10(); virtual void Fn11(); virtual void Fn12();
    virtual void Fn13(); virtual void Fn14();
    virtual int Compare(const ActiveEffect* apOther) const; // slot 15
    volatile long iRefCount;   // +0x08
};

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class R = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    BSTSmartPointer(T* p) : pPtr(p) { if (pPtr) _InterlockedIncrement(&pPtr->iRefCount); }
    BSTSmartPointer(const BSTSmartPointer& rhs) : pPtr(rhs.pPtr) { if (pPtr) _InterlockedIncrement(&pPtr->iRefCount); }
    ~BSTSmartPointer()
    {
        if (pPtr && _InterlockedDecrement(&pPtr->iRefCount) == 0)
            pPtr->Fn00(1);
    }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

struct EffectArrayBase
{
    bool BSTArrayBase_InsertUninitialized(const BSTArrayBase::IAllocatorFunctor& arAllocator, void* apData, uint32_t auiCapacity, uint32_t auiIndex, uint32_t auiItemSize); // BSTArrayBase::InsertUninitialized
    uint32_t size;
};

template <class T> class EffectArray : public BSTArrayHeapAllocator, public EffectArrayBase
{
public:
    T* Data() const { return (T*)data; }
};

static inline int CompareEffects(const BSTSmartPointer<ActiveEffect>& arA, const BSTSmartPointer<ActiveEffect>& arB)
{
    if (arA.pPtr && arB.pPtr)
        return arA->Compare(arB.pPtr);
    return 0;
}

class ActiveEffectList
{
public:
    void Insert(ActiveEffect& arEffect);
    EffectArray<BSTSmartPointer<ActiveEffect> > DataA;   // +0x00
    unsigned char ucIterating;                                      // +0x18
};

void ActiveEffectList::Insert(ActiveEffect& arEffect)
{
    BSTSmartPointer<ActiveEffect> spEffect(&arEffect);
    unsigned int uiSize = DataA.size;
    unsigned int uiIndex = 0xFFFFFFFF;
    if (uiSize == 0)
        uiIndex = 0;
    else
    {
        int iLow = 0;
        int iHigh = uiSize - 1;
        while (iLow <= iHigh && uiIndex == 0xFFFFFFFF)
        {
            unsigned int uiMid = ((iHigh - iLow) >> 1) + iLow;
            int iCompare = CompareEffects(spEffect, DataA.Data()[uiMid]);
            if (iCompare > 0)
                iLow = uiMid + 1;
            else if (iCompare < 0)
                iHigh = uiMid - 1;
            else
                uiIndex = uiMid;
        }
        if (uiIndex == 0xFFFFFFFF)
            uiIndex = iLow;
    }
    if (uiIndex != 0xFFFFFFFF)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kAllocator(&DataA);
        if (DataA.BSTArrayBase_InsertUninitialized(kAllocator, DataA.data, DataA.capacity, uiIndex, sizeof(BSTSmartPointer<ActiveEffect>)))
        {
            BSTSmartPointer<ActiveEffect>* pSlot = &DataA.Data()[uiIndex];
            if (pSlot)
                new (pSlot) BSTSmartPointer<ActiveEffect>(spEffect);
        }
    }
}
}   // namespace ns_ActiveEffectList_Insert

// @f4 0x140c6bdd0
namespace ns_MagicTarget_HasEffectWithKeyword {
class BGSKeyword;
class MagicItem;
class ActiveEffect;
class TESObjectREFR;
struct Effect;
class EffectItem;

namespace BSContainer {
    enum ForEachResult { kStop, kContinue };
}

class MagicItemTraversalFunctor {
public:
    MagicItemTraversalFunctor() : result() {}
    virtual ~MagicItemTraversalFunctor() {}
    virtual BSContainer::ForEachResult operator()(EffectItem* effect) = 0;
    union Result {
        void* pointer;
        uint32_t index;
    } result;
};

class MagicItemFindFunctor : public MagicItemTraversalFunctor {
public:
    MagicItemFindFunctor() : currentIndex(0) { result.index = UINT32_MAX; }
    virtual BSContainer::ForEachResult operator()(EffectItem* effect);
    virtual bool Matches(const Effect* effect) const = 0;
private:
    uint32_t currentIndex;
};

class MagicItemFindKeywordFunctor : public MagicItemFindFunctor {
public:
    explicit MagicItemFindKeywordFunctor(const BGSKeyword* keyword) : keyword(keyword) {}
    virtual bool Matches(const Effect* effect) const;
private:
    const BGSKeyword* keyword;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> class BSTSmartPointer { T* ptr; };

class FindEffectKeywordOnTargetFunctor : public MagicItemFindKeywordFunctor {
public:
    explicit FindEffectKeywordOnTargetFunctor(const BGSKeyword* keyword)
        : MagicItemFindKeywordFunctor(keyword), magicItem(0) {}
    BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>& activeEffect);
    MagicItem* magicItem;
};

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class Functor> BSContainer::ForEachResult ForEach(Functor& functor);
};

class ActiveEffectList {
public:
    template <class Functor> void ForEach(Functor& functor)
    {
        ++iterationDepth;
        effects.ForEach(functor);
        --iterationDepth;
    }
private:
    BSTArray<BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> effects;
    uint8_t iterationDepth;
};

class MagicTarget {
public:
    struct AddTargetData;
    virtual ~MagicTarget();
    virtual bool AddTarget(AddTargetData& data);
    virtual TESObjectREFR* GetTargetStatsObject();
    virtual bool MagicTargetIsActor() const;
    virtual bool IsInvulnerable() const;
    virtual void InvalidateCommandedActorEffect(ActiveEffect* effect);
    virtual bool CanAddActiveEffect() = 0;
    virtual ActiveEffectList* GetActiveEffectList() = 0;
    bool HasEffectWithKeyword(const BGSKeyword* keyword, MagicItem** item);
};

// src: PC_PDB_2019 0x140c6bdd0
bool MagicTarget::HasEffectWithKeyword(const BGSKeyword* keyword, MagicItem** item)
{
    FindEffectKeywordOnTargetFunctor find(keyword);
    ActiveEffectList* list = GetActiveEffectList();
    if (list)
        list->ForEach(find);
    if (item)
        *item = find.magicItem;
    return find.result.index < UINT32_MAX;
}
}   // namespace ns_MagicTarget_HasEffectWithKeyword

// @f4 0x140c6c7d0
namespace ns_MagicTarget_UpdateTarget {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> vtable.
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct ScrapFunctor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

extern void BSTArrayBase_ctor(BSTArrayBase* self) throw();
extern void BSTArrayBase_dtor(BSTArrayBase* self) throw();
extern bool BSTArrayBase_InitialReserve(BSTArrayBase* self, BSTArrayBase::IAllocatorFunctor& arFunctor, unsigned int auiReserveSize, unsigned int auiElemSize) throw();
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* self) throw();

struct BSTArrayIteratorBase {
    ~BSTArrayIteratorBase() throw() {}
};
template <class T> struct BSTArrayIterator : BSTArrayIteratorBase {
    T* current;
    explicit BSTArrayIterator(T* p) throw() : current(p) {}
    T& operator*() const throw() { return *current; }
    BSTArrayIterator& operator++() throw() {
        ++current;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const throw() { return current != other.current; }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> Iterator;
    Iterator begin() const throw() {
        T* first;
        if (!size)
            first = 0;
        else
            first = static_cast<T*>(this->data);
        return Iterator(first);
    }
    Iterator end() const throw() {
        T* last;
        if (!size)
            last = 0;
        else
            last = static_cast<T*>(this->data) + size;
        return Iterator(last);
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    BSScrapArray() throw() {
        this->allocator = 0;
        this->data = 0;
        this->capacity = 0;
        BSTArrayBase_ctor(this);
    }
    ~BSScrapArray() throw() {
        if (this->data) {
            BSScrapArrayAllocator_Deallocate(this);
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    void Reserve(uint32_t count) throw() {
        ScrapFunctor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        BSTArrayBase_InitialReserve(this, reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), count, sizeof(T));
    }
};

class ActiveEffect;
class TESObjectREFR;

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& h) { this->value = h.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;

class TESObjectREFR {
public:
    RefHandle GetHandle() throw();
};

class TaskQueueInterface {
public:
    void QueueRemoveActiveEffect(RefHandle ahTarget, ActiveEffect& arEffect) throw();
};
extern TaskQueueInterface* TaskQueueInterface_pInstance;

struct ActiveEffectList {
    BSTArray<ActiveEffect*, BSTArrayHeapAllocator> array;
    unsigned char visitors;
};

class MagicTarget;
struct UpdateTargetFunctor {
    float* pfSecondsElapsed;
    BSScrapArray<ActiveEffect*>* pRemoveEffects;
};
extern int lambda_52cab948_operator_call(UpdateTargetFunctor* self, ActiveEffect** arpEffect) throw();

class MagicTarget {
public:
    struct SpellDispelData;
    virtual ~MagicTarget();
    virtual void AddTarget();
    virtual TESObjectREFR* GetTargetStatsObject();
    virtual bool IsActor();
    virtual void Unk4();
    virtual void Unk5();
    virtual bool CanAddActiveEffect();
    virtual ActiveEffectList* GetActiveEffectList();
    SpellDispelData* pPostUpdateDispelList;
    unsigned char ucFlags;
    bool IsActorNoThrow() throw() { return IsActor(); }
    TESObjectREFR* GetTargetStatsObjectNoThrow() throw() { return GetTargetStatsObject(); }
    ActiveEffectList* GetActiveEffectListNoThrow() throw() { return GetActiveEffectList(); }
    void UpdateTarget(float afSecondsElapsed);
private:
    void DispelQueuedSpells() throw();
};

// src: PC_PDB_2019 0x140c6c7d0
void MagicTarget::UpdateTarget(float afSecondsElapsed) {
    if (IsActorNoThrow()) {
        Actor* actor = (Actor*)((char*)this - 0x110);
        if (!actor || !actor->pCurrentProcess)
            return;
    }
    ucFlags |= 1;
    BSScrapArray<ActiveEffect*> removeeffectA;
    removeeffectA.Reserve(32);
    {
        UpdateTargetFunctor functor = {&afSecondsElapsed, &removeeffectA};
        ActiveEffectList* list = GetActiveEffectListNoThrow();
        if (list) {
            ++list->visitors;
            for (BSTArrayIterator<ActiveEffect*> it = list->array.begin(), end = list->array.end(); it != end; ++it)
                if (lambda_52cab948_operator_call(&functor, &*it) != 1)
                    break;
            --list->visitors;
        }
    }
    for (BSTArrayIterator<ActiveEffect*> it = removeeffectA.begin(), end = removeeffectA.end(); it != end; ++it) {
        ActiveEffect* effect = *it;
        TESObjectREFR* ref = IsActorNoThrow() ? (TESObjectREFR*)((char*)this - 0x110) : 0;
        if (!ref)
            ref = GetTargetStatsObjectNoThrow();
        if (ref) {
            TaskQueueInterface* queue = TaskQueueInterface_pInstance;
            queue->QueueRemoveActiveEffect(ref->GetHandle(), *effect);
        }
    }
    ucFlags &= ~1;
    DispelQueuedSpells();
}
}   // namespace ns_MagicTarget_UpdateTarget

// @f4 0x140c6c9c0
namespace ns_MagicTarget_StartSpell {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class MagicTarget;
class MagicItem;
class NiNode;

// ActiveEffectReferenceEffectController: the hit effects of an active effect.  src: PC_PDB_2019 (32 bytes)
struct Unknown_Controller {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
};

// A magic effect active on a target.  src: PC_PDB_2019 (class ActiveEffect: BSIntrusiveRefCounted at 0x08, uiFlags at 0x84)
class ActiveEffect {
    friend class MagicTarget;

public:
    virtual ~ActiveEffect();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    bool IsInactive() const { return ((uiFlags >> 16) & 1) != 0; }

    uint32_t uiRefCount;
    Unknown_Controller HitEffectController;
    void* PersistentSound;
    uint32_t hCaster;
    void* spSourceNode;
    MagicItem* pSpell;
    void* pEffect;
    void* pTarget;
    void* pSource;
    void* pHitEffects;
    void* pDisplacementSpell;
    float fElapsedSeconds;
    float fDuration;
    float fMagnitude;
    uint32_t uiFlags;

protected:
    void UpdateEffect(float afElapsedTimeDelta);
};

// BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>.
class Unknown_EffectPtr {
public:
    Unknown_EffectPtr(const Unknown_EffectPtr& aRhs) : pObject(aRhs.pObject)
    {
        if (aRhs.pObject) {
            aRhs.pObject->IncRefCount();
        }
    }

    ActiveEffect* operator->() const { return pObject; }

    ActiveEffect* pObject;
};

// A position in the array.
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(Unknown_EffectPtr* item) : item(item) {}
    Unknown_EffectPtr*& Get() { return item; }
    Unknown_EffectPtr& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    Unknown_EffectPtr* item;
};

// BSContainer::ForEachResult
enum Unknown_Result {
    kStop = 0,
    kContinue = 1
};

class Unknown_DoneEffectGatherFunctor;

// BSTArrayHeapAllocator and BSTArrayBase constructors.  src: f4decomp_symbols.json
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();

class Unknown_Array;

// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator> destructor.
// src: f4decomp_symbols.json
void BSTArray_dtor_MagicTarget(Unknown_Array* array) throw();

// BSTArray<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown_Array()
    {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(this);
    }
    ~Unknown_Array() { BSTArray_dtor_MagicTarget(this); }

    Unknown_EffectPtr* Data() const { return static_cast<Unknown_EffectPtr*>(data); }

    Unknown_Iterator begin()
    {
        Unknown_EffectPtr* first = nullptr;
        if (size) {
            first = static_cast<Unknown_EffectPtr*>(data);
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end()
    {
        Unknown_EffectPtr* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown_EffectPtr*>(data) + size;
        }
        return Unknown_Iterator(last);
    }

    // BSTArray<BSTSmartPointer<ActiveEffect>>::ForEach<StartSpellHelpers::DoneEffectGatherFunctor>.  src: PC_PDB_2019 0x140c70eb0
    Unknown_Result BSTArray_ForEach_StartSpellHelpers_DoneEffectGatherFunctor(Unknown_DoneEffectGatherFunctor& functor);
};

// Gathers effects.  src: PC_PDB_2019 (StartSpellHelpers::EffectGatherFunctor, 24 bytes)
class Unknown_EffectGatherFunctor {
public:
    Unknown_Array Effects;
};

// Gathers the effects that are done.  src: PC_PDB_2019 (StartSpellHelpers::DoneEffectGatherFunctor)
class Unknown_DoneEffectGatherFunctor : public Unknown_EffectGatherFunctor {
};

// Gathers the active effects of one spell.  src: PC_PDB_2019 (StartSpellHelpers::SpellEffectGatherFunctor)
class Unknown_SpellEffectGatherFunctor : public Unknown_EffectGatherFunctor {
public:
    explicit Unknown_SpellEffectGatherFunctor(MagicItem* apSpell) { pSpell = apSpell; }

    MagicItem* pSpell;
};

// The active effects on a target.  src: PC_PDB_2019 ActiveEffectList
class ActiveEffectList {
public:
    void Remove(ActiveEffect& arEffect);

    Unknown_Array DataA;
    uint8_t ucIterating;
};

// src: PC_PDB_2019 TESObjectCELL
class TESObjectCELL {
public:
    NiNode* Get3D() const;
};

// src: PC_PDB_2019 TESObjectREFR (formType at 0x1a, parentCell at 0xb8; Actor currentProcess at 0x300)
class Unknown_Ref {
public:
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0a0();
    virtual void Unk0a8();
    virtual void Unk0b0();
    virtual void Unk0b8();
    virtual void Unk0c0();
    virtual void Unk0c8();
    virtual void Unk0d0();
    virtual void Unk0d8();
    virtual void Unk0e0();
    virtual void Unk0e8();
    virtual void Unk0f0();
    virtual void Unk0f8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1a0();
    virtual void Unk1a8();
    virtual void Unk1b0();
    virtual void Unk1b8();
    virtual void Unk1c0();
    virtual void Unk1c8();
    virtual void Unk1d0();
    virtual void Unk1d8();
    virtual void Unk1e0();
    virtual void Unk1e8();
    virtual void Unk1f0();
    virtual void Unk1f8();
    virtual void Unk200();
    virtual void Unk208();
    virtual void Unk210();
    virtual void Unk218();
    virtual void Unk220();
    virtual void Unk228();
    virtual void Unk230();
    virtual void Unk238();
    virtual void Unk240();
    virtual void Unk248();
    virtual void Unk250();
    virtual void Unk258();
    virtual void Unk260();
    virtual void Unk268();
    virtual void Unk270();
    virtual void Unk278();
    virtual void Unk280();
    virtual void Unk288();
    virtual void Unk290();
    virtual void Unk298();
    virtual void Unk2a0();
    virtual void Unk2a8();
    virtual void Unk2b0();
    virtual void Unk2b8();
    virtual void Unk2c0();
    virtual void Unk2c8();
    virtual void Unk2d0();
    virtual void Unk2d8();
    virtual void Unk2e0();
    virtual void Unk2e8();
    virtual void Unk2f0();
    virtual void Unk2f8();
    virtual void Unk300();
    virtual void Unk308();
    virtual void Unk310();
    virtual void Unk318();
    virtual void Unk320();
    virtual void Unk328();
    virtual void Unk330();
    virtual void Unk338();
    virtual void Unk340();
    virtual void Unk348();
    virtual void Unk350();
    virtual void Unk358();
    virtual void Unk360();
    virtual void Unk368();
    virtual void Unk370();
    virtual void Unk378();
    virtual void Unk380();
    virtual void Unk388();
    virtual void Unk390();
    virtual void Unk398();
    virtual void Unk3a0();
    virtual void Unk3a8();
    virtual void Unk3b0();
    virtual void Unk3b8();
    virtual void Unk3c0();
    virtual void Unk3c8();
    virtual void Unk3d0();
    virtual void Unk3d8();
    virtual void Unk3e0();
    virtual void Unk3e8();
    virtual void Unk3f0();
    virtual void Unk3f8();
    virtual void Unk400();
    virtual void Unk408();
    virtual void Unk410();
    virtual void Unk418();
    virtual void Unk420();
    virtual void Unk428();
    virtual void Unk430();
    virtual void Unk438();
    virtual void Unk440();
    virtual void Unk448();
    virtual void Unk450();
    virtual void Unk458();
    virtual NiNode* Unk460() const;

    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
    uint8_t unk1b;
    uint32_t unk1c;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    TESObjectCELL* parentCell;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    void* currentProcess;
};

// src: PC_PDB_2019 MagicTarget
class MagicTarget {
public:
    virtual ~MagicTarget();
    virtual void Unk08();
    virtual Unknown_Ref* Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual ActiveEffectList* Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50(ActiveEffect* apEffect);

    void StartSpell(MagicItem* apSpell);

    void* pPostUpdateDispelList;
    uint8_t ucFlags;
};

// The player.
extern Unknown_Ref* TESObjectREFR_pPlayerRefr;

struct Unknown_Settings;
extern Unknown_Settings* BSTSingletonSDMBase_pinstanceS_26;

// The value the player check reads at 0x1e0 of the object above.
struct Unknown_Settings {
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint32_t unk1e0;
};

// Updates the effects the spell already has on the target once its 3D is loaded; on the player, also removes the
// effects that are done.
// src: PC_PDB_2019 0x140c6c9c0
void MagicTarget::StartSpell(MagicItem* apSpell)
{
    Unknown_Ref* pTarget = Unk10();
    if (pTarget) {
        Unknown_Ref* pActor = pTarget->formType == 0x41 ? pTarget : nullptr;
        if ((!pActor || pActor->currentProcess) && pTarget->Unk460() && pTarget->parentCell && pTarget->parentCell->Get3D()) {
            Unknown_SpellEffectGatherFunctor gatherSpellEffects(apSpell);
            ActiveEffectList* pList = Unk38();
            if (pList) {
                ++pList->ucIterating;
                for (auto& effect : pList->DataA) {
                    if (effect.pObject && effect->pSpell == gatherSpellEffects.pSpell && !effect->IsInactive()) {
                        Unknown_Functor functor;
                        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
                        functor.allocator = &gatherSpellEffects.Effects;
                        uint32_t index = gatherSpellEffects.Effects.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), gatherSpellEffects.Effects.capacity, sizeof(Unknown_EffectPtr));
                        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
                        if (index != (uint32_t)-1) {
                            new (gatherSpellEffects.Effects.Data() + index) Unknown_EffectPtr(effect);
                        }
                    }
                }
                --pList->ucIterating;
            }
            for (uint32_t i = 0; i < gatherSpellEffects.Effects.size; ++i) {
                gatherSpellEffects.Effects.Data()[i]->UpdateEffect(0.0f);
            }
            if (pTarget == TESObjectREFR_pPlayerRefr && BSTSingletonSDMBase_pinstanceS_26->unk1e0 > 0) {
                Unknown_DoneEffectGatherFunctor gatherDoneEffects;
                ActiveEffectList* pDoneList = Unk38();
                if (pDoneList) {
                    ++pDoneList->ucIterating;
                    pDoneList->DataA.BSTArray_ForEach_StartSpellHelpers_DoneEffectGatherFunctor(gatherDoneEffects);
                    --pDoneList->ucIterating;
                }
                for (uint32_t i = 0; i < gatherDoneEffects.Effects.size; ++i) {
                    ActiveEffect* pEffect = gatherDoneEffects.Effects.Data()[i].pObject;
                    if (pEffect) {
                        ActiveEffectList* pEffectList = Unk38();
                        if (pEffectList) {
                            Unk50(pEffect);
                            pEffect->Unk18();
                            pEffectList->Remove(*pEffect);
                        }
                    }
                }
            }
        }
    }
}
}   // namespace ns_MagicTarget_StartSpell

// @f4 0x140c6d2f0
namespace ns_MagicTarget_FindActiveEffectByID {
template <class T0, class T1> class BSTArray;

namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// An active magic effect: its reference count and unique ID only.  src: PC_PDB_2019 (layout)
class ActiveEffect
{
public:
    virtual ~ActiveEffect();

    void IncRef() { _InterlockedIncrement(&iRefCount); }
    void DecRef()
    {
        if (!_InterlockedDecrement(&iRefCount))
            delete this;
    }

    volatile long iRefCount;     // 0x08
    char cPad0C[0x8C - 0x0C];
    unsigned short usUniqueID;   // 0x8C
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount;

// A reference to an object that counts its own references; assigning adds the new reference before it lets go of
// the old one.
template <class T, template <class> class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        if (pPtr)
            pPtr->DecRef();
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        T* pOld = pPtr;
        T* pNew = arOther.pPtr;
        if (pNew != pOld)
        {
            if (pNew)
                pNew->IncRef();
            pPtr = pNew;
            if (pOld)
                pOld->DecRef();
        }
        return *this;
    }

    T* pPtr;
};

// Keeps the active effect whose unique ID matches and stops the walk there.
class FindActiveEffectByIDFunctor
{
public:
    BSContainer::ForEachResult operator()(BSTSmartPointer<ActiveEffect>& arspEffect)
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        if (arspEffect.pPtr && arspEffect.pPtr->usUniqueID == usID)
        {
            spEffect = arspEffect;
            eResult = BSContainer::kStop;
        }
        return eResult;
    }

    explicit FindActiveEffectByIDFunctor(unsigned short ausID) : usID(ausID) {}

    unsigned short usID;
    BSTSmartPointer<ActiveEffect> spEffect;
};

// Iterator bookkeeping shared by the engine's containers (it has a destructor of its own).
class BSTIteratorBase
{
public:
    ~BSTIteratorBase() {}
};

template <class T>
class BSTArrayIterator : public BSTIteratorBase
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

template <>
class BSTArray<BSTSmartPointer<ActiveEffect>, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<BSTSmartPointer<ActiveEffect> > iterator;

    iterator begin() { return iterator(size == 0 ? 0 : (BSTSmartPointer<ActiveEffect>*)data); }
    iterator end() { return iterator(size == 0 ? 0 : (BSTSmartPointer<ActiveEffect>*)data + size); }

    // Hands each element to the functor until it stops. The game compiles this template member out of line in the
    // file and the caller's code depends on its body being visible.
    template <class F>
    BSContainer::ForEachResult ForEach(F& arFunctor)
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = arFunctor(*it);
            if (eResult != BSContainer::kContinue)
                break;
        }
        return eResult;
    }
};

// The list of a magic target's active effects, with a count of the walks in progress.  src: PC_PDB_2019 (layout)
class ActiveEffectList : public BSTArray<BSTSmartPointer<ActiveEffect>, BSTArrayHeapAllocator>
{
public:
    unsigned char ucIterating;   // 0x18
};

class MagicTarget
{
public:
    virtual ~MagicTarget();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual ActiveEffectList* GetActiveEffectList();   // +0x38

    ActiveEffect* FindActiveEffectByID(unsigned short ausID);
};

// src: PC_PDB_2019 0x140c6d2f0
// The active effect with a unique ID, or null.
ActiveEffect* MagicTarget::FindActiveEffectByID(unsigned short ausID)
{
    FindActiveEffectByIDFunctor kFunctor(ausID);
    ActiveEffectList* pList = GetActiveEffectList();
    if (pList)
    {
        ++pList->ucIterating;
        pList->ForEach(kFunctor);
        --pList->ucIterating;
    }
    return kFunctor.spEffect.pPtr;
}
}   // namespace ns_MagicTarget_FindActiveEffectByID
