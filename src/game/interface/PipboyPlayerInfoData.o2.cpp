// Functions of game/interface/PipboyPlayerInfoData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTEventSource.h"
#include <windows.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140c3e0a0
namespace ns_BGSInventoryList_ForEach_lambda_b416b61a {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct Collection {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_b416b61a(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b416b61a(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b416b61a on the items under the read lock.
void Collection::BGSInventoryList_ForEach_lambda_b416b61a(void* argument)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b416b61a(items, argument);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_b416b61a

// @f4 0x140c3e0f0
namespace ns_ActorValue_ForEachActorValue_lambda_bb1b755a {
// addr: 0x140bb2c10
// src: public symbol name, PC_PDB_2019 0x140bb2c10
// ActorValue::ForEachActorValue<lambda>(arFunctor, aeType)

struct ActorValueInfo
{
    char pad000[0x16c];
    unsigned int flags;
    int type;
};

struct AVInfoArray
{
    ActorValueInfo** data;
    unsigned int capacity;
    unsigned int pad;
    unsigned int size;
};

struct ActorValue_140bb2c10
{
    char pad000[0x438];
    AVInfoArray avList;
};

struct ActorValueOwnerList
{
    char pad000[0x998];
    AVInfoArray avList;
};

struct Lambda;

// BSTSingletonImplicit<ActorValue>::QInstance
ActorValue_140bb2c10& BSTSingletonImplicit_ActorValue_QInstance();
// lambda operator()
int lambda_bb1b755a_operator_call(const Lambda* functor, ActorValueInfo* info);
extern ActorValueOwnerList* BSTSingletonSDMBase_pinstanceS_17;

void ActorValue_ForEachActorValue_lambda_bb1b755a(const Lambda& arFunctor, int aeType)
{
    if (aeType == 5)
    {
        AVInfoArray& arr = BSTSingletonImplicit_ActorValue_QInstance().avList;
        ActorValueInfo** it = 0;
        if (arr.size)
            it = arr.data;
        ActorValueInfo** end = 0;
        if (arr.size)
            end = arr.data + arr.size;
        for (; it != end; ++it)
        {
            ActorValueInfo* info = *it;
            if (info)
            {
                if (!lambda_bb1b755a_operator_call(&arFunctor, info))
                    return;
            }
        }
    }
    else
    {
        AVInfoArray& arr = BSTSingletonSDMBase_pinstanceS_17->avList;
        ActorValueInfo** it = 0;
        if (arr.size)
            it = arr.data;
        ActorValueInfo** end = 0;
        if (arr.size)
            end = arr.data + arr.size;
        for (; it != end; ++it)
        {
            ActorValueInfo* info = *it;
            if (info && (aeType == 10 || info->type == aeType) && !(bool)((info->flags >> 1) & 1))
            {
                if (!lambda_bb1b755a_operator_call(&arFunctor, info))
                    return;
            }
        }
    }
}
}   // namespace ns_ActorValue_ForEachActorValue_lambda_bb1b755a

// @f4 0x140c3e220
namespace ns_TESObjectREFR_ForEachEquippedItem_lambda_f660576b {
// Read lock taken around the walk.  src: reasoned (lock/unlock pair on +0x78)
struct EntryLock {
    uint32_t words[2];
};

void BSReadWriteLock_LockForRead(EntryLock* lock) throw();
void BSReadWriteLock_UnlockRead(EntryLock* lock) throw();

struct ReadLockGuard {
    EntryLock* lock;
    ReadLockGuard(EntryLock* target) : lock(target) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

// 16-byte entry.  src: reasoned layout
struct Entry140c3e220 {
    void* first;
    void* second;
};

// Entry list: array data at +0x58, count at +0x68, lock at +0x78.  src: reasoned layout
struct EntryList {
    uint8_t unk00[0x58];
    Entry140c3e220* entries;
    uint32_t capacity;
    uint32_t pad64;
    uint32_t count;
    uint8_t unk6C[0xc];
    EntryLock lock;

    inline Entry140c3e220* Begin() { return !count ? 0 : entries; }
    inline Entry140c3e220* End() { return !count ? 0 : entries + count; }
};

struct EntryOwner {
    uint8_t unk00[0xf8];
    EntryList* list;
};

struct EntryVisitor;

bool BGSInventoryItem_IsEquipped_u_int(Entry140c3e220* entry, void* filter) throw();
uint32_t lambda_f660576b_operator_call(EntryVisitor* visitor, Entry140c3e220* entry) throw();

// src: reasoned name (under the list's read lock, passes every accepted entry to the visitor until it stops)
void EntryOwner_VisitEntries(EntryOwner* owner, EntryVisitor* visitor)
{
    EntryList* list = owner->list;
    if (!list)
        return;
    ReadLockGuard guard(&list->lock);
    struct { Entry140c3e220* p; } it;
    it.p = list->Begin();
    Entry140c3e220* end = list->End();
    for (; it.p != end; ++it.p) {
        if (BGSInventoryItem_IsEquipped_u_int(it.p, 0)) {
            if (lambda_f660576b_operator_call(visitor, it.p) != 1)
                break;
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachEquippedItem_lambda_f660576b

// @f4 0x140c3e2d0
namespace ns_TESDataHandler_ForEachFormOfType_lambda_29995e81 {
struct Item {
    uint8_t field_000[0x16c];
    uint32_t flags;
    uint32_t kind;
};

struct ItemList {
    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Owner {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
    uint64_t field_48;
    uint64_t field_50;
    uint64_t field_58;
    uint64_t field_60;
    ItemList lists[1];
};

struct Query {
    const int* wanted;
    void* target;
};

int lambda_bb1b755a_operator_call(void* target, Item* item);

// Walks one list and stops at the first matching item the target rejects.
void TESDataHandler_ForEachFormOfType_lambda_29995e81(Owner* owner, int index, Query* query) {
    for (Item* item : owner->lists[index]) {
        if (item) {
            int kind = *query->wanted;
            if (kind == 10 || item->kind == kind) {
                bool disabled = ((item->flags >> 1) & 1) != 0;
                if (!disabled) {
                    if (lambda_bb1b755a_operator_call(query->target, item) == 0)
                        break;
                }
            }
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_29995e81

// @f4 0x140c3e360
namespace ns_PipboyObject_GetMember_PipboyPrimitiveValue_char {
extern "C" void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry { uint64_t key; void* value; ScatterEntry* next; };

struct ScatterTable {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry* sentinel;
    uint8_t pad18[8];
    ScatterEntry* entries;

    __forceinline ScatterEntry* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, key, 0);
        ScatterEntry* result = 0;
        if (entries) {
            ScatterEntry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x20];
    ScatterTable table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue(Owner* self, const uint64_t& key)
{
    void* value = 0;
    ScatterEntry* e = self->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace ns_PipboyObject_GetMember_PipboyPrimitiveValue_char

// @f4 0x140c3e3f0
namespace ns_BSTSingletonSDM_InitSDM_PipboyPlayerInfoData {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_154[];
extern void* BSTSingletonSDMBase_pinstanceS_260;
void* BSTGlobalEvent_EventSource_PerkPointIncreaseEvent_ctor(void*, void*);

void BSTSingletonSDM_InitSDM_PipboyPlayerInfoData(void* apArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_260 == 0)
    {
        BSTSingletonSDMBase_pinstanceS_260 = BSTGlobalEvent_EventSource_PerkPointIncreaseEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_154, apArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_PipboyPlayerInfoData

// @f4 0x140c3e420
namespace ns_BSTSingletonSDMBase_InitSDM_PipboyPlayerInfoData {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_154[];
extern void* BSTSingletonSDMBase_pinstanceS_260;
void* BSTGlobalEvent_EventSource_PerkPointIncreaseEvent_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM_PipboyPlayerInfoData(void* apArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_260 == 0)
    {
        BSTSingletonSDMBase_pinstanceS_260 = BSTGlobalEvent_EventSource_PerkPointIncreaseEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_154, apArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_PipboyPlayerInfoData

// @f4 0x140c3e450
namespace ns_IsInArray_PipboyPlayerInfoData {
struct BSTEventSinkPerkPointIncreaseEvent;  // BSTEventSink<PerkPointIncreaseEvent>

// BSTArray<BSTEventSink<PerkPointIncreaseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPerkPointIncreaseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<PerkPointIncreaseEvent>*, BSTEventSink<PerkPointIncreaseEvent>*>: tells whether two items are the same.
struct BSTEventSinkPerkPointIncreaseEventEqualFunctor {
    bool operator()(const BSTEventSinkPerkPointIncreaseEvent* a, const BSTEventSinkPerkPointIncreaseEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkPerkPointIncreaseEventPtrArray& array, BSTEventSinkPerkPointIncreaseEvent*& key, BSTEventSinkPerkPointIncreaseEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkPerkPointIncreaseEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PipboyPlayerInfoData

// @f4 0x140c3e4b0
namespace ns_IsInArray_PipboyPlayerInfoData_2 {
struct BSTEventSinkPerkPointIncreaseEvent;  // BSTEventSink<PerkPointIncreaseEvent>

// BSTArray<BSTEventSink<PerkPointIncreaseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPerkPointIncreaseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkPerkPointIncreaseEventPtrArray& array, BSTEventSinkPerkPointIncreaseEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkPerkPointIncreaseEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PipboyPlayerInfoData_2

// @f4 0x140c3e560
namespace ns_BSBinarySerializer_Serialize_char {
void BSByteBuffer_Write_void_u_int64(void* target, void* argument, uint32_t mode);

// src: reasoned name (passes the object held at offset 0 and its argument to BSByteBuffer_Write_void_u_int64 with mode 1, then answers 1).
uint32_t BSBinarySerializer_Serialize_char(void** holder, void* argument)
{
    BSByteBuffer_Write_void_u_int64(*holder, argument, 1);
    return 1;
}
}   // namespace ns_BSBinarySerializer_Serialize_char

// @f4 0x140c3e5a0
namespace ns_BSTArray_BSTEventSink_PerkPointIncreaseEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_PerkPointIncreaseEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_PerkPointIncreaseEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140c3e600
namespace ns_BSTEventSource_PerkPointIncreaseEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140C3E600 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140C3E600();
};

// Starts unlocked with empty lists.
LockedLists140C3E600::LockedLists140C3E600() : flag(false)
{
}
}   // namespace ns_BSTEventSource_PerkPointIncreaseEvent_ctor

// @f4 0x140c3e790
namespace ns_PipboyPrimitiveValue_char_ctor {
void PipboyValue_ctor(char*, void*);
extern char PipboyPrimitiveValue_char_vftable[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* PipboyPrimitiveValue_char_ctor(char* arg0, uint8_t arg1, void* arg2)
{
    PipboyValue_ctor(arg0, arg2);
    *reinterpret_cast<uint8_t*>((arg0 + 0x18)) = arg1;
    *reinterpret_cast<char**>(arg0) = PipboyPrimitiveValue_char_vftable;
    return arg0;
}
}   // namespace ns_PipboyPrimitiveValue_char_ctor

// @f4 0x140c3e7d0
namespace ns_BSTArray_BSTEventSink_PerkPointIncreaseEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkPerkPointIncreaseEvent;  // BSTEventSink<PerkPointIncreaseEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<PerkPointIncreaseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPerkPointIncreaseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_PerkPointIncreaseEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkPerkPointIncreaseEventPtrArray::BSTArray_BSTEventSink_PerkPointIncreaseEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_PerkPointIncreaseEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140c3e810
namespace ns_BSTEventSource_PerkPointIncreaseEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_PerkPointIncreaseEvent_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_PerkPointIncreaseEvent_dtor

// @f4 0x140c3e8e0
namespace ns_BSTGlobalEvent_EventSource_PerkPointIncreaseEvent_dtor {
struct RegisteredObject { const void* dispatch; void* state; unsigned char cleanupMember; };
void BSTEventSource_PerkPointIncreaseEvent_dtor(void* member);
extern const char BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_260;

void BSTGlobalEvent_EventSource_PerkPointIncreaseEvent_dtor(RegisteredObject* self)
{
    BSTEventSource_PerkPointIncreaseEvent_dtor(&self->cleanupMember);
    self->dispatch = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_260 = nullptr;
}
}   // namespace ns_BSTGlobalEvent_EventSource_PerkPointIncreaseEvent_dtor

// @f4 0x140c3e920
namespace ns_PipboyPrimitiveValue_char_operator_assign {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* PipboyPrimitiveValue_char_operator_assign(char* arg0, uint8_t arg1)
{
    uint8_t value1 = *reinterpret_cast<uint8_t*>((arg0 + 0x18));
    if (value1 != arg1) {
        char* value2 = *reinterpret_cast<char**>(arg0);
        *reinterpret_cast<uint8_t*>((arg0 + 0x18)) = arg1;
        (*reinterpret_cast<void (***)(char*)>(arg0))[5](arg0);
    }
    return arg0;
}
}   // namespace ns_PipboyPrimitiveValue_char_operator_assign

// @f4 0x140c3e95c
namespace ns_PipboyPlayerInfoData_vector_deleting_dtor {
struct PipboyPlayerInfoDataPrimaryBase {
    virtual ~PipboyPlayerInfoDataPrimaryBase();
    char pad[0x90];
};

struct PipboyPlayerInfoDataSecondaryBase {
    virtual ~PipboyPlayerInfoDataSecondaryBase();
};

class PipboyPlayerInfoData : public PipboyPlayerInfoDataPrimaryBase, public PipboyPlayerInfoDataSecondaryBase {
public:
    // src: RTTI 0x140c3e95c
    virtual ~PipboyPlayerInfoData();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<PipboyPlayerInfoData>();
}   // namespace ns_PipboyPlayerInfoData_vector_deleting_dtor

// @f4 0x140c3e968
namespace ns_PipboyPlayerInfoData_vector_deleting_dtor_2 {
struct PipboyPlayerInfoDataPrimaryBase {
    virtual ~PipboyPlayerInfoDataPrimaryBase();
    char pad[0x98];
};

struct PipboyPlayerInfoDataSecondaryBase {
    virtual ~PipboyPlayerInfoDataSecondaryBase();
};

class PipboyPlayerInfoData : public PipboyPlayerInfoDataPrimaryBase, public PipboyPlayerInfoDataSecondaryBase {
public:
    // src: RTTI 0x140c3e968
    virtual ~PipboyPlayerInfoData();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<PipboyPlayerInfoData>();
}   // namespace ns_PipboyPlayerInfoData_vector_deleting_dtor_2

// @f4 0x140c3e974
namespace ns_PipboyPlayerInfoData_vector_deleting_dtor_3 {
struct PipboyPlayerInfoDataPrimaryBase {
    virtual ~PipboyPlayerInfoDataPrimaryBase();
    char pad[0xa0];
};

struct PipboyPlayerInfoDataSecondaryBase {
    virtual ~PipboyPlayerInfoDataSecondaryBase();
};

class PipboyPlayerInfoData : public PipboyPlayerInfoDataPrimaryBase, public PipboyPlayerInfoDataSecondaryBase {
public:
    // src: RTTI 0x140c3e974
    virtual ~PipboyPlayerInfoData();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<PipboyPlayerInfoData>();
}   // namespace ns_PipboyPlayerInfoData_vector_deleting_dtor_3

// @f4 0x140c3e980
namespace ns_PipboyPlayerInfoData_vector_deleting_dtor_4 {
struct PipboyPlayerInfoDataPrimaryBase {
    virtual ~PipboyPlayerInfoDataPrimaryBase();
    char pad[0xa8];
};

struct PipboyPlayerInfoDataSecondaryBase {
    virtual ~PipboyPlayerInfoDataSecondaryBase();
};

class PipboyPlayerInfoData : public PipboyPlayerInfoDataPrimaryBase, public PipboyPlayerInfoDataSecondaryBase {
public:
    // src: RTTI 0x140c3e980
    virtual ~PipboyPlayerInfoData();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<PipboyPlayerInfoData>();
}   // namespace ns_PipboyPlayerInfoData_vector_deleting_dtor_4

// @f4 0x140c3e98c
namespace ns_PipboyPlayerInfoData_vector_deleting_dtor_5 {
struct PipboyPlayerInfoDataPrimaryBase {
    virtual ~PipboyPlayerInfoDataPrimaryBase();
    char pad[0xb0];
};

struct PipboyPlayerInfoDataSecondaryBase {
    virtual ~PipboyPlayerInfoDataSecondaryBase();
};

class PipboyPlayerInfoData : public PipboyPlayerInfoDataPrimaryBase, public PipboyPlayerInfoDataSecondaryBase {
public:
    // src: RTTI 0x140c3e98c
    virtual ~PipboyPlayerInfoData();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<PipboyPlayerInfoData>();
}   // namespace ns_PipboyPlayerInfoData_vector_deleting_dtor_5

// @f4 0x140c3e998
namespace ns_PipboyPlayerInfoData_vector_deleting_dtor_6 {
// src: RTTI PipboyPlayerInfoData base classes in virtual table order
namespace ActorValueEvents { struct ActorValueChangedEvent; }
namespace BGSInventoryListEvent { struct Event; }
namespace ActorEquipManagerEvent { struct Event; }
namespace LevelIncrease { struct Event; }
struct PerkPointIncreaseEvent;
namespace PerkValueEvents { struct PerkEntryUpdatedEvent; }
namespace HourPassed { struct Event; }

class PipboyThrottleManager;
class PipboyValue {};
class PipboyObject : public PipboyValue {};
struct PipboyValueChangedEvent;

// src: reasoned layout of the data group and the six sinks preceding HourPassed.
// Only the sink whose destructor adjusts the object pointer needs a separate base.
class PlayerInfoPrefix
{
public:
    virtual ~PlayerInfoPrefix();

    BSTEventSource<PipboyValueChangedEvent> valueChanges;
    PipboyThrottleManager* throttleManager;
    PipboyValue* root;
    BSSpinLock lock;
    BSTArray<PipboyValue*, BSTArrayHeapAllocator> changedValues;

    BSTEventSink<ActorValueEvents::ActorValueChangedEvent> actorValueSink;
    BSTEventSink<BGSInventoryListEvent::Event> inventorySink;
    BSTEventSink<ActorEquipManagerEvent::Event> equipSink;
    BSTEventSink<LevelIncrease::Event> levelSink;
    BSTEventSink<PerkPointIncreaseEvent> perkPointSink;
    BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> perkEntrySink;
};

// src: PC_PDB_2019 0x140c3e998
// RTTI and the deleting destructor identify the HourPassed base adjustment.
class PipboyPlayerInfoData : public PlayerInfoPrefix, public BSTEventSink<HourPassed::Event>
{
public:
    PipboyPlayerInfoData(PipboyThrottleManager& manager, PipboyObject& object);
    virtual ~PipboyPlayerInfoData();
};

PipboyPlayerInfoData::PipboyPlayerInfoData(PipboyThrottleManager& manager, PipboyObject& object)
{
    throttleManager = &manager;
    root = &object;
}
}   // namespace ns_PipboyPlayerInfoData_vector_deleting_dtor_6

// @f4 0x140c3e9a4
namespace ns_PipboyPlayerInfoData_vector_deleting_dtor_7 {
struct PipboyPlayerInfoDataPrimaryBase {
    virtual ~PipboyPlayerInfoDataPrimaryBase();
    char pad[0xc0];
};

struct PipboyPlayerInfoDataSecondaryBase {
    virtual ~PipboyPlayerInfoDataSecondaryBase();
};

class PipboyPlayerInfoData : public PipboyPlayerInfoDataPrimaryBase, public PipboyPlayerInfoDataSecondaryBase {
public:
    // src: RTTI 0x140c3e9a4
    virtual ~PipboyPlayerInfoData();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<PipboyPlayerInfoData>();
}   // namespace ns_PipboyPlayerInfoData_vector_deleting_dtor_7

// @f4 0x140c3e9b0
namespace ns_PipboyPlayerInfoData_vector_deleting_dtor_8 {
struct PipboyPlayerInfoDataPrimaryBase {
    virtual ~PipboyPlayerInfoDataPrimaryBase();
    char pad[0xc8];
};

struct PipboyPlayerInfoDataSecondaryBase {
    virtual ~PipboyPlayerInfoDataSecondaryBase();
};

class PipboyPlayerInfoData : public PipboyPlayerInfoDataPrimaryBase, public PipboyPlayerInfoDataSecondaryBase {
public:
    // src: RTTI 0x140c3e9b0
    virtual ~PipboyPlayerInfoData();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<PipboyPlayerInfoData>();
}   // namespace ns_PipboyPlayerInfoData_vector_deleting_dtor_8

// @f4 0x140c3e9bc
namespace ns_PipboyPlayerInfoData_vector_deleting_dtor_9 {
struct PipboyPlayerInfoDataPrimaryBase {
    virtual ~PipboyPlayerInfoDataPrimaryBase();
    char pad[0xd0];
};

struct PipboyPlayerInfoDataSecondaryBase {
    virtual ~PipboyPlayerInfoDataSecondaryBase();
};

class PipboyPlayerInfoData : public PipboyPlayerInfoDataPrimaryBase, public PipboyPlayerInfoDataSecondaryBase {
public:
    // src: RTTI 0x140c3e9bc
    virtual ~PipboyPlayerInfoData();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<PipboyPlayerInfoData>();
}   // namespace ns_PipboyPlayerInfoData_vector_deleting_dtor_9

// @f4 0x140c3e9c8
namespace ns_PipboyPlayerInfoData_vector_deleting_dtor_10 {
struct PipboyPlayerInfoDataPrimaryBase {
    virtual ~PipboyPlayerInfoDataPrimaryBase();
    char pad[0xd8];
};

struct PipboyPlayerInfoDataSecondaryBase {
    virtual ~PipboyPlayerInfoDataSecondaryBase();
};

class PipboyPlayerInfoData : public PipboyPlayerInfoDataPrimaryBase, public PipboyPlayerInfoDataSecondaryBase {
public:
    // src: RTTI 0x140c3e9c8
    virtual ~PipboyPlayerInfoData();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<PipboyPlayerInfoData>();
}   // namespace ns_PipboyPlayerInfoData_vector_deleting_dtor_10

// @f4 0x140c3e9d4
namespace ns_PipboyPlayerInfoData_vector_deleting_dtor_11 {
// src: RTTI for the event sinks in PipboyPlayerInfoData
namespace ActorValueEvents { struct ActorValueChangedEvent; }
namespace BGSInventoryListEvent { struct Event; }
namespace ActorEquipManagerEvent { struct Event; }
namespace LevelIncrease { struct Event; }
struct PerkPointIncreaseEvent;
namespace PerkValueEvents { struct PerkEntryUpdatedEvent; }
namespace HourPassed { struct Event; }
namespace SPECIALMenuEvent { struct NameChangedEvent; }
struct PlayerUpdateEvent;
namespace BGSInventoryItemEvent { struct Event; }
namespace PlayerActiveEffectChanged { struct Event; }
struct PipboyValueChangedEvent;
class PipboyThrottleManager;
class PipboyValue;

// src: reasoned layout of the primary group and preceding sink subobjects
class PipboyPlayerInfoPrefix
{
public:
    virtual ~PipboyPlayerInfoPrefix();

    CRITICAL_SECTION lock;
    PipboyThrottleManager* throttleManager;
    PipboyValue* root;
    BSTEventSource<PipboyValueChangedEvent> valueChanged;
    BSTEventSink<ActorValueEvents::ActorValueChangedEvent> actorValue;
    BSTEventSink<BGSInventoryListEvent::Event> inventoryList;
    BSTEventSink<ActorEquipManagerEvent::Event> equipment;
    BSTEventSink<LevelIncrease::Event> level;
    BSTEventSink<PerkPointIncreaseEvent> perkPoints;
    BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> perkEntry;
    BSTEventSink<HourPassed::Event> hour;
    BSTEventSink<SPECIALMenuEvent::NameChangedEvent> name;
    BSTEventSink<PlayerUpdateEvent> playerUpdate;
    BSTEventSink<BGSInventoryItemEvent::Event> inventoryItem;
};

// src: RTTI, PC_PDB_2019 0x140c3e9d4 (singleton attribution unverified)
class PipboyPlayerInfoData : public PipboyPlayerInfoPrefix,
                             public BSTEventSink<PlayerActiveEffectChanged::Event>
{
public:
    virtual ~PipboyPlayerInfoData();
};

PipboyPlayerInfoData::~PipboyPlayerInfoData()
{
}
}   // namespace ns_PipboyPlayerInfoData_vector_deleting_dtor_11

// @f4 0x140c3e9e0
namespace ns_PipboyPlayerInfoData_vector_deleting_dtor_12 {
struct PipboyPlayerInfoDataPrimaryBase {
    virtual ~PipboyPlayerInfoDataPrimaryBase();
    char pad[0xe8];
};

struct PipboyPlayerInfoDataSecondaryBase {
    virtual ~PipboyPlayerInfoDataSecondaryBase();
};

class PipboyPlayerInfoData : public PipboyPlayerInfoDataPrimaryBase, public PipboyPlayerInfoDataSecondaryBase {
public:
    // src: RTTI 0x140c3e9e0
    virtual ~PipboyPlayerInfoData();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<PipboyPlayerInfoData>();
}   // namespace ns_PipboyPlayerInfoData_vector_deleting_dtor_12

// @f4 0x140c3e9ec
namespace ns_PipboyPlayerInfoData_vector_deleting_dtor_13 {
struct PipboyPlayerInfoDataPrimaryBase {
    virtual ~PipboyPlayerInfoDataPrimaryBase();
    char pad[0xf0];
};

struct PipboyPlayerInfoDataSecondaryBase {
    virtual ~PipboyPlayerInfoDataSecondaryBase();
};

class PipboyPlayerInfoData : public PipboyPlayerInfoDataPrimaryBase, public PipboyPlayerInfoDataSecondaryBase {
public:
    // src: RTTI 0x140c3e9ec
    virtual ~PipboyPlayerInfoData();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<PipboyPlayerInfoData>();
}   // namespace ns_PipboyPlayerInfoData_vector_deleting_dtor_13

// @f4 0x140c3ea00
namespace ns_BSTGlobalEvent_EventSource_PerkPointIncreaseEvent_scalar_deleting_dtor {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_260;

struct EventSource140c3ea00 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    EventSource140c3ea00* BSTGlobalEvent_EventSource_PerkPointIncreaseEvent_scalar_deleting_dtor(uint32_t flags);
};
// BSTEventSource destructor.
void BSTEventSource_PerkPointIncreaseEvent_dtor(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
EventSource140c3ea00* EventSource140c3ea00::BSTGlobalEvent_EventSource_PerkPointIncreaseEvent_scalar_deleting_dtor(uint32_t flags)
{
    BSTEventSource_PerkPointIncreaseEvent_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_260 = NULL;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTGlobalEvent_EventSource_PerkPointIncreaseEvent_scalar_deleting_dtor

// @f4 0x140c3ea70
namespace ns_PipboyPrimitiveValue_char_scalar_deleting_dtor {
extern const void* const PipboyPrimitiveValue_char_vftable[];
void PipboyValue_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI PipboyPrimitiveValueChar; REASONED destroys the object and conditionally releases its storage.
void* DeletePipboyPrimitiveValueChar(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = PipboyPrimitiveValue_char_vftable;
    PipboyValue_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_PipboyPrimitiveValue_char_scalar_deleting_dtor

// @f4 0x140c3ead0
namespace ns_PipboyPlayerInfoData_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class PipboyPlayerInfoData;

void PipboyPlayerInfoData_dtor(PipboyPlayerInfoData* object);  // PipboyPlayerInfoData's destructor

// src: RTTI (slot 0 of PipboyPlayerInfoData's vtable, .?AVPipboyPlayerInfoData@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PipboyPlayerInfoData* object, unsigned int flags)
{
    PipboyPlayerInfoData_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_PipboyPlayerInfoData_scalar_deleting_dtor

// @f4 0x140c3eb30
namespace ns_BSTArray_BSTEventSink_PerkPointIncreaseEvent_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_PerkPointIncreaseEvent_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_PerkPointIncreaseEvent_BSTArrayHeapAllocator_Add

// @f4 0x140c3eb90
namespace ns_BSTArray_AddUninitialized_PipboyPlayerInfoData {
struct BSTEventSinkPerkPointIncreaseEvent;  // BSTEventSink<PerkPointIncreaseEvent>

// BSTArray<BSTEventSink<PerkPointIncreaseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPerkPointIncreaseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkPerkPointIncreaseEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkPerkPointIncreaseEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_PipboyPlayerInfoData

// @f4 0x140c3ebd0
namespace ns_BSTArray_BSTEventSink_PerkPointIncreaseEvent_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkPerkPointIncreaseEvent;  // BSTEventSink<PerkPointIncreaseEvent>

// BSTArray<BSTEventSink<PerkPointIncreaseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPerkPointIncreaseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkPerkPointIncreaseEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_PerkPointIncreaseEvent_BSTArrayHeapAllocator_Clear

// @f4 0x140c3ec20
namespace ns_PipboyPrimitiveValue_char_GetType {
template <class T>
class PipboyPrimitiveValue;

template <>
class PipboyPrimitiveValue<char> {
public:
    virtual bool GetType() const;
};

bool PipboyPrimitiveValue<char>::GetType() const
{
    return true;
}
}   // namespace ns_PipboyPrimitiveValue_char_GetType

// @f4 0x140c3ec30
namespace ns_BSTSingletonSDM_KillSDM_PipboyPlayerInfoData {
// BSTGlobalEvent::EventSource<PerkPointIncreaseEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourcePerkPointIncreaseEvent {
public:
    virtual ~BSTGlobalEvent_EventSourcePerkPointIncreaseEvent();
};

extern BSTGlobalEvent_EventSourcePerkPointIncreaseEvent* BSTSingletonSDMBase_pinstanceS_260_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<PerkPointIncreaseEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourcePerkPointIncreaseEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourcePerkPointIncreaseEventSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_260_global) {
        BSTSingletonSDMBase_pinstanceS_260_global->~BSTGlobalEvent_EventSourcePerkPointIncreaseEvent();
        BSTSingletonSDMBase_pinstanceS_260_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_PipboyPlayerInfoData

// @f4 0x140c3ec60
namespace ns_BSTSingletonSDMBase_KillSDM_PipboyPlayerInfoData {
// BSTGlobalEvent::EventSource<PerkPointIncreaseEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourcePerkPointIncreaseEvent {
public:
    virtual ~BSTGlobalEvent_EventSourcePerkPointIncreaseEvent();
};

extern BSTGlobalEvent_EventSourcePerkPointIncreaseEvent* BSTSingletonSDMBase_pinstanceS_260_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PerkPointIncreaseEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PerkPointIncreaseEvent>>>>
struct BSTGlobalEvent_EventSourcePerkPointIncreaseEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourcePerkPointIncreaseEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_260_global) {
        BSTSingletonSDMBase_pinstanceS_260_global->~BSTGlobalEvent_EventSourcePerkPointIncreaseEvent();
        BSTSingletonSDMBase_pinstanceS_260_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_PipboyPlayerInfoData

// @f4 0x140c3ec90
namespace ns_BSTArray_MoveItems_PipboyPlayerInfoData {
struct BSTEventSinkPerkPointIncreaseEvent;  // BSTEventSink<PerkPointIncreaseEvent>

// BSTArray<BSTEventSink<PerkPointIncreaseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPerkPointIncreaseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkPerkPointIncreaseEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkPerkPointIncreaseEvent*));
}
}   // namespace ns_BSTArray_MoveItems_PipboyPlayerInfoData

// @f4 0x140c3ecc0
namespace ns_PipboyPrimitiveValue_char_OnValueChanged {
void PipboyValue_SetDirty();

void PipboyPrimitiveValue_char_OnValueChanged(void)
{
    PipboyValue_SetDirty();
    return;
}
}   // namespace ns_PipboyPrimitiveValue_char_OnValueChanged

// @f4 0x140c3ecd0
namespace ns_BSTGlobalEvent_EventSource_PerkPointIncreaseEvent_ProcessEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

struct PerkPointIncreaseEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<PerkPointIncreaseEvent >* BSTSingletonSDMBase_pinstanceS_260_global;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<PerkPointIncreaseEvent >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_260_global) {
        BSTSingletonSDMBase_pinstanceS_260_global->~EventSource();
        BSTSingletonSDMBase_pinstanceS_260_global = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_PerkPointIncreaseEvent_ProcessEvent

// @f4 0x140c3ed60
namespace ns_BSTEventSource_PerkPointIncreaseEvent_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_PerkPointIncreaseEvent_RegisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_PerkPointIncreaseEvent_RegisterSink

// @f4 0x140c3ef10
namespace ns_BSTArray_RemoveFast_PipboyPlayerInfoData {
void BSTArray_RemoveFast_PipboyPlayerInfoData(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace ns_BSTArray_RemoveFast_PipboyPlayerInfoData

// @f4 0x140c3ef90
namespace ns_PipboyPrimitiveValue_char_Serialize {
struct Object;
struct Localm38;

struct Object
{
	char pad00[0x18];
	signed char u18;
};

struct Localm38
{
	char pad00[0x30];
};

unsigned __int64 Json_Value_ctor_int(void*, unsigned int);
void Json_Value_operator_assign(unsigned __int64, unsigned __int64);

void PipboyPrimitiveValue_char_Serialize(Object* apThis, unsigned __int64 auiArg1)
{
	Localm38 kLocalm38;
	unsigned __int64 r0 = Json_Value_ctor_int(&kLocalm38, apThis->u18);
	Json_Value_operator_assign(auiArg1, r0);
}
}   // namespace ns_PipboyPrimitiveValue_char_Serialize

// @f4 0x140c3efc0
namespace ns_PipboyPrimitiveValue_char_SerializeChanges {
void PipboyValue_SerializeChanges(char*);
void BSByteBuffer_Write_void_u_int64(void* target, void* argument, uint32_t mode);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void PipboyPrimitiveValue_char_SerializeChanges(char* arg0, char* arg1)
{
    PipboyValue_SerializeChanges(arg0);
    char* value2 = *reinterpret_cast<char**>(arg1);
    BSByteBuffer_Write_void_u_int64(value2, (arg0 + 0x18), 1);
}
}   // namespace ns_PipboyPrimitiveValue_char_SerializeChanges
