// Functions of shared/tesforms/gameplay/TESConditionFunctions in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include <cstdint>
#include "MemoryManager.h"
#include <stdlib.h>

// @f4 0x1404db720
namespace ns_lambda_15608b03_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_23;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_15608b03_helper_func_cdecl(void* object) {
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_23, object);
    return true;
}
}   // namespace ns_lambda_15608b03_helper_func_cdecl

// @f4 0x1404db750
namespace ns_lambda_705c8d2c_operator_call {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_16;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool lambda_705c8d2c_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_16, handle);
    return true;
}
}   // namespace ns_lambda_705c8d2c_operator_call

// @f4 0x1404db770
namespace ns_lambda_705c8d2c_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_16;
void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_705c8d2c_helper_func_cdecl(void* object) {
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_16, object);
    return true;
}
}   // namespace ns_lambda_705c8d2c_helper_func_cdecl

// @f4 0x1404db810
namespace ns_lambda_a3bf751a_operator_call {
class TESForm;
class FormEntryArray;

struct FormEntry {
    TESForm* form;
};

struct FormTypeCollector {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t BSTArray_EquippedItem_BSScrapArrayAllocator_Add(FormEntryArray* output, const FormEntry* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType(FormTypeCollector* collector, const FormEntry& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*collector->output, &entry);
    }
    return 1;
}
}   // namespace ns_lambda_a3bf751a_operator_call

// @f4 0x1404db850
namespace ns_lambda_b214b5ef_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int lambda_b214b5ef_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}
}   // namespace ns_lambda_b214b5ef_operator_call

// @f4 0x1404db890
namespace ns_lambda_e89c6a3b_operator_call {
extern "C" int BGSInventoryItem_SumStackCounts(__int64, int, int, __int64);

bool Cond_1(unsigned int v1011, unsigned int v1012)
{
    return v1011 < v1012;
}

static __forceinline void Help_1(__int64& v1009, __int64& a0, unsigned int& v1011)
{
    v1009 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 8));
    v1011 = (unsigned int)((int)(-1));
}

static __forceinline void Help_2(unsigned int& v1011, __int64& v1006, __int64& v1015, __int64& v1013, unsigned int& v1014)
{
    v1011 = (unsigned int)(((__int64)*(__int64*)((char*)(v1006) + v1015) == v1013) ? v1014 : v1011);
    v1014 = (unsigned int)(v1014 + (unsigned int)1);
}

static __forceinline int Body(__int64 a0, __int64 a1)
{
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    unsigned int v1008;
    __int64 v1009;
    __int64 v1010;
    unsigned int v1011;
    unsigned int v1012;
    unsigned int v1014;
    __int64 v1013;
    __int64 v1015;
    unsigned int v1021;
    v1004 = (__int64)(*(__int64*)((unsigned char*)((__int64)(a0))));
    auto t1 = *(__int64*)((char*)((__int64)(a1)) + 8);
    v1005 = (__int64)(t1);
    v1006 = (unsigned int)(*(int*)((char*)((__int64)(a1))));
    *(__int64*)((char*)(v1004)) = (__int64)(v1005);
    {
      v1007 = (__int64)((*(__int64*)((char*)(v1004) + 8)));
    }
    v1008 = (unsigned int)((int)1);
    if (v1007 != (__int64)0) {
        v1006 = (unsigned int)(((unsigned int)(v1006) < v1008) ? v1008 : (unsigned int)(v1006));
        *(int*)((char*)(v1007) + 32) = (int)((unsigned int)(v1006));
    }
    v1010 = (__int64)(*(__int64*)((unsigned char*)((__int64)(a0))));
    Help_1(v1009, a0, v1011);
    v1012 = (unsigned int)(*(int*)((char*)(v1009) + 24));
    v1013 = (__int64)(*(__int64*)((char*)(v1010)));
    v1014 = (unsigned int)((unsigned int)0);
    if (v1012 != (unsigned int)0) {
        v1006 = (unsigned int)(v1014);
        L1404db8f0:;
        if (v1011 == (unsigned int)(-1)) {
            v1015 = (__int64)(*(__int64*)((char*)(v1009) + 8));
            Help_2(v1011, v1006, v1015, v1013, v1014);
            v1006 = (__int64)(v1006 + (__int64)8);
            if (v1014 < v1012) goto L1404db8f0;
        }
    }
    if (Cond_1(v1011, v1012)) {
        v1021 = (int)BGSInventoryItem_SumStackCounts((__int64)(v1010), (int)((int)(v1011)), (unsigned int)((int)(v1014)), (__int64)(v1006));
        *(int*)((char*)(v1009) + 32) += (int)(v1021);
    }
    return (int)v1008;
}

int lambda_e89c6a3b_operator_call(__int64 a0, __int64 a1)
{
    int ret_p2;
    if ((__int64)(a1) != (__int64)0) {
        ret_p2 = Body(a0, a1);
    } else {
        ret_p2 = 1;
    }
    return ret_p2;
}
}   // namespace ns_lambda_e89c6a3b_operator_call

// @f4 0x1404db950
namespace ns_lambda_b1f4adc9_operator_call {
extern "C" int BGSListForm_GetItemIndex(void* a1, void* a2);

struct Inner
{
    float* m_pValue;
    void* m_pKey;
};

struct Self
{
    Inner* m_p0;
};

int lambda_b1f4adc9_operator_call(Self* self, void** a2)
{
    Inner* p = self->m_p0;
    void* key = *(void**)p->m_pKey;
    int r = BGSListForm_GetItemIndex(key, *a2);
    float v = (r >= 0) ? 1.0f : 0.0f;
    *p->m_pValue = v;
    return !(v > 0.0f);
}
}   // namespace ns_lambda_b1f4adc9_operator_call

// @f4 0x1404dbaf0
namespace ns_lambda_5ccdec56_operator_call {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_5ccdec56_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, slot);
    return 1;
}
}   // namespace ns_lambda_5ccdec56_operator_call

// @f4 0x1404dbd60
namespace ns_BSTThreadScrapFunction_ctor_lambda_f95be250 {
void BSCore_CreateThreadScrapFunction_lambda_f95be250(void* apThis);

void* BSTThreadScrapFunction_ctor_lambda_f95be250(void* apThis)
{
	BSCore_CreateThreadScrapFunction_lambda_f95be250(apThis);
	return apThis;
}
}   // namespace ns_BSTThreadScrapFunction_ctor_lambda_f95be250

// @f4 0x1404dbdb0
namespace ns_std_function_BSContainer_ForEachResult_cdecl_BSScript_Object_ctor_TESConditionFunctions {
void std_Func_class_Do_alloc_lambda_f95be250_BSTThreadScrapSTLAllocator_void(void* object, uint64_t source, uint64_t* result);

void* std_function_BSContainer_ForEachResult_cdecl_BSScript_Object_ctor_TESConditionFunctions(void* object, uint64_t context, uint64_t mode, uint64_t source)
{
    uint64_t result;
    std_Func_class_Do_alloc_lambda_f95be250_BSTThreadScrapSTLAllocator_void(object, source, &result);
    return object;
}
}   // namespace ns_std_function_BSContainer_ForEachResult_cdecl_BSScript_Object_ctor_TESConditionFunctions

// @f4 0x1404dbec0
namespace ns_Find_TESConditionFunctions {
struct SearchValue
{
    void* value;
};

struct SearchArray
{
    uint32_t unknown000;
    uint8_t unknown004[4];
    void* data;
    uint8_t unknown010[0x60];
    uint32_t count;
};

int Find_TESConditionFunctions(SearchArray* object, SearchValue* target, uint32_t startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    for (; startIndex < count; ++startIndex)
    {
        if (result != -1)
            break;
        void** entries;
        if (object->unknown000 & 0x80000000)
            entries = (void**)&object->data;
        else
            entries = (void**)object->data;
        if (entries[startIndex] == target->value)
            result = startIndex;
    }
    return result;
}
}   // namespace ns_Find_TESConditionFunctions

// @f4 0x1404dbf20
namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_25c4f3a6 {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot_lambda_b389c64a_lambda_c8ef73ce(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_25c4f3a6(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot_lambda_b389c64a_lambda_c8ef73ce(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_25c4f3a6

// @f4 0x1404dc040
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_a3bf751a {
struct Record
{
    uint8_t unknown000[0x1a];
    uint8_t unknown01a;
};

struct Element
{
    Record* record;
    uint8_t unknown008[0x20];
};

struct ElementArray
{
    Element* begin() const { return count == 0 ? 0 : data; }
    Element* end() const { return count == 0 ? 0 : data + count; }

    Element* data;
    uint8_t unknown008[8];
    uint32_t count;
};

struct Context
{
    const uint8_t* key;
    void** receiver;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* receiver, Element& element);

int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_a3bf751a(ElementArray* array, Context* context)
{
    for (Element& element : *array)
    {
        if (element.record->unknown01a == *context->key)
            BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*context->receiver, element);
    }
    return 1;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_a3bf751a

// @f4 0x1404dc290
namespace ns_BGSInventoryList_ForEach_lambda_d6a1dcb5 {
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

    void BGSInventoryList_ForEach_lambda_d6a1dcb5(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_d6a1dcb5(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_d6a1dcb5 on the items under the read lock.
void Collection::BGSInventoryList_ForEach_lambda_d6a1dcb5(void* argument)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_d6a1dcb5(items, argument);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_d6a1dcb5

// @f4 0x1404dc2e0
namespace ns_BSTArray_ForEach_GetItemCountFunctor {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A base object that can be placed in the world.  src: RTTI
class TESBoundObject;

// An item in an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct BGSInventoryItem {
    // BGSInventoryItem::SumStackCounts  // src: modding community (Buffout 4 PDB)
    int32_t BGSInventoryItem_SumStackCounts();

    TESBoundObject* object;
    void* stacks;
};

namespace {
// Counts the items whose object is in a list.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct GetItemCountFunctor {
    BSContainer::ForEachResult operator()(BGSInventoryItem& item)
    {
        TESBoundObject* object = item.object;
        uint32_t index = 0xFFFFFFFF;
        for (int32_t i = 0; static_cast<uint32_t>(i) < objects.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<TESBoundObject**>(objects.data)[i] == object) {
                index = i;
            }
        }
        if (index < objects.size) {
            count += item.BGSInventoryItem_SumStackCounts();
        }
        return BSContainer::kContinue;
    }

    uint8_t pad00[0x8];
    BSTArray<TESBoundObject*, BSTArrayHeapAllocator> objects;  // src: reasoned (+0x8)
    int32_t count;                                             // src: reasoned (+0x20)
};
}

// Calls the functor on each item until it says to stop.
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<GetItemCountFunctor>(GetItemCountFunctor& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (BGSInventoryItem& item : *this) {
        result = functor(item);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_GetItemCountFunctor

// @f4 0x1404dc380
namespace ns_BGSInventoryList_ForEach_GetItemCountFunctor {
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

    void BGSInventoryList_ForEach_GetItemCountFunctor(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_GetItemCountFunctor(void* items, void* argument) throw();

// Run BSTArray_ForEach_GetItemCountFunctor on the items under the read lock.
void Collection::BGSInventoryList_ForEach_GetItemCountFunctor(void* argument)
{
    ReadLockGuard guard(&lock);
    BSTArray_ForEach_GetItemCountFunctor(items, argument);
}
}   // namespace ns_BGSInventoryList_ForEach_GetItemCountFunctor

// @f4 0x1404dc3d0
namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_b389c64a_lambda_c8ef73ce {
struct ItemList;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ItemList** begin() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data); }
    ItemList** end() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data) + base.size; }
};

struct ItemList {
    void* field_00[4];
    ItemArray entries;
    uint32_t flags;
    uint32_t field_3c;
    Key* key;

    bool IsNotFlagged() const { return ((~(flags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t BGSEquipSlot_ForEachBaseSlot_lambda_b389c64a_lambda_c8ef73ce(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = BGSEquipSlot_ForEachBaseSlot_lambda_b389c64a_lambda_c8ef73ce(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_b389c64a_lambda_c8ef73ce

// @f4 0x1404dc4a0
namespace ns_TESContainer_ForEachContainerObject_lambda_e89c6a3b {
struct Sub
{
    char pad00[0x20];
    uint32_t field20;               // 0x20
};

struct Entry
{
    void* head;                     // 0x00
    Sub* sub;             // 0x08
};

struct List
{
    char pad00[8];
    void** data;                    // 0x08
    char pad10[8];
    uint32_t count;                 // 0x18
    char pad1c[4];
    uint32_t total;                 // 0x20
};

struct Context
{
    Entry* entry;         // 0x00
    List* list;           // 0x08
};

struct Item
{
    uint32_t level;                 // 0x00
    char pad04[4];
    void* head;                     // 0x08
};

struct Items
{
    char pad00[8];
    Item** data;          // 0x08
    uint32_t count;                 // 0x10

    int TESContainer_ForEachContainerObject_lambda_e89c6a3b(Context* context);
};

uint32_t BGSInventoryItem_SumStackCounts(Entry* entry);

int Items::TESContainer_ForEachContainerObject_lambda_e89c6a3b(Context* context)
{
    for (uint32_t i = 0; i < count; ++i)
    {
        Item* item = data[i];
        if (!item)
            continue;
        uint32_t level = item->level;
        Entry* entry = context->entry;
        entry->head = item->head;
        if (entry->sub)
            entry->sub->field20 = level < 1 ? 1 : level;
        List* list = context->list;
        entry = context->entry;
        void* head = entry->head;
        uint32_t found = 0xffffffff;
        uint32_t listCount = list->count;
        for (uint32_t j = 0; j < listCount && found == 0xffffffff; ++j)
        {
            if (list->data[j] == head)
                found = j;
        }
        if (found < listCount)
            list->total += BGSInventoryItem_SumStackCounts(entry);
    }
    return 1;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_e89c6a3b

// @f4 0x1404dc670
namespace ns_AIProcess_ForEachEquippedItem_lambda_82386431 {
struct EntryTarget {
    char field_00[0x1a];
    uint8_t kind;
};

struct ListEntry {
    EntryTarget* target;
    char field_08[0x20];
};

// A BSTArray<ListEntry> laid out as the engine's arrays are.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ListEntry* begin() const {
        return base.size == 0 ? 0 : static_cast<ListEntry*>(allocator.data);
    }
    ListEntry* end() const {
        return base.size == 0 ? 0 : static_cast<ListEntry*>(allocator.data) + base.size;
    }
};

BSSpinLock* AIProcess_GetEquippedItemArrayLock(void* container);
EntryArray* AIProcess_GetEquippedItemArray(void* container);
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* target, ListEntry* entry);

int AIProcess_ForEachEquippedItem_lambda_82386431(void* container, uint8_t kind, void* const* context)
{
    BSSpinLock* lock = AIProcess_GetEquippedItemArrayLock(container);
    if (lock) {
        BSSpinLock_Lock(lock, NULL);
    }
    EntryArray* entries = AIProcess_GetEquippedItemArray(container);
    if (entries) {
        for (ListEntry& entry : *entries) {
            if (entry.target->kind == kind) {
                BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*context, &entry);
            }
        }
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        uint32_t newCount = lockCount - 1;
        if (newCount == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
            return newCount + 1;
        }
        _InterlockedDecrement((long*)&lock->lockCount);
    }
    return 1;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_82386431

// @f4 0x1404dc750
namespace ns_TESObjectREFR_ForEachEquippedItem_lambda_b0a38f99 {
// TESObjectREFR_ForEachEquippedItem_lambda_b0a38f99: when the owner has its shared data, adds a_item to the data's list under the
// data's lock.

struct ReadWriteLock
{
    volatile long writerThread;
    volatile long lockValue;
};

void BSReadWriteLock_LockForRead(ReadWriteLock* a_lock) throw();
void BSReadWriteLock_UnlockRead(ReadWriteLock* a_lock) throw();

struct ScopedLock
{
    explicit ScopedLock(ReadWriteLock* a_lock) throw() : lock(a_lock)
    {
        BSReadWriteLock_LockForRead(lock);
    }

    ~ScopedLock() throw()
    {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }

    ReadWriteLock* lock;
};

struct ItemList
{
    void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_d6a1dcb5(void** a_item) throw();
};

struct SharedData
{
    unsigned char pad00[0x58];
    ItemList items;
    unsigned char pad59[0x1f];
    ReadWriteLock lock;
};

struct DataOwner
{
    void TESObjectREFR_ForEachEquippedItem_lambda_b0a38f99(void* a_item);

    unsigned char pad000[0xf8];
    SharedData* data;
};

void DataOwner::TESObjectREFR_ForEachEquippedItem_lambda_b0a38f99(void* a_item)
{
    SharedData* shared = data;
    if (shared) {
        void* item = a_item;
        ScopedLock locker(&shared->lock);
        shared->items.BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_d6a1dcb5(&item);
    }
}
}   // namespace ns_TESObjectREFR_ForEachEquippedItem_lambda_b0a38f99

// @f4 0x1404dc7a0
namespace ns_AIProcess_ForEachEquippedItem_lambda_b1f4adc9 {
struct EntryOwner;
struct EntryArray;
struct ConditionContext;

struct EntryCondition
{
    const uint8_t& formType;
    ConditionContext& context;
};

struct EntryLock
{
    uint32_t ownerThread;
    long recursionCount;

    void Leave()
    {
        const long count = recursionCount;
        if (count - 1 == 0)
        {
            ownerThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&recursionCount, 0, count);
        }
        else
        {
            _InterlockedDecrement(&recursionCount);
        }
    }
};

EntryLock* AIProcess_GetEquippedItemArrayLock(EntryOwner* owner);
EntryArray* AIProcess_GetEquippedItemArray(EntryOwner* owner);
void BSSpinLock_Lock(EntryLock* lock, uint32_t spinCount);
int32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_b85d3c7a(EntryArray* entries, const EntryCondition& condition);

int32_t AIProcess_ForEachEquippedItem_lambda_b1f4adc9(EntryOwner* owner, uint8_t formType, ConditionContext& context)
{
    EntryLock* lock = AIProcess_GetEquippedItemArrayLock(owner);
    if (lock)
        BSSpinLock_Lock(lock, 0);

    EntryArray* entries = AIProcess_GetEquippedItemArray(owner);
    int32_t result;
    if (entries)
    {
        const EntryCondition condition = { formType, context };
        result = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_b85d3c7a(entries, condition);
    }

    else
    {
        result = 1;
    }

    if (lock)
        lock->Leave();
    return result;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_b1f4adc9

// @f4 0x1404dc850
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_092a8db5 {
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem_lambda_1d513bb3(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon_lambda_092a8db5(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem_lambda_1d513bb3(process, 0x2b, &slot);
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_092a8db5

// @f4 0x1404dc870
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_4e813d3c {
// Stand-in (Q5 flagged until include/ has the class).
class Rel {
public:
    uint32_t f00;       // +0x00
    long refc;          // +0x04
};

extern void* AIProcess_GetEquippedItemArrayLock(void*);
extern void BSSpinLock_Lock(void*, int);
extern void* AIProcess_GetEquippedItemArray(void*);
extern int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_b85d3c7a(void*, void**);

int AIProcess_ForEachEquippedWeapon_lambda_4e813d3c(Rel* self, void* p2)
{
    void* q = p2;
    char c = '+';
    Rel* obj = (Rel*)AIProcess_GetEquippedItemArrayLock(self);
    if (obj) {
        BSSpinLock_Lock(obj, 0);
    }
    int res;
    void* t = AIProcess_GetEquippedItemArray(self);
    if (t) {
        void* pr[2] = { &c, &q };
        res = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_b85d3c7a(t, pr);
    } else {
        res = 1;
    }
    if (obj) {
        long old = obj->refc;
        long nw = old - 1;
        if (nw == 0) {
            obj->f00 = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&obj->refc, 0, old);
        } else {
            _InterlockedDecrement(&obj->refc);
        }
    }
    return res;
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_4e813d3c

// @f4 0x1404dc970
namespace ns_BGSListForm_ForEachInList_CheckIfItemIsEquippedFunctor {
struct Elem {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual bool Test();
};

struct Ctx {
    float value;
    uint32_t pad;
    void* target;
};

struct Holder {
    char pad[0x20];
    Elem** data;
    uint32_t pad2;
    uint32_t pad3;
    uint32_t size;

    Elem** begin() { return size == 0 ? 0 : data; }
    Elem** end() { return size == 0 ? 0 : data + size; }
};

bool TESObjectREFR_WearingObject(void* target, Elem* e, int flag);

void BGSListForm_ForEachInList_CheckIfItemIsEquippedFunctor(Holder* self, Ctx* ctx)
{
    Elem** it = self->begin();
    Elem** last = self->end();
    for (; it != last; ++it) {
        Elem* e = *it;
        if (e->Test() && TESObjectREFR_WearingObject(ctx->target, e, 0)) {
            ctx->value = 1.0f;
            break;
        }
    }
}
}   // namespace ns_BGSListForm_ForEachInList_CheckIfItemIsEquippedFunctor

// @f4 0x1404dca00
namespace ns_BGSListForm_ForEachInList_IsRefAtLocationFunctor {
// A form; formType is the byte at +0x1a.
struct FormEntry
{
    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
    uint16_t unk12;
    uint32_t unk14;
    uint16_t unk18;
    uint8_t formType;

    bool BGSLocation_IsRefAtLocation(void* target, bool useVirtualLookup);
};

// The array of forms checked against the query.
struct FormEntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// The query: the object to look for and the result weight set when it is found.
struct FormQuery
{
    void* target;
    float weight;
};

struct FormEntryOwner
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    FormEntryArray entries;

    void BGSListForm_ForEachInList_IsRefAtLocationFunctor(FormQuery* query);
};

// Sets the query's weight to 1.0 when one of the type 0x6b entries matches its target.
void FormEntryOwner::BGSListForm_ForEachInList_IsRefAtLocationFunctor(FormQuery* query)
{
    FormEntry** it = NULL;
    if (entries.size)
        it = static_cast<FormEntry**>(entries.data);
    FormEntry** end = NULL;
    if (entries.size)
        end = static_cast<FormEntry**>(entries.data) + entries.size;
    for (; it != end; ++it) {
        FormEntry* entry = *it;
        if (entry->formType == 0x6b && entry->BGSLocation_IsRefAtLocation(query->target, false)) {
            query->weight = 1.0f;
            return;
        }
    }
}
}   // namespace ns_BGSListForm_ForEachInList_IsRefAtLocationFunctor

// @f4 0x1404dcb10
namespace ns_BGSListForm_ForEachInList_GetItemCountFunctor {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

class ScrapHeap;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class Unknown_ScrapAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    Unknown_ScrapAllocator* allocator;
};

// A form; virtual function 46 (0x170) tells whether it is the kind of form the caller collects.
class TESForm {
public:
    virtual ~TESForm();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0a();
    virtual void Unk0b();
    virtual void Unk0c();
    virtual void Unk0d();
    virtual void Unk0e();
    virtual void Unk0f();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1a();
    virtual void Unk1b();
    virtual void Unk1c();
    virtual void Unk1d();
    virtual void Unk1e();
    virtual void Unk1f();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2a();
    virtual void Unk2b();
    virtual void Unk2c();
    virtual void Unk2d();
    virtual bool Unk2e() const;

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

// The forms a container holds that the condition counts.  src: PC_PDB_2019 (anonymous namespace)::GetItemCountFunctor
struct Unknown_Count {
    void operator()(TESForm* apForm)
    {
        if (apForm && apForm->Unk2e()) {
            Unknown_Functor functor;
            functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
            functor.allocator = &kForms;
            uint32_t index = kFormsBase.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), kForms.uiAllocSize, sizeof(TESForm*));
            functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
            TESForm** slot = static_cast<TESForm**>(kForms.pBuffer) + index;
            if (slot) {
                *slot = apForm;
            }
        }
    }

    Unknown_ScrapAllocator kForms;
    BSTArrayBase kFormsBase;
};

// A position in a BSTArray.
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(TESForm** item) : item(item) {}
    TESForm**& Get() { return item; }
    TESForm*& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    TESForm** item;
};

// A BSTArray<TESForm*> on the heap allocator.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown_Iterator begin()
    {
        TESForm** first = nullptr;
        if (size) {
            first = static_cast<TESForm**>(data);
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end()
    {
        TESForm** last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<TESForm**>(data) + size;
        }
        return Unknown_Iterator(last);
    }
};

// A list of forms.  src: PC_PDB_2019 (class BGSListForm: TESForm, then ArrayOfForms at 0x20)
class BGSListForm : public TESForm {
public:
    // Calls arFunc on every form of the list.  src: PC_PDB_2019 0x1404dcb10 (BGSListForm::ForEachInList<GetItemCountFunctor>)
    void ForEachInList(Unknown_Count& arFunc);

    Unknown_Array ArrayOfForms;
};

void BGSListForm::ForEachInList(Unknown_Count& arFunc)
{
    for (auto& pForm : ArrayOfForms) {
        arFunc(pForm);
    }
}
}   // namespace ns_BGSListForm_ForEachInList_GetItemCountFunctor

// @f4 0x1404dcc70
namespace ns_IsInArray_TESConditionFunctions {
bool IsInArray_TESConditionFunctions(uint8_t* arr, const uint64_t* key)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arr + 112);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = 0; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint64_t* buf = (*reinterpret_cast<uint32_t*>(arr) & 0x80000000)
            ? reinterpret_cast<const uint64_t*>(arr + 8)
            : *reinterpret_cast<const uint64_t* const*>(arr + 8);
        if (buf[i] == *key) {
            idx = i;
        }
    }
    return idx != static_cast<uint32_t>(-1);
}
}   // namespace ns_IsInArray_TESConditionFunctions

// @f4 0x1404dcce0
namespace ns_IsInArray_TESConditionFunctions_2 {
bool IsInArray_TESConditionFunctions_2(uint8_t* arr, const uint64_t* key)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arr + 112);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = 0; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint64_t* buf = (*reinterpret_cast<uint32_t*>(arr) & 0x80000000)
            ? reinterpret_cast<const uint64_t*>(arr + 8)
            : *reinterpret_cast<const uint64_t* const*>(arr + 8);
        if (buf[i] == *key) {
            idx = i;
        }
    }
    return idx != static_cast<uint32_t>(-1);
}
}   // namespace ns_IsInArray_TESConditionFunctions_2

// @f4 0x1404dce80
namespace ns_BSScrapArray_EquippedItem_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_EquippedItem_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_EquippedItem_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_EquippedItem_ctor

// @f4 0x1404dceb0
namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_EquippedItem_BSScrapArrayAllocator_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_EquippedItem_BSScrapArrayAllocator_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_ctor

// @f4 0x1404dd010
namespace ns_FindAliasWithScript_ctor {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    void* m8;
    void* m10;
    unsigned char m18;
    uint8_t pad19[0x7];
    void* m20;
    int m28;
    unsigned char m2c;
};

struct Object2
{
    Object3* m0;
};

struct Object3
{
    uint8_t pad0[0x8];
    int m8;
};

struct Object4
{
    Object5* m0;
};

struct Object5
{
    uint8_t pad0[0x8];
    int m8;
};

extern unsigned char FindAliasWithScript_vftable[];
void BSFixedString_ctor_BSFixedString(void*, void*, Object2*, void*);

Object* FindAliasWithScript_ctor(Object* apArg1, void* apArg2, Object2* apArg3, void* apArg4, Object4* apArg5)
{
    apArg1->m8 = apArg2;
    (&apArg1->m0)[0] = &FindAliasWithScript_vftable;
    apArg1->m10 = apArg3->m0;
    if (apArg3->m0 != 0)
    {
        _InterlockedIncrement((long*)&apArg3->m0->m8);
    }
    BSFixedString_ctor_BSFixedString(&apArg1->m18, apArg4, apArg3, apArg4);
    apArg1->m20 = apArg5->m0;
    if (apArg5->m0 != 0)
    {
        _InterlockedIncrement((long*)&apArg5->m0->m8);
    }
    apArg1->m28 = 0;
    apArg1->m2c = 0;
    return apArg1;
}
}   // namespace ns_FindAliasWithScript_ctor

// @f4 0x1404dd080
namespace ns_MiscStatManager_FindStatByCRC_ctor {
struct Object;

struct Member8_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	Member8_Object k8;
	unsigned int u10;
};

extern void* MiscStatManager_FindStatByCRC_vftable[];
void BSFixedString_ctor_void(void*);

Object* MiscStatManager_FindStatByCRC_ctor(Object* apThis, unsigned int auiArg1)
{
	apThis->pVtable = MiscStatManager_FindStatByCRC_vftable;
	BSFixedString_ctor_void(&apThis->k8);
	apThis->u10 = (unsigned int)auiArg1;
	return apThis;
}
}   // namespace ns_MiscStatManager_FindStatByCRC_ctor

// @f4 0x1404dd0c0
namespace ns_GetItemCountFunctor_ctor {
// The scrap-heap block of a BSScrapArray.  src: RTTI (BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : heap(NULL), data(NULL), capacity(0) {}

    void* heap;
    void* data;
    uint32_t capacity;
};

// BSTArrayBase constructor (not declared in BSTArray.h yet).
void BSTArrayBase_ctor(BSTArrayBase* array);

// A form; slot 46 says whether it stands for itself (else a form list, type 0x5e, is expanded).
struct Form {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual bool IsSingleForm();  // 46
    char pad08[0x12];
    uint8_t formType;             // 1A
};

// A BSScrapArray of forms.
struct FormArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18
    char pad1c[4];
    uint32_t flags;                   // 20

    FormArray* GetItemCountFunctor_ctor(Form* form);
};
// Append every form of a form list.
void BGSListForm_ForEachInList_GetItemCountFunctor(Form* list, FormArray* array);

// Constructor: the forms `form` stands for (itself, or the contents of a form list).
FormArray* FormArray::GetItemCountFunctor_ctor(Form* form)
{
    allocator.heap = NULL;
    allocator.data = NULL;
    allocator.capacity = 0;
    BSTArrayBase_ctor(&base);
    flags = 0;
    if (form != NULL)
    {
        if (form->IsSingleForm())
        {
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
            uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(Form*));
            new (static_cast<Form**>(allocator.data) + index) Form*(form);
        }
        else if (form->formType == 0x5e)
        {
            BGSListForm_ForEachInList_GetItemCountFunctor(form, this);
        }
    }
    return this;
}
}   // namespace ns_GetItemCountFunctor_ctor

// @f4 0x1404dd1d0
namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_dtor {
// src: PC_PDB_2019 0x1404dd1d0
// BSTArray<EquippedItem, BSScrapArrayAllocator>::~BSTArray<EquippedItem, BSScrapArrayAllocator>
// Original source file: Shared/TESForms/Gameplay/TESConditionFunctions.cpp
//
// Releases the two handles every entry owns, frees the block through the scrap allocator, clears the
// count, then runs the shared base destructor. The deallocator and the base destructor are bound to
// their own addresses in the shared symbols, so they are called by their placeholder names as free
// functions taking the object pointer, as the shared header convention allows.

// The reference-counted head of every referred object: its own vtable pointer, the destroy routine at
// vtable slot 1, the deleting destructor at slot 0, and the reference count at 8.
class BSReferredObject
{
public:
	virtual ~BSReferredObject();
	virtual void Destroy();

	unsigned int uiReferenceCount;
};

class SettingStub : public BSReferredObject
{
};

class Form : public BSReferredObject
{
};

// What the player has equipped in one slot: the equipped form and the game setting that owns the slot.
class EquippedItem
{
public:
	Form* pForm;
	void* pPad0[2];
	SettingStub* pGameSetting;
	void* pPad1;
};

// The scrap allocator keeps an eight-byte block header in front of the entries.
class BSScrapBlock
{
public:
	void* pBlockHeader;
	EquippedItem items[1];
};

class BSScrapArrayAllocator
{
public:
	void* pAllocated;
	BSScrapBlock* pBlock;
	void* pPad;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	~BSTArray();
};

extern "C" void BSScrapArrayAllocator_Deallocate(void* pAllocator);   // BSScrapArrayAllocator::Deallocate
extern "C" void BSTArrayBase_dtor(void* pBase);        // BSTArrayBase::~BSTArrayBase

template <class T, class Allocator>
BSTArray<T, Allocator>::~BSTArray()
{
	if (this->pBlock) {
		if (this->size) {
			EquippedItem* pItem = this->pBlock->items;
			size_t uiRemaining = this->size;
			do {
				SettingStub* pSetting = pItem->pGameSetting;
				if (pSetting) {
					long lCount = _InterlockedDecrement((long*)&pSetting->uiReferenceCount);
					if (lCount == 0) {
						pSetting->Destroy();
					}
				}
				Form* pForm = pItem->pForm;
				if (pForm) {
					long lFormCount = _InterlockedDecrement((long*)&pForm->uiReferenceCount);
					if (lFormCount == 0) {
						delete pForm;
					}
				}
				++pItem;
			} while (--uiRemaining > 0);
		}
		BSScrapArrayAllocator_Deallocate(this);
		this->size = 0;
	}
	BSTArrayBase_dtor(&this->size);
}

template class BSTArray<EquippedItem, BSScrapArrayAllocator>;
}   // namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_dtor

// @f4 0x1404dd260
namespace ns_BSTSmartPointer_BSScript_Object_BSTSmartPointerIntrusiveRefCount_dtor {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline MemoryManager* GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return &MemoryManager_Instance_cbuffer;
}

struct Resource;

int32_t BSScript_Object_DecRef(Resource* resource);
void BSScript_Object_dtor(Resource* resource);

// Destroys and frees the held resource once it reports it is no longer in use.
void BSTSmartPointer_BSScript_Object_BSTSmartPointerIntrusiveRefCount_dtor(Resource** holder)
{
    Resource* resource = *holder;
    if (resource && BSScript_Object_DecRef(resource) == 0) {
        BSScript_Object_dtor(resource);
        MemoryManager_Deallocate(GetMemoryManager(), resource, false);
    }
}
}   // namespace ns_BSTSmartPointer_BSScript_Object_BSTSmartPointerIntrusiveRefCount_dtor

// @f4 0x1404dd300
namespace ns_BSTThreadScrapFunction_dtor_TESConditionFunctions {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void BSTThreadScrapFunction_dtor_TESConditionFunctions();
};

void ObjectStub::BSTThreadScrapFunction_dtor_TESConditionFunctions()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace ns_BSTThreadScrapFunction_dtor_TESConditionFunctions

// @f4 0x1404dd370
namespace ns_std_Func_class_dtor_TESConditionFunctions {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_TESConditionFunctions(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_dtor_TESConditionFunctions

// @f4 0x1404dd3b0
namespace ns_std_function_BSContainer_ForEachResult_cdecl_BSScript_Object_dtor {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_BSContainer_ForEachResult_cdecl_BSScript_Object_dtor();
};

void ObjectStub::std_function_BSContainer_ForEachResult_cdecl_BSScript_Object_dtor()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace ns_std_function_BSContainer_ForEachResult_cdecl_BSScript_Object_dtor

// @f4 0x1404dd410
namespace ns_FindAliasWithScript_dtor {
struct FindAliasWithScript_dtor_RefObject {
    virtual void* Destroy(uint32_t flags);
    volatile long refCount;
};

struct FindAliasWithScript_dtor_Object {
    void** vtable;
    void* unused;
    FindAliasWithScript_dtor_RefObject* first;
    void* name;
    FindAliasWithScript_dtor_RefObject* second;
};

void BSFixedString_dtor(void* name);

extern void* TESObjectREFRDef_IAliasFunctor_vftable[];

// Destructor: releases the two reference-counted members and the name, then resets the vtable.
void FindAliasWithScript_dtor(FindAliasWithScript_dtor_Object* object)
{
    FindAliasWithScript_dtor_RefObject* second = object->second;
    if (second && _InterlockedDecrement(&second->refCount) == 0) {
        second->Destroy(1);
    }
    BSFixedString_dtor(&object->name);
    FindAliasWithScript_dtor_RefObject* first = object->first;
    if (first && _InterlockedDecrement(&first->refCount) == 0) {
        first->Destroy(1);
    }
    object->vtable = TESObjectREFRDef_IAliasFunctor_vftable;
}
}   // namespace ns_FindAliasWithScript_dtor

// @f4 0x1404dd480
namespace ns_GetItemCountFunctor_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void GetItemCountFunctor_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::GetItemCountFunctor_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_GetItemCountFunctor_dtor

// @f4 0x1404dd4d0
namespace ns_BSScript_Object_operator_delete {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* counter);

void BSScript_Object_operator_delete(void* memory)
{
    if (memory == NULL)
        return;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Instance_cbuffer.Deallocate(memory, false);
}
}   // namespace ns_BSScript_Object_operator_delete

// @f4 0x1404dd520
namespace ns_BSTSmartPointer_operator_assign_TESConditionFunctions {
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer {
    RefCounted* object;

    SmartPointer* BSTSmartPointer_operator_assign_TESConditionFunctions(const SmartPointer& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer* SmartPointer::BSTSmartPointer_operator_assign_TESConditionFunctions(const SmartPointer& other)
{
    RefCounted* newObject = other.object;
    RefCounted* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->refCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->refCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_TESConditionFunctions

// @f4 0x1404dd700
namespace ns_CheckIfItemIsEquippedFunctor_operator_call {
class Arg1;
struct Object;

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
	virtual unsigned char V46();
};

struct Object
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
};

unsigned char TESObjectREFR_WearingObject(unsigned __int64, Arg1*, unsigned int);

unsigned int CheckIfItemIsEquippedFunctor_operator_call(Object* apThis, Arg1* apArg1)
{
	unsigned char r0 = apArg1->V46();
	if ((unsigned char)r0)
	{
	unsigned char r1 = TESObjectREFR_WearingObject(apThis->u8, apArg1, 0);
	unsigned __int64 v0 = r1;
	if ((unsigned char)v0)
	{
	apThis->u0 = 0x3f800000;
	return 0;
	}
	}
	return 1;
}
}   // namespace ns_CheckIfItemIsEquippedFunctor_operator_call

// @f4 0x1404dd760
namespace ns_FindAliasWithScript_operator_call {
class BSFixedString;
class MemoryManager;
namespace BSScript {
class Object;
}
int FindAliasWithScript_operator_call(int64_t a1,int64_t a2);
namespace BSScript {
class Object {
public:
    unsigned int DecRef();
};
}
class BSFixedString {
public:
    char const * QString() const;
    unsigned int QLength() const;
};
class MemoryManager {
    friend int FindAliasWithScript_operator_call(int64_t a1,int64_t a2);
public:
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
uint8_t FindAndConvertPapyrusVariableValue_TESConditionFunctions(uint64_t, int64_t, int64_t, uint64_t, int64_t);

void BSScript_Object_dtor(uint8_t *);

int FindAliasWithScript_operator_call(int64_t a1,int64_t a2)
{
    uint8_t *self;
    uint8_t v1;
    char v2;
    uint32_t v3;
    int64_t *v4;
    uint64_t v5;
    char *v6;
    uint8_t *home_8;

    if (*(int64_t *)(a2 + 0x10) == *(int64_t *)(a1 + 8)) {
        v4 = (int64_t *)(*(uint64_t (**)(int64_t *))(**(int64_t **)(a1 + 0x20) + 0x198))(*(int64_t **)(a1 + 0x20));
        v5 = (*(uint64_t (**)(int64_t *, uint64_t, int64_t))(*v4 + 0x38))(v4,0xa1,a2);
        v3 = ((BSFixedString *)((uint8_t *)(a1 + 0x18)))->QLength();
        if (v3 != 0) {
            v1 = FindAndConvertPapyrusVariableValue_TESConditionFunctions(v5,a1 + 0x10,a1 + 0x18,*(uint64_t *)(a1 + 0x20), a1 + 0x28);
            *(uint8_t *)(a1 + 0x2c) = v1;
        }
        else {
            v4 = *(int64_t **)(a1 + 0x20);
            home_8 = (uint8_t *)0x0;
            v6 = ((char *)(((BSFixedString *)((uint8_t *)(*(int64_t *)(a1 + 0x10) + 0x10)))->QString()));
            v2 = (*(char (**)(int64_t *, uint64_t, char *, bool, uint8_t * *, uint8_t))(*v4 + 0xf8))(v4,v5,v6,true,&home_8,0);
            self = home_8;
            *(uint8_t *)(a1 + 0x2c) = ((v2 == '\0') || (v1 = 1, home_8 == (uint8_t *)0x0) ? 0 : v1);
            if ((home_8 != (uint8_t *)0x0) && (v3 = ((BSScript::Object *)(home_8))->DecRef(), v3 == 0)) {
                BSScript_Object_dtor(self);
                if (MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
                }
                ((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Deallocate((void *)(self), false);
            }
        }
    }
    return *(char *)(a1 + 0x2c) == '\0';
}
}   // namespace ns_FindAliasWithScript_operator_call

// @f4 0x1404dd8a0
namespace ns_GetItemCountFunctor_operator_call_BGSInventoryItem {
struct TrackedObject;

// BSTArray<TrackedObject*>: the shared heap block followed by the element count.
struct ObjectArray : BSTArrayHeapAllocator, BSTArrayBase
{
    TrackedObject** items() const { return static_cast<TrackedObject**>(data); }

    // Index of the first slot holding object, or 0xffffffff.
    uint32_t IndexOf(TrackedObject* const& object) const
    {
        uint32_t index = 0xffffffff;
        for (uint32_t i = 0; i < size && index == 0xffffffff; ++i)
        {
            if (items()[i] == object)
                index = i;
        }
        return index;
    }
};

// Keeps a running total over a set of tracked objects.
struct ObjectTally
{
    void* vtable;
    ObjectArray objects;  // 0x08
    uint32_t total;       // 0x20

    int GetItemCountFunctor_operator_call_BGSInventoryItem(TrackedObject* const& object);
};

int BGSInventoryItem_SumStackCounts(TrackedObject* const& object);

// Adds the object's amount to the total when it is one of the tracked objects.
int ObjectTally::GetItemCountFunctor_operator_call_BGSInventoryItem(TrackedObject* const& object)
{
    TrackedObject* key = object;
    ObjectArray& list = objects;
    if (list.IndexOf(key) < list.size)
        total += BGSInventoryItem_SumStackCounts(object);
    return 1;
}
}   // namespace ns_GetItemCountFunctor_operator_call_BGSInventoryItem

// @f4 0x1404dd900
namespace ns_GetItemCountFunctor_operator_call_TESForm {
class BSScrapArrayAllocator {
public:
    void* data;
    uint32_t capacity;
};

struct Item {
    void* vtbl;
};

struct Container {
    void* owner;
    void* data;
    uint32_t capacity;
    uint32_t reserved;
    BSTArrayBase base;
};

typedef bool (*ItemFn)(Item*);

int GetItemCountFunctor_operator_call_TESForm(Container* self, Item* item)
{
    if (item)
    {
        if ((*(ItemFn**)item)[0x170 / 8](item))
        {
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor((BSScrapArrayAllocator*)self);
            uint32_t idx = self->base.AddUninitialized(functor, self->capacity, 8);
            void** slot = (void**)((uint8_t*)self->data + (uint64_t)idx * 8);
            if (slot)
                *slot = item;
        }
    }
    return 1;
}
}   // namespace ns_GetItemCountFunctor_operator_call_TESForm

// @f4 0x1404dd980
namespace ns_IsRefAtLocationFunctor_operator_call {
extern "C" bool BGSLocation_IsRefAtLocation(void* self, void* a, uint32_t b);

struct Obj {
    uint64_t unk00;
    uint32_t unk08;
};

struct Arg {
    uint8_t unk00[0x1A];
    uint8_t unk1A;
};

extern "C" uint32_t IsRefAtLocationFunctor_operator_call(Obj* self, Arg* arg)
{
    if (arg->unk1A == 0x6B) {
        if (BGSLocation_IsRefAtLocation(arg, reinterpret_cast<void*>(self->unk00), 0)) {
            self->unk08 = 0x3F800000;
            return 0;
        }
    }
    return 1;
}
}   // namespace ns_IsRefAtLocationFunctor_operator_call

// @f4 0x1404dd9c0
namespace ns_std_Func_base_scalar_deleting_dtor_TESConditionFunctions {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char std_Func_base_vftable_4;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* std_Func_base_scalar_deleting_dtor_TESConditionFunctions(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &std_Func_base_vftable_4;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_std_Func_base_scalar_deleting_dtor_TESConditionFunctions

// @f4 0x1404dda10
namespace ns_std_Func_impl_scalar_deleting_dtor_TESConditionFunctions {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char std_Func_base_vftable_4;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* std_Func_impl_scalar_deleting_dtor_TESConditionFunctions(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &std_Func_base_vftable_4;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_TESConditionFunctions

// @f4 0x1404dda60
namespace ns_EquippedItem_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
    uint8_t pad10[0x10];
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(int);
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0(int);
    int m8; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* EquippedItem_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->m20 != 0)
    {
        Object2* value = apArg1->m20;
        long count0 = _InterlockedDecrement((long*)&apArg1->m20->m8);
        if (count0 == 0)
        {
            value->vf1(apArg2);
        }
    }
    if (apArg1->m8 != 0)
    {
        Object3* value2 = apArg1->m8;
        if (_InterlockedDecrement((long*)&apArg1->m8->m8) == 0)
        {
            value2->vf0(1);
        }
    }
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
}   // namespace ns_EquippedItem_scalar_deleting_dtor

// @f4 0x1404ddaf0
namespace ns_FindAliasWithScript_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object3* m10; // +0x10
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void* vf0(int);
    int m8; // +0x8
};

struct Object3
{
    virtual void* vf0(int);
    int m8; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char TESObjectREFRDef_IAliasFunctor_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);

void* FindAliasWithScript_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->m20 != 0)
    {
        Object2* value = apArg1->m20;
        if (_InterlockedDecrement((long*)&apArg1->m20->m8) == 0)
        {
            value->vf0(1);
        }
    }
    BSFixedString_dtor(&apArg1->m18);
    if (apArg1->m10 != 0)
    {
        Object3* value4 = apArg1->m10;
        if (_InterlockedDecrement((long*)&apArg1->m10->m8) == 0)
        {
            value4->vf0(1);
        }
    }
    apArg1->m0 = TESObjectREFRDef_IAliasFunctor_vftable;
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
}   // namespace ns_FindAliasWithScript_scalar_deleting_dtor

// @f4 0x1404ddb90
namespace ns_IVisitProcedures_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IVisitProcedures_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* IVisitProcedures_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IVisitProcedures_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_IVisitProcedures_scalar_deleting_dtor

// @f4 0x1404ddbe0
namespace ns_BSScript_Object_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_Object_dtor(void*, int);

void* BSScript_Object_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_Object_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (apArg1 != 0)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
        }
    }
    return apArg1;
}
}   // namespace ns_BSScript_Object_scalar_deleting_dtor

// @f4 0x1404ddc50
namespace ns_BSScript_Variable_AsBool {
struct SomeObject {
    void* unk00;
    uint64_t target;
};

int BSScript_TypeInfo_GetRawType(SomeObject* object);

bool BSScript_Variable_AsBool(SomeObject* object)
{
    bool result = false;
    if (BSScript_TypeInfo_GetRawType(object) == 5)
        result = object->target != 0;
    return result;
}
}   // namespace ns_BSScript_Variable_AsBool

// @f4 0x1404ddc80
namespace ns_BSScript_Variable_AsFloat {
extern "C" {
    int32_t BSScript_TypeInfo_GetRawType(void* self);
}

struct TargetObject {
    uint64_t unk_field_0;
    float unk_field_8;
};

float BSScript_Variable_AsFloat(TargetObject* self) {
    if (BSScript_TypeInfo_GetRawType(self) == 4) {
        return self->unk_field_8;
    }
    return 0.0f;
}
}   // namespace ns_BSScript_Variable_AsFloat

// @f4 0x1404ddcb0
namespace ns_BSScript_Variable_AsInt {
extern "C" {
    int32_t BSScript_TypeInfo_GetRawType(void* self);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint32_t unk_field_2;
    uint32_t unk_field_3;
    uint32_t unk_field_4;
    uint32_t unk_field_5;
    uint32_t unk_field_6;
    uint32_t unk_field_7;
    uint32_t unk_field_8;
};

int32_t BSScript_Variable_AsInt(TargetObject* self) {
    if (BSScript_TypeInfo_GetRawType(self) == 3) {
        return (int32_t)self->unk_field_2;
    }
    return 0;
}
}   // namespace ns_BSScript_Variable_AsInt

// @f4 0x1404ddce0
namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_Clear {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    uint8_t pad10[0x8];
    int m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object3
{
    Object5* m0; // +0x0
    uint8_t pad8[0x10];
    Object4* m18; // +0x18
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object5
{
    virtual void vf0(int);
    int m8; // +0x8
};


void BSScrapArrayAllocator_Deallocate(Object*);

void BSTArray_EquippedItem_BSScrapArrayAllocator_Clear(Object* apArg1, unsigned char apArg2)
{
    Object3* value8 = (Object3*)apArg1->m8;
    if (apArg1->m8 != 0)
    {
        Object3* value7 = (Object3*)apArg1->m8;
        if (apArg1->m18 != 0)
        {
            void* value = &apArg1->m8->m8;
            int value2 = apArg1->m18;
            Object3* cur = (Object3*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                if (cur->m18 != 0)
                {
                    Object4* value5 = cur->m18;
                    long count0 = _InterlockedDecrement((long*)&cur->m18->m8);
                    if (count0 == 0)
                    {
                        value5->vf1();
                    }
                }
                if (cur->m0 != 0)
                {
                    Object5* value6 = cur->m0;
                    if (_InterlockedDecrement((long*)&cur->m0->m8) == 0)
                    {
                        value6->vf0(1);
                    }
                }
                cur = (Object3*)((uint8_t*)cur + 0x28);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value7 = cur;
        }
        if (apArg2 != 0)
        {
            BSScrapArrayAllocator_Deallocate(apArg1);
        }
        apArg1->m18 = 0;
        value8 = value7;
    }
}
}   // namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_Clear

// @f4 0x1404ddd70
namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_DestructItems {
struct Ref1
{
    virtual void* Delete(uint32_t flags);
    volatile long refCount;         // 0x08
};

struct Ref2
{
    virtual void Dummy0();
    virtual void Destroy();
    volatile long refCount;         // 0x08
};

struct Element
{
    uint8_t pad00[8];
    Ref1* first;          // 0x08
    uint8_t pad10[0x10];
    Ref2* second;         // 0x20

    ~Element() throw()
    {
        Ref2* b = second;
        if (b && _InterlockedDecrement(&b->refCount) == 0)
            b->Destroy();
        Ref1* a = first;
        if (a && _InterlockedDecrement(&a->refCount) == 0)
            a->Delete(1);
    }
};

struct Array
{
    uint8_t pad00[8];
    Element* data;        // 0x08

    void BSTArray_EquippedItem_BSScrapArrayAllocator_DestructItems(uint32_t first, uint32_t count);
};

void Array::BSTArray_EquippedItem_BSScrapArrayAllocator_DestructItems(uint32_t first, uint32_t count)
{
    Element* e = &data[first];
    for (uint32_t i = 0; i < count; ++i)
        e[i].~Element();
}
}   // namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_DestructItems

// @f4 0x1404dddf0
namespace ns_BSScript_TypeTraits_int_ExtractFromVariable {
extern "C" {
    int32_t BSScript_TypeInfo_GetRawType(void* self);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint32_t unk_field_2;
    uint32_t unk_field_3;
    uint32_t unk_field_4;
    uint32_t unk_field_5;
    uint32_t unk_field_6;
    uint32_t unk_field_7;
    uint32_t unk_field_8;
};

int32_t BSScript_TypeTraits_int_ExtractFromVariable(TargetObject* self) {
    if (BSScript_TypeInfo_GetRawType(self) == 3) {
        return (int32_t)self->unk_field_2;
    }
    return 0;
}
}   // namespace ns_BSScript_TypeTraits_int_ExtractFromVariable

// @f4 0x1404dde20
namespace ns_BSScript_TypeTraits_float_ExtractFromVariable {
extern "C" {
    int32_t BSScript_TypeInfo_GetRawType(void* self);
}

struct TargetObject {
    uint64_t unk_field_0;
    float unk_field_8;
};

float BSScript_TypeTraits_float_ExtractFromVariable(TargetObject* self) {
    if (BSScript_TypeInfo_GetRawType(self) == 4) {
        return self->unk_field_8;
    }
    return 0.0f;
}
}   // namespace ns_BSScript_TypeTraits_float_ExtractFromVariable

// @f4 0x1404dde50
namespace ns_BSScript_TypeTraits_bool_ExtractFromVariable {
namespace BSScript {

// The type of a script value.  src: modding community (Buffout 4 PDB)
class TypeInfo {
public:
    // The raw type codes.  src: reasoned (int 3 and bool 5, read from the code)
    enum RawType { kNone = 0, kObject = 1, kString = 2, kInt = 3, kFloat = 4, kBool = 5 };

    // BSScript::TypeInfo::GetRawType  // src: modding community (Buffout 4 PDB)
    RawType BSScript_TypeInfo_GetRawType() const;

    uint64_t data;
};

// A script value: its type and the value.  src: modding community (Buffout 4 PDB)
class Variable {
public:
    TypeInfo varType;
    union {
        int i;
        uint32_t u;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

// src: RTTI (class key)
class IVirtualMachine;

// Moves values between C++ and scripts.  src: modding community (Buffout 4 PDB)
template <class T>
struct TypeTraits {
    static T ExtractFromVariable(Variable& var, IVirtualMachine& vm);
};

// The script value as a bool; false when it is not one.  src: modding community (Buffout 4 PDB)
template <>
bool TypeTraits<bool>::ExtractFromVariable(Variable& var, IVirtualMachine& vm)
{
    bool result = false;
    if (var.varType.BSScript_TypeInfo_GetRawType() == TypeInfo::kBool) {
        result = var.value.p != 0;
    }
    return result;
}

}
}   // namespace ns_BSScript_TypeTraits_bool_ExtractFromVariable

// @f4 0x1404ddf60
namespace ns_AIProcess_GetEquippedItems_u_char_BSScrapArray_EquippedItem {
uint64_t AIProcess_ForEachEquippedItem_lambda_82386431(uint64_t, uint64_t, uint64_t);

uint32_t AIProcess_GetEquippedItems_u_char_BSScrapArray_EquippedItem(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    uint64_t outputValue1;
    outputValue1 = arg3;
    AIProcess_ForEachEquippedItem_lambda_82386431(arg1, arg2, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg3 + 0x18);
    return value3;
}
}   // namespace ns_AIProcess_GetEquippedItems_u_char_BSScrapArray_EquippedItem

// @f4 0x1404ddf90
namespace ns_ActorState_GetFlyState {
struct Record
{
    unsigned char unknown[8];
    unsigned value;
};

unsigned ActorState_GetFlyState(const Record* self)
{
    return (self->value >> 0xe) & 7;
}
}   // namespace ns_ActorState_GetFlyState

// @f4 0x1404ddfa0
namespace ns_ActorState_GetFlying {
// Same code as 0x140dc3af0 (matched). Original name unknown.

struct TargetStruct
{
    uint8_t unk00[8];
    uint32_t unk08;
};

extern "C" bool ActorState_GetFlying(TargetStruct* self)
{
    uint32_t val = self->unk08;
    uint32_t extracted = (val >> 14) & 7;

    if (extracted != 0 && extracted != 5)
    {
        return true;
    }

    return false;
}
}   // namespace ns_ActorState_GetFlying

// @f4 0x1429d0dd0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESConditionFunctions {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESConditionFunctions();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESConditionFunctions() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESConditionFunctions);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESConditionFunctions

// @f4 0x1429d0e00
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESConditionFunctions {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESConditionFunctions()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESConditionFunctions

// @f4 0x1429d0e10
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_TESConditionFunctions {
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_TESConditionFunctions

// @f4 0x1429d0e60
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESConditionFunctions {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_TESConditionFunctions();

void init_BSResource_StreamerTraits_MaxKeyValue_TESConditionFunctions()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TESConditionFunctions);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESConditionFunctions

// @f4 0x1429d0e70
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESConditionFunctions_2 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_TESConditionFunctions_2();

void init_BSResource_StreamerTraits_MaxKeyValue_TESConditionFunctions_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TESConditionFunctions_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESConditionFunctions_2

// @f4 0x1429d0e80
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESConditionFunctions_3 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_TESConditionFunctions_3();

void init_BSResource_StreamerTraits_MaxKeyValue_TESConditionFunctions_3()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TESConditionFunctions_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESConditionFunctions_3

// @f4 0x1429d0e90
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESConditionFunctions_4 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_TESConditionFunctions_4();

void init_BSResource_StreamerTraits_MaxKeyValue_TESConditionFunctions_4()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TESConditionFunctions_4);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESConditionFunctions_4

// @f4 0x1429d0ea0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESConditionFunctions_5 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_TESConditionFunctions_5();

void init_BSResource_StreamerTraits_MaxKeyValue_TESConditionFunctions_5()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TESConditionFunctions_5);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESConditionFunctions_5

// @f4 0x1429d0eb0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESConditionFunctions_6 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_TESConditionFunctions_6();

void init_BSResource_StreamerTraits_MaxKeyValue_TESConditionFunctions_6()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TESConditionFunctions_6);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESConditionFunctions_6

// @f4 0x1429d0ec0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESConditionFunctions_7 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_TESConditionFunctions_7();

void init_BSResource_StreamerTraits_MaxKeyValue_TESConditionFunctions_7()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TESConditionFunctions_7);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESConditionFunctions_7

// @f4 0x1429d0ed0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESConditionFunctions_8 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_TESConditionFunctions_8();

void init_BSResource_StreamerTraits_MaxKeyValue_TESConditionFunctions_8()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TESConditionFunctions_8);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESConditionFunctions_8

// @f4 0x1429d0ee0
namespace ns_init_BSAttachTechniques_AttachTechniqueM_TESConditionFunctions {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void atexit_atonexit(void (*)());
void atexit_BSAttachTechniques_AttachTechniqueM_TESConditionFunctions();

void init_BSAttachTechniques_AttachTechniqueM_TESConditionFunctions()
{
    atexit_atonexit(atexit_BSAttachTechniques_AttachTechniqueM_TESConditionFunctions);
}
}   // namespace ns_init_BSAttachTechniques_AttachTechniqueM_TESConditionFunctions

// @f4 0x1429d0ef0
namespace ns_init_DEG_15_TESConditionFunctions {
extern float DEG_1_TESConditionFunctions;
extern float real_41700000;
extern float DEG_15_TESConditionFunctions;

void init_DEG_15_TESConditionFunctions()
{
	DEG_15_TESConditionFunctions = real_41700000 * DEG_1_TESConditionFunctions;
}
}   // namespace ns_init_DEG_15_TESConditionFunctions

// @f4 0x1429d0f10
namespace ns_init_DEG_180_TESConditionFunctions {
extern float DEG_1_TESConditionFunctions;
extern float real_43340000;
extern float DEG_180_TESConditionFunctions;

void init_DEG_180_TESConditionFunctions()
{
	DEG_180_TESConditionFunctions = real_43340000 * DEG_1_TESConditionFunctions;
}
}   // namespace ns_init_DEG_180_TESConditionFunctions

// @f4 0x1429d0f30
namespace ns_init_DEG_1_TESConditionFunctions {
extern float DEG_TO_RAD_TESConditionFunctions;
extern float DEG_1_TESConditionFunctions;

void init_DEG_1_TESConditionFunctions()
{
    DEG_1_TESConditionFunctions = DEG_TO_RAD_TESConditionFunctions;
}
}   // namespace ns_init_DEG_1_TESConditionFunctions

// @f4 0x1429d0f50
namespace ns_init_DEG_270_TESConditionFunctions {
extern float DEG_1_TESConditionFunctions;
extern float real_43870000;
extern float DEG_270_TESConditionFunctions;

void init_DEG_270_TESConditionFunctions()
{
	DEG_270_TESConditionFunctions = real_43870000 * DEG_1_TESConditionFunctions;
}
}   // namespace ns_init_DEG_270_TESConditionFunctions

// @f4 0x1429d0f70
namespace ns_init_DEG_360_TESConditionFunctions {
extern float DEG_1_TESConditionFunctions;
extern float real_43b40000;
extern float DEG_360_TESConditionFunctions;

void init_DEG_360_TESConditionFunctions()
{
	DEG_360_TESConditionFunctions = real_43b40000 * DEG_1_TESConditionFunctions;
}
}   // namespace ns_init_DEG_360_TESConditionFunctions

// @f4 0x1429d0f90
namespace ns_init_DEG_45_TESConditionFunctions {
// dynamic initializer for DEG_45  // src: PDB 1.10.155
extern const float real_42340000;
extern float DEG_1_TESConditionFunctions;
extern float DEG_45_TESConditionFunctions;

void init_DEG_45_TESConditionFunctions()
{
    DEG_45_TESConditionFunctions = real_42340000 * DEG_1_TESConditionFunctions;
}
}   // namespace ns_init_DEG_45_TESConditionFunctions

// @f4 0x1429d0fb0
namespace ns_init_DEG_90_TESConditionFunctions {
extern float DEG_1_TESConditionFunctions;
extern float real_42b40000;
extern float DEG_90_TESConditionFunctions;

void init_DEG_90_TESConditionFunctions()
{
	DEG_90_TESConditionFunctions = real_42b40000 * DEG_1_TESConditionFunctions;
}
}   // namespace ns_init_DEG_90_TESConditionFunctions

// @f4 0x1429d0fd0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESConditionFunctions {
extern unsigned char EmptyIdentifierSC_TESConditionFunctions[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESConditionFunctions()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_TESConditionFunctions, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESConditionFunctions

// @f4 0x1429d1040
namespace ns_init_bhkConvert_fBS2HkScaleSC_TESConditionFunctions {
extern float fHk2BSScaleSC_TESConditionFunctions;
extern float fBS2HkScaleSC_TESConditionFunctions;

float init_bhkConvert_fBS2HkScaleSC_TESConditionFunctions()
{
    fBS2HkScaleSC_TESConditionFunctions = 1.0f / fHk2BSScaleSC_TESConditionFunctions;
    return 1.0f / fHk2BSScaleSC_TESConditionFunctions;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_TESConditionFunctions

// @f4 0x1429d1060
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESConditionFunctions {
extern float DEG_15_TESConditionFunctions;
extern float fMaxAngleToConsiderForwardC_TESConditionFunctions;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TESConditionFunctions()
{
    fMaxAngleToConsiderForwardC_TESConditionFunctions = DEG_15_TESConditionFunctions;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESConditionFunctions

// @f4 0x1429d1080
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESConditionFunctions {
extern float DEG_15_TESConditionFunctions;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESConditionFunctions;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESConditionFunctions()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESConditionFunctions = DEG_15_TESConditionFunctions;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESConditionFunctions

// @f4 0x1429d10a0
namespace ns_init_Movement_Constants_fSmallAngleS_TESConditionFunctions {
extern float DEG_1_TESConditionFunctions;
extern float fSmallAngleS_TESConditionFunctions;

void init_Movement_Constants_fSmallAngleS_TESConditionFunctions()
{
    fSmallAngleS_TESConditionFunctions = DEG_1_TESConditionFunctions;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_TESConditionFunctions

// @f4 0x1429d10c0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESConditionFunctions {
extern float DEG_1_TESConditionFunctions;
extern float fSmallAngleSpeedS_TESConditionFunctions;

void init_Movement_Constants_fSmallAngleSpeedS_TESConditionFunctions()
{
    fSmallAngleSpeedS_TESConditionFunctions = DEG_1_TESConditionFunctions;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESConditionFunctions

// @f4 0x1429d10e0
namespace ns_init_BSScript_Constants_sBaseObjectNameC_TESConditionFunctions {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_TESConditionFunctions;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_TESConditionFunctions();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_TESConditionFunctions()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_TESConditionFunctions, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_TESConditionFunctions);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_TESConditionFunctions

// @f4 0x1429d1110
namespace ns_init_BSScript_Constants_sEmptyStateNameC_TESConditionFunctions {
extern unsigned char string_2[];
extern unsigned char sEmptyStateNameC_TESConditionFunctions[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_TESConditionFunctions();

void init_BSScript_Constants_sEmptyStateNameC_TESConditionFunctions()
{
    BSFixedString_ctor_char(sEmptyStateNameC_TESConditionFunctions, string_2);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_TESConditionFunctions);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_TESConditionFunctions

// @f4 0x1429d1140
namespace ns_init_BSScript_Constants_sSelfVarNameC_TESConditionFunctions {
class BSFixedString;

extern BSFixedString sSelfVarNameC_TESConditionFunctions;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_TESConditionFunctions();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_TESConditionFunctions()
{
    BSFixedString_ctor_char(&sSelfVarNameC_TESConditionFunctions, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_TESConditionFunctions);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_TESConditionFunctions

// @f4 0x1429d1170
namespace ns_init_BSScript_Constants_sStateVarNameC_TESConditionFunctions {
class BSFixedString;

extern BSFixedString sStateVarNameC_TESConditionFunctions;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_TESConditionFunctions();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_TESConditionFunctions()
{
    BSFixedString_ctor_char(&sStateVarNameC_TESConditionFunctions, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_TESConditionFunctions);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_TESConditionFunctions

// @f4 0x1429d11a0
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_TESConditionFunctions {
extern unsigned char string_2[];
extern unsigned char sUngroupedPropertyGroupNameC_TESConditionFunctions[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_TESConditionFunctions();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_TESConditionFunctions()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_TESConditionFunctions, string_2);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_TESConditionFunctions);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_TESConditionFunctions

// @f4 0x1429d11d0
namespace ns_init_ScriptShared_sUserFlagConditional_TESConditionFunctions {
class BSFixedString;

extern BSFixedString sUserFlagConditional_TESConditionFunctions;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_ScriptShared_sUserFlagConditional_TESConditionFunctions();
extern int atexit_atonexit(void (*cleanup)());

void init_ScriptShared_sUserFlagConditional_TESConditionFunctions()
{
    BSFixedString_ctor_char(&sUserFlagConditional_TESConditionFunctions, "conditional");
    atexit_atonexit(atexit_ScriptShared_sUserFlagConditional_TESConditionFunctions);
}
}   // namespace ns_init_ScriptShared_sUserFlagConditional_TESConditionFunctions

// @f4 0x1429d1200
namespace ns_init_bhkConvert_vBS2HkScaleSC_TESConditionFunctions {
extern "C" float fBS2HkScaleSC_TESConditionFunctions;
extern "C" float vBS2HkScaleSC_TESConditionFunctions;
extern "C" float vBS2HkScaleSC_m128_f32_1_TESConditionFunctions;
extern "C" float vBS2HkScaleSC_m128_f32_2_TESConditionFunctions;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_TESConditionFunctions()
{
    float v = fBS2HkScaleSC_TESConditionFunctions;
    vBS2HkScaleSC_TESConditionFunctions = v;
    vBS2HkScaleSC_m128_f32_1_TESConditionFunctions = v;
    vBS2HkScaleSC_m128_f32_2_TESConditionFunctions = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_TESConditionFunctions

// @f4 0x1429d1230
namespace ns_init_bhkConvert_vHk2BSScaleSC_TESConditionFunctions {
extern "C" float fHk2BSScaleSC_TESConditionFunctions;
extern "C" float vHk2BSScaleSC_TESConditionFunctions;
extern "C" float vHk2BSScaleSC_m128_f32_1_TESConditionFunctions;
extern "C" float vHk2BSScaleSC_m128_f32_2_TESConditionFunctions;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_TESConditionFunctions()
{
    float v = fHk2BSScaleSC_TESConditionFunctions;
    vHk2BSScaleSC_TESConditionFunctions = v;
    vHk2BSScaleSC_m128_f32_1_TESConditionFunctions = v;
    vHk2BSScaleSC_m128_f32_2_TESConditionFunctions = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_TESConditionFunctions

// @f4 0x142b6c1c0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESConditionFunctions {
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
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESConditionFunctions()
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESConditionFunctions

// @f4 0x142b6c220
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESConditionFunctions {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESConditionFunctions()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESConditionFunctions

// @f4 0x142b6c230
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESConditionFunctions_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESConditionFunctions_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESConditionFunctions_2

// @f4 0x142b6c240
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESConditionFunctions_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESConditionFunctions_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESConditionFunctions_3

// @f4 0x142b6c250
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESConditionFunctions_4 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESConditionFunctions_4()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESConditionFunctions_4

// @f4 0x142b6c260
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESConditionFunctions_5 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESConditionFunctions_5()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESConditionFunctions_5

// @f4 0x142b6c270
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESConditionFunctions_6 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESConditionFunctions_6()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESConditionFunctions_6

// @f4 0x142b6c280
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESConditionFunctions_7 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESConditionFunctions_7()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESConditionFunctions_7

// @f4 0x142b6c290
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESConditionFunctions_8 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESConditionFunctions_8()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESConditionFunctions_8

// @f4 0x142b6c2a0
namespace ns_atexit_BSAttachTechniques_AttachTechniqueM_TESConditionFunctions {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AttachTechniqueM_at_8_TESConditionFunctions;
void BSTScatterTableBase_dtor_BGSAttachTechniques_2(void *object);

void atexit_BSAttachTechniques_AttachTechniqueM_TESConditionFunctions() { BSTScatterTableBase_dtor_BGSAttachTechniques_2(&AttachTechniqueM_at_8_TESConditionFunctions); }
}   // namespace ns_atexit_BSAttachTechniques_AttachTechniqueM_TESConditionFunctions

// @f4 0x142b6c2f0
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_TESConditionFunctions {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_TESConditionFunctions;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_TESConditionFunctions() { BSFixedString_dtor(&sBaseObjectNameC_TESConditionFunctions); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_TESConditionFunctions

// @f4 0x142b6c300
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_TESConditionFunctions {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_TESConditionFunctions;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_TESConditionFunctions() { BSFixedString_dtor(&sEmptyStateNameC_TESConditionFunctions); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_TESConditionFunctions

// @f4 0x142b6c310
namespace ns_atexit_anonymous_namespace_FindPapyrusObjectOnRef_sObjRefTypeC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sObjRefTypeC;
void BSFixedString_dtor(void *object);

void atexit_anonymous_namespace_FindPapyrusObjectOnRef_sObjRefTypeC() { BSFixedString_dtor(&sObjRefTypeC); }
}   // namespace ns_atexit_anonymous_namespace_FindPapyrusObjectOnRef_sObjRefTypeC

// @f4 0x142b6c320
namespace ns_atexit_anonymous_namespace_FindPapyrusObjectOnRef_sRefAliasTypeC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sRefAliasTypeC;
void BSFixedString_dtor(void *object);

void atexit_anonymous_namespace_FindPapyrusObjectOnRef_sRefAliasTypeC() { BSFixedString_dtor(&sRefAliasTypeC); }
}   // namespace ns_atexit_anonymous_namespace_FindPapyrusObjectOnRef_sRefAliasTypeC

// @f4 0x142b6c330
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_TESConditionFunctions {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_TESConditionFunctions;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_TESConditionFunctions() { BSFixedString_dtor(&sSelfVarNameC_TESConditionFunctions); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_TESConditionFunctions

// @f4 0x142b6c340
namespace ns_atexit_BSScript_Constants_sStateVarNameC_TESConditionFunctions {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_TESConditionFunctions;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_TESConditionFunctions() { BSFixedString_dtor(&sStateVarNameC_TESConditionFunctions); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_TESConditionFunctions

// @f4 0x142b6c350
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_TESConditionFunctions {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_TESConditionFunctions;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_TESConditionFunctions() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_TESConditionFunctions); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_TESConditionFunctions

// @f4 0x142b6c360
namespace ns_atexit_ScriptShared_sUserFlagConditional_TESConditionFunctions {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUserFlagConditional_TESConditionFunctions;
void BSFixedString_dtor(void *object);

void atexit_ScriptShared_sUserFlagConditional_TESConditionFunctions() { BSFixedString_dtor(&sUserFlagConditional_TESConditionFunctions); }
}   // namespace ns_atexit_ScriptShared_sUserFlagConditional_TESConditionFunctions
