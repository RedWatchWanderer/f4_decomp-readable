// Functions of shared/misc/Workshop in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "TESForm.h"
#include "BaseFormComponent.h"
#include <stdlib.h>
#include <new>
#include <type_traits>
#include <functional>
#include <stdint.h>
#include <stddef.h>
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "TESObjectREFR.h"
#include <string.h>
#include "MemoryManager.h"
#include <vector>
#include <memory>
#include <xutility>
#include <emmintrin.h>
#include <utility>
#include "BSScrapArray.h"
#include "NiPoint3.h"

// @f4 0x140222060
namespace ns_BSTArray_ForEach_lambda_09da1860 {
// BSTArray_ForEach_lambda_09da1860: hands each item of an array that passes the filter to lambda_7cb17451_operator_call with the filter's target, stopping
// with that result when it is anything but 1 (continue); 1 otherwise. An item passes when the filter has no name, or
// when the item is of the kind anonymous_namespace_ForEachConnectPoint_lambda_7cb17451_parentNameStr and ConnectPointNamesMatch_BSFixedString_BSFixedString matches the name against it. The array, its items and
// the filter are private stand-ins; BSTArray's begin/end are written as the shared header's fields allow.

class Kind;
class Name;
class Target;

struct ItemKey
{
    uint8_t unknown000[0x8];
};

struct Item
{
    uint8_t unknown000[0x8];
    Kind* kind;
    ItemKey key;
};

extern Kind* anonymous_namespace_ForEachConnectPoint_lambda_7cb17451_parentNameStr;
bool ConnectPointNamesMatch_BSFixedString_BSFixedString(Name* name, ItemKey* key);
uint32_t lambda_7cb17451_operator_call(Target* target, Item** item);

struct NameFilter
{
    bool Matches(Item* const& item) const
    {
        return *name && item->kind == anonymous_namespace_ForEachConnectPoint_lambda_7cb17451_parentNameStr && ConnectPointNamesMatch_BSFixedString_BSFixedString(*name, &item->key);
    }

    uint32_t operator()(Item*& item) const
    {
        uint32_t result = 1;
        if (Matches(item) || !*name)
            result = lambda_7cb17451_operator_call(target, &item);
        return result;
    }

    Name** name;
    Target* target;
};

struct ItemArray
{
    bool empty() const { return base.size == 0; }
    Item** begin() { return empty() ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() { return empty() ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    uint32_t BSTArray_ForEach_lambda_09da1860(NameFilter& filter);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t ItemArray::BSTArray_ForEach_lambda_09da1860(NameFilter& filter)
{
    uint32_t result = 1;
    for (Item*& item : *this)
    {
        result = filter(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_09da1860

// @f4 0x140222130
namespace ns_BSTArray_ForEach_lambda_303ce1ae {
// BSTArray_ForEach_lambda_303ce1ae: hands each item of an array that passes the filter to lambda_711f7a2c_operator_call with the filter's target, stopping
// with that result when it is anything but 1 (continue); 1 otherwise. An item passes when the filter has no name, or
// when the item is of the kind anonymous_namespace_ForEachConnectPoint_lambda_711f7a2c_parentNameStr and ConnectPointNamesMatch_BSFixedString_BSFixedString matches the name against it. The array, its items and
// the filter are private stand-ins; BSTArray's begin/end are written as the shared header's fields allow.

class Kind;
class Name;
class Target;

struct ItemKey
{
    uint8_t unknown000[0x8];
};

struct Item
{
    uint8_t unknown000[0x8];
    Kind* kind;
    ItemKey key;
};

extern Kind* anonymous_namespace_ForEachConnectPoint_lambda_711f7a2c_parentNameStr;
bool ConnectPointNamesMatch_BSFixedString_BSFixedString(Name* name, ItemKey* key);
uint32_t lambda_711f7a2c_operator_call(Target* target, Item** item);

struct NameFilter
{
    bool Matches(Item* const& item) const
    {
        return *name && item->kind == anonymous_namespace_ForEachConnectPoint_lambda_711f7a2c_parentNameStr && ConnectPointNamesMatch_BSFixedString_BSFixedString(*name, &item->key);
    }

    uint32_t operator()(Item*& item) const
    {
        uint32_t result = 1;
        if (Matches(item) || !*name)
            result = lambda_711f7a2c_operator_call(target, &item);
        return result;
    }

    Name** name;
    Target* target;
};

struct ItemArray
{
    bool empty() const { return base.size == 0; }
    Item** begin() { return empty() ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() { return empty() ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    uint32_t BSTArray_ForEach_lambda_303ce1ae(NameFilter& filter);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t ItemArray::BSTArray_ForEach_lambda_303ce1ae(NameFilter& filter)
{
    uint32_t result = 1;
    for (Item*& item : *this)
    {
        result = filter(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_303ce1ae

// @f4 0x140222200
namespace ns_BSTArray_ForEach_lambda_aad38bcc {
// BSTArray_ForEach_lambda_aad38bcc: hands each item of an array that passes the filter to lambda_251b328c_operator_call with the filter's target, stopping
// with that result when it is anything but 1 (continue); 1 otherwise. An item passes when the filter has no name, or
// when the item is of the kind anonymous_namespace_ForEachConnectPoint_lambda_251b328c_parentNameStr and ConnectPointNamesMatch_BSFixedString_BSFixedString matches the name against it. The array, its items and
// the filter are private stand-ins; BSTArray's begin/end are written as the shared header's fields allow.

class Kind;
class Name;
class Target;

struct ItemKey
{
    uint8_t unknown000[0x8];
};

struct Item
{
    uint8_t unknown000[0x8];
    Kind* kind;
    ItemKey key;
};

extern Kind* anonymous_namespace_ForEachConnectPoint_lambda_251b328c_parentNameStr;
bool ConnectPointNamesMatch_BSFixedString_BSFixedString(Name* name, ItemKey* key);
uint32_t lambda_251b328c_operator_call(Target* target, Item** item);

struct NameFilter
{
    bool Matches(Item* const& item) const
    {
        return *name && item->kind == anonymous_namespace_ForEachConnectPoint_lambda_251b328c_parentNameStr && ConnectPointNamesMatch_BSFixedString_BSFixedString(*name, &item->key);
    }

    uint32_t operator()(Item*& item) const
    {
        uint32_t result = 1;
        if (Matches(item) || !*name)
            result = lambda_251b328c_operator_call(target, &item);
        return result;
    }

    Name** name;
    Target* target;
};

struct ItemArray
{
    bool empty() const { return base.size == 0; }
    Item** begin() { return empty() ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() { return empty() ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    uint32_t BSTArray_ForEach_lambda_aad38bcc(NameFilter& filter);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t ItemArray::BSTArray_ForEach_lambda_aad38bcc(NameFilter& filter)
{
    uint32_t result = 1;
    for (Item*& item : *this)
    {
        result = filter(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_aad38bcc

// @f4 0x1402222d0
namespace ns_BSTSetBase_ForEach_lambda_5067e6c8 {
struct Slot {
    uint64_t field_00;
    void* key;
};

static bool IsEmpty(const Slot* current, const Slot* end) { return current < end && current->key == 0; }

struct Table {
    uint64_t field_00;
    uint32_t field_08;
    uint32_t count;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    Slot* slots;
};

extern int lambda_5067e6c8_operator_call(void* context, Slot* slot);
int BSTSetBase_ForEach_lambda_5067e6c8(Table* table, void* context) {
    Slot* begin = table->slots;
    Slot* current = nullptr;
    Slot* end = nullptr;
    if (begin != nullptr) {
        end = begin + table->count;
        current = begin;
        while (IsEmpty(current, end))
            ++current;
    }
    Slot* last = nullptr;
    if (begin != nullptr) {
        last = begin + table->count;
    }
    int result = 1;
    while (current != last && result == 1) {
        result = lambda_5067e6c8_operator_call(context, current);
        do {
            ++current;
        } while (current < end && current->key == 0);
    }
    return result;
}
}   // namespace ns_BSTSetBase_ForEach_lambda_5067e6c8

// @f4 0x140222380
namespace ns_BSTArray_ForEach_lambda_5f65c589 {
struct Elem
{
    void* ptr;
    int value;
    int pad;
};

struct ElemArray
{
    Elem* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
    Elem* begin() { return size == 0 ? 0 : data; }
    Elem* end() { return size == 0 ? 0 : data + size; }
};

struct Slot
{
    void* ptr;
    int value;
};

struct Form
{
    char pad[0x1a];
    uint8_t type;
};

struct Ctx
{
    Slot* slot;
    int* result;
    int** out;
};

extern void* MapMarkerRefType_DO_pForm;
Form* TESForm_GetFormByNumericID(int id);
int* TESObjectREFR_GetHandle(Form* form, void* tmp);

int BSTArray_ForEach_lambda_5f65c589(ElemArray* arr, Ctx* ctx)
{
    Elem* it = arr->begin();
    Elem* last = arr->end();
    int result = 1;
    for (; it != last; ++it)
    {
        ctx->slot->ptr = it->ptr;
        ctx->slot->value = it->value;
        int r = 1;
        Slot* slot = ctx->slot;
        int** out = ctx->out;
        if (MapMarkerRefType_DO_pForm && slot->ptr == MapMarkerRefType_DO_pForm)
        {
            Form* form = TESForm_GetFormByNumericID(slot->value);
            if (form && form->type == 0x40)
            {
                char tmp[8];
                **out = *TESObjectREFR_GetHandle(form, tmp);
            }
            r = 0;
        }
        *ctx->result = r;
        result = *ctx->result;
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_5f65c589

// @f4 0x140222460
namespace ns_BSTSetBase_ForEach_lambda_6c7925db {
void BSTScatterTableBase_ForEachImpl_Workshop_4(void* self, void** value);

void BSTSetBase_ForEach_lambda_6c7925db(void* self, void* value)
{
    void* saved = value;
    BSTScatterTableBase_ForEachImpl_Workshop_4((uint8_t*)self + 8, &saved);
}
}   // namespace ns_BSTSetBase_ForEach_lambda_6c7925db

// @f4 0x140222480
namespace ns_BSTArray_ForEach_lambda_8b289238 {
struct Item_BSTArray_ForEach_lambda_2823f0f8 {
    char pad[0x10];
    void* tag;
};

struct List_BSTArray_ForEach_lambda_2823f0f8 {
    Item_BSTArray_ForEach_lambda_2823f0f8** data;   // 0x00
    uint32_t capacity;           // 0x08
    uint32_t pad0c;
    uint32_t size;               // 0x10

    Item_BSTArray_ForEach_lambda_2823f0f8** begin() { return size == 0 ? 0 : data; }
    Item_BSTArray_ForEach_lambda_2823f0f8** end() { return size == 0 ? 0 : data + size; }
};

extern void* FixedStrings_strWorkshopSnapPointString;
int lambda_5a6045c1_operator_call(void* ctx, Item_BSTArray_ForEach_lambda_2823f0f8** item);

int BSTArray_ForEach_lambda_8b289238(List_BSTArray_ForEach_lambda_2823f0f8* list, void** ctx)
{
    Item_BSTArray_ForEach_lambda_2823f0f8** it = list->begin();
    Item_BSTArray_ForEach_lambda_2823f0f8** last = list->end();
    int result = 1;
    for (; it != last; ++it)
    {
        int r = 1;
        if ((*it)->tag == FixedStrings_strWorkshopSnapPointString)
            r = lambda_5a6045c1_operator_call(*ctx, it);
        result = r;
        if (r != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_8b289238

// @f4 0x140222520
namespace ns_BSTObjectArena_ForEach_lambda_7181ea85 {
// addr: 0x140222520
// src: reasoned

struct Arena {
    uint8_t pad[8];
    uint8_t* page;
    uint8_t pad2[0x20];
    uint64_t** cursor;
    uint32_t count;
};

uint32_t BSTObjectArena_ForEach_lambda_7181ea85(Arena* self, uint64_t*** functor)
{
    uint32_t result = 1;
    uint8_t* page = self->page;
    uint32_t count = self->count;
    uint64_t** cur = self->cursor;
    uint8_t* end = page + 0x100;
    while (count != 0) {
        count--;
        if (result != 1)
            break;
        **functor = *cur;
        result = (**functor == 0);
        cur++;
        if (reinterpret_cast<uint8_t*>(cur) >= end) {
            page = *reinterpret_cast<uint8_t**>(page + 0x100);
            if (page) {
                cur = reinterpret_cast<uint64_t**>(page);
                end = page + 0x100;
            }
        }
    }
    return result;
}
}   // namespace ns_BSTObjectArena_ForEach_lambda_7181ea85

// @f4 0x140222590
namespace ns_BSTArray_ForEach_lambda_74f91fcb {
struct Element
{
    uint8_t unknown000[0x10];
};

class Visitor
{
public:
    uint32_t lambda_74f91fcb_operator_call(Element* element);
};

class ElementArray
{
public:
    uint32_t BSTArray_ForEach_lambda_74f91fcb(Visitor* visitor);

    uint8_t unknown000[0x8];
    Element* data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ElementArray::BSTArray_ForEach_lambda_74f91fcb(Visitor* visitor)
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        result = visitor->lambda_74f91fcb_operator_call(element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_74f91fcb

// @f4 0x140222660
namespace ns_BGSInventoryList_ForEach_lambda_77471199 {
// src: PC_PDB_2019 0x140222660

struct BSReadWriteLock {
    void LockForRead();
    void UnlockRead();
    uint32_t threadId;
    uint32_t lockCount;
};

struct BSAutoReadLock {
    BSReadWriteLock* pLock;
    BSAutoReadLock(BSReadWriteLock* l) : pLock(l) { pLock->LockForRead(); }
    ~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }
};

class TESBoundObject {
public:
    void* vfptr;
    void* SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class BGSInventoryItem {
public:
    TESBoundObject* pObject;
    void* spStackData;
};

struct InvItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    BGSInventoryItem* begin() { if (!size) return 0; return static_cast<BGSInventoryItem*>(data); }
    BGSInventoryItem* end() { if (!size) return 0; return static_cast<BGSInventoryItem*>(data) + size; }
};

struct FindFirstLambda {
    TESBoundObject** pResult;
};

class BGSInventoryList {
public:
    void ForEach(const FindFirstLambda& arFunctor) const;

    uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28;
    uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50;
    InvItemArray DataA;
    float fCachedWeight;
    unsigned int hOwner;
    mutable BSReadWriteLock RWLock;
};

void BGSInventoryList::ForEach(const FindFirstLambda& arFunctor) const
{
    BSAutoReadLock kLock(&RWLock);
    BGSInventoryItem* it = const_cast<InvItemArray&>(DataA).begin();
    BGSInventoryItem* last = const_cast<InvItemArray&>(DataA).end();
    if (it != last) {
        TESBoundObject* pObj = it->pObject;
        if (pObj && pObj->cFormType == 0x32)
            *arFunctor.pResult = pObj;
    }
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_77471199

// @f4 0x1402226e0
namespace ns_BSTArray_ForEach_lambda_83bbf3b8 {
struct InternedName
{
    const char* value;
};

struct SceneObject
{
    long referenceCount;
    const char* category;
    InternedName name;
};

struct SceneObjectArray
{
    SceneObject** entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

struct SceneCollector
{
    SceneObjectArray* Objects()
    {
        return reinterpret_cast<SceneObjectArray*>(reinterpret_cast<uint8_t*>(this) + 0x38);
    }
};
struct ArrayOperations;
extern const ArrayOperations BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
extern const ArrayOperations BSTArrayBase_IAllocatorFunctor_vftable;

struct ArrayAllocation
{
    const ArrayOperations* operations;
    SceneObjectArray* storage;

    explicit ArrayAllocation(SceneObjectArray* array) : operations(&BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable), storage(array) {}
};

struct SceneFilter
{
    const InternedName* name;
};

struct CollectionContext
{
    const SceneFilter* filter;
    SceneCollector** output;
};

extern const char* anonymous_namespace_ForEachConnectPoint_lambda_09033b36_parentNameStr;

bool ConnectPointNamesMatch_BSFixedString_BSFixedString(const InternedName* filter, const InternedName* name);
bool IsValidSnapPoint_Workshop(SceneObject** entry);
uint32_t BSTArrayBase_AddUninitialized(uint32_t* count, ArrayAllocation* allocator, uint32_t capacity, uint32_t elementSize);

uint32_t BSTArray_ForEach_lambda_83bbf3b8(SceneObjectArray* source, CollectionContext* context)
{
    SceneObject** entry = 0;
    if (source->count)
        entry = source->entries;
    SceneObject** end = 0;
    if (source->count)
        end = source->entries + source->count;

    for (; entry != end; ++entry)
    {
        const InternedName* name = context->filter->name;
        if ((name && (*entry)->category == anonymous_namespace_ForEachConnectPoint_lambda_09033b36_parentNameStr && ConnectPointNamesMatch_BSFixedString_BSFixedString(name, &(*entry)->name)) ||
            !context->filter->name)
        {
            SceneCollector** output = context->output;
            if (IsValidSnapPoint_Workshop(entry))
            {
                SceneObjectArray* destination = (*output)->Objects();
                uint32_t capacity = destination->capacity;
                ArrayAllocation allocator(destination);
                uint32_t index = BSTArrayBase_AddUninitialized(&destination->count, &allocator, capacity, sizeof(SceneObject*));
                allocator.operations = &BSTArrayBase_IAllocatorFunctor_vftable;
                if (index != uint32_t(-1))
                {
                    SceneObject** slot = destination->entries + index;
                    if (slot)
                    {
                        *slot = *entry;
                        SceneObject* object = *entry;
                        if (object)
                            _InterlockedIncrement(&object->referenceCount);
                    }
                }
            }
        }
    }
    return 1;
}
}   // namespace ns_BSTArray_ForEach_lambda_83bbf3b8

// @f4 0x140222800
namespace ns_BSTScrapSet_TESObjectREFR_ForEach_lambda_7d192be0 {
extern "C" {
    void BSTBTreePolicy_IterateNode_Workshop_3(void* param_rcx, void* param_rdx);
}

void BSTScrapSet_TESObjectREFR_ForEach_lambda_7d192be0(void* param_rcx, void* param_rdx)
{
    void* param_rcx_10 = *(void**)((uint8_t*)param_rcx + 0x10);
    void* param_rdx_ptr = param_rdx;

    if (param_rcx_10 != nullptr)
    {
        BSTBTreePolicy_IterateNode_Workshop_3(param_rcx_10, &param_rdx_ptr);
    }
}
}   // namespace ns_BSTScrapSet_TESObjectREFR_ForEach_lambda_7d192be0

// @f4 0x140222830
namespace ns_BSTObjectArena_ForEach_lambda_93215e38 {
// addr: 0x140222830
// src: reasoned from disassembly

struct Arena {
    uint8_t pad[8];
    uint8_t* page;
    uint8_t pad2[0x20];
    uint64_t** cursor;
    uint32_t count;
};

uint32_t BSTObjectArena_ForEach_lambda_93215e38(Arena* self, uint64_t*** functor)
{
    uint32_t result = 1;
    uint8_t* page = self->page;
    uint32_t count = self->count;
    uint64_t** cur = self->cursor;
    uint8_t* end = page + 0x100;
    while (count != 0) {
        count--;
        if (result != 1)
            break;
        **functor = *cur;
        result = (**functor == 0);
        cur++;
        if (reinterpret_cast<uint8_t*>(cur) >= end) {
            page = *reinterpret_cast<uint8_t**>(page + 0x100);
            if (page) {
                cur = reinterpret_cast<uint64_t**>(page);
                end = page + 0x100;
            }
        }
    }
    return result;
}
}   // namespace ns_BSTObjectArena_ForEach_lambda_93215e38

// @f4 0x1402228a0
namespace ns_BSTArray_ForEach_lambda_9ba8b5ee {
struct Element
{
    uint8_t unknown000[0x10];
};

class Visitor
{
public:
    uint32_t lambda_9ba8b5ee_operator_call(Element* element);
};

class ElementArray
{
public:
    uint32_t BSTArray_ForEach_lambda_9ba8b5ee(Visitor* visitor);

    uint8_t unknown000[0x8];
    Element* data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ElementArray::BSTArray_ForEach_lambda_9ba8b5ee(Visitor* visitor)
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        result = visitor->lambda_9ba8b5ee_operator_call(element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_9ba8b5ee

// @f4 0x140222910
namespace ns_BSTScrapSet_TESObjectREFR_ForEach_lambda_9c9d2e4e {
extern "C" int BSTBTreePolicy_IterateNode_Workshop_4(void* self, void** out);
extern "C" void PowerUtils_ConnectToRadiator(void* a, void* b, void* c);

struct Cls {
    uint8_t unk00[0x10];
    uint8_t* unk10;
};

extern "C" void BSTScrapSet_TESObjectREFR_ForEach_lambda_9c9d2e4e(Cls* self, void* value)
{
    uint8_t* rdi = self->unk10;
    void* rax = value;
    void* slot = value;
    if (rdi == nullptr) {
        return;
    }
    uint32_t esi = *reinterpret_cast<uint32_t*>(rdi + 0x68);
    if (esi == 0) {
        return;
    }
    uint8_t* rbx = rdi + 0x30;
    ptrdiff_t delta = rdi - rbx;
    do {
        void* rcx = *reinterpret_cast<void**>(rbx);
        if (rcx != nullptr) {
            if (BSTBTreePolicy_IterateNode_Workshop_4(rcx, &slot) != 1) {
                break;
            }
            rax = slot;
        }
        void* r8 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 8);
        void* rdx = *reinterpret_cast<void**>(rbx + delta);
        void* rcx2 = *reinterpret_cast<void**>(rax);
        PowerUtils_ConnectToRadiator(rcx2, rdx, r8);
        rbx += 8;
        --esi;
        if (esi == 0) {
            void* rcx3 = *reinterpret_cast<void**>(rbx);
            if (rcx3 != nullptr) {
                BSTBTreePolicy_IterateNode_Workshop_4(rcx3, &slot);
            }
            break;
        }
        rax = slot;
    } while (true);
}
}   // namespace ns_BSTScrapSet_TESObjectREFR_ForEach_lambda_9c9d2e4e

// @f4 0x1402229a0
namespace ns_BSTScrapSet_TESObjectREFR_ForEach_lambda_9fa51917 {
extern "C" {
    void BSTBTreePolicy_IterateNode_Workshop_5(void* param_rcx, void* param_rdx);
}

void BSTScrapSet_TESObjectREFR_ForEach_lambda_9fa51917(void* param_rcx, void* param_rdx)
{
    void* param_rcx_10 = *(void**)((uint8_t*)param_rcx + 0x10);
    void* param_rdx_ptr = param_rdx;

    if (param_rcx_10 != nullptr)
    {
        BSTBTreePolicy_IterateNode_Workshop_5(param_rcx_10, &param_rdx_ptr);
    }
}
}   // namespace ns_BSTScrapSet_TESObjectREFR_ForEach_lambda_9fa51917

// @f4 0x1402229d0
namespace ns_BSTSetBase_ForEach_lambda_a291ff69 {
void BSTScatterTableBase_ForEachImpl_Workshop_5(void* self, void** value);

void BSTSetBase_ForEach_lambda_a291ff69(void* self, void* value)
{
    void* saved = value;
    BSTScatterTableBase_ForEachImpl_Workshop_5((uint8_t*)self + 8, &saved);
}
}   // namespace ns_BSTSetBase_ForEach_lambda_a291ff69

// @f4 0x1402229f0
namespace ns_BSTArray_ForEach_lambda_047dffff {
struct Item_BSTArray_ForEach_lambda_2823f0f8 {
    char pad[0x10];
    void* tag;
};

struct List_BSTArray_ForEach_lambda_2823f0f8 {
    Item_BSTArray_ForEach_lambda_2823f0f8** data;   // 0x00
    uint32_t capacity;           // 0x08
    uint32_t pad0c;
    uint32_t size;               // 0x10

    Item_BSTArray_ForEach_lambda_2823f0f8** begin() { return size == 0 ? 0 : data; }
    Item_BSTArray_ForEach_lambda_2823f0f8** end() { return size == 0 ? 0 : data + size; }
};

extern void* FixedStrings_strWorkshopSnapPointString;
int lambda_9dace970_operator_call(void* ctx, Item_BSTArray_ForEach_lambda_2823f0f8** item);

int BSTArray_ForEach_lambda_047dffff(List_BSTArray_ForEach_lambda_2823f0f8* list, void** ctx)
{
    Item_BSTArray_ForEach_lambda_2823f0f8** it = list->begin();
    Item_BSTArray_ForEach_lambda_2823f0f8** last = list->end();
    int result = 1;
    for (; it != last; ++it)
    {
        int r = 1;
        if ((*it)->tag == FixedStrings_strWorkshopSnapPointString)
            r = lambda_9dace970_operator_call(*ctx, it);
        result = r;
        if (r != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_047dffff

// @f4 0x140222a90
namespace ns_BSTArray_ForEach_lambda_a51ed7bf {
// BSTArray_ForEach_lambda_a51ed7bf: hands each 16-byte entry of a small array to lambda_a51ed7bf_operator_call with the visitor, in order, and stops at
// the first answer other than 1 (go on), returning it; returns 1 when all are visited. The array keeps one entry in
// place (the local flag in the top bit of its capacity) and more on the heap. The array uses include/
// BSTArray.h for its size; the allocator follows CommonLibF4's BSTSmallArrayHeapAllocator (BSTArray.h) and is a private
// stand-in until include/ has it; the visitor is in own words.

class EntryVisitor;

struct SmallEntry
{
    uint8_t unknown000[0x10];
};

uint32_t lambda_a51ed7bf_operator_call(EntryVisitor& visitor, SmallEntry& entry);

// src: CommonLibF4 BSTArray.h (BSTSmallArrayHeapAllocator)
class BSTSmallArrayHeapAllocator
{
public:
    void* data() { return _local ? _stack : _heap; }

    uint32_t _capacity : 31;
    uint32_t _local : 1;
    union
    {
        void* _heap;
        uint8_t _stack[0x10];
    };
};

struct SmallEntryArray
{
    uint32_t BSTArray_ForEach_lambda_a51ed7bf(EntryVisitor& visitor);

    bool empty() const { return base.size == 0; }
    SmallEntry* begin() { return empty() ? 0 : static_cast<SmallEntry*>(allocator.data()); }
    SmallEntry* end() { return empty() ? 0 : static_cast<SmallEntry*>(allocator.data()) + base.size; }

    BSTSmallArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t SmallEntryArray::BSTArray_ForEach_lambda_a51ed7bf(EntryVisitor& visitor)
{
    uint32_t result = 1;
    for (SmallEntry& entry : *this)
    {
        result = lambda_a51ed7bf_operator_call(visitor, entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_a51ed7bf

// @f4 0x140222b30
namespace ns_BSTArray_ForEach_lambda_2489579b {
struct Item
{
    char pad00[0x10];
    void* type;                 // 0x10
};

extern void* FixedStrings_strWorkshopSnapPointString;

bool IsValidSnapPoint_Workshop(Item** item);

struct Result
{
    bool* pValid;
};

struct Visitor
{
    Result* pResult;
};

struct ItemList
{
    Item** data;      // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    Item** begin() { return size == 0 ? 0 : data; }
    Item** end() { return size == 0 ? 0 : data + size; }
};

inline int Visit(Visitor* visitor, Item** it)
{
    int result = 1;
    if ((*it)->type == FixedStrings_strWorkshopSnapPointString)
    {
        Result* r = visitor->pResult;
        *r->pValid = IsValidSnapPoint_Workshop(it);
        result = *r->pValid == 0;
    }
    return result;
}

int BSTArray_ForEach_lambda_2489579b(ItemList* list, Visitor* visitor)
{
    Item** it = list->begin();
    Item** last = list->end();
    int result = 1;
    for (; it != last; ++it)
    {
        result = Visit(visitor, it);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_2489579b

// @f4 0x140222bf0
namespace ns_BSTArray_ForEach_lambda_6406f82a {
// BSTArray_ForEach_lambda_6406f82a: hands each item of an array that passes the filter to lambda_5a6045c1_operator_call with the filter's target, stopping
// with that result when it is anything but 1 (continue); 1 otherwise. An item passes when the filter has no name, or
// when the item is of the kind anonymous_namespace_ForEachConnectPoint_lambda_5a6045c1_parentNameStr and ConnectPointNamesMatch_BSFixedString_BSFixedString matches the name against it. The array, its items and
// the filter are private stand-ins; BSTArray's begin/end are written as the shared header's fields allow.

class Kind;
class Name;
class Target;

struct ItemKey
{
    uint8_t unknown000[0x8];
};

struct Item
{
    uint8_t unknown000[0x8];
    Kind* kind;
    ItemKey key;
};

extern Kind* anonymous_namespace_ForEachConnectPoint_lambda_5a6045c1_parentNameStr;
bool ConnectPointNamesMatch_BSFixedString_BSFixedString(Name* name, ItemKey* key);
uint32_t lambda_5a6045c1_operator_call(Target* target, Item** item);

struct NameFilter
{
    bool Matches(Item* const& item) const
    {
        return *name && item->kind == anonymous_namespace_ForEachConnectPoint_lambda_5a6045c1_parentNameStr && ConnectPointNamesMatch_BSFixedString_BSFixedString(*name, &item->key);
    }

    uint32_t operator()(Item*& item) const
    {
        uint32_t result = 1;
        if (Matches(item) || !*name)
            result = lambda_5a6045c1_operator_call(target, &item);
        return result;
    }

    Name** name;
    Target* target;
};

struct ItemArray
{
    bool empty() const { return base.size == 0; }
    Item** begin() { return empty() ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() { return empty() ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    uint32_t BSTArray_ForEach_lambda_6406f82a(NameFilter& filter);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t ItemArray::BSTArray_ForEach_lambda_6406f82a(NameFilter& filter)
{
    uint32_t result = 1;
    for (Item*& item : *this)
    {
        result = filter(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_6406f82a

// @f4 0x140222d00
namespace ns_BSTSetBase_ForEach_lambda_b5d9fab4 {
void BSTScatterTableBase_ForEachImpl_Workshop_6(void* self, void** value);

void BSTSetBase_ForEach_lambda_b5d9fab4(void* self, void* value)
{
    void* saved = value;
    BSTScatterTableBase_ForEachImpl_Workshop_6((uint8_t*)self + 8, &saved);
}
}   // namespace ns_BSTSetBase_ForEach_lambda_b5d9fab4

// @f4 0x140222d20
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b936e10c {
namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

class BGSKeyword;
class TBO_InstanceData;
class TESBoundObject;

// src: PC_PDB_2019 (ExtraDataList::GetInstanceData 0x14008a430)
class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const;
};

// IKeywordFormBase.h layout, plus its HasKeyword (slot 1; the shared header leaves the slot unnamed)
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

// src: PC_PDB_2019 (BGSKeywordForm : BaseFormComponent, IKeywordFormBase)
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    static BGSKeywordForm* GetFormAsKeywordForm(TESForm* apForm);   // 0x1401414d0
};

// src: PC_PDB_2019 (BSIntrusiveRefCounted)
class BSIntrusiveRefCounted
{
public:
    unsigned int uiRefCount;   // 0x00
};

// src: PC_PDB_2019 (BSTSmartPointer<T>: the pointer)
template <class T>
class BSTSmartPointer
{
public:
    T* get() const { return pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;   // 0x0
};

// src: PC_PDB_2019 (BGSInventoryItem, 0x10)
class BGSInventoryItem
{
public:
    // src: PC_PDB_2019 (BGSInventoryItem::Stack : BSIntrusiveRefCounted)
    class Stack : public BSIntrusiveRefCounted
    {
    public:
        virtual ~Stack();

        BSTSmartPointer<Stack> spNextStack;        // 0x10
        BSTSmartPointer<ExtraDataList> spExtra;    // 0x18
        unsigned int iCount;                       // 0x20
    };

    // Calls the functor on every stack until it says stop.
    template <class F>
    BSContainer::ForEachResult ForEachStack(const F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        Stack* pStack = spStackData.get();
        while (eResult == BSContainer::kContinue && pStack)   // Q14: result test first keeps the stack walk top-tested, as in the game
        {
            eResult = arFunctor(*pStack);
            pStack = pStack->spNextStack.get();
        }
        return eResult;
    }

    TESBoundObject* pObject;            // 0x00
    BSTSmartPointer<Stack> spStackData; // 0x08
};

class TESBoundObject : public TESForm
{
};

// A position in an array.
template <class T>
class BSTArrayIterator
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

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<const T> const_iterator;
    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    // Calls the functor on every element until it says stop.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = functor(*it);
            if (eResult != BSContainer::kContinue)
                break;
        }
        return eResult;
    }
};

// src: reasoned name (the inner lambda: adds one stack's count to the keyword it carries)
struct CountStackLambda
{
    BGSKeywordForm*& rpKeywordForm;
    const BGSKeyword*& rpKeyword1;
    unsigned int& ruiCount1;
    const BGSKeyword*& rpKeyword2;
    unsigned int& ruiCount2;

    BSContainer::ForEachResult operator()(BGSInventoryItem::Stack& arStack) const
    {
        if (rpKeywordForm->HasKeyword(rpKeyword1, arStack.spExtra->GetInstanceData()))
            ruiCount1 += arStack.iCount;
        else if (rpKeywordForm->HasKeyword(rpKeyword2, arStack.spExtra->GetInstanceData()))
            ruiCount2 += arStack.iCount;
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 (<lambda_b936e10c806ebe91ac6aee7897ab0cd1>, Workshop.cpp: counts the items that carry either keyword)
struct lambda_b936e10c806ebe91ac6aee7897ab0cd1
{
    const BGSKeyword*& rpKeyword1;   // 0x00 src: reasoned name
    unsigned int& ruiCount1;         // 0x08 src: reasoned name
    const BGSKeyword*& rpKeyword2;   // 0x10 src: reasoned name
    unsigned int& ruiCount2;         // 0x18 src: reasoned name

    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
    {
        BGSKeywordForm* pKeywordForm = BGSKeywordForm::GetFormAsKeywordForm(arItem.pObject);
        if (pKeywordForm)
        {
            const CountStackLambda kCount = { pKeywordForm, rpKeyword1, ruiCount1, rpKeyword2, ruiCount2 };
            arItem.ForEachStack(kCount);
        }
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x140222d20
template BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<lambda_b936e10c806ebe91ac6aee7897ab0cd1>(
    const lambda_b936e10c806ebe91ac6aee7897ab0cd1& functor) const;
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b936e10c

// @f4 0x140222e80
namespace ns_BGSInventoryList_ForEach_lambda_b936e10c {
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

    void BGSInventoryList_ForEach_lambda_b936e10c(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b936e10c(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b936e10c on the items under the read lock.
void Collection::BGSInventoryList_ForEach_lambda_b936e10c(void* argument)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b936e10c(items, argument);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_b936e10c

// @f4 0x140222ed0
namespace ns_BSTArray_ForEach_lambda_50e27358 {
extern "C" unsigned __int64 FixedStrings_strWorkshopSnapPointString;

struct TargetEntry {
    unsigned __int64 field00;
    unsigned __int64 field08;
    unsigned __int64 type;
};

struct TargetCollection {
    void* data;
    unsigned __int64 field08;
    unsigned int size;

    bool empty() const { return size == 0; }
    TargetEntry** begin() const { return empty() ? 0 : static_cast<TargetEntry**>(data); }
    TargetEntry** end() const { return empty() ? 0 : static_cast<TargetEntry**>(data) + size; }
};

struct TargetContext {
    void* value;
};

extern "C" int lambda_7cb17451_operator_call(void* value, TargetEntry** entry);

int BSTArray_ForEach_lambda_50e27358(TargetCollection* collection, TargetContext* context)
{
    TargetEntry** begin = collection->begin();
    TargetEntry** end = collection->end();

    int result = 1;
    while (begin != end) {
        TargetEntry* entry = *begin;
        int current = 1;
        if (entry->type == FixedStrings_strWorkshopSnapPointString)
            current = lambda_7cb17451_operator_call(context->value, begin);
        result = current;
        if (result != 1)
            break;
        ++begin;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_50e27358

// @f4 0x140223000
namespace ns_BSTArray_ForEach_lambda_e2140722 {
extern "C" unsigned __int64 anonymous_namespace_ForEachConnectPoint_lambda_4b299c8a_parentNameStr;

extern "C" bool ConnectPointNamesMatch_BSFixedString_BSFixedString(const void* text, const void* name);
extern "C" bool IsValidSnapPoint_Workshop(const void* connectPoint);

// BSContainer::ForEachResult  // src: RTTI
enum ForEachResult
{
    kAbort = 0,
    kContinue = 1
};

struct BSFixedString
{
    const char* pData;
};

struct ConnectPointParent
{
    void* unk00;
    BSFixedString ParentName;
    BSFixedString Name;
};

struct ConnectPointHandle
{
    ConnectPointParent* pPtr;
};

struct SnapPointVisitor
{
    bool& bresult;

    ForEachResult operator()(const ConnectPointHandle& handle) const
    {
        bresult = IsValidSnapPoint_Workshop(&handle);
        return !bresult ? kContinue : kAbort;
    }
};

struct ForEachParentFilterFunctor
{
    BSFixedString*& apParentNameFilter;
    SnapPointVisitor& arVisitor;

    ForEachResult operator()(const ConnectPointHandle& handle) const
    {
        ForEachResult result = kContinue;
        if ((apParentNameFilter != nullptr
             && handle.pPtr->ParentName.pData == (const char*)anonymous_namespace_ForEachConnectPoint_lambda_4b299c8a_parentNameStr
             && ConnectPointNamesMatch_BSFixedString_BSFixedString(apParentNameFilter, &handle.pPtr->Name))
            || apParentNameFilter == nullptr)
        {
            result = arVisitor(handle);
        }
        return result;
    }
};

struct ConnectPointArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
    const ConnectPointHandle* begin() const
    {
        return size == 0 ? nullptr : (const ConnectPointHandle*)data;
    }

    const ConnectPointHandle* end() const
    {
        return size == 0 ? nullptr : (const ConnectPointHandle*)data + size;
    }

    ForEachResult ForEachParent(const ForEachParentFilterFunctor& functor) const;
};

// Iterates connect point parents matching the optional filter until the visitor aborts.  // src: reasoned
ForEachResult ConnectPointArray::ForEachParent(const ForEachParentFilterFunctor& functor) const
{
    const ConnectPointHandle* it = begin();
    const ConnectPointHandle* endIt = end();
    ForEachResult result = kContinue;
    for (; it != endIt; ++it)
    {
        result = functor(*it);
        if (result != kContinue)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_e2140722

// @f4 0x1402231b0
namespace ns_BSTScrapSet_TESObjectREFR_ForEach_lambda_da5f5823 {
extern "C" {
    void BSTBTreePolicy_IterateNode_Workshop_6(void* param_rcx, void* param_rdx);
}

void BSTScrapSet_TESObjectREFR_ForEach_lambda_da5f5823(void* param_rcx, void* param_rdx)
{
    void* param_rcx_10 = *(void**)((uint8_t*)param_rcx + 0x10);
    void* param_rdx_ptr = param_rdx;

    if (param_rcx_10 != nullptr)
    {
        BSTBTreePolicy_IterateNode_Workshop_6(param_rcx_10, &param_rdx_ptr);
    }
}
}   // namespace ns_BSTScrapSet_TESObjectREFR_ForEach_lambda_da5f5823

// @f4 0x1402231e0
namespace ns_BSTScrapSet_TESObjectREFR_ForEach_lambda_e48c2df3 {
// Walks the node's slot table: each slot's object is offered to the first callee, then the paired
// leading slot is offered to the second callee, and the walk stops at the first refusal. The slot
// after the table is offered to the first callee once more.

struct SlotNode {
    void* leadingSlot;                  // 0x00: first of the paired leading slots
    unsigned char field_0x08[0x28];
    void* firstSlot;                    // 0x30: first of the slot table
    unsigned char field_0x38[0x30];
    unsigned int count;                 // 0x68
};

struct SlotOwner {
    unsigned char field_0x00[0x10];
    SlotNode* node;                     // 0x10
};

int BSTBTreePolicy_IterateNode_Workshop_7(void* object, void** value);
int lambda_e48c2df3_operator_call(void* value, void* object);

void BSTScrapSet_TESObjectREFR_ForEach_lambda_e48c2df3(SlotOwner* owner, void* initialValue)
{
    void* value = initialValue;
    SlotNode* node = owner->node;
    if (node != nullptr) {
        unsigned int remaining = node->count;
        if (remaining != 0) {
            void** slot = &node->firstSlot;
            void** leading = &node->leadingSlot;
            do {
                if (*slot != nullptr) {
                    if (BSTBTreePolicy_IterateNode_Workshop_7(*slot, &value) != 1) {
                        return;
                    }
                }
                if (lambda_e48c2df3_operator_call(value, *leading) != 1) {
                    return;
                }
                ++slot;
                ++leading;
            } while (--remaining != 0);
            if (*slot != nullptr) {
                BSTBTreePolicy_IterateNode_Workshop_7(*slot, &value);
            }
        }
    }
}
}   // namespace ns_BSTScrapSet_TESObjectREFR_ForEach_lambda_e48c2df3

// @f4 0x140223270
namespace ns_BSTScrapSet_TESObjectREFR_ForEach_lambda_e509066e {
extern "C" {
    void BSTBTreePolicy_IterateNode_Workshop_8(void* param_rcx, void* param_rdx);
}

void BSTScrapSet_TESObjectREFR_ForEach_lambda_e509066e(void* param_rcx, void* param_rdx)
{
    void* param_rcx_10 = *(void**)((uint8_t*)param_rcx + 0x10);
    void* param_rdx_ptr = param_rdx;

    if (param_rcx_10 != nullptr)
    {
        BSTBTreePolicy_IterateNode_Workshop_8(param_rcx_10, &param_rdx_ptr);
    }
}
}   // namespace ns_BSTScrapSet_TESObjectREFR_ForEach_lambda_e509066e

// @f4 0x1402232a0
namespace ns_BSTSetBase_ForEach_lambda_f102c039 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// One slot of the lookup table.  src: reasoned name
struct Entry {
    uint32_t key;     // +0x00
    uint32_t value;   // +0x04
    void* next;       // +0x08
};

// The lookup table.  src: reasoned name
struct EntryTable {
    char pad00[0x0c];
    uint32_t count;   // +0x0c
    char pad10[0x18];
    Entry* data;      // +0x28
};

// The object whose key is looked up.  src: reasoned name
struct LookupKey {
    char pad00[0x14];
    uint32_t key;     // +0x14
};

// The search control block.  src: reasoned name
struct LookupContext {
    LookupKey* key;    // +0x00
    uint8_t* override; // +0x08
    uint8_t* found;    // +0x10
};

// Scans the table for the context's key and records a hit.  src: reasoned name
void FindEntry(EntryTable* self, LookupContext* ctx)
{
    Entry* p = NULL;
    Entry* end = NULL;
    if (self->data != NULL) {
        p = self->data;
        end = p + self->count;
        for (;;) {
            bool stop = p >= end || p->next != NULL;
            if (stop)
                break;
            ++p;
        }
    }

    Entry* limit = self->data != NULL ? self->data + self->count : NULL;

    int keepGoing = 1;
    while (p != limit && keepGoing == 1) {
        if (p->key == ctx->key->key) {
            if (*ctx->override != 0 || p->value != 0)
                *ctx->found = 1;
        }
        keepGoing = (*ctx->found == 0);

        do {
            ++p;
        } while (p < end && p->next == NULL);
    }
}
}   // namespace ns_BSTSetBase_ForEach_lambda_f102c039

// @f4 0x140223340
namespace ns_BSTArray_ForEach_lambda_ebfd69bd {
struct Item
{
    char pad00[0x10];
    void* type;                 // 0x10
};

extern void* FixedStrings_strWorkshopSnapPointString;

int lambda_e75324c6_operator_call(void* context, Item** item);

struct TypeVisitor
{
    void* context;              // 0x00

    int operator()(Item** item)
    {
        int result = 1;
        if ((*item)->type == FixedStrings_strWorkshopSnapPointString)
            result = lambda_e75324c6_operator_call(context, item);
        return result;
    }
};

struct ItemArray
{
    Item** data;      // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0C;
    uint32_t size;              // 0x10

    Item** begin() { return size == 0 ? 0 : data; }
    Item** end() { return size == 0 ? 0 : data + size; }

    int BSTArray_ForEach_lambda_ebfd69bd(TypeVisitor& visit);
};

// Visits the items of type FixedStrings_strWorkshopSnapPointString until the visitor returns something other than 1.
int ItemArray::BSTArray_ForEach_lambda_ebfd69bd(TypeVisitor& visit)
{
    Item** it = begin();
    Item** last = end();
    int result = 1;
    for (; it != last; ++it)
    {
        result = visit(it);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_ebfd69bd

// @f4 0x1402233e0
namespace ns_BSTArray_ForEach_lambda_f87b9cb6 {
// BSTArray_ForEach_lambda_f87b9cb6: hands each 16-byte entry of a small array to lambda_f87b9cb6_operator_call with the visitor, in order, and stops at
// the first answer other than 1 (go on), returning it; returns 1 when all are visited. The array keeps one entry in
// place (the local flag in the top bit of its capacity) and more on the heap. The array uses include/
// BSTArray.h for its size; the allocator follows CommonLibF4's BSTSmallArrayHeapAllocator (BSTArray.h) and is a private
// stand-in until include/ has it; the visitor is in own words.

class EntryVisitor;

struct SmallEntry
{
    uint8_t unknown000[0x10];
};

uint32_t lambda_f87b9cb6_operator_call(EntryVisitor& visitor, SmallEntry& entry);

// src: CommonLibF4 BSTArray.h (BSTSmallArrayHeapAllocator)
class BSTSmallArrayHeapAllocator
{
public:
    void* data() { return _local ? _stack : _heap; }

    uint32_t _capacity : 31;
    uint32_t _local : 1;
    union
    {
        void* _heap;
        uint8_t _stack[0x10];
    };
};

struct SmallEntryArray
{
    uint32_t BSTArray_ForEach_lambda_f87b9cb6(EntryVisitor& visitor);

    bool empty() const { return base.size == 0; }
    SmallEntry* begin() { return empty() ? 0 : static_cast<SmallEntry*>(allocator.data()); }
    SmallEntry* end() { return empty() ? 0 : static_cast<SmallEntry*>(allocator.data()) + base.size; }

    BSTSmallArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t SmallEntryArray::BSTArray_ForEach_lambda_f87b9cb6(EntryVisitor& visitor)
{
    uint32_t result = 1;
    for (SmallEntry& entry : *this)
    {
        result = lambda_f87b9cb6_operator_call(visitor, entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_f87b9cb6

// @f4 0x140223480
namespace ns_BSTArray_ForEach_lambda_f4a1570d {
struct Item
{
    char pad00[0x10];
    void* type;                 // 0x10
};

extern void* FixedStrings_strWorkshopSnapPointString;

int lambda_251b328c_operator_call(void* context, Item** item);

struct TypeVisitor
{
    void* context;              // 0x00

    int operator()(Item** item)
    {
        int result = 1;
        if ((*item)->type == FixedStrings_strWorkshopSnapPointString)
            result = lambda_251b328c_operator_call(context, item);
        return result;
    }
};

struct ItemArray
{
    Item** data;      // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0C;
    uint32_t size;              // 0x10

    Item** begin() { return size == 0 ? 0 : data; }
    Item** end() { return size == 0 ? 0 : data + size; }

    int BSTArray_ForEach_lambda_f4a1570d(TypeVisitor& visit);
};

// Visits the items of type FixedStrings_strWorkshopSnapPointString until the visitor returns something other than 1.
int ItemArray::BSTArray_ForEach_lambda_f4a1570d(TypeVisitor& visit)
{
    Item** it = begin();
    Item** last = end();
    int result = 1;
    for (; it != last; ++it)
    {
        result = visit(it);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_f4a1570d

// @f4 0x1402235a0
namespace ns_ActorValue_ForEachActorValue_lambda_4ff8b408 {
class ActorValueInfo;
class TESForm;

// src: PC_PDB_2019 (BSTSingletonImplicit<T>)
template <class T>
struct BSTSingletonImplicit {
    static T& QInstance();
};

// src: PC_PDB_2019 (BSTArray<T> as used here: storage, capacity, count)
template <class T>
class ArrayView {
public:
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++() { ++pItem; return *this; }
        T& operator*() const { return *pItem; }
        T* pItem;
    };

    iterator begin() const { T* p = 0; if (uiSize) p = pData; return iterator(p); }
    iterator end() const { return iterator(uiSize == 0 ? 0 : pData + uiSize); }

    template <class F>
    __forceinline void ForEach(F& arFunctor) const
    {
        for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            if (*it && arFunctor(*it) == 0)
                break;
        }
    }

    T* pData;               // 00
    uint32_t uiCapacity;    // 08
    uint32_t uiPad;         // 0c
    uint32_t uiSize;        // 10
};

// src: PC_PDB_2019 (ActorValueInfo)
class ActorValueInfo {
public:
    bool GetIsHidden() const { return ((uiFlags >> 1) & 1) != 0; }

    char unk000[0x16c];
    uint32_t uiFlags;       // 16c
    uint32_t eType;         // 170
};

// src: PC_PDB_2019 (ActorValue)
class ActorValue : public BSTSingletonImplicit<ActorValue> {
public:
    enum AVType {
        kDerived = 5,
        kAll = 10
    };

    // ForEachActorValue<lambda> (its lambda type name cannot be written in source)
    static void ForEachActorValue(const struct ClearDamageLambda& arFunctor, AVType aeType);

    ActorValueInfo* pNamedValues[0x87];             // 000 the named actor values (pABSORB_CHANCE...)
    ArrayView<ActorValueInfo*> DerivedA;   // 438
};

// src: PC_PDB_2019 (TESDataHandler, reduced)
class TESDataHandler {
public:
    char unk000[0x998];
    ArrayView<ActorValueInfo*> ActorValueInfoA;   // 998 formArrays[ACTOR_VALUE_INFO]
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_17;   // TESDataHandler::pinstanceS

// src: PC_PDB_2019 (ActorValueOwner)
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;
    virtual float GetPermanentActorValue(const ActorValueInfo& arInfo) const;
    virtual float GetBaseActorValue(const ActorValueInfo& arInfo) const;
    virtual void SetBaseActorValue(const ActorValueInfo& arInfo, float afValue);
    virtual void ModBaseActorValue(const ActorValueInfo& arInfo, float afValue);
    virtual void ModActorValue(int aeModifier, const ActorValueInfo& arInfo, float afValue);
    virtual float GetModifier(int aeModifier, const ActorValueInfo& arInfo) const;
    virtual void RestoreActorValue(const ActorValueInfo& arInfo, float afValue);
};

class Actor {
public:
    char unk00[0x58];
    ActorValueOwner kActorValueOwner;   // 58
};

namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

// The lambda of the workshop: clears the damage of each actor value.
struct ClearDamageLambda {
    Actor* pActor;      // 00

    __forceinline BSContainer::ForEachResult operator()(ActorValueInfo* apInfo) const
    {
        pActor->kActorValueOwner.RestoreActorValue(*apInfo, -pActor->kActorValueOwner.GetModifier(2, *apInfo));
        pActor->kActorValueOwner.SetBaseActorValue(*apInfo, 0.0f);
        return BSContainer::kContinue;
    }

    // The same call operator, as compiled out of line in the game.
    BSContainer::ForEachResult lambda_4ff8b408_operator_call(ActorValueInfo* apInfo) const;
};

// The filter of ForEachActorValue: the values of a type that are not hidden.
struct FilteredActorValueVisitor {
    FilteredActorValueVisitor(const ClearDamageLambda& arFunctor, ActorValue::AVType aeType) : rFunctor(arFunctor), eType(aeType) {}
    __forceinline BSContainer::ForEachResult operator()(ActorValueInfo* apInfo) const
    {
        if ((eType == ActorValue::kAll || apInfo->eType == (uint32_t)eType) && !apInfo->GetIsHidden())
            return rFunctor.lambda_4ff8b408_operator_call(apInfo);
        return BSContainer::kContinue;
    }
    const ClearDamageLambda& rFunctor;
    ActorValue::AVType eType;
};

// src: PC_PDB_2019 0x1402235a0
void ActorValue::ForEachActorValue(const ClearDamageLambda& arFunctor, AVType aeType)
{
    if (aeType == kDerived)
    {
        QInstance().DerivedA.ForEach(arFunctor);
    }
    else
    {
        FilteredActorValueVisitor kVisitor(arFunctor, aeType);
        BSTSingletonSDMBase_pinstanceS_17->ActorValueInfoA.ForEach(kVisitor);
    }
}
}   // namespace ns_ActorValue_ForEachActorValue_lambda_4ff8b408

// @f4 0x1402236d0
namespace ns_ActorValue_ForEachActorValue_lambda_73807de3 {
struct VisitEntry
{
    uint8_t formData[0x16c];
    uint32_t flags;
    uint32_t category;

    bool IsHidden() const { return (flags & 2) ? true : false; }
};

struct EntryRange
{
    VisitEntry** entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;

    VisitEntry** Begin() const
    {
        VisitEntry** begin = 0;
        if (count)
            begin = entries;
        return begin;
    }

    VisitEntry** End() const
    {
        VisitEntry** end = 0;
        if (count)
            end = entries + count;
        return end;
    }
};

struct LocalEntries
{
    uint8_t managerData[0x438];
    EntryRange activeEntries;
};

struct GlobalEntries
{
    uint8_t managerData[0x998];
    EntryRange allEntries;
};

struct EntryVisitor;
extern GlobalEntries* BSTSingletonSDMBase_pinstanceS_17;
LocalEntries* BSTSingletonImplicit_ActorValue_QInstance();
int32_t lambda_73807de3_operator_call(EntryVisitor* visitor, VisitEntry* entry);

void ActorValue_ForEachActorValue_lambda_73807de3(EntryVisitor* visitor, uint32_t category)
{
    if (category == 5)
    {
        const EntryRange& range = BSTSingletonImplicit_ActorValue_QInstance()->activeEntries;
        VisitEntry** current = range.Begin();
        VisitEntry** end = range.End();
        for (; current != end; ++current)
        {
            VisitEntry* entry = *current;
            if (entry && lambda_73807de3_operator_call(visitor, entry) == 0)
                break;
        }
    }
    else
    {
        const EntryRange& range = BSTSingletonSDMBase_pinstanceS_17->allEntries;
        VisitEntry** current = range.Begin();
        VisitEntry** end = range.End();
        for (; current != end; ++current)
        {
            VisitEntry* entry = *current;
            if (entry && (category == 10 || entry->category == category) && !entry->IsHidden() &&
                lambda_73807de3_operator_call(visitor, entry) == 0)
                break;
        }
    }
}
}   // namespace ns_ActorValue_ForEachActorValue_lambda_73807de3

// @f4 0x1402237b0
namespace ns_ActorValue_ForEachActorValue_lambda_b030d93a {
struct VisitEntry
{
    uint8_t formData[0x16c];
    uint32_t flags;
    uint32_t category;

    bool IsHidden() const { return (flags & 2) ? true : false; }
};

struct EntryRange
{
    VisitEntry** entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;

    VisitEntry** Begin() const
    {
        VisitEntry** begin = 0;
        if (count)
            begin = entries;
        return begin;
    }

    VisitEntry** End() const
    {
        VisitEntry** end = 0;
        if (count)
            end = entries + count;
        return end;
    }
};

struct LocalEntries
{
    uint8_t managerData[0x438];
    EntryRange activeEntries;
};

struct GlobalEntries
{
    uint8_t managerData[0x998];
    EntryRange allEntries;
};

struct EntryVisitor;
extern GlobalEntries* BSTSingletonSDMBase_pinstanceS_17;
LocalEntries* BSTSingletonImplicit_ActorValue_QInstance();
int32_t lambda_b030d93a_operator_call(EntryVisitor* visitor, VisitEntry* entry);

void ActorValue_ForEachActorValue_lambda_b030d93a(EntryVisitor* visitor, uint32_t category)
{
    if (category == 5)
    {
        const EntryRange& range = BSTSingletonImplicit_ActorValue_QInstance()->activeEntries;
        VisitEntry** current = range.Begin();
        VisitEntry** end = range.End();
        for (; current != end; ++current)
        {
            VisitEntry* entry = *current;
            if (entry && lambda_b030d93a_operator_call(visitor, entry) == 0)
                break;
        }
    }
    else
    {
        const EntryRange& range = BSTSingletonSDMBase_pinstanceS_17->allEntries;
        VisitEntry** current = range.Begin();
        VisitEntry** end = range.End();
        for (; current != end; ++current)
        {
            VisitEntry* entry = *current;
            if (entry && (category == 10 || entry->category == category) && !entry->IsHidden() &&
                lambda_b030d93a_operator_call(visitor, entry) == 0)
                break;
        }
    }
}
}   // namespace ns_ActorValue_ForEachActorValue_lambda_b030d93a

// @f4 0x140223890
namespace ns_ActorValue_ForEachActorValue_lambda_fda6ddcd {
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
int lambda_fda6ddcd_operator_call(const Lambda* functor, ActorValueInfo* info);
extern ActorValueOwnerList* BSTSingletonSDMBase_pinstanceS_17;

void ActorValue_ForEachActorValue_lambda_fda6ddcd(const Lambda& arFunctor, int aeType)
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
                if (!lambda_fda6ddcd_operator_call(&arFunctor, info))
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
                if (!lambda_fda6ddcd_operator_call(&arFunctor, info))
                    return;
            }
        }
    }
}
}   // namespace ns_ActorValue_ForEachActorValue_lambda_fda6ddcd

// @f4 0x140223970
namespace ns_GridCellArray_ForEachAttachedCell_ForEachReferenceFunc_lambda_0d86108d {
struct GridEntry
{
    void* vtable_00;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    void* field_30;
    void* field_38;
    unsigned int field_40;
    unsigned char kind_44;
};

struct Grid
{
    void* field_00;
    void* field_08;
    unsigned int size_10;
};

GridEntry** GridCellArray_Get(Grid* grid, unsigned int x, unsigned int y);
int TESObjectCELL_ForEachReference_lambda_0d86108d(GridEntry* entry, void* target);

int GridCellArray_ForEachAttachedCell_ForEachReferenceFunc_lambda_0d86108d(Grid* grid, void** target, GridEntry* only)
{
    int ok = 1;
    for (unsigned int x = 0; x < grid->size_10 && ok == 1; ++x)
    {
        for (unsigned int y = 0; y < grid->size_10 && ok == 1; ++y)
        {
            GridEntry* entry = *GridCellArray_Get(grid, x, y);
            if (entry && entry->kind_44 == 8)
            {
                if (only)
                {
                    if (only != entry)
                        continue;
                    only = 0;
                }
                ok = TESObjectCELL_ForEachReference_lambda_0d86108d(entry, *target);
            }
        }
    }
    return ok;
}
}   // namespace ns_GridCellArray_ForEachAttachedCell_ForEachReferenceFunc_lambda_0d86108d

// @f4 0x140223a20
namespace ns_GridCellArray_ForEachAttachedCell_ForEachReferenceFunc_lambda_e6d372fb {
struct GridEntry
{
    void* vtable_00;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    void* field_30;
    void* field_38;
    unsigned int field_40;
    unsigned char kind_44;
};

struct Grid
{
    void* field_00;
    void* field_08;
    unsigned int size_10;
};

GridEntry** GridCellArray_Get(Grid* grid, unsigned int x, unsigned int y);
int TESObjectCELL_ForEachReference_lambda_e6d372fb(GridEntry* entry, void* target);

int GridCellArray_ForEachAttachedCell_ForEachReferenceFunc_lambda_e6d372fb(Grid* grid, void** target, GridEntry* only)
{
    int ok = 1;
    for (unsigned int x = 0; x < grid->size_10 && ok == 1; ++x)
    {
        for (unsigned int y = 0; y < grid->size_10 && ok == 1; ++y)
        {
            GridEntry* entry = *GridCellArray_Get(grid, x, y);
            if (entry && entry->kind_44 == 8)
            {
                if (only)
                {
                    if (only != entry)
                        continue;
                    only = 0;
                }
                ok = TESObjectCELL_ForEachReference_lambda_e6d372fb(entry, *target);
            }
        }
    }
    return ok;
}
}   // namespace ns_GridCellArray_ForEachAttachedCell_ForEachReferenceFunc_lambda_e6d372fb

// @f4 0x140223ad0
namespace ns_GridCellArray_ForEachAttachedCell_lambda_1b331e43 {
struct Node
{
    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t flags;
    uint8_t unk41;
    uint8_t unk42;
    uint8_t unk43;
    uint8_t type;
    uint8_t unk45;
    uint8_t unk46;
    uint8_t unk47;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    void* link;
};

struct NodeRef
{
    Node* node;
};

struct Request
{
    Node** source;
    void* argument;
};

class Grid
{
public:
    NodeRef* GridCellArray_Get(uint32_t row, uint32_t column);
    int GridCellArray_ForEachAttachedCell_lambda_1b331e43(Request* request, Node* filter);

    uint64_t unk00;
    uint64_t unk08;
    uint32_t size;
};

void TESObjectCELL_ForEachReference_lambda_3f2169cc(Node* node, void* argument);

int Grid::GridCellArray_ForEachAttachedCell_lambda_1b331e43(Request* request, Node* filter)
{
    for (uint32_t row = 0; row < size; ++row) {
        for (uint32_t column = 0; column < size; ++column) {
            Node* node = GridCellArray_Get(row, column)->node;
            if (!node || node->type != 8)
                continue;
            if (filter) {
                if (filter != node)
                    continue;
                filter = 0;
            }
            void* a = (node->flags & 1) ? 0 : node->link;
            Node* other = *request->source;
            void* b = (other->flags & 1) ? 0 : other->link;
            if (a != b)
                continue;
            TESObjectCELL_ForEachReference_lambda_3f2169cc(node, request->argument);
        }
    }
    return 1;
}
}   // namespace ns_GridCellArray_ForEachAttachedCell_lambda_1b331e43

// @f4 0x140223ba0
namespace ns_GridCellArray_ForEachAttachedCell_lambda_67ebf12b {
// GridCellArray_ForEachAttachedCell_lambda_67ebf12b
// Visits every cell of a square grid. The grid's Get returns the address of
// the slot; a cell is taken only when its type byte is 8 and it is not the
// caller's excluded cell. The excluded cell is cleared once it is matched.

struct Cell
{
    uint8_t pad00[0x44];
    uint8_t type; // +0x44
};

struct GridCellArray
{
    uint8_t pad00[0x10];
    uint32_t size; // +0x10
};

extern Cell** GridCellArray_Get(GridCellArray* cells, uint32_t row, uint32_t column);
extern void TESObjectCELL_ForEachReference_lambda_d1f6400f(Cell* cell, void* context);

int GridCellArray_ForEachAttachedCell_lambda_67ebf12b(GridCellArray* cells, void** context, Cell* skip)
{
    for (uint32_t i = 0; i < cells->size; ++i)
    {
        for (uint32_t j = 0; j < cells->size; ++j)
        {
            Cell* cell = *GridCellArray_Get(cells, i, j);
            if (!cell)
                continue;
            if (cell->type != 8)
                continue;
            if (skip)
            {
                if (skip != cell)
                    continue;
                skip = 0;
            }
            TESObjectCELL_ForEachReference_lambda_d1f6400f(cell, *context);
        }
    }
    return true;
}
}   // namespace ns_GridCellArray_ForEachAttachedCell_lambda_67ebf12b

// @f4 0x140223c40
namespace ns_GridCellArray_ForEachAttachedCell_lambda_d67039b4 {
extern "C" void* GridCellArray_Get(void* self, uint32_t a, uint32_t b);
extern "C" void TESObjectCELL_ForEachReference_lambda_1ffa9604(void* self, void* a);

struct Cls {
    uint8_t unk00[0x10];
    uint32_t count;
};

extern "C" int GridCellArray_ForEachAttachedCell_lambda_d67039b4(Cls* self, void** a, void* b)
{
    uint32_t eax = self->count;
    uint32_t ebp = 0;
    if (eax != 0) {
        do {
            uint32_t ebx = 0;
            if (eax != 0) {
                do {
                    void* rax = GridCellArray_Get(self, ebp, ebx);
                    void* rcx = *static_cast<void**>(rax);
                    if (rcx != nullptr && *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(rcx) + 0x44) == 8) {
                        if (b != nullptr) {
                            if (b != rcx) {
                                goto next;
                            }
                            b = nullptr;
                        }
                        TESObjectCELL_ForEachReference_lambda_1ffa9604(rcx, *a);
                    }
                next:
                    ++ebx;
                } while (ebx < self->count);
            }
            eax = self->count;
            ++ebp;
        } while (ebp < eax);
    }
    return 1;
}
}   // namespace ns_GridCellArray_ForEachAttachedCell_lambda_d67039b4

// @f4 0x140223e80
namespace ns_BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank_lambda_aabeb3da {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_b40b585f(void* object, Holder** holder);

void BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank_lambda_aabeb3da(void* object, void* value, uint8_t flag)
{
    Holder holder;
    holder.flagPtr = &flag;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_b40b585f(object, &holderPtr);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank_lambda_aabeb3da

// @f4 0x140223f10
namespace ns_TESObjectMISC_ForEachComponentAndCount_lambda_df16a1f2 {
class TESForm;

// The value half of a component pair.  src: reasoned
struct ComponentVal
{
    uint32_t m_uCount;   // 0x08
    uint32_t m_pad00c;
};

// One component entry.  src: reasoned
struct ComponentTuple
{
    TESForm* m_pForm;       // 0x00
    ComponentVal m_kValue;  // 0x08
};

// The component array.  src: reasoned (BSTArray<..., BSTArrayHeapAllocator>)
struct ComponentArray
{
    ComponentTuple* m_pData;   // 0x00
    uint32_t m_uCapacity;      // 0x08
    uint32_t m_pad00c;
    uint32_t m_uSize;          // 0x10
};

// The counting functor: the array to fill and the running maximum.  src: reasoned
struct CountFunctor
{
    void* m_pArray;          // 0x00
    uint32_t* m_puiCount;    // 0x08

    void operator()(TESForm* pForm, uint32_t uiCount) const;
};

class TESObjectMISC
{
public:
    char m_pad000[0x158];
    ComponentArray* pComponentDataA;   // 0x158

    template <class F>
    void ForEachComponentAndCount(const F& aFunctor) const;
};

extern "C" void Workshop_AggregateItemAndCount_TESForm(void* apArray, TESForm* apForm, unsigned int auiCount);

// A by-value iteration range: the empty case keeps the bounds at NULL.
struct ComponentRange
{
    ComponentTuple* m_pBegin;   // 0x00
    ComponentTuple* m_pEnd;     // 0x08
};

inline ComponentRange GetComponentRange(const ComponentArray* apArray)
{
    ComponentRange kRange;
    kRange.m_pEnd = NULL;
    kRange.m_pBegin = NULL;
    if (apArray->m_uSize != 0)
    {
        kRange.m_pBegin = apArray->m_pData;
        kRange.m_pEnd = apArray->m_pData + apArray->m_uSize;
    }
    return kRange;
}

// src: reasoned 0x140223f10
template <class F>
void TESObjectMISC::ForEachComponentAndCount(const F& aFunctor) const
{
    if (pComponentDataA == NULL)
        return;

    const ComponentRange kRange = GetComponentRange(pComponentDataA);

    for (ComponentTuple* pCur = kRange.m_pBegin; pCur != kRange.m_pEnd; ++pCur)
    {
        TESForm* pForm = pCur->m_pForm;
        uint32_t uiCount = pCur->m_kValue.m_uCount;
        if (*(const uint8_t*)((const char*)pForm + 0x1a) != 8)
            continue;

        uint32_t uiMax = *aFunctor.m_puiCount;
        if (uiMax > uiCount)
            uiCount = uiMax;

        Workshop_AggregateItemAndCount_TESForm(aFunctor.m_pArray, pForm, uiCount);
    }
}

template void TESObjectMISC::ForEachComponentAndCount<CountFunctor>(const CountFunctor& aFunctor) const;
}   // namespace ns_TESObjectMISC_ForEachComponentAndCount_lambda_df16a1f2

// @f4 0x140223f90
namespace ns_ForEachConnectPoint_lambda_09033b36 {
class BSFixedString { public: BSFixedString(const char*) throw(); const char* data; };
extern BSFixedString BSConnectPoint_Parents_TagS;
extern BSFixedString anonymous_namespace_ForEachConnectPoint_lambda_09033b36_parentNameStr;
extern unsigned int anonymous_namespace_ForEachConnectPoint_local_static_guard_7;
void atexit_anonymous_namespace_ForEachConnectPoint_parentNameStr_Workshop();

class NiExtraData {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* points;
};

class NiObjectNET { public: NiExtraData* GetExtraData(const BSFixedString& key) const; };

class NiAVObject : public NiObjectNET {};

class TESObjectREFR {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual NiAVObject* Get3D() const;
};

struct ChildArgs { void* visitor; };
struct ParentArgs { const BSFixedString* const* filter; void* visitor; };

void BSTArray_ForEach_lambda_d7600ad0(void* points, const ChildArgs* args);
void BSTArray_ForEach_lambda_83bbf3b8(void* points, const ParentArgs* args);

void ForEachConnectPoint_lambda_09033b36(const TESObjectREFR* ref, void* visitor, bool parents, const BSFixedString* filter)
{
    if (!ref)
        return;
    NiAVObject* node = ref->Get3D();
    if (!node)
        return;
    if (!parents) {
        NiExtraData* extra = node->GetExtraData(BSConnectPoint_Parents_TagS);
        if (!extra)
            return;
        ChildArgs args = { visitor };
        BSTArray_ForEach_lambda_d7600ad0(&extra->points, &args);
        return;
    }
    NiExtraData* extra = node->GetExtraData(BSConnectPoint_Parents_TagS);
    if (!extra)
        return;
    if (!(anonymous_namespace_ForEachConnectPoint_local_static_guard_7 & 1)) {
        anonymous_namespace_ForEachConnectPoint_local_static_guard_7 |= 1;
        new (&anonymous_namespace_ForEachConnectPoint_lambda_09033b36_parentNameStr) BSFixedString("WorkshopConnectPoints");
        atexit(atexit_anonymous_namespace_ForEachConnectPoint_parentNameStr_Workshop);
    }
    ParentArgs args = { &filter, visitor };
    BSTArray_ForEach_lambda_83bbf3b8(&extra->points, &args);
}
}   // namespace ns_ForEachConnectPoint_lambda_09033b36

// @f4 0x140224060
namespace ns_ForEachConnectPoint_lambda_4b299c8a {
class BSFixedString { public: BSFixedString(const char*) throw(); const char* data; };
extern BSFixedString BSConnectPoint_Parents_TagS;
extern BSFixedString anonymous_namespace_ForEachConnectPoint_lambda_4b299c8a_parentNameStr;
extern unsigned int anonymous_namespace_ForEachConnectPoint_local_static_guard_2;
void atexit_anonymous_namespace_ForEachConnectPoint_parentNameStr_Workshop_2();

class NiExtraData {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* points;
};

class NiObjectNET { public: NiExtraData* GetExtraData(const BSFixedString& key) const; };

class NiAVObject : public NiObjectNET {};

class TESObjectREFR {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual NiAVObject* Get3D() const;
};

struct ChildArgs { void* visitor; };
struct ParentArgs { const BSFixedString* const* filter; void* visitor; };

void BSTArray_ForEach_lambda_2489579b(void* points, const ChildArgs* args);
void BSTArray_ForEach_lambda_e2140722(void* points, const ParentArgs* args);

void ForEachConnectPoint_lambda_4b299c8a(const TESObjectREFR* ref, void* visitor, bool parents, const BSFixedString* filter)
{
    if (!ref)
        return;
    NiAVObject* node = ref->Get3D();
    if (!node)
        return;
    if (!parents) {
        NiExtraData* extra = node->GetExtraData(BSConnectPoint_Parents_TagS);
        if (!extra)
            return;
        ChildArgs args = { visitor };
        BSTArray_ForEach_lambda_2489579b(&extra->points, &args);
        return;
    }
    NiExtraData* extra = node->GetExtraData(BSConnectPoint_Parents_TagS);
    if (!extra)
        return;
    if (!(anonymous_namespace_ForEachConnectPoint_local_static_guard_2 & 1)) {
        anonymous_namespace_ForEachConnectPoint_local_static_guard_2 |= 1;
        new (&anonymous_namespace_ForEachConnectPoint_lambda_4b299c8a_parentNameStr) BSFixedString("WorkshopConnectPoints");
        atexit(atexit_anonymous_namespace_ForEachConnectPoint_parentNameStr_Workshop_2);
    }
    ParentArgs args = { &filter, visitor };
    BSTArray_ForEach_lambda_e2140722(&extra->points, &args);
}
}   // namespace ns_ForEachConnectPoint_lambda_4b299c8a

// @f4 0x140224790
namespace ns_TESContainer_ForEachContainerObject_lambda_36a0db9a {
struct TESForm {
    uint8_t unk00[0x1a];
    uint8_t formType;
};

struct Entry {
    uint32_t count;
    uint32_t unk04;
    TESForm* value;
};

struct Sub {
    uint8_t unk00[0x20];
    uint32_t count;
};

struct Target {
    TESForm* value;
    Sub* sub;
};

struct FindFunctor {
    __forceinline uint32_t operator()(Entry* entry) {
        uint32_t result = 1;
        if (entry) {
            uint32_t count = entry->count;
            Target* current = target;
            current->value = entry->value;
            Sub* sub = current->sub;
            if (sub) {
                sub->count = count < 1 ? 1 : count;
            }
            TESForm* form = target->value;
            if (form && form->formType == 0x32) {
                **out = form;
            }
            result = 0;
        }
        return result;
    }

    Target* target;
    TESForm*** out;
};

struct EntryArray {
    uint32_t TESContainer_ForEachContainerObject_lambda_36a0db9a(FindFunctor* functor);

    uint64_t unk00;
    Entry** data;
    uint32_t size;
};

// Visits entries until the functor stops.
uint32_t EntryArray::TESContainer_ForEachContainerObject_lambda_36a0db9a(FindFunctor* functor) {
    uint32_t result = 1;
    for (uint32_t i = 0; i < size; ++i) {
        result = (*functor)(data[i]);
        if (result != 1) {
            i = size;
        }
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_36a0db9a

// @f4 0x140224820
namespace ns_TESContainer_ForEachContainerObject_lambda_8b423114 {
class BGSKeyword;
class TBO_InstanceData;

class ExtraDataList {
public:
    TBO_InstanceData* GetInstanceData() const;
};

class KeywordFormInterface {
public:
    virtual ~KeywordFormInterface();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apInstanceData) const;
};

class BGSKeywordForm : public BaseFormComponent, public KeywordFormInterface {
public:
    static BGSKeywordForm* GetFormAsKeywordForm(TESForm* apForm);
};

template <class T>
struct SmartPointer {
    T* pPtr;
};

struct ContainerObject {
    uint32_t i_count;
    TESForm* pObj;
};

struct BGSInventoryItem {
    struct Stack {
        uint8_t pad00[0x10];
        SmartPointer<Stack> spNextStack;
        SmartPointer<ExtraDataList> spExtra;
        uint32_t uiCount;
    };

    TESForm* pObject;
    SmartPointer<Stack> spStackData;

    template <class Func>
    int ForEachStack(Func& arFunc)
    {
        Stack* stack = spStackData.pPtr;
        int result = 1;
        do {
            if (stack == nullptr) {
                break;
            }
            result = arFunc(*stack);
            if (result == 0) {
                break;
            }
            stack = stack->spNextStack.pPtr;
        } while (result == 1);
        return result;
    }
};

struct TESContainer {
    void* vftable;
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;
};

struct FoodWaterFunctor {
    const BGSKeyword** pfoodKeyword;
    uint32_t* storedFood;
    const BGSKeyword** pwaterKeyword;
    uint32_t* storedWater;

    struct StackFunctor {
        BGSKeywordForm* keywordForm;
        const BGSKeyword** pfoodKeyword;
        uint32_t* storedFood;
        const BGSKeyword** pwaterKeyword;
        uint32_t* storedWater;

        int operator()(BGSInventoryItem::Stack& arStack) const
        {
            if (keywordForm->HasKeyword(*pfoodKeyword, arStack.spExtra.pPtr->GetInstanceData())) {
                *storedFood += arStack.uiCount;
                return 1;
            }
            if (keywordForm->HasKeyword(*pwaterKeyword, arStack.spExtra.pPtr->GetInstanceData())) {
                *storedWater += arStack.uiCount;
            }
            return 1;
        }
    };

    void operator()(BGSInventoryItem& arItem) const
    {
        BGSKeywordForm* keywordForm = BGSKeywordForm::GetFormAsKeywordForm(arItem.pObject);
        if (keywordForm != nullptr) {
            StackFunctor stackFunctor;
            stackFunctor.keywordForm = keywordForm;
            stackFunctor.pfoodKeyword = pfoodKeyword;
            stackFunctor.storedFood = storedFood;
            stackFunctor.pwaterKeyword = pwaterKeyword;
            stackFunctor.storedWater = storedWater;
            arItem.ForEachStack(stackFunctor);
        }
    }
};

struct ContainerFunctor {
    BGSInventoryItem* ritem;
    const FoodWaterFunctor* arFunctor;
};

// Iterates container entries and accumulates keyword-matched stack counts.
// src: PC_PDB_2019 0x140224820
int TESContainer_ForEachContainerObject_lambda_8b423114(TESContainer* apContainer, ContainerFunctor* apFunc)
{
    int result = 1;
    for (uint32_t i = 0; i < apContainer->uiNumContainerObjects; ++i) {
        ContainerObject* pEntry = apContainer->pContainerObjectsA[i];
        if (pEntry != nullptr) {
            uint32_t i_count = pEntry->i_count;
            BGSInventoryItem& rItem = *apFunc->ritem;
            rItem.pObject = pEntry->pObj;
            if (rItem.spStackData.pPtr != nullptr) {
                rItem.spStackData.pPtr->uiCount = i_count < 1 ? 1 : i_count;
            }
            (*apFunc->arFunctor)(*apFunc->ritem);
            result = 1;
            if (result == 0) {
                break;
            }
        }
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_8b423114

// @f4 0x140224a00
namespace ns_TESDataHandler_ForEachFormOfType_lambda_5fc654ea {
struct ChildReference;
struct ChildVisitor;
int lambda_5fc654ea_operator_call(ChildVisitor* visitor, ChildReference* child);

struct ChildArray
{
    ChildReference** entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

struct CellChildren
{
    std::aligned_storage<0x68, 8>::type cellState;
    ChildArray groups[4];

    void TESDataHandler_ForEachFormOfType_lambda_5fc654ea(int group, ChildVisitor* visitor);
};

void CellChildren::TESDataHandler_ForEachFormOfType_lambda_5fc654ea(int group, ChildVisitor* visitor)
{
    ChildArray& children = groups[group];
    ChildReference** current = 0;
    if (children.count)
        current = children.entries;
    ChildReference** end = 0;
    if (children.count)
        end = children.entries + children.count;
    for (; current != end; ++current)
    {
        ChildReference* child = *current;
        if (child && !lambda_5fc654ea_operator_call(visitor, child))
            break;
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_5fc654ea

// @f4 0x140224a70
namespace ns_TESDataHandler_ForEachFormOfType_lambda_65b5a74c {
struct Candidate
{
    void* vtable;
    uint8_t eventState[0x164];
    uint32_t flags;
    int32_t category;
};

struct CandidateGroup
{
    Candidate** entries;
    uint64_t capacity;
    uint32_t count;

    Candidate** Iterator(uint32_t index, uint32_t length)
    {
        Candidate** iterator = 0;
        if (length)
        {
            iterator = entries + index;
        }
        return iterator;
    }
};

struct CandidateRegistry
{
    uint8_t registryState[0x68];
    CandidateGroup groups[1];
};

struct CategoryFilter
{
    int32_t category;
};

struct CandidateVisitor
{
    CategoryFilter* filter;
    void* destination;

    bool Continue(Candidate* candidate);
};

int lambda_73807de3_operator_call(void* destination, Candidate* candidate);

inline bool CandidateVisitor::Continue(Candidate* candidate)
{
    if (candidate)
    {
        const int32_t category = filter->category;
        if ((category == 10 || candidate->category == category) &&
            !(static_cast<uint8_t>(candidate->flags >> 1) & 1))
        {
            return lambda_73807de3_operator_call(destination, candidate) != 0;
        }
    }
    return true;
}

void TESDataHandler_ForEachFormOfType_lambda_65b5a74c(CandidateRegistry* registry, int32_t groupIndex, CandidateVisitor* visitor)
{
    CandidateGroup& group = registry->groups[groupIndex];
    const uint32_t count = group.count;
    Candidate** current = group.Iterator(0, count);
    Candidate** end = group.Iterator(count, count);

    if (current != end)
    {
        do
        {
            if (!visitor->Continue(*current))
            {
                break;
            }
            ++current;
        } while (current != end);
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_65b5a74c

// @f4 0x140224b00
namespace ns_TESDataHandler_ForEachFormOfType_lambda_7d41476b {
struct ListedItem {
    void* unk000;  // 000
    void* unk008;  // 008
    void* unk010;  // 010
    void* unk018;  // 018
    void* unk020;  // 020
    void* unk028;  // 028
    void* unk030;  // 030
    void* unk038;  // 038
    void* unk040;  // 040
    void* unk048;  // 048
    void* unk050;  // 050
    void* unk058;  // 058
    void* unk060;  // 060
    void* unk068;  // 068
    void* unk070;  // 070
    void* unk078;  // 078
    void* unk080;  // 080
    void* unk088;  // 088
    void* unk090;  // 090
    void* unk098;  // 098
    void* unk0A0;  // 0A0
    void* unk0A8;  // 0A8
    void* unk0B0;  // 0B0
    void* unk0B8;  // 0B8
    void* unk0C0;  // 0C0
    void* unk0C8;  // 0C8
    void* unk0D0;  // 0D0
    void* unk0D8;  // 0D8
    void* unk0E0;  // 0E0
    void* unk0E8;  // 0E8
    void* unk0F0;  // 0F0
    void* unk0F8;  // 0F8
    void* unk100;  // 100
    void* unk108;  // 108
    void* unk110;  // 110
    void* unk118;  // 118
    void* unk120;  // 120
    void* unk128;  // 128
    void* unk130;  // 130
    void* unk138;  // 138
    void* unk140;  // 140
    void* unk148;  // 148
    void* unk150;  // 150
    void* unk158;  // 158
    void* unk160;  // 160
    uint32_t unk168;  // 168
    uint32_t flags;  // 16C: bit 1 set while the item is skipped

    bool IsSkipped() const { return (flags >> 1) & 1; }
    int32_t type;    // 170
};

struct ItemVisitor {
    int32_t lambda_b030d93a_operator_call(ListedItem* item);
};

// The type every visited item must have (10: any type) and the visitor that sees them.
struct ItemFilter {
    const int32_t* type;   // 00
    ItemVisitor* visitor;  // 08
};

// An array of item pointers.
struct ItemList : BSTArrayHeapAllocator, BSTArrayBase {
};

struct ItemLists {
    void* unk00;  // 00
    void* unk08;  // 08
    void* unk10;  // 10
    void* unk18;  // 18
    void* unk20;  // 20
    void* unk28;  // 28
    void* unk30;  // 30
    void* unk38;  // 38
    void* unk40;  // 40
    void* unk48;  // 48
    void* unk50;  // 50
    void* unk58;  // 58
    void* unk60;  // 60
    ItemList lists[1];  // 68

    void TESDataHandler_ForEachFormOfType_lambda_7d41476b(int32_t listIndex, ItemFilter& filter);
};

// Shows the visitor every item of one list that has the filter's type and is not skipped; stops when it says so.
void ItemLists::TESDataHandler_ForEachFormOfType_lambda_7d41476b(int32_t listIndex, ItemFilter& filter)
{
    ItemList& list = lists[listIndex];
    ListedItem** it = NULL;
    if (list.size) {
        it = static_cast<ListedItem**>(list.data);
    }
    ListedItem** end = NULL;
    if (list.size) {
        end = static_cast<ListedItem**>(list.data) + list.size;
    }
    for (; it != end; ++it) {
        ListedItem* item = *it;
        if (item) {
            int32_t type = *filter.type;
            if (type == 10 || item->type == type) {
                if (!item->IsSkipped()) {
                    if (filter.visitor->lambda_b030d93a_operator_call(item) == 0) {
                        return;
                    }
                }
            }
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_7d41476b

// @f4 0x140224b90
namespace ns_TESDataHandler_ForEachFormOfType_lambda_9f0e8aa7 {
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

int lambda_4ff8b408_operator_call(void* target, Item* item);

// Walks one list and stops at the first matching item the target rejects.
void TESDataHandler_ForEachFormOfType_lambda_9f0e8aa7(Owner* owner, int index, Query* query) {
    for (Item* item : owner->lists[index]) {
        if (item) {
            int kind = *query->wanted;
            if (kind == 10 || item->kind == kind) {
                bool disabled = ((item->flags >> 1) & 1) != 0;
                if (!disabled) {
                    if (lambda_4ff8b408_operator_call(query->target, item) == 0)
                        break;
                }
            }
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_9f0e8aa7

// @f4 0x140224c20
namespace ns_TESDataHandler_ForEachFormOfType_lambda_9f4fa36a {
struct GroupEntry;
struct GroupVisitor;

struct EntryArray
{
    GroupEntry** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    GroupEntry** GetIterator(uint32_t index, uint32_t size) const
    {
        GroupEntry** iterator = 0;
        if (size)
            iterator = entries + index;
        return iterator;
    }
};

struct GroupCollection
{
    static const size_t GroupsOffset = 0x68;

    const EntryArray& GetGroup(int32_t groupIndex) const
    {
        const char* storage = reinterpret_cast<const char*>(this);
        return reinterpret_cast<const EntryArray*>(storage + GroupsOffset)[groupIndex];
    }

    void TESDataHandler_ForEachFormOfType_lambda_9f4fa36a(int32_t groupIndex, GroupVisitor* visitor);
};

int32_t lambda_9f4fa36a_operator_call(GroupVisitor* visitor, GroupEntry* entry);

void GroupCollection::TESDataHandler_ForEachFormOfType_lambda_9f4fa36a(int32_t groupIndex, GroupVisitor* visitor)
{
    const EntryArray& group = GetGroup(groupIndex);
    const uint32_t count = group.count;
    GroupEntry** entry = group.GetIterator(0, count);
    GroupEntry** end = group.GetIterator(count, count);
    for (; entry != end; ++entry)
    {
        GroupEntry* current = *entry;
        if (current && lambda_9f4fa36a_operator_call(visitor, current) == 0)
            break;
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_9f4fa36a

// @f4 0x140224c90
namespace ns_TESDataHandler_ForEachFormOfType_lambda_a75a944e {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int lambda_a75a944e_operator_call(void* context, void* item);

void TESDataHandler_ForEachFormOfType_lambda_a75a944e(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && lambda_a75a944e_operator_call(context, item) == 0) {
            break;
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_a75a944e

// @f4 0x140224d00
namespace ns_TESDataHandler_ForEachFormOfType_lambda_cc0c30fc {
class TESFile;
struct TESFileContainer {
    TESFile** files;
};

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent {
public:
    bool IsDeleted() const { return ((iFormFlags >> 5) & 1) != 0; }

    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class BGSKeyword : public TESForm {};
class BGSConstructibleObject : public TESForm {};

class BGSDefaultObjectManager : public TESForm {
public:
    TESForm* objects[394];
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

namespace Workshop {
bool WorkshopCanShowRecipe(BGSConstructibleObject* apRecipe, BGSKeyword* apFilter);
}

template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T& operator*() const { return *pEntry; }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() { return iterator(size == 0 ? 0 : GetData() + size); }
};

struct WorkshopRecipeFilterFunctor {
    BGSKeyword** pKeyword;
    bool* pbCanShow;

    void operator()(TESForm* apForm) const {
        if (!apForm) {
            return;
        }
        if (*pKeyword && !(*pKeyword)->IsDeleted()) {
            BGSDefaultObjectManager& rManager = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance();
            BGSKeyword* pFilter = *pKeyword;
            if (rManager.objects[382] == pFilter) {
                pFilter = 0;
            }
            if (Workshop::WorkshopCanShowRecipe(static_cast<BGSConstructibleObject*>(apForm), pFilter)) {
                *pbCanShow = true;
            }
        }
    }
};

enum ENUM_FORM_ID : int;

class TESDataHandler {
public:
    template <class Functor>
    void ForEachFormOfType(ENUM_FORM_ID aeType, const Functor& arFunc);

    uint64_t eventSource[12];
    void* pObjectList;
    BSTArray<TESForm*> pFormArrayA[159];
};

// src: PC_PDB_2019 0x140224d00
template <>
void TESDataHandler::ForEachFormOfType<WorkshopRecipeFilterFunctor>(ENUM_FORM_ID aeType, const WorkshopRecipeFilterFunctor& arFunc) {
    BSTArray<TESForm*>& forms = pFormArrayA[aeType];
    BSTArray<TESForm*>::iterator it = forms.begin();
    BSTArray<TESForm*>::iterator end = forms.end();
    for (; it != end; ++it) {
        arFunc(*it);
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_cc0c30fc

// @f4 0x140224dc0
namespace ns_TESDataHandler_ForEachFormOfType_lambda_ef5863bb {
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

int lambda_fda6ddcd_operator_call(void* target, Item* item);

// Walks one list and stops at the first matching item the target rejects.
void TESDataHandler_ForEachFormOfType_lambda_ef5863bb(Owner* owner, int index, Query* query) {
    for (Item* item : owner->lists[index]) {
        if (item) {
            int kind = *query->wanted;
            if (kind == 10 || item->kind == kind) {
                bool disabled = ((item->flags >> 1) & 1) != 0;
                if (!disabled) {
                    if (lambda_fda6ddcd_operator_call(query->target, item) == 0)
                        break;
                }
            }
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_ef5863bb

// @f4 0x140224e50
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_582241a6 {
namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

namespace PowerUtils {
struct GridConnection;
struct GridAdjacencyMapNode {
    unsigned int id;
    void* connections;
};
}

struct BSTScatterTableDefaultKVStorage {};
template <class T> struct BSTScatterTableDefaultHashPolicy {};
template <class T> struct BSTScatterTableHeapAllocator {};
template <class T, template <class> class H> struct BSTSet {};

template <class K, class V, class S>
struct BSTScatterTableEntry {
    K key;
    V value;
    BSTScatterTableEntry* next;
};

template <class K, class V, class S, class H, class A, unsigned int N>
struct BSTScatterTableTraits {
    typedef BSTScatterTableEntry<K, V, S> EntryType;
};

struct GridAdjacencyLambda {
    std::function<BSContainer::ForEachResult(PowerUtils::GridAdjacencyMapNode&)>& fn;
    BSContainer::ForEachResult operator()(unsigned int const& k, BSTSet<PowerUtils::GridConnection, BSTScatterTableDefaultHashPolicy>* const& v) const {
        PowerUtils::GridAdjacencyMapNode node;
        node.id = k;
        node.connections = v;
        return fn(node);
    }
};

template <class Traits>
struct BSTScatterTableBase {
    typedef typename Traits::EntryType Entry;
    unsigned char pad0[4];
    unsigned int count;
    unsigned char pad1[0x18];
    Entry* pTable;
};

typedef BSTSet<PowerUtils::GridConnection, BSTScatterTableDefaultHashPolicy>* GridSetPtr;
typedef BSTScatterTableTraits<
    unsigned int,
    GridSetPtr,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned int>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, GridSetPtr, BSTScatterTableDefaultKVStorage> >,
    8> GridTraits;

typedef BSTScatterTableBase<GridTraits> Table;

// src: PC_PDB_2019 0x140224e50
extern "C" void BSTScatterTableBase_ForEachImpl_lambda_582241a6(Table const* self, GridAdjacencyLambda const& aFunctor)
{
    typedef Table::Entry Entry;
    Entry* p = 0;
    Entry* end1 = 0;
    if (self->pTable) {
        p = self->pTable;
        end1 = self->pTable + self->count;
        bool done = false;
        do {
            if (p >= end1) { done = true; break; }
            if (p->next != 0) { done = true; break; }
            p += 1;
        } while (!done);
    }
    Entry* end2 = self->pTable ? self->pTable + self->count : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (p != end2) {
        do {
            if (result != BSContainer::kContinue) break;
            result = aFunctor(p->key, p->value);
            do { p += 1; } while (p < end1 && p->next == 0);
        } while (p != end2);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_582241a6

// @f4 0x140224f20
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_752d9629 {
struct Value;

struct Entry {
    uint64_t key;
    Value* value;
    void* link;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint8_t pad[0x18];
    Entry* entries;
};

struct Target;

int lambda_752d9629_operator_call(Target* target, uint64_t key, Value* value);

static bool IsEmpty(const Entry* current, const Entry* end)
{
    return current < end && current->link == 0;
}

// Calls a function on every key and value of a hash table while the result stays 1.
int BSTScatterTableBase_ForEachImpl_lambda_752d9629(Table* table, Target* target)
{
    Entry* begin = 0;
    Entry* end = 0;
    if (table->entries) {
        begin = table->entries;
        end = begin + table->count;
        while (IsEmpty(begin, end)) {
            ++begin;
        }
    }
    Entry* last = table->entries ? table->entries + table->count : 0;
    int result = 1;
    while (begin != last && result == 1) {
        result = lambda_752d9629_operator_call(target, begin->key, begin->value);
        do {
            ++begin;
        } while (begin < end && begin->link == 0);
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_752d9629

// @f4 0x140224fd0
namespace ns_BSTScatterTableBase_ForEachImpl_Workshop {
// src: PC_PDB_2019 0x140224fd0
// BSTScatterTableBase<...PowerUtils::GridConnection...>::ForEachImpl<...SetForEachConstShimFunctor<lambda>>
// Walk the occupied slots of a GridConnection set and hand each one to the
// caller's shim functor; stop as soon as the functor asks to.

namespace PowerUtils
{
    struct GridConnection
    {
        unsigned __int64 handle;    // 0x00
    };
}

struct GridSetEntry
{
    PowerUtils::GridConnection key;     // 0x00
    GridSetEntry*              next;    // 0x08  null while the slot is free
};

// A cursor over the slot array that knows whether the slot it sits on is free.
struct GridSetCursor
{
    GridSetEntry* cur;      // 0x00
    GridSetEntry* end;      // 0x08

    bool AtFreeSlot() const { return cur < end && cur->next == 0; }
};

struct GridSetIterator
{
    GridSetEntry* first;    // 0x00  slot the iterator sits on
    GridSetEntry* second;   // 0x08  one past the last slot

    GridSetEntry& operator*() const { return *first; }
    bool operator!=(const GridSetIterator& a_rhs) const { return first != a_rhs.first; }

    GridSetIterator& operator++()
    {
        do
        {
            ++first;
        }
        while (first < second && first->next == 0);
        return *this;
    }
};

// The caller's own callable, reached through a std::function it captured by
// reference; a slot handler answers 1 to keep walking, 0 to stop.
struct GridSetLambda
{
    const std::function<int(const GridSetEntry&)>& m_functor;

    int operator()(const GridSetEntry& a_entry) const { return m_functor(a_entry); }
};

struct GridSetShimFunctor
{
    const GridSetLambda& m_functor;

    int operator()(const GridSetEntry& a_entry) const { return m_functor(a_entry); }
};

struct GridScatterTable
{
    unsigned int      unk00;        // 0x00
    unsigned int      capacity;     // 0x04  slot count, a power of two
    unsigned int      unk08;        // 0x08
    unsigned int      unk0c;        // 0x0c
    void*             chainEnd;     // 0x10
    unsigned __int64  unk18;        // 0x18
    GridSetEntry*     table;        // 0x20  slot array

    GridSetIterator begin() const
    {
        GridSetIterator it = { 0, 0 };
        if (table)
        {
            GridSetCursor cursor;
            cursor.cur = table;
            cursor.end = table + capacity;
            while (cursor.AtFreeSlot())
                cursor.cur += 1;
            it.first = cursor.cur;
            it.second = cursor.end;
        }
        return it;
    }

    GridSetIterator end() const
    {
        GridSetIterator it = { 0, 0 };
        if (table)
            it.first = table + capacity;
        return it;
    }

    void ForEachImpl(const GridSetShimFunctor& aFunctor) const;
};

void GridScatterTable::ForEachImpl(const GridSetShimFunctor& aFunctor) const
{
    GridSetIterator it = begin();
    GridSetIterator last = end();
    int keepGoing = 1;
    while (it != last && keepGoing == 1)
    {
        keepGoing = aFunctor(*it);
        ++it;
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_Workshop

// @f4 0x140225250
namespace ns_BSTScatterTableBase_ForEachImpl_Workshop_3 {
struct Slot {
    void* key;
    void* next;
};

struct SlotTable {
    uint32_t field_0;
    uint32_t count;
    uint8_t field_8[0x18];
    Slot* slots;
};

static bool IsEmptySlot(const Slot* current, const Slot* limit) { return current < limit && current->next == 0; }

struct SlotIterator {
    Slot* current;
    Slot* limit;

    explicit SlotIterator(const SlotTable* table)
    {
        current = 0;
        limit = 0;
        if (table->slots) {
            current = table->slots;
            limit = table->slots + table->count;
            while (IsEmptySlot(current, limit))
                ++current;
        }
    }

    void advance()
    {
        do {
            ++current;
        } while (current < limit && current->next == 0);
    }
};

extern int lambda_5067e6c8_operator_call(void* context, Slot* slot);

// Calls a function on each occupied slot of a table until one returns something other than 1.
void BSTScatterTableBase_ForEachImpl_Workshop_3(SlotTable* table, void** context)
{
    SlotIterator iterator(table);
    Slot* end = 0;
    if (table->slots) {
        end = table->slots + table->count;
    }
    int result = 1;
    for (; iterator.current != end && result == 1; iterator.advance()) {
        result = lambda_5067e6c8_operator_call(*context, iterator.current);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_Workshop_3

// @f4 0x1402252f0
namespace ns_BSTScatterTableBase_ForEachImpl_Workshop_4 {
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

// A form.  src: RTTI
class TESForm {
public:
    // TESForm::GetFormByNumericID  // src: modding community (Buffout 4 PDB)
    static TESForm* TESForm_GetFormByNumericID(uint32_t formID);
};

namespace PowerUtils {
// A connection in a power grid.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (a form id first)
struct GridConnection {
    uint32_t formID;
    uint32_t other;
};
}

// A hash table: a set of power grid connections.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class ConnectionSet {
public:
    struct Entry {
        PowerUtils::GridConnection key;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<BSTSetTraits<PowerUtils::GridConnection,BSTScatterTableDefaultHashP  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_Workshop_4(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_6c7925db8600b0aa50275bec08451a92_: finds the first connection whose form exists (its type has no name in C++).
struct FindConnectedForm {
    BSContainer::ForEachResult operator()(const PowerUtils::GridConnection& connection) const
    {
        form = TESForm::TESForm_GetFormByNumericID(connection.formID);
        return form ? BSContainer::kStop : BSContainer::kContinue;
    }

    TESForm*& form;
};

// BSTSetBase<...>::SetForEachConstShimFunctor: calls a set functor and passes on what it says.  src: modding community (Buffout 4 PDB, name)
template <class F>
struct SetForEachConstShimFunctor {
    BSContainer::ForEachResult operator()(PowerUtils::GridConnection const& key)
    {
        return functor(key);
    }

    F& functor;
};

// Calls the functor on each used entry until it says to stop.
template <>
void ConnectionSet::BSTScatterTableBase_ForEachImpl_Workshop_4<SetForEachConstShimFunctor<FindConnectedForm>>(SetForEachConstShimFunctor<FindConnectedForm>& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_Workshop_4

// @f4 0x1402253e0
namespace ns_BSTScatterTableBase_ForEachImpl_Workshop_5 {
extern "C" {
    void* __fastcall TESForm_GetFormByNumericID(uint32_t formId);
    bool __fastcall PowerUtils_PowerGrid_CollectNodesExcludingEdge(void* a1, void* form, void* a3, uint64_t a4, void* a5, bool a6);
}

struct Context {
    uint64_t* f00;
    uint64_t* f08;
    void** f10;
    bool* out18;
    void* f20;
    void* f28;
    bool* f30;
};

struct Wrapper {
    Context* ctx;
};

struct IterEntry {
    uint32_t key;
    uint32_t pad04;
    IterEntry* next;
};

struct Iter {
    IterEntry* cur;
    IterEntry* end;

    __forceinline Iter(IterEntry* e, uint32_t cap) : cur(0), end(0) {
        if (e) {
            cur = e;
            end = e + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    __forceinline void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct IterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    IterEntry* entries;

    // Iterates occupied scatter table form IDs and invokes the filter callback until a non-null result is produced.
    // src: PC_PDB_2019 0x1402253e0
    void ForEach(Wrapper* w);
};

void IterTable::ForEach(Wrapper* w) {
    Iter it(entries, capacity);
    IterEntry* endPtr = entries ? entries + capacity : 0;
    int32_t cont = 1;
    while (it.cur != endPtr && cont == 1) {
        Context* c = w->ctx;
        void* form = TESForm_GetFormByNumericID(it.cur->key);
        if (*c->f00 != *c->f08 || form != *c->f10) {
            *c->out18 = PowerUtils_PowerGrid_CollectNodesExcludingEdge(c->f20, form, c->f28, *c->f08, *c->f10, *c->f30);
        }
        cont = (*c->out18 == 0) ? 1 : 0;
        it.Advance();
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_Workshop_5

// @f4 0x1402254e0
namespace ns_BSTScatterTableBase_ForEachImpl_Workshop_6 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// The scrap-heap block of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown_ScrapAllocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    Unknown_ScrapAllocator* allocator;
};

namespace PowerUtils {
// A connection of a power grid.  src: PC_PDB_2019 (PowerUtils::GridConnection layout)
struct GridConnection {
    uint32_t uiConnection;
    uint32_t uiConnector;
};
}

// A BSScrapArray<PowerUtils::GridConnection>.
class Unknown_Array : public Unknown_ScrapAllocator, public BSTArrayBase {
public:
    void Add(const PowerUtils::GridConnection& arItem)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(PowerUtils::GridConnection));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<PowerUtils::GridConnection*>(data) + index) PowerUtils::GridConnection(arItem);
        }
    }
};

// One entry of a BSTSet<PowerUtils::GridConnection>; a free entry has no next pointer.
// src: PC_PDB_2019 (BSTScatterTableEntry)
struct Unknown_Entry {
    PowerUtils::GridConnection value;
    Unknown_Entry* pNext;
};

// Collects every connection of the set into the array.
struct Unknown_Collect {
    void operator()(const PowerUtils::GridConnection& arConnection) const { connections.Add(arConnection); }

    Unknown_Array& connections;
};

// Hands each entry's value to the set's visitor.  src: PC_PDB_2019 (SetForEachConstShimFunctor)
struct Unknown_Shim {
    void operator()(const Unknown_Entry& arEntry) const { func(arEntry.value); }

    const Unknown_Collect& func;
};

// A position in the set: the entry and the end of the table.
struct Unknown_Iterator {
    Unknown_Iterator(Unknown_Entry* entry, Unknown_Entry* last) : entry(entry), last(last) {}

    bool SkipEntry() const { return entry < last && !entry->pNext; }

    Unknown_Iterator& operator++()
    {
        do {
            ++entry;
        } while (entry < last && !entry->pNext);
        return *this;
    }
    bool operator!=(Unknown_Entry* other) const { return entry != other; }

    Unknown_Entry* entry;
    Unknown_Entry* last;
};

// A BSTSet<PowerUtils::GridConnection>.  src: PC_PDB_2019 (BSTScatterTableBase layout)
class Unknown_Set {
public:
    Unknown_Iterator begin() const
    {
        Unknown_Iterator it(nullptr, nullptr);
        if (pTable) {
            it.entry = pTable;
            it.last = pTable + uiSize;
            while (it.SkipEntry()) {
                ++it.entry;
            }
        }
        return it;
    }
    Unknown_Entry* end() const
    {
        Unknown_Entry* last;
        if (pTable) {
            last = pTable + uiSize;
        } else {
            last = nullptr;
        }
        return last;
    }

protected:
    void BSTScatterTableBase_ForEachImpl_Workshop_6(const Unknown_Shim& aFunctor) const;

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    Unknown_Entry* pTerminator;
    uint64_t unk18;
    Unknown_Entry* pTable;
};

// Visits every used entry of the set.  src: PC_PDB_2019 0x1402254e0
void Unknown_Set::BSTScatterTableBase_ForEachImpl_Workshop_6(const Unknown_Shim& aFunctor) const
{
    Unknown_Iterator it = begin();
    Unknown_Entry* last = end();
    while (it != last) {
        aFunctor(*it.entry);
        ++it;
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_Workshop_6

// @f4 0x140225750
namespace ns_BGSListForm_ForEachInList_lambda_251a9a04 {
struct ArrayElement;
struct Visitor;

int lambda_251a9a04_operator_call(Visitor* a_visitor, ArrayElement* a_element);

// An array of pointers: the heap block (data, capacity) and the count. begin() and end() are null when it is empty.
struct PointerArray
{
	BSTArrayHeapAllocator m_block;   // 00
	uint32_t m_size;                 // 10

	ArrayElement** begin() { if (!m_size) return 0; return static_cast<ArrayElement**>(m_block.data); }
	ArrayElement** end() { if (!m_size) return 0; return static_cast<ArrayElement**>(m_block.data) + m_size; }
};

struct ArrayOwner
{
	void* m_unk00;
	void* m_unk08;
	void* m_unk10;
	void* m_unk18;
	PointerArray m_elements;   // 20

	void BGSListForm_ForEachInList_lambda_251a9a04(Visitor* a_visitor);
};

// Offers every element to the visitor (lambda_251a9a04_operator_call) in order, stopping at the first one it declines.
void ArrayOwner::BGSListForm_ForEachInList_lambda_251a9a04(Visitor* a_visitor)
{
	ArrayElement** it = m_elements.begin();
	ArrayElement** last = m_elements.end();
	for (; it != last; ++it)
	{
		if (!lambda_251a9a04_operator_call(a_visitor, *it))
			break;
	}
}
}   // namespace ns_BGSListForm_ForEachInList_lambda_251a9a04

// @f4 0x1402257b0
namespace ns_BGSListForm_ForEachInList_lambda_2d05d3c4 {
struct ArrayElement;
struct Visitor;

int lambda_2d05d3c4_operator_call(Visitor* a_visitor, ArrayElement* a_element);

// An array of pointers: the heap block (data, capacity) and the count. begin() and end() are null when it is empty.
struct PointerArray
{
	BSTArrayHeapAllocator m_block;   // 00
	uint32_t m_size;                 // 10

	ArrayElement** begin() { if (!m_size) return 0; return static_cast<ArrayElement**>(m_block.data); }
	ArrayElement** end() { if (!m_size) return 0; return static_cast<ArrayElement**>(m_block.data) + m_size; }
};

struct ArrayOwner
{
	void* m_unk00;
	void* m_unk08;
	void* m_unk10;
	void* m_unk18;
	PointerArray m_elements;   // 20

	void BGSListForm_ForEachInList_lambda_2d05d3c4(Visitor* a_visitor);
};

// Offers every element to the visitor (lambda_2d05d3c4_operator_call) in order, stopping at the first one it declines.
void ArrayOwner::BGSListForm_ForEachInList_lambda_2d05d3c4(Visitor* a_visitor)
{
	ArrayElement** it = m_elements.begin();
	ArrayElement** last = m_elements.end();
	for (; it != last; ++it)
	{
		if (!lambda_2d05d3c4_operator_call(a_visitor, *it))
			break;
	}
}
}   // namespace ns_BGSListForm_ForEachInList_lambda_2d05d3c4

// @f4 0x140225810
namespace ns_BGSListForm_ForEachInList_lambda_42820167 {
struct Item {
    uint8_t pad0[0x1a];
    uint8_t type;
};

struct Context {
    void* first;
    void** second;
};

class ItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    Item** begin() const { return empty() ? 0 : static_cast<Item**>(data); }
    Item** end() const { return empty() ? 0 : static_cast<Item**>(data) + size; }
};

class Holder {
public:
    void Run(Context* ctx);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    ItemArray items;
};

void lambda_4835b2d0_operator_call(void* a, void* b, void* c, void* d, void* e);

void Holder::Run(Context* ctx)
{
    for (Item* item : items) {
        void* target = *ctx->second;
        if (item->type == 4) {
            lambda_4835b2d0_operator_call(ctx->first, target, item, target, 0);
        } else {
            lambda_4835b2d0_operator_call(ctx->first, target, 0, target, item);
        }
    }
}
}   // namespace ns_BGSListForm_ForEachInList_lambda_42820167

// @f4 0x1402258a0
namespace ns_BGSListForm_ForEachInList_lambda_73129c84 {
struct ArrayElement;
struct Visitor;

int lambda_73129c84_operator_call(Visitor* a_visitor, ArrayElement* a_element);

// An array of pointers: the heap block (data, capacity) and the count. begin() and end() are null when it is empty.
struct PointerArray
{
	BSTArrayHeapAllocator m_block;   // 00
	uint32_t m_size;                 // 10

	ArrayElement** begin() { if (!m_size) return 0; return static_cast<ArrayElement**>(m_block.data); }
	ArrayElement** end() { if (!m_size) return 0; return static_cast<ArrayElement**>(m_block.data) + m_size; }
};

struct ArrayOwner
{
	void* m_unk00;
	void* m_unk08;
	void* m_unk10;
	void* m_unk18;
	PointerArray m_elements;   // 20

	void BGSListForm_ForEachInList_lambda_73129c84(Visitor* a_visitor);
};

// Offers every element to the visitor (lambda_73129c84_operator_call) in order, stopping at the first one it declines.
void ArrayOwner::BGSListForm_ForEachInList_lambda_73129c84(Visitor* a_visitor)
{
	ArrayElement** it = m_elements.begin();
	ArrayElement** last = m_elements.end();
	for (; it != last; ++it)
	{
		if (!lambda_73129c84_operator_call(a_visitor, *it))
			break;
	}
}
}   // namespace ns_BGSListForm_ForEachInList_lambda_73129c84

// @f4 0x140225900
namespace ns_BGSListForm_ForEachInList_lambda_eeac59fc {
struct Form
{
    char pad00[0x1a];
    uint8_t type;       // 0x1a
};

struct Target
{
    bool BGSMaterialType_IsDescendant(Form* form);
};

struct Closure
{
    bool* result;                   // 0x00
    Target** target;      // 0x08
};

struct Owner
{
    char pad00[0x20];
    Form** data;          // 0x20
    uint32_t capacity;              // 0x28
    uint32_t pad2c;
    uint32_t size;                  // 0x30

    Form** begin() { return size == 0 ? 0 : data; }
    Form** end() { return size == 0 ? 0 : data + size; }

    void BGSListForm_ForEachInList_lambda_eeac59fc(Closure* c);
};

void Owner::BGSListForm_ForEachInList_lambda_eeac59fc(Closure* c)
{
    Form** it = begin();
    Form** last = end();
    for (; it != last; ++it)
    {
        Form* form = *it;
        Form* typed = form && form->type == 0x66 ? form : 0;
        *c->result = (*c->target)->BGSMaterialType_IsDescendant(typed);
        if (*c->result != 0)
            break;
    }
}
}   // namespace ns_BGSListForm_ForEachInList_lambda_eeac59fc

// @f4 0x140225990
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_77471199 {
extern "C" void BGSInventoryList_ForEach_lambda_77471199(void* self, void* param);
extern "C" void* TESObjectREFR_HasContainer(void* self);
extern "C" void* BGSInventoryItem_GetScratchItem();
extern "C" void TESContainer_ForEachContainerObject_lambda_36a0db9a(void* self, void* param);

struct TESObjectREFR_ForEachInventoryItem_lambda_77471199_Struct
{
    uint8_t unk00[0xf8];
    void* unkf8;
};

extern "C" void TESObjectREFR_ForEachInventoryItem_lambda_77471199(TESObjectREFR_ForEachInventoryItem_lambda_77471199_Struct* self, void* param_rdx, uint8_t param_r8)
{
    void* p = self->unkf8;
    if (p != nullptr) {
        BGSInventoryList_ForEach_lambda_77471199(p, param_rdx);
        return;
    }
    if (param_r8 != 0) {
        return;
    }
    void* obj = TESObjectREFR_HasContainer(self);
    if (obj != nullptr) {
        void* v = BGSInventoryItem_GetScratchItem();
        void* local[2];
        local[0] = v;
        local[1] = param_rdx;
        TESContainer_ForEachContainerObject_lambda_36a0db9a(obj, local);
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_77471199

// @f4 0x140225b60
namespace ns_ExtraDataList_ForEachLinkedRefChild_lambda_1066354e {
struct Form;
struct FormVisitor;

struct ReadLock
{
    uint32_t writerThread;
    uint32_t readers;
};

void BSReadWriteLock_LockForRead(ReadLock* lock);
void BSReadWriteLock_UnlockRead(ReadLock* lock);

struct ReadAccess
{
    ReadLock* lock;

    explicit ReadAccess(ReadLock& source) : lock(&source) { BSReadWriteLock_LockForRead(lock); }
    void Release() { if (lock) BSReadWriteLock_UnlockRead(lock); }
};

struct FormEntry
{
    Form* form;
    uint32_t value;
    uint32_t flags;
};

struct ExtraFormList
{
    void* operations;
    void* next;
    uint8_t type;
    uint32_t flags;
    uint32_t capacityFlags;
    uint32_t allocatorState;
    union
    {
        FormEntry inlineEntry;
        FormEntry* heapEntries;
    };
    uint32_t count;

    FormEntry* Storage()
    {
        return capacityFlags & 0x80000000u ? &inlineEntry : heapEntries;
    }

    FormEntry* Begin()
    {
        FormEntry* entry;
        if (!count)
            entry = 0;
        else
            entry = Storage();
        return entry;
    }

    FormEntry* GetIterator(uint32_t index)
    {
        FormEntry* iterator = 0;
        if (count)
            iterator = Storage() + index;
        return iterator;
    }
};

struct ExtraDataList
{
    void* first;
    void* lastLink;
    const uint8_t* presence;
};

struct ExtraDataOwner
{
    void* operations;
    ExtraDataList extra;
    ReadLock lock;
};

ExtraFormList* BaseExtraList_GetExtraData(ExtraDataList* list, uint8_t type);
int lambda_1066354e_operator_call(FormVisitor* visitor, const uint32_t* value);

void ExtraDataList_ForEachLinkedRefChild_lambda_1066354e(ExtraDataOwner* owner, FormVisitor* visitor, Form* form)
{
    ReadAccess access(owner->lock);
    ExtraFormList* list = BaseExtraList_GetExtraData(&owner->extra, 0x51);
    access.Release();

    if (list)
    {
        FormEntry* entry = list->Begin();
        FormEntry* end = list->GetIterator(list->count);
        for (; entry != end; ++entry)
        {
            if (entry->form == form)
            {
                const uint32_t value = entry->value;
                if (lambda_1066354e_operator_call(visitor, &value) != 1)
                    break;
            }
        }
    }
}
}   // namespace ns_ExtraDataList_ForEachLinkedRefChild_lambda_1066354e

// @f4 0x140225c30
namespace ns_ExtraDataList_ForEachLinkedRefChild_lambda_19e96a0f {
struct Form;
struct FormVisitor;

struct ReadLock
{
    uint32_t writerThread;
    uint32_t readers;
};

void BSReadWriteLock_LockForRead(ReadLock* lock);
void BSReadWriteLock_UnlockRead(ReadLock* lock);

struct ReadAccess
{
    ReadLock* lock;

    explicit ReadAccess(ReadLock& source) : lock(&source) { BSReadWriteLock_LockForRead(lock); }
    void Release() { if (lock) BSReadWriteLock_UnlockRead(lock); }
};

struct FormEntry
{
    Form* form;
    uint32_t value;
    uint32_t flags;
};

struct ExtraFormList
{
    void* operations;
    void* next;
    uint8_t type;
    uint32_t flags;
    uint32_t capacityFlags;
    uint32_t allocatorState;
    union
    {
        FormEntry inlineEntry;
        FormEntry* heapEntries;
    };
    uint32_t count;

    FormEntry* Storage()
    {
        return capacityFlags & 0x80000000u ? &inlineEntry : heapEntries;
    }

    FormEntry* Begin()
    {
        FormEntry* entry;
        if (!count)
            entry = 0;
        else
            entry = Storage();
        return entry;
    }

    FormEntry* GetIterator(uint32_t index)
    {
        FormEntry* iterator = 0;
        if (count)
            iterator = Storage() + index;
        return iterator;
    }
};

struct ExtraDataList
{
    void* first;
    void* lastLink;
    const uint8_t* presence;
};

struct ExtraDataOwner
{
    void* operations;
    ExtraDataList extra;
    ReadLock lock;
};

ExtraFormList* BaseExtraList_GetExtraData(ExtraDataList* list, uint8_t type);
int lambda_19e96a0f_operator_call(FormVisitor* visitor, const uint32_t* value);

void ExtraDataList_ForEachLinkedRefChild_lambda_19e96a0f(ExtraDataOwner* owner, FormVisitor* visitor, Form* form)
{
    ReadAccess access(owner->lock);
    ExtraFormList* list = BaseExtraList_GetExtraData(&owner->extra, 0x51);
    access.Release();

    if (list)
    {
        FormEntry* entry = list->Begin();
        FormEntry* end = list->GetIterator(list->count);
        for (; entry != end; ++entry)
        {
            if (entry->form == form)
            {
                const uint32_t value = entry->value;
                if (lambda_19e96a0f_operator_call(visitor, &value) != 1)
                    break;
            }
        }
    }
}
}   // namespace ns_ExtraDataList_ForEachLinkedRefChild_lambda_19e96a0f

// @f4 0x1402261e0
namespace ns_ExtraDataList_ForEachLinkedRefChild_lambda_7ea01dca {
struct VisitContext;
struct BGSKeyword;

struct ReferenceHandle
{
    uint32_t value;
};

struct LinkedReference
{
    BGSKeyword* keyword;
    ReferenceHandle handle;
};

struct LinkedReferenceStorage
{
    uint32_t capacityAndFlags;
    union
    {
        LinkedReference* heap;
        LinkedReference inlineReference;
    };

    const LinkedReference* Data() const
    {
        return capacityAndFlags & 0x80000000u ? &inlineReference : heap;
    }
};

struct ExtraLinkedReferences
{
    const void* vtable;
    void* next;
    uint8_t recordFlags;
    uint8_t listFlags;
    uint8_t type;
    uint32_t extraFlags;
    LinkedReferenceStorage storage;
    uint32_t count;

    const LinkedReference* Begin() const
    {
        if (!count)
            return nullptr;
        return storage.Data();
    }

    const LinkedReference* End() const
    {
        if (!count)
            return nullptr;
        return storage.Data() + count;
    }
};

struct ExtraRecordList
{
    void* head;
    void** tail;
    uint8_t* presence;
};

struct ExtraListLock
{
    uint32_t state;
    uint32_t owner;
};

struct ExtraDataList
{
    const void* vtable;
    ExtraRecordList records;
    ExtraListLock lock;
};

void BSReadWriteLock_LockForRead(ExtraListLock* lock);
void BSReadWriteLock_UnlockRead(ExtraListLock* lock);
ExtraLinkedReferences* BaseExtraList_GetExtraData(ExtraRecordList* list, uint8_t type);
int lambda_7ea01dca_operator_call(const VisitContext* context, const ReferenceHandle* handle);

struct ReadLockScope
{
    ExtraListLock* lock;

    void Enter(ExtraListLock* target)
    {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }

    void Leave()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

void ExtraDataList_ForEachLinkedRefChild_lambda_7ea01dca(ExtraDataList* extraList, const VisitContext* context, BGSKeyword* keyword)
{
    ReadLockScope scope;
    scope.Enter(&extraList->lock);
    const ExtraLinkedReferences* linked = BaseExtraList_GetExtraData(&extraList->records, 0x51);
    scope.Leave();

    if (linked)
    {
        const LinkedReference* entry = linked->Begin();
        const LinkedReference* end = linked->End();
        for (; entry != end; ++entry)
        {
            if (entry->keyword == keyword)
            {
                ReferenceHandle handle = entry->handle;
                if (lambda_7ea01dca_operator_call(context, &handle) != 1)
                    break;
            }
        }
    }
}
}   // namespace ns_ExtraDataList_ForEachLinkedRefChild_lambda_7ea01dca

// @f4 0x140226970
namespace ns_ExtraDataList_ForEachLinkedRefChildPair_lambda_6a510735 {
struct BSReadWriteLock
{
    void BSReadWriteLock_LockForRead() throw();     // LockForWrite
    void BSReadWriteLock_UnlockRead() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock
{
    explicit BSAutoWriteLock(BSReadWriteLock* lock) throw() : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoWriteLock() throw()
    {
        if (lock)
            lock->BSReadWriteLock_UnlockRead();
    }

    BSReadWriteLock* lock;
};

struct Entry
{
    void* key;
    uint32_t value;
    uint32_t pad;
};

struct Found
{
    char pad00[0x18];
    uint32_t flags;                 // 0x18
    uint32_t pad1c;
    Entry* dataSlot;      // 0x20 (inline storage start, or the data pointer)
    char pad28[0x30 - 0x28];
    uint32_t count;                 // 0x30

    Entry* Data() { return (flags & 0x80000000) ? (Entry*)&dataSlot : dataSlot; }
    Entry* begin() { return count == 0 ? 0 : Data(); }
    Entry* end() { return count == 0 ? 0 : Data() + count; }
};

Found* BaseExtraList_GetExtraData(void* chain, uint8_t type) throw();
int lambda_6a510735_operator_call(void* visitor, void* key, uint32_t* value) throw();

class Holder
{
public:
    char pad00[8];
    char chain[0x18];                        // 0x08
    BSReadWriteLock lock;          // 0x20

    void ExtraDataList_ForEachLinkedRefChildPair_lambda_6a510735(void* visitor);
};

void Holder::ExtraDataList_ForEachLinkedRefChildPair_lambda_6a510735(void* visitor)
{
    Found* found;
    {
        BSAutoWriteLock guard(&lock);
        found = BaseExtraList_GetExtraData(chain, 0x51);
    }
    if (found)
    {
        Entry* it = found->begin();
        Entry* last = found->end();
        for (; it != last; ++it)
        {
            uint32_t value = it->value;
            if (lambda_6a510735_operator_call(visitor, it->key, &value) != 1)
                break;
        }
    }
}
}   // namespace ns_ExtraDataList_ForEachLinkedRefChildPair_lambda_6a510735

// @f4 0x140226a40
namespace ns_TES_ForEachLoadedCell_ForEachReferenceFunc_lambda_0d86108d {
// addr: 0x14053fd70
// src: Fallout4 PC_PDB_2019 0x14053fd70 TES::ForEachLoadedCell

struct TESObjectCELL {
    char pad[0x44];
    unsigned char cCellState;
};

struct ForEachReferenceFunc {
    void* pLambda;
};

struct TES_14053fd70 {
    char pad[0x18];
    void* pGridCells;
};

extern "C" void* tes_2;
extern "C" int GridCellArray_ForEachAttachedCell_ForEachReferenceFunc_lambda_0d86108d(void* apGrid, ForEachReferenceFunc& arFunc);
extern "C" TESObjectCELL* TES_GetSkyCell(const TES_14053fd70* apTES);
extern "C" int TESObjectCELL_ForEachReference_lambda_0d86108d(TESObjectCELL* apCell, ForEachReferenceFunc aFunc);

int TES_ForEachLoadedCell_ForEachReferenceFunc_lambda_0d86108d(TES_14053fd70* self, ForEachReferenceFunc& arFunc) {
    int iResult;
    TESObjectCELL* pInterior = *(TESObjectCELL**)((char*)tes_2 + 0x58);
    if (pInterior) {
        iResult = TESObjectCELL_ForEachReference_lambda_0d86108d(pInterior, arFunc);
    } else {
        iResult = GridCellArray_ForEachAttachedCell_ForEachReferenceFunc_lambda_0d86108d(self->pGridCells, arFunc);
        if (iResult == 1) {
            TESObjectCELL* pSky = TES_GetSkyCell(self);
            if (pSky && pSky->cCellState == 8)
                iResult = TESObjectCELL_ForEachReference_lambda_0d86108d(pSky, arFunc);
        }
    }
    return iResult;
}
}   // namespace ns_TES_ForEachLoadedCell_ForEachReferenceFunc_lambda_0d86108d

// @f4 0x140226ad0
namespace ns_TES_ForEachLoadedCell_ForEachReferenceFunc_lambda_e6d372fb {
// addr: 0x14053fd70
// src: Fallout4 PC_PDB_2019 0x14053fd70 TES::ForEachLoadedCell

struct TESObjectCELL {
    char pad[0x44];
    unsigned char cCellState;
};

struct ForEachReferenceFunc {
    void* pLambda;
};

struct TES_14053fd70 {
    char pad[0x18];
    void* pGridCells;
};

extern "C" void* tes_2;
extern "C" int GridCellArray_ForEachAttachedCell_ForEachReferenceFunc_lambda_e6d372fb(void* apGrid, ForEachReferenceFunc& arFunc);
extern "C" TESObjectCELL* TES_GetSkyCell(const TES_14053fd70* apTES);
extern "C" int TESObjectCELL_ForEachReference_lambda_e6d372fb(TESObjectCELL* apCell, ForEachReferenceFunc aFunc);

int TES_ForEachLoadedCell_ForEachReferenceFunc_lambda_e6d372fb(TES_14053fd70* self, ForEachReferenceFunc& arFunc) {
    int iResult;
    TESObjectCELL* pInterior = *(TESObjectCELL**)((char*)tes_2 + 0x58);
    if (pInterior) {
        iResult = TESObjectCELL_ForEachReference_lambda_e6d372fb(pInterior, arFunc);
    } else {
        iResult = GridCellArray_ForEachAttachedCell_ForEachReferenceFunc_lambda_e6d372fb(self->pGridCells, arFunc);
        if (iResult == 1) {
            TESObjectCELL* pSky = TES_GetSkyCell(self);
            if (pSky && pSky->cCellState == 8)
                iResult = TESObjectCELL_ForEachReference_lambda_e6d372fb(pSky, arFunc);
        }
    }
    return iResult;
}
}   // namespace ns_TES_ForEachLoadedCell_ForEachReferenceFunc_lambda_e6d372fb

// @f4 0x140226b60
namespace ns_TES_ForEachLoadedCell_lambda_1b331e43 {
namespace BSContainer {
    enum ForEachResult { Stop, Continue };
}
using BSContainer::ForEachResult;

class TESWorldSpace;
class BGSLocalizedString {
    const char* pData;
};

class TESFullName {
public:
    virtual ~TESFullName();
    BGSLocalizedString cFullName;
};

template <class T>
struct BSTSmartPointer { T* pPtr; };
template <class T>
struct NiPointer { T* m_pObject; };
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {};

template <class T> struct BSTScatterTableTraits {};
template <class T> struct BSTScatterTableDefaultHashPolicy {};
template <class T> struct BSTScatterTableHeapAllocator {};
template <class T> struct BSTHashMapTraits {};
template <class T> struct BSTScatterTableEntry;

template <class T>
struct BSTScatterTableKernel : BSTScatterTableTraits<T>, BSTScatterTableDefaultHashPolicy<T> {
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    BSTScatterTableEntry<T>* pTerminator;
};

template <class T>
struct BSTScatterTableBase : BSTScatterTableKernel<T> {
    BSTScatterTableHeapAllocator<T> allocator;
    BSTScatterTableEntry<T>* pTable;
};

template <class T>
struct BSTSet : BSTHashMapTraits<T>, BSTScatterTableBase<T> {};

class ExtraDataList;
class TESObjectLAND;
class NavMeshArray;
class TESObjectREFR;
namespace BGSWaterCollisionManager { class AutoWater; class BGSWaterUpdateI; }

class TESObjectCELL : public TESForm, public TESFullName {
public:
    TESWorldSpace* GetWorldSpace() const
    {
        return (sCellFlags & 1) ? 0 : pWorldSpace;
    }

    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;
    bool bAutoWaterLoaded;
    bool bCellDetached;
    BSTSmartPointer<ExtraDataList> spExtraList;
    void* pCellData;
    TESObjectLAND* pCellLand;
    float fWaterHeight;
    NavMeshArray* pNavMeshes;
    BSTArray<NiPointer<TESObjectREFR> > ReferencesA;
    BSTSmartPointer<BGSWaterCollisionManager::AutoWater> spAutoWater;
    BSTSet<BSTSmartPointer<BGSWaterCollisionManager::BGSWaterUpdateI> > WaterSet;
    BSSpinLock kSpinLock;
    TESWorldSpace* pWorldSpace;
};

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};
namespace BSResource { namespace Archive2 { struct StreamOpenedEvent; } }
struct PositionPlayerEvent;
class GridDistantArray;
class GridCellArray;
class NiNode;
class NiDirectionalLight;
class NiFogProperty;

class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>,
            public BSTEventSink<PositionPlayerEvent> {
public:
    TESObjectCELL* GetSkyCell() const;
    template <class Func>
    ForEachResult ForEachLoadedCell(const Func& arFunc, TESObjectCELL* apStartCell) const;

    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    NiNode* pObjLODWaterRoot;
    NiDirectionalLight* pObjLight;
    NiFogProperty* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;
};
extern TES* tes_2;

// Capture names are inferred from the world-space comparison and reference traversal.
struct lambda_3f2169ccefc70eb09a2669d4a0b9edc6;
ForEachResult TESObjectCELL_ForEachReference_lambda_3f2169cc(TESObjectCELL*, const lambda_3f2169ccefc70eb09a2669d4a0b9edc6&);
struct lambda_1b331e4343800d0e4e1fa335c350a4a7 {
    TESObjectCELL* const& rpCell;
    const lambda_3f2169ccefc70eb09a2669d4a0b9edc6& rVisitReferences;

    ForEachResult operator()(TESObjectCELL* pCell) const
    {
        if (pCell->GetWorldSpace() == rpCell->GetWorldSpace())
            TESObjectCELL_ForEachReference_lambda_3f2169cc(pCell, rVisitReferences);
        return BSContainer::Continue;
    }
};

ForEachResult GridCellArray_ForEachAttachedCell_lambda_1b331e43(GridCellArray*, const lambda_1b331e4343800d0e4e1fa335c350a4a7&, TESObjectCELL*);

// Out-of-line copy of lambda_1b331e4343800d0e4e1fa335c350a4a7::operator().
ForEachResult lambda_1b331e43_operator_call(const lambda_1b331e4343800d0e4e1fa335c350a4a7&, TESObjectCELL*);

// src: PC_PDB_2019 0x140226b60
template <>
ForEachResult TES::ForEachLoadedCell<lambda_1b331e4343800d0e4e1fa335c350a4a7>(const lambda_1b331e4343800d0e4e1fa335c350a4a7& arFunc, TESObjectCELL* apStartCell) const
{
    ForEachResult result;
    TESObjectCELL* pCell = tes_2->pInteriorCell;
    if (pCell) {
        result = arFunc(pCell);
    } else {
        result = GridCellArray_ForEachAttachedCell_lambda_1b331e43(pGridCellA, arFunc, apStartCell);
        if (result == BSContainer::Continue) {
            TESObjectCELL* pSkyCell = GetSkyCell();
            if (pSkyCell && pSkyCell->cCellState == 8)
                result = lambda_1b331e43_operator_call(arFunc, pSkyCell);
        }
    }
    return result;
}
}   // namespace ns_TES_ForEachLoadedCell_lambda_1b331e43

// @f4 0x140226c20
namespace ns_TES_ForEachLoadedCell_lambda_d67039b4 {
struct GridDistantArray;
struct NiNode;
struct NiDirectionalLight;
struct NiFogProperty;
class LambdaD67039b4 { public: void* pArg; };
typedef LambdaD67039b4 LoadedRefFunc;
namespace BSContainer { enum ForEachResult { kStop, kContinue }; }
using BSContainer::ForEachResult;
class TESObjectCELL;
class GridCellArray {
public:
    ForEachResult ForEachAttachedCell(LoadedRefFunc const& arFunc);
};

struct TESFullName {
    virtual ~TESFullName();
    const char* cFullName;
};

class TESObjectCELL : public TESForm, public TESFullName {
public:
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;
    void ForEachReference(void* apArg);
};

namespace BSResource { namespace Archive2 { class StreamOpenedEvent; } }
class PositionPlayerEvent;
template<class Event> class BSTEventSink { public: virtual ~BSTEventSink(); };

class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>, public BSTEventSink<PositionPlayerEvent> {
public:
    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    NiNode* pObjLODWaterRoot;
    NiDirectionalLight* pObjLight;
    NiFogProperty* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;

    TESObjectCELL* GetSkyCell() const;
    template<class F> ForEachResult ForEachLoadedCell(const F& arFunc, TESObjectCELL* apStartCell) const;
};

extern TES* tes_2;

static __forceinline ForEachResult VisitCell(TESObjectCELL* apCell, LoadedRefFunc const& arFunc)
{
    apCell->ForEachReference(arFunc.pArg);
    return BSContainer::kContinue;
}

// src: PC_PDB_2019 0x140226c20
template<> ForEachResult TES::ForEachLoadedCell(const LoadedRefFunc& arFunc, TESObjectCELL* apStartCell) const
{
    ForEachResult result;
    if (TESObjectCELL* interior = tes_2->pInteriorCell) {
        result = VisitCell(interior, arFunc);
    } else {
        ForEachResult r = pGridCellA->ForEachAttachedCell(arFunc);
        result = r;
        if (r == BSContainer::kContinue) {
            TESObjectCELL* sky = GetSkyCell();
            if (sky && sky->cCellState == 8) {
                VisitCell(sky, arFunc);
                result = r;
            }
        }
    }
    return result;
}
}   // namespace ns_TES_ForEachLoadedCell_lambda_d67039b4

// @f4 0x140226cb0
namespace ns_TES_ForEachLoadedReference_lambda_0d86108d {
struct GridDistantArray;
struct NiNode;
struct NiDirectionalLight;
struct NiFogProperty;
class Lambda0d86108d;
typedef Lambda0d86108d LoadedRefFunc;
namespace BSContainer { enum ForEachResult { kStop, kContinue }; }
using BSContainer::ForEachResult;
template<class F> struct ForEachReferenceFunc {
    const F& arFunc;
    ForEachReferenceFunc(const F& f) : arFunc(f) {}
};
class TESObjectCELL;
class GridCellArray {
public:
    ForEachResult GridCellArray_ForEachAttachedCell_ForEachReferenceFunc_lambda_0d86108d(const ForEachReferenceFunc<LoadedRefFunc>& func);
};

struct TESFullName {
    virtual ~TESFullName();
    const char* cFullName;
};

class TESObjectCELL : public TESForm, public TESFullName {
public:
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;
    ForEachResult TESObjectCELL_ForEachReference_lambda_0d86108d(const Lambda0d86108d& func);
};

namespace BSResource { namespace Archive2 { class StreamOpenedEvent; } }
class PositionPlayerEvent;
template<class Event> class BSTEventSink { public: virtual ~BSTEventSink(); };

class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>, public BSTEventSink<PositionPlayerEvent> {
public:
    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    NiNode* pObjLODWaterRoot;
    NiDirectionalLight* pObjLight;
    NiFogProperty* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;

    TESObjectCELL* GetSkyCell() const;
    template<class F> ForEachResult ForEachLoadedReference(const F& arFunc, TESObjectCELL* apStartCell) const;
};

extern TES* tes_2;

// src: PC_PDB_2019 0x140226cb0
template<> ForEachResult TES::ForEachLoadedReference(const LoadedRefFunc& arFunc, TESObjectCELL* apStartCell) const
{
    ForEachResult result;
    TESObjectCELL* interior = tes_2->pInteriorCell;
    {
        ForEachReferenceFunc<LoadedRefFunc> func(arFunc);
        if (interior)
            goto visitInterior;
        result = pGridCellA->GridCellArray_ForEachAttachedCell_ForEachReferenceFunc_lambda_0d86108d(func);
    }
    if (result == BSContainer::kContinue) {
        TESObjectCELL* sky = GetSkyCell();
        if (sky && sky->cCellState == 8)
            result = sky->TESObjectCELL_ForEachReference_lambda_0d86108d(arFunc);
    }
    goto done;

visitInterior:
    result = interior->TESObjectCELL_ForEachReference_lambda_0d86108d(arFunc);
done:
    return result;
}
}   // namespace ns_TES_ForEachLoadedReference_lambda_0d86108d

// @f4 0x140226d40
namespace ns_TES_ForEachLoadedReference_lambda_e6d372fb {
struct GridDistantArray;
struct NiNode;
struct NiDirectionalLight;
struct NiFogProperty;
class lambda_3f2169ccefc70eb09a2669d4a0b9edc6 {};
class lambda_e6d372fb0353050c23c27b164e4f5965 : public lambda_3f2169ccefc70eb09a2669d4a0b9edc6 {};
typedef lambda_e6d372fb0353050c23c27b164e4f5965 LoadedRefFunc;
namespace BSContainer { enum ForEachResult { kStop, kContinue }; }
using BSContainer::ForEachResult;
template<class F> struct ForEachReferenceFunc {
    const F& arFunc;
    ForEachReferenceFunc(const F& f) : arFunc(f) {}
};
class TESObjectCELL;
class GridCellArray {
public:
    ForEachResult GridCellArray_ForEachAttachedCell_ForEachReferenceFunc_lambda_e6d372fb(const ForEachReferenceFunc<LoadedRefFunc>& func);
};

struct TESFullName {
    virtual ~TESFullName();
    const char* cFullName;
};

class TESObjectCELL : public TESForm, public TESFullName {
public:
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;
    ForEachResult TESObjectCELL_ForEachReference_lambda_e6d372fb(const lambda_3f2169ccefc70eb09a2669d4a0b9edc6& func);
};

namespace BSResource { namespace Archive2 { class StreamOpenedEvent; } }
class PositionPlayerEvent;
template<class Event> class BSTEventSink { public: virtual ~BSTEventSink(); };

class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>, public BSTEventSink<PositionPlayerEvent> {
public:
    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    NiNode* pObjLODWaterRoot;
    NiDirectionalLight* pObjLight;
    NiFogProperty* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;

    TESObjectCELL* GetSkyCell() const;
    template<class F> ForEachResult ForEachLoadedReference(const F& arFunc, TESObjectCELL* apStartCell) const;
};

extern TES* tes_2;

// src: PC_PDB_2019 0x140226d40
template<> ForEachResult TES::ForEachLoadedReference(const LoadedRefFunc& arFunc, TESObjectCELL* apStartCell) const
{
    ForEachResult result;
    TESObjectCELL* interior = tes_2->pInteriorCell;
    {
        ForEachReferenceFunc<LoadedRefFunc> func(arFunc);
        if (interior)
            goto visitInterior;
        result = pGridCellA->GridCellArray_ForEachAttachedCell_ForEachReferenceFunc_lambda_e6d372fb(func);
    }
    if (result == BSContainer::kContinue) {
        TESObjectCELL* sky = GetSkyCell();
        if (sky && sky->cCellState == 8)
            result = sky->TESObjectCELL_ForEachReference_lambda_e6d372fb(arFunc);
    }
    goto done;

visitInterior:
    result = interior->TESObjectCELL_ForEachReference_lambda_e6d372fb(arFunc);
done:
    return result;
}
}   // namespace ns_TES_ForEachLoadedReference_lambda_e6d372fb

// @f4 0x140226dd0
namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_1e44b046 {
// Second argument points at an 8-byte value the callee reads.
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_b40b585f(void* owner, void* value);

void BGSObjectInstanceExtra_ForEachMod_lambda_1e44b046(void* owner, void* value)
{
    void* saved = value;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_b40b585f(owner, &saved);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_1e44b046

// @f4 0x140226df0
namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_b40b585f {
extern "C" void* BGSObjectInstanceExtra_GetModFromID(uint32_t value);
extern "C" void* BGSConstructibleObject_FindRecipe(void* object);
extern "C" void lambda_b620b0be_operator_call(void* target, void* object);

struct SubBlock {
    void* base;
    uint32_t offset;
};

struct OwnerBlock {
    uint64_t reserved0;
    uint64_t reserved8;
    uint64_t reserved10;
    SubBlock* sub;
};

// Walks a packed table of records, resolves each id and notifies a listener.
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_b40b585f(OwnerBlock* owner, void** out)
{
    SubBlock* sub = owner->sub;
    if (!sub)
        return;

    void* base = sub->base;
    uint32_t index = 0;
    uint32_t sum;
    uint32_t passes;
    uint32_t count;
    uint8_t* items;

    if (!base)
        goto empty;
    uint8_t* cursor = (uint8_t*)base + sub->offset;
    if (!cursor)
        goto empty;

    sum = index;
    passes = index;
parse_loop:
    {
        uint8_t tag = cursor[3];
        if (tag == 0)
            goto parse_zero;
        if (tag == 0xff)
            goto empty;
        uint32_t word = *(uint32_t*)cursor;
        ++passes;
        cursor += 4;
        sum += word & 0xffffff;
        if (passes < 1)
            goto parse_loop;
    }

empty:
    items = (uint8_t*)index;
    count = index;

loop_check:
    {
        uint8_t* entry = items;
        for (; index < count; ++index, entry += 8) {
            uint32_t value = *(uint32_t*)entry;
            void* resolved = BGSObjectInstanceExtra_GetModFromID(value);
            if (!resolved)
                goto next_item;
            void** node = (void**)*out;
            if (entry[6] != 0)
                goto next_item;
            if (*(uint8_t*)node[0] != 0) {
                uint8_t bit = (uint8_t)(*(uint32_t*)((uint8_t*)resolved + 0x10) >> 7);
                if ((bit & 1) != 0)
                    goto next_item;
            }
            void* sink = node[1];
            void* next = BGSConstructibleObject_FindRecipe(resolved);
            if (!next)
                goto next_item;
            uint8_t bit2 = (uint8_t)(*(uint32_t*)((uint8_t*)next + 0x10) >> 5);
            if ((bit2 & 1) != 0)
                goto next_item;
            lambda_b620b0be_operator_call(*(void**)sink, next);
        next_item:
            ;
        }
    }
    return;

parse_zero:
    {
        uint32_t packed = *(uint32_t*)cursor;
        uint32_t shifted = packed >> 3;
        items = (uint8_t*)((uintptr_t)sum + (uintptr_t)base);
        count = shifted & 0x1fffff;
        goto loop_check;
    }
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_b40b585f

// @f4 0x140226f00
namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_4f1c626a {
// addr: 0x140226f00
// src: reasoned from PC_PDB_2019 0x140226f00
// BGSTypedFormValuePair::ForEachPair with a forwarding closure

class TESForm;

template <class T1, class T2>
struct BSTTuple;

template <class T>
class BSScrapArray;

namespace Workshop
{
    template <class T>
    void AggregateItemAndCount(BSScrapArray<BSTTuple<T*, uint32_t>>& items, T* form, uint32_t count);
}

struct Form
{
    uint8_t unk_00[0x1a];
    uint8_t formType;
};

struct Pair
{
    TESForm* form;
    uint32_t value;
};

struct Pairs
{
    Pair* data;
    uint32_t capacity;
    uint32_t pad_0c;
    uint32_t size;
};

struct Captures
{
    BSScrapArray<BSTTuple<TESForm*, uint32_t>>* items;
    uint32_t* count;
};

struct Func
{
    Captures* captures;
};

void BGSTypedFormValuePair_ForEachPair_lambda_4f1c626a(Func& arFunc, const Pairs* apPairs)
{
    if (apPairs)
    {
        Pair* it = apPairs->size == 0 ? 0 : apPairs->data;
        Pair* last = apPairs->size == 0 ? 0 : apPairs->data + apPairs->size;
        for (; it != last; ++it)
        {
            TESForm* form = it->form;
            uint32_t value = it->value;
            if (reinterpret_cast<Form*>(form)->formType == 8)
            {
                uint32_t count = *arFunc.captures->count;
                Workshop::AggregateItemAndCount(*arFunc.captures->items, form, count > value ? count : value);
            }
        }
    }
}
}   // namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_4f1c626a

// @f4 0x140226fc0
namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_6ce5cb09 {
// Offers each pair of the given list to this object in order, until one is refused.


class Object;

struct Pair
{
    Object* object;
    uint32_t value;
};

// A BSTArray of pairs; a private stand-in until include/ has the BSTArray template.
struct PairArray
{
    bool empty() const { return items.size == 0; }
    Pair* begin() const { return empty() ? 0 : static_cast<Pair*>(allocator.data); }
    Pair* end() const { return empty() ? 0 : static_cast<Pair*>(allocator.data) + items.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase items;
};

class Receiver
{
public:
    uint32_t lambda_6ce5cb09_operator_call(Object* object, uint32_t value);  // takes one pair; 0 refuses it
    void BGSTypedFormValuePair_ForEachPair_lambda_6ce5cb09(const PairArray* pairs);
};

void Receiver::BGSTypedFormValuePair_ForEachPair_lambda_6ce5cb09(const PairArray* pairs)
{
    if (pairs)
    {
        for (const Pair& pair : *pairs)
        {
            if (!lambda_6ce5cb09_operator_call(pair.object, pair.value))
                break;
        }
    }
}
}   // namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_6ce5cb09

// @f4 0x140227030
namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_0c7c8bb8 {
struct TESForm;

struct ItemCount {
    TESForm* item;
    uint32_t count;
};

struct ItemCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    ItemCount* begin() const
    {
        ItemCount* first = 0;
        if (size)
            first = static_cast<ItemCount*>(data);
        return first;
    }
    ItemCount* end() const
    {
        ItemCount* last = 0;
        if (size)
            last = static_cast<ItemCount*>(data) + size;
        return last;
    }
};

struct ItemAdder {
    void* unk00;

    int lambda_0c7c8bb8_operator_call(TESForm* item, uint32_t count);
    void BGSTypedFormValuePair_ForEachPair_lambda_0c7c8bb8(const ItemCountArray* items);
};

// Passes every item/count pair of the list on, stopping at the first one that fails.
void ItemAdder::BGSTypedFormValuePair_ForEachPair_lambda_0c7c8bb8(const ItemCountArray* items)
{
    if (items) {
        for (const ItemCount& entry : *items) {
            if (!lambda_0c7c8bb8_operator_call(entry.item, entry.count))
                break;
        }
    }
}
}   // namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_0c7c8bb8

// @f4 0x1402270a0
namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_c8d4f21b {
struct Target;
struct Entry {
    void* key;
    int32_t value;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

struct Source {
    EntryArray entries;
};

uint32_t lambda_c8d4f21b_operator_call(Target* target, void* key, int32_t value);

// Passes each entry of the source to the target until one is refused.
void BGSTypedFormValuePair_ForEachPair_lambda_c8d4f21b(Target* target, Source* source)
{
    if (source) {
        for (Entry& entry : source->entries) {
            if (!lambda_c8d4f21b_operator_call(target, entry.key, entry.value))
                break;
        }
    }
}
}   // namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_c8d4f21b

// @f4 0x140227110
namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_ecc49ca6 {
class TESForm;

template <class T> class BSScrapArray;
template <class T1, class T2>
struct BSTTuple
{
    T1 first;    // 0x00
    T2 second;   // 0x08
};

namespace Workshop
{
    template <class T>
    void AggregateItemAndCount(BSScrapArray<BSTTuple<T*, unsigned int>>& arArray, T* pItem, unsigned int uiCount);
}

typedef BSTTuple<TESForm*, unsigned int> SharedValPair;

struct PairArray
{
    void* data;              // 0x00
    unsigned int capacity;   // 0x08
    char m_pad00c[4];
    unsigned int size;       // 0x10
};

struct Lambda
{
    BSScrapArray<BSTTuple<TESForm*, unsigned int>>* m_pArray;   // 0x00
};

struct PairRange
{
    SharedValPair* m_pBegin;   // 0x00
    SharedValPair* m_pEnd;     // 0x08
};

inline PairRange GetPairRange(PairArray const* apPairs)
{
    PairRange kRange;
    kRange.m_pEnd = NULL;
    kRange.m_pBegin = NULL;
    if (apPairs->size != 0)
    {
        kRange.m_pBegin = (SharedValPair*)apPairs->data;
        kRange.m_pEnd = kRange.m_pBegin + apPairs->size;
    }
    return kRange;
}

// src: PC_PDB_2019 0x140227110
extern "C" void BGSTypedFormValuePair_ForEachPair_lambda_ecc49ca6(Lambda const& arFunc, PairArray const* apPairs)
{
    if (apPairs == NULL)
        return;

    const PairRange kRange = GetPairRange(apPairs);
    for (SharedValPair* pPair = kRange.m_pBegin; pPair != kRange.m_pEnd; ++pPair)
        Workshop::AggregateItemAndCount<TESForm>(*arFunc.m_pArray, pPair->first, pPair->second);
}
}   // namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_ecc49ca6

// @f4 0x140227180
namespace ns_Workshop_ExtraData_ForEachPowerGrid_lambda_189f0dc7 {
struct ArrayElement;
struct Visitor;

int lambda_189f0dc7_operator_call(Visitor* a_visitor, ArrayElement* a_element);

// An array of pointers: the heap block (data, capacity) and the count. begin() and end() are null when it is empty.
struct PointerArray
{
	BSTArrayHeapAllocator m_block;   // 00
	uint32_t m_size;                 // 10

	ArrayElement** begin() { if (!m_size) return 0; return static_cast<ArrayElement**>(m_block.data); }
	ArrayElement** end() { if (!m_size) return 0; return static_cast<ArrayElement**>(m_block.data) + m_size; }
};

struct ArrayOwner
{
	void* m_unk00;
	void* m_unk08;
	void* m_unk10;
	void* m_unk18;
	PointerArray m_elements;   // 20

	void Workshop_ExtraData_ForEachPowerGrid_lambda_189f0dc7(Visitor* a_visitor);
};

// Offers every element to the visitor (lambda_189f0dc7_operator_call) in order, stopping at the first one it declines.
void ArrayOwner::Workshop_ExtraData_ForEachPowerGrid_lambda_189f0dc7(Visitor* a_visitor)
{
	ArrayElement** it = m_elements.begin();
	ArrayElement** last = m_elements.end();
	for (; it != last; ++it)
	{
		if (!lambda_189f0dc7_operator_call(a_visitor, *it))
			break;
	}
}
}   // namespace ns_Workshop_ExtraData_ForEachPowerGrid_lambda_189f0dc7

// @f4 0x1402271e0
namespace ns_Workshop_ExtraData_ForEachPowerGrid_lambda_94b78796 {
struct PowerGrid;
struct GridExporter;
int lambda_94b78796_operator_call(GridExporter* exporter, PowerGrid* grid);

struct PowerGridCollection
{
    uint8_t collectionState[0x20];
    PowerGrid** entries;
    uint64_t capacity;
    uint32_t count;

    PowerGrid** Iterator(uint32_t index) const
    {
        PowerGrid** iterator = 0;
        if (count)
            iterator = entries + index;
        return iterator;
    }

    void Workshop_ExtraData_ForEachPowerGrid_lambda_94b78796(GridExporter* exporter) const;
};

void PowerGridCollection::Workshop_ExtraData_ForEachPowerGrid_lambda_94b78796(GridExporter* exporter) const
{
    PowerGrid** current = Iterator(0);
    PowerGrid** end = Iterator(count);
    for (; current != end; ++current)
    {
        if (!lambda_94b78796_operator_call(exporter, *current))
            break;
    }
}
}   // namespace ns_Workshop_ExtraData_ForEachPowerGrid_lambda_94b78796

// @f4 0x140227240
namespace ns_Workshop_ExtraData_ForEachPowerGrid_lambda_9dd53f43 {
struct ArrayElement;
struct Visitor;

int lambda_9dd53f43_operator_call(Visitor* a_visitor, ArrayElement* a_element);

// An array of pointers: the heap block (data, capacity) and the count. begin() and end() are null when it is empty.
struct PointerArray
{
	BSTArrayHeapAllocator m_block;   // 00
	uint32_t m_size;                 // 10

	ArrayElement** begin() { if (!m_size) return 0; return static_cast<ArrayElement**>(m_block.data); }
	ArrayElement** end() { if (!m_size) return 0; return static_cast<ArrayElement**>(m_block.data) + m_size; }
};

struct ArrayOwner
{
	void* m_unk00;
	void* m_unk08;
	void* m_unk10;
	void* m_unk18;
	PointerArray m_elements;   // 20

	void Workshop_ExtraData_ForEachPowerGrid_lambda_9dd53f43(Visitor* a_visitor);
};

// Offers every element to the visitor (lambda_9dd53f43_operator_call) in order, stopping at the first one it declines.
void ArrayOwner::Workshop_ExtraData_ForEachPowerGrid_lambda_9dd53f43(Visitor* a_visitor)
{
	ArrayElement** it = m_elements.begin();
	ArrayElement** last = m_elements.end();
	for (; it != last; ++it)
	{
		if (!lambda_9dd53f43_operator_call(a_visitor, *it))
			break;
	}
}
}   // namespace ns_Workshop_ExtraData_ForEachPowerGrid_lambda_9dd53f43

// @f4 0x140227300
namespace ns_Workshop_ExtraData_ForEachPowerGrid_lambda_de8d0b38 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

};

class TESObjectREFR;

// src: PC_PDB_2019 (TESForm::GetFormByNumericID)
class TESForm
{
public:
    static TESForm* GetFormByNumericID(unsigned int auiFormID);
};

struct BSTObjectArenaScrapAlloc;

// src: PC_PDB_2019 (BSTBTreePolicy)
template <class Key, class Value, class Entry, class Allocator, int NODE_SIZE, int FLAGS>
class BSTBTreePolicy
{
public:
    bool SetAtImpl(const Key& arKey, const Value& arValue);
};

// A set of values in a scrap-heap B-tree.  src: PC_PDB_2019 (BSTScrapSet)
template <class T>
class BSTScrapSet
{
public:
    struct Entry;

    bool Insert(const T& arValue) { return kTree.SetAtImpl(arValue, arValue); }

    BSTBTreePolicy<T, T, Entry, BSTObjectArenaScrapAlloc, 128, 0> kTree;
};

// src: PC_PDB_2019 (PowerUtils::PowerGrid: the form IDs of its references at 0x50)
namespace PowerUtils
{
    class PowerGrid
    {
    public:
        char cData[0x50];
        BSTArray<unsigned int> kRefIDs;
    };
}

namespace Workshop
{
    // src: PC_PDB_2019 (Workshop::ExtraData, 88 bytes)
    class ExtraData
    {
    public:
        template <class F>
        void ForEachPowerGrid(const F&& arVisitor);

        char cBSExtraData[0x18];
        PowerUtils::PowerGrid* pCurrentPowerGrid;
        BSTArray<PowerUtils::PowerGrid*> PowerGridA;
    };
}

// The lambda in Workshop.cpp that gathers the references of a power grid.
class lambda_de8d0b3865768fee91b4c3947348a755
{
public:
    void operator()(const PowerUtils::PowerGrid& arGrid) const
    {
        BSTScrapSet<TESObjectREFR*>& rkSet = rkRefs;
        for (BSTArray<unsigned int>::const_iterator it = arGrid.kRefIDs.begin(), itEnd = arGrid.kRefIDs.end(); it != itEnd; ++it)
        {
            TESObjectREFR* pRef = reinterpret_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(*it));
            if (pRef)
                rkSet.Insert(pRef);
        }
    }

    BSTScrapSet<TESObjectREFR*>& rkRefs;
};

// Calls the visitor for each power grid of the workshop.
// src: PC_PDB_2019 0x140227300
template <class F>
void Workshop::ExtraData::ForEachPowerGrid(const F&& arVisitor)
{
    for (BSTArray<PowerUtils::PowerGrid*>::const_iterator it = PowerGridA.begin(), itEnd = PowerGridA.end(); it != itEnd; ++it)
    {
        if (*it)
            arVisitor(**it);
    }
}

template void Workshop::ExtraData::ForEachPowerGrid<lambda_de8d0b3865768fee91b4c3947348a755>(const lambda_de8d0b3865768fee91b4c3947348a755&& arVisitor);
}   // namespace ns_Workshop_ExtraData_ForEachPowerGrid_lambda_de8d0b38

// @f4 0x1402273d0
namespace ns_Workshop_ExtraData_ForEachPowerGrid_lambda_fe03292a {
class Visitor;

extern "C" void PowerUtils_PowerGrid_GatherAndCachePowered(void* element, Visitor* visitor);

class ObjectArray
{
public:
    void Workshop_ExtraData_ForEachPowerGrid_lambda_fe03292a(Visitor* const& visitor);

    uint8_t unknown000[0x20];
    void** items;
    uint8_t unknown028[0x8];
    uint32_t count;
};

void ObjectArray::Workshop_ExtraData_ForEachPowerGrid_lambda_fe03292a(Visitor* const& visitor)
{
    void** current = count == 0 ? 0 : items;
    void** end = count == 0 ? 0 : items + count;
    for (; current != end; ++current)
    {
        void* item = *current;
        if (item)
            PowerUtils_PowerGrid_GatherAndCachePowered(item, visitor);
    }
}
}   // namespace ns_Workshop_ExtraData_ForEachPowerGrid_lambda_fe03292a

// @f4 0x140227430
namespace ns_ExtraDataList_ForEachPowerLink_SplineUtils_FindOtherEndpointFunc {
// addr: 0x140227430
// src: public symbol name, PC_PDB_2019 0x140227430
// ExtraDataList::ForEachPowerLink<SplineUtils::FindOtherEndpointFunc>(arFunc)

class BSReadWriteLock;
class BSExtraData;
class BaseExtraList;
class TESForm;
struct Handle;

extern uint32_t BSUntypedPointerHandle_21_5_hNull;

extern void BSReadWriteLock_LockForRead(BSReadWriteLock* self);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock* self);
extern BSExtraData* BaseExtraList_GetExtraData(const BaseExtraList* self, uint8_t type) throw();
extern TESForm* TESForm_GetFormByNumericID(uint32_t formId);

struct Handle {
    Handle() : m_value(BSUntypedPointerHandle_21_5_hNull) {}
    Handle(const Handle& o) : m_value(o.m_value) {}
    uint32_t m_value;
};

struct RefHandle : Handle {
};

class TESForm {
public:
    RefHandle TESObjectREFR_GetHandle();
};

class BSReadWriteLock {
public:
    uint32_t m_lock;
    uint32_t m_readerCount;
    uint32_t m_writerThreadId;
};

class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock* l) : lock(l) { BSReadWriteLock_LockForRead(lock); }
    ~BSAutoReadLock() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    BSReadWriteLock* lock;
};

class BaseExtraList {
public:
    uint8_t pad[0x18];
};

struct PowerLink {
    uint32_t formId;
    uint32_t linkType;
};

class ExtraPowerLinks {
public:
    uint8_t pad00[0x18];
    PowerLink* data;
    uint8_t pad20[0x8];
    uint32_t size;

    PowerLink* range(PowerLink*& e)
    {
        uint32_t n = size;
        PowerLink* b = 0;
        if (n) b = data;
        e = 0;
        if (n) e = data + n;
        return b;
    }
};

struct FindOtherEndpointFunc_140227430 {
    uint32_t hRef;
    uint32_t hFoundRef;
    uint32_t FoundLinkType;

    bool operator()(Handle h, uint32_t linkType)
    {
        if (h.m_value != hRef) {
            hFoundRef = h.m_value;
            FoundLinkType = linkType;
        }
        return hFoundRef == BSUntypedPointerHandle_21_5_hNull;
    }
};

class ExtraDataList_140227430 {
public:
    void ExtraDataList_ForEachPowerLink_SplineUtils_FindOtherEndpointFunc(FindOtherEndpointFunc_140227430& arFunc);

    uint64_t refCount;
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

void ExtraDataList_140227430::ExtraDataList_ForEachPowerLink_SplineUtils_FindOtherEndpointFunc(FindOtherEndpointFunc_140227430& arFunc)
{
    ExtraPowerLinks* links;
    {
        BSAutoReadLock guard(&ExtraRWLock);
        links = (ExtraPowerLinks*)BaseExtraList_GetExtraData(&ExtraData, 0xd0);
    }
    if (links) {
        PowerLink* e;
        PowerLink* it = links->range(e);
        for (; it != e; ++it) {
            TESForm* form = TESForm_GetFormByNumericID(it->formId);
            if (!arFunc(form ? form->TESObjectREFR_GetHandle() : Handle(), it->linkType))
                break;
        }
    }
}
}   // namespace ns_ExtraDataList_ForEachPowerLink_SplineUtils_FindOtherEndpointFunc

// @f4 0x140227500
namespace ns_ExtraDataList_ForEachPowerLink {
// A mod entry of the owner's mod list: the mod's form id and its count.
struct ModEntry {
    int formId;
    int count;
};

// The dynamic array of mod entries.  src: RTTI (class key of the array types)
struct ModEntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    ModEntry* begin();
    ModEntry* end();
};
inline ModEntry* ModEntryArray::begin() { if (!size) return 0; return static_cast<ModEntry*>(data); }
inline ModEntry* ModEntryArray::end() { if (!size) return 0; return static_cast<ModEntry*>(data) + size; }

// The per-type mod list held by the owner object.
struct ModEntryList {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    ModEntryArray entries;  // 0x18
};

// The map from type code to mod list on the owner.
struct TypeMap {
    void* root;
    void* unk08;
    uint64_t* typeFlags;
};

// The object that owns the type map and its lock.
struct OwnerObject {
    uint64_t unk00;
    TypeMap map;      // 0x08
    BSSpinLock lock;  // 0x20
};

void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);

// Holds the owner's lock for the lookup and releases it afterwards.
struct SpinLockHolder {
    explicit SpinLockHolder(BSSpinLock* l) : lock(l) { BSReadWriteLock_LockForRead(lock); }
    void Unlock() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    BSSpinLock* lock;
};

extern int BSUntypedPointerHandle_21_5_hNull;

void* BaseExtraList_GetExtraData(TypeMap* map, uint8_t type);
void* TESForm_GetFormByNumericID(int formId);
int* TESObjectREFR_GetHandle(void* form, int* out);
int SplineUtils_GatherDirectlyConnectedSplines_operator_call(void* out, int* value, int count);

// Adds the form id of every entry in the owner's mod list to the output.
void ExtraDataList_ForEachPowerLink(OwnerObject* owner, void* out)
{
    ModEntryList* list;
    {
        SpinLockHolder holder(&owner->lock);
        list = (ModEntryList*)BaseExtraList_GetExtraData(&owner->map, 0xd0);
        holder.Unlock();
    }
    if (!list)
        return;
    ModEntry* first = list->entries.begin();
    ModEntry* last = list->entries.end();
    for (ModEntry* it = first; it != last; ++it) {
        void* form = TESForm_GetFormByNumericID(it->formId);
        int tmp;
        int a;
        int b;
        int* p = form ? &(a = *TESObjectREFR_GetHandle(form, &tmp)) : &(b = BSUntypedPointerHandle_21_5_hNull);
        int value = *p;
        if (SplineUtils_GatherDirectlyConnectedSplines_operator_call(out, &value, it->count) != 1)
            break;
    }
}
}   // namespace ns_ExtraDataList_ForEachPowerLink

// @f4 0x1402275d0
namespace ns_ExtraDataList_ForEachPowerLink_Workshop_UpdateAllSplinesFunc {
struct ObjectReference;
struct ChangeVisitor;

struct ReadLock
{
    uint32_t owner;
    uint32_t readers;
};

void BSReadWriteLock_LockForRead(ReadLock* lock);
void BSReadWriteLock_UnlockRead(ReadLock* lock);

struct ReadAccess
{
    ReadLock* lock;

    explicit ReadAccess(ReadLock& source) : lock(&source) { BSReadWriteLock_LockForRead(lock); }
    void Release() { if (lock) BSReadWriteLock_UnlockRead(lock); }
};

struct ChangeEntry
{
    uint32_t formId;
    uint32_t changeFlags;
};

struct ChangeIterator
{
    ChangeEntry* entry;

    explicit ChangeIterator(ChangeEntry* position) : entry(position) {}
    bool operator!=(const ChangeIterator& other) const { return entry != other.entry; }
    void operator++() { ++entry; }
    ChangeEntry* operator->() const { return entry; }
};

struct ChangeList
{
    void* vtable;
    void* next;
    uint8_t type;
    uint32_t flags;
    ChangeEntry* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;

    ChangeIterator GetIterator(uint32_t index) const
    {
        ChangeIterator iterator(0);
        if (count)
            iterator.entry = entries + index;
        return iterator;
    }

    ChangeIterator Begin() const { return GetIterator(0); }
    ChangeIterator End() const { return GetIterator(count); }
};

struct ChangeListOwner
{
    void* vtable;
    struct ExtraList
    {
        void* firstEntry;
        void* presenceBits;
        uint64_t mutationState;
    } extra;
    ReadLock lock;
};

struct ReferenceHandle
{
    uint32_t value;
};

extern const ReferenceHandle BSUntypedPointerHandle_21_5_hNull;

ChangeList* BaseExtraList_GetExtraData(ChangeListOwner::ExtraList* extra, uint8_t type);
ObjectReference* TESForm_GetFormByNumericID(uint32_t formId);
ReferenceHandle* TESObjectREFR_GetHandle(ObjectReference* object, ReferenceHandle* handle);
int Workshop_UpdateAllSplinesFunc_operator_call(ChangeVisitor* visitor, ReferenceHandle* handle, uint32_t flags);

void ExtraDataList_ForEachPowerLink_Workshop_UpdateAllSplinesFunc(ChangeListOwner* owner, ChangeVisitor* visitor)
{
    ReadAccess access(owner->lock);
    ChangeList* list = BaseExtraList_GetExtraData(&owner->extra, 0xd0);
    access.Release();

    if (list)
    {
        ChangeIterator entry = list->Begin();
        ChangeIterator end = list->End();
        for (; entry != end; ++entry)
        {
            ReferenceHandle temporary;
            ObjectReference* object = TESForm_GetFormByNumericID(entry->formId);
            const ReferenceHandle& resolved = object
                ? *TESObjectREFR_GetHandle(object, &temporary)
                : ReferenceHandle(BSUntypedPointerHandle_21_5_hNull);
            ReferenceHandle handle = resolved;
            if (Workshop_UpdateAllSplinesFunc_operator_call(visitor, &handle, entry->changeFlags) != 1)
                break;
        }
    }
}
}   // namespace ns_ExtraDataList_ForEachPowerLink_Workshop_UpdateAllSplinesFunc

// @f4 0x140227990
namespace ns_ExtraDataList_ForEachPowerLink_lambda_8ba356db {
struct SpinLock
{
    uint32_t owner;
    uint32_t depth;
};

struct ExtraDataList
{
    void* first;
    void* presence;
    void* allocator;
};

struct ReferenceInventory
{
    void* methods;
    ExtraDataList extraData;
    SpinLock lock;
};

struct InventoryItem
{
    uint32_t formId;
    uint32_t count;
};

struct InventoryExtra
{
    uint8_t extraHeader[0x18];
    InventoryItem* items;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    InventoryItem* Iterator(uint32_t index) const
    {
        InventoryItem* iterator = 0;
        if (count)
            iterator = items + index;
        return iterator;
    }
};

struct InventoryVisitor;
struct Form;
struct FormHandle
{
    uint32_t value;

    FormHandle() {}
    explicit FormHandle(uint32_t id) : value(id) {}
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;
void BSReadWriteLock_LockForRead(SpinLock* lock);
void BSReadWriteLock_UnlockRead(SpinLock* lock);
InventoryExtra* BaseExtraList_GetExtraData(ExtraDataList* list, uint8_t type);
Form* TESForm_GetFormByNumericID(uint32_t formId);
const FormHandle* TESObjectREFR_GetHandle(Form* form, FormHandle* output);
uint32_t lambda_8ba356db_operator_call(InventoryVisitor* visitor, const FormHandle* form, uint32_t count);

struct ReadGuard
{
    SpinLock* lock;

    void Enter(SpinLock* target)
    {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }

    void Leave()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

void ExtraDataList_ForEachPowerLink_lambda_8ba356db(ReferenceInventory* inventory, InventoryVisitor* visitor)
{
    ReadGuard guard;
    guard.Enter(&inventory->lock);
    InventoryExtra* extra = BaseExtraList_GetExtraData(&inventory->extraData, 0xd0);
    guard.Leave();

    if (extra)
    {
        InventoryItem* item = extra->Iterator(0);
        InventoryItem* end = extra->Iterator(extra->count);
        for (; item != end; ++item)
        {
            Form* form = TESForm_GetFormByNumericID(item->formId);
            FormHandle resolved;
            const FormHandle& handle = form ? FormHandle(*TESObjectREFR_GetHandle(form, &resolved)) : FormHandle(BSUntypedPointerHandle_21_5_hNull);
            FormHandle argument(handle);
            if (lambda_8ba356db_operator_call(visitor, &argument, item->count) != 1)
                break;
        }
    }
}
}   // namespace ns_ExtraDataList_ForEachPowerLink_lambda_8ba356db

// @f4 0x140227b40
namespace ns_TESObjectCELL_ForEachReference_lambda_0d86108d {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (0 == count)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Visitor;
struct Item;

int lambda_0d86108d_operator_call(Visitor* visitor, Item* item) throw();

struct Container
{
    int TESObjectCELL_ForEachReference_lambda_0d86108d(Visitor* visitor) throw();

    char pad00[0x70];
    Item** items;     // 0x70
    char pad78[0x80 - 0x78];
    int count;                  // 0x80
    char pad84[0xc0 - 0x84];
    BSSpinLock lock;            // 0xc0
};

int Container::TESObjectCELL_ForEachReference_lambda_0d86108d(Visitor* visitor) throw()
{
    BSAutoLock guard(&lock);
    int result = 1;
    for (int i = count - 1; i >= 0; --i)
    {
        if (result != 1)
            break;
        Item* item = items[i];
        result = lambda_0d86108d_operator_call(visitor, item);
    }
    return result;
}
}   // namespace ns_TESObjectCELL_ForEachReference_lambda_0d86108d

// @f4 0x140227be0
namespace ns_TESObjectCELL_ForEachReference_lambda_1ffa9604 {
// The object holding the element list and the lock at +0xc0.  src: reasoned name
struct Object
{
    uint8_t pad000[0x70];
    void**  items;     // +0x70
    uint8_t pad078[8];
    int32_t count;     // +0x80
    uint8_t pad084[0x3c];
    BSSpinLock lock;   // +0xc0
};

// The filtered part of an element, at +0x50.  src: reasoned name
struct ElementFilter
{
    virtual void slot0();
    virtual bool slot1(void* owner, bool flag) throw();
};

// One element of the list.  src: reasoned name
struct Element
{
    uint8_t       pad000[0x50];
    ElementFilter filter;   // +0x50
};

// The argument carrying the target container.  src: reasoned name
struct Argument
{
    void* container;   // +0x00
};

// The global owner the filter is called with.  src: reasoned name
extern "C" void* Workshop_WorkshopKeyword_pForm;

extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint32_t unused) throw();
extern "C" void* BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_Workshop(void* container) throw();

// Releases one level of the recursive lock.  src: reasoned name
static __forceinline void Unlock(BSSpinLock* lock) throw()
{
    uint32_t oldCount = lock->lockCount;
    uint32_t newCount = oldCount - 1;
    if (newCount == 0)
    {
        lock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, newCount, oldCount);
    }
    else
    {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}

// Holds the spin lock for the duration of the call.  src: reasoned name
struct ScopedLock
{
    explicit ScopedLock(BSSpinLock* lock) throw() : m_pLock(lock) { BSSpinLock_Lock(lock, 0); }
    ~ScopedLock() throw()
    {
        if (m_pLock != NULL)
            Unlock(m_pLock);
    }
    BSSpinLock* m_pLock;
};

// Collects the elements whose filter accepts the global owner.  src: reasoned name
int32_t TESObjectCELL_ForEachReference_lambda_1ffa9604(Object* self, Argument* argument) throw()
{
    ScopedLock guard(&self->lock);

    for (int32_t i = self->count - 1; i >= 0; --i)
    {
        Element* element = (Element*)self->items[i];

        if (Workshop_WorkshopKeyword_pForm != NULL)
        {
            if (element->filter.slot1(Workshop_WorkshopKeyword_pForm, false))
            {
                void** slot = (void**)BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_Workshop(argument->container);
                if (slot != NULL)
                    *slot = element;
            }
        }
    }

    return 1;
}
}   // namespace ns_TESObjectCELL_ForEachReference_lambda_1ffa9604

// @f4 0x140227f40
namespace ns_BGSConstructibleObject_ForEachRequiredItem_lambda_ecc49ca6 {
class TESForm;

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class T>
class BSScrapArray;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(this->data);
        }
        return first;
    }

    T* end()
    {
        T* last = nullptr;
        if (size) {
            last = static_cast<T*>(this->data) + size;
        }
        return last;
    }
};

namespace Workshop
{
template <class T>
void AggregateItemAndCount(BSScrapArray<BSTTuple<T*, uint32_t> >& items, T* item, uint32_t count);
}

typedef BSTTuple<TESForm*, uint32_t> ComponentEntry;

class BGSConstructibleObject
{
public:
    char base[0x50];
    BSTArray<ComponentEntry, BSTArrayHeapAllocator>* requiredItems;
};

struct ComponentGatherer
{
    BSScrapArray<ComponentEntry>* items;
};

void BGSConstructibleObject_ForEachRequiredItem_lambda_ecc49ca6(BGSConstructibleObject* object, ComponentGatherer& gatherer)
{
    if (object->requiredItems) {
        for (ComponentEntry& entry : *object->requiredItems) {
            Workshop::AggregateItemAndCount(*gatherer.items, entry.first, entry.second);
        }
    }
}
}   // namespace ns_BGSConstructibleObject_ForEachRequiredItem_lambda_ecc49ca6

// @f4 0x140227fb0
namespace ns_BSTArray_ForEachReverse_lambda_2bee5597 {
// BSTArray_ForEachReverse_lambda_2bee5597: removes the referenced objects listed by the caller's slot array.
// src: reasoned name from the executable's control flow (slot list + refcounted entry table).

// A reference-counted object. The low half of refAndFlags is the count and the high half is a flag word.
struct F4RefObject {
    void* vtable;
    long refAndFlags;
};

// One 0x80-byte entry of the object table.
struct F4Entry {
    char reserved[0x50];
    F4RefObject* object;
    char tail[0x28];
};

struct F4Table {
    F4Entry* entries;
    int32_t count;
};

struct F4Holder {
    F4Table* table;
};

struct F4Remover {
    char reserved[8];
    int32_t* slots;
    char pad[8];
    int32_t count;
};

typedef void (*F4DestroyFn)(F4RefObject*);

int BSTArray_ForEachReverse_lambda_2bee5597(F4Remover* remover, F4Holder* holder)
{
    for (int32_t remaining = remover->count - 1; remaining >= 0; --remaining) {
        int32_t index = remover->slots[remaining];
        F4Table* table = holder->table;
        F4Entry* entries = table->entries;
        size_t byteOffset = (size_t)index * sizeof(F4Entry);

        F4RefObject* object = entries[index].object;
        if (object != nullptr && (uint16_t)(object->refAndFlags >> 16) != 0) {
            uint32_t oldValue, newValue;
            do {
                oldValue = (uint32_t)object->refAndFlags;
                newValue = (oldValue & 0xFFFF0000u) | ((oldValue - 1u) & 0xFFFFu);
            } while (_InterlockedCompareExchange(&object->refAndFlags,
                                                 (long)newValue, (long)oldValue) != (long)oldValue);
            if ((uint16_t)newValue == 0)
                ((F4DestroyFn)((void**)object->vtable)[3])(object);
        }

        entries[index].object = nullptr;
        --table->count;
        int32_t last = table->count;
        if (last != index) {
            uint64_t* src = (uint64_t*)&table->entries[last];
            uint64_t* dst = (uint64_t*)((char*)table->entries + byteOffset);
            for (uint32_t k = 0; k < 16; ++k)
                dst[k] = src[k];
        }
    }
    return 1;
}
}   // namespace ns_BSTArray_ForEachReverse_lambda_2bee5597

// @f4 0x140228490
namespace ns_BGSLocation_ForEachSpecialRef_lambda_420da21a {
namespace BSContainer {
    enum ForEachResult { kStop, kContinue };
}
using BSContainer::ForEachResult;
using BSContainer::kContinue;
using BSContainer::kStop;

class BGSLocationRefType;
class BGSKeyword;
class TESFaction;
class BGSMusicType;
class BGSEncounterZone;
struct UniqueNPCData;
struct OverrideData;

template<int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned iBits;
};
template<class T, class Handle>
class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

class TESObjectREFR : public TESForm {
public:
    RefHandle GetHandle();
};

struct UnloadedRefData {
    UnloadedRefData() : iRefID(0), iParentSpaceID(0), uiCellKey(0x7fff7fff) {}
    unsigned iRefID;
    unsigned iParentSpaceID;
    unsigned uiCellKey;
};
struct SpecialRefData {
    SpecialRefData() : pType(0) {}
    BGSLocationRefType* pType;
    UnloadedRefData RefData;
};

template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned index) const {
        return static_cast<const T*>(this->data)[index];
    }
};
template<class T, class U> struct BSTTuple;

class BSFixedStringCS {
public:
    BSStringPool::Entry* pData;
};
class BGSLocalizedString {
public:
    BSFixedStringCS StringData;
};
class TESFullName : public BaseFormComponent {
public:
    BGSLocalizedString strFullName;
};
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    BGSKeyword** pKeywordsA;
    unsigned uiNumKeywords;
};
class BGSLocation : public TESForm, public TESFullName, public BGSKeywordForm {
public:
    BGSLocation* pParentLoc;
    TESFaction* pUnreportedCrimeFaction;
    BGSMusicType* pMusicType;
    BGSEncounterZone* pZone;
    RefHandle hWorldLocMarker;
    float fWorldLocRadius;
    float fActorFadeMult;
    RefHandle hHorseLocMarker;
    BSTArray<SpecialRefData> SpecialRefsA;
    BSTArray<UniqueNPCData> UniqueNPCsA;
    OverrideData* pOverrideData;
    BSTArray<unsigned> NewUnloadedRefsA;
    BSTArray<BSTTuple<BGSLocationRefType*, unsigned> > NewSpecialRefsA;

    template<class Visitor> ForEachResult ForEachSpecialRef(Visitor& aVisitor) const;
};

extern BGSLocationRefType* MapMarkerRefType_DO_pForm;
extern TESForm* TESForm_GetFormByNumericID(unsigned id);

struct WorkshopVisitor {
    RefHandle& result;

    ForEachResult operator()(const SpecialRefData& ref) const {
        ForEachResult visitResult = kContinue;
        if (MapMarkerRefType_DO_pForm && ref.pType == MapMarkerRefType_DO_pForm) {
            TESForm* form = TESForm_GetFormByNumericID(ref.RefData.iRefID);
            if (form && form->cFormType == 0x40)
                result = static_cast<TESObjectREFR*>(form)->GetHandle();
            visitResult = kStop;
        }
        return visitResult;
    }
};

struct NewSpecialRefVisitor {
    SpecialRefData& tempdata;
    ForEachResult& eres;
    WorkshopVisitor& aVisitor;
};
extern void BSTArray_ForEach_lambda_5f65c589(const BSTArray<BSTTuple<BGSLocationRefType*, unsigned> >* refs, NewSpecialRefVisitor& visitor);

// src: PC_PDB_2019 0x140228490
template<> ForEachResult BGSLocation::ForEachSpecialRef(WorkshopVisitor& aVisitor) const
{
    ForEachResult eres = kContinue;
    const unsigned count = SpecialRefsA.size;
    for (unsigned i = 0; i < count && eres == kContinue; ++i)
        eres = aVisitor(SpecialRefsA[i]);

    if (eres == kContinue) {
        SpecialRefData tempdata;
        NewSpecialRefVisitor visitor = { tempdata, eres, aVisitor };
        BSTArray_ForEach_lambda_5f65c589(&NewSpecialRefsA, visitor);
    }
    return eres;
}
}   // namespace ns_BGSLocation_ForEachSpecialRef_lambda_420da21a

// @f4 0x140228590
namespace ns_BGSInventoryItem_ForEachStack_lambda_2a35e3c5 {
class TESBoundObject;
class TBO_InstanceData;
class BGSKeyword;

class ExtraDataList {
public:
    TBO_InstanceData* GetInstanceData() const;
};

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword*, const TBO_InstanceData*) const = 0;
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    virtual bool HasKeyword(const BGSKeyword*, const TBO_InstanceData*) const;
};

class BSIntrusiveRefCounted {
public:
    unsigned int uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* ptr;
    T* operator->() const { return ptr; }
};

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class BGSInventoryItem {
public:
    class Stack : public BSIntrusiveRefCounted {
    public:
        virtual ~Stack();
        BSTSmartPointer<Stack> spNextStack;
        BSTSmartPointer<ExtraDataList> spExtra;
        unsigned int uiCount;
    };

    TESBoundObject* pObject;
    BSTSmartPointer<Stack> spStackData;

    template <class F>
    BSContainer::ForEachResult ForEachStack(const F& arFunctor) const;
};

// Capture names inferred from their use in the workshop inventory visitor.
struct WorkshopKeywordCounts {
    BGSKeywordForm*& keywordForm;
    const BGSKeyword*& firstKeyword;
    unsigned int& firstCount;
    const BGSKeyword*& secondKeyword;
    unsigned int& secondCount;

    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& stack) const
    {
        if (keywordForm->HasKeyword(firstKeyword, stack.spExtra->GetInstanceData()))
            firstCount += stack.uiCount;
        else if (keywordForm->HasKeyword(secondKeyword, stack.spExtra->GetInstanceData()))
            secondCount += stack.uiCount;
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x140228590
template <>
BSContainer::ForEachResult BGSInventoryItem::ForEachStack<WorkshopKeywordCounts>(const WorkshopKeywordCounts& arFunctor) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    const Stack* stack = spStackData.ptr;
    while (result == BSContainer::kContinue && stack) {
        result = arFunctor(*stack);
        stack = stack->spNextStack.ptr;
    }
    return result;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_lambda_2a35e3c5

// @f4 0x140228640
#pragma push_macro("F4_LINKED_CHILD_VISIT_TYPES")
namespace ns_Workshop_ForEachStackedItem_lambda_77b646b0 {
#ifndef F4_LINKED_CHILD_VISIT_TYPES
#define F4_LINKED_CHILD_VISIT_TYPES
struct TESFileArray;
struct TESObjectCELL;
struct TESBoundObject;
struct LoadedReferenceData;
struct BGSInventoryList;
struct ExtraDataList;
struct BGSKeyword;

struct FormHeader {
    const void* dispatch;
    TESFileArray* sourceFiles;
    uint32_t flags;
    uint32_t id;
    uint16_t inGameFlags;
    uint8_t type;
};

struct HandleRefObject {
    const void* dispatch;
    uint32_t refCount;
};

struct SinkArrayStorage {
    void** data;
    uint32_t capacity;
};

struct SinkArray {
    SinkArrayStorage storage;
    uint32_t size;
};

struct EventSourceLayout {
    uint32_t lockOwner;
    uint32_t lockCount;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    int8_t notifying;
};

struct __declspec(align(16)) ReferencePoint {
    float x;
    float y;
    float z;
};

struct ReferenceTransform {
    ReferencePoint angle;
    ReferencePoint location;
    TESBoundObject* objectReference;
};

struct TESObjectREFR {
    FormHeader form;
    HandleRefObject handle;
    const void* inactiveGraphSink;
    const void* animationGraphSink;
    const void* inventoryEventSink;
    const void* animationGraphManager;
    const void* keywordForm;
    const void* actorValueOwner;
    EventSourceLayout actorValueEvents;
    TESObjectCELL* parentCell;
    ReferenceTransform transform;
    LoadedReferenceData* loadedData;
    BGSInventoryList* inventoryList;
    ExtraDataList* extraList;
    uint16_t scale;
    int8_t modelState;
    bool predestroyed;
};

struct LinkedChildVisit {
    void* context;
    const uint32_t* depth;
};

#endif

extern BGSKeyword* WorkshopStackedItemParentObject_pForm;
void ExtraDataList_ForEachLinkedRefChild_lambda_6cf27b34(ExtraDataList* list, const LinkedChildVisit& visit, BGSKeyword* keyword);

extern "C" void Workshop_ForEachStackedItem_lambda_77b646b0(TESObjectREFR* reference, void* context, uint32_t depth)
{
    if (reference && WorkshopStackedItemParentObject_pForm) {
        LinkedChildVisit visit = { context, &depth };
        ExtraDataList_ForEachLinkedRefChild_lambda_6cf27b34(reference->extraList, visit, WorkshopStackedItemParentObject_pForm);
    }
}
}   // namespace ns_Workshop_ForEachStackedItem_lambda_77b646b0
#pragma pop_macro("F4_LINKED_CHILD_VISIT_TYPES")

// @f4 0x140228680
#pragma push_macro("F4_LINKED_CHILD_VISIT_TYPES")
namespace ns_Workshop_ForEachStackedItem_lambda_81d1e7e1 {
#ifndef F4_LINKED_CHILD_VISIT_TYPES
#define F4_LINKED_CHILD_VISIT_TYPES
struct TESFileArray;
struct TESObjectCELL;
struct TESBoundObject;
struct LoadedReferenceData;
struct BGSInventoryList;
struct ExtraDataList;
struct BGSKeyword;

struct FormHeader {
    const void* dispatch;
    TESFileArray* sourceFiles;
    uint32_t flags;
    uint32_t id;
    uint16_t inGameFlags;
    uint8_t type;
};

struct HandleRefObject {
    const void* dispatch;
    uint32_t refCount;
};

struct SinkArrayStorage {
    void** data;
    uint32_t capacity;
};

struct SinkArray {
    SinkArrayStorage storage;
    uint32_t size;
};

struct EventSourceLayout {
    uint32_t lockOwner;
    uint32_t lockCount;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    int8_t notifying;
};

struct __declspec(align(16)) ReferencePoint {
    float x;
    float y;
    float z;
};

struct ReferenceTransform {
    ReferencePoint angle;
    ReferencePoint location;
    TESBoundObject* objectReference;
};

struct TESObjectREFR {
    FormHeader form;
    HandleRefObject handle;
    const void* inactiveGraphSink;
    const void* animationGraphSink;
    const void* inventoryEventSink;
    const void* animationGraphManager;
    const void* keywordForm;
    const void* actorValueOwner;
    EventSourceLayout actorValueEvents;
    TESObjectCELL* parentCell;
    ReferenceTransform transform;
    LoadedReferenceData* loadedData;
    BGSInventoryList* inventoryList;
    ExtraDataList* extraList;
    uint16_t scale;
    int8_t modelState;
    bool predestroyed;
};

struct LinkedChildVisit {
    void* context;
    const uint32_t* depth;
};

#endif

extern BGSKeyword* WorkshopStackedItemParentObject_pForm;
void ExtraDataList_ForEachLinkedRefChild_lambda_3425b214(ExtraDataList* list, const LinkedChildVisit& visit, BGSKeyword* keyword);

extern "C" void Workshop_ForEachStackedItem_lambda_81d1e7e1(TESObjectREFR* reference, void* context, uint32_t depth)
{
    if (reference && WorkshopStackedItemParentObject_pForm) {
        LinkedChildVisit visit = { context, &depth };
        ExtraDataList_ForEachLinkedRefChild_lambda_3425b214(reference->extraList, visit, WorkshopStackedItemParentObject_pForm);
    }
}
}   // namespace ns_Workshop_ForEachStackedItem_lambda_81d1e7e1
#pragma pop_macro("F4_LINKED_CHILD_VISIT_TYPES")

// @f4 0x1402286c0
namespace ns_Workshop_ForEachStackedItem_lambda_842672ac {
extern void* WorkshopStackedItemParentObject_pForm;

void ExtraDataList_ForEachLinkedRefChild_lambda_2babbac5(void* owner, void* request, void* key);

// Stand-in layout: only the pointer at 0x100 is used by this function.
struct RefObject
{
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
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    void* unkC8;
    void* unkD0;
    void* unkD8;
    void* unkE0;
    void* unkE8;
    void* unkF0;
    void* unkF8;
    void* unk100;
};

struct QueryRequest
{
    const void* item;
    const int* value;
};

void Workshop_ForEachStackedItem_lambda_842672ac(RefObject* object, const void* item, int value)
{
    if (!object)
        return;
    if (!WorkshopStackedItemParentObject_pForm)
        return;
    QueryRequest request;
    request.item = item;
    request.value = &value;
    ExtraDataList_ForEachLinkedRefChild_lambda_2babbac5(object->unk100, &request, WorkshopStackedItemParentObject_pForm);
}
}   // namespace ns_Workshop_ForEachStackedItem_lambda_842672ac

// @f4 0x140228700
namespace ns_Workshop_ForEachStackedItem_lambda_c8f80208 {
extern void* WorkshopStackedItemParentObject_pForm;
void ExtraDataList_ForEachLinkedRefChild_lambda_7ea01dca(void* owner, void* request, void* key);

struct LocalRequestOwner
{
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
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    void* requestOwner;
};

struct LocalQueryRequest
{
    const void* item;
    const int* value;
};

void Workshop_ForEachStackedItem_lambda_c8f80208(LocalRequestOwner* object, const void* item, int value)
{
    if (object == nullptr)
        return;
    if (WorkshopStackedItemParentObject_pForm == nullptr)
        return;
    LocalQueryRequest request;
    request.item = item;
    request.value = &value;
    ExtraDataList_ForEachLinkedRefChild_lambda_7ea01dca(object->requestOwner, &request, WorkshopStackedItemParentObject_pForm);
}
}   // namespace ns_Workshop_ForEachStackedItem_lambda_c8f80208

// @f4 0x140228740
namespace ns_Workshop_ForEachStackedItem_lambda_e8f54d4d {
struct DispatchContext
{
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
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    void* unk100;
};

struct ForwardedArguments
{
    void* value;
    uint32_t* count;

    ForwardedArguments(void* initialValue, uint32_t* initialCount) : value(initialValue), count(initialCount)
    {
    }
};

extern void* WorkshopStackedItemParentObject_pForm;
void ExtraDataList_ForEachLinkedRefChild_lambda_e4fa9703(void* context, const ForwardedArguments& arguments, void* shared, void* fourth);

void Workshop_ForEachStackedItem_lambda_e8f54d4d(DispatchContext* context, void* value, uint32_t count, void* fourth)
{
    if (context == 0)
        return;

    void* shared = WorkshopStackedItemParentObject_pForm;
    if (shared == 0)
        return;

    ExtraDataList_ForEachLinkedRefChild_lambda_e4fa9703(context->unk100, ForwardedArguments(value, &count), shared, fourth);
}
}   // namespace ns_Workshop_ForEachStackedItem_lambda_e8f54d4d

// @f4 0x140228780
namespace ns_Workshop_ForEachStackedItem_lambda_f78f5459 {
// Private stand-in (Q5 debt): subject pointer behind a wide header.
struct PayloadHolder {
    char pad0000[0x100];
    void* payload;               // 0x100
};

extern void* WorkshopStackedItemParentObject_pForm;      // the current handler, process-wide

void ExtraDataList_ForEachLinkedRefChild_lambda_1e128cbe(void* payload, void** args, void* handler);

// Forwards to the current handler when one is installed, passing the holder's
// subject and a two-slot argument pack.
void Workshop_ForEachStackedItem_lambda_f78f5459(PayloadHolder* self, void* subject, unsigned int mode)
{
    if (self == NULL) {
        return;
    }

    void* handler = WorkshopStackedItemParentObject_pForm;
    if (handler != NULL) {
        void* args[2];
        args[0] = subject;
        args[1] = &mode;
        ExtraDataList_ForEachLinkedRefChild_lambda_1e128cbe(self->payload, args, handler);
    }
}
}   // namespace ns_Workshop_ForEachStackedItem_lambda_f78f5459

// @f4 0x1402287c0
namespace ns_Workshop_ForEachStackedItem_lambda_fa8d5452 {
// Private stand-in (Q5 debt): subject pointer behind a wide header.
struct PayloadHolder {
    char pad0000[0x100];
    void* payload;               // 0x100
};

extern void* WorkshopStackedItemParentObject_pForm;      // the current handler, process-wide

void ExtraDataList_ForEachLinkedRefChild_lambda_19e96a0f(void* payload, void** args, void* handler);

// Forwards to the current handler when one is installed, passing the holder's
// subject and a two-slot argument pack.
void Workshop_ForEachStackedItem_lambda_fa8d5452(PayloadHolder* self, void* subject, unsigned int mode)
{
    if (self == NULL) {
        return;
    }

    void* handler = WorkshopStackedItemParentObject_pForm;
    if (handler != NULL) {
        void* args[2];
        args[0] = subject;
        args[1] = &mode;
        ExtraDataList_ForEachLinkedRefChild_lambda_19e96a0f(self->payload, args, handler);
    }
}
}   // namespace ns_Workshop_ForEachStackedItem_lambda_fa8d5452

// @f4 0x140228800
namespace ns_BSTScatterTableKernel_GetAt_Workshop {
// Hash lookup: walks one bucket chain of 24-byte entries and hands back the
// value of the entry whose key matches.
// src: reasoned name (hash bucket lookup)

struct HashEntry {
    void* key;        // 0x00
    void* value;      // 0x08
    HashEntry* next;  // 0x10
};

struct HashTable {
    uint32_t unk00;       // 0x00
    uint32_t bucketCount; // 0x04
    uint32_t unk08;       // 0x08
    uint32_t unk0c;       // 0x0c
    HashEntry* end;       // 0x10
};

bool BSTScatterTableKernel_GetAt_Workshop(HashTable* table, HashEntry* buckets, uint32_t hash, void** key, void** out)
{
    HashEntry* found = 0;
    if (buckets != 0) {
        HashEntry* entry = &buckets[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            void* wanted = *key;
            do {
                if (entry->key == wanted) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    bool ok = found != 0;
    if (ok)
        *out = found->value;
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_Workshop

// @f4 0x140228870
namespace ns_BSTScatterTableKernel_GetAt_Workshop_2 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_Workshop_2(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_Workshop_2

// @f4 0x140228990
namespace ns_BSTScatterTableKernel_GetAt_Workshop_3 {
struct HashEntry
{
    uint32_t key;
    void* value;
    HashEntry* next;
};

struct ScatterTable
{
    uint32_t growth;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    HashEntry* sentinel;
};

bool BSTScatterTableKernel_GetAt_Workshop_3(const ScatterTable* table, HashEntry* entries, uint32_t hash, const uint32_t& key)
{
    HashEntry* found = 0;
    if (entries)
    {
        const size_t bucket = size_t(table->capacity - 1) & hash;
        HashEntry* entry = entries + bucket;
        if (entry && entry->next)
        {
            const uint32_t searchKey = key;
            do
            {
                if (entry->key == searchKey)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_Workshop_3

// @f4 0x140228aa0
namespace ns_IsInArray_Workshop {
struct BSTEventSinkWorkshop_BuildableAreaEvent;  // BSTEventSink<Workshop::BuildableAreaEvent>

// BSTArray<BSTEventSink<Workshop::BuildableAreaEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_BuildableAreaEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<Workshop::BuildableAreaEvent>*, BSTEventSink<Workshop::BuildableAreaEvent>*>: tells whether two items are the same.
struct BSTEventSinkWorkshop_BuildableAreaEventEqualFunctor {
    bool operator()(const BSTEventSinkWorkshop_BuildableAreaEvent* a, const BSTEventSinkWorkshop_BuildableAreaEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_Workshop(BSTEventSinkWorkshop_BuildableAreaEventPtrArray& array, BSTEventSinkWorkshop_BuildableAreaEvent*& key, BSTEventSinkWorkshop_BuildableAreaEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkWorkshop_BuildableAreaEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_Workshop

// @f4 0x140228b00
namespace ns_IsInArray_Workshop_2 {
struct BSTEventSinkWorkshop_BuildableAreaEvent;  // BSTEventSink<Workshop::BuildableAreaEvent>

// BSTArray<BSTEventSink<Workshop::BuildableAreaEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_BuildableAreaEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_Workshop_2(BSTEventSinkWorkshop_BuildableAreaEventPtrArray& array, BSTEventSinkWorkshop_BuildableAreaEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWorkshop_BuildableAreaEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_Workshop_2

// @f4 0x140228b60
namespace ns_IsInArray_Workshop_3 {
struct BSTEventSinkWorkshop_ItemDestroyedEvent;  // BSTEventSink<Workshop::ItemDestroyedEvent>

// BSTArray<BSTEventSink<Workshop::ItemDestroyedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemDestroyedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<Workshop::ItemDestroyedEvent>*, BSTEventSink<Workshop::ItemDestroyedEvent>*>: tells whether two items are the same.
struct BSTEventSinkWorkshop_ItemDestroyedEventEqualFunctor {
    bool operator()(const BSTEventSinkWorkshop_ItemDestroyedEvent* a, const BSTEventSinkWorkshop_ItemDestroyedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_Workshop_3(BSTEventSinkWorkshop_ItemDestroyedEventPtrArray& array, BSTEventSinkWorkshop_ItemDestroyedEvent*& key, BSTEventSinkWorkshop_ItemDestroyedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkWorkshop_ItemDestroyedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_Workshop_3

// @f4 0x140228bc0
namespace ns_IsInArray_Workshop_4 {
struct BSTEventSinkWorkshop_ItemDestroyedEvent;  // BSTEventSink<Workshop::ItemDestroyedEvent>

// BSTArray<BSTEventSink<Workshop::ItemDestroyedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemDestroyedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_Workshop_4(BSTEventSinkWorkshop_ItemDestroyedEventPtrArray& array, BSTEventSinkWorkshop_ItemDestroyedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWorkshop_ItemDestroyedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_Workshop_4

// @f4 0x140228c20
namespace ns_IsInArray_Workshop_5 {
struct BSTEventSinkWorkshop_ItemGrabbedEvent;  // BSTEventSink<Workshop::ItemGrabbedEvent>

// BSTArray<BSTEventSink<Workshop::ItemGrabbedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemGrabbedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<Workshop::ItemGrabbedEvent>*, BSTEventSink<Workshop::ItemGrabbedEvent>*>: tells whether two items are the same.
struct BSTEventSinkWorkshop_ItemGrabbedEventEqualFunctor {
    bool operator()(const BSTEventSinkWorkshop_ItemGrabbedEvent* a, const BSTEventSinkWorkshop_ItemGrabbedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_Workshop_5(BSTEventSinkWorkshop_ItemGrabbedEventPtrArray& array, BSTEventSinkWorkshop_ItemGrabbedEvent*& key, BSTEventSinkWorkshop_ItemGrabbedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkWorkshop_ItemGrabbedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_Workshop_5

// @f4 0x140228c80
namespace ns_IsInArray_Workshop_6 {
struct BSTEventSinkWorkshop_ItemGrabbedEvent;  // BSTEventSink<Workshop::ItemGrabbedEvent>

// BSTArray<BSTEventSink<Workshop::ItemGrabbedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemGrabbedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_Workshop_6(BSTEventSinkWorkshop_ItemGrabbedEventPtrArray& array, BSTEventSinkWorkshop_ItemGrabbedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWorkshop_ItemGrabbedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_Workshop_6

// @f4 0x140228ce0
namespace ns_IsInArray_Workshop_7 {
struct BSTEventSinkWorkshop_ItemMovedEvent;  // BSTEventSink<Workshop::ItemMovedEvent>

// BSTArray<BSTEventSink<Workshop::ItemMovedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemMovedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<Workshop::ItemMovedEvent>*, BSTEventSink<Workshop::ItemMovedEvent>*>: tells whether two items are the same.
struct BSTEventSinkWorkshop_ItemMovedEventEqualFunctor {
    bool operator()(const BSTEventSinkWorkshop_ItemMovedEvent* a, const BSTEventSinkWorkshop_ItemMovedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_Workshop_7(BSTEventSinkWorkshop_ItemMovedEventPtrArray& array, BSTEventSinkWorkshop_ItemMovedEvent*& key, BSTEventSinkWorkshop_ItemMovedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkWorkshop_ItemMovedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_Workshop_7

// @f4 0x140228d40
namespace ns_IsInArray_Workshop_8 {
struct BSTEventSinkWorkshop_ItemMovedEvent;  // BSTEventSink<Workshop::ItemMovedEvent>

// BSTArray<BSTEventSink<Workshop::ItemMovedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemMovedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_Workshop_8(BSTEventSinkWorkshop_ItemMovedEventPtrArray& array, BSTEventSinkWorkshop_ItemMovedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWorkshop_ItemMovedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_Workshop_8

// @f4 0x140228da0
namespace ns_IsInArray_Workshop_9 {
struct BSTEventSinkWorkshop_ItemPlacedEvent;  // BSTEventSink<Workshop::ItemPlacedEvent>

// BSTArray<BSTEventSink<Workshop::ItemPlacedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemPlacedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<Workshop::ItemPlacedEvent>*, BSTEventSink<Workshop::ItemPlacedEvent>*>: tells whether two items are the same.
struct BSTEventSinkWorkshop_ItemPlacedEventEqualFunctor {
    bool operator()(const BSTEventSinkWorkshop_ItemPlacedEvent* a, const BSTEventSinkWorkshop_ItemPlacedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_Workshop_9(BSTEventSinkWorkshop_ItemPlacedEventPtrArray& array, BSTEventSinkWorkshop_ItemPlacedEvent*& key, BSTEventSinkWorkshop_ItemPlacedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkWorkshop_ItemPlacedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_Workshop_9

// @f4 0x140228e00
namespace ns_IsInArray_Workshop_10 {
struct BSTEventSinkWorkshop_ItemPlacedEvent;  // BSTEventSink<Workshop::ItemPlacedEvent>

// BSTArray<BSTEventSink<Workshop::ItemPlacedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemPlacedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_Workshop_10(BSTEventSinkWorkshop_ItemPlacedEventPtrArray& array, BSTEventSinkWorkshop_ItemPlacedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWorkshop_ItemPlacedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_Workshop_10

// @f4 0x140228e60
namespace ns_IsInArray_Workshop_11 {
struct BSTEventSinkWorkshop_ItemRepairedEvent;  // BSTEventSink<Workshop::ItemRepairedEvent>

// BSTArray<BSTEventSink<Workshop::ItemRepairedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemRepairedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<Workshop::ItemRepairedEvent>*, BSTEventSink<Workshop::ItemRepairedEvent>*>: tells whether two items are the same.
struct BSTEventSinkWorkshop_ItemRepairedEventEqualFunctor {
    bool operator()(const BSTEventSinkWorkshop_ItemRepairedEvent* a, const BSTEventSinkWorkshop_ItemRepairedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_Workshop_11(BSTEventSinkWorkshop_ItemRepairedEventPtrArray& array, BSTEventSinkWorkshop_ItemRepairedEvent*& key, BSTEventSinkWorkshop_ItemRepairedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkWorkshop_ItemRepairedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_Workshop_11

// @f4 0x140228ec0
namespace ns_IsInArray_Workshop_12 {
struct BSTEventSinkWorkshop_ItemRepairedEvent;  // BSTEventSink<Workshop::ItemRepairedEvent>

// BSTArray<BSTEventSink<Workshop::ItemRepairedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemRepairedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_Workshop_12(BSTEventSinkWorkshop_ItemRepairedEventPtrArray& array, BSTEventSinkWorkshop_ItemRepairedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWorkshop_ItemRepairedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_Workshop_12

// @f4 0x140228f20
namespace ns_IsInArray_Workshop_13 {
struct BSTEventSinkWorkshop_ItemScrappedEvent;  // BSTEventSink<Workshop::ItemScrappedEvent>

// BSTArray<BSTEventSink<Workshop::ItemScrappedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemScrappedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<Workshop::ItemScrappedEvent>*, BSTEventSink<Workshop::ItemScrappedEvent>*>: tells whether two items are the same.
struct BSTEventSinkWorkshop_ItemScrappedEventEqualFunctor {
    bool operator()(const BSTEventSinkWorkshop_ItemScrappedEvent* a, const BSTEventSinkWorkshop_ItemScrappedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_Workshop_13(BSTEventSinkWorkshop_ItemScrappedEventPtrArray& array, BSTEventSinkWorkshop_ItemScrappedEvent*& key, BSTEventSinkWorkshop_ItemScrappedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkWorkshop_ItemScrappedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_Workshop_13

// @f4 0x140228f80
namespace ns_IsInArray_Workshop_14 {
struct BSTEventSinkWorkshop_ItemScrappedEvent;  // BSTEventSink<Workshop::ItemScrappedEvent>

// BSTArray<BSTEventSink<Workshop::ItemScrappedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemScrappedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_Workshop_14(BSTEventSinkWorkshop_ItemScrappedEventPtrArray& array, BSTEventSinkWorkshop_ItemScrappedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWorkshop_ItemScrappedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_Workshop_14

// @f4 0x140228fe0
namespace ns_IsInArray_Workshop_15 {
struct BSTEventSinkPickRefUpdateEvent;  // BSTEventSink<PickRefUpdateEvent>

// BSTArray<BSTEventSink<PickRefUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPickRefUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<PickRefUpdateEvent>*, BSTEventSink<PickRefUpdateEvent>*>: tells whether two items are the same.
struct BSTEventSinkPickRefUpdateEventEqualFunctor {
    bool operator()(const BSTEventSinkPickRefUpdateEvent* a, const BSTEventSinkPickRefUpdateEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_Workshop_15(BSTEventSinkPickRefUpdateEventPtrArray& array, BSTEventSinkPickRefUpdateEvent*& key, BSTEventSinkPickRefUpdateEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkPickRefUpdateEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_Workshop_15

// @f4 0x140229040
namespace ns_IsInArray_Workshop_16 {
struct BSTEventSinkPickRefUpdateEvent;  // BSTEventSink<PickRefUpdateEvent>

// BSTArray<BSTEventSink<PickRefUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPickRefUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_Workshop_16(BSTEventSinkPickRefUpdateEventPtrArray& array, BSTEventSinkPickRefUpdateEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkPickRefUpdateEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_Workshop_16

// @f4 0x1402290a0
namespace ns_IsInArray_Workshop_17 {
struct BSTEventSinkWorkshop_PlacementStatusEvent;  // BSTEventSink<Workshop::PlacementStatusEvent>

// BSTArray<BSTEventSink<Workshop::PlacementStatusEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_PlacementStatusEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<Workshop::PlacementStatusEvent>*, BSTEventSink<Workshop::PlacementStatusEvent>*>: tells whether two items are the same.
struct BSTEventSinkWorkshop_PlacementStatusEventEqualFunctor {
    bool operator()(const BSTEventSinkWorkshop_PlacementStatusEvent* a, const BSTEventSinkWorkshop_PlacementStatusEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_Workshop_17(BSTEventSinkWorkshop_PlacementStatusEventPtrArray& array, BSTEventSinkWorkshop_PlacementStatusEvent*& key, BSTEventSinkWorkshop_PlacementStatusEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkWorkshop_PlacementStatusEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_Workshop_17

// @f4 0x140229100
namespace ns_IsInArray_Workshop_18 {
struct BSTEventSinkWorkshop_PlacementStatusEvent;  // BSTEventSink<Workshop::PlacementStatusEvent>

// BSTArray<BSTEventSink<Workshop::PlacementStatusEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_PlacementStatusEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_Workshop_18(BSTEventSinkWorkshop_PlacementStatusEventPtrArray& array, BSTEventSinkWorkshop_PlacementStatusEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWorkshop_PlacementStatusEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_Workshop_18

// @f4 0x140229160
namespace ns_IsInArray_Workshop_19 {
struct BSTEventSinkWorkshop_PowerOffEvent;  // BSTEventSink<Workshop::PowerOffEvent>

// BSTArray<BSTEventSink<Workshop::PowerOffEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_PowerOffEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<Workshop::PowerOffEvent>*, BSTEventSink<Workshop::PowerOffEvent>*>: tells whether two items are the same.
struct BSTEventSinkWorkshop_PowerOffEventEqualFunctor {
    bool operator()(const BSTEventSinkWorkshop_PowerOffEvent* a, const BSTEventSinkWorkshop_PowerOffEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_Workshop_19(BSTEventSinkWorkshop_PowerOffEventPtrArray& array, BSTEventSinkWorkshop_PowerOffEvent*& key, BSTEventSinkWorkshop_PowerOffEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkWorkshop_PowerOffEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_Workshop_19

// @f4 0x1402291c0
namespace ns_IsInArray_Workshop_20 {
struct BSTEventSinkWorkshop_PowerOffEvent;  // BSTEventSink<Workshop::PowerOffEvent>

// BSTArray<BSTEventSink<Workshop::PowerOffEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_PowerOffEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_Workshop_20(BSTEventSinkWorkshop_PowerOffEventPtrArray& array, BSTEventSinkWorkshop_PowerOffEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWorkshop_PowerOffEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_Workshop_20

// @f4 0x140229220
namespace ns_IsInArray_Workshop_21 {
struct BSTEventSinkWorkshop_PowerOnEvent;  // BSTEventSink<Workshop::PowerOnEvent>

// BSTArray<BSTEventSink<Workshop::PowerOnEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_PowerOnEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<Workshop::PowerOnEvent>*, BSTEventSink<Workshop::PowerOnEvent>*>: tells whether two items are the same.
struct BSTEventSinkWorkshop_PowerOnEventEqualFunctor {
    bool operator()(const BSTEventSinkWorkshop_PowerOnEvent* a, const BSTEventSinkWorkshop_PowerOnEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_Workshop_21(BSTEventSinkWorkshop_PowerOnEventPtrArray& array, BSTEventSinkWorkshop_PowerOnEvent*& key, BSTEventSinkWorkshop_PowerOnEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkWorkshop_PowerOnEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_Workshop_21

// @f4 0x140229280
namespace ns_IsInArray_Workshop_22 {
struct BSTEventSinkWorkshop_PowerOnEvent;  // BSTEventSink<Workshop::PowerOnEvent>

// BSTArray<BSTEventSink<Workshop::PowerOnEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_PowerOnEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_Workshop_22(BSTEventSinkWorkshop_PowerOnEventPtrArray& array, BSTEventSinkWorkshop_PowerOnEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWorkshop_PowerOnEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_Workshop_22

// @f4 0x1402292e0
namespace ns_IsInArray_Workshop_23 {
struct BSTEventSinkWorkshop_WorkshopModeEvent;  // BSTEventSink<Workshop::WorkshopModeEvent>

// BSTArray<BSTEventSink<Workshop::WorkshopModeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_WorkshopModeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<Workshop::WorkshopModeEvent>*, BSTEventSink<Workshop::WorkshopModeEvent>*>: tells whether two items are the same.
struct BSTEventSinkWorkshop_WorkshopModeEventEqualFunctor {
    bool operator()(const BSTEventSinkWorkshop_WorkshopModeEvent* a, const BSTEventSinkWorkshop_WorkshopModeEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_Workshop_23(BSTEventSinkWorkshop_WorkshopModeEventPtrArray& array, BSTEventSinkWorkshop_WorkshopModeEvent*& key, BSTEventSinkWorkshop_WorkshopModeEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkWorkshop_WorkshopModeEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_Workshop_23

// @f4 0x140229340
namespace ns_IsInArray_Workshop_24 {
struct BSTEventSinkWorkshop_WorkshopModeEvent;  // BSTEventSink<Workshop::WorkshopModeEvent>

// BSTArray<BSTEventSink<Workshop::WorkshopModeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_WorkshopModeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_Workshop_24(BSTEventSinkWorkshop_WorkshopModeEventPtrArray& array, BSTEventSinkWorkshop_WorkshopModeEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWorkshop_WorkshopModeEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_Workshop_24

// @f4 0x1402293a0
namespace ns_BSTBTreePolicy_IterateNode_Workshop {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class TESObjectREFR;

namespace Workshop
{
    struct ExtraData
    {
        void RemoveConnection(TESObjectREFR& arA, TESObjectREFR& arB, TESObjectREFR* apC, bool abD);
    };
}

struct DisconnectLambda
{
    Workshop::ExtraData* workshop;
    TESObjectREFR* refr;
};

struct DisconnectShim
{
    const DisconnectLambda* lambda;
};

struct ScrapSetNode
{
    TESObjectREFR* entries[6];
    ScrapSetNode* children[7];
    uint32_t count;
};

// src: PC_PDB_2019 0x1402293a0
BSContainer::ForEachResult BSTBTreePolicy_IterateNode_Workshop(const ScrapSetNode* apNode, const DisconnectShim& arFunctor)
{
    uint32_t count = apNode->count;
    if (count != 0)
    {
        ScrapSetNode* const* child = apNode->children;
        TESObjectREFR* const* entry = apNode->entries;
        do
        {
            if (*child)
            {
                BSContainer::ForEachResult result = BSTBTreePolicy_IterateNode_Workshop(*child, arFunctor);
                if (result != BSContainer::kContinue)
                    return result;
            }
            const DisconnectLambda& lam = *arFunctor.lambda;
            TESObjectREFR* e = *entry;
            if (e)
                lam.workshop->RemoveConnection(*lam.refr, *e, 0, true);
            ++child;
            ++entry;
        } while (--count);
        return *child ? BSTBTreePolicy_IterateNode_Workshop(*child, arFunctor) : BSContainer::kContinue;
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BSTBTreePolicy_IterateNode_Workshop

// @f4 0x140229450
namespace ns_BSTBTreePolicy_IterateNode_Workshop_2 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class TargetRef;

class ScrapValue
{
public:
    virtual void vf000();
    virtual void vf001();
    virtual void vf002();
    virtual void vf003();
    virtual void vf004();
    virtual void vf005();
    virtual void vf006();
    virtual void vf007();
    virtual void vf008();
    virtual void vf009();
    virtual void vf010();
    virtual void vf011();
    virtual void vf012();
    virtual void vf013();
    virtual void vf014();
    virtual void vf015();
    virtual void vf016();
    virtual void vf017();
    virtual void vf018();
    virtual void vf019();
    virtual void vf020();
    virtual void vf021();
    virtual void vf022();
    virtual void vf023();
    virtual void vf024();
    virtual void vf025();
    virtual void vf026();
    virtual void vf027();
    virtual void vf028();
    virtual void vf029();
    virtual void vf030();
    virtual void vf031();
    virtual void vf032();
    virtual void vf033();
    virtual void vf034();
    virtual void vf035();
    virtual void vf036();
    virtual void vf037();
    virtual void vf038();
    virtual void vf039();
    virtual void vf040();
    virtual void vf041();
    virtual void vf042();
    virtual void vf043();
    virtual void vf044();
    virtual void vf045();
    virtual void vf046();
    virtual void vf047();
    virtual void vf048();
    virtual void vf049();
    virtual void vf050();
    virtual void vf051();
    virtual void vf052();
    virtual void vf053();
    virtual void vf054();
    virtual void vf055();
    virtual void vf056();
    virtual void vf057();
    virtual void vf058();
    virtual void vf059();
    virtual void vf060();
    virtual void vf061();
    virtual void vf062();
    virtual void vf063();
    virtual void vf064();
    virtual void vf065();
    virtual void vf066();
    virtual void vf067();
    virtual void vf068();
    virtual void vf069();
    virtual void vf070();
    virtual void vf071();
    virtual void vf072();
    virtual void vf073();
    virtual void vf074();
    virtual void vf075();
    virtual void vf076();
    virtual void vf077();
    virtual void vf078();
    virtual void vf079();
    virtual void vf080();
    virtual void vf081();
    virtual void vf082();
    virtual void vf083();
    virtual void vf084();
    virtual void vf085();
    virtual void vf086();
    virtual void vf087();
    virtual void vf088();
    virtual void vf089();
    virtual void vf090();
    virtual void vf091();
    virtual void vf092();
    virtual void vf093();
    virtual void vf094();
    virtual void vf095();
    virtual void vf096();
    virtual void vf097();
    virtual void vf098();
    virtual void vf099();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual TargetRef* GetTarget();
};

struct ScrapLambda
{
    void* captured;
};

struct ScrapShim
{
    const ScrapLambda* lambda;
};

struct ScrapNode
{
    ScrapValue* entries[6];
    ScrapNode* children[7];
    uint32_t count;
};

void BSVisit_TraverseScenegraphNPCollision_lambda_c99006e5(TargetRef* apTarget, void** apCaptured);

// src: PC_PDB_2019 0x140229450
BSContainer::ForEachResult BSTBTreePolicy_IterateNode_Workshop_2(const ScrapNode* apNode, const ScrapShim& arFunctor)
{
    uint32_t count = apNode->count;
    if (count != 0)
    {
        ScrapNode* const* child = apNode->children;
        ScrapValue* const* entry = apNode->entries;
        do
        {
            if (*child)
            {
                BSContainer::ForEachResult result = BSTBTreePolicy_IterateNode_Workshop_2(*child, arFunctor);
                if (result != BSContainer::kContinue)
                    return result;
            }
            ScrapValue* e = *entry;
            if (e)
            {
                void* captured = arFunctor.lambda->captured;
                BSVisit_TraverseScenegraphNPCollision_lambda_c99006e5(e->GetTarget(), &captured);
            }
            ++child;
            ++entry;
        } while (--count);
        return *child ? BSTBTreePolicy_IterateNode_Workshop_2(*child, arFunctor) : BSContainer::kContinue;
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BSTBTreePolicy_IterateNode_Workshop_2

// @f4 0x140229510
namespace ns_BSTBTreePolicy_IterateNode_Workshop_3 {
// addr: 0x140229510
// src: public symbol PC_PDB_2019 0x140229510

class TESObjectREFR_140229510;

extern void PowerUtils_UpdateReferencePower(TESObjectREFR_140229510* apRef, bool abPower) throw();

struct BTreeNode
{
    TESObjectREFR_140229510* m_keys[6];            // 0x00
    BTreeNode* m_children[7];            // 0x30
    int32_t m_count;                                // 0x68
};

struct BTreeRoot
{
    char m_pad[0x10];                               // 0x00
    BTreeNode* m_root;                    // 0x10
};

struct ScrapSet
{
    BTreeRoot* m_tree;                    // 0x00
    TESObjectREFR_140229510** m_single;             // 0x08
};

struct Functor
{
    ScrapSet* m_set;                      // 0x00
};

uint32_t BSTBTreePolicy_IterateNode_Workshop_3(BTreeNode* apNode, const Functor& arFunctor) throw()
{
    int32_t count = apNode->m_count;
    const Functor* pf = &arFunctor;
    BTreeNode* pNode = apNode;
    char* pDelta = reinterpret_cast<char*>(pNode);
    if (count)
    {
    uint32_t result = 1;
    BTreeNode** children = pNode->m_children;
    ptrdiff_t delta = pDelta - reinterpret_cast<char*>(children);

    do
    {
        BTreeNode* child = *children;
        if (child)
        {
            uint32_t result = BSTBTreePolicy_IterateNode_Workshop_3(child, *pf);
            if (result != 1)
                return result;
        }

        TESObjectREFR_140229510* key = *reinterpret_cast<TESObjectREFR_140229510**>(
            reinterpret_cast<char*>(children) + delta);
        ScrapSet* set = pf->m_set;
        if (key)
        {
            BTreeNode* node = set->m_tree->m_root;
            while (node)
            {
                uint32_t n = static_cast<uint32_t>(node->m_count);
                uint32_t lo = 0;
                uint32_t hi = n;
                while (lo < hi)
                {
                    uint32_t mid = (lo + hi) >> 1;
                    if (key <= node->m_keys[mid])
                        hi = mid;
                    else
                        lo = mid + 1;
                }
                if (hi >= n || node->m_keys[hi] != key)
                {
                    node = node->m_children[hi];
                    continue;
                }
                goto next_entry;
            }

            if (key != *set->m_single)
                PowerUtils_UpdateReferencePower(key, false);
        }

    next_entry:
        ++children;
    } while (--count);

    BTreeNode* last = *children;
    if (last)
        result = BSTBTreePolicy_IterateNode_Workshop_3(last, *pf);
    else
        result = 1;
    return result;
    }
    return 1;
}
}   // namespace ns_BSTBTreePolicy_IterateNode_Workshop_3

// @f4 0x140229630
namespace ns_BSTBTreePolicy_IterateNode_Workshop_4 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class TESObjectREFR;

namespace Workshop
{
    class ExtraData;
}

namespace PowerUtils
{
    void ConnectToRadiator(TESObjectREFR& arRadiator, TESObjectREFR& arTarget, Workshop::ExtraData& arWorkshop);
}

struct ConnectLambda
{
    TESObjectREFR* radiator;
    Workshop::ExtraData* workshop;
};

struct ConnectShim
{
    const ConnectLambda* lambda;
};

struct ScrapSetNode
{
    TESObjectREFR* entries[6];
    ScrapSetNode* children[7];
    uint32_t count;
};
BSContainer::ForEachResult BSTBTreePolicy_IterateNode_Workshop_4(const ScrapSetNode* apNode, const ConnectShim& arFunctor)
{
    uint32_t count = apNode->count;
    if (count != 0)
    {
        ScrapSetNode* const* child = apNode->children;
        TESObjectREFR* const* entry = apNode->entries;
        do
        {
            if (*child)
            {
                BSContainer::ForEachResult result = BSTBTreePolicy_IterateNode_Workshop_4(*child, arFunctor);
                if (result != BSContainer::kContinue)
                    return result;
            }
            const ConnectLambda& lam = *arFunctor.lambda;
            TESObjectREFR* e = *entry;
            ++entry;
            PowerUtils::ConnectToRadiator(*lam.radiator, *e, *lam.workshop);
            ++child;
        } while (--count);
        return *child ? BSTBTreePolicy_IterateNode_Workshop_4(*child, arFunctor) : BSContainer::kContinue;
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BSTBTreePolicy_IterateNode_Workshop_4

// @f4 0x1402296d0
namespace ns_BSTBTreePolicy_IterateNode_Workshop_5 {
// BSContainer::ForEachResult  // src: PDB 1.10.155
enum ForEachResult {
    kStop = 0,
    kContinue = 1,
};

// BSTScrapSet<TESObjectREFR *>::Entry  // src: PDB 1.10.155
struct ScrapSetEntry {
    TESObjectREFR* Elem;
};

// BSTBTreePolicy<...>::Node  // src: PDB 1.10.155
struct BTreeNode {
    ScrapSetEntry Entries[6];
    BTreeNode* pNodes[7];
    unsigned int uiUsedEntries;
};

// PowerUtils::GridConnection  // src: PDB 1.10.155
struct GridConnection {
    unsigned int uiConnection;
    unsigned int uiConnector;
};

// BSScrapArray<PowerUtils::GridConnection>: allocator, then BSTArrayBase::size.  // src: PDB 1.10.155
struct GridConnections {
    void* pScrapHeap;
    GridConnection* pBuffer;
    unsigned int uiAllocSize;
    unsigned int pad14;
    unsigned int size;
    unsigned int pad1c;
};

// PowerUtils::UpdateMovingWirelessItem::<lambda_9fa51917c5786ba2fef4daa9f2738f3e>  // src: PDB 1.10.155
struct UpdateMovingWirelessItemLambda {
    GridConnections* myGridConnectionsA;
    void* deferredAdditionSet;  // BSTScrapSet<TESObjectREFR *>
};

// BSTScrapSet<TESObjectREFR *>::SetForEachConstShimFunctor<lambda>  // src: PDB 1.10.155
struct SetForEachConstShimFunctor {
    const UpdateMovingWirelessItemLambda* rFunctor;
};

// BSTBTreePolicy<...>::SetAtImpl  // src: PDB 1.10.155
bool BSTBTreePolicy_SetAtImpl_TESObjectREFR_TESObjectREFR(void* apSet, const void* apKey, const void* apValue);

// BSTBTreePolicy<TESObjectREFR *,TESObjectREFR *,BSTScrapSet<TESObjectREFR *>::Entry,BSTObjectArenaScrapAlloc,128,0>::IterateNode<...>  // src: PC_PDB_2019 0x1402296d0
ForEachResult BSTBTreePolicy_IterateNode_Workshop_5(const BTreeNode* apNode, const SetForEachConstShimFunctor& arFunctor)
{
    unsigned int uiUsedEntries = apNode->uiUsedEntries;
    if (uiUsedEntries != 0)
    {
        BTreeNode* const* pNode = apNode->pNodes;
        const ScrapSetEntry* pEntry = apNode->Entries;
        unsigned int remaining = uiUsedEntries;
        while (true)
        {
            BTreeNode* pChild = *pNode;
            if (pChild != nullptr)
            {
                ForEachResult result = BSTBTreePolicy_IterateNode_Workshop_5(pChild, arFunctor);
                if (result != kContinue)
                    return result;
            }
            TESObjectREFR* pKey = pEntry->Elem;
            const UpdateMovingWirelessItemLambda* pLambda = arFunctor.rFunctor;
            if (pKey != nullptr)
            {
                GridConnections* pConnections = pLambda->myGridConnectionsA;
                unsigned int uiFormID = pKey->iFormID;
                unsigned int index = 0xFFFFFFFF;
                unsigned int uiSize = pConnections->size;
                for (unsigned int j = 0; j < uiSize && index == 0xFFFFFFFF; ++j)
                {
                    const GridConnection* pConn = pConnections->pBuffer + j;
                    if (pConn->uiConnection == uiFormID && pConn->uiConnector == 0)
                        index = j;
                }
                if (index == -1)
                    BSTBTreePolicy_SetAtImpl_TESObjectREFR_TESObjectREFR(pLambda->deferredAdditionSet, &pKey, &pKey);
            }
            ++pNode;
            ++pEntry;
            if (--remaining == 0)
            {
                BTreeNode* pLast = *pNode;
                if (pLast != nullptr)
                    return BSTBTreePolicy_IterateNode_Workshop_5(pLast, arFunctor);
                return kContinue;
            }
        }
    }
    return kContinue;
}
}   // namespace ns_BSTBTreePolicy_IterateNode_Workshop_5

// @f4 0x1402297d0
namespace ns_BSTBTreePolicy_IterateNode_Workshop_6 {
// addr: 0x1402297d0
// src: public symbol PC_PDB_2019 0x1402297d0

struct Node
{
    void * keys[6];
    Node * children[7];
    unsigned int count;
};

struct Holder
{
    void * first;
    void * second;
};

struct Context
{
    char pad[0x10];
    Node * root;
};

struct Functor
{
    Holder * holder;
};

extern "C" uint32_t BSTBTreePolicy_IterateNode_Workshop_6(Node * apNode, Functor & arFunctor);
extern "C" void PowerUtils_UpdateReferencePower(void * apRef, bool abFullUpdate);

uint32_t BSTBTreePolicy_IterateNode_Workshop_6(Node * apNode, Functor & arFunctor)
{
    unsigned int uiCount = apNode->count;
    switch (uiCount)
    {
    case 0:
        return 1;
    default:
        break;
    }

    Node ** ppChild = apNode->children;
    void ** ppKey = apNode->keys;
    do
    {
        Node * pChild = *ppChild;
        if (pChild)
        {
            uint32_t iChildResult = BSTBTreePolicy_IterateNode_Workshop_6(pChild, arFunctor);
            if (iChildResult != 1)
                return iChildResult;
        }
        void * pRef = *ppKey;
        Holder * pHolder = arFunctor.holder;
        if (pRef)
        {
            Node * pNode = ((Context *)pHolder->first)->root;
            if (pNode)
            {
                while (pNode)
                {
                    unsigned int n = pNode->count;
                    unsigned int lo = 0;
                    unsigned int hi = n;
                    if (n)
                    {
                        do
                        {
                            unsigned int mid = (lo + hi) >> 1;
                            if (pRef <= pNode->keys[mid])
                                hi = mid;
                            else
                                lo = mid + 1;
                        } while (lo < hi);
                        if (hi < n && pNode->keys[hi] == pRef)
                            goto found;
                    }
                    pNode = pNode->children[hi];
                }
            }
            if (pRef != *(void **)pHolder->second)
                PowerUtils_UpdateReferencePower(pRef, true);
        }
    found:
        ++ppChild;
        ++ppKey;
    } while (--uiCount);

    Node * pLast = *ppChild;
    return pLast ? BSTBTreePolicy_IterateNode_Workshop_6(pLast, arFunctor) : 1;
}
}   // namespace ns_BSTBTreePolicy_IterateNode_Workshop_6

// @f4 0x1402298f0
namespace ns_BSTBTreePolicy_IterateNode_Workshop_7 {
int lambda_e48c2df3_operator_call(void* a, void* b);

struct Node {
    void* items[6];
    Node* kids[1];
};

int BSTBTreePolicy_IterateNode_Workshop_7(Node* node, void** arg)
{
    uint32_t count = *(uint32_t*)((uint8_t*)node + 0x68);
    int r = 1;
    if (count != 0)
    {
        Node** kid = (Node**)((uint8_t*)node + 0x30);
        void** item = (void**)node;
        do
        {
            if (*kid)
            {
                r = BSTBTreePolicy_IterateNode_Workshop_7(*kid, arg);
                if (r != 1)
                    return r;
            }
            r = lambda_e48c2df3_operator_call(*arg, *item);
            if (r != 1)
                return r;
            kid++;
            item++;
            count--;
        } while (count != 0);
        if (*kid)
            r = BSTBTreePolicy_IterateNode_Workshop_7(*kid, arg);
        return r;
    }
    return 1;
}
}   // namespace ns_BSTBTreePolicy_IterateNode_Workshop_7

// @f4 0x140229af0
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_KillTable_Workshop {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void BSTScatterTableBase_KillTable_Workshop(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                destroy(entry, entry + 8);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_Workshop
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140229bb0
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_KillTable_Workshop_2 {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void BSTScatterTableBase_KillTable_Workshop_2(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                destroy(entry, entry + 8);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_Workshop_2
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140229c70
namespace ns_BSTScatterTableBase_KillTable_Workshop_3 {
struct Entry
{
    void* value;
    Entry* next;
};

struct ScatterTable
{
    uint32_t allocatorFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;
};

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

inline void FreeEntries(Entry* entries)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, entries, false);
}

void BSTScatterTableBase_KillTable_Workshop_3(ScatterTable* table, void (*clear)(Entry* target, Entry* source), bool freeEntries)
{
    Entry* entry = table->entries;
    if (entry)
    {
        uint32_t remaining = table->capacity;
        while (remaining)
        {
            --remaining;
            if (entry->next)
            {
                clear(entry, entry);
                entry->next = 0;
            }
            ++entry;
        }

        if (freeEntries)
        {
            FreeEntries(table->entries);
            table->capacity = 0;
            table->entries = 0;
        }
    }
    else
    {
        table->capacity = 0;
    }

    const uint32_t capacity = table->capacity;
    table->freeCount = capacity;
    table->freeHint = capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_Workshop_3

// @f4 0x140229d30
namespace ns_BSTScatterTableBase_KillTable_Workshop_4 {
struct PoolState { int state; };
struct MemoryManager { unsigned char pad[0x10]; void Deallocate(void*, bool); };
extern MemoryManager MemoryManager_Instance_cbuffer;
extern PoolState MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, PoolState*);
inline void Free(void* p) {
    if (MemoryManager_Instance_uiinitFence.state != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Instance_cbuffer.Deallocate(p, false);
}
struct Inner { void BSTScatterTableBase_dtor_Workshop_3(); };
struct Value { char pad[8]; Inner inner; };
struct Entry { unsigned int key; Value* value; Entry* next; };
struct Table {
    char pad[4]; unsigned int capacity; unsigned int free; unsigned int good; char pad2[0x10]; Entry* entries;
    void BSTScatterTableBase_KillTable_Workshop_4(void* unused, bool release);
};
void Table::BSTScatterTableBase_KillTable_Workshop_4(void* unused, bool release) {
    if (entries) {
        Entry* e = entries;
        unsigned int n = capacity;
        while (n) {
            --n;
            if (e->next) {
                Value* v = e->value;
                if (v) {
                    v->inner.BSTScatterTableBase_dtor_Workshop_3();
                    Free(v);
                }
                e->next = 0;
            }
            ++e;
        }
        if (release) {
            Free(entries);
            capacity = 0;
            entries = 0;
        }
    } else {
        capacity = 0;
    }
    free = capacity;
    good = capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_Workshop_4

// @f4 0x140229e40
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_Workshop_QSource_Workshop_BuildableAreaEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState Workshop_QSource_Workshop_BuildableAreaEvent_eventSource;
extern uint32_t Workshop_QSource_Workshop_BuildableAreaEvent_local_static_guard;
extern void atexit_Workshop_QSource_eventSource_Workshop();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* Workshop_QSource_Workshop_BuildableAreaEvent()
{
    const uint32_t initialized = 1;
    if ((Workshop_QSource_Workshop_BuildableAreaEvent_local_static_guard & initialized) == 0) {
        Workshop_QSource_Workshop_BuildableAreaEvent_local_static_guard |= initialized;
        Workshop_QSource_Workshop_BuildableAreaEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_Workshop_QSource_eventSource_Workshop);
    }
    return &Workshop_QSource_Workshop_BuildableAreaEvent_eventSource;
}
}   // namespace ns_Workshop_QSource_Workshop_BuildableAreaEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140229ee0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_Workshop_QSource_Workshop_ItemDestroyedEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState Workshop_QSource_Workshop_ItemDestroyedEvent_eventSource;
extern uint32_t Workshop_QSource_Workshop_ItemDestroyedEvent_local_static_guard;
extern void atexit_Workshop_QSource_eventSource_Workshop_2();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* Workshop_QSource_Workshop_ItemDestroyedEvent()
{
    const uint32_t initialized = 1;
    if ((Workshop_QSource_Workshop_ItemDestroyedEvent_local_static_guard & initialized) == 0) {
        Workshop_QSource_Workshop_ItemDestroyedEvent_local_static_guard |= initialized;
        Workshop_QSource_Workshop_ItemDestroyedEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_Workshop_QSource_eventSource_Workshop_2);
    }
    return &Workshop_QSource_Workshop_ItemDestroyedEvent_eventSource;
}
}   // namespace ns_Workshop_QSource_Workshop_ItemDestroyedEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140229f80
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_Workshop_QSource_Workshop_ItemGrabbedEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState Workshop_QSource_Workshop_ItemGrabbedEvent_eventSource;
extern uint32_t Workshop_QSource_Workshop_ItemGrabbedEvent_local_static_guard;
extern void atexit_Workshop_QSource_eventSource_Workshop_3();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* Workshop_QSource_Workshop_ItemGrabbedEvent()
{
    const uint32_t initialized = 1;
    if ((Workshop_QSource_Workshop_ItemGrabbedEvent_local_static_guard & initialized) == 0) {
        Workshop_QSource_Workshop_ItemGrabbedEvent_local_static_guard |= initialized;
        Workshop_QSource_Workshop_ItemGrabbedEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_Workshop_QSource_eventSource_Workshop_3);
    }
    return &Workshop_QSource_Workshop_ItemGrabbedEvent_eventSource;
}
}   // namespace ns_Workshop_QSource_Workshop_ItemGrabbedEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x14022a020
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_Workshop_QSource_Workshop_ItemMovedEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState Workshop_QSource_Workshop_ItemMovedEvent_eventSource;
extern uint32_t Workshop_QSource_Workshop_ItemMovedEvent_local_static_guard;
extern void atexit_Workshop_QSource_eventSource_Workshop_4();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* Workshop_QSource_Workshop_ItemMovedEvent()
{
    const uint32_t initialized = 1;
    if ((Workshop_QSource_Workshop_ItemMovedEvent_local_static_guard & initialized) == 0) {
        Workshop_QSource_Workshop_ItemMovedEvent_local_static_guard |= initialized;
        Workshop_QSource_Workshop_ItemMovedEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_Workshop_QSource_eventSource_Workshop_4);
    }
    return &Workshop_QSource_Workshop_ItemMovedEvent_eventSource;
}
}   // namespace ns_Workshop_QSource_Workshop_ItemMovedEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x14022a0c0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_Workshop_QSource_Workshop_ItemPlacedEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState Workshop_QSource_Workshop_ItemPlacedEvent_eventSource;
extern uint32_t Workshop_QSource_Workshop_ItemPlacedEvent_local_static_guard;
extern void atexit_Workshop_QSource_eventSource_Workshop_5();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* Workshop_QSource_Workshop_ItemPlacedEvent()
{
    const uint32_t initialized = 1;
    if ((Workshop_QSource_Workshop_ItemPlacedEvent_local_static_guard & initialized) == 0) {
        Workshop_QSource_Workshop_ItemPlacedEvent_local_static_guard |= initialized;
        Workshop_QSource_Workshop_ItemPlacedEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_Workshop_QSource_eventSource_Workshop_5);
    }
    return &Workshop_QSource_Workshop_ItemPlacedEvent_eventSource;
}
}   // namespace ns_Workshop_QSource_Workshop_ItemPlacedEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x14022a160
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_Workshop_QSource_Workshop_ItemRepairedEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState Workshop_QSource_Workshop_ItemRepairedEvent_eventSource;
extern uint32_t Workshop_QSource_Workshop_ItemRepairedEvent_local_static_guard;
extern void atexit_Workshop_QSource_eventSource_Workshop_6();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* Workshop_QSource_Workshop_ItemRepairedEvent()
{
    const uint32_t initialized = 1;
    if ((Workshop_QSource_Workshop_ItemRepairedEvent_local_static_guard & initialized) == 0) {
        Workshop_QSource_Workshop_ItemRepairedEvent_local_static_guard |= initialized;
        Workshop_QSource_Workshop_ItemRepairedEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_Workshop_QSource_eventSource_Workshop_6);
    }
    return &Workshop_QSource_Workshop_ItemRepairedEvent_eventSource;
}
}   // namespace ns_Workshop_QSource_Workshop_ItemRepairedEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x14022a200
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_Workshop_QSource_Workshop_ItemScrappedEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState Workshop_QSource_Workshop_ItemScrappedEvent_eventSource;
extern uint32_t Workshop_QSource_Workshop_ItemScrappedEvent_local_static_guard;
extern void atexit_Workshop_QSource_eventSource_Workshop_7();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* Workshop_QSource_Workshop_ItemScrappedEvent()
{
    const uint32_t initialized = 1;
    if ((Workshop_QSource_Workshop_ItemScrappedEvent_local_static_guard & initialized) == 0) {
        Workshop_QSource_Workshop_ItemScrappedEvent_local_static_guard |= initialized;
        Workshop_QSource_Workshop_ItemScrappedEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_Workshop_QSource_eventSource_Workshop_7);
    }
    return &Workshop_QSource_Workshop_ItemScrappedEvent_eventSource;
}
}   // namespace ns_Workshop_QSource_Workshop_ItemScrappedEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x14022a2a0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_Workshop_QSource_PickRefUpdateEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState Workshop_QSource_PickRefUpdateEvent_eventSource;
extern uint32_t Workshop_QSource_PickRefUpdateEvent_local_static_guard;
extern void atexit_Workshop_QSource_eventSource_Workshop_8();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* Workshop_QSource_PickRefUpdateEvent()
{
    const uint32_t initialized = 1;
    if ((Workshop_QSource_PickRefUpdateEvent_local_static_guard & initialized) == 0) {
        Workshop_QSource_PickRefUpdateEvent_local_static_guard |= initialized;
        Workshop_QSource_PickRefUpdateEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_Workshop_QSource_eventSource_Workshop_8);
    }
    return &Workshop_QSource_PickRefUpdateEvent_eventSource;
}
}   // namespace ns_Workshop_QSource_PickRefUpdateEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x14022a340
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_Workshop_QSource_Workshop_PlacementStatusEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState Workshop_QSource_Workshop_PlacementStatusEvent_eventSource;
extern uint32_t Workshop_QSource_Workshop_PlacementStatusEvent_local_static_guard;
extern void atexit_Workshop_QSource_eventSource_Workshop_9();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* Workshop_QSource_Workshop_PlacementStatusEvent()
{
    const uint32_t initialized = 1;
    if ((Workshop_QSource_Workshop_PlacementStatusEvent_local_static_guard & initialized) == 0) {
        Workshop_QSource_Workshop_PlacementStatusEvent_local_static_guard |= initialized;
        Workshop_QSource_Workshop_PlacementStatusEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_Workshop_QSource_eventSource_Workshop_9);
    }
    return &Workshop_QSource_Workshop_PlacementStatusEvent_eventSource;
}
}   // namespace ns_Workshop_QSource_Workshop_PlacementStatusEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x14022a3e0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_Workshop_QSource_Workshop_PowerOffEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState Workshop_QSource_Workshop_PowerOffEvent_eventSource;
extern uint32_t Workshop_QSource_Workshop_PowerOffEvent_local_static_guard;
extern void atexit_Workshop_QSource_eventSource_Workshop_10();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* Workshop_QSource_Workshop_PowerOffEvent()
{
    const uint32_t initialized = 1;
    if ((Workshop_QSource_Workshop_PowerOffEvent_local_static_guard & initialized) == 0) {
        Workshop_QSource_Workshop_PowerOffEvent_local_static_guard |= initialized;
        Workshop_QSource_Workshop_PowerOffEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_Workshop_QSource_eventSource_Workshop_10);
    }
    return &Workshop_QSource_Workshop_PowerOffEvent_eventSource;
}
}   // namespace ns_Workshop_QSource_Workshop_PowerOffEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x14022a480
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_Workshop_QSource_Workshop_PowerOnEvent {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState Workshop_QSource_Workshop_PowerOnEvent_eventSource;
extern uint32_t Workshop_QSource_Workshop_PowerOnEvent_local_static_guard;
extern void atexit_Workshop_QSource_eventSource_Workshop_11();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* Workshop_QSource_Workshop_PowerOnEvent()
{
    const uint32_t initialized = 1;
    if ((Workshop_QSource_Workshop_PowerOnEvent_local_static_guard & initialized) == 0) {
        Workshop_QSource_Workshop_PowerOnEvent_local_static_guard |= initialized;
        Workshop_QSource_Workshop_PowerOnEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_Workshop_QSource_eventSource_Workshop_11);
    }
    return &Workshop_QSource_Workshop_PowerOnEvent_eventSource;
}
}   // namespace ns_Workshop_QSource_Workshop_PowerOnEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x14022a520
namespace ns_Workshop_QSource_Workshop_WorkshopModeEvent {
struct EventArrayStorage;

struct DispatchLock
{
    union
    {
        uint32_t owner;
        volatile uint64_t state;
    };
};

extern DispatchLock Workshop_QSource_Workshop_WorkshopModeEvent_eventSource;
extern uint32_t eventSource_mLock_uiLockCount;
extern EventArrayStorage eventSource_pSinksA_pBuffer_Workshop;
extern uint32_t eventSource_pSinksA_iSize;
extern EventArrayStorage eventSource_pPendingRegistersA_pBuffer_Workshop;
extern uint32_t eventSource_pPendingRegistersA_iSize;
extern EventArrayStorage eventSource_pPendingUnregistersA_pBuffer_Workshop;
extern uint32_t eventSource_pPendingUnregistersA_iSize;
extern bool eventSource_cNotifying;
extern uint32_t Workshop_QSource_Workshop_WorkshopModeEvent_local_static_guard;

void BSTArrayHeapAllocator_ctor(EventArrayStorage* storage);
void BSTArrayBase_ctor(uint32_t* count);
void atexit_Workshop_QSource_eventSource_Workshop_12();
int atexit_atonexit(void (*cleanup)());

DispatchLock* Workshop_QSource_Workshop_WorkshopModeEvent()
{
    if (!(Workshop_QSource_Workshop_WorkshopModeEvent_local_static_guard & 1))
    {
        Workshop_QSource_Workshop_WorkshopModeEvent_local_static_guard |= 1;
        Workshop_QSource_Workshop_WorkshopModeEvent_eventSource.owner = 0;
        eventSource_mLock_uiLockCount = 0;
        (void)Workshop_QSource_Workshop_WorkshopModeEvent_eventSource.state;
        BSTArrayHeapAllocator_ctor(&eventSource_pSinksA_pBuffer_Workshop);
        BSTArrayBase_ctor(&eventSource_pSinksA_iSize);
        BSTArrayHeapAllocator_ctor(&eventSource_pPendingRegistersA_pBuffer_Workshop);
        BSTArrayBase_ctor(&eventSource_pPendingRegistersA_iSize);
        BSTArrayHeapAllocator_ctor(&eventSource_pPendingUnregistersA_pBuffer_Workshop);
        BSTArrayBase_ctor(&eventSource_pPendingUnregistersA_iSize);
        void (*cleanup)() = atexit_Workshop_QSource_eventSource_Workshop_12;
        eventSource_cNotifying = false;
        atexit_atonexit(cleanup);
    }
    return &Workshop_QSource_Workshop_WorkshopModeEvent_eventSource;
}
}   // namespace ns_Workshop_QSource_Workshop_WorkshopModeEvent

// @f4 0x14022a5c0
namespace ns_BSTBTreePolicy_RemoveEntry_Workshop {
struct Node {
    uint8_t pad0[0x30];
    Node* next;
    uint8_t pad38[0x30];
    int state;
};

struct Pool {
    uint8_t pad0[0x8];
    int count;
    uint8_t padc[0xc];
    Node* freeList;
};

bool BSTBTreePolicy_RemoveEntry_Workshop_2(Pool* self, Node* node, int* out, void* a, void* b);

bool BSTBTreePolicy_RemoveEntry_Workshop(Pool* self, Node** pp, void* a, void* b)
{
    Node* n = *pp;
    int removed = 0;
    bool r = BSTBTreePolicy_RemoveEntry_Workshop_2(self, n, &removed, a, b);
    if (removed != 0) {
        if (n->state == 0) {
            Node* nx = n->next;
            if (nx) {
                *pp = nx;
                Node* head = self->freeList;
                n->next = head;
                (&n->state)[0] = 0;
                self->freeList = n;
            }
        }
    }
    self->count -= r;
    return r;
}
}   // namespace ns_BSTBTreePolicy_RemoveEntry_Workshop

// @f4 0x14022a640
namespace ns_BSTBTreePolicy_RemoveEntry_Workshop_2 {
class ScrapHeap;
class TESObjectREFR;

template <class T>
class BSTScrapSet
{
public:
    struct Entry
    {
        T Elem;
    };
};

struct BSTObjectArenaScrapAllocBase
{
    ScrapHeap* pScrapHeap;
};

struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase
{
};

template <class Key, class Value, class EntryType, class Allocator, unsigned int SIZE, unsigned int FLAGS>
class BSTBTreePolicy : public Allocator
{
public:
    struct NoOpFunctor
    {
    };

    struct Node
    {
        EntryType Entries[6];
        Node* pNodes[7];
        unsigned int uiUsedEntries;
    };

    unsigned int uiActiveEntry;
    unsigned int uiAllocatedSize;
    Node* pRoot;
    Node* pAvailNodes;

private:
    static void ShiftLeft(Node* apNode, unsigned int auiStart, unsigned int auiEnd);
    void HandleUnderflow(Node* apNode, Node* apChild, unsigned int& aruiHeightModified, unsigned int auiIndex);
    void RemoveEntryFromNonLeaf(Node* apNode, Node* apChild, unsigned int& aruiHeightModified, unsigned int auiIndex);
    template <class Functor>
    bool RemoveEntry(Node* apNode, unsigned int& aruiHeightModified, const Key& arKey, Functor& arFunctor);
};

// src: PC_PDB_2019 0x14022a640
template <class Key, class Value, class EntryType, class Allocator, unsigned int SIZE, unsigned int FLAGS>
template <class Functor>
bool BSTBTreePolicy<Key, Value, EntryType, Allocator, SIZE, FLAGS>::RemoveEntry(Node* apNode, unsigned int& aruiHeightModified, const Key& arKey, Functor& arFunctor)
{
    bool bRemoved = false;
    unsigned int uiLow = 0;
    unsigned int uiUsed = apNode->uiUsedEntries;
    unsigned int uiHigh = uiUsed;
    while (uiLow < uiHigh)
    {
        unsigned int uiMid = (uiLow + uiHigh) >> 1;
        if (arKey <= apNode->Entries[uiMid].Elem)
            uiHigh = uiMid;
        else
            uiLow = uiMid + 1;
    }
    Node* pChild = apNode->pNodes[uiHigh];
    if (uiHigh < uiUsed && apNode->Entries[uiHigh].Elem == arKey)
    {
        if (pChild == NULL)
        {
            --uiUsed;
            ShiftLeft(apNode, uiHigh, uiUsed);
            apNode->uiUsedEntries = uiUsed;
            aruiHeightModified = uiUsed < 3;
        }
        else
        {
            RemoveEntryFromNonLeaf(apNode, pChild, aruiHeightModified, uiHigh);
            if (aruiHeightModified)
                HandleUnderflow(apNode, pChild, aruiHeightModified, uiHigh);
        }
        bRemoved = true;
    }
    else if (pChild)
    {
        bRemoved = RemoveEntry(pChild, aruiHeightModified, arKey, arFunctor);
        if (aruiHeightModified)
            HandleUnderflow(apNode, pChild, aruiHeightModified, uiHigh);
    }
    return bRemoved;
}

typedef BSTBTreePolicy<TESObjectREFR*, TESObjectREFR*, BSTScrapSet<TESObjectREFR*>::Entry, BSTObjectArenaScrapAlloc, 128, 0> ReferenceTreePolicy;
template bool ReferenceTreePolicy::RemoveEntry<ReferenceTreePolicy::NoOpFunctor>(Node*, unsigned int&, TESObjectREFR* const&, NoOpFunctor&);
}   // namespace ns_BSTBTreePolicy_RemoveEntry_Workshop_2

// @f4 0x14022a780
namespace ns_BSTBTreePolicy_Search_Workshop {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast

// A node of a B-tree keyed by unsigned 32-bit hashes.
struct BTreeNode
{
    uint32_t keys[8];        // 0x00
    BTreeNode* children[9];  // 0x20
    uint32_t count;          // 0x68

    bool BSTBTreePolicy_Search_Workshop(const uint32_t* key);
};

// Looks a key up in a B-tree, descending through the child at the lower bound.
bool BTreeNode::BSTBTreePolicy_Search_Workshop(const uint32_t* key)
{
    BTreeNode* node = this;
    do
    {
        uint32_t count = node->count;
        uint32_t low = 0;
        uint32_t index = node->count;
        if (count != 0)
        {
            uint32_t target = *key;
            while (low < index)
            {
                uint32_t mid = (low + index) / 2;
                if (target <= node->keys[mid])
                    index = mid;
                else
                    low = mid + 1;
            }
            if (index < count && node->keys[index] == target)
                return true;
        }
        node = node->children[index];
    } while (node);
    return false;
}
}   // namespace ns_BSTBTreePolicy_Search_Workshop

// @f4 0x14022a800
namespace ns_BSTScatterTableKernel_SetAt_Workshop {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_Workshop(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_Workshop(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_Workshop(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_u_int_u_int_u_int(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_Workshop

// @f4 0x14022a970
namespace ns_BSTScatterTableKernel_SetAt_Workshop_2 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_Workshop_2(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_Workshop_2(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_Workshop_2(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_Workshop_2(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_Workshop_2

// @f4 0x14022aae0
namespace ns_BSTScatterTableKernel_SetAt_Workshop_3 {
struct KeyPair { uint32_t a; uint32_t b; };

struct ScatterEntry {
    KeyPair key;
    ScatterEntry* next;
    ScatterEntry(const KeyPair& newKey, ScatterEntry* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_Workshop_3(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, KeyPair key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool SetAt(ScatterEntry* entries, uint32_t hash, const KeyPair* key);
};

// src: PC_PDB_2019 0x14022aae0
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, const KeyPair* key) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*key, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key.a == key->a && cur->key.b == key->b) {
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_Workshop_3(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*key, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*key, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_Workshop_3

// @f4 0x14022ac20
namespace ns_BSTBTreePolicy_SetAtImpl_Workshop {
struct Arg;
void BSTBTreePolicy_InsertEntryAtRoot_BGSDynamicPersistenceManager(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void BSTBTreePolicy_SetAtImpl_Workshop(Arg* a, Arg* b, Arg* c, Arg* d)
{
    BSTBTreePolicy_InsertEntryAtRoot_BGSDynamicPersistenceManager(a, b, c, d, false);
}
}   // namespace ns_BSTBTreePolicy_SetAtImpl_Workshop

// @f4 0x14022ac40
namespace ns_BSTScatterTableBase_SetAtImpl_Workshop {
struct FormMapEntry
{
    uint32_t formId;
    void* value;
    FormMapEntry* next;
};

struct FormMap
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSearchIndex;
    FormMapEntry* chainEnd;
    void* allocator;
    FormMapEntry* entries;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t formId, uint32_t seed);
void BSTScatterTableBase_Rehash_Workshop(FormMap* map);
bool BSTScatterTableKernel_SetAt_Workshop(FormMap* map, FormMapEntry* entries, uint32_t hash,
                  const uint32_t* formId, void* const* value, void* insertionContext);

void BSTScatterTableBase_SetAtImpl_Workshop(FormMap* map, const uint32_t* formId, void* const* value,
                   void* insertionContext)
{
    uint32_t computedHash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&computedHash, *formId, 0);
    const uint32_t hash = computedHash;

    while (!BSTScatterTableKernel_SetAt_Workshop(map, map->entries, hash, formId, value, insertionContext))
        BSTScatterTableBase_Rehash_Workshop(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_Workshop

// @f4 0x14022acd0
namespace ns_BSTScatterTableBase_SetAtImpl_Workshop_2 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_Workshop_2(ScatterTable* table);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_Workshop_2(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_Workshop_2(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_Workshop_2(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_Workshop_2(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_Workshop_2

// @f4 0x14022ad60
namespace ns_BSTScatterTableBase_SetAtImpl_Workshop_3 {
struct HashEntry;
struct InsertPolicy;

struct HashTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    HashEntry* chainEnd;
    void* allocator;
    HashEntry* entries;
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_Workshop_3(HashTable* table, HashEntry* entries, uint32_t hash,
                   const uint64_t* key, const InsertPolicy* policy, bool* inserted);
void BSTScatterTableBase_Rehash_Workshop_3(HashTable* table);

inline uint32_t HashKey(uint64_t key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_Workshop_3(HashTable* table, const uint64_t* key,
                   const InsertPolicy* policy, bool* inserted)
{
    const uint32_t hash = HashKey(*key);

    while (!BSTScatterTableKernel_SetAt_Workshop_3(table, table->entries, hash, key, policy, inserted))
    {
        BSTScatterTableBase_Rehash_Workshop_3(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_Workshop_3

// @f4 0x14022adf0
namespace ns_SortedInsert_Workshop {
template <class T, class Allocator> class BSTArray;
class SortedEntry;
typedef BSTArray<SortedEntry*, BSTArrayHeapAllocator> SortedEntries;

int FindFirstGreaterEqualSorted_Workshop_2(const SortedEntries& entries, SortedEntry* const& entry,
                  void* context, bool& found);
void BSTArray_Workshop_WorkshopMenuNode_BSTArrayHeapAllocator_Insert(SortedEntries& entries, uint32_t index, SortedEntry* const& entry);

// src: binary search followed by insertion of a pointer at the returned index.
int InsertSortedEntry(SortedEntries& entries, SortedEntry* const& entry, void* context)
{
    bool found;
    int index = FindFirstGreaterEqualSorted_Workshop_2(entries, entry, context, found);
    if (index != -1)
        BSTArray_Workshop_WorkshopMenuNode_BSTArrayHeapAllocator_Insert(entries, index, entry);
    return index;
}
}   // namespace ns_SortedInsert_Workshop

// @f4 0x14022ae40
namespace ns_PowerUtils_PowerGrid_TraverseConnections_lambda_7cd65340 {
struct Registry;
struct VisitContext;

struct RegistryEntry
{
    void* dispatch;
    void* owner;
    uint32_t flags;
    uint32_t id;
};

struct ObjectHandle
{
    uint32_t value;
};

struct ScratchArrayBase
{
    void* heap;
    ObjectHandle* entries;
    uint32_t size;
};

struct ScratchArray : ScratchArrayBase
{
    uint32_t insertionState;
};

struct ScratchAllocator
{
    const void* dispatch;
    ScratchArrayBase* array;
};

extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
void BSTArrayBase_ctor(uint32_t* state);
uint32_t BSTArrayBase_AddUninitialized(uint32_t* state, ScratchAllocator* allocator, uint32_t size, uint32_t elementSize);
void BSTArrayBase_dtor(uint32_t* state);
void BSScrapArrayAllocator_Deallocate(ScratchArrayBase* array);
bool PowerUtils_PowerGrid_ContainsNode(Registry* registry, RegistryEntry* entry);
void PowerUtils_PowerGrid_TraverseConnectionsRecursive_lambda_7cd65340(Registry* registry, uint32_t id, const ObjectHandle& handle, ScratchArray* handles, VisitContext* context);

bool PowerUtils_PowerGrid_TraverseConnections_lambda_7cd65340(Registry* registry, RegistryEntry* entry, const ObjectHandle& handle, VisitContext* context)
{
    if (PowerUtils_PowerGrid_ContainsNode(registry, entry))
    {
        ScratchArray handles;
        handles.heap = 0;
        handles.entries = 0;
        handles.size = 0;
        BSTArrayBase_ctor(&handles.insertionState);
        if (handle.value)
        {
            ScratchAllocator allocator = { BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, &handles };
            uint32_t index = BSTArrayBase_AddUninitialized(&handles.insertionState, &allocator, handles.size, sizeof(ObjectHandle));
            if (index != UINT32_MAX)
            {
                ObjectHandle* destination = handles.entries + index;
                if (destination)
                    *destination = handle;
            }
        }
        PowerUtils_PowerGrid_TraverseConnectionsRecursive_lambda_7cd65340(registry, entry->id, handle, &handles, context);
        if (handles.entries)
        {
            BSScrapArrayAllocator_Deallocate(&handles);
            handles.insertionState = 0;
        }
        BSTArrayBase_dtor(&handles.insertionState);
        return true;
    }
    return false;
}
}   // namespace ns_PowerUtils_PowerGrid_TraverseConnections_lambda_7cd65340

// @f4 0x14022cbb0
namespace ns_std_Allocate_Workshop {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc(void);
}

extern "C" {
    extern void MemoryManager_UpdateInitState(void* allocator, void* state);
    extern void* MemoryManager_Allocate(void* allocator, size_t bytes, unsigned int a3, unsigned int a4);
    extern char MemoryManager_Instance_cbuffer;
    extern int MemoryManager_Instance_uiinitFence;
}

// src: reasoned name; allocates a block of 32-byte records from the engine global allocator.
void* AllocateRecordBlock(size_t count)
{
    void* block = nullptr;
    if (count != 0) {
        if (count <= 0x7ffffffffffffffull) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            block = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * 32, 0, 0);
        }
        if (block == nullptr) {
            std::_Xbad_alloc();
        }
    }
    return block;
}
}   // namespace ns_std_Allocate_Workshop

// @f4 0x14022cc20
namespace ns_std_Allocate_Workshop_2 {
// std_Allocate_Workshop: allocates room for a_count 32-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

Item* std_Allocate_Workshop(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < a_count ||
               (block = HeapAllocate(a_count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_Allocate_Workshop_2

// @f4 0x14022cc90
namespace ns_std_Allocate_Workshop_3 {
// std_Allocate_Workshop_2: allocates room for a_count 40-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

Item* std_Allocate_Workshop_2(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < a_count ||
               (block = HeapAllocate(a_count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_Allocate_Workshop_3

// @f4 0x14022cd00
namespace ns_std_Allocate_Workshop_4 {
extern unsigned char MemoryManager_Instance_cbuffer[];  // MemoryManager instance  // src: PDB 1.10.155
extern unsigned MemoryManager_Instance_uiinitFence;         // MemoryManager init fence  // src: PDB 1.10.155

void MemoryManager_UpdateInitState(void* manager, unsigned* initFence);                                       // MemoryManager::UpdateInitState  // src: PDB 1.10.155
void* MemoryManager_Allocate(void* manager, unsigned __int64 size, unsigned alignment, bool aligned); // MemoryManager::Allocate  // src: PDB 1.10.155

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Stored callable of a std::function over grid adjacency map nodes (24 bytes).
struct GridAdjacencyFunctionImpl {  // std::_Func_impl<...>  // src: PDB 1.10.155
    void* vtable;
    void* callable;
    void* allocator;
};

// std::_Allocate<std::_Func_impl<...>>  // src: PDB 1.10.155
// Allocates room for count stored callables from the game heap; throws bad_alloc on overflow or failure.
static void* GameAllocate(unsigned __int64 size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, false);
}

GridAdjacencyFunctionImpl* std_Allocate_Workshop_3(unsigned __int64 count, GridAdjacencyFunctionImpl*)
{
    void* block = 0;
    if (count != 0) {
        if (count > (unsigned __int64)-1 / sizeof(GridAdjacencyFunctionImpl)
            || (block = GameAllocate(count * sizeof(GridAdjacencyFunctionImpl))) == 0)
            std::_Xbad_alloc();
    }
    return (GridAdjacencyFunctionImpl*)block;
}
}   // namespace ns_std_Allocate_Workshop_4

// @f4 0x14022cd70
namespace ns_std_Allocate_Workshop_5 {
// std_Allocate_Workshop_4: allocates room for a_count 40-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

Item* std_Allocate_Workshop_4(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < a_count ||
               (block = HeapAllocate(a_count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_Allocate_Workshop_5

// @f4 0x14022cde0
namespace ns_std_Allocate_Workshop_6 {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct ArrayElement
{
    uint64_t first;
    uint64_t second;
    uint64_t third;
};

inline void* AllocateMemory(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

// Allocates raw storage for count elements; throws bad_alloc when the size overflows or allocation fails.
ArrayElement* std_Allocate_Workshop_5(size_t count)
{
    ArrayElement* storage = 0;
    if (count != 0)
    {
        if (count > static_cast<size_t>(-1) / sizeof(ArrayElement)
            || !(storage = static_cast<ArrayElement*>(AllocateMemory(count * sizeof(ArrayElement)))))
        {
            std::_Xbad_alloc();
        }
    }
    return storage;
}
}   // namespace ns_std_Allocate_Workshop_6

// @f4 0x14022ce50
namespace ns_std_Allocate_Workshop_7 {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

const size_t entrySize = 32;

inline void* AllocateEntries(size_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * entrySize, 0, false);
}

void* std_Allocate_Workshop_6(size_t count)
{
    void* entries = 0;
    if (count)
    {
        if (count > static_cast<size_t>(-1) / entrySize || !(entries = AllocateEntries(count)))
            std::_Xbad_alloc();
    }
    return entries;
}
}   // namespace ns_std_Allocate_Workshop_7

// @f4 0x14022cf30
namespace ns_std_Allocate_Workshop_9 {
// std_Allocate_Workshop_8: allocates room for a_count 48-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

Item* std_Allocate_Workshop_8(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < a_count ||
               (block = HeapAllocate(a_count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_Allocate_Workshop_9

// @f4 0x14022cfa0
namespace ns_std_Allocate_Workshop_10 {
// std_Allocate_Workshop_9: allocates room for a_count 32-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

Item* std_Allocate_Workshop_9(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < a_count ||
               (block = HeapAllocate(a_count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_Allocate_Workshop_10

// @f4 0x14022d010
namespace ns_std_Allocate_Workshop_11 {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

namespace std
{
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

struct Element
{
    char data[16];
};

Element* std_Allocate_Workshop_10(size_t count)
{
    Element* result = 0;
    if (count != 0)
    {
        if (count <= 0xfffffffffffffffULL)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            result = (Element*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * sizeof(Element), 0, false);
        }
        if (!result)
            std::_Xbad_alloc();
    }
    return result;
}
}   // namespace ns_std_Allocate_Workshop_11

// @f4 0x14022d080
namespace ns_std_Allocate_Workshop_12 {
// std_Allocate_Workshop_11: allocates room for a_count 24-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

Item* std_Allocate_Workshop_11(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < a_count ||
               (block = HeapAllocate(a_count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_Allocate_Workshop_12

// @f4 0x14022d150
namespace ns_std_Callable_obj_ApplyX_PowerUtils_GridAdjacencyMapNode {
extern "C" void* TESForm_GetFormByNumericID(uint32_t id);
extern "C" void* BSTSingletonImplicit_ActorValue_QInstance();
extern "C" float real_bf800000;

extern "C" int32_t std_Callable_obj_ApplyX_PowerUtils_GridAdjacencyMapNode(void* self, uint32_t* idPtr)
{
    void* obj = TESForm_GetFormByNumericID(*idPtr);
    if (obj != nullptr) {
        void* mgr = BSTSingletonImplicit_ActorValue_QInstance();
        uint64_t* vtable = *reinterpret_cast<uint64_t**>(reinterpret_cast<uint8_t*>(obj) + 0x58);
        float result = reinterpret_cast<float(*)(void*, void*)>(vtable[1])(
            reinterpret_cast<uint8_t*>(obj) + 0x58,
            *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(mgr) + 0x408));
        if (static_cast<int32_t>(result) != 0) {
            void* mgr2 = BSTSingletonImplicit_ActorValue_QInstance();
            uint64_t* vtable2 = *reinterpret_cast<uint64_t**>(reinterpret_cast<uint8_t*>(obj) + 0x58);
            reinterpret_cast<void(*)(void*, void*, float)>(vtable2[9])(
                reinterpret_cast<uint8_t*>(obj) + 0x58,
                *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(mgr2) + 0x410),
                real_bf800000);
        }
    }
    return 1;
}
}   // namespace ns_std_Callable_obj_ApplyX_PowerUtils_GridAdjacencyMapNode

// @f4 0x14022d1f0
namespace ns_std_Callable_obj_ApplyX_PowerUtils_GridConnection {
struct LinkTable;

struct LinkEntry
{
    uint32_t id;
    uint32_t weight;
};

struct LinkVisitor
{
    const uint32_t& sourceId;
    LinkTable* const& table;

    int32_t std_Callable_obj_ApplyX_PowerUtils_GridConnection(const LinkEntry& entry) const;
};

void PowerUtils_PowerGrid_AddEdgeToNode(LinkTable* table, uint32_t source, uint32_t destination, uint32_t weight);

int32_t LinkVisitor::std_Callable_obj_ApplyX_PowerUtils_GridConnection(const LinkEntry& entry) const
{
    const uint32_t source = sourceId;
    const uint32_t destination = entry.id;
    const uint32_t weight = entry.weight;
    LinkTable* const links = table;
    if (source != destination)
    {
        PowerUtils_PowerGrid_AddEdgeToNode(links, source, destination, weight);
        PowerUtils_PowerGrid_AddEdgeToNode(links, destination, source, weight);
    }
    return 1;
}
}   // namespace ns_std_Callable_obj_ApplyX_PowerUtils_GridConnection

// @f4 0x14022d260
namespace ns_std_Func_class_Do_alloc_Workshop {
// Shared engine heap manager and its one-time setup guard.
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
// Vtable of the callback implementation class.
extern char std_Func_impl_vftable_4;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

struct CallbackCapture
{
    uint64_t field_00;
    uint64_t field_08;
};

struct CallbackImpl
{
    void* vtable;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct CallbackOwner
{
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    CallbackImpl* impl;
};

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Do_alloc_Workshop(CallbackOwner* owner, const CallbackCapture* capture)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &std_Func_impl_vftable_4;
    impl->field_08 = capture->field_00;
    impl->field_10 = capture->field_08;
    owner->impl = impl;
}
}   // namespace ns_std_Func_class_Do_alloc_Workshop

// @f4 0x14022d2e0
namespace ns_std_Func_class_Do_alloc_Workshop_2 {
// Shared engine heap manager and its one-time setup guard.
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
// Vtable of the callback implementation class.
extern char std_Func_impl_vftable_9;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

struct CallbackCapture
{
    uint64_t field_00;
    uint64_t field_08;
};

struct CallbackImpl
{
    void* vtable;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct CallbackOwner
{
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    CallbackImpl* impl;
};

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Do_alloc_Workshop_2(CallbackOwner* owner, const CallbackCapture* capture)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &std_Func_impl_vftable_9;
    impl->field_08 = capture->field_00;
    impl->field_10 = capture->field_08;
    owner->impl = impl;
}
}   // namespace ns_std_Func_class_Do_alloc_Workshop_2

// @f4 0x14022d4e0
namespace ns_std_Func_class_Do_alloc_Workshop_5 {
// Shared engine heap manager and its one-time setup guard.
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
// Vtable of the callback implementation class.
extern char std_Func_impl_vftable_8;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

struct CallbackCapture
{
    uint64_t field_00;
    uint64_t field_08;
};

struct CallbackImpl
{
    void* vtable;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct CallbackOwner
{
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    CallbackImpl* impl;
};

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Do_alloc_Workshop_5(CallbackOwner* owner, const CallbackCapture* capture)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &std_Func_impl_vftable_8;
    impl->field_08 = capture->field_00;
    impl->field_10 = capture->field_08;
    owner->impl = impl;
}
}   // namespace ns_std_Func_class_Do_alloc_Workshop_5

// @f4 0x14022d620
namespace ns_std_Func_class_Do_alloc_Workshop_7 {
// Shared engine heap manager and its one-time setup guard.
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
// Vtable of the callback implementation class.
extern char std_Func_impl_vftable_11;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

struct CallbackCapture
{
    uint64_t field_00;
    uint64_t field_08;
};

struct CallbackImpl
{
    void* vtable;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct CallbackOwner
{
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    CallbackImpl* impl;
};

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Do_alloc_Workshop_7(CallbackOwner* owner, const CallbackCapture* capture)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &std_Func_impl_vftable_11;
    impl->field_08 = capture->field_00;
    impl->field_10 = capture->field_08;
    owner->impl = impl;
}
}   // namespace ns_std_Func_class_Do_alloc_Workshop_7

// @f4 0x14022d6f0
namespace ns_std_Func_class_Reset_lambda_054c0f92 {
// Shared engine heap manager and its one-time setup guard.
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
// Vtable of the callback implementation class.
extern char std_Func_impl_vftable_4;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

struct CallbackCapture
{
    uint64_t field_00;
    uint64_t field_08;
};

struct CallbackImpl
{
    void* vtable;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct CallbackOwner
{
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    CallbackImpl* impl;
};

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Reset_lambda_054c0f92(CallbackOwner* owner, const CallbackCapture* capture)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &std_Func_impl_vftable_4;
    impl->field_08 = capture->field_00;
    impl->field_10 = capture->field_08;
    owner->impl = impl;
}
}   // namespace ns_std_Func_class_Reset_lambda_054c0f92

// @f4 0x14022d770
namespace ns_std_Func_class_Reset_lambda_0fbe6c20 {
// Shared engine heap manager and its one-time setup guard.
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
// Vtable of the callback implementation class.
extern char std_Func_impl_vftable_9;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

struct CallbackCapture
{
    uint64_t field_00;
    uint64_t field_08;
};

struct CallbackImpl
{
    void* vtable;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct CallbackOwner
{
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    CallbackImpl* impl;
};

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Reset_lambda_0fbe6c20(CallbackOwner* owner, const CallbackCapture* capture)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &std_Func_impl_vftable_9;
    impl->field_08 = capture->field_00;
    impl->field_10 = capture->field_08;
    owner->impl = impl;
}
}   // namespace ns_std_Func_class_Reset_lambda_0fbe6c20

// @f4 0x14022d970
namespace ns_std_Func_class_Reset_lambda_99b9e662 {
// Shared engine heap manager and its one-time setup guard.
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
// Vtable of the callback implementation class.
extern char std_Func_impl_vftable_8;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

struct CallbackCapture
{
    uint64_t field_00;
    uint64_t field_08;
};

struct CallbackImpl
{
    void* vtable;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct CallbackOwner
{
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    CallbackImpl* impl;
};

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Reset_lambda_99b9e662(CallbackOwner* owner, const CallbackCapture* capture)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &std_Func_impl_vftable_8;
    impl->field_08 = capture->field_00;
    impl->field_10 = capture->field_08;
    owner->impl = impl;
}
}   // namespace ns_std_Func_class_Reset_lambda_99b9e662

// @f4 0x14022dab0
namespace ns_std_Func_class_Reset_lambda_c29ad068 {
// Shared engine heap manager and its one-time setup guard.
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
// Vtable of the callback implementation class.
extern char std_Func_impl_vftable_11;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

struct CallbackCapture
{
    uint64_t field_00;
    uint64_t field_08;
};

struct CallbackImpl
{
    void* vtable;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct CallbackOwner
{
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    CallbackImpl* impl;
};

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Reset_lambda_c29ad068(CallbackOwner* owner, const CallbackCapture* capture)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &std_Func_impl_vftable_11;
    impl->field_08 = capture->field_00;
    impl->field_10 = capture->field_08;
    owner->impl = impl;
}
}   // namespace ns_std_Func_class_Reset_lambda_c29ad068

// @f4 0x14022db80
namespace ns_std_Func_class_Reset_alloc_Workshop {
// Shared engine heap manager and its one-time setup guard.
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
// Vtable of the callback implementation class.
extern char std_Func_impl_vftable_4;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

struct CallbackCapture
{
    uint64_t field_00;
    uint64_t field_08;
};

struct CallbackImpl
{
    void* vtable;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct CallbackOwner
{
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    CallbackImpl* impl;
};

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Reset_alloc_Workshop(CallbackOwner* owner, const CallbackCapture* capture)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &std_Func_impl_vftable_4;
    impl->field_08 = capture->field_00;
    impl->field_10 = capture->field_08;
    owner->impl = impl;
}
}   // namespace ns_std_Func_class_Reset_alloc_Workshop

// @f4 0x14022dc00
namespace ns_std_Func_class_Reset_alloc_Workshop_2 {
// Shared engine heap manager and its one-time setup guard.
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
// Vtable of the callback implementation class.
extern char std_Func_impl_vftable_9;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

struct CallbackCapture
{
    uint64_t field_00;
    uint64_t field_08;
};

struct CallbackImpl
{
    void* vtable;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct CallbackOwner
{
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    CallbackImpl* impl;
};

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Reset_alloc_Workshop_2(CallbackOwner* owner, const CallbackCapture* capture)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &std_Func_impl_vftable_9;
    impl->field_08 = capture->field_00;
    impl->field_10 = capture->field_08;
    owner->impl = impl;
}
}   // namespace ns_std_Func_class_Reset_alloc_Workshop_2

// @f4 0x14022de00
namespace ns_std_Func_class_Reset_alloc_Workshop_5 {
// Shared engine heap manager and its one-time setup guard.
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
// Vtable of the callback implementation class.
extern char std_Func_impl_vftable_8;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

struct CallbackCapture
{
    uint64_t field_00;
    uint64_t field_08;
};

struct CallbackImpl
{
    void* vtable;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct CallbackOwner
{
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    CallbackImpl* impl;
};

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Reset_alloc_Workshop_5(CallbackOwner* owner, const CallbackCapture* capture)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &std_Func_impl_vftable_8;
    impl->field_08 = capture->field_00;
    impl->field_10 = capture->field_08;
    owner->impl = impl;
}
}   // namespace ns_std_Func_class_Reset_alloc_Workshop_5

// @f4 0x14022df40
namespace ns_std_Func_class_Reset_alloc_Workshop_7 {
// Shared engine heap manager and its one-time setup guard.
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
// Vtable of the callback implementation class.
extern char std_Func_impl_vftable_11;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

struct CallbackCapture
{
    uint64_t field_00;
    uint64_t field_08;
};

struct CallbackImpl
{
    void* vtable;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct CallbackOwner
{
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    CallbackImpl* impl;
};

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Reset_alloc_Workshop_7(CallbackOwner* owner, const CallbackCapture* capture)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &std_Func_impl_vftable_11;
    impl->field_08 = capture->field_00;
    impl->field_10 = capture->field_08;
    owner->impl = impl;
}
}   // namespace ns_std_Func_class_Reset_alloc_Workshop_7

// @f4 0x14022e010
namespace ns_isCollisionEnabled_2_hknpShapeCastQuery_Workshop {
// isCollisionEnabled_2_hknpShapeCastQuery_Workshop: sends a pair of messages to the sender's target through its virtual at +0x28 (kind 2): one built from
// the sender's own key and extra value with the given data, the other from the given key, data and extra value; the
// flag goes over inverted. True when there is no target or the target accepts. The sender, the target and the message
// parts are private stand-ins; fields that are only copied are named by their offsets.

struct MessageKey
{
    uint16_t unknown00;
    uint32_t unknown04;
    uint64_t unknown08;
};

struct MessageData
{
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint32_t unknown18;
};

struct Message
{
    Message(const MessageKey& key, const MessageData& data, void* extra)
        : key00(key.unknown00), key04(key.unknown04), key08(key.unknown08),
          data00(data.unknown00), data08(data.unknown08), data10(data.unknown10), data18(data.unknown18), extra(extra)
    {
    }

    uint16_t key00;
    uint32_t key04;
    uint64_t key08;
    uint64_t data00;
    uint64_t data08;
    uint64_t data10;
    uint32_t data18;
    void* extra;
};

class Target
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual bool unknown028(int kind, bool flag, Message* first, Message* second);
};

struct Sender
{
    bool isCollisionEnabled_2_hknpShapeCastQuery_Workshop(const MessageData& data, void* otherExtra, const MessageKey& otherKey, const MessageData& otherData, bool flag);

    Target* target;
    MessageKey key;
    uint8_t unknown018[0x8];
    void* extra;
};

bool Sender::isCollisionEnabled_2_hknpShapeCastQuery_Workshop(const MessageData& data, void* otherExtra, const MessageKey& otherKey, const MessageData& otherData, bool flag)
{
    if (target)
    {
        Message first(key, data, extra);
        Message second(otherKey, otherData, otherExtra);
        if (!target->unknown028(2, !flag, &first, &second))
            return false;
    }
    return true;
}
}   // namespace ns_isCollisionEnabled_2_hknpShapeCastQuery_Workshop

// @f4 0x14022e0f0
namespace ns_isCollisionEnabled_4_hknpClosestPointsQuery_Workshop {
struct Object;
struct Localm78;
struct Arg1;
struct Arg3;
struct Arg4;
class Type5_0;

struct Object
{
	Type5_0* p0;
	unsigned short u8;
	char pad0a[0x2];
	unsigned int uc;
	unsigned __int64 u10;
	char pad18[0x8];
	unsigned __int64 u20;
};

struct Localm78
{
	unsigned short u0;
	char pad02[0x2];
	unsigned int u4;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned int u28;
	char pad2c[0x4];
	unsigned __int64 u30;
	unsigned short u38;
	char pad3a[0x2];
	unsigned int u3c;
	unsigned __int64 u40;
	unsigned __int64 u48;
	unsigned __int64 u50;
	unsigned __int64 u58;
	unsigned int u60;
	char pad64[0x4];
	unsigned __int64 u68;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned int u18;
};

struct Arg3
{
	unsigned short u0;
	char pad02[0x2];
	unsigned int u4;
	unsigned __int64 u8;
};

struct Arg4
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned int u18;
};

class Type5_0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual unsigned char V5(unsigned int, unsigned char, void*, void*);
};

unsigned char isCollisionEnabled_4_hknpClosestPointsQuery_Workshop(Object* apThis, Arg1* apArg1, unsigned __int64 auiArg2, Arg3* apArg3, Arg4* apArg4, unsigned char auiArg5)
{
	Localm78 kLocalm78;
	Type5_0* v0 = apThis->p0;
	if (v0)
	{
	kLocalm78.u38 = (unsigned short)apThis->u8;
	kLocalm78.u3c = apThis->uc;
	kLocalm78.u40 = apThis->u10;
	kLocalm78.u48 = apArg1->u0;
	kLocalm78.u50 = apArg1->u8;
	kLocalm78.u58 = apArg1->u10;
	kLocalm78.u60 = apArg1->u18;
	kLocalm78.u68 = apThis->u20;
	kLocalm78.u0 = (unsigned short)apArg3->u0;
	kLocalm78.u4 = apArg3->u4;
	kLocalm78.u8 = apArg3->u8;
	kLocalm78.u10 = apArg4->u0;
	kLocalm78.u18 = apArg4->u8;
	kLocalm78.u20 = apArg4->u10;
	kLocalm78.u28 = apArg4->u18;
	kLocalm78.u30 = auiArg2;
	unsigned char r0 = v0->V5(4, !(unsigned char)auiArg5, &kLocalm78.u38, &kLocalm78);
	if (!(unsigned char)r0)
	{
	return (unsigned char)r0;
	}
	}
	return 1;
}
}   // namespace ns_isCollisionEnabled_4_hknpClosestPointsQuery_Workshop

// @f4 0x14022e1e0
namespace ns_hknpCastShapeFuncs_castShapeFunc_hknpCompressedMeshShape_Workshop {
struct CollisionContext;
struct CollisionBody;
struct CollisionInput;
struct ShapeKeyPath;
struct ShapeTagCodec;
struct HitCollector;
struct ContactCollector;

void hknpCompressedMeshShape_castShapeImpl(const CollisionContext* context, const CollisionInput* input,
                  const CollisionBody* queryBody, const CollisionBody* targetBody,
                  const ShapeKeyPath* queryPath, const ShapeKeyPath* targetPath,
                  bool swapped, HitCollector* hits, ContactCollector* contacts);

void hknpCastShapeFuncs_castShapeFunc_hknpCompressedMeshShape_Workshop(const CollisionContext* context, const CollisionInput* input,
                  const CollisionBody* queryBody, const CollisionBody* targetBody,
                  const ShapeKeyPath* queryPath, const ShapeKeyPath* targetPath,
                  const ShapeTagCodec* tagCodec, bool swapped, HitCollector* hits,
                  ContactCollector* contacts)
{
    hknpCompressedMeshShape_castShapeImpl(context, input, queryBody, targetBody, queryPath, targetPath,
                  swapped, hits, contacts);
}
}   // namespace ns_hknpCastShapeFuncs_castShapeFunc_hknpCompressedMeshShape_Workshop

// @f4 0x14022e230
namespace ns_hknpCastShapeFuncs_castShapeFunc_hknpDynamicCompoundShape_Workshop {
void hknpDynamicCompoundShape_castShapeImpl(void* object, void* context, void* source, void* destination, uint64_t value, uint64_t count, uint8_t flag, uint64_t result, uint64_t limit);

void hknpCastShapeFuncs_castShapeFunc_hknpDynamicCompoundShape_Workshop(void* object, void* context, void* source, void* destination, uint64_t value, uint64_t count, uint64_t reserved, uint8_t flag, uint64_t result, uint64_t limit)
{
    hknpDynamicCompoundShape_castShapeImpl(object, context, source, destination, value, count, flag, result, limit);
}
}   // namespace ns_hknpCastShapeFuncs_castShapeFunc_hknpDynamicCompoundShape_Workshop

// @f4 0x14022e280
namespace ns_hknpCastShapeFuncs_castShapeFunc_hknpExternMeshShape_Workshop {
void* hknpExternMeshShape_castShapeImpl(void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, bool a7, void* a8, void* a9);

// Forwards to the full form, dropping the seventh argument.
void* hknpCastShapeFuncs_castShapeFunc_hknpExternMeshShape_Workshop(void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, void* unused, bool a7, void* a8, void* a9)
{
    return hknpExternMeshShape_castShapeImpl(a1, a2, a3, a4, a5, a6, a7, a8, a9);
}
}   // namespace ns_hknpCastShapeFuncs_castShapeFunc_hknpExternMeshShape_Workshop

// @f4 0x14022e2d0
namespace ns_hknpCastShapeFuncs_castShapeFunc_hknpHeightFieldShape_Workshop {
void hknpHeightFieldShape_castShapeImpl(void* object, void* context, void* source, void* destination, uint64_t value, uint64_t count, uint8_t flag, uint64_t result, uint64_t limit);

void hknpCastShapeFuncs_castShapeFunc_hknpHeightFieldShape_Workshop(void* object, void* context, void* source, void* destination, uint64_t value, uint64_t count, uint64_t reserved, uint8_t flag, uint64_t result, uint64_t limit)
{
    hknpHeightFieldShape_castShapeImpl(object, context, source, destination, value, count, flag, result, limit);
}
}   // namespace ns_hknpCastShapeFuncs_castShapeFunc_hknpHeightFieldShape_Workshop

// @f4 0x14022e320
namespace ns_hknpCastShapeFuncs_castShapeFunc_hknpStaticCompoundShape_Workshop {
void hknpStaticCompoundShape_castShapeImpl(void* object, void* context, void* source, void* destination, uint64_t value, uint64_t count, uint8_t flag, uint64_t result, uint64_t limit);

void hknpCastShapeFuncs_castShapeFunc_hknpStaticCompoundShape_Workshop(void* object, void* context, void* source, void* destination, uint64_t value, uint64_t count, uint64_t reserved, uint8_t flag, uint64_t result, uint64_t limit)
{
    hknpStaticCompoundShape_castShapeImpl(object, context, source, destination, value, count, flag, result, limit);
}
}   // namespace ns_hknpCastShapeFuncs_castShapeFunc_hknpStaticCompoundShape_Workshop

// @f4 0x14022e370
namespace ns_hkArrayUtil_construct_hknpBodyCinfo {
void hknpBodyCinfo_ctor_void(uint64_t);

void hkArrayUtil_construct_hknpBodyCinfo(int64_t argument1,uint32_t argument2)

{

  uint64_t value1;

  if (0 < (int)argument2) {

    value1 = (uint64_t)argument2;

    do {

      if (argument1 != 0) {

        hknpBodyCinfo_ctor_void((uint64_t)(argument1));

      }

      argument1 = argument1 + 0x60;

      value1 = value1 - 1;

    } while (value1 != 0);

  }

  return;

}
}   // namespace ns_hkArrayUtil_construct_hknpBodyCinfo

// @f4 0x14022e550
namespace ns_hkArrayUtil_destruct_hknpShapeInstance {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T>; its destructor releases and clears the pointer.  src: reasoned (Havok hkRefPtr)
struct hkRefPtr_14022e550 {
    // Drops the reference.
    ~hkRefPtr_14022e550()
    {
        if (object)
            object->removeReference();
        object = 0;
    }
    hkReferencedObject* object;
};

// An array element holding a reference-counted Havok object.  src: reasoned (size and offset from the loop)
struct HavokReferenceElement {
    uint8_t unk00[0x50];
    hkRefPtr_14022e550 object;
    uint8_t unk58[0x28];
};

// src: reasoned name (destroys count elements, last first, as hkArrayUtil does)
void DestructHavokElements(HavokReferenceElement* elements, int count)
{
    for (int i = count - 1; i >= 0; --i)
        elements[i].~HavokReferenceElement();
}
}   // namespace ns_hkArrayUtil_destruct_hknpShapeInstance

// @f4 0x14022e910
namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_Workshop {
struct hkVector4
{
    __m128 m_quad;
};

struct hkTransform
{
    hkVector4 m_col0;
    hkVector4 m_col1;
    hkVector4 m_col2;
    hkVector4 m_translation;
};

struct QueryFilterData
{
    uint16_t materialId;
    uint32_t collisionFilterInfo;
    uint64_t userData;
};

struct CollisionQuery
{
    uint64_t unk00;
    QueryFilterData filterData;
    uint64_t unk18;
    void* shapeInfo;
    uint64_t unk28;
    uint64_t unk30;
};

extern const hkVector4 g_vectorfConstants_34_m128_f32_0;

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutHitFraction.m_quad = g_vectorfConstants_34_m128_f32_0.m_quad; }

    virtual void reset();
    virtual void addHit(const void* hit);

    int32_t m_hints;
    hkVector4 m_earlyOutHitFraction;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
    {
        m_childCollector = childCollector;
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction.m_quad = m_childCollector->m_earlyOutHitFraction.m_quad;
    }

    virtual void reset();
    virtual void addHit(const void* hit);

    hknpCollisionQueryCollector* m_childCollector;
};

struct CollisionDetector
{
    uint64_t unk00;
    uint64_t unk08;
    void* shapeA;
    void* shapeB;
};

void hknpClosestPointFuncs_compoundVsShape_Workshop(CollisionDetector* detector, CollisionQuery* query, void* targetInfo, void* queryShapeInfo,
                   const QueryFilterData* queryFilterData, void* targetShape, hkTransform* queryToTarget, bool flipped,
                   hknpCollisionQueryCollector* collector);

void hknpClosestPointFuncs_getClosestPointsFlipped_Workshop(CollisionDetector* detector, const CollisionQuery* query, void* queryShape, void* targetShapeInfo,
                   const QueryFilterData* targetFilterData, void* queryInfo, const hkTransform* queryToTarget,
                   bool flipped, hknpCollisionQueryCollector* collector)
{
    hkTransform targetToQuery;
    __m128 c0 = queryToTarget->m_col0.m_quad;
    __m128 c1 = queryToTarget->m_col1.m_quad;
    __m128 c2 = queryToTarget->m_col2.m_quad;
    __m128 lo = _mm_unpacklo_ps(c0, c1);
    __m128 hi = _mm_unpackhi_ps(c0, c1);
    c0 = _mm_movelh_ps(lo, c2);
    hi = _mm_shuffle_ps(hi, c2, _MM_SHUFFLE(3, 2, 1, 0));
    c1 = _mm_movehl_ps(c0, lo);
    c1 = _mm_shuffle_ps(c1, c2, _MM_SHUFFLE(3, 1, 1, 0));
    c2 = hi;
    targetToQuery.m_col0.m_quad = c0;
    targetToQuery.m_col1.m_quad = c1;
    targetToQuery.m_col2.m_quad = c2;

    __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0));
    __m128 t = _mm_xor_ps(queryToTarget->m_translation.m_quad, signMask);
    __m128 x = _mm_shuffle_ps(t, t, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 y = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 z = _mm_shuffle_ps(t, t, _MM_SHUFFLE(2, 2, 2, 2));
    targetToQuery.m_translation.m_quad =
        _mm_add_ps(_mm_add_ps(_mm_mul_ps(x, c0), _mm_mul_ps(y, c1)), _mm_mul_ps(z, c2));

    CollisionQuery flippedQuery = *query;
    flippedQuery.shapeInfo = targetShapeInfo;
    flippedQuery.filterData.materialId = targetFilterData->materialId;
    flippedQuery.filterData.collisionFilterInfo = targetFilterData->collisionFilterInfo;
    flippedQuery.filterData.userData = targetFilterData->userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    std::swap(detector->shapeA, detector->shapeB);

    hknpClosestPointFuncs_compoundVsShape_Workshop(detector, &flippedQuery, queryInfo, query->shapeInfo, &query->filterData,
                  queryShape, &targetToQuery, !flipped, &flippedCollector);

    std::swap(detector->shapeA, detector->shapeB);
}
}   // namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_Workshop

// @f4 0x14022ea90
namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_Workshop_2 {
namespace hkAlgorithm {
template <typename T>
inline void swap(T& a, T& b) {
    T tmp = a;
    a = b;
    b = tmp;
}
}

// Havok math and collision query types (hkTransformf, hknpCollisionQueryCollector,
// hknpFlippedGetClosestPointsQueryCollector)  // src: RTTI
struct hkVector4f {
    __m128 m_quad;
};

struct hkSimdFloat32 {
    __m128 m_real;

    void operator=(const hkSimdFloat32& other) {
        m_real = other.m_real;
    }
};

struct hkRotationf {
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

struct hkTransformf {
    hkRotationf m_rotation;
    hkVector4f m_translation;

    void setInverse(const hkTransformf& t) {
        __m128 col0 = t.m_rotation.m_col0.m_quad;
        __m128 col1 = t.m_rotation.m_col1.m_quad;
        __m128 col2 = t.m_rotation.m_col2.m_quad;

        __m128 lo = _mm_unpacklo_ps(col0, col1);
        __m128 hi = _mm_unpackhi_ps(col0, col1);

        __m128 invCol2 = _mm_shuffle_ps(hi, col2, _MM_SHUFFLE(3, 2, 1, 0));
        __m128 invCol0 = _mm_movelh_ps(lo, col2);
        __m128 invCol1 = _mm_shuffle_ps(_mm_movehl_ps(invCol0, lo), col2, _MM_SHUFFLE(3, 1, 1, 0));

        m_rotation.m_col2.m_quad = invCol2;
        m_rotation.m_col0.m_quad = invCol0;
        m_rotation.m_col1.m_quad = invCol1;

        __m128i signBit = _mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1);
        __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(signBit, _MM_SHUFFLE(0, 0, 0, 0)));
        __m128 negT = _mm_xor_ps(t.m_translation.m_quad, signMask);

        __m128 xxxx = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(0, 0, 0, 0));
        __m128 yyyy = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(1, 1, 1, 1));
        __m128 zzzz = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(2, 2, 2, 2));

        __m128 rx = _mm_mul_ps(invCol0, xxxx);
        __m128 ry = _mm_mul_ps(invCol1, yyyy);
        __m128 rz = _mm_mul_ps(invCol2, zzzz);
        m_translation.m_quad = _mm_add_ps(_mm_add_ps(rx, ry), rz);
    }
};

extern "C" hkSimdFloat32 g_vectorfConstants_34_m128_f32_0;

struct hknpShape;
struct hknpShapeQueryInfo;
struct hknpCollisionQueryContext;

struct hknpShapeKeyInfo {
    uint16_t shapeKeyMask;
    uint32_t shapeKey;
    uint64_t filterData;

    hknpShapeKeyInfo& operator=(const hknpShapeKeyInfo& rhs) {
        shapeKeyMask = rhs.shapeKeyMask;
        shapeKey = rhs.shapeKey;
        filterData = rhs.filterData;
        return *this;
    }
};

struct hknpQueryTargetInfo {
    uint64_t bodyOrFilter;
    hknpShapeKeyInfo keyInfo;
    uint64_t userData;
    const hknpShape* shape;
    uint64_t transformPtr;
    uint64_t extraData;
};

class hknpCollisionQueryCollector {
public:
    hknpCollisionQueryCollector() {
        m_numHits = 0;
        m_earlyOut = g_vectorfConstants_34_m128_f32_0;
    }

    virtual void addHit() {}

    int32_t m_numHits;
    hkSimdFloat32 m_earlyOut;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector {
public:
    explicit hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* child)
        : m_childCollector(child) {
        m_numHits = m_childCollector->m_numHits;
        m_earlyOut = m_childCollector->m_earlyOut;
    }

    hknpCollisionQueryCollector* m_childCollector;
};

extern "C" void hknpCompressedMeshShapeUtil_getClosestPointsToConvex(
    hknpCollisionQueryContext* context,
    const hknpQueryTargetInfo* targetInfo,
    const hknpShapeQueryInfo* queryInfoA,
    const hknpShape* shapeB,
    const hknpShapeKeyInfo* keyInfoB,
    const hknpShapeQueryInfo* queryInfoB,
    const hkTransformf* aTb,
    bool flipped,
    hknpCollisionQueryCollector* collector);

// hknpCollisionQueryContext::getClosestPointsFlipped  // src: reasoned
struct hknpCollisionQueryContext {
    uint64_t headerWord00;
    uint64_t headerWord08;
    void* targetDataA;
    void* targetDataB;

    void hknpClosestPointFuncs_getClosestPointsFlipped_Workshop_2(
        const hknpQueryTargetInfo* targetInfoA,
        const hknpShapeQueryInfo* queryInfoA,
        const hknpShape* shapeB,
        const hknpShapeKeyInfo* keyInfoB,
        const hknpShapeQueryInfo* queryInfoB,
        const hkTransformf* aTb,
        bool flipped,
        hknpCollisionQueryCollector* collector);
};

void hknpCollisionQueryContext::hknpClosestPointFuncs_getClosestPointsFlipped_Workshop_2(
    const hknpQueryTargetInfo* targetInfoA,
    const hknpShapeQueryInfo* queryInfoA,
    const hknpShape* shapeB,
    const hknpShapeKeyInfo* keyInfoB,
    const hknpShapeQueryInfo* queryInfoB,
    const hkTransformf* aTb,
    bool flipped,
    hknpCollisionQueryCollector* collector) {
    hkTransformf bTa;
    bTa.setInverse(*aTb);

    hknpQueryTargetInfo targetInfoB = *targetInfoA;
    targetInfoB.shape = shapeB;
    targetInfoB.keyInfo = *keyInfoB;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    hkAlgorithm::swap(targetDataA, targetDataB);

    hknpCompressedMeshShapeUtil_getClosestPointsToConvex(
        this,
        &targetInfoB,
        queryInfoB,
        targetInfoA->shape,
        &targetInfoA->keyInfo,
        queryInfoA,
        &bTa,
        !flipped,
        &flippedCollector);

    hkAlgorithm::swap(targetDataA, targetDataB);
}
}   // namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_Workshop_2

// @f4 0x14022ec10
namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_Workshop_3 {
namespace hkAlgorithm {
template <typename T>
inline void swap(T& a, T& b) {
    T tmp = a;
    a = b;
    b = tmp;
}
}

// Havok math and collision query types (hkTransformf, hknpCollisionQueryCollector,
// hknpFlippedGetClosestPointsQueryCollector)  // src: RTTI
struct hkVector4f {
    __m128 m_quad;
};

struct hkSimdFloat32 {
    __m128 m_real;

    void operator=(const hkSimdFloat32& other) {
        m_real = other.m_real;
    }
};

struct hkRotationf {
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

struct hkTransformf {
    hkRotationf m_rotation;
    hkVector4f m_translation;

    void setInverse(const hkTransformf& t) {
        __m128 col0 = t.m_rotation.m_col0.m_quad;
        __m128 col1 = t.m_rotation.m_col1.m_quad;
        __m128 col2 = t.m_rotation.m_col2.m_quad;

        __m128 lo = _mm_unpacklo_ps(col0, col1);
        __m128 hi = _mm_unpackhi_ps(col0, col1);

        __m128 invCol2 = _mm_shuffle_ps(hi, col2, _MM_SHUFFLE(3, 2, 1, 0));
        __m128 invCol0 = _mm_movelh_ps(lo, col2);
        __m128 invCol1 = _mm_shuffle_ps(_mm_movehl_ps(invCol0, lo), col2, _MM_SHUFFLE(3, 1, 1, 0));

        m_rotation.m_col2.m_quad = invCol2;
        m_rotation.m_col0.m_quad = invCol0;
        m_rotation.m_col1.m_quad = invCol1;

        __m128i signBit = _mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1);
        __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(signBit, _MM_SHUFFLE(0, 0, 0, 0)));
        __m128 negT = _mm_xor_ps(t.m_translation.m_quad, signMask);

        __m128 xxxx = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(0, 0, 0, 0));
        __m128 yyyy = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(1, 1, 1, 1));
        __m128 zzzz = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(2, 2, 2, 2));

        __m128 rx = _mm_mul_ps(invCol0, xxxx);
        __m128 ry = _mm_mul_ps(invCol1, yyyy);
        __m128 rz = _mm_mul_ps(invCol2, zzzz);
        m_translation.m_quad = _mm_add_ps(_mm_add_ps(rx, ry), rz);
    }
};

extern "C" hkSimdFloat32 g_vectorfConstants_34_m128_f32_0;

struct hknpShape;
struct hknpShapeQueryInfo;
struct hknpCollisionQueryContext;

struct hknpShapeKeyInfo {
    uint16_t shapeKeyMask;
    uint32_t shapeKey;
    uint64_t filterData;

    hknpShapeKeyInfo& operator=(const hknpShapeKeyInfo& rhs) {
        shapeKeyMask = rhs.shapeKeyMask;
        shapeKey = rhs.shapeKey;
        filterData = rhs.filterData;
        return *this;
    }
};

struct hknpQueryTargetInfo {
    uint64_t bodyOrFilter;
    hknpShapeKeyInfo keyInfo;
    uint64_t userData;
    const hknpShape* shape;
    uint64_t transformPtr;
    uint64_t extraData;
};

class hknpCollisionQueryCollector {
public:
    hknpCollisionQueryCollector() {
        m_numHits = 0;
        m_earlyOut = g_vectorfConstants_34_m128_f32_0;
    }

    virtual void addHit() {}

    int32_t m_numHits;
    hkSimdFloat32 m_earlyOut;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector {
public:
    explicit hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* child)
        : m_childCollector(child) {
        m_numHits = m_childCollector->m_numHits;
        m_earlyOut = m_childCollector->m_earlyOut;
    }

    hknpCollisionQueryCollector* m_childCollector;
};

extern "C" void hknpDynamicCompoundShape_getClosestPointsImpl(
    hknpCollisionQueryContext* context,
    const hknpQueryTargetInfo* targetInfo,
    const hknpShapeQueryInfo* queryInfoA,
    const hknpShape* shapeB,
    const hknpShapeKeyInfo* keyInfoB,
    const hknpShapeQueryInfo* queryInfoB,
    const hkTransformf* aTb,
    bool flipped,
    hknpCollisionQueryCollector* collector);

// hknpCollisionQueryContext::getClosestPointsFlipped  // src: reasoned
struct hknpCollisionQueryContext {
    uint64_t headerWord00;
    uint64_t headerWord08;
    void* targetDataA;
    void* targetDataB;

    void hknpClosestPointFuncs_getClosestPointsFlipped_Workshop_3(
        const hknpQueryTargetInfo* targetInfoA,
        const hknpShapeQueryInfo* queryInfoA,
        const hknpShape* shapeB,
        const hknpShapeKeyInfo* keyInfoB,
        const hknpShapeQueryInfo* queryInfoB,
        const hkTransformf* aTb,
        bool flipped,
        hknpCollisionQueryCollector* collector);
};

void hknpCollisionQueryContext::hknpClosestPointFuncs_getClosestPointsFlipped_Workshop_3(
    const hknpQueryTargetInfo* targetInfoA,
    const hknpShapeQueryInfo* queryInfoA,
    const hknpShape* shapeB,
    const hknpShapeKeyInfo* keyInfoB,
    const hknpShapeQueryInfo* queryInfoB,
    const hkTransformf* aTb,
    bool flipped,
    hknpCollisionQueryCollector* collector) {
    hkTransformf bTa;
    bTa.setInverse(*aTb);

    hknpQueryTargetInfo targetInfoB = *targetInfoA;
    targetInfoB.shape = shapeB;
    targetInfoB.keyInfo = *keyInfoB;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    hkAlgorithm::swap(targetDataA, targetDataB);

    hknpDynamicCompoundShape_getClosestPointsImpl(
        this,
        &targetInfoB,
        queryInfoB,
        targetInfoA->shape,
        &targetInfoA->keyInfo,
        queryInfoA,
        &bTa,
        !flipped,
        &flippedCollector);

    hkAlgorithm::swap(targetDataA, targetDataB);
}
}   // namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_Workshop_3

// @f4 0x14022ed90
namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_Workshop_4 {
namespace hkAlgorithm {
template <typename T>
inline void swap(T& a, T& b) {
    T tmp = a;
    a = b;
    b = tmp;
}
}

// Havok math and collision query types (hkTransformf, hknpCollisionQueryCollector,
// hknpFlippedGetClosestPointsQueryCollector)  // src: RTTI
struct hkVector4f {
    __m128 m_quad;
};

struct hkSimdFloat32 {
    __m128 m_real;

    void operator=(const hkSimdFloat32& other) {
        m_real = other.m_real;
    }
};

struct hkRotationf {
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

struct hkTransformf {
    hkRotationf m_rotation;
    hkVector4f m_translation;

    void setInverse(const hkTransformf& t) {
        __m128 col0 = t.m_rotation.m_col0.m_quad;
        __m128 col1 = t.m_rotation.m_col1.m_quad;
        __m128 col2 = t.m_rotation.m_col2.m_quad;

        __m128 lo = _mm_unpacklo_ps(col0, col1);
        __m128 hi = _mm_unpackhi_ps(col0, col1);

        __m128 invCol2 = _mm_shuffle_ps(hi, col2, _MM_SHUFFLE(3, 2, 1, 0));
        __m128 invCol0 = _mm_movelh_ps(lo, col2);
        __m128 invCol1 = _mm_shuffle_ps(_mm_movehl_ps(invCol0, lo), col2, _MM_SHUFFLE(3, 1, 1, 0));

        m_rotation.m_col2.m_quad = invCol2;
        m_rotation.m_col0.m_quad = invCol0;
        m_rotation.m_col1.m_quad = invCol1;

        __m128i signBit = _mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1);
        __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(signBit, _MM_SHUFFLE(0, 0, 0, 0)));
        __m128 negT = _mm_xor_ps(t.m_translation.m_quad, signMask);

        __m128 xxxx = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(0, 0, 0, 0));
        __m128 yyyy = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(1, 1, 1, 1));
        __m128 zzzz = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(2, 2, 2, 2));

        __m128 rx = _mm_mul_ps(invCol0, xxxx);
        __m128 ry = _mm_mul_ps(invCol1, yyyy);
        __m128 rz = _mm_mul_ps(invCol2, zzzz);
        m_translation.m_quad = _mm_add_ps(_mm_add_ps(rx, ry), rz);
    }
};

extern "C" hkSimdFloat32 g_vectorfConstants_34_m128_f32_0;

struct hknpShape;
struct hknpShapeQueryInfo;
struct hknpCollisionQueryContext;

struct hknpShapeKeyInfo {
    uint16_t shapeKeyMask;
    uint32_t shapeKey;
    uint64_t filterData;

    hknpShapeKeyInfo& operator=(const hknpShapeKeyInfo& rhs) {
        shapeKeyMask = rhs.shapeKeyMask;
        shapeKey = rhs.shapeKey;
        filterData = rhs.filterData;
        return *this;
    }
};

struct hknpQueryTargetInfo {
    uint64_t bodyOrFilter;
    hknpShapeKeyInfo keyInfo;
    uint64_t userData;
    const hknpShape* shape;
    uint64_t transformPtr;
    uint64_t extraData;
};

class hknpCollisionQueryCollector {
public:
    hknpCollisionQueryCollector() {
        m_numHits = 0;
        m_earlyOut = g_vectorfConstants_34_m128_f32_0;
    }

    virtual void addHit() {}

    int32_t m_numHits;
    hkSimdFloat32 m_earlyOut;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector {
public:
    explicit hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* child)
        : m_childCollector(child) {
        m_numHits = m_childCollector->m_numHits;
        m_earlyOut = m_childCollector->m_earlyOut;
    }

    hknpCollisionQueryCollector* m_childCollector;
};

extern "C" void hknpExternMeshShapeUtil_getClosestPointsToConvex(
    hknpCollisionQueryContext* context,
    const hknpQueryTargetInfo* targetInfo,
    const hknpShapeQueryInfo* queryInfoA,
    const hknpShape* shapeB,
    const hknpShapeKeyInfo* keyInfoB,
    const hknpShapeQueryInfo* queryInfoB,
    const hkTransformf* aTb,
    bool flipped,
    hknpCollisionQueryCollector* collector);

// hknpCollisionQueryContext::getClosestPointsFlipped  // src: reasoned
struct hknpCollisionQueryContext {
    uint64_t headerWord00;
    uint64_t headerWord08;
    void* targetDataA;
    void* targetDataB;

    void hknpClosestPointFuncs_getClosestPointsFlipped_Workshop_4(
        const hknpQueryTargetInfo* targetInfoA,
        const hknpShapeQueryInfo* queryInfoA,
        const hknpShape* shapeB,
        const hknpShapeKeyInfo* keyInfoB,
        const hknpShapeQueryInfo* queryInfoB,
        const hkTransformf* aTb,
        bool flipped,
        hknpCollisionQueryCollector* collector);
};

void hknpCollisionQueryContext::hknpClosestPointFuncs_getClosestPointsFlipped_Workshop_4(
    const hknpQueryTargetInfo* targetInfoA,
    const hknpShapeQueryInfo* queryInfoA,
    const hknpShape* shapeB,
    const hknpShapeKeyInfo* keyInfoB,
    const hknpShapeQueryInfo* queryInfoB,
    const hkTransformf* aTb,
    bool flipped,
    hknpCollisionQueryCollector* collector) {
    hkTransformf bTa;
    bTa.setInverse(*aTb);

    hknpQueryTargetInfo targetInfoB = *targetInfoA;
    targetInfoB.shape = shapeB;
    targetInfoB.keyInfo = *keyInfoB;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    hkAlgorithm::swap(targetDataA, targetDataB);

    hknpExternMeshShapeUtil_getClosestPointsToConvex(
        this,
        &targetInfoB,
        queryInfoB,
        targetInfoA->shape,
        &targetInfoA->keyInfo,
        queryInfoA,
        &bTa,
        !flipped,
        &flippedCollector);

    hkAlgorithm::swap(targetDataA, targetDataB);
}
}   // namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_Workshop_4

// @f4 0x14022ef10
namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_Workshop_5 {
namespace hkAlgorithm
{
template <typename T>
inline void swap( T& a, T& b )
{
    T tmp = a;
    a = b;
    b = tmp;
}
}

struct hkVector4f // src: RTTI
{
    __m128 m_quad;
};

struct hkSimdFloat32 // src: RTTI
{
    __m128 m_real;

    void operator=( const hkSimdFloat32& other )
    {
        m_real = other.m_real;
    }
};

struct hkRotationf // src: RTTI
{
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

struct hkTransformf // src: RTTI
{
    hkRotationf m_rotation;
    hkVector4f m_translation;

    void setInverse( const hkTransformf& t )
    {
        __m128 col0 = t.m_rotation.m_col0.m_quad;
        __m128 col1 = t.m_rotation.m_col1.m_quad;
        __m128 col2 = t.m_rotation.m_col2.m_quad;

        __m128 lo = _mm_unpacklo_ps( col0, col1 );
        __m128 hi = _mm_unpackhi_ps( col0, col1 );

        __m128 invCol2 = _mm_shuffle_ps( hi, col2, _MM_SHUFFLE( 3, 2, 1, 0 ) );
        __m128 invCol0 = _mm_movelh_ps( lo, col2 );
        __m128 invCol1 = _mm_shuffle_ps( _mm_movehl_ps( invCol0, lo ), col2, _MM_SHUFFLE( 3, 1, 1, 0 ) );

        m_rotation.m_col2.m_quad = invCol2;
        m_rotation.m_col0.m_quad = invCol0;
        m_rotation.m_col1.m_quad = invCol1;

        __m128i signBit = _mm_insert_epi16( _mm_setzero_si128(), 0x8000, 1 );
        __m128 signMask = _mm_castsi128_ps( _mm_shuffle_epi32( signBit, _MM_SHUFFLE( 0, 0, 0, 0 ) ) );
        __m128 negT = _mm_xor_ps( t.m_translation.m_quad, signMask );

        __m128 xxxx = _mm_shuffle_ps( negT, negT, _MM_SHUFFLE( 0, 0, 0, 0 ) );
        __m128 yyyy = _mm_shuffle_ps( negT, negT, _MM_SHUFFLE( 1, 1, 1, 1 ) );
        __m128 zzzz = _mm_shuffle_ps( negT, negT, _MM_SHUFFLE( 2, 2, 2, 2 ) );

        __m128 rx = _mm_mul_ps( invCol0, xxxx );
        __m128 ry = _mm_mul_ps( invCol1, yyyy );
        __m128 rz = _mm_mul_ps( invCol2, zzzz );
        m_translation.m_quad = _mm_add_ps( _mm_add_ps( rx, ry ), rz );
    }
};

extern "C" hkSimdFloat32 g_vectorfConstants_34_m128_f32_0;

struct hknpShape;
struct hknpShapeQueryInfo;
struct hknpCollisionQueryContext;

struct hknpShapeKeyInfo // src: reasoned
{
    uint16_t shapeKeyMask;
    uint32_t shapeKey;
    uint64_t filterData;

    hknpShapeKeyInfo& operator=( const hknpShapeKeyInfo& rhs )
    {
        shapeKeyMask = rhs.shapeKeyMask;
        shapeKey = rhs.shapeKey;
        filterData = rhs.filterData;
        return *this;
    }
};

struct hknpQueryTargetInfo // src: reasoned
{
    uint64_t bodyOrFilter;
    hknpShapeKeyInfo keyInfo;
    uint64_t userData;
    const hknpShape* shape;
    uint64_t transformPtr;
    uint64_t extraData;
};

class hknpCollisionQueryCollector // src: RTTI
{
public:
    hknpCollisionQueryCollector()
    {
        m_numHits = 0;
        m_earlyOut = g_vectorfConstants_34_m128_f32_0;
    }

    virtual void addHit() {}

    int32_t m_numHits;
    hkSimdFloat32 m_earlyOut;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector // src: RTTI
{
public:
    explicit hknpFlippedGetClosestPointsQueryCollector( hknpCollisionQueryCollector* child )
        : m_childCollector( child )
    {
        m_numHits = m_childCollector->m_numHits;
        m_earlyOut = m_childCollector->m_earlyOut;
    }

    hknpCollisionQueryCollector* m_childCollector;
};

extern "C" void hknpHeightFieldShape_getClosestPointsImpl(
    hknpCollisionQueryContext* context,
    const hknpQueryTargetInfo* targetInfo,
    const hknpShapeQueryInfo* queryInfoA,
    const hknpShape* shapeB,
    const hknpShapeKeyInfo* keyInfoB,
    const hknpShapeQueryInfo* queryInfoB,
    const hkTransformf* aTb,
    bool flipped,
    hknpCollisionQueryCollector* collector );

struct hknpCollisionQueryContext // src: reasoned
{
    uint64_t headerWord00;
    uint64_t headerWord08;
    void* targetDataA;
    void* targetDataB;

    void hknpClosestPointFuncs_getClosestPointsFlipped_Workshop_5(
        const hknpQueryTargetInfo* targetInfoA,
        const hknpShapeQueryInfo* queryInfoA,
        const hknpShape* shapeB,
        const hknpShapeKeyInfo* keyInfoB,
        const hknpShapeQueryInfo* queryInfoB,
        const hkTransformf* aTb,
        bool flipped,
        hknpCollisionQueryCollector* collector );
};

void hknpCollisionQueryContext::hknpClosestPointFuncs_getClosestPointsFlipped_Workshop_5(
    const hknpQueryTargetInfo* targetInfoA,
    const hknpShapeQueryInfo* queryInfoA,
    const hknpShape* shapeB,
    const hknpShapeKeyInfo* keyInfoB,
    const hknpShapeQueryInfo* queryInfoB,
    const hkTransformf* aTb,
    bool flipped,
    hknpCollisionQueryCollector* collector )
{
    hkTransformf bTa;
    bTa.setInverse( *aTb );

    hknpQueryTargetInfo targetInfoB = *targetInfoA;
    targetInfoB.shape = shapeB;
    targetInfoB.keyInfo = *keyInfoB;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector( collector );

    hkAlgorithm::swap( targetDataA, targetDataB );

    hknpHeightFieldShape_getClosestPointsImpl(
        this,
        &targetInfoB,
        queryInfoB,
        targetInfoA->shape,
        &targetInfoA->keyInfo,
        queryInfoA,
        &bTa,
        !flipped,
        &flippedCollector );

    hkAlgorithm::swap( targetDataA, targetDataB );
}
}   // namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_Workshop_5

// @f4 0x14022f090
namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_Workshop_6 {
namespace hkAlgorithm
{
template <typename T>
inline void swap( T& a, T& b )
{
    T tmp = a;
    a = b;
    b = tmp;
}
}

struct hkVector4f // src: RTTI
{
    __m128 m_quad;
};

struct hkSimdFloat32 // src: RTTI
{
    __m128 m_real;

    void operator=( const hkSimdFloat32& other )
    {
        m_real = other.m_real;
    }
};

struct hkRotationf // src: RTTI
{
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

struct hkTransformf // src: RTTI
{
    hkRotationf m_rotation;
    hkVector4f m_translation;

    void setInverse( const hkTransformf& t )
    {
        __m128 col0 = t.m_rotation.m_col0.m_quad;
        __m128 col1 = t.m_rotation.m_col1.m_quad;
        __m128 col2 = t.m_rotation.m_col2.m_quad;

        __m128 lo = _mm_unpacklo_ps( col0, col1 );
        __m128 hi = _mm_unpackhi_ps( col0, col1 );

        __m128 invCol2 = _mm_shuffle_ps( hi, col2, _MM_SHUFFLE( 3, 2, 1, 0 ) );
        __m128 invCol0 = _mm_movelh_ps( lo, col2 );
        __m128 invCol1 = _mm_shuffle_ps( _mm_movehl_ps( invCol0, lo ), col2, _MM_SHUFFLE( 3, 1, 1, 0 ) );

        m_rotation.m_col2.m_quad = invCol2;
        m_rotation.m_col0.m_quad = invCol0;
        m_rotation.m_col1.m_quad = invCol1;

        __m128i signBit = _mm_insert_epi16( _mm_setzero_si128(), 0x8000, 1 );
        __m128 signMask = _mm_castsi128_ps( _mm_shuffle_epi32( signBit, _MM_SHUFFLE( 0, 0, 0, 0 ) ) );
        __m128 negT = _mm_xor_ps( t.m_translation.m_quad, signMask );

        __m128 xxxx = _mm_shuffle_ps( negT, negT, _MM_SHUFFLE( 0, 0, 0, 0 ) );
        __m128 yyyy = _mm_shuffle_ps( negT, negT, _MM_SHUFFLE( 1, 1, 1, 1 ) );
        __m128 zzzz = _mm_shuffle_ps( negT, negT, _MM_SHUFFLE( 2, 2, 2, 2 ) );

        __m128 rx = _mm_mul_ps( invCol0, xxxx );
        __m128 ry = _mm_mul_ps( invCol1, yyyy );
        __m128 rz = _mm_mul_ps( invCol2, zzzz );
        m_translation.m_quad = _mm_add_ps( _mm_add_ps( rx, ry ), rz );
    }
};

extern "C" hkSimdFloat32 g_vectorfConstants_34_m128_f32_0;

struct hknpShape;
struct hknpShapeQueryInfo;
struct hknpCollisionQueryContext;

struct hknpShapeKeyInfo // src: reasoned
{
    uint16_t shapeKeyMask;
    uint32_t shapeKey;
    uint64_t filterData;

    hknpShapeKeyInfo& operator=( const hknpShapeKeyInfo& rhs )
    {
        shapeKeyMask = rhs.shapeKeyMask;
        shapeKey = rhs.shapeKey;
        filterData = rhs.filterData;
        return *this;
    }
};

struct hknpQueryTargetInfo // src: reasoned
{
    uint64_t bodyOrFilter;
    hknpShapeKeyInfo keyInfo;
    uint64_t userData;
    const hknpShape* shape;
    uint64_t transformPtr;
    uint64_t extraData;
};

class hknpCollisionQueryCollector // src: RTTI
{
public:
    hknpCollisionQueryCollector()
    {
        m_numHits = 0;
        m_earlyOut = g_vectorfConstants_34_m128_f32_0;
    }

    virtual void addHit() {}

    int32_t m_numHits;
    hkSimdFloat32 m_earlyOut;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector // src: RTTI
{
public:
    explicit hknpFlippedGetClosestPointsQueryCollector( hknpCollisionQueryCollector* child )
        : m_childCollector( child )
    {
        m_numHits = m_childCollector->m_numHits;
        m_earlyOut = m_childCollector->m_earlyOut;
    }

    hknpCollisionQueryCollector* m_childCollector;
};

extern "C" void hknpStaticCompoundShape_getClosestPointsImpl(
    hknpCollisionQueryContext* context,
    const hknpQueryTargetInfo* targetInfo,
    const hknpShapeQueryInfo* queryInfoA,
    const hknpShape* shapeB,
    const hknpShapeKeyInfo* keyInfoB,
    const hknpShapeQueryInfo* queryInfoB,
    const hkTransformf* aTb,
    bool flipped,
    hknpCollisionQueryCollector* collector );

struct hknpCollisionQueryContext // src: reasoned
{
    uint64_t headerWord00;
    uint64_t headerWord08;
    void* targetDataA;
    void* targetDataB;

    void hknpClosestPointFuncs_getClosestPointsFlipped_Workshop_6(
        const hknpQueryTargetInfo* targetInfoA,
        const hknpShapeQueryInfo* queryInfoA,
        const hknpShape* shapeB,
        const hknpShapeKeyInfo* keyInfoB,
        const hknpShapeQueryInfo* queryInfoB,
        const hkTransformf* aTb,
        bool flipped,
        hknpCollisionQueryCollector* collector );
};

void hknpCollisionQueryContext::hknpClosestPointFuncs_getClosestPointsFlipped_Workshop_6(
    const hknpQueryTargetInfo* targetInfoA,
    const hknpShapeQueryInfo* queryInfoA,
    const hknpShape* shapeB,
    const hknpShapeKeyInfo* keyInfoB,
    const hknpShapeQueryInfo* queryInfoB,
    const hkTransformf* aTb,
    bool flipped,
    hknpCollisionQueryCollector* collector )
{
    hkTransformf bTa;
    bTa.setInverse( *aTb );

    hknpQueryTargetInfo targetInfoB = *targetInfoA;
    targetInfoB.shape = shapeB;
    targetInfoB.keyInfo = *keyInfoB;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector( collector );

    hkAlgorithm::swap( targetDataA, targetDataB );

    hknpStaticCompoundShape_getClosestPointsImpl(
        this,
        &targetInfoB,
        queryInfoB,
        targetInfoA->shape,
        &targetInfoA->keyInfo,
        queryInfoA,
        &bTa,
        !flipped,
        &flippedCollector );

    hkAlgorithm::swap( targetDataA, targetDataB );
}
}   // namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_Workshop_6

// @f4 0x14022f210
namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_Workshop_7 {
namespace hkAlgorithm {
template <typename T>
inline void swap(T& a, T& b) {
    T tmp = a;
    a = b;
    b = tmp;
}
}

// Havok math and collision query types (hkTransformf, hknpCollisionQueryCollector,
// hknpFlippedGetClosestPointsQueryCollector)  // src: RTTI
struct hkVector4f {
    __m128 m_quad;
};

struct hkSimdFloat32 {
    __m128 m_real;

    void operator=(const hkSimdFloat32& other) {
        m_real = other.m_real;
    }
};

struct hkRotationf {
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

struct hkTransformf {
    hkRotationf m_rotation;
    hkVector4f m_translation;

    void setInverse(const hkTransformf& t) {
        __m128 col0 = t.m_rotation.m_col0.m_quad;
        __m128 col1 = t.m_rotation.m_col1.m_quad;
        __m128 col2 = t.m_rotation.m_col2.m_quad;

        __m128 lo = _mm_unpacklo_ps(col0, col1);
        __m128 hi = _mm_unpackhi_ps(col0, col1);

        __m128 invCol2 = _mm_shuffle_ps(hi, col2, _MM_SHUFFLE(3, 2, 1, 0));
        __m128 invCol0 = _mm_movelh_ps(lo, col2);
        __m128 invCol1 = _mm_shuffle_ps(_mm_movehl_ps(invCol0, lo), col2, _MM_SHUFFLE(3, 1, 1, 0));

        m_rotation.m_col2.m_quad = invCol2;
        m_rotation.m_col0.m_quad = invCol0;
        m_rotation.m_col1.m_quad = invCol1;

        __m128i signBit = _mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1);
        __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(signBit, _MM_SHUFFLE(0, 0, 0, 0)));
        __m128 negT = _mm_xor_ps(t.m_translation.m_quad, signMask);

        __m128 xxxx = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(0, 0, 0, 0));
        __m128 yyyy = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(1, 1, 1, 1));
        __m128 zzzz = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(2, 2, 2, 2));

        __m128 rx = _mm_mul_ps(invCol0, xxxx);
        __m128 ry = _mm_mul_ps(invCol1, yyyy);
        __m128 rz = _mm_mul_ps(invCol2, zzzz);
        m_translation.m_quad = _mm_add_ps(_mm_add_ps(rx, ry), rz);
    }
};

extern "C" hkSimdFloat32 g_vectorfConstants_34_m128_f32_0;

struct hknpShape;
struct hknpShapeQueryInfo;
struct hknpCollisionQueryContext;

struct hknpShapeKeyInfo {
    uint16_t shapeKeyMask;
    uint32_t shapeKey;
    uint64_t filterData;

    hknpShapeKeyInfo& operator=(const hknpShapeKeyInfo& rhs) {
        shapeKeyMask = rhs.shapeKeyMask;
        shapeKey = rhs.shapeKey;
        filterData = rhs.filterData;
        return *this;
    }
};

struct hknpQueryTargetInfo {
    uint64_t bodyOrFilter;
    hknpShapeKeyInfo keyInfo;
    uint64_t userData;
    const hknpShape* shape;
    uint64_t transformPtr;
    uint64_t extraData;
};

class hknpCollisionQueryCollector {
public:
    hknpCollisionQueryCollector() {
        m_numHits = 0;
        m_earlyOut = g_vectorfConstants_34_m128_f32_0;
    }

    virtual void addHit() {}

    int32_t m_numHits;
    hkSimdFloat32 m_earlyOut;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector {
public:
    explicit hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* child)
        : m_childCollector(child) {
        m_numHits = m_childCollector->m_numHits;
        m_earlyOut = m_childCollector->m_earlyOut;
    }

    hknpCollisionQueryCollector* m_childCollector;
};

extern "C" void hknpClosestPointFuncs_externMeshVsShape_Workshop(
    hknpCollisionQueryContext* context,
    const hknpQueryTargetInfo* targetInfo,
    const hknpShapeQueryInfo* queryInfoA,
    const hknpShape* shapeB,
    const hknpShapeKeyInfo* keyInfoB,
    const hknpShapeQueryInfo* queryInfoB,
    const hkTransformf* aTb,
    bool flipped,
    hknpCollisionQueryCollector* collector);

// hknpCollisionQueryContext::getClosestPointsFlipped  // src: reasoned
struct hknpCollisionQueryContext {
    uint64_t headerWord00;
    uint64_t headerWord08;
    void* targetDataA;
    void* targetDataB;

    void hknpClosestPointFuncs_getClosestPointsFlipped_Workshop_7(
        const hknpQueryTargetInfo* targetInfoA,
        const hknpShapeQueryInfo* queryInfoA,
        const hknpShape* shapeB,
        const hknpShapeKeyInfo* keyInfoB,
        const hknpShapeQueryInfo* queryInfoB,
        const hkTransformf* aTb,
        bool flipped,
        hknpCollisionQueryCollector* collector);
};

void hknpCollisionQueryContext::hknpClosestPointFuncs_getClosestPointsFlipped_Workshop_7(
    const hknpQueryTargetInfo* targetInfoA,
    const hknpShapeQueryInfo* queryInfoA,
    const hknpShape* shapeB,
    const hknpShapeKeyInfo* keyInfoB,
    const hknpShapeQueryInfo* queryInfoB,
    const hkTransformf* aTb,
    bool flipped,
    hknpCollisionQueryCollector* collector) {
    hkTransformf bTa;
    bTa.setInverse(*aTb);

    hknpQueryTargetInfo targetInfoB = *targetInfoA;
    targetInfoB.shape = shapeB;
    targetInfoB.keyInfo = *keyInfoB;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    hkAlgorithm::swap(targetDataA, targetDataB);

    hknpClosestPointFuncs_externMeshVsShape_Workshop(
        this,
        &targetInfoB,
        queryInfoB,
        targetInfoA->shape,
        &targetInfoA->keyInfo,
        queryInfoA,
        &bTa,
        !flipped,
        &flippedCollector);

    hkAlgorithm::swap(targetDataA, targetDataB);
}
}   // namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_Workshop_7

// @f4 0x14022f390
namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_Workshop_8 {
namespace hkAlgorithm
{
template <typename T>
inline void swap( T& a, T& b )
{
    T tmp = a;
    a = b;
    b = tmp;
}
}

struct hkVector4f // src: RTTI
{
    __m128 m_quad;
};

struct hkSimdFloat32 // src: RTTI
{
    __m128 m_real;

    void operator=( const hkSimdFloat32& other )
    {
        m_real = other.m_real;
    }
};

struct hkRotationf // src: RTTI
{
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

struct hkTransformf // src: RTTI
{
    hkRotationf m_rotation;
    hkVector4f m_translation;

    void setInverse( const hkTransformf& t )
    {
        __m128 col0 = t.m_rotation.m_col0.m_quad;
        __m128 col1 = t.m_rotation.m_col1.m_quad;
        __m128 col2 = t.m_rotation.m_col2.m_quad;

        __m128 lo = _mm_unpacklo_ps( col0, col1 );
        __m128 hi = _mm_unpackhi_ps( col0, col1 );

        __m128 invCol2 = _mm_shuffle_ps( hi, col2, _MM_SHUFFLE( 3, 2, 1, 0 ) );
        __m128 invCol0 = _mm_movelh_ps( lo, col2 );
        __m128 invCol1 = _mm_shuffle_ps( _mm_movehl_ps( invCol0, lo ), col2, _MM_SHUFFLE( 3, 1, 1, 0 ) );

        m_rotation.m_col2.m_quad = invCol2;
        m_rotation.m_col0.m_quad = invCol0;
        m_rotation.m_col1.m_quad = invCol1;

        __m128i signBit = _mm_insert_epi16( _mm_setzero_si128(), 0x8000, 1 );
        __m128 signMask = _mm_castsi128_ps( _mm_shuffle_epi32( signBit, _MM_SHUFFLE( 0, 0, 0, 0 ) ) );
        __m128 negT = _mm_xor_ps( t.m_translation.m_quad, signMask );

        __m128 xxxx = _mm_shuffle_ps( negT, negT, _MM_SHUFFLE( 0, 0, 0, 0 ) );
        __m128 yyyy = _mm_shuffle_ps( negT, negT, _MM_SHUFFLE( 1, 1, 1, 1 ) );
        __m128 zzzz = _mm_shuffle_ps( negT, negT, _MM_SHUFFLE( 2, 2, 2, 2 ) );

        __m128 rx = _mm_mul_ps( invCol0, xxxx );
        __m128 ry = _mm_mul_ps( invCol1, yyyy );
        __m128 rz = _mm_mul_ps( invCol2, zzzz );
        m_translation.m_quad = _mm_add_ps( _mm_add_ps( rx, ry ), rz );
    }
};

extern "C" hkSimdFloat32 g_vectorfConstants_34_m128_f32_0;

struct hknpShape;
struct hknpShapeQueryInfo;
struct hknpCollisionQueryContext;

struct hknpShapeKeyInfo // src: reasoned
{
    uint16_t shapeKeyMask;
    uint32_t shapeKey;
    uint64_t filterData;

    hknpShapeKeyInfo& operator=( const hknpShapeKeyInfo& rhs )
    {
        shapeKeyMask = rhs.shapeKeyMask;
        shapeKey = rhs.shapeKey;
        filterData = rhs.filterData;
        return *this;
    }
};

struct hknpQueryTargetInfo // src: reasoned
{
    uint64_t bodyOrFilter;
    hknpShapeKeyInfo keyInfo;
    uint64_t userData;
    const hknpShape* shape;
    uint64_t transformPtr;
    uint64_t extraData;
};

class hknpCollisionQueryCollector // src: RTTI
{
public:
    hknpCollisionQueryCollector()
    {
        m_numHits = 0;
        m_earlyOut = g_vectorfConstants_34_m128_f32_0;
    }

    virtual void addHit() {}

    int32_t m_numHits;
    hkSimdFloat32 m_earlyOut;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector // src: RTTI
{
public:
    explicit hknpFlippedGetClosestPointsQueryCollector( hknpCollisionQueryCollector* child )
        : m_childCollector( child )
    {
        m_numHits = m_childCollector->m_numHits;
        m_earlyOut = m_childCollector->m_earlyOut;
    }

    hknpCollisionQueryCollector* m_childCollector;
};

extern "C" void hknpCompressedMeshShapeUtil_getClosestPointsToHeightfield(
    hknpCollisionQueryContext* context,
    const hknpQueryTargetInfo* targetInfo,
    const hknpShapeQueryInfo* queryInfoA,
    const hknpShape* shapeB,
    const hknpShapeKeyInfo* keyInfoB,
    const hknpShapeQueryInfo* queryInfoB,
    const hkTransformf* aTb,
    bool flipped,
    hknpCollisionQueryCollector* collector );

struct hknpCollisionQueryContext // src: reasoned
{
    uint64_t headerWord00;
    uint64_t headerWord08;
    void* targetDataA;
    void* targetDataB;

    void hknpClosestPointFuncs_getClosestPointsFlipped_Workshop_8(
        const hknpQueryTargetInfo* targetInfoA,
        const hknpShapeQueryInfo* queryInfoA,
        const hknpShape* shapeB,
        const hknpShapeKeyInfo* keyInfoB,
        const hknpShapeQueryInfo* queryInfoB,
        const hkTransformf* aTb,
        bool flipped,
        hknpCollisionQueryCollector* collector );
};

void hknpCollisionQueryContext::hknpClosestPointFuncs_getClosestPointsFlipped_Workshop_8(
    const hknpQueryTargetInfo* targetInfoA,
    const hknpShapeQueryInfo* queryInfoA,
    const hknpShape* shapeB,
    const hknpShapeKeyInfo* keyInfoB,
    const hknpShapeQueryInfo* queryInfoB,
    const hkTransformf* aTb,
    bool flipped,
    hknpCollisionQueryCollector* collector )
{
    hkTransformf bTa;
    bTa.setInverse( *aTb );

    hknpQueryTargetInfo targetInfoB = *targetInfoA;
    targetInfoB.shape = shapeB;
    targetInfoB.keyInfo = *keyInfoB;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector( collector );

    hkAlgorithm::swap( targetDataA, targetDataB );

    hknpCompressedMeshShapeUtil_getClosestPointsToHeightfield(
        this,
        &targetInfoB,
        queryInfoB,
        targetInfoA->shape,
        &targetInfoA->keyInfo,
        queryInfoA,
        &bTa,
        !flipped,
        &flippedCollector );

    hkAlgorithm::swap( targetDataA, targetDataB );
}
}   // namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_Workshop_8

// @f4 0x14022f6a0
namespace ns_hkAllocateStack_hknpShapeInstance {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMemoryRouter_s_memoryRouter;

struct ThreadBlockAllocator
{
    void* owner;
    void* backingAllocator;
    int smallAllocationLimit;
    unsigned int flags;
    char* top;
    char* end;
};

extern void* hkLifoAllocator_allocateFromNewSlab(ThreadBlockAllocator* allocator, int bytes);

// src: reasoned name; allocates 128-byte blocks from thread-local scratch storage.
void* AllocateThreadScratchBlocks(int blockCount)
{
    ThreadBlockAllocator* allocator = static_cast<ThreadBlockAllocator*>(
        TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int bytes = (blockCount * 128 + 127) & ~127;
    char* memory = allocator->top;
    char* next = memory + bytes;
    if (bytes <= allocator->smallAllocationLimit && next <= allocator->end) {
        allocator->top = next;
        return memory;
    }
    return hkLifoAllocator_allocateFromNewSlab(allocator, bytes);
}
}   // namespace ns_hkAllocateStack_hknpShapeInstance

// @f4 0x14022f6f0
namespace ns_hkAllocateStack_hkAabb {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkLifoAllocator_allocateFromNewSlab(void* stack, int bytes);

struct hkLifoAllocator {
    uint64_t unk00[2];
    int32_t m_maxAllocSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkMemoryRouter {
    hkLifoAllocator m_stack;
};

struct Elem32 {
    uint64_t d[4];
};

Elem32* hkAllocateStack_hkAabb(int numElems) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int bytes = ((numElems * (int)sizeof(Elem32)) + 0x7f) & ~0x7f;
    uint8_t* cur = r->m_stack.m_cur;
    uint8_t* next = cur + bytes;
    if (bytes <= r->m_stack.m_maxAllocSize && next <= r->m_stack.m_end) {
        r->m_stack.m_cur = next;
        return (Elem32*)cur;
    }
    return (Elem32*)hkLifoAllocator_allocateFromNewSlab(&r->m_stack, bytes);
}
}   // namespace ns_hkAllocateStack_hkAabb

// @f4 0x14022f740
namespace ns_hkDeallocateStack_hknpShapeInstance {
struct hkLifoAllocator
{
    char _pad[0x10];
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;
};

extern unsigned hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned int dwTlsIndex);

void hkLifoAllocator_slowBlockFree(hkLifoAllocator* allocator, void* ptr, int size);

void hkDeallocateStack_hknpShapeInstance(void* ptr, int count)
{
    int numBytes = count * 128;
    int rounded = (numBytes + 127) & ~127;
    hkLifoAllocator* alloc = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int size = (rounded + 15) & 0xfffffff0;
    if (rounded > alloc->m_slabSize || (char*)ptr + size != (char*)alloc->m_cur || alloc->m_firstNonLifoEnd == ptr)
        hkLifoAllocator_slowBlockFree(alloc, ptr, size);
    else
        alloc->m_cur = ptr;
}
}   // namespace ns_hkDeallocateStack_hknpShapeInstance

// @f4 0x14022f7b0
namespace ns_hkDeallocateStack_hkAabb {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void hkLifoAllocator_slowBlockFree(void* block, int numBytes);

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            hkLifoAllocator_slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    uint8_t pad20[0x8];
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

// class key unknown (no RTTI)
class hkAabb {
    uint8_t data[32];  // src: reasoned (the size the code uses)
};

// Frees numElements Ts taken from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
void hkDeallocateStack(T* elements, int numElements);

template <>
void hkDeallocateStack<hkAabb>(hkAabb* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(hkAabb)) + 127) & ~127;
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    allocator.blockFree(elements, numBytes);
}
}   // namespace ns_hkDeallocateStack_hkAabb

// @f4 0x140234030
namespace ns_BSTArray_TESObjectREFR_BSScrapArrayAllocator_ctor_void {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_TESObjectREFR_BSScrapArrayAllocator_ctor_void();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_TESObjectREFR_BSScrapArrayAllocator_ctor_void()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_TESObjectREFR_BSScrapArrayAllocator_ctor_void

// @f4 0x140234060
namespace ns_BSTArray_Workshop_WorkshopMenuNode_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_Workshop_WorkshopMenuNode_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_Workshop_WorkshopMenuNode_BSTArrayHeapAllocator_ctor

// @f4 0x140234080
namespace ns_BSTArray_bhkNPCollisionObject_BSTArrayHeapAllocator_ctor_Workshop {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_bhkNPCollisionObject_BSTArrayHeapAllocator_ctor_Workshop(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_bhkNPCollisionObject_BSTArrayHeapAllocator_ctor_Workshop

// @f4 0x1402340a0
namespace ns_BSTArray_hknpShape_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_hknpShape_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_hknpShape_BSTArrayHeapAllocator_ctor

// @f4 0x1402340c0
namespace ns_BSTArray_ctor_Workshop_9 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_Workshop_9(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_Workshop_9

// @f4 0x1402340e0
namespace ns_BSTArray_BSTTuple_TESBoundObject_unsigned_int_BSScrapArrayAllocator_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_BSTTuple_TESBoundObject_unsigned_int_BSScrapArrayAllocator_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_BSTTuple_TESBoundObject_unsigned_int_BSScrapArrayAllocator_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_BSTTuple_TESBoundObject_unsigned_int_BSScrapArrayAllocator_ctor

// @f4 0x140234110
namespace ns_BSTArray_BSTTuple_TESBoundObject_unsigned_int_BSTArrayHeapAllocator_ctor_u_int {
struct ArrayEntry
{
    void* key;
    void* value;
};

class BSTArrayHeapAllocator
{
public:
    ArrayEntry* storage;
    uint32_t capacity;
};

struct BSTArrayCount
{
    uint32_t count;
};

template <class Allocator>
struct BSTArrayAllocatorFunctor
{
    virtual bool Reserve(uint32_t count, uint32_t elementSize);
    Allocator* allocator;

    explicit BSTArrayAllocatorFunctor(Allocator* heap) : allocator(heap) {}
};

struct EntryArray : BSTArrayHeapAllocator
{
    BSTArrayCount count;
    EntryArray* BSTArray_BSTTuple_TESBoundObject_unsigned_int_BSTArrayHeapAllocator_ctor_u_int(uint32_t capacity);
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayCount* count);
bool BSTArrayBase_InitialReserve(BSTArrayCount* count, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>* reserve,
                   uint32_t capacity, uint32_t elementSize);

EntryArray* EntryArray::BSTArray_BSTTuple_TESBoundObject_unsigned_int_BSTArrayHeapAllocator_ctor_u_int(uint32_t capacity)
{
    BSTArrayHeapAllocator_ctor(this);
    BSTArrayBase_ctor(&count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(this);
    BSTArrayBase_InitialReserve(&count, &reserve, capacity, sizeof(ArrayEntry));
    return this;
}
}   // namespace ns_BSTArray_BSTTuple_TESBoundObject_unsigned_int_BSTArrayHeapAllocator_ctor_u_int

// @f4 0x140234170
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSTArray_BSTTuple_TESForm_unsigned_int_BSScrapArrayAllocator_ctor {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSTArray_BSTTuple_TESForm_unsigned_int_BSScrapArrayAllocator_ctor(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, count, 16);
    return storage;
}
}   // namespace ns_BSTArray_BSTTuple_TESForm_unsigned_int_BSScrapArrayAllocator_ctor
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x1402341e0
namespace ns_BSTArray_PowerUtils_GridConnection_BSScrapArrayAllocator_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_PowerUtils_GridConnection_BSScrapArrayAllocator_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_PowerUtils_GridConnection_BSScrapArrayAllocator_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_PowerUtils_GridConnection_BSScrapArrayAllocator_ctor

// @f4 0x140234210
namespace ns_BSTArray_PowerUtils_GridSaveLoadData_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_PowerUtils_GridSaveLoadData_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_PowerUtils_GridSaveLoadData_BSTArrayHeapAllocator_ctor

// @f4 0x140234230
namespace ns_BSTArray_Workshop_MovingStackedItem_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_Workshop_MovingStackedItem_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_Workshop_MovingStackedItem_BSTArrayHeapAllocator_ctor

// @f4 0x140234250
namespace ns_BSTArray_ctor_Workshop_10 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_ctor_Workshop_10();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_ctor_Workshop_10()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_ctor_Workshop_10

// @f4 0x140234280
namespace ns_BSTArray_ctor_Workshop_11 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_ctor_Workshop_11();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_ctor_Workshop_11()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_ctor_Workshop_11

// @f4 0x1402342b0
namespace ns_BSTArray_ctor_Workshop_12 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_Workshop_12(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_Workshop_12

// @f4 0x140234680
namespace ns_BSTBTree_ctor_Workshop {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTree_ctor_Workshop(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTBTree_ctor_Workshop

// @f4 0x1402346d0
namespace ns_BSTBTreePolicy_ctor_Workshop {
struct ArenaAllocator
{
    void* arena;
};

struct TableStorage
{
    uint64_t allocationWord00;
    uint64_t allocationWord08;
    uint64_t allocationWord10;
    uint64_t allocationWord18;
    uint64_t allocationWord20;
    uint64_t allocationWord28;
    void* firstEntry;
    uint64_t storageWord38;
    uint64_t storageWord40;
    uint64_t storageWord48;
    uint64_t storageWord50;
    uint64_t storageWord58;
    uint64_t storageWord60;
    uint32_t entryCount;
};

struct ArenaTable
{
    ArenaAllocator allocator;
    uint32_t entryCount;
    uint32_t bucketShift;
    TableStorage* storage;
    void* lastEntry;
};

ArenaAllocator* BSTObjectArenaScrapAllocBase_ctor(ArenaAllocator* allocator);
TableStorage* BSTObjectArenaScrapAlloc_Allocate(ArenaAllocator* allocator, uint32_t size);

ArenaTable* BSTBTreePolicy_ctor_Workshop(ArenaTable* table)
{
    BSTObjectArenaScrapAllocBase_ctor(&table->allocator);
    table->bucketShift = 6;
    table->entryCount = 0;
    table->storage = 0;
    table->lastEntry = 0;
    TableStorage* storage = BSTObjectArenaScrapAlloc_Allocate(&table->allocator, 128);
    storage->entryCount = 0;
    storage->firstEntry = 0;
    table->storage = storage;
    return table;
}
}   // namespace ns_BSTBTreePolicy_ctor_Workshop

// @f4 0x1402347b0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_Workshop_BuildableAreaEvent_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_Workshop_BuildableAreaEvent_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_Workshop_BuildableAreaEvent_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140234820
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_Workshop_ItemDestroyedEvent_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_Workshop_ItemDestroyedEvent_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_Workshop_ItemDestroyedEvent_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140234890
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_Workshop_ItemGrabbedEvent_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_Workshop_ItemGrabbedEvent_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_Workshop_ItemGrabbedEvent_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140234900
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_Workshop_ItemMovedEvent_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_Workshop_ItemMovedEvent_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_Workshop_ItemMovedEvent_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140234970
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_Workshop_ItemPlacedEvent_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_Workshop_ItemPlacedEvent_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_Workshop_ItemPlacedEvent_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1402349e0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_Workshop_ItemRepairedEvent_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_Workshop_ItemRepairedEvent_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_Workshop_ItemRepairedEvent_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140234a50
namespace ns_BSTEventSource_Workshop_ItemScrappedEvent_ctor {
extern "C" void* BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* alloc);
extern "C" void* BSTArrayBase_ctor(BSTArrayBase* base);

// Initializes a thread-safe event source with a spin lock, three sink arrays, and notifying flag.
// src: reasoned name
struct EventLock {
    uint32_t owningThread;
    volatile uint32_t lockCount;
    EventLock() : owningThread(0), lockCount(0) {}
};

struct SinkArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    SinkArray() {
        BSTArrayHeapAllocator_ctor(&alloc);
        BSTArrayBase_ctor(&base);
    }
};

struct BSTEventSource {
    EventLock lock;
    SinkArray sinks;
    SinkArray addBuffer;
    SinkArray removeBuffer;
    bool notifying;

    BSTEventSource();
};

BSTEventSource::BSTEventSource() {
    notifying = false;
}
}   // namespace ns_BSTEventSource_Workshop_ItemScrappedEvent_ctor

// @f4 0x140234ac0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_PickRefUpdateEvent_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_PickRefUpdateEvent_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_PickRefUpdateEvent_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140234b30
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_Workshop_PlacementStatusEvent_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_Workshop_PlacementStatusEvent_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_Workshop_PlacementStatusEvent_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140234ba0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_Workshop_PowerOffEvent_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_Workshop_PowerOffEvent_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_Workshop_PowerOffEvent_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140234c10
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_Workshop_PowerOnEvent_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_Workshop_PowerOnEvent_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_Workshop_PowerOnEvent_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140234c80
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_Workshop_WorkshopModeEvent_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_Workshop_WorkshopModeEvent_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_Workshop_WorkshopModeEvent_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140234d50
namespace ns_BSTHashMapBase_ctor_Workshop {
struct PooledBlock {
    char pad00[0x30];
    PooledBlock* next; // 30
    char pad38[0x30];
    uint32_t used;     // 68
};

struct PooledBlockAllocator {
    char pad00[8];
    uint32_t blockCount;   // 08
    uint32_t growShift;    // 0c
    PooledBlock* current;  // 10
    PooledBlock* freeList; // 18
};

void BSTObjectArenaScrapAllocBase_ctor(PooledBlockAllocator* allocator);
PooledBlock* BSTObjectArenaScrapAlloc_Allocate(PooledBlockAllocator* allocator, uint32_t size);

// src: reasoned name (sets up the allocator and its first empty block)
PooledBlockAllocator* InitPooledBlockAllocator(PooledBlockAllocator* allocator)
{
    BSTObjectArenaScrapAllocBase_ctor(allocator);
    allocator->growShift = 6;
    allocator->blockCount = 0;
    allocator->current = 0;
    allocator->freeList = 0;
    PooledBlock* block = BSTObjectArenaScrapAlloc_Allocate(allocator, 0x80);
    block->used = 0;
    block->next = 0;
    allocator->current = block;
    return allocator;
}
}   // namespace ns_BSTHashMapBase_ctor_Workshop

// @f4 0x140234dc0
namespace ns_BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_ctor_Workshop {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_ctor_Workshop(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_ctor_Workshop

// @f4 0x140234e00
namespace ns_BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_32_ctor {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_32_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_32_ctor

// @f4 0x140234e40
namespace ns_BSTObjectArena_ctor_Workshop {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_Workshop(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_Workshop

// @f4 0x140234e80
namespace ns_BSTObjectArena_hknpBodyId_BSTObjectArenaScrapAlloc_32_ctor {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_hknpBodyId_BSTObjectArenaScrapAlloc_32_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_hknpBodyId_BSTObjectArenaScrapAlloc_32_ctor

// @f4 0x1402380e0
namespace ns_BSScrapArray_BGSLocation_dtor {
struct BGSLocation;  // BGSLocation
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BGSLocation*, BSScrapArrayAllocator>
struct BGSLocationPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_BGSLocation_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BGSLocationPtrArrayScrap::BSScrapArray_BGSLocation_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_BGSLocation_dtor

// @f4 0x140238110
namespace ns_BSScrapArray_TESObjectREFR_dtor {
struct TESObjectREFR;  // TESObjectREFR
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<TESObjectREFR*, BSScrapArrayAllocator>
struct TESObjectREFRPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_TESObjectREFR_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void TESObjectREFRPtrArrayScrap::BSScrapArray_TESObjectREFR_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_TESObjectREFR_dtor

// @f4 0x140238140
namespace ns_BSScrapArray_BSTTuple_TESBoundObject_unsigned_int_dtor {
struct BSTTupleTESBoundObjectUint;  // BSTTuple<TESBoundObject*,uint>
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSTTuple<TESBoundObject*,uint>, BSScrapArrayAllocator>
struct BSTTupleTESBoundObjectUintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_BSTTuple_TESBoundObject_unsigned_int_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSTTupleTESBoundObjectUintArrayScrap::BSScrapArray_BSTTuple_TESBoundObject_unsigned_int_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_BSTTuple_TESBoundObject_unsigned_int_dtor

// @f4 0x140238170
namespace ns_BSScrapArray_BSTTuple_TESForm_unsigned_int_dtor {
struct BSTTupleTESFormUint;  // BSTTuple<TESForm*,uint>
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSTTuple<TESForm*,uint>, BSScrapArrayAllocator>
struct BSTTupleTESFormUintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_BSTTuple_TESForm_unsigned_int_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSTTupleTESFormUintArrayScrap::BSScrapArray_BSTTuple_TESForm_unsigned_int_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_BSTTuple_TESForm_unsigned_int_dtor

// @f4 0x1402381a0
namespace ns_BSScrapArray_PowerUtils_GridConnection_dtor {
struct PowerUtils_GridConnection;  // PowerUtils::GridConnection
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<PowerUtils::GridConnection, BSScrapArrayAllocator>
struct PowerUtils_GridConnectionArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_PowerUtils_GridConnection_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void PowerUtils_GridConnectionArrayScrap::BSScrapArray_PowerUtils_GridConnection_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_PowerUtils_GridConnection_dtor

// @f4 0x1402381d0
namespace ns_BSScrapArray_dtor_Workshop {
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215;  // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, BSScrapArrayAllocator>
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215ArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor_Workshop();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSPointerHandleTESObjectREFRBSUntypedPointerHandle215ArrayScrap::BSScrapArray_dtor_Workshop()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_dtor_Workshop

// @f4 0x140238210
namespace ns_BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_16_dtor {
// BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_16_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_16_dtor();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 18
};

void SmallArray::BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_16_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_16_dtor

// @f4 0x140238250
namespace ns_BSTArray_Workshop_MatchingConnectPoint_BSTArrayHeapAllocator_dtor {
struct Workshop_MatchingConnectPoint;  // Workshop::MatchingConnectPoint
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<Workshop::MatchingConnectPoint*, BSTArrayHeapAllocator>
struct Workshop_MatchingConnectPointPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_Workshop_MatchingConnectPoint_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void Workshop_MatchingConnectPointPtrArray::BSTArray_Workshop_MatchingConnectPoint_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_Workshop_MatchingConnectPoint_BSTArrayHeapAllocator_dtor

// @f4 0x140238290
namespace ns_BSTArray_dtor_Workshop {
struct BSTEventSinkWorkshop_BuildableAreaEvent;  // BSTEventSink<Workshop::BuildableAreaEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<Workshop::BuildableAreaEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_BuildableAreaEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_Workshop();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkWorkshop_BuildableAreaEventPtrArray::BSTArray_dtor_Workshop()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_Workshop

// @f4 0x1402382d0
namespace ns_BSTArray_dtor_Workshop_2 {
struct BSTEventSinkWorkshop_ItemDestroyedEvent;  // BSTEventSink<Workshop::ItemDestroyedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<Workshop::ItemDestroyedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemDestroyedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_Workshop_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkWorkshop_ItemDestroyedEventPtrArray::BSTArray_dtor_Workshop_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_Workshop_2

// @f4 0x140238310
namespace ns_BSTArray_dtor_Workshop_3 {
struct BSTEventSinkWorkshop_ItemGrabbedEvent;  // BSTEventSink<Workshop::ItemGrabbedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<Workshop::ItemGrabbedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemGrabbedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_Workshop_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkWorkshop_ItemGrabbedEventPtrArray::BSTArray_dtor_Workshop_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_Workshop_3

// @f4 0x140238350
namespace ns_BSTArray_BSTEventSink_Workshop_ItemMovedEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkWorkshop_ItemMovedEvent;  // BSTEventSink<Workshop::ItemMovedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<Workshop::ItemMovedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemMovedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_Workshop_ItemMovedEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkWorkshop_ItemMovedEventPtrArray::BSTArray_BSTEventSink_Workshop_ItemMovedEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_Workshop_ItemMovedEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140238390
namespace ns_BSTArray_dtor_Workshop_4 {
struct BSTEventSinkWorkshop_ItemPlacedEvent;  // BSTEventSink<Workshop::ItemPlacedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<Workshop::ItemPlacedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemPlacedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_Workshop_4();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkWorkshop_ItemPlacedEventPtrArray::BSTArray_dtor_Workshop_4()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_Workshop_4

// @f4 0x1402383d0
namespace ns_BSTArray_dtor_Workshop_5 {
struct BSTEventSinkWorkshop_ItemRepairedEvent;  // BSTEventSink<Workshop::ItemRepairedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<Workshop::ItemRepairedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemRepairedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_Workshop_5();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkWorkshop_ItemRepairedEventPtrArray::BSTArray_dtor_Workshop_5()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_Workshop_5

// @f4 0x140238410
namespace ns_BSTArray_dtor_Workshop_6 {
struct BSTEventSinkWorkshop_ItemScrappedEvent;  // BSTEventSink<Workshop::ItemScrappedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<Workshop::ItemScrappedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemScrappedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_Workshop_6();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkWorkshop_ItemScrappedEventPtrArray::BSTArray_dtor_Workshop_6()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_Workshop_6

// @f4 0x140238450
namespace ns_BSTArray_BSTEventSink_PickRefUpdateEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkPickRefUpdateEvent;  // BSTEventSink<PickRefUpdateEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<PickRefUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPickRefUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_PickRefUpdateEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkPickRefUpdateEventPtrArray::BSTArray_BSTEventSink_PickRefUpdateEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_PickRefUpdateEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140238490
namespace ns_BSTArray_dtor_Workshop_7 {
struct BSTEventSinkWorkshop_PlacementStatusEvent;  // BSTEventSink<Workshop::PlacementStatusEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<Workshop::PlacementStatusEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_PlacementStatusEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_Workshop_7();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkWorkshop_PlacementStatusEventPtrArray::BSTArray_dtor_Workshop_7()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_Workshop_7

// @f4 0x1402384d0
namespace ns_BSTArray_BSTEventSink_Workshop_PowerOffEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkWorkshop_PowerOffEvent;  // BSTEventSink<Workshop::PowerOffEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<Workshop::PowerOffEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_PowerOffEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_Workshop_PowerOffEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkWorkshop_PowerOffEventPtrArray::BSTArray_BSTEventSink_Workshop_PowerOffEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_Workshop_PowerOffEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140238510
namespace ns_BSTArray_BSTEventSink_Workshop_PowerOnEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkWorkshop_PowerOnEvent;  // BSTEventSink<Workshop::PowerOnEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<Workshop::PowerOnEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_PowerOnEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_Workshop_PowerOnEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkWorkshop_PowerOnEventPtrArray::BSTArray_BSTEventSink_Workshop_PowerOnEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_Workshop_PowerOnEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140238550
namespace ns_BSTArray_dtor_Workshop_8 {
struct BSTEventSinkWorkshop_WorkshopModeEvent;  // BSTEventSink<Workshop::WorkshopModeEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<Workshop::WorkshopModeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_WorkshopModeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_Workshop_8();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkWorkshop_WorkshopModeEventPtrArray::BSTArray_dtor_Workshop_8()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_Workshop_8

// @f4 0x140238590
namespace ns_BSTArray_BGSLocation_BSScrapArrayAllocator_dtor {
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

    void BSTArray_BGSLocation_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_BGSLocation_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BGSLocation_BSScrapArrayAllocator_dtor

// @f4 0x1402385c0
namespace ns_BSTArray_TESObjectREFR_BSScrapArrayAllocator_dtor {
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

    void BSTArray_TESObjectREFR_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_TESObjectREFR_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_TESObjectREFR_BSScrapArrayAllocator_dtor

// @f4 0x1402385f0
namespace ns_BSTArray_Workshop_WorkshopMenuNode_BSTArrayHeapAllocator_dtor {
struct Workshop_WorkshopMenuNode;  // Workshop::WorkshopMenuNode
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<Workshop::WorkshopMenuNode*, BSTArrayHeapAllocator>
struct Workshop_WorkshopMenuNodePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_Workshop_WorkshopMenuNode_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void Workshop_WorkshopMenuNodePtrArray::BSTArray_Workshop_WorkshopMenuNode_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_Workshop_WorkshopMenuNode_BSTArrayHeapAllocator_dtor

// @f4 0x140238630
namespace ns_BSTArray_bhkNPCollisionObject_BSTArrayHeapAllocator_dtor_Workshop {
struct BhkNPCollisionObject;  // bhkNPCollisionObject
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<bhkNPCollisionObject*, BSTArrayHeapAllocator>
struct BhkNPCollisionObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_bhkNPCollisionObject_BSTArrayHeapAllocator_dtor_Workshop();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BhkNPCollisionObjectPtrArray::BSTArray_bhkNPCollisionObject_BSTArrayHeapAllocator_dtor_Workshop()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_bhkNPCollisionObject_BSTArrayHeapAllocator_dtor_Workshop

// @f4 0x140238670
namespace ns_BSTArray_hknpShape_BSTArrayHeapAllocator_dtor {
struct HknpShape;  // hknpShape
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<hknpShape*, BSTArrayHeapAllocator>
struct HknpShapePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_hknpShape_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void HknpShapePtrArray::BSTArray_hknpShape_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_hknpShape_BSTArrayHeapAllocator_dtor

// @f4 0x1402386b0
namespace ns_BSTArray_dtor_Workshop_9 {
struct BSTTuple3TESObjectREFRFloatUint;  // BSTTuple3<TESObjectREFR*,float,uint>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple3<TESObjectREFR*,float,uint>, BSTArrayHeapAllocator>
struct BSTTuple3TESObjectREFRFloatUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_Workshop_9();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTuple3TESObjectREFRFloatUintArray::BSTArray_dtor_Workshop_9()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_Workshop_9

// @f4 0x1402386f0
namespace ns_BSTArray_BSTTuple_TESBoundObject_unsigned_int_BSScrapArrayAllocator_dtor {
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

    void BSTArray_BSTTuple_TESBoundObject_unsigned_int_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_BSTTuple_TESBoundObject_unsigned_int_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BSTTuple_TESBoundObject_unsigned_int_BSScrapArrayAllocator_dtor

// @f4 0x140238720
namespace ns_BSTArray_BSTTuple_TESBoundObject_unsigned_int_BSTArrayHeapAllocator_dtor {
struct BSTTupleTESBoundObjectUint;  // BSTTuple<TESBoundObject*,uint>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<TESBoundObject*,uint>, BSTArrayHeapAllocator>
struct BSTTupleTESBoundObjectUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTTuple_TESBoundObject_unsigned_int_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleTESBoundObjectUintArray::BSTArray_BSTTuple_TESBoundObject_unsigned_int_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTTuple_TESBoundObject_unsigned_int_BSTArrayHeapAllocator_dtor

// @f4 0x140238760
namespace ns_BSTArray_BSTTuple_TESForm_unsigned_int_BSScrapArrayAllocator_dtor {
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

    void BSTArray_BSTTuple_TESForm_unsigned_int_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_BSTTuple_TESForm_unsigned_int_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BSTTuple_TESForm_unsigned_int_BSScrapArrayAllocator_dtor

// @f4 0x140238790
namespace ns_BSTArray_PowerUtils_GridConnection_BSScrapArrayAllocator_dtor {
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

    void BSTArray_PowerUtils_GridConnection_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_PowerUtils_GridConnection_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_PowerUtils_GridConnection_BSScrapArrayAllocator_dtor

// @f4 0x1402387c0
namespace ns_BSTArray_PowerUtils_GridSaveLoadData_BSTArrayHeapAllocator_dtor {
struct ArrayStorage
{
    void* entries;
    uint32_t capacity;
    uint32_t growth;
};

struct Array : ArrayStorage
{
    uint32_t count;

    void BSTArray_PowerUtils_GridSaveLoadData_BSTArrayHeapAllocator_dtor();
};

void BSTArrayHeapAllocator_Deallocate(ArrayStorage* storage);
void BSTArrayBase_dtor(uint32_t* count);
void BSTArrayHeapAllocator_dtor(ArrayStorage* storage);

void Array::BSTArray_PowerUtils_GridSaveLoadData_BSTArrayHeapAllocator_dtor()
{
    if (entries)
    {
        BSTArrayHeapAllocator_Deallocate(this);
        count = 0;
    }

    BSTArrayBase_dtor(&count);
    return BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_PowerUtils_GridSaveLoadData_BSTArrayHeapAllocator_dtor

// @f4 0x140238800
namespace ns_BSTArray_Workshop_MovingStackedItem_BSTArrayHeapAllocator_dtor {
struct Workshop_MovingStackedItem;  // Workshop::MovingStackedItem
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<Workshop::MovingStackedItem, BSTArrayHeapAllocator>
struct Workshop_MovingStackedItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_Workshop_MovingStackedItem_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void Workshop_MovingStackedItemArray::BSTArray_Workshop_MovingStackedItem_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_Workshop_MovingStackedItem_BSTArrayHeapAllocator_dtor

// @f4 0x140238840
namespace ns_BSTArray_dtor_Workshop_10 {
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

    void BSTArray_dtor_Workshop_10();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_Workshop_10()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_dtor_Workshop_10

// @f4 0x140238870
namespace ns_BSTArray_dtor_Workshop_11 {
struct HandleRefCount
{
    virtual ~HandleRefCount();
    virtual void DeleteThis();
    volatile long count;
};

struct ObjectReference
{
    uint8_t formState[0x20];
    HandleRefCount handle;
};

struct ReferenceArray
{
    const void* allocatorDispatch;
    ObjectReference** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    void BSTArray_dtor_Workshop_11();
};

void BSScrapArrayAllocator_Deallocate(ReferenceArray* array);
void BSTArrayBase_dtor(uint32_t* count);

void ReferenceArray::BSTArray_dtor_Workshop_11()
{
    ObjectReference** entry = entries;
    if (entry)
    {
        const uint32_t size = count;
        if (size)
        {
            size_t remaining = size;
            do
            {
                ObjectReference* object = *entry;
                if (object)
                {
                    HandleRefCount& handle = object->handle;
                    if (!(_InterlockedDecrement(&handle.count) & 0x3ff))
                        handle.DeleteThis();
                }
                ++entry;
            } while (--remaining);
        }
        BSScrapArrayAllocator_Deallocate(this);
        count = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_dtor_Workshop_11

// @f4 0x1402388f0
namespace ns_BSTArray_dtor_Workshop_12 {
struct SharedEntry;
struct ArraySize
{
    uint32_t count;
};

struct EntryArray
{
    SharedEntry** entries;
    uint32_t capacity;
    uint32_t capacityFlags;
    ArraySize size;
};

void BSTArray_Clear_Workshop_4(EntryArray* array, bool releaseStorage);
void BSTArrayBase_dtor(ArraySize* size);
void BSTArrayHeapAllocator_dtor(EntryArray* array);

void BSTArray_dtor_Workshop_12(EntryArray* array)
{
    BSTArray_Clear_Workshop_4(array, true);
    BSTArrayBase_dtor(&array->size);
    return BSTArrayHeapAllocator_dtor(array);
}
}   // namespace ns_BSTArray_dtor_Workshop_12

// @f4 0x140238d20
namespace ns_BSTEventSource_Workshop_BuildableAreaEvent_dtor {
struct Workshop_BuildableAreaEventSink;  // BSTEventSink<Workshop::BuildableAreaEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<Workshop::BuildableAreaEvent>*, BSTArrayHeapAllocator>
struct Workshop_BuildableAreaEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<Workshop::BuildableAreaEvent>
struct Workshop_BuildableAreaEventSource {
    BSSpinLock lock;
    Workshop_BuildableAreaEventSinkPtrArray sinks;
    Workshop_BuildableAreaEventSinkPtrArray pendingRegisters;
    Workshop_BuildableAreaEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_Workshop_BuildableAreaEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void Workshop_BuildableAreaEventSource::BSTEventSource_Workshop_BuildableAreaEvent_dtor()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace ns_BSTEventSource_Workshop_BuildableAreaEvent_dtor

// @f4 0x140238dc0
namespace ns_BSTEventSource_Workshop_ItemDestroyedEvent_dtor {
struct Workshop_ItemDestroyedEventSink;  // BSTEventSink<Workshop::ItemDestroyedEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<Workshop::ItemDestroyedEvent>*, BSTArrayHeapAllocator>
struct Workshop_ItemDestroyedEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<Workshop::ItemDestroyedEvent>
struct Workshop_ItemDestroyedEventSource {
    BSSpinLock lock;
    Workshop_ItemDestroyedEventSinkPtrArray sinks;
    Workshop_ItemDestroyedEventSinkPtrArray pendingRegisters;
    Workshop_ItemDestroyedEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_Workshop_ItemDestroyedEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void Workshop_ItemDestroyedEventSource::BSTEventSource_Workshop_ItemDestroyedEvent_dtor()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace ns_BSTEventSource_Workshop_ItemDestroyedEvent_dtor

// @f4 0x140238e60
namespace ns_BSTEventSource_Workshop_ItemGrabbedEvent_dtor {
struct Workshop_ItemGrabbedEventSink;  // BSTEventSink<Workshop::ItemGrabbedEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<Workshop::ItemGrabbedEvent>*, BSTArrayHeapAllocator>
struct Workshop_ItemGrabbedEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<Workshop::ItemGrabbedEvent>
struct Workshop_ItemGrabbedEventSource {
    BSSpinLock lock;
    Workshop_ItemGrabbedEventSinkPtrArray sinks;
    Workshop_ItemGrabbedEventSinkPtrArray pendingRegisters;
    Workshop_ItemGrabbedEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_Workshop_ItemGrabbedEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void Workshop_ItemGrabbedEventSource::BSTEventSource_Workshop_ItemGrabbedEvent_dtor()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace ns_BSTEventSource_Workshop_ItemGrabbedEvent_dtor

// @f4 0x140238f00
namespace ns_BSTEventSource_Workshop_ItemMovedEvent_dtor {
struct Workshop_ItemMovedEventSink;  // BSTEventSink<Workshop::ItemMovedEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<Workshop::ItemMovedEvent>*, BSTArrayHeapAllocator>
struct Workshop_ItemMovedEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<Workshop::ItemMovedEvent>
struct Workshop_ItemMovedEventSource {
    BSSpinLock lock;
    Workshop_ItemMovedEventSinkPtrArray sinks;
    Workshop_ItemMovedEventSinkPtrArray pendingRegisters;
    Workshop_ItemMovedEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_Workshop_ItemMovedEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void Workshop_ItemMovedEventSource::BSTEventSource_Workshop_ItemMovedEvent_dtor()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace ns_BSTEventSource_Workshop_ItemMovedEvent_dtor

// @f4 0x140238fa0
namespace ns_BSTEventSource_Workshop_ItemPlacedEvent_dtor {
struct Workshop_ItemPlacedEventSink;  // BSTEventSink<Workshop::ItemPlacedEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<Workshop::ItemPlacedEvent>*, BSTArrayHeapAllocator>
struct Workshop_ItemPlacedEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<Workshop::ItemPlacedEvent>
struct Workshop_ItemPlacedEventSource {
    BSSpinLock lock;
    Workshop_ItemPlacedEventSinkPtrArray sinks;
    Workshop_ItemPlacedEventSinkPtrArray pendingRegisters;
    Workshop_ItemPlacedEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_Workshop_ItemPlacedEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void Workshop_ItemPlacedEventSource::BSTEventSource_Workshop_ItemPlacedEvent_dtor()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace ns_BSTEventSource_Workshop_ItemPlacedEvent_dtor

// @f4 0x140239040
namespace ns_BSTEventSource_Workshop_ItemRepairedEvent_dtor {
struct Workshop_ItemRepairedEventSink;  // BSTEventSink<Workshop::ItemRepairedEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<Workshop::ItemRepairedEvent>*, BSTArrayHeapAllocator>
struct Workshop_ItemRepairedEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<Workshop::ItemRepairedEvent>
struct Workshop_ItemRepairedEventSource {
    BSSpinLock lock;
    Workshop_ItemRepairedEventSinkPtrArray sinks;
    Workshop_ItemRepairedEventSinkPtrArray pendingRegisters;
    Workshop_ItemRepairedEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_Workshop_ItemRepairedEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void Workshop_ItemRepairedEventSource::BSTEventSource_Workshop_ItemRepairedEvent_dtor()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace ns_BSTEventSource_Workshop_ItemRepairedEvent_dtor

// @f4 0x1402390e0
namespace ns_BSTEventSource_Workshop_ItemScrappedEvent_dtor {
struct Workshop_ItemScrappedEventSink;  // BSTEventSink<Workshop::ItemScrappedEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<Workshop::ItemScrappedEvent>*, BSTArrayHeapAllocator>
struct Workshop_ItemScrappedEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<Workshop::ItemScrappedEvent>
struct Workshop_ItemScrappedEventSource {
    BSSpinLock lock;
    Workshop_ItemScrappedEventSinkPtrArray sinks;
    Workshop_ItemScrappedEventSinkPtrArray pendingRegisters;
    Workshop_ItemScrappedEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_Workshop_ItemScrappedEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void Workshop_ItemScrappedEventSource::BSTEventSource_Workshop_ItemScrappedEvent_dtor()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace ns_BSTEventSource_Workshop_ItemScrappedEvent_dtor

// @f4 0x140239180
namespace ns_BSTEventSource_PickRefUpdateEvent_dtor {
struct PickRefUpdateEventSink;  // BSTEventSink<PickRefUpdateEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<PickRefUpdateEvent>*, BSTArrayHeapAllocator>
struct PickRefUpdateEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<PickRefUpdateEvent>
struct PickRefUpdateEventSource {
    BSSpinLock lock;
    PickRefUpdateEventSinkPtrArray sinks;
    PickRefUpdateEventSinkPtrArray pendingRegisters;
    PickRefUpdateEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_PickRefUpdateEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void PickRefUpdateEventSource::BSTEventSource_PickRefUpdateEvent_dtor()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace ns_BSTEventSource_PickRefUpdateEvent_dtor

// @f4 0x140239220
namespace ns_BSTEventSource_Workshop_PlacementStatusEvent_dtor {
struct Workshop_PlacementStatusEventSink;  // BSTEventSink<Workshop::PlacementStatusEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<Workshop::PlacementStatusEvent>*, BSTArrayHeapAllocator>
struct Workshop_PlacementStatusEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<Workshop::PlacementStatusEvent>
struct Workshop_PlacementStatusEventSource {
    BSSpinLock lock;
    Workshop_PlacementStatusEventSinkPtrArray sinks;
    Workshop_PlacementStatusEventSinkPtrArray pendingRegisters;
    Workshop_PlacementStatusEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_Workshop_PlacementStatusEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void Workshop_PlacementStatusEventSource::BSTEventSource_Workshop_PlacementStatusEvent_dtor()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace ns_BSTEventSource_Workshop_PlacementStatusEvent_dtor

// @f4 0x1402392c0
namespace ns_BSTEventSource_Workshop_PowerOffEvent_dtor {
struct Workshop_PowerOffEventSink;  // BSTEventSink<Workshop::PowerOffEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<Workshop::PowerOffEvent>*, BSTArrayHeapAllocator>
struct Workshop_PowerOffEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<Workshop::PowerOffEvent>
struct Workshop_PowerOffEventSource {
    BSSpinLock lock;
    Workshop_PowerOffEventSinkPtrArray sinks;
    Workshop_PowerOffEventSinkPtrArray pendingRegisters;
    Workshop_PowerOffEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_Workshop_PowerOffEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void Workshop_PowerOffEventSource::BSTEventSource_Workshop_PowerOffEvent_dtor()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace ns_BSTEventSource_Workshop_PowerOffEvent_dtor

// @f4 0x140239360
namespace ns_BSTEventSource_Workshop_PowerOnEvent_dtor {
struct Workshop_PowerOnEventSink;  // BSTEventSink<Workshop::PowerOnEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<Workshop::PowerOnEvent>*, BSTArrayHeapAllocator>
struct Workshop_PowerOnEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<Workshop::PowerOnEvent>
struct Workshop_PowerOnEventSource {
    BSSpinLock lock;
    Workshop_PowerOnEventSinkPtrArray sinks;
    Workshop_PowerOnEventSinkPtrArray pendingRegisters;
    Workshop_PowerOnEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_Workshop_PowerOnEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void Workshop_PowerOnEventSource::BSTEventSource_Workshop_PowerOnEvent_dtor()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace ns_BSTEventSource_Workshop_PowerOnEvent_dtor

// @f4 0x140239400
namespace ns_BSTEventSource_Workshop_WorkshopModeEvent_dtor {
struct Workshop_WorkshopModeEventSink;  // BSTEventSink<Workshop::WorkshopModeEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<Workshop::WorkshopModeEvent>*, BSTArrayHeapAllocator>
struct Workshop_WorkshopModeEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<Workshop::WorkshopModeEvent>
struct Workshop_WorkshopModeEventSource {
    BSSpinLock lock;
    Workshop_WorkshopModeEventSinkPtrArray sinks;
    Workshop_WorkshopModeEventSinkPtrArray pendingRegisters;
    Workshop_WorkshopModeEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_Workshop_WorkshopModeEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void Workshop_WorkshopModeEventSource::BSTEventSource_Workshop_WorkshopModeEvent_dtor()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace ns_BSTEventSource_Workshop_WorkshopModeEvent_dtor

// @f4 0x1402394e0
namespace ns_BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_dtor_Workshop {
// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);
void BSTObjectArenaScrapAllocBase_dtor(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_dtor_Workshop(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(arena);
}
}   // namespace ns_BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_dtor_Workshop

// @f4 0x140239600
namespace ns_BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_32_dtor {
// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);
void BSTObjectArenaScrapAllocBase_dtor(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_32_dtor(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(arena);
}
}   // namespace ns_BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_32_dtor

// @f4 0x140239720
namespace ns_BSTObjectArena_dtor_Workshop {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct Item {
    uint32_t data[3];
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        head = next;
    }
    ~ChunkQueue();
};

// Drains remaining queued items and releases active and free-list pages.
// src: reasoned name
ChunkQueue::~ChunkQueue() {
    while (count != 0) {
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page* next = freeList->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_dtor_Workshop

// @f4 0x140239840
namespace ns_BSTObjectArena_hknpBodyId_BSTObjectArenaScrapAlloc_32_dtor {
typedef uint32_t ArenaSlot;

// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    ArenaSlot slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    ArenaSlot* writePos;        // 28
    ArenaSlot* readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);
void BSTObjectArenaScrapAllocBase_dtor(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void BSTObjectArena_hknpBodyId_BSTObjectArenaScrapAlloc_32_dtor(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(arena);
}
}   // namespace ns_BSTObjectArena_hknpBodyId_BSTObjectArenaScrapAlloc_32_dtor

// @f4 0x140239990
namespace ns_BSTScatterTableBase_dtor_Workshop {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_Workshop(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_Workshop(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_Workshop(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_Workshop

// @f4 0x140239a50
namespace ns_BSTScatterTableBase_dtor_Workshop_2 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_Workshop_2(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_Workshop_2(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_Workshop_2(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_Workshop_2

// @f4 0x140239b10
namespace ns_BSTScatterTableBase_dtor_Workshop_3 {
struct CallableSlot;
void BSTScatterTableKernel_NoOpFunctor_PowerUtils_GridConnection_PowerUtils_GridConnection(CallableSlot* target, CallableSlot* storage);

struct CallableSlot
{
    uintptr_t inlineStorage;
    void* callable;

    void Clear()
    {
        if (callable)
        {
            BSTScatterTableKernel_NoOpFunctor_PowerUtils_GridConnection_PowerUtils_GridConnection(this, this);
            callable = 0;
        }
    }
};

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline void FreeSlots(CallableSlot* slots)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, slots, false);
}

struct CallableArray
{
    uint32_t unknown00;
    struct Usage { uint32_t count, capacity; } usage;
    uint32_t flags;
    CallableSlot inlineSlot;
    CallableSlot* slots;

    void BSTScatterTableBase_dtor_Workshop_3();
};

void CallableArray::BSTScatterTableBase_dtor_Workshop_3()
{
    CallableSlot* slot = slots;
    if (slot)
    {
        for (uint32_t remaining = usage.count; remaining != 0; ++slot)
        {
            --remaining;
            slot->Clear();
        }
        FreeSlots(slots);
        usage.count = 0;
        usage.capacity = 0;
        slots = 0;
        flags = 0;
    }
    else
    {
        usage.count = 0;
        usage.capacity = 0;
        flags = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_Workshop_3

// @f4 0x140239ca0
namespace ns_BSTSmallArray_unsigned_int_4_dtor {
// BSTSmallArray_unsigned_int_4_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void BSTSmallArray_unsigned_int_4_dtor();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 18
};

void SmallArray::BSTSmallArray_unsigned_int_4_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTSmallArray_unsigned_int_4_dtor

// @f4 0x140239d30
namespace ns_std_Func_class_dtor_Workshop {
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
void std_Func_class_dtor_Workshop(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_dtor_Workshop

// @f4 0x140239d60
namespace ns_std_Func_class_dtor_Workshop_2 {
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
void std_Func_class_dtor_Workshop_2(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_dtor_Workshop_2

// @f4 0x140239e50
namespace ns_std_function_dtor_Workshop {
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
    void std_function_dtor_Workshop();
};

void ObjectStub::std_function_dtor_Workshop()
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
}   // namespace ns_std_function_dtor_Workshop

// @f4 0x140239ea0
namespace ns_std_function_dtor_Workshop_2 {
void std_function_dtor_Workshop_2(std::function<void()>* callback)
{
    callback->~function();
}
}   // namespace ns_std_function_dtor_Workshop_2

// @f4 0x140239ef0
namespace ns_hkArray_hknpShapeInstance_hkContainerHeapAllocator_dtor {
class hkMemoryAllocator
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void bufFree(void* p, int numBytes);   // 0x20
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
inline hkMemoryAllocator& hkContainerHeapAllocator_get() { return hkContainerHeapAllocator_s_alloc; }

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Slot1();
    virtual void Slot2();
    virtual void deleteThisReferencedObject();   // 0x18

    void removeReference()
    {
        if (m_memSizeAndFlags)
        {
            long expected;
            long updated;
            do
            {
                expected = m_refAndSize;
                updated = (((expected - 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange(&m_refAndSize, updated, expected) != expected);
            if ((updated & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        volatile long m_refAndSize;
        struct
        {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

struct hkContainerHeapAllocator {};

struct hknpShapeInstance
{
    char pad00[0x50];
    hkReferencedObject* m_shape;    // 0x50
    char pad58[0x28];

    ~hknpShapeInstance()
    {
        if (m_shape)
            m_shape->removeReference();
        m_shape = 0;
    }
};

template <typename T, typename A>
class hkArray
{
public:
    ~hkArray();
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x140239ef0
template <>
hkArray<hknpShapeInstance, hkContainerHeapAllocator>::~hkArray()
{
    hknpShapeInstance* data = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        data[i].~hknpShapeInstance();
    m_size = 0;
    if (m_capacityAndFlags >= 0)
        hkContainerHeapAllocator_get().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(hknpShapeInstance));
    m_data = 0;
    m_capacityAndFlags = (int)0x80000000;
}
}   // namespace ns_hkArray_hknpShapeInstance_hkContainerHeapAllocator_dtor

// @f4 0x140239fc0
namespace ns_hkArray_hkAabb_hkContainerHeapAllocator_dtor {
// Empties an hkArray of 32-byte elements and gives its buffer back to the container allocator, unless the array
// does not own its buffer.


// src: CommonLibF4 (RE/Havok/hkMemoryAllocator.h); a private stand-in until include/ has the type.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* BlockAlloc(int32_t numBytes);
    virtual void BlockFree(void* block, int32_t numBytes);
    virtual void* BufAlloc(int32_t& numBytes);
    virtual void BufFree(void* buffer, int32_t numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;  // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct Element32
{
    unsigned char unknown000[0x20];
};

// src: CommonLibF4 (RE/Havok/hkArray.h); a private stand-in until include/ has the type.
class hkArray
{
public:
    enum
    {
        kCapacityMask = 0x3FFFFFFF,
        kDontDeallocate = (int32_t)0x80000000
    };

    void hkArray_hkAabb_hkContainerHeapAllocator_dtor();

    Element32* _data;
    int32_t _size;
    int32_t _capacityAndFlags;
};

void hkArray::hkArray_hkAabb_hkContainerHeapAllocator_dtor()
{
    _size = 0;
    if ((_capacityAndFlags & kDontDeallocate) == 0)
        ContainerAllocator().BufFree(_data, (_capacityAndFlags & kCapacityMask) * sizeof(Element32));
    _data = 0;
    _capacityAndFlags = kDontDeallocate;
}
}   // namespace ns_hkArray_hkAabb_hkContainerHeapAllocator_dtor

// @f4 0x14023b040
namespace ns_Workshop_hknpWorkshopIntersectCollector_dtor {
struct Member90
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x88];
	Member90 k90;
};
void BSTObjectArena_hknpBodyId_BSTObjectArenaScrapAlloc_32_dtor(void* apThis);
extern void* hkBaseObject_vftable[];

void Workshop_hknpWorkshopIntersectCollector_dtor(Object* apThis)
{
	BSTObjectArena_hknpBodyId_BSTObjectArenaScrapAlloc_32_dtor(&apThis->k90);
	apThis->pVtable = hkBaseObject_vftable;
}
}   // namespace ns_Workshop_hknpWorkshopIntersectCollector_dtor

// @f4 0x14023b090
namespace ns_hknpDynamicCompoundShape_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hknpDynamicCompoundShape_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hknpDynamicCompoundShape_operator_new

// @f4 0x14023b0c0
namespace ns_Workshop_CheckBuildRadiusCollector_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void Workshop_CheckBuildRadiusCollector_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0xa0);
    }
}
}   // namespace ns_Workshop_CheckBuildRadiusCollector_operator_delete

// @f4 0x14023b100
namespace ns_Workshop_ForwardCastCollector_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void Workshop_ForwardCastCollector_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0xa0);
    }
}
}   // namespace ns_Workshop_ForwardCastCollector_operator_delete

// @f4 0x14023b140
namespace ns_Workshop_GroundIntersectCollector_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void Workshop_GroundIntersectCollector_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0xa0);
    }
}
}   // namespace ns_Workshop_GroundIntersectCollector_operator_delete

// @f4 0x14023b180
namespace ns_hknpAnyHitCollector_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpAnyHitCollector_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x90);
    }
}
}   // namespace ns_hknpAnyHitCollector_operator_delete

// @f4 0x14023b1c0
namespace ns_hknpCapsuleShape_operator_delete {
// Import via IAT: dllimport makes the call site bind to __imp_TlsGetValue.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

extern unsigned long hkMemoryRouter_s_memoryRouter;

// Stand-ins (Q5 flagged until include/ has the classes).
class DispatchTarget {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2(void*, uint32_t);
};

class Cls {
public:
    void* unk00;        // +0x00
    uint16_t f08;       // +0x08
    uint16_t f0a;       // +0x0a

    void hknpCapsuleShape_operator_delete(uint64_t a2);
};

void Cls::hknpCapsuleShape_operator_delete(uint64_t a2)
{
    uint16_t w = f0a;
    uint64_t idx = a2;
    if (w != 0xffff) {
        idx = w;
    }
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    DispatchTarget* tgt = *(DispatchTarget**)((char*)tls + 0x58);
    tgt->Slot2(this, (uint32_t)idx);
}
}   // namespace ns_hknpCapsuleShape_operator_delete

// @f4 0x14023b210
namespace ns_Workshop_hknpCheckShelterHitsCollector_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Allocator interface; only the block free (slot 2) is used here.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

// Per-thread memory router; its heap allocator sits at 0x58.
struct hkMemoryRouter
{
    uint8_t pad00[0x58];
    hkMemoryAllocator* heap;  // 0x58
};

// TLS slot holding the current thread's memory router.
extern unsigned long hkMemoryRouter_s_memoryRouter;

// 0x410-byte block owned by the thread's Havok heap.
struct HavokBlock
{
    uint8_t bytes[0x410];
};

// Returns a block to the current thread's Havok heap.
void Workshop_hknpCheckShelterHitsCollector_operator_delete(HavokBlock* block)
{
    if (block)
    {
        hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        router->heap->blockFree(block, sizeof(HavokBlock));
    }
}
}   // namespace ns_Workshop_hknpCheckShelterHitsCollector_operator_delete

// @f4 0x14023b250
namespace ns_hknpConvexPolytopeShape_operator_delete {
extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
__declspec(dllimport) void* TlsGetValue(uint32_t index);
}

struct Holder {
    uint64_t unk00;
    uint16_t unk08;
    uint16_t index;
};

struct Dispatcher;

struct VTable {
    uint64_t (__fastcall* unk00)(Dispatcher*, Holder*, uint32_t);
    uint64_t (__fastcall* unk08)(Dispatcher*, Holder*, uint32_t);
    uint64_t (__fastcall* unk10)(Dispatcher*, Holder*, uint32_t);
};

struct Dispatcher {
    VTable* vtable;
};

struct TlsBlock {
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
    uint64_t unk50;
    Dispatcher* dispatcher;
};

uint64_t hknpConvexPolytopeShape_operator_delete(Holder* holder, uint64_t fallback)
{
    uint32_t arg = holder->index == 0xffff ? (uint32_t)fallback : holder->index;
    TlsBlock* tls = (TlsBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Dispatcher* dispatcher = tls->dispatcher;
    return dispatcher->vtable->unk10(dispatcher, holder, arg);
}
}   // namespace ns_hknpConvexPolytopeShape_operator_delete

// @f4 0x14023b2a0
namespace ns_hknpFlippedShapeCastQueryCollector_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpFlippedShapeCastQueryCollector_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x40);
    }
}
}   // namespace ns_hknpFlippedShapeCastQueryCollector_operator_delete

// @f4 0x14023b2e0
namespace ns_hknpShapeInstance_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpShapeInstance_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x80);
    }
}
}   // namespace ns_hknpShapeInstance_operator_delete

// @f4 0x14023b320
namespace ns_hknpUniqueBodyIdHitCollector_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpUniqueBodyIdHitCollector_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x400);
    }
}
}   // namespace ns_hknpUniqueBodyIdHitCollector_operator_delete

// @f4 0x14023b360
namespace ns_Workshop_hknpWorkshopCastCollector_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void Workshop_hknpWorkshopCastCollector_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0xb0);
    }
}
}   // namespace ns_Workshop_hknpWorkshopCastCollector_operator_delete

// @f4 0x14023b3a0
namespace ns_Workshop_hknpWorkshopIntersectCollector_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void Workshop_hknpWorkshopIntersectCollector_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0xe0);
    }
}
}   // namespace ns_Workshop_hknpWorkshopIntersectCollector_operator_delete

// @f4 0x14023b410
namespace ns_BSTSmartPointer_operator_assign_Workshop {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

class BSFixedString_dtor_
{
public:
    ~BSFixedString_dtor_() throw();
    const char* data;
};

struct NamedData
{
    long refCount;
    int pad;
    BSFixedString_dtor_ first;
    BSFixedString_dtor_ second;

    static void operator delete(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
    }
};

struct NamedDataPtr
{
    NamedData* ptr;

    NamedDataPtr* BSTSmartPointer_operator_assign_Workshop(NamedData** other);
};

NamedDataPtr* NamedDataPtr::BSTSmartPointer_operator_assign_Workshop(NamedData** other)
{
    NamedData* newObj = *other;
    NamedData* old = ptr;
    if (newObj != old)
    {
        if (newObj)
            _InterlockedIncrement(&newObj->refCount);
        ptr = newObj;
        if (old)
        {
            if (_InterlockedDecrement(&old->refCount) == 0)
                delete old;
        }
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_Workshop

// @f4 0x14023b490
namespace ns_BSTSmartPointer_operator_assign_BSConnectPoint_Parent {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void BSFixedString_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void** BSTSmartPointer_operator_assign_BSConnectPoint_Parent(void** self, long* rhs) {
    long* old = static_cast<long*>(*self);
    if (rhs != old) {
        if (rhs != nullptr) {
            _InterlockedIncrement(rhs);
        }
        *self = rhs;
        if (old != nullptr && _InterlockedDecrement(old) == 0) {
            uint8_t* p = reinterpret_cast<uint8_t*>(old);
            BSFixedString_dtor(p + 0x10);
            BSFixedString_dtor(p + 8);
            HeapFree(old);
        }
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSConnectPoint_Parent

// @f4 0x14023b540
namespace ns_hkRefPtr_hknpPhysicsSystemData_operator_assign_hknpPhysicsSystemData {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

void hkRefPtr_hknpPhysicsSystemData_operator_assign_hknpPhysicsSystemData(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}
}   // namespace ns_hkRefPtr_hknpPhysicsSystemData_operator_assign_hknpPhysicsSystemData

// @f4 0x14023b5d0
namespace ns_Workshop_GroundInfo_operator_assign {
void BSTArray_CopyTo_BSTArray_TESObjectREFR_BSTArrayHeapAllocator(uint64_t, uint64_t);

int64_t Workshop_GroundInfo_operator_assign(int64_t argument1,int64_t argument2)

{

  *(uint32_t *)(argument1 + 0x38) = *(uint32_t *)(argument2 + 0x38);

  *(uint32_t *)(argument1 + 0x3c) = *(uint32_t *)(argument2 + 0x3c);

  *(uint32_t *)(argument1 + 0x44) = *(uint32_t *)(argument2 + 0x44);

  *(uint8_t *)(argument1 + 0x58) = *(uint8_t *)(argument2 + 0x58);

  *(uint8_t *)(argument1 + 0x59) = *(uint8_t *)(argument2 + 0x59);

  *(uint32_t *)(argument1 + 0x48) = *(uint32_t *)(argument2 + 0x48);

  *(uint32_t *)(argument1 + 0x4c) = *(uint32_t *)(argument2 + 0x4c);

  *(uint32_t *)(argument1 + 0x50) = *(uint32_t *)(argument2 + 0x50);

  *(uint64_t *)(argument1 + 0x28) = *(uint64_t *)(argument2 + 0x28);

  *(uint8_t *)(argument1 + 0x5a) = *(uint8_t *)(argument2 + 0x5a);

  *(uint8_t *)(argument1 + 0x5b) = *(uint8_t *)(argument2 + 0x5b);

  *(uint32_t *)(argument1 + 0x40) = *(uint32_t *)(argument2 + 0x40);

  *(uint64_t *)(argument1 + 0x30) = *(uint64_t *)(argument2 + 0x30);

  *(uint32_t *)(argument1 + 0x54) = *(uint32_t *)(argument2 + 0x54);

  BSTArray_CopyTo_BSTArray_TESObjectREFR_BSTArrayHeapAllocator((uint64_t)(argument2),(uint64_t)(argument1));

  return argument1;

}
}   // namespace ns_Workshop_GroundInfo_operator_assign

// @f4 0x14023b6c0
namespace ns_BSFile_operator_shr {
class DispatchInterface_12 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t BSFile_operator_shr(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_12*>(arg1)->Invoke(arg2, 4);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x8) + callResult1);
    *reinterpret_cast<uint64_t*>(arg1 + 0x170) = callResult1;
    return arg1;
}
}   // namespace ns_BSFile_operator_shr

// @f4 0x14023b6f0
namespace ns_BSFile_operator_shl_u_int {
struct ObjectBase
{
    virtual uint64_t unknown000(void* context, uint32_t value);
    virtual uint64_t unknown008(void* context, uint32_t value);
    virtual uint64_t unknown010(void* context, uint32_t value);
    virtual uint64_t unknown018(void* context, uint32_t value);
    virtual uint64_t unknown020(void* context, uint32_t value);
    virtual uint64_t unknown028(void* context, uint32_t value);
    virtual uint64_t unknown030(void* context, uint32_t value);
};

struct Object : ObjectBase
{
    uint64_t unknown008;
    uint8_t unknown010[0x160];
    uint64_t unknown170;
};

Object* BSFile_operator_shl_u_int(Object* object, void* context)
{
    uint64_t result = object->unknown030(context, 4);
    object->unknown008 += result;
    object->unknown170 = result;
    return object;
}
}   // namespace ns_BSFile_operator_shl_u_int

// @f4 0x14023b720
namespace ns_BSFile_operator_shl_float {
struct ObjectBase
{
    virtual uint64_t unknown000(void* context, uint32_t value);
    virtual uint64_t unknown008(void* context, uint32_t value);
    virtual uint64_t unknown010(void* context, uint32_t value);
    virtual uint64_t unknown018(void* context, uint32_t value);
    virtual uint64_t unknown020(void* context, uint32_t value);
    virtual uint64_t unknown028(void* context, uint32_t value);
    virtual uint64_t unknown030(void* context, uint32_t value);
};

struct Object : ObjectBase
{
    uint64_t unknown008;
    uint8_t unknown010[0x160];
    uint64_t unknown170;
};

Object* BSFile_operator_shl_float(Object* object, void* context)
{
    uint64_t result = object->unknown030(context, 4);
    object->unknown008 += result;
    object->unknown170 = result;
    return object;
}
}   // namespace ns_BSFile_operator_shl_float

// @f4 0x14023c300
namespace ns_BSContainer_ArrayElementDeleter_Workshop_DeletedItemInfo_operator_call {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

int BSContainer_ArrayElementDeleter_Workshop_DeletedItemInfo_operator_call(void* apArg1, void* apArg2)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg2, 0);
    return 1;
}
}   // namespace ns_BSContainer_ArrayElementDeleter_Workshop_DeletedItemInfo_operator_call

// @f4 0x14023c350
namespace ns_BSContainer_ArrayElementDeleter_PowerUtils_PowerGrid_operator_call {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void PowerUtils_PowerGrid_dtor(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

int BSContainer_ArrayElementDeleter_PowerUtils_PowerGrid_operator_call(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        PowerUtils_PowerGrid_dtor(apArg2, apArg2);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg2, 0);
    }
    return 1;
}
}   // namespace ns_BSContainer_ArrayElementDeleter_PowerUtils_PowerGrid_operator_call

// @f4 0x14023c3a0
namespace ns_BSContainer_ArrayElementDeleter_Workshop_WorkshopMenuNode_operator_call {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void Workshop_WorkshopMenuNode_dtor(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

int BSContainer_ArrayElementDeleter_Workshop_WorkshopMenuNode_operator_call(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        Workshop_WorkshopMenuNode_dtor(apArg2, apArg2);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg2, 0);
    }
    return 1;
}
}   // namespace ns_BSContainer_ArrayElementDeleter_Workshop_WorkshopMenuNode_operator_call

// @f4 0x14023c520
namespace ns_BSContainer_HashMapDeleter_operator_call_Workshop {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

struct Node
{
    char pad00[8];
    char value[1];              // 0x08
};

void BSTScatterTableBase_dtor_Workshop_3(void* value);

int BSContainer_HashMapDeleter_operator_call_Workshop(void* owner, void* unused, Node* node)
{
    if (node)
    {
        BSTScatterTableBase_dtor_Workshop_3(node->value);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
    }
    return 1;
}
}   // namespace ns_BSContainer_HashMapDeleter_operator_call_Workshop

// @f4 0x14023c570
namespace ns_BSTScrapSet_SetForEachConstShimFunctor_lambda_06d9d0e3_operator_call {
uint64_t Workshop_ExtraData_RemoveConnection(uint64_t, uint64_t, uint64_t, uint32_t, uint8_t);

uint32_t BSTScrapSet_SetForEachConstShimFunctor_lambda_06d9d0e3_operator_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    if (value1 == 0) {
        return 1;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + 0x8);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value2);
    Workshop_ExtraData_RemoveConnection(value4, value3, value1, 0, 1);
    return 1;
}
}   // namespace ns_BSTScrapSet_SetForEachConstShimFunctor_lambda_06d9d0e3_operator_call

// @f4 0x14023c5a0
namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_0befc65d_operator_call {
class DispatchInterface_21 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t BSTSetBase_SetForEachConstShimFunctor_lambda_0befc65d_operator_call(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + 0x18);
    if (!(value3 != 0)) {
        std::_Xbad_function_call();
    }
    return reinterpret_cast<DispatchInterface_21*>(value3)->Invoke();
}
}   // namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_0befc65d_operator_call

// @f4 0x14023c5d0
namespace ns_BSTScrapSet_SetForEachConstShimFunctor_lambda_0dd64cbf_operator_call {
namespace BSContainer {
enum ForEachResult : int;
}

class TESObjectREFR;

struct ScrapSetLambda {
    TESObjectREFR* value;
};

struct ScrapSetShim {
    ScrapSetLambda* lambda;
};

struct ScrapSetNodeVtable {
    char pad00[0x460];
    TESObjectREFR* (*Visit)(void* self, TESObjectREFR* value);
};

struct ScrapSetNode {
    ScrapSetNodeVtable* vtable;
};

void BSVisit_TraverseScenegraphNPCollision_lambda_c99006e5(TESObjectREFR* result, TESObjectREFR* const* value);

class BSTScrapSet_TESObjectREFR_ptr_SetForEachConstShimFunctor_lambda_0dd64cbfa5ecce4601ba228cc57401e3 {
public:
    // src: PC_PDB_2019 0x14023c5d0
    BSContainer::ForEachResult operator()(TESObjectREFR* const& akKey, TESObjectREFR* const&) const;
};

BSContainer::ForEachResult BSTScrapSet_TESObjectREFR_ptr_SetForEachConstShimFunctor_lambda_0dd64cbfa5ecce4601ba228cc57401e3::operator()(TESObjectREFR* const& akKey, TESObjectREFR* const&) const
{
    const ScrapSetShim* shim = (const ScrapSetShim*)this;
    ScrapSetNode* node = (ScrapSetNode*)akKey;
    if (node != nullptr) {
        TESObjectREFR* value = shim->lambda->value;
        TESObjectREFR* result = node->vtable->Visit(node, value);
        BSVisit_TraverseScenegraphNPCollision_lambda_c99006e5(result, &value);
    }
    return (BSContainer::ForEachResult)1;
}
}   // namespace ns_BSTScrapSet_SetForEachConstShimFunctor_lambda_0dd64cbf_operator_call

// @f4 0x14023c660
namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_6c7925db_operator_call {
uint64_t TESForm_GetFormByNumericID(uint32_t);

bool BSTSetBase_SetForEachConstShimFunctor_lambda_6c7925db_operator_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg2);
    const uint64_t callResult1 = TESForm_GetFormByNumericID(value2);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value1);
    *reinterpret_cast<uint64_t*>(value4) = callResult1;
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value1);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value6);
    return value7 == static_cast<uint64_t>(0);
}
}   // namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_6c7925db_operator_call

// @f4 0x14023c6a0
namespace ns_BSTScrapSet_SetForEachConstShimFunctor_lambda_9c9d2e4e_operator_call {
struct Object;
struct Arg1;
struct Type2_0;

struct Object
{
	Type2_0* p0;
};

struct Arg1
{
	unsigned __int64 u0;
};

struct Type2_0
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

void PowerUtils_ConnectToRadiator(unsigned __int64, unsigned __int64, unsigned __int64);

unsigned int BSTScrapSet_SetForEachConstShimFunctor_lambda_9c9d2e4e_operator_call(Object* apThis, Arg1* apArg1)
{
	PowerUtils_ConnectToRadiator(apThis->p0->u0, apArg1->u0, apThis->p0->u8);
	return 1;
}
}   // namespace ns_BSTScrapSet_SetForEachConstShimFunctor_lambda_9c9d2e4e_operator_call

// @f4 0x14023c6d0
namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_a291ff69_operator_call {
struct Object;
struct Type1_0;
struct Arg1;
struct Type3_8;
struct Type4_0;
struct Type5_10;
struct Type6_30;
struct Type7_18;

struct Object
{
	Type1_0* p0;
};

struct Type1_0
{
	Type4_0* p0;
	Type3_8* p8;
	Type5_10* p10;
	Type7_18* p18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	Type6_30* p30;
};

struct Arg1
{
	unsigned int u0;
};

struct Type3_8
{
	unsigned __int64 u0;
};

struct Type4_0
{
	unsigned __int64 u0;
};

struct Type5_10
{
	unsigned __int64 u0;
};

struct Type6_30
{
	unsigned char u0;
};

struct Type7_18
{
	unsigned char u0;
};

unsigned __int64 TESForm_GetFormByNumericID(unsigned int);
unsigned char PowerUtils_PowerGrid_CollectNodesExcludingEdge(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned char);

unsigned int BSTSetBase_SetForEachConstShimFunctor_lambda_a291ff69_operator_call(Object* apThis, Arg1* apArg1)
{
	Type1_0* v0 = apThis->p0;
	unsigned __int64 r0 = TESForm_GetFormByNumericID(apArg1->u0);
	unsigned __int64 v1 = v0->p8->u0;
	unsigned __int64 v2;
	v2 = r0;
	if (v0->p0->u0 != v1 || r0 != v0->p10->u0)
	{
	unsigned char r1 = PowerUtils_PowerGrid_CollectNodesExcludingEdge(v0->u20, r0, v0->u28, v1, v0->p10->u0, (unsigned char)v0->p30->u0);
	v0->p18->u0 = (unsigned char)r1;
	v2 = r1;
	}
	return !v0->p18->u0;
}
}   // namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_a291ff69_operator_call

// @f4 0x14023c740
namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_b5d9fab4_operator_call {
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

struct CollectFunctor {
    uint32_t BSTSetBase_SetForEachConstShimFunctor_lambda_b5d9fab4_operator_call(void* const* item);

    ScrapPointerArray** array;
};

// Appends the item to the scrap array and keeps visiting.
uint32_t CollectFunctor::BSTSetBase_SetForEachConstShimFunctor_lambda_b5d9fab4_operator_call(void* const* item) {
    ScrapPointerArray* target = *array;
    uint32_t index = target->base.AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&target->allocator), target->allocator.capacity, sizeof(void*));
    if (index != static_cast<uint32_t>(-1)) {
        void** slot = &static_cast<void**>(target->allocator.data)[index];
        new (slot) void*(*item);
    }
    return 1;
}
}   // namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_b5d9fab4_operator_call

// @f4 0x14023c800
namespace ns_BSTScrapSet_SetForEachConstShimFunctor_lambda_e509066e_operator_call {
// BSTScrapSet_SetForEachConstShimFunctor_lambda_e509066e_operator_call: form visitor: records the form id of every form the owner accepts. Always
// continues.

struct VisitedForm
{
    unsigned char pad00[0x14];
    unsigned int formID;
};

struct FormIDList
{
    void AddUnique_unsigned_int_BSTArrayHeapAllocator(unsigned int* a_formID);
};

struct FormOwner
{
    bool PowerUtils_PowerGrid_ContainsNode(VisitedForm* a_form);

    unsigned char pad00[0x50];
    FormIDList ids;
};

struct FormIDCollector
{
    unsigned int BSTScrapSet_SetForEachConstShimFunctor_lambda_e509066e_operator_call(VisitedForm** a_form);

    FormOwner** owner;
};

unsigned int FormIDCollector::BSTScrapSet_SetForEachConstShimFunctor_lambda_e509066e_operator_call(VisitedForm** a_form)
{
    VisitedForm* form = *a_form;
    FormOwner** ownerRef = owner;
    if (form && (*ownerRef)->PowerUtils_PowerGrid_ContainsNode(form)) {
        unsigned int formID = form->formID;
        (*ownerRef)->ids.AddUnique_unsigned_int_BSTArrayHeapAllocator(&formID);
    }
    return 1;
}
}   // namespace ns_BSTScrapSet_SetForEachConstShimFunctor_lambda_e509066e_operator_call

// @f4 0x14023c880
namespace ns_std_Func_class_operator_call_PowerUtils_GridAdjacencyMapNode {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
};

void std_Func_class_operator_call_PowerUtils_GridAdjacencyMapNode(char* apThis)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->F2();
}
}   // namespace ns_std_Func_class_operator_call_PowerUtils_GridAdjacencyMapNode

// @f4 0x14023c8a0
namespace ns_std_Func_class_operator_call_PowerUtils_GridConnection {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
};

void std_Func_class_operator_call_PowerUtils_GridConnection(char* apThis)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->F2();
}
}   // namespace ns_std_Func_class_operator_call_PowerUtils_GridConnection

// @f4 0x14023c9f0
namespace ns_Workshop_FindWorkshopEditItem_operator_call {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    int m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct StackObj38
{
    int m0; // +0x0
    uint8_t m4;
    uint8_t m4_hi; // +0x4
    unsigned char m6; // +0x6
};


extern int BSUntypedPointerHandle_21_5_hNull;
extern int Workshop_CurrentPowerConnectionType;
void* BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(Object*, void*);
unsigned char SplineUtils_GetClosestConnectionType(void*, void*, int, void*, void*);
void* Workshop_SetSelectedEditItem(void*, Object*, void*);
void* Workshop_QSource_PickRefUpdateEvent(int);
void* BSTEventSource_PickRefUpdateEvent_Notify(void*, void*);

void Workshop_FindWorkshopEditItem_operator_call(void* apThis, Object* ahRef, void* arContactPoint)
{
    int tmp;
    void* tmp2;
    unsigned char tmp3;
    int tmp4;
    StackObj38 tmp5;
    tmp = ahRef->m0;
    Workshop_SetSelectedEditItem(&tmp, ahRef, arContactPoint);
    tmp2 = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ahRef, &tmp2);
    tmp4 = 0;
    tmp3 = 0;
    Object2* value3 = (Object2*)tmp2;
    unsigned char result3 = SplineUtils_GetClosestConnectionType(tmp2, arContactPoint, 0, &tmp4, &tmp3);
    if (result3 != 0)
    {
        int value5 = Workshop_CurrentPowerConnectionType;
        Workshop_CurrentPowerConnectionType = tmp4;
        if (tmp4 != value5)
        {
            tmp5.m4 = 0x0; tmp5.m4_hi = 0x0;
            tmp5.m6 = 1;
            tmp5.m0 = BSUntypedPointerHandle_21_5_hNull;
            void* result4 = Workshop_QSource_PickRefUpdateEvent(value5);
            BSTEventSource_PickRefUpdateEvent_Notify(result4, &tmp5);
        }
    }
    if (value3 != 0)
    {
        Object3* sub = (Object3*)&value3->m20;
        long result6 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result6 - 1) & 0x3ff) == 0)
        {
            sub->vf1();
        }
    }
}
}   // namespace ns_Workshop_FindWorkshopEditItem_operator_call

// @f4 0x14023cac0
namespace ns_SplineUtils_GatherDirectlyConnectedSplines_operator_call {
// addr: 0x14023cac0
// src: reasoned from disassembly; PC_PDB_2019 0x14023cac0 (SplineUtils::GatherDirectlyConnectedSplines call operator)

class BSScrapArrayAllocator;

struct BSHandleRefObject {
    virtual void V00();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

struct TESObjectREFR_14023cac0 {
    char pad00[0x20];
    BSHandleRefObject handleRef;
};

struct NiPointer {
    TESObjectREFR_14023cac0* m_pObject;
};

struct GatherDirectlyConnectedSplines_14023cac0 {
    void* allocator;
    uint32_t* data;
    uint32_t capacity;
    uint32_t pad014;
    BSTArrayBase base;
};

// BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(const uint32_t& handle, TESObjectREFR_14023cac0*& out);

int SplineUtils_GatherDirectlyConnectedSplines_operator_call(GatherDirectlyConnectedSplines_14023cac0* self, const uint32_t& ahSplineRef, uint32_t)
{
    TESObjectREFR_14023cac0* raw = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ahSplineRef, raw);
    NiPointer spwireSpline;
    spwireSpline.m_pObject = raw;
    if (spwireSpline.m_pObject) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(
            reinterpret_cast<BSScrapArrayAllocator*>(self));
        uint32_t index = self->base.AddUninitialized(functor, self->capacity, 4);
        if (index != 0xffffffff) {
            uint32_t* slot = &self->data[index];
            if (slot != NULL) {
                *slot = ahSplineRef;
            }
        }
        BSHandleRefObject* ref = &spwireSpline.m_pObject->handleRef;
        if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0) {
            ref->DeleteThis();
        }
    }
    return 1;
}
}   // namespace ns_SplineUtils_GatherDirectlyConnectedSplines_operator_call

// @f4 0x14023cc30
namespace ns_Workshop_RecalculateResourcesLinkedRefChildVisitor_operator_call {
// addr: 0x14023cc30
// src: public symbol name, PC_PDB_2019 0x14023cc30 (Workshop::RecalculateResourcesLinkedRefChildVisitor call operator)

struct BSHandleRefObject {
    virtual void V00();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

struct TESObjectREFR_14023cc30 {
    char pad00[0x10];
    uint32_t formFlags;
    char pad14[0x20 - 0x14];
    BSHandleRefObject handleRef;
    char pad30[0x16c - 0x30];
    uint32_t flags16c;
    uint32_t field170;
};

template <class T> struct NiPointer {
    T* m_pObject;

    ~NiPointer() throw()
    {
        if (m_pObject)
        {
            BSHandleRefObject* ref = &m_pObject->handleRef;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0)
                ref->DeleteThis();
        }
    }
};

struct RefArray {
    TESObjectREFR_14023cc30** data;
    char pad08[8];
    uint32_t count;

    TESObjectREFR_14023cc30** begin() const { TESObjectREFR_14023cc30** p = 0; if (count) p = data; return p; }
    TESObjectREFR_14023cc30** end() const { TESObjectREFR_14023cc30** p = 0; if (count) p = data + count; return p; }
};

struct TESDataHandler {
    char pad00[0x998];
    RefArray refs;
};

struct Lambda {
    NiPointer<TESObjectREFR_14023cc30>* item;
    void* visitor;
};

// BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer
extern "C" bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(uint32_t& handle, TESObjectREFR_14023cc30*& out) throw();
// Workshop::IsResourceObject
extern "C" bool Workshop_IsResourceObject(TESObjectREFR_14023cc30* ref) throw();
// visitor helper
extern "C" int lambda_b030d93a_operator_call(const Lambda& functor, TESObjectREFR_14023cc30* child) throw();
extern "C" TESDataHandler* BSTSingletonSDMBase_pinstanceS_17;

struct Visitor {
    static int Workshop_RecalculateResourcesLinkedRefChildVisitor_operator_call(void* self, uint32_t& handle);
};

int Visitor::Workshop_RecalculateResourcesLinkedRefChildVisitor_operator_call(void* self, uint32_t& handle)
{
    NiPointer<TESObjectREFR_14023cc30> spitem;
    spitem.m_pObject = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(handle, spitem.m_pObject);
    if (!spitem.m_pObject)
        return 1;

    uint32_t flags = spitem.m_pObject->formFlags;
    if (((uint8_t)(flags >> 11) & 1) || ((uint8_t)(flags >> 5) & 1))
        return 1;
    if (!Workshop_IsResourceObject(spitem.m_pObject))
        return 1;

    Lambda lambda;
    lambda.visitor = self;
    lambda.item = &spitem;

    TESDataHandler* dataHandler = BSTSingletonSDMBase_pinstanceS_17;
    uint32_t count = dataHandler->refs.count;
    TESObjectREFR_14023cc30** it = 0;
    TESObjectREFR_14023cc30** end = 0;
    TESObjectREFR_14023cc30**& cur = it;
    cur = dataHandler->refs.begin();
    end = dataHandler->refs.end();
    for (; cur != end; ++cur)
    {
        TESObjectREFR_14023cc30* child = *it;
        if (!child)
            continue;
        if (child->field170 != 9)
            continue;
        if ((uint8_t)(child->flags16c >> 1) & 1)
            continue;
        if (!lambda_b030d93a_operator_call(lambda, child))
            return 1;
    }
    return 1;
}
}   // namespace ns_Workshop_RecalculateResourcesLinkedRefChildVisitor_operator_call

// @f4 0x14023d050
namespace ns_Workshop_RequestStoreCallback_operator_call {
// src: RTTI and modding community
class TESForm {
public:
    virtual ~TESForm();
    bool IsCreated() const;

private:
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

protected:
    long refCount;
};

// src: RTTI and the reference count mask
class BSHandleRefObject : public NiRefObject {
public:
    void IncRef() { _InterlockedIncrement(&refCount); }

    void DecRef() {
        const long count = _InterlockedExchangeAdd(&refCount, -1) - 1;
        if ((count & 0x3ff) == 0) {
            DeleteThis();
        }
    }
};

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

// src: RTTI and modding community
template <class Event>
class BSTEventSource {
public:
    void Notify(const Event& event);

private:
    struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase {};
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    BSSpinLock lock;
    bool notifying;
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent {
struct Event;
}
namespace ActorValueEvents {
struct ActorValueChangedEvent;
}

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
};

class TESObjectCELL;
class TESBoundObject;
class BGSInventoryList;
class BSExtraData;
struct LoadedRefData;

// src: reasoned from the flag check on the workshop power connection
enum class EXTRA_FLAGS_ENUM { kSkipPowerConnectionCheck = 0x40 };

class ExtraDataList {
public:
    bool GetExtraFlag(EXTRA_FLAGS_ENUM flag) const;
};

// src: RTTI and modding community
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner {
public:
    BSExtraData* GetExtraData(unsigned char type) const;

    BSTEventSource<ActorValueEvents::ActorValueChangedEvent> actorValueEvents;
    TESObjectCELL* parentCell;
    NiPoint3 rotation;
    NiPoint3 position;
    TESBoundObject* baseObject;
    LoadedRefData* loadedData;
    uint64_t unknownReferenceData;
    uint64_t unknownInventoryData;
    BGSInventoryList* inventoryList;
    ExtraDataList* extraList;
};

template <class T>
class NiPointer {
public:
    NiPointer() : ptr(nullptr) {}
    explicit NiPointer(T* object) : ptr(object) {}

    T* get() const { return ptr; }
    T* operator->() const { return ptr; }
    T& operator*() const { return *ptr; }

private:
    T* ptr;
};

class HandleManager;
class Actor;

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle {
public:
    bool operator==(const BSPointerHandle& other) const { return handle.value == other.handle.value; }

private:
    Handle handle;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    typedef T ObjectType;
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& object);

    static T* AcquirePointer(BSPointerHandle<T>& handle) {
        NiPointer<T> object;
        GetSmartPointer(handle, object);
        return object.get();
    }
};

template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<typename Interface::ObjectType> {
public:
    explicit BSPointerHandleSmartPointer(typename Interface::ObjectType* object)
        : NiPointer<typename Interface::ObjectType>(object) {}
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> ObjectRefHandleManager;
typedef BSPointerHandleSmartPointer<ObjectRefHandleManager> ObjectRefSmartPointer;

class IMessageBoxCallback {
public:
    virtual ~IMessageBoxCallback();
    virtual void operator()(char button) = 0;

private:
    long refCount;
};

// src: reasoned from the workshop selection update
struct PickRefUpdateEvent {
    ObjectRefHandle reference;
    bool selectionChanged;
    bool distanceChanged;
    bool connectionChanged;
};

class VatsEffectControl {
public:
    static void Disable(bool immediate);
};

namespace PowerUtils {
bool ItemIsPowerConnection(const TESObjectREFR& reference);
}

namespace Workshop {

// src: PC_PDB_2019 0x14023d050
struct ContextData {
    explicit ContextData(const Actor& actor);

private:
    const Actor* actor;
    TESObjectREFR* workshop;
    TESObjectCELL* cell;
    NiPoint3 position;
    NiPoint3 rotation;
};

class WorkshopMenuNode;
class ExtraData;

class RequestStoreCallback : public IMessageBoxCallback {
public:
    virtual void operator()(char acButtonPressed);

private:
    ObjectRefSmartPointer hStoreRef;
    const ContextData Context;
};

void CheckPowerConnection(ExtraData& extra, TESObjectREFR& item);
void FindAndRemoveHolotapeFromTerminal(TESObjectREFR& item);
void DestroyItem(const ContextData& context, ObjectRefSmartPointer& item, bool store,
                 bool awardResources, bool playEffects);
WorkshopMenuNode* GetSelectedWorkshopMenuNode(unsigned row, unsigned& column);
bool GetAvailableCount(unsigned& total, unsigned row, unsigned column);
void ToggleEditMode(const ContextData& context);

template <class Event>
BSTEventSource<Event>& QSource();

} // namespace Workshop

extern ObjectRefHandle Workshop_hCurrentWorkshop;
extern ObjectRefHandle Workshop_hPlacementItem;
extern const ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;
extern unsigned short Workshop_uiCurrentRow;
extern bool Workshop_bActiveEdit;
extern Actor* pPlayer_2;

// src: PC_PDB_2019 0x14023d050
void Workshop::RequestStoreCallback::operator()(char acButtonPressed)
{
    TESObjectREFR* storeRef = hStoreRef.get();
    if (storeRef) {
        storeRef->IncRef();
    }
    ObjectRefSmartPointer spstoreRef(storeRef);
    if (acButtonPressed == 0 && storeRef) {
        TESObjectREFR& item = *storeRef;
        if (!item.IsCreated() && PowerUtils::ItemIsPowerConnection(item) &&
            !item.extraList->GetExtraFlag(EXTRA_FLAGS_ENUM::kSkipPowerConnectionCheck)) {
            TESObjectREFR* workshop = ObjectRefHandleManager::AcquirePointer(Workshop_hCurrentWorkshop);
            if (workshop) {
                BSExtraData* extra = workshop->GetExtraData(0xbf);
                if (extra) {
                    CheckPowerConnection(reinterpret_cast<ExtraData&>(*extra), item);
                }
                workshop->DecRef();
            }
        }

        FindAndRemoveHolotapeFromTerminal(item);
        DestroyItem(Context, spstoreRef, true, false, false);

        TESObjectREFR* currentRef = ObjectRefHandleManager::AcquirePointer(Workshop_hPlacementItem);
        if (hStoreRef.get() == currentRef) {
            VatsEffectControl::Disable(true);
            Workshop_hPlacementItem = BSUntypedPointerHandle_21_5_hNull;
        }

        unsigned column = 0;
        unsigned total = 0;
        if (GetSelectedWorkshopMenuNode(Workshop_uiCurrentRow, column) &&
            GetAvailableCount(total, Workshop_uiCurrentRow, column) && total != 0 &&
            (Workshop_hPlacementItem == BSUntypedPointerHandle_21_5_hNull || !Workshop_bActiveEdit)) {
            const ContextData workshopContext(*pPlayer_2);
            ToggleEditMode(workshopContext);
        }
        if (currentRef) {
            currentRef->DecRef();
        }
    }

    PickRefUpdateEvent tempEvent;
    tempEvent.distanceChanged = false;
    tempEvent.connectionChanged = false;
    tempEvent.selectionChanged = true;
    tempEvent.reference = Workshop_hPlacementItem;
    QSource<PickRefUpdateEvent>().Notify(tempEvent);
    if (storeRef) {
        storeRef->DecRef();
    }
}
}   // namespace ns_Workshop_RequestStoreCallback_operator_call

// @f4 0x14023d290
namespace ns_Workshop_RunBedChecksLinkedRefChildVisitor_operator_call {
struct Lk23d290Sub {
    void **vtbl;
    long refs;
};

struct Lk23d290Obj {
    char pad00[0x20];
    Lk23d290Sub sub;
};

int Workshop_CheckBed(Lk23d290Obj *obj);
int BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void *a, Lk23d290Obj **out);

int Workshop_RunBedChecksLinkedRefChildVisitor_operator_call(void *unused, void *ctx)
{
    Lk23d290Obj *p = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ctx, &p);
    Lk23d290Obj *obj = p;
    if (obj) {
        Workshop_CheckBed(obj);
        Lk23d290Sub *sub = &obj->sub;
        if (((_InterlockedExchangeAdd(&sub->refs, -1) - 1) & 0x3ff) == 0) {
            ((void (*)(void *))sub->vtbl[1])(sub);
        }
    }
    return 1;
}
}   // namespace ns_Workshop_RunBedChecksLinkedRefChildVisitor_operator_call

// @f4 0x14023d4b0
namespace ns_BSPointerHandleSmartPointer_scalar_deleting_dtor_Workshop {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

typedef void (*FUN_VTABLE_DTOR)(void*);

struct RefCounted {
    void** vtable;
    volatile long refCount;
};

struct NiPointer_TESObjectREFR_scalar_deleting_dtor_Struct {
    RefCounted* ptr;
};

extern "C" NiPointer_TESObjectREFR_scalar_deleting_dtor_Struct* BSPointerHandleSmartPointer_scalar_deleting_dtor_Workshop(NiPointer_TESObjectREFR_scalar_deleting_dtor_Struct* self, int flags)
{
    RefCounted* obj = self->ptr;
    if (obj != nullptr) {
        RefCounted* base = reinterpret_cast<RefCounted*>(
            reinterpret_cast<uint8_t*>(obj) + 0x20);
        long prev = _InterlockedExchangeAdd(&base->refCount, -1);
        if (((prev - 1) & 0x3ff) == 0) {
            FUN_VTABLE_DTOR dtor =
                reinterpret_cast<FUN_VTABLE_DTOR>(base->vtable[1]);
            dtor(base);
        }
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BSPointerHandleSmartPointer_scalar_deleting_dtor_Workshop

// @f4 0x14023d530
namespace ns_BSTArray_scalar_deleting_dtor_Workshop {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BSTArray_scalar_deleting_dtor_Workshop(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    BSTArrayBase_dtor(&object->size);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTArray_scalar_deleting_dtor_Workshop

// @f4 0x14023d5b0
namespace ns_BSTArray_scalar_deleting_dtor_Workshop_2 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BSTArray_scalar_deleting_dtor_Workshop_2(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    BSTArrayBase_dtor(&object->size);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTArray_scalar_deleting_dtor_Workshop_2

// @f4 0x14023d630
namespace ns_BSTEventSink_Bleedout_Event_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSTEventSink_Bleedout_Event_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTEventSink_Bleedout_Event_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSTEventSink_Bleedout_Event_vftable;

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
}   // namespace ns_BSTEventSink_Bleedout_Event_scalar_deleting_dtor

// @f4 0x14023d680
namespace ns_BSTEventSink_LocationLinked_Event_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSTEventSink_LocationLinked_Event_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTEventSink_LocationLinked_Event_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSTEventSink_LocationLinked_Event_vftable;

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
}   // namespace ns_BSTEventSink_LocationLinked_Event_scalar_deleting_dtor

// @f4 0x14023d6d0
namespace ns_BSTEventSink_TESHarvestEvent_ItemHarvested_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSTEventSink_TESHarvestEvent_ItemHarvested_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTEventSink_TESHarvestEvent_ItemHarvested_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSTEventSink_TESHarvestEvent_ItemHarvested_vftable;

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
}   // namespace ns_BSTEventSink_TESHarvestEvent_ItemHarvested_scalar_deleting_dtor

// @f4 0x14023d720
namespace ns_BSTEventSink_TESDestructionStageChangedEvent_scalar_deleting_dtor {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct TESDestructionStageChangedEvent;
template<class Event>
struct BSTEventSink
{
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, void* source);

    BSTEventSink* BSTEventSink_TESDestructionStageChangedEvent_scalar_deleting_dtor(uint32_t flags);
};

template<>
BSTEventSink<TESDestructionStageChangedEvent>*
BSTEventSink<TESDestructionStageChangedEvent>::BSTEventSink_TESDestructionStageChangedEvent_scalar_deleting_dtor(uint32_t flags)
{
    this->BSTEventSink::~BSTEventSink();
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTEventSink_TESDestructionStageChangedEvent_scalar_deleting_dtor

// @f4 0x14023d770
namespace ns_BSTEventSink_TESOpenCloseEvent_scalar_deleting_dtor {
struct MemoryManager;
struct TESOpenCloseEvent;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, int32_t alignment);

inline void FreeMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

// Receiver interface for an event type.
template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

// Scalar deleting destructor: resets the vtable and frees the object when bit 0 of flags is set.
BSTEventSink<TESOpenCloseEvent>* BSTEventSink_TESOpenCloseEvent_scalar_deleting_dtor(BSTEventSink<TESOpenCloseEvent>* sink, uint8_t flags)
{
    sink->BSTEventSink<TESOpenCloseEvent>::~BSTEventSink();
    if (flags & 1)
    {
        FreeMemory(sink);
    }
    return sink;
}
}   // namespace ns_BSTEventSink_TESOpenCloseEvent_scalar_deleting_dtor

// @f4 0x14023d7c0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_Workshop {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<uint, BSTSet<PowerUtils::GridConnection,BSTScatterTableDefaultHashPolicy>*>: one slot of the hash table.
struct UintBSTSetPowerUtils_GridConnectionBSTScatterTableDefaultHashPolicyEntry {
    uint32_t key;
    void* value;
    UintBSTSetPowerUtils_GridConnectionBSTScatterTableDefaultHashPolicyEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintBSTSetPowerUtils_GridConnectionBSTScatterTableDefaultHashPolicyEntry* BSTScatterTableEntry_scalar_deleting_dtor_Workshop(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintBSTSetPowerUtils_GridConnectionBSTScatterTableDefaultHashPolicyEntry* UintBSTSetPowerUtils_GridConnectionBSTScatterTableDefaultHashPolicyEntry::BSTScatterTableEntry_scalar_deleting_dtor_Workshop(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_Workshop

// @f4 0x14023d810
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_Workshop_2 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<TESObjectREFR*, BSTArray<BSTTuple3<TESObjectREFR*,float,uint>,BSTArrayHeapAllocator>*>: one slot of the hash table.
struct TESObjectREFRBSTArrayBSTTuple3TESObjectREFRFloatUintBSTArrayHeapAllocatorEntry {
    void* key;
    void* value;
    TESObjectREFRBSTArrayBSTTuple3TESObjectREFRFloatUintBSTArrayHeapAllocatorEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    TESObjectREFRBSTArrayBSTTuple3TESObjectREFRFloatUintBSTArrayHeapAllocatorEntry* BSTScatterTableEntry_scalar_deleting_dtor_Workshop_2(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
TESObjectREFRBSTArrayBSTTuple3TESObjectREFRFloatUintBSTArrayHeapAllocatorEntry* TESObjectREFRBSTArrayBSTTuple3TESObjectREFRFloatUintBSTArrayHeapAllocatorEntry::BSTScatterTableEntry_scalar_deleting_dtor_Workshop_2(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_Workshop_2

// @f4 0x14023d860
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_Workshop_3 {
struct Object
{
    uint8_t unknown000[8];
    uint64_t unknown008;
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(unsigned char* table, int* value);
void MemoryManager_Deallocate(unsigned char* table, Object* object, int index);

Object* BSTScatterTableEntry_scalar_deleting_dtor_Workshop_3(Object* object, uint8_t flags)
{
    object->unknown008 = 0;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_Workshop_3

// @f4 0x14023d8b0
namespace ns_BSTSet_scalar_deleting_dtor_Workshop {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTScatterTableBase_dtor_Workshop_3(void*, int);

void* BSTSet_scalar_deleting_dtor_Workshop(void* apArg1, int apArg2)
{
    BSTScatterTableBase_dtor_Workshop_3((char*)apArg1 + 8, apArg2);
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
}   // namespace ns_BSTSet_scalar_deleting_dtor_Workshop

// @f4 0x14023d910
namespace ns_BSTSmartPointer_scalar_deleting_dtor_Workshop {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    unsigned char m10; // +0x10
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);

Object* BSTSmartPointer_scalar_deleting_dtor_Workshop(Object* apArg1, int apArg2)
{
    void* value6 = apArg1->m0;
    if (apArg1->m0 != 0)
    {
        Object2* value = apArg1->m0;
        if (_InterlockedDecrement((long*)&apArg1->m0->m0) == 0)
        {
            BSFixedString_dtor(&value->m10);
            BSFixedString_dtor(&value->m8);
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value, 0);
        }
        value6 = value;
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
}   // namespace ns_BSTSmartPointer_scalar_deleting_dtor_Workshop

// @f4 0x14023d9c0
namespace ns_std_Func_base_scalar_deleting_dtor_Workshop {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char std_Func_base_vftable_2;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* std_Func_base_scalar_deleting_dtor_Workshop(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &std_Func_base_vftable_2;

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
}   // namespace ns_std_Func_base_scalar_deleting_dtor_Workshop

// @f4 0x14023da10
namespace ns_std_Func_base_scalar_deleting_dtor_Workshop_2 {
struct HeapManager;
extern HeapManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(HeapManager* heap, int* state);
void MemoryManager_Deallocate(HeapManager* heap, void* block, bool aligned);

// std::_Func_base<BSContainer::ForEachResult, const PowerUtils::GridConnection&> vtable.  src: RTTI
extern const void* std_Func_base_vftable[];

// The callable base of a std::function<ForEachResult (const GridConnection&)>.  src: RTTI
struct GridConnectionFuncBase {
    const void* const* vtable;

    GridConnectionFuncBase* std_Func_base_scalar_deleting_dtor_Workshop_2(uint32_t flags);
};

// Scalar deleting destructor: restores the base vtable and frees the block when asked.
GridConnectionFuncBase* GridConnectionFuncBase::std_Func_base_scalar_deleting_dtor_Workshop_2(uint32_t flags)
{
    vtable = std_Func_base_vftable;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_std_Func_base_scalar_deleting_dtor_Workshop_2

// @f4 0x14023da60
namespace ns_std_Func_impl_scalar_deleting_dtor_Workshop {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char std_Func_base_vftable_2;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* std_Func_impl_scalar_deleting_dtor_Workshop(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &std_Func_base_vftable_2;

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
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_Workshop

// @f4 0x14023dab0
namespace ns_std_Func_impl_scalar_deleting_dtor_Workshop_2 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char std_Func_base_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* std_Func_impl_scalar_deleting_dtor_Workshop_2(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &std_Func_base_vftable;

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
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_Workshop_2

// @f4 0x14023db00
namespace ns_std_Func_impl_scalar_deleting_dtor_Workshop_3 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char std_Func_base_vftable_2;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* std_Func_impl_scalar_deleting_dtor_Workshop_3(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &std_Func_base_vftable_2;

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
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_Workshop_3

// @f4 0x14023db50
namespace ns_std_Func_impl_scalar_deleting_dtor_Workshop_4 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char std_Func_base_vftable_2;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* std_Func_impl_scalar_deleting_dtor_Workshop_4(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &std_Func_base_vftable_2;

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
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_Workshop_4

// @f4 0x14023dba0
namespace ns_std_Func_impl_scalar_deleting_dtor_Workshop_5 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char std_Func_base_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* std_Func_impl_scalar_deleting_dtor_Workshop_5(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &std_Func_base_vftable;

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
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_Workshop_5

// @f4 0x14023dbf0
namespace ns_std_Func_impl_scalar_deleting_dtor_Workshop_6 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char std_Func_base_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* std_Func_impl_scalar_deleting_dtor_Workshop_6(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &std_Func_base_vftable;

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
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_Workshop_6

// @f4 0x14023dc40
namespace ns_std_Func_impl_scalar_deleting_dtor_Workshop_7 {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const uint8_t std_Func_base_vftable[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct GridConnectionCallable
{
    const void* dispatch;
};

GridConnectionCallable* std_Func_impl_scalar_deleting_dtor_Workshop_7(GridConnectionCallable* callable, uint32_t deletionFlags)
{
    callable->dispatch = std_Func_base_vftable;
    if (deletionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, callable, false);
    }
    return callable;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_Workshop_7

// @f4 0x14023dc90
namespace ns_std_Func_impl_scalar_deleting_dtor_Workshop_8 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char std_Func_base_vftable_2;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* std_Func_impl_scalar_deleting_dtor_Workshop_8(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &std_Func_base_vftable_2;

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
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_Workshop_8

// @f4 0x14023dce0
namespace ns_std_Func_impl_scalar_deleting_dtor_Workshop_9 {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

namespace BSContainer
{
    // Whether a container walk goes on.  src: RTTI
    enum ForEachResult
    {
        kStop,
        kContinue
    };
}

namespace PowerUtils
{
    struct GridAdjacencyMapNode;  // src: RTTI
}

// The stored callable of a std::function<BSContainer::ForEachResult(PowerUtils::GridAdjacencyMapNode&)>.
class AdjacencyNodeCallback : public std::_Func_base<BSContainer::ForEachResult, PowerUtils::GridAdjacencyMapNode&>
{
public:
    AdjacencyNodeCallback* std_Func_impl_scalar_deleting_dtor_Workshop_9(uint32_t flags);
};

// Deleting destructor: tears down to the std::function base and frees the object when asked to.
AdjacencyNodeCallback* AdjacencyNodeCallback::std_Func_impl_scalar_deleting_dtor_Workshop_9(uint32_t flags)
{
    this->std::_Func_base<BSContainer::ForEachResult, PowerUtils::GridAdjacencyMapNode&>::~_Func_base();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_Workshop_9

// @f4 0x14023dd30
namespace ns_std_Func_impl_scalar_deleting_dtor_Workshop_10 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char std_Func_base_vftable_2;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* std_Func_impl_scalar_deleting_dtor_Workshop_10(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &std_Func_base_vftable_2;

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
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_Workshop_10

// @f4 0x14023dd80
namespace ns_std_Func_impl_scalar_deleting_dtor_Workshop_11 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char std_Func_base_vftable_2;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* std_Func_impl_scalar_deleting_dtor_Workshop_11(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &std_Func_base_vftable_2;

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
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_Workshop_11

// @f4 0x14023ddd0
namespace ns_std_Func_impl_scalar_deleting_dtor_Workshop_12 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char std_Func_base_vftable_2;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* std_Func_impl_scalar_deleting_dtor_Workshop_12(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &std_Func_base_vftable_2;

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
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_Workshop_12

// @f4 0x14023de20
namespace ns_Workshop_CheckBuildRadiusCollector_scalar_deleting_dtor {
// The SDK headers are not reachable from the checker's include path — declare
// the import directly so the call binds to the image's __imp_ thunk.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);

// Private stand-ins (Q5 debt).
class hkBaseObject {
public:
    virtual ~hkBaseObject();
};

struct ObjectRegisterer {
    virtual void open();
    virtual void close();
    virtual void registerObject(void* object, unsigned int size);   // vft[2] = +0x10
};

extern unsigned int hkMemoryRouter_s_memoryRouter;   // slot index into the per-thread block

// Initializes the base object in place; when the request flag is set, hands
// the finished object to the thread's registry with its record size.
hkBaseObject* Workshop_CheckBuildRadiusCollector_scalar_deleting_dtor(hkBaseObject* self, unsigned char flags)
{
    self->hkBaseObject::hkBaseObject();

    if ((flags & 1) != 0) {
        void* threadBlock = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        ObjectRegisterer* registrar = *reinterpret_cast<ObjectRegisterer**>(
            static_cast<char*>(threadBlock) + 0x58);
        registrar->registerObject(self, 0xA0);
    }

    return self;
}
}   // namespace ns_Workshop_CheckBuildRadiusCollector_scalar_deleting_dtor

// @f4 0x14023de60
namespace ns_Workshop_ForwardCastCollector_scalar_deleting_dtor {
// Declare the import directly: the checker's include path lacks the SDK um headers.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);

// Private stand-ins (Q5 debt).
class hkBaseObject {
public:
    virtual ~hkBaseObject();
};

struct ObjectRegisterer {
    virtual void open();
    virtual void close();
    virtual void registerObject(void* object, unsigned int size);   // vft[2] = +0x10
};

extern unsigned int hkMemoryRouter_s_memoryRouter;   // slot index into the per-thread block

// Twin of the base-object initializer for its sibling allocation site.
hkBaseObject* Workshop_ForwardCastCollector_scalar_deleting_dtor(hkBaseObject* self, unsigned char flags)
{
    self->hkBaseObject::hkBaseObject();

    if ((flags & 1) != 0) {
        void* threadBlock = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        ObjectRegisterer* registrar = *reinterpret_cast<ObjectRegisterer**>(
            static_cast<char*>(threadBlock) + 0x58);
        registrar->registerObject(self, 0xA0);
    }

    return self;
}
}   // namespace ns_Workshop_ForwardCastCollector_scalar_deleting_dtor

// @f4 0x14023dea0
namespace ns_Workshop_GroundIntersectCollector_scalar_deleting_dtor {
// Declare the import directly: the checker's include path lacks the SDK um headers.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);

// Private stand-ins (Q5 debt).
class hkBaseObject {
public:
    virtual ~hkBaseObject();
};

struct ObjectRegisterer {
    virtual void open();
    virtual void close();
    virtual void registerObject(void* object, unsigned int size);   // vft[2] = +0x10
};

extern unsigned int hkMemoryRouter_s_memoryRouter;   // slot index into the per-thread block

// Third allocation site of the base-object initializer.
hkBaseObject* Workshop_GroundIntersectCollector_scalar_deleting_dtor(hkBaseObject* self, unsigned char flags)
{
    self->hkBaseObject::hkBaseObject();

    if ((flags & 1) != 0) {
        void* threadBlock = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        ObjectRegisterer* registrar = *reinterpret_cast<ObjectRegisterer**>(
            static_cast<char*>(threadBlock) + 0x58);
        registrar->registerObject(self, 0xA0);
    }

    return self;
}
}   // namespace ns_Workshop_GroundIntersectCollector_scalar_deleting_dtor

// @f4 0x14023dee0
namespace ns_ExamineConfirmMenu_ICallback_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char ExamineConfirmMenu_ICallback_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* ExamineConfirmMenu_ICallback_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &ExamineConfirmMenu_ICallback_vftable;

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
}   // namespace ns_ExamineConfirmMenu_ICallback_scalar_deleting_dtor

// @f4 0x14023df30
namespace ns_IMessageBoxCallback_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IMessageBoxCallback_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* IMessageBoxCallback_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IMessageBoxCallback_vftable;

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
}   // namespace ns_IMessageBoxCallback_scalar_deleting_dtor

// @f4 0x14023df80
namespace ns_Workshop_MainStatusHandler_scalar_deleting_dtor {
// ExtraOcclusionPlaneRefData constructor. // src: RTTI (owner in pack.json)

extern "C" {
    extern char Workshop_MainStatusHandler_vftable[];
    extern char BSTEventSink_MainStatus_StageEvent_vftable[];
    extern int MemoryManager_Instance_uiinitFence;
    extern char MemoryManager_Instance_cbuffer[];
    void MainStatus_UnregisterForStageEvents(void*);
    void MemoryManager_UpdateInitState(void*, void*);
    void MemoryManager_Deallocate(void*, void*, void*);
}

struct Workshop_MainStatusHandler_scalar_deleting_dtor {
    void* vptr;

    Workshop_MainStatusHandler_scalar_deleting_dtor(int flag);
};

Workshop_MainStatusHandler_scalar_deleting_dtor::Workshop_MainStatusHandler_scalar_deleting_dtor(int flag)
{
    vptr = Workshop_MainStatusHandler_vftable;
    MainStatus_UnregisterForStageEvents(this);
    vptr = BSTEventSink_MainStatus_StageEvent_vftable;
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
}
}   // namespace ns_Workshop_MainStatusHandler_scalar_deleting_dtor

// @f4 0x14023dff0
namespace ns_PowerUtils_PowerGrid_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void PowerUtils_PowerGrid_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* PowerUtils_PowerGrid_scalar_deleting_dtor(void* object, uint32_t flags)
{
    PowerUtils_PowerGrid_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_PowerUtils_PowerGrid_scalar_deleting_dtor

// @f4 0x14023f030
namespace ns_BSTObjectArena_hknpBodyId_BSTObjectArenaScrapAlloc_32_Add_Workshop {
void* BSTObjectArena_hknpBodyId_BSTObjectArenaScrapAlloc_32_Reserve(void*, void*);

int BSTObjectArena_hknpBodyId_BSTObjectArenaScrapAlloc_32_Add_Workshop(void* apArg1, void* apArg2)
{
    void* result = BSTObjectArena_hknpBodyId_BSTObjectArenaScrapAlloc_32_Reserve(apArg1, apArg2);
    if (result != 0)
    {
        *(int*)result = *(int*)apArg2;
    }
    int value = *(int*)((uint8_t*)apArg1 + 0x38);
    value--;
    return value;
}
}   // namespace ns_BSTObjectArena_hknpBodyId_BSTObjectArenaScrapAlloc_32_Add_Workshop

// @f4 0x14023f060
namespace ns_BSTObjectArena_hknpBodyId_BSTObjectArenaScrapAlloc_32_Add_Workshop_2 {
void* BSTObjectArena_hknpBodyId_BSTObjectArenaScrapAlloc_32_Reserve(void*, void*);

int BSTObjectArena_hknpBodyId_BSTObjectArenaScrapAlloc_32_Add_Workshop_2(void* apArg1, void* apArg2)
{
    void* result = BSTObjectArena_hknpBodyId_BSTObjectArenaScrapAlloc_32_Reserve(apArg1, apArg2);
    if (result != 0)
    {
        *(int*)result = *(int*)apArg2;
    }
    int value = *(int*)((uint8_t*)apArg1 + 0x38);
    value--;
    return value;
}
}   // namespace ns_BSTObjectArena_hknpBodyId_BSTObjectArenaScrapAlloc_32_Add_Workshop_2

// @f4 0x14023f090
namespace ns_PowerUtils_PowerGrid_AddEdge_u_int_u_int_u_int {
struct LinkTable;

void PowerUtils_PowerGrid_AddEdgeToNode(LinkTable* table, uint32_t first, uint32_t second, uint32_t flags);

// Applies the link operation in both directions between two distinct entries.
void PowerUtils_PowerGrid_AddEdge_u_int_u_int_u_int(LinkTable* table, uint32_t first, uint32_t second, uint32_t flags)
{
    if (first != second)
    {
        PowerUtils_PowerGrid_AddEdgeToNode(table, first, second, flags);
        PowerUtils_PowerGrid_AddEdgeToNode(table, second, first, flags);
    }
}
}   // namespace ns_PowerUtils_PowerGrid_AddEdge_u_int_u_int_u_int

// @f4 0x14023f0e0
namespace ns_PowerUtils_PowerGrid_AddEdge_TESObjectREFR_TESObjectREFR_TESObjectREFR {
struct Arg3;
struct Arg2;
struct Arg1;

struct Arg3
{
	char pad00[0x14];
	unsigned int u14;
};

struct Arg2
{
	char pad00[0x14];
	unsigned int u14;
};

struct Arg1
{
	char pad00[0x14];
	unsigned int u14;
};

void PowerUtils_PowerGrid_AddEdgeToNode(unsigned __int64, unsigned int, unsigned int, unsigned int);

void PowerUtils_PowerGrid_AddEdge_TESObjectREFR_TESObjectREFR_TESObjectREFR(unsigned __int64 auiArg0, Arg1* apArg1, Arg2* apArg2, Arg3* apArg3)
{
	unsigned int v0;
	if (apArg3)
	{
	v0 = apArg3->u14;
	}
	else
	{
	v0 = 0;
	}
	unsigned int v1 = apArg2->u14;
	unsigned int v2 = apArg1->u14;
	if (v2 != v1)
	{
	PowerUtils_PowerGrid_AddEdgeToNode(auiArg0, v2, v1, v0);
	PowerUtils_PowerGrid_AddEdgeToNode(auiArg0, v1, v2, v0);
	}
}
}   // namespace ns_PowerUtils_PowerGrid_AddEdge_TESObjectREFR_TESObjectREFR_TESObjectREFR

// @f4 0x14023f450
namespace ns_BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_16_AddUninitialized {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x10>, public BSTArrayBase {
public:
    uint32_t BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_16_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_16_AddUninitialized()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x10> > functor(this);
    return AddUninitialized(functor, oldCapacity, 4);
}
}   // namespace ns_BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_16_AddUninitialized

// @f4 0x14023f490
namespace ns_BSTArray_Workshop_DeletedItemInfo_BSTArrayHeapAllocator_AddUninitialized {
struct Workshop_DeletedItemInfo;  // Workshop::DeletedItemInfo

// BSTArray<Workshop::DeletedItemInfo*, BSTArrayHeapAllocator>
struct Workshop_DeletedItemInfoPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Workshop_DeletedItemInfoPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(Workshop_DeletedItemInfo*));
}
}   // namespace ns_BSTArray_Workshop_DeletedItemInfo_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x14023f4d0
namespace ns_BSTArray_AddUninitialized_Workshop {
struct Workshop_MatchingConnectPoint;  // Workshop::MatchingConnectPoint

// BSTArray<Workshop::MatchingConnectPoint*, BSTArrayHeapAllocator>
struct Workshop_MatchingConnectPointPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Workshop_MatchingConnectPointPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(Workshop_MatchingConnectPoint*));
}
}   // namespace ns_BSTArray_AddUninitialized_Workshop

// @f4 0x14023f510
namespace ns_BSTArray_AddUninitialized_Workshop_2 {
struct BSTEventSinkWorkshop_BuildableAreaEvent;  // BSTEventSink<Workshop::BuildableAreaEvent>

// BSTArray<BSTEventSink<Workshop::BuildableAreaEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_BuildableAreaEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkWorkshop_BuildableAreaEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkWorkshop_BuildableAreaEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_Workshop_2

// @f4 0x14023f550
namespace ns_BSTArray_AddUninitialized_Workshop_3 {
struct BSTEventSinkWorkshop_ItemDestroyedEvent;  // BSTEventSink<Workshop::ItemDestroyedEvent>

// BSTArray<BSTEventSink<Workshop::ItemDestroyedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemDestroyedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkWorkshop_ItemDestroyedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkWorkshop_ItemDestroyedEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_Workshop_3

// @f4 0x14023f590
namespace ns_BSTArray_AddUninitialized_Workshop_4 {
struct BSTEventSinkWorkshop_ItemGrabbedEvent;  // BSTEventSink<Workshop::ItemGrabbedEvent>

// BSTArray<BSTEventSink<Workshop::ItemGrabbedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemGrabbedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkWorkshop_ItemGrabbedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkWorkshop_ItemGrabbedEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_Workshop_4

// @f4 0x14023f5d0
namespace ns_BSTArray_AddUninitialized_Workshop_5 {
struct BSTEventSinkWorkshop_ItemMovedEvent;  // BSTEventSink<Workshop::ItemMovedEvent>

// BSTArray<BSTEventSink<Workshop::ItemMovedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemMovedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkWorkshop_ItemMovedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkWorkshop_ItemMovedEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_Workshop_5

// @f4 0x14023f610
namespace ns_BSTArray_AddUninitialized_Workshop_6 {
struct BSTEventSinkWorkshop_ItemPlacedEvent;  // BSTEventSink<Workshop::ItemPlacedEvent>

// BSTArray<BSTEventSink<Workshop::ItemPlacedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemPlacedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkWorkshop_ItemPlacedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkWorkshop_ItemPlacedEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_Workshop_6

// @f4 0x14023f650
namespace ns_BSTArray_AddUninitialized_Workshop_7 {
struct BSTEventSinkWorkshop_ItemRepairedEvent;  // BSTEventSink<Workshop::ItemRepairedEvent>

// BSTArray<BSTEventSink<Workshop::ItemRepairedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemRepairedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkWorkshop_ItemRepairedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkWorkshop_ItemRepairedEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_Workshop_7

// @f4 0x14023f690
namespace ns_BSTArray_AddUninitialized_Workshop_8 {
struct BSTEventSinkWorkshop_ItemScrappedEvent;  // BSTEventSink<Workshop::ItemScrappedEvent>

// BSTArray<BSTEventSink<Workshop::ItemScrappedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemScrappedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkWorkshop_ItemScrappedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkWorkshop_ItemScrappedEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_Workshop_8

// @f4 0x14023f6d0
namespace ns_BSTArray_AddUninitialized_Workshop_9 {
struct BSTEventSinkPickRefUpdateEvent;  // BSTEventSink<PickRefUpdateEvent>

// BSTArray<BSTEventSink<PickRefUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPickRefUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkPickRefUpdateEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkPickRefUpdateEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_Workshop_9

// @f4 0x14023f710
namespace ns_BSTArray_AddUninitialized_Workshop_10 {
struct BSTEventSinkWorkshop_PlacementStatusEvent;  // BSTEventSink<Workshop::PlacementStatusEvent>

// BSTArray<BSTEventSink<Workshop::PlacementStatusEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_PlacementStatusEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkWorkshop_PlacementStatusEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkWorkshop_PlacementStatusEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_Workshop_10
