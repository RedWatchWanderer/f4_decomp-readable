// Functions of shared/misc/BGSInventoryInterface in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <stdint.h>
#include <intrin.h>
#include <atomic>
#include <emmintrin.h>
#include "BSTArray.h"

// @f4 0x1401a3380
namespace ns_lambda_3763db3e_ctor_BGSInventoryInterface {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor_BGSInventoryInterface(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_lambda_3763db3e_ctor_BGSInventoryInterface

// @f4 0x1401a33a0
namespace ns_lambda_3763db3e_operator_call_BGSInventoryInterface {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_operator_call_BGSInventoryInterface(void **item);
};

bool HolderStub::lambda_3763db3e_operator_call_BGSInventoryInterface(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace ns_lambda_3763db3e_operator_call_BGSInventoryInterface

// @f4 0x1401a3480
namespace ns_InventoryInterface_Handle_ctor_InventoryInterface_Handle {
uint64_t BGSInventoryInterface_IncRefCount(uint64_t, uint64_t);

extern uint64_t BSTSingletonSDMBase_pinstanceS_49;

uint64_t InventoryInterface_Handle_ctor_InventoryInterface_Handle(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>(arg1) = value1;
    if (value1 == 0xffffffffu) {
        return arg1;
    }
    const uint64_t value3 = BSTSingletonSDMBase_pinstanceS_49;
    BGSInventoryInterface_IncRefCount(value3, arg1);
    return arg1;
}
}   // namespace ns_InventoryInterface_Handle_ctor_InventoryInterface_Handle

// @f4 0x1401a34b0
namespace ns_InventoryInterface_Handle_ctor_u_int {
struct Handle;
extern void* BSTSingletonSDMBase_pinstanceS_49;
void BGSInventoryInterface_IncRefCount(void* table, Handle* h);

struct Handle {
    uint32_t id;
};

Handle* InventoryInterface_Handle_ctor_u_int(Handle* self, const Handle* other)
{
    self->id = other->id;
    if (self->id != 0xffffffff)
        BGSInventoryInterface_IncRefCount(BSTSingletonSDMBase_pinstanceS_49, self);
    return self;
}
}   // namespace ns_InventoryInterface_Handle_ctor_u_int

// @f4 0x1401a34e0
namespace ns_InventoryInterface_Handle_operator_assign {
extern "C" void* BSTSingletonSDMBase_pinstanceS_49;
extern "C" void BGSInventoryInterface_DecRefCount(void* self, void* handle);
extern "C" void BGSInventoryInterface_IncRefCount(void* self, void* handle);

extern "C" void* InventoryInterface_Handle_operator_assign(void* self, int* src)
{
    if (*reinterpret_cast<int*>(self) != -1) {
        BGSInventoryInterface_DecRefCount(BSTSingletonSDMBase_pinstanceS_49, self);
    }
    int value = *src;
    *reinterpret_cast<int*>(self) = value;
    if (value != -1) {
        BGSInventoryInterface_IncRefCount(BSTSingletonSDMBase_pinstanceS_49, self);
    }
    return self;
}
}   // namespace ns_InventoryInterface_Handle_operator_assign

// @f4 0x1401a3530
namespace ns_InventoryInterface_Handle_dtor {
// The entry the id is looked up in.  src: reasoned name
extern "C" struct EntryTable* BSTSingletonSDMBase_pinstanceS_49;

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
    if (BSTSingletonSDMBase_pinstanceS_49 != NULL && self->id != 0xFFFFFFFF)
        BGSInventoryInterface_DecRefCount(BSTSingletonSDMBase_pinstanceS_49, &self->id);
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
    void BGSInventoryItem_GetDisplayFullName_u_int(void* param1, uint32_t param2);
}

void BGSInventoryInterface_GetDisplayFullName(void* param1, void* param2, uint32_t param3) {
    uint32_t arg_ebx = param3;
    void* arg_rax = BGSInventoryInterface_RequestInventoryItem(param1, param2, arg_ebx);

    if (arg_rax != nullptr) {
        BGSInventoryItem_GetDisplayFullName_u_int(arg_rax, arg_ebx);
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
extern "C" bool BGSInventoryItem_HasExtra_u_int_EXTRA_DATA_TYPE(void* self, uint32_t arg1, uint32_t arg2);

extern "C" bool BGSInventoryInterface_GetItemHasExtra(void* self, uint32_t arg2, uint32_t arg3, uint32_t arg4)
{
    void* result = BGSInventoryInterface_RequestInventoryItem(self);
    if (result != nullptr) {
        if (BGSInventoryItem_HasExtra_u_int_EXTRA_DATA_TYPE(result, arg3, arg4)) {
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
Handle BGSObjectInstance_ctor_TESForm_TBO_InstanceData(void* source, void* extra) throw();
void BGSObjectInstance_operator_assign(Result* out, const Handle& handle) throw();

void BGSInventoryInterface_GetEquippedItemData(void* a, void* b, uint32_t id, Result* out)
{
    Owner* owner = BGSInventoryInterface_RequestInventoryItem(a, b);
    if (owner)
    {
        Entry* entry = BGSInventoryItem_GetStackAt(owner, id);
        void* extra = entry ? ExtraDataList_GetInstanceData(entry->field18) : 0;
        BGSObjectInstance_operator_assign(out, BGSObjectInstance_ctor_TESForm_TBO_InstanceData(owner->source, extra));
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
namespace ns_BGSInventoryInterface_RemoveItemExtra_u_int_EXTRA_DATA_TYPE_ExtraDataList {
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

void BGSInventoryInterface_RemoveItemExtra_u_int_EXTRA_DATA_TYPE_ExtraDataList(void* apThis, void* arHandleID, int aeExtraType, void* apExtra)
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
}   // namespace ns_BGSInventoryInterface_RemoveItemExtra_u_int_EXTRA_DATA_TYPE_ExtraDataList

// @f4 0x1401a3d10
namespace ns_BGSInventoryInterface_RemoveItemExtra_u_int_EXTRA_DATA_TYPE_u_int {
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

void BGSInventoryInterface_RemoveItemExtra_u_int_EXTRA_DATA_TYPE_u_int(InventoryList* inventory, const FormID& itemID, uint32_t extraType, uint32_t stackID)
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
}   // namespace ns_BGSInventoryInterface_RemoveItemExtra_u_int_EXTRA_DATA_TYPE_u_int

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
class BGSInventoryInterface_1401a3f70
{
public:
    void BGSInventoryInterface_RemoveAllAgents(BSPointerHandle ahListOwner);
    char pad[0xb8];
    AgentArrayType AgentArray;  // 0xb8

};

void BGSInventoryInterface_1401a3f70::BGSInventoryInterface_RemoveAllAgents(BSPointerHandle ahListOwner)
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
