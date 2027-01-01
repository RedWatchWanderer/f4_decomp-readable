// Functions of game/interface/menus/StartMenu_InputMapping in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <new>
#include "shared/BSTArrayIterator.h"
#include "shared/ManagedObject.h"
#include "shared/ScatterEntry.h"
#include "types/BSInputEventReceiver.h"
#include "types/StartMenuBase.h"
#include "BSFixedString.h"
#include "layout/BSResource_RHandleType_Entry_BSAnimationDBData.h"
#include "layout/BSResource_RHandleType_Entry_CpuBuffer.h"
#include "layout/Ptr_Movie.h"

// @f4 0x140bbf720  game/interface/menus/StartMenu_InputMapping.cpp:181
namespace ns_StartMenuBase_SendInputMappings {
// StartMenuBase_SendInputMappings: passes the call on to the object held at +0x40.
// src: reasoned (name unknown)
struct Movie {
    uint64_t unk00;  // 00

    void nsStartMenu_InputMapping_DoSendInputMappings();
};

struct StartMenuBase {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t MenuObj_pObjectInterface;  // 20
    uint64_t unk28;  // 28
    uint64_t MenuObj_mValue;  // 30
    uint64_t MenuObj_DataAux;  // 38
    Movie* pUIMovie;  // 40

    void StartMenuBase_SendInputMappings();
};

void StartMenuBase::StartMenuBase_SendInputMappings()
{
    pUIMovie->nsStartMenu_InputMapping_DoSendInputMappings();
}
}   // namespace ns_StartMenuBase_SendInputMappings

// @f4 0x140bbf730  game/interface/menus/StartMenu_InputMapping.cpp:188
namespace ns_StartMenuBase_StartRemapMode {
struct Value { char pad00[0x20]; };   // the members used here
struct StartMenuBase { char pad00[0x20]; Value MenuObj; layout::Ptr_Movie pUIMovie; };   // the members used here

void BSInputEventQueue_RestartTimeCount(char*, char*);
void Scaleform_RefCountImpl_AddRef(char*);
void Scaleform_GFx_Movie_Release(char*);
void Scaleform_GFx_Value_operator_assign(char*, char*);
extern char nsStartMenu_InputMapping_RemappingHandler_G[];
extern char nsStartMenu_InputMapping_RemappingHandler_G_EntryList_pObjectInterface[];
extern char nsStartMenu_InputMapping_RemappingHandler_G_MenuObj_pObjectInterface[];
extern char* nsStartMenu_InputMapping_RemappingHandler_G_spMoviePtr_pObject;
extern char* nsStartMenu_InputMapping_RemappingHandler_G_strRemapEventName;
extern char* BSTSingletonSDMBase_pinstanceS_BSInputEventQueue;

// src: PDB 1.10.155 (name); a short helper written out from its behaviour.
void StartMenuBase_StartRemapMode(StartMenuBase* self, char* astrRemapEventName, char* arEntryList)
{
    char* value1 = BSTSingletonSDMBase_pinstanceS_BSInputEventQueue;
    BSInputEventQueue_RestartTimeCount(value1, nsStartMenu_InputMapping_RemappingHandler_G);
    layout::Movie* value3 = self->pUIMovie.pObject;
    if (value3 != 0) {
        Scaleform_RefCountImpl_AddRef(reinterpret_cast<char*>(value3));
    }
    char* value6 = nsStartMenu_InputMapping_RemappingHandler_G_spMoviePtr_pObject;
    if (value6 != 0) {
        Scaleform_GFx_Movie_Release(value6);
    }
    nsStartMenu_InputMapping_RemappingHandler_G_spMoviePtr_pObject = reinterpret_cast<char*>(value3);
    nsStartMenu_InputMapping_RemappingHandler_G_strRemapEventName = astrRemapEventName;
    Scaleform_GFx_Value_operator_assign(nsStartMenu_InputMapping_RemappingHandler_G_EntryList_pObjectInterface, arEntryList);
    Scaleform_GFx_Value_operator_assign(nsStartMenu_InputMapping_RemappingHandler_G_MenuObj_pObjectInterface, (reinterpret_cast<char*>(&self->MenuObj)));
}
}   // namespace ns_StartMenuBase_StartRemapMode

// @f4 0x140bbf7d0  game/interface/menus/StartMenu_InputMapping.cpp:195
namespace ns_StartMenuBase_StopRemapMode {
extern "C" void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* a, void* b, void* c);
extern "C" void Scaleform_GFx_Movie_Release(void* p);
extern "C" void* nsStartMenu_InputMapping_RemappingHandler_G_spMoviePtr_pObject;
extern "C" uint32_t nsStartMenu_InputMapping_RemappingHandler_G_EntryList_Type;
extern "C" void* nsStartMenu_InputMapping_RemappingHandler_G_EntryList_pObjectInterface;
extern "C" void* nsStartMenu_InputMapping_RemappingHandler_G_EntryList_mValue_IValue;
extern "C" uint32_t nsStartMenu_InputMapping_RemappingHandler_G_MenuObj_Type;
extern "C" void* nsStartMenu_InputMapping_RemappingHandler_G_MenuObj_pObjectInterface;
extern "C" void* nsStartMenu_InputMapping_RemappingHandler_G_MenuObj_mValue_IValue;

extern "C" void StartMenuBase_StopRemapMode()
{
    void* rcx = nsStartMenu_InputMapping_RemappingHandler_G_spMoviePtr_pObject;
    if (rcx == nullptr) {
        return;
    }
    uint32_t eax = nsStartMenu_InputMapping_RemappingHandler_G_EntryList_Type;
    if ((unsigned char)((unsigned int)eax >> 6) & 1) {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(nsStartMenu_InputMapping_RemappingHandler_G_EntryList_pObjectInterface, &nsStartMenu_InputMapping_RemappingHandler_G_EntryList_pObjectInterface, nsStartMenu_InputMapping_RemappingHandler_G_EntryList_mValue_IValue);
        rcx = nsStartMenu_InputMapping_RemappingHandler_G_spMoviePtr_pObject;
        nsStartMenu_InputMapping_RemappingHandler_G_EntryList_pObjectInterface = nullptr;
    }
    uint32_t eax2 = nsStartMenu_InputMapping_RemappingHandler_G_MenuObj_Type;
    nsStartMenu_InputMapping_RemappingHandler_G_EntryList_Type = 0;
    if ((unsigned char)((unsigned int)eax2 >> 6) & 1) {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(nsStartMenu_InputMapping_RemappingHandler_G_MenuObj_pObjectInterface, &nsStartMenu_InputMapping_RemappingHandler_G_MenuObj_pObjectInterface, nsStartMenu_InputMapping_RemappingHandler_G_MenuObj_mValue_IValue);
        rcx = nsStartMenu_InputMapping_RemappingHandler_G_spMoviePtr_pObject;
        nsStartMenu_InputMapping_RemappingHandler_G_MenuObj_pObjectInterface = nullptr;
    }
    nsStartMenu_InputMapping_RemappingHandler_G_MenuObj_Type = 0;
    if (rcx != nullptr) {
        Scaleform_GFx_Movie_Release(rcx);
    }
    nsStartMenu_InputMapping_RemappingHandler_G_spMoviePtr_pObject = nullptr;
}
}   // namespace ns_StartMenuBase_StopRemapMode

// @f4 0x140bbf890  game/interface/menus/StartMenu_InputMapping.cpp:200
namespace ns_StartMenuBase_UpdateRemapMode {
extern unsigned char nsStartMenu_InputMapping_RemappingHandler_G[];
extern void* nsStartMenu_InputMapping_RemappingHandler_G_spMoviePtr_pObject;
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEventQueue;

void BSInputEventQueue_StartInputProcessing(void*, void*);
void BSInputEventQueue_RestartTimeCount(void*, void*);

void StartMenuBase_UpdateRemapMode()
{
    if (nsStartMenu_InputMapping_RemappingHandler_G_spMoviePtr_pObject != 0) {
        BSInputEventQueue_StartInputProcessing(BSTSingletonSDMBase_pinstanceS_BSInputEventQueue, nsStartMenu_InputMapping_RemappingHandler_G);
        BSInputEventQueue_RestartTimeCount(BSTSingletonSDMBase_pinstanceS_BSInputEventQueue, nsStartMenu_InputMapping_RemappingHandler_G);
    }
}
}   // namespace ns_StartMenuBase_UpdateRemapMode

// @f4 0x140bbf990  game/interface/menus/StartMenu_InputMapping.cpp:236
namespace ns_StartMenuBase_ResetControlsToDefaults {
void ControlMap_ClearRemappings(char*);
void BSFixedString_ctor_char(char*, const char*);
void atexit_atonexit(char*);
void ControlMap_RemapButton(char*, char*, uint32_t, uint32_t);
extern char atexit_UserEvents_QMove_MoveStr[];
extern char UserEvents_QMove_MoveStr[];
extern char* BSTSingletonSDMBase_pinstanceS_ControlMap;
extern uint32_t UserEvents_QMove_local_static_guard;
extern uint8_t bInvertMovementThumbstick_uValue_str;

// src: PDB 1.10.155 (name); a short helper written out from its behaviour.
void StartMenuBase_ResetControlsToDefaults(StartMenuBase* self)
{
    char* value1 = BSTSingletonSDMBase_pinstanceS_ControlMap;
    ControlMap_ClearRemappings(value1);
    uint8_t value3 = bInvertMovementThumbstick_uValue_str;
    if (value3 != 0) {
        uint32_t value4 = UserEvents_QMove_local_static_guard;
        if ((value4 & 1) == 0) {
            uint32_t value5 = value4 | 1;
            UserEvents_QMove_local_static_guard = value5;
            BSFixedString_ctor_char(UserEvents_QMove_MoveStr, "Move");
            atexit_atonexit(atexit_UserEvents_QMove_MoveStr);
        }
        char* value9 = BSTSingletonSDMBase_pinstanceS_ControlMap;
        uint32_t value10 = 0xC - 0xa;
        ControlMap_RemapButton(value9, UserEvents_QMove_MoveStr, value10, 0xC);
    }
    self->bControlsChanged = true;
}
}   // namespace ns_StartMenuBase_ResetControlsToDefaults

// @f4 0x140bbfa10  game/interface/menus/StartMenu_InputMapping.cpp:209

extern void* nsStartMenu_InputMapping_RemappingHandler_G_spMoviePtr_pObject;

bool StartMenuBase::QIsInRemapMode()
{
    return nsStartMenu_InputMapping_RemappingHandler_G_spMoviePtr_pObject != 0;
}


// @f4 0x140bbfc50  bsmain/BSQueuedResourceCollection.h:216
namespace ns_StartMenu_InputMapping_lambda_d2441e78_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool StartMenu_InputMapping_lambda_d2441e78_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_CpuBuffer* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_StartMenu_InputMapping_lambda_d2441e78_operator_call

// @f4 0x140bbfcd0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_StartMenu_InputMapping_lambda_d6659c28_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool StartMenu_InputMapping_lambda_d6659c28_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_BSAnimationDBData* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_StartMenu_InputMapping_lambda_d6659c28_operator_call

// @f4 0x140bbfd60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_StartMenu_InputMapping_lambda_c6a2f001_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool StartMenu_InputMapping_lambda_c6a2f001_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_StartMenu_InputMapping_lambda_c6a2f001_operator_call

// @f4 0x140bbfd80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_StartMenu_InputMapping_lambda_c6a2f001_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool StartMenu_InputMapping_lambda_c6a2f001_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_StartMenu_InputMapping_lambda_c6a2f001_helper_func_cdecl

// @f4 0x140bbfdd0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_StartMenu_InputMapping_lambda_4b7e0253_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool StartMenu_InputMapping_lambda_4b7e0253_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_StartMenu_InputMapping_lambda_4b7e0253_operator_call

// @f4 0x140bbfe20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_StartMenu_InputMapping_lambda_4b7e0253_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool StartMenu_InputMapping_lambda_4b7e0253_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_StartMenu_InputMapping_lambda_4b7e0253_helper_func_cdecl

// @f4 0x140bbfe80  bsdevices/ControlMap.h:51
namespace ns_ControlMap_ForEachRemappableEntry {
struct Entry
{
    uint32_t key;               // 0x00
    uint32_t pad04;
    uint32_t value;             // 0x08
    uint8_t flag;               // 0x0c
    uint8_t active;             // 0x0d
    uint8_t pad0e[10];
};

struct InputContext
{
    Entry* data;      // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10
    uint32_t pad14;

    Entry* begin() { return size == 0 ? 0 : data; }
    Entry* end() { return size == 0 ? 0 : data + size; }
};

struct InputMappingCollector
{
    char pad00[8];
    int eDevice;                  // 0x08
};

void nsStartMenu_InputMapping_InputMappingCollector_operator_call(InputMappingCollector* request, Entry* entry, uint32_t value, uint8_t flag);

struct ControlMap
{
    char pad00[8];
    InputContext* groups;    // 0x08

    void ControlMap_ForEachRemappableEntry(InputMappingCollector* request);
};

void ControlMap::ControlMap_ForEachRemappableEntry(InputMappingCollector* arFunc)
{
    InputContext& group = groups[arFunc->eDevice];
    Entry* it = group.begin();
    Entry* last = group.end();
    for (; it != last; ++it)
    {
        if (it->active)
            nsStartMenu_InputMapping_InputMappingCollector_operator_call(arFunc, it, it->value, it->flag);
    }
}
}   // namespace ns_ControlMap_ForEachRemappableEntry

// @f4 0x140bbff00  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSFixedString_BSTSetKeyValuePolicy {
struct BSTScatterTableEntry
{
    uint64_t Item;                     // 0x00
    BSTScatterTableEntry* pNext;        // 0x08: null when the slot is empty
};

struct BSTScatterTableKernel
{
    uint32_t pad00;
    uint32_t uiSize;                // 0x04: power of two
    char pad08[0x8];
    BSTScatterTableEntry* pTerminator;    // 0x10: end of a chain
};

void BSFixedString_operator_assign(void* dst, const void* src) throw();

inline BSTScatterTableEntry* Find(BSTScatterTableKernel* table, BSTScatterTableEntry* entries, uint32_t hash, const uint64_t* key)
{
    BSTScatterTableEntry* result = 0;
    if (entries)
    {
        BSTScatterTableEntry* entry = &entries[hash & (table->uiSize - 1)];
        if (entry && entry->pNext)
        {
            do
            {
                if (entry->Item == *key)
                {
                    result = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry && entry != table->pTerminator);
        }
    }
    return result;
}

bool BSTScatterTableKernel_GetAt_BSFixedString_BSTSetKeyValuePolicy(BSTScatterTableKernel* table, BSTScatterTableEntry* apTable, uint32_t auiHashValue, const uint64_t* aKey, void* aValue)
{
    BSTScatterTableEntry* found = Find(table, apTable, auiHashValue, aKey);
    bool result = found != 0;
    if (result)
        BSFixedString_operator_assign(aValue, &found->Item);
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSFixedString_BSTSetKeyValuePolicy

// @f4 0x140bbff70  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_ControlsRemappedEvent {
struct Manager {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager* BSTSingletonSDMBase_pinstanceS_EventSource_ControlsRemappedEvent;
extern Source* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ControlsRemappedEvent[];
Manager* BSTGlobalEvent_EventSource_ControlsRemappedEvent_ctor(void* storage, void* source);
void BSTEventSource_ControlsRemappedEvent_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_ControlsRemappedEvent(void* arEvent)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_EventSource_ControlsRemappedEvent;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ControlsRemappedEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ControlsRemappedEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->data);
        BSTSingletonSDMBase_pinstanceS_EventSource_ControlsRemappedEvent = manager;
    }
    BSTEventSource_ControlsRemappedEvent_Notify(manager->items, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_ControlsRemappedEvent

// @f4 0x140bbffc0  bscore/BSTScatterTable.h:527
namespace ns_BSTScatterTableKernel_SetAtIfNotPresent_BSFixedString_BSTSetKeyValuePolicy {
extern "C" {
void* __fastcall BSFixedString_ctor_2(void* dst, const void* src);
void* __fastcall BSTScatterTableKernel_GetNewEntry_BSFixedString_BSTSetKeyValuePolicy(void* table, void* entries);
void __fastcall BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
}

struct BSFixedString {
    const char* pData;
    __forceinline BSFixedString(const BSFixedString& o) { BSFixedString_ctor_2(this, &o); }
};
struct BSTScatterTableEntry {
    BSFixedString Item;
    BSTScatterTableEntry* pNext;
    __forceinline BSTScatterTableEntry(const BSFixedString& k, BSTScatterTableEntry* n) : Item(k), pNext(n) {}
};

struct BSTScatterTableKernel {
    uint32_t pad00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t pad0c;
    BSTScatterTableEntry* pTerminator;

    // src: PC_PDB_2019 0x140bbffc0
    int SetAtIfNotPresent(BSTScatterTableEntry* entries, uint32_t hash, const BSFixedString& key, const BSFixedString& val, void* functor);
};

int BSTScatterTableKernel::SetAtIfNotPresent(BSTScatterTableEntry* entries, uint32_t auiHashValue, const BSFixedString& aKey, const BSFixedString& aValue, void* arPreviousValueHandler) {
    (void)aValue;
    (void)arPreviousValueHandler;
    int result = 0;
    if (entries) {
        BSTScatterTableEntry* slot = &entries[(uiSize - 1) & auiHashValue];
        if (!slot->pNext) {
            new (slot) BSTScatterTableEntry(aKey, pTerminator);
            --uiFree;
            result = 1;
        } else {
            BSTScatterTableEntry* cur = slot;
            const char* k = aKey.pData;
            bool found = false;
            do {
                if (cur->Item.pData == k) {
                    found = true;
                    break;
                }
                cur = cur->pNext;
            } while (cur != pTerminator);
            if (found) {
                result = -1;
            } else {
                BSTScatterTableEntry* spare = reinterpret_cast<BSTScatterTableEntry*>(BSTScatterTableKernel_GetNewEntry_BSFixedString_BSTSetKeyValuePolicy(this, entries));
                if (spare) {
                    uint32_t homeHash;
                    BSCRC32_GenerateCRC_uint64(&homeHash, reinterpret_cast<uint64_t>(slot->Item.pData), 0);
                    BSTScatterTableEntry* home = &entries[(uiSize - 1) & homeHash];
                    if (slot == home) {
                        new (spare) BSTScatterTableEntry(aKey, slot->pNext);
                        slot->pNext = spare;
                    } else {
                        BSTScatterTableEntry* prev = home;
                        while (prev->pNext != slot) {
                            prev = prev->pNext;
                        }
                        memcpy_s(spare, sizeof(BSTScatterTableEntry), slot, sizeof(BSTScatterTableEntry));
                        prev->pNext = spare;
                        new (slot) BSTScatterTableEntry(aKey, pTerminator);
                    }
                    result = 1;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAtIfNotPresent_BSFixedString_BSTSetKeyValuePolicy

// @f4 0x140bc0110  bscore/BSTScatterTable.h:1098
namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_BSFixedString_BSTSetKeyValuePolicy_BSTScatterTableKernel {
// BSTScatterTableBase_SetAtIfNotPresentImpl_BSFixedString_BSTSetKeyValuePolicy_BSTScatterTableKernel: inserts a key and its value into a scatter table keyed by 64-bit values, growing the table while an
// attempt reports it full (0); the caller's out flag is passed on to each attempt. Returns whether the final attempt
// reported 1.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    return hash;
}

class TableValue;  // the value type, passed through by reference only

// A BSTScatterTable keyed by 64-bit values; a private stand-in until include/ has the type.
class BSTScatterTableBase
{
public:
    struct Entry;

    // Inserts into a table with room; 0 when it has none. The last argument is a one-byte out flag.
    uint32_t BSTScatterTableKernel_SetAtIfNotPresent_BSFixedString_BSTSetKeyValuePolicy(Entry* table, uint32_t hash, const uint64_t& key, const TableValue& value, bool& flag);
    void BSTScatterTableBase_Rehash_BSFixedString_BSTSetKeyValuePolicy();  // grows the table
    bool BSTScatterTableBase_SetAtIfNotPresentImpl_BSFixedString_BSTSetKeyValuePolicy_BSTScatterTableKernel(const uint64_t& key, const TableValue& value, bool& flag);

    unsigned char unknown000[0x20];
    Entry* pTable;
};

bool BSTScatterTableBase::BSTScatterTableBase_SetAtIfNotPresentImpl_BSFixedString_BSTSetKeyValuePolicy_BSTScatterTableKernel(const uint64_t& aKey, const TableValue& aValue, bool& arPreviousValue)
{
    uint32_t hash = HashKey(aKey);
    int iresult;
    while ((iresult = BSTScatterTableKernel_SetAtIfNotPresent_BSFixedString_BSTSetKeyValuePolicy(pTable, hash, aKey, aValue, arPreviousValue)) == 0)
        BSTScatterTableBase_Rehash_BSFixedString_BSTSetKeyValuePolicy();
    return iresult == 1;
}
}   // namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_BSFixedString_BSTSetKeyValuePolicy_BSTScatterTableKernel

// @f4 0x140bc02a0  game/interface/menus/GameMenuBase.h:34
struct OptionalByte
{
	unsigned char OptionalValue_AlignedBuffer;  // 00
	volatile bool OptionalValue_hasValue;    // 01

	OptionalByte* ControlsRemappedEvent_ctor(unsigned char a_value);
};

OptionalByte* OptionalByte::ControlsRemappedEvent_ctor(unsigned char a_value)
{
	OptionalValue_AlignedBuffer = a_value;
	OptionalValue_hasValue = true;
	return this;
}

// @f4 0x140bc02b0  game/interface/menus/StartMenu_InputMapping.cpp:34
namespace ns_nsStartMenu_InputMapping_InputMappingCollector_ctor {
struct InputMappingCollector;

struct InputMappingCollector
{
	unsigned __int64 rMovie;
	unsigned int eDevice;
	char pad0c[0x4];
	unsigned __int64 rEntryList;
	unsigned char bUsePCKey;
};

InputMappingCollector* nsStartMenu_InputMapping_InputMappingCollector_ctor(InputMappingCollector* apThis, unsigned __int64 arMovie, unsigned int aeDevice, unsigned __int64 arEntryList, bool abUsePCKey)
{
	apThis->rMovie = arMovie;
	apThis->eDevice = (unsigned int)aeDevice;
	apThis->bUsePCKey = (unsigned char)((unsigned char)abUsePCKey);
	apThis->rEntryList = arEntryList;
	return apThis;
}
}   // namespace ns_nsStartMenu_InputMapping_InputMappingCollector_ctor

// @f4 0x140bc02d0  game/interface/menus/StartMenu_InputMapping.cpp:109
namespace ns_nsStartMenu_InputMapping_RemapHandler_ctor {
struct RemapHandler
{
	void** pVtable;
	volatile unsigned int uiCurrInputTimeCount;
	char pad0c[0x4];
	volatile unsigned __int64 spMoviePtr;
	volatile unsigned __int64 strRemapEventName;
	volatile unsigned __int64 EntryList_pObjectInterface;
	volatile unsigned int EntryList_Type;
	char pad2c[0x14];
	volatile unsigned __int64 MenuObj_pObjectInterface;
	volatile unsigned int MenuObj_Type;
};
extern void* nsStartMenu_InputMapping_RemapHandler_vftable[];

RemapHandler* nsStartMenu_InputMapping_RemapHandler_ctor(RemapHandler* apThis)
{
	apThis->uiCurrInputTimeCount = 0xffffffff;
	apThis->pVtable = nsStartMenu_InputMapping_RemapHandler_vftable;
	apThis->spMoviePtr = 0;
	apThis->strRemapEventName = 0;
	apThis->EntryList_pObjectInterface = 0;
	apThis->EntryList_Type = 0;
	apThis->MenuObj_pObjectInterface = 0;
	apThis->MenuObj_Type = 0;
	return apThis;
}
}   // namespace ns_nsStartMenu_InputMapping_RemapHandler_ctor

// @f4 0x140bc0300  bscore/BSTArray.inl:1567
// Does nothing (an empty override or callback).
void BSTArrayConstIterator_BSTEventSink_ControlsRemappedEvent_dtor()
{
}

// @f4 0x140bc0310  bscore/BSTArray.inl:1567
// Does nothing (an empty override or callback).
void BSTArrayConstIterator_ControlMap_UserEventMapping_dtor()
{
}

// @f4 0x140bc0320  bscore/BSTArray.inl:1668
// Does nothing (an empty override or callback).
void BSTArrayIterator_BSTEventSink_ControlsRemappedEvent_dtor()
{
}

// @f4 0x140bc0330  bscore/BSTArray.inl:1668
// Does nothing (an empty override or callback).
void BSTArrayIterator_ControlMap_UserEventMapping_dtor()
{
}

// @f4 0x140bc0340
// An object with a flag at +0x1.  src: reasoned name
struct ControlsRemappedEvent {
    char unknown000[0x1];
    bool OptionalValue_hasValue;

    void ControlsRemappedEvent_dtor();
};

// Clears the flag if it is set.
void ControlsRemappedEvent::ControlsRemappedEvent_dtor()
{
    if (OptionalValue_hasValue)
        OptionalValue_hasValue = false;
}

// @f4 0x140bc03d0  Scaleform/src/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_GFx_Movie_operator_assign_StartMenu_InputMapping {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);
void Scaleform_GFx_Movie_Release(Object* object);
// A reference-counted pointer.  src: reasoned name
struct Scaleform_Ptr_Scaleform_GFx_Movie {
    Object* pObject;

    Scaleform_Ptr_Scaleform_GFx_Movie* Scaleform_Ptr_Scaleform_GFx_Movie_operator_assign_StartMenu_InputMapping(Object* other);
};

// Takes a reference to the new object and drops the old one.
Scaleform_Ptr_Scaleform_GFx_Movie* Scaleform_Ptr_Scaleform_GFx_Movie::Scaleform_Ptr_Scaleform_GFx_Movie_operator_assign_StartMenu_InputMapping(Object* psrc)
{
    if (psrc)
        Scaleform_RefCountImpl_AddRef(psrc);
    if (pObject)
        Scaleform_GFx_Movie_Release(pObject);
    pObject = psrc;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_Movie_operator_assign_StartMenu_InputMapping

// @f4 0x140bc0790  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedString_BSTSetKeyValuePolicy {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const void* key, uint32_t seed);
void BSFixedString_operator_assign(void* dest, void* entry);

struct HashEntry {
    const void* key;
    HashEntry* next;
};

struct BSTScatterTableBase {
    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    HashEntry* pTerminator;
    uint64_t unk18;
    HashEntry* pTable;
};

bool BSTScatterTableBase_GetAtImpl_BSFixedString_BSTSetKeyValuePolicy(BSTScatterTableBase* table, const BSFixedString* aKey, void* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, aKey->pData, 0);

    HashEntry* found = 0;
    HashEntry* buckets = table->pTable;
    if (buckets) {
        HashEntry* entry = &buckets[(table->uiSize - 1) & (uint64_t)hash];
        if (entry && entry->next) {
            do {
                if (entry->key == reinterpret_cast<void*>(aKey->pData)) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->pTerminator);
        }
    }

    bool result = found != 0;
    if (result)
        BSFixedString_operator_assign(aValue, found);

    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedString_BSTSetKeyValuePolicy

// @f4 0x140bc08f0  bscore/bstevent.h:207
namespace ns_BSTEventSource_ControlsRemappedEvent_Notify {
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
class BSTEventSource_ControlsRemappedEvent;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, BSTEventSource_ControlsRemappedEvent* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class BSTEventSource_ControlsRemappedEvent {
public:
    BSSpinLock mLock;
    BSTArray<UnknownSink*> pSinksA;
    BSTArray<UnknownSink*> pPendingRegistersA;
    BSTArray<UnknownSink*> pPendingUnregistersA;
    int8_t cNotifying;

    void BSTEventSource_ControlsRemappedEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void BSTEventSource_ControlsRemappedEvent::BSTEventSource_ControlsRemappedEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&mLock, nullptr);
    if (!cNotifying && pPendingRegistersA.size) {
        for (auto& sink : pPendingRegistersA) {
            if (pSinksA.GetItemIndex(sink) == (uint32_t)-1) {
                pSinksA.Add(sink);
            }
        }
        pPendingRegistersA.Clear();
    }
    ++cNotifying;
    for (auto& sink : pSinksA) {
        if (!pPendingUnregistersA.size || pPendingUnregistersA.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--cNotifying && pPendingUnregistersA.size) {
        for (auto& sink : pPendingUnregistersA) {
            uint32_t index = pSinksA.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                pSinksA.RemoveFast(index);
            }
        }
        pPendingUnregistersA.Clear();
    }
    mLock.Unlock();
}
}   // namespace ns_BSTEventSource_ControlsRemappedEvent_Notify

// @f4 0x140bc0e10  bscore/BSTScatterTable.h:1120
namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_BSFixedString_BSTSetKeyValuePolicy {
// Folds an eight-byte value into a CRC-32 hash, writing the result.
void BSCRC32_GenerateCRC_uint64(unsigned int* a_result, unsigned __int64 a_value, unsigned int a_seed);


// A scatter (open hash) table keyed by an eight-byte value, its entries at +0x20.
struct BSTScatterTableBase
{
	unsigned int m_unk00;                  // 00
	unsigned int uiSize;               // 04
	unsigned int uiFree;                   // 08
	unsigned int uiLastFree;                   // 0C
	ScatterEntry* pTerminator;    // 10
	void* m_unk18;                         // 18
	ScatterEntry* pTable;     // 20

	// Places the key in the entries: 0 when the table is full (the table is grown and the call repeated), 1 when
	// inserted, otherwise already present. The value and the flag are not read by this table kind.
	int BSTScatterTableKernel_SetAtIfNotPresent_BSFixedString_BSTSetKeyValuePolicy(ScatterEntry* a_entries, unsigned int a_hash, const unsigned __int64& a_key,
		void* a_value, bool* a_inserted);
	void BSTScatterTableBase_Rehash_BSFixedString_BSTSetKeyValuePolicy();  // grows the table

	bool BSTScatterTableBase_SetAtIfNotPresentImpl_BSFixedString_BSTSetKeyValuePolicy(const unsigned __int64& a_key, void* a_value);
};

// The key's CRC-32 hash.
inline unsigned int HashKey(const unsigned __int64& a_key)
{
	unsigned int hash;
	BSCRC32_GenerateCRC_uint64(&hash, a_key, 0);
	return hash;
}

// Inserts the key with its value, growing the table while it is full; true when the key was new.
bool BSTScatterTableBase::BSTScatterTableBase_SetAtIfNotPresentImpl_BSFixedString_BSTSetKeyValuePolicy(const unsigned __int64& aKey, void* aValue)
{
	unsigned int hash = HashKey(aKey);
	bool functor;
	int result;
	while ((result = BSTScatterTableKernel_SetAtIfNotPresent_BSFixedString_BSTSetKeyValuePolicy(pTable, hash, aKey, aValue, &functor)) == 0)
		BSTScatterTableBase_Rehash_BSFixedString_BSTSetKeyValuePolicy();
	return result == 1;
}
}   // namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_BSFixedString_BSTSetKeyValuePolicy

// @f4 0x140bc0eb0  game/interface/menus/StartMenu_InputMapping.cpp:115
namespace ns_nsStartMenu_InputMapping_RemapHandler_StartRemapMode {
namespace Scaleform
{
class RefCountVImpl
{
public:
    void Scaleform_RefCountImpl_AddRef() throw();       // AddRef
    void* vtable;
    int32_t refCount;
};

namespace GFx
{
class Movie : public RefCountVImpl
{
public:
    void Release() throw();
    void* pad[2];
};

class Value
{
public:
    const Value& operator=(const Value& other) throw();

    void* pObjectInterface;     // 0x00
    uint32_t Type;              // 0x08
    uint64_t mValue;            // 0x10
    uint64_t DataAux;           // 0x18
};
}

template <class C>
class Ptr
{
public:
    Ptr& operator=(C* other) throw()
    {
        if (other)
            other->Scaleform_RefCountImpl_AddRef();
        if (pObject)
            pObject->Release();
        pObject = other;
        return *this;
    }

    C* pObject;
};
}


namespace nsStartMenu_InputMapping
{
class RemapHandler : public BSInputEventReceiver
{
public:
    void StartRemapMode(Scaleform::GFx::Movie& arMovie, Scaleform::GFx::Value& arMenuObj, const char* astrRemapEventName, Scaleform::GFx::Value& arEntryList);

    Scaleform::Ptr<Scaleform::GFx::Movie> spMoviePtr;   // 0x10
    const char* strRemapEventName;                      // 0x18
    Scaleform::GFx::Value EntryList;                    // 0x20
    Scaleform::GFx::Value MenuObj;                      // 0x40
};

// src: PC_PDB_2019 0x140bc0eb0
void RemapHandler::StartRemapMode(Scaleform::GFx::Movie& arMovie, Scaleform::GFx::Value& arMenuObj, const char* astrRemapEventName, Scaleform::GFx::Value& arEntryList)
{
    spMoviePtr = &arMovie;
    strRemapEventName = astrRemapEventName;
    EntryList = arEntryList;
    MenuObj = arMenuObj;
}
}
}   // namespace ns_nsStartMenu_InputMapping_RemapHandler_StartRemapMode

// @f4 0x140bc0f30  game/interface/menus/StartMenu_InputMapping.cpp:124
namespace ns_nsStartMenu_InputMapping_RemapHandler_StopRemapMode {
namespace Scaleform
{
    template <class T>
    class Ptr
    {
    public:
        T* pObject;

        T* operator=(T* p)
        {
            if (p) p->AddRef();
            if (pObject) pObject->Release();
            pObject = p;
            return pObject;
        }
    };

    namespace GFx
    {
        class Movie
        {
        public:
            void AddRef();
            void Release();
        };

        class Value
        {
        public:
            enum ValueType
            {
                VT_Undefined = 0x00,
                VTC_ManagedBit = 0x40
            };

            class ObjectInterface
            {
            public:
                void ObjectRelease(Value* pval, void* pdata);
                void ObjectAddRef(Value* pval, void* pdata);
            };

            ObjectInterface* pObjectInterface;
            ValueType Type;
            void* mValue;
            uint64_t DataAux;

            Value() : pObjectInterface(0), Type(VT_Undefined) {}

            bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

            void ReleaseManagedValue()
            {
                pObjectInterface->ObjectRelease(this, mValue);
                pObjectInterface = 0;
            }

            void ChangeType(ValueType type)
            {
                if (IsManagedValue())
                    ReleaseManagedValue();
                Type = type;
            }

            void SetUndefined()
            {
                ChangeType(VT_Undefined);
            }
        };
    }
}

namespace nsStartMenu_InputMapping
{
    class BSInputEventReceiver
    {
    public:
        uint64_t unk00;
        uint64_t unk08;
    };

    class RemapHandler : public BSInputEventReceiver
    {
    public:
        Scaleform::Ptr<Scaleform::GFx::Movie> spMoviePtr;
        const char* strRemapEventName;
        Scaleform::GFx::Value EntryList;
        Scaleform::GFx::Value MenuObj;

        void StopRemapMode();
    };

    // src: PC_PDB_2019 0x140bc0f30
    void RemapHandler::StopRemapMode()
    {
        if (spMoviePtr.pObject)
        {
            EntryList.SetUndefined();
            MenuObj.SetUndefined();
            spMoviePtr = nullptr;
        }
    }
}
}   // namespace ns_nsStartMenu_InputMapping_RemapHandler_StopRemapMode

// @f4 0x142a8aec0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_StartMenu_InputMapping {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_StartMenu_InputMapping();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_StartMenu_InputMapping() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_StartMenu_InputMapping);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_StartMenu_InputMapping

// @f4 0x142a8aef0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_StartMenu_InputMapping()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a8af00  bsresource/BSResourceEntryDB.h:534
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// Original: dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity'. src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}

// @f4 0x142a8af50  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_StartMenu_InputMapping {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_StartMenu_InputMapping();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_StartMenu_InputMapping()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_StartMenu_InputMapping);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_StartMenu_InputMapping

// @f4 0x142a8af60  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_StartMenu_InputMapping {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_StartMenu_InputMapping();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_StartMenu_InputMapping()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_StartMenu_InputMapping);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_StartMenu_InputMapping

// @f4 0x142a8af70  game/interface/menus/StartMenu_InputMapping.cpp:28
namespace ns_init_nsStartMenu_InputMapping_CurrentMappingsA {
void atexit_atonexit(void (*)());
void atexit_nsStartMenu_InputMapping_CurrentMappingsA();

void init_nsStartMenu_InputMapping_CurrentMappingsA()
{
    atexit_atonexit(atexit_nsStartMenu_InputMapping_CurrentMappingsA);
}
}   // namespace ns_init_nsStartMenu_InputMapping_CurrentMappingsA

// @f4 0x142a8af80  bsanimation/BSSubGraphDataTypes.h:71
extern uint8_t EmptyIdentifierSC_StartMenu_InputMapping[];
extern void* SubgraphIdentifier_ctor_uint64(void* object, void* value);

// Static initializer: constructs the global holder with a null value.
void init_SubgraphDataUtils_EmptyIdentifierSC_StartMenu_InputMapping()
{
    SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_StartMenu_InputMapping, 0);
}

// @f4 0x142a8af90  game/interface/menus/StartMenu_InputMapping.cpp:175
namespace ns_init_nsStartMenu_InputMapping_RemappingHandler_G {
void atexit_atonexit(void (*)());
void atexit_nsStartMenu_InputMapping_RemappingHandler_G();

void init_nsStartMenu_InputMapping_RemappingHandler_G()
{
    atexit_atonexit(atexit_nsStartMenu_InputMapping_RemappingHandler_G);
}
}   // namespace ns_init_nsStartMenu_InputMapping_RemappingHandler_G

// @f4 0x142bd02c0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_StartMenu_InputMapping {
struct NiRefObject {
    virtual void Destroy();
    virtual void DeleteThis();

    long m_uiRefCount;

    void Release() {
        const uint32_t remaining = _InterlockedExchangeAdd(&m_uiRefCount, -1) - 1;
        if (!(remaining & 0x3ff)) {
            DeleteThis();
        }
    }
};

struct ObjectHandleSlot {
    NiRefObject* object;
    uint32_t generation;
    uint32_t nextFreeSlot;
};

const int32_t HandleSlotCount = 1 << 21;
extern ObjectHandleSlot BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[HandleSlotCount];

void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_StartMenu_InputMapping() {
    int32_t index = HandleSlotCount - 1;
    ObjectHandleSlot* slot = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + HandleSlotCount;
    do {
        NiRefObject* object = (--slot)->object;
        if (object) {
            object->Release();
        }
    } while (--index >= 0);
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_StartMenu_InputMapping

// @f4 0x142bd0320
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_StartMenu_InputMapping {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::Entr...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_StartMenu_InputMapping()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_StartMenu_InputMapping

// @f4 0x142bd0330
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_StartMenu_InputMapping {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BS...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_StartMenu_InputMapping()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_StartMenu_InputMapping

// @f4 0x142bd0340
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'nsStartMenu_InputMapping::CurrentMappingsA'

extern char nsStartMenu_InputMapping_CurrentMappingsA_at_8;
void BSTScatterTableBase_dtor_BSFixedString_BSTSetKeyValuePolicy(void *object);

void atexit_nsStartMenu_InputMapping_CurrentMappingsA() { BSTScatterTableBase_dtor_BSFixedString_BSTSetKeyValuePolicy(&nsStartMenu_InputMapping_CurrentMappingsA_at_8); }

// @f4 0x142bd0350
namespace ns_atexit_nsStartMenu_InputMapping_RemappingHandler_G {
extern uint32_t nsStartMenu_InputMapping_RemappingHandler_G_EntryList_Type;
extern uint32_t nsStartMenu_InputMapping_RemappingHandler_G_MenuObj_Type;
extern void* nsStartMenu_InputMapping_RemappingHandler_G_spMoviePtr_pObject;
extern void* nsStartMenu_InputMapping_RemappingHandler_G_EntryList_pObjectInterface;
extern void* nsStartMenu_InputMapping_RemappingHandler_G_EntryList_mValue_IValue;
extern void* nsStartMenu_InputMapping_RemappingHandler_G_MenuObj_pObjectInterface;
extern void* nsStartMenu_InputMapping_RemappingHandler_G_MenuObj_mValue_IValue;

void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* item, void** holder, void* context);
void Scaleform_GFx_Movie_Release(void* item);

void atexit_nsStartMenu_InputMapping_RemappingHandler_G()
{
    if (((uint8_t)(nsStartMenu_InputMapping_RemappingHandler_G_MenuObj_Type >> 6) & 1) != 0)
    {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(nsStartMenu_InputMapping_RemappingHandler_G_MenuObj_pObjectInterface, &nsStartMenu_InputMapping_RemappingHandler_G_MenuObj_pObjectInterface, nsStartMenu_InputMapping_RemappingHandler_G_MenuObj_mValue_IValue);
        nsStartMenu_InputMapping_RemappingHandler_G_MenuObj_pObjectInterface = 0;
    }

    uint32_t flags = nsStartMenu_InputMapping_RemappingHandler_G_EntryList_Type;
    nsStartMenu_InputMapping_RemappingHandler_G_MenuObj_Type = 0;

    if (((uint8_t)(flags >> 6) & 1) != 0)
    {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(nsStartMenu_InputMapping_RemappingHandler_G_EntryList_pObjectInterface, &nsStartMenu_InputMapping_RemappingHandler_G_EntryList_pObjectInterface, nsStartMenu_InputMapping_RemappingHandler_G_EntryList_mValue_IValue);
        nsStartMenu_InputMapping_RemappingHandler_G_EntryList_pObjectInterface = 0;
    }

    void* remaining = nsStartMenu_InputMapping_RemappingHandler_G_spMoviePtr_pObject;
    nsStartMenu_InputMapping_RemappingHandler_G_EntryList_Type = 0;

    if (remaining != 0)
        Scaleform_GFx_Movie_Release(remaining);
}
}   // namespace ns_atexit_nsStartMenu_InputMapping_RemappingHandler_G
