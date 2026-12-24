// Functions of game/interface/hud/HUDEvents in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiPoint3.h"

// @f4 0x140a2df00
namespace ns_ShowHUDMessageEvent_ctor_char {
extern "C" void BSFixedString_ctor_char(void* self, const char* str);

struct Cls {
    void* field00;
    void* field08;
    uint8_t field10;
    uint8_t field11;
    uint8_t field12;
};

extern "C" Cls* ShowHUDMessageEvent_ctor_char(Cls* self, const char* a, const char* b, uint8_t c, uint8_t d, uint8_t e)
{
    BSFixedString_ctor_char(self, a);
    BSFixedString_ctor_char(&self->field08, b);
    self->field11 = d;
    self->field10 = c;
    self->field12 = e;
    return self;
}
}   // namespace ns_ShowHUDMessageEvent_ctor_char

// @f4 0x140a2df60
namespace ns_ThrottleMessageData_ctor_BSFixedString {
// src: modding community (BSFixedString: one pooled string handle).
struct PooledStringHandle {
    void* handle;  // 00
};

void BSFixedString_ctor_2(PooledStringHandle* string, const char* text);  // BSFixedString's constructor from text
extern uint32_t uHUDMessageThrottleTimeMS_uValue_str;  // the current tick count, in milliseconds

// src: reasoned name. A named timer: its name, two times in seconds and a started flag.
struct NamedTimer {
    PooledStringHandle name;  // 00
    float start;              // 08
    float last;               // 0C
    bool started;             // 10
};

// src: reasoned name. Names the timer and starts it at the current time.
NamedTimer* ThrottleMessageData_ctor_BSFixedString(NamedTimer* timer, const char* name)
{
    BSFixedString_ctor_2(&timer->name, name);
    float now = (float)(uint64_t)uHUDMessageThrottleTimeMS_uValue_str * 0.001f;
    timer->started = true;
    timer->start = now;
    timer->last = now;
    return timer;
}
}   // namespace ns_ThrottleMessageData_ctor_BSFixedString

// @f4 0x140a2dfb0
namespace ns_ThrottleMessageData_ctor_uint {
// src: reasoned name. A name with a pair of equal floats and a flag.
struct NamedScale {
    void* name;     // 00
    float first;    // 08
    float second;   // 0C
    bool present;   // 10
};

extern float real_3a83126f;  // the scale per unit

void BSFixedString_ctor_2(void* name, const void* source);  // builds the name

// src: reasoned name (a constructor, written out). Builds the name, scales the count into both floats and marks
// the value present; returns the object.
NamedScale* ThrottleMessageData_ctor_uint(NamedScale* object, const void* source, uint32_t count)
{
    BSFixedString_ctor_2(&object->name, source);
    object->present = true;
    float scaled = static_cast<float>(count) * real_3a83126f;
    object->first = scaled;
    object->second = scaled;
    return object;
}
}   // namespace ns_ThrottleMessageData_ctor_uint

// @f4 0x140a2e010
namespace ns_HUDEvents_lambda_a23e9f01_operator_call {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool HUDEvents_lambda_a23e9f01_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_HUDEvents_lambda_a23e9f01_operator_call

// @f4 0x140a2e090
namespace ns_HUDEvents_lambda_1ac5cfe5_operator_call {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool HUDEvents_lambda_1ac5cfe5_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_HUDEvents_lambda_1ac5cfe5_operator_call

// @f4 0x140a2e120
namespace ns_HUDEvents_lambda_0bec3b8c_operator_call {
struct ResourceEntry
{
    void* unk00;
    uint32_t unk08;
    volatile uint32_t flags;

    uint32_t GetState() const { return flags & 0x70000000; }
};

struct ResourceLoader
{
    void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(ResourceEntry* entry);
};

struct ResourceManager
{
    // The loader is embedded at +0x100; the fields before it are not used here.
    ResourceLoader* GetLoader() { return reinterpret_cast<ResourceLoader*>(reinterpret_cast<uint8_t*>(this) + 0x100); }

    // Hands the entry to the loader and returns the entry's resulting state.
    uint32_t Process(ResourceEntry* entry)
    {
        GetLoader()->BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(entry);
        return entry->GetState();
    }
};

extern ResourceManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

struct PendingVisitor
{
    bool HUDEvents_lambda_0bec3b8c_operator_call(ResourceEntry*& entry);
};

// Visitor step: entries in state 1 or 2 are handed to the manager's loader; always continues.
bool PendingVisitor::HUDEvents_lambda_0bec3b8c_operator_call(ResourceEntry*& entry)
{
    ResourceEntry* current = entry;
    ResourceManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t state = current->GetState();
    if (state == 0x10000000 || state == 0x20000000)
        manager->Process(current);
    return true;
}
}   // namespace ns_HUDEvents_lambda_0bec3b8c_operator_call

// @f4 0x140a2e170
namespace ns_HUDEvents_lambda_0bec3b8c_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDEvents_lambda_0bec3b8c_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_HUDEvents_lambda_0bec3b8c_helper_func_cdecl

// @f4 0x140a2e1f0
namespace ns_HUDEvents_lambda_897fbd0c_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool HUDEvents_lambda_897fbd0c_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_HUDEvents_lambda_897fbd0c_operator_call

// @f4 0x140a2e210
namespace ns_HUDEvents_lambda_897fbd0c_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool HUDEvents_lambda_897fbd0c_helper_func_cdecl(void* object) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, object);
    return true;
}
}   // namespace ns_HUDEvents_lambda_897fbd0c_helper_func_cdecl

// @f4 0x142a79cb0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_HUDEvents {
extern unsigned char EmptyIdentifierSC_HUDEvents[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_HUDEvents()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_HUDEvents, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_HUDEvents

// @f4 0x142bc8930
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDEvents {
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
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDEvents()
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDEvents
