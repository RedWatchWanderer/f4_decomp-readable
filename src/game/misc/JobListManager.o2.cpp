// Functions of game/misc/JobListManager in the original source (src: PDB 1.10.155).
#define _VARIADIC_MAX 10
#include "f4_common.h"
#include "NiPoint3.h"
#include <stdint.h>
#include "BSFixedString.h"

// @f4 0x140cbe130
namespace ns_JobListManager_FinishClothStep {
extern "C" void* pPlayer_2;
extern "C" void* TESObjectCELL_GetbhkWorld(void* self);
extern "C" void bhkWorld_FinishClothStep(void* self);
extern "C" void BSClothJobs_Clear();

extern "C" void JobListManager_FinishClothStep()
{
    void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(pPlayer_2) + 0xB8);
    if (p != nullptr) {
        void* r = TESObjectCELL_GetbhkWorld(p);
        if (r != nullptr) {
            bhkWorld_FinishClothStep(r);
        }
    }
    BSClothJobs_Clear();
}
}   // namespace ns_JobListManager_FinishClothStep

// @f4 0x140cbe170
namespace ns_JobListManager_UpdateProcessListsGlobalEffects {
extern "C" {
    extern void* BSTSingletonSDMBase_pinstanceS_15;
    extern float appTimer_fDelta;
}

extern "C" void ProcessLists_UpdateGlobalEffects(void* rcx, float xmm1);

void JobListManager_UpdateProcessListsGlobalEffects() {
    void* rcx = BSTSingletonSDMBase_pinstanceS_15;
    float xmm1 = appTimer_fDelta;

    ProcessLists_UpdateGlobalEffects(rcx, xmm1);
}
}   // namespace ns_JobListManager_UpdateProcessListsGlobalEffects

// @f4 0x140cbe190
namespace ns_JobListManager_UpdateProcessListsMagicEffects {
extern "C" {
    extern void* BSTSingletonSDMBase_pinstanceS_15;
    extern float appTimer_fDelta;
}

extern "C" void ProcessLists_UpdateMagicEffects(void* rcx, float xmm1);

void JobListManager_UpdateProcessListsMagicEffects() {
    void* rcx = BSTSingletonSDMBase_pinstanceS_15;
    float xmm1 = appTimer_fDelta;

    ProcessLists_UpdateMagicEffects(rcx, xmm1);
}
}   // namespace ns_JobListManager_UpdateProcessListsMagicEffects

// @f4 0x140cbe1b0
#pragma push_macro("_VARIADIC_MAX")
namespace ns_JobListManager_UpdatePartialBGSTerrainManager {
#define _VARIADIC_MAX 10

// src: PC_PDB_2019 0x140cbe1b0
//
// The job that refreshes the terrain around the camera while the world is being streamed:
// it hides the terrain when the camera cell does not resolve, skips the refresh in the
// first-person favored cases, and otherwise updates the terrain manager with the camera
// position.

class BGSTerrainManager;

class TESWorldSpace
{
public:
	BGSTerrainManager* GetTerrainManager(bool abArg);

	char pad_0000[0x88];
	unsigned char uiFlags88;   // 0x88
};

class TESObjectCELL
{
public:
	char pad_0000[8];
};

class TES
{
public:
	TESWorldSpace* GetWorldSpace() const;
	TESObjectCELL* GetCurrentCell();

	char pad_0000[0x58];
	void* m_pField58;   // 0x58
};

class PlayerCamera
{
public:
	char pad_0000[8];
};

class BGSTerrainManager
{
public:
	enum UPDATE_TYPE
	{
		UPDATE_TYPE_NONE = 0,
		UPDATE_TYPE_PARTIAL = 1
	};

	void Update(const NiPoint3& arPos, const UPDATE_TYPE& arType, bool abArg);
	static void Hide();
};

extern TES* tes_2;
extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_6;

void* ResolveEffectiveObjectReference(void* apObject);

bool PlayerCamera_QCameraEquals(PlayerCamera* apCamera, unsigned int auiCamera);
bool PlayerCamera_GetCameraPosition(PlayerCamera* apCamera, NiPoint3& arPos, bool abArg);

class JobListManager
{
public:
	static void UpdatePartialBGSTerrainManager(void* __formal);
};

void JobListManager::UpdatePartialBGSTerrainManager(void* __formal)
{
	bool bSkip = false;
	if (!tes_2->m_pField58)
	{
		TESWorldSpace* pWorldSpace = tes_2->GetWorldSpace();
		if (pWorldSpace && (pWorldSpace->uiFlags88 & 0x40) != 0)
			bSkip = true;
	}

	TESObjectCELL* pCell = tes_2->GetCurrentCell();
	TESWorldSpace* pWorld = static_cast<TESWorldSpace*>(ResolveEffectiveObjectReference(pCell));
	if (pWorld)
	{
		if (PlayerCamera_QCameraEquals(BSTSingletonSDMBase_pinstanceS_6, 3) || bSkip)
			return;

		BGSTerrainManager* pManager = pWorld->GetTerrainManager(false);
		NiPoint3 cameraPos;
		PlayerCamera_GetCameraPosition(BSTSingletonSDMBase_pinstanceS_6, cameraPos, true);
		BGSTerrainManager::UPDATE_TYPE eType = BGSTerrainManager::UPDATE_TYPE_PARTIAL;
		pManager->Update(cameraPos, eType, false);
	}
	else
	{
		BGSTerrainManager::Hide();
	}
}
}   // namespace ns_JobListManager_UpdatePartialBGSTerrainManager
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x140cbe290
namespace ns_JobListManager_AudioUpdate {
extern void* appMain_2;
void Main_OnIdle_UpdateAudio(void*);

void JobListManager_AudioUpdate()
{
    Main_OnIdle_UpdateAudio(appMain_2);
}
}   // namespace ns_JobListManager_AudioUpdate

// @f4 0x140cbe2b0
namespace ns_JobListManager_QueuedDetection {
void ActorKnowledge_UpdateQueuedDetectionListeners();

void JobListManager_QueuedDetection(void)
{
    ActorKnowledge_UpdateQueuedDetectionListeners();
    return;
}
}   // namespace ns_JobListManager_QueuedDetection

// @f4 0x140cbe510
namespace ns_JobListManager_FillCellAttachJobList {
extern "C" {
    extern uint32_t JobListManager_CellAttachJobListIndex;
    extern void* JobListManager_pJobListA;
    extern void TESObjectCELL_DispatchQueuedChildAttachesToJobs(void* rcx);
}

void JobListManager_FillCellAttachJobList() {
    uint32_t index = JobListManager_CellAttachJobListIndex;
    void** base_ptr = (void**)JobListManager_pJobListA;
    void* rcx = base_ptr[index];

    TESObjectCELL_DispatchQueuedChildAttachesToJobs(rcx);
}
}   // namespace ns_JobListManager_FillCellAttachJobList

// @f4 0x140cbe530
namespace ns_JobListManager_ResetDynamicJobLists {
uint64_t BSJobs_JobList_Wait(uint64_t);

extern uint32_t JobListManager_ActorProcessJobListIndex;
extern uint64_t JobListManager_pJobListA;
extern uint32_t JobListManager_ActorRagdollVelocityUpdateListIndex;
extern uint32_t JobListManager_CellAttachJobListIndex;
extern uint32_t JobListManager_DynamicJobListIndex;

void JobListManager_ResetDynamicJobLists()
{
    const uint32_t value1 = JobListManager_ActorProcessJobListIndex;
    const uint64_t value2 = JobListManager_pJobListA;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + (static_cast<uint64_t>(value1) * 8));
    BSJobs_JobList_Wait(value3);
    const uint32_t value5 = JobListManager_ActorRagdollVelocityUpdateListIndex;
    const uint64_t value6 = JobListManager_pJobListA;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value6 + (static_cast<uint64_t>(value5) * 8));
    BSJobs_JobList_Wait(value7);
    const uint32_t value9 = JobListManager_CellAttachJobListIndex;
    const uint64_t value10 = JobListManager_pJobListA;
    const uint64_t value11 = *reinterpret_cast<const uint64_t*>(value10 + (static_cast<uint64_t>(value9) * 8));
    BSJobs_JobList_Wait(value11);
    const uint32_t value13 = JobListManager_DynamicJobListIndex;
    const uint64_t value14 = JobListManager_pJobListA;
    const uint64_t value15 = *reinterpret_cast<const uint64_t*>(value14 + (static_cast<uint64_t>(value13) * 8));
    BSJobs_JobList_Wait(value15);
    return;
}
}   // namespace ns_JobListManager_ResetDynamicJobLists

// @f4 0x140cbe5a0
namespace ns_JobListManager_AllRenderEndJob {
void Main_StartOfFrameUpdate(char*);
void JobListManager_ActorAndCellUpdates(uint32_t);
void BSThreadStagesManager_WaitOnThreadStage(uint32_t, uint32_t);
extern char* appMain_2;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void JobListManager_AllRenderEndJob()
{
    char* value1 = appMain_2;
    Main_StartOfFrameUpdate(value1);
    JobListManager_ActorAndCellUpdates(0);
    uint32_t value4 = 6 - 5;
    BSThreadStagesManager_WaitOnThreadStage(value4, 6);
}
}   // namespace ns_JobListManager_AllRenderEndJob

// @f4 0x140cbe5d0
namespace ns_JobListManager_FillDynamicJobList {
// addr: 0x140cbe5d0
// src: reasoned from the 2019 symbol name JobListManager::FillDynamicJobList
extern "C" unsigned int JobListManager_DynamicJobListIndex;
extern "C" void** JobListManager_pJobListA;
extern "C" float Main_fFrameAnimTime;
struct RunAnimationsParams {
    float fTime;
    float fZero;
    void* pUnk;
    void* pJobList;
};
extern "C" void BSJobs_JobList_InsertSyncPoint(void* jobList, int syncType);
extern "C" void QueueDeferredCells_RunAnimationsParams(const RunAnimationsParams& params);
extern "C" void CELLJobs_BuildParticleUpdateJobList(void* jobList);
extern "C" void JobListManager_BuildClothJobs(void* jobList);
// JobListManager::FillDynamicJobList
void JobListManager_FillDynamicJobList(void*) {
    void* job = JobListManager_pJobListA[JobListManager_DynamicJobListIndex];
    BSJobs_JobList_InsertSyncPoint(job, 1);
    {
        RunAnimationsParams params;
        params.pUnk = 0;
        params.fZero = 0.0f;
        params.fTime = Main_fFrameAnimTime;
        params.pJobList = job;
        QueueDeferredCells_RunAnimationsParams(params);
    }
    BSJobs_JobList_InsertSyncPoint(job, 2);
    CELLJobs_BuildParticleUpdateJobList(job);
    JobListManager_BuildClothJobs(job);
}
}   // namespace ns_JobListManager_FillDynamicJobList

// @f4 0x140cbe650
namespace ns_JobListManager_SerializePipboyChanges {
struct JobListManager_SerializePipboyChanges_Object;
extern JobListManager_SerializePipboyChanges_Object* BSTSingletonSDMBase_pinstanceS_122; // a global singleton
void PipboyCompanionService_SendDataUpdate(JobListManager_SerializePipboyChanges_Object* object);

// Reasoned: calls PipboyCompanionService_SendDataUpdate on the singleton when it exists.
void JobListManager_SerializePipboyChanges()
{
    if (BSTSingletonSDMBase_pinstanceS_122)
        PipboyCompanionService_SendDataUpdate(BSTSingletonSDMBase_pinstanceS_122);
}
}   // namespace ns_JobListManager_SerializePipboyChanges

// @f4 0x140cbe670
namespace ns_lambda_edb63c29_operator_call {
// <lambda_edb63c29c91c7529cb0f6df6ea9a212b>::operator()  // src: PC_PDB_2019 0x140cbe670
// Counts the entries of a job table (a sig-sync job needs one extra slot, a
// signal job one, a sync job a sync point), creates the job list with its
// wake-up event, then fills it from the table up to the JobListEnd marker.

typedef void* HANDLE;

extern "C" __declspec(dllimport) HANDLE __stdcall CreateEventA(void* lpEventAttributes, int bManualReset,
                                                               int bInitialState, const char* lpName);

typedef void (*JOBFUNC)(void*);

extern const char JobListManager_JOBFUNC_JobListEnd[];    // "JobListEnd"  // src: PDB 1.10.155
extern unsigned char MemoryManager_Instance_cbuffer[]; // MemoryManager instance buffer  // src: PDB 1.10.155
extern unsigned int MemoryManager_Instance_uiinitFence;    // MemoryManager init fence  // src: PDB 1.10.155

// Table markers: SigSync, Signal, Sync.  // src: PDB 1.10.155
extern "C" void JobListManager_JOBFUNC_SigSync(void*);
extern "C" void JobListManager_JOBFUNC_Signal(void*);
extern "C" void JobListManager_JOBFUNC_Sync(void*);

class BSEventFlag;

// One table row: the job function and its name.  // src: PDB 1.10.155
struct JobEntry
{
    JOBFUNC job;      // +0
    const char* name; // +8
};

// BSJobs::JobList, the members this builder touches.  // src: PDB 1.10.155
struct JobList
{
    void* vftable;    // +0
    HANDLE wakeEvent; // +8
    const JobEntry* end; // +0x10
};

enum SyncType
{
    SYNC_SIGNAL = 1,
    SYNC_SYNCHRONIZE = 2
};

extern "C" void MemoryManager_UpdateInitState(char* buffer, unsigned int* fence); // MemoryManager::UpdateInitState
extern "C" void* MemoryManager_Allocate(void* buffer, unsigned long long size, unsigned int alignment,
                               bool aligned);                            // MemoryManager::Allocate
extern "C" void BSFixedString_ctor_char(BSFixedString* name, const char* text);    // BSFixedString::BSFixedString
extern "C" void BSFixedString_dtor(BSFixedString* name);                      // BSFixedString::~BSFixedString
extern "C" void BSJobs_JobList_ctor(JobList* list, const BSFixedString* name,
                              unsigned char numThreads, unsigned int numThreads2, unsigned int maxJobs,
                              unsigned int maxSyncs, bool syncEvents, BSEventFlag* wakeEvent,
                              bool flag);                                  // BSJobs::JobList::JobList
extern "C" void BSJobs_JobList_AddJob(JobList* list, JOBFUNC job, JOBFUNC next,
                              const char* name);                           // BSJobs::JobList::AddJob
extern "C" void BSJobs_JobList_InsertSyncPoint(JobList* list, SyncType syncType);         // BSJobs::JobList::InsertSyncPoint

void* lambda_edb63c29_operator_call(void* apJobA, const JobEntry* apName, const char* aPriority, unsigned char aNumThreads,
                    unsigned int aNumThreadsa)
{
    unsigned int maxJobs = 1;
    unsigned int maxSyncs = 1;
    const JobEntry* entry = apName;
    JOBFUNC job = entry->job;

    while (job != nullptr)
    {
        if (job == JobListManager_JOBFUNC_SigSync)
        {
            ++maxJobs;
            ++maxSyncs;
        }
        else if (job == JobListManager_JOBFUNC_Signal)
        {
            ++maxJobs;
        }
        else if (job == JobListManager_JOBFUNC_Sync)
        {
            ++maxSyncs;
        }
        else if (entry->name == JobListManager_JOBFUNC_JobListEnd)
        {
            break;
        }
        ++entry;
        ++maxJobs;
        job = entry->job;
    }

    BSFixedString name;
    BSFixedString_ctor_char(&name, aPriority);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState((char*)MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* const memory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x18, 0, false);
    JobList* list = (JobList*)memory;
    if (memory != nullptr)
    {
        void** wakeEvent = (void**)&list->wakeEvent;
        BSJobs_JobList_ctor(list, &name, aNumThreads, aNumThreadsa, maxJobs, maxSyncs, true,
                      (BSEventFlag*)wakeEvent, false);
        *wakeEvent = CreateEventA(nullptr, false, false, nullptr);
        list->end = nullptr;
    }
    else
    {
        list = nullptr;
    }

    for (entry = apName; entry->job != nullptr; ++entry)
    {
        if (entry->job == JobListManager_JOBFUNC_SigSync)
        {
            BSJobs_JobList_InsertSyncPoint(list, SYNC_SIGNAL);
            BSJobs_JobList_InsertSyncPoint(list, SYNC_SYNCHRONIZE);
        }
        else if (entry->job == JobListManager_JOBFUNC_Signal)
        {
            BSJobs_JobList_InsertSyncPoint(list, SYNC_SIGNAL);
        }
        else if (entry->job == JobListManager_JOBFUNC_Sync)
        {
            BSJobs_JobList_InsertSyncPoint(list, SYNC_SYNCHRONIZE);
        }
        else if (entry->name == JobListManager_JOBFUNC_JobListEnd)
        {
            list->end = entry;
            break;
        }
        else
        {
            BSJobs_JobList_AddJob(list, entry->job, nullptr, entry->name);
        }
    }

    BSFixedString_dtor(&name);
    return list;
}
}   // namespace ns_lambda_edb63c29_operator_call

// @f4 0x140cbe850
namespace ns_lambda_edb63c29_helper_func_cdecl {
extern "C" void lambda_edb63c29_operator_call(uint32_t aMode, void* aFirst, void* aSecond, uint8_t aFlag, uint32_t aValue);

// Forwards the call with the mode set to zero.  src: reasoned name
void InvokeWithDefaultMode(void* aFirst, void* aSecond, uint8_t aFlag, uint32_t aValue)
{
    lambda_edb63c29_operator_call(0, aFirst, aSecond, aFlag, aValue);
}
}   // namespace ns_lambda_edb63c29_helper_func_cdecl

// @f4 0x140cbe8a0
namespace ns_lambda_a348a1d2_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_a348a1d2_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(BSTSingletonSDMBase_pinstanceS + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_a348a1d2_operator_call

// @f4 0x140cbe920
namespace ns_lambda_f0049097_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* apList, void* apObject, unsigned int auiValue);

bool lambda_f0049097_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(BSTSingletonSDMBase_pinstanceS_2 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_f0049097_operator_call

// @f4 0x140cbe9a0
namespace ns_lambda_cdb1f2f4_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_cdb1f2f4_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_cdb1f2f4_operator_call

// @f4 0x140cbea20
namespace ns_lambda_ad93d846_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_23;
void BSResource_Streamer_RescheduleEntry_TES_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_ad93d846_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_TES_2(BSTSingletonSDMBase_pinstanceS_23 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_ad93d846_operator_call

// @f4 0x140cbeaa0
namespace ns_lambda_e8fbcecc_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_16;
void BSResource_Streamer_RescheduleEntry_TES(void* apList, void* apObject, unsigned int auiValue);

bool lambda_e8fbcecc_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_TES(BSTSingletonSDMBase_pinstanceS_16 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_e8fbcecc_operator_call

// @f4 0x140cbeb20
namespace ns_lambda_1d1cdcb2_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_28;
void BSResource_Streamer_RescheduleEntry_ModelLoader(void* apList, void* apObject, unsigned int auiValue);

bool lambda_1d1cdcb2_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_ModelLoader(BSTSingletonSDMBase_pinstanceS_28 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_1d1cdcb2_operator_call

// @f4 0x140cbeba0
namespace ns_lambda_9a0bb38a_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_27;
void BSResource_Streamer_RescheduleEntry_ModelLoader_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_9a0bb38a_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_ModelLoader_2(BSTSingletonSDMBase_pinstanceS_27 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_9a0bb38a_operator_call

// @f4 0x140cbec30
namespace ns_lambda_3cee8ed9_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_3cee8ed9_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_lambda_3cee8ed9_operator_call

// @f4 0x140cbec80
namespace ns_lambda_3cee8ed9_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_3cee8ed9_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_3cee8ed9_helper_func_cdecl

// @f4 0x140cbed00
namespace ns_lambda_9e74b186_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_9e74b186_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_9e74b186_operator_call

// @f4 0x140cbed20
namespace ns_lambda_9e74b186_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool lambda_9e74b186_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, apArg);
	return true;
}
}   // namespace ns_lambda_9e74b186_helper_func_cdecl

// @f4 0x140cbed50
namespace ns_lambda_e1059a6a_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_e1059a6a_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_e1059a6a_operator_call

// @f4 0x140cbeda0
namespace ns_lambda_e1059a6a_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_e1059a6a_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_e1059a6a_helper_func_cdecl

// @f4 0x140cbee00
namespace ns_lambda_ad7a689b_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_23;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool lambda_ad7a689b_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_23, handle);
    return true;
}
}   // namespace ns_lambda_ad7a689b_operator_call

// @f4 0x140cbee20
namespace ns_lambda_ad7a689b_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_23;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool lambda_ad7a689b_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_23, apArg);
	return true;
}
}   // namespace ns_lambda_ad7a689b_helper_func_cdecl

// @f4 0x140cbee50
namespace ns_lambda_a231e284_operator_call {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_16;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool lambda_a231e284_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_16, handle);
    return true;
}
}   // namespace ns_lambda_a231e284_operator_call

// @f4 0x140cbee70
namespace ns_lambda_a231e284_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_16;
void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* apManager, void* apArg);

bool lambda_a231e284_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_16, apArg);
	return true;
}
}   // namespace ns_lambda_a231e284_helper_func_cdecl

// @f4 0x140cbef80
namespace ns_lambda_442e2362_operator_call {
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
bool lambda_442e2362_operator_call(void* context, Entry** item)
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
}   // namespace ns_lambda_442e2362_operator_call

// @f4 0x140cbefd0
namespace ns_lambda_442e2362_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_28;

void BSResource_EntryDBBase_ForceLoadEntry_ModelLoader_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_442e2362_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_442e2362_helper_func_cdecl
