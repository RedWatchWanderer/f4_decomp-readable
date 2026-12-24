// Functions of game/interface/PipboyDataManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <windows.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "MemoryManager.h"

// @f4 0x140c05ae0
namespace ns_lambda_3917b636_operator_call_PipboyDataManager {
// src: modding community -- global handle-manager table
extern char* BSTSingletonSDMBase_pinstanceS_4;
// src: modding community -- unregister a form handle from the manager
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(char* manager, void* form, int handle);

class FormHandle {
public:
    int handle;
    bool lambda_3917b636_operator_call_PipboyDataManager(void** formOut);
};

bool FormHandle::lambda_3917b636_operator_call_PipboyDataManager(void** formOut) {
    void* form = *formOut;
    if (form) {
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, form, handle);
    }
    return false;
}
}   // namespace ns_lambda_3917b636_operator_call_PipboyDataManager

// @f4 0x140c05b30
namespace ns_lambda_4b841932_operator_call_PipboyDataManager {
struct QueuedObject
{
    const void* const* vtable;  // 00
    uint32_t refCount;  // 08
    volatile uint32_t flags;  // 0C (atomic state flags)

    uint32_t GetState() const { return flags & 0x70000000; }
};

struct ObjectQueue;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(ObjectQueue* queue, QueuedObject* object);

struct QueueOwner
{
    const void* const* vtable;  // 00

    // The pending-object queue at +0x100.
    ObjectQueue* GetQueue() { return reinterpret_cast<ObjectQueue*>(reinterpret_cast<uint8_t*>(this) + 0x100); }
};

extern QueueOwner* BSTSingletonSDMBase_pinstanceS_4;

struct QueueVisitor
{
    bool lambda_4b841932_operator_call_PipboyDataManager(QueuedObject* const& object);
};

// Queues the object on the owner when it is waiting (state 1 or 2); always continues.
bool QueueVisitor::lambda_4b841932_operator_call_PipboyDataManager(QueuedObject* const& object)
{
    QueuedObject* item = object;
    QueueOwner* owner = BSTSingletonSDMBase_pinstanceS_4;
    uint32_t state = item->GetState();
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(owner->GetQueue(), item);
        // The state is read again once queued; the value is not used.
        item->GetState();
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_PipboyDataManager

// @f4 0x140c05b80
namespace ns_PipboyDataManager_ctor {
// Builds a data manager: registers it as the singleton, creates its root object and, for each of its eleven data
// sections, a child value under a fixed key, then initialises the section with it and lists the sections.

// The heap allocator singleton and its initialisation state (2 once created).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, uint64_t size, uint32_t alignment, bool aligned);

// A value in the manager's tree (objects and arrays).
struct DataValue;

// An object value: a keyed set of child values.
struct DataObject
{
    uint64_t unk00[0x13];  // 00
};

// An array value.
struct DataArray
{
    uint64_t unk00[0x10];  // 00
};

struct DataSectionEvents
{
    uint64_t unk00;  // 00
};

struct DataManager
{
    void* unk000;                // 000
    DataObject root;             // 008
    uint64_t section0[0x27];     // 0A0
    uint64_t section1[0x15];     // 1D8
    uint64_t section2[0x1b];     // 280
    uint64_t section3[0x33];     // 358
    uint64_t section4[0x1d];     // 4F0
    uint64_t section5[0x28];     // 5D8
    uint64_t section6[0x1b];     // 718
    uint64_t section7[0x47];     // 7F0
    uint64_t section8[0x16];     // A28
    uint64_t section9[0x21];     // AD8
    uint64_t section10[0x1c];    // BE0
    void* sections[11];          // CC0
    DataSectionEvents events;    // D18
};

extern DataManager* BSTSingletonSDMBase_pinstanceS_40;

extern BSFixedString PipboyDataManager_LogObjectKeySC;
extern BSFixedString PipboyDataManager_MapObjectKeySC;
extern BSFixedString PipboyDataManager_RadioObjectKeySC;
extern BSFixedString PipboyDataManager_QuestObjectKeySC;
extern BSFixedString PipboyDataManager_StatsObjectKeySC;
extern BSFixedString PipboyDataManager_PlayerInfoObjectKeySC;
extern BSFixedString PipboyDataManager_PlayerInventoryObjectKeySC;
extern BSFixedString PipboyDataManager_WorkshopObjectKeySC;
extern BSFixedString PipboyDataManager_PerksObjectKeySC;
extern BSFixedString PipboyDataManager_SpecialObjectKeySC;
extern BSFixedString PipboyDataManager_StatusObjectKeySC;

DataValue* PipboyObject_ctor(void* storage, DataObject* parent);
DataValue* PipboyArray_ctor(void* storage, DataObject* parent);
void PipboyObject_AddMember(DataObject* object, const BSFixedString* key, DataValue* value);
void PipboyStatsData_ctor(void* section, DataSectionEvents* events, DataValue* value);
void PipboySpecialData_ctor(void* section, DataSectionEvents* events, DataValue* value);
void PipboyPerksData_ctor(void* section, DataSectionEvents* events, DataValue* value);
void PipboyInventoryData_ctor(void* section, DataSectionEvents* events, DataValue* value);
void PipboyQuestData_ctor(void* section, DataSectionEvents* events, DataValue* value);
void PipboyWorkshopData_ctor(void* section, DataSectionEvents* events, DataValue* value);
void PipboyLogData_ctor(void* section, DataSectionEvents* events, DataValue* value);
void PipboyMapData_ctor(void* section, DataSectionEvents* events, DataValue* value);
void PipboyRadioData_ctor(void* section, DataSectionEvents* events, DataValue* value);
void PipboyPlayerInfoData_ctor(void* section, DataSectionEvents* events, DataValue* value);
void PipboyStatusData_ctor(void* section, DataSectionEvents* events, DataValue* value);
void PipboyThrottleManager_ctor(DataSectionEvents* events);

static inline void* AllocateBlock(uint64_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

static inline DataValue* AddObject(DataManager* manager, const BSFixedString* key)
{
    void* storage = AllocateBlock(sizeof(DataObject));
    DataValue* value = storage ? PipboyObject_ctor(storage, &manager->root) : 0;
    PipboyObject_AddMember(&manager->root, key, value);
    return value;
}

static inline DataValue* AddArray(DataManager* manager, const BSFixedString* key)
{
    void* storage = AllocateBlock(sizeof(DataArray));
    DataValue* value = storage ? PipboyArray_ctor(storage, &manager->root) : 0;
    PipboyObject_AddMember(&manager->root, key, value);
    return value;
}

DataManager* PipboyDataManager_ctor(DataManager* manager)
{
    BSTSingletonSDMBase_pinstanceS_40 = manager;
    PipboyObject_ctor(&manager->root, 0);

    PipboyStatsData_ctor(manager->section0, &manager->events, AddObject(manager, &PipboyDataManager_StatsObjectKeySC));
    PipboySpecialData_ctor(manager->section1, &manager->events, AddArray(manager, &PipboyDataManager_SpecialObjectKeySC));
    PipboyPerksData_ctor(manager->section2, &manager->events, AddArray(manager, &PipboyDataManager_PerksObjectKeySC));
    PipboyInventoryData_ctor(manager->section3, &manager->events, AddObject(manager, &PipboyDataManager_PlayerInventoryObjectKeySC));
    PipboyQuestData_ctor(manager->section4, &manager->events, AddArray(manager, &PipboyDataManager_QuestObjectKeySC));
    PipboyWorkshopData_ctor(manager->section5, &manager->events, AddArray(manager, &PipboyDataManager_WorkshopObjectKeySC));
    PipboyLogData_ctor(manager->section6, &manager->events, AddArray(manager, &PipboyDataManager_LogObjectKeySC));
    PipboyMapData_ctor(manager->section7, &manager->events, AddObject(manager, &PipboyDataManager_MapObjectKeySC));
    PipboyRadioData_ctor(manager->section8, &manager->events, AddArray(manager, &PipboyDataManager_RadioObjectKeySC));
    PipboyPlayerInfoData_ctor(manager->section9, &manager->events, AddObject(manager, &PipboyDataManager_PlayerInfoObjectKeySC));
    PipboyStatusData_ctor(manager->section10, &manager->events, AddObject(manager, &PipboyDataManager_StatusObjectKeySC));
    PipboyThrottleManager_ctor(&manager->events);

    manager->sections[0] = manager->section0;
    manager->sections[1] = manager->section1;
    manager->sections[2] = manager->section2;
    manager->sections[3] = manager->section3;
    manager->sections[4] = manager->section4;
    manager->sections[5] = manager->section5;
    manager->sections[6] = manager->section6;
    manager->sections[7] = manager->section7;
    manager->sections[8] = manager->section8;
    manager->sections[9] = manager->section9;
    manager->sections[10] = manager->section10;
    return manager;
}
}   // namespace ns_PipboyDataManager_ctor

// @f4 0x140c08030
namespace ns_BSTScatterTableBase_dtor_PipboyDataManager_9 {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void BSTScatterTableKernel_NoOpFunctor_BSFixedString_PipboyObject(TableEntry* entry, void** value);
void BSFixedString_dtor(TableEntry* entry);
void MemoryManager_UpdateInitState(MemoryPool* pool, int* initState);
void MemoryManager_Deallocate(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool MemoryManager_Instance_cbuffer;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int MemoryManager_Instance_uiinitFence;

inline void FreeMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void BSTScatterTableBase_dtor_PipboyDataManager_9(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                BSTScatterTableKernel_NoOpFunctor_BSFixedString_PipboyObject(entry, &entry->value);
                entry->next = NULL;
                BSFixedString_dtor(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_PipboyDataManager_9

// @f4 0x140c08100
namespace ns_BSTScatterTableBase_dtor_PipboyDataManager_10 {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void BSTScatterTableKernel_NoOpFunctor_BSFixedStringCS_int_TESObjectREFR(TableEntry* entry, void** value);
void BSFixedStringCS_dtor(TableEntry* entry);
void MemoryManager_UpdateInitState(MemoryPool* pool, int* initState);
void MemoryManager_Deallocate(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool MemoryManager_Instance_cbuffer;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int MemoryManager_Instance_uiinitFence;

inline void FreeMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void BSTScatterTableBase_dtor_PipboyDataManager_10(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                BSTScatterTableKernel_NoOpFunctor_BSFixedStringCS_int_TESObjectREFR(entry, &entry->value);
                entry->next = NULL;
                BSFixedStringCS_dtor(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_PipboyDataManager_10

// @f4 0x140c081d0
namespace ns_BSTScatterTableBase_dtor_PipboyDataManager_11 {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void BSTScatterTableKernel_NoOpFunctor_BSFixedStringCS_u_int_TESObjectREFR(TableEntry* entry, void** value);
void BSFixedStringCS_dtor(TableEntry* entry);
void MemoryManager_UpdateInitState(MemoryPool* pool, int* initState);
void MemoryManager_Deallocate(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool MemoryManager_Instance_cbuffer;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int MemoryManager_Instance_uiinitFence;

inline void FreeMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void BSTScatterTableBase_dtor_PipboyDataManager_11(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                BSTScatterTableKernel_NoOpFunctor_BSFixedStringCS_u_int_TESObjectREFR(entry, &entry->value);
                entry->next = NULL;
                BSFixedStringCS_dtor(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_PipboyDataManager_11

// @f4 0x140c082a0
namespace ns_BSTScatterTableBase_dtor_PipboyDataManager_12 {
struct Entry {
    uint64_t field_00;
    void* resource;
};

struct Counts {
    uint32_t count;
    uint32_t field_08;
};

struct Container {
    uint32_t field_00;
    Counts counts;
    uint32_t field_0c;
    uint8_t field_10[16];
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_ENUM_FORM_ID_ENUM_FORM_ID(Entry* entry, Entry* source);
void MemoryManager_UpdateInitState(void* heap, void* guard);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

// Releases every entry's resource, frees the entry block and clears the counts.
void BSTScatterTableBase_dtor_PipboyDataManager_12(Container* container)
{
    Entry* entries = container->entries;
    if (entries) {
        Entry* entry = entries;
        uint32_t remaining = container->counts.count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->resource) {
                    BSTScatterTableKernel_NoOpFunctor_ENUM_FORM_ID_ENUM_FORM_ID(entry, entry);
                    entry->resource = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        void* block = container->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->entries = 0;
        container->field_0c = 0;
    } else {
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->field_0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_PipboyDataManager_12

// @f4 0x140c086f0
namespace ns_PipboyInventoryData_dtor {
void BSTScatterTableBase_dtor_PipboyDataManager_12(char*);
void BSTArrayHeapAllocator_Deallocate(char*);
void BSTArrayBase_dtor(char*);
void BSTArrayHeapAllocator_dtor(char*);
void BSTScatterTableBase_dtor_PipboyDataManager_4(char*);
void BSTScatterTableBase_dtor_PipboyDataManager(char*);
void BSTEventSource_PipboyValueChangedEvent_dtor(char*);
extern char BSTEventSink_BGSInventoryListEvent_Event_vftable[];
extern char PipboyDataGroup_vftable[];
extern char BSTEventSink_ActorEquipManagerEvent_Event_vftable[];
extern char BSTEventSink_ActorValueEvents_ActorValueChangedEvent_vftable[];
extern char BSTEventSink_PerkValueEvents_PerkEntryUpdatedEvent_vftable[];
extern char BSTEventSink_PerkValueEvents_PerkValueChangedEvent_vftable[];
extern char BSTEventSink_InventoryInterface_FavoriteChangedEvent_vftable[];
extern char BSTEventSink_HolotapeStateChanged_Event_vftable[];
extern char BSTEventSink_BGSInventoryItemEvent_Event_vftable[];
extern char BSTEventSink_FavoriteMgr_Events_ComponentFavoriteEvent_vftable[];
extern char BSTEventSink_PlayerDifficultySettingChanged_Event_vftable[];
extern void* imp_DeleteCriticalSection;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void PipboyInventoryData_dtor(char* arg0)
{
    BSTScatterTableBase_dtor_PipboyDataManager_12((arg0 + 0x170));
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x150));
    if (value2 != 0) {
        BSTArrayHeapAllocator_Deallocate((arg0 + 0x150));
        *reinterpret_cast<uint32_t*>((arg0 + 0x160)) = 0;
    }
    BSTArrayBase_dtor((arg0 + 0x160));
    BSTArrayHeapAllocator_dtor((arg0 + 0x150));
    BSTScatterTableBase_dtor_PipboyDataManager_4((arg0 + 0x128));
    BSTScatterTableBase_dtor_PipboyDataManager((arg0 + 0xF8));
    *reinterpret_cast<char**>((arg0 + 0xE0)) = BSTEventSink_PlayerDifficultySettingChanged_Event_vftable;
    *reinterpret_cast<char**>((arg0 + 0xD8)) = BSTEventSink_FavoriteMgr_Events_ComponentFavoriteEvent_vftable;
    *reinterpret_cast<char**>((arg0 + 0xD0)) = BSTEventSink_BGSInventoryItemEvent_Event_vftable;
    *reinterpret_cast<char**>((arg0 + 0xC8)) = BSTEventSink_HolotapeStateChanged_Event_vftable;
    *reinterpret_cast<char**>((arg0 + 0xC0)) = BSTEventSink_InventoryInterface_FavoriteChangedEvent_vftable;
    *reinterpret_cast<char**>((arg0 + 0xB8)) = BSTEventSink_PerkValueEvents_PerkValueChangedEvent_vftable;
    *reinterpret_cast<char**>((arg0 + 0xB0)) = BSTEventSink_PerkValueEvents_PerkEntryUpdatedEvent_vftable;
    *reinterpret_cast<char**>((arg0 + 0xA8)) = BSTEventSink_ActorValueEvents_ActorValueChangedEvent_vftable;
    *reinterpret_cast<char**>((arg0 + 0xA0)) = BSTEventSink_ActorEquipManagerEvent_Event_vftable;
    *reinterpret_cast<char**>((arg0 + 0x98)) = BSTEventSink_BGSInventoryListEvent_Event_vftable;
    *reinterpret_cast<char**>(arg0) = PipboyDataGroup_vftable;
    reinterpret_cast<void (*)(char*)>(imp_DeleteCriticalSection)((arg0 + 0x60));
    BSTEventSource_PipboyValueChangedEvent_dtor((arg0 + 0x8));
}
}   // namespace ns_PipboyInventoryData_dtor

// @f4 0x140c08810
namespace ns_PipboyLogData_dtor {
extern "C" void BSTScatterTableBase_dtor_PipboyDataManager_9(void* self);
extern "C" void BSTEventSource_PipboyValueChangedEvent_dtor(void* self);
extern "C" void* BSTEventSink_TESTrackedStatsEvent_vftable;
extern "C" void* PipboyDataGroup_vftable;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void* section);

extern "C" void PipboyLogData_dtor(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    BSTScatterTableBase_dtor_PipboyDataManager_9(p + 0xB0);
    *reinterpret_cast<void**>(p + 0x98) = &BSTEventSink_TESTrackedStatsEvent_vftable;
    *reinterpret_cast<void**>(p) = &PipboyDataGroup_vftable;
    DeleteCriticalSection(p + 0x60);
    BSTEventSource_PipboyValueChangedEvent_dtor(p + 8);
}
}   // namespace ns_PipboyLogData_dtor

// @f4 0x140c08860
namespace ns_PipboyMapData_dtor {
void BSTScatterTableBase_dtor_PipboyDataManager_7(char*);
void BSTArrayHeapAllocator_Deallocate(char*);
void BSTArrayBase_dtor(char*);
void BSTArrayHeapAllocator_dtor(char*);
void BSTScatterTableBase_dtor_BGSLoadedReferenceCollection(char*);
void BSTScatterTableBase_dtor_PipboyDataManager_5(char*);
void BSTEventSource_PipboyValueChangedEvent_dtor(char*);
extern char PipboyDataGroup_vftable[];
extern char BSTEventSink_ActorValueEvents_ActorValueChangedEvent_vftable[];
extern char BSTEventSink_TravelMarkerStateChange_Event_vftable[];
extern char BSTEventSink_PlayerUpdateEvent_vftable[];
extern char BSTEventSink_BGSActorCellEvent_vftable[];
extern char BSTEventSink_TESQuestEvent_Event_vftable[];
extern char BSTEventSink_PlayerCharacterQuestEvent_Event_vftable[];
extern char BSTEventSink_CustomMarkerUpdate_Event_vftable[];
extern char BSTEventSink_LocationMarkerArrayUpdate_Event_vftable[];
extern char BSTEventSink_LocalMapCameraUpdate_Event_vftable[];
extern char BSTEventSink_TESLocationClearedEvent_vftable[];
extern void* imp_DeleteCriticalSection;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void PipboyMapData_dtor(char* arg0)
{
    BSTScatterTableBase_dtor_PipboyDataManager_7((arg0 + 0x1B8));
    BSTScatterTableBase_dtor_PipboyDataManager_7((arg0 + 0x188));
    char* value3 = *reinterpret_cast<char**>((arg0 + 0x168));
    if (value3 != 0) {
        BSTArrayHeapAllocator_Deallocate((arg0 + 0x168));
        *reinterpret_cast<uint32_t*>((arg0 + 0x178)) = 0;
    }
    BSTArrayBase_dtor((arg0 + 0x178));
    BSTArrayHeapAllocator_dtor((arg0 + 0x168));
    char* value8 = *reinterpret_cast<char**>((arg0 + 0x150));
    if (value8 != 0) {
        BSTArrayHeapAllocator_Deallocate((arg0 + 0x150));
        *reinterpret_cast<uint32_t*>((arg0 + 0x160)) = 0;
    }
    BSTArrayBase_dtor((arg0 + 0x160));
    BSTArrayHeapAllocator_dtor((arg0 + 0x150));
    BSTScatterTableBase_dtor_BGSLoadedReferenceCollection((arg0 + 0x128));
    BSTScatterTableBase_dtor_PipboyDataManager_5((arg0 + 0xF8));
    *reinterpret_cast<char**>((arg0 + 0xE0)) = BSTEventSink_ActorValueEvents_ActorValueChangedEvent_vftable;
    *reinterpret_cast<char**>((arg0 + 0xD8)) = BSTEventSink_TESLocationClearedEvent_vftable;
    *reinterpret_cast<char**>((arg0 + 0xD0)) = BSTEventSink_LocalMapCameraUpdate_Event_vftable;
    *reinterpret_cast<char**>((arg0 + 0xC8)) = BSTEventSink_LocationMarkerArrayUpdate_Event_vftable;
    *reinterpret_cast<char**>((arg0 + 0xC0)) = BSTEventSink_CustomMarkerUpdate_Event_vftable;
    *reinterpret_cast<char**>((arg0 + 0xB8)) = BSTEventSink_PlayerCharacterQuestEvent_Event_vftable;
    *reinterpret_cast<char**>((arg0 + 0xB0)) = BSTEventSink_TESQuestEvent_Event_vftable;
    *reinterpret_cast<char**>((arg0 + 0xA8)) = BSTEventSink_BGSActorCellEvent_vftable;
    *reinterpret_cast<char**>((arg0 + 0xA0)) = BSTEventSink_PlayerUpdateEvent_vftable;
    *reinterpret_cast<char**>((arg0 + 0x98)) = BSTEventSink_TravelMarkerStateChange_Event_vftable;
    *reinterpret_cast<char**>(arg0) = PipboyDataGroup_vftable;
    reinterpret_cast<void (*)(char*)>(imp_DeleteCriticalSection)((arg0 + 0x60));
    BSTEventSource_PipboyValueChangedEvent_dtor((arg0 + 0x8));
}
}   // namespace ns_PipboyMapData_dtor

// @f4 0x140c089c0
namespace ns_PipboyPerksData_dtor {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

struct HeapArray : BSTArrayHeapAllocator
{
    BSTArrayBase base;

    void Destroy()
    {
        if (data) {
            Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(this);
    }
};

struct Owner
{
    void* vtable;
    uint8_t unk08[0x58];
    CRITICAL_SECTION criticalSection;
    uint8_t unk88[0x10];
    void* eventSinkVtable;
    uint8_t unkA0[8];
    HeapArray firstArray;
    HeapArray secondArray;
};

void BSTEventSource_PipboyValueChangedEvent_dtor(void* subObject);

extern void* BSTEventSink_PerkValueEvents_PerkValueChangedEvent_vftable[];
extern void* PipboyDataGroup_vftable[];
extern void (*imp_DeleteCriticalSection)(CRITICAL_SECTION*);

void PipboyPerksData_dtor(Owner* obj)
{
    obj->secondArray.Destroy();
    obj->firstArray.Destroy();
    obj->eventSinkVtable = BSTEventSink_PerkValueEvents_PerkValueChangedEvent_vftable;
    obj->vtable = PipboyDataGroup_vftable;
    imp_DeleteCriticalSection(&obj->criticalSection);
    BSTEventSource_PipboyValueChangedEvent_dtor(&obj->unk08);
}
}   // namespace ns_PipboyPerksData_dtor

// @f4 0x140c08a80
namespace ns_PipboyPlayerInfoData_dtor {
void BSTEventSource_PipboyValueChangedEvent_dtor(char*);
extern char BSTEventSink_BGSInventoryListEvent_Event_vftable[];
extern char BSTEventSink_PlayerActiveEffectChanged_Event_vftable[];
extern char PipboyDataGroup_vftable[];
extern char BSTEventSink_ActorEquipManagerEvent_Event_vftable[];
extern char BSTEventSink_ActorValueEvents_ActorValueChangedEvent_vftable[];
extern char BSTEventSink_PerkValueEvents_PerkEntryUpdatedEvent_vftable[];
extern char BSTEventSink_BGSInventoryItemEvent_Event_vftable[];
extern char BSTEventSink_PlayerDifficultySettingChanged_Event_vftable[];
extern char BSTEventSink_PlayerUpdateEvent_vftable[];
extern char BSTEventSink_PlayerCharacterQuestEvent_Event_vftable[];
extern char BSTEventSink_LevelIncrease_Event_vftable[];
extern char BSTEventSink_PerkPointIncreaseEvent_vftable[];
extern char BSTEventSink_HourPassed_Event_vftable[];
extern char BSTEventSink_SPECIALMenuEvent_NameChangedEvent_vftable[];
extern void* imp_DeleteCriticalSection;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void PipboyPlayerInfoData_dtor(char* arg0)
{
    *reinterpret_cast<char**>(((arg0 + 0x60) + 0x98)) = BSTEventSink_PlayerDifficultySettingChanged_Event_vftable;
    *reinterpret_cast<char**>(((arg0 + 0x60) + 0x90)) = BSTEventSink_PlayerCharacterQuestEvent_Event_vftable;
    *reinterpret_cast<char**>(((arg0 + 0x60) + 0x88)) = BSTEventSink_PlayerActiveEffectChanged_Event_vftable;
    *reinterpret_cast<char**>(((arg0 + 0x60) + 0x80)) = BSTEventSink_BGSInventoryItemEvent_Event_vftable;
    *reinterpret_cast<char**>(((arg0 + 0x60) + 0x78)) = BSTEventSink_PlayerUpdateEvent_vftable;
    *reinterpret_cast<char**>(((arg0 + 0x60) + 0x70)) = BSTEventSink_SPECIALMenuEvent_NameChangedEvent_vftable;
    *reinterpret_cast<char**>(((arg0 + 0x60) + 0x68)) = BSTEventSink_HourPassed_Event_vftable;
    *reinterpret_cast<char**>(((arg0 + 0x60) + 0x60)) = BSTEventSink_PerkValueEvents_PerkEntryUpdatedEvent_vftable;
    *reinterpret_cast<char**>(((arg0 + 0x60) + 0x58)) = BSTEventSink_PerkPointIncreaseEvent_vftable;
    *reinterpret_cast<char**>(((arg0 + 0x60) + 0x50)) = BSTEventSink_LevelIncrease_Event_vftable;
    *reinterpret_cast<char**>(((arg0 + 0x60) + 0x48)) = BSTEventSink_ActorEquipManagerEvent_Event_vftable;
    *reinterpret_cast<char**>(((arg0 + 0x60) + 0x40)) = BSTEventSink_BGSInventoryListEvent_Event_vftable;
    *reinterpret_cast<char**>(((arg0 + 0x60) + 0x38)) = BSTEventSink_ActorValueEvents_ActorValueChangedEvent_vftable;
    *reinterpret_cast<char**>(((arg0 + 0x60) - 0x60)) = PipboyDataGroup_vftable;
    reinterpret_cast<void (*)(char*)>(imp_DeleteCriticalSection)((arg0 + 0x60));
    BSTEventSource_PipboyValueChangedEvent_dtor((arg0 + 0x8));
}
}   // namespace ns_PipboyPlayerInfoData_dtor

// @f4 0x140c08b50
namespace ns_PipboyQuestData_dtor {
void BSTEventSource_PipboyValueChangedEvent_dtor(char*);
void BSTScatterTableBase_dtor_PipboyDataManager_6(char*);
extern char PipboyDataGroup_vftable[];
extern char BSTEventSink_TESQuestEvent_Event_vftable[];
extern char BSTEventSink_PlayerCharacterQuestEvent_Event_vftable[];
extern void* imp_DeleteCriticalSection;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void PipboyQuestData_dtor(char* arg0)
{
    BSTScatterTableBase_dtor_PipboyDataManager_6((arg0 + 0xC0));
    *reinterpret_cast<char**>((arg0 + 0xA0)) = BSTEventSink_TESQuestEvent_Event_vftable;
    *reinterpret_cast<char**>((arg0 + 0x98)) = BSTEventSink_PlayerCharacterQuestEvent_Event_vftable;
    *reinterpret_cast<char**>(arg0) = PipboyDataGroup_vftable;
    reinterpret_cast<void (*)(char*)>(imp_DeleteCriticalSection)((arg0 + 0x60));
    BSTEventSource_PipboyValueChangedEvent_dtor((arg0 + 0x8));
}
}   // namespace ns_PipboyQuestData_dtor

// @f4 0x140c08bb0
namespace ns_PipboyRadioData_dtor {
void BSTEventSource_PipboyValueChangedEvent_dtor(char*);
extern char PipboyDataGroup_vftable[];
extern char BSTEventSink_RadioManager_PipboyFrequencyDetectionEvent_vftable[];
extern char BSTEventSink_RadioManager_PipboyRadioTuningEvent_vftable[];
extern void* imp_DeleteCriticalSection;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void PipboyRadioData_dtor(char* arg0)
{
    *reinterpret_cast<char**>(((arg0 + 0x60) + 0x40)) = BSTEventSink_RadioManager_PipboyRadioTuningEvent_vftable;
    *reinterpret_cast<char**>(((arg0 + 0x60) + 0x38)) = BSTEventSink_RadioManager_PipboyFrequencyDetectionEvent_vftable;
    *reinterpret_cast<char**>(((arg0 + 0x60) - 0x60)) = PipboyDataGroup_vftable;
    reinterpret_cast<void (*)(char*)>(imp_DeleteCriticalSection)((arg0 + 0x60));
    BSTEventSource_PipboyValueChangedEvent_dtor((arg0 + 0x8));
}
}   // namespace ns_PipboyRadioData_dtor

// @f4 0x140c08c00
namespace ns_PipboySpecialData_dtor {
void BSTEventSource_PipboyValueChangedEvent_dtor(char*);
extern char PipboyDataGroup_vftable[];
extern char BSTEventSink_ActorValueEvents_ActorValueChangedEvent_vftable[];
extern void* imp_DeleteCriticalSection;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void PipboySpecialData_dtor(char* arg0)
{
    *reinterpret_cast<char**>(((arg0 + 0x60) + 0x38)) = BSTEventSink_ActorValueEvents_ActorValueChangedEvent_vftable;
    *reinterpret_cast<char**>(((arg0 + 0x60) - 0x60)) = PipboyDataGroup_vftable;
    reinterpret_cast<void (*)(char*)>(imp_DeleteCriticalSection)((arg0 + 0x60));
    BSTEventSource_PipboyValueChangedEvent_dtor((arg0 + 0x8));
}
}   // namespace ns_PipboySpecialData_dtor

// @f4 0x140c08c40
namespace ns_PipboyStatsData_dtor {
void BSTEventSource_PipboyValueChangedEvent_dtor(char*);
void BSTScatterTableBase_dtor_PipboyDataManager_3(char*);
void BSTScatterTableBase_dtor_PipboyDataManager_8(char*);
extern char BSTEventSink_BGSInventoryListEvent_Event_vftable[];
extern char BSTEventSink_PlayerActiveEffectChanged_Event_vftable[];
extern char BSTEventSink_ConditionBoyEvent_vftable[];
extern char PipboyDataGroup_vftable[];
extern char BSTEventSink_ActorValueEvents_ActorValueChangedEvent_vftable[];
extern char BSTEventSink_BGSInventoryItemEvent_Event_vftable[];
extern char BSTEventSink_ActorItemEquipped_Event_vftable[];
extern void* imp_DeleteCriticalSection;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void PipboyStatsData_dtor(char* arg0)
{
    BSTScatterTableBase_dtor_PipboyDataManager_8((arg0 + 0x110));
    BSTScatterTableBase_dtor_PipboyDataManager_3((arg0 + 0xE0));
    *reinterpret_cast<char**>((arg0 + 0xC0)) = BSTEventSink_BGSInventoryItemEvent_Event_vftable;
    *reinterpret_cast<char**>((arg0 + 0xB8)) = BSTEventSink_ActorItemEquipped_Event_vftable;
    *reinterpret_cast<char**>((arg0 + 0xB0)) = BSTEventSink_ConditionBoyEvent_vftable;
    *reinterpret_cast<char**>((arg0 + 0xA8)) = BSTEventSink_PlayerActiveEffectChanged_Event_vftable;
    *reinterpret_cast<char**>((arg0 + 0xA0)) = BSTEventSink_BGSInventoryListEvent_Event_vftable;
    *reinterpret_cast<char**>((arg0 + 0x98)) = BSTEventSink_ActorValueEvents_ActorValueChangedEvent_vftable;
    *reinterpret_cast<char**>(arg0) = PipboyDataGroup_vftable;
    reinterpret_cast<void (*)(char*)>(imp_DeleteCriticalSection)((arg0 + 0x60));
    BSTEventSource_PipboyValueChangedEvent_dtor((arg0 + 0x8));
}
}   // namespace ns_PipboyStatsData_dtor

// @f4 0x140c08ce0
namespace ns_PipboyStatusData_dtor {
void BSTEventSource_PipboyValueChangedEvent_dtor(char*);
extern char BSTEventSink_BGSInventoryListEvent_Event_vftable[];
extern char BSTEventSink_MenuOpenCloseEvent_vftable[];
extern char BSTEventSink_VATSEvents_ModeChange_vftable[];
extern char BSTEventSink_UserEventEnabledEvent_vftable[];
extern char PipboyDataGroup_vftable[];
extern char BSTEventSink_PlayerLifeStateChanged_Event_vftable[];
extern char BSTEventSink_PlayerInDialogueChanged_Event_vftable[];
extern char BSTEventSink_LoadingStatusChanged_Event_vftable[];
extern void* imp_DeleteCriticalSection;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void PipboyStatusData_dtor(char* arg0)
{
    *reinterpret_cast<char**>(((arg0 + 0x60) + 0x68)) = BSTEventSink_UserEventEnabledEvent_vftable;
    *reinterpret_cast<char**>(((arg0 + 0x60) + 0x60)) = BSTEventSink_VATSEvents_ModeChange_vftable;
    *reinterpret_cast<char**>(((arg0 + 0x60) + 0x58)) = BSTEventSink_LoadingStatusChanged_Event_vftable;
    *reinterpret_cast<char**>(((arg0 + 0x60) + 0x50)) = BSTEventSink_BGSInventoryListEvent_Event_vftable;
    *reinterpret_cast<char**>(((arg0 + 0x60) + 0x48)) = BSTEventSink_MenuOpenCloseEvent_vftable;
    *reinterpret_cast<char**>(((arg0 + 0x60) + 0x40)) = BSTEventSink_PlayerInDialogueChanged_Event_vftable;
    *reinterpret_cast<char**>(((arg0 + 0x60) + 0x38)) = BSTEventSink_PlayerLifeStateChanged_Event_vftable;
    *reinterpret_cast<char**>(((arg0 + 0x60) - 0x60)) = PipboyDataGroup_vftable;
    reinterpret_cast<void (*)(char*)>(imp_DeleteCriticalSection)((arg0 + 0x60));
    BSTEventSource_PipboyValueChangedEvent_dtor((arg0 + 0x8));
}
}   // namespace ns_PipboyStatusData_dtor

// @f4 0x140c08d60
namespace ns_PipboyWorkshopData_dtor {
void BSTEventSource_PipboyValueChangedEvent_dtor(char*);
void BSTScatterTableBase_dtor_PipboyDataManager_2(char*);
void BSTScatterTableBase_dtor_PipboyDataManager_10(char*);
void BSTScatterTableBase_dtor_PipboyDataManager_11(char*);
extern char PipboyDataGroup_vftable[];
extern char BSTEventSink_ActorValueEvents_ActorValueChangedEvent_vftable[];
extern char BSTEventSink_Workshop_WorkshopModeEvent_vftable[];
extern void* imp_DeleteCriticalSection;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void PipboyWorkshopData_dtor(char* arg0)
{
    BSTScatterTableBase_dtor_PipboyDataManager_11((arg0 + 0x118));
    BSTScatterTableBase_dtor_PipboyDataManager_10((arg0 + 0xE8));
    BSTScatterTableBase_dtor_PipboyDataManager_2((arg0 + 0xB8));
    *reinterpret_cast<char**>((arg0 + 0xA0)) = BSTEventSink_Workshop_WorkshopModeEvent_vftable;
    *reinterpret_cast<char**>((arg0 + 0x98)) = BSTEventSink_ActorValueEvents_ActorValueChangedEvent_vftable;
    *reinterpret_cast<char**>(arg0) = PipboyDataGroup_vftable;
    reinterpret_cast<void (*)(char*)>(imp_DeleteCriticalSection)((arg0 + 0x60));
    BSTEventSource_PipboyValueChangedEvent_dtor((arg0 + 0x8));
}
}   // namespace ns_PipboyWorkshopData_dtor

// @f4 0x140c08dd0
namespace ns_BSTEventSink_scalar_deleting_dtor_PipboyDataManager {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace ActorValueEvents {
    struct ActorValueChangedEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UActorValueChangedEvent@ActorValueEvents@@@@)
template <>
class BSTEventSink<ActorValueEvents::ActorValueChangedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<ActorValueEvents::ActorValueChangedEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<ActorValueEvents::ActorValueChangedEvent>* object, unsigned int flags)
{
    object->BSTEventSink<ActorValueEvents::ActorValueChangedEvent>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_scalar_deleting_dtor_PipboyDataManager

// @f4 0x140c08e20
namespace ns_BSTEventSink_BGSActorCellEvent_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

struct BGSActorCellEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UBGSActorCellEvent@@@@)
template <>
class BSTEventSink<BGSActorCellEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BGSActorCellEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BGSActorCellEvent>* object, unsigned int flags)
{
    object->BSTEventSink<BGSActorCellEvent>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_BGSActorCellEvent_scalar_deleting_dtor

// @f4 0x140c08e70
namespace ns_BSTEventSink_scalar_deleting_dtor_PipboyDataManager_2 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace FavoriteMgr_Events {
    struct ComponentFavoriteEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UComponentFavoriteEvent@FavoriteMgr_Events@@@@)
template <>
class BSTEventSink<FavoriteMgr_Events::ComponentFavoriteEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<FavoriteMgr_Events::ComponentFavoriteEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<FavoriteMgr_Events::ComponentFavoriteEvent>* object, unsigned int flags)
{
    object->BSTEventSink<FavoriteMgr_Events::ComponentFavoriteEvent>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_scalar_deleting_dtor_PipboyDataManager_2

// @f4 0x140c08ec0
namespace ns_BSTEventSink_ActorEquipManagerEvent_Event_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace ActorEquipManagerEvent {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@ActorEquipManagerEvent@@@@)
template <>
class BSTEventSink<ActorEquipManagerEvent::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<ActorEquipManagerEvent::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<ActorEquipManagerEvent::Event>* object, unsigned int flags)
{
    object->BSTEventSink<ActorEquipManagerEvent::Event>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_ActorEquipManagerEvent_Event_scalar_deleting_dtor

// @f4 0x140c08f10
namespace ns_BSTEventSink_ActorItemEquipped_Event_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace ActorItemEquipped {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@ActorItemEquipped@@@@)
template <>
class BSTEventSink<ActorItemEquipped::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<ActorItemEquipped::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<ActorItemEquipped::Event>* object, unsigned int flags)
{
    object->BSTEventSink<ActorItemEquipped::Event>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_ActorItemEquipped_Event_scalar_deleting_dtor

// @f4 0x140c08f60
namespace ns_BSTEventSink_BGSInventoryItemEvent_Event_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace BGSInventoryItemEvent {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@BGSInventoryItemEvent@@@@)
template <>
class BSTEventSink<BGSInventoryItemEvent::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BGSInventoryItemEvent::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BGSInventoryItemEvent::Event>* object, unsigned int flags)
{
    object->BSTEventSink<BGSInventoryItemEvent::Event>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_BGSInventoryItemEvent_Event_scalar_deleting_dtor

// @f4 0x140c08fb0
namespace ns_BSTEventSink_CustomMarkerUpdate_Event_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace CustomMarkerUpdate {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@CustomMarkerUpdate@@@@)
template <>
class BSTEventSink<CustomMarkerUpdate::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<CustomMarkerUpdate::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<CustomMarkerUpdate::Event>* object, unsigned int flags)
{
    object->BSTEventSink<CustomMarkerUpdate::Event>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_CustomMarkerUpdate_Event_scalar_deleting_dtor
