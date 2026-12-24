// Functions of shared/misc/BGSInventoryInterface in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <stdint.h>
#include <intrin.h>
#include <atomic>
#include <emmintrin.h>
#include "BSTArray.h"
#include <Windows.h>
#include <new>
#include "BSSpinLock.h"

// @f4 0x1401a3380
namespace ns_BGSInventoryInterface_lambda_3763db3e_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BGSInventoryInterface_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_BGSInventoryInterface_lambda_3763db3e_ctor

// @f4 0x1401a33a0
namespace ns_BGSInventoryInterface_lambda_3763db3e_operator_call {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool BGSInventoryInterface_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::BGSInventoryInterface_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace ns_BGSInventoryInterface_lambda_3763db3e_operator_call

// @f4 0x1401a3480
namespace ns_InventoryInterface_Handle_ctor_BGSInventoryInterface {
uint64_t BGSInventoryInterface_IncRefCount(uint64_t, uint64_t);

extern uint64_t BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;

uint64_t InventoryInterface_Handle_ctor_BGSInventoryInterface(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>(arg1) = value1;
    if (value1 == 0xffffffffu) {
        return arg1;
    }
    const uint64_t value3 = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
    BGSInventoryInterface_IncRefCount(value3, arg1);
    return arg1;
}
}   // namespace ns_InventoryInterface_Handle_ctor_BGSInventoryInterface

// @f4 0x1401a34b0
namespace ns_InventoryInterface_Handle_ctor_uint {
struct Handle;
extern void* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
void BGSInventoryInterface_IncRefCount(void* table, Handle* h);

struct Handle {
    uint32_t id;
};

Handle* InventoryInterface_Handle_ctor_uint(Handle* self, const Handle* other)
{
    self->id = other->id;
    if (self->id != 0xffffffff)
        BGSInventoryInterface_IncRefCount(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, self);
    return self;
}
}   // namespace ns_InventoryInterface_Handle_ctor_uint

// @f4 0x1401a34e0
namespace ns_InventoryInterface_Handle_operator_assign {
extern "C" void* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
extern "C" void BGSInventoryInterface_DecRefCount(void* self, void* handle);
extern "C" void BGSInventoryInterface_IncRefCount(void* self, void* handle);

extern "C" void* InventoryInterface_Handle_operator_assign(void* self, int* src)
{
    if (*reinterpret_cast<int*>(self) != -1) {
        BGSInventoryInterface_DecRefCount(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, self);
    }
    int value = *src;
    *reinterpret_cast<int*>(self) = value;
    if (value != -1) {
        BGSInventoryInterface_IncRefCount(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, self);
    }
    return self;
}
}   // namespace ns_InventoryInterface_Handle_operator_assign

// @f4 0x1401a3530
namespace ns_InventoryInterface_Handle_dtor {
// The entry the id is looked up in.  src: reasoned name
extern "C" struct EntryTable* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;

// Looks the id up in the table.  src: reasoned name
extern "C" void BGSInventoryInterface_DecRefCount(struct EntryTable* table, uint32_t* id);

// The object holding a table id; its first field is the id.
// src: reasoned name
struct TableId {
    uint32_t id;  // 0x00
};

// Looks the id up in the global table unless it is the invalid id.
// src: reasoned name
void TableId_Lookup(TableId* self)
{
    if (BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface != NULL && self->id != 0xFFFFFFFF)
        BGSInventoryInterface_DecRefCount(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, &self->id);
}
}   // namespace ns_InventoryInterface_Handle_dtor

// @f4 0x1401a3730
namespace ns_BGSInventoryInterface_IsValidHandle {
bool BGSInventoryInterface_IsValidHandle(const int* value)
{
    return *value != -1;
}
}   // namespace ns_BGSInventoryInterface_IsValidHandle

// @f4 0x1401a3740
namespace ns_BGSInventoryInterface_GetObjectA {
extern "C" void* BGSInventoryInterface_RequestInventoryItem();

extern "C" void* BGSInventoryInterface_GetObjectA()
{
    void* ptr = BGSInventoryInterface_RequestInventoryItem();

    if (ptr != nullptr)
    {
        return *(void**)ptr;
    }

    return nullptr;
}
}   // namespace ns_BGSInventoryInterface_GetObjectA

// @f4 0x1401a3770
namespace ns_BGSInventoryInterface_GetInstanceData {
extern "C" {
    void* BGSInventoryInterface_RequestInventoryItem(void* param1, void* param2, uint32_t param3);
    void BGSInventoryItem_GetInstanceData(void* param1, uint32_t param2);
}

void BGSInventoryInterface_GetInstanceData(void* param1, void* param2, uint32_t param3) {
    uint32_t arg_ebx = param3;
    void* arg_rax = BGSInventoryInterface_RequestInventoryItem(param1, param2, arg_ebx);

    if (arg_rax != nullptr) {
        BGSInventoryItem_GetInstanceData(arg_rax, arg_ebx);
    }
}
}   // namespace ns_BGSInventoryInterface_GetInstanceData

// @f4 0x1401a37a0
namespace ns_BGSInventoryInterface_GetDisplayFullName {
extern "C" {
    void* BGSInventoryInterface_RequestInventoryItem(void* param1, void* param2, uint32_t param3);
    void BGSInventoryItem_GetDisplayFullName_uint(void* param1, uint32_t param2);
}

void BGSInventoryInterface_GetDisplayFullName(void* param1, void* param2, uint32_t param3) {
    uint32_t arg_ebx = param3;
    void* arg_rax = BGSInventoryInterface_RequestInventoryItem(param1, param2, arg_ebx);

    if (arg_rax != nullptr) {
        BGSInventoryItem_GetDisplayFullName_uint(arg_rax, arg_ebx);
    }
}
}   // namespace ns_BGSInventoryInterface_GetDisplayFullName

// @f4 0x1401a37d0
namespace ns_BGSInventoryInterface_GetItemCount {
void* BGSInventoryInterface_RequestInventoryItem(void);
void BGSInventoryItem_SumStackCounts(void*);

void BGSInventoryInterface_GetItemCount(void)
{
    void* result = BGSInventoryInterface_RequestInventoryItem();
    if (result != 0)
    {
        BGSInventoryItem_SumStackCounts(result);
    }
}
}   // namespace ns_BGSInventoryInterface_GetItemCount

// @f4 0x1401a3800
namespace ns_BGSInventoryInterface_GetItemHasExtra {
extern "C" void* BGSInventoryInterface_RequestInventoryItem(void* self);
extern "C" bool BGSInventoryItem_HasExtra_uint(void* self, uint32_t arg1, uint32_t arg2);

extern "C" bool BGSInventoryInterface_GetItemHasExtra(void* self, uint32_t arg2, uint32_t arg3, uint32_t arg4)
{
    void* result = BGSInventoryInterface_RequestInventoryItem(self);
    if (result != nullptr) {
        if (BGSInventoryItem_HasExtra_uint(result, arg3, arg4)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BGSInventoryInterface_GetItemHasExtra

// @f4 0x1401a3850
namespace ns_BGSInventoryInterface_GetFirstExtra {
uint64_t BGSInventoryInterface_RequestInventoryItem();

uint64_t BGSInventoryInterface_GetFirstExtra()
{
    const uint64_t callResult1 = BGSInventoryInterface_RequestInventoryItem();
    if (!(callResult1 == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(callResult1 + 0x8);
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + 0x18);
        return value3;
    }
    return callResult1;
}
}   // namespace ns_BGSInventoryInterface_GetFirstExtra

// @f4 0x1401a3880
namespace ns_BGSInventoryInterface_IsItemQuestObject {
extern "C" void* BGSInventoryInterface_RequestInventoryItem(void* self);
extern "C" bool BGSInventoryItem_IsQuestObject(void* self, uint32_t value);

extern "C" bool BGSInventoryInterface_IsItemQuestObject(void* self, uint32_t a2, uint32_t a3)
{
    void* result = BGSInventoryInterface_RequestInventoryItem(self);
    if (result != nullptr && BGSInventoryItem_IsQuestObject(result, a3)) {
        return true;
    }
    return false;
}
}   // namespace ns_BGSInventoryInterface_IsItemQuestObject

// @f4 0x1401a38c0
namespace ns_BGSInventoryInterface_GetItemOwnership {
void* BGSInventoryInterface_RequestInventoryItem(void);
void BGSInventoryItem_GetOwnerForm(void*);

void BGSInventoryInterface_GetItemOwnership(void)
{
    void* result = BGSInventoryInterface_RequestInventoryItem();
    if (result != 0)
    {
        BGSInventoryItem_GetOwnerForm(result);
    }
}
}   // namespace ns_BGSInventoryInterface_GetItemOwnership

// @f4 0x1401a38f0
namespace ns_BGSInventoryInterface_GetStealValue {
struct Inventory;
struct InventoryEntry;
struct InventoryHandle;
struct InventoryItem;

struct Form
{
    void* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t loadState;
    uint8_t type;

    InventoryItem* AsItem()
    {
        return type == 0x41 ? reinterpret_cast<InventoryItem*>(this) : 0;
    }
};

InventoryEntry* BGSInventoryInterface_RequestInventoryItem(Inventory* inventory, const InventoryHandle& handle);
InventoryItem* TESObjectREFR_GetOwner(Form* form);
int32_t BGSInventoryItem_GetStealValue(InventoryEntry* entry, InventoryItem* item, uint32_t stackIndex,
                     uint32_t quantity, bool includeBase);

int32_t BGSInventoryInterface_GetStealValue(Inventory* inventory, const InventoryHandle& handle, uint32_t stackIndex,
                     Form* form, uint32_t quantity, bool includeBase)
{
    int32_t result = 0;
    if (form)
    {
        InventoryEntry* entry = BGSInventoryInterface_RequestInventoryItem(inventory, handle);
        if (entry)
        {
            InventoryItem* item = form->AsItem() ? reinterpret_cast<InventoryItem*>(form) : TESObjectREFR_GetOwner(form);
            result = BGSInventoryItem_GetStealValue(entry, item, stackIndex, quantity, includeBase);
        }
    }
    return result;
}
}   // namespace ns_BGSInventoryInterface_GetStealValue

// @f4 0x1401a3990
namespace ns_BGSInventoryInterface_GetQuickkeyIndex {
unsigned __int64 BGSInventoryInterface_RequestInventoryItem();
unsigned char BGSInventoryItem_GetQuickkeyIndex(unsigned __int64, unsigned int);

unsigned char BGSInventoryInterface_GetQuickkeyIndex(void*, void*, unsigned int auiArg2)
{
	unsigned __int64 r0 = BGSInventoryInterface_RequestInventoryItem();
	unsigned __int64 v0 = r0;
	if (v0)
	{
	return BGSInventoryItem_GetQuickkeyIndex(v0, (unsigned int)auiArg2);

	}
	return 0xfe;
}
}   // namespace ns_BGSInventoryInterface_GetQuickkeyIndex

// @f4 0x1401a39c0
namespace ns_BGSInventoryInterface_IsFavorite {
extern "C" void* BGSInventoryInterface_RequestInventoryItem(void* self);
extern "C" uint8_t BGSInventoryItem_GetQuickkeyIndex(void* self, uint32_t index);

extern "C" bool BGSInventoryInterface_IsFavorite(void* self, uint32_t a2, uint32_t a3)
{
    void* p = BGSInventoryInterface_RequestInventoryItem(self);
    if (p != nullptr) {
        if (BGSInventoryItem_GetQuickkeyIndex(p, a3) != 0xFE) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BGSInventoryInterface_IsFavorite

// @f4 0x1401a3a00
namespace ns_BGSInventoryInterface_FindFeaturedItemStack {
// src: reasoned name unknown; kept as the placeholder.
// Looks an entry up, resolves its first field and, when both exist, lets BGSInventoryItem_ForEachStack_lambda_e2efda42 fill in an index
// (-1 when nothing is found).

struct Entry
{
    void* key;
};

Entry* BGSInventoryInterface_RequestInventoryItem(void* id, void* context);
void* BGSKeywordForm_GetFormAsKeywordForm(void* key);

// The references BGSInventoryItem_ForEachStack_lambda_e2efda42 works with.
struct Query
{
    void** target;
    int32_t* index;
    uint32_t* count;
};

void BGSInventoryItem_ForEachStack_lambda_e2efda42(Entry* entry, Query* query);

int32_t BGSInventoryInterface_FindFeaturedItemStack(void* id, void* context)
{
    int32_t index = -1;
    Entry* entry = BGSInventoryInterface_RequestInventoryItem(id, context);
    if (entry)
    {
        uint32_t count = 0;
        void* target = BGSKeywordForm_GetFormAsKeywordForm(entry->key);
        if (target)
        {
            Query query = { &target, &index, &count };
            BGSInventoryItem_ForEachStack_lambda_e2efda42(entry, &query);
        }
    }
    return index;
}
}   // namespace ns_BGSInventoryInterface_FindFeaturedItemStack

// @f4 0x1401a3a70
namespace ns_BGSInventoryInterface_SetPlayerHasTakenStack {
// src: RTTI (BGSInventoryItem::CheckStackIDFunctor, SetPlayerHasTakenStackFunctor) and a reasoned name: finds the
// inventory item for the object and marks its stack with the given id as taken by the player.

// src: RTTI (ObjectRefHandle; copied, so passed by address)
struct ObjectRefHandle
{
    ObjectRefHandle(const ObjectRefHandle& rhs) : handle(rhs.handle) {}
    uint32_t handle;
};

extern const ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;   // the empty handle

class BGSInventoryItem
{
public:
    // src: RTTI (BGSInventoryItem::StackDataCompareFunctor)
    class StackDataCompareFunctor
    {
    public:
        virtual bool CompareData(const void* stack) const = 0;
    };

    // src: RTTI (BGSInventoryItem::StackDataWriteFunctor)
    class StackDataWriteFunctor
    {
    public:
        StackDataWriteFunctor() : shouldSplitStacks(false), transferEquippedToSplitStack(false) {}
        virtual void WriteDataImpl(void* object, void* stack) const = 0;

        bool shouldSplitStacks;              // 08
        bool transferEquippedToSplitStack;   // 09
    };

    // src: RTTI (BGSInventoryItem::CheckStackIDFunctor)
    class CheckStackIDFunctor : public StackDataCompareFunctor
    {
    public:
        CheckStackIDFunctor(uint32_t id) : stackID(id) {}
        virtual bool CompareData(const void* stack) const;

        uint32_t stackID;   // 08
    };

    bool BGSInventoryItem_FindAndWriteStackData(StackDataCompareFunctor& compare, StackDataWriteFunctor& write, bool manualMerge,
                       ObjectRefHandle mergeTarget);
};

// src: RTTI (SetPlayerHasTakenStackFunctor)
class SetPlayerHasTakenStackFunctor : public BGSInventoryItem::StackDataWriteFunctor
{
public:
    virtual void WriteDataImpl(void* object, void* stack) const;
};

class TESBoundObject;

struct BGSInventoryList
{
    BGSInventoryItem* BGSInventoryInterface_RequestInventoryItem(TESBoundObject* object);
    void SetPlayerHasTakenStack(TESBoundObject* object, uint32_t stackID);
};

void BGSInventoryList::SetPlayerHasTakenStack(TESBoundObject* object, uint32_t stackID)
{
    BGSInventoryItem* item = BGSInventoryInterface_RequestInventoryItem(object);
    if (item) {
        SetPlayerHasTakenStackFunctor write;
        BGSInventoryItem::CheckStackIDFunctor compare(stackID);
        item->BGSInventoryItem_FindAndWriteStackData(compare, write, false, BSUntypedPointerHandle_21_5_hNull);
    }
}
}   // namespace ns_BGSInventoryInterface_SetPlayerHasTakenStack

// @f4 0x1401a3ae0
namespace ns_BGSInventoryInterface_FindStackPlayerHasNotTaken {
// addr: 0x1401a3ae0
// src: public symbol name 0x1401a3ae0
extern "C" const void* BGSInventoryInterface_RequestInventoryItem(const void*, const unsigned int*);
extern "C" bool ExtraDataList_GetExtraFlag(void*, unsigned int);
unsigned int BGSInventoryInterface_FindStackPlayerHasNotTaken(const void* self, const unsigned int* id, unsigned int* out) {
    int found = -1;
    const void* item = BGSInventoryInterface_RequestInventoryItem(self, id);
    if (item) {
        void* node = *(void**)((const char*)item + 8);
        int count = 0;
        int state;
        do {
            if (!node) break;
            if (!ExtraDataList_GetExtraFlag(*(void**)((char*)node + 0x18), 0x20)) {
                *out = *(unsigned int*)((char*)node + 0x20);
                found = count;
                state = 0;
            } else {
                ++count;
                state = 1;
            }
            node = *(void**)((char*)node + 0x10);
        } while (state == 1);
    }
    return (unsigned int)found;
}
}   // namespace ns_BGSInventoryInterface_FindStackPlayerHasNotTaken

// @f4 0x1401a3b70
namespace ns_BGSInventoryInterface_GetEquippedItemData {
struct RefObject
{
    virtual void Destroy(uint32_t flags) throw();
    volatile long refCount;     // 0x08
};

// A temporary holding a counted reference; releases it on destruction.
struct Handle
{
    ~Handle() throw()
    {
        RefObject* p = object;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
            p->Destroy(1);
    }

    void* pad00;
    RefObject* object;    // 0x08
};

struct Entry
{
    void* pad00[3];
    void* field18;                  // 0x18
    uint32_t value;                 // 0x20
    union
    {
        struct
        {
            uint16_t low : 3;
        } word;
        struct
        {
            uint8_t pad : 3;
            uint8_t flagA : 1;
            uint8_t flagB : 1;
        } byte;
    };                              // 0x24
};

struct Owner
{
    void* source;                   // 0x00
};

struct Result
{
    char pad00[0x10];
    uint32_t value;                 // 0x10
    uint32_t low;                   // 0x14
    uint8_t flagA;                  // 0x18
    uint8_t flagB;                  // 0x19
};

Owner* BGSInventoryInterface_RequestInventoryItem(void* a, void* b) throw();
Entry* BGSInventoryItem_GetStackAt(Owner* owner, uint32_t id) throw();
void* ExtraDataList_GetInstanceData(void* field) throw();
Handle BGSObjectInstance_ctor_TESForm(void* source, void* extra) throw();
void BGSObjectInstance_operator_assign(Result* out, const Handle& handle) throw();

void BGSInventoryInterface_GetEquippedItemData(void* a, void* b, uint32_t id, Result* out)
{
    Owner* owner = BGSInventoryInterface_RequestInventoryItem(a, b);
    if (owner)
    {
        Entry* entry = BGSInventoryItem_GetStackAt(owner, id);
        void* extra = entry ? ExtraDataList_GetInstanceData(entry->field18) : 0;
        BGSObjectInstance_operator_assign(out, BGSObjectInstance_ctor_TESForm(owner->source, extra));
        if (entry)
        {
            out->value = entry->value;
            out->low = entry->word.low;
            out->flagA = entry->byte.flagA;
            out->flagB = entry->byte.flagB;
        }
    }
}
}   // namespace ns_BGSInventoryInterface_GetEquippedItemData

// @f4 0x1401a3c30
namespace ns_BGSInventoryInterface_EquipItem {
extern void *BGSInventoryInterface_RequestInventoryItem(void *owner, const void *key);
extern void BGSInventoryItem_SetEquipState(void *item, bool enabled, void *context, void *extra,
                          uint32_t value, bool reserved, bool alternate);
// src: reasoned — resolves an item and forwards the requested state and
// context.
void UpdateResolvedItemState(void *owner, const void *key, uint32_t value,
                             void *context, bool enabled, void *extra,
                             bool alternate) {
  void *item = BGSInventoryInterface_RequestInventoryItem(owner, key);
  if (item)
    BGSInventoryItem_SetEquipState(item, enabled, context, extra, value, false, alternate);
}
}   // namespace ns_BGSInventoryInterface_EquipItem

// @f4 0x1401a3c90
namespace ns_BGSInventoryInterface_RemoveItemExtra_ExtraDataList {
struct StackObj40
{
    void* m0; // +0x0
    uint8_t m8;
    uint8_t m8_hi; // +0x8
    uint8_t pada[0x6];
    int m10; // +0x10
};

struct StackObj30
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern int BSUntypedPointerHandle_21_5_hNull;
extern unsigned char BGSInventoryItem_CheckExtraDataFunctor_vftable[];
extern unsigned char RemoveExtraFunctor_vftable[];
void* BGSInventoryInterface_RequestInventoryItem(void*, void*, int, void*);
void BGSInventoryItem_FindAndWriteStackData(void*, void*, void*, int, void*);

void BGSInventoryInterface_RemoveItemExtra_ExtraDataList(void* apThis, void* arHandleID, int aeExtraType, void* apExtra)
{
    StackObj30 tmp;
    StackObj40 tmp2;
    int tmp3;
    tmp.m8 = apExtra;
    tmp2.m8 = 0x1; tmp2.m8_hi = 0x0;
    tmp.m0 = BGSInventoryItem_CheckExtraDataFunctor_vftable;
    tmp2.m10 = aeExtraType;
    tmp2.m0 = RemoveExtraFunctor_vftable;
    void* result = BGSInventoryInterface_RequestInventoryItem(apThis, arHandleID, aeExtraType, apExtra);
    if (result != 0)
    {
        tmp3 = BSUntypedPointerHandle_21_5_hNull;
        BGSInventoryItem_FindAndWriteStackData(result, &tmp, &tmp2, 0, &tmp3);
    }
}
}   // namespace ns_BGSInventoryInterface_RemoveItemExtra_ExtraDataList

// @f4 0x1401a3d10
namespace ns_BGSInventoryInterface_RemoveItemExtra {
struct InventoryList;
struct InventoryItem;
struct InventoryListeners;
struct FormID
{
    uint32_t value;
};

struct ReferenceHandle
{
    uint32_t value;
};

struct CheckStackID
{
    const void* vtable;
    uint32_t stackID;
};

struct RemoveExtra
{
    struct WritePolicy
    {
        const void* vtable;
        bool splitStacks;
        bool transferEquipped;
    } policy;

    uint32_t extraType;
};

extern const void* const BGSInventoryItem_CheckStackIDFunctor_vftable[];
extern const void* const RemoveExtraFunctor_vftable[];
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

InventoryItem* BGSInventoryInterface_RequestInventoryItem(InventoryList* inventory, const FormID& itemID);
void BGSInventoryItem_FindAndWriteStackData(InventoryItem* item, const CheckStackID& check, RemoveExtra& remove,
                   bool splitStack, const ReferenceHandle& owner);
void BSTEventSource_InventoryInterface_FavoriteChangedEvent_Notify(InventoryListeners* listeners, InventoryItem* const& item);

void BGSInventoryInterface_RemoveItemExtra(InventoryList* inventory, const FormID& itemID, uint32_t extraType, uint32_t stackID)
{
    const CheckStackID check = {BGSInventoryItem_CheckStackIDFunctor_vftable, stackID};
    RemoveExtra remove = {{RemoveExtraFunctor_vftable, true, false}, extraType};
    InventoryItem* item = BGSInventoryInterface_RequestInventoryItem(inventory, itemID);
    if (item)
    {
        const ReferenceHandle owner = {BSUntypedPointerHandle_21_5_hNull};
        BGSInventoryItem_FindAndWriteStackData(item, check, remove, false, owner);
    }

    const uint32_t uniqueIDExtra = 0x49;
    if (extraType == uniqueIDExtra)
    {
        const size_t listenersOffset = 0x60;
        unsigned char* storage = reinterpret_cast<unsigned char*>(inventory);
        BSTEventSource_InventoryInterface_FavoriteChangedEvent_Notify(reinterpret_cast<InventoryListeners*>(storage + listenersOffset),
                       BGSInventoryInterface_RequestInventoryItem(inventory, itemID));
    }
}
}   // namespace ns_BGSInventoryInterface_RemoveItemExtra

// @f4 0x1401a3dd0
namespace ns_BGSInventoryInterface_ModItemCount {
struct InventoryList;
struct InventoryItem;
struct FormID
{
    uint32_t value;
};

struct ReferenceHandle
{
    uint32_t value;
};

struct CheckStackID
{
    const void* vtable;
    uint32_t stackID;
};

struct ModifyStackCount
{
    struct WritePolicy
    {
        const void* vtable;
        bool splitStacks;
        bool transferEquipped;
    } policy;
    int32_t countDelta;
};

extern const void* const BGSInventoryItem_CheckStackIDFunctor_vftable[];
extern const void* const BGSInventoryItem_ModCountFunctor_vftable[];
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

InventoryItem* BGSInventoryInterface_RequestInventoryItem(InventoryList* inventory, const FormID& itemID);
void BGSInventoryItem_FindAndWriteStackData(InventoryItem* item, const CheckStackID& check, ModifyStackCount& modify,
                   bool splitStack, const ReferenceHandle& owner);

void BGSInventoryInterface_ModItemCount(InventoryList* inventory, const FormID& itemID, int32_t countDelta, uint32_t stackID)
{
    const CheckStackID check = {BGSInventoryItem_CheckStackIDFunctor_vftable, stackID};
    ModifyStackCount modify = {{BGSInventoryItem_ModCountFunctor_vftable, false, false}, countDelta};
    InventoryItem* item = BGSInventoryInterface_RequestInventoryItem(inventory, itemID);
    if (item)
    {
        const ReferenceHandle owner = {BSUntypedPointerHandle_21_5_hNull};
        BGSInventoryItem_FindAndWriteStackData(item, check, modify, false, owner);
    }
}
}   // namespace ns_BGSInventoryInterface_ModItemCount

// @f4 0x1401a3e50
namespace ns_BGSInventoryInterface_SetQuickkeyIndex {
extern "C" void* BGSInventoryInterface_RequestInventoryItem(void* self);
extern "C" void BGSInventoryItem_SetQuickkeyIndex(void* self, uint32_t a, uint8_t b);
extern "C" void BSTEventSource_InventoryInterface_FavoriteChangedEvent_Notify(void* self, void** item);

struct Cls {
    uint8_t unk00[0x60];
    uint8_t unk60[0x10];
};

extern "C" void BGSInventoryInterface_SetQuickkeyIndex(Cls* self, uint32_t a, uint32_t b, uint8_t c)
{
    void* rbx = BGSInventoryInterface_RequestInventoryItem(self);
    if (rbx != nullptr) {
        BGSInventoryItem_SetQuickkeyIndex(rbx, b, c);
        void* tmp = rbx;
        BSTEventSource_InventoryInterface_FavoriteChangedEvent_Notify(&self->unk60, &tmp);
    }
}
}   // namespace ns_BGSInventoryInterface_SetQuickkeyIndex

// @f4 0x1401a3ec0
namespace ns_BGSInventoryInterface_ToggleFavorite {
struct Obj { uint8_t unknown0[0x60]; void* f60; };
void* BGSInventoryInterface_RequestInventoryItem(Obj* a);
void BGSInventoryItem_ToggleFavorite(void* p, int c);
void BSTEventSource_InventoryInterface_FavoriteChangedEvent_Notify(void* slot, void** value);

// Resolves a child, configures it, and links it into the object's slot.
void BGSInventoryInterface_ToggleFavorite(Obj* a, void* b, int c)
{
    void* p = BGSInventoryInterface_RequestInventoryItem(a);
    if (p) {
        BGSInventoryItem_ToggleFavorite(p, c);
        void* slot = p;
        BSTEventSource_InventoryInterface_FavoriteChangedEvent_Notify(&a->f60, &slot);
    }
}
}   // namespace ns_BGSInventoryInterface_ToggleFavorite

// @f4 0x1401a3f20
namespace ns_BGSInventoryInterface_ForceMergeStacks {
struct Inventory;
struct InventoryEntry;
struct InventoryHandle;

InventoryEntry* BGSInventoryInterface_RequestInventoryItem(Inventory* inventory, const InventoryHandle& handle);
uint32_t BGSInventoryItem_GetStackCount(const InventoryEntry* entry);
void BGSInventoryItem_MergeStacks(InventoryEntry* entry);

bool BGSInventoryInterface_ForceMergeStacks(Inventory* inventory, const InventoryHandle& handle)
{
    InventoryEntry* entry = BGSInventoryInterface_RequestInventoryItem(inventory, handle);
    if (entry)
    {
        const uint32_t previousCount = BGSInventoryItem_GetStackCount(entry);
        BGSInventoryItem_MergeStacks(entry);
        return BGSInventoryItem_GetStackCount(entry) != previousCount;
    }
    return false;
}
}   // namespace ns_BGSInventoryInterface_ForceMergeStacks

// @f4 0x1401a3f70
namespace ns_BGSInventoryInterface_RemoveAllAgents {
// addr: 0x1401a3f70
// src: public symbol PC_PDB_2019 0x1401a3f70

// BGSInventoryInterface::RemoveAllAgents

extern "C" __declspec(dllimport) void EnterCriticalSection(void* section);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void* section);

extern unsigned char AgentLock_cs[];

class BSPointerHandle
{
public:
    BSPointerHandle() : handle(0) {}
    BSPointerHandle(const BSPointerHandle& other) : handle(other.handle) {}
    unsigned int handle;
};

// An entry in the agent array. src: PC_PDB_2019 0x1401a3f70
struct Agent
{
    unsigned int unk0;     // 0x00
    unsigned int handle;   // 0x04
    unsigned int unk8;     // 0x08
};

// BSTArray<Agent, BSTArrayHeapAllocator>. src: PC_PDB_2019 0x1401a3f70
struct AgentArrayType : BSTArrayHeapAllocator, BSTArrayBase
{
    void RemoveAt(unsigned int index) { unsigned int iSize = size; if (iSize == 1) { if (data != nullptr) size = 0; } else { MoveItems(data, index, index + 1, iSize - index - 1, 12); --size; } }
};

// src: PC_PDB_2019 0x1401a3f70
class LocalBGSInventoryInterface
{
public:
    void BGSInventoryInterface_RemoveAllAgents(BSPointerHandle ahListOwner);
    char pad[0xb8];
    AgentArrayType AgentArray;  // 0xb8

};

void LocalBGSInventoryInterface::BGSInventoryInterface_RemoveAllAgents(BSPointerHandle ahListOwner)
{
    EnterCriticalSection(AgentLock_cs);

    for (int index = static_cast<int>(this->AgentArray.size) - 1; index >= 0; --index)
    {
        if (static_cast<Agent*>(this->AgentArray.data)[index].handle == ahListOwner.handle)
            this->AgentArray.RemoveAt(index);
    }

    LeaveCriticalSection(AgentLock_cs);
}
}   // namespace ns_BGSInventoryInterface_RemoveAllAgents

// @f4 0x1401a4050
namespace ns_BGSInventoryInterface_HandleItemRemoval {
class TESObjectREFR;

template <unsigned int IndexBits, unsigned int AgeShift>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : value(other.value) {}
    bool operator==(const BSUntypedPointerHandle& other) const { return value == other.value; }

private:
    unsigned int value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    bool operator==(const BSPointerHandle& other) const { return handle == other.handle; }

private:
    Handle handle;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned int index) { return static_cast<T*>(this->data)[index]; }

    void RemoveAt(unsigned int index)
    {
        if (size == 1) {
            if (this->data)
                size = 0;
        } else {
            MoveItems(this->data, index, index + 1, size - index - 1, sizeof(T));
            --size;
        }
    }
};

class BGSInventoryInterface {
public:
    void HandleItemRemoval(BSPointerHandle<TESObjectREFR> owner, unsigned int removedStackID,
                           unsigned int replacementStackID);

private:
    struct Agent {
        unsigned int itemHandle;
        BSPointerHandle<TESObjectREFR> owner;
        unsigned short stackID;
        unsigned short refCount;
    };

    char inventoryData[0xb8];
    BSTArray<Agent> agents;
};

extern "C" CRITICAL_SECTION AgentLock_cs;

// src: PC_PDB_2019 0x1401a4050
void BGSInventoryInterface::HandleItemRemoval(BSPointerHandle<TESObjectREFR> owner,
                                              unsigned int removedStackID,
                                              unsigned int replacementStackID)
{
    EnterCriticalSection(&AgentLock_cs);
    bool searching = true;
    for (unsigned int index = 0; searching && index < agents.size; ++index) {
        const Agent& agent = agents[index];
        if (agent.owner == owner && agent.stackID == removedStackID) {
            agents.RemoveAt(index);
            searching = false;
        }
    }

    searching = true;
    for (unsigned int index = 0; searching && index < agents.size; ++index) {
        Agent& agent = agents[index];
        if (agent.owner == owner && agent.stackID == replacementStackID) {
            agent.stackID = static_cast<unsigned short>(removedStackID);
            searching = false;
        }
    }
    LeaveCriticalSection(&AgentLock_cs);
}
}   // namespace ns_BGSInventoryInterface_HandleItemRemoval

// @f4 0x1401a4170
namespace ns_BGSInventoryInterface_IncRefCount {
// Under the global lock (AgentLock_cs), looks the key up in the table at +0xb8 (FindFirstGreaterEqualSorted_BGSInventoryInterface, which reports
// whether it found the entry) and, when found, increments that entry's use count (16 bits at +0xa of the 12-byte
// entries). Real names unknown.

struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* section);

extern _RTL_CRITICAL_SECTION AgentLock_cs;

struct Entry
{
    char unk00[0x0a];
    uint16_t useCount;   // 0a
};

struct Cache;

struct Table
{
    uint32_t FindFirstGreaterEqualSorted_BGSInventoryInterface(void* key, Cache* owner, bool* found);

    Entry* entries;   // 00
};

struct Cache
{
    void AddUse(void* key);

    char unk00[0xb8];
    Table table;   // b8
};

void Cache::AddUse(void* key)
{
    EnterCriticalSection(&AgentLock_cs);
    {
        bool found = false;
        uint32_t index = table.FindFirstGreaterEqualSorted_BGSInventoryInterface(key, this, &found);
        if (found)
            ++table.entries[index].useCount;
    }
    LeaveCriticalSection(&AgentLock_cs);
}
}   // namespace ns_BGSInventoryInterface_IncRefCount

// @f4 0x1401a41f0
namespace ns_BGSInventoryInterface_DecRefCount {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);

extern uint8_t AgentLock_cs;

struct Entry {
    uint32_t a;
    uint32_t b;
    uint16_t c;
    uint16_t count;
};

struct Array {
    Entry* data;
};

struct Object {
    uint8_t data[0xb8];
    Array entries;
};

uint32_t FindFirstGreaterEqualSorted_BGSInventoryInterface(Array*, void*, Object*, bool*);
void BSTArray_BGSInventoryInterface_Agent_BSTArrayHeapAllocator_Remove(Array*, uint32_t, uint32_t);

static inline void RemoveEntry(Array* arr, void* arg, Object* self)
{
    bool found = false;
    uint32_t idx = FindFirstGreaterEqualSorted_BGSInventoryInterface(arr, arg, self, &found);
    if (found)
    {
        if (arr->data[idx].count != 0)
        {
            arr->data[idx].count--;
        }
        if (arr->data[idx].count == 0)
        {
            BSTArray_BGSInventoryInterface_Agent_BSTArrayHeapAllocator_Remove(arr, idx, 1);
        }
    }
}

void BGSInventoryInterface_DecRefCount(Object* self, void* arg)
{
    EnterCriticalSection(&AgentLock_cs);
    RemoveEntry(&self->entries, arg, self);
    LeaveCriticalSection(&AgentLock_cs);
}
}   // namespace ns_BGSInventoryInterface_DecRefCount

// @f4 0x1401a42d0
namespace ns_BGSInventoryInterface_lambda_e2efda42_operator_call {
// Tests the object for the given internal state.  src: traced callee
extern "C" bool ExtraDataList_GetExtraFlag(void* object, uint32_t state);

// Resolves the object into a lookup key.  src: traced callee
extern "C" void* ExtraDataList_GetInstanceData(void* object);

// A global object used as the second call argument.  src: reasoned name
extern "C" void* FeaturedItem_DO_pForm;

// The invoker table of the callback object.  src: reasoned name
struct CallbackVtable {
    void* slot0;                                       // 0x00
    bool (*invoke)(void* self, void* a, void* b);      // 0x08
};

// A callback object: a vtable followed by its captured state.
// src: reasoned name
struct Callback {
    CallbackVtable* vtable;  // 0x00
};

// The holder of the callback at offset 8.  src: reasoned name
struct CallbackHolder {
    uint8_t pad00[0x08];  // 0x00
    Callback callback;    // 0x08
};

// The intermediate link.  src: reasoned name
struct CallbackOwner {
    CallbackHolder* holder;  // 0x00
};

// The object updated by the call.  src: reasoned name
struct Self {
    CallbackOwner* owner;  // 0x00
    uint32_t* out;         // 0x08
    uint32_t* counter;     // 0x10
};

// The parameter block: the object at 0x18.  src: reasoned name
struct Param {
    uint8_t pad00[0x18];  // 0x00
    void* object;         // 0x18
};

// Runs the callback and copies the counter out on success.
// src: reasoned name

int32_t BGSInventoryInterface_lambda_e2efda42_operator_call(Self* self, Param* param)
{
    if (ExtraDataList_GetExtraFlag(param->object, 0x20))
        goto fail;

    {
        void* global = FeaturedItem_DO_pForm;
        if (!self->owner->holder->callback.vtable->invoke(
                &self->owner->holder->callback, global,
                ExtraDataList_GetInstanceData(param->object)))
            goto fail;
    }

    *self->out = *self->counter;
    return 0;

fail:
    ++*self->counter;
    return 1;
}
}   // namespace ns_BGSInventoryInterface_lambda_e2efda42_operator_call

// @f4 0x1401a4390
namespace ns_BGSInventoryInterface_lambda_4d59f1ce_operator_call {
bool ExtraDataList_GetExtraFlag(void *object, uint32_t mode);

int32_t BGSInventoryInterface_lambda_4d59f1ce_operator_call(void *object, void *input) {
  char *bytes = static_cast<char *>(object);
  char *source = static_cast<char *>(input);
  bool result = ExtraDataList_GetExtraFlag(*reinterpret_cast<void **>(source + 0x18), 0x20);
  if (!result) {
    **reinterpret_cast<int32_t **>(bytes) =
        **reinterpret_cast<int32_t **>(bytes + 8);
    **reinterpret_cast<int32_t **>(bytes + 0x10) =
        *reinterpret_cast<int32_t *>(source + 0x20);
    return 0;
  }
  ++**reinterpret_cast<int32_t **>(bytes + 8);
  return 1;
}
}   // namespace ns_BGSInventoryInterface_lambda_4d59f1ce_operator_call

// @f4 0x1401a4400
namespace ns_BGSInventoryInterface_lambda_595e6994_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSInventoryInterface_lambda_595e6994_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_BGSInventoryInterface_lambda_595e6994_operator_call

// @f4 0x1401a4480
namespace ns_BGSInventoryInterface_lambda_9b51f702_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSInventoryInterface_lambda_9b51f702_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_BGSInventoryInterface_lambda_9b51f702_operator_call

// @f4 0x1401a4530
namespace ns_BGSInventoryInterface_lambda_743d3a10_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSInventoryInterface_lambda_743d3a10_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_BGSInventoryInterface_lambda_743d3a10_operator_call

// @f4 0x1401a4580
namespace ns_BGSInventoryInterface_lambda_743d3a10_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSInventoryInterface_lambda_743d3a10_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_BGSInventoryInterface_lambda_743d3a10_helper_func_cdecl

// @f4 0x1401a4600
namespace ns_BGSInventoryInterface_lambda_4bf0c2f9_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSInventoryInterface_lambda_4bf0c2f9_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_BGSInventoryInterface_lambda_4bf0c2f9_operator_call

// @f4 0x1401a4620
namespace ns_BGSInventoryInterface_lambda_4bf0c2f9_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSInventoryInterface_lambda_4bf0c2f9_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_BGSInventoryInterface_lambda_4bf0c2f9_helper_func_cdecl

// @f4 0x1401a4650
namespace ns_BSTArray_Add_BGSInventoryInterface {
// src: PC_PDB_2019 0x1401a4650

class TESObjectREFR;

// A handle's packed index/age bits.  src: PC_PDB_2019 (name)
template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}
    uint32_t uiHandle;
};

// A typed handle to a game object.  src: PC_PDB_2019 (BSPointerHandle<T, Handle> : Handle)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
};

class BGSInventoryInterface {
public:
    // One inventory agent (12 bytes).  src: PC_PDB_2019 (BGSInventoryInterface::Agent)
    struct Agent {
        Agent(unsigned int auiHandleID, BSPointerHandle<TESObjectREFR> ahOwner, unsigned int auiItemIndex)
            : uiHandleID(auiHandleID), hOwner(ahOwner), usItemIndex((uint16_t)auiItemIndex), usRefCount(1) {}
        uint32_t uiHandleID;
        BSPointerHandle<TESObjectREFR> hOwner;
        uint16_t usItemIndex;
        uint16_t usRefCount;
    };
};

// The engine's dynamic array.  src: PC_PDB_2019 (layout)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* QData() { return static_cast<T*>(this->data); }

    template <class P0, class P1, class P2>
    unsigned int Add(P0 aP0, P1 aP1, P2 aP2);

private:
    template <class P0, class P1, class P2>
    void ConstructItems(unsigned int uiStart, unsigned int uiCount, P0 aP0, P1 aP1, P2 aP2) {
        T* pItem = QData() + uiStart;
        for (unsigned int i = 0; i < uiCount; ++i, ++pItem) {
            new (pItem) T(aP0, aP1, aP2);
        }
    }
};

// Appends an agent built in place; returns its index, or -1.  src: PC_PDB_2019 0x1401a4650
template <>
template <>
unsigned int BSTArray<BGSInventoryInterface::Agent, BSTArrayHeapAllocator>::Add<unsigned int, BSPointerHandle<TESObjectREFR>, unsigned int>(unsigned int aP0, BSPointerHandle<TESObjectREFR> aP1, unsigned int aP2)
{
    unsigned int uiCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    unsigned int uiIndex = AddUninitialized(functor, uiCapacity, sizeof(BGSInventoryInterface::Agent));
    if (uiIndex != (unsigned int)-1) {
        ConstructItems<unsigned int, BSPointerHandle<TESObjectREFR>, unsigned int>(uiIndex, 1, aP0, aP1, aP2);
    }
    return uiIndex;
}
}   // namespace ns_BSTArray_Add_BGSInventoryInterface

// @f4 0x1401a4760
namespace ns_Find_InventoryInterface_FavoriteChangedEvent_ArrayEqualFunctor {
struct BSTEventSinkInventoryInterface_FavoriteChangedEvent;  // BSTEventSink<InventoryInterface::FavoriteChangedEvent>

// BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<InventoryInterface::FavoriteChangedEvent>*, BSTEventSink<InventoryInterface::FavoriteChangedEvent>*>: tells whether two items are the same.
struct BSTEventSinkInventoryInterface_FavoriteChangedEventEqualFunctor {
    bool operator()(const BSTEventSinkInventoryInterface_FavoriteChangedEvent* a, const BSTEventSinkInventoryInterface_FavoriteChangedEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_InventoryInterface_FavoriteChangedEvent_ArrayEqualFunctor(BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray& array, BSTEventSinkInventoryInterface_FavoriteChangedEvent*& key, uint32_t start, BSTEventSinkInventoryInterface_FavoriteChangedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkInventoryInterface_FavoriteChangedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_InventoryInterface_FavoriteChangedEvent_ArrayEqualFunctor

// @f4 0x1401a47b0
namespace ns_Find_BSTEventSink_InventoryInterface_FavoriteChangedEvent {
struct BSTEventSinkInventoryInterface_FavoriteChangedEvent;  // BSTEventSink<InventoryInterface::FavoriteChangedEvent>

// BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_InventoryInterface_FavoriteChangedEvent(BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray& array, BSTEventSinkInventoryInterface_FavoriteChangedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkInventoryInterface_FavoriteChangedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_InventoryInterface_FavoriteChangedEvent

// @f4 0x1401a4800
namespace ns_FindFirstGreaterEqualSorted_BGSInventoryInterface {
// One entry of the searched array: a 32-bit key followed by two payload fields.
struct KeyedEntry {
    uint32_t key;
    uint32_t payload;
    uint32_t extra;
};

// The searched dynamic array: the element block, its capacity and the element count.
struct KeyedEntryArray {
    KeyedEntry* entries;
    uint32_t capacity;
    uint32_t reserved;
    uint32_t count;
};

// Binary search of the array for the entry whose key matches; reports whether it was found
// and returns its index, or the index where the entry would be inserted.
// src: reasoned name (ordered keyed array lookup)
int FindFirstGreaterEqualSorted_BGSInventoryInterface(KeyedEntryArray* array, const uint32_t* key, uint32_t unusedFlags, bool* found)
{
    *found = false;
    int count = (int)array->count;
    int foundIndex = -1;
    if (count == 0) {
        return 0;
    }

    int low = 0;
    int high = count - 1;
    while (low <= high && foundIndex == -1) {
        uint32_t mid = low + ((high - low) >> 1);
        uint32_t searchKey = *key;
        uint32_t entryKey = array->entries[mid].key;
        int compare = (searchKey < entryKey) ? -1 : (int)(searchKey > entryKey);
        if (compare > 0) {
            low = mid + 1;
        } else if (compare < 0) {
            high = mid - 1;
        } else {
            foundIndex = mid;
            *found = true;
        }
    }

    if (foundIndex != -1) {
        return foundIndex;
    }
    return low;
}
}   // namespace ns_FindFirstGreaterEqualSorted_BGSInventoryInterface

// @f4 0x1401a4930
namespace ns_BGSInventoryItem_ForEachStack_lambda_4d59f1ce {
// addr: 0x1401a4930
// src: BGSInventoryItem_ForEachStack_lambda_4d59f1ce reasoned from disassembly
struct ExtraBase {};
enum EXTRA_FLAGS_ENUM : int { EF_20 = 0x20 };
struct ExtraDataList : ExtraBase { bool GetExtraFlag(EXTRA_FLAGS_ENUM f) const; };
struct Stack { void* pad0; void* pad1; Stack* next; ExtraDataList* extra; unsigned int count; };
struct Item { void* obj; Stack* stacks; };
struct LocalFn { unsigned int* a; unsigned int* b; unsigned int* c; };
int BGSInventoryItem_ForEachStack_lambda_4d59f1ce(Item* self, LocalFn* fn)
{
 int r = 1;
 Stack* s = self->stacks;
 while (s != 0) {
    if (!s->extra->GetExtraFlag((EXTRA_FLAGS_ENUM)0x20)) {
        *fn->a = *fn->b; *fn->c = s->count; r = 0;
    } else { ++*fn->b; r = 1; }
    s = s->next;
 if (r == 1) continue;
 break;
 }
 return r;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_lambda_4d59f1ce

// @f4 0x1401a4990
namespace ns_BGSInventoryItem_ForEachStack_lambda_e2efda42 {
struct TESForm;
bool ExtraDataList_GetExtraFlag(TESForm* form, uint32_t flag);
void* ExtraDataList_GetInstanceData(TESForm* form);

extern void* FeaturedItem_DO_pForm;

class FormChecker {
public:
    virtual void v00();
    virtual bool Check(void* filter, void* data);
};

struct CheckTarget {
    void* unk00;
    FormChecker checker;
};

struct SearchContext {
    CheckTarget** target;
    uint32_t* foundIndex;
    uint32_t* index;
};

struct FormNode {
    uint8_t unk00[0x10];
    FormNode* next;
    TESForm* form;
};

struct FormList {
    uint32_t BGSInventoryItem_ForEachStack_lambda_e2efda42(SearchContext* context);

    void* unk00;
    FormNode* head;
};

// Finds the first form the checker accepts and records its index; 0 when found.
uint32_t FormList::BGSInventoryItem_ForEachStack_lambda_e2efda42(SearchContext* context) {
    uint32_t result = 1;
    for (FormNode* node = head; result == 1 && node; node = node->next) {
        bool accepted = false;
        if (!ExtraDataList_GetExtraFlag(node->form, 0x20)) {
            TESForm* form = node->form;
            void* filter = FeaturedItem_DO_pForm;
            accepted = (*context->target)->checker.Check(filter, ExtraDataList_GetInstanceData(form));
        }
        if (accepted) {
            *context->foundIndex = *context->index;
            result = 0;
        } else {
            ++*context->index;
            result = 1;
        }
    }
    return result;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_lambda_e2efda42

// @f4 0x1401a4a40
namespace ns_IsInArray_InventoryInterface_FavoriteChangedEvent_ArrayEqualFunctor {
struct BSTEventSinkInventoryInterface_FavoriteChangedEvent;  // BSTEventSink<InventoryInterface::FavoriteChangedEvent>

// BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<InventoryInterface::FavoriteChangedEvent>*, BSTEventSink<InventoryInterface::FavoriteChangedEvent>*>: tells whether two items are the same.
struct BSTEventSinkInventoryInterface_FavoriteChangedEventEqualFunctor {
    bool operator()(const BSTEventSinkInventoryInterface_FavoriteChangedEvent* a, const BSTEventSinkInventoryInterface_FavoriteChangedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_InventoryInterface_FavoriteChangedEvent_ArrayEqualFunctor(BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray& array, BSTEventSinkInventoryInterface_FavoriteChangedEvent*& key, BSTEventSinkInventoryInterface_FavoriteChangedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkInventoryInterface_FavoriteChangedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_InventoryInterface_FavoriteChangedEvent_ArrayEqualFunctor

// @f4 0x1401a4aa0
namespace ns_IsInArray_BSTEventSink_InventoryInterface_FavoriteChangedEvent {
struct BSTEventSinkInventoryInterface_FavoriteChangedEvent;  // BSTEventSink<InventoryInterface::FavoriteChangedEvent>

// BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_InventoryInterface_FavoriteChangedEvent(BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray& array, BSTEventSinkInventoryInterface_FavoriteChangedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkInventoryInterface_FavoriteChangedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_InventoryInterface_FavoriteChangedEvent

// @f4 0x1401a4db0
namespace ns_BSTArray_Add_FavoriteChangedEvent {
struct BSTEventSinkInventoryInterface_FavoriteChangedEvent;  // BSTEventSink<InventoryInterface::FavoriteChangedEvent>

// BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_FavoriteChangedEvent(BSTEventSinkInventoryInterface_FavoriteChangedEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray::BSTArray_Add_FavoriteChangedEvent(BSTEventSinkInventoryInterface_FavoriteChangedEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkInventoryInterface_FavoriteChangedEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkInventoryInterface_FavoriteChangedEvent**>(data)[index]) BSTEventSinkInventoryInterface_FavoriteChangedEvent*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_FavoriteChangedEvent

// @f4 0x1401a4e10
namespace ns_BSTArray_AddUninitialized_FavoriteChangedEvent {
struct BSTEventSinkInventoryInterface_FavoriteChangedEvent;  // BSTEventSink<InventoryInterface::FavoriteChangedEvent>

// BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkInventoryInterface_FavoriteChangedEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_FavoriteChangedEvent

// @f4 0x1401a4e50
namespace ns_BSTArray_AddUninitialized_BGSInventoryInterface {
struct BGSInventoryInterface_Agent;  // BGSInventoryInterface::Agent

// BSTArray<BGSInventoryInterface::Agent, BSTArrayHeapAllocator>
struct BGSInventoryInterface_AgentArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSInventoryInterface_AgentArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 12  /* sizeof(BGSInventoryInterface::Agent) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BGSInventoryInterface

// @f4 0x1401a4e90
namespace ns_BSTArray_Clear_FavoriteChangedEvent {
struct BSTEventSinkInventoryInterface_FavoriteChangedEvent;  // BSTEventSink<InventoryInterface::FavoriteChangedEvent>

// BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_FavoriteChangedEvent

// @f4 0x1401a4ec0
namespace ns_BSTArray_BGSInventoryInterface_Agent_BSTArrayHeapAllocator_Clear {
struct BGSInventoryInterface_Agent;  // BGSInventoryInterface::Agent

// BSTArray<BGSInventoryInterface::Agent, BSTArrayHeapAllocator>
struct BGSInventoryInterface_AgentArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSInventoryInterface_AgentArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BGSInventoryInterface_Agent_BSTArrayHeapAllocator_Clear

// @f4 0x1401a4f50
namespace ns_BSTArray_MoveItems_FavoriteChangedEvent {
struct BSTEventSinkInventoryInterface_FavoriteChangedEvent;  // BSTEventSink<InventoryInterface::FavoriteChangedEvent>

// BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkInventoryInterface_FavoriteChangedEvent*));
}
}   // namespace ns_BSTArray_MoveItems_FavoriteChangedEvent

// @f4 0x1401a4f80
namespace ns_BSTArray_BGSInventoryInterface_Agent_BSTArrayHeapAllocator_MoveItems {
struct BGSInventoryInterface_Agent;  // BGSInventoryInterface::Agent

// BSTArray<BGSInventoryInterface::Agent, BSTArrayHeapAllocator>
struct BGSInventoryInterface_AgentArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSInventoryInterface_AgentArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 12  /* sizeof(BGSInventoryInterface::Agent) */);
}
}   // namespace ns_BSTArray_BGSInventoryInterface_Agent_BSTArrayHeapAllocator_MoveItems

// @f4 0x1401a4fd0
namespace ns_BSTEventSource_InventoryInterface_FavoriteChangedEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_InventoryInterface_FavoriteChangedEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_InventoryInterface_FavoriteChangedEvent_Notify(const UnknownEvent* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_InventoryInterface_FavoriteChangedEvent_Notify

// @f4 0x1401a5350
namespace ns_BSTArray_BGSInventoryInterface_Agent_BSTArrayHeapAllocator_Remove {
void BSTArrayBase_MoveItems( void* base, void* data, uint32_t dstIndex, uint32_t srcIndex, uint32_t count, uint32_t elemSize );

struct Entry12 // src: reasoned
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

struct BSTArrayBase // src: RTTI
{
    uint32_t size;
};

struct BSTArrayHeapAllocator12 // src: reasoned
{
    Entry12* data;
    uint32_t capacity;
};

struct Array12 : BSTArrayHeapAllocator12 // src: reasoned
{
    BSTArrayBase base;

    void BSTArray_BGSInventoryInterface_Agent_BSTArrayHeapAllocator_Remove( uint32_t pos, uint32_t count );
};

void Array12::BSTArray_BGSInventoryInterface_Agent_BSTArrayHeapAllocator_Remove( uint32_t pos, uint32_t count )
{
    if ( count == base.size )
    {
        if ( data != nullptr )
        {
            base.size = 0;
        }
    }
    else
    {
        BSTArrayBase_MoveItems( &base, data, pos, pos + count, base.size - pos - count, sizeof( Entry12 ) );
        base.size -= count;
    }
}
}   // namespace ns_BSTArray_BGSInventoryInterface_Agent_BSTArrayHeapAllocator_Remove

// @f4 0x1401a53b0
namespace ns_BSTArray_RemoveFast_FavoriteChangedEvent {
struct BSTEventSinkInventoryInterface_FavoriteChangedEvent;  // BSTEventSink<InventoryInterface::FavoriteChangedEvent>

// BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_FavoriteChangedEvent(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray::BSTArray_RemoveFast_FavoriteChangedEvent(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(BSTEventSinkInventoryInterface_FavoriteChangedEvent*));
    size -= count;
}
}   // namespace ns_BSTArray_RemoveFast_FavoriteChangedEvent

// @f4 0x1401a5410
namespace ns_BGSInventoryItem_StackDataCompareFunctor_UseDefaultStackIfNoMatch {
// Always false (a trivial override).
bool BGSInventoryItem_StackDataCompareFunctor_UseDefaultStackIfNoMatch()
{
    return false;
}
}   // namespace ns_BGSInventoryItem_StackDataCompareFunctor_UseDefaultStackIfNoMatch

// @f4 0x1401a5420
namespace ns_RemoveExtraFunctor_WriteDataImpl {
struct BSReadWriteLock {
    void UnlockWrite();
    uint32_t threadId;
    volatile uint32_t lockCount;
};

extern "C" void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);

struct AutoWriteLock {
    explicit AutoWriteLock(BSReadWriteLock* l) : target(l) {
        BSReadWriteLock_LockForWrite(target);
    }
    ~AutoWriteLock() {
        if (target) {
            target->UnlockWrite();
        }
    }
    BSReadWriteLock* target;
};

struct Obj_1401a5420 {
    uint8_t unk00[0x10];
    uint8_t flag10;
};

struct LockTarget_1401a5420 {
    uint8_t unk00[8];
    uint8_t data08[0x18];
    BSReadWriteLock lock20;
};

struct Arg3_1401a5420 {
    uint8_t unk00[0x18];
    LockTarget_1401a5420* target18;
};

extern "C" void BaseExtraList_RemoveExtra_uchar(void* p, uint8_t flag);

void RemoveExtraFunctor_WriteDataImpl(Obj_1401a5420* self, void*, Arg3_1401a5420* arg3) {
    LockTarget_1401a5420* t = arg3->target18;
    uint8_t flag = self->flag10;
    AutoWriteLock guard(&t->lock20);
    BaseExtraList_RemoveExtra_uchar(t->data08, flag);
}
}   // namespace ns_RemoveExtraFunctor_WriteDataImpl

// @f4 0x1401a5470
namespace ns_SetPlayerHasTakenStackFunctor_WriteDataImpl {
class ExtraDataList;
class TESBoundObject;
struct InventoryStack
{
    virtual ~InventoryStack();
    uint32_t refCount;
    InventoryStack* nextStack;
    ExtraDataList* extra;
};

class StackDataWriteFunctor
{
public:
    virtual void WriteDataImpl(TESBoundObject& baseObject, InventoryStack& stack) = 0;
private:
    bool shouldSplitStacks;
    bool transferEquippedToSplitStack;
};

extern void ExtraDataList_SetExtraFlag(ExtraDataList* extra, uint32_t flag, bool enabled);

class SetPlayerHasTakenStackFunctor : public StackDataWriteFunctor
{
public:
    void SetPlayerHasTakenStackFunctor_WriteDataImpl(TESBoundObject&, InventoryStack& stack);
};

void SetPlayerHasTakenStackFunctor::SetPlayerHasTakenStackFunctor_WriteDataImpl(TESBoundObject&, InventoryStack& stack)
{
    ExtraDataList_SetExtraFlag(stack.extra, 0x20, true);
}
}   // namespace ns_SetPlayerHasTakenStackFunctor_WriteDataImpl

// @f4 0x1401a5490
namespace ns_BSTArray_begin_InventoryInterface {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner_1401a5490 {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* BSTArray_begin_InventoryInterface(Owner_1401a5490* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace ns_BSTArray_begin_InventoryInterface

// @f4 0x1401a54b0
namespace ns_BSTArray_BGSInventoryInterface_Agent_BSTArrayHeapAllocator_begin {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner_1401a54b0 {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* BSTArray_BGSInventoryInterface_Agent_BSTArrayHeapAllocator_begin(Owner_1401a54b0* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace ns_BSTArray_BGSInventoryInterface_Agent_BSTArrayHeapAllocator_begin

// @f4 0x1401a54d0
namespace ns_BSTArray_end_FavoriteChangedEvent {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_end_FavoriteChangedEvent(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_end_FavoriteChangedEvent

// @f4 0x1401a5500
namespace ns_BSTArray_BGSInventoryInterface_Agent_BSTArrayHeapAllocator_end {
struct Object;
struct Arg1;

struct Object
{
	unsigned __int64 u0;
	char pad08[0x8];
	unsigned int u10;
};

struct Arg1
{
	unsigned __int64 u0;
};

Arg1* BSTArray_BGSInventoryInterface_Agent_BSTArrayHeapAllocator_end(Object* apThis, Arg1* apArg1)
{
	if (!apThis->u10)
	{
	apArg1->u0 = 0;
	return apArg1;
	}
	apArg1->u0 = apThis->u0 + (((unsigned __int64)apThis->u10 * 3) * 4);
	return apArg1;
}
}   // namespace ns_BSTArray_BGSInventoryInterface_Agent_BSTArrayHeapAllocator_end

// @f4 0x1429aee50
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSInventoryInterface {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSInventoryInterface();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSInventoryInterface() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSInventoryInterface);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSInventoryInterface

// @f4 0x1429aee80
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSInventoryInterface {
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSInventoryInterface(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSInventoryInterface

// @f4 0x1429aee90
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSInventoryInterface {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSInventoryInterface;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSInventoryInterface(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSInventoryInterface);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSInventoryInterface

// @f4 0x1429aeea0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSInventoryInterface {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSInventoryInterface;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSInventoryInterface(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSInventoryInterface);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSInventoryInterface

// @f4 0x1429aeeb0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSInventoryInterface {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSInventoryInterface;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSInventoryInterface(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSInventoryInterface);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSInventoryInterface

// @f4 0x1429aeec0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSInventoryInterface {
extern unsigned char EmptyIdentifierSC_BGSInventoryInterface[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSInventoryInterface()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSInventoryInterface, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSInventoryInterface

// @f4 0x1429aeed0
namespace ns_init_AgentLock_cs {
extern unsigned char AgentLock_cs[];
extern unsigned char atexit_AgentLock_cs[];
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void*);

void atexit_atonexit(void (*)());

void init_AgentLock_cs()
{
    InitializeCriticalSection(&AgentLock_cs);
    atexit_atonexit((void (*)())&atexit_AgentLock_cs);
}
}   // namespace ns_init_AgentLock_cs

// @f4 0x142b59520
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSInventoryInterface {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot {
    BSHandleRefObject* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot* slot = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + objectHandleSlotCount;
    do {
        BSHandleRefObject* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSInventoryInterface

// @f4 0x142b59580
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSInventoryInterface {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSInventoryInterface()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSInventoryInterface

// @f4 0x142b59590
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSInventoryInterface {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSInventoryInterface()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSInventoryInterface

// @f4 0x142b595a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSInventoryInterface {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSInventoryInterface()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSInventoryInterface

// @f4 0x142b595b0
namespace ns_atexit_AgentLock_cs {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION*);
extern _RTL_CRITICAL_SECTION AgentLock_cs;

void atexit_AgentLock_cs()
{
    DeleteCriticalSection(&AgentLock_cs);
}
}   // namespace ns_atexit_AgentLock_cs
