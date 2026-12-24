// Functions of shared/tesforms/world/TESObjectCELL_Reference in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <windows.h>
#include "BSPointerHandle.h"
#include "MemoryManager.h"
#include "TESObjectREFR.h"
#include <memory>
#include <new>
#include <string.h>
#include "NiRefObject.h"
#include "BSUntypedPointerHandle_21_5.h"
#include <stdint.h>

// @f4 0x1403e3270
namespace ns_TESObjectCELL_GetFirstRefr_void {
struct TargetStruct
{
    uint8_t unk00[0x70];
    void* vtable;
    uint8_t unk78[8];
    uint32_t unk80;
};

extern "C" void* TESObjectCELL_GetFirstRefr_void(TargetStruct* self)
{
    if (self->unk80 > 0)
    {
        void** vtable_ptr = (void**)self->vtable;
        return vtable_ptr[0];
    }

    return nullptr;
}
}   // namespace ns_TESObjectCELL_GetFirstRefr_void

// @f4 0x1403e3290
namespace ns_TESObjectCELL_GetFirstRefr_char_bool {
extern unsigned char TESForm_RTTI_Type_Descriptor[], TESObject_RTTI_Type_Descriptor[];
extern "C" void* TESForm_GetFormByEditorID_char(const void*);
extern "C" void* TESObjectCELL_GetFirstRefr_TESObject_bool(void*, void*, bool);
void* TESObjectCELL_GetFirstRefr_char_bool(void* self, const char* id, bool skipDeleted) {

    void* form = TESForm_GetFormByEditorID_char(id);
    void* obj = __RTDynamicCast(form, 0, TESForm_RTTI_Type_Descriptor, TESObject_RTTI_Type_Descriptor, 0);
    if (!obj) return 0;
    return TESObjectCELL_GetFirstRefr_TESObject_bool(self, obj, skipDeleted);
}
}   // namespace ns_TESObjectCELL_GetFirstRefr_char_bool

// @f4 0x1403e3400
namespace ns_TESObjectCELL_GetFirstRefrType {
struct Form
{
    const void* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t inGameFlags;
    uint8_t type;
};

struct ReferenceHandle
{
    virtual ~ReferenceHandle();
    virtual void DeleteThis();

    long references;

    void Retain()
    {
        _InterlockedIncrement(&references);
    }

    void Release()
    {
        const long countMask = 0x3ff;
        if (((_InterlockedExchangeAdd(&references, -1) - 1) & countMask) == 0)
            DeleteThis();
    }
};

struct ObjectReference
{
    Form form;
    ReferenceHandle handle;
    uint64_t referenceStorage30;
    uint64_t referenceStorage38;
    uint64_t referenceStorage40;
    uint64_t referenceStorage48;
    uint64_t referenceStorage50;
    uint64_t referenceStorage58;
    uint64_t referenceStorage60;
    uint64_t referenceStorage68;
    uint64_t referenceStorage70;
    uint64_t referenceStorage78;
    uint64_t referenceStorage80;
    uint64_t referenceStorage88;
    uint64_t referenceStorage90;
    uint64_t referenceStorage98;
    uint64_t referenceStorageA0;
    uint64_t referenceStorageA8;
    uint64_t referenceStorageB0;
    uint64_t referenceStorageB8;
    uint64_t referenceStorageC0;
    uint64_t referenceStorageC8;
    uint64_t referenceStorageD0;
    uint64_t referenceStorageD8;
    Form* baseForm;

    bool IsDeleted() const
    {
        return (static_cast<uint8_t>(form.flags >> 5) & uint8_t(1)) != 0;
    }
};

struct ObjectReferencePtr
{
    ObjectReference* reference;

    void Retain(ObjectReference* object)
    {
        if (object)
            object->handle.Retain();
        reference = object;
    }

    void Release()
    {
        if (reference)
            reference->handle.Release();
    }
};

struct ReferenceCollection
{
    uint64_t collectionStorage00;
    uint64_t collectionStorage08;
    uint64_t collectionStorage10;
    uint64_t collectionStorage18;
    uint64_t collectionStorage20;
    uint64_t collectionStorage28;
    uint64_t collectionStorage30;
    uint64_t collectionStorage38;
    uint64_t collectionStorage40;
    uint64_t collectionStorage48;
    uint64_t collectionStorage50;
    uint64_t collectionStorage58;
    uint64_t collectionStorage60;
    uint64_t collectionStorage68;
    ObjectReferencePtr* references;
    uint32_t capacity;
    uint32_t allocationState;
    int32_t count;
};

void TESObjectCELL_CellRefLockEnter(ReferenceCollection* collection);
void TESObjectCELL_CellRefLockLeave(ReferenceCollection* collection);

ObjectReference* TESObjectCELL_GetFirstRefrType(ReferenceCollection* collection, uint8_t type, bool skipDeleted)
{
    TESObjectCELL_CellRefLockEnter(collection);
    ObjectReferencePtr result = {nullptr};
    for (ptrdiff_t index = collection->count - 1; index >= 0 && !result.reference; --index)
    {
        ObjectReferencePtr entry = collection->references[index];
        ObjectReference* reference = entry.reference;
        if (reference)
        {
            reference->handle.Retain();
            const Form* baseForm = reference->baseForm;
            if (baseForm && (!skipDeleted || !reference->IsDeleted()) && baseForm->type == type)
                result.Retain(reference);
            entry.Release();
        }
    }
    TESObjectCELL_CellRefLockLeave(collection);
    ObjectReference* reference = result.reference;
    result.Release();
    return reference;
}
}   // namespace ns_TESObjectCELL_GetFirstRefrType

// @f4 0x1403e3500
namespace ns_TESObjectCELL_RemoveDuplicateReferences {
struct RefCountBlock {
    virtual void unk00();
    virtual void unk08();
    long refCount;
};

struct Object {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    RefCountBlock refBlock;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    Object** array;
    uint64_t unk78;
    uint32_t count;
    uint32_t unk84;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    void* typeInfo;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    void* unk100;
};

struct TypeInfo {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
    uint8_t unk19;
    uint8_t unk1a;
};

extern void* pDoorMarker;
extern void* pTravelMarker;
extern void* pSplineEndpointMarker;

void TESObjectCELL_CellRefLockEnter(Object* obj);
void TESObjectCELL_CellRefLockLeave(Object* obj);
void ExtraDataList_GetPrimitive(void* ptr);

int TESObjectCELL_RemoveDuplicateReferences(Object* obj)
{
    TESObjectCELL_CellRefLockEnter(obj);

    int index = (int)obj->count - 1;
    for (; index >= 0; --index) {
        Object* item = obj->array[index];
        if (item) {
            _InterlockedIncrement(&item->refBlock.refCount);

            void* typeInfo = item->typeInfo;
            if (typeInfo != pDoorMarker &&
                typeInfo != pTravelMarker &&
                typeInfo != pSplineEndpointMarker &&
                ((TypeInfo*)typeInfo)->unk1a != 0x35) {
                ExtraDataList_GetPrimitive(item->unk100);
            }

            RefCountBlock* refBlock = &item->refBlock;
            long remaining = _InterlockedDecrement(&refBlock->refCount);
            if ((remaining & 0x3ff) == 0) {
                refBlock->unk08();
            }
        }
    }

    TESObjectCELL_CellRefLockLeave(obj);
    return 0;
}
}   // namespace ns_TESObjectCELL_RemoveDuplicateReferences

// @f4 0x1403e3a40
namespace ns_TESObjectCELL_PerformCellNodeAttachHelper {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object;

struct Object
{
    uint8_t pad0[0xb8];
    void* mb8; // +0xb8
};

void* TESObjectCELL_PerformCellNodeAttach(void*, Object*, void*, int);

void* TESObjectCELL_PerformCellNodeAttachHelper(Object* apArg1, void* apArg2, unsigned char apArg3)
{
    if (apArg1->mb8 != 0)
    {
        return TESObjectCELL_PerformCellNodeAttach(apArg1->mb8, apArg1, apArg2, apArg3);
    }
    return apArg1->mb8;
}
}   // namespace ns_TESObjectCELL_PerformCellNodeAttachHelper

// @f4 0x1403e3ad0
namespace ns_TESObjectCELL_RemoveMovingRef {
// One tracked reference handle.
struct ReferenceHandle
{
    uint32_t value;
};

struct ReferenceSet
{
    uint8_t unk00[0x120];
    BSTArrayHeapAllocator pendingHeap;   // +0x120
    BSTArrayBase pending;                // +0x130

    uint32_t FindPending(const ReferenceHandle& handle) const
    {
        const uint32_t count = pending.size;
        uint32_t found = UINT32_MAX;
        for (uint32_t index = 0; index < count; ++index)
        {
            if (found != UINT32_MAX)
                break;
            if (static_cast<const ReferenceHandle*>(pendingHeap.data)[index].value == handle.value)
                found = index;
        }
        return found;
    }

    void RemovePendingAt(uint32_t index)
    {
        uint32_t following = pending.size - index - 1;
        uint32_t moveCount = following < 1 ? following : 1;
        pending.MoveItems(pendingHeap.data, index, pending.size - moveCount, moveCount, sizeof(ReferenceHandle));
        --pending.size;
    }
};

struct ReferenceTracker
{
    uint8_t unk00[0xd0];
    ReferenceSet* set;
};

extern __declspec(thread) int32_t etMemContextS_2;

// Remembers the thread's allocation context while another one is in force.
struct AllocationContext
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS_2;
        etMemContextS_2 = context;
    }

    void Leave() { etMemContextS_2 = previous; }
};

void TESObjectCELL_RemoveMovingRef(ReferenceTracker* tracker, const ReferenceHandle& handle)
{
    AllocationContext scope;
    scope.Enter(0x67);
    uint32_t index = tracker->set->FindPending(handle);
    if (index != UINT32_MAX)
        tracker->set->RemovePendingAt(index);
    scope.Leave();
}
}   // namespace ns_TESObjectCELL_RemoveMovingRef

// @f4 0x1403e3c00
namespace ns_TESObjectCELL_KillQueuedAttachSystem {
extern "C" {
    extern __declspec(thread) uint32_t etMemContextS_2;
    void BSTScatterTableBase_dtor_BGSLocation_4(void* p);
    void BSTArray_Clear_TESObjectCELL_Reference(void* p, bool freeMem);
    void BSTArrayBase_dtor(void* p);
    void BSTArrayHeapAllocator_dtor(void* p);
}

struct ScopedContextGuard {
    uint32_t prev;
    ScopedContextGuard(uint32_t ctx) : prev(etMemContextS_2) {
        etMemContextS_2 = ctx;
    }
    ~ScopedContextGuard() {
        etMemContextS_2 = prev;
    }
};

struct ArrayAllocDtor {
    BSTArrayHeapAllocator alloc;
    ~ArrayAllocDtor() {
        BSTArrayHeapAllocator_dtor(&alloc);
    }
};

struct ArrayBaseDtor {
    BSTArrayBase base;
    ~ArrayBaseDtor() {
        BSTArrayBase_dtor(&base);
    }
};

struct QueuedArray {
    ArrayAllocDtor alloc;
    ArrayBaseDtor base;
    ~QueuedArray() {
        BSTArray_Clear_TESObjectCELL_Reference(this, true);
    }
};

struct QueuedScatterTable {
    uint8_t data[0x30];
    ~QueuedScatterTable() {
        BSTScatterTableBase_dtor_BGSLocation_4(this);
    }
};

struct QueuedCellAttaches {
    uint8_t pad00[0x08];
    QueuedArray attaches;
    uint8_t pad20[0x08];
    QueuedScatterTable table;
};

extern "C" QueuedCellAttaches* BSTSingletonSDMBase_pinstanceS_69;

class TESObjectCELL {
private:
    static void KillQueuedAttachSystem();
};

// src: PC_PDB_2019 0x1403e3c00
void TESObjectCELL::KillQueuedAttachSystem() {
    ScopedContextGuard guard(0x67);
    if (BSTSingletonSDMBase_pinstanceS_69) {
        BSTSingletonSDMBase_pinstanceS_69->~QueuedCellAttaches();
        BSTSingletonSDMBase_pinstanceS_69 = 0;
    }
}
}   // namespace ns_TESObjectCELL_KillQueuedAttachSystem

// @f4 0x1403e3d30
namespace ns_QueuedNodeAttaches_QueueAttach {
// Handle to a reference (ObjectRefHandle).
struct RefHandle
{
    RefHandle() : value(0) {}

    uint32_t value;
};

class Actor;

// One tracked actor: its handle and a flag.
struct TrackedActor
{
    TrackedActor(Actor* actor, bool flag);

    RefHandle handle;  // 0x00
    bool flag;         // 0x04
};

// The actor's process data; 0x28 holds its middle-high part.
struct ActorProcess
{
    uint8_t pad00[0x28];
    void* middleHigh;  // 0x28
};

// An actor: slot 140 returns its process data.
class Actor
{
public:
    virtual void Function000();
    virtual void Function001();
    virtual void Function002();
    virtual void Function003();
    virtual void Function004();
    virtual void Function005();
    virtual void Function006();
    virtual void Function007();
    virtual void Function008();
    virtual void Function009();
    virtual void Function010();
    virtual void Function011();
    virtual void Function012();
    virtual void Function013();
    virtual void Function014();
    virtual void Function015();
    virtual void Function016();
    virtual void Function017();
    virtual void Function018();
    virtual void Function019();
    virtual void Function020();
    virtual void Function021();
    virtual void Function022();
    virtual void Function023();
    virtual void Function024();
    virtual void Function025();
    virtual void Function026();
    virtual void Function027();
    virtual void Function028();
    virtual void Function029();
    virtual void Function030();
    virtual void Function031();
    virtual void Function032();
    virtual void Function033();
    virtual void Function034();
    virtual void Function035();
    virtual void Function036();
    virtual void Function037();
    virtual void Function038();
    virtual void Function039();
    virtual void Function040();
    virtual void Function041();
    virtual void Function042();
    virtual void Function043();
    virtual void Function044();
    virtual void Function045();
    virtual void Function046();
    virtual void Function047();
    virtual void Function048();
    virtual void Function049();
    virtual void Function050();
    virtual void Function051();
    virtual void Function052();
    virtual void Function053();
    virtual void Function054();
    virtual void Function055();
    virtual void Function056();
    virtual void Function057();
    virtual void Function058();
    virtual void Function059();
    virtual void Function060();
    virtual void Function061();
    virtual void Function062();
    virtual void Function063();
    virtual void Function064();
    virtual void Function065();
    virtual void Function066();
    virtual void Function067();
    virtual void Function068();
    virtual void Function069();
    virtual void Function070();
    virtual void Function071();
    virtual void Function072();
    virtual void Function073();
    virtual void Function074();
    virtual void Function075();
    virtual void Function076();
    virtual void Function077();
    virtual void Function078();
    virtual void Function079();
    virtual void Function080();
    virtual void Function081();
    virtual void Function082();
    virtual void Function083();
    virtual void Function084();
    virtual void Function085();
    virtual void Function086();
    virtual void Function087();
    virtual void Function088();
    virtual void Function089();
    virtual void Function090();
    virtual void Function091();
    virtual void Function092();
    virtual void Function093();
    virtual void Function094();
    virtual void Function095();
    virtual void Function096();
    virtual void Function097();
    virtual void Function098();
    virtual void Function099();
    virtual void Function100();
    virtual void Function101();
    virtual void Function102();
    virtual void Function103();
    virtual void Function104();
    virtual void Function105();
    virtual void Function106();
    virtual void Function107();
    virtual void Function108();
    virtual void Function109();
    virtual void Function110();
    virtual void Function111();
    virtual void Function112();
    virtual void Function113();
    virtual void Function114();
    virtual void Function115();
    virtual void Function116();
    virtual void Function117();
    virtual void Function118();
    virtual void Function119();
    virtual void Function120();
    virtual void Function121();
    virtual void Function122();
    virtual void Function123();
    virtual void Function124();
    virtual void Function125();
    virtual void Function126();
    virtual void Function127();
    virtual void Function128();
    virtual void Function129();
    virtual void Function130();
    virtual void Function131();
    virtual void Function132();
    virtual void Function133();
    virtual void Function134();
    virtual void Function135();
    virtual void Function136();
    virtual void Function137();
    virtual void Function138();
    virtual void Function139();
    virtual ActorProcess* GetProcess();

    RefHandle TESObjectREFR_GetHandle();
};

inline TrackedActor::TrackedActor(Actor* actor, bool flag) : handle(actor->TESObjectREFR_GetHandle()), flag(flag)
{
}

// Array of tracked actors.
struct TrackedActorArray
{
    void* data;
    uint32_t capacity;
    uint32_t size;
};

int Find_TESObjectCELL_Reference_2(TrackedActorArray* array, const RefHandle& handle, bool (*matches)(const TrackedActor&, const RefHandle&));
TrackedActor* BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_Reserve(TrackedActorArray* array);
void LockChildAccess_NiNode(void* middleHigh);
bool QueuedNodeAttaches_FindAttachData_address(const TrackedActor& entry, const RefHandle& handle);

// Keeps a list of tracked actors at 0x10.
struct ActorTracker
{
    uint8_t pad00[0x10];
    TrackedActorArray actors;  // 0x10

    void QueuedNodeAttaches_QueueAttach(Actor* actor, bool flag);
};

// Starts tracking an actor unless it is already in the list.
void ActorTracker::QueuedNodeAttaches_QueueAttach(Actor* actor, bool flag)
{
    if (Find_TESObjectCELL_Reference_2(&actors, actor->TESObjectREFR_GetHandle(), QueuedNodeAttaches_FindAttachData_address) == -1)
    {
        TrackedActor entry(actor, flag);
        ActorProcess* process = actor->GetProcess();
        if (process->middleHigh)
        {
            LockChildAccess_NiNode(process->middleHigh);
        }
        TrackedActor* slot = BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_Reserve(&actors);
        if (slot)
        {
            slot->handle = entry.handle;
            slot->flag = entry.flag;
        }
    }
}
}   // namespace ns_QueuedNodeAttaches_QueueAttach

// @f4 0x1403e3dd0
namespace ns_QueuedNodeAttaches_UnqueueAttach {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle; the copy keeps the handle out of registers as in the game)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

class TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

extern const BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull;   // the invalid reference handle

struct BSTObjectArenaScrapAlloc
{
    void* pAllocator;
};

// Objects stored in pages of PAGE_SIZE, each page ending with the link to the next.
// src: PC_PDB_2019 (BSTObjectArena<T, Allocator, PAGE_SIZE>)
template <class T, class Allocator, int PAGE_SIZE>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        char* Begin() { return kItems; }
        char* End() { return kItems + sizeof(T) * PAGE_SIZE; }

        char kItems[sizeof(T) * PAGE_SIZE];
        Page* pNext;
    };

    class iterator
    {
    public:
        iterator(char* apPos, Page* apPage) : pPos(apPos), pPage(apPage) {}
        iterator(const iterator& arRhs) : pPos(arRhs.pPos), pPage(arRhs.pPage) {}

        bool operator!=(const iterator& arRhs) const { return pPos != arRhs.pPos; }
        T& operator*() const { return *reinterpret_cast<T*>(pPos); }
        iterator& operator++()
        {
            pPos += sizeof(T);
            if (pPos >= pPage->End())
            {
                pPage = pPage->pNext;
                if (pPage)
                    pPos = pPage->Begin();
            }
            return *this;
        }

        char* pPos;
        Page* pPage;
    };

    // The add position, moved to the next page when the current one is full.
    char* QAddPos() const
    {
        char* pPos = pCurrAddPos;
        if (pCurr && pPos >= pCurr->End() && pCurr->pNext)
            pPos = pCurr->pNext->Begin();
        return pPos;
    }

    iterator begin() const { return pCurrHeadPos == pCurrAddPos ? end() : iterator(pHead ? pCurrHeadPos : 0, pHead); }
    iterator end() const { return iterator(QAddPos(), 0); }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

namespace
{
    // A node attach waiting for its reference: the reference's handle and the attach data.
    struct QueuedAttach
    {
        BSPointerHandle<TESObjectREFR> hRef;    // 00
        unsigned int uiData;                    // 04
    };

    // src: PC_PDB_2019 (QueuedNodeAttaches, in TESObjectCELL_Reference.cpp)
    class QueuedNodeAttaches
    {
    public:
        void UnqueueAttach(TESObjectREFR& aChildRef);

        void* pVtable;                                                          // 00
        BSTObjectArena<QueuedAttach, BSTObjectArenaScrapAlloc, 128> kQueue;     // 08
    };

    // Drops the queued attach of a reference: its handle becomes the invalid handle.
    // src: PC_PDB_2019 0x1403e3dd0
    void QueuedNodeAttaches::UnqueueAttach(TESObjectREFR& aChildRef)
    {
        const BSPointerHandle<TESObjectREFR> handle = aChildRef.GetHandle();
        BSTObjectArena<QueuedAttach, BSTObjectArenaScrapAlloc, 128>::iterator it = kQueue.begin();
        const BSTObjectArena<QueuedAttach, BSTObjectArenaScrapAlloc, 128>::iterator itEnd = kQueue.end();
        for (; it != itEnd; ++it)
        {
            if ((*it).hRef.kHandle.uiBits == handle.kHandle.uiBits)
            {
                (*it).hRef = BSUntypedPointerHandle_21_5_hNull;
                return;
            }
        }
    }
}
}   // namespace ns_QueuedNodeAttaches_UnqueueAttach

// @f4 0x1403e3eb0
namespace ns_QueuedNodeAttaches_FindAttachData {
// Same code as 0x1400be580 (matched). Original name unknown.
bool QueuedNodeAttaches_FindAttachData(const unsigned int* left, const unsigned int* right)
{
    return *left == *right;
}
}   // namespace ns_QueuedNodeAttaches_FindAttachData

// @f4 0x1403e3ec0
namespace ns_QueuedCellAttachManager_ctor {
class BSTArrayHeapAllocator_ctor_ : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_ctor_() throw();
};

struct BSTArrayBase_ctor_ : public BSTArrayBase
{
    BSTArrayBase_ctor_() throw();
};

template <class T>
class BSTArray_1403e3ec0 : public BSTArrayHeapAllocator_ctor_, public BSTArrayBase_ctor_
{
public:
    BSTArray_1403e3ec0() throw() {}
};

class Singleton;
extern Singleton* BSTSingletonSDMBase_pinstanceS_69;
extern char BSTScatterTableKernel_deadbeef_86[];

struct Registrar
{
    explicit Registrar(Singleton* self) throw() { BSTSingletonSDMBase_pinstanceS_69 = self; }

    char pad00[8];
};

class Singleton : public Registrar
{
public:
    Singleton() throw();

    BSTArray_1403e3ec0<void*> array;    // 0x08
    char pad20[0xc];
    uint32_t value2c[2];                // 0x2c
    uint32_t value34;                   // 0x34
    void* table;                        // 0x38
    char pad40[8];
    uint64_t value48;                   // 0x48
    uint32_t value50;                   // 0x50
};

Singleton::Singleton() throw() : Registrar(this)
{
    value2c[0] = value2c[1] = 0;
    value34 = 0;
    table = BSTScatterTableKernel_deadbeef_86;
    value48 = 0;
    value50 = 0;
}
}   // namespace ns_QueuedCellAttachManager_ctor

// @f4 0x1403e3f20
namespace ns_QueuedCellAttachManager_Clear {
struct ClearableTable;

struct Object {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    uint32_t lock;
};
void QueuedCellAttachManager_ClearImpl(ClearableTable*);

void QueuedCellAttachManager_Clear(Object* object)
{
    uint32_t* spinLock = &object->lock;
    uint32_t spinCount = 0;
    while (_InterlockedCompareExchange((long*)spinLock, 1, 0) != 0)
    {
        if (spinCount < 10000)
        {
            ++spinCount;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
    _mm_mfence();
    QueuedCellAttachManager_ClearImpl(reinterpret_cast<ClearableTable*>(object));
    if (spinLock != 0)
    {
        _mm_mfence();
        _InterlockedExchange((long*)spinLock, 0);
    }
}
}   // namespace ns_QueuedCellAttachManager_Clear

// @f4 0x1403e4140
namespace ns_QueuedCellAttachManager_UnqueueAttach_TESObjectREFR_NiPointer_NiNode {
struct State {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    long lock;
};

void QueuedCellAttachManager_UnqueueAttachImpl(State* object, void* arg2, void* arg3);

void QueuedCellAttachManager_UnqueueAttach_TESObjectREFR_NiPointer_NiNode(State* object, void* arg2, void* arg3)
{
    long* lock = &object->lock;
    uint32_t spinCount = 0;
    while (_InterlockedCompareExchange(lock, 1, 0) != 0) {
        if (spinCount < 10000) {
            ++spinCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();

    QueuedCellAttachManager_UnqueueAttachImpl(object, arg2, arg3);

    if (lock) {
        _mm_mfence();
        _InterlockedExchange(lock, 0);
    }
}
}   // namespace ns_QueuedCellAttachManager_UnqueueAttach_TESObjectREFR_NiPointer_NiNode

// @f4 0x1403e4660
namespace ns_QueuedCellAttachManager_ClearImpl {
struct ClearEntry {
    uint32_t key;
    uint32_t unk04;
    void* value;
};

struct ClearableTable {
    uint8_t unk00[0x08];
    uint8_t unk08[0x24];
    uint32_t count;
    uint32_t unk30;
    uint32_t unk34;
    uint8_t unk38[0x10];
    ClearEntry* buckets;
};

void BSTArray_Clear_TESObjectCELL_Reference(void* obj, bool flag);
void BSTScatterTableKernel_NoOpFunctor_BGSLocation(uint32_t* key, uint32_t* value);

void QueuedCellAttachManager_ClearImpl(ClearableTable* table)
{
    BSTArray_Clear_TESObjectCELL_Reference(&table->unk08, true);

    ClearEntry* entry = table->buckets;
    uint32_t remaining;
    if (entry != 0) {
        remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->value != 0) {
                    uint32_t key = entry->key;
                    BSTScatterTableKernel_NoOpFunctor_BGSLocation(&key, &entry->unk04);
                    entry->value = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
    } else {
        remaining = 0;
        table->count = 0;
    }
    table->unk30 = table->count;
    table->unk34 = table->count;
}
}   // namespace ns_QueuedCellAttachManager_ClearImpl

// @f4 0x1403e46f0
namespace ns_QueuedCellAttachManager_QueueAttachImpl {
class NiNode : public NiRefObject {
public:
  void Release() {
    if (!_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)))
      DeleteThis();
  }
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer(const NiPointer &other) : ptr(other.ptr) {
    T *object = other.ptr;
    if (object)
      object->IncRefCount();
    ptr = object;
  }
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
extern RefHandle *TESObjectREFR_GetHandle(TESObjectREFR *, RefHandle *) throw();
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned &, unsigned, unsigned) throw();
extern void BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_dtor(void *) throw();
extern void LockChildAccess_NiNode(NiNode &) throw();

namespace {
class QueuedAttachData;
struct AttachArena {
  struct Page;
  Page *firstPage;
  Page **nextPage;
  Page *currentPage;
  QueuedAttachData *nextItem;
  QueuedAttachData *end;
  QueuedAttachData *freeList;
  unsigned count;
  AttachArena()
      : firstPage(0), nextPage(&firstPage), currentPage(0), nextItem(0), end(0),
        freeList(0), count(0) {}
  ~AttachArena() { BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_dtor(this); }
};
class QueuedNodeAttaches {
  NiPointer<NiNode> parent;
  QueuedAttachData *firstAttach;
  AttachArena attaches;

public:
  explicit QueuedNodeAttaches(const NiPointer<NiNode> &node)
      : parent(node), firstAttach(0) {}
  static void *operator new(size_t size) throw() {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
  static void operator delete(void *storage) {
    MemoryManager::Instance().Deallocate(storage, false);
  }
  void QueueAttach(TESObjectREFR &, bool) throw();
};
typedef std::unique_ptr<QueuedNodeAttaches> Attachment;
struct AttachArray : BSTArrayHeapAllocator, BSTArrayBase {
  Attachment &operator[](unsigned i) const {
    return static_cast<Attachment *>(data)[i];
  }
  const Attachment *items() const {
    return static_cast<const Attachment *>(data);
  }
  template <class Predicate>
  unsigned find(const NiPointer<NiNode> &node, Predicate &predicate) const {
    unsigned uilistIndex = ~0u;
    const unsigned count = size;
    for (unsigned i = 0; i < count && uilistIndex == ~0u; ++i) {
      if (predicate(items()[i], node))
        uilistIndex = i;
    }
    return uilistIndex;
  }
  void append(Attachment &&value) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    unsigned index = AddUninitialized(allocator, capacity, sizeof(Attachment));
    new (static_cast<Attachment *>(data) + index) Attachment(std::move(value));
  }
};
class CellIndex {
  unsigned allocatorState[8];
  void *entries;
  struct NoOpPreviousValueFunctor {};
  bool BSTScatterTableKernel_SetAt_BGSLocation_4(void *, unsigned, const RefHandle &, const unsigned &,
                     NoOpPreviousValueFunctor &) throw();
  void BSTScatterTableBase_Rehash_BGSLocation_4() throw();

public:
  static unsigned Hash(const RefHandle &key) {
    unsigned hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(hash, key.iBits, 0);
    return hash;
  }
  void set(const RefHandle &key, const unsigned &value) {
    unsigned crc = Hash(key);
    NoOpPreviousValueFunctor previous;
    while (!BSTScatterTableKernel_SetAt_BGSLocation_4(entries, crc, key, value, previous))
      BSTScatterTableBase_Rehash_BGSLocation_4();
  }
};
class QueuedCellAttachManager {
  void *queueState;
  AttachArray lists;
  void *pendingState;
  CellIndex byChild;
  static bool FindAttachList(const Attachment &,
                             const NiPointer<NiNode> &) throw();
  void QueueAttachImpl(const NiPointer<NiNode> &apParentNode,
                       TESObjectREFR &aChildRef,
                       bool aRunMultiboundTest) throw();
};
// src: PC_PDB_2019 0x1403e46f0
void QueuedCellAttachManager::QueueAttachImpl(
    const NiPointer<NiNode> &apParentNode, TESObjectREFR &aChildRef,
    bool aRunMultiboundTest) throw() {
  unsigned uilistIndex = lists.find(apParentNode, FindAttachList);
  if (uilistIndex == ~0u) {
    Attachment list(new QueuedNodeAttaches(apParentNode));
    uilistIndex = lists.size;
    lists.append(std::move(list));
    if (apParentNode.ptr)
      LockChildAccess_NiNode(*apParentNode.ptr);
  }
  lists[uilistIndex]->QueueAttach(aChildRef, aRunMultiboundTest);
  RefHandle handle;
  byChild.set(*TESObjectREFR_GetHandle(&aChildRef, &handle), uilistIndex);
}
} // namespace
}   // namespace ns_QueuedCellAttachManager_QueueAttachImpl

// @f4 0x1403e4940
namespace ns_QueuedCellAttachManager_UnqueueAttachImpl {
// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(const NiPointer& arPointer) { return *this = arPointer.m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (class NiNode)
class NiNode : public NiRefObject
{
};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// src: PC_PDB_2019 (class TESObjectREFR)
class TESObjectREFR
{
public:
    ObjectRefHandle GetHandle();
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (BSTHashMap<ObjectRefHandle, unsigned int>: the capacity at 0x0c, the free count at 0x10,
// the end-of-chain entry at 0x18, the entries at 0x28)
class RefIndexMap
{
public:
    struct Entry
    {
        ObjectRefHandle kKey;
        unsigned int uiValue;
        Entry* pNext;
    };

    // The entry of the key, or null.
    __forceinline Entry* Find(const ObjectRefHandle& arKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, arKey.iBits, 0);
        Entry* pFound = 0;
        if (pEntries)
        {
            Entry* pEntry = &pEntries[uiCRC & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey.iBits == arKey.iBits)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    // Copies the key's value to aruiValue; whether the key is in the map.
    __forceinline bool GetAt(const ObjectRefHandle& arKey, unsigned int& aruiValue) const
    {
        Entry* pEntry = Find(arKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            aruiValue = pEntry->uiValue;
        return bFound;
    }

    // Removes the key's entry; the next entry of its chain moves into its place.
    __forceinline void Remove(const ObjectRefHandle& arKey)
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, arKey.iBits, 0);
        if (!pEntries)
            return;
        Entry* pEntry = &pEntries[uiCRC & (uiCapacity - 1)];
        if (!pEntry->pNext)
            return;
        Entry* pPrevious = 0;
        do
        {
            if (pEntry->kKey.iBits == arKey.iBits)
            {
                Entry* pNext = pEntry->pNext;
                if (pNext == pSentinel)
                {
                    if (pPrevious)
                        pPrevious->pNext = pSentinel;
                    pEntry->pNext = 0;
                }
                else
                {
                    pEntry->pNext = 0;
                    memcpy_s(pEntry, sizeof(Entry), pNext, sizeof(Entry));
                    pNext->pNext = 0;
                }
                ++uiFree;
                return;
            }
            pPrevious = pEntry;
            pEntry = pEntry->pNext;
        } while (pEntry != pSentinel);
    }

    char cData00[0x0c];
    unsigned int uiCapacity;   // 0x0c
    unsigned int uiFree;       // 0x10
    char cData14[0x04];
    Entry* pSentinel;          // 0x18
    char cData20[0x08];
    Entry* pEntries;           // 0x28
};

namespace
{
    // src: PC_PDB_2019 (class QueuedNodeAttaches: the node the queued references attach to)
    class QueuedNodeAttaches
    {
    public:
        void UnqueueAttach(TESObjectREFR& arRef);

        NiPointer<NiNode> spNode;   // 0x00
    };

    // src: PC_PDB_2019 (class QueuedCellAttachManager)
    class QueuedCellAttachManager
    {
    private:
        void UnqueueAttachImpl(TESObjectREFR& aChildRef, NiPointer<NiNode>& arspTargetParent);

        void* pUnknown00;
        std::unique_ptr<QueuedNodeAttaches>* pAttachLists;  // 0x08: BSTArray<std::unique_ptr<QueuedNodeAttaches>>
        unsigned int uiAttachCapacity;       // 0x10
        char cData14[0x04];
        unsigned int uiAttachCount;          // 0x18
        char cData1C[0x04];
        RefIndexMap kRefIndexMap;            // 0x20: each reference's index in the attach lists
    };
}

// Takes a reference out of its queued attach list and hands back the node it was to attach to.
// src: PC_PDB_2019 0x1403e4940
void QueuedCellAttachManager::UnqueueAttachImpl(TESObjectREFR& aChildRef, NiPointer<NiNode>& arspTargetParent)
{
    arspTargetParent = 0;
    const ObjectRefHandle refHandle = aChildRef.GetHandle();
    unsigned int uiIndex;
    if (kRefIndexMap.GetAt(refHandle, uiIndex) && uiIndex <= uiAttachCount)
    {
        const std::unique_ptr<QueuedNodeAttaches>& rpAttaches = pAttachLists[uiIndex];
        arspTargetParent = rpAttaches->spNode;
        rpAttaches->UnqueueAttach(aChildRef);
        kRefIndexMap.Remove(refHandle);
    }
}
}   // namespace ns_QueuedCellAttachManager_UnqueueAttachImpl

// @f4 0x1403e4af0
namespace ns_QueuedCellAttachManager_FindAttachList {
struct RefCounted {
    void* vtable;
    long refCount;
};

extern "C" bool QueuedCellAttachManager_FindAttachList(void** self, void** other)
{
    RefCounted* obj = *reinterpret_cast<RefCounted**>(*self);
    RefCounted* acquired = nullptr;
    if (obj != nullptr) {
        acquired = obj;
        _InterlockedIncrement(&acquired->refCount);
    }
    bool equal = (*other == acquired);
    if (acquired != nullptr) {
        if (_InterlockedDecrement(&acquired->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(acquired);
            reinterpret_cast<void(*)(RefCounted*)>(vtbl[1])(acquired);
        }
    }
    return equal;
}
}   // namespace ns_QueuedCellAttachManager_FindAttachList

// @f4 0x1403e4b40
namespace ns_QueuedCellAttachManager_RunCellAttachJob {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class RefCounted
{
public:
    virtual void Unk00();
    virtual void DeleteThis();      // 0x08

    volatile long refCount;
};

inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

struct Member_BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_dtor
{
    char pad[0x10];
    ~Member_BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_dtor() throw();
};

struct Ptr
{
    RefCounted* object;

    ~Ptr() throw()
    {
        RefCounted* p = object;
        if (p && AtomicDecrement(&p->refCount) == 0)
            p->DeleteThis();
    }
};

struct Node
{
    Ptr object;           // 0x00
    char pad08[8];
    Member_BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_dtor member;    // 0x10

    static void operator delete(void* p) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(p, false);
    }
};

void QueuedNodeAttaches_PerformAttaches(Node* node) throw();

void QueuedCellAttachManager_RunCellAttachJob(Node* node)
{
    QueuedNodeAttaches_PerformAttaches(node);
    delete node;
}
}   // namespace ns_QueuedCellAttachManager_RunCellAttachJob

// @f4 0x1403e4bb0
namespace ns_lambda_929c5b2e_operator_call {
struct RefCounted {
    void** vtable;
    long refCount;
};

struct Target {
    void** vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    RefCounted ref;
};

struct Secondary {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
    uint8_t unk19;
    uint8_t kind;
};

struct Block {
    uint32_t value;
    uint32_t code;
};
struct RefrRef { Target* p0; };

extern "C" void* tes_2;

extern "C" bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(Block* block, RefrRef* result);
extern "C" Secondary* TESForm_GetFormByNumericID(uint32_t code);
extern "C" bool TES_IsCellLoaded(void* global, Secondary* cell, int zero);
extern "C" void TESObjectCELL_AddAnimatedRef(Secondary* cell, Target* refr);
extern "C" void TESObjectCELL_RemoveAnimatedRef(Secondary* cell, uint32_t* value, Target* refr, int zero);
extern "C" void TESObjectCELL_AddMovingRef(Secondary* cell, uint32_t* value);
extern "C" void TESObjectCELL_RemoveMovingRef(Secondary* cell, uint32_t* value);

int lambda_929c5b2e_operator_call(void* unused, Block* block, uint32_t flags)
{
    RefrRef targetSlot;
    targetSlot.p0 = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(block, &targetSlot);
    Secondary* cell = TESForm_GetFormByNumericID(block->code);
        Secondary* valid = cell;
    if (cell == 0 || cell->kind != 0x3f)
        valid = 0;

    RefrRef target = targetSlot;
    if (target.p0 != 0)
    {
        if (TES_IsCellLoaded(tes_2, valid, 0))
        {
            if (((void* (*)(Target*))target.p0->vtable[140])(target.p0) != 0)
            {
                if (flags & 1)
                    TESObjectCELL_AddAnimatedRef(valid, target.p0);
                if (flags & 2)
                {
                    uint32_t value = block->value;
                    TESObjectCELL_RemoveAnimatedRef(valid, &value, target.p0, 0);
                }
                if (flags & 4)
                {
                    uint32_t value = block->value;
                    TESObjectCELL_AddMovingRef(valid, &value);
                }
                if (flags & 8)
                {
                    uint32_t value = block->value;
                    TESObjectCELL_RemoveMovingRef(valid, &value);
                }
            }
        }

        RefCounted* ref = &target.p0->ref;
        if ((_InterlockedDecrement(&ref->refCount) & 0x3ff) == 0)
            ((void (*)(RefCounted*))ref->vtable[1])(ref);
    }

    return 1;
}
}   // namespace ns_lambda_929c5b2e_operator_call

// @f4 0x1403e4cc0
namespace ns_lambda_929c5b2e_helper_func_cdecl {
uint64_t lambda_929c5b2e_operator_call(uint32_t, uint64_t, uint32_t);

uint64_t lambda_929c5b2e_helper_func_cdecl(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint32_t value1;
        uint32_t value2;
    };
    LocalHelperState1 localState1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1);
    localState1.value1 = value1;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0x4);
    localState1.value2 = value3;
    const uint64_t callResult1 = lambda_929c5b2e_operator_call(0, reinterpret_cast<uintptr_t>(&localState1), static_cast<uint32_t>(arg2));
    return callResult1;
}
}   // namespace ns_lambda_929c5b2e_helper_func_cdecl

// @f4 0x1403e4d00
namespace ns_IsValidAnimRef {
class Arg1;

class Arg1
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
	virtual void V77();
	virtual void V78();
	virtual void V79();
	virtual void V80();
	virtual void V81();
	virtual void V82();
	virtual void V83();
	virtual void V84();
	virtual void V85();
	virtual void V86();
	virtual void V87();
	virtual void V88();
	virtual void V89();
	virtual void V90();
	virtual void V91();
	virtual void V92();
	virtual void V93();
	virtual void V94();
	virtual void V95();
	virtual void V96();
	virtual void V97();
	virtual void V98();
	virtual void V99();
	virtual void V100();
	virtual void V101();
	virtual void V102();
	virtual void V103();
	virtual void V104();
	virtual void V105();
	virtual void V106();
	virtual void V107();
	virtual void V108();
	virtual void V109();
	virtual void V110();
	virtual void V111();
	virtual void V112();
	virtual void V113();
	virtual void V114();
	virtual void V115();
	virtual void V116();
	virtual void V117();
	virtual void V118();
	virtual void V119();
	virtual void V120();
	virtual void V121();
	virtual void V122();
	virtual void V123();
	virtual void V124();
	virtual void V125();
	virtual void V126();
	virtual void V127();
	virtual void V128();
	virtual void V129();
	virtual void V130();
	virtual void V131();
	virtual void V132();
	virtual void V133();
	virtual void V134();
	virtual void V135();
	virtual void V136();
	virtual void V137();
	virtual void V138();
	virtual void V139();
	virtual unsigned __int64 V140();
};

unsigned char IsValidAnimRef(unsigned __int64 auiArg0, Arg1* apArg1)
{
	if (auiArg0)
	{
	if (apArg1)
	{
	unsigned __int64 r0 = apArg1->V140();
	unsigned __int64 v0 = r0;
	if (v0)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace ns_IsValidAnimRef

// @f4 0x1403e4e90
namespace ns_lambda_da515d7c_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_da515d7c_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(static_cast<char*>(BSTSingletonSDMBase_pinstanceS) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_da515d7c_operator_call

// @f4 0x1403e4f10
namespace ns_lambda_1ae13d19_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_1ae13d19_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_2) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_1ae13d19_operator_call

// @f4 0x1403e4f90
namespace ns_lambda_4a3854ac_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_28;

void BSResource_Streamer_RescheduleEntry_ModelLoader(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_4a3854ac_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_ModelLoader(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_28) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_4a3854ac_operator_call
