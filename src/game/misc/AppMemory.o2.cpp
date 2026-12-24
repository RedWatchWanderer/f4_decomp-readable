// Functions of game/misc/AppMemory in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include "havok_base.h"
#include <intrin.h>

// @f4 0x140d0b160
namespace ns_MemoryManager_RegisterMemoryManager {
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

struct Part;
struct Holder;

extern Holder* NiStaticDataManager_ms_pkInitOptions;

Part* BSNiAllocator_ctor(void* memory);
Holder* NiInitOptions_ctor(void* memory, Part* part);
void NiMemManager_SDMInit();

static inline Part* CreatePart()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 8, 0, false);
    return memory ? BSNiAllocator_ctor(memory) : 0;
}

void MemoryManager_RegisterMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x10, 0, false);
    NiStaticDataManager_ms_pkInitOptions = memory ? NiInitOptions_ctor(memory, CreatePart()) : 0;
    NiMemManager_SDMInit();
}
}   // namespace ns_MemoryManager_RegisterMemoryManager

// @f4 0x140d0b230
namespace ns_MemoryManager_SpecifyPools {
void MemoryManager_CreatePoolStore(void*, int, int);

void MemoryManager_SpecifyPools(void* apArg1)
{
    MemoryManager_CreatePoolStore(apArg1, 0x40000000, 0x400000);
}
}   // namespace ns_MemoryManager_SpecifyPools

// @f4 0x140d0b250
namespace ns_MemoryManager_ProcessMemoryProblemImpl {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

class IMemoryHeap;

class MemoryManagerFields {
public:
    bool bInitialized;
    unsigned short iNumHeaps, iNumPhysicalHeaps;
    IMemoryHeap** ppHeaps;
    bool* pAllowOtherContextAllocs;
    IMemoryHeap* pHeapsByContextA[127];
    struct ThreadScrapHeap* pThreadScrapHeap;
    IMemoryHeap** ppPhysicalHeaps;
    IMemoryHeap* pBigAllocHeap;
    IMemoryHeap* pEmergencyHeap;
    class BSSmallBlockAllocator* pSmallBlockAllocator;
    struct CompactingStoreData* pCompactingStore;
    IMemoryHeap* pExternalHavokAllocator;
    bool bSpecialHeaps, bAllowPoolUse;
    unsigned iSysAllocBytes, iMallocBytes, iAlignmentForPools;
    unsigned iMainThreadMemoryProblemPassSignal;
};

struct VisibleActorArray : BSTArrayHeapAllocator, BSTArrayBase {};
class Main {
public:
    virtual ~Main();
    VisibleActorArray sortedVisibleHighActorsA;
    unsigned uiLocalMapRenderDelay;
    bool bQuitGame, bResetGame, bFullReset, bGameActive, bOnIdle, bReloadContent, bFreezeTime, bFreezeNextFrame;
    void* hWnd;
    void* hInstance;
    unsigned iThreadID;
};
extern Main* appMain_2;
class TES {
public:
    void CleanUpUnusedTextures(bool);
    bool ClearOldestBufferedCell();
    void PurgeBufferedCells();
};
extern TES* tes_2;
class BSFaceGenManager { public: void UnloadAllCachedFaceGenData(); };
extern BSFaceGenManager* BSTSingletonSDMBase_pinstanceS_24;
namespace BSFaceGenDB { void FlushReleases(bool); }
namespace BGSCombinedCellGeometryDB { void PurgeCache(bool); }
namespace DeferredDeleter { void EnableDeferredDeleter(bool); void DeleteAll(); }
class NiObjectGarbage { public: static void ClearAll(bool); };
namespace BShkbHkxDB { void PurgeCache(bool); }
namespace BSTextureDB { void CacheClear(bool); }
class BSScaleformFileOpener { public: static void FlushReleases(bool); };
class bhkWorld { public: static void GarbageCollectHavokMemory(); };
extern void MemoryManager_CleanPools(MemoryManager*);
extern void MemoryManager_CleanCompactingStore(MemoryManager*, bool);
extern __declspec(thread) unsigned BGSSaveLoadGame_iThreadSpecificFlags;
extern __declspec(thread) unsigned ioutofmempasses;


template<size_t StreamerBytes>
struct EntryDatabaseBase {
    void* pRootLocation;
    unsigned ResourcePriorityBase;
    bool bAllowDeadLoadSkipping;
    __declspec(align(128)) unsigned char ECache[128];
    unsigned char EStreamer[StreamerBytes];
    struct QueueStorage { void* firstBucketHead; } ReleaseQueue;
};
template<size_t StreamerBytes>
struct EntryDatabase {
    unsigned char entryInterface[208];
    EntryDatabaseBase<StreamerBytes> entries;
};
extern EntryDatabase<0x88500>* BSTSingletonSDMBase_pinstanceS_4;
extern void BSResource_EntryBucketQueue_Process_lambda_73303f84(EntryDatabaseBase<0x88500>::QueueStorage*, EntryDatabaseBase<0x88500>**);
extern EntryDatabase<0x22500>* BSTSingletonSDMBase_pinstanceS_95;
extern void BSResource_EntryBucketQueue_Process_lambda_d9da564e(EntryDatabaseBase<0x22500>::QueueStorage*, EntryDatabaseBase<0x22500>**);
extern EntryDatabase<0x14500>* BSTSingletonSDMBase_pinstanceS_94;
extern void BSResource_EntryBucketQueue_Process_lambda_9cdad771(EntryDatabaseBase<0x14500>::QueueStorage*, EntryDatabaseBase<0x14500>**);
extern EntryDatabase<0x13500>* BSTSingletonSDMBase_pinstanceS_96;
extern void BSResource_EntryBucketQueue_Process_lambda_5244bc72(EntryDatabaseBase<0x13500>::QueueStorage*, EntryDatabaseBase<0x13500>**);
extern EntryDatabase<0x2500>* BSTSingletonSDMBase_pinstanceS_97;
extern void BSResource_EntryBucketQueue_Process_lambda_b4a8d88a(EntryDatabaseBase<0x2500>::QueueStorage*, EntryDatabaseBase<0x2500>**);
extern EntryDatabase<0x2500>* BSTSingletonSDMBase_pinstanceS_22;
extern void BSResource_EntryBucketQueue_Process_lambda_7921a9f8(EntryDatabaseBase<0x2500>::QueueStorage*, EntryDatabaseBase<0x2500>**);

// src: PC_PDB_2019 0x140d0b250
unsigned MemoryManager_ProcessMemoryProblemImpl(MemoryManagerFields* manager, IMemoryHeap*, int aiMemoryPass, bool* apbAllowSystemAllocs)
{
    bool mainThread;
    if (appMain_2) {
        mainThread = GetCurrentThreadId() == appMain_2->iThreadID;
    } else {
        mainThread = true;
        aiMemoryPass = 6;
    }

    switch (aiMemoryPass) {
    case 0:
        ioutofmempasses = 0;
        if (mainThread)
            tes_2->CleanUpUnusedTextures(false);
        break;
    case 2:
        BSTSingletonSDMBase_pinstanceS_24->UnloadAllCachedFaceGenData();
        BSFaceGenDB::FlushReleases(true);
        break;
    case 5: {
        BGSCombinedCellGeometryDB::PurgeCache(true);
        if (!mainThread)
            break;
        bool wasDisabled = (BGSSaveLoadGame_iThreadSpecificFlags & 1) == 0;
        BGSSaveLoadGame_iThreadSpecificFlags &= ~1u;
        DeferredDeleter::EnableDeferredDeleter(false);
        if (tes_2->ClearOldestBufferedCell())
            aiMemoryPass = 4;
        else
            tes_2->PurgeBufferedCells();
        tes_2->CleanUpUnusedTextures(false);
        DeferredDeleter::EnableDeferredDeleter(true);
        if (!wasDisabled)
            BGSSaveLoadGame_iThreadSpecificFlags |= 1;
        else
            BGSSaveLoadGame_iThreadSpecificFlags &= ~1u;
    }
    case 4:
        if (hkMemoryRouter::getInstancePtr())
            DeferredDeleter::DeleteAll();
    case 3:
        if (hkMemoryRouter::getInstancePtr()) {
            NiObjectGarbage::ClearAll(true);
            {
                auto* database = &BSTSingletonSDMBase_pinstanceS_4->entries;
                auto* queue = &database->ReleaseQueue;
                for (size_t remaining = 512; remaining; --remaining)
                    BSResource_EntryBucketQueue_Process_lambda_73303f84(queue, &database);
            }
            BShkbHkxDB::PurgeCache(true);
            {
                auto* database = &BSTSingletonSDMBase_pinstanceS_95->entries;
                auto* queue = &database->ReleaseQueue;
                for (size_t remaining = 128; remaining; --remaining)
                    BSResource_EntryBucketQueue_Process_lambda_d9da564e(queue, &database);
            }
            {
                auto* database = &BSTSingletonSDMBase_pinstanceS_94->entries;
                auto* queue = &database->ReleaseQueue;
                for (size_t remaining = 128; remaining; --remaining)
                    BSResource_EntryBucketQueue_Process_lambda_9cdad771(queue, &database);
            }
            {
                auto* database = &BSTSingletonSDMBase_pinstanceS_96->entries;
                auto* queue = &database->ReleaseQueue;
                for (size_t remaining = 128; remaining; --remaining)
                    BSResource_EntryBucketQueue_Process_lambda_5244bc72(queue, &database);
            }
        }
        BSFaceGenDB::FlushReleases(true);
        BSTextureDB::CacheClear(false);
        BSScaleformFileOpener::FlushReleases(true);
        {
            auto* database = &BSTSingletonSDMBase_pinstanceS_97->entries;
            auto* queue = &database->ReleaseQueue;
            for (size_t remaining = 128; remaining; --remaining)
                BSResource_EntryBucketQueue_Process_lambda_b4a8d88a(queue, &database);
        }
        {
            auto* database = &BSTSingletonSDMBase_pinstanceS_22->entries;
            auto* queue = &database->ReleaseQueue;
            for (size_t remaining = 2; remaining; --remaining)
                BSResource_EntryBucketQueue_Process_lambda_7921a9f8(queue, &database);
        }
        bhkWorld::GarbageCollectHavokMemory();
        MemoryManager_CleanPools(&MemoryManager::Instance());
        MemoryManager_CleanCompactingStore(&MemoryManager::Instance(), false);
        break;
    case 6:
        if (!*apbAllowSystemAllocs) {
            *apbAllowSystemAllocs = true;
            break;
        }
    case 7:
        MemoryManager_CleanPools(&MemoryManager::Instance());
        MemoryManager_CleanCompactingStore(&MemoryManager::Instance(), false);
        if (!mainThread) {
            manager->iMainThreadMemoryProblemPassSignal = 5;
            if (ioutofmempasses < 5000) {
                Sleep(1);
                ++ioutofmempasses;
                --aiMemoryPass;
            }
        }
        break;
    }
    return aiMemoryPass + 1;
}
}   // namespace ns_MemoryManager_ProcessMemoryProblemImpl

// @f4 0x140d0b620
namespace ns_lambda_3917b636_operator_call_AppMemory {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_operator_call_AppMemory(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_3917b636_operator_call_AppMemory

// @f4 0x140d0b690
namespace ns_lambda_4b841932_operator_call_AppMemory {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_AppMemory(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_AppMemory

// @f4 0x140d0b6f0
namespace ns_lambda_b2ecc3dc_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_b2ecc3dc_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(BSTSingletonSDMBase_pinstanceS + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_b2ecc3dc_operator_call

// @f4 0x140d0b770
namespace ns_lambda_48f665e9_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_27;
void BSResource_Streamer_RescheduleEntry_ModelLoader_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_48f665e9_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_ModelLoader_2(BSTSingletonSDMBase_pinstanceS_27 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_48f665e9_operator_call

// @f4 0x140d0b7f0
namespace ns_lambda_d5bcfb91_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* apList, void* apObject, unsigned int auiValue);

bool lambda_d5bcfb91_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(BSTSingletonSDMBase_pinstanceS_2 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_d5bcfb91_operator_call

// @f4 0x140d0b870
namespace ns_lambda_7a2d54ef_operator_call {
struct Manager {
    char pad000[0x200];
    char handles[8];  // 200
};
extern Manager* BSTSingletonSDMBase_pinstanceS_28;
// Register (id, object) in the manager's handle table.
void BSResource_Streamer_RescheduleEntry_ModelLoader(void* handles, void* object, uint32_t id);

// Visitor: register each object under the visitor's id; always continue (returns 0 = keep going).
struct Visitor140d0b870 {
    uint32_t id;

    bool lambda_7a2d54ef_operator_call(void* const* object);
};

bool Visitor140d0b870::lambda_7a2d54ef_operator_call(void* const* object)
{
    if (*object != NULL)
    {
        BSResource_Streamer_RescheduleEntry_ModelLoader(BSTSingletonSDMBase_pinstanceS_28->handles, *object, id);
    }
    return false;
}
}   // namespace ns_lambda_7a2d54ef_operator_call

// @f4 0x140d0b900
namespace ns_lambda_724e2603_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_724e2603_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_724e2603_operator_call

// @f4 0x140d0b950
namespace ns_lambda_724e2603_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_724e2603_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_724e2603_helper_func_cdecl

// @f4 0x140d0b9d0
namespace ns_lambda_6a4eed73_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_27;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_ModelLoader_3(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_6a4eed73_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_27;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_ModelLoader_3(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_lambda_6a4eed73_operator_call

// @f4 0x140d0ba20
namespace ns_lambda_6a4eed73_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_27;

void BSResource_EntryDBBase_ForceLoadEntry_ModelLoader_3(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_6a4eed73_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_27);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_ModelLoader_3(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_6a4eed73_helper_func_cdecl

// @f4 0x140d0bb60
namespace ns_lambda_bd9d6df9_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_bd9d6df9_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_bd9d6df9_operator_call

// @f4 0x140d0bb80
namespace ns_lambda_bd9d6df9_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool lambda_bd9d6df9_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, apArg);
	return true;
}
}   // namespace ns_lambda_bd9d6df9_helper_func_cdecl

// @f4 0x140d0bbd0
namespace ns_lambda_174e26df_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_28;

void BSResource_EntryDBBase_ForceLoadEntry_ModelLoader_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_174e26df_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_28);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_ModelLoader_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_174e26df_operator_call

// @f4 0x140d0bc20
namespace ns_lambda_174e26df_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_28;

void BSResource_EntryDBBase_ForceLoadEntry_ModelLoader_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_174e26df_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_28);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_ModelLoader_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_174e26df_helper_func_cdecl

// @f4 0x140d0bca0
namespace ns_BSResource_EntryBucketQueue_Process_lambda_5244bc72 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t fields[0x18];
    QueueNode* next;
};

struct Owner {
    void* context;
};

struct QueueSlot {
    uint32_t lock;
    uint32_t reserved;
    QueueNode* head;
    QueueNode** tail;
};

struct SlotRing {
    QueueSlot slots[128];
    uint32_t cursor;
};

void BSResource_EntryDBBase_ReleaseEntry_TES_2(void* context, QueueNode* node, uint32_t index);

inline bool TakeHead(QueueSlot* slot, QueueNode*& taken)
{
    QueueNode* head = slot->head;
    if (head == 0) {
        return false;
    }
    taken = head;
    slot->head = head->next;
    head->next = 0;
    return true;
}

// Takes the next slot of a ring and hands each queued node of that slot to a callback.
void BSResource_EntryBucketQueue_Process_lambda_5244bc72(SlotRing* ring, Owner* owner)
{
    uint32_t index;
    do {
        index = ring->cursor;
    } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&ring->cursor), (index + 1) & 0x7f, index) != static_cast<long>(index));

    QueueSlot* slot = &ring->slots[index];
    QueueNode* node = 0;
    for (;;) {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&slot->lock), 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        bool found = TakeHead(slot, node);
        if (found && slot->head == 0) {
            slot->tail = &slot->head;
        }
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&slot->lock), 0);
        if (!found) {
            return;
        }
        BSResource_EntryDBBase_ReleaseEntry_TES_2(owner->context, node, index);
    }
}
}   // namespace ns_BSResource_EntryBucketQueue_Process_lambda_5244bc72

// @f4 0x140d0bd90
namespace ns_BSResource_EntryBucketQueue_Process_lambda_7921a9f8 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct Node {
    uint8_t unk00[0x18];
    Node* next;
};

// One of the two message lists, with its own spin lock.
struct Bucket {
    volatile long lock;
    uint32_t unk04;
    Node* head;
    Node** tail;
};

struct Queue {
    Bucket buckets[2];
    volatile long current;
};

struct Handler;

void BSResource_EntryDBBase_ReleaseEntry_BGSProcedureHeadtrack(Handler* handler, Node* node, uint32_t bucketIndex);

// Swaps the active list and hands every queued node of the old one to the handler.
void BSResource_EntryBucketQueue_Process_lambda_7921a9f8(Queue* queue, Handler** handler)
{
    uint32_t index;
    do {
        index = queue->current;
    } while (_InterlockedCompareExchange(&queue->current, (index - 1) & 1, index) != (long)index);

    Bucket* bucket = &queue->buckets[index];
    Node* node = nullptr;
    for (;;) {
        uint32_t spins = 0;
        if (_InterlockedCompareExchange(&bucket->lock, 1, 0) != 0) {
            do {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
            } while (_InterlockedCompareExchange(&bucket->lock, 1, 0) != 0);
        }
        _mm_mfence();
        bool found;
        Node* head = bucket->head;
        if (head) {
            node = head;
            bucket->head = head->next;
            head->next = nullptr;
            found = true;
            if (!bucket->head)
                bucket->tail = &bucket->head;
        } else {
            found = false;
        }
        _mm_mfence();
        _InterlockedExchange(&bucket->lock, 0);
        if (!found)
            break;
        BSResource_EntryDBBase_ReleaseEntry_BGSProcedureHeadtrack(*handler, node, index);
    }
}
}   // namespace ns_BSResource_EntryBucketQueue_Process_lambda_7921a9f8

// @f4 0x140d0be80
namespace ns_BSResource_EntryBucketQueue_Process_lambda_9cdad771 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t fields[0x18];
    QueueNode* next;
};

struct Owner {
    void* context;
};

struct QueueSlot {
    uint32_t lock;
    uint32_t reserved;
    QueueNode* head;
    QueueNode** tail;
};

struct SlotRing {
    QueueSlot slots[128];
    uint32_t cursor;
};

void BSResource_EntryDBBase_ReleaseEntry_TES(void* context, QueueNode* node, uint32_t index);

inline bool TakeHead(QueueSlot* slot, QueueNode*& taken)
{
    QueueNode* head = slot->head;
    if (head == 0) {
        return false;
    }
    taken = head;
    slot->head = head->next;
    head->next = 0;
    return true;
}

// Takes the next slot of a ring and hands each queued node of that slot to a callback.
void BSResource_EntryBucketQueue_Process_lambda_9cdad771(SlotRing* ring, Owner* owner)
{
    uint32_t index;
    do {
        index = ring->cursor;
    } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&ring->cursor), (index + 1) & 0x7f, index) != static_cast<long>(index));

    QueueSlot* slot = &ring->slots[index];
    QueueNode* node = 0;
    for (;;) {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&slot->lock), 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        bool found = TakeHead(slot, node);
        if (found && slot->head == 0) {
            slot->tail = &slot->head;
        }
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&slot->lock), 0);
        if (!found) {
            return;
        }
        BSResource_EntryDBBase_ReleaseEntry_TES(owner->context, node, index);
    }
}
}   // namespace ns_BSResource_EntryBucketQueue_Process_lambda_9cdad771

// @f4 0x140d0bf70
namespace ns_BSResource_EntryBucketQueue_Process_lambda_b4a8d88a {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t fields[0x18];
    QueueNode* next;
};

struct Owner {
    void* context;
};

struct QueueSlot {
    uint32_t lock;
    uint32_t reserved;
    QueueNode* head;
    QueueNode** tail;
};

struct SlotRing {
    QueueSlot slots[128];
    uint32_t cursor;
};

void BSResource_EntryDBBase_ReleaseEntry_BGSAIWorldLocation(void* context, QueueNode* node, uint32_t index);

inline bool TakeHead(QueueSlot* slot, QueueNode*& taken)
{
    QueueNode* head = slot->head;
    if (head == 0) {
        return false;
    }
    taken = head;
    slot->head = head->next;
    head->next = 0;
    return true;
}

// Takes the next slot of a ring and hands each queued node of that slot to a callback.
void BSResource_EntryBucketQueue_Process_lambda_b4a8d88a(SlotRing* ring, Owner* owner)
{
    uint32_t index;
    do {
        index = ring->cursor;
    } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&ring->cursor), (index + 1) & 0x7f, index) != static_cast<long>(index));

    QueueSlot* slot = &ring->slots[index];
    QueueNode* node = 0;
    for (;;) {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&slot->lock), 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        bool found = TakeHead(slot, node);
        if (found && slot->head == 0) {
            slot->tail = &slot->head;
        }
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&slot->lock), 0);
        if (!found) {
            return;
        }
        BSResource_EntryDBBase_ReleaseEntry_BGSAIWorldLocation(owner->context, node, index);
    }
}
}   // namespace ns_BSResource_EntryBucketQueue_Process_lambda_b4a8d88a
