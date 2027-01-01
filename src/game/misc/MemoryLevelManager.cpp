// Functions of game/misc/MemoryLevelManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include <emmintrin.h>
#include <new>
#include <string.h>
#include "shared/HandleOwner.h"
#include "shared/ManagedObject.h"
#include "shared/OwnerStandIn.h"
#include "TESForm.h"
#include "fields/MemoryLevelManager.h"
#include "types/MemoryLevelManager.h"
#include "enums/BSContainer.h"
#include "layout/BSResource_RHandleType_Entry_BSAnimationDBData.h"
#include "layout/BSResource_RHandleType_Entry_CpuBuffer.h"
#include "layout/BSResource_RHandleType_Entry_NiNode.h"
#include "layout/BSResource_RHandleType_Entry_StorageType.h"

// @f4 0x140d54060  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MemoryLevelManager_lambda_3917b636_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool MemoryLevelManager_lambda_3917b636_operator_call(HandleOwner* owner, layout::BSResource_RHandleType_Entry_NiNode* aHandle)
{
    void* entry = aHandle->pEntry;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_NiNode((char*)BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_MemoryLevelManager_lambda_3917b636_operator_call

// @f4 0x140d540d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MemoryLevelManager_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MemoryLevelManager_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_MemoryLevelManager_lambda_4b841932_operator_call

// @f4 0x140d54140  game/misc/MemoryLevelManager.cpp:71
// The four default values.  src: reasoned name
extern "C" unsigned int uiMemoryLevelLoading_uValue_str;
extern "C" unsigned int uiMemoryLevelIdle_uValue_str;
extern "C" unsigned int uiMemoryLevelIdleCritical_uValue_str;
extern "C" unsigned int uiMemoryLevelBufferSize_uValue_str;

// The record being initialised.  src: reasoned name
struct Self
{
    unsigned int uiLowMemoryLevelLoading;    // 0x00
    unsigned int uiLowMemoryLevelIdle;    // 0x04
    unsigned int uiLowMemoryLevelIdleCritical;    // 0x08
    unsigned int uiLowMemoryBufferSize;    // 0x0c
    unsigned char SubOptimal;  // 0x10
    unsigned char CloseToLow;  // 0x11
    unsigned char bBackgroundThreadOOM;  // 0x12
};

// Initialises the record with the defaults.
// src: reasoned name
Self* MemoryLevelManager_ctor(Self* self)
{
    self->uiLowMemoryLevelLoading = uiMemoryLevelLoading_uValue_str;
    self->uiLowMemoryLevelIdle = uiMemoryLevelIdle_uValue_str;
    self->uiLowMemoryLevelIdleCritical = uiMemoryLevelIdleCritical_uValue_str;
    self->uiLowMemoryBufferSize = uiMemoryLevelBufferSize_uValue_str;
    self->SubOptimal = 0;
    self->CloseToLow = 0;
    self->bBackgroundThreadOOM = 0;
    return self;
}

// @f4 0x140d54180  game/misc/MemoryLevelManager.cpp:77
namespace ns_MemoryLevelManager_CheckMemoryLevel {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

extern uint32_t cbuffer_1112;

// src: PDB 1.10.155 (name); a short helper written out from its behaviour.
void MemoryLevelManager_CheckMemoryLevel(char* self)
{
    int value1 = MemoryManager_Instance_uiinitFence;
    if (value1 != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    uint32_t value3 = cbuffer_1112;
    bool value4 = value3 > 0;
    *((self + 0x12)) = value4;
    int value5 = MemoryManager_Instance_uiinitFence;
    if (value5 != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    cbuffer_1112 = 0;
}
}   // namespace ns_MemoryLevelManager_CheckMemoryLevel

// @f4 0x140d541f0  game/misc/MemoryLevelManager.cpp:306
namespace ns_MemoryLevelManager_FreeReleasedObjects {
struct WaterArray
{
    void** data;
    uint32_t capacity;
    uint32_t padc;
    uint32_t count;

    bool empty() const { return count == 0; }
    void** begin() { return empty() ? 0 : data; }
    void** end() { return empty() ? 0 : data + count; }
};

struct Object
{
    uint8_t pad0[0x890];
    WaterArray waters;
};

extern void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern void* BSTSingletonSDMBase_pinstanceS_ModelLoader;
extern void* BSTSingletonSDMBase_pinstanceS_BGSBtrDB;
extern void* BSTSingletonSDMBase_pinstanceS_BGSBtoDB;
extern void* BSTSingletonSDMBase_pinstanceS_BGSBttDB;
extern void* BSTSingletonSDMBase_pinstanceS_BSFaceGenManager;
extern void* BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB;
extern void* BSTSingletonSDMBase_pinstanceS_BGSTerrainVisibilityDataDB;
extern void* BSTSingletonSDMBase_pinstanceS_BSVisDB;
extern void* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void* BSShaderManager_St;

void DeferredDeleter_DeleteAll();
void BShkbHkxDB_PurgeCache(bool);
void BGSMaterialObject_ReleaseAllProperties();
void ShadowSceneNode_ProcessQueuedRemovals(void*);
void TESWaterForm_TryReleaseWaterMaterial(void*);
void NiObjectGarbage_ClearAll(uint8_t);
void ModelLoader_ClearUnusedModels(void*, uint8_t) throw();
void BSResource_EntryBucketQueue_Process_lambda_f9a5821f(void*, void**);
void BSResource_EntryBucketQueue_Process_lambda_0ad29ab3(void*, void**);
void BSResource_EntryBucketQueue_Process_lambda_8ae753ca(void*, void**);
void BSFaceGenManager_ClearModelCache(void*);
void BSResource_EntryBucketQueue_Process_lambda_14b3056f(void*, void**);
void BSResource_EntryBucketQueue_Process_lambda_bd5620dd(void*, void**);
void BSResource_EntryBucketQueue_Process_lambda_c1846ae7(void*, void**);
void BSResource_EntryBucketQueue_Process_lambda_8478b32b(void*, void**) throw();
void BSResource_EntryBucketQueue_Process_lambda_f0b46634(void*, void**);

void MemoryLevelManager_FreeReleasedObjects(int unusedArg1)
{
    void* __restrict base;
    void* current;
    uint64_t count;
    Object* waterForms;

    DeferredDeleter_DeleteAll();
    BShkbHkxDB_PurgeCache(true);
    BGSMaterialObject_ReleaseAllProperties();
    ShadowSceneNode_ProcessQueuedRemovals(BSShaderManager_St);

    waterForms = (Object*)BSTSingletonSDMBase_pinstanceS_TESDataHandler;
    for (void** waterPtr = waterForms->waters.begin(), **waterEnd = waterForms->waters.end(); waterPtr != waterEnd; ++waterPtr)
    {
        if (*waterPtr != 0)
        {
            TESWaterForm_TryReleaseWaterMaterial(*waterPtr);
        }
    }

    NiObjectGarbage_ClearAll(0);
    ModelLoader_ClearUnusedModels(BSTSingletonSDMBase_pinstanceS_ModelLoader, 1);

    count = 0x80;
    auto t3 = (uint8_t*)BSTSingletonSDMBase_pinstanceS_BGSBtrDB;
    base = t3 + 0x100;
    current = (uint8_t*)base + 0x13600;
    do
    {
        BSResource_EntryBucketQueue_Process_lambda_f9a5821f(current, (void**)&base);
        --count;
    } while (count != 0);

    count = 0x80;
    auto t4 = (uint8_t*)BSTSingletonSDMBase_pinstanceS_BGSBtoDB;
    base = t4 + 0x100;
    current = (uint8_t*)base + 0x14600;
    do
    {
        BSResource_EntryBucketQueue_Process_lambda_0ad29ab3(current, (void**)&base);
        --count;
    } while (count != 0);

    count = 0x80;
    base = (uint8_t*)BSTSingletonSDMBase_pinstanceS_BGSBttDB + 0x100;
    current = (uint8_t*)base + 0x22600;
    do
    {
        BSResource_EntryBucketQueue_Process_lambda_8ae753ca(current, (void**)&base);
        --count;
    } while (count);

    BSFaceGenManager_ClearModelCache(BSTSingletonSDMBase_pinstanceS_BSFaceGenManager);

    count = 2;
    auto t1 = (int8_t*)BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB;
    base = t1 + 0x100;
    current = (uint8_t*)base + 0x2600;
    do
    {
        BSResource_EntryBucketQueue_Process_lambda_14b3056f(current, (void**)&base);
        --count;
    } while (count != 0);

    count = 0x80;
    base = (uint8_t*)BSTSingletonSDMBase_pinstanceS_BGSTerrainVisibilityDataDB + 0x100;
    current = (uint8_t*)base + 0x2600;
    do
    {
        BSResource_EntryBucketQueue_Process_lambda_bd5620dd(current, (void**)&base);
        --count;
    } while (count != 0);

    count = 0x20;
    base = (uint8_t*)BSTSingletonSDMBase_pinstanceS_BSVisDB + 0x100;
    current = (uint8_t*)base + 0x2600;
    do
    {
        BSResource_EntryBucketQueue_Process_lambda_c1846ae7(current, (void**)&base);
        --count;
    } while (count != 0);

    count = 0x20;
    auto t2 = (uint8_t*)BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
    base = t2 + 0x100;
    current = (bool*)base + 0x100600;
    do
    {
        --count;
        BSResource_EntryBucketQueue_Process_lambda_8478b32b(current, (void**)&base);
    } while (count != 0);

    count = 0x40;
    base = 0x100 + (uint8_t*)BSTSingletonSDMBase_pinstanceS_BSTextureDB;
    current = (uint8_t*)base + 0x22600;
    do
    {
        --count;
        BSResource_EntryBucketQueue_Process_lambda_f0b46634(current, (void**)&base);
    } while (0 != count);
}
}   // namespace ns_MemoryLevelManager_FreeReleasedObjects

// @f4 0x140d54420  game/misc/MemoryLevelManager.cpp:350

extern "C" void* tes;
extern "C" void* BSTSingletonSDMBase_pinstanceS_ModelLoader;

extern "C" uint32_t NiObjectGarbage_GetCount();
extern "C" bool NiObjectGarbage_IsEmpty();
extern "C" bool DeferredDeleter_HasItemsToDelete();
extern "C" bool TES_HasCellToFree(void* obj);

struct MemoryGlobalState {
    char pad[0x1308];
    bool flag;
};

// src: PC_PDB_2019 0x140d54420
bool MemoryLevelManager::HasMemoryToFree(bool abInIdle) const
{
    bool result = false;
    if (abInIdle) {
        if (NiObjectGarbage_GetCount() > 0xA)
            return true;
    }
    else if (!NiObjectGarbage_IsEmpty()) {
        return true;
    }

    if (DeferredDeleter_HasItemsToDelete())
        return true;
    if (TES_HasCellToFree(tes))
        return true;

    MemoryGlobalState* state = (MemoryGlobalState*)BSTSingletonSDMBase_pinstanceS_ModelLoader;
    if (state->flag)
        result = true;
    return result;
}

// @f4 0x140d54490  game/misc/MemoryLevelManager.cpp:266
namespace ns_MemoryLevelManager_BeginMemoryFree {
struct MEM_FREE_DATA { bool bLockedRenderer; bool bPausedIOManager; };   // the members used here

extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t cbuffer_1112;
extern uint32_t MemoryManager_Instance_uiinitFence;
class IOManager;
extern IOManager* pIOManager;
extern uint8_t BSGraphics_gRenderer[];
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void IOManager_Pause(uint64_t);
void BSGraphics_Renderer_Lock(uint64_t);

void MemoryLevelManager_BeginMemoryFree(MemoryLevelManager* self,MEM_FREE_DATA* aFreeData,bool abLockRenderer,bool abPauseIOManager)

{
  if ((abPauseIOManager != '\0') && (static_cast<char>(self->bBackgroundThreadOOM) == '\0')) {
    if (MemoryManager_Instance_uiinitFence != 2) {
      MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
    }
    if (cbuffer_1112 == 0) {
      IOManager_Pause((uint64_t)(pIOManager));
      aFreeData->bPausedIOManager = '\x01';
      goto finish;
    }
  }
  aFreeData->bPausedIOManager = '\0';
finish:
  if (abLockRenderer != '\0') {
    BSGraphics_Renderer_Lock((uint64_t)(reinterpret_cast<uintptr_t>(BSGraphics_gRenderer)));
  }
  aFreeData->bLockedRenderer = abLockRenderer;
  return;
}
}   // namespace ns_MemoryLevelManager_BeginMemoryFree

// @f4 0x140d54510  game/misc/MemoryLevelManager.cpp:291
namespace ns_MemoryLevelManager_EndMemoryFree {
// Two flag bytes that select which globals get refreshed.  src: reasoned name
struct MemoryLevelManager_MEM_FREE_DATA {
    uint8_t bLockedRenderer;   // +0x00
    uint8_t bPausedIOManager;  // +0x01
};

// The first registration table.  src: reasoned name
extern "C" char BSGraphics_gRenderer[];

// The second registration table pointer.  src: reasoned name
class IOManager;
extern "C" IOManager* pIOManager;

extern "C" void BSGraphics_Renderer_Unlock(void* table);
extern "C" void IOManager_Resume(void* table);

// Applies the requested registration refreshes.  src: reasoned name
void RefreshRegistrations(void* unused, MemoryLevelManager_MEM_FREE_DATA* aFreeData)
{
    if (aFreeData->bLockedRenderer != 0)
        BSGraphics_Renderer_Unlock(BSGraphics_gRenderer);

    if (aFreeData->bPausedIOManager != 0)
        IOManager_Resume(pIOManager);
}
}   // namespace ns_MemoryLevelManager_EndMemoryFree

// @f4 0x140d54550  game/misc/MemoryLevelManager.cpp:323
namespace ns_MemoryLevelManager_lambda_4f90e8c4_operator_call {
void TESWaterForm_TryReleaseWaterMaterial(void*, void*);

int MemoryLevelManager_lambda_4f90e8c4_operator_call(void* apArg1, void* apForm)
{
    TESWaterForm_TryReleaseWaterMaterial(apForm, apForm);
    return BSContainer::Continue;
}
}   // namespace ns_MemoryLevelManager_lambda_4f90e8c4_operator_call

// @f4 0x140d54570  game/misc/MemoryLevelManager.cpp:326
namespace ns_MemoryLevelManager_lambda_4f90e8c4_helper_func_cdecl {
void TESWaterForm_TryReleaseWaterMaterial();

int MemoryLevelManager_lambda_4f90e8c4_helper_func_cdecl()
{
    TESWaterForm_TryReleaseWaterMaterial();
    return BSContainer::Continue;
}
}   // namespace ns_MemoryLevelManager_lambda_4f90e8c4_helper_func_cdecl

// @f4 0x140d545b0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MemoryLevelManager_lambda_d3eb841c_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool MemoryLevelManager_lambda_d3eb841c_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_BSAnimationDBData* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_MemoryLevelManager_lambda_d3eb841c_operator_call

// @f4 0x140d54630  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MemoryLevelManager_lambda_9095820e_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, layout::BSResource_Entry_CpuBuffer* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool MemoryLevelManager_lambda_9095820e_operator_call(uint32_t* key, layout::BSResource_RHandleType_Entry_CpuBuffer* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, aHandle->pEntry, *key);
    }
    return false;
}
}   // namespace ns_MemoryLevelManager_lambda_9095820e_operator_call

// @f4 0x140d546b0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MemoryLevelManager_lambda_2c04ef27_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_ModelDB;
void BSResource_Streamer_RescheduleEntry_BGSCombinedCellGeometryDB(void* apList, void* apObject, unsigned int auiValue);

bool MemoryLevelManager_lambda_2c04ef27_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_StorageType* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_BGSCombinedCellGeometryDB(BSTSingletonSDMBase_pinstanceS_ModelDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_MemoryLevelManager_lambda_2c04ef27_operator_call

// @f4 0x140d54740  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MemoryLevelManager_lambda_a9205569_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MemoryLevelManager_lambda_a9205569_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_MemoryLevelManager_lambda_a9205569_operator_call

// @f4 0x140d54790  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MemoryLevelManager_lambda_a9205569_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MemoryLevelManager_lambda_a9205569_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_MemoryLevelManager_lambda_a9205569_helper_func_cdecl

// @f4 0x140d54830  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MemoryLevelManager_lambda_f7c8d76c_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool MemoryLevelManager_lambda_f7c8d76c_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_MemoryLevelManager_lambda_f7c8d76c_operator_call

// @f4 0x140d54850  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MemoryLevelManager_lambda_f7c8d76c_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool MemoryLevelManager_lambda_f7c8d76c_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
	return true;
}
}   // namespace ns_MemoryLevelManager_lambda_f7c8d76c_helper_func_cdecl

// @f4 0x140d54920  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MemoryLevelManager_lambda_f92b361d_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_ModelDB;

void BSResource_EntryDBBase_EntryDBTraits_DBTraits_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MemoryLevelManager_lambda_f92b361d_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_ModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_EntryDBTraits_DBTraits_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_MemoryLevelManager_lambda_f92b361d_operator_call

// @f4 0x140d54970  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MemoryLevelManager_lambda_f92b361d_helper_func_cdecl {
// MemoryLevelManager_lambda_f92b361d_helper_func_cdecl: visitor body. Queues the visited object with the manager when its state bits
// (28-30) say state 1 or 2. Returns true to keep visiting.

struct StatefulObject
{
    unsigned char pad00[0xc];
    volatile unsigned int Ctrl;
};

struct ObjectQueue
{
    void BSResource_EntryDBBase_EntryDBTraits_DBTraits_ForceLoadEntry(StatefulObject* a_object);
};

struct ObjectManager
{
    unsigned char pad000[0x100];
    ObjectQueue queue;
};

extern ObjectManager* BSTSingletonSDMBase_pinstanceS_ModelDB;

inline void QueueIfPending(StatefulObject* a_object, ObjectManager* a_manager)
{
    unsigned int state = a_object->Ctrl & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        a_manager->queue.BSResource_EntryDBBase_EntryDBTraits_DBTraits_ForceLoadEntry(a_object);
        state = a_object->Ctrl;
    }
}

bool MemoryLevelManager_lambda_f92b361d_helper_func_cdecl(StatefulObject** aHandle)
{
    QueueIfPending(*aHandle, BSTSingletonSDMBase_pinstanceS_ModelDB);
    return true;
}
}   // namespace ns_MemoryLevelManager_lambda_f92b361d_helper_func_cdecl

// @f4 0x140d54a10  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_4f90e8c4 {

void TESWaterForm_TryReleaseWaterMaterial(TESForm* form);

class BSTFormArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    TESForm** begin() const { return empty() ? 0 : static_cast<TESForm**>(data); }
    TESForm** end() const { return empty() ? 0 : static_cast<TESForm**>(data) + size; }
};

class TESDataHandler {
public:
    void ForEachFormOfType(int32_t formType);

    uint64_t unk00;
    uint64_t pSinksA_pBuffer;
    BSTFormArray unk10;
    BSTFormArray unk28;
    BSTFormArray unk40;
    uint64_t unk58;
    uint64_t pObjectList;
    BSTFormArray formArrays[159];
};

void TESDataHandler::ForEachFormOfType(int32_t aeType)
{
    BSTFormArray& forms = formArrays[aeType];
    for (TESForm* pform : forms) {
        if (pform) {
            TESWaterForm_TryReleaseWaterMaterial(pform);
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_4f90e8c4

// @f4 0x140d54a70  bsresource/bsresourceentryqueue.h:275
namespace ns_BSResource_EntryBucketQueue_Process_lambda_0ad29ab3 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct BSResource_Entry {
    uint8_t fields[0x18];
    BSResource_Entry* pNext;
};

struct Owner {
    void* context;
};

struct BSResource_EntryQueue {
    uint32_t Lock;
    uint32_t reserved;
    BSResource_Entry* pHead;
    BSResource_Entry** ppTail;
};

struct BSResource_EntryBucketQueue {
    BSResource_EntryQueue Buckets[128];
    uint32_t uiStep;
};

void BSResource_EntryDBBase_ReleaseEntry_BGSBtoDB(void* context, BSResource_Entry* node, uint32_t index);

inline bool TakeHead(BSResource_EntryQueue* slot, BSResource_Entry*& taken)
{
    BSResource_Entry* head = slot->pHead;
    if (head == 0) {
        return false;
    }
    taken = head;
    slot->pHead = head->pNext;
    head->pNext = 0;
    return true;
}

// Takes the next slot of a ring and hands each queued node of that slot to a callback.
void BSResource_EntryBucketQueue_Process_lambda_0ad29ab3(BSResource_EntryBucketQueue* ring, Owner* aFunctor)
{
    uint32_t index;
    do {
        index = ring->uiStep;
    } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&ring->uiStep), (index + 1) & 0x7f, index) != static_cast<long>(index));

    BSResource_EntryQueue* bucket = &ring->Buckets[index];
    BSResource_Entry* node = 0;
    for (;;) {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&bucket->Lock), 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        bool found = TakeHead(bucket, node);
        if (found && bucket->pHead == 0) {
            bucket->ppTail = &bucket->pHead;
        }
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&bucket->Lock), 0);
        if (!found) {
            return;
        }
        BSResource_EntryDBBase_ReleaseEntry_BGSBtoDB(aFunctor->context, node, index);
    }
}
}   // namespace ns_BSResource_EntryBucketQueue_Process_lambda_0ad29ab3

// @f4 0x140d54b60  bsresource/bsresourceentryqueue.h:275
namespace ns_BSResource_EntryBucketQueue_Process_lambda_14b3056f {
// addr: 0x140d54b60
// src: PC_PDB_2019 0x140d54b60
// src: public symbol name, PC_PDB_2019 0x140d54b60

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PC_PDB_2019 (BSNonReentrantSpinLock)
class BSNonReentrantSpinLock
{
public:
    void Lock()
    {
        unsigned int uiSpinCount = 0;
        while (_InterlockedCompareExchange(&uiLock, 1, 0) != 0)
        {
            if (uiSpinCount < 10000)
            {
                ++uiSpinCount;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        _mm_mfence();
    }

    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&uiLock, 0);
    }

    volatile long uiLock;
};

// BSResource::Entry
struct BSResource_Entry
{
    uint8_t pad00[0x18];
    BSResource_Entry* pNext;
};

// BSResource::EntryDBBase
class LocalEntryDBBase
{
public:
    // ReleaseEntry
    void BSResource_EntryDBBase_ReleaseEntry_LipSynchAnimDB(BSResource_Entry* apEntry, uint32_t auiBucket);
};

// lambda capturing the database
struct Functor
{
    LocalEntryDBBase* pDB;

    void operator()(BSResource_Entry* apEntry, uint32_t auiBucket) const
    {
        pDB->BSResource_EntryDBBase_ReleaseEntry_LipSynchAnimDB(apEntry, auiBucket);
    }
};

// BSResource::EntryQueue
struct BSResource_EntryQueue
{
    BSNonReentrantSpinLock kLock;
    BSResource_Entry* pHead;
    BSResource_Entry** ppTail;

    bool Pop(BSResource_Entry*& arpEntry)
    {
        kLock.Lock();
        bool bResult;
        BSResource_Entry* pEntry = pHead;
        if (pEntry)
        {
            arpEntry = pEntry;
            pHead = pEntry->pNext;
            pEntry->pNext = 0;
            bResult = true;
            if (!pHead)
                ppTail = &pHead;
        }
        else
            bResult = false;
        kLock.Unlock();
        return bResult;
    }
};

// BSResource::EntryBucketQueue
class BSResource_EntryBucketQueue
{
public:
    void BSResource_EntryBucketQueue_Process_lambda_14b3056f(const Functor& aFunctor);

    BSResource_EntryQueue Buckets[2];
    volatile long uiStep;
};

void BSResource_EntryBucketQueue::BSResource_EntryBucketQueue_Process_lambda_14b3056f(const Functor& aFunctor)
{
    uint32_t uiBucket;
    do
    {
        uiBucket = uiStep;
    } while ((uint32_t)_InterlockedCompareExchange(&uiStep, (uiBucket - 1) & 1, uiBucket) != uiBucket);

    BSResource_EntryQueue& kQueue = Buckets[uiBucket];
    BSResource_Entry* pEntry = 0;
    while (kQueue.Pop(pEntry))
        aFunctor(pEntry, uiBucket);
}
}   // namespace ns_BSResource_EntryBucketQueue_Process_lambda_14b3056f

// @f4 0x140d54c50  bsresource/bsresourceentryqueue.h:275
namespace ns_BSResource_EntryBucketQueue_Process_lambda_8ae753ca {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct BSResource_Entry {
    uint8_t fields[0x18];
    BSResource_Entry* pNext;
};

struct Owner {
    void* context;
};

struct BSResource_EntryQueue {
    uint32_t Lock;
    uint32_t reserved;
    BSResource_Entry* pHead;
    BSResource_Entry** ppTail;
};

struct BSResource_EntryBucketQueue {
    BSResource_EntryQueue Buckets[128];
    uint32_t uiStep;
};

void BSResource_EntryDBBase_ReleaseEntry_BGSBttDB(void* context, BSResource_Entry* node, uint32_t index);

inline bool TakeHead(BSResource_EntryQueue* slot, BSResource_Entry*& taken)
{
    BSResource_Entry* head = slot->pHead;
    if (head == 0) {
        return false;
    }
    taken = head;
    slot->pHead = head->pNext;
    head->pNext = 0;
    return true;
}

// Takes the next slot of a ring and hands each queued node of that slot to a callback.
void BSResource_EntryBucketQueue_Process_lambda_8ae753ca(BSResource_EntryBucketQueue* ring, Owner* aFunctor)
{
    uint32_t index;
    do {
        index = ring->uiStep;
    } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&ring->uiStep), (index + 1) & 0x7f, index) != static_cast<long>(index));

    BSResource_EntryQueue* bucket = &ring->Buckets[index];
    BSResource_Entry* node = 0;
    for (;;) {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&bucket->Lock), 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        bool found = TakeHead(bucket, node);
        if (found && bucket->pHead == 0) {
            bucket->ppTail = &bucket->pHead;
        }
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&bucket->Lock), 0);
        if (!found) {
            return;
        }
        BSResource_EntryDBBase_ReleaseEntry_BGSBttDB(aFunctor->context, node, index);
    }
}
}   // namespace ns_BSResource_EntryBucketQueue_Process_lambda_8ae753ca

// @f4 0x140d54d40  bsresource/bsresourceentryqueue.h:275
namespace ns_BSResource_EntryBucketQueue_Process_lambda_bd5620dd {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct BSResource_Entry {
    uint8_t fields[0x18];
    BSResource_Entry* pNext;
};

struct Owner {
    void* context;
};

struct BSResource_EntryQueue {
    uint32_t Lock;
    uint32_t reserved;
    BSResource_Entry* pHead;
    BSResource_Entry** ppTail;
};

struct BSResource_EntryBucketQueue {
    BSResource_EntryQueue Buckets[128];
    uint32_t uiStep;
};

void BSResource_EntryDBBase_ReleaseEntry_BGSTerrainVisibilityDataDB(void* context, BSResource_Entry* node, uint32_t index);

inline bool TakeHead(BSResource_EntryQueue* slot, BSResource_Entry*& taken)
{
    BSResource_Entry* head = slot->pHead;
    if (head == 0) {
        return false;
    }
    taken = head;
    slot->pHead = head->pNext;
    head->pNext = 0;
    return true;
}

// Takes the next slot of a ring and hands each queued node of that slot to a callback.
void BSResource_EntryBucketQueue_Process_lambda_bd5620dd(BSResource_EntryBucketQueue* ring, Owner* aFunctor)
{
    uint32_t index;
    do {
        index = ring->uiStep;
    } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&ring->uiStep), (index + 1) & 0x7f, index) != static_cast<long>(index));

    BSResource_EntryQueue* bucket = &ring->Buckets[index];
    BSResource_Entry* node = 0;
    for (;;) {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&bucket->Lock), 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        bool found = TakeHead(bucket, node);
        if (found && bucket->pHead == 0) {
            bucket->ppTail = &bucket->pHead;
        }
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&bucket->Lock), 0);
        if (!found) {
            return;
        }
        BSResource_EntryDBBase_ReleaseEntry_BGSTerrainVisibilityDataDB(aFunctor->context, node, index);
    }
}
}   // namespace ns_BSResource_EntryBucketQueue_Process_lambda_bd5620dd

// @f4 0x140d54e30  bsresource/bsresourceentryqueue.h:275
namespace ns_BSResource_EntryBucketQueue_Process_lambda_c1846ae7 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct BSResource_Entry {
    uint8_t field_00[0x18];
    BSResource_Entry* pNext;
};

struct BSResource_EntryQueue {
    long Lock;
    BSResource_Entry* pHead;
    BSResource_Entry** ppTail;
};

struct BSResource_EntryBucketQueue {
    BSResource_EntryQueue Buckets[32];
    long uiStep;
};

struct NodeSink {
    void* __this;
};

void BSResource_EntryDBBase_ReleaseEntry_BSPrecomputedVisibility(void* target, BSResource_Entry* node, uint32_t index);

// Takes the next slot of a ring, pops one node under that slot's lock and hands it on; repeats while nodes remain.
void BSResource_EntryBucketQueue_Process_lambda_c1846ae7(BSResource_EntryBucketQueue* ring, NodeSink* aFunctor)
{
    long oldValue;
    do {
        oldValue = ring->uiStep;
    } while (_InterlockedCompareExchange(&ring->uiStep, (oldValue + 1) & 0x1f, oldValue) != oldValue);

    uint32_t index = oldValue;
    BSResource_EntryQueue* bucket = &ring->Buckets[index];
    BSResource_Entry* node = 0;
    for (;;) {
        unsigned int spins = 0;
        while (_InterlockedCompareExchange(&bucket->Lock, 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        BSResource_Entry* first = bucket->pHead;
        bool found;
        if (first) {
            node = first;
            bucket->pHead = first->pNext;
            first->pNext = 0;
            found = true;
            if (!bucket->pHead)
                bucket->ppTail = &bucket->pHead;
        } else {
            found = false;
        }
        _mm_mfence();
        _InterlockedExchange(&bucket->Lock, 0);
        if (!found)
            break;
        BSResource_EntryDBBase_ReleaseEntry_BSPrecomputedVisibility(aFunctor->__this, node, index);
    }
}
}   // namespace ns_BSResource_EntryBucketQueue_Process_lambda_c1846ae7

// @f4 0x140d54f20  bsresource/bsresourceentryqueue.h:275
namespace ns_BSResource_EntryBucketQueue_Process_lambda_f9a5821f {
// A resource name is three dwords.  src: PDB 1.10.155
struct ResourceID {
    unsigned int uiFile;
    unsigned int uiExt;
    unsigned int uiDir;
};

// Common part of every resource entry.  src: PDB 1.10.155
struct EntryBase {
    ResourceID nameId;
    unsigned int ctrl;
    void* stream;
};

// An entry waiting to be released.  src: PDB 1.10.155
struct BSResource_Entry {
    EntryBase base;
    BSResource_Entry* pNext;
};

// One bucket: a non-reentrant spin lock and a singly linked queue.  src: PDB 1.10.155
struct EntryQueue {
    volatile long Lock;
    unsigned int reserved;
    BSResource_Entry* pHead;
    BSResource_Entry** ppTail;
};

// 128 buckets followed by the rotating step counter.  src: PDB 1.10.155
struct EntryBucketQueue {
    EntryQueue Buckets[128];
    volatile long uiStep;
};

extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);
    // src: PDB 1.10.155 EntryDBBase<...>::ReleaseEntry
    void __fastcall BSResource_EntryDBBase_ReleaseEntry_BGSBtrDB(void* database, BSResource_Entry* entry, unsigned int step);
}

// Drains one bucket of the release queue, releasing every entry it finds.  src: PDB 1.10.155
extern "C" void __fastcall BSResource_EntryBucketQueue_Process_lambda_f9a5821f(EntryBucketQueue* queue, void** aFunctor)
{
    unsigned int step;
    for (;;)
    {
        step = queue->uiStep;
        long previous = (long)step;
        if (_InterlockedCompareExchange(&queue->uiStep, (long)((step + 1) & 0x7F), previous) == previous)
            break;
    }

    EntryQueue* bucket = &queue->Buckets[step];
    BSResource_Entry* entry = nullptr;
    BSResource_Entry** head = &bucket->pHead;

    unsigned int spin;
    for (;;)
    {
        spin = 0;
        while (_InterlockedCompareExchange(&bucket->Lock, 1L, 0L) != 0L)
        {
            if (spin < 10000)
            {
                ++spin;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        _mm_mfence();

        BSResource_Entry* current = *head;
        unsigned char tookEntry = (unsigned char)(uintptr_t)current;
        if (current != nullptr)
        {
            entry = current;
            *head = current->pNext;
            current->pNext = nullptr;
            tookEntry = 1;
            if (*head == nullptr)
                bucket->ppTail = head;
        }
        _mm_mfence();
        _InterlockedExchange(&bucket->Lock, 0L);

        if (tookEntry == 0)
            break;

        BSResource_EntryDBBase_ReleaseEntry_BGSBtrDB(*aFunctor, entry, step);
    }
}
}   // namespace ns_BSResource_EntryBucketQueue_Process_lambda_f9a5821f

// @f4 0x140d55030  bsresource/BSResourceEntryDB.h:966
namespace ns_BSResource_EntryDBBase_FlushReleaseQueue_BSPrecomputedVisibility {
void BSResource_EntryBucketQueue_Process_lambda_c1846ae7(void* owner, void* value);

void BSResource_EntryDBBase_FlushReleaseQueue_BSPrecomputedVisibility(void* owner)
{
    void* saved = owner;
    BSResource_EntryBucketQueue_Process_lambda_c1846ae7((char*)owner + 0x2600, &saved);
}
}   // namespace ns_BSResource_EntryDBBase_FlushReleaseQueue_BSPrecomputedVisibility

// @f4 0x140d55050  bsresource/BSResourceEntryDB.h:1700
namespace ns_BSResource_EntryDB_FlushReleases_BSPrecomputedVisibility_BSVisDB_bool {
extern "C" void BSResource_EntryBucketQueue_Process_lambda_c1846ae7(void* target, void** pptr);

struct BSResource_EntryDBBase {
    uint8_t arr[0x2600];
    unsigned char ReleaseQueue[0x308];
};

struct Obj {
    uint8_t pad00[0x100];
    BSResource_EntryDBBase inner;
};

// Flushes either all staged chunks or a single chunk from the inner buffer to the target sink.
// src: reasoned name
void FlushRange(Obj* self, bool abFullQueue) {
    if (abFullQueue) {
        BSResource_EntryDBBase* p = &self->inner;
        void* ptr = p->arr;
        for (int i = 0; i < 0x20; ++i) {
            BSResource_EntryBucketQueue_Process_lambda_c1846ae7(p->ReleaseQueue, &ptr);
        }
    } else {
        BSResource_EntryDBBase* p = &self->inner;
        void* ptr = p->arr;
        BSResource_EntryBucketQueue_Process_lambda_c1846ae7(p->ReleaseQueue, &ptr);
    }
}
}   // namespace ns_BSResource_EntryDB_FlushReleases_BSPrecomputedVisibility_BSVisDB_bool

// @f4 0x140d550d0  bsresource/bsresourceentryqueue.h:71
namespace ns_BSResource_EntryQueue_Pop_BSPrecomputedVisibility {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct BSResource_Entry
{
    char pad00[0x18];
    BSResource_Entry* pNext;       // 0x18
};

struct BSResource_EntryQueue
{
    bool BSResource_EntryQueue_Pop_BSPrecomputedVisibility(BSResource_Entry** out);

    volatile long Lock;         // 0x00
    char pad04[4];
    BSResource_Entry* pHead;       // 0x08
    BSResource_Entry** ppTail;      // 0x10
};

bool BSResource_EntryQueue::BSResource_EntryQueue_Pop_BSPrecomputedVisibility(BSResource_Entry** arpEntry)
{
    uint32_t spins = 0;
    while (_InterlockedCompareExchange(&Lock, 1, 0) != 0)
    {
        if (spins < 10000)
        {
            ++spins;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
    _mm_mfence();
    bool result;
    BSResource_Entry* pentry = pHead;
    if (pentry)
    {
        *arpEntry = pentry;
        pHead = pentry->pNext;
        pentry->pNext = 0;
        result = true;
        if (!pHead)
            ppTail = &pHead;
    }
    else
    {
        result = false;
    }
    _mm_mfence();
    _InterlockedExchange(&Lock, 0);
    return result;
}
}   // namespace ns_BSResource_EntryQueue_Pop_BSPrecomputedVisibility

// @f4 0x142aa3390  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MemoryLevelManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MemoryLevelManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MemoryLevelManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MemoryLevelManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MemoryLevelManager

// @f4 0x142aa33a0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_MemoryLevelManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_MemoryLevelManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_MemoryLevelManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_MemoryLevelManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_MemoryLevelManager

// @f4 0x142aa33b0  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_MemoryLevelManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_MemoryLevelManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_MemoryLevelManager);
}

// @f4 0x142aa33c0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk_MemoryLevelManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk_MemoryLevelManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk_MemoryLevelManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk_MemoryLevelManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk_MemoryLevelManager

// @f4 0x142aa33d0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_MemoryLevelManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_MemoryLevelManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_MemoryLevelManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_MemoryLevelManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_MemoryLevelManager

// @f4 0x142aa33e0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MemoryLevelManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MemoryLevelManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MemoryLevelManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MemoryLevelManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MemoryLevelManager

// @f4 0x142aa33f0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_MemoryLevelManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_MemoryLevelManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_MemoryLevelManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_MemoryLevelManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_MemoryLevelManager

// @f4 0x142aa3400  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_MemoryLevelManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_MemoryLevelManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_MemoryLevelManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_MemoryLevelManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_MemoryLevelManager

// @f4 0x142aa3410  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_MemoryLevelManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_MemoryLevelManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_MemoryLevelManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_MemoryLevelManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_MemoryLevelManager

// @f4 0x142aa3420  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_MemoryLevelManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_MemoryLevelManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_MemoryLevelManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_MemoryLevelManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_MemoryLevelManager

// @f4 0x142aa3430  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MemoryLevelManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MemoryLevelManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MemoryLevelManager);
}

// @f4 0x142aa3440  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_MemoryLevelManager[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_MemoryLevelManager()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_MemoryLevelManager, 0);
}

// @f4 0x142aa34b0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_MemoryLevelManager {
extern float fHk2BSScaleSC_MemoryLevelManager;
extern float fBS2HkScaleSC_MemoryLevelManager;

void init_bhkConvert_fBS2HkScaleSC_MemoryLevelManager()
{
    fBS2HkScaleSC_MemoryLevelManager = 1.0f / fHk2BSScaleSC_MemoryLevelManager;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_MemoryLevelManager

// @f4 0x142aa36b0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_MemoryLevelManager {
extern float fBS2HkScaleSC_MemoryLevelManager;
extern float vBS2HkScaleSC_MemoryLevelManager;
extern float vBS2HkScaleSC_m128_f32_1_MemoryLevelManager;
extern float vBS2HkScaleSC_m128_f32_2_MemoryLevelManager;

void init_bhkConvert_vBS2HkScaleSC_MemoryLevelManager()
{
	vBS2HkScaleSC_MemoryLevelManager = fBS2HkScaleSC_MemoryLevelManager;
	vBS2HkScaleSC_m128_f32_1_MemoryLevelManager = fBS2HkScaleSC_MemoryLevelManager;
	vBS2HkScaleSC_m128_f32_2_MemoryLevelManager = fBS2HkScaleSC_MemoryLevelManager;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_MemoryLevelManager

// @f4 0x142aa36e0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_MemoryLevelManager {
extern float fHk2BSScaleSC_MemoryLevelManager;
extern float vHk2BSScaleSC_MemoryLevelManager;
extern float vHk2BSScaleSC_m128_f32_1_MemoryLevelManager;
extern float vHk2BSScaleSC_m128_f32_2_MemoryLevelManager;

void init_bhkConvert_vHk2BSScaleSC_MemoryLevelManager()
{
	vHk2BSScaleSC_MemoryLevelManager = fHk2BSScaleSC_MemoryLevelManager;
	vHk2BSScaleSC_m128_f32_1_MemoryLevelManager = fHk2BSScaleSC_MemoryLevelManager;
	vHk2BSScaleSC_m128_f32_2_MemoryLevelManager = fHk2BSScaleSC_MemoryLevelManager;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_MemoryLevelManager

// @f4 0x142bdc180
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MemoryLevelManager {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::Entr...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MemoryLevelManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MemoryLevelManager

// @f4 0x142bdc190
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_MemoryLevelManager {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *,BSResource::EntryDBTrait...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_MemoryLevelManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_MemoryLevelManager

// @f4 0x142bdc1a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_MemoryLevelManager {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSDistantTreeBlock *,BSResource::EntryDBTraits<...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_MemoryLevelManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_MemoryLevelManager

// @f4 0x142bdc1b0
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSB...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk_MemoryLevelManager()
{
}

// @f4 0x142bdc1c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_MemoryLevelManager {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTr...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_MemoryLevelManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_MemoryLevelManager

// @f4 0x142bdc1d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MemoryLevelManager {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BS...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MemoryLevelManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MemoryLevelManager

// @f4 0x142bdc1e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_MemoryLevelManager {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::Data *,BSResource::En...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_MemoryLevelManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_MemoryLevelManager

// @f4 0x142bdc1f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_MemoryLevelManager {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSync...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_MemoryLevelManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_MemoryLevelManager

// @f4 0x142bdc200
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_MemoryLevelManager {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::St...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_MemoryLevelManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_MemoryLevelManager

// @f4 0x142bdc210
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_MemoryLevelManager {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVis...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_MemoryLevelManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_MemoryLevelManager

// @f4 0x142bdc220
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MemoryLevelManager {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSMo...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MemoryLevelManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MemoryLevelManager
