// Functions of game/misc/JobListManager in the original source (src: PDB 1.10.155).
#define BSTARRAYCTORS_SPECIAL_MEMBERS
#define BSTARRAYNOTHROW_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <atomic>
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include "BSFixedString.h"
#include <type_traits>
#include "MemoryManager.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSPointerHandle.h"
#include "TESObjectREFR.h"
#include <string.h>
#include <stdlib.h>
#include "shared/EntryManager.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"
#include "shared/RefCounted.h"
#include "NiAVObject.h"
#include "Setting.h"
#include "NiPoint3.h"
#include "types/RunAnimationsParams.h"
#include "types/bhkWorld.h"
#include "shared/BSEventFlag.h"
#include "types/Main.h"
#include "layout/BSResource_RHandleType_Entry_NiNode.h"
#include "layout/TES.h"
#include "BSTArray.inl"

// @f4 0x140cbc160  bsmain/BSQueuedResourceCollection.h:216
namespace ns_JobListManager_lambda_3917b636_operator_call {
struct lambda_3917b636 { int aeNewPriority; };   // the members used here

extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool JobListManager_lambda_3917b636_operator_call(lambda_3917b636* apValue, layout::BSResource_RHandleType_Entry_NiNode* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, aHandle->pEntry, apValue->aeNewPriority);
	return false;
}
}   // namespace ns_JobListManager_lambda_3917b636_operator_call

// @f4 0x140cbc1b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_JobListManager_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t Ctrl;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool JobListManager_lambda_4b841932_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->Ctrl & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->Ctrl;
    }
    return true;
}
}   // namespace ns_JobListManager_lambda_4b841932_operator_call

// @f4 0x140cbc220  game/misc/JobListManager.cpp:1722
namespace ns_JobListManager_QNumJobListManagerThreads {
extern int numJobsListManagerThreadsC;
extern int S38_JobListManager;

int JobListManager_QNumJobListManagerThreads()
{
    if ((S38_JobListManager & 1) == 0)
    {
        S38_JobListManager |= 1;
        numJobsListManagerThreadsC = 6;
        return 6;
    }
    else
    {
        return numJobsListManagerThreadsC;
    }
}
}   // namespace ns_JobListManager_QNumJobListManagerThreads

// @f4 0x140cbce70  game/misc/JobListManager.cpp:591
namespace ns_JobListManager_CheckState {
struct JobListManager_CheckState_State
{
    uint8_t unk00[0x68];
    int32_t mode; // 0x68
};

extern JobListManager_CheckState_State* BSTSingletonSDMBase_pinstanceS_JobListManager;

// Reasoned: whether the current mode is the given one (0 means any mode).
char JobListManager_CheckState(int32_t aeState)
{
    JobListManager_CheckState_State* state = BSTSingletonSDMBase_pinstanceS_JobListManager;
    if (state)
    {
        if (aeState == 0)
            return state->mode != aeState;
        return state->mode == aeState;
    }
    return false;
}
}   // namespace ns_JobListManager_CheckState

// @f4 0x140cbcea0  game/misc/JobListManager.cpp:531
namespace ns_JobListManager_SetLoading {
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* handle);
extern "C" __declspec(dllimport) uint32_t __stdcall WaitForSingleObjectEx(void* handle, uint32_t milliseconds, int alertable);
extern "C" __declspec(dllimport) uint32_t __stdcall GetCurrentThreadId();

struct JobListState {
    char pad_00[0x58];
    void* wakeEvent;
    void* idleEvent;
    uint32_t state;
};

struct MenuManager {
    char pad_00[0x1d8];
    BSSpinLock messageLock;
};

extern JobListState* BSTSingletonSDMBase_pinstanceS_JobListManager;
extern MenuManager* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;

void JobListManager_SetLoading(bool abTF)
{
    if (abTF) {
        JobListState* jobs = BSTSingletonSDMBase_pinstanceS_JobListManager;
        if (jobs->state == 0) {
            jobs->state = 2;
            SetEvent(jobs->wakeEvent);
        }
        return;
    }

    MenuManager* menus = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    bool brelock = menus->messageLock.owningThread == GetCurrentThreadId();
    if (brelock) {
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->messageLock.Unlock();
    }
    JobListState* jobs = BSTSingletonSDMBase_pinstanceS_JobListManager;
    if (jobs->state == 2) {
        jobs->state = 0;
        WaitForSingleObjectEx(jobs->idleEvent, 0xffffffff, 0);
    }
    if (brelock) {
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->messageLock.Lock();
    }
}
}   // namespace ns_JobListManager_SetLoading

// @f4 0x140cbcf70  game/misc/JobListManager.cpp:599
namespace ns_JobListManager_StartThreads {
extern char* BSTSingletonSDMBase_pinstanceS_JobListManager;
extern void* imp_SetEvent;

// src: PDB 1.10.155 (name); a short helper written out from its behaviour.
void JobListManager_StartThreads()
{
    char* value1 = BSTSingletonSDMBase_pinstanceS_JobListManager;
    if (value1 != 0) {
        uint32_t value2 = *reinterpret_cast<uint32_t*>((value1 + 0x68));
        if (value2 == 0) {
            *reinterpret_cast<uint32_t*>((value1 + 0x68)) = 1;
            char* value3 = *reinterpret_cast<char**>((value1 + 0x58));
            reinterpret_cast<void (*)(char*)>(imp_SetEvent)(value3);
        }
        return;
    }
}
}   // namespace ns_JobListManager_StartThreads

// @f4 0x140cbcfa0  game/misc/JobListManager.cpp:610
namespace ns_JobListManager_WaitForThreads {
extern char* BSTSingletonSDMBase_pinstanceS_JobListManager;
extern void* imp_WaitForSingleObjectEx;

// src: PDB 1.10.155 (name); a short helper written out from its behaviour.
void JobListManager_WaitForThreads(char* arg0, uint32_t arg1)
{
    char* value1 = BSTSingletonSDMBase_pinstanceS_JobListManager;
    if (value1 != 0) {
        uint32_t value2 = *reinterpret_cast<uint32_t*>((value1 + 0x68));
        if (value2 == 1) {
            *reinterpret_cast<uint32_t*>((value1 + 0x68)) = 0;
            char* value3 = *reinterpret_cast<char**>((value1 + 0x60));
            uint32_t value4 = arg1 | 0xffffffff;
            reinterpret_cast<void (*)(char*, uint32_t, uint32_t)>(imp_WaitForSingleObjectEx)(value3, value4, 0);
        }
        return;
    }
}
}   // namespace ns_JobListManager_WaitForThreads

// @f4 0x140cbcfe0  game/misc/JobListManager.cpp:1505
namespace ns_JobListManager_Reset {
uint64_t BSJobs_JobList_Reset(uint64_t);
uint64_t CELLJobs_Clear(uint32_t);
uint64_t ProcessLists_ResetJobs();
uint64_t ResetParticleUpdates();

extern uint32_t JobListManager_ActorProcessJobListIndex;
extern uint64_t JobListManager_pJobListA;
extern uint32_t JobListManager_ActorRagdollVelocityUpdateListIndex;
extern uint32_t JobListManager_CellAttachJobListIndex;
extern uint32_t JobListManager_DynamicJobListIndex;

void JobListManager_Reset()
{
    const uint32_t value1 = JobListManager_ActorProcessJobListIndex;
    const uint64_t value2 = JobListManager_pJobListA;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + (static_cast<uint64_t>(value1) * 8));
    BSJobs_JobList_Reset(value3);
    const uint32_t value5 = JobListManager_ActorRagdollVelocityUpdateListIndex;
    const uint64_t value6 = JobListManager_pJobListA;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value6 + (static_cast<uint64_t>(value5) * 8));
    BSJobs_JobList_Reset(value7);
    const uint32_t value9 = JobListManager_CellAttachJobListIndex;
    const uint64_t value10 = JobListManager_pJobListA;
    const uint64_t value11 = *reinterpret_cast<const uint64_t*>(value10 + (static_cast<uint64_t>(value9) * 8));
    BSJobs_JobList_Reset(value11);
    const uint32_t value13 = JobListManager_DynamicJobListIndex;
    const uint64_t value14 = JobListManager_pJobListA;
    const uint64_t value15 = *reinterpret_cast<const uint64_t*>(value14 + (static_cast<uint64_t>(value13) * 8));
    BSJobs_JobList_Reset(value15);
    CELLJobs_Clear(0);
    ProcessLists_ResetJobs();
    ResetParticleUpdates();
}
}   // namespace ns_JobListManager_Reset

// @f4 0x140cbd090  game/misc/JobListManager.cpp:1111
namespace ns_JobListManager_PlayerCharacterUpdateTimers {
extern "C" float VATS_GetPlayerUpdateMult(void* self);
extern "C" void PlayerCharacter_UpdateTimers(void* self, float value);
extern "C" void* BSTSingletonSDMBase_pinstanceS_VATS;
class PlayerCharacter;
extern "C" PlayerCharacter* pPlayer;
extern "C" float appTimer_fDelta;

extern "C" void JobListManager_PlayerCharacterUpdateTimers()
{
    void* a = BSTSingletonSDMBase_pinstanceS_VATS;
    void* b = pPlayer;
    float scale = appTimer_fDelta;
    float v = VATS_GetPlayerUpdateMult(a) * scale;
    PlayerCharacter_UpdateTimers(b, v);
}
}   // namespace ns_JobListManager_PlayerCharacterUpdateTimers

// @f4 0x140cbd0e0  game/misc/JobListManager.cpp:1116
namespace ns_JobListManager_PlayerCharacterUpdateNearbyMapMarkers {
class PlayerCharacter;
extern PlayerCharacter* pPlayer;
void PlayerCharacter_UpdateNearbyMapMarkers(void*);

void JobListManager_PlayerCharacterUpdateNearbyMapMarkers(void*)
{
    PlayerCharacter_UpdateNearbyMapMarkers(pPlayer);
}
}   // namespace ns_JobListManager_PlayerCharacterUpdateNearbyMapMarkers

// @f4 0x140cbd100  game/misc/JobListManager.cpp:1916
namespace ns_JobListManager_ServingThread_RunSingleJob {
// addr: 0x140cbd100
// src: PC_PDB_2019 0x140cbd100
// src: public symbol name, PC_PDB_2019 0x140cbd100

extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* h, unsigned long ms, int alertable);

// BSJobs::JobList
struct LocalJobList {
    uint8_t pad00[8];
    void* hEvent;
    void (**pCallback)(void*);
    // GetNumPendingJobsInList
    unsigned int BSJobs_JobList_GetNumPendingJobsInList() const;
    // Submit
    void BSJobs_JobList_Submit(LocalJobList* apList, bool abFlag);
};

extern LocalJobList** JobListManager_pJobListA;
extern uint32_t JobListManager_pJobListA_iSize;

struct ServingThread {
    uint8_t pad[0x6d];
    bool bProcessing;
    void JobListManager_ServingThread_RunSingleJob(uint32_t auiJobIndex);
};

void ServingThread::JobListManager_ServingThread_RunSingleJob(uint32_t auiJobIndex) {
    bProcessing = true;
    if (auiJobIndex < JobListManager_pJobListA_iSize) {
        if (JobListManager_pJobListA[auiJobIndex]->BSJobs_JobList_GetNumPendingJobsInList()) {
            LocalJobList* pList = JobListManager_pJobListA[auiJobIndex];
            pList->BSJobs_JobList_Submit(0, false);
            WaitForSingleObjectEx(pList->hEvent, 0xFFFFFFFF, 0);
            if (pList->pCallback) (*pList->pCallback)(0);
        }
        bProcessing = false;
    } else {
        bProcessing = false;
    }
}
}   // namespace ns_JobListManager_ServingThread_RunSingleJob

// @f4 0x140cbd2b0  game/misc/JobListManager.cpp:622
struct JobListManager_WaterAudio_Object;
extern JobListManager_WaterAudio_Object* BSTSingletonSDMBase_pinstanceS_BGSWaterAudio; // a global singleton
void BGSWaterAudio_UpdateExteriorAutoWaterAudio(JobListManager_WaterAudio_Object* object);

// Reasoned: calls BGSWaterAudio_UpdateExteriorAutoWaterAudio on the singleton when it exists.
void JobListManager_WaterAudio(void*)
{
    if (BSTSingletonSDMBase_pinstanceS_BGSWaterAudio)
        BGSWaterAudio_UpdateExteriorAutoWaterAudio(BSTSingletonSDMBase_pinstanceS_BGSWaterAudio);
}

// @f4 0x140cbd2d0  game/misc/JobListManager.cpp:631
namespace ns_JobListManager_TextureUpdate {
void Main_UpdateTextures(float value);

void JobListManager_TextureUpdate(void*)
{
    Main_UpdateTextures(0.0f);
}
}   // namespace ns_JobListManager_TextureUpdate

// @f4 0x140cbd2e0  game/misc/JobListManager.cpp:637
namespace ns_JobListManager_UIJob {
extern unsigned char TES_bLoadingMenuOpen;
extern void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern void* BSTSingletonSDMBase_pinstanceS_MenuControls;
extern void* BSTSingletonSDMBase_pinstanceS_PipboyManager;
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEventQueue;
extern void* BSTSingletonSDMBase_pinstanceS_MenuCursor;
void PipboyCompanionService_Update();
void PipboyManager_Update(void*);
void BSInputEventQueue_StartInputProcessing(void*, void*);
void BSThreadStagesManager_SetThreadStage(int);
void UI_ProcessMessages(void*);
void UI_AdvanceMenus(void*);

void JobListManager_UIJob()
{
    if (TES_bLoadingMenuOpen == 0)
    {
        BSInputEventQueue_StartInputProcessing(BSTSingletonSDMBase_pinstanceS_BSInputEventQueue, BSTSingletonSDMBase_pinstanceS_MenuControls);
        BSInputEventQueue_StartInputProcessing(BSTSingletonSDMBase_pinstanceS_BSInputEventQueue, BSTSingletonSDMBase_pinstanceS_MenuCursor);
        BSInputEventQueue_StartInputProcessing(BSTSingletonSDMBase_pinstanceS_BSInputEventQueue, BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer);
        PipboyManager_Update(BSTSingletonSDMBase_pinstanceS_PipboyManager);
        PipboyCompanionService_Update();
        UI_ProcessMessages(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer);
        UI_AdvanceMenus(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer);
    }
    BSThreadStagesManager_SetThreadStage(1);
}
}   // namespace ns_JobListManager_UIJob

// @f4 0x140cbd370  game/misc/JobListManager.cpp:674
namespace ns_JobListManager_CombatManager {
extern void* BSTSingletonSDMBase_pinstanceS_CombatManager;
void CombatManager_Update(void*, int);

void JobListManager_CombatManager(void*)
{
    CombatManager_Update(BSTSingletonSDMBase_pinstanceS_CombatManager, 0);
}
}   // namespace ns_JobListManager_CombatManager

// @f4 0x140cbd390  game/misc/JobListManager.cpp:681
namespace ns_JobListManager_AnimationObjects {
extern void* BSTSingletonSDMBase_pinstanceS_AnimationObjects;
void AnimationObjects_Update(void*);

void JobListManager_AnimationObjects(void*)
{
    AnimationObjects_Update(BSTSingletonSDMBase_pinstanceS_AnimationObjects);
}
}   // namespace ns_JobListManager_AnimationObjects

// @f4 0x140cbd3b0  game/misc/JobListManager.cpp:687
namespace ns_JobListManager_ClonePools {
extern void* BSTSingletonSDMBase_pinstanceS_BSClonePools;
void BSClonePools_Update(void*);

void JobListManager_ClonePools(void*)
{
    BSClonePools_Update(BSTSingletonSDMBase_pinstanceS_BSClonePools);
}
}   // namespace ns_JobListManager_ClonePools

// @f4 0x140cbd3d0  game/misc/JobListManager.cpp:693
namespace ns_JobListManager_BreakableFXManager {
void BreakableFXManager_Update();

void JobListManager_BreakableFXManager(void*)
{
    BreakableFXManager_Update();
}
}   // namespace ns_JobListManager_BreakableFXManager

// @f4 0x140cbd3e0  game/misc/JobListManager.cpp:699
namespace ns_JobListManager_HazardManager {
extern void* BSTSingletonSDMBase_pinstanceS_Hazard;
void Hazard_Manager_Update(void*);

void JobListManager_HazardManager(void*)
{
    Hazard_Manager_Update(BSTSingletonSDMBase_pinstanceS_Hazard);
}
}   // namespace ns_JobListManager_HazardManager

// @f4 0x140cbd400  game/misc/JobListManager.cpp:705
struct JobListManager_NonActorMagicCaster_Manager;
struct JobListManager_NonActorMagicCaster_Entry;
extern JobListManager_NonActorMagicCaster_Manager* BSTSingletonSDMBase_pinstanceS_NonActorMagicCaster;
extern JobListManager_NonActorMagicCaster_Entry** JobListManager_pJobListA;
extern uint32_t JobListManager_DynamicJobListIndex;
void NonActorMagicCaster_Manager_Update(JobListManager_NonActorMagicCaster_Manager* manager, float time, JobListManager_NonActorMagicCaster_Entry* entry);

// Reasoned: applies the current entry immediately.
void JobListManager_NonActorMagicCaster(void*)
{
    NonActorMagicCaster_Manager_Update(BSTSingletonSDMBase_pinstanceS_NonActorMagicCaster, 0.0f, JobListManager_pJobListA[JobListManager_DynamicJobListIndex]);
}

// @f4 0x140cbd430  game/misc/JobListManager.cpp:711
namespace ns_JobListManager_Trees {
class Main;
extern Main* appMain;
void Main_OnIdle_TreeUpdate(void*);

void JobListManager_Trees(void*)
{
    Main_OnIdle_TreeUpdate(appMain);
}
}   // namespace ns_JobListManager_Trees

// @f4 0x140cbd450  game/misc/JobListManager.cpp:717
namespace ns_JobListManager_MainRenderAEnd {
struct ContextData {
  NiPoint3 LookPos;
  NiPoint3 LookDir;
  uint32_t fZAngle;
  void *pParentCell;
  void *pWorldSpace;
};
static_assert(sizeof(ContextData) == 0x30,
              "reference snapshot layout");
class PlayerCharacter;
extern PlayerCharacter* pPlayer;
extern void *BSTSingletonImplicit_MemoryLevelManager_QInstance();
extern void MemoryLevelManager_CheckMemoryLevel(void *manager, bool enabled);
extern bool Workshop_QEnabled();
extern void Workshop_ContextData_ctor(ContextData *snapshot, void *reference);
extern void Workshop_Update(ContextData *snapshot);
extern void BSThreadStagesManager_SetThreadStage(uint32_t operation);
extern void Workshop_UpdateOffline();
// src: reasoned — applies a reference-position snapshot when the active mode
// permits it.
void ApplyCurrentReferenceSnapshot(void*) {
  MemoryLevelManager_CheckMemoryLevel(BSTSingletonImplicit_MemoryLevelManager_QInstance(), true);
  if (Workshop_QEnabled()) {
    ContextData workshopContext;
    Workshop_ContextData_ctor(&workshopContext, pPlayer);
    Workshop_Update(&workshopContext);
    BSThreadStagesManager_SetThreadStage(3);
  } else {
    Workshop_UpdateOffline();
  }
}
}   // namespace ns_JobListManager_MainRenderAEnd

// @f4 0x140cbd4b0  game/misc/JobListManager.cpp:739
namespace ns_JobListManager_AsyncCollisionQuery {
char* TESObjectCELL_GetbhkWorld(char*);
void bhkCollisionQuery_Process(char*);
extern char* pPlayer;

// src: PDB 1.10.155 (name); a short helper written out from its behaviour.
void JobListManager_AsyncCollisionQuery()
{
    char* value1 = pPlayer;
    char* value2 = *reinterpret_cast<char**>((value1 + 0xB8));
    if (value2 != 0) {
        char* result3 = TESObjectCELL_GetbhkWorld(value2);
        if (result3 != 0) {
            bhkCollisionQuery_Process(result3);
        }
        return;
    }
}
}   // namespace ns_JobListManager_AsyncCollisionQuery

// @f4 0x140cbd4f0  game/misc/JobListManager.cpp:752
namespace ns_JobListManager_TESAnimations {

extern "C" float Main_fFrameAnimTime;
extern "C" float fCellAppTime;
extern "C" void** JobListManager_pJobListA;
extern "C" uint32_t JobListManager_ActorProcessJobListIndex;
extern "C" uint32_t JobListManager_DynamicJobListIndex;
extern "C" void* BSTSingletonSDMBase_pinstanceS_Projectile;
class TES;
extern "C" TES* tes;

extern "C" void JobListManager_UIJob();
extern "C" void JobListManager_AsyncCollisionQuery();

extern "C" void BSJobs_JobList_AddJob(void* entry, void* callback, int32_t zero, void* data);
extern "C" void Projectile_Manager_Update_RunAnimationsParams(void* owner, RunAnimationsParams* params);
extern "C" void TES_RunAnimations(void* owner, RunAnimationsParams* params);
extern "C" void BSThreadStagesManager_SetThreadStage(int32_t eventId);

// Fills the exchange parameters from the global table and runs the handlers.
// src: reasoned name
void JobListManager_TESAnimations(void*)
{
    RunAnimationsParams params = { Main_fFrameAnimTime, fCellAppTime };

    void** table = JobListManager_pJobListA;
    params.pAnimJobList = table[JobListManager_ActorProcessJobListIndex];
    params.pPostRenderJobList = table[JobListManager_DynamicJobListIndex];

    BSJobs_JobList_AddJob(params.pAnimJobList, &JobListManager_UIJob, 0, "UI");
    BSJobs_JobList_AddJob(params.pPostRenderJobList, &JobListManager_AsyncCollisionQuery, 0, 0);

    Projectile_Manager_Update_RunAnimationsParams(BSTSingletonSDMBase_pinstanceS_Projectile, &params);
    TES_RunAnimations(tes, &params);
    BSThreadStagesManager_SetThreadStage(2);
}
}   // namespace ns_JobListManager_TESAnimations

// @f4 0x140cbd5b0  game/misc/JobListManager.cpp:779
namespace ns_JobListManager_AnimsAndEffects {
class Main;
extern Main* appMain;
void Main_OnIdle_UpdateAnimationsAndEffects(void*);

void JobListManager_AnimsAndEffects(void*)
{
    Main_OnIdle_UpdateAnimationsAndEffects(appMain);
}
}   // namespace ns_JobListManager_AnimsAndEffects

// @f4 0x140cbd5d0  game/misc/JobListManager.cpp:787
namespace ns_JobListManager_Dismemberments {
extern void* BSTSingletonSDMBase_pinstanceS_BGSDecalManager;
extern void* BSTSingletonSDMBase_pinstanceS_BGSDismembermentManager;

void BGSDismembermentManager_ProcessQueuedPostDismemberments(void*);
void BGSDismembermentManager_ProcessQueuedDismemberments(void*);
void BGSDecalManager_ProcessQueuedSkinnedDecals(void*);

struct DismembermentManager {
    uint8_t pad0[0x82c0];
    volatile uint64_t field82c0; // +0x82c0
    uint8_t pad1[0x78];
    volatile uint64_t field8340; // +0x8340
};

void JobListManager_Dismemberments(void*)
{
    if (BSTSingletonSDMBase_pinstanceS_BGSDismembermentManager != 0) {
        BGSDismembermentManager_ProcessQueuedPostDismemberments(BSTSingletonSDMBase_pinstanceS_BGSDismembermentManager);
        BGSDismembermentManager_ProcessQueuedDismemberments(BSTSingletonSDMBase_pinstanceS_BGSDismembermentManager);
        if (BSTSingletonSDMBase_pinstanceS_BGSDecalManager != 0) {
            std::atomic_signal_fence(std::memory_order_seq_cst);
            DismembermentManager* mgr = (DismembermentManager*)BSTSingletonSDMBase_pinstanceS_BGSDismembermentManager;
            uint64_t a = mgr->field8340;
            uint64_t b = mgr->field82c0;
            if (a == b) {
                return BGSDecalManager_ProcessQueuedSkinnedDecals(BSTSingletonSDMBase_pinstanceS_BGSDecalManager);
            }
        }
    }
}
}   // namespace ns_JobListManager_Dismemberments

// @f4 0x140cbd640  game/misc/JobListManager.cpp:809
namespace ns_JobListManager_OkToRender {
void BSThreadStagesManager_SetThreadStage(int reason);

void JobListManager_OkToRender(void*)
{
	BSThreadStagesManager_SetThreadStage(0);
}
}   // namespace ns_JobListManager_OkToRender

// @f4 0x140cbd650  game/misc/JobListManager.cpp:815
namespace ns_JobListManager_FootIKReset {
extern void* BSTSingletonSDMBase_pinstanceS_BGSFootIkRaycastInterfaceDB;
void BGSFootIkRaycastInterfaceDB_ResetFootIKCastResults(void*);

void JobListManager_FootIKReset()
{
    BGSFootIkRaycastInterfaceDB_ResetFootIKCastResults(BSTSingletonSDMBase_pinstanceS_BGSFootIkRaycastInterfaceDB);
}
}   // namespace ns_JobListManager_FootIKReset

// @f4 0x140cbd670  game/misc/JobListManager.cpp:823
namespace ns_JobListManager_SkyUD {
class Main;
extern Main* appMain;
void Main_OnIdle_UpdateSky(void*);

void JobListManager_SkyUD()
{
    Main_OnIdle_UpdateSky(appMain);
}
}   // namespace ns_JobListManager_SkyUD

// @f4 0x140cbd690  game/misc/JobListManager.cpp:828
namespace ns_JobListManager_PollControls {
class Main;
extern Main* appMain;
void Main_OnIdle_PollControls(void*);

void JobListManager_PollControls(void*)
{
    Main_OnIdle_PollControls(appMain);
}
}   // namespace ns_JobListManager_PollControls

// @f4 0x140cbd6b0  game/misc/JobListManager.cpp:833
class Main;
extern Main* appMain;
void Main_OnIdle_UpdatePlayer(void*);

void JobListManager_UpdatePlayer(void*)
{
    Main_OnIdle_UpdatePlayer(appMain);
}

// @f4 0x140cbd6d0  game/misc/JobListManager.cpp:840
namespace ns_JobListManager_Detection {
extern void* BSTSingletonSDMBase_pinstanceS_AttractionObjectLOSManager;
class DetectionManager;
extern DetectionManager* pDetectionManager;
void AttractionObjectLOSManager_ProcessAttractionObjectLOSQueue(void*);
void DetectionManager_RunDetection(void*);

void JobListManager_Detection(void*)
{
    DetectionManager_RunDetection(pDetectionManager);
    AttractionObjectLOSManager_ProcessAttractionObjectLOSQueue(BSTSingletonSDMBase_pinstanceS_AttractionObjectLOSManager);
}
}   // namespace ns_JobListManager_Detection

// @f4 0x140cbd700  game/misc/JobListManager.cpp:848
namespace ns_JobListManager_Destructible {
void BGSDestructibleObjectForm_UpdateDestructibleObjects();

void JobListManager_Destructible(void*)
{
    BGSDestructibleObjectForm_UpdateDestructibleObjects();
}
}   // namespace ns_JobListManager_Destructible

// @f4 0x140cbd710  game/misc/JobListManager.cpp:858
namespace ns_JobListManager_AutoAim_PickRef {
struct Manager;
extern Manager* pPlayer;

bool Workshop_QEnabled() throw();
void PlayerCharacter_UpdateAutoAimActor(Manager* manager, float value, uint32_t flags) throw();
void PlayerCharacter_UpdateHomingTargetActor(Manager* manager) throw();
void PlayerCharacter_UpdatePickRef(Manager* manager) throw();

struct Scratch {
    Scratch(Manager* manager) throw();
    ~Scratch() throw();
    uint64_t state[5];
};

void Workshop_ContextData_ctor(Scratch* scratch, Manager* manager) throw();
void Workshop_UpdateForegroundReferenceJob(Scratch* scratch) throw();

Scratch::Scratch(Manager* manager) throw()
{
    Workshop_ContextData_ctor(this, manager);
}

Scratch::~Scratch() throw()
{
    Workshop_UpdateForegroundReferenceJob(this);
}

void JobListManager_AutoAim_PickRef(void*)
{
    if (Workshop_QEnabled()) {
        {
            Scratch workshopContext(pPlayer);
        }
    } else {
        PlayerCharacter_UpdateAutoAimActor(pPlayer, 0.0f, 0);
        PlayerCharacter_UpdateHomingTargetActor(pPlayer);
    }
    PlayerCharacter_UpdatePickRef(pPlayer);
}
}   // namespace ns_JobListManager_AutoAim_PickRef

// @f4 0x140cbd780  game/misc/JobListManager.cpp:881
namespace ns_JobListManager_QuestsForEvents {
extern "C" {
    extern uint32_t JobListManager_AfterPhysicsJobListIndex;
    extern void* JobListManager_pJobListA;
    extern void* BSTSingletonSDMBase_pinstanceS_BGSStoryTeller;
}

extern "C" void BGSStoryTeller_FindQuestsForEventsAndUpdate(void* rcx, void* rdx);

void JobListManager_QuestsForEvents(void*) {
    uint32_t index = JobListManager_AfterPhysicsJobListIndex;
    void** array = (void**)JobListManager_pJobListA;
    void* rcx = BSTSingletonSDMBase_pinstanceS_BGSStoryTeller;
    void* rdx = array[index];

    BGSStoryTeller_FindQuestsForEventsAndUpdate(rcx, rdx);
}
}   // namespace ns_JobListManager_QuestsForEvents

// @f4 0x140cbd7b0  game/misc/JobListManager.cpp:891
namespace ns_JobListManager_MovementAvoidBox {
extern void* BSTSingletonSDMBase_pinstanceS_MovementAvoidBoxManager;
void MovementAvoidBoxManager_Update(void*);

void JobListManager_MovementAvoidBox(void*)
{
    MovementAvoidBoxManager_Update(BSTSingletonSDMBase_pinstanceS_MovementAvoidBoxManager);
}
}   // namespace ns_JobListManager_MovementAvoidBox

// @f4 0x140cbd7d0  game/misc/JobListManager.cpp:900
namespace ns_JobListManager_RagdollAnim {
extern "C" {
    extern uint32_t JobListManager_ActorRagdollVelocityUpdateListIndex;
    extern void* JobListManager_pJobListA;
    extern void* BSTSingletonSDMBase_pinstanceS_ProcessLists;
}

extern "C" void ProcessLists_RunActorPrePhysicsUpdates(void* rcx, void* rdx);

void JobListManager_RagdollAnim(void*) {
    uint32_t index = JobListManager_ActorRagdollVelocityUpdateListIndex;
    void** array = (void**)JobListManager_pJobListA;
    void* rcx = BSTSingletonSDMBase_pinstanceS_ProcessLists;
    void* rdx = array[index];

    ProcessLists_RunActorPrePhysicsUpdates(rcx, rdx);
}
}   // namespace ns_JobListManager_RagdollAnim

// @f4 0x140cbd800  game/misc/JobListManager.cpp:907
namespace ns_JobListManager_WaitDecals {
void BSThreadStagesManager_WaitOnThreadStage(uint32_t, uint32_t);

// src: PDB 1.10.155 (name); a short helper written out from its behaviour.
void JobListManager_WaitDecals(void*)
{
    uint32_t value1 = 2 - 1;
    BSThreadStagesManager_WaitOnThreadStage(value1, 2);
}
}   // namespace ns_JobListManager_WaitDecals

// @f4 0x140cbd820  game/misc/JobListManager.cpp:943
namespace ns_JobListManager_RunDeferredHavokPhysicsCommands {
void hknpBSWorld_ProcessDeferredCommands();

void JobListManager_RunDeferredHavokPhysicsCommands(void*)
{
    hknpBSWorld_ProcessDeferredCommands();
}
}   // namespace ns_JobListManager_RunDeferredHavokPhysicsCommands

// @f4 0x140cbd830  game/misc/JobListManager.cpp:949
class Main;
extern Main* appMain;
void Main_OnIdle_UpdateIOManager(void*);
void Main_OnIdle_UpdateMessageBox(void*);

void JobListManager_IO(void*)
{
    Main_OnIdle_UpdateMessageBox(appMain);
    Main_OnIdle_UpdateIOManager(appMain);
}

// @f4 0x140cbd860  game/misc/JobListManager.cpp:956
namespace ns_JobListManager_VMUpdate {
extern void* BSTSingletonSDMBase_pinstanceS_GameVM;
extern uint32_t JobListManager_AfterPhysicsJobListIndex;
extern void** JobListManager_pJobListA;

struct SharedObject
{
    void** vtable;
    long refCount;
};

struct Manager
{
    uint64_t unk00[22];
    SharedObject* shared;
};

extern "C" void GameVM_Update(void* manager, float unused);

void JobListManager_VMUpdate(void*)
{
    void* manager = BSTSingletonSDMBase_pinstanceS_GameVM;
    GameVM_Update(manager, 0.0f);

    void* selected = JobListManager_pJobListA[JobListManager_AfterPhysicsJobListIndex];
    (void)selected;

    Manager* mgr = (Manager*)BSTSingletonSDMBase_pinstanceS_GameVM;
    SharedObject* object = nullptr;
    SharedObject* current = mgr->shared;
    if (current != nullptr) {
        object = current;
        _InterlockedIncrement(&object->refCount);
    }

    void** vtable = object->vtable;
    ((void(*)(SharedObject*, void*))vtable[0x88 / 8])(object, selected);

    if (_InterlockedDecrement(&object->refCount) == 0)
        ((void(*)(SharedObject*, int))object->vtable[0])(object, 1);
}
}   // namespace ns_JobListManager_VMUpdate

// @f4 0x140cbd8e0  game/misc/JobListManager.cpp:970
namespace ns_JobListManager_VMRenderSafe {
void GameVM_DispatchRenderSafeCalls(char*, float);
extern char* BSTSingletonSDMBase_pinstanceS_GameVM;

// src: PDB 1.10.155 (name); a short helper written out from its behaviour.
void JobListManager_VMRenderSafe(void*)
{
    char* value1 = BSTSingletonSDMBase_pinstanceS_GameVM;
    GameVM_DispatchRenderSafeCalls(value1, 0.0f);
}
}   // namespace ns_JobListManager_VMRenderSafe

// @f4 0x140cbd900  game/misc/JobListManager.cpp:977
namespace ns_JobListManager_VMPostRender {
extern void* BSTSingletonSDMBase_pinstanceS_GameVM;
void GameVM_DispatchPostRenderCalls(void*, float);

void JobListManager_VMPostRender(void*)
{
    GameVM_DispatchPostRenderCalls(BSTSingletonSDMBase_pinstanceS_GameVM, 0.5f);
}
}   // namespace ns_JobListManager_VMPostRender

// @f4 0x140cbd920  game/misc/JobListManager.cpp:984
namespace ns_JobListManager_VMTasksToJobsPostRender {
extern "C" void GameVM_DispatchPostRenderCalls(void* self, float value);
extern "C" void* BSTSingletonSDMBase_pinstanceS_GameVM;
extern "C" uint32_t JobListManager_DynamicJobListIndex;
extern "C" void** JobListManager_pJobListA;

extern "C" void JobListManager_VMTasksToJobsPostRender()
{
    GameVM_DispatchPostRenderCalls(BSTSingletonSDMBase_pinstanceS_GameVM, 0.5f);
    void* rax = BSTSingletonSDMBase_pinstanceS_GameVM;
    void* rcx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0xb0);
    void* rbx = nullptr;
    if (rcx != nullptr) {
        rbx = rcx;
        _InterlockedIncrement(&reinterpret_cast<RefCounted*>(rcx)->refCount);
    }
    uint32_t eax = JobListManager_DynamicJobListIndex;
    void** rdx = JobListManager_pJobListA;
    void** r8 = *reinterpret_cast<void***>(rbx);
    rdx = reinterpret_cast<void**>(rdx[eax]);
    reinterpret_cast<void(*)(void*, void**)>(r8[0x11])(rbx, rdx);
    if (_InterlockedDecrement(&reinterpret_cast<RefCounted*>(rbx)->refCount) == 0) {
        void** vtbl = *reinterpret_cast<void***>(rbx);
        reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rbx, 1);
    }
}
}   // namespace ns_JobListManager_VMTasksToJobsPostRender

// @f4 0x140cbd9a0  game/misc/JobListManager.cpp:993
namespace ns_JobListManager_RepopulatePipboyItemCards {
struct InventoryLookup;

struct InventoryDisplay
{
    InventoryLookup& Lookup()
    {
        return *reinterpret_cast<InventoryLookup*>(reinterpret_cast<uint8_t*>(this) + 0x358);
    }
};

extern InventoryDisplay* BSTSingletonSDMBase_pinstanceS_PipboyDataManager;
void PipboyInventoryData_RepopulateItemCards(InventoryLookup* lookup, bool clearEntries);

void JobListManager_RepopulatePipboyItemCards(void*)
{
    PipboyInventoryData_RepopulateItemCards(&BSTSingletonSDMBase_pinstanceS_PipboyDataManager->Lookup(), true);
}
}   // namespace ns_JobListManager_RepopulatePipboyItemCards

// @f4 0x140cbd9c0  game/misc/JobListManager.cpp:998
namespace ns_JobListManager_ApplyActorFootIKResults {
extern void* BSTSingletonSDMBase_pinstanceS_ProcessLists;
void ProcessLists_UpdateActorTransformWithFootIKResults(void*);

void JobListManager_ApplyActorFootIKResults(void*)
{
    ProcessLists_UpdateActorTransformWithFootIKResults(BSTSingletonSDMBase_pinstanceS_ProcessLists);
}
}   // namespace ns_JobListManager_ApplyActorFootIKResults

// @f4 0x140cbd9e0  game/misc/JobListManager.cpp:1003
namespace ns_JobListManager_MiddleHighProcessLists {
class Main;
extern Main* appMain;
void Main_OnIdle_UpdateProcessLists(void*);

void JobListManager_MiddleHighProcessLists(void*)
{
    Main_OnIdle_UpdateProcessLists(appMain);
}
}   // namespace ns_JobListManager_MiddleHighProcessLists

// @f4 0x140cbda00  game/misc/JobListManager.cpp:1010
namespace ns_JobListManager_LowProcessLists {
extern "C" {
    extern Main* appMain;
    extern uint32_t Main_iSceneIsComplex;
    extern void* BSTSingletonSDMBase_pinstanceS_ProcessLists;
    extern void ProcessLists_UpdateLowList(void* rcx);
}

extern "C" void JobListManager_LowProcessLists(void)
{
    Main* base = appMain;

    if (base->bInMenuMode != 0)
    {
        return;
    }

    if (base->bFreezeTime != 0)
    {
        return;
    }

    if (Main_iSceneIsComplex != 0)
    {
        return;
    }

    void* arg = BSTSingletonSDMBase_pinstanceS_ProcessLists;
    ProcessLists_UpdateLowList(arg);
}
}   // namespace ns_JobListManager_LowProcessLists

// @f4 0x140cbda40  game/misc/JobListManager.cpp:1019
namespace ns_JobListManager_ProcessListsHelper {
extern "C" {
    extern Main* appMain;
    extern uint32_t Main_iSceneIsComplex;
    extern void* BSTSingletonSDMBase_pinstanceS_ProcessLists;
    extern void ProcessLists_UpdateLowListHelp(void* rcx);
}

extern "C" void JobListManager_ProcessListsHelper(void)
{
    Main* base = appMain;

    if (base->bInMenuMode != 0)
    {
        return;
    }

    if (base->bFreezeTime != 0)
    {
        return;
    }

    if (Main_iSceneIsComplex != 0)
    {
        return;
    }

    void* arg = BSTSingletonSDMBase_pinstanceS_ProcessLists;
    ProcessLists_UpdateLowListHelp(arg);
}
}   // namespace ns_JobListManager_ProcessListsHelper

// @f4 0x140cbda80  game/misc/JobListManager.cpp:1028
extern void* BSTSingletonSDMBase_pinstanceS_ProcessLists;
void ProcessLists_RemoveStaleHandles(void*);

void JobListManager_ProcessListsRemoveStaleHandles(void*)
{
    ProcessLists_RemoveStaleHandles(BSTSingletonSDMBase_pinstanceS_ProcessLists);
}

// @f4 0x140cbdaa0  game/misc/JobListManager.cpp:1035
namespace ns_JobListManager_LowMovementMessages {
extern "C" {
    extern Main* appMain;
    extern uint32_t Main_iSceneIsComplex;
    extern void* BSTSingletonSDMBase_pinstanceS_ProcessLists;
    extern void ProcessLists_LowMovementMessages(void* rcx);
}

extern "C" void JobListManager_LowMovementMessages(void)
{
    Main* base = appMain;

    if (base->bInMenuMode != 0)
    {
        return;
    }

    if (base->bFreezeTime != 0)
    {
        return;
    }

    if (Main_iSceneIsComplex != 0)
    {
        return;
    }

    void* arg = BSTSingletonSDMBase_pinstanceS_ProcessLists;
    ProcessLists_LowMovementMessages(arg);
}
}   // namespace ns_JobListManager_LowMovementMessages

// @f4 0x140cbdae0  game/misc/JobListManager.cpp:1045
namespace ns_JobListManager_WaitMainSceneRenderFunc {
void Main_OnIdle_AI(char*);
void BSThreadStagesManager_WaitOnThreadStage(uint32_t, uint32_t);
extern char* appMain;

// src: PDB 1.10.155 (name); a short helper written out from its behaviour.
void JobListManager_WaitMainSceneRenderFunc(void*)
{
    char* value1 = appMain;
    Main_OnIdle_AI(value1);
    uint32_t value3 = 3 - 2;
    BSThreadStagesManager_WaitOnThreadStage(value3, 3);
}
}   // namespace ns_JobListManager_WaitMainSceneRenderFunc

// @f4 0x140cbdb10  game/misc/JobListManager.cpp:1053
namespace ns_JobListManager_Garbage {
// src: reasoned name

void DeferredDeleter_Update();
void* NiObjectGarbage_Update();

void JobListManager_Garbage(void*)
{
    DeferredDeleter_Update();
    NiObjectGarbage_Update();
}
}   // namespace ns_JobListManager_Garbage

// @f4 0x140cbdb30  game/misc/JobListManager.cpp:1070
namespace ns_JobListManager_ObstacleManager {
void NavMeshObstacleManager_Update(char*);
extern __declspec(thread) uint32_t etMemContextS;
extern char* BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void JobListManager_ObstacleManager()
{
    char* value1 = BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager;
    uint32_t value2 = etMemContextS;
    etMemContextS = 0x4B;
    NavMeshObstacleManager_Update(value1);
    etMemContextS = value2;
}
}   // namespace ns_JobListManager_ObstacleManager

// @f4 0x140cbdb80  game/misc/JobListManager.cpp:1081
namespace ns_JobListManager_PathUpdates {
void DynamicNavmesh_Update(char*);
void NavMeshObstacleManager_Update(char*);
void Main_OnIdle_UpdatePathingAndNavMesh(char*, char*);
void MovementNavmeshBoundsManager_Update(char*);
extern __declspec(thread) uint32_t etMemContextS;
extern char* BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager;
extern char* BSTSingletonSDMBase_pinstanceS_DynamicNavmesh;
extern char* JobListManager_pPostPhysicsUpdateJobList;
extern char* BSTSingletonSDMBase_pinstanceS_MovementNavmeshBoundsManager;
extern char* appMain;

// src: PDB 1.10.155 (name); a short helper written out from its behaviour.
void JobListManager_PathUpdates(void*)
{
    char* value1 = BSTSingletonSDMBase_pinstanceS_DynamicNavmesh;
    DynamicNavmesh_Update(value1);
    char* value3 = BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager;
    uint32_t value4 = etMemContextS;
    etMemContextS = 0x4B;
    NavMeshObstacleManager_Update(value3);
    char* value6 = JobListManager_pPostPhysicsUpdateJobList;
    char* value7 = appMain;
    etMemContextS = value4;
    Main_OnIdle_UpdatePathingAndNavMesh(value7, value6);
    uint32_t value9 = etMemContextS;
    char* value10 = BSTSingletonSDMBase_pinstanceS_MovementNavmeshBoundsManager;
    etMemContextS = 0x4C;
    MovementNavmeshBoundsManager_Update(value10);
    etMemContextS = value9;
}
}   // namespace ns_JobListManager_PathUpdates

// @f4 0x140cbdc10  game/misc/JobListManager.cpp:1103
namespace ns_JobListManager_AvoidanceManager {
// The per-thread flag that is briefly changed; it lives at offset 0x9c0 of the
// module's thread-local block.  src: reasoned name
extern "C" __declspec(thread) uint32_t etMemContextS;

// The scrap array that is refreshed.  src: reasoned name
extern "C" void* BSTSingletonSDMBase_pinstanceS_MovementAvoidanceManager;
extern "C" void MovementAvoidanceManager_Update(void* array);

// Refreshes the scrap array with the thread marked busy.  src: reasoned name
void RefreshScrapArray(void*)
{
    uint32_t saved = etMemContextS;
    etMemContextS = 0x4c;
    MovementAvoidanceManager_Update(BSTSingletonSDMBase_pinstanceS_MovementAvoidanceManager);
    etMemContextS = saved;
}
}   // namespace ns_JobListManager_AvoidanceManager

// @f4 0x140cbdc60  game/misc/JobListManager.cpp:1121
namespace ns_JobListManager_MemCleanup_Scaleform {
void BSScaleformFileOpener_FlushReleases(bool flag);

// Wrapper that invokes BSScaleformFileOpener_FlushReleases with the flag cleared.
void JobListManager_MemCleanup_Scaleform(void*)
{
    BSScaleformFileOpener_FlushReleases(false);
}
}   // namespace ns_JobListManager_MemCleanup_Scaleform

// @f4 0x140cbdc70  game/misc/JobListManager.cpp:1126
namespace ns_JobListManager_MemCleanup_LipSynch {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

struct Singleton {
	virtual void v0();
	virtual void CancelLoads();
	virtual void FlushReleases();
};
extern Singleton* BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB;

struct __declspec(align(128)) Context {
	char data[0x80];
};

void MemoryManager_UpdateInitState(void* manager, int* state);
void CompactingStore_BatchDeallocateOperation_ctor(Context* ctx) throw();
void MemoryManager_BeginBatchDeallocateCompactable(void* manager, Context* ctx);
void CompactingStore_BatchDeallocateOperation_dtor(Context* ctx) throw();

void JobListManager_MemCleanup_LipSynch(void*)
{
	Context op;
	CompactingStore_BatchDeallocateOperation_ctor(&op);
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_BeginBatchDeallocateCompactable(&MemoryManager_Instance_cbuffer, &op);
	BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB->FlushReleases();
	CompactingStore_BatchDeallocateOperation_dtor(&op);
}
}   // namespace ns_JobListManager_MemCleanup_LipSynch

// @f4 0x140cbdce0  game/misc/JobListManager.cpp:1137
extern char* BSTSingletonSDMBase_pinstanceS_BGSBtoDB;
extern char* BSTSingletonSDMBase_pinstanceS_BGSBttDB;
extern char* BSTSingletonSDMBase_pinstanceS_BGSBtrDB;

// src: PDB 1.10.155 (name); a short straight-line helper written out from its behaviour.
void JobListManager_MemCleanup_Terrain(void*)
{
    char* value1 = BSTSingletonSDMBase_pinstanceS_BGSBtoDB;
    char* value2 = *reinterpret_cast<char**>(value1);
    (*reinterpret_cast<void (***)(char*)>(value1))[2](value1);
    char* value4 = BSTSingletonSDMBase_pinstanceS_BGSBttDB;
    char* value5 = *reinterpret_cast<char**>(value4);
    (*reinterpret_cast<void (***)(char*)>(value4))[2](value4);
    char* value7 = BSTSingletonSDMBase_pinstanceS_BGSBtrDB;
    char* value8 = *reinterpret_cast<char**>(value7);
    (*reinterpret_cast<void (***)(char*)>(value7))[2](value7);
}

// @f4 0x140cbdd20  game/misc/JobListManager.cpp:1144
namespace ns_JobListManager_MemCleanup_VisData {
extern char* BSTSingletonSDMBase_pinstanceS_BSVisDB;
extern char* BSTSingletonSDMBase_pinstanceS_BGSTerrainVisibilityDataDB;

// src: PDB 1.10.155 (name); a short straight-line helper written out from its behaviour.
void JobListManager_MemCleanup_VisData(void*)
{
    char* value1 = BSTSingletonSDMBase_pinstanceS_BGSTerrainVisibilityDataDB;
    char* value2 = *reinterpret_cast<char**>(value1);
    (*reinterpret_cast<void (***)(char*)>(value1))[2](value1);
    char* value4 = BSTSingletonSDMBase_pinstanceS_BSVisDB;
    char* value5 = *reinterpret_cast<char**>(value4);
    (*reinterpret_cast<void (***)(char*)>(value4))[2](value4);
}
}   // namespace ns_JobListManager_MemCleanup_VisData

// @f4 0x140cbdd50  game/misc/JobListManager.cpp:1150
namespace ns_JobListManager_MemCleanup_FaceGen {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

void CompactingStore_BatchDeallocateOperation_ctor(__int64);
void MemoryManager_UpdateInitState(__int64, __int64);
void MemoryManager_BeginBatchDeallocateCompactable(__int64, __int64);
void BSFaceGenDB_FlushReleases(int);
void CompactingStore_BatchDeallocateOperation_dtor(__int64);

// src: PDB 1.10.155 — JobListManager::MemCleanup_FaceGen
void JobListManager_MemCleanup_FaceGen(void*)
{
    // CompactingStore::BatchDeallocateOperation op;
    __declspec(align(128)) char op[0x80];
    CompactingStore_BatchDeallocateOperation_ctor((__int64)op);
    if (MemoryManager_Instance_uiinitFence != 2u)
        MemoryManager_UpdateInitState((__int64)(char*)MemoryManager_Instance_cbuffer, (__int64)&MemoryManager_Instance_uiinitFence);
    MemoryManager_BeginBatchDeallocateCompactable((__int64)MemoryManager_Instance_cbuffer, (__int64)op);
    BSFaceGenDB_FlushReleases(0);
    CompactingStore_BatchDeallocateOperation_dtor((__int64)op);
}
}   // namespace ns_JobListManager_MemCleanup_FaceGen

// @f4 0x140cbddc0  game/misc/JobListManager.cpp:1158
namespace ns_JobListManager_MemCleanup_Models {
void ModelLoader_ClearUnusedModels(char*, uint32_t);
extern char* BSTSingletonSDMBase_pinstanceS_ModelLoader;

// src: PDB 1.10.155 (name); a short helper written out from its behaviour.
void JobListManager_MemCleanup_Models(void*)
{
    char* value1 = BSTSingletonSDMBase_pinstanceS_ModelLoader;
    if (value1 != 0) {
        ModelLoader_ClearUnusedModels(value1, 0);
    }
}
}   // namespace ns_JobListManager_MemCleanup_Models

// @f4 0x140cbdde0  game/misc/JobListManager.cpp:1164
namespace ns_JobListManager_MemCleanup_TexPurge {
void BSTextureDB_PurgeUnusedTextures(int mode);

void JobListManager_MemCleanup_TexPurge(void*)
{
	BSTextureDB_PurgeUnusedTextures(0);
}
}   // namespace ns_JobListManager_MemCleanup_TexPurge

// @f4 0x140cbddf0  game/misc/JobListManager.cpp:1169
namespace ns_JobListManager_MemCleanup_HkxDB {
extern "C" void CompactingStore_BatchDeallocateOperation_ctor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* self, void* arg);
extern "C" void MemoryManager_BeginBatchDeallocateCompactable(void* self, void* arg);
extern "C" void BShkbHkxDB_PurgeCache(int arg);
extern "C" void CompactingStore_BatchDeallocateOperation_dtor(void* self);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

extern "C" void JobListManager_MemCleanup_HkxDB()
{
    __declspec(align(128)) uint8_t op[0x80];
    void* p = op;
    CompactingStore_BatchDeallocateOperation_ctor(p);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_BeginBatchDeallocateCompactable(&MemoryManager_Instance_cbuffer, p);
    BShkbHkxDB_PurgeCache(0);
    CompactingStore_BatchDeallocateOperation_dtor(p);
}
}   // namespace ns_JobListManager_MemCleanup_HkxDB

// @f4 0x140cbde60  game/misc/JobListManager.cpp:1176
namespace ns_JobListManager_MemCleanup_Material {
// The wrapper carrying the base pointer.  src: reasoned name
struct BaseRef {
    void* __this;   // +0x00
};

// The global manager object.  src: data in the executable
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;

// Runs the operation on the manager's sub-object.  src: traced callee
extern "C" void BSResource_EntryBucketQueue_Process_lambda_8478b32b(void* pTarget, BaseRef* pRef);

// Runs the operation with the manager's base pointer.  src: reasoned name
void JobListManager_MemCleanup_Material(void* unused)
{
    (void)unused;

    char* pBase = (char*)BSTSingletonSDMBase_pinstanceS_BSMaterialDB + 0x100;

    BaseRef ref;
    ref.__this = pBase;

    BSResource_EntryBucketQueue_Process_lambda_8478b32b(pBase + 0x100600, &ref);
}
}   // namespace ns_JobListManager_MemCleanup_Material

// @f4 0x140cbdea0  game/misc/JobListManager.cpp:1181
namespace ns_JobListManager_MemCleanup_TempEffects {
void DeferredDeleter_DeleteTempEffects();

void JobListManager_MemCleanup_TempEffects(void*)
{
    DeferredDeleter_DeleteTempEffects();
}
}   // namespace ns_JobListManager_MemCleanup_TempEffects

// @f4 0x140cbdeb0  game/misc/JobListManager.cpp:1188
namespace ns_JobListManager_ScriptClear {
// src: reasoned name

void Script_ClearOptimizations();
void* ScriptLocals_ClearOptimizations();

void JobListManager_ScriptClear(void*)
{
    Script_ClearOptimizations();
    ScriptLocals_ClearOptimizations();
}
}   // namespace ns_JobListManager_ScriptClear

// @f4 0x140cbded0  game/misc/JobListManager.cpp:1196
class Main;
extern Main* appMain;
void Main_PostSwapProcess(void*);

void JobListManager_PostSwap(void*)
{
    Main_PostSwapProcess(appMain);
}

// @f4 0x140cbdef0  game/misc/JobListManager.cpp:1202
namespace ns_JobListManager_NonRendersafeAI {
class Main;
extern Main* appMain;
class TES;
extern TES* tes;
void TES_RunReferenceMovement(void*);
void Main_UpdateNonRenderSafeAITasks(void*);

void JobListManager_NonRendersafeAI(void*)
{
    TES_RunReferenceMovement(tes);
    Main_UpdateNonRenderSafeAITasks(appMain);
}
}   // namespace ns_JobListManager_NonRendersafeAI

// @f4 0x140cbdf20  game/misc/JobListManager.cpp:1213
namespace ns_JobListManager_UpdateHUDDataModel {
extern void* BSTSingletonSDMBase_pinstanceS_GameUIModel;
void GameUIModel_UpdateDataModels(void*);

void JobListManager_UpdateHUDDataModel(void*)
{
    GameUIModel_UpdateDataModels(BSTSingletonSDMBase_pinstanceS_GameUIModel);
}
}   // namespace ns_JobListManager_UpdateHUDDataModel

// @f4 0x140cbdf40  game/misc/JobListManager.cpp:1222
namespace ns_JobListManager_SetThreadStageJob {
void BSThreadStagesManager_SetThreadStage();

void JobListManager_SetThreadStageJob(void)
{
    BSThreadStagesManager_SetThreadStage();
}
}   // namespace ns_JobListManager_SetThreadStageJob

// @f4 0x140cbdf50  game/misc/JobListManager.cpp:1232
namespace ns_JobListManager_PlayerClothFilter {
namespace BSClothUtils
{
struct BSTransformSet
{
    char pad0[0x88];
    uint64_t BoneMap_pBuffer; // +0x88
    char pad90[0xF8];
    unsigned int uiRootIdx; // +0x188
};
}

uint64_t TESObjectREFR_FindReferenceFor3D(uint64_t);

extern uint64_t pPlayer;

bool JobListManager_PlayerClothFilter(uint64_t apTransformSet)
{
    bool bplayerCloth;
    if (apTransformSet != 0) {
        const uint32_t value121 = reinterpret_cast<BSClothUtils::BSTransformSet*>(apTransformSet)->uiRootIdx;
        if (value121 != 0xffffffffu) {
            const uint64_t value231 = reinterpret_cast<BSClothUtils::BSTransformSet*>(apTransformSet)->BoneMap_pBuffer;
            const uint64_t value351 = pPlayer;
            const uint64_t value421 = *reinterpret_cast<const uint64_t*>(value231 + (static_cast<uint64_t>(value121) * 8));
            const uint64_t callResult461 = TESObjectREFR_FindReferenceFor3D(value421);
            bplayerCloth = value351 == callResult461;
        } else {
            bplayerCloth = static_cast<bool>(0);
        }
    } else {
        bplayerCloth = static_cast<bool>(0);
    }
    return bplayerCloth;
}
}   // namespace ns_JobListManager_PlayerClothFilter

// @f4 0x140cbdfa0  game/misc/JobListManager.cpp:1245
class PlayerCharacter;
extern PlayerCharacter* pPlayer;



namespace BSClothUtils
{
    class BSTransformSet
    {
    public:
        unsigned char pad00[0x88];
        NiAVObject** BoneMap;
        unsigned char pad90[0xF8];
        unsigned int uiRootIdx;
    };
}

class JobListManager
{
public:
    static bool NonPlayerClothFilter(BSClothUtils::BSTransformSet* apTransformSet);
};

// src: PC_PDB_2019 0x140cbdfa0
bool JobListManager::NonPlayerClothFilter(BSClothUtils::BSTransformSet* apTransformSet)
{
    bool result = false;
    if (apTransformSet != nullptr)
    {
        unsigned int rootIdx = apTransformSet->uiRootIdx;
        if (rootIdx != 0xFFFFFFFF)
        {
            NiAVObject** boneMap = apTransformSet->BoneMap;
            void* globalRef = pPlayer;
            NiAVObject* bone = boneMap[rootIdx];
            void* foundRef = TESObjectREFR::FindReferenceFor3D(bone);
            result = (globalRef == foundRef);
        }
    }
    return !result;
}

// @f4 0x140cbdff0  game/misc/JobListManager.cpp:1254
namespace ns_JobListManager_BuildClothJobs {
extern __declspec(thread) int32_t etMemContextS;

struct ThreadAllocContext {
    int32_t previous;
    void Enter(int32_t context) {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() {
        etMemContextS = previous;
    }
};

struct WindUpdateData {
    float fWindDirectionX;
    float fWindDirectionY;
    float fWindMinSpeed;
    float fWindMaxSpeed;
    float fWindFrequency;
    WindUpdateData() : fWindDirectionX(0.0f), fWindDirectionY(0.0f), fWindMinSpeed(0.0f), fWindMaxSpeed(0.0f), fWindFrequency(0.0f) {}
};

namespace BSClothUtils {
class BSTransformSet;
}

namespace BSJobs {
class JobListLocal;
class JobList {
public:
    JobListLocal* pJob;
    bool IsSubmitted() const;
};
}

class bhkWorld {
public:
    void SetGlobalWindActivated(bool abActivated);
    void UpdateGlobalWindValues(WindUpdateData const& arData);
    void InitializeClothJobs(uint32_t auiJobCount);
    void BuildClothJobsForStep(BSJobs::JobList* apJobList, bool (*apFilter)(BSClothUtils::BSTransformSet*));
};

class TESObjectCELL {
public:
    bhkWorld* GetHavokWorld();
};

class TESObjectREFR {
public:
    uint64_t unk00, SourceFiles, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, mLock, pSinksA_pBuffer, unk70, unk78;
    uint64_t pPendingRegistersA_pBuffer, unk88, unk90, pPendingUnregistersA_pBuffer, unkA0, unkA8, unkB0;
    TESObjectCELL* pParentCell;
    bool GetInterior() const;
};

class Sky {
public:
    static Sky* GetInstance();
    void GetWindUpdateData(WindUpdateData& arData) const;
};

extern TESObjectREFR* pPlayer;
extern BSJobs::JobList* JobListManager_pPlayerClothJobList;
void BSJobs_JobList_Wait(BSJobs::JobList* apJobList);
uint32_t BSJobs_GetNumJobThreads();

namespace JobListManager {

bool NonPlayerClothFilter(BSClothUtils::BSTransformSet* apTransformSet);

// src: PC_PDB_2019 0x140cbdff0
void BuildClothJobs(BSJobs::JobList* apJobList) {
    ThreadAllocContext allocContext;
    allocContext.Enter(0x3a);

    TESObjectCELL* pcell = pPlayer->pParentCell;
    if (pcell) {
        bhkWorld* pworld = pcell->GetHavokWorld();
        if (pworld) {
            Sky* pSky = Sky::GetInstance();
            if (pSky) {
                if (!pPlayer->GetInterior()) {
                    pworld->SetGlobalWindActivated(true);
                    WindUpdateData updateData;
                    pSky->GetWindUpdateData(updateData);
                    pworld->UpdateGlobalWindValues(updateData);
                } else {
                    pworld->SetGlobalWindActivated(false);
                }
            }
            if (JobListManager_pPlayerClothJobList->IsSubmitted()) {
                BSJobs_JobList_Wait(JobListManager_pPlayerClothJobList);
            }
            pworld->InitializeClothJobs(BSJobs_GetNumJobThreads());
            pworld->BuildClothJobsForStep(apJobList, &NonPlayerClothFilter);
        }
    }

    allocContext.Leave();
}

} // namespace JobListManager
}   // namespace ns_JobListManager_BuildClothJobs

// @f4 0x140cbf070  bsmain/BSQueuedResourceCollection.h:251
namespace ns_JobListManager_lambda_d43844b9_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t Ctrl;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_TRI;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool JobListManager_lambda_d43844b9_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_TRI;
    Entry* entry = *aHandle;
    uint32_t state = entry->Ctrl & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(manager->pending, entry);
        entry->Ctrl;
    }
    return true;
}
}   // namespace ns_JobListManager_lambda_d43844b9_operator_call

// @f4 0x140cbf0c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_JobListManager_lambda_d43844b9_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_TRI;

void BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool JobListManager_lambda_d43844b9_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_TRI);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_JobListManager_lambda_d43844b9_helper_func_cdecl

// @f4 0x140cbf140  game/misc/JobListManager.cpp:446
namespace ns_JobListManager_JOBFUNC_Signal {
// Does nothing (an empty override or callback).
void JobListManager_JOBFUNC_Signal()
{
}
}   // namespace ns_JobListManager_JOBFUNC_Signal

// @f4 0x140cbf150  game/misc/JobListManager.cpp:453
namespace ns_JobListManager_JOBFUNC_Sync {
// Does nothing (an empty override or callback).
void JobListManager_JOBFUNC_Sync()
{
}
}   // namespace ns_JobListManager_JOBFUNC_Sync

// @f4 0x140cbf160  game/misc/JobListManager.cpp:1465
void BSThreadStagesManager_WaitOnThreadStage(uint32_t, uint32_t);
void BSJobs_JobList_Wait(char*);
extern char* JobListManager_pPostPhysicsUpdateJobList;
extern void* imp_WaitForSingleObjectEx;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void JobListManager_lambda_051171c2_helper_func_cdecl(char* parameter0, uint32_t arg1)
{
    uint32_t value1 = 5 - 4;
    BSThreadStagesManager_WaitOnThreadStage(value1, 5);
    char* value3 = JobListManager_pPostPhysicsUpdateJobList;
    char* value4 = *reinterpret_cast<char**>((value3 + 0x8));
    uint32_t value5 = arg1 | 0xffffffff;
    reinterpret_cast<void (*)(char*, uint32_t, uint32_t)>(imp_WaitForSingleObjectEx)(value4, value5, 0);
    BSJobs_JobList_Wait(value3);
}

// @f4 0x140cbf1a0  game/misc/JobListManager.cpp:935
namespace ns_JobListManager_lambda_1677db30_helper_func_cdecl {
extern "C" void BSRagdollContactListenerModifierInterface_ProcessQueue(void* self);
extern "C" void BGSWaterCollisionManager_Update(float value);
extern "C" void* TESObjectCELL_GetbhkWorld(void* self);
extern "C" void hknpBSWorld_ProcessDeferredCommands();
extern "C" void BSJobs_JobList_Submit(void* self, uint32_t a, uint32_t b);

extern "C" void* BSTSingletonSDMBase_pinstanceS_BSRagdollContactListenerModifierInterface;
extern "C" float bhkWorld_fPhysicsUpdateTimeS;
extern "C" layout::TES* tes;
extern "C" void* BSTSingletonExplicit_ExteriorCellSingleton_QinstancePtr_pInstanceS;
extern "C" void* JobListManager_pPostPhysicsUpdateJobList;

extern "C" void JobListManager_lambda_1677db30_helper_func_cdecl()
{
    BSRagdollContactListenerModifierInterface_ProcessQueue(BSTSingletonSDMBase_pinstanceS_BSRagdollContactListenerModifierInterface);
    BGSWaterCollisionManager_Update(bhkWorld_fPhysicsUpdateTimeS);

    void* cell = tes->pInteriorCell;
    void* world;
    if (cell != nullptr) {
        world = TESObjectCELL_GetbhkWorld(cell);
    } else {
        world = *reinterpret_cast<void**>(BSTSingletonExplicit_ExteriorCellSingleton_QinstancePtr_pInstanceS);
    }

    if (world != nullptr) {
        hknpBSWorld_ProcessDeferredCommands();
        reinterpret_cast<bhkWorld*>(world)->Update(0);
    }

    BSJobs_JobList_Submit(JobListManager_pPostPhysicsUpdateJobList, 0, 0);
}
}   // namespace ns_JobListManager_lambda_1677db30_helper_func_cdecl

// @f4 0x140cbf220  game/misc/JobListManager.cpp:1477
namespace ns_JobListManager_lambda_7f910135_helper_func_cdecl {
void TESObjectCELL_PerformQueuedChildAttaches();

void JobListManager_lambda_7f910135_helper_func_cdecl(void)
{
    TESObjectCELL_PerformQueuedChildAttaches();
}
}   // namespace ns_JobListManager_lambda_7f910135_helper_func_cdecl

// @f4 0x140cbf230  game/misc/JobListManager.cpp:1530
namespace ns_JobListManager_lambda_aee5316a_helper_func_cdecl {
void JobListManager_lambda_aee5316a_operator_call(int, void*);

void JobListManager_lambda_aee5316a_helper_func_cdecl(void* apArg1)
{
    JobListManager_lambda_aee5316a_operator_call(0, apArg1);
}
}   // namespace ns_JobListManager_lambda_aee5316a_helper_func_cdecl

// @f4 0x140cbf240  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_JobListManager {
// Fills count consecutive pointer slots of an array's heap block, starting at index, with a copy of *value.

void BSTArray_ConstructItems_JobListManager(BSTArrayHeapAllocator* block, uint32_t aiStartIndex, uint32_t aiCount, void* const* aP0)
{
    void** ploc = static_cast<void**>(block->data) + aiStartIndex;
    if (aiCount != 0)
    {
        uint64_t remaining = aiCount;
        do
        {
            new (ploc) void*(*aP0);
            ++ploc;
        } while (--remaining != 0);
    }
}
}   // namespace ns_BSTArray_ConstructItems_JobListManager

// @f4 0x140cbf270  bsresource/bsresourceentryqueue.h:275
namespace ns_BSResource_EntryBucketQueue_Process_lambda_8478b32b {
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

void BSResource_EntryDBBase_ReleaseEntry_BSMaterialDB(void* target, BSResource_Entry* node, uint32_t index);

// Takes the next slot of a ring, pops one node under that slot's lock and hands it on; repeats while nodes remain.
void BSResource_EntryBucketQueue_Process_lambda_8478b32b(BSResource_EntryBucketQueue* ring, NodeSink* aFunctor)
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
        BSResource_EntryDBBase_ReleaseEntry_BSMaterialDB(aFunctor->__this, node, index);
    }
}
}   // namespace ns_BSResource_EntryBucketQueue_Process_lambda_8478b32b

// @f4 0x140cbf4a0  bscore/BSTArray.inl:43
namespace ns_BSTArray_JobListManager_ManagerJL_BSTArrayHeapAllocator_ctor { class ManagerJL; }   // JobListManager::ManagerJL
template BSTArray<ns_BSTArray_JobListManager_ManagerJL_BSTArrayHeapAllocator_ctor::ManagerJL*, BSTArrayHeapAllocator>::BSTArray();

// @f4 0x140cbf580  game/misc/JobListManager.cpp:478
namespace ns_JobListManager_ManagerJL_ctor {
// src: PC_PDB_2019 0x140cbf580
// JobListManager::ManagerJL::ManagerJL (Game/Misc/JobListManager.cpp): a job list that signals its own "jobs done"
// event flag, with no end function yet.
extern "C" __declspec(dllimport) void* __stdcall CreateEventA(void* lpEventAttributes, int bManualReset,
                                                              int bInitialState, const char* lpName);

// src: PC_PDB_2019 (BSEventFlag)
class BSEventFlag
{
public:
    BSEventFlag() { hEvent = CreateEventA(0, 0, 0, 0); }
    void* hEvent;
};

namespace BSJobs
{
    // src: PC_PDB_2019 (BSJobs::JobList, reduced)
    class JobList
    {
    public:
        JobList(const BSFixedString& arName, unsigned char aPriority, unsigned int aNumThreads, unsigned int auiMaxJobs,
                unsigned int auiMaxSyncs, bool abStatic, BSEventFlag* apDoneFlag, bool abUnk);
        void* pImpl;   // 00
    };
}

namespace JobListManager
{
    struct JOBFUNC;

    // src: PC_PDB_2019 (JobListManager::ManagerJL)
    class ManagerJL : public BSJobs::JobList
    {
    public:
        ManagerJL(const BSFixedString& arName, unsigned char aPrioritiy, unsigned int aNumThreads, unsigned int auiMaxJobs,
                  unsigned int auiMaxSyncs, bool abStatic);
        BSEventFlag JobsDone;        // 08
        const JOBFUNC* pEndFunc;     // 10
    };

    ManagerJL::ManagerJL(const BSFixedString& arName, unsigned char aPrioritiy, unsigned int aNumThreads,
                         unsigned int auiMaxJobs, unsigned int auiMaxSyncs, bool abStatic)
        : BSJobs::JobList(arName, aPrioritiy, aNumThreads, auiMaxJobs, auiMaxSyncs, abStatic, &JobsDone, false),
          pEndFunc(0)
    {
    }
}
}   // namespace ns_JobListManager_ManagerJL_ctor

// @f4 0x140cbf6c0  bscore/BSTArray.inl:155
namespace ns_BSTArray_JobListManager_ManagerJL_BSTArrayHeapAllocator_dtor { class ManagerJL; }   // JobListManager::ManagerJL
template BSTArray<ns_BSTArray_JobListManager_ManagerJL_BSTArrayHeapAllocator_dtor::ManagerJL*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x140cbf760  VC/Memory:1398
namespace ns_std_unique_ptr_dtor_JobListManager {
struct ManagerJL { char pad00[0x8]; BSEventFlag JobsDone; };   // the members used here
struct std_unique_ptr_JobListManager_ManagerJL { ManagerJL* _Myptr; };   // the members used here

void BSJobs_JobList_dtor(char*);
void MemoryManager_UpdateInitState(char*, uint32_t*);
void MemoryManager_Deallocate(char*, void*, uint32_t);
extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void* imp_CloseHandle;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void std_unique_ptr_dtor_JobListManager(std_unique_ptr_JobListManager_ManagerJL* self)
{
    ManagerJL* value1 = self->_Myptr;
    if (value1 != 0) {
        char* value2 = reinterpret_cast<char*>(value1->JobsDone.hEvent);
        reinterpret_cast<void (*)(char*)>(imp_CloseHandle)(value2);
        BSJobs_JobList_dtor(reinterpret_cast<char*>(value1));
        uint32_t value5 = MemoryManager_Instance_uiinitFence;
        if (value5 != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value1, 0);
    }
}
}   // namespace ns_std_unique_ptr_dtor_JobListManager

// @f4 0x140cbf7c0
namespace ns_JobListManager_ManagerJL_dtor {
namespace JobListManager
{
struct ManagerJL
{
    char pad0[0x8];
    char* JobsDone; // +0x8
};
}

void BSJobs_JobList_dtor(char*);
extern void* imp_CloseHandle;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void JobListManager_ManagerJL_dtor(char* self)
{
    char* value1 = reinterpret_cast<JobListManager::ManagerJL*>(self)->JobsDone;
    reinterpret_cast<void (*)(char*)>(imp_CloseHandle)(value1);
    BSJobs_JobList_dtor(self);
}
}   // namespace ns_JobListManager_ManagerJL_dtor

// @f4 0x140cbf7e0  game/misc/JobListManager.cpp:178
namespace ns_JobListManager_ServingThread_dtor {
namespace JobListManager
{
struct ServingThread
{
    char pad0[0x58];
    char* NewWork; // +0x58
    char* WorkDone; // +0x60
};
}

void BSThread_dtor(char*);
extern char JobListManager_ServingThread_vftable[];
extern char* BSTSingletonSDMBase_pinstanceS_JobListManager;
extern void* imp_CloseHandle;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void JobListManager_ServingThread_dtor(char* self)
{
    *reinterpret_cast<char**>(self) = JobListManager_ServingThread_vftable;
    char* value1 = reinterpret_cast<JobListManager::ServingThread*>(self)->WorkDone;
    reinterpret_cast<void (*)(char*)>(imp_CloseHandle)(value1);
    char* value3 = reinterpret_cast<JobListManager::ServingThread*>(self)->NewWork;
    reinterpret_cast<void (*)(char*)>(imp_CloseHandle)(value3);
    BSTSingletonSDMBase_pinstanceS_JobListManager = 0;
    BSThread_dtor(self);
}
}   // namespace ns_JobListManager_ServingThread_dtor

// @f4 0x140cbf820  VC/Memory:1310
void std_unique_ptr_reset_JobListManager(void*, int);

void* std_unique_ptr_operator_assign_JobListManager(void* apArg1)
{
    std_unique_ptr_reset_JobListManager(apArg1, 0);
    return apArg1;
}

// @f4 0x140cbf8e0  game/misc/JobListManager.cpp:1460
namespace ns_JobListManager_lambda_051171c2_operator_call {
void BSThreadStagesManager_WaitOnThreadStage(uint32_t, uint32_t);
void BSJobs_JobList_Wait(char*);
extern char* JobListManager_pPostPhysicsUpdateJobList;
extern void* imp_WaitForSingleObjectEx;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void JobListManager_lambda_051171c2_operator_call(char* self, uint32_t parameter0)
{
    uint32_t value1 = 5 - 4;
    BSThreadStagesManager_WaitOnThreadStage(value1, 5);
    char* value3 = JobListManager_pPostPhysicsUpdateJobList;
    char* value4 = *reinterpret_cast<char**>((value3 + 0x8));
    uint32_t value5 = parameter0 | 0xffffffff;
    reinterpret_cast<void (*)(char*, uint32_t, uint32_t)>(imp_WaitForSingleObjectEx)(value4, value5, 0);
    BSJobs_JobList_Wait(value3);
}
}   // namespace ns_JobListManager_lambda_051171c2_operator_call

// @f4 0x140cbf920  game/misc/JobListManager.cpp:916
namespace ns_JobListManager_lambda_1677db30_operator_call {
class bhkWorld;

class TESObjectCELL {
public:
    bhkWorld* GetHavokWorld();
};

// Context holding the current cell at offset 0x58.
struct CellContext {
    void* unk00;
    void* unk01;
    void* unk02;
    void* unk03;
    void* unk04;
    void* unk05;
    void* unk06;
    void* unk07;
    void* unk08;
    void* unk09;
    void* unk0a;
    TESObjectCELL* cell;
};

// Vtable layout: the dispatched method lives at offset 0x140.
struct HavokVTable {
    void* fn00;
    void* fn01;
    void* fn02;
    void* fn03;
    void* fn04;
    void* fn05;
    void* fn06;
    void* fn07;
    void* fn08;
    void* fn09;
    void* fn0a;
    void* fn0b;
    void* fn0c;
    void* fn0d;
    void* fn0e;
    void* fn0f;
    void* fn10;
    void* fn11;
    void* fn12;
    void* fn13;
    void* fn14;
    void* fn15;
    void* fn16;
    void* fn17;
    void* fn18;
    void* fn19;
    void* fn1a;
    void* fn1b;
    void* fn1c;
    void* fn1d;
    void* fn1e;
    void* fn1f;
    void* fn20;
    void* fn21;
    void* fn22;
    void* fn23;
    void* fn24;
    void* fn25;
    void* fn26;
    void* fn27;
    void (*dispatch)(void* self, int flags);
};

extern void* BSTSingletonSDMBase_pinstanceS_BSRagdollContactListenerModifierInterface;
extern "C" void BSRagdollContactListenerModifierInterface_ProcessQueue(void* p);
extern "C" void BGSWaterCollisionManager_Update(float amount);
extern float bhkWorld_fPhysicsUpdateTimeS;
extern CellContext* tes;
extern bhkWorld** BSTSingletonExplicit_ExteriorCellSingleton_QinstancePtr_pInstanceS;
extern void* JobListManager_pPostPhysicsUpdateJobList;

extern "C" void hknpBSWorld_ProcessDeferredCommands();
extern "C" void BSJobs_JobList_Submit(void* target, int a, int b);

// Named after its address; no provenance is known for this entry point.
void JobListManager_lambda_1677db30_operator_call() {
    BSRagdollContactListenerModifierInterface_ProcessQueue(BSTSingletonSDMBase_pinstanceS_BSRagdollContactListenerModifierInterface);
    BGSWaterCollisionManager_Update(bhkWorld_fPhysicsUpdateTimeS);

    TESObjectCELL* cell = tes->cell;
    bhkWorld* world;
    if (cell)
        world = cell->GetHavokWorld();
    else
        world = *BSTSingletonExplicit_ExteriorCellSingleton_QinstancePtr_pInstanceS;

    if (world) {
        hknpBSWorld_ProcessDeferredCommands();
        HavokVTable* vt = *(HavokVTable**)world;
        vt->dispatch(world, 0);
    }

    return BSJobs_JobList_Submit(JobListManager_pPostPhysicsUpdateJobList, 0, 0);
}
}   // namespace ns_JobListManager_lambda_1677db30_operator_call

// @f4 0x140cbf9b0  game/misc/JobListManager.cpp:1521
namespace ns_JobListManager_lambda_aee5316a_operator_call {
struct Type;

struct Type
{
	unsigned __int64 a0[1];
};

extern unsigned __int64 appMain;
extern unsigned int JobListManager_ActorProcessJobListIndex;
extern Type* JobListManager_pJobListA;
extern unsigned int JobListManager_ActorRagdollVelocityUpdateListIndex;
extern unsigned int JobListManager_CellAttachJobListIndex;
extern unsigned int JobListManager_DynamicJobListIndex;
void BSThreadStagesManager_SetThreadStage(unsigned int);
void CELLJobs_Clear(unsigned int);
void ProcessLists_ResetJobs();
void ResetParticleUpdates();
void Main_OnIdle_PostThreadsProcess(unsigned __int64);
void BSJobs_JobList_Wait(unsigned __int64);
void Main_OnIdle_UpdateTimer(unsigned __int64);

void JobListManager_lambda_aee5316a_operator_call()
{
	BSThreadStagesManager_SetThreadStage(1);
	CELLJobs_Clear(0);
	ProcessLists_ResetJobs();
	ResetParticleUpdates();
	Main_OnIdle_PostThreadsProcess(appMain);
	BSJobs_JobList_Wait(JobListManager_pJobListA->a0[(unsigned __int64)JobListManager_ActorProcessJobListIndex]);
	BSJobs_JobList_Wait(JobListManager_pJobListA->a0[(unsigned __int64)JobListManager_ActorRagdollVelocityUpdateListIndex]);
	BSJobs_JobList_Wait(JobListManager_pJobListA->a0[(unsigned __int64)JobListManager_CellAttachJobListIndex]);
	BSJobs_JobList_Wait(JobListManager_pJobListA->a0[(unsigned __int64)JobListManager_DynamicJobListIndex]);
	Main_OnIdle_UpdateTimer(appMain);
}
}   // namespace ns_JobListManager_lambda_aee5316a_operator_call

// @f4 0x140cbfa50  VC/Memory:1149
namespace ns_std_default_delete_JobListManager_ManagerJL_operator_call {
void BSJobs_JobList_dtor(char*);
void MemoryManager_UpdateInitState(char*, uint32_t*);
void MemoryManager_Deallocate(char*, char*, uint32_t);
extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void* imp_CloseHandle;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void std_default_delete_JobListManager_ManagerJL_operator_call(char* self, char* _Ptr)
{
    if (_Ptr != 0) {
        char* value1 = *reinterpret_cast<char**>((_Ptr + 0x8));
        reinterpret_cast<void (*)(char*)>(imp_CloseHandle)(value1);
        BSJobs_JobList_dtor(_Ptr);
        uint32_t value4 = MemoryManager_Instance_uiinitFence;
        if (value4 != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, _Ptr, 0);
    }
}
}   // namespace ns_std_default_delete_JobListManager_ManagerJL_operator_call

// @f4 0x140cbfac0
namespace ns_BSResource_Entry_scalar_deleting_dtor_BSShaderData {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSResource_EntryBase_dtor(void*, int);

void* BSResource_Entry_scalar_deleting_dtor_BSShaderData(void* apArg1, int apArg2)
{
    BSResource_EntryBase_dtor(apArg1, apArg2);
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
}   // namespace ns_BSResource_Entry_scalar_deleting_dtor_BSShaderData

// @f4 0x140cbfb20
namespace ns_JobListManager_ManagerJL_scalar_deleting_dtor {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);
extern "C" void BSJobs_JobList_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* imp_CloseHandle;
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

struct ManagerJL {
    void* pJob;
    void* JobsDone;
};

extern "C" ManagerJL* JobListManager_ManagerJL_scalar_deleting_dtor(ManagerJL* self, uint32_t flags)
{
    CloseHandle(self->JobsDone);
    BSJobs_JobList_dtor(self);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_JobListManager_ManagerJL_scalar_deleting_dtor

// @f4 0x140cbfb90
namespace ns_JobListManager_ServingThread_scalar_deleting_dtor {
struct ServingThread;

struct ServingThread
{
    void* m0; // +0x0
    uint8_t pad8[0x50];
    void* NewWork; // +0x58
    void* WorkDone; // +0x60
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char JobListManager_ServingThread_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_JobListManager;
extern "C" __declspec(dllimport) void* __stdcall CloseHandle(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSThread_dtor(void*);

void* JobListManager_ServingThread_scalar_deleting_dtor(ServingThread* apArg1, int apArg2)
{
    apArg1->m0 = JobListManager_ServingThread_vftable;
    CloseHandle(apArg1->WorkDone);
    CloseHandle(apArg1->NewWork);
    BSTSingletonSDMBase_pinstanceS_JobListManager = 0;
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
}   // namespace ns_JobListManager_ServingThread_scalar_deleting_dtor

// @f4 0x140cbfc20  bscore/BSTArray.inl:602
namespace ns_BSTArray_JobListManager_ManagerJL_BSTArrayHeapAllocator_Add { class ManagerJL; }   // JobListManager::ManagerJL
template unsigned int BSTArray<ns_BSTArray_JobListManager_ManagerJL_BSTArrayHeapAllocator_Add::ManagerJL*, BSTArrayHeapAllocator>::Add(ns_BSTArray_JobListManager_ManagerJL_BSTArrayHeapAllocator_Add::ManagerJL*&&);

// @f4 0x140cbfc80  bscore/BSTArray.inl:584
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_JobListManager_ManagerJL_BSTArrayHeapAllocator_Add_2(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t iindex = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (iindex != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[iindex];
        if (slot) {
            *slot = item;
        }
    }
    return iindex;
}

// @f4 0x140cbfce0  bscore/BSTArray.inl:731
namespace ns_BSTArray_JobListManager_ManagerJL_BSTArrayHeapAllocator_AddUninitialized { class ManagerJL; }   // JobListManager::ManagerJL
template unsigned int BSTArray<ns_BSTArray_JobListManager_ManagerJL_BSTArrayHeapAllocator_AddUninitialized::ManagerJL*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140cbfd80  bscore/BSTArray.inl:1188
namespace ns_BSTArray_JobListManager_ManagerJL_BSTArrayHeapAllocator_Clear { class ManagerJL; }   // JobListManager::ManagerJL
template void BSTArray<ns_BSTArray_JobListManager_ManagerJL_BSTArrayHeapAllocator_Clear::ManagerJL*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140cbfdd0  bsresource/bsresourceentrycache.h:796
namespace ns_BSResource_REntryCache_Destroy_BSShaderData {
struct OwnedObject;
struct LocalOwnedObject;

// Allocator instance used for the block and the lock word that guards it.
extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void BSResource_EntryBase_dtor(LocalOwnedObject*);
void MemoryManager_UpdateInitState(uint64_t*,int*);
void MemoryManager_Deallocate(uint64_t*,OwnedObject*,int);

// Runs the finaliser and hands the block to the default allocator.
void BSResource_REntryCache_Destroy_BSShaderData(void* unused, void* apEntry)
{
    if (apEntry == nullptr)
        return;

    BSResource_EntryBase_dtor((LocalOwnedObject*)apEntry);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, (OwnedObject*)apEntry, false);
}
}   // namespace ns_BSResource_REntryCache_Destroy_BSShaderData

// @f4 0x140cbfe20  bscore/BSTArray.inl:1452
namespace ns_BSTArray_JobListManager_ManagerJL_BSTArrayHeapAllocator_DestructItems { class ManagerJL; }   // JobListManager::ManagerJL
template void BSTArray<ns_BSTArray_JobListManager_ManagerJL_BSTArrayHeapAllocator_DestructItems::ManagerJL*, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);

// @f4 0x140cc0000  bsresource/BSResourceEntryDB.h:966
namespace ns_BSResource_EntryDBBase_FlushReleaseQueue_BSMaterialDB {
extern "C" void BSResource_EntryBucketQueue_Process_lambda_8478b32b(void* a, void* b);

// Stores the incoming pointer in a stack local, then hands the pointer and its
// address to the free-list helper at the referenced offset.  // src: reasoned from call target
void BSResource_EntryDBBase_FlushReleaseQueue_BSMaterialDB(char* p)
{
    char* local = p;
    BSResource_EntryBucketQueue_Process_lambda_8478b32b(p + 0x100600, &local);
}
}   // namespace ns_BSResource_EntryDBBase_FlushReleaseQueue_BSMaterialDB

// @f4 0x140cc0020  bsresource/BSResourceEntryDB.h:1700
namespace ns_BSResource_EntryDB_BSMaterialDB_DBTraits_FlushReleases_bool {
extern "C" void BSResource_EntryBucketQueue_Process_lambda_8478b32b(void* target, void** pptr);

struct BSResource_EntryDBBase {
    uint8_t arr[0x100600];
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
            BSResource_EntryBucketQueue_Process_lambda_8478b32b(p->ReleaseQueue, &ptr);
        }
    } else {
        BSResource_EntryDBBase* p = &self->inner;
        void* ptr = p->arr;
        BSResource_EntryBucketQueue_Process_lambda_8478b32b(p->ReleaseQueue, &ptr);
    }
}
}   // namespace ns_BSResource_EntryDB_BSMaterialDB_DBTraits_FlushReleases_bool

// @f4 0x140cc00b0  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_JobListManager {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_JobListManager;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_JobListManager;
Singleton* JobListManager_ServingThread_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_JobListManager()
{
    if (!BSTSingletonSDMBase_pinstanceS_JobListManager)
        BSTSingletonSDMBase_pinstanceS_JobListManager = JobListManager_ServingThread_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_JobListManager);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_JobListManager

// @f4 0x140cc00e0  bscore/bstsingleton.h:101
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_JobListManager;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_JobListManager;
Singleton* JobListManager_ServingThread_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_JobListManager()
{
    if (!BSTSingletonSDMBase_pinstanceS_JobListManager)
        BSTSingletonSDMBase_pinstanceS_JobListManager = JobListManager_ServingThread_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_JobListManager);
}

// @f4 0x140cc0170  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_JobListManager {
class ServingThread {
public:
    virtual void Destroy(bool releaseStorage);
};
extern ServingThread* BSTSingletonSDMBase_pinstanceS_JobListManager;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void BSTSingletonSDM_KillSDM_JobListManager() {
    if (BSTSingletonSDMBase_pinstanceS_JobListManager) {
        BSTSingletonSDMBase_pinstanceS_JobListManager->Destroy(false);
        BSTSingletonSDMBase_pinstanceS_JobListManager = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_JobListManager

// @f4 0x140cc01a0  bscore/bstsingleton.h:128
// JobListManager::ServingThread: the singleton object (destroyed through its virtual destructor).
class JobListManager_ServingThread {
public:
    virtual ~JobListManager_ServingThread();
};

extern JobListManager_ServingThread* BSTSingletonSDMBase_pinstanceS_JobListManager_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<JobListManager::ServingThread,BSTSingletonSDMOpStaticBuffer<JobListManager::ServingThread>>>
struct JobListManager_ServingThreadSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void JobListManager_ServingThreadSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_JobListManager_global) {
        BSTSingletonSDMBase_pinstanceS_JobListManager_global->~JobListManager_ServingThread();
        BSTSingletonSDMBase_pinstanceS_JobListManager_global = nullptr;
    }
}

// @f4 0x140cc01d0  bsresource/bsresourceentryqueue.h:71
namespace ns_BSResource_EntryQueue_Pop_BSShaderData {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct BSResource_Entry {
    uint8_t pad[0x18];
    BSResource_Entry* pNext;
};

struct BSResource_EntryQueue {
    long Lock;
    uint32_t pad_04;
    BSResource_Entry* pHead;
    BSResource_Entry** ppTail;
};

// Pops the head of a lock-protected queue into *out; returns whether one was taken.
bool BSResource_EntryQueue_Pop_BSShaderData(BSResource_EntryQueue* queue, BSResource_Entry** arpEntry)
{
    unsigned int spins = 0;
    while (_InterlockedCompareExchange(&queue->Lock, 1, 0) != 0) {
        if (spins < 10000) {
            ++spins;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();
    bool popped;
    BSResource_Entry* pentry = queue->pHead;
    if (pentry) {
        *arpEntry = pentry;
        queue->pHead = pentry->pNext;
        pentry->pNext = 0;
        popped = true;
        if (queue->pHead == 0)
            queue->ppTail = &queue->pHead;
    } else {
        popped = false;
    }
    _mm_mfence();
    _InterlockedExchange(&queue->Lock, 0);
    return popped;
}
}   // namespace ns_BSResource_EntryQueue_Pop_BSShaderData

// @f4 0x140cc0490  bsresource/BSResourceEntryDB.h:588
namespace ns_BSResource_EntryDBBase_ReleaseEntry_BSMaterialDB {
extern "C" {
extern char BSResource_REntryCache_deadbeef_BSShaderData;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
bool __fastcall BSMaterialDB_DBTraits_IsReleasable(void* entry, void* data);
void __fastcall BSMaterialDB_DBTraits_Destroy(void* data);
void __fastcall BSResource_EntryBase_dtor(void* entry);
void __fastcall MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void __fastcall MemoryManager_Deallocate(void* mgr, void* ptr, bool aligned);
void __fastcall BSResource_EntryQueue_Push_BSShaderData(void* queue, void* entry);
}

namespace BSResource {

struct VolInt {
    volatile long Value;
    explicit VolInt(long x) : Value(x) {}
};

struct Entry {
    uint32_t NameID_uiFile;
    uint32_t pad04[2];
    VolInt Ctrl;
    uint8_t pad10[0x10];
    uint8_t Data[8];
};

struct Queue {
    uint8_t pad00[0x18];
};

struct EntryDBBase {
    uint8_t pad00[0x80];
    VolInt ECache_Ctrl;
    uint32_t pad84;
    Entry** ppTable;
    uint32_t ECache_TableSize;
    uint32_t ECache_TombstoneCount;
    uint32_t ECache_Active;
    uint8_t pad9c[0x100564];
    Queue ReleaseQueue_Buckets[0x20];

    void ReleaseEntry(Entry* apEntry, uint32_t auiSlot);
};

// Releases a resource cache entry or defers it to a release queue if locked.
// src: PC_PDB_2019 0x140cc0490
void EntryDBBase::ReleaseEntry(Entry* apEntry, uint32_t auiStep) {
    VolInt desired((long)0x80000000);
    VolInt expected(0);
    uint32_t res = 1;
    if (_InterlockedCompareExchange(&ECache_Ctrl.Value, desired.Value, expected.Value) == 0) {
        _mm_mfence();
        res = 2;
        if (BSMaterialDB_DBTraits_IsReleasable(apEntry, apEntry->Data)) {
            VolInt des2((long)0x70000000);
            VolInt exp2((long)0x40000000);
            if (_InterlockedCompareExchange(&apEntry->Ctrl.Value, des2.Value, exp2.Value) == 0x40000000) {
                uint32_t cap = ECache_TableSize;
                uint32_t mask = cap - 1;
                uint32_t idx = apEntry->NameID_uiFile & mask;
                Entry** table = ppTable;
                res = 3;
                uint32_t rem = cap;
                do {
                    Entry* cur = table[idx];
                    if (cur == apEntry) {
                        table[idx] = reinterpret_cast<Entry*>(&BSResource_REntryCache_deadbeef_BSShaderData);
                        ++ECache_TombstoneCount;
                        --ECache_Active;
                        res = 0;
                        break;
                    }
                    if (cur == 0) {
                        rem = 1;
                    } else {
                        idx = (idx * 5 + 1) & mask;
                    }
                } while (--rem != 0);
            }
        }
        _mm_mfence();
        VolInt zero(0);
        _InterlockedExchange(&ECache_Ctrl.Value, zero.Value);
    }

    if (res == 0 || res == 3) {
        BSMaterialDB_DBTraits_Destroy(apEntry->Data);
        if (apEntry) {
            BSResource_EntryBase_dtor(apEntry);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apEntry, false);
        }
    } else {
        BSResource_EntryQueue_Push_BSShaderData(&ReleaseQueue_Buckets[(auiStep - 1) & 0x1f], apEntry);
    }
}

} // namespace BSResource
}   // namespace ns_BSResource_EntryDBBase_ReleaseEntry_BSMaterialDB

// @f4 0x140cc0640  game/misc/JobListManager.cpp:484
namespace ns_JobListManager_ManagerJL_Run {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* handle, unsigned long milliseconds, int alertable);

struct ManagerJL;
void BSJobs_JobList_Submit(ManagerJL* thread, void* a, void* b); // signal

struct ManagerJL
{
    void JobListManager_ManagerJL_Run(); // stop and wait

    void*  pJob;
    void*  JobsDone;               // 0x08
    void (**onStopped)(void*);   // 0x10
};

void ManagerJL::JobListManager_ManagerJL_Run()
{
    BSJobs_JobList_Submit(this, NULL, NULL);
    WaitForSingleObjectEx(JobsDone, 0xffffffff, 0);
    if (onStopped)
    {
        (*onStopped)(NULL);
    }
}
}   // namespace ns_JobListManager_ManagerJL_Run

// @f4 0x140cc06a0  game/misc/JobListManager.cpp:460
namespace ns_JobListManager_JOBFUNC_SigSync {
// Same code as 0x140043a30 (matched). Original: JobListManager::JOBFUNC::SigSync

void JobListManager_JOBFUNC_SigSync()
{
}
}   // namespace ns_JobListManager_JOBFUNC_SigSync

// @f4 0x140cc06d0  game/misc/JobListManager.cpp:216
namespace ns_JobListManager_ServingThread_Stop {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* handle, unsigned long milliseconds, int alertable);
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* handle);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// A worker thread with start/stop events.
struct ServingThread
{
    void JobListManager_ServingThread_Stop(); // stop

    uint8_t       unk00[0x58];
    void*         NewWork;  // 0x58
    void*         WorkDone;  // 0x60
    uint8_t       unk68[4];
    bool          bShutDown;   // 0x6c
    bool          bProcessing;
    volatile bool bRunning;    // 0x6e
};

void ServingThread::JobListManager_ServingThread_Stop()
{
    WaitForSingleObjectEx(WorkDone, 0xffffffff, 0);
    bShutDown = true;
    SetEvent(NewWork);
    while (bRunning)
    {
        Sleep(0);
    }
}
}   // namespace ns_JobListManager_ServingThread_Stop

// @f4 0x140cc0720  game/misc/JobListManager.cpp:260
namespace ns_JobListManager_ServingThread_ThreadProc {
typedef void* HANDLE;
typedef unsigned long DWORD;

extern "C"
{
    __declspec(dllimport) HANDLE CreateEventA(void* security, int manualReset, int initialState, const char* name);
    __declspec(dllimport) DWORD WaitForSingleObjectEx(HANDLE event, DWORD timeout, int alertable);
    __declspec(dllimport) int ResetEvent(HANDLE event);
    __declspec(dllimport) int SetEvent(HANDLE event);
    __declspec(dllimport) int CloseHandle(HANDLE handle);
}

const DWORD infiniteWait = ~0ul;

struct ThreadContext;
extern ThreadContext BSGraphics_gRenderer;

struct ServingThread
{
    enum Command
    {
        ProcessQueued = 1,
        FlushQueued = 2
    };

    std::aligned_storage<0x58, 8>::type workerState;
    HANDLE NewWork;
    HANDLE WorkDone;
    Command eState;
    volatile bool bShutDown;
    bool bProcessing;
    volatile bool bRunning;
};

void BSSystemFileStreamer_SetThreadEventFlag(HANDLE* threadEvent);
void BSGraphics_Renderer_SetContext(ThreadContext* context, void* threadState);
void JobListManager_ServingThread_RunJobLists(ServingThread* worker);
void JobListManager_ServingThread_DisplayLoadingScreen(ServingThread* worker);
void BSSystemFileStreamer_WaitInactive(DWORD timeout);

DWORD JobListManager_ServingThread_ThreadProc(ServingThread* worker)
{
    HANDLE threadEvent = CreateEventA(0, 0, 0, 0);
    BSSystemFileStreamer_SetThreadEventFlag(&threadEvent);
    BSGraphics_Renderer_SetContext(&BSGraphics_gRenderer, 0);

    worker->bRunning = true;
    while (!worker->bShutDown)
    {
        WaitForSingleObjectEx(worker->NewWork, infiniteWait, 0);
        ResetEvent(worker->WorkDone);
        switch (worker->eState)
        {
        case ServingThread::ProcessQueued:
            JobListManager_ServingThread_RunJobLists(worker);
            break;
        case ServingThread::FlushQueued:
            JobListManager_ServingThread_DisplayLoadingScreen(worker);
            break;
        }
        SetEvent(worker->WorkDone);
    }
    BSSystemFileStreamer_WaitInactive(infiniteWait);
    worker->bRunning = false;
    CloseHandle(threadEvent);
    return 0;
}
}   // namespace ns_JobListManager_ServingThread_ThreadProc

// @f4 0x140cc0850  game/misc/JobListManager.cpp:500
namespace ns_JobListManager_ManagerJL_WaitOnEvent {
void BSJobs_JobList_Wait(char*);
extern void* imp_WaitForSingleObjectEx;

// src: PDB 1.10.155 (name); a short helper written out from its behaviour.
void JobListManager_ManagerJL_WaitOnEvent(char* self, uint32_t arg1)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x8));
    uint32_t value2 = arg1 | 0xffffffff;
    reinterpret_cast<void (*)(char*, uint32_t, uint32_t)>(imp_WaitForSingleObjectEx)(value1, value2, 0);
    BSJobs_JobList_Wait(self);
}
}   // namespace ns_JobListManager_ManagerJL_WaitOnEvent

// @f4 0x140cc0890  VC/Memory:1442
namespace ns_std_unique_ptr_Delete_JobListManager {
namespace JobListManager
{
struct ManagerJL
{
    char pad0[0x8];
    char* JobsDone; // +0x8
};
}

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer_address;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence_address;            // its construction state, 2 once constructed

void BSJobs_JobList_dtor(char*);
extern void* imp_CloseHandle;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void std_unique_ptr_Delete_JobListManager(char* self)
{
    char* value1 = *reinterpret_cast<char**>(self);
    if (value1 != 0) {
        char* value2 = reinterpret_cast<JobListManager::ManagerJL*>(value1)->JobsDone;
        reinterpret_cast<void (*)(char*)>(imp_CloseHandle)(value2);
        BSJobs_JobList_dtor(value1);
        int value5 = MemoryManager_Instance_uiinitFence_address;
        if (value5 != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer_address, &MemoryManager_Instance_uiinitFence_address);
        }
        MemoryManager_Instance_cbuffer_address.Deallocate(value1, false);
    }
}
}   // namespace ns_std_unique_ptr_Delete_JobListManager

// @f4 0x140cc0970  VC/Memory:1432
namespace ns_std_unique_ptr_reset_JobListManager {
namespace JobListManager
{
struct ManagerJL
{
    char pad0[0x8];
    char* JobsDone; // +0x8
};
}

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer_address;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence_address;            // its construction state, 2 once constructed

void BSJobs_JobList_dtor(char*);
extern void* imp_CloseHandle;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void std_unique_ptr_reset_JobListManager(char* self, char* _Ptr)
{
    char* value1 = *reinterpret_cast<char**>(self);
    if (_Ptr != value1) {
        if (value1 != 0) {
            char* value2 = reinterpret_cast<JobListManager::ManagerJL*>(value1)->JobsDone;
            reinterpret_cast<void (*)(char*)>(imp_CloseHandle)(value2);
            BSJobs_JobList_dtor(value1);
            int value5 = MemoryManager_Instance_uiinitFence_address;
            if (value5 != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer_address, &MemoryManager_Instance_uiinitFence_address);
            }
            MemoryManager_Instance_cbuffer_address.Deallocate(value1, false);
        }
        *reinterpret_cast<char**>(self) = _Ptr;
    }
}
}   // namespace ns_std_unique_ptr_reset_JobListManager

// @f4 0x142a9b2d0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_JobListManager {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_JobListManager();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_JobListManager() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_JobListManager);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_JobListManager

// @f4 0x142a9b300  bsmain/bspointerhandlemanager.h:614
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_JobListManager {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_JobListManager()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_JobListManager

// @f4 0x142a9b310  bscore/bstsingleton.h:138
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_JobListManager {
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
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_JobListManager

// @f4 0x142a9b360  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_JobListManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_JobListManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_JobListManager);
}

// @f4 0x142a9b370  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_JobListManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_JobListManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_JobListManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_JobListManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_JobListManager

// @f4 0x142a9b380  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_JobListManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_JobListManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_JobListManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_JobListManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_JobListManager

// @f4 0x142a9b390  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk_JobListManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk_JobListManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk_JobListManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk_JobListManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk_JobListManager

// @f4 0x142a9b3a0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_JobListManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_JobListManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_JobListManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_JobListManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_JobListManager

// @f4 0x142a9b3b0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_JobListManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_JobListManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_JobListManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_JobListManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_JobListManager

// @f4 0x142a9b3c0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_JobListManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_JobListManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_JobListManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_JobListManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_JobListManager

// @f4 0x142a9b3d0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_JobListManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_JobListManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_JobListManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_JobListManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_JobListManager

// @f4 0x142a9b3e0  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_JobListManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_JobListManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_JobListManager);
}

// @f4 0x142a9b3f0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_JobListManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_JobListManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_JobListManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_JobListManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_JobListManager

// @f4 0x142a9b400  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSPrecomputedVisibility_JobListManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSPrecomputedVisibility_JobListManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSPrecomputedVisibility_JobListManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSPrecomputedVisibility_JobListManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSPrecomputedVisibility_JobListManager

// @f4 0x142a9b410  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_JobListManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_JobListManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_JobListManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_JobListManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_JobListManager

// @f4 0x142a9b420  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_JobListManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_JobListManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_JobListManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_JobListManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_JobListManager

// @f4 0x142a9b430  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_JobListManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_JobListManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_JobListManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_JobListManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_JobListManager

// @f4 0x142a9b440  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_JobListManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_JobListManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_JobListManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_JobListManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_JobListManager

// @f4 0x142a9b450  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_JobListManager {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_JobListManager();

void init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_JobListManager()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_JobListManager);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_JobListManager

// @f4 0x142a9b470  shared/ai/BGSProcedure.h:361
extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes_JobListManager();

void init_BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes_JobListManager()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes_JobListManager);
}

// @f4 0x142a9b490  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_JobListManager {
extern unsigned char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_JobListManager();

void init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_JobListManager()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_JobListManager);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_JobListManager

// @f4 0x142a9b4b0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName_JobListManager {
extern unsigned char BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName_JobListManager();

void init_BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName_JobListManager()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName_JobListManager);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName_JobListManager

// @f4 0x142a9b4d0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_JobListManager {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeProcedure[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_JobListManager();

void init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_JobListManager()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeProcedure);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_JobListManager);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_JobListManager

// @f4 0x142a9b4f0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_JobListManager {
extern unsigned char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_JobListManager();

void init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_JobListManager()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_JobListManager);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_JobListManager

// @f4 0x142a9b510  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_JobListManager {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_JobListManager();

void init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_JobListManager()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_JobListManager);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_JobListManager

// @f4 0x142a9b530  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_JobListManager {
extern unsigned char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_JobListManager();

void init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_JobListManager()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_JobListManager);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_JobListManager

// @f4 0x142a9b550  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_JobListManager {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_JobListManager();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_JobListManager()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_JobListManager);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_JobListManager

// @f4 0x142a9b570  shared/ai/BGSTypedItem.h:57
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_JobListManager();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_JobListManager()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_JobListManager);
}

// @f4 0x142a9b590  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_JobListManager {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_JobListManager();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_JobListManager()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_JobListManager);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_JobListManager

// @f4 0x142a9b5b0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_JobListManager {
extern unsigned char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_JobListManager();

void init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_JobListManager()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_JobListManager);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_JobListManager

// @f4 0x142a9b5d0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_JobListManager {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_JobListManager();

void init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_JobListManager()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_JobListManager);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_JobListManager

// @f4 0x142a9b5f0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_JobListManager {
extern float DEG_1_JobListManager;
extern float DEG_15_JobListManager;

void init_DEG_15_JobListManager()
{
	DEG_15_JobListManager = 15.0f * DEG_1_JobListManager;
}
}   // namespace ns_init_DEG_15_JobListManager

// @f4 0x142a9b610  bscore/bscoremath.h:44
namespace ns_init_DEG_1_JobListManager {
extern float DEG_TO_RAD_JobListManager;
extern float DEG_1_JobListManager;

void init_DEG_1_JobListManager()
{
    DEG_1_JobListManager = DEG_TO_RAD_JobListManager;
}
}   // namespace ns_init_DEG_1_JobListManager

// @f4 0x142a9b630  bsanimation/BSSubGraphDataTypes.h:71
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_JobListManager {
extern unsigned char EmptyIdentifierSC_JobListManager[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_JobListManager()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_JobListManager, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_JobListManager

// @f4 0x142a9b640  game/misc/JobListManager.cpp:510
namespace ns_init_JobListManager_bMultiThreadMovement {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting JobListManager_bMultiThreadMovement;   // INISetting "bMultiThreadMovement:General"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_JobListManager_bMultiThreadMovement();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bMultiThreadMovement:General": registers it with the INISettingCollection.
// src: STRING "bMultiThreadMovement:General" (the key of the setting at JobListManager_bMultiThreadMovement)
void InitINISetting_bMultiThreadMovement_General()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&JobListManager_bMultiThreadMovement);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_JobListManager_bMultiThreadMovement);
}
}   // namespace ns_init_JobListManager_bMultiThreadMovement

// @f4 0x142a9b6a0  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_JobListManager;
extern float fBS2HkScaleSC_JobListManager;

void init_bhkConvert_fBS2HkScaleSC_JobListManager()
{
    fBS2HkScaleSC_JobListManager = 1.0f / fHk2BSScaleSC_JobListManager;
}

// @f4 0x142a9b6c0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_JobListManager {
extern float DEG_15_JobListManager;
extern float fMaxAngleToConsiderForwardC_JobListManager;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_JobListManager()
{
    fMaxAngleToConsiderForwardC_JobListManager = DEG_15_JobListManager;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_JobListManager

// @f4 0x142a9b6e0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_JobListManager {
extern float DEG_1_JobListManager;
extern float fSmallAngleS_JobListManager;

void init_Movement_Constants_fSmallAngleS_JobListManager()
{
    fSmallAngleS_JobListManager = DEG_1_JobListManager;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_JobListManager

// @f4 0x142a9b700  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_JobListManager {
extern float DEG_1_JobListManager;
extern float fSmallAngleSpeedS_JobListManager;

void init_Movement_Constants_fSmallAngleSpeedS_JobListManager()
{
    fSmallAngleSpeedS_JobListManager = DEG_1_JobListManager;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_JobListManager

// @f4 0x142a9b720  game/misc/JobListManager.cpp:525
namespace ns_init_JobListManager_pJobListA {
extern unsigned char JobListManager_pJobListA[];
extern unsigned char JobListManager_pJobListA_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_JobListManager_pJobListA();

void init_JobListManager_pJobListA()
{
    BSTArrayHeapAllocator_ctor(JobListManager_pJobListA);
    BSTArrayBase_ctor(JobListManager_pJobListA_iSize);
    atexit_atonexit(atexit_JobListManager_pJobListA);
}
}   // namespace ns_init_JobListManager_pJobListA

// @f4 0x142a9b750  game/misc/JobListManager.cpp:523
namespace ns_init_JobListManager_pPlayerClothJobList {
void atexit_JobListManager_pPlayerClothJobList();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_JobListManager_pPlayerClothJobList()
{
    atexit_atonexit(atexit_JobListManager_pPlayerClothJobList);
}
}   // namespace ns_init_JobListManager_pPlayerClothJobList

// @f4 0x142a9b760  game/misc/JobListManager.cpp:522
namespace ns_init_JobListManager_pPostPhysicsUpdateJobList {
void atexit_JobListManager_pPostPhysicsUpdateJobList();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_JobListManager_pPostPhysicsUpdateJobList()
{
    atexit_atonexit(atexit_JobListManager_pPostPhysicsUpdateJobList);
}
}   // namespace ns_init_JobListManager_pPostPhysicsUpdateJobList

// @f4 0x142a9b770  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_JobListManager {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_JobListManager;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_JobListManager();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_JobListManager()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_JobListManager, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_JobListManager);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_JobListManager

// @f4 0x142a9b7a0  bsscript/bsscriptconstants.h:42
extern unsigned char sEmptyStateNameC_JobListManager[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_JobListManager();

void init_BSScript_Constants_sEmptyStateNameC_JobListManager()
{
    BSFixedString_ctor_char(sEmptyStateNameC_JobListManager, "");
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_JobListManager);
}

// @f4 0x142a9b7d0  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_JobListManager {
class BSFixedString;

extern BSFixedString sSelfVarNameC_JobListManager;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_JobListManager();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_JobListManager()
{
    BSFixedString_ctor_char(&sSelfVarNameC_JobListManager, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_JobListManager);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_JobListManager

// @f4 0x142a9b800  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_JobListManager {
class BSFixedString;

extern BSFixedString sStateVarNameC_JobListManager;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_JobListManager();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_JobListManager()
{
    BSFixedString_ctor_char(&sStateVarNameC_JobListManager, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_JobListManager);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_JobListManager

// @f4 0x142a9b830  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_JobListManager {
extern unsigned char sUngroupedPropertyGroupNameC_JobListManager[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_JobListManager();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_JobListManager()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_JobListManager, "");
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_JobListManager);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_JobListManager

// @f4 0x142a9b860  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_JobListManager {
extern float fBS2HkScaleSC_JobListManager;
extern float vBS2HkScaleSC_JobListManager;
extern float vBS2HkScaleSC_m128_f32_1_JobListManager;
extern float vBS2HkScaleSC_m128_f32_2_JobListManager;

void init_bhkConvert_vBS2HkScaleSC_JobListManager()
{
	vBS2HkScaleSC_JobListManager = fBS2HkScaleSC_JobListManager;
	vBS2HkScaleSC_m128_f32_1_JobListManager = fBS2HkScaleSC_JobListManager;
	vBS2HkScaleSC_m128_f32_2_JobListManager = fBS2HkScaleSC_JobListManager;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_JobListManager

// @f4 0x142a9b890  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_JobListManager {
struct Point {
    float x, y, z;
};

extern Point vHk2BSScaleSC_JobListManager;
// 69.99125
extern const float fHk2BSScaleSC_JobListManager;

// Static initializer: set every component of the global point at vHk2BSScaleSC_JobListManager to fHk2BSScaleSC_JobListManager (69.99125).
void init_bhkConvert_vHk2BSScaleSC_JobListManager()
{
    const float value = fHk2BSScaleSC_JobListManager;
    vHk2BSScaleSC_JobListManager.x = value;
    vHk2BSScaleSC_JobListManager.y = value;
    vHk2BSScaleSC_JobListManager.z = value;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_JobListManager

// @f4 0x142bd7630
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_JobListManager {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_JobListManager()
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_JobListManager

// @f4 0x142bd7690
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_JobListManager {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::Entr...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_JobListManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_JobListManager

// @f4 0x142bd76a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_JobListManager {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSDistantObjectBlock *,BSResource::EntryDBTrait...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_JobListManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_JobListManager

// @f4 0x142bd76b0
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSDistantTreeBlock *,BSResource::EntryDBTraits<...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_JobListManager()
{
}

// @f4 0x142bd76c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk_JobListManager {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainChunk *,BSResource::EntryDBTraits<BGSB...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk_JobListManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk_JobListManager

// @f4 0x142bd76d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_JobListManager {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTr...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_JobListManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_JobListManager

// @f4 0x142bd76e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_JobListManager {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BS...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_JobListManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_JobListManager

// @f4 0x142bd76f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_JobListManager {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMater...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_JobListManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_JobListManager

// @f4 0x142bd7700
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_JobListManager {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::Data *,BSResource::En...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_JobListManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_Data_JobListManager

// @f4 0x142bd7710
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_JobListManager {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSync...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_JobListManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_JobListManager

// @f4 0x142bd7720
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_JobListManager {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::St...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_JobListManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSCombinedCellGeometryDB_ModelDB_JobListManager

// @f4 0x142bd7730
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVis...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSPrecomputedVisibility_JobListManager()
{
}

// @f4 0x142bd7740
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_JobListManager {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSm...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_JobListManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_JobListManager

// @f4 0x142bd7750
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_JobListManager {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSma...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_JobListManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_JobListManager

// @f4 0x142bd7760
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_JobListManager {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSMo...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_JobListManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_JobListManager

// @f4 0x142bd7770
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_JobListManager {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<B...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_JobListManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_JobListManager

// @f4 0x142bd7780
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_JobListManager {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName'

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_JobListManager() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_JobListManager

// @f4 0x142bd7790
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes_JobListManager {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureRangeParamTypes>::ProcedureTypeName'

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes_JobListManager() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes_JobListManager

// @f4 0x142bd77a0
namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_JobListManager {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName'

extern char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_JobListManager() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_JobListManager

// @f4 0x142bd77b0
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureRangeExecState,IProcedureTreeExecState>::TypeName'

extern char BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName_JobListManager() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName); }

// @f4 0x142bd77c0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_JobListManager {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName'

extern char BGSTypedItem_TypeName_BGSProcedureTreeProcedure;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_JobListManager() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeProcedure); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_JobListManager

// @f4 0x142bd77d0
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_JobListManager {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName'

extern char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_JobListManager() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_JobListManager

// @f4 0x142bd77e0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_JobListManager {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName'

extern char BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_JobListManager() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_JobListManager

// @f4 0x142bd77f0
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_JobListManager {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName'

extern char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_JobListManager() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_JobListManager

// @f4 0x142bd7800
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_JobListManager {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName'

extern char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_JobListManager() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_JobListManager

// @f4 0x142bd7810
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_JobListManager {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName'

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_JobListManager() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_JobListManager

// @f4 0x142bd7820
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_JobListManager {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName'

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_JobListManager() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_JobListManager

// @f4 0x142bd7830
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName'

extern char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_JobListManager() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName); }

// @f4 0x142bd7840
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_JobListManager {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName'

extern char BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_JobListManager() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_JobListManager

// @f4 0x142bd7850
namespace ns_atexit_JobListManager_bMultiThreadMovement {
// atexit_JobListManager_bMultiThreadMovement: exit-time destruction of a static INI setting. Removes the setting from the INI
// setting collection, then runs the Setting base teardown.

template <class T> class SettingT;

class SettingCollection
{
public:
    virtual void Unk_00();
    virtual void Add();
    virtual void Remove(void* a_setting);
};

extern SettingCollection* SettingT_INISettingCollection_pCollection;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* a_setting);

template <class T>
class SettingT
{
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->Remove(this);
        Setting_dtor(this);
    }

    unsigned char pad08[0x10];
};

extern SettingT<INISettingCollection> JobListManager_bMultiThreadMovement;

void atexit_JobListManager_bMultiThreadMovement()
{
    JobListManager_bMultiThreadMovement.~SettingT();
}
}   // namespace ns_atexit_JobListManager_bMultiThreadMovement

// @f4 0x142bd7890
namespace ns_atexit_JobListManager_pJobListA {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray JobListManager_pJobListA;
void BSTArray_JobListManager_ManagerJL_BSTArrayHeapAllocator_DestructItems(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_JobListManager_pJobListA()
{
    if (JobListManager_pJobListA.heap.data) {
        BSTArray_JobListManager_ManagerJL_BSTArrayHeapAllocator_DestructItems(&JobListManager_pJobListA, 0, JobListManager_pJobListA.base.size);
        JobListManager_pJobListA.heap.Deallocate();
        JobListManager_pJobListA.base.size = 0;
    }
    BSTArrayBase_dtor(&JobListManager_pJobListA.base);
    BSTArrayHeapAllocator_dtor(&JobListManager_pJobListA.heap);
}
}   // namespace ns_atexit_JobListManager_pJobListA

// @f4 0x142bd78f0
namespace ns_atexit_JobListManager_pPlayerClothJobList {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);

extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// Stand-in for the singleton's class; its destructor is BSJobs_JobList_dtor.
class Worker_BSJobs_JobList_dtor
{
public:
    ~Worker_BSJobs_JobList_dtor() throw();

    static void operator delete(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
    }

    void* pad00;
    void* handle;       // 0x08
};

extern Worker_BSJobs_JobList_dtor* JobListManager_pPlayerClothJobList;

// Closes the singleton's handle and destroys it.
void atexit_JobListManager_pPlayerClothJobList()
{
    Worker_BSJobs_JobList_dtor* worker = JobListManager_pPlayerClothJobList;
    if (worker)
    {
        CloseHandle(worker->handle);
        delete worker;
    }
}
}   // namespace ns_atexit_JobListManager_pPlayerClothJobList

// @f4 0x142bd7950
namespace ns_atexit_JobListManager_pPostPhysicsUpdateJobList {
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" int32_t MemoryManager_Instance_uiinitFence;

// The session singleton; its second member is the OS handle.  Original: dynamic atexit destructor for 'JobListManager::pPostPhysicsUpdateJobList'. src: reasoned name
struct Session {
    uint8_t m_pad00[8];
    void* m_handle;  // +0x08
};

extern "C" Session* JobListManager_pPostPhysicsUpdateJobList;

// Releases the session's sub-objects.  src: reasoned name
extern "C" void BSJobs_JobList_dtor(void* object);
// Runs the memory manager's one-time initialisation.  src: reasoned name
extern "C" void MemoryManager_UpdateInitState(void* memoryManager, int32_t* state);

extern "C" __declspec(dllimport) int32_t __stdcall CloseHandle(void* handle);

// Closes the session handle and frees the session singleton.  src: reasoned name
void DestroySession()
{
    Session* session = JobListManager_pPostPhysicsUpdateJobList;
    if (session != NULL) {
        CloseHandle(session->m_handle);
        BSJobs_JobList_dtor(session);

        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Instance_cbuffer.Deallocate(session, false);
    }
}
}   // namespace ns_atexit_JobListManager_pPostPhysicsUpdateJobList

// @f4 0x142bd79b0
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_JobListManager {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSScript::Constants::sBaseObjectNameC'

extern char sBaseObjectNameC_JobListManager;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_JobListManager() { BSFixedString_dtor(&sBaseObjectNameC_JobListManager); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_JobListManager

// @f4 0x142bd79c0
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_JobListManager {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSScript::Constants::sEmptyStateNameC'

extern char sEmptyStateNameC_JobListManager;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_JobListManager() { BSFixedString_dtor(&sEmptyStateNameC_JobListManager); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_JobListManager

// @f4 0x142bd79d0
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_JobListManager {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSScript::Constants::sSelfVarNameC'

extern char sSelfVarNameC_JobListManager;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_JobListManager() { BSFixedString_dtor(&sSelfVarNameC_JobListManager); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_JobListManager

// @f4 0x142bd79e0
namespace ns_atexit_BSScript_Constants_sStateVarNameC_JobListManager {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSScript::Constants::sStateVarNameC'

extern char sStateVarNameC_JobListManager;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_JobListManager() { BSFixedString_dtor(&sStateVarNameC_JobListManager); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_JobListManager

// @f4 0x142bd79f0
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_JobListManager {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSScript::Constants::sUngroupedPropertyGroupNameC'

extern char sUngroupedPropertyGroupNameC_JobListManager;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_JobListManager() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_JobListManager); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_JobListManager
