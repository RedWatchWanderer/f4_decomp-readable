// Functions of game/interface/PipboyInventoryData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "BSFixedString.h"
#include "BSTArray.h"
#include "TESForm.h"
#include "Setting.h"

// @f4 0x140c0b4a0
namespace ns_PipboyInventoryUtils_GetEquipState {
class TESForm {
public:
    enum FormType { kArmor = 0x1D, kWeapon = 0x2B };

    char unmodeledBeforeFormType[0x1A];
    uint8_t formType;
};

class TESBoundObject : public TESForm {};

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    volatile long refCount;
};

class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* object, TBO_InstanceData* instanceData);
    BGSObjectInstance& operator=(const BGSObjectInstance& other);

    ~BGSObjectInstance()
    {
        TBO_InstanceData* const data = instanceData;
        if (data && _InterlockedDecrement(&data->refCount) == 0)
            delete data;
    }

    TESForm* object;
    TBO_InstanceData* instanceData;
};

class ExtraDataList {
public:
    TBO_InstanceData* GetInstanceData() const;
};

class BGSInventoryItem {
public:
    class Stack {
    public:
        enum Flag { kEquippedMask = 7, kFavorite = 1 << 3, kEquippedArmor = 1 << 4 };

        char unmodeledBeforeExtraData[0x18];
        ExtraDataList* extraData;
        uint32_t count;
        uint16_t flags;
    };

    TESBoundObject* object;
};

class BGSEquipSlot {
public:
    bool HasMultipleSlots() const { return (flags & kAllowMultipleSlots) != 0 && numSlots > 1; }

private:
    enum Flag { kAllowMultipleSlots = 1 };
    char unmodeledBeforeSlotCount[0x30];
    uint32_t numSlots;
    uint32_t unmodeledBeforeFlags;
    uint8_t flags;
};

class BaseFormComponent;

class BGSEquipType {
public:
    static BGSEquipType* GetFormAsEquipType(TESForm* object);

    virtual ~BGSEquipType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent* other);
    virtual void UnmodeledSlot4();
    virtual void UnmodeledSlot5();
    virtual void UnmodeledSlot6();
    virtual const BGSEquipSlot* GetEquipSlot(const TBO_InstanceData* instanceData) const;
};

struct InventoryEntry {
    enum EquipSlotMask { kPrimarySlotMask = 1 };

    InventoryEntry() : instance(0, 0), count(0), equipSlots(0), favorite(false), tagged(false) {}

    BGSObjectInstance instance;
    uint32_t count;
    uint32_t equipSlots;
    bool favorite;
    bool tagged;
};

enum EQUIP_TYPE {
    kNotEquipped,
    kEquipped,
    kAlternateWeaponSlot,
    kPrimaryWeaponSlot,
    kBothWeaponSlots,
    kEquippedArmor
};

static inline unsigned int CountEquippedSlots(unsigned int slots)
{
    unsigned int count = 0;
    for (; slots; slots &= slots - 1)
        ++count;
    return count;
}

namespace PipboyInventoryUtils {
// src: PC_PDB_2019 0x140c0b4a0
EQUIP_TYPE GetEquipState(const BGSInventoryItem* item, const BGSInventoryItem::Stack* stack)
{
    if (!stack)
        return kNotEquipped;

    InventoryEntry entry;
    entry.instance = BGSObjectInstance(item->object, stack->extraData->GetInstanceData());
    const uint32_t count = stack->count;
    const uint16_t flags = stack->flags;
    TESForm* const object = entry.instance.object;
    entry.count = count;
    entry.equipSlots = flags & BGSInventoryItem::Stack::kEquippedMask;
    entry.favorite = (flags & BGSInventoryItem::Stack::kFavorite) != 0;

    const unsigned int formType = object->formType;
    if (formType != TESForm::kArmor) {
        if (formType == TESForm::kWeapon) {
            if (!entry.equipSlots)
                return kNotEquipped;

            if (CountEquippedSlots(entry.equipSlots) > 1)
                return kBothWeaponSlots;
            // The slot mask occupies the low byte of the inventory entry's equip flags.
            if (!(reinterpret_cast<const uint8_t&>(entry.equipSlots) & InventoryEntry::kPrimarySlotMask))
                return kAlternateWeaponSlot;

            const BGSEquipType* equipType = BGSEquipType::GetFormAsEquipType(object);
            const BGSEquipSlot* slot = equipType ? equipType->GetEquipSlot(entry.instance.instanceData) : 0;
            if (slot) {
                const bool hasMultipleSlots = slot->HasMultipleSlots();
                return static_cast<EQUIP_TYPE>(kPrimaryWeaponSlot + (hasMultipleSlots ? 1 : 0));
            }
            return kNotEquipped;
        }
    } else {
        const bool armorEquipped = (flags & BGSInventoryItem::Stack::kEquippedArmor) != 0;
        if (armorEquipped)
            return kEquippedArmor;
    }
    return static_cast<EQUIP_TYPE>(entry.equipSlots != 0);
}
}
}   // namespace ns_PipboyInventoryUtils_GetEquipState

// @f4 0x140c0b920
namespace ns_PipboyInventoryData_Populate {
// src: RTTI (PipboyInventoryData, slot 1). Registers the inventory data with
// its event sources, fills the Pipboy object with its default members, then
// adds the data to the inventory event list and refreshes it.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

// member names (BSFixedString)
extern char PipboyInventoryData_UnderwearTypeKeySC;
extern char PipboyInventoryData_InventoryComponentsKeySC;
extern char PipboyInventoryData_HolotapeKeySC;
extern char PipboyInventoryData_SortedIDSKeySC;
extern char PipboyInventoryData_VersionKeySC;
extern char PipboyInventoryData_StimpakIDKeySC;
extern char PipboyInventoryData_RadawayIDKeySC;
extern char PipboyInventoryData_StimpakIDIsValidKeySC;
extern char PipboyInventoryData_RadawayIDIsValidKeySC;
extern char PipboyInventoryData_SortModeKeySC;

class PipboyObject;

class PipboyValue_ctor_
{
public:
    PipboyValue_ctor_(PipboyObject* parent);
    virtual ~PipboyValue_ctor_();

    uint64_t unk08[2];
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue_ctor_
{
public:
    PipboyPrimitiveValue(PipboyObject* parent, T v) : PipboyValue_ctor_(parent), value(v) {}
    virtual ~PipboyPrimitiveValue();

    T value;                     // +0x18
};

struct EventSink
{
    void* vtbl;
};

struct PipboyInventoryData
{
    void*         vtbl;
    uint64_t      unk08[18];
    EventSink     sink98;        // +0x98
    EventSink     sinkA0;        // +0xA0
    EventSink     sinkA8;        // +0xA8
    EventSink     sinkB0;        // +0xB0
    EventSink     sinkB8;        // +0xB8
    EventSink     sinkC0;        // +0xC0
    EventSink     sinkC8;        // +0xC8
    EventSink     sinkD0;        // +0xD0
    EventSink     sinkD8;        // +0xD8
    EventSink     sinkE0;        // +0xE0
    PipboyObject* object;        // +0xE8
};

struct SpinLock_PipboyInventoryData_Populate { uint32_t pad[2]; };
void BSReadWriteLock_LockForRead(SpinLock_PipboyInventoryData_Populate* lock);
void BSReadWriteLock_UnlockRead(SpinLock_PipboyInventoryData_Populate* lock);

struct LockGuard_PipboyInventoryData_Populate
{
    explicit LockGuard_PipboyInventoryData_Populate(SpinLock_PipboyInventoryData_Populate* l) : lock(l) { BSReadWriteLock_LockForRead(lock); }
    void Release() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    SpinLock_PipboyInventoryData_Populate* lock;
};

struct InventoryList
{
    uint8_t                pad00[0x58];
    uint8_t                list[0x20];   // +0x58
    SpinLock_PipboyInventoryData_Populate lock;         // +0x78
};

struct InventorySources
{
    uint8_t        pad00[0x60];
    uint8_t        source60[0x98];       // +0x60
    InventoryList* list;                 // +0xF8
    uint8_t        padF8[0xC8];
    uint8_t        source1C8[0x58];      // +0x1C8
    uint8_t        source220[8];         // +0x220
};

struct PendingAdd
{
    void*                  owner;
    PipboyInventoryData* const* data;
};

struct Handle
{
    void* unk[2];
};

extern InventorySources* pPlayer_2;
extern uint8_t* BSTSingletonSDMBase_pinstanceS_71;
extern uint8_t* BSTSingletonSDMBase_pinstanceS_49;
extern uint8_t* BSTSingletonSDMBase_pinstanceS_121;
extern void* UnarmedPlayerWeapon_DO_pForm;

void TESObjectREFR_RegisterInventoryEventSink(InventorySources* source, EventSink* sink);
void BSTEventSource_ActorValueEvents_ActorValueChangedEvent_RegisterSink(void* source, EventSink* sink);
void BSTEventSource_ActorEquipManagerEvent_Event_RegisterSink(void* source, EventSink* sink);
void BSTEventSource_PerkValueEvents_PerkEntryUpdatedEvent_RegisterSink(void* source, EventSink* sink);
void BSTEventSource_PerkValueEvents_PerkValueChangedEvent_RegisterSink(void* source, EventSink* sink);
void BSTEventSource_InventoryInterface_FavoriteChangedEvent_RegisterSink(void* source, EventSink* sink);
void HolotapeStateChanged_RegisterSink(EventSink* sink);
void BGSInventoryItemEvent_RegisterSink(EventSink* sink);
void PlayerDifficultySettingChanged_RegisterSink(EventSink* sink);
void BSTEventSource_FavoriteMgr_Events_ComponentFavoriteEvent_RegisterSink(void* source, EventSink* sink);
PipboyValue_ctor_* PipboyArray_ctor(void* memory, PipboyObject* parent);
void PipboyObject_AddMember(PipboyObject* object, void* name, PipboyValue_ctor_* value);
uint32_t PipboyInventoryUtils_GetPlayerUnderwearType();
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_54ba5e51(void* list, PipboyInventoryData* const* data);
void* TESObjectREFR_HasContainer(InventorySources* sources);
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_3689ff35(void* manager, PendingAdd* add);
void BGSInventoryItem_ctor_TESBoundObject_ExtraDataList_u_int(Handle* handle, void* source, int unk, int flag);
void PipboyInventoryData_AddItemToData(PipboyInventoryData* data, Handle* handle, int unk1, int unk2);
void BGSInventoryItem_dtor(Handle* handle);
void PipboyInventoryData_PopulateComparisonInfoForSection(PipboyInventoryData* data, uint32_t kind);
void FavoritesManager_PreloadFavoritesGeometry(void* manager);

inline void AddItem(InventorySources* sources, PipboyInventoryData* const& item)
{
    InventoryList* target = sources->list;
    if (target)
    {
        LockGuard_PipboyInventoryData_Populate guard(&target->lock);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_54ba5e51(target->list, &item);
        guard.Release();
    }
    else
    {
        void* manager = TESObjectREFR_HasContainer(sources);
        if (manager)
        {
            PendingAdd add;
            add.owner = BGSInventoryItem_GetScratchItem();
            add.data = &item;
            TESContainer_ForEachContainerObject_lambda_3689ff35(manager, &add);
        }
    }
}
void PipboyInventoryData_Populate(PipboyInventoryData* data)
{
    TESObjectREFR_RegisterInventoryEventSink(pPlayer_2, data ? &data->sink98 : 0);
    BSTEventSource_ActorValueEvents_ActorValueChangedEvent_RegisterSink(pPlayer_2->source60, data ? &data->sinkA8 : 0);
    BSTEventSource_ActorEquipManagerEvent_Event_RegisterSink(BSTSingletonSDMBase_pinstanceS_71 + 8, data ? &data->sinkA0 : 0);
    BSTEventSource_PerkValueEvents_PerkEntryUpdatedEvent_RegisterSink(pPlayer_2->source220, data ? &data->sinkB0 : 0);
    BSTEventSource_PerkValueEvents_PerkValueChangedEvent_RegisterSink(pPlayer_2->source1C8, data ? &data->sinkB8 : 0);
    BSTEventSource_InventoryInterface_FavoriteChangedEvent_RegisterSink(BSTSingletonSDMBase_pinstanceS_49 + 0x60, data ? &data->sinkC0 : 0);
    HolotapeStateChanged_RegisterSink(data ? &data->sinkC8 : 0);
    BGSInventoryItemEvent_RegisterSink(data ? &data->sinkD0 : 0);
    PlayerDifficultySettingChanged_RegisterSink(data ? &data->sinkE0 : 0);
    BSTEventSource_FavoriteMgr_Events_ComponentFavoriteEvent_RegisterSink(BSTSingletonSDMBase_pinstanceS_121 + 0x38, data ? &data->sinkD8 : 0);

    {
        PipboyObject* object = data->object;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x80, 0, false);
        PipboyValue_ctor_* array;
        if (memory)
            array = PipboyArray_ctor(memory, object);
        else
            array = 0;
        PipboyObject_AddMember(object, &PipboyInventoryData_InventoryComponentsKeySC, array);
    }
    {
        uint32_t count = PipboyInventoryUtils_GetPlayerUnderwearType();
        PipboyObject* object = data->object;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false);
        PipboyPrimitiveValue<uint32_t>* value;
        if (memory)
            value = new (memory) PipboyPrimitiveValue<uint32_t>(object, count);
        else
            value = 0;
        PipboyObject_AddMember(object, &PipboyInventoryData_UnderwearTypeKeySC, value);
    }
    {
        PipboyObject* object = data->object;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false);
        PipboyPrimitiveValue<bool>* value;
        if (memory)
            value = new (memory) PipboyPrimitiveValue<bool>(object, false);
        else
            value = 0;
        PipboyObject_AddMember(object, &PipboyInventoryData_HolotapeKeySC, value);
    }
    {
        PipboyObject* object = data->object;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x80, 0, false);
        PipboyValue_ctor_* array;
        if (memory)
            array = PipboyArray_ctor(memory, object);
        else
            array = 0;
        PipboyObject_AddMember(object, &PipboyInventoryData_SortedIDSKeySC, array);
    }
    {
        PipboyObject* object = data->object;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false);
        PipboyPrimitiveValue<int>* value;
        if (memory)
            value = new (memory) PipboyPrimitiveValue<int>(object, 0);
        else
            value = 0;
        PipboyObject_AddMember(object, &PipboyInventoryData_SortModeKeySC, value);
    }
    {
        PipboyObject* object = data->object;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false);
        PipboyPrimitiveValue<uint32_t>* value;
        if (memory)
            value = new (memory) PipboyPrimitiveValue<uint32_t>(object, 0);
        else
            value = 0;
        PipboyObject_AddMember(object, &PipboyInventoryData_VersionKeySC, value);
    }
    {
        PipboyObject* object = data->object;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false);
        PipboyPrimitiveValue<uint32_t>* value;
        if (memory)
            value = new (memory) PipboyPrimitiveValue<uint32_t>(object, 0);
        else
            value = 0;
        PipboyObject_AddMember(object, &PipboyInventoryData_StimpakIDKeySC, value);
    }
    {
        PipboyObject* object = data->object;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false);
        PipboyPrimitiveValue<uint32_t>* value;
        if (memory)
            value = new (memory) PipboyPrimitiveValue<uint32_t>(object, 0);
        else
            value = 0;
        PipboyObject_AddMember(object, &PipboyInventoryData_RadawayIDKeySC, value);
    }
    {
        PipboyObject* object = data->object;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false);
        PipboyPrimitiveValue<bool>* value;
        if (memory)
            value = new (memory) PipboyPrimitiveValue<bool>(object, false);
        else
            value = 0;
        PipboyObject_AddMember(object, &PipboyInventoryData_StimpakIDIsValidKeySC, value);
    }
    {
        PipboyObject* object = data->object;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false);
        PipboyPrimitiveValue<bool>* value;
        if (memory)
            value = new (memory) PipboyPrimitiveValue<bool>(object, false);
        else
            value = 0;
        PipboyObject_AddMember(object, &PipboyInventoryData_RadawayIDIsValidKeySC, value);
    }

    // the list takes the data by reference to a temporary copy
    AddItem(pPlayer_2, data + 0);

    if (UnarmedPlayerWeapon_DO_pForm)
    {
        Handle handle;
        BGSInventoryItem_ctor_TESBoundObject_ExtraDataList_u_int(&handle, UnarmedPlayerWeapon_DO_pForm, 0, 1);
        PipboyInventoryData_AddItemToData(data, &handle, 0, 0);
        BGSInventoryItem_dtor(&handle);
    }
    PipboyInventoryData_PopulateComparisonInfoForSection(data, 0x2b);
    PipboyInventoryData_PopulateComparisonInfoForSection(data, 0x1d);
    FavoritesManager_PreloadFavoritesGeometry(BSTSingletonSDMBase_pinstanceS_121);
}
}   // namespace ns_PipboyInventoryData_Populate

// @f4 0x140c0f690
namespace ns_PipboyInventoryData_AddItemCardInfoEntry_BSFixedStringCS_int_PipboyArray {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

extern char PipboyInventoryData_ValueKeySC;
extern char PipboyInventoryData_ValueTypeKeySC;

class PipboyValue {
public:
    PipboyValue(uint64_t parent);
    virtual ~PipboyValue();

    uint64_t unk08[2];
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue {
public:
    PipboyPrimitiveValue(uint64_t parent, T v) : PipboyValue(parent), value(v) {}
    virtual ~PipboyPrimitiveValue();

    T value;
};

void* BSFixedStringCS_ctor_BSFixedString(void* out);
void BSFixedStringCS_dtor(void* name);
uint64_t PipboyInventoryData_BaseAddItemCardInfoEntry(void* self, void* name, void* arg);
void PipboyObject_AddMember(uint64_t object, void* name, PipboyValue* value);

uint64_t PipboyInventoryData_AddItemCardInfoEntry_BSFixedStringCS_int_PipboyArray(void* self, void* unused, int amount, void* arg)
{
    void* storage[1];
    uint64_t object = PipboyInventoryData_BaseAddItemCardInfoEntry(self, BSFixedStringCS_ctor_BSFixedString(storage), arg);
    BSFixedStringCS_dtor(storage);
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false);
        PipboyPrimitiveValue<int>* value;
        if (memory)
            value = new (memory) PipboyPrimitiveValue<int>(object, amount);
        else
            value = 0;
        PipboyObject_AddMember(object, &PipboyInventoryData_ValueKeySC, value);
    }
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false);
        PipboyPrimitiveValue<uint32_t>* value;
        if (memory)
            value = new (memory) PipboyPrimitiveValue<uint32_t>(object, 0);
        else
            value = 0;
        PipboyObject_AddMember(object, &PipboyInventoryData_ValueTypeKeySC, value);
    }
    return object;
}
}   // namespace ns_PipboyInventoryData_AddItemCardInfoEntry_BSFixedStringCS_int_PipboyArray

// @f4 0x140c0f7c0
namespace ns_PipboyInventoryData_BaseAddItemCardInfoEntry {
class MemoryManager;
MemoryManager& GetMemoryManager();
class MemoryManager {
protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
    friend MemoryManager& GetMemoryManager();
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
};
extern char MemoryManager_Instance_cbuffer[];       // MemoryManager singleton buffer
extern uint32_t MemoryManager_Instance_uiinitFence;     // MemoryManager init fence
inline MemoryManager& GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

class BSFixedStringCS {
public:
    BSFixedStringCS(const BSFixedStringCS& arOther);
    ~BSFixedStringCS();
    void* pData;
};

extern const BSFixedString PipboyInventoryData_DifferenceKeySC;   // item card entry key (float value)
extern const BSFixedString PipboyInventoryData_DiffRatingKeySC;   // item card entry key (int value)
extern const BSFixedString PipboyInventoryData_TextKeySC;   // item card entry key (text)

class PipboyValue {
public:
    PipboyValue(uint64_t auiParent);
    virtual ~PipboyValue();
    static void* operator new(size_t auiSize) throw() { return GetMemoryManager().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory);
    uint64_t unk08;
    uint64_t unk10;
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue {
public:
    PipboyPrimitiveValue(PipboyValue* apParent, T aValue) : PipboyValue(reinterpret_cast<uint64_t>(apParent)), Value(aValue) {}
    virtual ~PipboyPrimitiveValue();
    T Value;   // 18
};

class PipboyInventoryData;

class PipboyObject : public PipboyValue {
public:
    template <class T>
    PipboyPrimitiveValue<T>& CreateMember(const BSFixedString& arName, const T& arValue);
private:
    friend class PipboyInventoryData;
    void AddMember(const BSFixedString& arName, PipboyValue* apValue);
};

class PipboyArray : public PipboyValue {
public:
    template <class T>
    T& CreateElement();
};

class PipboyInventoryData {
public:
    PipboyObject& BaseAddItemCardInfoEntry(const BSFixedStringCS& apString, PipboyArray& arItemCardSection);
};

// src: PC_PDB_2019 0x140c0f7c0
PipboyObject& PipboyInventoryData::BaseAddItemCardInfoEntry(const BSFixedStringCS& apString, PipboyArray& arItemCardSection) {
    PipboyObject& rEntry = arItemCardSection.CreateElement<PipboyObject>();
    rEntry.AddMember(PipboyInventoryData_DifferenceKeySC, new PipboyPrimitiveValue<float>(&rEntry, 0.0f));
    rEntry.AddMember(PipboyInventoryData_DiffRatingKeySC, new PipboyPrimitiveValue<int>(&rEntry, 0));
    rEntry.CreateMember<BSFixedStringCS>(PipboyInventoryData_TextKeySC, BSFixedStringCS(apString));
    return rEntry;
}
}   // namespace ns_PipboyInventoryData_BaseAddItemCardInfoEntry

// @f4 0x140c0fcb0
namespace ns_PipboyInventoryData_PopulateComparisonInfoForItem {
// The block of a BSScrapArray (scrap-heap backed).  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    BSScrapArrayAllocator() throw() : heap(0), data(0), capacity(0) {}
    void Deallocate();

    void* heap;             // 0x00
    void* data;             // 0x08
    uint32_t capacity;      // 0x10
};

class SizeBase_BSTArrayBase_dtor
{
public:
    ~SizeBase_BSTArrayBase_dtor() throw();

    uint32_t size;
};

void BSTArrayBase_ctor(void* base) throw();

class ScrapArray : public BSScrapArrayAllocator
{
public:
    ScrapArray() throw() { BSTArrayBase_ctor(&base); }

    SizeBase_BSTArrayBase_dtor base;    // 0x18
};

class Owner
{
public:
    void PipboyInventoryData_PopulateComparisonInfoForItem(uint32_t index, void* value);
    void PipboyInventoryData_GetComparisonItems(uint32_t index, ScrapArray* array);
    void PipboyInventoryData_PopulateComparisonInfo(uint32_t index, void* value, ScrapArray* array);
};

void Owner::PipboyInventoryData_PopulateComparisonInfoForItem(uint32_t index, void* value)
{
    ScrapArray array;
    PipboyInventoryData_GetComparisonItems(index, &array);
    PipboyInventoryData_PopulateComparisonInfo(index, value, &array);
    if (array.data)
    {
        array.Deallocate();
        array.base.size = 0;
    }
}
}   // namespace ns_PipboyInventoryData_PopulateComparisonInfoForItem

// @f4 0x140c0fd40
namespace ns_PipboyInventoryData_GetComparisonItems {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// The scrap-heap block of a BSScrapArray.  src: f4decomp_symbols.json (BSScrapArrayAllocator::Deallocate)
class BSScrapArrayAllocator {
public:
    void Deallocate();

    void* pAllocator;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// A BSTArray on the scrap heap.  src: PC_PDB_2019 0x140c0fd40 (parameter type)
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void Clear()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<T*>(data) + index) T(item);
        }
    }
};

// A read/write lock.  src: f4decomp_symbols.json (BSReadWriteLock members)
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t owningThread;
    uint32_t lockCount;
};

// Holds a read lock for its scope.
class Unknown_ReadLock {
public:
    explicit Unknown_ReadLock(BSReadWriteLock* lock) : lock(lock) { lock->LockForRead(); }
    ~Unknown_ReadLock()
    {
        if (lock) {
            lock->UnlockRead();
        }
    }

    BSReadWriteLock* lock;
};

enum ENUM_FORM_ID {
};

// A form that has bounds; the TESForm header is all this function reads.  src: RTTI
class TESBoundObject {
public:
    virtual ~TESBoundObject();

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};


// One item of an inventory and its stacks.  src: PC_PDB_2019 BGSInventoryItem
class BGSInventoryItem {
public:
    // A stack of the item.  src: PC_PDB_2019 BGSInventoryItem::Stack
    class Stack;

    uint32_t GetEquippedStackID() const;
    const Stack* GetStackAt(uint32_t index) const;
    static BGSInventoryItem& GetScratchItem();

    TESBoundObject* pObject;
    Stack* spStackData;
};

bool HasIndexedStackActivity(const void* item, uint32_t index);

// A position in the item array.
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(BGSInventoryItem* item) : item(item) {}
    BGSInventoryItem& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    BGSInventoryItem* item;
};

// The items of an inventory.  src: PC_PDB_2019 BGSInventoryList (DataA)
class Unknown_ItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown_Iterator begin()
    {
        BGSInventoryItem* first = nullptr;
        if (size) {
            first = static_cast<BGSInventoryItem*>(data);
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end()
    {
        BGSInventoryItem* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<BGSInventoryItem*>(data) + size;
        }
        return Unknown_Iterator(last);
    }
};

// The inventory of a reference.  src: PC_PDB_2019 BGSInventoryList
class BGSInventoryList {
public:
    // BSTEventSource<BGSInventoryListEvent::Event>: its lock, sink arrays and notify depth.
    uint32_t sourceLockThread;
    uint32_t sourceLockCount;
    Unknown_ItemArray sinks;
    Unknown_ItemArray pendingRegisters;
    Unknown_ItemArray pendingUnregisters;
    int8_t notifying;
    Unknown_ItemArray DataA;
    float fCachedWeight;
    uint32_t hOwner;
    BSReadWriteLock RWLock;
};

class TESContainer;

// A reference in the world.  src: RTTI
class TESObjectREFR {
public:
    // TESForm
    const void* const* vtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
    // BSHandleRefObject
    const void* const* handleRefVtable;
    uint32_t handleRefCount;
    // event sinks and interfaces
    const void* const* activeGraphSinkVtable;
    const void* const* animationGraphSinkVtable;
    const void* const* inventoryListSinkVtable;
    const void* const* animationGraphHolderVtable;
    const void* const* keywordFormBaseVtable;
    const void* const* actorValueOwnerVtable;
    // BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
    uint32_t actorValueSourceLockThread;
    uint32_t actorValueSourceLockCount;
    Unknown_ItemArray actorValueSinks;
    Unknown_ItemArray actorValuePendingRegisters;
    Unknown_ItemArray actorValuePendingUnregisters;
    int8_t actorValueNotifying;
    void* pParentCell;
    // OBJ_REFR
    float angleX;
    float angleY;
    float angleZ;
    float locationX;
    float locationY;
    float locationZ;
    void* objectReference;
    void* dataUnk20;
    void* dataUnk28;
    void* pLoadedData;
    BGSInventoryList* pInventoryList;
};

// TESObjectREFR::HasContainer.  src: PC_PDB_2019 0x1404011f0
TESContainer* TESObjectREFR_HasContainer(TESObjectREFR* reference);

// The player.
extern TESObjectREFR* pPlayer_2;

// The data of the Pipboy's inventory pages.  src: PC_PDB_2019 PipboyInventoryData
class PipboyInventoryData {
public:
    struct StackEntry;

private:
    void GetComparisonItems(ENUM_FORM_ID aItemTypeID, BSScrapArray<StackEntry*>& aComparisonItems);
    StackEntry* GetMergeableStackEntry(const BGSInventoryItem* apItem, const BGSInventoryItem::Stack* apStack);

    friend struct Unknown_Func;
};

// Adds the equipped stack of an item of the wanted type to the comparison items.
struct Unknown_Func {
    void operator()(const BGSInventoryItem& item) const
    {
        if (item.pObject->formType == *itemTypeID && HasIndexedStackActivity(&item, 0)) {
            PipboyInventoryData::StackEntry* entry = owner->GetMergeableStackEntry(&item, item.GetStackAt(item.GetEquippedStackID()));
            if (entry) {
                comparisonItems->Add(entry);
            }
        }
    }

    ENUM_FORM_ID* itemTypeID;
    PipboyInventoryData* owner;
    BSScrapArray<PipboyInventoryData::StackEntry*>* comparisonItems;
};

// Hands each container object to the function as the scratch item.
struct Unknown_Adapter {
    BGSInventoryItem* item;
    Unknown_Func* func;
};

// TESContainer::ForEachContainerObject for the adapter.  src: PC_PDB_2019 0x140c16420
void TESContainer_ForEachContainerObject_lambda_02fc1470(TESContainer* container, Unknown_Adapter& arFunc);

// Collects the player's equipped stacks of the item type, for the comparison display.
// src: PC_PDB_2019 0x140c0fd40
void PipboyInventoryData::GetComparisonItems(ENUM_FORM_ID aItemTypeID, BSScrapArray<StackEntry*>& aComparisonItems)
{
    aComparisonItems.Clear();
    Unknown_Func func;
    func.itemTypeID = &aItemTypeID;
    func.owner = this;
    func.comparisonItems = &aComparisonItems;
    BGSInventoryList* list = pPlayer_2->pInventoryList;
    if (list) {
        Unknown_ReadLock lock(&list->RWLock);
        for (auto& item : list->DataA) {
            func(item);
        }
    } else {
        TESContainer* container = TESObjectREFR_HasContainer(pPlayer_2);
        if (container) {
            Unknown_Adapter adapter;
            adapter.item = &BGSInventoryItem::GetScratchItem();
            adapter.func = &func;
            TESContainer_ForEachContainerObject_lambda_02fc1470(container, adapter);
        }
    }
}
}   // namespace ns_PipboyInventoryData_GetComparisonItems

// @f4 0x140c10240
namespace ns_PipboyInventoryData_RetrievePipboyArrayFromItem {
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESFileArray;

class TESForm : public BaseFormComponent {
public:
    uint8_t GetFormType() const { return formType; }

private:
    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class TESBoundObject : public TESForm {};

class BGSInventoryItem {
public:
    TESBoundObject* object;
};

int FormatTextBuffer(char* buffer, size_t capacity, const char* format, ...);

class BSFixedString {
public:
    explicit BSFixedString(const char* text);
    ~BSFixedString();

    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* GetData() const { return data; }

private:
    const char* data;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int seed);
}

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    void* Allocate(size_t size, unsigned int alignment, bool aligned);

    static MemoryManager* GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

protected:
    static void UpdateInitState(char* buffer, unsigned int* state);
};

class PipboyValue {
public:
    virtual ~PipboyValue();

private:
    unsigned int uiId;
    bool isDirtyToGame;
    bool isDirtyToCompanion;
    PipboyValue* parentValue;
};

template <class T>
class BSTArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase elements;
};

class PipboyArray : public PipboyValue {
public:
    explicit PipboyArray(PipboyValue* parent);

    static void* operator new(size_t size)
    {
        return MemoryManager::GetSingleton()->Allocate(size, 0, false);
    }

private:
    struct AddedIdEntry {
        uint32_t id;
        AddedIdEntry* next;
    };

    struct AddedIdSet {
        uint32_t flags;
        uint32_t capacity;
        uint32_t freeEntries;
        uint32_t freeIndex;
        const AddedIdEntry* endOfChain;
        uint64_t allocatorState;
        AddedIdEntry* entries;
    };

    BSTArray<PipboyValue*> children;
    unsigned char arrayState[8];
    AddedIdSet addedIds;
    BSTArray<uint32_t> removedIds;
    bool orderChanged;
};

class PipboyMemberMap {
    struct MemberEntry {
        BSFixedString name;
        PipboyValue* value;
        MemberEntry* next;
    };

    MemberEntry* FindMember(const BSFixedString& name)
    {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<uintptr_t>(name.GetData()), 0);
        MemberEntry* match = nullptr;
        if (entries) {
            MemberEntry* entry = &entries[crc & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->name == name) {
                        match = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != endOfChain);
            }
        }
        return match;
    }

public:
    template <class T>
    bool GetAt(const BSFixedString& name, T*& value)
    {
        if (MemberEntry* entry = FindMember(name)) {
            value = static_cast<T*>(entry->value);
            return true;
        }
        return false;
    }

private:
    unsigned int flags;
    unsigned int capacity;
    unsigned int freeEntries;
    unsigned int freeIndex;
    MemberEntry* endOfChain;
    uint64_t allocatorState;
    MemberEntry* entries;
};

class PipboyObject : public PipboyValue {
    friend class PipboyInventoryData;

    void AddMember(const BSFixedString& name, PipboyValue* value);

public:
    template <class T>
    T* GetMember(const BSFixedString& name)
    {
        T* value = nullptr;
        memberMap.GetAt(name, value);
        return value;
    }

private:
    unsigned char memberState[8];
    PipboyMemberMap memberMap;
};

class PipboyInventoryData {
    PipboyArray* RetrievePipboyArrayFromItem(const BGSInventoryItem* item);

    unsigned char dataGroupState[0xe8];
    PipboyObject* inventory;
};

// src: PC_PDB_2019 0x140c10240
PipboyArray* PipboyInventoryData::RetrievePipboyArrayFromItem(const BGSInventoryItem* item)
{
    char formTypeText[10];
    FormatTextBuffer(formTypeText, sizeof(formTypeText), "%d", item->object->GetFormType());
    const BSFixedString name(formTypeText);
    PipboyArray* array = inventory->GetMember<PipboyArray>(name);
    if (array == nullptr) {
        PipboyObject* parent = inventory;
        array = new PipboyArray(parent);
        parent->AddMember(name, array);
    }
    return array;
}
}   // namespace ns_PipboyInventoryData_RetrievePipboyArrayFromItem

// @f4 0x140c11300
namespace ns_PipboyInventoryData_RemoveItem {
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESFileArray;

class TESForm : public BaseFormComponent {
public:
    uint32_t GetFormID() const { return formID; }
    uint8_t GetFormType() const { return formType; }

private:
    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class TESBoundObject : public TESForm {};

class BGSInventoryItem {
public:
    TESBoundObject* object;
};

int FormatTextBuffer(char* buffer, size_t capacity, const char* format, ...);

class BSFixedString {
public:
    explicit BSFixedString(const char* text);
    ~BSFixedString();

    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* GetData() const { return data; }

private:
    const char* data;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int seed);
}

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    void Deallocate(void* block, bool aligned);

    static MemoryManager* GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

protected:
    static void UpdateInitState(char* buffer, unsigned int* state);
};

struct TableId;
void TableId_Lookup(TableId*);

struct TableId {
    ~TableId() { TableId_Lookup(this); }

    uint32_t index;
    uint32_t generation;
};

namespace InventoryInterface {
class Handle {
    TableId id;
};
}

class BSBinarySerializer;
namespace Json {
class Value;
}

class PipboyValue {
public:
    virtual ~PipboyValue();
    virtual void ClearDirtyToGame();
    virtual void Serialize(Json::Value&) const;
    virtual void SerializeChanges(BSBinarySerializer&, bool);
    virtual uint8_t GetType() const;

private:
    unsigned int uiId;
    bool isDirtyToGame;
    bool isDirtyToCompanion;
    PipboyValue* parentValue;
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue {
public:
    T GetValue() const { return value; }

    void SetValue(const T& newValue)
    {
        if (value != newValue) {
            value = newValue;
            OnValueChanged();
        }
    }

protected:
    virtual void OnValueChanged();

private:
    T value;
};

class PipboyArray : public PipboyValue {
public:
    unsigned int GetSize() const;
    void RemoveElement(unsigned int index);

    PipboyValue* operator[](unsigned int index) const { return static_cast<PipboyValue**>(elements.data)[index]; }

private:
    BSTArrayHeapAllocator elements;
    BSTArrayBase elementCount;
};

template <class Key>
struct BSTScatterTableHash;

template <>
struct BSTScatterTableHash<int> {
    static void Generate(unsigned int& crc, int key) { BSCRC32::GenerateCRC(crc, static_cast<unsigned int>(key), 0); }
};

template <>
struct BSTScatterTableHash<BSFixedString> {
    static void Generate(unsigned int& crc, const BSFixedString& key)
    {
        BSCRC32::GenerateCRC(crc, reinterpret_cast<uintptr_t>(key.GetData()), 0);
    }
};

template <class Key, class Value>
class BSTScatterTable {
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    const Entry* Find(const Entry* buckets, unsigned int crc, const Key& key) const
    {
        const Entry* match = nullptr;
        if (buckets) {
            const Entry* entry = &buckets[crc & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        match = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return match;
    }

public:
    template <class T>
    bool GetAt(const Key& key, T*& value) const
    {
        unsigned int crc;
        BSTScatterTableHash<Key>::Generate(crc, key);
        return GetAt(key, crc, value);
    }

    template <class T>
    bool GetAt(const Key& key, unsigned int crc, T*& value) const
    {
        const Entry* entry = Find(entries, crc, key);
        const bool found = entry != nullptr;
        if (found)
            value = static_cast<T*>(entry->value);
        return found;
    }

    void RemoveAt(unsigned int crc, const Key& key)
    {
        if (!entries)
            return;

        Entry* entry = entries + ((capacity - 1) & static_cast<uint64_t>(crc));
        if (!entry->next)
            return;

        Entry* previous = nullptr;
        do {
            if (entry->key == key) {
                Entry* next = entry->next;
                if (next == sentinel) {
                    if (previous)
                        previous->next = sentinel;
                    entry->next = nullptr;
                } else {
                    entry->next = nullptr;
                    memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
                    next->next = nullptr;
                }
                ++freeCount;
                return;
            }
            previous = entry;
            entry = entry->next;
        } while (entry != sentinel);
    }

private:
    unsigned int flags;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    Entry* sentinel;
    uint64_t allocatorState;
    Entry* entries;
};

class PipboyObject : public PipboyValue {
public:
    template <class T>
    T* GetMember(const BSFixedString& name)
    {
        T* value = nullptr;
        members.GetAt(name, value);
        return value;
    }

private:
    unsigned char memberState[8];
    BSTScatterTable<BSFixedString, PipboyValue*> members;
};

class BSTListHeapAllocator {};

template <class T, class Allocator>
class BSTList {
    struct Node {
        Node* next;
        Node* prev;
        T value;
    };

public:
    class Iterator {
    public:
        explicit Iterator(Node* node) : node(node) {}
        ~Iterator() {}

        bool operator!=(const Iterator& other) const { return node != other.node; }
        const T& operator*() const { return node->value; }
        Iterator& operator++()
        {
            node = node->next;
            return *this;
        }

    private:
        Node* node;
    };

    Iterator begin() const { return Iterator(sentinel ? sentinel->next : nullptr); }
    Iterator end() const { return Iterator(sentinel); }

    unsigned int GetSize() const
    {
        unsigned int size = 0;
        if (sentinel) {
            for (Node* node = sentinel->next; node != sentinel; node = node->next)
                ++size;
        }
        return size;
    }

    void Clear();

    ~BSTList()
    {
        Clear();
        if (Node* head = sentinel) {
            MemoryManager::GetSingleton()->Deallocate(head, false);
            sentinel = nullptr;
        }
    }

private:
    Node* sentinel;
};

extern const BSFixedString formIdKey_PipboyInventoryData_FormIDKeySC;
extern const BSFixedString hasStimpakKey_PipboyInventoryData_StimpakIDIsValidKeySC;
extern const BSFixedString hasRadAwayKey_PipboyInventoryData_RadawayIDIsValidKeySC;
extern TESBoundObject* stimpak_StimpakObject_pForm;
extern TESBoundObject* radAway_RadAwayObject_pForm;

class PipboyInventoryData {
    struct StackEntry {
        PipboyObject* object;
        InventoryInterface::Handle handle;

        static void operator delete(void* storage)
        {
            MemoryManager::GetSingleton()->Deallocate(storage, false);
        }
    };

    struct ItemEntry {
        BSTList<StackEntry*, BSTListHeapAllocator> stacks;

        static void operator delete(void* storage)
        {
            MemoryManager::GetSingleton()->Deallocate(storage, false);
        }
    };

    void RemoveItem(const BGSInventoryItem* item);
    void RemoveComponents(const BGSInventoryItem* item);
    void RemoveObjectFromSortData(PipboyObject* object);
    void IncrementVersion();

    unsigned char dataGroupState[0xe8];
    PipboyObject* inventory;
    uint64_t inventoryState;
    BSTScatterTable<int, ItemEntry*> itemEntries;
};

// src: PC_PDB_2019 0x140c11300
void PipboyInventoryData::RemoveItem(const BGSInventoryItem* item)
{
    const int formId = item->object->GetFormID();
    ItemEntry* entry = nullptr;
    if (!itemEntries.GetAt(formId, entry))
        return;

    for (auto stack = entry->stacks.begin(); stack != entry->stacks.end() && entry->stacks.GetSize(); ++stack) {
        if (*stack) {
            RemoveObjectFromSortData((*stack)->object);
            delete *stack;
        }
        RemoveComponents(item);
    }
    {
        unsigned int crc;
        BSTScatterTableHash<int>::Generate(crc, formId);
        itemEntries.RemoveAt(crc, formId);
    }
    delete entry;

    char formTypeText[10];
    FormatTextBuffer(formTypeText, sizeof(formTypeText), "%d", item->object->GetFormType());
    const BSFixedString name(formTypeText);
    PipboyArray* array = inventory->GetMember<PipboyArray>(name);
    if (array) {
        for (unsigned int index = 0; index < array->GetSize(); ++index) {
            PipboyObject* object = static_cast<PipboyObject*>((*array)[index]);
            if (object->GetMember<PipboyPrimitiveValue<unsigned int>>(formIdKey_PipboyInventoryData_FormIDKeySC)->GetValue() ==
                static_cast<unsigned int>(formId))
                array->RemoveElement(index);
        }
    }

    if (item->object->GetFormID() == stimpak_StimpakObject_pForm->GetFormID())
        inventory->GetMember<PipboyPrimitiveValue<bool>>(hasStimpakKey_PipboyInventoryData_StimpakIDIsValidKeySC)->SetValue(false);
    if (item->object->GetFormID() == radAway_RadAwayObject_pForm->GetFormID())
        inventory->GetMember<PipboyPrimitiveValue<bool>>(hasRadAwayKey_PipboyInventoryData_RadawayIDIsValidKeySC)->SetValue(false);
    IncrementVersion();
}
}   // namespace ns_PipboyInventoryData_RemoveItem

// @f4 0x140c11df0
namespace ns_PipboyInventoryData_ClearAllItemsOnSection {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

int FormatTextBuffer(char* apBuffer, unsigned __int64 auiSize, const char* apFormat, ...);

class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();

    void* pData;
};

extern "C" const char string_15[];

class PipboyValue
{
public:
};

class PipboyArray : public PipboyValue
{
public:
    void Clear();
};

struct PipboyMemberMap
{
    struct Entry
    {
        BSFixedString Key;
        PipboyValue* pValue;
        Entry* pNext;
    };

    Entry* Find(const BSFixedString& arName, unsigned int auiHash) const
    {
        Entry* pResult = 0;
        if (pEntries) {
            Entry* pEntry = &pEntries[auiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->Key.pData == arName.pData) {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pResult;
    }

    void GetAt(const BSFixedString& arName, PipboyValue*& arpValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)arName.pData, 0);
        Entry* pEntry = Find(arName, uiHash);
        if (pEntry) {
            arpValue = pEntry->pValue;
        }
    }

    char pad00[0x0c];
    unsigned int uiCapacity;   // +0x0c
    char pad10[0x8];
    Entry* pSentinel;          // +0x18
    char pad20[0x8];
    Entry* pEntries;           // +0x28
};

class PipboyObject : public PipboyValue
{
public:
    void GetMember(const BSFixedString& arName, PipboyValue*& arpValue) const
    {
        Members.GetAt(arName, arpValue);
    }

    char pad00[0x18];
    PipboyMemberMap Members;   // +0x18
};

enum ENUM_FORM_ID
{
};

class PipboyInventoryData
{
private:
    void ClearAllItemsOnSection(ENUM_FORM_ID aiItemtypeID);

    char pad00[0xe8];
    PipboyObject* pSections;   // +E8
};

// src: PC_PDB_2019 0x140c11df0
void PipboyInventoryData::ClearAllItemsOnSection(ENUM_FORM_ID aiItemtypeID)
{
    char acBuffer[10];
    FormatTextBuffer(acBuffer, 10, string_15, aiItemtypeID);
    BSFixedString kName(acBuffer);
    PipboyValue* pValue = 0;
    pSections->GetMember(kName, pValue);
    if (pValue)
        static_cast<PipboyArray*>(pValue)->Clear();
}
}   // namespace ns_PipboyInventoryData_ClearAllItemsOnSection

// @f4 0x140c11fb0
namespace ns_lambda_fd9100b3_operator_call {
// A reference-counted object released through a virtual call.
struct RefCounted {
    virtual void DeleteThis(uint32_t flags);

    long refCount;
};

// A 16-byte local built from the actor; it holds a counted reference.
struct ActorRef {
    ~ActorRef()
    {
        RefCounted* object = ref;
        if (object && _InterlockedDecrement(&object->refCount) == 0) {
            object->DeleteThis(1);
        }
    }

    uint64_t unk00;
    RefCounted* ref;
};

struct Manager {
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
    void* unkA8;
};

struct Actor {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

// One entry of the value table: a key and the amount accumulated for it.
struct KeyedValue {
    uint32_t key;
    float value;
};

struct KeyedValueTable {
    uint64_t unk00;
    BSTArrayHeapAllocator items;
    BSTArrayBase count;
};

// The values the callback captures.
struct AccumulateCaptures {
    uint64_t* source;
    float* scale;
    float* bonus;
    KeyedValueTable* table;
};

extern void* pPlayer_2;
extern float real_3f800000;

void BGSObjectInstance_ctor_TESForm_TBO_InstanceData(ActorRef* out, Actor* actor, int flags);
bool BGSEntryPoint_HandleEntryPoint(int id, void* form, uint64_t* source, ActorRef* target, void* extra, float* value);
Manager* BSTSingletonImplicit_ActorValue_QInstance();
uint32_t InventoryUserUIUtils_GetDamageTypePosition_BGSDamageType(Actor* actor);

int lambda_fd9100b3_operator_call(AccumulateCaptures* captures, Actor* actor, int amount)
{
    ActorRef target;
    BGSObjectInstance_ctor_TESForm_TBO_InstanceData(&target, actor, 0);

    float modifier = real_3f800000;
    BGSEntryPoint_HandleEntryPoint(0x5d, pPlayer_2, captures->source, &target, 0, &modifier);

    float value = (float)amount * *captures->scale * modifier;
    void* location = actor->unk20;
    if (location == BSTSingletonImplicit_ActorValue_QInstance()->unkA8) {
        value += *captures->bonus;
    }

    uint32_t key = InventoryUserUIUtils_GetDamageTypePosition_BGSDamageType(actor);
    KeyedValueTable* table = captures->table;
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < table->count.size && index == 0xFFFFFFFF; ++i) {
        if (key == static_cast<KeyedValue*>(table->items.data)[i].key) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        static_cast<KeyedValue*>(table->items.data)[index].value += value;
    }
    return 1;
}
}   // namespace ns_lambda_fd9100b3_operator_call

// @f4 0x140c120f0
namespace ns_lambda_ecc0a0cc_operator_call {
namespace BSContainer
{
    enum ForEachResult
    {
        kAbort = 0,
        kContinue = 1
    };
}

class EffectItem;

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    volatile long uiRefCount;
};

template <class T>
class BSTSmartPointer
{
public:
    T* pObject;

    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        T* pObj = pObject;
        if (pObj && _InterlockedDecrement(&pObj->uiRefCount) == 0)
        {
            delete pObj;
        }
    }
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

template <class T>
class EffectArrayIterator
{
public:
    EffectArrayIterator(T* apPtr) : pCurrent(apPtr) {}
    T& operator*() const { return *pCurrent; }
    EffectArrayIterator& operator++() { ++pCurrent; return *this; }
    bool operator!=(EffectArrayIterator aOther) const { return pCurrent != aOther.pCurrent; }

private:
    T* pCurrent;
};

template <class T, class Allocator>
class EffectArray : public Allocator, public BSTArrayBase
{
public:
    EffectArrayIterator<T> begin() const
    {
        if (!size)
            return 0;
        return static_cast<T*>(data);
    }

    EffectArrayIterator<T> end() const
    {
        return size ? static_cast<T*>(data) + size : 0;
    }

    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor& arFunctor) const
    {
        for (const auto& rItem : *this)
        {
            if (arFunctor(rItem) != BSContainer::kContinue)
                return BSContainer::kAbort;
        }
        return BSContainer::kContinue;
    }
};

class EnchantmentItem : public TESForm
{
public:
    uint64_t uiMagicItemData[15];
    EffectArray<EffectItem*, BSTArrayHeapAllocator> EffectList;
};

struct EffectItemVisitor
{
    BGSObjectInstance& rEnchantment;
    BGSObjectInstance& rUnknownTarget;
    void* pCollector;

    EffectItemVisitor(BGSObjectInstance& arEnch, BGSObjectInstance& arUnknownTarget, void* apCollector)
        : rEnchantment(arEnch), rUnknownTarget(arUnknownTarget), pCollector(apCollector)
    {
    }

    BSContainer::ForEachResult lambda_e2ac6d63_operator_call(EffectItem* apEffect) const;

    BSContainer::ForEachResult operator()(EffectItem* apEffect) const
    {
        return lambda_e2ac6d63_operator_call(apEffect);
    }
};

struct EnchantmentVisitor
{
    void* pCollector;

    BSContainer::ForEachResult operator()(EnchantmentItem* apEnch) const;
};

// src: PC_PDB_2019 0x140c120f0
BSContainer::ForEachResult EnchantmentVisitor::operator()(EnchantmentItem* apEnch) const
{
    BGSObjectInstance enchantment(apEnch, 0);
    BGSObjectInstance unknownTarget(0, 0);
    if (apEnch)
    {
        EffectItemVisitor kVisitor(enchantment, unknownTarget, pCollector);
        apEnch->EffectList.ForEach(kVisitor);
    }
    return BSContainer::kContinue;
}
}   // namespace ns_lambda_ecc0a0cc_operator_call

// @f4 0x140c12560
namespace ns_lambda_7659d2c7_operator_call {
struct BSFixedString {
  const char *data;
};
struct BSFixedStringCS {
  const char *data;
  BSFixedStringCS *BSFixedStringCS_ctor_char(const char *);
  void BSFixedStringCS_dtor();
  ~BSFixedStringCS() { BSFixedStringCS_dtor(); }
};
class PipboyValue {
public:
  PipboyValue(unsigned __int64 parent);
  virtual ~PipboyValue();
  virtual void CleanDirtyToGame();
  virtual void Serialize(void *);
  virtual void SerializeChanges(void *, bool);
  virtual unsigned char GetType();
  virtual void ValueChanged();
  unsigned id;
  bool dirtyGame, dirtyCompanion;
  PipboyValue *parent;
};
template <class T> struct PipboyPrimitiveValue : PipboyValue {
  __forceinline PipboyPrimitiveValue(PipboyValue *owner, T initial)
      : PipboyValue((unsigned __int64)owner), value(initial) {}
  T value;
};
struct PipboyObject : PipboyValue {};
class PipboyArray : public PipboyValue {
public:
  PipboyArray(PipboyValue *owner);
};
struct TESFullName {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual const char *GetFullName() const;
};
struct BGSComponent {
  char formState[0x14];
  unsigned formID;
  char pad[0x68 - 0x18];
  TESFullName fullName;
};
struct BGSInventoryItem {};
struct FavoritesManager {};
struct MemoryManager {
  void *Allocate(unsigned __int64 size, unsigned alignment, bool aligned);
};

extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned &aiCRC, unsigned __int64 auiData,
                          unsigned aInitialValue);
extern PipboyArray *PipboyObject_GetMember_PipboyArray_PipboyPerksMenu(PipboyObject *self,
                                  const BSFixedString &arName);
extern PipboyObject &PipboyArray_CreateElement_PipboyObject(PipboyArray *self);
extern void *PipboyObject_CreateMember_BSFixedStringCS(PipboyObject *self, const BSFixedString &arName,
                           const BSFixedStringCS &aValue);
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned *apuiInitFence);
extern void *PipboyObject_GetMember_PipboyPrimitiveValue_unsigned_int_PipboyInventoryData(PipboyObject *self, const BSFixedString &arName);
extern void PipboyObject_AddMember(PipboyObject *self, const BSFixedString &arName,
                          PipboyValue *apMember);
extern bool FavoritesManager_IsComponentFavorite(const FavoritesManager *self,
                          const BGSComponent *apComponent);
extern char const *BGSInventoryItem_GetDisplayFullName_u_int(const BGSInventoryItem *self,
                                 unsigned auiStackID);

struct Entry {
  const void *key;
  PipboyObject *value;
  Entry *next;
};
struct NoOpPreviousValueFunctor {};
struct Kernel;
extern bool BSTScatterTableKernel_SetAt_PipboyInventoryData_2(Kernel *self, Entry *apTable, unsigned auiHashValue,
                          const BGSComponent *const &aKey,
                          PipboyObject *const &aValue,
                          NoOpPreviousValueFunctor &arPreviousValueHandler);
extern void BSTScatterTableBase_Rehash_PipboyInventoryData_2(Kernel *self);
struct Kernel {
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  __forceinline Entry *Find(const BGSComponent *key) {
    unsigned hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(hash, (unsigned __int64)key, 0);
    Entry *match = 0;
    if (entries) {
      Entry *e = &entries[hash & (capacity - 1)];
      if (e && e->next) {
        do {
          if (e->key == key) {
            match = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    return match;
  }
  __forceinline void SetAt(const BGSComponent *hashKey, const BGSComponent *const &key, PipboyObject *const &value) {
    unsigned hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(hash, (unsigned __int64)hashKey, 0);
    unsigned hashValue = hash;
    NoOpPreviousValueFunctor handler;
    while (!BSTScatterTableKernel_SetAt_PipboyInventoryData_2(this, entries, hashValue, key, value, handler))
      BSTScatterTableBase_Rehash_PipboyInventoryData_2(this);
  }
};

struct MemberEntry {
  const char *key;
  PipboyValue *value;
  MemberEntry *next;
};
struct MemberMap {
  void *tableState;
  unsigned metadata, capacity, freeCount, freeIndex;
  MemberEntry *sentinel;
  void *allocator;
  MemberEntry *entries;
  __forceinline MemberEntry *Find(const BSFixedString &key) {
    unsigned hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(hash, (unsigned __int64)key.data, 0);
    MemberEntry *match = 0;
    if (entries) {
      MemberEntry *e = &entries[hash & (capacity - 1)];
      if (e && e->next) {
        do {
          if (e->key == key.data) {
            match = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    return match;
  }
  __forceinline PipboyValue *Get(const BSFixedString &key) {
    PipboyValue *value = 0;
    MemberEntry *e = Find(key);
    bool hit = e != 0;
    if (hit)
      value = e->value;
    return value;
  }
};
struct PipboyObjectBody : PipboyObject {
  MemberMap members;
};

struct PipboyInventoryData {
  char pad0[0xe8];
  PipboyObject *root;
  char pad1[0x128 - 0xf0];
  Kernel components;
};

extern BSFixedString PipboyInventoryData_InventoryComponentsKeySC, PipboyInventoryData_TextKeySC, PipboyInventoryData_CountKeySC,
    PipboyInventoryData_ComponentFormIDKeySC, PipboyInventoryData_TaggedForSearchKeySC, PipboyInventoryData_ComponentOwnersKeySC;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern FavoritesManager *BSTSingletonSDMBase_pinstanceS_121;

static inline void *AllocateValue(unsigned __int64 size) {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState((char *)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
}

struct lambda_7659d2c78939f22cee978fc47b83666e {
  PipboyInventoryData *self;
  const unsigned *count;
  const BGSInventoryItem *const *item;
  int operator()(const BGSComponent *apForm, unsigned aCount) const;
};

// src: PC_PDB_2019 0x140c12560
int lambda_7659d2c78939f22cee978fc47b83666e::operator()(
    const BGSComponent *apForm, unsigned aCount) const {
  const BGSComponent *key = apForm;
  Entry *pcomponentEntry = self->components.Find(apForm);
  PipboyObject *pcomponent = pcomponentEntry ? pcomponentEntry->value : 0;
  if (pcomponent) {
    PipboyPrimitiveValue<unsigned> *countValue =
        (PipboyPrimitiveValue<unsigned> *)PipboyObject_GetMember_PipboyPrimitiveValue_unsigned_int_PipboyInventoryData(pcomponent,
                                                         PipboyInventoryData_CountKeySC);
    unsigned total = *count * aCount + countValue->value;
    if (countValue->value != total) {
      countValue->value = total;
      countValue->ValueChanged();
    }
  } else {
    PipboyArray *array = PipboyObject_GetMember_PipboyArray_PipboyPerksMenu(self->root, PipboyInventoryData_InventoryComponentsKeySC);
    PipboyObject &created = PipboyArray_CreateElement_PipboyObject(array);
    pcomponent = &created;
    PipboyObject *stored = pcomponent;
    {
      BSFixedStringCS name;
      PipboyObject_CreateMember_BSFixedStringCS(pcomponent, PipboyInventoryData_TextKeySC,
                    *name.BSFixedStringCS_ctor_char(apForm->fullName.GetFullName()));
    }
    {
      unsigned formID = apForm->formID;
      void *mem = AllocateValue(0x20);
      PipboyValue *v =
          mem ? new (mem) PipboyPrimitiveValue<unsigned>(pcomponent, formID)
              : 0;
      PipboyObject_AddMember(pcomponent, PipboyInventoryData_ComponentFormIDKeySC, v);
    }
    {
      unsigned total = *count * aCount;
      void *mem = AllocateValue(0x20);
      PipboyValue *v =
          mem ? new (mem) PipboyPrimitiveValue<unsigned>(pcomponent, total)
              : 0;
      PipboyObject_AddMember(pcomponent, PipboyInventoryData_CountKeySC, v);
    }
    {
      bool favorite = FavoritesManager_IsComponentFavorite(BSTSingletonSDMBase_pinstanceS_121, apForm);
      void *mem = AllocateValue(0x20);
      PipboyValue *v =
          mem ? new (mem) PipboyPrimitiveValue<bool>(pcomponent, favorite)
              : 0;
      PipboyObject_AddMember(pcomponent, PipboyInventoryData_TaggedForSearchKeySC, v);
    }
    {
      void *mem = AllocateValue(0x80);
      PipboyValue *v = mem ? new (mem) PipboyArray(pcomponent) : 0;
      PipboyObject_AddMember(pcomponent, PipboyInventoryData_ComponentOwnersKeySC, v);
    }
    self->components.SetAt(apForm, key, stored);
  }
  PipboyObjectBody *body = static_cast<PipboyObjectBody *>(pcomponent);
  PipboyArray *components =
      (PipboyArray *)body->members.Get(PipboyInventoryData_ComponentOwnersKeySC);
  PipboyObject &entry = PipboyArray_CreateElement_PipboyObject(components);
  {
    BSFixedStringCS label;
    PipboyObject_CreateMember_BSFixedStringCS(&entry, PipboyInventoryData_TextKeySC,
                  *label.BSFixedStringCS_ctor_char(BGSInventoryItem_GetDisplayFullName_u_int(*item, 0)));
  }
  return 1;
}
}   // namespace ns_lambda_7659d2c7_operator_call

// @f4 0x140c129f0
namespace ns_lambda_4ac3eecd_operator_call {
struct PipboyValue;
struct ValueMethods {
  void (*base[5])();
  void (*Changed)(PipboyValue *);
};
struct PipboyValue {
  ValueMethods *methods;
  char valueState[16];
};
struct PipboyUInt : PipboyValue {
  unsigned value;
  void Set(unsigned next) {
    if (value != next) {
      value = next;
      methods->Changed(this);
    }
  }
};
struct BSFixedStringCS {
  const char *data;
  void BSFixedStringCS_ctor_BSFixedString(const BSFixedStringCS &);
  BSFixedStringCS *BSFixedStringCS_ctor_char(const char *);
  void BSFixedStringCS_dtor();
  ~BSFixedStringCS() { BSFixedStringCS_dtor(); }
};
struct PipboyString : PipboyValue {
  BSFixedStringCS value;
};
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned &aiCRC, unsigned __int64 auiData,
                          unsigned aInitialValue);
struct BSFixedString {
  const char *data;
};
struct MemberMapStorage {
  struct Entry {
    BSFixedString key;
    PipboyValue *value;
    Entry *next;
  };
  void *tableState;
  unsigned metadata, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  __forceinline Entry *Find(const BSFixedString &key) const {
    unsigned hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(hash, (unsigned __int64)key.data, 0);
    Entry *match = 0;
    if (entries) {
      Entry *e = entries + ((capacity - 1) & hash);
      if (e && e->next) {
        do {
          if (e->key.data == key.data) {
            match = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    return match;
  }
  __forceinline bool GetAt(const BSFixedString &key,
                           PipboyValue *&output) const {
    Entry *e = Find(key);
    bool hit = e != 0;
    if (hit)
      output = e->value;
    return hit;
  }
};
struct PipboyObject : PipboyValue {
  MemberMapStorage MemberMap;
  template <class T> __forceinline T *Get(const BSFixedString &key) const {
    PipboyValue *value = 0;
    MemberMap.GetAt(key, value);
    return static_cast<T *>(value);
  }
};
struct PipboyArray : PipboyValue {
  PipboyValue **data;
};
extern void *PipboyObject_GetMember_PipboyPrimitiveValue_unsigned_int_PipboyInventoryData(PipboyObject *self, const BSFixedString &arName);
extern PipboyArray *PipboyObject_GetMember_PipboyArray_PipboyPerksMenu(PipboyObject *self,
                                  const BSFixedString &arName);
extern unsigned PipboyArray_GetSize(const PipboyArray *self);
extern void PipboyArray_RemoveElement(PipboyArray *self, unsigned aiIndex);
struct BGSInventoryItem;
extern char const *BGSInventoryItem_GetDisplayFullName_u_int(const BGSInventoryItem *self,
                                 unsigned auiStackID);
extern "C" __declspec(dllimport) int memcpy_s(void *, unsigned __int64, const void *, unsigned __int64);

struct Entry {
  const void *key;
  PipboyObject *value;
  Entry *next;
};
struct Kernel {
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  __forceinline Entry *Find(const void *key) {
    unsigned hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(hash, (unsigned __int64)key, 0);
    Entry *match = 0;
    if (entries) {
      Entry *e = &entries[hash & (capacity - 1)];
      if (e && e->next) {
        do {
          if (e->key == key) {
            match = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    return match;
  }
  __forceinline void Remove(const void *key) {
    unsigned hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(hash, (unsigned __int64)key, 0);
    if (entries) {
      Entry *e = &entries[hash & (capacity - 1)];
      if (e->next) {
        Entry *prev = 0;
        do {
          if (e->key == key) {
            Entry *next = e->next;
            if (next == sentinel) {
              if (prev)
                prev->next = sentinel;
              e->next = 0;
            } else {
              e->next = 0;
              memcpy_s(e, 0x18, next, 0x18);
              next->next = 0;
            }
            ++freeCount;
            break;
          }
          prev = e;
          e = e->next;
        } while (e != sentinel);
      }
    }
  }
};
struct PipboyInventoryData {
  char pad0[0xe8];
  PipboyObject *root;
  char pad1[0x128 - 0xf0];
  Kernel components;
};

extern BSFixedString PipboyInventoryData_InventoryComponentsKeySC, PipboyInventoryData_TextKeySC, PipboyInventoryData_CountKeySC,
    PipboyInventoryData_ComponentOwnersKeySC;

struct lambda_4ac3eecd5200524db0fa507f046e3eae {
  PipboyInventoryData *self;
  const unsigned *count;
  const BGSInventoryItem *const *item;
  int operator()(const void *apForm, unsigned aCount) const;
};

// src: PC_PDB_2019 0x140c129f0
int lambda_4ac3eecd5200524db0fa507f046e3eae::operator()(const void *apForm,
                                                        unsigned aCount) const {
  const void *key = apForm;
  Entry *entry = self->components.Find(key);
  PipboyObject *pcomponent = entry ? entry->value : 0;
  if (pcomponent) {
    PipboyUInt *countValue =
        (PipboyUInt *)PipboyObject_GetMember_PipboyPrimitiveValue_unsigned_int_PipboyInventoryData(pcomponent, PipboyInventoryData_CountKeySC);
    countValue->Set(countValue->value - *count * aCount);
    PipboyArray *components = PipboyObject_GetMember_PipboyArray_PipboyPerksMenu(pcomponent, PipboyInventoryData_ComponentOwnersKeySC);
    bool removed = false;
    for (unsigned i = 0; !removed && i < PipboyArray_GetSize(components); ++i) {
      PipboyObject *component = static_cast<PipboyObject *>(components->data[i]);
      bool same;
      {
        BSFixedStringCS name;
        name.BSFixedStringCS_ctor_BSFixedString(component->Get<PipboyString>(PipboyInventoryData_TextKeySC)->value);
        BSFixedStringCS label;
        same = label.BSFixedStringCS_ctor_char(BGSInventoryItem_GetDisplayFullName_u_int(*item, 0))->data == name.data;
      }
      if (same) {
        PipboyArray_RemoveElement(components, i);
        removed = true;
      }
    }
    if (PipboyArray_GetSize(components) == 0) {
      PipboyArray *array = self->root->Get<PipboyArray>(PipboyInventoryData_InventoryComponentsKeySC);
      bool done = false;
      for (unsigned i = 0; !done && i < PipboyArray_GetSize(array); ++i) {
        if (pcomponent == array->data[i]) {
          PipboyArray_RemoveElement(array, i);
          done = true;
        }
      }
      self->components.Remove(key);
    }
  }
  return 1;
}
}   // namespace ns_lambda_4ac3eecd_operator_call

// @f4 0x140c12e60
namespace ns_GetItemCardEntry {
// Pipboy value layouts as in the submitted siblings 0x140c142f0 and 0x140c129f0 (PipboyInventoryData.obj).
class BSFixedStringCS {
public:
    BSFixedStringCS(const BSFixedStringCS& arString);   // out of line in the listing
    BSFixedStringCS(BSFixedStringCS&& arString);        // out of line in the listing
    ~BSFixedStringCS();                                 // out of line in the listing
    bool operator==(const BSFixedStringCS& arString) const { return data == arString.data; }
    const char* data;
};
struct BSFixedString {
    const char* data;
    bool operator==(const BSFixedString& rhs) const { return data == rhs.data; }
};
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned& aiCRC, unsigned __int64 auiData, unsigned aInitialValue);   // BSCRC32::GenerateCRC

struct PipboyValue {
    void* methods;
    char valueState[16];
};
template <class T> struct PipboyPrimitiveValue : PipboyValue {
    T Value;   // 0x18
    operator T() const { return Value; }
};
struct MemberMapStorage {
    struct Entry {
        BSFixedString key;
        PipboyValue* value;
        Entry* next;
    };
    void* tableState;
    unsigned metadata, capacity, freeCount, freeIndex;
    Entry* sentinel;
    void* allocator;
    Entry* entries;
    Entry* Find(const BSFixedString& key) const {
        unsigned hash;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(hash, (unsigned __int64)key.data, 0);
        Entry* match = 0;
        if (entries) {
            Entry* e = entries + ((capacity - 1) & hash);
            if (e && e->next) {
                do {
                    if (e->key == key) {
                        match = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return match;
    }
    bool GetAt(const BSFixedString& key, PipboyValue*& output) const {
        Entry* e = Find(key);
        bool hit = e != 0;
        if (hit)
            output = e->value;
        return hit;
    }
};
struct PipboyObject : PipboyValue {
    MemberMapStorage MemberMap;   // 0x18
    template <class T> T* GetMember(const BSFixedString& arName) const {
        PipboyValue* value = 0;
        MemberMap.GetAt(arName, value);
        return static_cast<T*>(value);
    }
};
struct PipboyArray : PipboyValue {
    PipboyValue** data;   // 0x18
};
// PipboyObject::GetMember<PipboyArray> and PipboyArray::GetSize, called out of line in the listing
extern PipboyArray* PipboyObject_GetMember_PipboyArray_PipboyPerksMenu(PipboyObject* self, const BSFixedString& arName);
extern unsigned PipboyArray_GetSize(const PipboyArray* self);

extern BSFixedString PipboyInventoryData_ItemCardInfoKeySC, PipboyInventoryData_TextKeySC;

// src: PC_PDB_2019 0x140c12e60 (`anonymous namespace'::GetItemCardEntry; an unreferenced anonymous-namespace function
// is discarded by the compiler, so it is written under its address name)
PipboyObject* GetItemCardEntry_PipboyObject_BSFixedStringCS(PipboyObject* apItemObj, const BSFixedStringCS& aValueID)
{
    PipboyObject* pResult = 0;
    if (apItemObj) {
        PipboyArray* pList = PipboyObject_GetMember_PipboyArray_PipboyPerksMenu(apItemObj, PipboyInventoryData_ItemCardInfoKeySC);
        for (unsigned i = 0; !pResult && i < PipboyArray_GetSize(pList); ++i) {
            PipboyObject* pEntry = static_cast<PipboyObject*>(pList->data[i]);
            PipboyPrimitiveValue<BSFixedStringCS>* pValueID;
            if (pEntry && (pValueID = pEntry->GetMember<PipboyPrimitiveValue<BSFixedStringCS> >(PipboyInventoryData_TextKeySC)) != 0 &&
                BSFixedStringCS(*pValueID) == aValueID)
                pResult = pEntry;
        }
    }
    return pResult;
}
}   // namespace ns_GetItemCardEntry

// @f4 0x140c13930
namespace ns_lambda_9f7090dd_operator_call {
namespace BSContainer { enum ForEachResult { kStop, kContinue }; }

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    BSTArrayIterator(const BSTArrayIterator& aRhs) : pEntry(aRhs.pEntry) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T& operator*() const { return *pEntry; }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() const { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() const { return iterator(size == 0 ? 0 : GetData() + size); }

    template <class Visitor>
    BSContainer::ForEachResult ForEach(Visitor& visit) const
    {
        iterator current = begin();
        iterator last = end();
        BSContainer::ForEachResult result = BSContainer::kContinue;
        while (current != last) {
            result = visit(*current);
            if (result != BSContainer::kContinue)
                break;
            ++current;
        }
        return result;
    }
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent {
    void* SourceFiles;  // TESFileContainer in the pdb; only its size matters here
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

class BGSLocalizedString {
    const char* pData;
};

class TESFullName : public BaseFormComponent {
    BGSLocalizedString cFullName;
};

class TESObject : public TESForm
{
};

class BGSTransform;
class BGSKeyword;

namespace BGSMod
{
    namespace Template
    {
        class Template;

        class Items : public BaseFormComponent
        {
        public:
            BSTArray<Template*> Templates;  // +08 guess
        };
    }
}

class BGSPreviewTransform : public BaseFormComponent
{
public:
    BGSTransform* pTransform;  // +08 guess
};

class BGSSoundTagComponent : public BaseFormComponent
{
};

class TESBoundObject : public TESObject
{
public:
    struct BOUND_DATA
    {
        short sMinX;  // guess
        short sMinY;  // guess
        short sMinZ;  // guess
        short sMaxX;  // guess
        short sMaxY;  // guess
        short sMaxZ;  // guess
    };

    BOUND_DATA BoundData;                       // +20
    BGSMod::Template::Items ObjectTemplate;     // +30
    BGSPreviewTransform PreviewTransform;       // +50
    BGSSoundTagComponent SoundTagComponent;     // +60
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    BGSKeyword** pKeywords;      // +10 guess
    unsigned int uiNumKeywords;  // +18 guess
};

class EffectItem;
class MagicItem : public TESBoundObject, public TESFullName, public BGSKeywordForm {
public:
    BSTArray<EffectItem*> listOfEffects;
};

class EnchantmentItem : public MagicItem {};
class PipboyInventoryData;
class PipboyArray;

// The capture names are inferred from the item-card callback.
struct lambda_9f7090dd335f61535d6a9f8f8742851e {
    PipboyInventoryData* inventory;
    PipboyArray& entries;
    BSContainer::ForEachResult operator()(const EnchantmentItem* apEnch) const;
};

struct lambda_2be16369557feea04d819a563e5dfc49;
BSContainer::ForEachResult lambda_2be16369_operator_call(const lambda_2be16369557feea04d819a563e5dfc49*, EffectItem*);

struct lambda_2be16369557feea04d819a563e5dfc49 {
    PipboyArray& entries;
    const lambda_9f7090dd335f61535d6a9f8f8742851e* enclosure;
    BSContainer::ForEachResult operator()(EffectItem* item) const { return lambda_2be16369_operator_call(this, item); }
};

// src: PC_PDB_2019 0x140c13930
BSContainer::ForEachResult lambda_9f7090dd335f61535d6a9f8f8742851e::operator()(const EnchantmentItem* apEnch) const
{
    if (apEnch) {
        lambda_2be16369557feea04d819a563e5dfc49 visitor = { entries, this };
        apEnch->listOfEffects.ForEach(visitor);
    }
    return BSContainer::kContinue;
}
}   // namespace ns_lambda_9f7090dd_operator_call

// @f4 0x140c142f0
namespace ns_lambda_c2c85e48_operator_call {
struct PipboyValue;
struct ValueMethods {
  void (*base[5])();
  void (*Changed)(PipboyValue *);
};
struct PipboyValue {
  ValueMethods *methods;
  char valueState[16];
};
struct PipboyBool : PipboyValue {
  bool value;
  void Set(bool flag) {
    if (value != flag) {
      value = flag;
      methods->Changed(this);
    }
  }
};
struct PipboyUInt : PipboyValue {
  unsigned value;
};
struct BSFixedStringCS {
  const char *data;
  void BSFixedStringCS_ctor_BSFixedString(const BSFixedStringCS &);
  BSFixedStringCS *BSFixedStringCS_ctor_char(const char *);
  void BSFixedStringCS_dtor();
  ~BSFixedStringCS() { BSFixedStringCS_dtor(); }
};
struct PipboyString : PipboyValue {
  BSFixedStringCS value;
};
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned &, const char *, unsigned);
struct BSFixedString {
  const char *data;
  bool operator==(const BSFixedString &rhs) const { return data == rhs.data; }
};
struct MemberMapStorage {
  struct Entry {
    BSFixedString key;
    PipboyValue *value;
    Entry *next;
  };
  void *tableState;
  unsigned metadata, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  Entry *Find(const BSFixedString &key) const {
    unsigned hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(hash, key.data, 0);
    Entry *match = 0;
    Entry *e = 0;
    if (entries) {
      e = entries + ((capacity - 1) & hash);
      if (e && e->next) {
        do {
          if (e->key == key) {
            match = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    return match;
  }
  bool GetAt(const BSFixedString &key, PipboyValue *&output) const {
    Entry *e = Find(key);
    bool hit = e != 0;
    if (hit)
      output = e->value;
    return hit;
  }
};
struct PipboyObject : PipboyValue {
  MemberMapStorage MemberMap;
  template <class T> T *Get(const BSFixedString &key) const {
    PipboyValue *value = 0;
    MemberMap.GetAt(key, value);
    return static_cast<T *>(value);
  }
};
template <class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
  T &operator[](unsigned i) const { return static_cast<T *>(data)[i]; }
};
struct PipboyArray : PipboyValue {
  BSTArray<PipboyValue *> Elements;
};
unsigned PipboyArray_GetSize(const PipboyArray *);
extern BSFixedString PipboyInventoryData_ComponentsKeySC;
extern BSFixedString PipboyInventoryData_TextKeySC;
extern BSFixedString PipboyInventoryData_TaggedForSearchKeySC;
extern BSFixedString PipboyInventoryData_HandleIDKeySC;
class TESForm;
struct BGSInventoryItem {
  TESForm *object;
};
class BGSInventoryInterface {
public:
  BGSInventoryItem *RequestInventoryItem(const unsigned &);
};
class FavoritesManager {
public:
  bool DoesItemProvideComponentForFavoritedItem(TESForm *);
};
extern BGSInventoryInterface *BSTSingletonSDMBase_pinstanceS_49;
extern FavoritesManager *BSTSingletonSDMBase_pinstanceS_121;
struct NameSource;
struct NameMethods {
  void (*base[8])();
  const char *(*GetName)(NameSource *);
};
struct NameSource {
  NameMethods *methods;
};
struct Component {
  char formState[0x68];
  NameSource fullName;
};
struct ComponentEvent {
  Component *component;
  bool favorite;
};
struct lambda_c2c85e48c587e3423afd91b2ce165a49 {
  ComponentEvent *event;
  void operator()(PipboyArray *apArray) const;
};
// src: PC_PDB_2019 0x140c142f0
void lambda_c2c85e48c587e3423afd91b2ce165a49::operator()(
    PipboyArray *apArray) const {
  if (!apArray)
    return;
  for (unsigned i = 0; i < PipboyArray_GetSize(apArray); ++i) {
    PipboyObject *item = static_cast<PipboyObject *>(apArray->Elements[i]);
    if (!item)
      continue;
    PipboyArray *components = item->Get<PipboyArray>(PipboyInventoryData_ComponentsKeySC);
    if (components) {
      for (unsigned j = 0; j < PipboyArray_GetSize(components); ++j) {
        PipboyObject *component =
            static_cast<PipboyObject *>(components->Elements[j]);
        bool same;
        {
          BSFixedStringCS name;
          name.BSFixedStringCS_ctor_BSFixedString(
              component->Get<PipboyString>(PipboyInventoryData_TextKeySC)->value);
          BSFixedStringCS label;
          NameSource &source = event->component->fullName;
          same = name.data ==
                 label.BSFixedStringCS_ctor_char(source.methods->GetName(&source))->data;
        }
        if (same)
          component->Get<PipboyBool>(PipboyInventoryData_TaggedForSearchKeySC)->Set(event->favorite);
      }
    }
    unsigned handle = item->Get<PipboyUInt>(PipboyInventoryData_HandleIDKeySC)->value;
    BGSInventoryItem *inventoryItem = BSTSingletonSDMBase_pinstanceS_49->RequestInventoryItem(handle);
    if (inventoryItem) {
      TESForm *form = inventoryItem->object;
      FavoritesManager *manager = BSTSingletonSDMBase_pinstanceS_121;
      PipboyBool *value = item->Get<PipboyBool>(PipboyInventoryData_TaggedForSearchKeySC);
      value->Set(manager->DoesItemProvideComponentForFavoritedItem(form));
    }
  }
}
}   // namespace ns_lambda_c2c85e48_operator_call

// @f4 0x140c15e70
namespace ns_BSTArray_PipboyObject_BSTArrayHeapAllocator_ForEach_lambda_88d973a9 {
namespace BSContainer { enum ForEachResult { kStop, kContinue }; }

extern char MemoryManager_Instance_cbuffer[];       // cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;  // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void* Allocate(size_t size, unsigned int alignment, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};
class PipboyArray;

class PipboyValue
{
public:
    PipboyValue(PipboyValue* apParent);
    unsigned int GetId() const;
    virtual ~PipboyValue();

    static void* operator new(size_t size)
    {
        return MemoryManager::GetSingleton().Allocate(size, 0, false);
    }

    unsigned long long uiUnknown08;  // meaning unknown
    unsigned long long uiUnknown10;  // meaning unknown
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    PipboyPrimitiveValue(T aValue, PipboyValue* apParent) : PipboyValue(apParent), kValue(aValue) {}
    T kValue;
};

class PipboyObject : public PipboyValue
{
};

class PipboyArray : public PipboyValue
{
public:
    template <class T>
    PipboyPrimitiveValue<T>& CreateElement(T aValue)
    {
        PipboyPrimitiveValue<T>* pElement = new PipboyPrimitiveValue<T>(aValue, this);
        AddElement(pElement);
        return *pElement;
    }

private:
    void AddElement(PipboyValue* apValue);
};

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    BSTArrayIterator(const BSTArrayIterator& aRhs) : pEntry(aRhs.pEntry) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T& operator*() const { return *pEntry; }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() const { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() const { return iterator(size == 0 ? 0 : GetData() + size); }

    template <class Visitor>
    BSContainer::ForEachResult ForEach(const Visitor& functor)
    {
        iterator current = begin();
        iterator last = end();
        BSContainer::ForEachResult result = BSContainer::kContinue;
        while (current != last) {
            result = functor(*current);
            if (result != BSContainer::kContinue)
                break;
            ++current;
        }
        return result;
    }
};

// The capture name is a guess.
class lambda_88d973a9abc28ee6f881faad85d12ae9 {
public:
    PipboyArray*& pArray;
    BSContainer::ForEachResult operator()(PipboyObject* apObject) const
    {
        pArray->CreateElement<unsigned int>(apObject->GetId());
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x140c15e70
template BSContainer::ForEachResult BSTArray<PipboyObject*, BSTArrayHeapAllocator>::ForEach<lambda_88d973a9abc28ee6f881faad85d12ae9>(const lambda_88d973a9abc28ee6f881faad85d12ae9& functor);
}   // namespace ns_BSTArray_PipboyObject_BSTArrayHeapAllocator_ForEach_lambda_88d973a9

// @f4 0x140c16920
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_54ba5e51 {

struct Manager;
struct Lock {
    uint32_t owningThread;
    uint32_t lockCount;
};
struct Inner {
    char pad_00[0x20];
};
struct Owner {
    char pad_00[0x58];
    Inner inner;
    Lock lock;
};
struct Pair {
    void* first;
    void* second;
};
struct Holder {
    char pad_00[0xf8];
    Owner* owner;
};

void BSReadWriteLock_LockForRead(Lock* lock);
void BSReadWriteLock_UnlockRead(Lock* lock);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_54ba5e51(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_3689ff35(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    Lock* lock;
    LockHold(Lock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR_ForEachInventoryItem_lambda_54ba5e51(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_54ba5e51(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = value;
            TESContainer_ForEachContainerObject_lambda_3689ff35(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_54ba5e51

// @f4 0x140c169b0
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_b561313f {

struct Manager;
struct Lock {
    uint32_t owningThread;
    uint32_t lockCount;
};
struct Inner {
    char pad_00[0x20];
};
struct Owner {
    char pad_00[0x58];
    Inner inner;
    Lock lock;
};
struct Pair {
    void* first;
    void* second;
};
struct Holder {
    char pad_00[0xf8];
    Owner* owner;
};

void BSReadWriteLock_LockForRead(Lock* lock);
void BSReadWriteLock_UnlockRead(Lock* lock);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b561313f(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_02fc1470(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    Lock* lock;
    LockHold(Lock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR_ForEachInventoryItem_lambda_b561313f(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b561313f(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = value;
            TESContainer_ForEachContainerObject_lambda_02fc1470(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_b561313f

// @f4 0x140c18df0
namespace ns_ItemEntrySorter_operator_call {
class BSFixedStringCS {
public:
    BSFixedStringCS(const BSFixedStringCS& other);
    BSFixedStringCS(BSFixedStringCS&& other);
    ~BSFixedStringCS();
    const char* QString() const;

    const char* data;
};

struct TESBoundObject {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t formID;
};

class BGSInventoryItem {
public:
    TESBoundObject* object;
};

class BGSInventoryInterface {
public:
    const BGSInventoryItem* RequestInventoryItem(const uint32_t& handleId) const;
};

struct PipboyValue {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct PipboyPrimitiveUInt32 : PipboyValue {
    uint32_t value;
};

struct PipboyPrimitiveFloat : PipboyValue {
    float value;
};

struct PipboyPrimitiveString : PipboyValue {
    BSFixedStringCS value;

    BSFixedStringCS GetValue() const {
        return value;
    }
};

struct PipboyArray : PipboyValue {
    PipboyPrimitiveUInt32** data;
};

struct PipboyObject {
    uint64_t unk00;
};

namespace InventoryUserUIUtils {
    uint32_t GetNumDamagePositions();
}

extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_49;
extern uint64_t PipboyInventoryData_TextKeySC;
extern uint64_t PipboyInventoryData_HandleIDKeySC;
extern uint64_t PipboyInventoryData_StackIDKeySC;
extern uint64_t PipboyInventoryData_ValueKeySC;
extern uint64_t PipboyInventoryData_ItemCardWeightKeySC;
extern uint64_t PipboyInventoryData_ItemCardValueKeySC;
extern uint64_t PipboyInventoryData_ItemCardAccuracyKeySC;
extern uint64_t PipboyInventoryData_ItemCardRangeKeySC;
extern uint64_t PipboyInventoryData_ItemCardRoFKeySC;

PipboyPrimitiveUInt32* PipboyObject_GetPrimitiveMember_unsigned_int_PipboyMapMenu(PipboyObject* obj, const uint64_t& key);
PipboyArray* PipboyObject_GetMember_PipboyArray_PipboyPerksMenu(PipboyObject* obj, const uint64_t& key);
PipboyPrimitiveString* PipboyObject_GetPrimitiveMember_BSFixedStringCS_PipboyPerksMenu(PipboyObject* obj, const uint64_t& key);
PipboyPrimitiveFloat* PipboyObject_GetPrimitiveMember_float_PipboyRadioMenu(PipboyObject* obj, const uint64_t& key);
PipboyObject* GetItemCardDamageEntry_PipboyObject_u_int(PipboyObject* obj, uint32_t index);

struct ItemEntrySorter {
    int32_t sortMode;

    int ItemEntrySorter_operator_call(PipboyObject* apP0, PipboyObject* apP1) const;
};

int ItemEntrySorter_HealthSorter(const ItemEntrySorter* self, const BGSInventoryItem* item0, uint32_t stack0,
                  const BGSInventoryItem* item1, uint32_t stack1);
int ItemEntrySorter_ItemCardValueSorter(const ItemEntrySorter* self, PipboyObject* apP0, PipboyObject* apP1, const uint64_t& key);
int ItemEntrySorter_StackCountSorter(const ItemEntrySorter* self, const BGSInventoryItem* item0, uint32_t stack0,
                  const BGSInventoryItem* item1, uint32_t stack1);

inline int ComparePtrPresence(const void* a, const void* b) {
    int res = 0;
    if (a && !b) {
        res = -1;
    } else if (!a && b) {
        res = 1;
    }
    return res;
}

inline int CompareFormID(const BGSInventoryItem* item0, const BGSInventoryItem* item1) {
    int res = 0;
    uint32_t formId0 = item0->object->formID;
    uint32_t formId1 = item1->object->formID;
    if (formId0 < formId1) {
        res = -1;
    } else if (formId0 > formId1) {
        res = 1;
    }
    return res;
}

// src: PC_PDB_2019 0x140c18df0
int ItemEntrySorter::ItemEntrySorter_operator_call(PipboyObject* apP0, PipboyObject* apP1) const
{
    int result = ComparePtrPresence(apP0, apP1);

    if (apP0 && apP1) {
        switch (sortMode) {
        case 6:
            result = ItemEntrySorter_ItemCardValueSorter(this, apP0, apP1, PipboyInventoryData_ItemCardWeightKeySC);
            break;
        case 5:
            result = ItemEntrySorter_ItemCardValueSorter(this, apP0, apP1, PipboyInventoryData_ItemCardValueKeySC);
            break;
        case 2:
            result = ItemEntrySorter_ItemCardValueSorter(this, apP0, apP1, PipboyInventoryData_ItemCardRoFKeySC);
            break;
        case 3:
            result = ItemEntrySorter_ItemCardValueSorter(this, apP0, apP1, PipboyInventoryData_ItemCardRangeKeySC);
            break;
        case 4:
            result = ItemEntrySorter_ItemCardValueSorter(this, apP0, apP1, PipboyInventoryData_ItemCardAccuracyKeySC);
            break;
        case 1:
            {
                float dmg0 = 0.0f;
                float dmg1 = 0.0f;
                for (uint32_t i = 0; i < InventoryUserUIUtils::GetNumDamagePositions(); ++i) {
                    PipboyObject* entry0 = GetItemCardDamageEntry_PipboyObject_u_int(apP0, i + 1);
                    if (entry0) {
                        dmg0 += PipboyObject_GetPrimitiveMember_float_PipboyRadioMenu(entry0, PipboyInventoryData_ValueKeySC)->value;
                    }
                    PipboyObject* entry1 = GetItemCardDamageEntry_PipboyObject_u_int(apP1, i + 1);
                    if (entry1) {
                        dmg1 += PipboyObject_GetPrimitiveMember_float_PipboyRadioMenu(entry1, PipboyInventoryData_ValueKeySC)->value;
                    }
                }
                if (!(dmg0 >= dmg1)) {
                    result = 1;
                } else if (dmg0 > dmg1) {
                    result = -1;
                }
            }
            break;
        default:
            break;
        }

        if (result == 0) {
            PipboyPrimitiveString* name0 = PipboyObject_GetPrimitiveMember_BSFixedStringCS_PipboyPerksMenu(apP0, PipboyInventoryData_TextKeySC);
            PipboyPrimitiveString* name1 = PipboyObject_GetPrimitiveMember_BSFixedStringCS_PipboyPerksMenu(apP1, PipboyInventoryData_TextKeySC);
            result = ComparePtrPresence(name0, name1);
            if (name0 && name1) {
                BSFixedStringCS s1 = name1->GetValue();
                BSFixedStringCS s0 = name0->GetValue();
                result = strcmp(BSFixedStringCS(static_cast<BSFixedStringCS&&>(s0)).QString(),
                                BSFixedStringCS(static_cast<BSFixedStringCS&&>(s1)).QString());
            }
        }

        if (result == 0) {
            result = ItemEntrySorter_ItemCardValueSorter(this, apP0, apP1, PipboyInventoryData_ItemCardValueKeySC);
        }
        if (result == 0) {
            result = ItemEntrySorter_ItemCardValueSorter(this, apP0, apP1, PipboyInventoryData_ItemCardValueKeySC);
        }

        if (result == 0) {
            PipboyPrimitiveUInt32* handle0 = PipboyObject_GetPrimitiveMember_unsigned_int_PipboyMapMenu(apP0, PipboyInventoryData_HandleIDKeySC);
            PipboyPrimitiveUInt32* handle1 = PipboyObject_GetPrimitiveMember_unsigned_int_PipboyMapMenu(apP1, PipboyInventoryData_HandleIDKeySC);
            PipboyArray* stackIds0 = PipboyObject_GetMember_PipboyArray_PipboyPerksMenu(apP0, PipboyInventoryData_StackIDKeySC);
            PipboyPrimitiveUInt32* stackId0 = stackIds0->data[0];
            PipboyArray* stackIds1 = PipboyObject_GetMember_PipboyArray_PipboyPerksMenu(apP1, PipboyInventoryData_StackIDKeySC);
            PipboyPrimitiveUInt32* stackId1 = stackIds1->data[0];

            uint32_t handleId = handle0->value;
            const BGSInventoryItem* item0 = BSTSingletonSDMBase_pinstanceS_49->RequestInventoryItem(handleId);
            handleId = handle1->value;
            const BGSInventoryItem* item1 = BSTSingletonSDMBase_pinstanceS_49->RequestInventoryItem(handleId);

            result = ItemEntrySorter_StackCountSorter(this, item0, stackId0->value, item1, stackId1->value);
            if (result == 0) {
                result = CompareFormID(item0, item1);
                if (result == 0) {
                    result = ItemEntrySorter_HealthSorter(this, item0, stackId0->value, item1, stackId1->value);
                }
            }
        }
    }

    return result;
}
}   // namespace ns_ItemEntrySorter_operator_call

// @f4 0x140c1ab10
namespace ns_ExtraDataList_ItemsInList {
void BSReadWriteLock_LockForRead(void* lock); // LockForRead
void BSReadWriteLock_UnlockRead(void* lock); // UnlockRead
int  BaseExtraList_ItemsInList(void* list);

// Holds a read lock for its lifetime.
struct ReadLocker
{
    ReadLocker(void* l) : lock(l) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLocker()
    {
        if (lock)
        {
            BSReadWriteLock_UnlockRead(lock);
        }
    }

    void* lock;
};

struct Object
{
    int ExtraDataList_ItemsInList();

    void*   unk00;
    uint8_t list[0x18]; // 0x08
    uint8_t lock[8];    // 0x20
};

int Object::ExtraDataList_ItemsInList()
{
    ReadLocker locker(lock);
    return BaseExtraList_ItemsInList(list);
}
}   // namespace ns_ExtraDataList_ItemsInList

// @f4 0x142a8fab0
namespace ns_init_uAmmoWeightPrecision {
// src: PC_PDB_2019 0x142a8fab0: uAmmoWeightPrecision. One definition, two functions: its dynamic initializer 0x142a8fab0 and its atexit
// destructor 0x142bd2ab0.
SettingT<INISettingCollection> uAmmoWeightPrecision("uAmmoWeightPrecision:Interface", 3u);
}   // namespace ns_init_uAmmoWeightPrecision

// @f4 0x142bd2930
namespace ns_atexit_fItemCompare_Better1Ratio {
// src: PC_PDB_2019 0x142a8f7b0: fItemCompare_Better1Ratio. One definition, two functions: its dynamic initializer 0x142a8f7b0 and its atexit
// destructor 0x142bd2930.
SettingT<GameSettingCollection> fItemCompare_Better1Ratio("fItemCompare_Better1Ratio", 1.0f);
}   // namespace ns_atexit_fItemCompare_Better1Ratio

// @f4 0x142bd2970
namespace ns_atexit_fItemCompare_Better2Ratio {
// src: PC_PDB_2019 0x142a8f820: fItemCompare_Better2Ratio. One definition, two functions: its dynamic initializer 0x142a8f820 and its atexit
// destructor 0x142bd2970.
SettingT<GameSettingCollection> fItemCompare_Better2Ratio("fItemCompare_Better2Ratio", 1.2f);
}   // namespace ns_atexit_fItemCompare_Better2Ratio

// @f4 0x142bd29b0
namespace ns_atexit_fItemCompare_Better3Ratio {
// src: PC_PDB_2019 0x142a8f890: fItemCompare_Better3Ratio. One definition, two functions: its dynamic initializer 0x142a8f890 and its atexit
// destructor 0x142bd29b0.
SettingT<GameSettingCollection> fItemCompare_Better3Ratio("fItemCompare_Better3Ratio", 1.4f);
}   // namespace ns_atexit_fItemCompare_Better3Ratio

// @f4 0x142bd29f0
namespace ns_atexit_fItemCompare_Worse1Ratio {
// src: PC_PDB_2019 0x142a8f900: fItemCompare_Worse1Ratio. One definition, two functions: its dynamic initializer 0x142a8f900 and its atexit
// destructor 0x142bd29f0.
SettingT<GameSettingCollection> fItemCompare_Worse1Ratio("fItemCompare_Worse1Ratio", 1.0f);
}   // namespace ns_atexit_fItemCompare_Worse1Ratio

// @f4 0x142bd2a30
namespace ns_atexit_fItemCompare_Worse2Ratio {
// src: PC_PDB_2019 0x142a8f970: fItemCompare_Worse2Ratio. One definition, two functions: its dynamic initializer 0x142a8f970 and its atexit
// destructor 0x142bd2a30.
SettingT<GameSettingCollection> fItemCompare_Worse2Ratio("fItemCompare_Worse2Ratio", 0.8f);
}   // namespace ns_atexit_fItemCompare_Worse2Ratio

// @f4 0x142bd2a70
namespace ns_atexit_fItemCompare_Worse3Ratio {
// src: PC_PDB_2019 0x142a8f9e0: fItemCompare_Worse3Ratio. One definition, two functions: its dynamic initializer 0x142a8f9e0 and its atexit
// destructor 0x142bd2a70.
SettingT<GameSettingCollection> fItemCompare_Worse3Ratio("fItemCompare_Worse3Ratio", 0.6f);
}   // namespace ns_atexit_fItemCompare_Worse3Ratio

// @f4 0x142bd2ab0
namespace ns_atexit_uAmmoWeightPrecision {
// src: PC_PDB_2019 0x142a8fab0: uAmmoWeightPrecision. One definition, two functions: its dynamic initializer 0x142a8fab0 and its atexit
// destructor 0x142bd2ab0.
SettingT<INISettingCollection> uAmmoWeightPrecision("uAmmoWeightPrecision:Interface", 3u);
}   // namespace ns_atexit_uAmmoWeightPrecision
