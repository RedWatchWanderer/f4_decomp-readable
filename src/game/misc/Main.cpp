// Functions of game/misc/Main in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>
#include "Setting.h"
#include <stdlib.h>
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "BSSimpleList.h"
#include <stdint.h>
#include <string.h>
#include <atomic>
#include "BSScrapArray.h"
#include <cstdint>

// @f4 0x140d35930
namespace ns_WinMain {
extern void* hInst;
extern void* pCmdLine;

uint8_t Main_StartUp(void*);
void Main_Run();
void Main_Shutdown();

int WinMain_Main(void* object, void*, void* value2)
{
    hInst = object;
    pCmdLine = value2;
    if (Main_StartUp(object) != 0) {
        Main_Run();
        Main_Shutdown();
    }
    return 0;
}
}   // namespace ns_WinMain

// @f4 0x140d359f0
namespace ns_lambda_3917b636_operator_call_Main {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_3917b636_operator_call_Main(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper((char*)BSTSingletonSDMBase_pinstanceS_4 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_lambda_3917b636_operator_call_Main

// @f4 0x140d35a40
namespace ns_lambda_4b841932_operator_call_Main {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_Main(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_4b841932_operator_call_Main

// @f4 0x140d35ab0
namespace ns_lambda_b4f61d57_operator_call_Main {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int lambda_b4f61d57_operator_call_Main(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace ns_lambda_b4f61d57_operator_call_Main

// @f4 0x140d35b10
namespace ns_lambda_8070c6ed_operator_call_Main {
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int lambda_8070c6ed_operator_call_Main(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}
}   // namespace ns_lambda_8070c6ed_operator_call_Main

// @f4 0x140d35b60
namespace ns_lambda_2ccfc522_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_2ccfc522_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_lambda_2ccfc522_operator_call

// @f4 0x140d35b90
namespace ns_lambda_99f846e7_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_99f846e7_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_lambda_99f846e7_operator_call

// @f4 0x140d35bb0
namespace ns_lambda_f5be4cdf_operator_call {
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// lambda_f5be4cdf_operator_call: notify the optional object, then report success.
int lambda_f5be4cdf_operator_call(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}
}   // namespace ns_lambda_f5be4cdf_operator_call

// @f4 0x140d35be0
namespace ns_lambda_f5be4cdf_helper_func_cdecl {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int lambda_f5be4cdf_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace ns_lambda_f5be4cdf_helper_func_cdecl

// @f4 0x140d379e0
namespace ns_Main_InitTES {
struct AllocationContextScope {
    int32_t saved;

    void Enter(int32_t context) { saved = etMemContextS_2; etMemContextS_2 = context; }
    void Leave() { etMemContextS_2 = saved; }
};

struct NodeProvider {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void* unk20();
};

struct ProviderList {
    uint8_t unk00[0x128];
    NodeProvider** entries;
    uint16_t unk130;
    uint16_t count;
};

struct SkyState;
struct SceneNode;
struct GameWorld;
struct TreeManager;

extern "C" void MemoryManager_UpdateInitState(void* heap, int* state);
extern "C" void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

extern "C" SkyState* Sky_GetInstance();
extern "C" GameWorld* TES_ctor(GameWorld* self, const char* path,
                                    SceneNode* first, SceneNode* second,
                                    SkyState* sky, SceneNode* third);

extern "C" ProviderList* Main_pLandLOD;
extern "C" SceneNode* Main_pObjectLOD;
extern "C" SkyState* Main_pSky;
extern "C" SceneNode* Main_pWaterLOD;
extern "C" GameWorld* tes_2;
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

extern "C" void TES_InitializeWater(GameWorld* self);
extern "C" void* BGSDecalManager_ctor(void* storage);
extern "C" void* BGSDismembermentManager_ctor(void* storage);
extern "C" void* BSTreeManager_ctor(void* storage);
extern "C" void BSTreeManager_SetCullingCamera(TreeManager* manager, void* camera);
extern "C" void BGSDynamicPersistenceManager_Create();
extern "C" void BGSLoadedReferenceCollection_Create();
extern "C" void* CombatManager_ctor(void* storage);
extern "C" void* BGSStoryManager_ctor(void* storage);
extern "C" void* BGSStoryTeller_ctor(void* storage);

extern "C" uint64_t BSTSingletonSDMBase_pinstanceS_292;
extern "C" void* BSTSingletonSDMOpStaticBuffer_MainCullingCamera_QBuffer_cBuffer;
extern "C" uint8_t MainCullingCamera_vftable[];
extern "C" uint64_t BSTSingletonSDMBase_pinstanceS_48;
extern "C" uint8_t BSTSingletonSDMOpStaticBuffer_BGSDecalManager_QBuffer_cBuffer;
extern "C" uint64_t BSTSingletonSDMBase_pinstanceS_50;
extern "C" uint8_t BSTSingletonSDMOpStaticBuffer_BGSDismembermentManager_QBuffer_cBuffer;
extern "C" uint64_t BSTSingletonSDMBase_pinstanceS_25;
extern "C" uint8_t BSTSingletonSDMOpStaticBuffer_BSTreeManager_QBuffer_cBuffer;
extern "C" uint64_t BSTSingletonSDMBase_pinstanceS_75;
extern "C" uint8_t BSTSingletonSDMOpStaticBuffer_CombatManager_QBuffer_cBuffer;
extern "C" uint64_t BSTSingletonSDMBase_pinstanceS_43;
extern "C" uint8_t BSTSingletonSDMOpStaticBuffer_BGSStoryManager_QBuffer_cBuffer;
extern "C" uint64_t BSTSingletonSDMBase_pinstanceS_19;
extern "C" uint8_t BSTSingletonSDMOpStaticBuffer_BGSStoryTeller_QBuffer_cBuffer;

struct GatherData {
    uint32_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
};

extern "C" void NiAVObject_Update(SceneNode* node, GatherData* data);

struct Entry {
    uint64_t unk00;
    const char* name;
};

extern "C" Entry* testFileA;
extern "C" Entry* pAppClassName;
extern "C" void* BSTSingletonSDMBase_pinstanceS_17;
extern "C" void* pBaseESMName;

extern "C" void* TESDataHandler_GetListFile(void* manager, const char* name);
extern "C" void TESFile_SetChecked(void* item, bool flag);
extern "C" bool TESDataHandler_SortAndLoadPluginsFromPluginsFile(void* manager, int mode);
extern "C" int BSsprintf_char_u_int64_char(char* buffer, size_t size, const char* format, ...);

extern "C" void AppResourceLoaders_InitSDM();
extern "C" void Main_CreatePlayerCharacter_void();
extern "C" void TESDataHandler_CompileFiles(void* manager, int mode);
extern "C" void BSTextureStreamer_RefreshFromSources();
extern "C" void BSSystemUtility_QInstance();
extern "C" void MemoryManager_CleanCompactingStore(void* heap, int mode);
extern "C" void Main_InitPlayerCharacter_void();
extern "C" void HavokSystem_SetupEventSinks();
extern "C" void Workshop_InitSDM();
extern "C" void InteractionUtils_InitSDM();

extern "C" float real_447a0000;
extern "C" float appTimer_fClamp;
extern "C" uint32_t iFPSClamp_uValue_str;

class NiNode;
class Main {
public:
    void InitTES(NiNode* pScene);   // src: PC_PDB_2019 0x140d379e0
};

void Main::InitTES(NiNode* pScene)
{
    AllocationContextScope context;

    context.Enter(0x56);
    void* sky = Sky_GetInstance();
    ProviderList* list = Main_pLandLOD;
    SceneNode* scene = Main_pObjectLOD;
    Main_pSky = (SkyState*)sky;
    SceneNode* node = (SceneNode*)list;
    if (node) {
        NodeProvider* child = list->count > 0 ? list->entries[0] : 0;
        node = child ? (SceneNode*)child->unk20() : 0;
    }

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x138, 0, false);
    GameWorld* tes;
    if (memory != 0)
        tes = TES_ctor((GameWorld*)memory, "DATA\\", scene, node,
                            (SkyState*)Main_pSky, Main_pWaterLOD);
    else
        tes = 0;
    GameWorld* result = tes;
    tes_2 = result;
    context.Leave();

    TES_InitializeWater(result);

    if (BSTSingletonSDMBase_pinstanceS_292 == 0) {
        BSTSingletonSDMOpStaticBuffer_MainCullingCamera_QBuffer_cBuffer = (void*)MainCullingCamera_vftable;
        BSTSingletonSDMBase_pinstanceS_292 = (uint64_t)&BSTSingletonSDMOpStaticBuffer_MainCullingCamera_QBuffer_cBuffer;
    }

    context.Enter(0x5c);
    if (BSTSingletonSDMBase_pinstanceS_48 == 0)
        BSTSingletonSDMBase_pinstanceS_48 = (uint64_t)BGSDecalManager_ctor(&BSTSingletonSDMOpStaticBuffer_BGSDecalManager_QBuffer_cBuffer);
    context.Leave();

    if (BSTSingletonSDMBase_pinstanceS_50 == 0)
        BSTSingletonSDMBase_pinstanceS_50 = (uint64_t)BGSDismembermentManager_ctor(&BSTSingletonSDMOpStaticBuffer_BGSDismembermentManager_QBuffer_cBuffer);

    uint64_t trees = BSTSingletonSDMBase_pinstanceS_25;
    if (trees == 0) {
        trees = (uint64_t)BSTreeManager_ctor(&BSTSingletonSDMOpStaticBuffer_BSTreeManager_QBuffer_cBuffer);
        BSTSingletonSDMBase_pinstanceS_25 = trees;
    }
    BSTreeManager_SetCullingCamera((TreeManager*)trees, (void*)BSTSingletonSDMBase_pinstanceS_292);
    BGSDynamicPersistenceManager_Create();
    BGSLoadedReferenceCollection_Create();

    if (BSTSingletonSDMBase_pinstanceS_75 == 0)
        BSTSingletonSDMBase_pinstanceS_75 = (uint64_t)CombatManager_ctor(&BSTSingletonSDMOpStaticBuffer_CombatManager_QBuffer_cBuffer);
    if (BSTSingletonSDMBase_pinstanceS_43 == 0)
        BSTSingletonSDMBase_pinstanceS_43 = (uint64_t)BGSStoryManager_ctor(&BSTSingletonSDMOpStaticBuffer_BGSStoryManager_QBuffer_cBuffer);
    if (BSTSingletonSDMBase_pinstanceS_19 == 0)
        BSTSingletonSDMBase_pinstanceS_19 = (uint64_t)BGSStoryTeller_ctor(&BSTSingletonSDMOpStaticBuffer_BGSStoryTeller_QBuffer_cBuffer);

    {
        context.Enter(0x68);
        GatherData data;
        data.unk00 = 0;
        data.unk08 = 0;
        data.unk10 = 0;
        data.unk18 = 0;
        NiAVObject_Update(reinterpret_cast<SceneNode*>(pScene), &data);
        context.Leave();
    }

    bool found = false;
    Entry** it = &testFileA;
    do {
        Entry* entry = *it;
        if (entry->name != 0 && entry->name[0] != 0) {
            void* item = TESDataHandler_GetListFile(BSTSingletonSDMBase_pinstanceS_17, entry->name);
            if (item != 0) {
                TESFile_SetChecked(item, true);
                found = true;
            }
        }
        ++it;
    } while (it != &pAppClassName);
    if (!found && !TESDataHandler_SortAndLoadPluginsFromPluginsFile(BSTSingletonSDMBase_pinstanceS_17, 0)) {
        char buffer[0x104];
        BSsprintf_char_u_int64_char(buffer, 0x104, "%s.ESM", pBaseESMName);
        void* item = TESDataHandler_GetListFile(BSTSingletonSDMBase_pinstanceS_17, buffer);
        if (item != 0)
            TESFile_SetChecked(item, true);
    }

    AppResourceLoaders_InitSDM();
    Main_CreatePlayerCharacter_void();
    TESDataHandler_CompileFiles(BSTSingletonSDMBase_pinstanceS_17, 0);
    BSTextureStreamer_RefreshFromSources();
    BSSystemUtility_QInstance();

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_CleanCompactingStore(&MemoryManager_Instance_cbuffer, 0);
    Main_InitPlayerCharacter_void();
    HavokSystem_SetupEventSinks();

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_CleanCompactingStore(&MemoryManager_Instance_cbuffer, 0);

    uint32_t value = iFPSClamp_uValue_str;
    if ((uint32_t)(value - 1) <= 0xc6) {
        if (value)
            appTimer_fClamp = real_447a0000 / (float)value;
        else
            *(uint32_t*)&appTimer_fClamp = 0;
    }

    Workshop_InitSDM();
    return InteractionUtils_InitSDM();
}
}   // namespace ns_Main_InitTES

// @f4 0x140d397e0
namespace ns_Main_OnIdle_UpdateIOManager {
extern "C" void CompactingStore_BatchDeallocateOperation_ctor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* self, void* arg);
extern "C" void MemoryManager_BeginBatchDeallocateCompactable(void* self, void* arg);
extern "C" void IOManager_UpdateQueue(void* self);
extern "C" void CompactingStore_BatchDeallocateOperation_dtor(void* self);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" void* pIOManager_2;

extern "C" void Main_OnIdle_UpdateIOManager()
{
    __declspec(align(128)) uint8_t buffer[0x80];
    CompactingStore_BatchDeallocateOperation_ctor(buffer);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_BeginBatchDeallocateCompactable(&MemoryManager_Instance_cbuffer, buffer);
    IOManager_UpdateQueue(pIOManager_2);
    CompactingStore_BatchDeallocateOperation_dtor(buffer);
}
}   // namespace ns_Main_OnIdle_UpdateIOManager

// @f4 0x140d39850
namespace ns_Main_OnIdle_GeneralUpdate {
void Calendar_Update(char*, float);
void BGSImpactManager_CleanCollisionSoundHistory(char*, char*);
extern char* BSTSingletonSDMBase_pinstanceS_34;
extern char* BSTSingletonSDMBase_pinstanceS_79;
extern char* Main_spWorldRoot;
extern char* appTimer_uiLastTime;
extern float appTimer_fDelta;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void Main_OnIdle_GeneralUpdate(char* arg0)
{
    uint8_t value1 = *reinterpret_cast<uint8_t*>((arg0 + 0x1D0));
    if (value1 == 0) {
        uint8_t value2 = *reinterpret_cast<uint8_t*>((arg0 + 0x2A));
        if (value2 == 0) {
            char* value3 = Main_spWorldRoot;
            float value4 = appTimer_fDelta;
            char* value5 = *reinterpret_cast<char**>(value3);
            (*reinterpret_cast<void (***)(char*, float)>(value3))[69](value3, value4);
            char* value7 = BSTSingletonSDMBase_pinstanceS_34;
            float value8 = appTimer_fDelta;
            Calendar_Update(value7, value8);
            char* value10 = appTimer_uiLastTime;
            char* value11 = BSTSingletonSDMBase_pinstanceS_79;
            BGSImpactManager_CleanCollisionSoundHistory(value11, value10);
        }
        return;
    }
}
}   // namespace ns_Main_OnIdle_GeneralUpdate

// @f4 0x140d398c0
namespace ns_Main_OnIdle_TreeUpdate {
// Source: disassembly of 0x140d398c0 + PC_PDB_2019 layout (pdb Main) + the map's decorated name of BSTreeManager::Update

class BSCullingProcess;
class BSTreeManager;

// the tree manager singleton's instance pointer
extern BSTreeManager* BSTSingletonSDMBase_pinstanceS_25;

// Game/Misc/BSTreeManager.h (only what is used here)
class BSTreeManager
{
public:
    // src: reasoned name (the singleton accessor; inline in the game). Q14: the call is spelled through the accessor
    // because the game reads the instance after the bool argument and before the camera call, which a direct read of
    // the global does not do (VS2012 then loads it after the call).
    static BSTreeManager* GetSingleton() { return BSTSingletonSDMBase_pinstanceS_25; }

    void Update(BSCullingProcess* apCuller, bool abPaused);   // PC_PDB_2019 0x140695b50
};

// DrawWorld::Q1stPersonCamera (named in the pack; the symbol map has no binding for it)
BSCullingProcess* DrawWorld_QGeometryListCullingProcess();

// Game/Misc/Main.h (PDB size 0x268; only the members used here)
class Main
{
public:
    void OnIdle_TreeUpdate();

    char cData00[0x2a];   // 0x0: what precedes sortedVisibleHighActorsA (0x8), uiLocalMapRenderDelay, bQuitGame .. bReloadContent
    bool bFreezeTime;   // 0x2a
    bool bFreezeNextFrame;   // 0x2b
    char cData2c[0x1a4];   // 0x2c: hWnd .. pPageCache
    bool bInMenuMode;   // 0x1d0
};

// src: PC_PDB_2019 0x140d398c0
void Main::OnIdle_TreeUpdate()
{
    BSTreeManager::GetSingleton()->Update(DrawWorld_QGeometryListCullingProcess(), bInMenuMode || bFreezeTime);
}
}   // namespace ns_Main_OnIdle_TreeUpdate

// @f4 0x140d39910
namespace ns_Main_OnIdle_AI {
char* TES_GetSkyCell(char*);
void TESObjectCELL_CheckSkyCellActorsProcessLevel(char*);
void ProcessLists_ChangeProcessLevelTempList(char*);
void ProcessLists_UpdateFollowerTempList(char*);
void ProcessLists_ProcessInitPackageLocationsQueue(char*);
void ProcessLists_ProcessInitAnimPositionQueue(char*);
void ProcessLists_ProcessSyncPositionQueue(char*);
void ProcessLists_PopIdleChatterActorList(char*);
void ProcessLists_PopRandomDialogueActorList(char*);
extern char* BSTSingletonSDMBase_pinstanceS_15;
extern char* tes_2;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void Main_OnIdle_AI(char* arg0)
{
    uint8_t value1 = *reinterpret_cast<uint8_t*>((arg0 + 0x1D0));
    if (value1 == 0) {
        uint8_t value2 = *reinterpret_cast<uint8_t*>((arg0 + 0x2A));
        if (value2 == 0) {
            char* value3 = tes_2;
            char* result4 = TES_GetSkyCell(value3);
            if (result4 != 0) {
                TESObjectCELL_CheckSkyCellActorsProcessLevel(result4);
            }
            char* value7 = BSTSingletonSDMBase_pinstanceS_15;
            ProcessLists_ChangeProcessLevelTempList(value7);
            char* value9 = BSTSingletonSDMBase_pinstanceS_15;
            ProcessLists_UpdateFollowerTempList(value9);
            char* value11 = BSTSingletonSDMBase_pinstanceS_15;
            ProcessLists_ProcessInitPackageLocationsQueue(value11);
            char* value13 = BSTSingletonSDMBase_pinstanceS_15;
            ProcessLists_ProcessInitAnimPositionQueue(value13);
            char* value15 = BSTSingletonSDMBase_pinstanceS_15;
            ProcessLists_ProcessSyncPositionQueue(value15);
            char* value17 = BSTSingletonSDMBase_pinstanceS_15;
            ProcessLists_PopIdleChatterActorList(value17);
            char* value19 = BSTSingletonSDMBase_pinstanceS_15;
            ProcessLists_PopRandomDialogueActorList(value19);
        }
        return;
    }
}
}   // namespace ns_Main_OnIdle_AI

// @f4 0x140d399c0
namespace ns_Main_OnIdle_UpdatePathingAndNavMesh {
// src: PC_PDB_2019 0x140d399c0

extern "C" __declspec(thread) unsigned int etMemContextS_2;
extern "C" unsigned int BSPathManager_QInstance_local_static_guard;
extern "C" char BSPathManager_QInstance_instance[];
extern "C" void atexit_BSPathManager_QInstance_instance(void);

namespace BSJobs { class JobList; }
extern "C" void BSPathManager_ctor(void*);
extern "C" void BSPathManager_Update(void*, void*);

class Main {
public:
    void OnIdle_UpdatePathingAndNavMesh(BSJobs::JobList* apPhysicsPathingJobList) throw();
    unsigned char pad0[0x2a];
    unsigned char byte2a;
    unsigned char pad2b[0x100];
};

void Main::OnIdle_UpdatePathingAndNavMesh(BSJobs::JobList* apPhysicsPathingJobList) throw()
{
    typedef struct { unsigned int v; } Saved;
    Saved saved;
    saved.v = etMemContextS_2;
    etMemContextS_2 = 0x4a;

    if (byte2a == 0)
    {
        unsigned int flags = BSPathManager_QInstance_local_static_guard;
        if ((flags & 1) == 0)
        {
            BSPathManager_QInstance_local_static_guard = flags | 1;
            BSPathManager_ctor(BSPathManager_QInstance_instance);
            atexit(atexit_BSPathManager_QInstance_instance);
        }
        BSPathManager_Update(&BSPathManager_QInstance_instance, apPhysicsPathingJobList);
    }

    etMemContextS_2 = saved.v;
}
}   // namespace ns_Main_OnIdle_UpdatePathingAndNavMesh

// @f4 0x140d39b30
namespace ns_Main_OnIdle_ScaleLOD {
extern "C" void* TES_GetWorldSpace(void* self);
extern "C" void* TESWorldSpace_GetParentWorld(void* self, int a);

extern "C" int Main_iSceneIsComplex;
extern "C" void* tes_2;
extern "C" void* pPlayer_2;
extern "C" float fLODFadeOutObjectMultComplex_uValue_str;
extern "C" float fLODFadeOutItemMultComplex_uValue_str;
extern "C" float fLODFadeOutActorMultComplex_uValue_str;
extern "C" float fLODFadeOutObjectMultCity_uValue_str;
extern "C" float fLODFadeOutItemMultCity_uValue_str;
extern "C" float fLODFadeOutActorMultCity_uValue_str;
extern "C" float fLODFadeOutObjectMultInterior_uValue_str;
extern "C" float fLODFadeOutItemMultInterior_uValue_str;
extern "C" float fLODFadeOutActorMultInterior_uValue_str;
extern "C" float BSFadeNode_fLODFadeOutObjectMult;
extern "C" float BSFadeNode_fLODFadeOutItemMult;
extern "C" float BSFadeNode_fLODFadeOutActorMult;

struct Cls {
    uint8_t unk00[0xb8];
    void* unk_b8;
};

struct Cls2 {
    uint8_t unk00[0x40];
    uint8_t flags;
};

extern "C" void Main_OnIdle_ScaleLOD()
{
    if (Main_iSceneIsComplex != 0) {
        BSFadeNode_fLODFadeOutObjectMult = fLODFadeOutObjectMultComplex_uValue_str;
        BSFadeNode_fLODFadeOutItemMult = fLODFadeOutItemMultComplex_uValue_str;
        BSFadeNode_fLODFadeOutActorMult = fLODFadeOutActorMultComplex_uValue_str;
        return;
    }
    void* p = TES_GetWorldSpace(tes_2);
    if (p != nullptr) {
        void* q = TES_GetWorldSpace(tes_2);
        void* r = TESWorldSpace_GetParentWorld(q, 1);
        if (r != nullptr) {
            BSFadeNode_fLODFadeOutObjectMult = fLODFadeOutObjectMultCity_uValue_str;
            BSFadeNode_fLODFadeOutItemMult = fLODFadeOutItemMultCity_uValue_str;
            BSFadeNode_fLODFadeOutActorMult = fLODFadeOutActorMultCity_uValue_str;
            return;
        }
    }
    void* g = pPlayer_2;
    if (g != nullptr) {
        Cls* obj = static_cast<Cls*>(g);
        void* c = obj->unk_b8;
        if (c != nullptr) {
            Cls2* c2 = static_cast<Cls2*>(c);
            if ((c2->flags & 1) != 0) {
                BSFadeNode_fLODFadeOutObjectMult = fLODFadeOutObjectMultInterior_uValue_str;
                BSFadeNode_fLODFadeOutItemMult = fLODFadeOutItemMultInterior_uValue_str;
                BSFadeNode_fLODFadeOutActorMult = fLODFadeOutActorMultInterior_uValue_str;
                return;
            }
        }
    }
    BSFadeNode_fLODFadeOutObjectMult = 1.0f;
    BSFadeNode_fLODFadeOutItemMult = 1.0f;
    BSFadeNode_fLODFadeOutActorMult = 1.0f;
}
}   // namespace ns_Main_OnIdle_ScaleLOD

// @f4 0x140d39c60
namespace ns_Main_OnIdle_UpdateMessageBox {
// Does nothing (an empty override or callback).
void Main_OnIdle_UpdateMessageBox()
{
}
}   // namespace ns_Main_OnIdle_UpdateMessageBox

// @f4 0x140d39c70
namespace ns_Main_OnIdle_UpdateTimer {
struct TimerState;

extern uint8_t bChangeTimeMultSlowly_uValue_str;
extern uint8_t appTimer_bUseGlobalTimeMultiplierTarget;
extern uint64_t appTimer_2;
extern uint64_t BSTimer_uiFrequency;
extern float fHavokTauRatio_uValue_str;
extern float bhkWorld_fTauRatio;
extern uint8_t* BSTSingletonSDMBase_pinstanceS_57;
extern float appTimer_fDelta;
extern uint32_t Main_iSceneIsComplex;
extern uint8_t Main_bGameSystemsShouldUpdate;
extern float Main_fFrameAnimTime;
extern void* BSTSingletonSDMBase_pinstanceS_45;

void BSTimer_UpdateGlobalTimeMultiplier();
uint64_t BSTimer_GetHighPrecisionTime(void*);
void BSTimer_Update_u_int(void*, uint64_t);
void bhkWorld_SetDeltaTime(float, uint8_t, uint8_t);
void GameVM_UpdateTime(void*);

void Main_OnIdle_UpdateTimer(TimerState* timerState)
{
    uint8_t* state = (uint8_t*)timerState;
    appTimer_bUseGlobalTimeMultiplierTarget = bChangeTimeMultSlowly_uValue_str;

    if (state[0x1D0] == 0) {
        BSTimer_UpdateGlobalTimeMultiplier();
    }

    uint64_t now = BSTimer_GetHighPrecisionTime(&appTimer_2);
    uint64_t elapsed = (now - appTimer_2) * 1000;
    BSTimer_Update_u_int(&appTimer_2, elapsed / BSTimer_uiFrequency);

    bhkWorld_fTauRatio = fHavokTauRatio_uValue_str;

    if (state[0x1D0] == 0) {
        uint8_t* timerObject = BSTSingletonSDMBase_pinstanceS_57;
        float delta = appTimer_fDelta;
        uint8_t isMode1 = (*(uint32_t*)(timerObject + 0x40) == 1);
        uint8_t isFlagSet = (Main_iSceneIsComplex != 0);
        bhkWorld_SetDeltaTime(delta, isFlagSet, isMode1);
    }

    float outDelta;
    if (state[0x1D0] != 0) {
        outDelta = 0.0f;
    } else {
        outDelta = appTimer_fDelta;
    }

    Main_fFrameAnimTime = outDelta;
    if (Main_bGameSystemsShouldUpdate != 0) {
        GameVM_UpdateTime(BSTSingletonSDMBase_pinstanceS_45);
    }
}
}   // namespace ns_Main_OnIdle_UpdateTimer

// @f4 0x140d39d50
namespace ns_Main_OnIdle_PollControls {
extern float appTimer_fRealTimeDelta;
extern void* BSTSingletonSDMBase_pinstanceS_85;
extern void* BSTSingletonSDMBase_pinstanceS_111;
extern void* BSTSingletonSDMBase_pinstanceS_116;
extern void* BSTSingletonSDMBase_pinstanceS_120;
extern void* BSTSingletonSDMBase_pinstanceS_172;
void GameUIModel_OnIdle_PollControls(void*);
void Console_ProcessHotkeyManagerInput();
void BSInputDeviceManager_PollInputDevices(void*, float);
void BSInputEventQueue_StartInputProcessing(void*, void*);

void Main_OnIdle_PollControls()
{
    BSInputDeviceManager_PollInputDevices(BSTSingletonSDMBase_pinstanceS_116, appTimer_fRealTimeDelta);
    Console_ProcessHotkeyManagerInput();
    GameUIModel_OnIdle_PollControls(BSTSingletonSDMBase_pinstanceS_172);
    BSInputEventQueue_StartInputProcessing(BSTSingletonSDMBase_pinstanceS_120, BSTSingletonSDMBase_pinstanceS_85);
    BSInputEventQueue_StartInputProcessing(BSTSingletonSDMBase_pinstanceS_120, BSTSingletonSDMBase_pinstanceS_111);
}
}   // namespace ns_Main_OnIdle_PollControls

// @f4 0x140d39db0
namespace ns_Main_OnIdle_UpdateAudio {
extern float fAudioRumblePowerAttackAdj_uValue_str;
extern void* pPlayer_2;

void BGSAudioMonitors_Update(float);
void TESAudio_DoUpdates();
uint8_t Actor_IsPowerAttacking(void*);
void BSMusicManager_Update();

void Main_OnIdle_UpdateAudio()
{
    BSMusicManager_Update();
    TESAudio_DoUpdates();
    if (pPlayer_2 != 0) {
        if (Actor_IsPowerAttacking(pPlayer_2) != 0) {
            BGSAudioMonitors_Update(fAudioRumblePowerAttackAdj_uValue_str);
            return;
        }
    }
    BGSAudioMonitors_Update(0.0f);
}
}   // namespace ns_Main_OnIdle_UpdateAudio

// @f4 0x140d39e00
namespace ns_Main_OnIdle_UpdateProcessLists {
extern void* BSTSingletonSDMBase_pinstanceS_15;
extern void* pPlayer_2;
void ProcessLists_UpdateProcessLists(void* p);
void PlayerCharacter_UpdateAutoAimActor(void* p, float f, int z);

struct Obj {
    char pad[0x2a];
    bool b;
    char pad2[0x1d0 - 0x2b];
    bool a;
    void Main_OnIdle_UpdateProcessLists();
};

void Obj::Main_OnIdle_UpdateProcessLists() {
    if (!a && !b) {
        ProcessLists_UpdateProcessLists(BSTSingletonSDMBase_pinstanceS_15);
        return;
    }
    if (a || b) {
        PlayerCharacter_UpdateAutoAimActor(pPlayer_2, 0.0f, 0);
    }
}
}   // namespace ns_Main_OnIdle_UpdateProcessLists

// @f4 0x140d39e40
namespace ns_Main_OnIdle_UpdatePlayer {
class AIProcess;
class Actor;
class PlayerCamera;
class PlayerCharacter;
class TESObjectREFR;
class VATS;
struct PlayerUpdateEvent {};

struct PlayerVTable {
    void *pad0[0x460 / 8];
    void *(*Get3D)(PlayerCharacter *);
    void *pad1[(0x4f8 - 0x468) / 8];
    void (*UpdateAnimation)(PlayerCharacter *, float);
    void *pad2[(0x600 - 0x500) / 8];
    bool (*IsDead)(PlayerCharacter *, bool);
    void *pad3[(0x678 - 0x608) / 8];
    void (*UpdateCamera)(PlayerCharacter *, float);
};

class PlayerCharacter {
public:
    PlayerVTable *vtable;
    char pad[0x130 - 8];
    unsigned int uiActorStateFlags;
    char pad2[0x300 - 0x134];
    AIProcess *pCurrentProcess;
    unsigned int GetLifeState() const { return (uiActorStateFlags >> 17) & 0xf; }
};

extern float VATS_GetUpdateMult(VATS const *self, TESObjectREFR const *apUpdatingRef) throw();
extern void Actor_UpdateMovement(PlayerCharacter *self, float afTimeDelta) throw();
extern void Actor_UpdatePickNodes(PlayerCharacter *self) throw();
extern bool PlayerCharacter_IsSleepingorResting(PlayerCharacter *self) throw();
extern void Actor_UpdateMagic(PlayerCharacter *self, float afDelta) throw();
extern void PlayerCharacter_ProcessSpellExpiredFeedback() throw();
extern void PlayerCharacter_UpdateScenegraph(PlayerCharacter *self) throw();
extern void AIProcess_ResolveEquipmentQueue(AIProcess *self, PlayerCharacter *apActor) throw();
extern bool PlayerCamera_QCameraEquals(PlayerCamera const *self, unsigned int auiState) throw();
extern void PlayerCharacter_UpdateFreeCamera(PlayerCharacter *self, float afDelta, bool abFreezeTime) throw();
extern float VATS_GetPlayerUpdateMult(VATS const *self) throw();
extern void PlayerCharacter_Update3rdPSceneGraph(PlayerCharacter *self) throw();
extern void BSTEventSource_PlayerUpdateEvent_Notify(void *self, PlayerUpdateEvent const &arEvent) throw();
extern char *BSTGlobalEvent_EventSource_PlayerUpdateEvent_ctor(void *self, void *apKillSDMEventSource) throw();

extern PlayerCharacter *pPlayer_2;
extern VATS *BSTSingletonSDMBase_pinstanceS_57;
extern PlayerCamera *BSTSingletonSDMBase_pinstanceS_6;
extern float appTimer_fDelta;
extern char *BSTSingletonSDMBase_pinstanceS_259;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_153[];
extern char *BSTSingletonSDMBase_pinstanceS_8;

static inline char *GetPlayerUpdateEventSource() {
    if (!BSTSingletonSDMBase_pinstanceS_259)
        BSTSingletonSDMBase_pinstanceS_259 = BSTGlobalEvent_EventSource_PlayerUpdateEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_153, BSTSingletonSDMBase_pinstanceS_8 + 16);
    return BSTSingletonSDMBase_pinstanceS_259;
}

class Main {
public:
    void *vtable;
    char pad[0x2a - 8];
    bool bFreezeTime;
    char pad2[0x1d0 - 0x2b];
    bool bInMenuMode;
    void OnIdle_UpdatePlayer();
};

// src: PC_PDB_2019 0x140d39e40
void Main::OnIdle_UpdatePlayer() {
    if (!bInMenuMode && !bFreezeTime) {
        float fDelta = appTimer_fDelta;
        float fUpdateDelta = VATS_GetUpdateMult(BSTSingletonSDMBase_pinstanceS_57, (TESObjectREFR *)pPlayer_2) * fDelta;
        Actor_UpdateMovement(pPlayer_2, fUpdateDelta);
        Actor_UpdatePickNodes(pPlayer_2);
        pPlayer_2->vtable->UpdateAnimation(pPlayer_2, fUpdateDelta);
        if (!pPlayer_2->vtable->IsDead(pPlayer_2, false) && pPlayer_2->GetLifeState() != 1 &&
            !PlayerCharacter_IsSleepingorResting(pPlayer_2)) {
            Actor_UpdateMagic(pPlayer_2, 0.0f);
            PlayerCharacter_ProcessSpellExpiredFeedback();
        }
        PlayerCharacter_UpdateScenegraph(pPlayer_2);
        AIProcess_ResolveEquipmentQueue(pPlayer_2->pCurrentProcess, pPlayer_2);
    }
    if (PlayerCamera_QCameraEquals(BSTSingletonSDMBase_pinstanceS_6, 3)) {
        if (pPlayer_2->vtable->Get3D(pPlayer_2))
            PlayerCharacter_UpdateFreeCamera(pPlayer_2, appTimer_fDelta, bFreezeTime);
    } else if (!bInMenuMode) {
        if (pPlayer_2->vtable->Get3D(pPlayer_2) && !bFreezeTime) {
            PlayerCharacter *pPlayer = pPlayer_2;
            float fDelta = appTimer_fDelta;
            pPlayer->vtable->UpdateCamera(pPlayer, VATS_GetPlayerUpdateMult(BSTSingletonSDMBase_pinstanceS_57) * fDelta);
        }
        PlayerCharacter_Update3rdPSceneGraph(pPlayer_2);
    }
    BSTEventSource_PlayerUpdateEvent_Notify(GetPlayerUpdateEventSource() + 16, PlayerUpdateEvent());
}
}   // namespace ns_Main_OnIdle_UpdatePlayer

// @f4 0x140d3a040
namespace ns_Main_OnIdle_UpdateCurrentGridCell {
extern "C" uint8_t UpdateCurrentGridCell_PlayerOnFlyingMount_void(void* self);
extern "C" void TES_UpdateCurrentGridCell(void* a, void* b, uint8_t c, uint32_t d);
extern "C" void* pPlayer_2;
extern "C" void* tes_2;

extern "C" void Main_OnIdle_UpdateCurrentGridCell(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    if (p[0x1D0] != 0) {
        return;
    }
    if (p[0x2A] != 0) {
        return;
    }
    if (UpdateCurrentGridCell_PlayerOnFlyingMount_void(self) != 0) {
        return;
    }
    void* rdx = reinterpret_cast<uint8_t*>(pPlayer_2) + 0xD0;
    void* rcx = tes_2;
    TES_UpdateCurrentGridCell(rcx, rdx, 1, 0);
}
}   // namespace ns_Main_OnIdle_UpdateCurrentGridCell

// @f4 0x140d3a090
namespace ns_Main_OnIdle_UpdateAnimationsAndEffects {
void BSProceduralLightningController_Flush();

void Main_OnIdle_UpdateAnimationsAndEffects(void)
{
    BSProceduralLightningController_Flush();
    return;
}
}   // namespace ns_Main_OnIdle_UpdateAnimationsAndEffects

// @f4 0x140d3a330
namespace ns_Main_OnIdle_UpdateImageSpace {
// Ref-counted pointer to a scene object (Gamebryo NiPointer).
template <class T>
class NiPointer {
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer(const NiPointer& arPointer) : m_pObject(arPointer.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(const NiPointer& arPointer)
    {
        T* pOld = m_pObject;
        T* pNew = arPointer.m_pObject;
        if (pOld != pNew) {
            if (pNew)
                pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    typedef T* pointer;
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// An image space modifier instance that is alive in the modifier list.
class ImageSpaceModifierInstance : public NiRefObject {
public:
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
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
    virtual bool IsExpired();
    virtual void Apply();

    void UpdateAge();
    bool GetFlag4() const { return ((m_uiFlags >> 4) & 1) != 0; }

    unsigned int m_unk0c;
    float m_fStrength;
    void* m_pTarget;
    float m_fAge;
    unsigned int m_uiFlags;
};

class ImageSpaceModifierInstanceForm {
public:
    static void UpdateCrossFade();
};

class ImageSpaceManager {
public:
    void ResetToBaseData();

    char pad00[0x1a8];
    float fMotionBlurIntensity;
    float fMotionBlurMaxBlur;
};

class ImageSpaceHolder {
public:
    char pad00[0x140];
    void* pBaseData;
};

class ImageSpaceModifierList {
public:
    char pad00[0xa0];
    BSSimpleList<NiPointer<ImageSpaceModifierInstance> > lInstances;
};

extern float fMotionBlurIntensity_uValue_str;
extern float fMotionBlurMaxBlur_uValue_str;
extern bool TESImageSpaceModifier_bEnable;
extern void* BSShaderManager_spCamera;
extern ImageSpaceManager* ImageSpaceManager_pInstance;
extern ImageSpaceHolder* Main_spWorldRoot;
extern ImageSpaceModifierList* tes_2;

extern "C" void BSSimpleList_NiPointer_ImageSpaceModifierInstance_dtor(void* apNode);
extern "C" void ImageSpaceManager_FinishApplyModifiers(void* apManager);

typedef BSSimpleList<NiPointer<ImageSpaceModifierInstance> > Node;

// Returns the node's memory to the engine heap (its value was destroyed by BSSimpleList_NiPointer_ImageSpaceModifierInstance_dtor).
__forceinline void FreeNode(Node* apNode)
{
    BSSimpleList_NiPointer_ImageSpaceModifierInstance_dtor(apNode);
    MemoryManager::Instance().Deallocate(apNode, false);
}

class Main {
public:
    void OnIdle_UpdateImageSpace(bool abAdvanceTime);
};

// src: PC_PDB_2019 0x140d3a330
void Main::OnIdle_UpdateImageSpace(bool abAdvanceTime)
{
    float fIntensity = fMotionBlurIntensity_uValue_str;
    float fMaxBlur = fMotionBlurMaxBlur_uValue_str;
    ImageSpaceManager_pInstance->fMotionBlurIntensity = fIntensity;
    ImageSpaceManager_pInstance->fMotionBlurMaxBlur = fMaxBlur;

    void* pSaved = BSShaderManager_spCamera;
    BSShaderManager_spCamera = Main_spWorldRoot->pBaseData;
    ImageSpaceModifierInstanceForm::UpdateCrossFade();
    ImageSpaceManager_pInstance->ResetToBaseData();

    Node* pIter = &tes_2->lInstances;
    while (pIter) {
        ImageSpaceModifierInstance* pInstance = pIter->m_item;
        if (pInstance) {
            if (abAdvanceTime)
                pInstance->UpdateAge();
            if (pInstance->IsExpired() || pInstance->GetFlag4()) {
                pInstance->IncRefCount();
                Node* pNext = pIter->m_pkNext;
                if (pNext || pIter->m_item) {
                    Node* pCur = pIter;
                    Node* pPrev = pIter;
                    while (pCur && pCur->m_item != pInstance) {
                        pPrev = pCur;
                        pCur = pCur->m_pkNext;
                    }
                    if (pCur) {
                        if (pCur == pIter) {
                            if (pNext) {
                                pIter->m_pkNext = pNext->m_pkNext;
                                pIter->m_item = pNext->m_item;
                                pNext->m_pkNext = 0;
                                FreeNode(pNext);
                            } else {
                                pIter->m_item = 0;
                            }
                        } else {
                            pPrev->m_pkNext = pCur->m_pkNext;
                            pCur->m_pkNext = 0;
                            FreeNode(pCur);
                        }
                    }
                }
                pInstance->DecRefCount();
                pInstance->m_uiFlags &= ~0x10u;
                continue;
            } else if (TESImageSpaceModifier_bEnable) {
                pInstance->Apply();
            }
        }
        pIter = pIter->m_pkNext;
    }

    ImageSpaceManager_FinishApplyModifiers(ImageSpaceManager_pInstance);
    BSShaderManager_spCamera = pSaved;
}
}   // namespace ns_Main_OnIdle_UpdateImageSpace

// @f4 0x140d3a560
namespace ns_Main_OnIdle_PostThreadsProcess {
extern float fTaskQueueBudgetMS_uValue_str;
extern void* TaskQueueInterface_pInstance;
void Script_RunDelayedScriptActionsOnReferences();
void TaskQueueInterface_ProcessQueues(void*, float, int);

void Main_OnIdle_PostThreadsProcess()
{
    Script_RunDelayedScriptActionsOnReferences();
    TaskQueueInterface_ProcessQueues(TaskQueueInterface_pInstance, fTaskQueueBudgetMS_uValue_str * 0.5f, 8);
}
}   // namespace ns_Main_OnIdle_PostThreadsProcess

// @f4 0x140d3b4e0
namespace ns_Main_UpdateNonRenderSafeAITasks {
extern "C" void TaskQueueInterface_ProcessQueues(void* self, float value, uint32_t count);
extern "C" void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
extern "C" void BGSStoryEventManager_ProcessEvents(void* self);
extern "C" void Explosion_Manager_Update_void(void* self);
extern "C" void BGSSynchronizedAnimationManager_ProcessesScenes(void* self);
extern "C" void TESObjectCELL_PerformQueuedLoadedRefArrayOperations();
extern "C" void BGSGrassManager_ProcessAttachQueue(void* self);
extern "C" void BSPortalGraph_ProcessQueue(void* self);
extern "C" void CombatManager_UpdateMainThread(void* self, uint8_t flag);
extern "C" float fTaskQueueBudgetMS_uValue_str;
extern "C" void* TaskQueueInterface_pInstance;
extern "C" void* BSTSingletonSDMBase_pinstanceS_262;
extern "C" void* BSTSingletonSDMBase_pinstanceS_73;
extern "C" void* BSTSingletonSDMBase_pinstanceS_29;
extern "C" void* BSShaderManager_St;
extern "C" uint8_t Main_bGameSystemsShouldUpdate;
extern "C" float fCellAppTime_2;
extern "C" float BGSDestructibleObjectForm_fLastTime;
extern "C" void* BSTSingletonSDMBase_pinstanceS_75;

struct Cls {
    uint8_t unk00[0x2a];
    uint8_t unk2a;
    uint8_t unk2b[0x1d0 - 0x2b];
    uint8_t unk1d0;
};

extern "C" void Main_UpdateNonRenderSafeAITasks(Cls* self)
{
    TaskQueueInterface_ProcessQueues(TaskQueueInterface_pInstance, fTaskQueueBudgetMS_uValue_str, 8);
    void* r = BSTSingletonImplicit_BGSStoryEventManager_QInstance();
    BGSStoryEventManager_ProcessEvents(r);
    Explosion_Manager_Update_void(BSTSingletonSDMBase_pinstanceS_262);
    BGSSynchronizedAnimationManager_ProcessesScenes(BSTSingletonSDMBase_pinstanceS_73);
    TESObjectCELL_PerformQueuedLoadedRefArrayOperations();
    BGSGrassManager_ProcessAttachQueue(BSTSingletonSDMBase_pinstanceS_29);
    void* p = BSShaderManager_St;
    void* q = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x238);
    if (q != nullptr) {
        BSPortalGraph_ProcessQueue(q);
    }
    BGSDestructibleObjectForm_fLastTime = fCellAppTime_2;
    if (Main_bGameSystemsShouldUpdate != 0) {
        if (self->unk1d0 != 0 || self->unk2a != 0) {
            CombatManager_UpdateMainThread(BSTSingletonSDMBase_pinstanceS_75, 1);
            return;
        }
        CombatManager_UpdateMainThread(BSTSingletonSDMBase_pinstanceS_75, 0);
        return;
    }
}
}   // namespace ns_Main_UpdateNonRenderSafeAITasks

// @f4 0x140d3b5c0
namespace ns_Main_RequestQuitGame {
// An object with a byte flag at +0x24.  src: reasoned name
struct Object {
    char unknown000[0x24];
    uint8_t flag;

    void Main_RequestQuitGame();
};

void InitGameDataThread_WaitFinished(Object* object);

// Runs the shared step, then sets the flag to 1.
void Object::Main_RequestQuitGame()
{
    InitGameDataThread_WaitFinished(this);
    flag = 1;
}
}   // namespace ns_Main_RequestQuitGame

// @f4 0x140d3b6f0
namespace ns_Main_OnSettingsLoaded {
extern "C" {
void TESAudio_ApplyAllCategoryPrefSettings();
uint8_t BSAudioManager_QInitialized();
float* TESAudio_QMasterAudioVolumeSetting();
void* BSAudioManager_QInstance();
void BSAudioManager_SetMasterVolume(void* p, float f);
void Rumble_SetRumble(bool b);
void* UserEvents_QMove();
void ControlMap_RemapButton(void* a, void* b, int c, int d);
extern uint8_t bGamePadRumble_G_uValue_str;
extern uint8_t bGamepadEnable_G_uValue_str;
extern uint8_t bInvertMovementThumbstick_uValue_str;
extern void* BSTSingletonSDMBase_pinstanceS_84;
}

extern "C" void Main_OnSettingsLoaded()
{
    TESAudio_ApplyAllCategoryPrefSettings();
    if (BSAudioManager_QInitialized()) {
        float v = TESAudio_QMasterAudioVolumeSetting()[2];
        BSAudioManager_SetMasterVolume(BSAudioManager_QInstance(), v);
    }
    Rumble_SetRumble(bGamePadRumble_G_uValue_str && bGamepadEnable_G_uValue_str);
    if (bInvertMovementThumbstick_uValue_str) {
        void* p = BSTSingletonSDMBase_pinstanceS_84;
        if (p) {
            ControlMap_RemapButton(p, UserEvents_QMove(), 2, 12);
        }
    }
}
}   // namespace ns_Main_OnSettingsLoaded

// @f4 0x140d3b790
namespace ns_Main_OnGameSettingsLoaded {
// Does nothing (an empty override or callback).
void Main_OnGameSettingsLoaded()
{
}
}   // namespace ns_Main_OnGameSettingsLoaded

// @f4 0x140d3b7a0
namespace ns_Main_OnInitAllFormsStart {
struct Target;
Target* BSTSingletonImplicit_StageEventSource_QInstance();
void BSTEventSource_MainStatus_StageEvent_Notify(Target* target, uint32_t* value);

// Hands the shared target the value 1.
void Main_OnInitAllFormsStart()
{
    uint32_t value = 1;
    BSTEventSource_MainStatus_StageEvent_Notify(BSTSingletonImplicit_StageEventSource_QInstance(), &value);
}
}   // namespace ns_Main_OnInitAllFormsStart

// @f4 0x140d3b7d0
namespace ns_Main_CheckForExit {
extern "C" {
    void* BSSystemUtility_QInstance();
}

struct TargetObject {
    uint8_t unk00[0xbd];
    uint8_t flag;
};

extern "C" uint8_t Main_CheckForExit() {
    uint8_t result = 0;
    void* rax = BSSystemUtility_QInstance();
    TargetObject* self = reinterpret_cast<TargetObject*>(rax);

    if (self->flag != 0) {
        result = 1;
    }

    return result;
}
}   // namespace ns_Main_CheckForExit

// @f4 0x140d3bef0
namespace ns_Main_HandlePlayerWaitSleep {
// The four global singleton pointers the notification is forwarded to.  Each is
// loaded into rcx before the corresponding call.
extern void* BSTSingletonSDMBase_pinstanceS_262;
extern void* BSTSingletonSDMBase_pinstanceS_264;
extern void* BSTSingletonSDMBase_pinstanceS_42;
extern void* BSTSingletonSDMBase_pinstanceS_261;

void Explosion_Manager_Update_float(void* target, double value);
void Hazard_Manager_Update_float(void* target, double value);
void Projectile_Manager_Update_float(void* target, double value);
void NonActorMagicCaster_Manager_Update(void* target, double value, int mode);

// Stand-in for the class that owns this forwarding routine: `this` is unused,
// the only explicit argument is the double carried in xmm1.
struct NotificationForwarder {
    void Main_HandlePlayerWaitSleep(double value);
};

void NotificationForwarder::Main_HandlePlayerWaitSleep(double value) {
    Explosion_Manager_Update_float(BSTSingletonSDMBase_pinstanceS_262, value);
    Hazard_Manager_Update_float(BSTSingletonSDMBase_pinstanceS_264, value);
    Projectile_Manager_Update_float(BSTSingletonSDMBase_pinstanceS_42, value);
    return NonActorMagicCaster_Manager_Update(BSTSingletonSDMBase_pinstanceS_261, value, 0);
}
}   // namespace ns_Main_HandlePlayerWaitSleep

// @f4 0x140d3bf50
namespace ns_Main_StartOfFrameUpdate {
class BGSLocation;
class BSSystemUtility;
class IMessageBoxCallback;
class Main;
class MessageMenuManager;
class NiPoint3;
class TES;
class TESDataHandler;
class TESObjectCELL;
class TESObjectREFR;
class TESWorldSpace;
enum WARNING_TYPES {};
namespace BSResource { void Update(); }
class BSSystemUtility {
public:
    static BSSystemUtility & QInstance();
};
class Main {
public:
    void StartOfFrameUpdate();
};
class MessageMenuManager {
public:
    void CreateOKMessage(char const *, char const *, IMessageBoxCallback *, WARNING_TYPES, bool);
};
class TES {
public:
    void UpdateCurrentGridCell(NiPoint3 const &, bool, TESObjectCELL *);
    void HandleQueuedLoadedAreaShift();
    void HideLoadingMenu(BGSLocation *, bool, float, bool);
};
class TESDataHandler {
public:
    TESObjectCELL * GetCellFromWorldCoord(float, float, TESWorldSpace *, bool);
};
class TESObjectCELL {
public:
    bool IsPointInCellExterior(NiPoint3 const &);
    void AddReference(TESObjectREFR *, bool);
};

extern uint8_t * BSTSingletonSDMBase_pinstanceS_17;
extern uint8_t * BSTSingletonSDMBase_pinstanceS_39;
extern int TESAudio_RegionSoundUpdateDisabler_iDisablerCount;
extern char Main_bGameDataLoaded;
extern uint8_t * tes_2;
extern uint8_t * pPlayer_2;
extern char MainMenu_AddonsMenuOpen;

uint8_t BSSystemUtility_Update(uint8_t *);

// src: PC_PDB_2019 0x140d3bf50
void Main::StartOfFrameUpdate()
{
    uint8_t *self = (uint8_t *)this;
    uint8_t BVar1;
    uint8_t *this_00;
    bool v2;
    uint8_t *this_01;
    uint8_t *v3;
    uint8_t *v4;
    uint8_t *v5;

    if (Main_bGameDataLoaded != '\0') {
        struct { float f0; float f1; float f2; } m_s18;
        this_00 = *(uint8_t **)(pPlayer_2 + 0xb8);
        m_s18.f0 = *(float *)(pPlayer_2 + 0xd0);
        m_s18.f1 = *(float *)(pPlayer_2 + 0xd4);
        m_s18.f2 = *(float *)(pPlayer_2 + 0xd8);
        if ((this_00 != (uint8_t *)0x0) && (((uint8_t)this_00[0x40] & 1) == 0)) {
            v2 = ((TESObjectCELL *)(this_00))->IsPointInCellExterior(*(NiPoint3 const *)(&m_s18.f0));
            if (!v2) {
                v4 = (uint8_t *)0x0;
                v5 = v4;
                if (((uint8_t)this_00[0x40] & 1) == 0) {
                    v5 = *(uint8_t **)(this_00 + 200);
                }
                this_01 = ((uint8_t *)(((TESDataHandler *)(BSTSingletonSDMBase_pinstanceS_17))->GetCellFromWorldCoord(m_s18.f0, m_s18.f1, (TESWorldSpace *)(v5), false)));
                if ((this_01 == (uint8_t *)0x0) || (((uint8_t)(this_01[0x44] - 4) & 0xfb) != 0)) {
                    ((TES *)(tes_2))->UpdateCurrentGridCell(*(NiPoint3 const *)((uint8_t *)&m_s18.f0), false, (TESObjectCELL *)((uint8_t *)0x0));
                    if (((uint8_t)this_00[0x40] & 1) == 0) {
                        v4 = *(uint8_t **)(this_00 + 200);
                    }
                    this_01 = ((uint8_t *)(((TESDataHandler *)(BSTSingletonSDMBase_pinstanceS_17))->GetCellFromWorldCoord(m_s18.f0, m_s18.f1, (TESWorldSpace *)(v4), true)));
                }
                _InterlockedIncrement((long *)&TESAudio_RegionSoundUpdateDisabler_iDisablerCount);
                ((TESObjectCELL *)(this_01))->AddReference((TESObjectREFR *)(pPlayer_2), false);
                _InterlockedDecrement((long *)&TESAudio_RegionSoundUpdateDisabler_iDisablerCount);
            }
        }
        ((TES *)(tes_2))->HandleQueuedLoadedAreaShift();
        if ((tes_2[0xc5] != (uint8_t)0x0) || (tes_2[0xc6] != (uint8_t)0x0)) {
            ((TES *)(tes_2))->HideLoadingMenu((BGSLocation *)((uint8_t *)0x0), false, -1.0f, false);
        }
    }
    v3 = ((uint8_t *)&(BSSystemUtility::QInstance()));
    BSSystemUtility_Update(v3);
    v3 = ((uint8_t *)&(BSSystemUtility::QInstance()));
    BVar1 = v3[0xe5];
    v3[0xe5] = (uint8_t)0x0;
    if ((BVar1 != (uint8_t)0x0) && (MainMenu_AddonsMenuOpen == '\0')) {
        ((MessageMenuManager *)(BSTSingletonSDMBase_pinstanceS_39))->CreateOKMessage((char const *)(""), (char const *)("$ChangedDLC_WarnReset"), (IMessageBoxCallback *)((uint8_t *)0x0), (WARNING_TYPES)(0x14), true);
    }
    BSResource::Update();
    return;
}
}   // namespace ns_Main_StartOfFrameUpdate

// @f4 0x140d3d1b0
namespace ns_Main_Shutdown_UI_Systems {
extern __declspec(thread) uint32_t etMemContextS_2;

struct CompositeService {
    uintptr_t unknown;
    uint8_t first[16];
    uint8_t second[8];
    uint32_t setting;
    uint32_t reserved;
    uint8_t last[8];
};
struct EmptyService {
    uintptr_t unknown;
    void* entry;
    uint32_t size;
    uint32_t reserved;
    bool active;
};

struct Service {
    virtual ~Service();
};
struct SubobjectService : Service {
    uintptr_t header;
    Service interfacePart;
};
struct EmbeddedService : Service {
    uint8_t member[8];
};
struct Manager {
    virtual void Unknown();
    virtual ~Manager();
};

extern Service* BSTSingletonSDMBase_pinstanceS_221;
extern EmptyService* BSTSingletonSDMBase_pinstanceS_54;
extern CompositeService* BSTSingletonSDMBase_pinstanceS_38;
extern Service* BSTSingletonSDMBase_pinstanceS_39;
extern Service* BSTSingletonSDMBase_pinstanceS_83;
extern Service* BSTSingletonSDMBase_pinstanceS_286;
extern Service* BSTSingletonSDMBase_pinstanceS_76;
extern Service* BSTSingletonSDMBase_pinstanceS_40;
extern Service* BSTSingletonSDMBase_pinstanceS_257;
extern Service* BSTSingletonSDMBase_pinstanceS_121;
extern Service* BSTSingletonSDMBase_pinstanceS_85;
extern Service* BSTSingletonSDMBase_pinstanceS_255;
extern Service* BSTSingletonSDMBase_pinstanceS_172;
extern Service* BSTSingletonSDMBase_pinstanceS_254;
extern Service* BSTSingletonSDMBase_pinstanceS_124;
extern Service* BSTSingletonSDMBase_pinstanceS_126;
extern Service* BSTSingletonSDMBase_pinstanceS_119;
extern Service* BSTSingletonSDMBase_pinstanceS_270;
extern Service* BSTSingletonSDMBase_pinstanceS_291;
extern Service* BSTSingletonSDMBase_pinstanceS_111;
extern Service* BSTSingletonSDMBase_pinstanceS_37;
extern Service* BSTSingletonSDMBase_pinstanceS_116;
extern Manager* BSTSingletonSDMBase_pinstanceS_26;
extern Service* BSTSingletonSDMBase_pinstanceS_35;
extern Service* BSTSingletonSDMBase_pinstanceS_78;
extern Service* BSTSingletonSDMBase_pinstanceS_52;
extern Service* BSTSingletonSDMBase_pinstanceS_284;

void ConsoleLog_dtor(EmptyService*);
void BSTValueEventSource_HUDSubtitleDisplayEvent_dtor(void*);
void BSTArray_SubtitleInfo_BSTArrayHeapAllocator_dtor(void*);
void MessageMenuManager_dtor(Service*);
void BSResourceReloadManager_dtor(Service*);
void PipboyDataManager_dtor(Service*);
void BSTEventSource_LooksMenuEvent_dtor(void*);
void BackgroundScreenModel_dtor(Service*);
void UI3DSceneManager_dtor(Service*);
void MenuControls_dtor(Service*);
void BSInputDeviceManager_dtor(Service*);
void UIMessageQueue_dtor(Service*);
void UI_PreShutdown_ForceCloseAllMenus(Manager*);
void InteractionUtils_KillSDM();
void Workshop_KillSDM();
void Console_KillSDM();
void Interface3D_Renderer_KillSDM();
void BSScaleformFileOpener_KillSDM();

class SavedThreadContext {
public:
    explicit SavedThreadContext(uint32_t context) : previous(etMemContextS_2) {
        etMemContextS_2 = context;
    }
    void Restore() const { etMemContextS_2 = previous; }
private:
    uint32_t previous;
};

// src: tears down the statically allocated services and clears their singleton pointers.
void ShutdownStaticServices() {
    SavedThreadContext context(0x42);
    UI_PreShutdown_ForceCloseAllMenus(BSTSingletonSDMBase_pinstanceS_26);
    InteractionUtils_KillSDM();
    Workshop_KillSDM();
    if (BSTSingletonSDMBase_pinstanceS_221) {
        BSTSingletonSDMBase_pinstanceS_221->~Service();
        BSTSingletonSDMBase_pinstanceS_221 = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_54) {
        ConsoleLog_dtor(BSTSingletonSDMBase_pinstanceS_54);
        BSTSingletonSDMBase_pinstanceS_54 = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_38) {
        CompositeService* service = BSTSingletonSDMBase_pinstanceS_38;
        BSTValueEventSource_HUDSubtitleDisplayEvent_dtor(service->last);
        BSTArray_SubtitleInfo_BSTArrayHeapAllocator_dtor(service->first);
        BSTSingletonSDMBase_pinstanceS_38 = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_39) {
        MessageMenuManager_dtor(BSTSingletonSDMBase_pinstanceS_39);
        BSTSingletonSDMBase_pinstanceS_39 = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_83) {
        BSTSingletonSDMBase_pinstanceS_83->~Service();
        BSTSingletonSDMBase_pinstanceS_83 = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_286) {
        BSResourceReloadManager_dtor(BSTSingletonSDMBase_pinstanceS_286);
        BSTSingletonSDMBase_pinstanceS_286 = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_76) {
        BSTSingletonSDMBase_pinstanceS_76->~Service();
        BSTSingletonSDMBase_pinstanceS_76 = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_40) {
        PipboyDataManager_dtor(BSTSingletonSDMBase_pinstanceS_40);
        BSTSingletonSDMBase_pinstanceS_40 = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_257) {
        BSTSingletonSDMBase_pinstanceS_257->~Service();
        BSTSingletonSDMBase_pinstanceS_257 = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_121) {
        static_cast<SubobjectService*>(BSTSingletonSDMBase_pinstanceS_121)->interfacePart.~Service();
        BSTSingletonSDMBase_pinstanceS_121 = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_85) {
        static_cast<SubobjectService*>(BSTSingletonSDMBase_pinstanceS_85)->interfacePart.~Service();
        BSTSingletonSDMBase_pinstanceS_85 = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_255) {
        BSTEventSource_LooksMenuEvent_dtor(static_cast<EmbeddedService*>(BSTSingletonSDMBase_pinstanceS_255)->member);
        BSTSingletonSDMBase_pinstanceS_255 = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_172) {
        BSTSingletonSDMBase_pinstanceS_172->~Service();
        BSTSingletonSDMBase_pinstanceS_172 = 0;
    }
    Console_KillSDM();
    if (BSTSingletonSDMBase_pinstanceS_254) {
        static_cast<SubobjectService*>(BSTSingletonSDMBase_pinstanceS_254)->interfacePart.~Service();
        BSTSingletonSDMBase_pinstanceS_254 = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_124) {
        BSTSingletonSDMBase_pinstanceS_124->~Service();
        BSTSingletonSDMBase_pinstanceS_124 = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_126) {
        BSTSingletonSDMBase_pinstanceS_126->~Service();
        BSTSingletonSDMBase_pinstanceS_126 = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_119) {
        BackgroundScreenModel_dtor(BSTSingletonSDMBase_pinstanceS_119);
        BSTSingletonSDMBase_pinstanceS_119 = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_270) {
        BSTSingletonSDMBase_pinstanceS_270->~Service();
        BSTSingletonSDMBase_pinstanceS_270 = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_291) {
        UI3DSceneManager_dtor(BSTSingletonSDMBase_pinstanceS_291);
        BSTSingletonSDMBase_pinstanceS_291 = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_111) {
        static_cast<SubobjectService*>(BSTSingletonSDMBase_pinstanceS_111)->interfacePart.~Service();
        BSTSingletonSDMBase_pinstanceS_111 = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_37) {
        MenuControls_dtor(BSTSingletonSDMBase_pinstanceS_37);
        BSTSingletonSDMBase_pinstanceS_37 = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_116) {
        BSInputDeviceManager_dtor(BSTSingletonSDMBase_pinstanceS_116);
        BSTSingletonSDMBase_pinstanceS_116 = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_26) {
        BSTSingletonSDMBase_pinstanceS_26->~Manager();
        BSTSingletonSDMBase_pinstanceS_26 = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_35) {
        UIMessageQueue_dtor(BSTSingletonSDMBase_pinstanceS_35);
        BSTSingletonSDMBase_pinstanceS_35 = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_78) {
        static_cast<SubobjectService*>(BSTSingletonSDMBase_pinstanceS_78)->interfacePart.~Service();
        BSTSingletonSDMBase_pinstanceS_78 = 0;
    }
    BSTSingletonSDMBase_pinstanceS_284 = 0;
    if (BSTSingletonSDMBase_pinstanceS_52) {
        BSTSingletonSDMBase_pinstanceS_52->~Service();
        BSTSingletonSDMBase_pinstanceS_52 = 0;
    }
    Interface3D_Renderer_KillSDM();
    BSScaleformFileOpener_KillSDM();
    context.Restore();
}
}   // namespace ns_Main_Shutdown_UI_Systems

// @f4 0x140d3d4f0
namespace ns_Main_Init_StreamingInstall {
char* BSGameStreamUtility_QInstance();
extern uint8_t bSkipStreamInstall_uValue_str;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void Main_Init_StreamingInstall()
{
    uint8_t value1 = bSkipStreamInstall_uValue_str;
    char* result2 = BSGameStreamUtility_QInstance();
    char* value3 = *reinterpret_cast<char**>(result2);
    (*reinterpret_cast<void (***)(char*, uint8_t, uint32_t, uint32_t, uint32_t, uint32_t, uint8_t, uint8_t)>(result2))[2](result2, value1, 0, 0, 0, 0, 0x0, 0x0);
}
}   // namespace ns_Main_Init_StreamingInstall

// @f4 0x140d3d540
namespace ns_Main_SetCameraFOV {
uint64_t BSShaderUtil_SetCameraFOV_BSSceneGraph_float_bool_NiCamera_bool(uint64_t, float, uint32_t, uint32_t, uint8_t);
uint64_t BSShaderManager_SetFOV(float);

extern uint64_t BSTSingletonSDMBase_pinstanceS_57;
extern uint64_t Main_spWorldRoot;

uint64_t Main_SetCameraFOV(uint64_t arg1, float arg2)
{
    const uint64_t value1 = BSTSingletonSDMBase_pinstanceS_57;
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x40);
    if (value2 == 1) {
        return value1;
    }
    const uint64_t value3 = Main_spWorldRoot;
    BSShaderUtil_SetCameraFOV_BSSceneGraph_float_bool_NiCamera_bool(value3, arg2, 0, 0, 1);
    const uint64_t callResult2 = BSShaderManager_SetFOV(arg2);
    return callResult2;
}
}   // namespace ns_Main_SetCameraFOV

// @f4 0x140d3e1c0
namespace ns_Main_CleanUpWorld {
struct SystemA;
struct SystemB;
struct SystemC;
struct SystemD;
struct SystemE;

extern SystemA* BGSTerrainManager_pActiveManager;
extern SystemC* tes_2;
extern SystemD* BSTSingletonSDMBase_pinstanceS_42;
extern SystemE* BSTSingletonSDMBase_pinstanceS_31;

void JobListManager_Reset();
void BGSTerrainManager_UnloadAll(SystemA* system, bool first, bool second);
SystemB* Sky_GetInstance();
void Sky_ResetWeather(SystemB* system);
void TES_UnloadAddonNodes(SystemC* system);
void TES_UnloadDefaultModels(SystemC* system);
void TES_UnPreloadForms(SystemC* system);
void TESQuest_DestroyAliasTestCharacter();
void TESQuest_ClearUnneededChildData();
void Main_ResetTextureUpdate();
void TES_PurgeBufferedCells(SystemC* system);
void Projectile_Manager_ForceCleanup(SystemD* system);
void BSPrecomputedVisibility_MultiCellVisibilityData_ClearCurrentVisibilityData(SystemE* system);
void BSPrecomputedVisibility_MultiCellVisibilityData_Update(SystemE* system, uint32_t flags);

// Resets a fixed series of global systems in order.
void Main_CleanUpWorld()
{
    JobListManager_Reset();
    if (BGSTerrainManager_pActiveManager)
        BGSTerrainManager_UnloadAll(BGSTerrainManager_pActiveManager, true, true);
    Sky_ResetWeather(Sky_GetInstance());
    TES_UnloadAddonNodes(tes_2);
    TES_UnloadDefaultModels(tes_2);
    TES_UnPreloadForms(tes_2);
    TESQuest_DestroyAliasTestCharacter();
    TESQuest_ClearUnneededChildData();
    Main_ResetTextureUpdate();
    if (tes_2)
        TES_PurgeBufferedCells(tes_2);
    Projectile_Manager_ForceCleanup(BSTSingletonSDMBase_pinstanceS_42);
    BSPrecomputedVisibility_MultiCellVisibilityData_ClearCurrentVisibilityData(BSTSingletonSDMBase_pinstanceS_31);
    BSPrecomputedVisibility_MultiCellVisibilityData_Update(BSTSingletonSDMBase_pinstanceS_31, 0);
}
}   // namespace ns_Main_CleanUpWorld

// @f4 0x140d3e270
namespace ns_Main_DrawGamePause {
struct GameState
{
	char unk000[0x248];
	bool unk248;
	bool unk249;
	bool unk24A;
};

struct RenderTarget
{
	void* unk00;
	bool unk08;
};

struct RenderContext
{
	char unk00[0x68];
	RenderTarget* unk68;
};

struct RenderManager
{
	char unk00[0x18];
	RenderContext* unk18;
};

struct Pair16
{
	void* first;
	void* second;
};

extern void* BSTSingletonSDMBase_pinstanceS_172;
extern GameState* BSTSingletonSDMBase_pinstanceS_26;
extern bool bFreezeFrameForced;
extern bool bPauseRoutineInitialized;
extern bool ImageSpaceManager_bEOFEnabled;
extern Pair16 ImageSpaceEffectFullScreenColor_FullScreenColorA;
extern RenderManager* ImageSpaceManager_pInstance;
extern char BSGraphics_gRenderer;

bool GameUIModel_GetFaderColor(void* source, Pair16* out);
bool UI_UseFreezeFrameDuringGamePause(GameState* state);
void UI_BeginRender(GameState* state);
void DrawWorld_Begin();
void DrawWorld_NotifyDoneRendering();
void DrawWorld_Render_UI();
void DrawWorld_Render_PostUI();
void DrawWorld_ClearSunShadowFocusTargets();
void BSThreadStagesManager_SetThreadStage(int mode);
void BSThreadStagesManager_WaitOnThreadStage(int a, int b);
bool JobListManager_CheckState(int mode);
void BSGraphics_Renderer_Unlock(void* lock);
void BSGraphics_Renderer_Lock(void* lock);
void Main_BeginScaleformRender(void* owner);
void ImageSpaceManager_RenderEffect_ImageSpaceManager(RenderManager* manager, int a, int b, int c, void* d);
void ImageSpaceManager_Copy(int a, int b);

bool Main_DrawGamePause(void* owner)
{
	Pair16 value;
	value.first = 0;
	value.second = 0;
	if (GameUIModel_GetFaderColor(BSTSingletonSDMBase_pinstanceS_172, &value) && BSTSingletonSDMBase_pinstanceS_26->unk248 && !bFreezeFrameForced)
	{
		memcpy_s(&ImageSpaceEffectFullScreenColor_FullScreenColorA, sizeof(Pair16), &value, sizeof(Pair16));
		ImageSpaceManager_pInstance->unk18->unk68->unk08 = true;
	}
	else
	{
		memset(&ImageSpaceEffectFullScreenColor_FullScreenColorA, 0, sizeof(Pair16));
		ImageSpaceManager_pInstance->unk18->unk68->unk08 = false;
	}

	bool result = UI_UseFreezeFrameDuringGamePause(BSTSingletonSDMBase_pinstanceS_26);
	if (result)
	{
		DrawWorld_Begin();
		if (!bPauseRoutineInitialized)
		{
			ImageSpaceManager_bEOFEnabled = false;
			bPauseRoutineInitialized = true;
		}
		DrawWorld_NotifyDoneRendering();
		BSThreadStagesManager_SetThreadStage(5);
		if (bPauseRoutineInitialized && !BSTSingletonSDMBase_pinstanceS_26->unk24A)
		{
			Main_BeginScaleformRender(owner);
			DrawWorld_Render_UI();
			DrawWorld_Render_PostUI();
			DrawWorld_ClearSunShadowFocusTargets();
			ImageSpaceManager_RenderEffect_ImageSpaceManager(ImageSpaceManager_pInstance, 9, 1, 1, 0);
			ImageSpaceManager_Copy(1, 0x36);
			BSTSingletonSDMBase_pinstanceS_26->unk24A = true;
			return result;
		}
		ImageSpaceManager_Copy(0x36, 1);
		DrawWorld_NotifyDoneRendering();
		if (JobListManager_CheckState(1))
		{
			BSGraphics_Renderer_Unlock(&BSGraphics_gRenderer);
			BSThreadStagesManager_WaitOnThreadStage(0, 1);
			BSGraphics_Renderer_Lock(&BSGraphics_gRenderer);
		}
		UI_BeginRender(BSTSingletonSDMBase_pinstanceS_26);
		DrawWorld_Render_UI();
		DrawWorld_Render_PostUI();
	}
	else if (bPauseRoutineInitialized)
	{
		bool saved = ImageSpaceManager_bEOFEnabled;
		if (BSTSingletonSDMBase_pinstanceS_26->unk24A)
			saved = true;
		bPauseRoutineInitialized = false;
		ImageSpaceManager_bEOFEnabled = saved;
		BSTSingletonSDMBase_pinstanceS_26->unk24A = false;
	}
	return result;
}
}   // namespace ns_Main_DrawGamePause

// @f4 0x140d3e480
namespace ns_Main_BeginScaleformRender {
extern void* BSTSingletonSDMBase_pinstanceS_26;
extern unsigned char BSGraphics_gRenderer[];

uint8_t JobListManager_CheckState(uint32_t);
void BSThreadStagesManager_WaitOnThreadStage(int, uint32_t);
void BSGraphics_Renderer_Lock(void*);
void BSGraphics_Renderer_Unlock(void*);
void UI_BeginRender(void*);

void Main_BeginScaleformRender()
{
    if (JobListManager_CheckState(1) != 0) {
        BSGraphics_Renderer_Unlock(BSGraphics_gRenderer);
        BSThreadStagesManager_WaitOnThreadStage(0, 1);
        BSGraphics_Renderer_Lock(BSGraphics_gRenderer);
    }
    UI_BeginRender(BSTSingletonSDMBase_pinstanceS_26);
}
}   // namespace ns_Main_BeginScaleformRender

// @f4 0x140d3e4d0
namespace ns_Main_EndScaleformRender {
struct MenuManager;

extern MenuManager* BSTSingletonSDMBase_pinstanceS_26;

void UI_ScreenSpace_RenderMenus(MenuManager* manager);
void UI_EndRender(MenuManager* manager);

void Main_EndScaleformRender()
{
    UI_ScreenSpace_RenderMenus(BSTSingletonSDMBase_pinstanceS_26);
    return UI_EndRender(BSTSingletonSDMBase_pinstanceS_26);
}
}   // namespace ns_Main_EndScaleformRender

// @f4 0x140d3e500
namespace ns_Main_RenderUIFunc {
extern void* BSTSingletonSDMBase_pinstanceS_26;
extern unsigned char BSGraphics_gRenderer[];

uint8_t JobListManager_CheckState(uint32_t);
void BSThreadStagesManager_WaitOnThreadStage(int, uint32_t);
void BSGraphics_Renderer_Lock(void*);
void BSGraphics_Renderer_Unlock(void*);
void UI_BeginRender(void*);
void DrawWorld_Render_UI();

void Main_RenderUIFunc()
{
    if (JobListManager_CheckState(1) != 0) {
        BSGraphics_Renderer_Unlock(BSGraphics_gRenderer);
        BSThreadStagesManager_WaitOnThreadStage(0, 1);
        BSGraphics_Renderer_Lock(BSGraphics_gRenderer);
    }
    UI_BeginRender(BSTSingletonSDMBase_pinstanceS_26);
    DrawWorld_Render_UI();
}
}   // namespace ns_Main_RenderUIFunc

// @f4 0x140d3e560
namespace ns_MainStatus_RegisterForStageEvents {
void* BSTSingletonImplicit_StageEventSource_QInstance(void*);
void BSTEventSource_MainStatus_StageEvent_RegisterSink(void*, void*);

void MainStatus_RegisterForStageEvents(void* object)
{
    if (object != 0) {
        BSTEventSource_MainStatus_StageEvent_RegisterSink(BSTSingletonImplicit_StageEventSource_QInstance(object), object);
    }
}
}   // namespace ns_MainStatus_RegisterForStageEvents

// @f4 0x140d3e590
namespace ns_MainStatus_UnregisterForStageEvents {
void* BSTSingletonImplicit_StageEventSource_QInstance(void*);
void BSTEventSource_MainStatus_StageEvent_UnregisterSink(void*, void*);

void MainStatus_UnregisterForStageEvents(void* object)
{
    if (object != 0) {
        BSTEventSource_MainStatus_StageEvent_UnregisterSink(BSTSingletonImplicit_StageEventSource_QInstance(object), object);
    }
}
}   // namespace ns_MainStatus_UnregisterForStageEvents

// @f4 0x140d3e5e0
namespace ns_WaitOnUIUpdate {
extern unsigned char BSGraphics_gRenderer[];
void BSThreadStagesManager_WaitOnThreadStage(int, int);
void BSGraphics_Renderer_Lock(void*);
void BSGraphics_Renderer_Unlock(void*);

void WaitOnUIUpdate()
{
    BSGraphics_Renderer_Unlock(BSGraphics_gRenderer);
    BSThreadStagesManager_WaitOnThreadStage(0, 1);
    BSGraphics_Renderer_Lock(BSGraphics_gRenderer);
}
}   // namespace ns_WaitOnUIUpdate

// @f4 0x140d3e910
namespace ns_Main_PostInitTES {
// The memory-context save slot used by the setup scopes below.
struct MemContextScope
{
    explicit MemContextScope(int context)
        : saved(etMemContextS_2)
    {
        etMemContextS_2 = context;
    }

    int saved;
};

struct BSTEventSinkBase
{
    void* vtable;
};

struct PlayerCharacter
{
    char pad_0000[0x578];
    char positionPlayerEventSource[0x58];   // 0x578: BSTEventSource<PositionPlayerEvent>
    char pickRefUpdateEventSource[0x58];    // 0x5d0: BSTEventSource<PickRefUpdateEvent>
};
extern PlayerCharacter* pPlayer_2;

extern void* appMain_2;   // appMain

struct TES
{
    char pad_0000[8];
    BSTEventSinkBase positionPlayerEventSink;   // 8: BSTEventSink<PositionPlayerEvent>
};
extern TES* tes_2;

struct MainRoot
{
    char pad_0000[0x140];
    void* spCamera;   // 0x140
};
extern MainRoot* Main_spWorldRoot;

struct MenuTopicManager
{
    char pad_0000[8];
    BSTEventSinkBase positionPlayerEventSink;   // 8
};
extern MenuTopicManager* BSTSingletonSDMBase_pinstanceS_7;

struct GameVM
{
    char pad_0000[0x20];
    BSTEventSinkBase positionPlayerEventSink;   // 0x20
};
extern GameVM* BSTSingletonSDMBase_pinstanceS_45;

struct MultiActivateManager
{
    char pad_0000[8];
    BSTEventSinkBase pickRefUpdateEventSink;   // 8
};
extern MultiActivateManager* BSTSingletonSDMBase_pinstanceS_221;

struct Pathing
{
    char pad_0000[0x40];
    BSTEventSinkBase cellAttachDetachEventSink;   // 0x40
};
extern Pathing* BSTSingletonSDMBase_pinstanceS_3;

struct StaticAvoidNodeManager
{
    char pad_0000[8];
    BSTEventSinkBase cellAttachDetachEventSink;   // 8
};
extern StaticAvoidNodeManager* BSTSingletonSDMBase_pinstanceS_115;

extern void* BSTSingletonSDMBase_pinstanceS_15;   // ProcessLists singleton
extern void* BSTSingletonSDMBase_pinstanceS_17;   // TESDataHandler singleton

struct BSFaceGenManager
{
    char pad_0000[0x34a8];
    void* pWorldCamera;   // 0x34a8
};
extern BSFaceGenManager* BSTSingletonSDMBase_pinstanceS_24;

struct AttractionObjectLOSManager
{
    char pad_0000[4];
};
extern AttractionObjectLOSManager* BSTSingletonSDMBase_pinstanceS_110;
extern unsigned char BSTSingletonSDMOpStaticBuffer_AttractionObjectLOSManager_QBuffer_cBuffer[];   // static buffer the manager is built in

extern unsigned __int64 sFaceEmotionalIdlesAsset_uValue_str;   // sFaceEmotionalIdlesAsset (BSFixedString)

extern unsigned char MainSinks_movementAvoidBoxManagerEventAdapter[];
extern unsigned char MainSinks_pathManagerPositionPlayerEventAdapter[];
extern unsigned char MainSinks_pathManagerPositionPlayerEventAdapter_at_8[];
extern unsigned char MainSinks_pathManagerPositionPlayerEventAdapter_at_10[];
extern unsigned char MainSinks_pathManagerPositionPlayerEventAdapter_at_18[];
extern unsigned char MainSinks_pathManagerPositionPlayerEventAdapter_at_20[];
extern unsigned char MainSinks_characterCollisionPlayerEventAdapter[];
extern unsigned char MainSinks_sleepWaitMovementAdapter[];
extern unsigned char MainSinks_sleepWaitMovementAdapter_at_8[];
extern unsigned char MainSinks_sleepWaitMovementAdapter_at_10[];
extern unsigned char MainSinks_sleepWaitMovementAdapter_at_18[];
extern unsigned char MainSinks_sleepWaitMovementAdapter_at_20[];
extern unsigned char MainSinks_doorObstacleAdapter[];

void BSTEventSource_PositionPlayerEvent_RegisterSink(void* apSource, void* apSink);
void BSTEventSource_PickRefUpdateEvent_RegisterSink(void* apSource, void* apSink);
void DeferredDeleter_RegisterForPositionPlayer(void* apSource);
void TESObjectREFR_Events_RegisterForSleepStartEvent(void* apSink);
void TESObjectREFR_Events_RegisterForSleepStopEvent(void* apSink);
void TESObjectREFR_Events_RegisterForWaitStartEvent(void* apSink);
void TESObjectREFR_Events_RegisterForWaitStopEvent(void* apSink);
void TESObjectREFR_Events_RegisterForOpenCloseEvent(void* apSink);
void CellAttachDetachEventSource_RegisterSink(void* apSink);
void HavokSystem_ApplyEditorData();
void BreakableFXManager_InitSDM();
void DetectionManager_Create();
void* AttractionObjectLOSManager_ctor(void* apBuffer);
void MiscStatManager_InitSDM();
void TESTrackedEvents_InitSDM();
void FaceEmotionalIdles_InitSDM();
void FaceEmotionalIdles_ReadFromFilename(unsigned __int64 aFilename);
void FaceEmotionalIdles_InitVATSFaceIdles();
void NonMorphFaceManagement_InitSDM();
void EyeTrackingService_InitSDM();
void PendingHeadTrackQueue_InitSDM();
void ScreenSplatter_Init();
void BSImagespaceShaderLensFlare_InitLensFlare();
void ArchiveManager_CleanupArchiveStringsAfterStartup();
void TESDataHandler_UpdateAutoCalcNPCs(void* apDataHandler);

namespace
{

// Registers the listeners and initializes the subsystems that need the loaded game data.
// src: PC_PDB_2019 0x140d3e910
void Main_PostInitTES()
{
    float unusedFloat = 0.0f;
    MemContextScope scope(0x66);

    BSTEventSource_PositionPlayerEvent_RegisterSink(&pPlayer_2->positionPlayerEventSource, MainSinks_movementAvoidBoxManagerEventAdapter);
    DeferredDeleter_RegisterForPositionPlayer(pPlayer_2 ? &pPlayer_2->positionPlayerEventSource : 0);
    BSTEventSource_PositionPlayerEvent_RegisterSink(&pPlayer_2->positionPlayerEventSource, appMain_2);
    BSTEventSource_PositionPlayerEvent_RegisterSink(&pPlayer_2->positionPlayerEventSource,
                  BSTSingletonSDMBase_pinstanceS_7 ? &BSTSingletonSDMBase_pinstanceS_7->positionPlayerEventSink : 0);
    BSTEventSource_PositionPlayerEvent_RegisterSink(&pPlayer_2->positionPlayerEventSource,
                  tes_2 ? &tes_2->positionPlayerEventSink : 0);
    BSTEventSource_PositionPlayerEvent_RegisterSink(&pPlayer_2->positionPlayerEventSource, MainSinks_pathManagerPositionPlayerEventAdapter);
    TESObjectREFR_Events_RegisterForSleepStartEvent(MainSinks_pathManagerPositionPlayerEventAdapter_at_8);
    TESObjectREFR_Events_RegisterForSleepStopEvent(MainSinks_pathManagerPositionPlayerEventAdapter_at_10);
    TESObjectREFR_Events_RegisterForWaitStartEvent(MainSinks_pathManagerPositionPlayerEventAdapter_at_18);
    TESObjectREFR_Events_RegisterForWaitStopEvent(MainSinks_pathManagerPositionPlayerEventAdapter_at_20);
    BSTEventSource_PositionPlayerEvent_RegisterSink(&pPlayer_2->positionPlayerEventSource, MainSinks_characterCollisionPlayerEventAdapter);
    TESObjectREFR_Events_RegisterForSleepStartEvent(MainSinks_sleepWaitMovementAdapter);
    TESObjectREFR_Events_RegisterForSleepStopEvent(MainSinks_sleepWaitMovementAdapter_at_8);
    TESObjectREFR_Events_RegisterForWaitStartEvent(MainSinks_sleepWaitMovementAdapter_at_10);
    TESObjectREFR_Events_RegisterForWaitStopEvent(MainSinks_sleepWaitMovementAdapter_at_18);
    BSTEventSource_PositionPlayerEvent_RegisterSink(&pPlayer_2->positionPlayerEventSource, MainSinks_sleepWaitMovementAdapter_at_20);
    BSTEventSource_PositionPlayerEvent_RegisterSink(&pPlayer_2->positionPlayerEventSource,
                  BSTSingletonSDMBase_pinstanceS_45 ? &BSTSingletonSDMBase_pinstanceS_45->positionPlayerEventSink : 0);
    BSTEventSource_PositionPlayerEvent_RegisterSink(&pPlayer_2->positionPlayerEventSource, BSTSingletonSDMBase_pinstanceS_15);
    BSTEventSource_PickRefUpdateEvent_RegisterSink(&pPlayer_2->pickRefUpdateEventSource,
                  BSTSingletonSDMBase_pinstanceS_221 ? &BSTSingletonSDMBase_pinstanceS_221->pickRefUpdateEventSink : 0);
    TESObjectREFR_Events_RegisterForOpenCloseEvent(MainSinks_doorObstacleAdapter);

    etMemContextS_2 = 0x67;

    CellAttachDetachEventSource_RegisterSink(BSTSingletonSDMBase_pinstanceS_3 ? &BSTSingletonSDMBase_pinstanceS_3->cellAttachDetachEventSink : 0);
    CellAttachDetachEventSource_RegisterSink(BSTSingletonSDMBase_pinstanceS_115 ? &BSTSingletonSDMBase_pinstanceS_115->cellAttachDetachEventSink : 0);

    etMemContextS_2 = scope.saved;

    HavokSystem_ApplyEditorData();
    BreakableFXManager_InitSDM();

    BSTSingletonSDMBase_pinstanceS_24->pWorldCamera = Main_spWorldRoot->spCamera;

    DetectionManager_Create();

    if (BSTSingletonSDMBase_pinstanceS_110 == 0)
        BSTSingletonSDMBase_pinstanceS_110 = (AttractionObjectLOSManager*)AttractionObjectLOSManager_ctor(BSTSingletonSDMOpStaticBuffer_AttractionObjectLOSManager_QBuffer_cBuffer);

    MiscStatManager_InitSDM();
    TESTrackedEvents_InitSDM();

    MemContextScope scope2(0x65);

    FaceEmotionalIdles_InitSDM();
    FaceEmotionalIdles_ReadFromFilename(sFaceEmotionalIdlesAsset_uValue_str);
    FaceEmotionalIdles_InitVATSFaceIdles();
    NonMorphFaceManagement_InitSDM();
    EyeTrackingService_InitSDM();
    PendingHeadTrackQueue_InitSDM();

    etMemContextS_2 = scope2.saved;

    ScreenSplatter_Init();
    BSImagespaceShaderLensFlare_InitLensFlare();
    ArchiveManager_CleanupArchiveStringsAfterStartup();
    TESDataHandler_UpdateAutoCalcNPCs(BSTSingletonSDMBase_pinstanceS_17);
}

}
}   // namespace ns_Main_PostInitTES

// @f4 0x140d3ec60
namespace ns_Main_PickIniFile {
extern "C" {
__declspec(dllimport) long SHGetFolderPathA(void*, int, void*, unsigned long, char*);
__declspec(dllimport) int strcat_s(char*, size_t, const char*);
__declspec(dllimport) int strcpy_s(char*, size_t, const char*);
__declspec(dllimport) int _access(const char*, int);
__declspec(dllimport) int CreateDirectoryA(const char*, void*);
__declspec(dllimport) int CopyFileA(const char*, const char*, int);
void BSUtilities_SetLocalAppDataPath(char*);
void BSUtilities_SetPersonalPath(char*);
}

int FormatTextBuffer(char*, unsigned __int64, const char*, ...);

extern char* pAppClassName;
extern char* pAppININame;
extern char BSUtilities_pPersonalPath[];

void Main_PickIniFile(char* apPath) // src: PC_PDB_2019 0x140d3ec60
{
    char plocalAppDataPath[0x104];
    char pdefaultiniPath[0x104];

    *apPath = 0;
    SHGetFolderPathA(nullptr, 28, nullptr, 0, plocalAppDataPath);
    FormatTextBuffer(pdefaultiniPath, 0x104, "\\%s\\", pAppClassName);
    strcat_s(plocalAppDataPath, 0x104, pdefaultiniPath);
    CreateDirectoryA(plocalAppDataPath, nullptr);
    BSUtilities_SetLocalAppDataPath(plocalAppDataPath);
    SHGetFolderPathA(nullptr, 5, nullptr, 0, plocalAppDataPath);
    strcat_s(plocalAppDataPath, 0x104, "\\My Games\\");
    CreateDirectoryA(plocalAppDataPath, nullptr);
    FormatTextBuffer(pdefaultiniPath, 0x104, "%s\\", pAppClassName);
    strcat_s(plocalAppDataPath, 0x104, pdefaultiniPath);
    CreateDirectoryA(plocalAppDataPath, nullptr);
    BSUtilities_SetPersonalPath(plocalAppDataPath);
    strcpy_s(apPath, 0x104, BSUtilities_pPersonalPath);
    strcat_s(apPath, 0x104, pAppININame);
    if (_access(apPath, 0) == -1) {
        FormatTextBuffer(pdefaultiniPath, 0x104, "%s_default.ini", pAppClassName);
        CopyFileA(pdefaultiniPath, apPath, 1);
    }
}
}   // namespace ns_Main_PickIniFile

// @f4 0x140d3edf0
namespace ns_Main_InitResourceSystem {
void BSResource_InitSDM(int);
void BSResource_RegisterGlobalPath(const char*);

void Main_InitResourceSystem()
{
    BSResource_InitSDM(0);
    BSResource_RegisterGlobalPath("DATA");
}
}   // namespace ns_Main_InitResourceSystem

// @f4 0x140d3ee20
namespace ns_Main_InitSystemUtilities {
void* BSSystemUtility_QInstance();
void BSSystemUtility_Initialize(void*, int, int, int, uint8_t, uint8_t, int64_t, int64_t);

void Main_InitSystemUtilities()
{
    BSSystemUtility_Initialize(BSSystemUtility_QInstance(), 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_Main_InitSystemUtilities

// @f4 0x140d3ee60
namespace ns_Main_InitFileCache {
extern "C" uint8_t bEnableFileCaching_uValue_str;
extern "C" void* sEssentialFileCacheList_uValue_str;
extern "C" void* sUnessentialFileCacheList_uValue_str;
extern "C" void Main_EnableTextureUpdate();
extern "C" void AppResourceCaching_Enable(uint8_t flag);
extern "C" void AppResourceCaching_RegisterFileList(void* ptr);

extern "C" void Main_InitFileCache()
{
    uint8_t flag = bEnableFileCaching_uValue_str;
    if (flag == 0) {
        Main_EnableTextureUpdate();
        flag = bEnableFileCaching_uValue_str;
    }
    AppResourceCaching_Enable(flag);
    AppResourceCaching_RegisterFileList(sEssentialFileCacheList_uValue_str);
    AppResourceCaching_RegisterFileList(sUnessentialFileCacheList_uValue_str);
}
}   // namespace ns_Main_InitFileCache

// @f4 0x140d3eeb0
namespace ns_Main_InstallNewDLC {
class Main_InstallNewDLC_Manager
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void SetEnabled(bool enabled); // 0x10
};

struct Main_InstallNewDLC_Other;
extern Main_InstallNewDLC_Other* BSTSingletonSDMBase_pinstanceS_17;
Main_InstallNewDLC_Manager* BSGameDataSystemUtility_QInstance();
void TESDataHandler_AddDownloadedContentToFileList(Main_InstallNewDLC_Other* other);

// Reasoned: enables the manager, then refreshes the other singleton.
void Main_InstallNewDLC()
{
    BSGameDataSystemUtility_QInstance()->SetEnabled(true);
    TESDataHandler_AddDownloadedContentToFileList(BSTSingletonSDMBase_pinstanceS_17);
}
}   // namespace ns_Main_InstallNewDLC

// @f4 0x140d3eee0
namespace ns_Main_InitArchive {
// src: reasoned name

void Main_RegisterResourceArchives_void();
void* BSTextureStreamer_RefreshFromSources();

void* Main_InitArchive()
{
    Main_RegisterResourceArchives_void();
    return BSTextureStreamer_RefreshFromSources();
}
}   // namespace ns_Main_InitArchive

// @f4 0x140d3ef60
namespace ns_Main_InitStartUpArchive {
struct Type;

struct Type
{
	unsigned char u0;
};

extern unsigned __int64 sResourceArchiveRetainFileNameList_uValue_str;
extern unsigned __int64 sResourceArchiveMemoryCacheList_uValue_str;
extern unsigned __int64 sResourceStartUpArchiveList_uValue_str;
extern unsigned char bInvalidateOlderFiles_uValue_str;
extern Type* sResourcePrefixList_uValue_str;
extern char string_61[];
void BSResource_RegisterArchiveRetainFileNameList(unsigned __int64);
void BSResource_RegisterArchiveMemoryCacheList(unsigned __int64);
void BSResource_RegisterArchiveList(unsigned __int64, unsigned int, unsigned int);
void BSResource_RegisterPrefixList(Type*, void*, unsigned int);
void BSTextureStreamer_RefreshFromSources();
void BSResource_RegisterPrefix(void*, void*, unsigned int);

void Main_InitStartUpArchive()
{
	BSResource_RegisterArchiveRetainFileNameList(sResourceArchiveRetainFileNameList_uValue_str);
	BSResource_RegisterArchiveMemoryCacheList(sResourceArchiveMemoryCacheList_uValue_str);
	BSResource_RegisterArchiveList(sResourceStartUpArchiveList_uValue_str, 0, 0);
	if (bInvalidateOlderFiles_uValue_str)
	{
	Type* v0 = sResourcePrefixList_uValue_str;
	if (v0)
	{
	if (v0->u0)
	{
	BSResource_RegisterPrefixList(v0, string_61, 0);
	BSTextureStreamer_RefreshFromSources();
	return;
	}
	}
	BSResource_RegisterPrefix(string_61, string_61, 0);
	}
	BSTextureStreamer_RefreshFromSources();
}
}   // namespace ns_Main_InitStartUpArchive

// @f4 0x140d3eff0
namespace ns_Main_InitGameData {
// The thread's memory context (thread-local).
extern __declspec(thread) int32_t etMemContextS_2;

struct SaveLoadGame {
    uint8_t Reserved[0x360];
    unsigned int iGlobalFlags;   // +0x360
};

class BSThread {
public:
    virtual ~BSThread();
    virtual unsigned __int64 Run();
    uint8_t unk08[0x48];
};

class VMInitThread : public BSThread {
public:
    virtual ~VMInitThread();
    virtual unsigned __int64 Run();
    void* eventHandle;   // +0x50
};

class BSAwardsSystemUtility {
public:
    virtual ~BSAwardsSystemUtility();
    virtual void DoInitialize();
    virtual void DoClearAward(int a_id);
    virtual void DoDestroy();
    virtual void DoRegister();
    virtual void DoUnlockAward(int a_id);
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_3;   // Pathing* pinstanceS
extern unsigned char BSPathManager_QInstance_instance[];    // BSPathManager instance
extern unsigned BSPathManager_QInstance_local_static_guard;           // BSPathManager::QInstance guard
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_29;   // BGSGrassManager* pinstanceS
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_41;   // NavMeshObstacleManager* pinstanceS
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_55;   // DynamicNavmesh* pinstanceS
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_115;   // StaticAvoidNodeManager* pinstanceS
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_265;   // MovementAvoidanceManager* pinstanceS
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_267;   // MovementAvoidBoxManager* pinstanceS
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_268;   // MovementNavmeshBoundsManager* pinstanceS
extern SaveLoadGame* pSaveLoadGame_2;      // pSaveLoadGame
extern unsigned char Main_bGameDataLoaded;      // Main::bGameDataLoaded
extern unsigned __int64 appMain_2;   // appMain
extern VMInitThread* VMInitThread_pInstance;      // VMInitThread::pInstance
extern unsigned __int64 Main_spWorldRoot;   // Main::spWorldRoot.m_pObject
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_285;   // BSPathEventManager* pinstanceS
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_289;   // CharacterCollisionHandler* pinstanceS
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_290;   // MovementControllerSetDescriptions* pinstanceS
extern unsigned char BSTSingletonSDMOpStaticBuffer_DynamicNavmesh_QBuffer_cBuffer[];    // DynamicNavmesh cBuffer
extern unsigned char BSTSingletonSDMOpStaticBuffer_BSPathEventManager_QBuffer_cBuffer[];    // BSPathEventManager cBuffer
extern unsigned char BSTSingletonSDMOpStaticBuffer_MovementAvoidBoxManager_QBuffer_cBuffer[];    // MovementAvoidBoxManager cBuffer
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_168[];    // MovementNavmeshBoundsManager cBuffer
extern unsigned char BSTSingletonSDMOpStaticBuffer_BGSGrassManager_QBuffer_cBuffer[];    // BGSGrassManager cBuffer
extern unsigned char BSTSingletonSDMOpStaticBuffer_NavMeshObstacleManager_QBuffer_cBuffer[];    // NavMeshObstacleManager cBuffer
extern unsigned char BSTSingletonSDMOpStaticBuffer_Pathing_QBuffer_cBuffer[];    // Pathing cBuffer
extern unsigned char BSTSingletonSDMOpStaticBuffer_CharacterCollisionHandler_QBuffer_cBuffer[];    // CharacterCollisionHandler cBuffer
extern unsigned char BSTSingletonSDMOpStaticBuffer_MovementAvoidanceManager_QBuffer_cBuffer[];    // MovementAvoidanceManager cBuffer
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_170[];    // MovementControllerSetDescriptions cBuffer
extern unsigned char BSTSingletonSDMOpStaticBuffer_StaticAvoidNodeManager_QBuffer_cBuffer[];    // StaticAvoidNodeManager cBuffer

extern "C" __declspec(dllimport) unsigned long WaitForSingleObjectEx(void* hHandle, unsigned long dwMilliseconds, int bAlertable);

__int64 BGSGrassManager_ctor(__int64);   // BGSGrassManager::BGSGrassManager
__int64 NavMeshObstacleManager_ctor(__int64);   // NavMeshObstacleManager::NavMeshObstacleManager
__int64 Pathing_ctor(__int64);   // Pathing::Pathing
void AnimationSystemUtils_InitSDM();             // AnimationSystemUtils::InitSDM
void BGSAudio_SetESMDataReady(char);         // BGSAudio::SetESMDataReady
void Main_InitTES(__int64, __int64);  // Main::InitTES
void Main_PostInitTES_void();             // anonymous namespace::Main_PostInitTES
void Main_RegisterResourceArchives_void();             // anonymous namespace::Main_RegisterResourceArchives
__int64 MovementControllerSetDescriptions_ctor(__int64);   // MovementControllerSetDescriptions::MovementControllerSetDescriptions
void Actor_MessageMapInitSDM();             // Actor::MessageMapInitSDM
__int64 CharacterCollisionHandler_ctor(__int64);   // CharacterCollisionHandler::CharacterCollisionHandler
__int64 MovementAvoidanceManager_ctor(__int64);   // MovementAvoidanceManager::MovementAvoidanceManager
__int64 StaticAvoidNodeManager_ctor(__int64);   // StaticAvoidNodeManager::StaticAvoidNodeManager
void BGSAnimationSystemUtils_InitSDM();             // BGSAnimationSystemUtils::InitSDM
void GameVM_PostThreadInit();             // GameVM::PostThreadInit
BSAwardsSystemUtility* BSAwardsSystemUtility_QInstance();  // BSAwardsSystemUtility::QInstance
void BSTextureStreamer_RefreshFromSources();             // BSTextureStreamer::RefreshFromSources
void BSPathManager_ctor(__int64);      // BSPathManager::BSPathManager
void BSPathManager_Initialize(__int64);      // BSPathManager::Initialize
__int64 DynamicNavmesh_ctor(__int64);   // DynamicNavmesh::DynamicNavmesh
__int64 MovementAvoidBoxManager_ctor(__int64);   // MovementAvoidBoxManager::MovementAvoidBoxManager
__int64 MovementNavmeshBoundsManager_ctor(__int64);   // MovementNavmeshBoundsManager::MovementNavmeshBoundsManager
__int64 BSPathEventManager_ctor(__int64);   // BSPathEventManager::BSPathEventManager
void atexit_atonexit(__int64);      // atexit
void atexit_BSPathManager_QInstance_instance();             // BSPathManager::QInstance dynamic atexit destructor

// src: PC_PDB_2019 0x140d3eff0
namespace {
void Main_InitGameData()
{
    int32_t saved = etMemContextS_2;
    etMemContextS_2 = 9;
    Main_RegisterResourceArchives_void();
    BSTextureStreamer_RefreshFromSources();

    etMemContextS_2 = 0x20;
    if (!BSTSingletonSDMBase_pinstanceS_29)
        BSTSingletonSDMBase_pinstanceS_29 = BGSGrassManager_ctor((__int64)BSTSingletonSDMOpStaticBuffer_BGSGrassManager_QBuffer_cBuffer);
    etMemContextS_2 = saved;

    BSAwardsSystemUtility* awards = BSAwardsSystemUtility_QInstance();
    awards->DoDestroy();
    awards->DoInitialize();
    BSAwardsSystemUtility_QInstance()->DoRegister();
    AnimationSystemUtils_InitSDM();
    BGSAnimationSystemUtils_InitSDM();

    saved = etMemContextS_2;
    etMemContextS_2 = 0x47;
    if (!BSTSingletonSDMBase_pinstanceS_3)
        BSTSingletonSDMBase_pinstanceS_3 = Pathing_ctor((__int64)BSTSingletonSDMOpStaticBuffer_Pathing_QBuffer_cBuffer);
    if (!BSTSingletonSDMBase_pinstanceS_267)
        BSTSingletonSDMBase_pinstanceS_267 = MovementAvoidBoxManager_ctor((__int64)BSTSingletonSDMOpStaticBuffer_MovementAvoidBoxManager_QBuffer_cBuffer);
    if (!BSTSingletonSDMBase_pinstanceS_289)
        BSTSingletonSDMBase_pinstanceS_289 = CharacterCollisionHandler_ctor((__int64)BSTSingletonSDMOpStaticBuffer_CharacterCollisionHandler_QBuffer_cBuffer);
    if (!BSTSingletonSDMBase_pinstanceS_285)
        BSTSingletonSDMBase_pinstanceS_285 = BSPathEventManager_ctor((__int64)BSTSingletonSDMOpStaticBuffer_BSPathEventManager_QBuffer_cBuffer);
    if (!BSTSingletonSDMBase_pinstanceS_268)
        BSTSingletonSDMBase_pinstanceS_268 = MovementNavmeshBoundsManager_ctor((__int64)BSTSingletonSDMOpStaticBuffer_cBuffer_168);
    etMemContextS_2 = 0x4c;
    if (!BSTSingletonSDMBase_pinstanceS_290)
        BSTSingletonSDMBase_pinstanceS_290 = MovementControllerSetDescriptions_ctor((__int64)BSTSingletonSDMOpStaticBuffer_cBuffer_170);
    if (!BSTSingletonSDMBase_pinstanceS_115)
        BSTSingletonSDMBase_pinstanceS_115 = StaticAvoidNodeManager_ctor((__int64)BSTSingletonSDMOpStaticBuffer_StaticAvoidNodeManager_QBuffer_cBuffer);
    if (!BSTSingletonSDMBase_pinstanceS_265)
        BSTSingletonSDMBase_pinstanceS_265 = MovementAvoidanceManager_ctor((__int64)BSTSingletonSDMOpStaticBuffer_MovementAvoidanceManager_QBuffer_cBuffer);
    Actor_MessageMapInitSDM();

    unsigned int guard = BSPathManager_QInstance_local_static_guard;
    etMemContextS_2 = 0x4a;
    if ((guard & 1) == 0)
    {
        BSPathManager_QInstance_local_static_guard = guard | 1;
        BSPathManager_ctor((__int64)BSPathManager_QInstance_instance);
        atexit_atonexit((__int64)atexit_BSPathManager_QInstance_instance);
    }
    BSPathManager_Initialize((__int64)BSPathManager_QInstance_instance);

    etMemContextS_2 = 0x47;
    if (!BSTSingletonSDMBase_pinstanceS_55)
        BSTSingletonSDMBase_pinstanceS_55 = DynamicNavmesh_ctor((__int64)BSTSingletonSDMOpStaticBuffer_DynamicNavmesh_QBuffer_cBuffer);
    etMemContextS_2 = 0x4b;
    if (!BSTSingletonSDMBase_pinstanceS_41)
        BSTSingletonSDMBase_pinstanceS_41 = NavMeshObstacleManager_ctor((__int64)BSTSingletonSDMOpStaticBuffer_NavMeshObstacleManager_QBuffer_cBuffer);

    VMInitThread* initThread = VMInitThread_pInstance;
    etMemContextS_2 = saved;
    if (initThread)
    {
        WaitForSingleObjectEx(initThread->eventHandle, 0xFFFFFFFF, false);
        delete VMInitThread_pInstance;
        VMInitThread_pInstance = nullptr;
    }

    GameVM_PostThreadInit();
    Main_InitTES(appMain_2, Main_spWorldRoot);
    Main_PostInitTES_void();
    pSaveLoadGame_2->iGlobalFlags &= ~1u;
    BGSAudio_SetESMDataReady(1);
    Main_bGameDataLoaded = 1;
}
}
}   // namespace ns_Main_InitGameData

// @f4 0x140d400c0
namespace ns_SystemUtilitySaveDataEventCallback {
char* InterfaceStrings_QConsoleNativeUIMenu();
void UIMessageQueue_AddMessage(char*, char*, uint32_t);
extern char* BSTSingletonSDMBase_pinstanceS_35;
extern uint8_t Main_bSaveDataMenuPauseActive;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void SystemUtilitySaveDataEventCallback(int32_t arg0)
{
    if (arg0 >= 0) {
        if (arg0 > 1) {
            if (arg0 == 2) {
                uint8_t value4 = Main_bSaveDataMenuPauseActive;
                if (value4 != 0) {
                    char* value5 = BSTSingletonSDMBase_pinstanceS_35;
                    if (value5 != 0) {
                        char* result6 = InterfaceStrings_QConsoleNativeUIMenu();
                        UIMessageQueue_AddMessage(value5, result6, 3);
                        Main_bSaveDataMenuPauseActive = 0;
                        return;
                    }
                    return;
                }
            }
        } else {
            uint8_t value1 = Main_bSaveDataMenuPauseActive;
            if (value1 == 0) {
                char* value2 = BSTSingletonSDMBase_pinstanceS_35;
                if (value2 != 0) {
                    Main_bSaveDataMenuPauseActive = 1;
                    char* result3 = InterfaceStrings_QConsoleNativeUIMenu();
                    UIMessageQueue_AddMessage(value2, result3, 1);
                }
                return;
            }
        }
    }
}
}   // namespace ns_SystemUtilitySaveDataEventCallback

// @f4 0x140d40170
namespace ns_SystemUtilityDialogIdleCallback {
// Same code as 0x1416dcfd0 (matched). Original name unknown.
int SystemUtilityDialogIdleCallback()
{
    return 0;
}
}   // namespace ns_SystemUtilityDialogIdleCallback

// @f4 0x140d40780
namespace ns_ShaderError {
extern "C" void* TESObjectREFR_FindReferenceFor3D(void* self);
extern "C" int BSsprintf_char_u_int64_char(char* buffer, size_t size, const char* format, ...);
extern "C" __declspec(dllimport) int __cdecl strcat_s(char* dest, size_t size, const char* src);

struct Obj_140d40780 {
    uint8_t unk00[0x28];
    volatile long refCount;
};

struct RefCounted_140d40780 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void ShaderError(char* buffer, void* arg)
{
    if (arg == nullptr) {
        return;
    }
    Obj_140d40780* obj = static_cast<Obj_140d40780*>(TESObjectREFR_FindReferenceFor3D(arg));
    if (obj != nullptr) {
        _InterlockedIncrement(&obj->refCount);
        void** vtbl = *reinterpret_cast<void***>(obj);
        const char* s1 = reinterpret_cast<const char*(*)(void*)>(vtbl[0x3a])(obj);
        if (s1 != nullptr) {
            void** vtbl2 = *reinterpret_cast<void***>(obj);
            const char* s2 = reinterpret_cast<const char*(*)(void*)>(vtbl2[0x3a])(obj);
            char local[0x100];
            BSsprintf_char_u_int64_char(local, 0xff, "%s :: %s", s2, buffer);
            strcat_s(local, 0xff, buffer);
        }
        RefCounted_140d40780* rc = reinterpret_cast<RefCounted_140d40780*>(reinterpret_cast<uint8_t*>(obj) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl3 = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl3[1])(rc);
        }
    }
}
}   // namespace ns_ShaderError

// @f4 0x140d40840
namespace ns_ShaderTimer {
// `anonymous namespace'::ShaderTimer(int iDelta, bool abMenuMode)
// src: PC_PDB_2019 0x140d40840 (Game/Misc/Main.cpp)
// The time value a shader timer source reads: frame count, two engine timers (zero in menu mode),
// the millisecond clock in seconds, or the game hour in seconds.

// src: PC_PDB_2019 (Calendar)
class Calendar
{
public:
    float GetHour() const { return Calendar_GetHour(); }
    float Calendar_GetHour() const;   // GetHour (not bound yet)
};

extern Calendar* BSTSingletonSDMBase_pinstanceS_34;            // Calendar::pinstanceS
extern unsigned int uiframeCount_Main;         // uiframeCount
extern float appTimer_fDelta;
extern float appTimer_fRealTimeDelta;
extern unsigned __int64 appTimer_uiLastTime;

namespace
{
    float ShaderTimer(int iDelta, bool abMenuMode)
    {
        if (iDelta == 4)
            return (float)uiframeCount_Main++;
        if (iDelta == 3)
            return appTimer_fRealTimeDelta;
        if (iDelta == 2)
        {
            if (abMenuMode)
                return 0.0f;
            return (float)appTimer_uiLastTime * 0.001f;
        }
        if (iDelta == 1)
        {
            if (abMenuMode)
                return 0.0f;
            return appTimer_fDelta;
        }
        if (iDelta == 0)
        {
            float fSeconds;
            if (BSTSingletonSDMBase_pinstanceS_34)
                fSeconds = BSTSingletonSDMBase_pinstanceS_34->GetHour() * 60.0f * 60.0f;
            else
                fSeconds = 0.0f;
            return fSeconds;
        }
        return 0.0f;
    }
}
}   // namespace ns_ShaderTimer

// @f4 0x140d40910
namespace ns_ShaderGarbageCollectorAdd {
uint64_t NiObjectGarbage_Add(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface140d40910_2f {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t ShaderGarbageCollectorAdd(uint64_t arg1)
{
    uint64_t outputValue1;
    outputValue1 = arg1;
    if (!(arg1 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(arg1)->value);
    }
    const uint64_t callResult231 = NiObjectGarbage_Add(reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value281 = outputValue1;
    if (value281 == 0) {
        return callResult231;
    } else {
        const uint32_t atomicValue381 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value281)->value));
        if (atomicValue381 != 0) {
            return callResult231;
        } else {
            const uint64_t value441 = *reinterpret_cast<const uint64_t*>(value281);
            const uint64_t callResult471 = reinterpret_cast<DispatchInterface140d40910_2f*>(value281)->Invoke();
            return callResult471;
        }
    }
}
}   // namespace ns_ShaderGarbageCollectorAdd

// @f4 0x140d40950
namespace ns_InitCopyProtection {
extern "C" __declspec(dllimport) unsigned long __stdcall GetLogicalDriveStringsA(unsigned long, char*);
extern "C" __declspec(dllimport) unsigned int __stdcall GetDriveTypeA(const char*);
extern "C" __declspec(dllimport) int _access(const char*, int);
int FormatTextBuffer(char*, uint64_t, const char*, ...);
extern char cFalloutCDDrive;
bool InitCopyProtection()
{
    char drives[0x110];
    char path[0x104];
    GetLogicalDriveStringsA(0x200, drives);
    bool found = false;
    cFalloutCDDrive = 0;
    for (size_t offset = 0; drives[offset]; offset += strlen(drives + offset) + 1) {
        if (cFalloutCDDrive) break;
        const char* drive = drives + offset;
        if (GetDriveTypeA(drive) == 5) {
            FormatTextBuffer(path, sizeof(path), "%sFalloutLauncher.exe", drive);
            if (_access(path, 0) == 0) cFalloutCDDrive = *drive;
            found = true;
        }
    }
    return found;
}
}   // namespace ns_InitCopyProtection

// @f4 0x140d40c00
namespace ns_NoWin32FaultHandler {
// Same code as 0x142302720 (matched). Original name unknown.
int NoWin32FaultHandler(void* self) { return 1; }
}   // namespace ns_NoWin32FaultHandler

// @f4 0x140d40c10
namespace ns_ResetScaleformRenderTargets {
class BSScaleformRenderer
{
public:
    void ClearRenderTargets();
};
struct ScaleformManagerInstance
{
    uint64_t unk00, unk08, unk10;
    BSScaleformRenderer* renderer;  // 0x18
};
extern ScaleformManagerInstance* BSTSingletonSDMBase_pinstanceS_52;     // the Scaleform manager

// Renderer callback installed by Main_InitRenderer: clears the render targets of the interface.
void ResetScaleformRenderTargets()
{
    if (BSTSingletonSDMBase_pinstanceS_52)
        BSTSingletonSDMBase_pinstanceS_52->renderer->ClearRenderTargets();
}
}   // namespace ns_ResetScaleformRenderTargets

// @f4 0x140d40c30
namespace ns_lambda_5101354c_operator_call {
typedef uint64_t (*Callback1)(void *);
extern uint32_t Main_iSceneIsComplex;

uint64_t lambda_5101354c_operator_call(uint64_t argument1,int64_t *argument2,uint8_t *argument3)
{
  int64_t value1;

  if (((int64_t *)*argument2 == (int64_t *)0x0) ||
      (((value1 = ((Callback1)(*(uint64_t *)(*(int64_t *)*argument2 + 0x460)))((void *)*argument2), value1 == 0 &&
        (*(char *)(*argument2 + 0x10a) != '\x01')) || (*(int64_t *)(*argument2 + 0xb8) == 0)))) {
    *argument3 = 1;
    return 1;
  }
  if (*(char *)(*(int64_t *)(*argument2 + 0xb8) + 0x44) == '\b') {
    Main_iSceneIsComplex = Main_iSceneIsComplex + 1;
    return 1;
  }
  return 1;
}
}   // namespace ns_lambda_5101354c_operator_call

// @f4 0x140d40cb0
namespace ns_lambda_5101354c_helper_func_cdecl {
struct lambda_5101354c_helper_func_cdecl_Marker {
    char unknown0[0x44];
    uint8_t kind;
};

class lambda_5101354c_helper_func_cdecl_Actor {
public:
    virtual void Slot000();
    virtual void Slot001();
    virtual void Slot002();
    virtual void Slot003();
    virtual void Slot004();
    virtual void Slot005();
    virtual void Slot006();
    virtual void Slot007();
    virtual void Slot008();
    virtual void Slot009();
    virtual void Slot00A();
    virtual void Slot00B();
    virtual void Slot00C();
    virtual void Slot00D();
    virtual void Slot00E();
    virtual void Slot00F();
    virtual void Slot010();
    virtual void Slot011();
    virtual void Slot012();
    virtual void Slot013();
    virtual void Slot014();
    virtual void Slot015();
    virtual void Slot016();
    virtual void Slot017();
    virtual void Slot018();
    virtual void Slot019();
    virtual void Slot01A();
    virtual void Slot01B();
    virtual void Slot01C();
    virtual void Slot01D();
    virtual void Slot01E();
    virtual void Slot01F();
    virtual void Slot020();
    virtual void Slot021();
    virtual void Slot022();
    virtual void Slot023();
    virtual void Slot024();
    virtual void Slot025();
    virtual void Slot026();
    virtual void Slot027();
    virtual void Slot028();
    virtual void Slot029();
    virtual void Slot02A();
    virtual void Slot02B();
    virtual void Slot02C();
    virtual void Slot02D();
    virtual void Slot02E();
    virtual void Slot02F();
    virtual void Slot030();
    virtual void Slot031();
    virtual void Slot032();
    virtual void Slot033();
    virtual void Slot034();
    virtual void Slot035();
    virtual void Slot036();
    virtual void Slot037();
    virtual void Slot038();
    virtual void Slot039();
    virtual void Slot03A();
    virtual void Slot03B();
    virtual void Slot03C();
    virtual void Slot03D();
    virtual void Slot03E();
    virtual void Slot03F();
    virtual void Slot040();
    virtual void Slot041();
    virtual void Slot042();
    virtual void Slot043();
    virtual void Slot044();
    virtual void Slot045();
    virtual void Slot046();
    virtual void Slot047();
    virtual void Slot048();
    virtual void Slot049();
    virtual void Slot04A();
    virtual void Slot04B();
    virtual void Slot04C();
    virtual void Slot04D();
    virtual void Slot04E();
    virtual void Slot04F();
    virtual void Slot050();
    virtual void Slot051();
    virtual void Slot052();
    virtual void Slot053();
    virtual void Slot054();
    virtual void Slot055();
    virtual void Slot056();
    virtual void Slot057();
    virtual void Slot058();
    virtual void Slot059();
    virtual void Slot05A();
    virtual void Slot05B();
    virtual void Slot05C();
    virtual void Slot05D();
    virtual void Slot05E();
    virtual void Slot05F();
    virtual void Slot060();
    virtual void Slot061();
    virtual void Slot062();
    virtual void Slot063();
    virtual void Slot064();
    virtual void Slot065();
    virtual void Slot066();
    virtual void Slot067();
    virtual void Slot068();
    virtual void Slot069();
    virtual void Slot06A();
    virtual void Slot06B();
    virtual void Slot06C();
    virtual void Slot06D();
    virtual void Slot06E();
    virtual void Slot06F();
    virtual void Slot070();
    virtual void Slot071();
    virtual void Slot072();
    virtual void Slot073();
    virtual void Slot074();
    virtual void Slot075();
    virtual void Slot076();
    virtual void Slot077();
    virtual void Slot078();
    virtual void Slot079();
    virtual void Slot07A();
    virtual void Slot07B();
    virtual void Slot07C();
    virtual void Slot07D();
    virtual void Slot07E();
    virtual void Slot07F();
    virtual void Slot080();
    virtual void Slot081();
    virtual void Slot082();
    virtual void Slot083();
    virtual void Slot084();
    virtual void Slot085();
    virtual void Slot086();
    virtual void Slot087();
    virtual void Slot088();
    virtual void Slot089();
    virtual void Slot08A();
    virtual void Slot08B();
    virtual void* GetOwner();

    char unknownB0[0xb0];
    lambda_5101354c_helper_func_cdecl_Marker* marker;
    char unknownC0[0x4a];
    uint8_t mode;
};

struct lambda_5101354c_helper_func_cdecl_Holder {
    lambda_5101354c_helper_func_cdecl_Actor* actor;

    int lambda_5101354c_helper_func_cdecl(uint8_t* fallback);
};

extern uint32_t Main_iSceneIsComplex;

// Counts the actor when it has an owner or is in mode 1 and carries a kind-8 marker; otherwise raises the fallback flag.
int lambda_5101354c_helper_func_cdecl_Holder::lambda_5101354c_helper_func_cdecl(uint8_t* fallback)
{
    if (actor && (actor->GetOwner() || actor->mode == 1)) {
        lambda_5101354c_helper_func_cdecl_Marker* current = actor->marker;
        if (current) {
            if (current->kind == 8) {
                Main_iSceneIsComplex++;
                return 1;
            }
            return 1;
        }
    }
    *fallback = 1;
    return 1;
}
}   // namespace ns_lambda_5101354c_helper_func_cdecl

// @f4 0x140d40d40
namespace ns_UpdateSaveLoadQueue {
extern void* BSTSingletonExplicit_pInstanceS;
extern void* pSaveLoadManager_2;
void BGSDynamicPersistenceManager_DemoteQueuedActors(void*);
void BGSSaveLoadManager_UpdateQueuedTasks(void*);

void UpdateSaveLoadQueue()
{
    BGSDynamicPersistenceManager_DemoteQueuedActors(BSTSingletonExplicit_pInstanceS);
    BGSSaveLoadManager_UpdateQueuedTasks(pSaveLoadManager_2);
}
}   // namespace ns_UpdateSaveLoadQueue

// @f4 0x140d40d70
namespace ns_PositionPlayerJob_JobFn {
struct Object;

struct Object
{
	unsigned char u0;
};

extern unsigned __int64 pPlayer_2;
unsigned char PlayerCharacter_HandlePositionPlayerRequest(unsigned __int64);

void PositionPlayerJob_JobFn(Object* apThis)
{
	unsigned char r0 = PlayerCharacter_HandlePositionPlayerRequest(pPlayer_2);
	unsigned __int64 v0 = r0;
	apThis->u0 = (unsigned char)v0;
}
}   // namespace ns_PositionPlayerJob_JobFn

// @f4 0x140d40db0
namespace ns_PositionPlayerJob_Run {
// src: Windows SDK (winuser.h), declared by hand: the build has no SDK headers
struct HWND__;
typedef HWND__* HWND;

struct tagPOINT
{
    long x;
    long y;
};

struct tagMSG
{
    HWND hwnd;
    unsigned int message;
    unsigned __int64 wParam;
    __int64 lParam;
    unsigned long time;
    tagPOINT pt;
    unsigned long lPrivate;
};
typedef tagMSG MSG;

enum { PM_REMOVE = 0x0001 };

extern "C" __declspec(dllimport) int __stdcall PeekMessageA(MSG* lpMsg, HWND hWnd, unsigned int wMsgFilterMin, unsigned int wMsgFilterMax, unsigned int wRemoveMsg);
extern "C" __declspec(dllimport) int __stdcall TranslateMessage(const MSG* lpMsg);
extern "C" __declspec(dllimport) __int64 __stdcall DispatchMessageA(const MSG* lpMsg);

// src: PC_PDB_2019 (BSJobs::JobList, only the functions used here)
namespace BSJobs
{
    class JobList
    {
    public:
        void AddJob(void (*apJob)(void*), void* apData, const char* apName);
        void Submit(JobList* apWaitFor, bool abHighPriority);
        bool TryWait();
    };
}

// src: PC_PDB_2019 (BSJobs::JobList::Reset; not bound in the shared symbol map yet)
void BSJobs_JobList_Reset(BSJobs::JobList* apList);

// the job list that positions the player
extern BSJobs::JobList PositionPlayerJob_JList;

// src: PC_PDB_2019 0x140d40db0 (Game/Misc/Main.cpp)
// Runs the player-positioning job and pumps the window messages until it is done; returns the job's result.
namespace PositionPlayerJob
{
    void JobFn(void* apData);
    bool Run();

    bool Run()
    {
        bool bResult = false;
        PositionPlayerJob_JList.AddJob(JobFn, &bResult, 0);
        PositionPlayerJob_JList.Submit(0, false);
        while (!PositionPlayerJob_JList.TryWait())
        {
            MSG kMsg;
            memset(&kMsg, 0, sizeof(kMsg));
            while (PeekMessageA(&kMsg, 0, 0, 0, PM_REMOVE))
            {
                TranslateMessage(&kMsg);
                DispatchMessageA(&kMsg);
            }
        }
        BSJobs_JobList_Reset(&PositionPlayerJob_JList);
        return bResult;
    }
}
}   // namespace ns_PositionPlayerJob_Run

// @f4 0x140d414c0
namespace ns_lambda_d5ea5ca5_operator_call {
uint32_t TESObjectCELL_GetQueuedRefCount(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_d5ea5ca5_operator_call(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    uint32_t result2 = TESObjectCELL_GetQueuedRefCount(arg1);
    *reinterpret_cast<uint32_t*>(value1) += result2;
    return 1;
}
}   // namespace ns_lambda_d5ea5ca5_operator_call

// @f4 0x140d41cb0
namespace ns_LoadINIsFromPluginFile {
// addr: 0x140d41cb0
// src: reasoned from PC_PDB_2019 0x140d41cb0

void BSTArrayBase_ctor(void* self);
void BSTArrayBase_dtor(void* self);
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayHeapAllocator_dtor(void* self);
void BSTArrayBase_InitialReserve(void* self, void* functor, uint32_t count, uint32_t itemSize);
void BSFixedString_dtor(void* self);
void PluginsFile_CollectFiles(void* files, bool all);
int lambda_18b5f3b7_operator_call(void* loader, void* name);

struct FileArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

void LoadINIsFromPluginFile()
{
    FileArray filenameA;
    char loader[8];
    BSTArrayHeapAllocator_ctor(&filenameA.alloc);
    BSTArrayBase_ctor(&filenameA.base);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&filenameA.alloc);
    BSTArrayBase_InitialReserve(&filenameA.base, &functor, 32, 8);
    PluginsFile_CollectFiles(&filenameA, true);
    char* data = static_cast<char*>(filenameA.alloc.data);
    uint32_t n = filenameA.base.size;
    char* it = n == 0 ? 0 : data;
    char* end = n == 0 ? 0 : data + (size_t)n * 8;
    for (; it != end; it += 8) {
        if (lambda_18b5f3b7_operator_call(loader, it) != 1)
            break;
    }
    data = static_cast<char*>(filenameA.alloc.data);
    if (data) {
        n = filenameA.base.size;
        if (n) {
            for (size_t left = n; left != 0; --left) {
                BSFixedString_dtor(data);
                data += 8;
            }
        }
        filenameA.alloc.Deallocate();
        filenameA.base.size = 0;
    }
    BSTArrayBase_dtor(&filenameA.base);
    BSTArrayHeapAllocator_dtor(&filenameA.alloc);
}
}   // namespace ns_LoadINIsFromPluginFile

// @f4 0x140d42030
namespace ns_lambda_cacd573c_operator_call {
void TESDataHandler_RegisterBaseArchivesForFile(void*);
void* BSFixedString_QString(void*);

uint32_t lambda_cacd573c_operator_call(void*, void* object)
{
    TESDataHandler_RegisterBaseArchivesForFile(BSFixedString_QString(object));
    return 1;
}
}   // namespace ns_lambda_cacd573c_operator_call

// @f4 0x140d42060
namespace ns_lambda_cacd573c_helper_func_cdecl {
void TESDataHandler_RegisterBaseArchivesForFile(void*);
void* BSFixedString_QString();

uint32_t lambda_cacd573c_helper_func_cdecl()
{
    TESDataHandler_RegisterBaseArchivesForFile(BSFixedString_QString());
    return 1;
}
}   // namespace ns_lambda_cacd573c_helper_func_cdecl

// @f4 0x140d420a0
namespace ns_AdjustWorldTrans {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual __int64 s2();
};
struct vc1 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual __int64 s8();
};

extern unsigned char BSFlattenedBoneTree_ms_RTTI[];
__int64 BSFlattenedBoneTree_AdjustBonesWorldTranslate(__int64, __int64);

static __forceinline void Help_1(__int64& a0, float& v1009, float& v1010, float& v1011, __int64& v1012)
{
    *(float*)((char*)((__int64)(a0)) + 160) = (float)(v1009);
    *(float*)((char*)((__int64)(a0)) + 164) = (float)(v1010);
    *(float*)((char*)((__int64)(a0)) + 168) = (float)(v1011);
    v1012 = (__int64)(*(__int64*)((char*)((__int64)(a0))));
}

void AdjustWorldTrans(__int64 a0, __int64 a1)
{
    float v1004;
    float v1005;
    float v1006;
    __int64 v1007;
    __int64 v1008;
    float v1009;
    float v1010;
    float v1011;
    __int64 v1012;
    __int64 v1017;
    __int64 v1026;
    __int64 v1028;
    __int64 v1033;
    __int64 v1042;
    __int64 v1043;
    __int64 v1044;
    __int64 v1057;
    __int64 v1058;
    __int64 v1059;
    __int64 v1060;
    unsigned int v1074;
    __int64 v1079;
    __int64 v1084;
    if ((__int64)(a0) != (__int64)0) {
        v1004 = (float)(*(float*)((char*)((__int64)(a0)) + 160));
        v1005 = (float)(*(float*)((char*)((__int64)(a1)) + 4));
        v1006 = (float)(*(float*)((char*)((__int64)(a1)) + 8));
        std::atomic_signal_fence(std::memory_order_seq_cst);
        v1007 = (__int64)((__int64)(a1));
        v1008 = (__int64)((__int64)(a0));
        v1009 = (float)(v1004 + (float)*(float*)((char*)((__int64)(a1))));
        v1010 = (float)(v1005 + (float)*(float*)((char*)((__int64)(a0)) + 164));
        v1011 = (float)(v1006 + (float)*(float*)((char*)((__int64)(a0)) + 168));
        Help_1(a0, v1009, v1010, v1011, v1012);
        v1017 = (__int64)((__int64 (*)(float, float, float))(*(__int64*)((char*)(v1012) + 32)))((float)(v1011), (float)(v1010), (float)(v1009));
        v1026 = (__int64)(v1017);
        if (v1017 != (__int64)0) {
            *(__int64*)((char*)(v1008) + 264) |= (__int64)2048;
            *(int*)((char*)(v1008) + 188) = (int)((int)1065353216);
            (*(__int64*)((char*)(v1017)));
            v1028 = (__int64)(v1017);
            v1033 = (__int64)((vc0*)(v1028))->s2();
            v1042 = (__int64)((__int64)BSFlattenedBoneTree_ms_RTTI);
            if (v1033 == v1042) {
                v1043 = (__int64)(v1007);
                v1044 = (__int64)(v1026);
                v1033 = (__int64)BSFlattenedBoneTree_AdjustBonesWorldTranslate((__int64)(v1044), (__int64)(v1043));
            }
            v1057 = (unsigned int)((unsigned int)0);
            if ((unsigned short)(v1057) < (unsigned short)*(unsigned short*)((char*)(v1026) + 306)) {
                do {
                    v1058 = (__int64)(*(__int64*)((char*)(v1026) + 296));
                    v1059 = (__int64)(v1007);
                    v1060 = (__int64)(*(__int64*)((char*)(v1058) + (v1057)*8));
                    AdjustWorldTrans((__int64)(v1060), (__int64)(v1059));
                    v1074 = (unsigned int)(*(unsigned short*)((char*)(v1026) + 306));
                    v1057 = (unsigned int)((unsigned int)(v1057) + (unsigned int)1);
                } while ((unsigned int)(v1057) < v1074);
            }
        } else {
            (*(__int64*)((char*)(v1008)));
            v1079 = (__int64)(v1008);
            v1084 = (__int64)((vc1*)(v1079))->s8();
            if (v1084 != (__int64)0) {
                *(__int64*)((char*)(v1008) + 264) |= (__int64)2048;
                *(int*)((char*)(v1008) + 188) = (int)((int)1065353216);
            }
        }
    }
    return;
}
}   // namespace ns_AdjustWorldTrans

// @f4 0x140d421c0
namespace ns_Main_RegisterPlayerForEvents {
// Registers the player object's event sinks.
// src: PDB 1.10.155

extern "C" void BSTEventSource_PositionPlayerEvent_RegisterSink(void* eventSource, void* sink);
extern "C" void BSTEventSource_PickRefUpdateEvent_RegisterSink(void* eventSource, void* sink);

// src: PDB 1.10.155
struct EventSinkHolder8
{
    char pad0[8];
    void* eventSink;
};

struct EventSinkHolder20
{
    char pad0[0x20];
    void* eventSink;
};

// src: PDB 1.10.155
struct PlayerCharacter
{
    char pad0[0x578];
    void* positionPlayerEventSource;
    char pad580[0x50];
    void* pickRefUpdateEventSource;
};

extern "C" PlayerCharacter* pPlayer_2;   // pPlayer.m_pObject
extern "C" void* appMain_2;              // appMain
extern "C" void* BSTSingletonSDMBase_pinstanceS_7;              // MenuTopicManager::pinstanceS
extern "C" void* tes_2;              // tes
extern "C" void* BSTSingletonSDMBase_pinstanceS_45;              // GameVM::pinstanceS
extern "C" void* BSTSingletonSDMBase_pinstanceS_15;              // ProcessLists::pinstanceS
extern "C" void* BSTSingletonSDMBase_pinstanceS_221;              // MultiActivateManager::pinstanceS
extern "C" unsigned char MainSinks_movementAvoidBoxManagerEventAdapter[];    // movementAvoidBoxManagerEventAdapter
extern "C" unsigned char MainSinks_pathManagerPositionPlayerEventAdapter[];    // pathManagerPositionPlayerEventAdapter
extern "C" unsigned char MainSinks_characterCollisionPlayerEventAdapter[];    // characterCollisionPlayerEventAdapter
extern "C" unsigned char MainSinks_sleepWaitMovementAdapter_at_20[];    // sleepWaitMovementAdapter sink

void Main_RegisterPlayerForEvents_void()
{
    void* sink;

    BSTEventSource_PositionPlayerEvent_RegisterSink(&pPlayer_2->positionPlayerEventSource, MainSinks_movementAvoidBoxManagerEventAdapter);
    BSTEventSource_PositionPlayerEvent_RegisterSink(&pPlayer_2->positionPlayerEventSource, appMain_2);

    void* menuTopicManager = BSTSingletonSDMBase_pinstanceS_7;
    if (menuTopicManager != nullptr)
        sink = &((EventSinkHolder8*)menuTopicManager)->eventSink;
    else
        sink = nullptr;
    BSTEventSource_PositionPlayerEvent_RegisterSink(&pPlayer_2->positionPlayerEventSource, sink);

    void* tes = tes_2;
    sink = tes != nullptr ? &((EventSinkHolder8*)tes)->eventSink : nullptr;
    BSTEventSource_PositionPlayerEvent_RegisterSink(&pPlayer_2->positionPlayerEventSource, sink);

    BSTEventSource_PositionPlayerEvent_RegisterSink(&pPlayer_2->positionPlayerEventSource, MainSinks_pathManagerPositionPlayerEventAdapter);
    BSTEventSource_PositionPlayerEvent_RegisterSink(&pPlayer_2->positionPlayerEventSource, MainSinks_characterCollisionPlayerEventAdapter);
    BSTEventSource_PositionPlayerEvent_RegisterSink(&pPlayer_2->positionPlayerEventSource, MainSinks_sleepWaitMovementAdapter_at_20);

    void* gameVm = BSTSingletonSDMBase_pinstanceS_45;
    if (gameVm != nullptr)
        sink = &((EventSinkHolder20*)gameVm)->eventSink;
    else
        sink = nullptr;
    BSTEventSource_PositionPlayerEvent_RegisterSink(&pPlayer_2->positionPlayerEventSource, sink);

    BSTEventSource_PositionPlayerEvent_RegisterSink(&pPlayer_2->positionPlayerEventSource, BSTSingletonSDMBase_pinstanceS_15);

    sink = nullptr;
    void* multiActivateManager = BSTSingletonSDMBase_pinstanceS_221;
    if (multiActivateManager != nullptr)
        sink = &((EventSinkHolder8*)multiActivateManager)->eventSink;
    BSTEventSource_PickRefUpdateEvent_RegisterSink(&pPlayer_2->pickRefUpdateEventSource, sink);
}
}   // namespace ns_Main_RegisterPlayerForEvents

// @f4 0x140d42310
#pragma push_macro("CALLBACK")
namespace ns_Main_InitRenderer {
struct HWND__;
struct HINSTANCE__;
struct HICON__;
typedef HWND__* HWND;
typedef HINSTANCE__* HINSTANCE;
typedef HICON__* HICON;
typedef int64_t (__stdcall* WNDPROC)(HWND, unsigned int, uint64_t, int64_t);
typedef int64_t LRESULT;
typedef unsigned int UINT;
typedef uint64_t WPARAM;
typedef int64_t LPARAM;
#define CALLBACK __stdcall

namespace BSGraphics
{
    struct RendererInitOSData
    {
        HWND hWnd;
        HINSTANCE hInstance;
        WNDPROC pWndProc;
        HICON hIcon;
        const char* pClassName;
        unsigned int uiAdapter;
        int bCreateSwapChainRenderTarget;
    };

    struct RendererInitReturn
    {
        HWND hwnd;
    };

    struct ApplicationWindowProperties
    {
        unsigned int uiWidth;
        unsigned int uiHeight;
        int iX;
        int iY;
        unsigned int uiRefreshRate;
        bool bFullScreen;
        bool bBorderless;
        bool bVSync;
        unsigned int uiPresentInterval;
    };

    class Renderer
    {
    public:
        bool bSkipNextPresent;
        void (*pClearRenderTargets)();
        void Init(const RendererInitOSData& arOSData, const ApplicationWindowProperties& arWindowProperties, RendererInitReturn& arReturn);
        void Begin(unsigned int auiFlags);
        void End();
    };
}

namespace BSShaderRenderTargets
{
    void Create();
}

LRESULT CALLBACK WinProc(HWND ahWnd, UINT auiMsg, WPARAM awParam, LPARAM alParam);
void ResetScaleformRenderTargets();
void BSGraphics_Renderer_Lock(BSGraphics::Renderer* apRenderer);
void BSGraphics_Renderer_Unlock(BSGraphics::Renderer* apRenderer);

extern BSGraphics::Renderer BSGraphics_gRenderer;
extern void (*BSGraphics_gRenderTargetManager_Create)();
extern HINSTANCE hInst;
extern const char* pAppClassName;
extern SettingT<INIPrefSettingCollection> BSGraphics_iINIScreenWidth;
extern SettingT<INIPrefSettingCollection> BSGraphics_iINIScreenHeight;
extern SettingT<INISettingCollection> BSGraphics_iINIScreenPosX;
extern SettingT<INISettingCollection> BSGraphics_iINIScreenPosY;
extern SettingT<INIPrefSettingCollection> BSGraphics_bFullScreen;
extern SettingT<INIPrefSettingCollection> BSGraphics_bBorderless;
extern SettingT<INIPrefSettingCollection> BSGraphics_iPresentInterval;

namespace
{
    // src: PC_PDB_2019 0x140d42310
    void Main_InitRenderer(BSGraphics::RendererInitReturn& arRet)
    {
        BSGraphics_gRenderTargetManager_Create = BSShaderRenderTargets::Create;

        BSGraphics::RendererInitOSData osdata;
        osdata.hInstance = hInst;
        osdata.hIcon = NULL;
        osdata.pWndProc = WinProc;
        osdata.uiAdapter = 0;
        osdata.pClassName = pAppClassName;
        osdata.hWnd = NULL;
        osdata.bCreateSwapChainRenderTarget = 1;

        BSGraphics::ApplicationWindowProperties windowdata;
        windowdata.bFullScreen = BSGraphics_bFullScreen.uValue.b;
        windowdata.bBorderless = BSGraphics_bBorderless.uValue.b;
        windowdata.bVSync = BSGraphics_iPresentInterval.uValue.u != 0;
        windowdata.uiWidth = BSGraphics_iINIScreenWidth.uValue.u;
        windowdata.uiHeight = BSGraphics_iINIScreenHeight.uValue.u;
        windowdata.iX = BSGraphics_iINIScreenPosX.uValue.i;
        windowdata.iY = BSGraphics_iINIScreenPosY.uValue.i;
        windowdata.uiPresentInterval = BSGraphics_iPresentInterval.uValue.u;
        if (!windowdata.uiPresentInterval)
            windowdata.uiRefreshRate = 60;
        else
            windowdata.uiRefreshRate = 60 / windowdata.uiPresentInterval;

        memset(&arRet, 0, sizeof(arRet));
        BSGraphics_Renderer_Lock(&BSGraphics_gRenderer);
        BSGraphics_gRenderer.Init(osdata, windowdata, arRet);
        BSGraphics_gRenderer.pClearRenderTargets = ResetScaleformRenderTargets;
        BSGraphics_gRenderer.Begin(0);
        BSGraphics_gRenderer.End();
        BSGraphics_Renderer_Unlock(&BSGraphics_gRenderer);
    }
}
}   // namespace ns_Main_InitRenderer
#pragma pop_macro("CALLBACK")

// @f4 0x140d42440
namespace ns_CheckForNewlyInstalledDLC {
extern "C" void* BSGameDataSystemUtility_QInstance();
extern "C" void* InterfaceStrings_QLevelUpMenu();
extern "C" bool UI_GetMenuOpen_BSFixedString(void* a, void* b);
extern "C" void MessageMenuManager_CreateOKMessage(void* self, const char* a, const char* b, void* callback, int warningType, bool flag);
extern "C" void* BSTSingletonSDMBase_pinstanceS_26;
extern "C" void* BSTSingletonSDMBase_pinstanceS_39;
extern "C" char MainMenu_AddonsMenuOpen;
extern "C" const char string_2[];
extern "C" const char string_818[];

extern "C" void CheckForNewlyInstalledDLC()
{
    void* mgr = BSGameDataSystemUtility_QInstance();
    if (*reinterpret_cast<char*>(reinterpret_cast<uint8_t*>(mgr) + 0x671) == 0) {
        return;
    }
    void* rbx = BSTSingletonSDMBase_pinstanceS_26;
    void* rax = InterfaceStrings_QLevelUpMenu();
    if (UI_GetMenuOpen_BSFixedString(rbx, rax)) {
        return;
    }
    if (MainMenu_AddonsMenuOpen != 0) {
        return;
    }
    MessageMenuManager_CreateOKMessage(BSTSingletonSDMBase_pinstanceS_39, string_2, string_818, nullptr, 0x14, true);
    void* mgr2 = BSGameDataSystemUtility_QInstance();
    *reinterpret_cast<char*>(reinterpret_cast<uint8_t*>(mgr2) + 0x671) = 0;
}
}   // namespace ns_CheckForNewlyInstalledDLC

// @f4 0x140d424d0
namespace ns_ThreadEntryFunc {
extern unsigned char BSGraphics_gRenderer[];
void BSGraphics_Renderer_SetContext(void*, int);
void hknpBSWorld_RegisterDeferredCommandThread();

void ThreadEntryFunc()
{
    BSGraphics_Renderer_SetContext(BSGraphics_gRenderer, 0);
    hknpBSWorld_RegisterDeferredCommandThread();
}
}   // namespace ns_ThreadEntryFunc

// @f4 0x140d42520
namespace ns_lambda_ae04aed5_helper_func_cdecl {
// Same code as 0x1400e33f0 (matched). Original name unknown.

extern void* TaskQueueInterface_pInstance;
void TaskQueueInterface_QueueNodeDetach(void*, void*);

void lambda_ae04aed5_helper_func_cdecl(void* apArg1)
{
    TaskQueueInterface_QueueNodeDetach(TaskQueueInterface_pInstance, apArg1);
}
}   // namespace ns_lambda_ae04aed5_helper_func_cdecl

// @f4 0x140d42550
namespace ns_lambda_499c699e_operator_call {
struct Manager;
extern Manager* TaskQueueInterface_pInstance;

void TaskQueueInterface_QueueNodeAttach(Manager* manager, void* a, void* b, bool flag1, bool flag2);

void lambda_499c699e_operator_call(void* self, void* a, void* b)
{
    TaskQueueInterface_QueueNodeAttach(TaskQueueInterface_pInstance, a, b, true, false);
}
}   // namespace ns_lambda_499c699e_operator_call

// @f4 0x140d42580
namespace ns_lambda_499c699e_helper_func_cdecl {
extern unsigned char* TaskQueueInterface_pInstance;

void TaskQueueInterface_QueueNodeAttach(unsigned char* object, void* source, void* destination, uint8_t flag, uint8_t extra);

void lambda_499c699e_helper_func_cdecl(void* source, void* destination)
{
    TaskQueueInterface_QueueNodeAttach(TaskQueueInterface_pInstance, source, destination, 1, 0);
}
}   // namespace ns_lambda_499c699e_helper_func_cdecl

// @f4 0x140d425d0
namespace ns_lambda_238b8313_operator_call {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_238b8313_operator_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2((char*)BSTSingletonSDMBase_pinstanceS + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_lambda_238b8313_operator_call

// @f4 0x140d42650
namespace ns_lambda_27bec282_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* apList, void* apObject, unsigned int auiValue);

bool lambda_27bec282_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(BSTSingletonSDMBase_pinstanceS_2 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_27bec282_operator_call

// @f4 0x140d426d0
namespace ns_lambda_c2a5c3a4_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_27;
void BSResource_Streamer_RescheduleEntry_ModelLoader_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_c2a5c3a4_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_ModelLoader_2(BSTSingletonSDMBase_pinstanceS_27 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_c2a5c3a4_operator_call

// @f4 0x140d42750
namespace ns_lambda_f1fa02b4_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_f1fa02b4_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_f1fa02b4_operator_call

// @f4 0x140d427d0
namespace ns_lambda_15a9bc91_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_28;
void BSResource_Streamer_RescheduleEntry_ModelLoader(void* apList, void* apObject, unsigned int auiValue);

bool lambda_15a9bc91_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_ModelLoader(BSTSingletonSDMBase_pinstanceS_28 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_15a9bc91_operator_call

// @f4 0x140d42850
namespace ns_lambda_7349a79b_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_23;
void BSResource_Streamer_RescheduleEntry_TES_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_7349a79b_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_TES_2(BSTSingletonSDMBase_pinstanceS_23 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_7349a79b_operator_call

// @f4 0x140d428d0
namespace ns_lambda_da074075_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_16;
void BSResource_Streamer_RescheduleEntry_TES(void* apList, void* apObject, unsigned int auiValue);

bool lambda_da074075_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_TES(BSTSingletonSDMBase_pinstanceS_16 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_da074075_operator_call

// @f4 0x140d42960
namespace ns_lambda_0a80aee6_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_0a80aee6_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_0a80aee6_operator_call

// @f4 0x140d429b0
namespace ns_lambda_0a80aee6_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_0a80aee6_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_0a80aee6_helper_func_cdecl

// @f4 0x140d42a30
namespace ns_lambda_39a1ae92_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_39a1ae92_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_39a1ae92_operator_call

// @f4 0x140d42a50
namespace ns_lambda_39a1ae92_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool lambda_39a1ae92_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, apArg);
	return true;
}
}   // namespace ns_lambda_39a1ae92_helper_func_cdecl

// @f4 0x140d42b60
namespace ns_lambda_80c0d8a5_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_27;

void BSResource_EntryDBBase_ForceLoadEntry_ModelLoader_3(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_80c0d8a5_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_80c0d8a5_operator_call

// @f4 0x140d42bb0
namespace ns_lambda_80c0d8a5_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_27;

void BSResource_EntryDBBase_ForceLoadEntry_ModelLoader_3(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_80c0d8a5_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_80c0d8a5_helper_func_cdecl

// @f4 0x140d42c30
namespace ns_lambda_c3d50192_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_4;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_c3d50192_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_4;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_lambda_c3d50192_operator_call

// @f4 0x140d42c80
namespace ns_lambda_c3d50192_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c3d50192_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_c3d50192_helper_func_cdecl

// @f4 0x140d42d00
namespace ns_lambda_4f38cc69_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_28;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_ModelLoader_2(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4f38cc69_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_28;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_ModelLoader_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_lambda_4f38cc69_operator_call

// @f4 0x140d42d50
namespace ns_lambda_4f38cc69_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_28;

void BSResource_EntryDBBase_ForceLoadEntry_ModelLoader_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4f38cc69_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_4f38cc69_helper_func_cdecl

// @f4 0x140d42dd0
namespace ns_lambda_175850e7_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_23;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool lambda_175850e7_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_23, handle);
    return true;
}
}   // namespace ns_lambda_175850e7_operator_call

// @f4 0x140d42df0
namespace ns_lambda_175850e7_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_23;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool lambda_175850e7_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_23, apArg);
	return true;
}
}   // namespace ns_lambda_175850e7_helper_func_cdecl

// @f4 0x140d42e20
namespace ns_lambda_4dd27954_operator_call {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_16;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool lambda_4dd27954_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_16, handle);
    return true;
}
}   // namespace ns_lambda_4dd27954_operator_call

// @f4 0x140d42e40
namespace ns_lambda_4dd27954_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_16;
void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* apManager, void* apArg);

bool lambda_4dd27954_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_16, apArg);
	return true;
}
}   // namespace ns_lambda_4dd27954_helper_func_cdecl

// @f4 0x140d42e90
namespace ns_lambda_108ae921_operator_call {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_108ae921_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, slot);
    return 1;
}
}   // namespace ns_lambda_108ae921_operator_call

// @f4 0x140d42ed0
namespace ns_lambda_af76e864_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int lambda_af76e864_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}
}   // namespace ns_lambda_af76e864_operator_call

// @f4 0x140d42f10
namespace ns_lambda_466bf4bc_operator_call {
struct Form
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector
{
    void* unk00;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* collector, Form** form);

struct Functor
{
    const uint8_t* formType;
    Collector** collector;

    uint32_t operator()(Form** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_466bf4bc_operator_call(Functor* self, Form** form)
{
    return (*self)(form);
}
}   // namespace ns_lambda_466bf4bc_operator_call

// @f4 0x140d42f40
namespace ns_BSTArray_Add_Main {
// src: PC_PDB_2019 0x140d42f40

class Actor;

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

// A plain pair.  src: PC_PDB_2019 (BSTTuple<T1,T2>)
template <class T1, class T2>
struct BSTTuple {
    BSTTuple(const T1& aFirst, const T2& aSecond) : first(aFirst), second(aSecond) {}
    T1 first;
    T2 second;
};

// The engine's dynamic array.  src: PC_PDB_2019 (layout)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* QData() { return static_cast<T*>(this->data); }

    template <class P0, class P1>
    unsigned int Add(P0 aP0, P1 aP1);

private:
    template <class P0, class P1>
    void ConstructItems(unsigned int uiStart, unsigned int uiCount, P0 aP0, P1 aP1) {
        T* pItem = QData() + uiStart;
        for (unsigned int i = 0; i < uiCount; ++i, ++pItem) {
            new (pItem) T(aP0, aP1);
        }
    }
};

// Appends a pair built in place from aP0, aP1; returns its index, or -1.  src: PC_PDB_2019 0x140d42f40
template <>
template <>
unsigned int BSTArray<BSTTuple<float, BSPointerHandle<Actor> >, BSTArrayHeapAllocator>::Add<float, BSPointerHandle<Actor> >(float aP0, BSPointerHandle<Actor> aP1)
{
    unsigned int uiCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    unsigned int uiIndex = AddUninitialized(functor, uiCapacity, sizeof(BSTTuple<float, BSPointerHandle<Actor> >));
    if (uiIndex != (unsigned int)-1) {
        ConstructItems<float, BSPointerHandle<Actor> >(uiIndex, 1, aP0, aP1);
    }
    return uiIndex;
}
}   // namespace ns_BSTArray_Add_Main

// @f4 0x140d42fb0
namespace ns_BSTObjectArena_Add_float_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5 {
struct Arg2;
struct Result0;
struct Object;

struct Arg2
{
	unsigned int u0;
};

struct Result0
{
	float f0;
	unsigned int u4;
};

struct Object
{
	char pad00[0x38];
	unsigned int u38;
};

Result0* BSTObjectArena_Reserve_Main();

unsigned int BSTObjectArena_Add_float_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5(Object* apThis, float afArg1, Arg2* apArg2)
{
	Result0* r0 = BSTObjectArena_Reserve_Main();
	Result0* v0 = r0;
	if (v0)
	{
	unsigned int v1 = apArg2->u0;
	v0->f0 = afArg1;
	v0->u4 = v1;
	}
	return apThis->u38 - 1;
}
}   // namespace ns_BSTObjectArena_Add_float_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5

// @f4 0x140d42ff0
namespace ns_AddUnique_BSTPoint2_int_BSTPointDefaultOps_int_BSScrapArrayAllocator {
template <class T>
class BSTPoint2Base
{
public:
    T x;
    T y;
};

template <class T>
class BSTPointDefaultOps
{
};

template <class T, class Ops>
class BSTPoint2 : public BSTPoint2Base<T>, public Ops
{
public:
    bool operator==(const BSTPoint2& arOther) const { return this->x == arOther.x && this->y == arOther.y; }
};

class ScrapHeap;

class BSScrapArrayAllocator
{
public:
    ScrapHeap* pScrapHeap;      // 0x00
    void* pBuffer;              // 0x08
    uint32_t uiBufferSize;      // 0x10
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    unsigned int Add(const T& arItem);
    unsigned int GetSize() const { return size; }
    T& operator[](unsigned int auiIndex) { return ((T*)this->pBuffer)[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return ((const T*)this->pBuffer)[auiIndex]; }
    unsigned int Find(const T& arItem, unsigned int auiStart = 0) const
    {
        unsigned int uiIndex = (unsigned int)-1;
        for (unsigned int i = auiStart; i < size && uiIndex == (unsigned int)-1; ++i)
        {
            if ((*this)[i] == arItem)
                uiIndex = i;
        }
        return uiIndex;
    }
};

template <class T, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator>& arArray, const T& arValue);

typedef BSTPoint2<int, BSTPointDefaultOps<int> > BSTPoint2Int;

// src: PC_PDB_2019 0x140d42ff0
template <>
unsigned int AddUnique<BSTPoint2Int, BSScrapArrayAllocator>(BSTArray<BSTPoint2Int, BSScrapArrayAllocator>& arArray, const BSTPoint2Int& arValue)
{
    unsigned int uiIndex = arArray.Find(arValue);
    if (uiIndex == (unsigned int)-1)
        uiIndex = arArray.Add(arValue);
    return uiIndex;
}
}   // namespace ns_AddUnique_BSTPoint2_int_BSTPointDefaultOps_int_BSScrapArrayAllocator

// @f4 0x140d43170
namespace ns_ArrayQuickSortRecursive_Main {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int ArrayPartitionRecursive_Main(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_Main(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = ArrayPartitionRecursive_Main(range, items, low, high);
        if (split != 0) {
            ArrayQuickSortRecursive_Main(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace ns_ArrayQuickSortRecursive_Main

// @f4 0x140d43440
namespace ns_BSTSingletonSDMOpStaticBuffer_Create_NiPointer_PlayerCharacter {
extern "C" void* PlayerRegionState_ctor(void* a, void* b);
extern "C" char BSTSingletonSDMOpStaticBuffer_PlayerRegionState_QBuffer_cBuffer;

struct Cls {
    void* unk00;
};

struct RefCounted {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void* BSTSingletonSDMOpStaticBuffer_Create_NiPointer_PlayerCharacter(Cls* self)
{
    void* rax = self->unk00;
    void* rdx;
    if (rax != nullptr) {
        rdx = reinterpret_cast<uint8_t*>(rax) + 0x4c8;
    } else {
        rdx = nullptr;
    }
    void* rbx = PlayerRegionState_ctor(&BSTSingletonSDMOpStaticBuffer_PlayerRegionState_QBuffer_cBuffer, rdx);
    void* rcx = self->unk00;
    if (rcx != nullptr) {
        RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(rcx) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
    return rbx;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_Create_NiPointer_PlayerCharacter

// @f4 0x140d434d0
namespace ns_Find_Main {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_Main(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_Main

// @f4 0x140d43520
namespace ns_Find_Main_2 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_Main_2(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_Main_2

// @f4 0x140d43570
namespace ns_Find_Main_3 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_Main_3(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_Main_3

// @f4 0x140d435c0
namespace ns_Find_Main_4 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_Main_4(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_Main_4

// @f4 0x140d43610
namespace ns_Find_Main_5 {
struct KeyPair {
    uint32_t first;
    uint32_t second;
};

struct KeyCollection {
    char prefix[8];
    const KeyPair* keys;
    char state[8];
    uint32_t count;
};

int Find_Main_5(const KeyCollection* collection, const KeyPair* key, uint32_t start)
{
    int result = -1;
    for (uint32_t i = start; i < collection->count && result == -1; ++i) {
        const KeyPair& candidate = collection->keys[i];
        if (candidate.first == key->first && candidate.second == key->second)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_Main_5

// @f4 0x140d43670
namespace ns_Find_Main_6 {
struct SearchArray
{
    uint8_t unknown000[0x8];
    uint32_t* entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

struct SearchValue
{
    uint32_t first;
    uint32_t second;
};

int Find_Main_6(SearchArray* array, const SearchValue* target)
{
    int found = -1;
    uint32_t index = 0;
    uint32_t count = array->count;
    if (count != 0)
    {
        uint64_t offset = 0;
        do
        {
            if (found != -1)
                break;
            uint32_t* entry = array->entries;
            if (entry[offset] == target->first && entry[offset + 1] == target->second)
                found = index;
            ++index;
            offset += 2;
        } while (index < count);
    }
    return found;
}
}   // namespace ns_Find_Main_6

// @f4 0x140d436d0
namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_ForEach_lambda_18b5f3b7 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int lambda_18b5f3b7_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_BSFixedString_BSTArrayHeapAllocator_ForEach_lambda_18b5f3b7(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = lambda_18b5f3b7_operator_call(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_ForEach_lambda_18b5f3b7

// @f4 0x140d43740
namespace ns_BSTArray_ForEach_lambda_774c3124 {
class Visitor
{
public:
    uint32_t lambda_774c3124_operator_call(uint32_t* value);
};

class ValueArray
{
public:
    uint32_t BSTArray_ForEach_lambda_774c3124(Visitor* visitor);

    uint32_t* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ValueArray::BSTArray_ForEach_lambda_774c3124(Visitor* visitor)
{
    uint32_t result = 1;
    uint32_t* begin = count == 0 ? 0 : data;
    uint32_t* end = count == 0 ? 0 : data + count;
    for (uint32_t* element = begin; element != end; ++element)
    {
        uint32_t value = *element;
        result = visitor->lambda_774c3124_operator_call(&value);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_774c3124

// @f4 0x140d437c0
namespace ns_BSTArray_ForEach_lambda_ac06c835 {
class Visitor
{
public:
    uint32_t lambda_ac06c835_operator_call(uint32_t* value);
};

class ValueArray
{
public:
    uint32_t BSTArray_ForEach_lambda_ac06c835(Visitor* visitor);

    uint32_t* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ValueArray::BSTArray_ForEach_lambda_ac06c835(Visitor* visitor)
{
    uint32_t result = 1;
    uint32_t* begin = count == 0 ? 0 : data;
    uint32_t* end = count == 0 ? 0 : data + count;
    for (uint32_t* element = begin; element != end; ++element)
    {
        uint32_t value = *element;
        result = visitor->lambda_ac06c835_operator_call(&value);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_ac06c835

// @f4 0x140d43840
namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_ForEach_lambda_cacd573c {
struct BSFixedString {
    void* data;
};

const char* BSFixedString_QString(BSFixedString** str);
void TESDataHandler_RegisterBaseArchivesForFile(const char* text);

struct StringArray : BSTArrayHeapAllocator, BSTArrayBase {
};

class StringOwner {
public:
    int Process();

    StringArray strings;
};

int StringOwner::Process()
{
    BSFixedString** it = 0;
    if (strings.size)
        it = static_cast<BSFixedString**>(strings.data);
    BSFixedString** end = 0;
    if (strings.size)
        end = static_cast<BSFixedString**>(strings.data) + strings.size;
    for (; it != end; ++it) {
        TESDataHandler_RegisterBaseArchivesForFile(BSFixedString_QString(it));
    }
    return 1;
}
}   // namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_ForEach_lambda_cacd573c

// @f4 0x140d43890
namespace ns_TES_ForEachBufferedCell_lambda_d5ea5ca5 {
extern "C" int TES_GetInteriorBufferSize(void* self);
extern "C" int TES_GetExteriorBufferSize(void* self);
extern "C" int TESObjectCELL_GetQueuedRefCount(void* self);

struct Cls {
    uint8_t unk00[0x60];
    void** unk60;
    void** unk68;
};

extern "C" int TES_ForEachBufferedCell_lambda_d5ea5ca5(Cls* self, int** out)
{
    uint32_t i = 0;
    if (TES_GetInteriorBufferSize(self) != 0) {
        do {
            void* p = self->unk60[i];
            if (p != nullptr) {
                int* counter = *out;
                *counter += TESObjectCELL_GetQueuedRefCount(p);
            }
            ++i;
        } while (i < static_cast<uint32_t>(TES_GetInteriorBufferSize(self)));
    }
    uint32_t j = 0;
    if (TES_GetExteriorBufferSize(self) != 0) {
        do {
            void* p = self->unk68[j];
            if (p != nullptr) {
                int* counter = *out;
                *counter += TESObjectCELL_GetQueuedRefCount(p);
            }
            ++j;
        } while (j < static_cast<uint32_t>(TES_GetExteriorBufferSize(self)));
    }
    return 1;
}
}   // namespace ns_TES_ForEachBufferedCell_lambda_d5ea5ca5

// @f4 0x140d439f0
namespace ns_ProcessLists_ForHighProcessArray_Main {
class Sink
{
public:
    virtual bool unknown000(uint32_t* value);
};

struct Source
{
    uint8_t unknown000[0x40];
    uint32_t* values;
    uint8_t unknown048[0x8];
    uint32_t count;
};

void ProcessLists_ForHighProcessArray_Main(Source* object, Sink* sink)
{
    bool keepGoing = true;
    for (uint32_t index = 0; index < object->count && keepGoing; ++index)
    {
        uint32_t value = object->values[index];
        keepGoing = sink->unknown000(&value);
    }
}
}   // namespace ns_ProcessLists_ForHighProcessArray_Main

// @f4 0x140d43af0
namespace ns_BSTSingletonSDMBase_InitSDM_NiPointer_PlayerCharacter {
struct HandleRef
{
    virtual void Reserved();
    virtual void DeleteThis();
    volatile long refCount;
};

struct Object
{
    char pad00[0x20];
    HandleRef handleRef;      // 0x20
};

struct Smart
{
    Object* ptr;
};

extern void* BSTSingletonSDMBase_pinstanceS_44;

void* BSTSingletonSDMOpStaticBuffer_Create_NiPointer_PlayerCharacter(Smart* arg);

void BSTSingletonSDMBase_InitSDM_NiPointer_PlayerCharacter(Smart* self)
{
    if (!BSTSingletonSDMBase_pinstanceS_44)
    {
        Object* obj = self->ptr;
        if (obj)
            _InterlockedIncrement(&obj->handleRef.refCount);
        Smart copy;
        copy.ptr = obj;
        BSTSingletonSDMBase_pinstanceS_44 = BSTSingletonSDMOpStaticBuffer_Create_NiPointer_PlayerCharacter(&copy);
    }
    Object* obj = self->ptr;
    if (obj)
    {
        HandleRef* ref = &obj->handleRef;
        if ((_InterlockedDecrement(&ref->refCount) & 0x3ff) == 0)
            ref->DeleteThis();
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_NiPointer_PlayerCharacter

// @f4 0x140d43b60
namespace ns_BSTSingletonSDM_InitSDM_THREAD_STAGE_INDEX {
extern unsigned char BSTSingletonSDMOpStaticBuffer_BSThreadStagesManager_QBuffer_cBuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_266;
void* BSThreadStagesManager_ctor(void*, int);

void BSTSingletonSDM_InitSDM_THREAD_STAGE_INDEX(int apArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_266 == 0)
    {
        BSTSingletonSDMBase_pinstanceS_266 = BSThreadStagesManager_ctor(BSTSingletonSDMOpStaticBuffer_BSThreadStagesManager_QBuffer_cBuffer, apArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_THREAD_STAGE_INDEX

// @f4 0x140d43b90
namespace ns_BSTSingletonSDMBase_InitSDM_THREAD_STAGE_INDEX {
extern unsigned char BSTSingletonSDMOpStaticBuffer_BSThreadStagesManager_QBuffer_cBuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_266;
void* BSThreadStagesManager_ctor(void*, int);

void BSTSingletonSDMBase_InitSDM_THREAD_STAGE_INDEX(int apArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_266 == 0)
    {
        BSTSingletonSDMBase_pinstanceS_266 = BSThreadStagesManager_ctor(BSTSingletonSDMOpStaticBuffer_BSThreadStagesManager_QBuffer_cBuffer, apArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_THREAD_STAGE_INDEX

// @f4 0x140d43bc0
namespace ns_BSTSingletonSDM_InitSDM_bool {
extern void* BSTSingletonSDMBase_pinstanceS_20;
extern unsigned char BSTSingletonSDMOpStaticBuffer_BSInputEnableManager_QBuffer_cBuffer[];

void* BSInputEnableManager_ctor(void*, uint32_t);

void BSTSingletonSDM_InitSDM_bool(uint8_t value)
{
    if (BSTSingletonSDMBase_pinstanceS_20 == 0) {
        BSTSingletonSDMBase_pinstanceS_20 = BSInputEnableManager_ctor(BSTSingletonSDMOpStaticBuffer_BSInputEnableManager_QBuffer_cBuffer, value);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_bool

// @f4 0x140d43bf0
namespace ns_BSTSingletonSDMBase_InitSDM_bool {
extern void* BSTSingletonSDMBase_pinstanceS_20;
extern unsigned char BSTSingletonSDMOpStaticBuffer_BSInputEnableManager_QBuffer_cBuffer[];

void* BSInputEnableManager_ctor(void*, uint32_t);

void BSTSingletonSDMBase_InitSDM_bool(uint8_t value)
{
    if (BSTSingletonSDMBase_pinstanceS_20 == 0) {
        BSTSingletonSDMBase_pinstanceS_20 = BSInputEnableManager_ctor(BSTSingletonSDMOpStaticBuffer_BSInputEnableManager_QBuffer_cBuffer, value);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_bool

// @f4 0x140d43c20
namespace ns_IsInArray_Main {
// Private type for IsInArray_Main (shared headers do not define it yet — Q5 debt).
struct PointerArray {
    void** items;              // 0x000
    char pad0008[8];
    unsigned int count;        // 0x010
};

// True when one of the array's entries equals the referenced candidate;
// reports the first index in found.
bool IsInArray_Main(PointerArray* self, void* const* candidate)
{
    int found = -1;

    for (unsigned int i = 0; i < self->count; ++i) {
        if (found != -1) {
            break;
        }
        if (self->items[i] == *candidate) {
            found = i;
        }
    }

    return found != -1;
}
}   // namespace ns_IsInArray_Main

// @f4 0x140d43c80
namespace ns_IsInArray_Main_2 {
struct BSTEventSinkBGSFootstepEvent;  // BSTEventSink<BGSFootstepEvent>

// BSTArray<BSTEventSink<BGSFootstepEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSFootstepEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBGSFootstepEventPtrArray& array, BSTEventSinkBGSFootstepEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSFootstepEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_Main_2

// @f4 0x140d43ce0
namespace ns_IsInArray_Main_3 {
struct BSTEventSinkMainStatus_StageEvent;  // BSTEventSink<MainStatus::StageEvent>

// BSTArray<BSTEventSink<MainStatus::StageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMainStatus_StageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<MainStatus::StageEvent>*, BSTEventSink<MainStatus::StageEvent>*>: tells whether two items are the same.
struct BSTEventSinkMainStatus_StageEventEqualFunctor {
    bool operator()(const BSTEventSinkMainStatus_StageEvent* a, const BSTEventSinkMainStatus_StageEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkMainStatus_StageEventPtrArray& array, BSTEventSinkMainStatus_StageEvent*& key, BSTEventSinkMainStatus_StageEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkMainStatus_StageEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_Main_3

// @f4 0x140d43d40
namespace ns_IsInArray_Main_4 {
struct BSTEventSinkMainStatus_StageEvent;  // BSTEventSink<MainStatus::StageEvent>

// BSTArray<BSTEventSink<MainStatus::StageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMainStatus_StageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkMainStatus_StageEventPtrArray& array, BSTEventSinkMainStatus_StageEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkMainStatus_StageEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_Main_4

// @f4 0x140d43da0
namespace ns_IsInArray_Main_5 {
struct Entry
{
    uint32_t first;
    uint32_t second;
};

struct SearchArray
{
    uint8_t unknown000[0x8];
    Entry* entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

bool IsInArray_Main_2(SearchArray* array, Entry* target)
{
    uint32_t count = array->count;
    int found = -1;
    uint32_t index = 0;
    if (count != 0)
    {
        do
        {
            if (found != -1)
                break;
            if (array->entries[index].first == target->first &&
                array->entries[index].second == target->second)
                found = (int)index;
            ++index;
        } while (index < count);
    }
    return found != -1;
}
}   // namespace ns_IsInArray_Main_5

// @f4 0x140d43e00
namespace ns_IsInArray_Main_6 {
struct Entry
{
    uint32_t first;
    uint32_t second;
};

struct SearchArray
{
    uint8_t unknown000[0x8];
    Entry* entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

bool IsInArray_Main_3(SearchArray* array, Entry* target)
{
    uint32_t count = array->count;
    int found = -1;
    uint32_t index = 0;
    if (count != 0)
    {
        do
        {
            if (found != -1)
                break;
            if (array->entries[index].first == target->first &&
                array->entries[index].second == target->second)
                found = (int)index;
            ++index;
        } while (index < count);
    }
    return found != -1;
}
}   // namespace ns_IsInArray_Main_6

// @f4 0x140d43e60
namespace ns_BSTScatterTableBase_KillTable_Main {
struct Entry {
    uint32_t key;
    uint32_t field_04;
    uint64_t value;
    void* occupied;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Visits every occupied entry with a callback, optionally releases the storage, and resets the counters.
void BSTScatterTableBase_KillTable_Main(Table* table, void (*callback)(uint32_t* key, void* value), bool releaseStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->occupied) {
                    uint32_t key = entry->key;
                    callback(&key, &entry->value);
                    entry->occupied = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (releaseStorage) {
            Entry* storage = table->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, false);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_Main

// @f4 0x140d43f20
namespace ns_BSTScatterTableBase_KillTable_Main_2 {
struct Entry {
    uint32_t key;
    uint32_t field_04;
    uint64_t value;
    void* occupied;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Visits every occupied entry with a callback, optionally releases the storage, and resets the counters.
void BSTScatterTableBase_KillTable_Main_2(Table* table, void (*callback)(uint32_t* key, void* value), bool releaseStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->occupied) {
                    uint32_t key = entry->key;
                    callback(&key, &entry->value);
                    entry->occupied = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (releaseStorage) {
            Entry* storage = table->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, false);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_Main_2

// @f4 0x140d43fe0
namespace ns_BSTGlobalEvent_Notify_DoBeforeNewOrLoadCompletedEvent {
struct Manager {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager* BSTSingletonSDMBase_pinstanceS_174;
extern Source* BSTSingletonSDMBase_pinstanceS_8;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_73[];
Manager* BSTGlobalEvent_EventSource_DoBeforeNewOrLoadCompletedEvent_ctor(void* storage, void* source);
void BSTEventSource_DoBeforeNewOrLoadCompletedEvent_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_DoBeforeNewOrLoadCompletedEvent(void* item)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_174;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_DoBeforeNewOrLoadCompletedEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_73, BSTSingletonSDMBase_pinstanceS_8->data);
        BSTSingletonSDMBase_pinstanceS_174 = manager;
    }
    BSTEventSource_DoBeforeNewOrLoadCompletedEvent_Notify(manager->items, item);
}
}   // namespace ns_BSTGlobalEvent_Notify_DoBeforeNewOrLoadCompletedEvent

// @f4 0x140d44030
namespace ns_BSTGlobalEvent_Notify_PlayerUpdateEvent {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* BSTSingletonSDMBase_pinstanceS_259;
extern Owner* BSTSingletonSDMBase_pinstanceS_8;
extern Pool BSTSingletonSDMOpStaticBuffer_cBuffer_153;
Owner* BSTGlobalEvent_EventSource_PlayerUpdateEvent_ctor(Pool* pool, Part* part);
void BSTEventSource_PlayerUpdateEvent_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_PlayerUpdateEvent(Item* item)
{
    if (!BSTSingletonSDMBase_pinstanceS_259)
        BSTSingletonSDMBase_pinstanceS_259 = BSTGlobalEvent_EventSource_PlayerUpdateEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_153, &BSTSingletonSDMBase_pinstanceS_8->part);
    BSTEventSource_PlayerUpdateEvent_Notify(&BSTSingletonSDMBase_pinstanceS_259->part, item);
}
}   // namespace ns_BSTGlobalEvent_Notify_PlayerUpdateEvent

// @f4 0x140d44080
namespace ns_BSTGlobalEvent_Notify_HUDSubtitleDisplayEvent {
struct Manager {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager* BSTSingletonSDMBase_pinstanceS_252;
extern Source* BSTSingletonSDMBase_pinstanceS_8;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_150[];
Manager* BSTGlobalEvent_EventSource_HUDSubtitleDisplayEvent_ctor(void* storage, void* source);
void BSTEventSource_HUDSubtitleDisplayEvent_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_HUDSubtitleDisplayEvent(void* item)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_252;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_HUDSubtitleDisplayEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_150, BSTSingletonSDMBase_pinstanceS_8->data);
        BSTSingletonSDMBase_pinstanceS_252 = manager;
    }
    BSTEventSource_HUDSubtitleDisplayEvent_Notify(manager->items, item);
}
}   // namespace ns_BSTGlobalEvent_Notify_HUDSubtitleDisplayEvent

// @f4 0x140d440d0
namespace ns_QuickSort_Main {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_Main(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_Main(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_Main(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_Main(list, key, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_Main(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                ArrayQuickSortRecursive_Main(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace ns_QuickSort_Main

// @f4 0x140d441c0
namespace ns_BSScrapArray_BSTPoint2_int_BSTPointDefaultOps_int_ctor {
// Object whose fields are anonymous in the game's type information.
struct UnkObject {
    void* unk00;      // +0x00
    void* unk08;      // +0x08
    uint32_t unk10;   // +0x10
    void* unk18;      // +0x18
};

extern void BSTArrayBase_ctor(void*);

UnkObject* BSScrapArray_BSTPoint2_int_BSTPointDefaultOps_int_ctor(UnkObject* obj)
{
    obj->unk00 = 0;
    obj->unk08 = 0;
    obj->unk10 = 0;
    BSTArrayBase_ctor(&obj->unk18);
    return obj;
}
}   // namespace ns_BSScrapArray_BSTPoint2_int_BSTPointDefaultOps_int_ctor

// @f4 0x140d441f0
namespace ns_BSScrapHeapQueueElem_BSPackedTask_ctor {
void memset_2(char*, uint32_t, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* BSScrapHeapQueueElem_BSPackedTask_ctor(char* arg0)
{
    *reinterpret_cast<char**>(arg0) = 0;
    memset_2((arg0 + 0x8), 0, 0x80);
    return arg0;
}
}   // namespace ns_BSScrapHeapQueueElem_BSPackedTask_ctor

// @f4 0x140d44220
namespace ns_BSTArray_ctor_Main {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_Main(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_Main

// @f4 0x140d44240
namespace ns_BSTArray_ctor_Main_2 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_Main_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_Main_2

// @f4 0x140d44260
namespace ns_BSTArray_ctor_Main_3 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_Main_3(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_Main_3

// @f4 0x140d44280
namespace ns_BSTArray_BSTEventSink_MainStatus_StageEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_MainStatus_StageEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_MainStatus_StageEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140d442a0
namespace ns_BSTArray_ctor_Main_4 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_Main_4(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_Main_4

// @f4 0x140d442c0
namespace ns_BSTArray_BSTEventSink_LooksMenuEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_LooksMenuEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_LooksMenuEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140d442e0
namespace ns_BSTArray_ctor_Main_5 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_Main_5(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_Main_5

// @f4 0x140d44300
namespace ns_BSTArray_BGSInventoryInterface_Agent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BGSInventoryInterface_Agent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BGSInventoryInterface_Agent_BSTArrayHeapAllocator_ctor

// @f4 0x140d44320
namespace ns_BSTArray_BGSImpactManagerDebugDatum_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BGSImpactManagerDebugDatum_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BGSImpactManagerDebugDatum_BSTArrayHeapAllocator_ctor

// @f4 0x140d44340
namespace ns_BSTArray_SubtitleInfo_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_SubtitleInfo_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_SubtitleInfo_BSTArrayHeapAllocator_ctor

// @f4 0x140d44360
namespace ns_BSTArray_Explosion_Manager_TransientRefData_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_Explosion_Manager_TransientRefData_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_Explosion_Manager_TransientRefData_BSTArrayHeapAllocator_ctor

// @f4 0x140d44380
namespace ns_BSTArray_ctor_Main_6 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_Main_6(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_Main_6

// @f4 0x140d443a0
namespace ns_BSTArray_BSTPoint2_int_BSTPointDefaultOps_int_BSScrapArrayAllocator_ctor {
// Object whose fields are anonymous in the game's type information.
struct UnkObject {
    void* unk00;      // +0x00
    void* unk08;      // +0x08
    uint32_t unk10;   // +0x10
    void* unk18;      // +0x18
};

extern void BSTArrayBase_ctor(void*);

UnkObject* BSTArray_BSTPoint2_int_BSTPointDefaultOps_int_BSScrapArrayAllocator_ctor(UnkObject* obj)
{
    obj->unk00 = 0;
    obj->unk08 = 0;
    obj->unk10 = 0;
    BSTArrayBase_ctor(&obj->unk18);
    return obj;
}
}   // namespace ns_BSTArray_BSTPoint2_int_BSTPointDefaultOps_int_BSScrapArrayAllocator_ctor

// @f4 0x140d443d0
namespace ns_BSTArray_BGSSceneFillerData_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BGSSceneFillerData_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BGSSceneFillerData_BSTArrayHeapAllocator_ctor

// @f4 0x140d443f0
namespace ns_BSTArray_HelpMessageManager_Data_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_HelpMessageManager_Data_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_HelpMessageManager_Data_BSTArrayHeapAllocator_ctor

// @f4 0x140d445c0
namespace ns_BSTEventSource_InventoryInterface_CountChangedEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140D445C0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140D445C0();
};

// Starts unlocked with empty lists.
LockedLists140D445C0::LockedLists140D445C0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_InventoryInterface_CountChangedEvent_ctor

// @f4 0x140d44630
namespace ns_BSTEventSource_ActorEquipManagerEvent_Event_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140D44630 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140D44630();
};

// Starts unlocked with empty lists.
LockedLists140D44630::LockedLists140D44630() : flag(false)
{
}
}   // namespace ns_BSTEventSource_ActorEquipManagerEvent_Event_ctor

// @f4 0x140d446a0
namespace ns_BSTEventSource_InventoryInterface_FavoriteChangedEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140D446A0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140D446A0();
};

// Starts unlocked with empty lists.
LockedLists140D446A0::LockedLists140D446A0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_InventoryInterface_FavoriteChangedEvent_ctor

// @f4 0x140d44710
namespace ns_BSTEventSource_MainStatus_StageEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140D44710 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140D44710();
};

// Starts unlocked with empty lists.
LockedLists140D44710::LockedLists140D44710() : flag(false)
{
}
}   // namespace ns_BSTEventSource_MainStatus_StageEvent_ctor

// @f4 0x140d44780
namespace ns_BSTEventSource_TESDataHandlerPostBuildFileListEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140D44780 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140D44780();
};

// Starts unlocked with empty lists.
LockedLists140D44780::LockedLists140D44780() : flag(false)
{
}
}   // namespace ns_BSTEventSource_TESDataHandlerPostBuildFileListEvent_ctor

// @f4 0x140d447f0
namespace ns_BSTEventSource_LooksMenuEvent_ctor {
// BSTEventSource_LooksMenuEvent_ctor: a constructor: a free spin lock, three empty arrays and a cleared flag; returns the object.
// src: reasoned (name unknown; BSTArray and BSSpinLock from the shared headers)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

// One BSTArray: its heap block, then its count.
struct Array {
    Array()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~Array();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The engine's spin lock as this code sees it: both fields are written one at a time.
struct Lock {
    union {
        struct {
            volatile uint32_t owningThread;  // 00
            volatile uint32_t lockCount;     // 04
        };
        volatile uint64_t state;  // 00, both fields at once
    };
};

struct Object {
    Object* BSTEventSource_LooksMenuEvent_ctor();

    Lock  lock;    // 00
    Array first;   // 08
    Array second;  // 20
    Array third;   // 38
    bool            flag;    // 50
};

Object* Object::BSTEventSource_LooksMenuEvent_ctor()
{
    lock.owningThread = 0;
    lock.lockCount = 0;
    lock.state;  // read back once
    first.Array::Array();
    second.Array::Array();
    third.Array::Array();
    flag = false;
    return this;
}
}   // namespace ns_BSTEventSource_LooksMenuEvent_ctor

// @f4 0x140d44910
namespace ns_BSTObjectArena_ctor_Main {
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

void* BSTObjectArena_ctor_Main(void* apArg1)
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
}   // namespace ns_BSTObjectArena_ctor_Main

// @f4 0x140d44950
namespace ns_BSTObjectArena_ctor_Main_2 {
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

void* BSTObjectArena_ctor_Main_2(void* apArg1)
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
}   // namespace ns_BSTObjectArena_ctor_Main_2

// @f4 0x140d44990
namespace ns_BSTOptional_HUDSubtitleDisplayData_ctor_HUDSubtitleDisplayData {
extern "C" void BSFixedStringCS_ctor_BSFixedString(void* self, void* other);

struct BSTOptional_HUDNotificationDisplayData_ctor_HUDNotificationDisplayData_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

extern "C" BSTOptional_HUDNotificationDisplayData_ctor_HUDNotificationDisplayData_Struct* BSTOptional_HUDSubtitleDisplayData_ctor_HUDSubtitleDisplayData(BSTOptional_HUDNotificationDisplayData_ctor_HUDNotificationDisplayData_Struct* self, BSTOptional_HUDNotificationDisplayData_ctor_HUDNotificationDisplayData_Struct* other)
{
    self->unk10 = 0;
    BSFixedStringCS_ctor_BSFixedString(self, other);
    BSFixedStringCS_ctor_BSFixedString(&self->unk08, &other->unk08);
    self->unk10 = 1;
    return self;
}
}   // namespace ns_BSTOptional_HUDSubtitleDisplayData_ctor_HUDSubtitleDisplayData

// @f4 0x140d44f20
namespace ns_BSTValueEvent_HUDSubtitleDisplayData_ctor {
extern "C" void BSFixedStringCS_ctor_BSFixedString(void* self, void* other);

struct BSTOptional_HUDNotificationDisplayData_ctor_HUDNotificationDisplayData_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

extern "C" BSTOptional_HUDNotificationDisplayData_ctor_HUDNotificationDisplayData_Struct* BSTValueEvent_HUDSubtitleDisplayData_ctor(BSTOptional_HUDNotificationDisplayData_ctor_HUDNotificationDisplayData_Struct* self, BSTOptional_HUDNotificationDisplayData_ctor_HUDNotificationDisplayData_Struct* other)
{
    self->unk10 = 0;
    BSFixedStringCS_ctor_BSFixedString(self, other);
    BSFixedStringCS_ctor_BSFixedString(&self->unk08, &other->unk08);
    self->unk10 = 1;
    return self;
}
}   // namespace ns_BSTValueEvent_HUDSubtitleDisplayData_ctor

// @f4 0x140d44f70
namespace ns_BSTValueEventSource_HUDSubtitleDisplayEvent_ctor {
extern "C" void* BSTValueEventSource_HUDSubtitleDisplayEvent_vftable[];
extern "C" uint8_t* BSTSingletonSDMBase_pinstanceS_251;
extern "C" uint8_t* BSTSingletonSDMBase_pinstanceS_8;
extern "C" uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_149[];
extern "C" uint8_t* BSTGlobalEvent_EventSource_ctor_HUDSubtitleText(void* guard, uint8_t* arg);
extern "C" void BSTEventSource_BSTValueRequestEvent_HUDSubtitleDisplayEvent_RegisterSink(void* mgrPlus10, void* self);
extern "C" void BSTValueEventSource_HUDSubtitleDisplayEvent_BroadcastEvent(void* self);

struct LockFields {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    LockFields() : owningThread(0), lockCount(0) {}
};

struct PadBase {
    uint8_t pad00[0x10];
    uint8_t flag;
    PadBase() { flag = 0; }
};

struct EventSink {
    void* vtbl;
    EventSink() { vtbl = BSTValueEventSource_HUDSubtitleDisplayEvent_vftable; }
};

struct EventSource : EventSink, PadBase {
    uint8_t pad_mid[0x7];
    LockFields lock;
    EventSource();
};

// Constructs the 7_BSTValueEventSource_VHUDSubtitleDisplayEvent_6 value event source and registers it with its manager.
// src: reasoned name
EventSource::EventSource()
{
    if (!BSTSingletonSDMBase_pinstanceS_251) {
        BSTSingletonSDMBase_pinstanceS_251 = BSTGlobalEvent_EventSource_ctor_HUDSubtitleText(BSTSingletonSDMOpStaticBuffer_cBuffer_149, BSTSingletonSDMBase_pinstanceS_8 + 0x10);
    }
    BSTEventSource_BSTValueRequestEvent_HUDSubtitleDisplayEvent_RegisterSink(BSTSingletonSDMBase_pinstanceS_251 + 0x10, this);
    BSTValueEventSource_HUDSubtitleDisplayEvent_BroadcastEvent(this);
}
}   // namespace ns_BSTValueEventSource_HUDSubtitleDisplayEvent_ctor

// @f4 0x140d45040
namespace ns_SettingT_INISettingCollection_ctor_char_u_char {
void SettingT_INISettingCollection_InitCollection();
extern __declspec(thread) uint32_t etMemContextS_2;
extern char SettingT_INISettingCollection_vftable[];
extern char* SettingT_INISettingCollection_pCollection;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* SettingT_INISettingCollection_ctor_char_u_char(char* arg0, char* arg1, uint8_t arg2)
{
    *reinterpret_cast<char**>((arg0 + 0x10)) = arg1;
    *reinterpret_cast<uint32_t*>((arg0 + 0x8)) = 0;
    *reinterpret_cast<uint8_t*>((arg0 + 0x8)) = arg2;
    *reinterpret_cast<char**>(arg0) = SettingT_INISettingCollection_vftable;
    uint32_t value1 = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    char* value3 = SettingT_INISettingCollection_pCollection;
    char* value4 = *reinterpret_cast<char**>(value3);
    (*reinterpret_cast<void (***)(char*, char*)>(value3))[1](value3, arg0);
    etMemContextS_2 = value1;
    return arg0;
}
}   // namespace ns_SettingT_INISettingCollection_ctor_char_u_char

// @f4 0x140d450c0
namespace ns_SettingT_RegSettingCollection_ctor {
extern "C" {
    extern void* SettingT_RegSettingCollection_vftable[];
    extern __declspec(thread) uint32_t etMemContextS_2;
    extern void __fastcall SettingT_RegSettingCollection_InitCollection();
}

struct _140d450c0_Coll {
    virtual void v0() = 0;
    virtual void __fastcall Register(void* setting) = 0;
};

extern "C" _140d450c0_Coll* SettingT_RegSettingCollection_pCollection;

struct _140d450c0_Setting {
    void* vtbl;
    void* name;
    void* defVal;

    // src: reasoned name
    _140d450c0_Setting(void* a2, void* a3);
};

_140d450c0_Setting::_140d450c0_Setting(void* a2, void* a3)
    : defVal(a2), name(a3), vtbl(SettingT_RegSettingCollection_vftable)
{
    uint32_t saved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_RegSettingCollection_InitCollection();
    SettingT_RegSettingCollection_pCollection->Register(this);
    etMemContextS_2 = saved;
}
}   // namespace ns_SettingT_RegSettingCollection_ctor

// @f4 0x140d45140
namespace ns_ActorEquipManager_ctor {
extern "C" {
    void BSTArrayBase_ctor(void*);
    void BSTArrayHeapAllocator_ctor(void*);
    extern void* BSTSingletonSDMBase_pinstanceS_71;
}

struct BSTArrayItem {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    BSTArrayItem() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
};

struct EventLock : BSSpinLock {
    EventLock() {
        owningThread = 0;
        lockCount = 0;
    }
};

namespace ActorEquipManagerEvent { class Event {}; }

template <class Event>
class BSTEventSource {
public:
    EventLock lock;
    BSTArrayItem sinks;
    BSTArrayItem pendingRegisters;
    BSTArrayItem pendingUnregisters;
    bool notifying;

    BSTEventSource() : lock(), sinks(), pendingRegisters(), pendingUnregisters(), notifying(false) {}
};

struct BSTSingletonSDMOpStaticBuffer {};

template <class T, class Alloc = BSTSingletonSDMOpStaticBuffer>
struct BSTSingletonSDM {
    char pad;
    BSTSingletonSDM() {
        BSTSingletonSDMBase_pinstanceS_71 = static_cast<T*>(this);
    }
};

// src: PC_PDB_2019 0x140d45140
class ActorEquipManager :
    public BSTSingletonSDM<ActorEquipManager, BSTSingletonSDMOpStaticBuffer>,
    public BSTEventSource<ActorEquipManagerEvent::Event>
{
public:
    ActorEquipManager();
};

ActorEquipManager::ActorEquipManager() {}
}   // namespace ns_ActorEquipManager_ctor

// @f4 0x140d45280
namespace ns_BGSInventoryInterface_ctor {
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_49;

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// An array holds its heap allocator first, then its element-count base.  src: PDB 1.10.155
struct EventArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    EventArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
};

// The lock of one event source starts out clear.  src: PDB 1.10.155
struct EventLock {
    BSSpinLock lock;

    EventLock()
    {
        lock.owningThread = 0;
        lock.lockCount = 0;
        (void)lock;
    }
};

// One event source: a clear lock, three listener arrays and a notification flag.  src: PDB 1.10.155
struct EventSource : EventLock {
    EventArray sinks;
    EventArray pendingRegisters;
    EventArray pendingUnregisters;
    uint8_t notifying;

    EventSource() { notifying = 0; }
};

// The singleton base publishes the instance pointer.  src: PDB 1.10.155
struct SingletonBase {
    uint64_t reserved;

    SingletonBase() { BSTSingletonSDMBase_pinstanceS_49 = (unsigned __int64)this; }
};

// BGSInventoryInterface  // src: PC_PDB_2019 0x140d45280
struct BGSInventoryInterface : SingletonBase {
    EventSource countChanged;      // src: PDB 1.10.155
    EventSource favoriteChanged;   // src: PDB 1.10.155
    EventArray agentArray;         // src: PDB 1.10.155

    BGSInventoryInterface(); // src: PC_PDB_2019 0x140d45280
};

BGSInventoryInterface::BGSInventoryInterface() {} // src: PC_PDB_2019 0x140d45280
}   // namespace ns_BGSInventoryInterface_ctor

// @f4 0x140d45360
namespace ns_BGSRangeFormationsSingleton_ctor {
// src: PC_PDB_2019 0x140d45360
// BGSRangeFormationsSingleton::BGSRangeFormationsSingleton (Game/Misc/Main.cpp): registers the singleton, then
// constructs the maps lock and the two empty handle -> follower/leader info maps.

// src: PC_PDB_2019 (BSReadWriteLock, reduced)
class BSReadWriteLock
{
public:
    BSReadWriteLock();

    unsigned int uiWriterThread;   // 00
    volatile unsigned int uiLock;  // 04
};

class Actor;
struct RangeFollowerInfo;
struct RangeLeaderInfo;

// src: PC_PDB_2019 (BSPointerHandle<Actor>, reduced)
class ActorHandle
{
public:
    unsigned int uiHandle;
};

extern const unsigned int BSTScatterTableKernel_deadbeef_235;   // 0xdeadbeef: end-of-chain sentinel of the follower map type
extern const unsigned int BSTScatterTableKernel_deadbeef_236;   // 0xdeadbeef: end-of-chain sentinel of the leader map type

// the per-type sentinel of a BSTScatterTable instantiation
template <class V>
struct ScatterTableSentinel;

template <>
struct ScatterTableSentinel<RangeFollowerInfo*>
{
    static const void* Get() { return &BSTScatterTableKernel_deadbeef_235; }
};

template <>
struct ScatterTableSentinel<RangeLeaderInfo*>
{
    static const void* Get() { return &BSTScatterTableKernel_deadbeef_236; }
};

// src: PC_PDB_2019 (BSTHashMap<K, V, BSTDefaultScatterTable>, reduced to its empty construction)
template <class K, class V>
class BSTHashMap
{
public:
    BSTHashMap() : uiCapacity(0), uiFree(0), uiLastFree(0), pSentinel(ScatterTableSentinel<V>::Get()), pEntries(0) {}

    char pad00[0x0c];
    unsigned int uiCapacity;   // 0c
    unsigned int uiFree;       // 10
    unsigned int uiLastFree;   // 14
    const void* pSentinel;     // 18
    char pad20[0x28 - 0x20];
    void* pEntries;            // 28
};

class BGSRangeFormationsSingleton;
extern BGSRangeFormationsSingleton* BSTSingletonSDMBase_pinstanceS_5;   // BSTSingletonSDM<BGSRangeFormationsSingleton>::pinstanceS

// src: PC_PDB_2019 (BSTSingletonSDM<T, BSTSingletonSDMOpStaticBuffer>, reduced)
template <class T>
class BSTSingletonSDM
{
public:
    BSTSingletonSDM() { BSTSingletonSDMBase_pinstanceS_5 = static_cast<T*>(this); }

    char bInitialized;   // 00
};

class BGSRangeFormationsSingleton : public BSTSingletonSDM<BGSRangeFormationsSingleton>
{
public:
    BGSRangeFormationsSingleton();

    BSReadWriteLock MapsLock;                                // 04
    BSTHashMap<ActorHandle, RangeFollowerInfo*> FollowerInfoMap;   // 10
    BSTHashMap<ActorHandle, RangeLeaderInfo*> LeaderInfoMap;       // 40
};

BGSRangeFormationsSingleton::BGSRangeFormationsSingleton()
{
}
}   // namespace ns_BGSRangeFormationsSingleton_ctor

// @f4 0x140d453c0
namespace ns_BGSSceneFillerSingleton_ctor {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes the one object of a class reachable through a global.  src: modding community (Buffout 4 PDB, name); layout src:
// reasoned
template <class T, T** Instance>
struct BSTSingletonSDM {
    BSTSingletonSDM() { *Instance = static_cast<T*>(this); }
};


class BGSSceneFillerSingleton;
// The one BGSSceneFillerSingleton.  src: reasoned (.data)
extern BGSSceneFillerSingleton* BSTSingletonSDMBase_pinstanceS_93;

// Keeps the actors chosen to fill scenes.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BGSSceneFillerSingleton : public BSTSingletonSDM<BGSSceneFillerSingleton, &BSTSingletonSDMBase_pinstanceS_93> {
public:
    BGSSceneFillerSingleton();

    uint64_t unknown00;
    BSTArray fillers;
};

// src: modding community (Buffout 4 PDB)
BGSSceneFillerSingleton::BGSSceneFillerSingleton()
{
}
}   // namespace ns_BGSSceneFillerSingleton_ctor

// @f4 0x140d45420
namespace ns_BSAudioInit_ctor {
void BSFixedString_ctor_void(char*);
extern char BSAudioCallbacks_DoNothingPostProcessFunc[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* BSAudioInit_ctor(char* arg0)
{
    *reinterpret_cast<char**>((arg0 + 0x10)) = BSAudioCallbacks_DoNothingPostProcessFunc;
    *reinterpret_cast<char**>(arg0) = 0;
    *reinterpret_cast<char**>((arg0 + 0x8)) = 0;
    BSFixedString_ctor_void((arg0 + 0x18));
    BSFixedString_ctor_void((arg0 + 0x20));
    *reinterpret_cast<char**>((arg0 + 0x28)) = 0;
    *reinterpret_cast<char**>((arg0 + 0x30)) = 0;
    *reinterpret_cast<char**>((arg0 + 0x38)) = 0;
    *reinterpret_cast<uint32_t*>((arg0 + 0x40)) = 0xFFFFFFFF;
    *reinterpret_cast<uint32_t*>((arg0 + 0x44)) = 0x3F800000;
    *reinterpret_cast<uint16_t*>((arg0 + 0x48)) = static_cast<uint16_t>(0);
    *reinterpret_cast<uint8_t*>((arg0 + 0x4A)) = static_cast<uint8_t>(0);
    return arg0;
}
}   // namespace ns_BSAudioInit_ctor

// @f4 0x140d45490
namespace ns_BSGFxEventBuffer_ctor {
namespace Scaleform { namespace GFx {

// Event classes used by BSGFxEventBuffer. The layouts follow the original
// headers: a leading event-type word, a one-byte flag or character code, and
// then the per-event payload.

class KeyEvent
{
public:
    int Type;                 // +0x00
    bool IsEnabled;           // +0x04
    int KeyCode;              // +0x08
    unsigned char AsciiCode;  // +0x0c
    int KeyModifiers;         // +0x10
    unsigned char IsRepeat;   // +0x14

    void Clear()
    {
        IsEnabled = false;
        Type = 0;
        KeyCode = 0;
        AsciiCode = 0;
        KeyModifiers = 0;
        IsRepeat = 0;
    }
};

class CharEvent
{
public:
    int Type;                 // +0x00
    unsigned char AsciiCode;  // +0x04
    int KeyCode;              // +0x08
    unsigned char IsRepeat;   // +0x0c

    void Clear()
    {
        AsciiCode = 0;
        Type = 29;
        KeyCode = 0;
        IsRepeat = 0;
    }
};

class MouseEvent
{
public:
    int Type;                 // +0x00
    unsigned char Button;     // +0x04
    float X;                  // +0x08
    float Y;                  // +0x0c
    float Z;                  // +0x10
    int WheelDelta;           // +0x14
    int ButtonState;          // +0x18

    void Clear()
    {
        Button = 0;
        Type = 0;
        WheelDelta = 0;
        Z = 0.0f;
        X = 0.0f;
        Y = 0.0f;
        ButtonState = 0;
    }
};

class GamePadAnalogEvent
{
public:
    int Type;                 // +0x00
    unsigned char PadIndex;   // +0x04
    int PadKeyCode;           // +0x08
    unsigned char IsRepeat;   // +0x0c
    float X;                  // +0x10
    float Y;                  // +0x14

    void Clear()
    {
        PadIndex = 0;
        Type = 18;
        PadKeyCode = 0;
        IsRepeat = 0;
        X = 0.0f;
        Y = 0.0f;
    }
};

}}

class BSGFxEventBuffer
{
public:
    int unk00;                                   // +0x000
    unsigned int uiTopKeyEventIndex;             // +0x004
    unsigned int uiTopCharEventIndex;            // +0x008
    unsigned int uiTopMouseEventIndex;           // +0x00c
    unsigned int uiTopGamePadAnalogEventIndex;   // +0x010
    Scaleform::GFx::KeyEvent KeyEventsA[32];     // +0x014
    Scaleform::GFx::CharEvent CharEventsA[32];   // +0x314
    Scaleform::GFx::MouseEvent MouseEventsA[16]; // +0x514
    Scaleform::GFx::GamePadAnalogEvent GamePadAnalogEventsA[4]; // +0x6d4

    BSGFxEventBuffer();
};

extern BSGFxEventBuffer* BSTSingletonSDMBase_pinstanceS_284;

// src: PC_PDB_2019 0x140d45490
BSGFxEventBuffer::BSGFxEventBuffer()
{
    BSTSingletonSDMBase_pinstanceS_284 = this;
    int nChar = 32;
    uiTopKeyEventIndex = 0;
    uiTopCharEventIndex = 0;
    uiTopMouseEventIndex = 0;
    uiTopGamePadAnalogEventIndex = 0;

    int i = 0;
    int nKey = nChar;
    while (--nChar >= 0)
    {
        KeyEventsA[i].Clear();
        ++i;
    }

    i = 0;
    while (--nKey >= 0)
    {
        CharEventsA[i].Clear();
        ++i;
    }

    i = 0;
    int nMouse = 16;
    while (--nMouse >= 0)
    {
        MouseEventsA[i].Clear();
        ++i;
    }

    GamePadAnalogEventsA[0].PadIndex = 0;
    GamePadAnalogEventsA[0].Type = 18;
    GamePadAnalogEventsA[0].PadKeyCode = 0;
    GamePadAnalogEventsA[0].IsRepeat = 0;
    GamePadAnalogEventsA[0].X = 0.0f;
    GamePadAnalogEventsA[0].Y = 0.0f;
    GamePadAnalogEventsA[1].PadIndex = 0;
    GamePadAnalogEventsA[1].Type = 18;
    GamePadAnalogEventsA[1].PadKeyCode = 0;
    GamePadAnalogEventsA[1].IsRepeat = 0;
    GamePadAnalogEventsA[1].X = 0.0f;
    GamePadAnalogEventsA[1].Y = 0.0f;
    BSGFxEventBuffer* self = this;
    self->GamePadAnalogEventsA[2].PadIndex = 0;
    GamePadAnalogEventsA[2].Type = 18;
    GamePadAnalogEventsA[2].PadKeyCode = 0;
    GamePadAnalogEventsA[2].IsRepeat = 0;
    GamePadAnalogEventsA[2].X = 0.0f;
    GamePadAnalogEventsA[2].Y = 0.0f;
    self->GamePadAnalogEventsA[3].PadIndex = 0;
    GamePadAnalogEventsA[3].Type = 18;
    GamePadAnalogEventsA[3].PadKeyCode = 0;
    GamePadAnalogEventsA[3].IsRepeat = 0;
    GamePadAnalogEventsA[3].X = 0.0f;
    GamePadAnalogEventsA[3].Y = 0.0f;
}
}   // namespace ns_BSGFxEventBuffer_ctor

// @f4 0x140d455d0
namespace ns_BSPackedTask_ctor {
void memset_2(char*, uint32_t, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSPackedTask_ctor(char* arg0)
{
    memset_2(arg0, 0, 0x80);
    return arg0;
}
}   // namespace ns_BSPackedTask_ctor

// @f4 0x140d456a0
namespace ns_FindStartingWorld_ctor {
void BSFixedString_ctor_char(void*, void*);

void* FindStartingWorld_ctor(void* apArg1, void* apArg2, void* apArg3)
{
    *reinterpret_cast<void**>(apArg1) = apArg2;
    void* temp = apArg1;
    apArg1 = reinterpret_cast<uint8_t*>(apArg1) + 8;
    apArg2 = apArg3;
    BSFixedString_ctor_char(apArg1, apArg2);
    return temp;
}
}   // namespace ns_FindStartingWorld_ctor

// @f4 0x140d45700
namespace ns_HUDSubtitleDisplayEvent_ctor {
extern "C" void BSFixedStringCS_ctor_BSFixedString(void* self, void* other);

struct BSTOptional_HUDNotificationDisplayData_ctor_HUDNotificationDisplayData_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

extern "C" BSTOptional_HUDNotificationDisplayData_ctor_HUDNotificationDisplayData_Struct* HUDSubtitleDisplayEvent_ctor(BSTOptional_HUDNotificationDisplayData_ctor_HUDNotificationDisplayData_Struct* self, BSTOptional_HUDNotificationDisplayData_ctor_HUDNotificationDisplayData_Struct* other)
{
    self->unk10 = 0;
    BSFixedStringCS_ctor_BSFixedString(self, other);
    BSFixedStringCS_ctor_BSFixedString(&self->unk08, &other->unk08);
    self->unk10 = 1;
    return self;
}
}   // namespace ns_HUDSubtitleDisplayEvent_ctor

// @f4 0x140d45750
namespace ns_HelpMessageManager_ctor {
// addr: 0x140d45750
// src: reasoned; PC_PDB_2019 0x140d45750 (HelpMessageManager constructor)

extern "C" void BSTArrayBase_ctor(void*);
extern "C" void BSTArrayHeapAllocator_ctor(void*);
extern class Mid* BSTSingletonSDMBase_pinstanceS_78;
extern void* HelpMessageManager_vftable[];
extern void* HelpMessageManager_vftable_2[];

struct BSTArray_140d45750 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    BSTArray_140d45750() throw() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
};

struct SpinLock {
    BSSpinLock lock;
    SpinLock() throw() { lock.owningThread = 0; lock.lockCount = 0; (void)lock; }
};

template <class T>
struct Singleton {
    void* pad18;
    Singleton() throw() {
        BSTSingletonSDMBase_pinstanceS_78 = static_cast<T*>(this);
    }
};

struct Receiver {
    void* vtable;
    int field08;
    int pad0c;
    void* sinkVtable;
};

class Mid : public Receiver, public Singleton<Mid> {
public:
    Mid() throw() {
        field08 = -1;
        vtable = HelpMessageManager_vftable;
        sinkVtable = HelpMessageManager_vftable_2;
    }
};

class HMM : public Mid {
public:
    HMM() throw();

    BSTArray_140d45750 messages;  // +0x20
    int currentIndex;             // +0x38
    int currentGroup;             // +0x3c
    SpinLock arrayLock; // +0x40
    bool queueRefresh;            // +0x48
};

HMM::HMM() throw() : currentIndex(-1), currentGroup(0) {
    queueRefresh = false;
}
}   // namespace ns_HelpMessageManager_ctor

// @f4 0x140d45800
namespace ns_BGSImpactManager_ImpactDebugDataManager_ctor {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSReadWriteLock {
    BSReadWriteLock() : writerThread(0), lockCount(0) {}

    volatile uint32_t writerThread;
    volatile uint32_t lockCount;
};

namespace BGSImpactManager {
// Keeps impact data for debugging.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class ImpactDebugDataManager {
public:
    ImpactDebugDataManager();

    BSTArray impacts;
    BSReadWriteLock lock;
    uint32_t count;
    uint32_t nextID;
    bool enabled;
    bool paused;
};

// src: modding community (Buffout 4 PDB)
ImpactDebugDataManager::ImpactDebugDataManager() : count(0), nextID(1), enabled(false), paused(false)
{
}
}
}   // namespace ns_BGSImpactManager_ImpactDebugDataManager_ctor

// @f4 0x140d45840
namespace ns_InitGameDataThread_ctor {
extern "C" void BSThread_ctor(void* self);
extern "C" void* InitGameDataThread_vftable;
extern "C" __declspec(dllimport) void* __stdcall CreateEventA(void* attr, int manualReset, int initialState, const char* name);

struct InitGameDataThread {
    void* vtable;
    uint64_t unk08[9];
    void* event;
};

extern "C" InitGameDataThread* InitGameDataThread_ctor(InitGameDataThread* self)
{
    BSThread_ctor(self);
    self->vtable = &InitGameDataThread_vftable;
    self->event = CreateEventA(nullptr, 1, 0, nullptr);
    return self;
}
}   // namespace ns_InitGameDataThread_ctor

// @f4 0x140d45920
namespace ns_LooksMenuEventHelper_ctor {
extern "C" {
    void BSTArrayBase_ctor(void*);
    void BSTArrayHeapAllocator_ctor(void*);
    extern void* BSTSingletonSDMBase_pinstanceS_255;
}

struct BSTArrayItem {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    BSTArrayItem() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
};

struct EventLock : BSSpinLock {
    EventLock() {
        owningThread = 0;
        lockCount = 0;
    }
};

class LooksMenuEvent {};

template <class Event>
class BSTEventSource {
public:
    EventLock lock;
    BSTArrayItem sinks;
    BSTArrayItem pendingRegisters;
    BSTArrayItem pendingUnregisters;
    bool notifying;

    BSTEventSource() : lock(), sinks(), pendingRegisters(), pendingUnregisters(), notifying(false) {}
};

struct BSTSingletonSDMOpStaticBuffer {};

template <class T, class Alloc = BSTSingletonSDMOpStaticBuffer>
struct BSTSingletonSDM {
    char pad;
    BSTSingletonSDM() {
        BSTSingletonSDMBase_pinstanceS_255 = static_cast<T*>(this);
    }
};

// src: PC_PDB_2019 0x140d45920
class LooksMenuEventHelper :
    public BSTSingletonSDM<LooksMenuEventHelper, BSTSingletonSDMOpStaticBuffer>,
    public BSTEventSource<LooksMenuEvent>
{
public:
    LooksMenuEventHelper();
};

LooksMenuEventHelper::LooksMenuEventHelper() {}
}   // namespace ns_LooksMenuEventHelper_ctor

// @f4 0x140d459e0
namespace ns_Explosion_Manager_ctor {
void BSTArrayHeapAllocator_ctor(void* allocator);
void BSTArrayBase_ctor(void* base);

struct HandleLock {
    HandleLock() : owner(0), count(0) {}

    volatile uint32_t owner;
    volatile uint32_t count;
};

struct HandleManager;
extern HandleManager* BSTSingletonSDMBase_pinstanceS_262;

struct HandleArray {
    HandleArray() {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(&size);
    }

    void* data;
    uint32_t capacity;
    uint32_t unk0c;
    uint32_t size;
    uint32_t unk14;
};

struct HandleManager;
struct HandleManagerSingleton {
    HandleManagerSingleton();

    uint32_t unk00;
};

struct HandleManager : HandleManagerSingleton {
    HandleManager();

    HandleLock lock;
    HandleArray active;
    HandleArray freed;
};

inline HandleManagerSingleton::HandleManagerSingleton() {
    BSTSingletonSDMBase_pinstanceS_262 = static_cast<HandleManager*>(this);
}

HandleManager::HandleManager() {
}
}   // namespace ns_Explosion_Manager_ctor

// @f4 0x140d45a40
namespace ns_Hazard_Manager_ctor {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes the one object of a class reachable through a global.  src: modding community (Buffout 4 PDB, name); layout src:
// reasoned
template <class T, T** Instance>
struct BSTSingletonSDM {
    BSTSingletonSDM() { *Instance = static_cast<T*>(this); }
};

namespace Hazard {

class Manager;
// The one Manager.  src: reasoned (.data)
extern Manager* BSTSingletonSDMBase_pinstanceS_264;

// Keeps the hazards in the world.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class Manager : public BSTSingletonSDM<Manager, &BSTSingletonSDMBase_pinstanceS_264> {
public:
    Manager();

    uint64_t unknown00;
    BSTArray hazards;
};

// src: modding community (Buffout 4 PDB)
Manager::Manager()
{
}
}
}   // namespace ns_Hazard_Manager_ctor

// @f4 0x140d45af0
namespace ns_MovementControllerSetDescriptions_ctor {
void LoadedSetForHighActorDescription_ctor(char*);
void LoadedSetForHighActorWithFlightDescription_ctor(char*);
void LoadedSetForLowActorDescription_ctor(char*);
void LoadedSetForLowActorWithFlightDescription_ctor(char*);
void ActiveSetForMotionDrivenActorDescription_ctor(char*);
void ActiveSetForMotionDrivenFlightActorDescription_ctor(char*);
void ActiveSetForGraphDrivenAnimationDrivenTargetPosAndVelTweenerActorDescription_ctor(char*);
void ActiveSetForGraphDrivenAnimationDrivenUpdateToFaceTargetDescription_ctor(char*);
void ActiveSetForGraphDrivenAnimationDrivenFixedDeltaTweenerActorDescription_ctor(char*);
void ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription_ctor(char*);
void ActiveSetForNodeFollowingActorDescription_ctor(char*);
void ActiveSetForDirectControlActorDescription_ctor(char*);
void ActiveSetForPlannerDirectControlActorDescription_ctor(char*);
void ActiveSetForMotionDrivenControlsActorDescription_ctor(char*);
void ActiveSetForMotionDrivenControlsWithTweenerActorDescription_ctor(char*);
void ActiveSetForAnimationDrivenAllowPlannerRotationActorDescription_ctor(char*);
void ActiveSetForGraphDrivenAnimationDrivenAllowPlannerRotationActorDescription_ctor(char*);
void ActiveSetForAnimationDrivenAllowControlsRotationActorDescription_ctor(char*);
void ActiveSetForGraphDrivenAnimationDrivenAllowControlsRotationActorDescription_ctor(char*);
void ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription_ctor(char*);
void ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription_ctor(char*);
void ActiveSetForMotionDrivenLandLowActorDescription_ctor(char*);
void ActiveSetForMotionDrivenFlightLowActorDescription_ctor(char*);
void ActiveSetForStaticPathDescription_ctor(char*);
extern char* BSTSingletonSDMBase_pinstanceS_290;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* MovementControllerSetDescriptions_ctor(char* arg0)
{
    BSTSingletonSDMBase_pinstanceS_290 = arg0;
    LoadedSetForHighActorDescription_ctor((arg0 + 0x8));
    LoadedSetForHighActorWithFlightDescription_ctor((arg0 + 0x168));
    LoadedSetForLowActorDescription_ctor((arg0 + 0x2C8));
    LoadedSetForLowActorWithFlightDescription_ctor((arg0 + 0x428));
    ActiveSetForMotionDrivenActorDescription_ctor((arg0 + 0x588));
    ActiveSetForMotionDrivenFlightActorDescription_ctor((arg0 + 0xBD0));
    ActiveSetForGraphDrivenAnimationDrivenTargetPosAndVelTweenerActorDescription_ctor((arg0 + 0x11F0));
    ActiveSetForGraphDrivenAnimationDrivenUpdateToFaceTargetDescription_ctor((arg0 + 0x1830));
    ActiveSetForGraphDrivenAnimationDrivenFixedDeltaTweenerActorDescription_ctor((arg0 + 0x1E70));
    ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription_ctor((arg0 + 0x24A8));
    ActiveSetForNodeFollowingActorDescription_ctor((arg0 + 0x2AD0));
    ActiveSetForDirectControlActorDescription_ctor((arg0 + 0x30F0));
    ActiveSetForPlannerDirectControlActorDescription_ctor((arg0 + 0x3710));
    ActiveSetForMotionDrivenControlsActorDescription_ctor((arg0 + 0x3D40));
    ActiveSetForMotionDrivenControlsWithTweenerActorDescription_ctor((arg0 + 0x4368));
    ActiveSetForAnimationDrivenAllowPlannerRotationActorDescription_ctor((arg0 + 0x4990));
    ActiveSetForGraphDrivenAnimationDrivenAllowPlannerRotationActorDescription_ctor((arg0 + 0x4FD8));
    ActiveSetForAnimationDrivenAllowControlsRotationActorDescription_ctor((arg0 + 0x5620));
    ActiveSetForGraphDrivenAnimationDrivenAllowControlsRotationActorDescription_ctor((arg0 + 0x5C48));
    ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription_ctor((arg0 + 0x6270));
    ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription_ctor((arg0 + 0x6890));
    ActiveSetForMotionDrivenLandLowActorDescription_ctor((arg0 + 0x6EB0));
    ActiveSetForMotionDrivenFlightLowActorDescription_ctor((arg0 + 0x73D0));
    ActiveSetForStaticPathDescription_ctor((arg0 + 0x78F0));
    return arg0;
}
}   // namespace ns_MovementControllerSetDescriptions_ctor

// @f4 0x140d45d50
namespace ns_StageEventSource_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140D45D50 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140D45D50();
};

// Starts unlocked with empty lists.
LockedLists140D45D50::LockedLists140D45D50() : flag(false)
{
}
}   // namespace ns_StageEventSource_ctor

// @f4 0x140d45dc0
namespace ns_SubtitleManager_ctor {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes the one object of a class reachable through a global.  src: modding community (Buffout 4 PDB, name); layout src:
// reasoned
template <class T, T** Instance>
struct BSTSingletonSDM {
    BSTSingletonSDM() { *Instance = static_cast<T*>(this); }
};


class SubtitleManager;
// The one SubtitleManager.  src: reasoned (.data)
extern SubtitleManager* BSTSingletonSDMBase_pinstanceS_38;

// The handle value that points at nothing.  src: reasoned (.data)
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

// A handle to a reference.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct ObjectRefHandle {
    ObjectRefHandle() : handle(BSUntypedPointerHandle_21_5_hNull) {}

    uint32_t handle;
};

// The events this manager sends.  src: reasoned
class EventSource {
public:
    EventSource();

    void* unknown00[10];
};

// Keeps the subtitles shown on screen.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class SubtitleManager : public BSTSingletonSDM<SubtitleManager, &BSTSingletonSDMBase_pinstanceS_38> {
public:
    SubtitleManager();

    uint64_t unknown00;
    BSTArray subtitles;
    ObjectRefHandle speaker;
    EventSource events;
};

// src: modding community (Buffout 4 PDB)
SubtitleManager::SubtitleManager()
{
}
}   // namespace ns_SubtitleManager_ctor

// @f4 0x140d45e30
namespace ns_TESDataHandlerPostBuildFileListSource_ctor {
extern void* BSTSingletonExplicit_pInstanceS_2;

extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern "C" void BSTArrayBase_ctor(BSTArrayBase* base);

struct TESDataHandlerPostBuildFileListSourceEventSourceSpinLock {
    TESDataHandlerPostBuildFileListSourceEventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

struct TESDataHandlerPostBuildFileListSourceSinkArray {
    TESDataHandlerPostBuildFileListSourceSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class TESDataHandlerPostBuildFileListSource {
public:
    TESDataHandlerPostBuildFileListSource();
    TESDataHandlerPostBuildFileListSourceEventSourceSpinLock lock;
    TESDataHandlerPostBuildFileListSourceSinkArray sinks;
    TESDataHandlerPostBuildFileListSourceSinkArray pendingRegisters;
    TESDataHandlerPostBuildFileListSourceSinkArray pendingUnregisters;
    bool notifying;
};

// src: PC_PDB_2019 0x140d45e30
TESDataHandlerPostBuildFileListSource::TESDataHandlerPostBuildFileListSource() : notifying(false)
{
    TESDataHandlerPostBuildFileListSource* self = reinterpret_cast<TESDataHandlerPostBuildFileListSource*>(reinterpret_cast<uint8_t*>(this) + 0x58);
    if (self)
        BSTSingletonExplicit_pInstanceS_2 = reinterpret_cast<uint8_t*>(self) - 0x58;
    else
        BSTSingletonExplicit_pInstanceS_2 = 0;
}
}   // namespace ns_TESDataHandlerPostBuildFileListSource_ctor

// @f4 0x140d45ed0
namespace ns_UISaveLoadManager_ctor {
extern "C" void* UISaveLoadManager_vftable;
extern "C" void* BSTSingletonSDMBase_pinstanceS_83;
extern "C" void BSScaleformExternalTexture_ctor(void* self);

struct UISaveLoadManager {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
    uint32_t unk30;
    uint32_t unk34;
    uint64_t unk38;
    uint32_t unk40;
    uint32_t unk44;
    uint32_t unk48;
    uint32_t unk4c;
    void* unk50;
    uint32_t unk58;
};

extern "C" UISaveLoadManager* UISaveLoadManager_ctor(UISaveLoadManager* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    uint8_t* rax = p + 8;
    if (rax != nullptr) {
        BSTSingletonSDMBase_pinstanceS_83 = rax - 8;
    } else {
        BSTSingletonSDMBase_pinstanceS_83 = nullptr;
    }
    self->vtable = &UISaveLoadManager_vftable;
    BSScaleformExternalTexture_ctor(p + 0x10);
    self->unk28 = nullptr;
    (&self->unk30)[0] = 0;
    self->unk48 = 0;
    self->unk50 = nullptr;
    self->unk58 = 0;
    return self;
}
}   // namespace ns_UISaveLoadManager_ctor

// @f4 0x140d45f30
namespace ns_VMInitThread_ctor {
void BSThread_ctor();
extern char VMInitThread_vftable[];
extern void* imp_CreateEventA;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* VMInitThread_ctor(char* arg0)
{
    BSThread_ctor();
    *reinterpret_cast<char**>(arg0) = VMInitThread_vftable;
    char* result2 = reinterpret_cast<char* (*)(uint32_t, uint32_t, uint32_t, uint32_t)>(imp_CreateEventA)(0, 0, 0, 0);
    *reinterpret_cast<char**>((arg0 + 0x50)) = result2;
    return arg0;
}
}   // namespace ns_VMInitThread_ctor

// @f4 0x140d45f70
namespace ns_BSScrapArray_BSTPoint2_int_BSTPointDefaultOps_int_dtor {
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

    void BSScrapArray_BSTPoint2_int_BSTPointDefaultOps_int_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_BSTPoint2_int_BSTPointDefaultOps_int_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_BSTPoint2_int_BSTPointDefaultOps_int_dtor

// @f4 0x140d45fb0
namespace ns_BSTArray_dtor_Main {
struct BSTEventSinkInventoryInterface_CountChangedEvent;  // BSTEventSink<InventoryInterface::CountChangedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryInterface_CountChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_Main();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkInventoryInterface_CountChangedEventPtrArray::BSTArray_dtor_Main()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_Main

// @f4 0x140d45ff0
namespace ns_BSTArray_dtor_Main_2 {
struct BSTEventSinkActorEquipManagerEvent_Event;  // BSTEventSink<ActorEquipManagerEvent::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ActorEquipManagerEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorEquipManagerEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_Main_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkActorEquipManagerEvent_EventPtrArray::BSTArray_dtor_Main_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_Main_2

// @f4 0x140d46030
namespace ns_BSTArray_dtor_Main_3 {
struct BSTEventSinkInventoryInterface_FavoriteChangedEvent;  // BSTEventSink<InventoryInterface::FavoriteChangedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<InventoryInterface::FavoriteChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_Main_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkInventoryInterface_FavoriteChangedEventPtrArray::BSTArray_dtor_Main_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_Main_3

// @f4 0x140d46070
namespace ns_BSTArray_BSTEventSink_MainStatus_StageEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkMainStatus_StageEvent;  // BSTEventSink<MainStatus::StageEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<MainStatus::StageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMainStatus_StageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_MainStatus_StageEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkMainStatus_StageEventPtrArray::BSTArray_BSTEventSink_MainStatus_StageEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_MainStatus_StageEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140d460b0
namespace ns_BSTArray_dtor_Main_4 {
struct BSTEventSinkTESDataHandlerPostBuildFileListEvent;  // BSTEventSink<TESDataHandlerPostBuildFileListEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TESDataHandlerPostBuildFileListEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESDataHandlerPostBuildFileListEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_Main_4();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTESDataHandlerPostBuildFileListEventPtrArray::BSTArray_dtor_Main_4()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_Main_4

// @f4 0x140d460f0
namespace ns_BSTArray_dtor_Main_5 {
struct BSTEventSinkInputEnableLayerDestroyedEvent;  // BSTEventSink<InputEnableLayerDestroyedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<InputEnableLayerDestroyedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInputEnableLayerDestroyedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_Main_5();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkInputEnableLayerDestroyedEventPtrArray::BSTArray_dtor_Main_5()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_Main_5

// @f4 0x140d46130
namespace ns_BSTArray_BSTEventSink_LooksMenuEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkLooksMenuEvent;  // BSTEventSink<LooksMenuEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<LooksMenuEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkLooksMenuEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_LooksMenuEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkLooksMenuEventPtrArray::BSTArray_BSTEventSink_LooksMenuEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_LooksMenuEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140d46170
namespace ns_BSTArray_BSTEventSink_OtherEventEnabledEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkOtherEventEnabledEvent;  // BSTEventSink<OtherEventEnabledEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<OtherEventEnabledEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkOtherEventEnabledEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_OtherEventEnabledEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkOtherEventEnabledEventPtrArray::BSTArray_BSTEventSink_OtherEventEnabledEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_OtherEventEnabledEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140d461b0
namespace ns_BSTArray_BSTEventSink_UserEventEnabledEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkUserEventEnabledEvent;  // BSTEventSink<UserEventEnabledEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<UserEventEnabledEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkUserEventEnabledEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_UserEventEnabledEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkUserEventEnabledEventPtrArray::BSTArray_BSTEventSink_UserEventEnabledEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_UserEventEnabledEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140d461f0
namespace ns_BSTArray_dtor_Main_6 {
struct BSTTupleFloatBSPointerHandleActorBSUntypedPointerHandle215;  // BSTTuple<float,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<float,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>>, BSTArrayHeapAllocator>
struct BSTTupleFloatBSPointerHandleActorBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_Main_6();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleFloatBSPointerHandleActorBSUntypedPointerHandle215Array::BSTArray_dtor_Main_6()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_Main_6

// @f4 0x140d46230
namespace ns_BSTArray_BGSInventoryInterface_Agent_BSTArrayHeapAllocator_dtor {
struct BGSInventoryInterface_Agent;  // BGSInventoryInterface::Agent
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSInventoryInterface::Agent, BSTArrayHeapAllocator>
struct BGSInventoryInterface_AgentArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BGSInventoryInterface_Agent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSInventoryInterface_AgentArray::BSTArray_BGSInventoryInterface_Agent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BGSInventoryInterface_Agent_BSTArrayHeapAllocator_dtor

// @f4 0x140d46270
namespace ns_BSTArray_BGSImpactManagerDebugDatum_BSTArrayHeapAllocator_dtor {
struct BGSImpactManagerDebugDatum;  // BGSImpactManagerDebugDatum
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSImpactManagerDebugDatum, BSTArrayHeapAllocator>
struct BGSImpactManagerDebugDatumArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BGSImpactManagerDebugDatum_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSImpactManagerDebugDatumArray::BSTArray_BGSImpactManagerDebugDatum_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BGSImpactManagerDebugDatum_BSTArrayHeapAllocator_dtor

// @f4 0x140d463d0
namespace ns_BSTArray_SubtitleInfo_BSTArrayHeapAllocator_dtor {
struct EntryName {
    void BSFixedStringCS_dtor();

    void* data;
};

struct Entry {
    uint64_t unk00;
    EntryName name;
    uint64_t unk10;
    uint64_t unk18;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

struct EntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_SubtitleInfo_BSTArrayHeapAllocator_dtor();
};

// Destroys the array.
void EntryArray::BSTArray_SubtitleInfo_BSTArrayHeapAllocator_dtor() {
    if (data) {
        uint32_t count = size;
        if (count) {
            Entry* current = static_cast<Entry*>(data);
            size_t remaining = count;
            do {
                current->name.BSFixedStringCS_dtor();
                ++current;
            } while (--remaining);
        }
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_SubtitleInfo_BSTArrayHeapAllocator_dtor

// @f4 0x140d46440
namespace ns_BSTArray_Explosion_Manager_TransientRefData_BSTArrayHeapAllocator_dtor {
struct Explosion_Manager_TransientRefData;  // Explosion::Manager::TransientRefData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<Explosion::Manager::TransientRefData, BSTArrayHeapAllocator>
struct Explosion_Manager_TransientRefDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_Explosion_Manager_TransientRefData_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void Explosion_Manager_TransientRefDataArray::BSTArray_Explosion_Manager_TransientRefData_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_Explosion_Manager_TransientRefData_BSTArrayHeapAllocator_dtor

// @f4 0x140d46480
namespace ns_BSTArray_dtor_Main_9 {
struct BSPointerHandleExplosionBSUntypedPointerHandle215;  // BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleExplosionBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_Main_9();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSPointerHandleExplosionBSUntypedPointerHandle215Array::BSTArray_dtor_Main_9()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_Main_9

// @f4 0x140d464c0
namespace ns_BSTArray_BSTPoint2_int_BSTPointDefaultOps_int_BSScrapArrayAllocator_dtor {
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

    void BSTArray_BSTPoint2_int_BSTPointDefaultOps_int_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_BSTPoint2_int_BSTPointDefaultOps_int_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BSTPoint2_int_BSTPointDefaultOps_int_BSScrapArrayAllocator_dtor

// @f4 0x140d464f0
namespace ns_BSTArray_dtor_Main_10 {
void BSTArray_Clear_Main_4(void*, unsigned char);
void BSTArrayBase_dtor(unsigned char*);
void BSTArrayHeapAllocator_dtor(void*);

void BSTArray_dtor_Main_10(void* apArg1)
{
    BSTArray_Clear_Main_4(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    BSTArrayHeapAllocator_dtor(apArg1);
}
}   // namespace ns_BSTArray_dtor_Main_10

// @f4 0x140d46520
namespace ns_BSTArray_BGSSceneFillerData_BSTArrayHeapAllocator_dtor {
struct BGSSceneFillerData;  // BGSSceneFillerData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSSceneFillerData, BSTArrayHeapAllocator>
struct BGSSceneFillerDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BGSSceneFillerData_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSSceneFillerDataArray::BSTArray_BGSSceneFillerData_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BGSSceneFillerData_BSTArrayHeapAllocator_dtor

// @f4 0x140d46560
namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_dtor {
extern "C" {
void BSFixedString_dtor(void* elem);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* arr);
void BSTArrayBase_dtor(void* member);
}

struct _140d46560_Elem {
    uint8_t bytes[8];
};

struct _SmallArr_140d46560 {
    uint32_t cap : 31;
    uint32_t local : 1;
    uint32_t pad04;
    union {
        void* buf;
        uint8_t inlineBuf[256];
    };
    uint32_t size;

    void* Data() { return local ? (void*)inlineBuf : buf; }
    void Clear();
};

// Destroys inline or heap elements in a small-buffer array, frees backing storage, and tears down the trailing member.
// src: reasoned name
void _SmallArr_140d46560::Clear() {
    if (Data()) {
        uint32_t n = size;
        _140d46560_Elem* p = (_140d46560_Elem*)Data();
        for (uint32_t i = 0; i < n; ++i) {
            BSFixedString_dtor(&p[i]);
        }
        BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        size = 0;
    }
    BSTArrayBase_dtor(&size);
}
}   // namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_dtor

// @f4 0x140d465e0
namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_64_dtor {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void* self);
extern "C" void BSTArrayBase_dtor(void* self);

struct Cls {
    uint32_t flags;
    uint32_t unk04;
    void* data;
    uint8_t unk10[0x38];
    uint32_t count;
};

extern "C" void BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_64_dtor(Cls* self)
{
    uint32_t flag = self->flags >> 31;
    void* ptr;
    if (flag != 0) {
        ptr = &self->data;
    } else {
        ptr = self->data;
    }
    if (ptr != nullptr) {
        uint32_t count = self->count;
        void** items;
        if (flag != 0) {
            items = &self->data;
        } else {
            items = static_cast<void**>(self->data);
        }
        if (count != 0) {
            uint64_t n = count;
            do {
                BSFixedString_dtor(items);
                ++items;
                --n;
            } while (n != 0);
        }
        BSTSmallArrayHeapAllocatorCore_Deallocate(self);
        self->count = 0;
    }
    BSTArrayBase_dtor(&self->count);
}
}   // namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_64_dtor

// @f4 0x140d46660
namespace ns_BSTArray_HelpMessageManager_Data_BSTArrayHeapAllocator_dtor {
void BSFixedString_dtor(uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);
void BSTArrayBase_dtor(uint64_t);
void BSTArrayHeapAllocator_dtor(uint64_t);

void BSTArray_HelpMessageManager_Data_BSTArrayHeapAllocator_dtor(int64_t *argument1)

{
  int64_t value1;
  uint64_t value2;

  if (*argument1 != 0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value1 = *argument1 + 0x10;
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        BSFixedString_dtor((uint64_t)(value1 + 8));
        BSFixedString_dtor((uint64_t)(value1));
        BSFixedString_dtor((uint64_t)(value1 + -8));
        value1 = value1 + 0x40;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1));
    *(uint32_t *)(argument1 + 2) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(argument1 + 2));
  BSTArrayHeapAllocator_dtor((uint64_t)(argument1));
  return;
}
}   // namespace ns_BSTArray_HelpMessageManager_Data_BSTArrayHeapAllocator_dtor

// @f4 0x140d466e0
namespace ns_BSTArray_BSInputEnableManager_EnableLayer_BSTArrayHeapAllocator_dtor {
struct BSInputEnableManager_EnableLayer;  // BSInputEnableManager::EnableLayer
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSInputEnableManager::EnableLayer, BSTArrayHeapAllocator>
struct BSInputEnableManager_EnableLayerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSInputEnableManager_EnableLayer_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSInputEnableManager_EnableLayerArray::BSTArray_BSInputEnableManager_EnableLayer_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSInputEnableManager_EnableLayer_BSTArrayHeapAllocator_dtor

// @f4 0x140d467d0
namespace ns_BSTCommonScrapHeapMessageQueue_BSPackedTask_dtor {
// One packed task (the queue element).
struct BSPackedTask
{
    uint8_t bytes[0x80];
};

// The message queue.
struct Self
{
    void** vtable;            // 0x00
    volatile long lock;       // 0x08
};

extern "C" void* BSTCommonScrapHeapMessageQueue_BSPackedTask_vftable[];
extern "C" void* BSTMessageQueue_BSPackedTask_vftable[];

// Drains the queue through the derived process virtual.
extern "C" void BSTCommonScrapHeapMessageQueue_BSPackedTask_dtor(Self* self)
{
    self->vtable = BSTCommonScrapHeapMessageQueue_BSPackedTask_vftable;

    BSPackedTask task;
    memset(&task, 0, sizeof(task));

    long zero = 0;
    bool more;
    do
    {
        bool acquired = _InterlockedCompareExchange((long*)(void*)&self->lock, 1, zero) == 0;
        if (!acquired)
            break;

        _mm_mfence();
        more = ((bool (*)(Self*, BSPackedTask*))self->vtable[6])(self, &task);
        _mm_mfence();
        _InterlockedCompareExchange((long*)(void*)&self->lock, zero, 1);
    }
    while (more);

    self->vtable = BSTMessageQueue_BSPackedTask_vftable;
}
}   // namespace ns_BSTCommonScrapHeapMessageQueue_BSPackedTask_dtor

// @f4 0x140d46900
namespace ns_BSTEventSource_InventoryInterface_CountChangedEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_InventoryInterface_CountChangedEvent_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_InventoryInterface_CountChangedEvent_dtor

// @f4 0x140d469a0
namespace ns_BSTEventSource_ActorEquipManagerEvent_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_ActorEquipManagerEvent_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_ActorEquipManagerEvent_Event_dtor

// @f4 0x140d46a40
namespace ns_BSTEventSource_InventoryInterface_FavoriteChangedEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_InventoryInterface_FavoriteChangedEvent_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_InventoryInterface_FavoriteChangedEvent_dtor

// @f4 0x140d46ae0
namespace ns_BSTEventSource_MainStatus_StageEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_MainStatus_StageEvent_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_MainStatus_StageEvent_dtor

// @f4 0x140d46b80
namespace ns_BSTEventSource_TESDataHandlerPostBuildFileListEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_TESDataHandlerPostBuildFileListEvent_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_TESDataHandlerPostBuildFileListEvent_dtor

// @f4 0x140d46c20
namespace ns_BSTEventSource_InputEnableLayerDestroyedEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_InputEnableLayerDestroyedEvent_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_InputEnableLayerDestroyedEvent_dtor

// @f4 0x140d46cc0
namespace ns_BSTEventSource_LooksMenuEvent_dtor {
// Releases the three guarded arrays held by the owner, from last to first.
void BSTArrayBase_dtor(void* p);
void BSTArrayHeapAllocator_dtor(void* p);

struct GuardedArray {
    BSTArrayHeapAllocator allocator; // 0x0
    BSSpinLock lock;                 // 0x10
};

struct Owner {
    uint64_t reserved;               // 0x0
    GuardedArray arrays[3];          // 0x8, 0x20, 0x38
};

void BSTEventSource_LooksMenuEvent_dtor(Owner* self)
{
    GuardedArray* a2 = &self->arrays[2];
    if (a2->allocator.data) {
        a2->allocator.Deallocate();
        a2->lock.owningThread = 0;
    }
    BSTArrayBase_dtor(&a2->lock);
    BSTArrayHeapAllocator_dtor(&a2->allocator);

    GuardedArray* a1 = &self->arrays[1];
    if (a1->allocator.data) {
        a1->allocator.Deallocate();
        a1->lock.owningThread = 0;
    }
    BSTArrayBase_dtor(&a1->lock);
    BSTArrayHeapAllocator_dtor(&a1->allocator);

    GuardedArray* a0 = &self->arrays[0];
    if (a0->allocator.data) {
        a0->allocator.Deallocate();
        a0->lock.owningThread = 0;
    }
    BSTArrayBase_dtor(&a0->lock);
    BSTArrayHeapAllocator_dtor(&a0->allocator);
}
}   // namespace ns_BSTEventSource_LooksMenuEvent_dtor

// @f4 0x140d46d60
namespace ns_BSTEventSource_OtherEventEnabledEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_OtherEventEnabledEvent_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_OtherEventEnabledEvent_dtor

// @f4 0x140d46e00
namespace ns_BSTEventSource_UserEventEnabledEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_UserEventEnabledEvent_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_UserEventEnabledEvent_dtor

// @f4 0x140d46ee0
namespace ns_BSTList_dtor_Main {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTList_Clear_Main(void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSTList_dtor_Main(void* apArg1)
{
    BSTList_Clear_Main(apArg1);
    void* obj = *(void**)apArg1;
    if (obj != nullptr)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, obj, 0);
        *(void**)apArg1 = nullptr;
    }
}
}   // namespace ns_BSTList_dtor_Main

// @f4 0x140d46f50
namespace ns_BSTObjectArena_dtor_Main {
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
void BSTObjectArena_dtor_Main(ObjectArena* arena)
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
}   // namespace ns_BSTObjectArena_dtor_Main

// @f4 0x140d47070
namespace ns_BSTObjectArena_dtor_Main_2 {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct Page {
    uint32_t items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    uint32_t* headPtr;
    uint32_t* curItem;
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

// Drains remaining uint32 items and releases all active and free-list pages.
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
}   // namespace ns_BSTObjectArena_dtor_Main_2

// @f4 0x140d471b0
namespace ns_BSTScatterTableBase_dtor_Main {
struct Entry {
    uint32_t key;
    uint32_t field_04;
    uint64_t value;
    void* owned;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint8_t field_10[0x10];
    Entry* entries;
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void BSTScatterTableKernel_NoOpFunctor_Main(uint32_t* key, uint64_t* value);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void MemoryManager_UpdateInitState(void* heap, void* flag);

// Releases the owned pointer of every entry, frees the entry block and resets the table.
void BSTScatterTableBase_dtor_Main(EntryTable* table)
{
    Entry* entries = table->entries;
    if (entries) {
        uint32_t remaining = table->count;
        while (remaining != 0) {
            --remaining;
            if (entries->owned) {
                uint32_t key = entries->key;
                BSTScatterTableKernel_NoOpFunctor_Main(&key, &entries->value);
                entries->owned = 0;
            }
            ++entries;
        }
        void* block = table->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
        table->count = 0;
        table->field_08 = 0;
        table->entries = 0;
        table->field_0c = 0;
    } else {
        table->count = 0;
        table->field_08 = 0;
        table->field_0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_Main

// @f4 0x140d47280
namespace ns_BSTScatterTableBase_dtor_Main_2 {
struct Entry {
    uint32_t key;
    uint32_t field_04;
    uint64_t value;
    void* owned;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint8_t field_10[0x10];
    Entry* entries;
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void BSTScatterTableKernel_NoOpFunctor_Main_2(uint32_t* key, uint64_t* value);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void MemoryManager_UpdateInitState(void* heap, void* flag);

// Releases the owned pointer of every entry, frees the entry block and resets the table.
void BSTScatterTableBase_dtor_Main_2(EntryTable* table)
{
    Entry* entries = table->entries;
    if (entries) {
        uint32_t remaining = table->count;
        while (remaining != 0) {
            --remaining;
            if (entries->owned) {
                uint32_t key = entries->key;
                BSTScatterTableKernel_NoOpFunctor_Main_2(&key, &entries->value);
                entries->owned = 0;
            }
            ++entries;
        }
        void* block = table->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
        table->count = 0;
        table->field_08 = 0;
        table->entries = 0;
        table->field_0c = 0;
    } else {
        table->count = 0;
        table->field_08 = 0;
        table->field_0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_Main_2

// @f4 0x140d47880
namespace ns_BSTValueEvent_HUDSubtitleDisplayData_dtor {
void BSFixedStringCS_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTValueEvent_HUDSubtitleDisplayData_dtor(char* arg0)
{
    uint8_t value1 = *reinterpret_cast<uint8_t*>((arg0 + 0x10));
    if (value1 != 0) {
        BSFixedStringCS_dtor((arg0 + 0x8));
        BSFixedStringCS_dtor(arg0);
        *reinterpret_cast<uint8_t*>((arg0 + 0x10)) = 0;
    }
}
}   // namespace ns_BSTValueEvent_HUDSubtitleDisplayData_dtor

// @f4 0x140d47940
namespace ns_SettingT_RegSettingCollection_dtor {
void SettingT_RegSettingCollection_InitCollection(char*);
void Setting_dtor(char*);
extern char SettingT_RegSettingCollection_vftable[];
extern char* SettingT_RegSettingCollection_pCollection;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void SettingT_RegSettingCollection_dtor(char* arg0)
{
    *reinterpret_cast<char**>(arg0) = SettingT_RegSettingCollection_vftable;
    SettingT_RegSettingCollection_InitCollection(arg0);
    char* value2 = SettingT_RegSettingCollection_pCollection;
    char* value3 = *reinterpret_cast<char**>(value2);
    (*reinterpret_cast<void (***)(char*, char*)>(value2))[2](value2, arg0);
    Setting_dtor(arg0);
}
}   // namespace ns_SettingT_RegSettingCollection_dtor

// @f4 0x140d47980
namespace ns_ActiveSetForAnimationDrivenAllowControlsRotationActorDescription_dtor {
extern void* BSTSingletonExplicit_pInstanceS_20;

void BSTArray_dtor_Main_8(uint8_t* field);
void BSTArray_dtor_Main_7(void* object);

struct Object
{
    uint8_t unknown000[0x110];
    uint8_t unknown110;
};

void ActiveSetForAnimationDrivenAllowControlsRotationActorDescription_dtor(Object* object)
{
    BSTSingletonExplicit_pInstanceS_20 = 0;
    BSTArray_dtor_Main_8(&object->unknown110);
    BSTArray_dtor_Main_7(object);
}
}   // namespace ns_ActiveSetForAnimationDrivenAllowControlsRotationActorDescription_dtor

// @f4 0x140d479b0
namespace ns_ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription_dtor {
extern uint64_t BSTSingletonExplicit_pInstanceS_22;

void BSTArray_dtor_Main_7(void*);
void BSTArray_dtor_Main_8(void*);

void ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    BSTSingletonExplicit_pInstanceS_22 = 0;
    BSTArray_dtor_Main_8(adjustedPtr);
    BSTArray_dtor_Main_7(apArg1);
}
}   // namespace ns_ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription_dtor

// @f4 0x140d479e0
namespace ns_ActiveSetForAnimationDrivenAllowPlannerRotationActorDescription_dtor {
extern uint64_t BSTSingletonExplicit_pInstanceS_18;

void BSTArray_dtor_Main_7(void*);
void BSTArray_dtor_Main_8(void*);

void ActiveSetForAnimationDrivenAllowPlannerRotationActorDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    BSTSingletonExplicit_pInstanceS_18 = 0;
    BSTArray_dtor_Main_8(adjustedPtr);
    BSTArray_dtor_Main_7(apArg1);
}
}   // namespace ns_ActiveSetForAnimationDrivenAllowPlannerRotationActorDescription_dtor

// @f4 0x140d47a10
namespace ns_ActiveSetForDirectControlActorDescription_dtor {
extern uint64_t BSTSingletonExplicit_pInstanceS_14;

void BSTArray_dtor_Main_7(void*);
void BSTArray_dtor_Main_8(void*);

void ActiveSetForDirectControlActorDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    BSTSingletonExplicit_pInstanceS_14 = 0;
    BSTArray_dtor_Main_8(adjustedPtr);
    BSTArray_dtor_Main_7(apArg1);
}
}   // namespace ns_ActiveSetForDirectControlActorDescription_dtor

// @f4 0x140d47a40
namespace ns_ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription_dtor {
extern uint64_t BSTSingletonExplicit_pInstanceS_12;

void BSTArray_dtor_Main_7(void*);
void BSTArray_dtor_Main_8(void*);

void ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    BSTSingletonExplicit_pInstanceS_12 = 0;
    BSTArray_dtor_Main_8(adjustedPtr);
    BSTArray_dtor_Main_7(apArg1);
}
}   // namespace ns_ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription_dtor

// @f4 0x140d47a70
namespace ns_ActiveSetForGraphDrivenAnimationDrivenAllowControlsRotationActorDescription_dtor {
extern uint64_t BSTSingletonExplicit_pInstanceS_21;

void BSTArray_dtor_Main_7(void*);
void BSTArray_dtor_Main_8(void*);

void ActiveSetForGraphDrivenAnimationDrivenAllowControlsRotationActorDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    BSTSingletonExplicit_pInstanceS_21 = 0;
    BSTArray_dtor_Main_8(adjustedPtr);
    BSTArray_dtor_Main_7(apArg1);
}
}   // namespace ns_ActiveSetForGraphDrivenAnimationDrivenAllowControlsRotationActorDescription_dtor

// @f4 0x140d47aa0
namespace ns_ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription_dtor {
extern uint64_t BSTSingletonExplicit_pInstanceS_23;

void BSTArray_dtor_Main_7(void*);
void BSTArray_dtor_Main_8(void*);

void ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    BSTSingletonExplicit_pInstanceS_23 = 0;
    BSTArray_dtor_Main_8(adjustedPtr);
    BSTArray_dtor_Main_7(apArg1);
}
}   // namespace ns_ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription_dtor

// @f4 0x140d47ad0
namespace ns_ActiveSetForGraphDrivenAnimationDrivenAllowPlannerRotationActorDescription_dtor {
extern uint64_t BSTSingletonExplicit_pInstanceS_19;

void BSTArray_dtor_Main_7(void*);
void BSTArray_dtor_Main_8(void*);

void ActiveSetForGraphDrivenAnimationDrivenAllowPlannerRotationActorDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    BSTSingletonExplicit_pInstanceS_19 = 0;
    BSTArray_dtor_Main_8(adjustedPtr);
    BSTArray_dtor_Main_7(apArg1);
}
}   // namespace ns_ActiveSetForGraphDrivenAnimationDrivenAllowPlannerRotationActorDescription_dtor

// @f4 0x140d47b00
namespace ns_ActiveSetForGraphDrivenAnimationDrivenFixedDeltaTweenerActorDescription_dtor {
extern uint64_t BSTSingletonExplicit_pInstanceS_11;

void BSTArray_dtor_Main_7(void*);
void BSTArray_dtor_Main_8(void*);

void ActiveSetForGraphDrivenAnimationDrivenFixedDeltaTweenerActorDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    BSTSingletonExplicit_pInstanceS_11 = 0;
    BSTArray_dtor_Main_8(adjustedPtr);
    BSTArray_dtor_Main_7(apArg1);
}
}   // namespace ns_ActiveSetForGraphDrivenAnimationDrivenFixedDeltaTweenerActorDescription_dtor

// @f4 0x140d47b30
namespace ns_ActiveSetForGraphDrivenAnimationDrivenTargetPosAndVelTweenerActorDescription_dtor {
extern uint64_t BSTSingletonExplicit_pInstanceS_9;

void BSTArray_dtor_Main_7(void*);
void BSTArray_dtor_Main_8(void*);

void ActiveSetForGraphDrivenAnimationDrivenTargetPosAndVelTweenerActorDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    BSTSingletonExplicit_pInstanceS_9 = 0;
    BSTArray_dtor_Main_8(adjustedPtr);
    BSTArray_dtor_Main_7(apArg1);
}
}   // namespace ns_ActiveSetForGraphDrivenAnimationDrivenTargetPosAndVelTweenerActorDescription_dtor

// @f4 0x140d47b60
namespace ns_ActiveSetForGraphDrivenAnimationDrivenUpdateToFaceTargetDescription_dtor {
struct RuntimeState {
    unsigned char ownerState[0x110];
    void* activeTask;
};

extern "C" {
    extern RuntimeState* BSTSingletonExplicit_pInstanceS_10;
    void BSTArray_dtor_Main_8(void**);
    void BSTArray_dtor_Main_7(RuntimeState*);
}

void ActiveSetForGraphDrivenAnimationDrivenUpdateToFaceTargetDescription_dtor(RuntimeState* state)
{
    BSTSingletonExplicit_pInstanceS_10 = 0;
    BSTArray_dtor_Main_8(&state->activeTask);
    BSTArray_dtor_Main_7(state);
}
}   // namespace ns_ActiveSetForGraphDrivenAnimationDrivenUpdateToFaceTargetDescription_dtor

// @f4 0x140d47b90
namespace ns_ActiveSetForMotionDrivenActorDescription_dtor {
extern uint64_t BSTSingletonExplicit_pInstanceS_7;

void BSTArray_dtor_Main_7(void*);
void BSTArray_dtor_Main_8(void*);

void ActiveSetForMotionDrivenActorDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    BSTSingletonExplicit_pInstanceS_7 = 0;
    BSTArray_dtor_Main_8(adjustedPtr);
    BSTArray_dtor_Main_7(apArg1);
}
}   // namespace ns_ActiveSetForMotionDrivenActorDescription_dtor

// @f4 0x140d47bc0
namespace ns_ActiveSetForMotionDrivenControlsActorDescription_dtor {
extern uint64_t BSTSingletonExplicit_pInstanceS_16;

void BSTArray_dtor_Main_7(void*);
void BSTArray_dtor_Main_8(void*);

void ActiveSetForMotionDrivenControlsActorDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    BSTSingletonExplicit_pInstanceS_16 = 0;
    BSTArray_dtor_Main_8(adjustedPtr);
    BSTArray_dtor_Main_7(apArg1);
}
}   // namespace ns_ActiveSetForMotionDrivenControlsActorDescription_dtor

// @f4 0x140d47bf0
namespace ns_ActiveSetForMotionDrivenControlsWithTweenerActorDescription_dtor {
extern uint64_t BSTSingletonExplicit_pInstanceS_17;

void BSTArray_dtor_Main_7(void*);
void BSTArray_dtor_Main_8(void*);

void ActiveSetForMotionDrivenControlsWithTweenerActorDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    BSTSingletonExplicit_pInstanceS_17 = 0;
    BSTArray_dtor_Main_8(adjustedPtr);
    BSTArray_dtor_Main_7(apArg1);
}
}   // namespace ns_ActiveSetForMotionDrivenControlsWithTweenerActorDescription_dtor

// @f4 0x140d47c20
namespace ns_ActiveSetForMotionDrivenFlightActorDescription_dtor {
struct CachedRecord
{
    const char* name;
    const char* source;
    uint64_t payload[2];
};

template<size_t Capacity>
struct InlineRecordArray
{
    uint32_t capacityAndFlags;
    union
    {
        CachedRecord* heapRecords;
        CachedRecord inlineRecords[Capacity];
    };
    uint32_t count;
};

struct RecordCache
{
    InlineRecordArray<8> primaryRecords;
    InlineRecordArray<32> secondaryRecords;

    void ActiveSetForMotionDrivenFlightActorDescription_dtor();
};

extern RecordCache* BSTSingletonExplicit_pInstanceS_8;
void BSTArray_dtor_Main_7(InlineRecordArray<8>* records);
void BSTArray_dtor_Main_8(InlineRecordArray<32>* records);

void RecordCache::ActiveSetForMotionDrivenFlightActorDescription_dtor()
{
    BSTSingletonExplicit_pInstanceS_8 = 0;
    BSTArray_dtor_Main_8(&secondaryRecords);
    BSTArray_dtor_Main_7(&primaryRecords);
}
}   // namespace ns_ActiveSetForMotionDrivenFlightActorDescription_dtor

// @f4 0x140d47c50
namespace ns_ActiveSetForMotionDrivenFlightLowActorDescription_dtor {
extern uint64_t BSTSingletonExplicit_pInstanceS_25;

void BSTArray_dtor_Main_7(void*);
void BSTArray_dtor_Main_8(void*);

void ActiveSetForMotionDrivenFlightLowActorDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    BSTSingletonExplicit_pInstanceS_25 = 0;
    BSTArray_dtor_Main_8(adjustedPtr);
    BSTArray_dtor_Main_7(apArg1);
}
}   // namespace ns_ActiveSetForMotionDrivenFlightLowActorDescription_dtor

// @f4 0x140d47c80
namespace ns_ActiveSetForMotionDrivenLandLowActorDescription_dtor {
extern uint64_t BSTSingletonExplicit_pInstanceS_24;

void BSTArray_dtor_Main_7(void*);
void BSTArray_dtor_Main_8(void*);

void ActiveSetForMotionDrivenLandLowActorDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    BSTSingletonExplicit_pInstanceS_24 = 0;
    BSTArray_dtor_Main_8(adjustedPtr);
    BSTArray_dtor_Main_7(apArg1);
}
}   // namespace ns_ActiveSetForMotionDrivenLandLowActorDescription_dtor

// @f4 0x140d47cb0
namespace ns_ActiveSetForNodeFollowingActorDescription_dtor {
extern uint64_t BSTSingletonExplicit_pInstanceS_13;

void BSTArray_dtor_Main_7(void*);
void BSTArray_dtor_Main_8(void*);

void ActiveSetForNodeFollowingActorDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    BSTSingletonExplicit_pInstanceS_13 = 0;
    BSTArray_dtor_Main_8(adjustedPtr);
    BSTArray_dtor_Main_7(apArg1);
}
}   // namespace ns_ActiveSetForNodeFollowingActorDescription_dtor

// @f4 0x140d47ce0
namespace ns_ActiveSetForPlannerDirectControlActorDescription_dtor {
extern uint64_t BSTSingletonExplicit_pInstanceS_15;

void BSTArray_dtor_Main_7(void*);
void BSTArray_dtor_Main_8(void*);

void ActiveSetForPlannerDirectControlActorDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    BSTSingletonExplicit_pInstanceS_15 = 0;
    BSTArray_dtor_Main_8(adjustedPtr);
    BSTArray_dtor_Main_7(apArg1);
}
}   // namespace ns_ActiveSetForPlannerDirectControlActorDescription_dtor

// @f4 0x140d47d10
namespace ns_ActiveSetForStaticPathDescription_dtor {
extern uint64_t BSTSingletonExplicit_pInstanceS_26;

void BSTArray_dtor_Main_7(void*);
void BSTArray_dtor_Main_8(void*);

void ActiveSetForStaticPathDescription_dtor(void* apArg1)
{
    void* adjustedPtr = static_cast<uint8_t*>(apArg1) + 0x110;
    BSTSingletonExplicit_pInstanceS_26 = 0;
    BSTArray_dtor_Main_8(adjustedPtr);
    BSTArray_dtor_Main_7(apArg1);
}
}   // namespace ns_ActiveSetForStaticPathDescription_dtor

// @f4 0x140d47d40
namespace ns_ActorEquipManager_dtor {
extern "C" void BSTEventSource_ActorEquipManagerEvent_Event_dtor(void* arg1);

extern "C" {
    extern uint64_t BSTSingletonSDMBase_pinstanceS_71;
}

extern "C" void ActorEquipManager_dtor(void* self)
{

    BSTEventSource_ActorEquipManagerEvent_Event_dtor((uint8_t*)self + 8);
    BSTSingletonSDMBase_pinstanceS_71 = 0;
}
}   // namespace ns_ActorEquipManager_dtor

// @f4 0x140d47d80
namespace ns_BGSImpactManager_dtor {
void BSTArrayBase_dtor(void* base);
void BSTArrayHeapAllocator_dtor(void* allocator);

struct ItemArray : BSTArrayHeapAllocator {
    BSTArrayBase items;           // 0x10

    void Destroy()
    {
        if (data) {
            Deallocate();
            items.size = 0;
        }
        BSTArrayBase_dtor(&items);
        BSTArrayHeapAllocator_dtor(this);
    }
};

struct SoundSinks {
    void* footstepVtable;         // 0x00
    void* combatImpactVtable;     // 0x08
    void* collisionSoundVtable;   // 0x10
    uint8_t unk18[8];
    void* unk20;                  // 0x20
    ItemArray items;    // 0x28
};

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void* BSTSingletonSDMBase_pinstanceS_79;
extern void* BSTEventSink_BGSFootstepEvent_vftable[];
extern void* BSTEventSink_BGSCombatImpactEvent_vftable[];
extern void* BSTEventSink_BGSCollisionSoundEvent_vftable[];

void MemoryManager_UpdateInitState(uint64_t* manager, int* state);
void BSTList_Clear_Main(void** slot);

void BGSImpactManager_dtor(SoundSinks* sinks)
{
    sinks->items.Destroy();
    BSTList_Clear_Main(&sinks->unk20);
    void* block = sinks->unk20;
    if (block) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(block, false);
        sinks->unk20 = 0;
    }
    BSTSingletonSDMBase_pinstanceS_79 = 0;
    sinks->collisionSoundVtable = BSTEventSink_BGSCollisionSoundEvent_vftable;
    sinks->combatImpactVtable = BSTEventSink_BGSCombatImpactEvent_vftable;
    sinks->footstepVtable = BSTEventSink_BGSFootstepEvent_vftable;
}
}   // namespace ns_BGSImpactManager_dtor

// @f4 0x140d47e40
namespace ns_BGSInventoryInterface_dtor {
// Destructor of a singleton manager (class name unknown): shuts it down (ControlMap_ClearControlMap), destroys its array (+0x128)
// and its member at +0x110 (BSTArray_ControlMap_LinkedMapping_BSTArrayHeapAllocator_dtor), then the singleton base clears the instance pointer (BSTSingletonSDMBase_pinstanceS_49).

void BSTArrayBase_dtor(BSTArrayBase* base) throw();                     // ~BSTArrayBase
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator) throw();       // ~BSTArrayHeapAllocator

struct Manager;
extern Manager* BSTSingletonSDMBase_pinstanceS_49;   // the singleton instance

// src: modding community (BSTSingletonSDM-style base: forgets the instance when destroyed)
struct SingletonBase
{
    ~SingletonBase() throw() { BSTSingletonSDMBase_pinstanceS_49 = 0; }
};

struct FirstPart
{
    ~FirstPart() throw() { BSTEventSource_InventoryInterface_CountChangedEvent_dtor(); }
    void BSTEventSource_InventoryInterface_CountChangedEvent_dtor() throw();

    char unk00[0x58];
};

struct SecondPart
{
    ~SecondPart() throw() { BSTEventSource_InventoryInterface_FavoriteChangedEvent_dtor(); }
    void BSTEventSource_InventoryInterface_FavoriteChangedEvent_dtor() throw();

    char unk00[0x58];
};

struct PodArray
{
    ~PodArray() throw()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;   // 00
    BSTArrayBase base;                 // 10
};

struct Manager : SingletonBase
{
    ~Manager();

    void* unk00;                  // 00
    FirstPart first;     // 08
    SecondPart second;   // 60
    PodArray items;      // b8
};

Manager::~Manager()
{
}
}   // namespace ns_BGSInventoryInterface_dtor

// @f4 0x140d47eb0
namespace ns_BGSRangeFormationsSingleton_dtor {
struct Part18 { char data[0x30]; };
struct Part48 { char data[8]; };

void BSTScatterTableBase_dtor_Main_2(Part48* part) throw();
void BSTScatterTableBase_dtor_Main(Part18* part) throw();

struct Manager
{
    void BGSRangeFormationsSingleton_dtor();

    char pad00[0x18];
    Part18 part18;    // 0x18
    Part48 part48;    // 0x48
};

extern Manager* BSTSingletonSDMBase_pinstanceS_5;

// Shuts the manager down and clears the global instance pointer.
void Manager::BGSRangeFormationsSingleton_dtor()
{
    BSTScatterTableBase_dtor_Main_2(&part48);
    BSTScatterTableBase_dtor_Main(&part18);
    BSTSingletonSDMBase_pinstanceS_5 = 0;
}
}   // namespace ns_BGSRangeFormationsSingleton_dtor

// @f4 0x140d47ee0
namespace ns_BGSSceneFillerSingleton_dtor {
struct Array
{
    BSTArrayHeapAllocator allocator;    // 0x00
    BSTArrayBase base;                  // 0x10
};

struct ArrayOwner
{
    void* unknown00;                    // 0x00
    Array items;              // 0x08
};

extern void* BSTSingletonSDMBase_pinstanceS_93;

void BSTArrayBase_dtor(BSTArrayBase* base);                 // BSTArrayBase destructor (see BSTArray.h)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator destructor (see BSTArray.h)

// Tears down the owner's array and clears the singleton pointer BSTSingletonSDMBase_pinstanceS_93.
void BGSSceneFillerSingleton_dtor(ArrayOwner* owner)
{
    Array* items = &owner->items;
    if (items->allocator.data)
    {
        items->allocator.Deallocate();
        items->base.size = 0;
    }
    BSTArrayBase_dtor(&items->base);
    BSTArrayHeapAllocator_dtor(&items->allocator);
    BSTSingletonSDMBase_pinstanceS_93 = 0;
}
}   // namespace ns_BGSSceneFillerSingleton_dtor

// @f4 0x140d47f30
namespace ns_BSAudioInit_dtor {
// src: reasoned name
struct First {
    char unknown000[1];
};

struct Second {
    char unknown000[1];
};

// An object with members at +0x18 and +0x20.  src: reasoned name
struct Owner {
    char unknown000[0x18];
    First first;
    char unknown019[0x7];
    Second second;

    void BSAudioInit_dtor();
};

void BSFixedString_dtor(Second* second);
void BSFixedString_dtor(First* first);

// Tears the members down, last first.
void Owner::BSAudioInit_dtor()
{
    BSFixedString_dtor(&second);
    BSFixedString_dtor(&first);
}
}   // namespace ns_BSAudioInit_dtor

// @f4 0x140d47f60
namespace ns_BSInputEnableManager_dtor {
// src: symbol map (??1BSFixedString@@QEAA@XZ)
class BSFixedString
{
public:
    ~BSFixedString() throw();
    const char* data;
};

class BSTArrayHeapAllocator_dtor_ : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_dtor_() throw();
};

struct BSTArrayBase_dtor_ : public BSTArrayBase
{
    ~BSTArrayBase_dtor_() throw();
};

class FixedStringArray : public BSTArrayHeapAllocator_dtor_, public BSTArrayBase_dtor_
{
public:
    ~FixedStringArray() throw()
    {
        if (data)
        {
            uint32_t n = size;
            if (n != 0)
            {
                BSFixedString* e = (BSFixedString*)data;
                uint64_t i = n;
                do {
                    e->~BSFixedString();
                    ++e;
                    --i;
                } while (i != 0);
            }
            Deallocate();
            size = 0;
        }
    }
};

class PlainArray : public BSTArrayHeapAllocator_dtor_, public BSTArrayBase_dtor_
{
public:
    ~PlainArray() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

class CustomArray : public BSTArrayHeapAllocator_dtor_, public BSTArrayBase_dtor_
{
public:
    void BSTArray_Clear_Main_4(bool flag) throw();
    ~CustomArray() throw()
    {
        BSTArray_Clear_Main_4(true);
    }
};

struct PartA { ~PartA() throw(); };
struct PartB { ~PartB() throw(); };
struct PartC { ~PartC() throw(); };

extern void* BSTSingletonSDMBase_pinstanceS_20;

void BSTEventSource_InputEnableLayerDestroyedEvent_dtor(void* p) throw();
void BSTEventSource_OtherEventEnabledEvent_dtor(void* p) throw();
void BSTEventSource_UserEventEnabledEvent_dtor(void* p) throw();

struct Mgr
{
    char pad00[8];
    char partC[0x58];                       // 0x08
    char partB[0x58];                       // 0x60
    char partA[0x78];                       // 0xb8
    PlainArray plain;             // 0x130
    CustomArray custom;           // 0x148
    FixedStringArray names;       // 0x160

    void BSInputEnableManager_dtor();
};

void Mgr::BSInputEnableManager_dtor()
{
    names.~FixedStringArray();
    custom.~CustomArray();
    plain.~PlainArray();
    BSTEventSource_InputEnableLayerDestroyedEvent_dtor(partA);
    BSTEventSource_OtherEventEnabledEvent_dtor(partB);
    BSTEventSource_UserEventEnabledEvent_dtor(partC);
    BSTSingletonSDMBase_pinstanceS_20 = 0;
}
}   // namespace ns_BSInputEnableManager_dtor

// @f4 0x140d48060
namespace ns_BSPackedTaskQueue_dtor {
void* memset_2(void* destination, int value, size_t size); // memset (the statically linked CRT copy)

struct Reader;
void BSTCommonScrapHeapMessageQueue_BSPackedTask_dtor(Reader* reader);

struct Reader
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual bool ReadLine(char* buffer); // slot 4

    void BSPackedTaskQueue_dtor(); // skip to the end
};

void Reader::BSPackedTaskQueue_dtor()
{
    {
        char buffer[0x80];
        memset_2(buffer, 0, sizeof(buffer));
        while (ReadLine(buffer))
        {
        }
    }
    BSTCommonScrapHeapMessageQueue_BSPackedTask_dtor(this);
}
}   // namespace ns_BSPackedTaskQueue_dtor

// @f4 0x140d480d0
namespace ns_ConsoleLog_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

extern char* BSTSingletonSDMBase_pinstanceS_54;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void ConsoleLog_dtor(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x8));
    if (value1 != 0) {
        int value2 = MemoryManager_Instance_uiinitFence;
        if (value2 != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(value1, false);
        *reinterpret_cast<char**>((arg0 + 0x8)) = 0;
        BSTSingletonSDMBase_pinstanceS_54 = 0;
        return;
    }
    BSTSingletonSDMBase_pinstanceS_54 = 0;
}
}   // namespace ns_ConsoleLog_dtor

// @f4 0x140d48140
namespace ns_HelpMessageManager_Data_dtor {
void BSFixedString_dtor(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void HelpMessageManager_Data_dtor(char* arg0)
{
    BSFixedString_dtor((arg0 + 0x18));
    BSFixedString_dtor((arg0 + 0x10));
    BSFixedString_dtor((arg0 + 0x8));
}
}   // namespace ns_HelpMessageManager_Data_dtor

// @f4 0x140d48170
namespace ns_MovementControllerActiveSetDescription_Description_dtor {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
};

void BSFixedString_dtor(Object* obj);

void MovementControllerActiveSetDescription_Description_dtor(Object* obj)
{
    BSFixedString_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    BSFixedString_dtor(obj);
}
}   // namespace ns_MovementControllerActiveSetDescription_Description_dtor

// @f4 0x140d481b0
namespace ns_HUDSubtitleDisplayEvent_dtor {
void BSFixedStringCS_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void HUDSubtitleDisplayEvent_dtor(char* arg0)
{
    uint8_t value1 = *reinterpret_cast<uint8_t*>((arg0 + 0x10));
    if (value1 != 0) {
        BSFixedStringCS_dtor((arg0 + 0x8));
        BSFixedStringCS_dtor(arg0);
        *reinterpret_cast<uint8_t*>((arg0 + 0x10)) = 0;
    }
}
}   // namespace ns_HUDSubtitleDisplayEvent_dtor

// @f4 0x140d481e0
namespace ns_HelpMessageManager_dtor {
void BSTArray_HelpMessageManager_Data_BSTArrayHeapAllocator_dtor(char*);
extern char BSTEventSink_ControlsRemappedEvent_vftable[];
extern char* BSTSingletonSDMBase_pinstanceS_78;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void HelpMessageManager_dtor(char* arg0)
{
    BSTArray_HelpMessageManager_Data_BSTArrayHeapAllocator_dtor((arg0 + 0x20));
    *reinterpret_cast<char**>((arg0 + 0x10)) = BSTEventSink_ControlsRemappedEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_78 = 0;
}
}   // namespace ns_HelpMessageManager_dtor

// @f4 0x140d48220
namespace ns_BGSImpactManager_ImpactDebugDataManager_dtor {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void BGSImpactManager_ImpactDebugDataManager_dtor(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_BGSImpactManager_ImpactDebugDataManager_dtor

// @f4 0x140d48260
namespace ns_InitGameDataThread_dtor {
void BSThread_dtor(char*);
extern void* imp_CloseHandle;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void InitGameDataThread_dtor(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x50));
    reinterpret_cast<void (*)(char*)>(imp_CloseHandle)(value1);
    BSThread_dtor(arg0);
}
}   // namespace ns_InitGameDataThread_dtor

// @f4 0x140d48280
namespace ns_LoadedSetForHighActorDescription_dtor {
extern "C" {
    void BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_dtor(void* param);
    void BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_64_dtor(void* param);
}

extern "C" uint64_t BSTSingletonExplicit_pInstanceS_3;

void LoadedSetForHighActorDescription_dtor(void* param) {
    BSTSingletonExplicit_pInstanceS_3 = 0;
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_dtor((uint8_t*)param + 0x50);
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_64_dtor(param);
}
}   // namespace ns_LoadedSetForHighActorDescription_dtor

// @f4 0x140d482b0
namespace ns_LoadedSetForHighActorWithFlightDescription_dtor {
extern "C" {
    void BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_dtor(void* param);
    void BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_64_dtor(void* param);
}

extern "C" uint64_t BSTSingletonExplicit_pInstanceS_4;

void LoadedSetForHighActorWithFlightDescription_dtor(void* param) {
    BSTSingletonExplicit_pInstanceS_4 = 0;
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_dtor((uint8_t*)param + 0x50);
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_64_dtor(param);
}
}   // namespace ns_LoadedSetForHighActorWithFlightDescription_dtor

// @f4 0x140d482e0
namespace ns_LoadedSetForLowActorDescription_dtor {
extern "C" {
    void BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_dtor(void* param);
    void BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_64_dtor(void* param);
}

extern "C" uint64_t BSTSingletonExplicit_pInstanceS_5;

void LoadedSetForLowActorDescription_dtor(void* param) {
    BSTSingletonExplicit_pInstanceS_5 = 0;
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_dtor((uint8_t*)param + 0x50);
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_64_dtor(param);
}
}   // namespace ns_LoadedSetForLowActorDescription_dtor

// @f4 0x140d48310
namespace ns_LoadedSetForLowActorWithFlightDescription_dtor {
extern "C" {
    void BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_dtor(void* param);
    void BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_64_dtor(void* param);
}

extern "C" uint64_t BSTSingletonExplicit_pInstanceS_6;

void LoadedSetForLowActorWithFlightDescription_dtor(void* param) {
    BSTSingletonExplicit_pInstanceS_6 = 0;
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_dtor((uint8_t*)param + 0x50);
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_64_dtor(param);
}
}   // namespace ns_LoadedSetForLowActorWithFlightDescription_dtor

// @f4 0x140d48340
namespace ns_LooksMenuEventHelper_dtor {
extern "C" void BSTEventSource_LooksMenuEvent_dtor(void* arg1);

extern "C" {
    extern uint64_t BSTSingletonSDMBase_pinstanceS_255;
}

extern "C" void LooksMenuEventHelper_dtor(void* self)
{

    BSTEventSource_LooksMenuEvent_dtor((uint8_t*)self + 8);
    BSTSingletonSDMBase_pinstanceS_255 = 0;
}
}   // namespace ns_LooksMenuEventHelper_dtor

// @f4 0x140d48380
namespace ns_Explosion_Manager_dtor {
class PtrArr : public BSTArrayHeapAllocator, public BSTArrayBase {
};

struct Manager {
    uint8_t pad0[0x10];
    PtrArr listData;
    PtrArr TransientRefA;
};

extern void* BSTSingletonSDMBase_pinstanceS_262;
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayHeapAllocator_dtor(void*);

static inline void ClearArr(PtrArr* a)
{
    if (a->data != 0)
    {
        a->Deallocate();
        a->size = 0;
    }
}

static inline void DestroyArr(PtrArr* a)
{
    ClearArr(a);
    BSTArrayBase_dtor((BSTArrayBase*)a);
    BSTArrayHeapAllocator_dtor((BSTArrayHeapAllocator*)a);
}

void Explosion_Manager_dtor(Manager* apArg1)
{
    DestroyArr(&apArg1->TransientRefA);
    DestroyArr(&apArg1->listData);
    BSTSingletonSDMBase_pinstanceS_262 = 0;
}
}   // namespace ns_Explosion_Manager_dtor

// @f4 0x140d48400
namespace ns_Hazard_Manager_dtor {
// Hazard_Manager_dtor: tears down the given object, the one BSTSingletonSDMBase_pinstanceS_264 points to: destroys it in place (its array's block
// goes back to its allocator) and clears the pointer. The array uses include/ BSTArray.h; its base
// destructors (0x141b10fc0, 0x141b11250 in BSTArray.h's list) are called as placeholders; the object is a private
// stand-in in own words.

void BSTArrayBase_dtor(BSTArrayBase* base);                 // BSTArrayBase's destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator's destructor

struct HeapArray
{
    ~HeapArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ItemRegistry
{
    uint8_t unknown000[0x8];
    HeapArray items;
};

extern ItemRegistry* BSTSingletonSDMBase_pinstanceS_264;

void Hazard_Manager_dtor(ItemRegistry* registry)
{
    registry->~ItemRegistry();
    BSTSingletonSDMBase_pinstanceS_264 = 0;
}
}   // namespace ns_Hazard_Manager_dtor

// @f4 0x140d48450
namespace ns_NonActorMagicCaster_Manager_dtor {
// NonActorMagicCaster_Manager_dtor: tears down the given object, the one BSTSingletonSDMBase_pinstanceS_261 points to: destroys it in place (its array's block
// goes back to its allocator) and clears the pointer. The array uses include/ BSTArray.h; its base
// destructors (0x141b10fc0, 0x141b11250 in BSTArray.h's list) are called as placeholders; the object is a private
// stand-in in own words.

void BSTArrayBase_dtor(BSTArrayBase* base);                 // BSTArrayBase's destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator's destructor

struct HeapArray
{
    ~HeapArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ItemRegistry
{
    uint8_t unknown000[0x8];
    HeapArray items;
};

extern ItemRegistry* BSTSingletonSDMBase_pinstanceS_261;

void NonActorMagicCaster_Manager_dtor(ItemRegistry* registry)
{
    registry->~ItemRegistry();
    BSTSingletonSDMBase_pinstanceS_261 = 0;
}
}   // namespace ns_NonActorMagicCaster_Manager_dtor

// @f4 0x140d484c0
namespace ns_MovementControllerActiveSetDescription_dtor {
// MovementControllerActiveSetDescription_dtor: runs BSTArray_dtor_Main_8 on its part at +0x110, then BSTArray_dtor_Main_7 on itself.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00

    void BSTArray_dtor_Main_8();
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    Inner part;  // 110

    void BSTArray_dtor_Main_7();
    void MovementControllerActiveSetDescription_dtor();
};

void Object::MovementControllerActiveSetDescription_dtor()
{
    part.BSTArray_dtor_Main_8();
    BSTArray_dtor_Main_7();
}
}   // namespace ns_MovementControllerActiveSetDescription_dtor

// @f4 0x140d484f0
namespace ns_MovementControllerLoadedSetDescription_dtor {
extern "C" {
    void BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_dtor(void* param);
    void BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_64_dtor(void* param);
}

void MovementControllerLoadedSetDescription_dtor(void* self) {
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_dtor((uint8_t*)self + 0x50);
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_64_dtor(self);
}
}   // namespace ns_MovementControllerLoadedSetDescription_dtor

// @f4 0x140d48510
namespace ns_MovementControllerSetDescriptions_dtor {
void BSTArray_dtor_Main_7(void* storage);
void BSTArray_dtor_Main_8(void* storage);
void BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_dtor(void* storage);
void BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_64_dtor(void* storage);

struct StorageRegistry;
extern StorageRegistry* BSTSingletonSDMBase_pinstanceS_290;
extern void* BSTSingletonExplicit_pInstanceS_3;
extern void* BSTSingletonExplicit_pInstanceS_4;
extern void* BSTSingletonExplicit_pInstanceS_5;
extern void* BSTSingletonExplicit_pInstanceS_6;
extern void* BSTSingletonExplicit_pInstanceS_7;
extern void* BSTSingletonExplicit_pInstanceS_8;
extern void* BSTSingletonExplicit_pInstanceS_9;
extern void* BSTSingletonExplicit_pInstanceS_10;
extern void* BSTSingletonExplicit_pInstanceS_11;
extern void* BSTSingletonExplicit_pInstanceS_12;
extern void* BSTSingletonExplicit_pInstanceS_13;
extern void* BSTSingletonExplicit_pInstanceS_14;
extern void* BSTSingletonExplicit_pInstanceS_15;
extern void* BSTSingletonExplicit_pInstanceS_16;
extern void* BSTSingletonExplicit_pInstanceS_17;
extern void* BSTSingletonExplicit_pInstanceS_18;
extern void* BSTSingletonExplicit_pInstanceS_19;
extern void* BSTSingletonExplicit_pInstanceS_20;
extern void* BSTSingletonExplicit_pInstanceS_21;
extern void* BSTSingletonExplicit_pInstanceS_22;
extern void* BSTSingletonExplicit_pInstanceS_23;
extern void* BSTSingletonExplicit_pInstanceS_24;
extern void* BSTSingletonExplicit_pInstanceS_25;
extern void* BSTSingletonExplicit_pInstanceS_26;

struct SmallStoragePair {
    uint8_t first[0x50];
    uint8_t second[0x110];

    void Clear(void*& active) {
        active = 0;
        BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_dtor(second);
        BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_64_dtor(first);
    }
};

template<size_t TailSize>
struct LargeStoragePair {
    uint8_t first[0x110];
    uint8_t second[TailSize];

    void Clear(void*& active) {
        active = 0;
        BSTArray_dtor_Main_8(second);
        BSTArray_dtor_Main_7(first);
    }
};

struct StorageRegistry {
    uint8_t unknown00[8];
    SmallStoragePair small[4];
    LargeStoragePair<0x538> group4;
    LargeStoragePair<0x510> group5;
    LargeStoragePair<0x530> group6;
    LargeStoragePair<0x530> group7;
    LargeStoragePair<0x528> group8;
    LargeStoragePair<0x518> group9;
    LargeStoragePair<0x510> group10;
    LargeStoragePair<0x510> group11;
    LargeStoragePair<0x520> group12;
    LargeStoragePair<0x518> group13;
    LargeStoragePair<0x518> group14;
    LargeStoragePair<0x538> group15;
    LargeStoragePair<0x538> group16;
    LargeStoragePair<0x518> group17;
    LargeStoragePair<0x518> group18;
    LargeStoragePair<0x510> group19;
    LargeStoragePair<0x510> group20;
    LargeStoragePair<0x410> group21;
    LargeStoragePair<0x410> group22;
    LargeStoragePair<0x410> group23;
};

// src: clears the active storage pointers and releases both containers of each group in reverse order.
void ReleaseStorageGroups(StorageRegistry* registry) {
    registry->group23.Clear(BSTSingletonExplicit_pInstanceS_26);
    registry->group22.Clear(BSTSingletonExplicit_pInstanceS_25);
    registry->group21.Clear(BSTSingletonExplicit_pInstanceS_24);
    registry->group20.Clear(BSTSingletonExplicit_pInstanceS_23);
    registry->group19.Clear(BSTSingletonExplicit_pInstanceS_22);
    registry->group18.Clear(BSTSingletonExplicit_pInstanceS_21);
    registry->group17.Clear(BSTSingletonExplicit_pInstanceS_20);
    registry->group16.Clear(BSTSingletonExplicit_pInstanceS_19);
    registry->group15.Clear(BSTSingletonExplicit_pInstanceS_18);
    registry->group14.Clear(BSTSingletonExplicit_pInstanceS_17);
    registry->group13.Clear(BSTSingletonExplicit_pInstanceS_16);
    registry->group12.Clear(BSTSingletonExplicit_pInstanceS_15);
    registry->group11.Clear(BSTSingletonExplicit_pInstanceS_14);
    registry->group10.Clear(BSTSingletonExplicit_pInstanceS_13);
    registry->group9.Clear(BSTSingletonExplicit_pInstanceS_12);
    registry->group8.Clear(BSTSingletonExplicit_pInstanceS_11);
    registry->group7.Clear(BSTSingletonExplicit_pInstanceS_10);
    registry->group6.Clear(BSTSingletonExplicit_pInstanceS_9);
    registry->group5.Clear(BSTSingletonExplicit_pInstanceS_8);
    registry->group4.Clear(BSTSingletonExplicit_pInstanceS_7);
    registry->small[3].Clear(BSTSingletonExplicit_pInstanceS_6);
    registry->small[2].Clear(BSTSingletonExplicit_pInstanceS_5);
    registry->small[1].Clear(BSTSingletonExplicit_pInstanceS_4);
    registry->small[0].Clear(BSTSingletonExplicit_pInstanceS_3);
    BSTSingletonSDMBase_pinstanceS_290 = 0;
}
}   // namespace ns_MovementControllerSetDescriptions_dtor

// @f4 0x140d488d0
namespace ns_SubtitleManager_dtor {
struct Object;

struct Member8_Object
{
	char data[0x20];
};

struct Member28_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
	Member28_Object k28;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_38;
unsigned __int64 BSTValueEventSource_HUDSubtitleDisplayEvent_dtor(void*);
unsigned __int64 BSTArray_SubtitleInfo_BSTArrayHeapAllocator_dtor(void*);

void SubtitleManager_dtor(Object* apThis)
{
	unsigned __int64 r0 = BSTValueEventSource_HUDSubtitleDisplayEvent_dtor(&apThis->k28);
	unsigned __int64 v0 = r0;
	unsigned __int64 r1 = BSTArray_SubtitleInfo_BSTArrayHeapAllocator_dtor(&apThis->k8);
	unsigned __int64 v1 = r1;
	BSTSingletonSDMBase_pinstanceS_38 = 0;
}
}   // namespace ns_SubtitleManager_dtor

// @f4 0x140d48920
namespace ns_UISaveLoadManager_dtor {
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* objectInterface, void* value, void* data) throw();
void BSScaleformExternalTexture_dtor(void* value) throw();

// src: community, Scaleform GFx::Value; the managed bit lives in bit 6 of the type.
struct ScaleformValue_BSScaleformExternalTexture_dtor
{
    ~ScaleformValue_BSScaleformExternalTexture_dtor() throw() { BSScaleformExternalTexture_dtor(this); }
    void* objectInterface;
    uint32_t type;
    uint32_t pad0c;
    void* value;
};

struct ScaleformValueInline
{
    ~ScaleformValueInline() throw()
    {
        if (IsManaged())
        {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(objectInterface, this, value);
            objectInterface = 0;
        }
        type = 0;
    }
    bool IsManaged() const { return ((type >> 6) & 1) == 1; }
    void* objectInterface;
    uint32_t type;
    uint32_t pad0c;
    void* value;
};

extern class UISaveLoadManager* BSTSingletonSDMBase_pinstanceS_83;

struct Singleton
{
    ~Singleton() throw() { BSTSingletonSDMBase_pinstanceS_83 = 0; }
    void* unknown08;
};

// src: RTTI (class name)
class UISaveLoadManager : public Singleton
{
public:
    virtual ~UISaveLoadManager() throw();

    ScaleformValue_BSScaleformExternalTexture_dtor first;     // 0x10
    ScaleformValueInline second;            // 0x28
};

UISaveLoadManager::~UISaveLoadManager() throw()
{
}
}   // namespace ns_UISaveLoadManager_dtor

// @f4 0x140d48980
namespace ns_VMInitThread_dtor {
extern "C" {
    void* imp_CloseHandle[];
    void BSThread_dtor(void* self);
}

struct HandleContainer {
    uint8_t unk00[0x50];
    void* handle;
};

void VMInitThread_dtor(HandleContainer* self) {
    void* handle = self->handle;
    typedef int32_t (__stdcall *CloseHandleFunc)(void*);
    CloseHandleFunc CloseHandle = (CloseHandleFunc)imp_CloseHandle[0];

    CloseHandle(handle);
    BSThread_dtor(self);
}
}   // namespace ns_VMInitThread_dtor

// @f4 0x140d489a0
namespace ns_PlayerCharacter_operator_new {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* PlayerCharacter_operator_new(size_t bytes)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, bytes, 16, true);
}
}   // namespace ns_PlayerCharacter_operator_new

// @f4 0x140d489f0
namespace ns_NiPointer_BSParticleSystemManager_operator_assign {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_BSParticleSystemManager_operator_assign(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_BSParticleSystemManager_operator_assign

// @f4 0x140d48a30
namespace ns_NiPointer_SceneGraph_operator_assign {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_SceneGraph_operator_assign(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_SceneGraph_operator_assign

// @f4 0x140d48d10
namespace ns_FindStartingWorld_operator_call {
extern "C" void BSFixedString_ctor_void(void* self);
extern "C" void* BSFixedString_operator_shl(void* self, const char* str);
extern "C" void BSFixedString_dtor(void* self);

struct Cls {
    void* unk00;
    void* unk08;
};

struct BSFixedString {
    void* data;
};

extern "C" uint32_t FindStartingWorld_operator_call(Cls* self, void* obj)
{
    BSFixedString str;
    uint32_t result = 1;
    BSFixedString_ctor_void(&str);
    void** vtbl = *reinterpret_cast<void***>(obj);
    const char* name = reinterpret_cast<const char* (*)(void*)>(vtbl[0x1d0 / 8])(obj);
    BSFixedString_operator_shl(&str, name);
    if (str.data == self->unk08) {
        self->unk00 = obj;
        result = 0;
    }
    BSFixedString_dtor(&str);
    return result;
}
}   // namespace ns_FindStartingWorld_operator_call

// @f4 0x140d48d80
namespace ns_MessageMenuCallback_operator_call {
void MessageMenuManager_DisableCurrentWarningContext(char*);
extern char* BSTSingletonSDMBase_pinstanceS_39;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void MessageMenuCallback_operator_call(char* arg0, uint8_t arg1)
{
    if (arg1 == 2) {
        char* value1 = BSTSingletonSDMBase_pinstanceS_39;
        MessageMenuManager_DisableCurrentWarningContext(value1);
    }
}
}   // namespace ns_MessageMenuCallback_operator_call

// @f4 0x140d48da0
namespace ns_PlayerSleepWaitMovementControllerAdapter_SwitchToLoadedSetControllerFunctor_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object5;

struct Object
{
    Object2* m0;
};

struct Object2
{
    virtual void* unk0(int);
    int m8;
    uint8_t padc[0x11c];
    unsigned char m128;
};

struct Object3
{
    virtual void unk0();
    virtual void unk8();
    virtual void* unk10();
};

struct Object5
{
    virtual void unk0();
    virtual void* unk8();
    int m8;
};

struct Object4
{
    uint8_t pad0[0x20];
};

void* BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(void*, void*);
Object* Actor_QMovementControllerNPC(void*);
void* MovementControllerNPC_OnMoveToHigh(void*);

bool PlayerSleepWaitMovementControllerAdapter_SwitchToLoadedSetControllerFunctor_operator_call(void* apArg1, void* apArg2)
{
    Object4* tmp;
    tmp = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(apArg2, &tmp);
    if (tmp != 0)
    {
        Object* result2 = (Object*)Actor_QMovementControllerNPC(tmp);
        Object2* value4 = result2->m0;
        if (result2->m0 != 0)
        {
            void* value3 = result2->m0;
            _InterlockedIncrement((long*)&result2->m0->m8);
            value4 = (Object2*)value3;
        }
        if (value4 != 0)
        {
            MovementControllerNPC_OnMoveToHigh(value4);
            Object3* sub = (Object3*)&value4->m128;
            sub->unk10();
            if (_InterlockedDecrement((long*)&value4->m8) == 0)
            {
                value4->unk0(-1 + 2);
            }
        }
        Object5* sub2 = (Object5*)&tmp[1];
        long result6 = _InterlockedDecrement((long*)&sub2->m8);
        if ((result6 & 0x3ff) == 0)
        {
            sub2->unk8();
        }
    }
    return true;
}
}   // namespace ns_PlayerSleepWaitMovementControllerAdapter_SwitchToLoadedSetControllerFunctor_operator_call

// @f4 0x140d48e40
namespace ns_PlayerSleepWaitMovementControllerAdapter_SwitchToUnloadedSetControllerFunctor_operator_call {
void MovementControllerNPC_OnMoveToNotHigh(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t PlayerSleepWaitMovementControllerAdapter_SwitchToUnloadedSetControllerFunctor_operator_call(void* arg0, char* arg1)
{
    MovementControllerNPC_OnMoveToNotHigh(arg1);
    char* value2 = *reinterpret_cast<char**>((arg1 + 0x128));
    (*reinterpret_cast<void (***)(char*)>((arg1 + 0x128)))[2]((arg1 + 0x128));
    return 1;
}
}   // namespace ns_PlayerSleepWaitMovementControllerAdapter_SwitchToUnloadedSetControllerFunctor_operator_call

// @f4 0x140d48ef0
namespace ns_Scaleform_GFx_CharEvent_default_ctor_closure {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void Scaleform_GFx_CharEvent_default_ctor_closure(char* arg0)
{
    *reinterpret_cast<uint8_t*>((arg0 + 0x4)) = 0x0;
    *reinterpret_cast<uint32_t*>(arg0) = 0x1D;
    *reinterpret_cast<uint32_t*>((arg0 + 0x8)) = 0x0;
    *reinterpret_cast<uint8_t*>((arg0 + 0xC)) = 0x0;
}
}   // namespace ns_Scaleform_GFx_CharEvent_default_ctor_closure

// @f4 0x140d48f10
namespace ns_Scaleform_GFx_GamePadAnalogEvent_default_ctor_closure {
// Layout of the object this routine initializes.
struct InitObject {
    uint32_t kind;
    uint8_t state;
    uint32_t value;
    uint8_t flags;
    uint64_t handle;
};

// Initialize a freshly allocated object to its default state.
void Scaleform_GFx_GamePadAnalogEvent_default_ctor_closure(InitObject* self)
{
    uint8_t& state = self->state;
    state = 0;
    self->kind = 0x12;
    self->value = 0;
    self->flags = 0;
    self->handle = 0;
}
}   // namespace ns_Scaleform_GFx_GamePadAnalogEvent_default_ctor_closure

// @f4 0x140d48f30
namespace ns_Scaleform_GFx_KeyEvent_default_ctor_closure {
// src: REASONED initializes the selected object fields to their observed default values.
void InitializeFields4And0And8AndCAnd10And14(uint8_t* fields) {
    fields[4] = 0x0;
    *reinterpret_cast<uint32_t*>(fields + 0) = 0;
    *reinterpret_cast<uint32_t*>(fields + 8) = 0;
    fields[12] = 0;
    *reinterpret_cast<uint32_t*>(fields + 16) = 0;
    fields[20] = 0;
}
}   // namespace ns_Scaleform_GFx_KeyEvent_default_ctor_closure

// @f4 0x140d48f50
namespace ns_BSScrapHeapQueueElem_BSPackedTask_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSScrapHeapQueueElem_BSPackedTask_scalar_deleting_dtor(void* apArg1, unsigned char apArg2)
{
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
}   // namespace ns_BSScrapHeapQueueElem_BSPackedTask_scalar_deleting_dtor

// @f4 0x140d48fa0
namespace ns_BSTCommonMessageQueue_BSPackedTask_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct BSPackedTask;

// src: RTTI (BSTMessageQueue<BSPackedTask>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTMessageQueue
{
public:
	virtual ~BSTMessageQueue() {}

	void* BSTCommonMessageQueue_BSPackedTask_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTMessageQueue<BSPackedTask>::BSTCommonMessageQueue_BSPackedTask_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTMessageQueue::~BSTMessageQueue();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTCommonMessageQueue_BSPackedTask_scalar_deleting_dtor

// @f4 0x140d48ff0
namespace ns_BSTCommonScrapHeapMessageQueue_BSPackedTask_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTCommonScrapHeapMessageQueue_BSPackedTask_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTCommonScrapHeapMessageQueue_BSPackedTask_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSTCommonScrapHeapMessageQueue_BSPackedTask_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTCommonScrapHeapMessageQueue_BSPackedTask_scalar_deleting_dtor

// @f4 0x140d49050
namespace ns_BSTEventSink_BGSCollisionSoundEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct BGSCollisionSoundEvent;

// src: RTTI (BSTEventSink<BGSCollisionSoundEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_BGSCollisionSoundEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<BGSCollisionSoundEvent>::BSTEventSink_BGSCollisionSoundEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_BGSCollisionSoundEvent_scalar_deleting_dtor

// @f4 0x140d490a0
namespace ns_BSTEventSink_BGSCombatImpactEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct BGSCombatImpactEvent;

// src: RTTI (BSTEventSink<BGSCombatImpactEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_BGSCombatImpactEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<BGSCombatImpactEvent>::BSTEventSink_BGSCombatImpactEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_BGSCombatImpactEvent_scalar_deleting_dtor

// @f4 0x140d490f0
namespace ns_BSTEventSink_BGSFootstepEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct BGSFootstepEvent;

// src: RTTI (BSTEventSink<BGSFootstepEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_BGSFootstepEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<BGSFootstepEvent>::BSTEventSink_BGSFootstepEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_BGSFootstepEvent_scalar_deleting_dtor

// @f4 0x140d49140
namespace ns_BSTEventSink_TESSleepStartEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESSleepStartEvent;

// src: RTTI (BSTEventSink<TESSleepStartEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_TESSleepStartEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<TESSleepStartEvent>::BSTEventSink_TESSleepStartEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_TESSleepStartEvent_scalar_deleting_dtor

// @f4 0x140d49190
namespace ns_BSTEventSink_TESSleepStopEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESSleepStopEvent;

// src: RTTI (BSTEventSink<TESSleepStopEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_TESSleepStopEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<TESSleepStopEvent>::BSTEventSink_TESSleepStopEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_TESSleepStopEvent_scalar_deleting_dtor

// @f4 0x140d491e0
namespace ns_BSTEventSink_TESWaitStartEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESWaitStartEvent;

// src: RTTI (BSTEventSink<TESWaitStartEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_TESWaitStartEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<TESWaitStartEvent>::BSTEventSink_TESWaitStartEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_TESWaitStartEvent_scalar_deleting_dtor

// @f4 0x140d49230
namespace ns_BSTEventSink_TESWaitStopEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESWaitStopEvent;

// src: RTTI (BSTEventSink<TESWaitStopEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_TESWaitStopEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<TESWaitStopEvent>::BSTEventSink_TESWaitStopEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_TESWaitStopEvent_scalar_deleting_dtor

// @f4 0x140d49280
namespace ns_BSTEventSink_scalar_deleting_dtor_Main {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class HUDSubtitleDisplayEvent;

template <class TEvent> class BSTEventSink;

template <class T> class BSTValueRequestEvent;

// src: RTTI (.?AV?$BSTEventSink@V?$BSTValueRequestEvent@VHUDSubtitleDisplayEvent@@@@@@)
template <>
class BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>* object, unsigned int flags)
{
    object->BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_scalar_deleting_dtor_Main

// @f4 0x140d492d0
namespace ns_BSTMessageQueue_BSPackedTask_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct BSPackedTask;

// src: RTTI (BSTMessageQueue<BSPackedTask>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTMessageQueue
{
public:
	virtual ~BSTMessageQueue() {}

	void* BSTMessageQueue_BSPackedTask_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTMessageQueue<BSPackedTask>::BSTMessageQueue_BSPackedTask_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTMessageQueue::~BSTMessageQueue();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTMessageQueue_BSPackedTask_scalar_deleting_dtor

// @f4 0x140d49320
namespace ns_BSTSmartPointer_scalar_deleting_dtor_Main {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
int BSInputEnableLayer_DecRef(void*, int);

Object* BSTSmartPointer_scalar_deleting_dtor_Main(Object* apArg1, int apArg2)
{
    void* value = apArg1->m0;
    if (apArg1->m0 != 0 && (BSInputEnableLayer_DecRef(apArg1->m0, apArg2)) == 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value, 0);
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
}   // namespace ns_BSTSmartPointer_scalar_deleting_dtor_Main

// @f4 0x140d493c0
namespace ns_BSTValueEventSource_HUDSubtitleDisplayEvent_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTValueEventSource_HUDSubtitleDisplayEvent_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTValueEventSource_HUDSubtitleDisplayEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSTValueEventSource_HUDSubtitleDisplayEvent_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTValueEventSource_HUDSubtitleDisplayEvent_scalar_deleting_dtor

// @f4 0x140d49420
namespace ns_SettingT_RegSettingCollection_scalar_deleting_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2(void*);
};

extern Object2* SettingT_RegSettingCollection_pCollection;
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char SettingT_RegSettingCollection_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* SettingT_RegSettingCollection_InitCollection(Object*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* Setting_dtor(void*);

void* SettingT_RegSettingCollection_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = SettingT_RegSettingCollection_vftable;
    SettingT_RegSettingCollection_InitCollection(apArg1, apArg2);
    SettingT_RegSettingCollection_pCollection->vf2(apArg1);
    Setting_dtor(apArg1);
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
}   // namespace ns_SettingT_RegSettingCollection_scalar_deleting_dtor

// @f4 0x140d494a0
namespace ns_ActorEquipManager_scalar_deleting_dtor {
extern "C" void BSTEventSource_ActorEquipManagerEvent_Event_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" uint64_t BSTSingletonSDMBase_pinstanceS_71;

extern "C" void* ActorEquipManager_scalar_deleting_dtor(void* self, uint32_t flags)
{
    BSTEventSource_ActorEquipManagerEvent_Event_dtor(static_cast<uint8_t*>(self) + 8);
    BSTSingletonSDMBase_pinstanceS_71 = 0;
    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_ActorEquipManager_scalar_deleting_dtor

// @f4 0x140d49510
namespace ns_AnimationObjects_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void AnimationObjects_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* AnimationObjects_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    AnimationObjects_dtor(apArg1, apArg2);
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
}   // namespace ns_AnimationObjects_scalar_deleting_dtor

// @f4 0x140d49570
namespace ns_AttractionObjectLOSManager_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void AttractionObjectLOSManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* AttractionObjectLOSManager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    AttractionObjectLOSManager_dtor(apArg1, apArg2);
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
}   // namespace ns_AttractionObjectLOSManager_scalar_deleting_dtor

// @f4 0x140d495d0
namespace ns_BGSAIOperationsMeter_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_92;
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSAIOperationsMeter_scalar_deleting_dtor(void* apArg1, unsigned char apArg2)
{
    BSTSingletonSDMBase_pinstanceS_92 = 0;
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
}   // namespace ns_BGSAIOperationsMeter_scalar_deleting_dtor

// @f4 0x140d49620
namespace ns_BGSDecalManager_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSDecalManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSDecalManager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BGSDecalManager_dtor(apArg1, apArg2);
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
}   // namespace ns_BGSDecalManager_scalar_deleting_dtor

// @f4 0x140d49680
namespace ns_BGSDismembermentManager_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSDismembermentManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSDismembermentManager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BGSDismembermentManager_dtor(apArg1, apArg2);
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
}   // namespace ns_BGSDismembermentManager_scalar_deleting_dtor

// @f4 0x140d496e0
namespace ns_BGSGrassManager_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSGrassManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSGrassManager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BGSGrassManager_dtor(apArg1, apArg2);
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
}   // namespace ns_BGSGrassManager_scalar_deleting_dtor

// @f4 0x140d49740
namespace ns_BGSImpactManager_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSImpactManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSImpactManager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BGSImpactManager_dtor(apArg1, apArg2);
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
}   // namespace ns_BGSImpactManager_scalar_deleting_dtor

// @f4 0x140d497a0
namespace ns_BGSInventoryInterface_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSInventoryInterface_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSInventoryInterface_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BGSInventoryInterface_dtor(apArg1, apArg2);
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
}   // namespace ns_BGSInventoryInterface_scalar_deleting_dtor

// @f4 0x140d49800
namespace ns_BGSRangeFormationsSingleton_scalar_deleting_dtor {
extern "C" void BSTScatterTableBase_dtor_Main_2(void* self);
extern "C" void BSTScatterTableBase_dtor_Main(void* self);
extern "C" void MemoryManager_UpdateInitState(void* self, void* a);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* BSTSingletonSDMBase_pinstanceS_5;
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

extern "C" void* BGSRangeFormationsSingleton_scalar_deleting_dtor(void* self, int flags)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    BSTScatterTableBase_dtor_Main_2(p + 0x48);
    BSTScatterTableBase_dtor_Main(p + 0x18);
    BSTSingletonSDMBase_pinstanceS_5 = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BGSRangeFormationsSingleton_scalar_deleting_dtor

// @f4 0x140d49870
namespace ns_BGSSceneFillerSingleton_scalar_deleting_dtor {
void BSTArrayBase_dtor(void* base);
void BSTArrayHeapAllocator_dtor(void* allocator);

struct ItemArray : BSTArrayHeapAllocator {
    BSTArrayBase items;

    void Destroy()
    {
        if (data) {
            Deallocate();
            items.size = 0;
        }
        BSTArrayBase_dtor(&items);
        BSTArrayHeapAllocator_dtor(this);
    }
};

struct TargetObject {
    void* unk00;
    ItemArray items;
};

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t BSTSingletonSDMBase_pinstanceS_93;

void MemoryManager_UpdateInitState(uint64_t* manager, int* state);

TargetObject* BGSSceneFillerSingleton_scalar_deleting_dtor(TargetObject* object, int flags)
{
    object->items.Destroy();
    BSTSingletonSDMBase_pinstanceS_93 = 0;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(object, false);
    }

    return object;
}
}   // namespace ns_BGSSceneFillerSingleton_scalar_deleting_dtor

// @f4 0x140d49900
namespace ns_BSFaceGenManager_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSFaceGenManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSFaceGenManager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSFaceGenManager_dtor(apArg1, apArg2);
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
}   // namespace ns_BSFaceGenManager_scalar_deleting_dtor

// @f4 0x140d49960
namespace ns_BSGFxEventBuffer_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_284;
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSGFxEventBuffer_scalar_deleting_dtor(void* apArg1, unsigned char apArg2)
{
    BSTSingletonSDMBase_pinstanceS_284 = 0;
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
}   // namespace ns_BSGFxEventBuffer_scalar_deleting_dtor

// @f4 0x140d499b0
namespace ns_BSInputDeviceManager_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSInputDeviceManager_dtor(void*, int);

void* BSInputDeviceManager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSInputDeviceManager_dtor(apArg1, apArg2);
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
}   // namespace ns_BSInputDeviceManager_scalar_deleting_dtor

// @f4 0x140d49a10
namespace ns_BSInputEnableManager_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSInputEnableManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSInputEnableManager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSInputEnableManager_dtor(apArg1, apArg2);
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
}   // namespace ns_BSInputEnableManager_scalar_deleting_dtor

// @f4 0x140d49a70
namespace ns_BSMaterialManager_scalar_deleting_dtor {
struct MemoryManager;
struct PhysicsObject;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSMaterialManager_dtor(PhysicsObject* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct PhysicsObject
{
    PhysicsObject* BSMaterialManager_scalar_deleting_dtor(uint32_t flags);
};

PhysicsObject* PhysicsObject::BSMaterialManager_scalar_deleting_dtor(uint32_t flags)
{
    BSMaterialManager_dtor(this);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSMaterialManager_scalar_deleting_dtor

// @f4 0x140d49ad0
namespace ns_BSResourceReloadManager_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSResourceReloadManager_dtor(void*, int);

void* BSResourceReloadManager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSResourceReloadManager_dtor(apArg1, apArg2);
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
}   // namespace ns_BSResourceReloadManager_scalar_deleting_dtor

// @f4 0x140d49b30
namespace ns_BSThreadStagesManager_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSThreadStagesManager_dtor(void*, int);

void* BSThreadStagesManager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSThreadStagesManager_dtor(apArg1, apArg2);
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
}   // namespace ns_BSThreadStagesManager_scalar_deleting_dtor

// @f4 0x140d49b90
namespace ns_BSTreeManager_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTreeManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTreeManager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSTreeManager_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTreeManager_scalar_deleting_dtor

// @f4 0x140d49bf0
namespace ns_BackgroundScreenModel_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BackgroundScreenModel_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BackgroundScreenModel_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BackgroundScreenModel_dtor(apArg1, apArg2);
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
}   // namespace ns_BackgroundScreenModel_scalar_deleting_dtor

// @f4 0x140d49c50
namespace ns_Calendar_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void Calendar_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* Calendar_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Calendar_dtor(apArg1, apArg2);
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
}   // namespace ns_Calendar_scalar_deleting_dtor

// @f4 0x140d49cb0
namespace ns_CharacterCollisionMessagePlayerAdapter_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct PositionPlayerEvent;

// src: RTTI (BSTEventSink<PositionPlayerEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* CharacterCollisionMessagePlayerAdapter_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<PositionPlayerEvent>::CharacterCollisionMessagePlayerAdapter_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_CharacterCollisionMessagePlayerAdapter_scalar_deleting_dtor

// @f4 0x140d49d00
namespace ns_CombatManager_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatManager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatManager_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatManager_scalar_deleting_dtor

// @f4 0x140d49d60
namespace ns_ConsoleLog_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void ConsoleLog_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* ConsoleLog_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    ConsoleLog_dtor(apArg1, apArg2);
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
}   // namespace ns_ConsoleLog_scalar_deleting_dtor

// @f4 0x140d49dc0
namespace ns_ControlMap_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void ControlMap_dtor(void*, int);

void* ControlMap_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    ControlMap_dtor(apArg1, apArg2);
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
}   // namespace ns_ControlMap_scalar_deleting_dtor

// @f4 0x140d49e20
namespace ns_HelpMessageManager_Data_scalar_deleting_dtor {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    unsigned char m18; // +0x18
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);

void* HelpMessageManager_Data_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    BSFixedString_dtor(&apArg1->m18);
    BSFixedString_dtor(&apArg1->m10);
    BSFixedString_dtor(&apArg1->m8);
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
}   // namespace ns_HelpMessageManager_Data_scalar_deleting_dtor

// @f4 0x140d49e90
namespace ns_MovementControllerActiveSetDescription_Description_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void BSFixedString_dtor(void* ptr);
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

void* MovementControllerActiveSetDescription_Description_scalar_deleting_dtor(uint8_t* self, uint32_t flags) {
    BSFixedString_dtor(self + 8);
    BSFixedString_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_MovementControllerActiveSetDescription_Description_scalar_deleting_dtor

// @f4 0x140d49f00
namespace ns_DoorObstacleAdapter_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESOpenCloseEvent;

// src: RTTI (BSTEventSink<TESOpenCloseEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* DoorObstacleAdapter_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<TESOpenCloseEvent>::DoorObstacleAdapter_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_DoorObstacleAdapter_scalar_deleting_dtor

// @f4 0x140d49f50
namespace ns_DynamicNavmesh_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void DynamicNavmesh_dtor(void*, int);

void* DynamicNavmesh_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    DynamicNavmesh_dtor(apArg1, apArg2);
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
}   // namespace ns_DynamicNavmesh_scalar_deleting_dtor

// @f4 0x140d49fb0
namespace ns_FileFinder_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void FileFinder_dtor(void*, int);

void* FileFinder_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    FileFinder_dtor(apArg1, apArg2);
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
}   // namespace ns_FileFinder_scalar_deleting_dtor

// @f4 0x140d4a010
namespace ns_HelpMessageManager_scalar_deleting_dtor {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    uint8_t pad18[0x8];
    unsigned char m20; // +0x20
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSTEventSink_ControlsRemappedEvent_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_78;
void* BSTArray_HelpMessageManager_Data_BSTArrayHeapAllocator_dtor(void*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* HelpMessageManager_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    BSTArray_HelpMessageManager_Data_BSTArrayHeapAllocator_dtor(&apArg1->m20, apArg2);
    apArg1->m10 = BSTEventSink_ControlsRemappedEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_78 = 0;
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
}   // namespace ns_HelpMessageManager_scalar_deleting_dtor

// @f4 0x140d4a080
namespace ns_IMovementControllerNPCFunctor_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void IMovementControllerNPCFunctor_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* IMovementControllerNPCFunctor_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    IMovementControllerNPCFunctor_dtor(apArg1, apArg2);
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
}   // namespace ns_IMovementControllerNPCFunctor_scalar_deleting_dtor

// @f4 0x140d4a0e0
namespace ns_BSTreeManager_IQueryCullingCamera_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVIQueryCullingCamera@BSTreeManager@@)
namespace BSTreeManager {
    class IQueryCullingCamera {
    public:
        virtual ~IQueryCullingCamera() {}
    };
}

// src: RTTI (slot 0 of BSTreeManager::IQueryCullingCamera's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTreeManager::IQueryCullingCamera* object, unsigned int flags)
{
    object->BSTreeManager::IQueryCullingCamera::~IQueryCullingCamera();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTreeManager_IQueryCullingCamera_scalar_deleting_dtor

// @f4 0x140d4a130
namespace ns_InitGameDataThread_scalar_deleting_dtor {
struct Object;

struct Object
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern "C" __declspec(dllimport) void* __stdcall CloseHandle(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSThread_dtor(void*);

void* InitGameDataThread_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    CloseHandle(apArg1->m50);
    BSThread_dtor(apArg1);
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
}   // namespace ns_InitGameDataThread_scalar_deleting_dtor

// @f4 0x140d4a1a0
namespace ns_LooksMenuEventHelper_scalar_deleting_dtor {
extern "C" void BSTEventSource_LooksMenuEvent_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" uint64_t BSTSingletonSDMBase_pinstanceS_255;

extern "C" void* LooksMenuEventHelper_scalar_deleting_dtor(void* self, uint32_t flags)
{
    BSTEventSource_LooksMenuEvent_dtor(static_cast<uint8_t*>(self) + 8);
    BSTSingletonSDMBase_pinstanceS_255 = 0;
    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_LooksMenuEventHelper_scalar_deleting_dtor

// @f4 0x140d4a210
namespace ns_Main_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void Main_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* Main_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Main_dtor(apArg1, apArg2);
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
}   // namespace ns_Main_scalar_deleting_dtor

// @f4 0x140d4a270
namespace ns_MainCullingCamera_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

extern char BSTreeManager_IQueryCullingCamera_vftable[];
extern char* BSTSingletonSDMBase_pinstanceS_292;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* MainCullingCamera_scalar_deleting_dtor(char* arg0, uint8_t arg1)
{
    BSTSingletonSDMBase_pinstanceS_292 = 0;
    *reinterpret_cast<char**>(arg0) = BSTreeManager_IQueryCullingCamera_vftable;
    if ((arg1 & 1) != 0) {
        int value1 = MemoryManager_Instance_uiinitFence;
        if (value1 != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(arg0, false);
    }
    return arg0;
}
}   // namespace ns_MainCullingCamera_scalar_deleting_dtor

// @f4 0x140d4a2d0
namespace ns_Explosion_Manager_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void Explosion_Manager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* Explosion_Manager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Explosion_Manager_dtor(apArg1, apArg2);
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
}   // namespace ns_Explosion_Manager_scalar_deleting_dtor

// @f4 0x140d4a330
namespace ns_Hazard_Manager_scalar_deleting_dtor {
void BSTArrayBase_dtor(void* base);
void BSTArrayHeapAllocator_dtor(void* allocator);

struct ItemArray : BSTArrayHeapAllocator {
    BSTArrayBase items;

    void Destroy()
    {
        if (data) {
            Deallocate();
            items.size = 0;
        }
        BSTArrayBase_dtor(&items);
        BSTArrayHeapAllocator_dtor(this);
    }
};

struct Object {
    uint64_t unk00;
    ItemArray array;
};

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t BSTSingletonSDMBase_pinstanceS_264;

void MemoryManager_UpdateInitState(uint64_t* manager, int* state);

Object* Hazard_Manager_scalar_deleting_dtor(Object* object, int flags)
{
    object->array.Destroy();
    BSTSingletonSDMBase_pinstanceS_264 = 0;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(object, false);
    }

    return object;
}
}   // namespace ns_Hazard_Manager_scalar_deleting_dtor

// @f4 0x140d4a3c0
namespace ns_NonActorMagicCaster_Manager_scalar_deleting_dtor {
extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void* BSTSingletonSDMBase_pinstanceS_261;

void BSTArrayBase_dtor(void* base);
void BSTArrayHeapAllocator_dtor(void* allocator);
void MemoryManager_UpdateInitState(uint64_t* manager, int* state);

struct ArrayHolder : BSTArrayHeapAllocator {
    BSTArrayBase items;

    void Destroy()
    {
        if (data) {
            Deallocate();
            items.size = 0;
        }
        BSTArrayBase_dtor(&items);
        BSTArrayHeapAllocator_dtor(this);
    }
};

struct Owner {
    void* unk00;
    ArrayHolder array;
};

Owner* NonActorMagicCaster_Manager_scalar_deleting_dtor(Owner* owner, int flags)
{
    owner->array.Destroy();

    BSTSingletonSDMBase_pinstanceS_261 = 0;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(owner, false);
    }

    return owner;
}
}   // namespace ns_NonActorMagicCaster_Manager_scalar_deleting_dtor

// @f4 0x140d4a450
namespace ns_Projectile_Manager_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void Projectile_Manager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* Projectile_Manager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Projectile_Manager_dtor(apArg1, apArg2);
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
}   // namespace ns_Projectile_Manager_scalar_deleting_dtor

// @f4 0x140d4a4b0
namespace ns_MenuControls_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MenuControls_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* MenuControls_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    MenuControls_dtor(apArg1, apArg2);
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
}   // namespace ns_MenuControls_scalar_deleting_dtor

// @f4 0x140d4a510
namespace ns_MessageMenuCallback_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IMessageBoxCallback, vtable slot 0 is its scalar deleting destructor)
class IMessageBoxCallback
{
public:
	virtual ~IMessageBoxCallback() {}

	void* MessageMenuCallback_scalar_deleting_dtor(unsigned int flags);
};

void* IMessageBoxCallback::MessageMenuCallback_scalar_deleting_dtor(unsigned int flags)
{
	this->IMessageBoxCallback::~IMessageBoxCallback();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_MessageMenuCallback_scalar_deleting_dtor

// @f4 0x140d4a560
namespace ns_MessageMenuManager_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MessageMenuManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* MessageMenuManager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    MessageMenuManager_dtor(apArg1, apArg2);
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
}   // namespace ns_MessageMenuManager_scalar_deleting_dtor

// @f4 0x140d4a5c0
namespace ns_MovementAvoidBoxEventAdapter_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct PositionPlayerEvent;

// src: RTTI (BSTEventSink<PositionPlayerEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* MovementAvoidBoxEventAdapter_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<PositionPlayerEvent>::MovementAvoidBoxEventAdapter_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_MovementAvoidBoxEventAdapter_scalar_deleting_dtor

// @f4 0x140d4a610
namespace ns_MovementAvoidBoxManager_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void MovementAvoidBoxManager_dtor(void*, int);

void* MovementAvoidBoxManager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    MovementAvoidBoxManager_dtor(apArg1, apArg2);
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
}   // namespace ns_MovementAvoidBoxManager_scalar_deleting_dtor

// @f4 0x140d4a670
namespace ns_MovementControllerSetDescriptions_scalar_deleting_dtor {
extern void MovementControllerSetDescriptions_dtor(void *thisPtr);                          // MovementControllerSetDescriptions::~MovementControllerSetDescriptions  // src: PDB 1.10.155
extern void MemoryManager_UpdateInitState(void *cbuffer, void *initFence);          // MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void MemoryManager_Deallocate(void *cbuffer, void *ptr, bool zero);     // MemoryManager::Deallocate  // src: PDB 1.10.155

extern unsigned char MemoryManager_Instance_cbuffer[];   // MemoryManager cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;      // MemoryManager initFence

// MovementControllerSetDescriptions::`scalar deleting destructor'  // src: PDB 1.10.155
void *MovementControllerSetDescriptions_scalar_deleting_dtor(void *thisPtr, int shouldDeallocate)
{
    MovementControllerSetDescriptions_dtor(thisPtr);

    if (shouldDeallocate & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, thisPtr, false);
    }

    return thisPtr;
}
}   // namespace ns_MovementControllerSetDescriptions_scalar_deleting_dtor

// @f4 0x140d4a6d0
namespace ns_MovementNavmeshBoundsManager_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void MovementNavmeshBoundsManager_dtor(void*, int);

void* MovementNavmeshBoundsManager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    MovementNavmeshBoundsManager_dtor(apArg1, apArg2);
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
}   // namespace ns_MovementNavmeshBoundsManager_scalar_deleting_dtor

// @f4 0x140d4a730
namespace ns_NavMeshObstacleManager_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void NavMeshObstacleManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* NavMeshObstacleManager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NavMeshObstacleManager_dtor(apArg1, apArg2);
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
}   // namespace ns_NavMeshObstacleManager_scalar_deleting_dtor

// @f4 0x140d4a790
namespace ns_PathManagerPositionPlayerAdapter_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

struct PositionPlayerEvent;
struct TESSleepStartEvent;
struct TESSleepStopEvent;
struct TESWaitStartEvent;
struct TESWaitStopEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UPositionPlayerEvent@@@@)
template <>
class BSTEventSink<PositionPlayerEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AV?$BSTEventSink@UTESSleepStartEvent@@@@)
template <>
class BSTEventSink<TESSleepStartEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AV?$BSTEventSink@UTESSleepStopEvent@@@@)
template <>
class BSTEventSink<TESSleepStopEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AV?$BSTEventSink@UTESWaitStartEvent@@@@)
template <>
class BSTEventSink<TESWaitStartEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AV?$BSTEventSink@UTESWaitStopEvent@@@@)
template <>
class BSTEventSink<TESWaitStopEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AVPathManagerPositionPlayerAdapter@@ and its base classes, in vtable order)
class PathManagerPositionPlayerAdapter : public BSTEventSink<PositionPlayerEvent>, public BSTEventSink<TESSleepStartEvent>, public BSTEventSink<TESSleepStopEvent>, public BSTEventSink<TESWaitStartEvent>, public BSTEventSink<TESWaitStopEvent> {
public:
    virtual ~PathManagerPositionPlayerAdapter() {}
};

// src: RTTI (slot 0 of PathManagerPositionPlayerAdapter's vtable: its scalar deleting destructor, written out). Runs the destructor chain, which
// only restores the five base vtables, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PathManagerPositionPlayerAdapter* object, unsigned int flags)
{
    object->PathManagerPositionPlayerAdapter::~PathManagerPositionPlayerAdapter();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_PathManagerPositionPlayerAdapter_scalar_deleting_dtor

// @f4 0x140d4a810
namespace ns_PipboyDataManager_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void PipboyDataManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* PipboyDataManager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    PipboyDataManager_dtor(apArg1, apArg2);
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
}   // namespace ns_PipboyDataManager_scalar_deleting_dtor

// @f4 0x140d4a870
namespace ns_PlayerSleepWaitMovementControllerAdapter_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

struct PositionPlayerEvent;
struct TESSleepStartEvent;
struct TESSleepStopEvent;
struct TESWaitStartEvent;
struct TESWaitStopEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UPositionPlayerEvent@@@@)
template <>
class BSTEventSink<PositionPlayerEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AV?$BSTEventSink@UTESSleepStartEvent@@@@)
template <>
class BSTEventSink<TESSleepStartEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AV?$BSTEventSink@UTESSleepStopEvent@@@@)
template <>
class BSTEventSink<TESSleepStopEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AV?$BSTEventSink@UTESWaitStartEvent@@@@)
template <>
class BSTEventSink<TESWaitStartEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AV?$BSTEventSink@UTESWaitStopEvent@@@@)
template <>
class BSTEventSink<TESWaitStopEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AVPlayerSleepWaitMovementControllerAdapter@@ and its base classes, in vtable order)
class PlayerSleepWaitMovementControllerAdapter : public BSTEventSink<TESSleepStartEvent>, public BSTEventSink<TESSleepStopEvent>, public BSTEventSink<TESWaitStartEvent>, public BSTEventSink<TESWaitStopEvent>, public BSTEventSink<PositionPlayerEvent> {
public:
    virtual ~PlayerSleepWaitMovementControllerAdapter() {}
};

// src: RTTI (slot 0 of PlayerSleepWaitMovementControllerAdapter's vtable: its scalar deleting destructor, written out). Runs the destructor chain, which
// only restores the five base vtables, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PlayerSleepWaitMovementControllerAdapter* object, unsigned int flags)
{
    object->PlayerSleepWaitMovementControllerAdapter::~PlayerSleepWaitMovementControllerAdapter();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_PlayerSleepWaitMovementControllerAdapter_scalar_deleting_dtor

// @f4 0x140d4a8f0
namespace ns_RegSettingCollection_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void SettingCollectionList_Setting_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* RegSettingCollection_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    SettingCollectionList_Setting_dtor(apArg1, apArg2);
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
}   // namespace ns_RegSettingCollection_scalar_deleting_dtor

// @f4 0x140d4a950
namespace ns_SubtitleInfo_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedStringCS_dtor(void*, int);

void* SubtitleInfo_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSFixedStringCS_dtor((char*)apArg1 + 8, apArg2);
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
}   // namespace ns_SubtitleInfo_scalar_deleting_dtor

// @f4 0x140d4a9b0
namespace ns_SubtitleManager_scalar_deleting_dtor {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x1f];
    unsigned char m28; // +0x28
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_38;
void* BSTArray_SubtitleInfo_BSTArrayHeapAllocator_dtor(void*);
void* BSTValueEventSource_HUDSubtitleDisplayEvent_dtor(void*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* SubtitleManager_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    BSTValueEventSource_HUDSubtitleDisplayEvent_dtor(&apArg1->m28, apArg2);
    BSTArray_SubtitleInfo_BSTArrayHeapAllocator_dtor(&apArg1->m8);
    BSTSingletonSDMBase_pinstanceS_38 = 0;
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
}   // namespace ns_SubtitleManager_scalar_deleting_dtor

// @f4 0x140d4aa20
namespace ns_PlayerSleepWaitMovementControllerAdapter_SwitchToUnloadedSetControllerFunctor_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void IMovementControllerNPCFunctor_dtor(void* object);

namespace PlayerSleepWaitMovementControllerAdapter
{
// src: RTTI (PlayerSleepWaitMovementControllerAdapter::SwitchToUnloadedSetControllerFunctor, vtable slot 0 is its scalar deleting destructor)
	class SwitchToUnloadedSetControllerFunctor
	{
	public:
		virtual ~SwitchToUnloadedSetControllerFunctor() { IMovementControllerNPCFunctor_dtor(this); }

		void* PlayerSleepWaitMovementControllerAdapter_SwitchToUnloadedSetControllerFunctor_scalar_deleting_dtor(unsigned int flags);
	};

	void* SwitchToUnloadedSetControllerFunctor::PlayerSleepWaitMovementControllerAdapter_SwitchToUnloadedSetControllerFunctor_scalar_deleting_dtor(unsigned int flags)
	{
		this->SwitchToUnloadedSetControllerFunctor::~SwitchToUnloadedSetControllerFunctor();
		if (flags & 1) {
			if (MemoryManager_Instance_uiinitFence != 2)
				MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
			MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
		}
		return this;
	}
}
}   // namespace ns_PlayerSleepWaitMovementControllerAdapter_SwitchToUnloadedSetControllerFunctor_scalar_deleting_dtor

// @f4 0x140d4aa80
namespace ns_TESPageCache_scalar_deleting_dtor {
struct MemoryManager;
struct SharedResourceOwner;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* object, bool aligned);
void TESPageCache_dtor(SharedResourceOwner* function);

struct SharedResourceOwner
{
    SharedResourceOwner* TESPageCache_scalar_deleting_dtor(uint32_t deleteFlags);
};

SharedResourceOwner* SharedResourceOwner::TESPageCache_scalar_deleting_dtor(uint32_t deleteFlags)
{
    TESPageCache_dtor(this);
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }

    return this;
}
}   // namespace ns_TESPageCache_scalar_deleting_dtor

// @f4 0x140d4aae0
namespace ns_UI3DSceneManager_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void UI3DSceneManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* UI3DSceneManager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    UI3DSceneManager_dtor(apArg1, apArg2);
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
}   // namespace ns_UI3DSceneManager_scalar_deleting_dtor

// @f4 0x140d4ab40
namespace ns_UIMessageQueue_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void UIMessageQueue_dtor(void*, int);

void* UIMessageQueue_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    UIMessageQueue_dtor(apArg1, apArg2);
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
}   // namespace ns_UIMessageQueue_scalar_deleting_dtor

// @f4 0x140d4aba0
namespace ns_UISaveLoadManager_scalar_deleting_dtor {
namespace Scaleform
{
namespace GFx
{
class Value
{
public:
    class ObjectInterface
    {
    public:
        void ObjectRelease(Value* value, void* object);
    };

    bool IsManaged() const { return ((type >> 6) & 1) != 0; }

    void Reset()
    {
        if (IsManaged())
        {
            objectInterface->ObjectRelease(this, object);
            objectInterface = 0;
        }
        type = 0;
    }

    ObjectInterface* objectInterface;
    uint32_t type;
    void* object;
};
}
}

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern const void* const UISaveLoadManager_vftable[];

class MemoryManager
{
public:
    static MemoryManager* GetInstance()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* object, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

class BSScaleformExternalTexture
{
public:
    ~BSScaleformExternalTexture();

private:
    uint64_t textureState[3];
};

class UISaveLoadManager;
extern UISaveLoadManager* BSTSingletonSDMBase_pinstanceS_83;

class UISaveLoadManager
{
public:
    void* Destroy(unsigned int flags);

private:
    const void* const* managerVtable;
    uint64_t singletonBase;
    BSScaleformExternalTexture ScreenshotTexture;
    Scaleform::GFx::Value SaveLoadEntryList;
};

// src: PC_PDB_2019 0x140d4aba0 (UISaveLoadManager scalar deleting destructor)
void* UISaveLoadManager::Destroy(unsigned int flags)
{
    managerVtable = UISaveLoadManager_vftable;
    SaveLoadEntryList.Reset();
    ScreenshotTexture.~BSScaleformExternalTexture();
    BSTSingletonSDMBase_pinstanceS_83 = 0;

    if ((flags & 1) != 0)
        MemoryManager::GetInstance()->Deallocate(this, false);

    return this;
}
}   // namespace ns_UISaveLoadManager_scalar_deleting_dtor

// @f4 0x140d4ac50
namespace ns_VMInitThread_scalar_deleting_dtor {
typedef void* Handle;
extern "C" __declspec(dllimport) int CloseHandle(Handle handle);

struct CriticalSection
{
    void* debugInfo;
    int32_t lockCount;
    int32_t recursionCount;
    Handle owningThread;
    Handle lockSemaphore;
    size_t spinCount;
};

struct ThreadState
{
    const void* vtable;
    CriticalSection handleLock;
    Handle threadHandle;
    uint32_t threadId;
    uint32_t affinityMask;
    const char* name;
    bool running;
};

struct WorkerThread : ThreadState
{
    Handle wakeEvent;
};

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSThread_dtor(ThreadState* thread);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

WorkerThread* VMInitThread_scalar_deleting_dtor(WorkerThread* worker, uint32_t deleteFlags)
{
    CloseHandle(worker->wakeEvent);
    BSThread_dtor(worker);
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, worker, false);
    }
    return worker;
}
}   // namespace ns_VMInitThread_scalar_deleting_dtor

// @f4 0x140d4ace0
namespace ns_BSTArray_BSTEventSink_BGSFootstepEvent_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_BGSFootstepEvent_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_BGSFootstepEvent_BSTArrayHeapAllocator_Add

// @f4 0x140d4ad40
namespace ns_BSTArray_BSTEventSink_MainStatus_StageEvent_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_MainStatus_StageEvent_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_MainStatus_StageEvent_BSTArrayHeapAllocator_Add

// @f4 0x140d4ada0
namespace ns_BSTArray_BSTPoint2_int_BSTPointDefaultOps_int_BSScrapArrayAllocator_Add {
// BSTPoint2<int,BSTPointDefaultOps<int>>
struct BSTPoint2IntBSTPointDefaultOpsInt {
    BSTPoint2IntBSTPointDefaultOpsInt(const BSTPoint2IntBSTPointDefaultOpsInt& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint32_t value0;
    uint32_t value1;
};
class ScrapHeap;

// BSTArray<BSTPoint2<int,BSTPointDefaultOps<int>>, BSScrapArrayAllocator>
struct BSTPoint2IntBSTPointDefaultOpsIntArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(const BSTPoint2IntBSTPointDefaultOpsInt& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSTPoint2IntBSTPointDefaultOpsIntArrayScrap::Add(const BSTPoint2IntBSTPointDefaultOpsInt& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTPoint2IntBSTPointDefaultOpsInt));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTPoint2IntBSTPointDefaultOpsInt*>(data)[index]) BSTPoint2IntBSTPointDefaultOpsInt(item);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTPoint2_int_BSTPointDefaultOps_int_BSScrapArrayAllocator_Add

// @f4 0x140d4ae10
namespace ns_BSTObjectArena_Add_Main {
void* BSTObjectArena_Reserve_Main_2(void*, void*);

int BSTObjectArena_Add_Main(void* apArg1, void* apArg2)
{
    void* result = BSTObjectArena_Reserve_Main_2(apArg1, apArg2);
    if (result != 0)
    {
        *(int*)result = *(int*)apArg2;
    }
    int value = *(int*)((uint8_t*)apArg1 + 0x38);
    value--;
    return value;
}
}   // namespace ns_BSTObjectArena_Add_Main

// @f4 0x140d4ae40
namespace ns_BSTObjectArena_Add_Main_2 {
void* BSTObjectArena_Reserve_Main_2(void*, void*);

int BSTObjectArena_Add_Main_2(void* apArg1, void* apArg2)
{
    void* result = BSTObjectArena_Reserve_Main_2(apArg1, apArg2);
    if (result != 0)
    {
        *(int*)result = *(int*)apArg2;
    }
    int value = *(int*)((uint8_t*)apArg1 + 0x38);
    value--;
    return value;
}
}   // namespace ns_BSTObjectArena_Add_Main_2

// @f4 0x140d4ae90
namespace ns_BSTArray_AddUninitialized_Main {
struct BSTEventSinkBGSFootstepEvent;  // BSTEventSink<BGSFootstepEvent>

// BSTArray<BSTEventSink<BGSFootstepEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSFootstepEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBGSFootstepEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBGSFootstepEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_Main

// @f4 0x140d4aed0
namespace ns_BSTArray_AddUninitialized_Main_2 {
struct BSTEventSinkMainStatus_StageEvent;  // BSTEventSink<MainStatus::StageEvent>

// BSTArray<BSTEventSink<MainStatus::StageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMainStatus_StageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkMainStatus_StageEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkMainStatus_StageEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_Main_2

// @f4 0x140d4af10
namespace ns_BSTArray_AddUninitialized_Main_3 {
struct BSTTupleFloatBSPointerHandleActorBSUntypedPointerHandle215;  // BSTTuple<float,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>>

// BSTArray<BSTTuple<float,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>>, BSTArrayHeapAllocator>
struct BSTTupleFloatBSPointerHandleActorBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleFloatBSPointerHandleActorBSUntypedPointerHandle215Array::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTTuple<float,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_Main_3

// @f4 0x140d4af50
namespace ns_BSTArray_AddUninitialized_Main_4 {
struct BSTPoint2IntBSTPointDefaultOpsInt;  // BSTPoint2<int,BSTPointDefaultOps<int>>
class ScrapHeap;

// BSTArray<BSTPoint2<int,BSTPointDefaultOps<int>>, BSScrapArrayAllocator>
struct BSTPoint2IntBSTPointDefaultOpsIntArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTPoint2IntBSTPointDefaultOpsIntArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTPoint2<int,BSTPointDefaultOps<int>>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_Main_4

// @f4 0x140d4af90
namespace ns_BSFlattenedBoneTree_AdjustBonesWorldTranslate {
struct Vec3 {
    float x, y, z;
    void Add(const float* d) {
        x += d[0];
        y += d[1];
        z += d[2];
    }
};

struct Elem {
    char pad[0x70];
    Vec3 pos;
    char pad2[0xa0 - 0x7c];
};

struct Owner {
    char pad[0x140];
    int count;
    int pad2;
    Elem* elems;

    void BSFlattenedBoneTree_AdjustBonesWorldTranslate(const float* delta);
};

void Owner::BSFlattenedBoneTree_AdjustBonesWorldTranslate(const float* delta) {
    for (int i = 0; i < count; ++i) {
        Elem* e = &elems[i];
        e->pos.Add(delta);
    }
}
}   // namespace ns_BSFlattenedBoneTree_AdjustBonesWorldTranslate

// @f4 0x140d4b000
namespace ns_BSCopyFile {
extern "C" __declspec(dllimport) int __stdcall CopyFileA(const char*, const char*, int);

// src: PC_PDB_2019 0x140d4b000
int BSCopyFile(const char* apExistingFileNameC, const char* apNewFileNameC, int abFailIfExists)
{
    return CopyFileA(apExistingFileNameC, apNewFileNameC, abFailIfExists);
}
}   // namespace ns_BSCopyFile

// @f4 0x140d4b010
namespace ns_BSFindWindow {
struct HWND__;
extern "C" __declspec(dllimport) HWND__* __stdcall FindWindowA(const char*, const char*);

// src: PC_PDB_2019 0x140d4b010
HWND__* BSFindWindow(const char* apClassNameC, const char* apWindowNameC)
{
    return FindWindowA(apClassNameC, apWindowNameC);
}
}   // namespace ns_BSFindWindow

// @f4 0x140d4b020
namespace ns_BSGetDriveType {
extern "C" __declspec(dllimport) unsigned int __stdcall GetDriveTypeA(const char*);

// src: reasoned from GetDriveTypeA and PC_PDB_2019 BSGetDriveType
unsigned int BSGetDriveTypeA(const char* apRootPathNameC)
{
    return GetDriveTypeA(apRootPathNameC);
}
}   // namespace ns_BSGetDriveType

// @f4 0x140d4b030
namespace ns_BSGetLogicalDriveStrings {
extern "C" __declspec(dllimport) unsigned long __stdcall GetLogicalDriveStringsA(unsigned long, char*);

// src: PC_PDB_2019 0x140d4b030
unsigned long BSGetLogicalDriveStrings(unsigned long auiBufferLength, char* apBuffer)
{
    return GetLogicalDriveStringsA(auiBufferLength, apBuffer);
}
}   // namespace ns_BSGetLogicalDriveStrings

// @f4 0x140d4b040
namespace ns_BSIsDebuggerPresent {
extern "C" __declspec(dllimport) int __stdcall IsDebuggerPresent(void);

// Returns whether a debugger is attached.
bool BSIsDebuggerPresent()
{
    return IsDebuggerPresent() == 1;
}
}   // namespace ns_BSIsDebuggerPresent

// @f4 0x140d4b070
namespace ns_BSTObjectArena_Begin_Main_2 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_Begin_Main(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_Begin_Main_2

// @f4 0x140d4b0e0
namespace ns_BSTObjectArena_Begin_Main_3 {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary80(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x80) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x80);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace ns_BSTObjectArena_Begin_Main_3

// @f4 0x140d4b150
namespace ns_BSTValueEventSource_HUDSubtitleDisplayEvent_BroadcastEvent {
extern "C" {
    void __fastcall BSFixedStringCS_ctor_BSFixedString(void* dst, const void* src); // BSFixedStringCS copy ctor
    void __fastcall BSFixedStringCS_dtor(void* s); // BSFixedStringCS dtor
    void* __fastcall BSTGlobalEvent_EventSource_HUDSubtitleDisplayEvent_ctor(void* mem, void* arg); // EventSource<HUDSubtitleDisplayEvent> ctor
    void __fastcall BSTEventSource_HUDSubtitleDisplayEvent_Notify(void* src, const void* ev); // Notify

    extern void* BSTSingletonSDMBase_pinstanceS_252;
    extern uint8_t* BSTSingletonSDMBase_pinstanceS_8;
    extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_150[];
}

struct BSFixedStringCS {
    const char* data;
    inline BSFixedStringCS(const BSFixedStringCS& o) { BSFixedStringCS_ctor_BSFixedString(this, &o); }
    inline ~BSFixedStringCS() { BSFixedStringCS_dtor(this); }
};

struct SubtitleData {
    BSFixedStringCS s1;
    BSFixedStringCS s2;
};

struct OptionalSubtitle {
    uint8_t buf[sizeof(SubtitleData)];
    bool bSet;
    uint8_t unk[7];

    inline SubtitleData* ptr() { return reinterpret_cast<SubtitleData*>(buf); }
    inline ~OptionalSubtitle() {
        if (bSet) {
            ptr()->~SubtitleData();
        }
    }
};

struct SubtitleSource {
    uint64_t unk0;
    SubtitleData m_08;
    uint8_t m_18;
    uint8_t unk1[7];
    BSSpinLock m_20;

    inline void* GetEventSource() {
        if (!BSTSingletonSDMBase_pinstanceS_252) {
            BSTSingletonSDMBase_pinstanceS_252 = BSTGlobalEvent_EventSource_HUDSubtitleDisplayEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_150, BSTSingletonSDMBase_pinstanceS_8 + 0x10);
        }
        return BSTSingletonSDMBase_pinstanceS_252;
    }

    void BroadcastEvent();
};

// src: PC_PDB_2019 0x140d4b150
void SubtitleSource::BroadcastEvent() {
    BSAutoLock<BSSpinLock> guard(m_20);
    if (m_18) {
        OptionalSubtitle ev;
        ev.bSet = false;
        new (ev.ptr()) SubtitleData(m_08);
        ev.bSet = true;
        void* src = GetEventSource();
        BSTEventSource_HUDSubtitleDisplayEvent_Notify(static_cast<uint8_t*>(src) + 0x10, &ev);
    } else {
        OptionalSubtitle ev;
        ev.bSet = false;
        void* src = GetEventSource();
        BSTEventSource_HUDSubtitleDisplayEvent_Notify(static_cast<uint8_t*>(src) + 0x10, &ev);
    }
}
}   // namespace ns_BSTValueEventSource_HUDSubtitleDisplayEvent_BroadcastEvent

// @f4 0x140d4b2c0
namespace ns_BSTArray_Clear_Main {
struct BSTEventSinkActorEquipManagerEvent_Event;  // BSTEventSink<ActorEquipManagerEvent::Event>

// BSTArray<BSTEventSink<ActorEquipManagerEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorEquipManagerEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkActorEquipManagerEvent_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_Main

// @f4 0x140d4b2f0
namespace ns_BSTArray_BSTEventSink_MainStatus_StageEvent_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkMainStatus_StageEvent;  // BSTEventSink<MainStatus::StageEvent>

// BSTArray<BSTEventSink<MainStatus::StageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMainStatus_StageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkMainStatus_StageEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_MainStatus_StageEvent_BSTArrayHeapAllocator_Clear

// @f4 0x140d4b320
namespace ns_BSTArray_Clear_Main_2 {
struct BSTEventSinkInputEnableLayerDestroyedEvent;  // BSTEventSink<InputEnableLayerDestroyedEvent>

// BSTArray<BSTEventSink<InputEnableLayerDestroyedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInputEnableLayerDestroyedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkInputEnableLayerDestroyedEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_Main_2

// @f4 0x140d4b350
namespace ns_BSTArray_BSTEventSink_OtherEventEnabledEvent_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkOtherEventEnabledEvent;  // BSTEventSink<OtherEventEnabledEvent>

// BSTArray<BSTEventSink<OtherEventEnabledEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkOtherEventEnabledEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkOtherEventEnabledEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_OtherEventEnabledEvent_BSTArrayHeapAllocator_Clear

// @f4 0x140d4b380
namespace ns_BSTArray_BSTEventSink_UserEventEnabledEvent_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkUserEventEnabledEvent;  // BSTEventSink<UserEventEnabledEvent>

// BSTArray<BSTEventSink<UserEventEnabledEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkUserEventEnabledEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkUserEventEnabledEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_UserEventEnabledEvent_BSTArrayHeapAllocator_Clear

// @f4 0x140d4b3b0
namespace ns_BSTArray_Clear_Main_3 {
struct BSTTupleFloatBSPointerHandleActorBSUntypedPointerHandle215;  // BSTTuple<float,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>>

// BSTArray<BSTTuple<float,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>>, BSTArrayHeapAllocator>
struct BSTTupleFloatBSPointerHandleActorBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleFloatBSPointerHandleActorBSUntypedPointerHandle215Array::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_Main_3

// @f4 0x140d4b3e0
namespace ns_BSTArray_Clear_Main_4 {
struct BSFixedString_dtor_
{
	~BSFixedString_dtor_() throw();
	const char* data;
};

struct Pair
{
	BSFixedString_dtor_ first;      // 0x00
	BSFixedString_dtor_ second;     // 0x08
	char pad[0x10];
};

// Heap block or inline storage for 8 elements (bit 31 of the capacity word = inline).
struct SmallAllocator
{
	void* GetData() { return (capacity >> 31) ? (void*)&storage : storage.heap; }

	uint32_t capacity;                      // 0x00
	uint32_t pad04;
	union {
		void* heap;                         // 0x08
		char local[0x100];
	} storage;
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator* self) throw();

template <class T>
struct SmallArray : public SmallAllocator, public BSTArrayBase
{
	T* data() { return (T*)GetData(); }
	void BSTArray_Clear_Main(bool freeStorage);
};

template <class T>
void SmallArray<T>::BSTArray_Clear_Main(bool freeStorage)
{
	if (data())
	{
		uint32_t count = size;
		T* items = data();
		for (uint32_t i = 0; i < count; ++i)
			items[i].~T();
		if (freeStorage)
			BSTSmallArrayHeapAllocatorCore_Deallocate(this);
		size = 0;
	}
}

template struct SmallArray<Pair>;
}   // namespace ns_BSTArray_Clear_Main_4

// @f4 0x140d4b500
namespace ns_BSTArray_SubtitleInfo_BSTArrayHeapAllocator_Clear {
extern "C" void BSFixedStringCS_dtor(void* member);

struct _140d4b500_Elem {
    uint8_t pad00[0x8];
    uint8_t member[0x18];
    ~_140d4b500_Elem() { BSFixedStringCS_dtor(member); }
};

struct _ElementArray_140d4b500 : BSTArrayHeapAllocator, BSTArrayBase {
    static __forceinline void DestroyItems(_140d4b500_Elem* p, uint32_t count) {
        for (size_t i = count; i > 0; --i) {
            p->~_140d4b500_Elem();
            ++p;
        }
    }

    void ClearElements(bool dealloc);
};

// Destroys all array elements via BSFixedStringCS_dtor and optionally frees the buffer.
// src: reasoned name
void _ElementArray_140d4b500::ClearElements(bool dealloc) {
    if (data) {
        if (size) {
            DestroyItems((_140d4b500_Elem*)data, size);
        }
        if (dealloc) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_SubtitleInfo_BSTArrayHeapAllocator_Clear

// @f4 0x140d4b570
namespace ns_BSTArray_Explosion_Manager_TransientRefData_BSTArrayHeapAllocator_Clear {
struct Explosion_Manager_TransientRefData;  // Explosion::Manager::TransientRefData

// BSTArray<Explosion::Manager::TransientRefData, BSTArrayHeapAllocator>
struct Explosion_Manager_TransientRefDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void Explosion_Manager_TransientRefDataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Explosion_Manager_TransientRefData_BSTArrayHeapAllocator_Clear

// @f4 0x140d4b5a0
namespace ns_BSTArray_Clear_Main_6 {
struct BSPointerHandleExplosionBSUntypedPointerHandle215;  // BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5>>

// BSTArray<BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleExplosionBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSPointerHandleExplosionBSUntypedPointerHandle215Array::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_Main_6

// @f4 0x140d4b5d0
namespace ns_BSTArray_Clear_Main_7 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_Main_3(bool enable);
};

void NiCamera::BSTArray_Clear_Main_3(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_Clear_Main_7

// @f4 0x140d4b600
namespace ns_BSTArray_Clear_Main_8 {
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);
extern void MemoryManager_UpdateInitState(uint64_t, uint64_t);
extern void BSTArrayHeapAllocator_Deallocate(uint64_t);
extern uint32_t BSInputEnableLayer_DecRef(uint64_t);

void BSTArray_Clear_Main_4(int64_t *argument1,char argument2)
{
  int64_t value1;
  int value2;
  int64_t *value3;
  uint64_t value4;

  value3 = (int64_t *)*argument1;
  if (value3 != (int64_t *)0x0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value4 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        value1 = *value3;
        if ((value1 != 0) && (value2 = BSInputEnableLayer_DecRef((uint64_t)(value1)), value2 == 0)) {
          if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState((uint64_t)(MemoryManager_Instance_cbuffer), (uint64_t)(&MemoryManager_Instance_uiinitFence));
          }
          MemoryManager_Deallocate((uint64_t)(MemoryManager_Instance_cbuffer), (uint64_t)(value1), (uint64_t)(0));
        }
        value3 = value3 + 1;
        value4 = value4 - 1;
      } while (value4 != 0);
    }
    if (argument2 != '\0') {
      BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1));
    }
    *(uint32_t *)(argument1 + 2) = 0;
  }
  return;
}
}   // namespace ns_BSTArray_Clear_Main_8

// @f4 0x140d4b6b0
namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_Clear {
extern "C" {
void BSFixedString_dtor(void* elem);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* arr);
}

struct _Elem_140d4b6b0 {
    uint8_t raw[0x8];
    ~_Elem_140d4b6b0() { BSFixedString_dtor(this); }
};

struct _SmallArr_140d4b6b0 {
    uint32_t cap : 31;
    uint32_t local : 1;
    uint32_t pad04;
    union {
        void* heapPtr;
        uint8_t inlineBuf[0x100];
    };
    uint32_t size;

    _Elem_140d4b6b0* Data() {
        return local ? (_Elem_140d4b6b0*)inlineBuf : (_Elem_140d4b6b0*)heapPtr;
    }

    static __forceinline void DestroyItems(_Elem_140d4b6b0* p, uint32_t count) {
        for (size_t i = count; i > 0; --i) {
            p->~_Elem_140d4b6b0();
            ++p;
        }
    }

    void ClearElements(bool freeMem);
};

// Destroys elements in inline-or-heap small array storage and optionally frees buffer.
// src: reasoned name
void _SmallArr_140d4b6b0::ClearElements(bool freeMem) {
    if (Data()) {
        uint32_t n = size;
        _Elem_140d4b6b0* p = Data();
        if (n) {
            DestroyItems(p, n);
        }
        if (freeMem) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_256_Clear

// @f4 0x140d4b740
namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_64_Clear {
class BSFixedString_dtor_
{
public:
    ~BSFixedString_dtor_() throw();
    const char* data;
};

struct SmallArray
{
    uint32_t flags;                 // 0x00: bit 31 = elements are stored inline
    uint32_t pad04;
    BSFixedString_dtor_* storage;   // 0x08: pointer, or the inline elements
    char pad10[0x48 - 0x10];
    uint32_t size;                  // 0x48

    void BSTSmallArrayHeapAllocatorCore_Deallocate() throw();
    void BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_64_Clear(bool freeMemory) throw();
};

void SmallArray::BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_64_Clear(bool freeMemory) throw()
{
    uint32_t local = flags >> 31;
    BSFixedString_dtor_* first = local ? (BSFixedString_dtor_*)&storage : storage;
    if (first)
    {
        uint32_t count = size;
        BSFixedString_dtor_* it = local ? (BSFixedString_dtor_*)&storage : storage;
        for (uint32_t i = 0; i < count; ++i)
            it[i].~BSFixedString_dtor_();
        if (freeMemory)
            BSTSmallArrayHeapAllocatorCore_Deallocate();
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_64_Clear

// @f4 0x140d4b7c0
namespace ns_BSTArray_HelpMessageManager_Data_BSTArrayHeapAllocator_Clear {
void BSFixedString_dtor(uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);

void BSTArray_HelpMessageManager_Data_BSTArrayHeapAllocator_Clear(int64_t *argument1,char argument2)

{
  int64_t value1;
  uint64_t value2;

  if (*argument1 != 0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value1 = *argument1 + 0x10;
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        BSFixedString_dtor((uint64_t)(value1 + 8));
        BSFixedString_dtor((uint64_t)(value1));
        BSFixedString_dtor((uint64_t)(value1 + -8));
        value1 = value1 + 0x40;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    if (argument2 != '\0') {
      BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1));
    }
    *(uint32_t *)(argument1 + 2) = 0;
  }
  return;
}
}   // namespace ns_BSTArray_HelpMessageManager_Data_BSTArrayHeapAllocator_Clear

// @f4 0x140d4b840
namespace ns_BSTArray_BSInputEnableManager_EnableLayer_BSTArrayHeapAllocator_Clear {
struct BSInputEnableManager_EnableLayer;  // BSInputEnableManager::EnableLayer

// BSTArray<BSInputEnableManager::EnableLayer, BSTArrayHeapAllocator>
struct BSInputEnableManager_EnableLayerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSInputEnableManager_EnableLayerArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSInputEnableManager_EnableLayer_BSTArrayHeapAllocator_Clear

// @f4 0x140d4b870
namespace ns_BSTHashMapBase_Clear_Main {
// src: reasoned name — releases the embedded block and frees the tracked node list.
// Stand-in for a node of the linked list owned by the block.
struct DisposeNode {
    char reserved[0x40];
    DisposeNode* next;   // +0x40
};

// Stand-in for the block embedded in the owner at offset +8.
struct DisposeBlock {
    uint32_t count;          // +0
    uint32_t reserved04;
    void* recycler;          // +8, in/out pointer consumed by the release helper
    DisposeNode* head;       // +0x10, head of the node list
};

struct DisposeOwner {
    uint32_t reserved0;
    DisposeBlock block;      // +8
};

void BSTBTreePolicy_ClearNode_BGSProcedureRange(void* context, void** inOut, void* state, bool flag);
void BSTObjectArenaHeapAlloc_Deallocate(void* context, void* node);

void ReleaseDisposeBlock(DisposeOwner* owner, bool flag)
{
    DisposeBlock* block = &owner->block;
    uint32_t state;
    BSTBTreePolicy_ClearNode_BGSProcedureRange(block, &block->recycler, &state, flag);
    if (flag) {
        DisposeNode* node = block->head;
        while (node) {
            DisposeNode* old = node;
            node = node->next;
            BSTObjectArenaHeapAlloc_Deallocate(block, old);
        }
    }
    block->count = 0;
}
}   // namespace ns_BSTHashMapBase_Clear_Main

// @f4 0x140d4b8e0
namespace ns_BSTList_Clear_Main {
struct MemoryPool;

struct ListNode
{
    ListNode* next;
    ListNode* prev;
};

struct ListOwner
{
    ListNode* head;
};

void MemoryManager_UpdateInitState(MemoryPool* pool, int* initState);
void MemoryManager_Deallocate(MemoryPool* pool, void* memory, int flags);

extern MemoryPool MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSTList_Clear_Main(ListOwner* owner)
{
    if (owner->head != NULL)
    {
        ListNode* node = owner->head->next;
        while (node != owner->head)
        {
            ListNode* next = node->next;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
            node = next;
        }
        owner->head->prev = owner->head;
        owner->head->next = owner->head;
    }
}
}   // namespace ns_BSTList_Clear_Main

// @f4 0x140d4b960
namespace ns_BSTObjectArena_Clear_Main {
struct Block {
    void* items[32];
    Block* next;
};

struct BlockList {
    uint64_t field_00;
    Block* head;
    Block** headSlot;
    Block* current;
    Block* freeList;
    void** field_28;
    void** cursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(BlockList* list, Block* block);

inline void DiscardBlock(BlockList* list, Block* block, Block* next, bool release)
{
    if (block == list->current) {
        list->field_28 = 0;
        list->cursor = 0;
        list->headSlot = &list->head;
        list->current = 0;
    } else {
        list->cursor = reinterpret_cast<void**>(next);
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(list, block);
    } else {
        block->next = list->freeList;
        list->freeList = list->head;
    }
    list->head = next;
}

// Releases the chained blocks of a list, optionally freeing them.
void BSTObjectArena_Clear_Main(BlockList* list, bool release)
{
    if (list->count != 0) {
        do {
            Block* block = list->head;
            list->cursor += 1;
            if (list->cursor >= block->items + 32)
                DiscardBlock(list, block, block->next, release);
            --list->count;
        } while (list->count != 0);
    }
    if (list->head != 0) {
        do {
            DiscardBlock(list, list->head, list->head->next, release);
        } while (list->head != 0);
    }
    list->current = 0;
    list->field_28 = 0;
    list->cursor = 0;
    list->headSlot = &list->head;
    if (release) {
        while (list->freeList != 0) {
            Block* next = list->freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(list, list->freeList);
            list->freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_Main
