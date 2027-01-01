// Functions of game/ai/combat/CombatBehaviorFlee in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include <intrin.h>
#include "NiObject.h"
#include <stdint.h>
#include "BSTArray.h"
#include "NiPoint3.h"
#include <new>
#include <float.h>
#include <emmintrin.h>
#include "Setting.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <string.h>
#include <cstdint>
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/BehaviorThread.h"
#include "shared/ChildLink.h"
#include "shared/CombatBehaviorExpression.h"
#include "shared/CombatBehaviorStackFrame.h"
#include "shared/CombatBlackboardMemberBase.h"
#include "shared/CombatObjectBase.h"
#include "shared/CombatPathDestinationNone.h"
#include "shared/CombatPathRefCounted.h"
#include "shared/CombatPathRefObject.h"
#include "shared/CombatPathSmartPointer.h"
#include "shared/CombatPathingGoalPolicyFlee.h"
#include "shared/CombatPathingRequestBuilder.h"
#include "shared/CombatPathingSearchPolicyStandard.h"
#include "shared/CombatStaticBlackboardMemberBase.h"
#include "shared/ConstructedObject.h"
#include "shared/DispatchObject.h"
#include "shared/EntryManager.h"
#include "shared/Factory.h"
#include "shared/FactoryManager.h"
#include "shared/FactoryRegistry.h"
#include "shared/FixedString.h"
#include "shared/HandleOwner.h"
#include "shared/IPathBuilderFactoryBase.h"
#include "shared/LocationPoint.h"
#include "shared/ManagedObject.h"
#include "shared/MatchContext.h"
#include "shared/ObjectRegistration.h"
#include "shared/Params.h"
#include "shared/PathSource.h"
#include "shared/PointerList.h"
#include "shared/RefCounted.h"
#include "BSPointerHandle.h"
#include "Actor.h"
#include "shared/CombatBehaviorContextBase.h"
#include "shared/CombatBehaviorStaticBlackboardBase.h"
#include "shared/CombatStaticBlackboard.h"
#include "shared/CombatBehaviorFunc1.h"
#include "shared/CombatPathRequestGeneric.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "AITimeStamp.h"
#include "shared/CombatCoveredPath.h"
#include "shared/CombatSharedPathT.h"
#include "NiRefObject.h"
#include "shared/BSTDerivedCreator.h"
#include "shared/CombatPathT.h"
#include "shared/BSPathingRequest.h"
#include "shared/CombatInventory.h"
#include "fields/CombatBehaviorThread.h"
#include "types/CombatBehaviorTreeNode.h"
#include "types/CombatBehaviorContextFlee.h"
#include "types/CombatBehaviorContextHide.h"
#include "shared/CombatPathController.h"
#include "types/CombatBehaviorTreeCreateContextNodeBase.h"
#include "types/CombatState.h"
#include "BSFixedString.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/CombatGroup.h"
#include "types/CombatController.h"
#include "enums/BSCRC32.h"
#include "enums/BSContainer.h"
#include "types/CombatPath.h"
#include "shared/CombatBehaviorStack.h"
#include "layout/BSPointerHandle_Actor.h"
#include "layout/BSResource_RHandleType_Entry_BSAnimationDBData.h"
#include "layout/BSResource_RHandleType_Entry_CpuBuffer.h"
#include "layout/BSResource_RHandleType_Entry_NiNode.h"
#include "layout/BSTSmartPointer_CombatPathingRequest.h"
#include "layout/CombatBehaviorStack.h"
#include "layout/CombatBehaviorThread.h"
#include "layout/CombatPathingGoalPolicyFindCover.h"
#include "layout/CombatPathingSearchPolicyStandard.h"
#include "layout/HandleListHead_HandleList.h"
#include "layout/NiPointer_CombatCoverSearch.h"
#include "NiPointer.h"

// @f4 0x14113a520  bsmain/BSModelDB.h:365
namespace ns_CombatBehaviorFlee_lambda_3763db3e_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* CombatBehaviorFlee_lambda_3763db3e_ctor(PairB220* self, void* _ArHandle, void* _Pres)
{
    self->first = _ArHandle;
    self->second = _Pres;
    return self;
}
}   // namespace ns_CombatBehaviorFlee_lambda_3763db3e_ctor

// @f4 0x14113a540  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool CombatBehaviorFlee_lambda_3763db3e_operator_call(layout::HandleListHead_HandleList* item);
};

bool HolderStub::CombatBehaviorFlee_lambda_3763db3e_operator_call(layout::HandleListHead_HandleList* item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (item->hHandle.pEntry == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = reinterpret_cast<void**>(item);

    return *this->slot == 0;
}

// @f4 0x14113a580  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorFlee_lambda_3917b636_ctor {
struct lambda_3917b636 { int aeNewPriority; };   // the members used here

// Copies the tracked counter into this cell and returns the cell.
unsigned int* CombatBehaviorFlee_lambda_3917b636_ctor(lambda_3917b636* self, const unsigned int* _AeNewPriority)
{
    self->aeNewPriority = *_AeNewPriority;
    return reinterpret_cast<unsigned int*>(self);
}
}   // namespace ns_CombatBehaviorFlee_lambda_3917b636_ctor

// @f4 0x14113a590  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorFlee_lambda_3917b636_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool CombatBehaviorFlee_lambda_3917b636_operator_call(HandleOwner* owner, layout::BSResource_RHandleType_Entry_NiNode* aHandle)
{
    void* entry = aHandle->pEntry;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_NiNode((char*)BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_CombatBehaviorFlee_lambda_3917b636_operator_call

// @f4 0x14113a5e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorFlee_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorFlee_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_CombatBehaviorFlee_lambda_4b841932_operator_call

// @f4 0x14113a630  game/ai/combat/CombatBehaviorFlee.cpp:119
namespace ns_CombatBehaviorContextFlee_Enter {
extern __declspec(thread) uint32_t CombatBehaviorController_pCurrentThread;
extern void CombatController_ForceUpdateCombatArea(uint64_t);
extern void CombatInventory_ForceEquipmentUpdate(uint64_t);

void CombatBehaviorContextFlee_Enter(void)
{
  int64_t value1;

  value1 = *(int64_t *)
           (*(int64_t *)
             (*(int64_t *)
               &CombatBehaviorController_pCurrentThread + 0x158) + 0x68);
  *(uint8_t *)(*(int64_t *)(value1 + 0x48) + 0x6d) = 1;
  CombatController_ForceUpdateCombatArea((uint64_t)(value1));
  CombatInventory_ForceEquipmentUpdate((uint64_t)(*(uint64_t *)(value1 + 0x50)));
  return;
}
}   // namespace ns_CombatBehaviorContextFlee_Enter

// @f4 0x14113ab30  game/ai/combat/CombatBehaviorFlee.cpp:189
namespace ns_CombatBehaviorFleeBase_Update {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// The per-thread combat context.  src: reasoned name
struct CombatContext;
extern __declspec(thread) CombatContext* CombatBehaviorController_pCurrentThread;
struct CombatBehaviorAccessors
{
    static CombatContext* GetThread() { return CombatBehaviorController_pCurrentThread; }
};

void CombatBehaviorThread_SetFailed(CombatContext* context, bool flag);
void CombatBehaviorThread_Ascend(CombatContext* context);

// A combat state machine; state 6 ends it, 1..4 are running.  src: PDB 1.10.155 (name)
class CombatPath {
public:
    virtual void Unknown00();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void Update();

    char unknown008[0xc];
    int32_t eState;

    bool IsDone() const { return eState == ::CombatPath::FAILED; }
    bool IsRunning() const { return eState >= 1 && eState <= 4; }
};

// src: PDB 1.10.155 (name)
struct CombatBehaviorFleeBase {
    CombatPath* spPath;

    void CombatBehaviorFleeBase_Update();
};

// Updates the task, then refreshes the thread's combat context unless it is still running.
// CombatBehaviorFleeBase::Update in the 2019 PC symbols; placeholder name kept (member without a this parameter in the source)
void CombatBehaviorFleeBase::CombatBehaviorFleeBase_Update()
{
    spPath->Update();
    if (spPath->IsDone()) {
        CombatContext* context = CombatBehaviorAccessors::GetThread();
        CombatBehaviorThread_SetFailed(context, true);
        CombatBehaviorThread_Ascend(context);
    } else if (!spPath->IsRunning()) {
        CombatBehaviorThread_Ascend(CombatBehaviorAccessors::GetThread());
    }
}
}   // namespace ns_CombatBehaviorFleeBase_Update

// @f4 0x14113abc0  game/ai/combat/CombatBehaviorFlee.cpp:201
namespace ns_CombatBehaviorFleeBase_SaveGame {
class BGSSaveFormBuffer;
class CombatBehaviorFleeBase;
extern "C" void CombatObjectT_Save_CombatObject(void* self, void* value);

extern "C" void CombatBehaviorFleeBase_SaveGame(void* self, void* apSaveGameBuffer)
{
    void* first = *reinterpret_cast<void**>(self);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, first);
    void* second = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 8);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, second);
}
}   // namespace ns_CombatBehaviorFleeBase_SaveGame

// @f4 0x14113ac00  game/ai/combat/CombatBehaviorFlee.cpp:211
namespace ns_CombatBehaviorFleeBase_LoadGame {
class BGSLoadFormBuffer;
// Points both slots of the holder at the object the callee resolves from the source, keeping each
// slot's reference count in step with the pointer it holds.

struct NiRefObject {
    virtual void slot0();
    virtual void DeleteThis();
    unsigned int m_uiRefCount;                 // 0x8
};

struct CombatBehaviorFleeBase {
    NiRefObject* spPath;               // 0x0
    NiRefObject* spAimController;              // 0x8
    void LoadGame(BGSLoadFormBuffer* source);
};

NiRefObject* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(void* source);

void CombatBehaviorFleeBase::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    NiRefObject* object = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    NiRefObject* previous = spPath;
    if (previous != object) {
        if (object != nullptr) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->m_uiRefCount));
        }
        spPath = object;
        if (previous != nullptr) {
            unsigned int newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&previous->m_uiRefCount));
            if (newRefCount == 0) {
                previous->DeleteThis();
            }
        }
    }
    object = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    previous = spAimController;
    if (previous != object) {
        if (object != nullptr) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->m_uiRefCount));
        }
        spAimController = object;
        if (previous != nullptr) {
            unsigned int newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&previous->m_uiRefCount));
            if (newRefCount == 0) {
                previous->DeleteThis();
            }
        }
    }
}
}   // namespace ns_CombatBehaviorFleeBase_LoadGame

// @f4 0x14113bf40  game/ai/combat/CombatBehaviorFlee.cpp:461
namespace ns_CombatBehaviorFleeToCover_SaveGame {
struct CombatBehaviorFleeToCover;

struct CombatBehaviorFleeToCover
{
	unsigned __int64 spPath;
	unsigned __int64 spAimController;
	unsigned __int64 spCoverLocation;
	unsigned __int64 spCoverSearch;
	unsigned __int64 spCoverSearchResult;
    void SaveGame(unsigned __int64 auiArg1);
};

void CombatObjectT_Save_CombatObject(unsigned __int64, unsigned __int64);

void CombatBehaviorFleeToCover::SaveGame(unsigned __int64 apSaveGameBuffer)
{
	CombatObjectT_Save_CombatObject(apSaveGameBuffer, spPath);
	CombatObjectT_Save_CombatObject(apSaveGameBuffer, spAimController);
	CombatObjectT_Save_CombatObject(apSaveGameBuffer, spCoverLocation);
	CombatObjectT_Save_CombatObject(apSaveGameBuffer, spCoverSearch);
	CombatObjectT_Save_CombatObject(apSaveGameBuffer, spCoverSearchResult);
}
}   // namespace ns_CombatBehaviorFleeToCover_SaveGame

// @f4 0x14113bfa0  game/ai/combat/CombatBehaviorFlee.cpp:472
namespace ns_CombatBehaviorFleeToCover_LoadGame {
class BGSLoadFormBuffer;
extern "C" void CombatBehaviorFleeBase_LoadGame(void* self);
extern "C" void* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(void* self);

class CombatCoverLocation;
class CombatCoverSearch;
class CombatCoverSearchResult;
struct CombatBehaviorFleeToCover {
    uint8_t unk00[0x10];
    void* spCoverLocation;
    void* spCoverSearch;
    void* spCoverSearchResult;
};

static inline void AssignRef(void** slot, void* ptr)
{
    void* old = *slot;
    if (old != ptr) {
        if (ptr != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted*>(ptr)->refCount);
        }
        *slot = ptr;
        if (old != nullptr) {
            reinterpret_cast<NiRefObject*>(old)->DecRefCount();
        }
    }
}

extern "C" void CombatBehaviorFleeToCover_LoadGame(CombatBehaviorFleeToCover* self, BGSLoadFormBuffer* apLoadGameBuffer)
{
    CombatBehaviorFleeBase_LoadGame(self);
    void* p1 = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    AssignRef(&self->spCoverLocation, p1);
    void* p2 = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    AssignRef(&self->spCoverSearch, p2);
    void* p3 = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    AssignRef(&self->spCoverSearchResult, p3);
}
}   // namespace ns_CombatBehaviorFleeToCover_LoadGame

// @f4 0x14113c3f0  game/ai/combat/CombatBehaviorFlee.cpp:560
namespace ns_CombatBehaviorFlee_SaveGame {
extern "C" void CombatObjectT_Save_CombatObject(void* self, void* value);
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t size);

class CombatPath;
class CombatAimController;
struct CombatBehaviorFlee {
    CombatPath* spPath;
    CombatAimController* spAimController;
    float fAvoidNodeCost;
};

struct BGSSaveFormBuffer {
    uint64_t unk00;
    void* Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

extern "C" void CombatBehaviorFlee_SaveGame(const CombatBehaviorFlee* self, BGSSaveFormBuffer* apSaveGameBuffer)
{
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, self->spPath);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, self->spAimController);
    float value = self->fAvoidNodeCost;
    uint32_t newSize = apSaveGameBuffer->iBufferPosition + 4;
    if (newSize > apSaveGameBuffer->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, newSize);
    }
    *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(apSaveGameBuffer->Buffer) + apSaveGameBuffer->iBufferPosition) = value;
    apSaveGameBuffer->iBufferPosition = newSize;
}
}   // namespace ns_CombatBehaviorFlee_SaveGame

// @f4 0x14113c460  game/ai/combat/CombatBehaviorFlee.cpp:569
namespace ns_CombatBehaviorFlee_LoadGame {
class BGSLoadFormBuffer;
class CombatBehaviorFlee;
extern "C" void CombatBehaviorFleeBase_LoadGame(void* self);
extern "C" void BGSLoadGameBuffer_LoadDataEndian(void* dst, void* src, uint32_t size, uint32_t count);

extern "C" void CombatBehaviorFlee_LoadGame(CombatBehaviorFlee* self, BGSLoadFormBuffer* apLoadGameBuffer)
{
    CombatBehaviorFleeBase_LoadGame(self);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, reinterpret_cast<uint8_t*>(self) + 0x10, 4, 4);
}
}   // namespace ns_CombatBehaviorFlee_LoadGame

// @f4 0x14113cb90  game/ai/combat/CombatBehaviorFlee.cpp:729
namespace ns_CombatBehaviorHide_SaveGame {
class BGSSaveFormBuffer;
void AITimer_SaveGame(NiObject* object, void* arg);

void CombatBehaviorHide_SaveGame(NiObject* object, BGSSaveFormBuffer* apSaveGameBuffer)
{
    AITimer_SaveGame(object, apSaveGameBuffer);
    AITimer_SaveGame(reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object) + 8), apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorHide_SaveGame

// @f4 0x14113cbd0  game/ai/combat/CombatBehaviorFlee.cpp:739
namespace ns_CombatBehaviorHide_LoadGame {
class BGSLoadFormBuffer;
void AITimer_LoadGame(NiObject* object, void* arg);

void CombatBehaviorHide_LoadGame(NiObject* object, BGSLoadFormBuffer* apLoadGameBuffer)
{
    AITimer_LoadGame(object, apLoadGameBuffer);
    AITimer_LoadGame(reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object) + 8), apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorHide_LoadGame

// @f4 0x14113cc10  game/ai/combat/CombatBehaviorFlee.cpp:594
namespace ns_CombatBehaviorContextHide_Enter {
float CombatState_GetUnreachableTargetDistance(uint64_t, uint32_t);

extern __declspec(thread) uint64_t CombatBehaviorController_pCurrentThread;

void CombatBehaviorContextHide_Enter(CombatBehaviorContextHide* self)
{
    const uint64_t value331 = CombatBehaviorController_pCurrentThread;
    const uint64_t value371 = *reinterpret_cast<const uint64_t*>(value331 + 0x158);
    const uint64_t value441 = *reinterpret_cast<const uint64_t*>(value371 + 0x68);
    const uint64_t value481 = *reinterpret_cast<const uint64_t*>(value441 + 0x48);
    const float callResult541 = CombatState_GetUnreachableTargetDistance(value481, 0);
    self->fUnreachableTargetDistance = callResult541;
}
}   // namespace ns_CombatBehaviorContextHide_Enter

// @f4 0x14113cf50  game/ai/combat/CombatBehaviorFlee.cpp:631
namespace ns_CombatBehaviorContextHide_SaveGame {
extern "C" void CombatStaticBlackboard_SaveGame_CombatBehaviorContextFlee(void* self, void* arg);
extern "C" void BGSWorldLocation_SaveGame(void* self, void* arg);
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);


struct BGSSaveFormBuffer {
    uint8_t unk00[8];
    void* Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

extern "C" void CombatBehaviorContextHide_SaveGame(CombatBehaviorContextHide* self, BGSSaveFormBuffer* apSaveGameBuffer)
{
    CombatStaticBlackboard_SaveGame_CombatBehaviorContextFlee(self, apSaveGameBuffer);
    BGSWorldLocation_SaveGame(self, apSaveGameBuffer);
    float val = self->fUnreachableTargetDistance;
    uint32_t newSize = apSaveGameBuffer->iBufferPosition + 4;
    if (newSize > apSaveGameBuffer->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, newSize);
    }
    uint32_t idx = apSaveGameBuffer->iBufferPosition;
    *reinterpret_cast<float*>(static_cast<uint8_t*>(apSaveGameBuffer->Buffer) + idx) = val;
    apSaveGameBuffer->iBufferPosition = newSize;
}
}   // namespace ns_CombatBehaviorContextHide_SaveGame

// @f4 0x14113cfc0  game/ai/combat/CombatBehaviorFlee.cpp:641
namespace ns_CombatBehaviorContextHide_LoadGame {
extern "C" void CombatStaticBlackboard_LoadGame_CombatBehaviorContextFlee(void* self);
extern "C" void BGSWorldLocation_LoadGame(void* self, void* src);
extern "C" void BGSLoadGameBuffer_LoadDataEndian(void* self, void* dst, uint32_t count, uint32_t itemSize);


extern "C" void CombatBehaviorContextHide_LoadGame(CombatBehaviorContextHide* self, BGSLoadFormBuffer* apLoadGameBuffer)
{
    CombatStaticBlackboard_LoadGame_CombatBehaviorContextFlee(self);
    typedef uint8_t (*Fn)(void*);
    uint8_t result = apLoadGameBuffer->GetVersion();
    if (result >= 8) {
        BGSWorldLocation_LoadGame(self, apLoadGameBuffer);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &self->fUnreachableTargetDistance, 4, 4);
    }
}
}   // namespace ns_CombatBehaviorContextHide_LoadGame

// @f4 0x14113d060  game/ai/combat/CombatPathingRequest.h:70
namespace ns_CombatBehaviorFlee_lambda_2e7533f2_operator_call {
struct Node
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node* a_node, Node* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef
{
    Node* node;
};

uint32_t CombatBehaviorFlee_lambda_2e7533f2_operator_call(NodeRef* a_this, Node* arShape)
{
    if ((arShape->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[arShape->type][a_this->node->type](arShape, a_this->node) != (bool)(arShape->flags & 1))
    {
        return BSContainer::Continue;
    }
    return BSContainer::Stop;
}
}   // namespace ns_CombatBehaviorFlee_lambda_2e7533f2_operator_call

// @f4 0x14113d0d0  game/ai/combat/CombatPathingRequest.h:71
namespace ns_CombatBehaviorFlee_lambda_0a22a504_operator_call {
struct Node
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node* a_node, Node* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef
{
    Node* node;
};

uint32_t CombatBehaviorFlee_lambda_0a22a504_operator_call(NodeRef* a_this, Node* arShape)
{
    if ((arShape->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[arShape->type][a_this->node->type](arShape, a_this->node) != (bool)(arShape->flags & 1))
    {
        return BSContainer::Continue;
    }
    return BSContainer::Stop;
}
}   // namespace ns_CombatBehaviorFlee_lambda_0a22a504_operator_call

// @f4 0x14113d140  game/ai/combat/CombatPathingRequest.h:72
namespace ns_CombatBehaviorFlee_lambda_fd3956f0_operator_call {
struct Node {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*PredFn)(Node*, Node*);
extern PredFn** CombatMathUtilities_pCheckIntersectionFunctionArray;

// src: reasoned name (evaluate node predicate via 2D dispatch table)
int CombatBehaviorFlee_lambda_fd3956f0_operator_call(Node** a, Node* arShape) {
    if ((arShape->flags & 0x80) != 0) {
        Node* n = *a;
        if (CombatMathUtilities_pCheckIntersectionFunctionArray[arShape->type][n->type](arShape, n) != ((arShape->flags & 1) != 0)) {
            return false;
        }
    }
    return true;
}
}   // namespace ns_CombatBehaviorFlee_lambda_fd3956f0_operator_call

// @f4 0x14113d1d0  game/ai/combat/CombatBehaviorFlee.cpp:79
namespace ns_CombatBehaviorTreeFlee_Initialize {
struct CombatBehaviorTreeFlee;
struct TreeNode {
    const void* dispatch;
    FixedString name;
    TreeNode* parent;
    TreeNode** children;
    uint32_t count, capacity;
};
struct CombatBehaviorTree {
struct TreeBuilder : BSTArrayHeapAllocator, BSTArrayBase {
    void Release();
};
};
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);
void BSTArrayBase_dtor(BSTArrayBase*);
inline void CombatBehaviorTree::TreeBuilder::Release() {
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
void* MemoryManager_Allocate(MemoryManager*, size_t, uint32_t, bool);
void CombatBehaviorTreeNode_ctor(TreeNode*);
CombatBehaviorTree::TreeBuilder* CombatBehaviorTree_AddNode(CombatBehaviorTree::TreeBuilder*, const char*, TreeNode*);
CombatBehaviorTree::TreeBuilder* CombatBehaviorTree_TreeBuilder_operator_comma(CombatBehaviorTree::TreeBuilder*, CombatBehaviorTree::TreeBuilder*);
CombatBehaviorTree::TreeBuilder* CombatBehaviorTree_TreeBuilder_operator_index(CombatBehaviorTree::TreeBuilder*, CombatBehaviorTree::TreeBuilder*);
TreeNode* CombatBehaviorTree_TreeBuilder_GetNode(CombatBehaviorTree::TreeBuilder*);
void CombatBehaviorTreeNode_AddChild(TreeNode*, TreeNode*);
void CombatBehaviorTree_CreateTree(CombatBehaviorTreeFlee*, TreeNode*);
FixedString* BSFixedString_ctor_char(FixedString*, const char*);
void BSFixedString_operator_assign_2(FixedString*, const FixedString*);
void BSFixedString_dtor(FixedString*);
int FormatTextBuffer(char*, size_t, const char*, ...);

template<class T>
inline T* AllocateNode() {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return static_cast<T*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(T), 0, false));
}


extern const char CombatBehaviorTreeNodeEvaluateFunction_vftable_CombatState;
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorHide_vftable;
extern const char CombatBehaviorTreeNodeObject_vftable_CombatBehaviorFallbackSelector_NextChildSelector;
extern const char CombatBehaviorTreeNodeObject2_CombatBehaviorFaceAngle_float_bool_vftable;
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorTrackTarget_vftable;
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorParallel_vftable;
extern const char CombatBehaviorTreeNodeEvaluateFunction_vftable_CombatBehaviorUnaryExpression_CombatState;
extern const char CombatBehaviorTreeNodeObject1_CombatBehaviorFlee_float_vftable;
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorFlee_vftable;
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorFleeToCover_vftable;
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorFleeThroughDoor_vftable;
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorFleeToAlly_vftable;
extern const char CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorContextFlee;
extern const char CombatBehaviorTreeNodeEvaluateFunction_vftable_CombatBehaviorContextFlee;
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorSequence_vftable;
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorRepeat_vftable;
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorPanic_vftable;
extern const char CombatBehaviorTreeConditionalNode_vftable_SettingT;
extern const char CombatBehaviorTreeCreateContextNode_CombatBehaviorContextFlee_vftable;

struct CombatContext;
struct GameSetting;
typedef bool (*TestBehavior)(CombatContext*);
struct EvaluationNode : TreeNode { TestBehavior evaluate; };
struct ConditionNode : EvaluationNode { bool inverted; };
struct DurationNode : TreeNode { float duration; };
struct FaceNode : TreeNode { float angle; bool relative; };
struct SettingExpression { float (*evaluate)(GameSetting*); GameSetting* setting; };
struct ChanceExpression { bool (*test)(float); SettingExpression chance; };
struct RandomNode : TreeNode { ChanceExpression expression; bool inverted; };
bool CombatState_BoostConfidence(CombatContext*);
bool CombatBehaviorContextFlee_CheckShouldFlee(CombatContext*);
bool CombatBehaviorContextFlee_StartFlee(CombatContext*);
extern float DEG_180_CombatBehaviorFlee;
bool RandomBoolChance(float);
float GetGameSettingValue_float(GameSetting*);
extern GameSetting fCombatFleePanicChance;

void CombatBehaviorTreeFlee_Initialize(CombatBehaviorTreeFlee* tree) {
    EvaluationNode* boost;
    if (EvaluationNode* storage=AllocateNode<EvaluationNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeEvaluateFunction_vftable_CombatState;
        storage->evaluate=CombatState_BoostConfidence;
        boost=storage;
    } else {
        boost=0;
    }
    TreeNode* hide;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeObject_CombatBehaviorHide_vftable;
        hide=storage;
    } else {
        hide=0;
    }
    TreeNode* hideSelector;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeObject_vftable_CombatBehaviorFallbackSelector_NextChildSelector;
        hideSelector=storage;
    } else {
        hideSelector=0;
    }
    FaceNode* turn;
    if (FaceNode* storage=AllocateNode<FaceNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeObject2_CombatBehaviorFaceAngle_float_bool_vftable;
        storage->angle=DEG_180_CombatBehaviorFlee;
        storage->relative=true;
        turn=storage;
    } else {
        turn=0;
    }
    TreeNode* track;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeObject_CombatBehaviorTrackTarget_vftable;
        track=storage;
    } else {
        track=0;
    }
    TreeNode* parallel;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeObject_CombatBehaviorParallel_vftable;
        parallel=storage;
    } else {
        parallel=0;
    }
    EvaluationNode* boostAfterHide;
    if (EvaluationNode* storage=AllocateNode<EvaluationNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeEvaluateFunction_vftable_CombatBehaviorUnaryExpression_CombatState;
        storage->evaluate=CombatState_BoostConfidence;
        boostAfterHide=storage;
    } else {
        boostAfterHide=0;
    }
    DurationNode* unrestricted;
    if (DurationNode* storage=AllocateNode<DurationNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeObject1_CombatBehaviorFlee_float_vftable;
        storage->duration=1.f;
        unrestricted=storage;
    } else {
        unrestricted=0;
    }
    TreeNode* flee;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeObject_CombatBehaviorFlee_vftable;
        flee=storage;
    } else {
        flee=0;
    }
    TreeNode* cover;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeObject_CombatBehaviorFleeToCover_vftable;
        cover=storage;
    } else {
        cover=0;
    }
    TreeNode* door;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeObject_CombatBehaviorFleeThroughDoor_vftable;
        door=storage;
    } else {
        door=0;
    }
    TreeNode* ally;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeObject_CombatBehaviorFleeToAlly_vftable;
        ally=storage;
    } else {
        ally=0;
    }
    TreeNode* fleeSelector;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeObject_vftable_CombatBehaviorFallbackSelector_NextChildSelector;
        fleeSelector=storage;
    } else {
        fleeSelector=0;
    }
    ConditionNode* checkFlee;
    if (ConditionNode* storage=AllocateNode<ConditionNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorContextFlee;
        storage->evaluate=CombatBehaviorContextFlee_CheckShouldFlee;
        storage->inverted=false;
        checkFlee=storage;
    } else {
        checkFlee=0;
    }
    char checkFleeLabel[260];
    FormatTextBuffer(checkFleeLabel,sizeof(checkFleeLabel),"ConditionalNode - %s","Flee Selector");
    FixedString checkFleeName;
    BSFixedString_operator_assign_2(&checkFlee->name,BSFixedString_ctor_char(&checkFleeName,checkFleeLabel));
    BSFixedString_dtor(&checkFleeName);
    CombatBehaviorTreeNode_AddChild(checkFlee,fleeSelector);
    CombatBehaviorTree::TreeBuilder fleeSelectorBranch;
    CombatBehaviorTree_AddNode(&fleeSelectorBranch,"Flee Selector",fleeSelector);
    EvaluationNode* start;
    if (EvaluationNode* storage=AllocateNode<EvaluationNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeEvaluateFunction_vftable_CombatBehaviorContextFlee;
        storage->evaluate=CombatBehaviorContextFlee_StartFlee;
        start=storage;
    } else {
        start=0;
    }
    TreeNode* sequence;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeObject_CombatBehaviorSequence_vftable;
        sequence=storage;
    } else {
        sequence=0;
    }
    TreeNode* repeat;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeObject_CombatBehaviorRepeat_vftable;
        repeat=storage;
    } else {
        repeat=0;
    }
    TreeNode* panic;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeObject_CombatBehaviorPanic_vftable;
        panic=storage;
    } else {
        panic=0;
    }
    SettingExpression setting={GetGameSettingValue_float,&fCombatFleePanicChance};
    ChanceExpression predicate={RandomBoolChance,setting};
    RandomNode* randomPanic;
    if (RandomNode* storage=AllocateNode<RandomNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeConditionalNode_vftable_SettingT;
        storage->expression=predicate;
        storage->inverted=false;
        randomPanic=storage;
    } else {
        randomPanic=0;
    }
    char randomPanicLabel[260];
    FormatTextBuffer(randomPanicLabel,sizeof(randomPanicLabel),"RandomNode - %s","Panic");
    FixedString randomPanicName;
    BSFixedString_operator_assign_2(&randomPanic->name,BSFixedString_ctor_char(&randomPanicName,randomPanicLabel));
    BSFixedString_dtor(&randomPanicName);
    CombatBehaviorTreeNode_AddChild(randomPanic,panic);
    CombatBehaviorTree::TreeBuilder panicBranch;
    CombatBehaviorTree_AddNode(&panicBranch,"Panic",panic);
    TreeNode* panicSequence;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeObject_CombatBehaviorSequence_vftable;
        panicSequence=storage;
    } else {
        panicSequence=0;
    }
    TreeNode* context;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeCreateContextNode_CombatBehaviorContextFlee_vftable;
        context=storage;
    } else {
        context=0;
    }
    CombatBehaviorTree::TreeBuilder boostBranch;
    CombatBehaviorTree::TreeBuilder* boostBranchLink=CombatBehaviorTree_AddNode(&boostBranch,"Boost Confidence",boost);
    CombatBehaviorTree::TreeBuilder hideBranch;
    CombatBehaviorTree::TreeBuilder* hideBranchLink=CombatBehaviorTree_AddNode(&hideBranch,"Hide",hide);
    CombatBehaviorTree::TreeBuilder* hideChildren=CombatBehaviorTree_TreeBuilder_operator_comma(hideBranchLink,boostBranchLink);
    CombatBehaviorTree::TreeBuilder hideSelectorBranch;
    CombatBehaviorTree::TreeBuilder* hideSelectorBranchLink=CombatBehaviorTree_AddNode(&hideSelectorBranch,"Hide Selector",hideSelector);
    CombatBehaviorTree::TreeBuilder* hideSelectorChildren=CombatBehaviorTree_TreeBuilder_operator_index(hideSelectorBranchLink,hideChildren);
    CombatBehaviorTree::TreeBuilder turnBranch;
    CombatBehaviorTree::TreeBuilder* turnBranchLink=CombatBehaviorTree_AddNode(&turnBranch,"Turn Around",turn);
    CombatBehaviorTree::TreeBuilder trackBranch;
    CombatBehaviorTree::TreeBuilder* trackBranchLink=CombatBehaviorTree_AddNode(&trackBranch,"Track Target",track);
    CombatBehaviorTree::TreeBuilder* trackChildren=CombatBehaviorTree_TreeBuilder_operator_comma(trackBranchLink,turnBranchLink);
    trackChildren=CombatBehaviorTree_TreeBuilder_operator_comma(trackChildren,hideSelectorChildren);
    CombatBehaviorTree::TreeBuilder parallelBranch;
    CombatBehaviorTree::TreeBuilder* parallelBranchLink=CombatBehaviorTree_AddNode(&parallelBranch,"Hide Parallel",parallel);
    CombatBehaviorTree::TreeBuilder* parallelChildren=CombatBehaviorTree_TreeBuilder_operator_index(parallelBranchLink,trackChildren);
    CombatBehaviorTree::TreeBuilder boostAfterHideBranch;
    CombatBehaviorTree::TreeBuilder* boostAfterHideBranchLink=CombatBehaviorTree_AddNode(&boostAfterHideBranch,"Boost Confidence",boostAfterHide);
    CombatBehaviorTree::TreeBuilder unrestrictedBranch;
    CombatBehaviorTree::TreeBuilder* unrestrictedBranchLink=CombatBehaviorTree_AddNode(&unrestrictedBranch,"Unrestricted Flee",unrestricted);
    CombatBehaviorTree::TreeBuilder fleeBranch;
    CombatBehaviorTree::TreeBuilder* fleeBranchLink=CombatBehaviorTree_AddNode(&fleeBranch,"Flee",flee);
    CombatBehaviorTree::TreeBuilder coverBranch;
    CombatBehaviorTree::TreeBuilder* coverBranchLink=CombatBehaviorTree_AddNode(&coverBranch,"Flee To Cover",cover);
    CombatBehaviorTree::TreeBuilder doorBranch;
    CombatBehaviorTree::TreeBuilder* doorBranchLink=CombatBehaviorTree_AddNode(&doorBranch,"Flee Through Door",door);
    CombatBehaviorTree::TreeBuilder allyBranch;
    CombatBehaviorTree::TreeBuilder* allyBranchLink=CombatBehaviorTree_AddNode(&allyBranch,"Flee To Ally",ally);
    CombatBehaviorTree::TreeBuilder* allyChildren=CombatBehaviorTree_TreeBuilder_operator_comma(allyBranchLink,doorBranchLink);
    allyChildren=CombatBehaviorTree_TreeBuilder_operator_comma(CombatBehaviorTree_TreeBuilder_operator_comma(allyChildren,coverBranchLink),fleeBranchLink);
    allyChildren=CombatBehaviorTree_TreeBuilder_operator_comma(allyChildren,unrestrictedBranchLink);
    allyChildren=CombatBehaviorTree_TreeBuilder_operator_comma(allyChildren,boostAfterHideBranchLink);
    CombatBehaviorTree::TreeBuilder* fleeSelectorChildren=CombatBehaviorTree_TreeBuilder_operator_index(&fleeSelectorBranch,allyChildren);
    CombatBehaviorTree::TreeBuilder startBranch;
    CombatBehaviorTree::TreeBuilder* startBranchLink=CombatBehaviorTree_AddNode(&startBranch,"Start Flee",start);
    CombatBehaviorTree::TreeBuilder* startChildren=CombatBehaviorTree_TreeBuilder_operator_comma(startBranchLink,fleeSelectorChildren);
    startChildren=CombatBehaviorTree_TreeBuilder_operator_comma(startChildren,parallelChildren);
    CombatBehaviorTree::TreeBuilder sequenceBranch;
    CombatBehaviorTree::TreeBuilder* sequenceBranchLink=CombatBehaviorTree_AddNode(&sequenceBranch,"Flee Sequence",sequence);
    CombatBehaviorTree::TreeBuilder* sequenceChildren=CombatBehaviorTree_TreeBuilder_operator_index(sequenceBranchLink,startChildren);
    CombatBehaviorTree::TreeBuilder repeatBranch;
    CombatBehaviorTree::TreeBuilder* repeatBranchLink=CombatBehaviorTree_AddNode(&repeatBranch,"Flee Repeat",repeat);
    CombatBehaviorTree::TreeBuilder* repeatChildren=CombatBehaviorTree_TreeBuilder_operator_index(repeatBranchLink,sequenceChildren);
    CombatBehaviorTree::TreeBuilder* panicChildren=CombatBehaviorTree_TreeBuilder_operator_comma(&panicBranch,repeatChildren);
    CombatBehaviorTree::TreeBuilder panicSequenceBranch;
    CombatBehaviorTree::TreeBuilder* panicSequenceBranchLink=CombatBehaviorTree_AddNode(&panicSequenceBranch,"Panic Sequence",panicSequence);
    CombatBehaviorTree::TreeBuilder* panicSequenceChildren=CombatBehaviorTree_TreeBuilder_operator_index(panicSequenceBranchLink,panicChildren);
    CombatBehaviorTree::TreeBuilder contextBranch;
    CombatBehaviorTree::TreeBuilder* contextBranchLink=CombatBehaviorTree_AddNode(&contextBranch,"Flee Context",context);
    CombatBehaviorTree::TreeBuilder* contextChildren=CombatBehaviorTree_TreeBuilder_operator_index(contextBranchLink,panicSequenceChildren);
    CombatBehaviorTree_CreateTree(tree,CombatBehaviorTree_TreeBuilder_GetNode(contextChildren));
    contextBranch.Release();
    panicSequenceBranch.Release();
    panicBranch.Release();
    repeatBranch.Release();
    sequenceBranch.Release();
    startBranch.Release();
    fleeSelectorBranch.Release();
    allyBranch.Release();
    doorBranch.Release();
    coverBranch.Release();
    fleeBranch.Release();
    unrestrictedBranch.Release();
    boostAfterHideBranch.Release();
    parallelBranch.Release();
    trackBranch.Release();
    turnBranch.Release();
    hideSelectorBranch.Release();
    hideBranch.Release();
    boostBranch.Release();
}
}   // namespace ns_CombatBehaviorTreeFlee_Initialize

// @f4 0x14113e370  game/ai/combat/CombatBehaviorFlee.cpp:512
namespace ns_CombatPathingGoalPolicyFlee_IsGoal {
template <int A, int B>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) throw() : iBits(other.iBits) {}
    uint32_t iBits;
};


typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

struct BSNavmeshTriangle
{
    char pad00[0x14];
    uint8_t ucTraversalFlags;            // 0x14
    char pad15[3];
};

class BSNavmesh
{
public:
    char pad00[0x28];
    BSNavmeshTriangle* Triangles_pBuffer;  // 0x28
};

class BSFastNavmeshTriLocation
{
public:
    BSNavmesh* pNavmesh;        // 0x00
    uint16_t usTriangle;        // 0x08
    char pad0a[6];
    NiPoint3 kLocation;         // 0x10
    float fPad1c;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
public:
    float fDistance;            // 0x20
    unsigned short usUserData;  // 0x24
    unsigned char ucGoalIndex;  // 0x26
    char Flags;                 // 0x27
};

class CombatPathingRequest
{
public:
    float GetSpeed() const;

    char pad000[0xc0];
    float ActorAttributes_fRadius;        // 0xc0
    char pad0c4[0xdc - 0xc4];
    uint8_t ActorAttributes_ucTraversalFlags;            // 0xdc
    char pad0dd[0x140 - 0xdd];
    ActorHandle hActor;         // 0x140
};

class CombatNavmeshSearch
{
public:
    char pad000[0x170];
    CombatPathingRequest* spRequest; // 0x170
};

class CombatThreatMap
{
public:
    bool CheckLocationForThreats(ActorHandle ahActor, const NiPoint3& arLocation, float afRadius, float afTime) const;
};

extern CombatThreatMap* BSTSingletonSDMBase_pinstanceS_CombatThreatMap;  // CombatThreatMap* pinstanceS

class CombatPathingGoalPolicyRetreat
{
public:
    bool IsGoal(const CombatNavmeshSearchNode& arNode);

    CombatNavmeshSearch* pSearch;     // 0x00
    char pad08[0x10];
};

class CombatPathingGoalPolicyFlee : public CombatPathingGoalPolicyRetreat
{
public:
    bool IsGoal(const CombatNavmeshSearchNode& arNode);
};

// src: PC_PDB_2019 0x14113e370
bool CombatPathingGoalPolicyFlee::IsGoal(const CombatNavmeshSearchNode& arNode)
{
    bool bresult = false;
    if (CombatPathingGoalPolicyRetreat::IsGoal(arNode))
    {
        if (!(arNode.pNavmesh->Triangles_pBuffer[arNode.usTriangle].ucTraversalFlags & 4) || !(pSearch->spRequest->ActorAttributes_ucTraversalFlags & 1))
        {
            CombatPathingRequest* pRequest = pSearch->spRequest;
            float fDistance = arNode.fDistance;
            CombatThreatMap* pThreatMap = BSTSingletonSDMBase_pinstanceS_CombatThreatMap;
            float fRadius = pRequest->ActorAttributes_fRadius;
            if (!pThreatMap->CheckLocationForThreats(pRequest->hActor, arNode.kLocation, fRadius, fDistance / pRequest->GetSpeed()))
                bresult = true;
        }
    }
    return bresult;
}
}   // namespace ns_CombatPathingGoalPolicyFlee_IsGoal

// @f4 0x14113edd0  game/ai/combat/CombatBehaviorFlee.cpp:771
namespace ns_GetPlayer {
class TESObjectREFR;
// Same code as 0x140043c10 (matched).

class PlayerCharacter;
extern PlayerCharacter* pPlayer;

void* GetPlayer()
{
    return pPlayer;
}
}   // namespace ns_GetPlayer

// @f4 0x14113edf0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorFlee_lambda_f1b48bff_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool CombatBehaviorFlee_lambda_f1b48bff_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_CpuBuffer* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_CombatBehaviorFlee_lambda_f1b48bff_operator_call

// @f4 0x14113ee70  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorFlee_lambda_a9282b97_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool CombatBehaviorFlee_lambda_a9282b97_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_BSAnimationDBData* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_CombatBehaviorFlee_lambda_a9282b97_operator_call

// @f4 0x14113ef00  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorFlee_lambda_831d6da6_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool CombatBehaviorFlee_lambda_831d6da6_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatBehaviorFlee_lambda_831d6da6_operator_call

// @f4 0x14113ef20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorFlee_lambda_831d6da6_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool CombatBehaviorFlee_lambda_831d6da6_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatBehaviorFlee_lambda_831d6da6_helper_func_cdecl

// @f4 0x14113ef70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorFlee_lambda_a096a7d0_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t Ctrl;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool CombatBehaviorFlee_lambda_a096a7d0_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->Ctrl & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->Ctrl;
    }
    return true;
}
}   // namespace ns_CombatBehaviorFlee_lambda_a096a7d0_operator_call

// @f4 0x14113efc0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorFlee_lambda_a096a7d0_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorFlee_lambda_a096a7d0_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_CombatBehaviorFlee_lambda_a096a7d0_helper_func_cdecl

// @f4 0x14113f150  game/ai/combat/CombatSharedPath.inl:260
namespace ns_CombatBehaviorFlee_lambda_97e47f21_operator_call {
struct NiRefObject {
    virtual void unk00();
    virtual void unk08();

    void Release()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            unk08();
    }

    long m_uiRefCount;
};

struct LocalReference {
    uint64_t field00; uint64_t SourceFiles; uint64_t unk10; uint64_t unk18;
    NiRefObject handleRef;
};

struct Filter {
    Params* params;
};

struct __declspec(align(16)) CombatHandlePtr_Actor {
    LocalReference* spObject;
};

void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(const uint32_t* handle, LocalReference** reference);
float CombatUtilities_CalculateDistanceSquared_NiPoint3(LocalReference* reference, const void* points);

static inline const void* PointsOrNull(const PathSource* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius(const Filter* self, LocalReference* reference)
{
    float distance = CombatUtilities_CalculateDistanceSquared_NiPoint3(reference, PointsOrNull(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x14113f150
int CombatBehaviorFlee_lambda_97e47f21_operator_call(Filter* self, const layout::BSPointerHandle_Actor* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = ahPartner->iBits;
    CombatHandlePtr_Actor sppartner;
    sppartner.spObject = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&target, &sppartner.spObject);

    LocalReference* reference = sppartner.spObject;
    if (!reference || IsBeyondRadius(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return BSContainer::Continue;
}
}   // namespace ns_CombatBehaviorFlee_lambda_97e47f21_operator_call

// @f4 0x14113f220  game/ai/combat/CombatSharedPath.inl:260
namespace ns_CombatBehaviorFlee_lambda_1ade0da6_operator_call {
struct LocalReference;
struct Reference;

struct NiRefObject {
    virtual void unk00();
    virtual void unk08();

    void Release()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            unk08();
    }

    long m_uiRefCount;
};

struct ReferenceCopy {
    uint64_t field00; uint64_t SourceFiles; uint64_t unk10; uint64_t unk18;
    NiRefObject handleRef;
};

struct Params {
    uint64_t field00; uint64_t field08; uint64_t field10; uint64_t field18; uint64_t field20; uint64_t field28; uint64_t field30; uint64_t field38; uint64_t field40; uint64_t field48; uint64_t field50; uint64_t field58; uint64_t field60; uint64_t field68; uint64_t field70;
    PathSource* source;
    uint64_t field80; uint64_t field88; uint64_t field90; uint64_t field98; uint64_t fieldA0; uint64_t fieldA8; uint64_t fieldB0; uint64_t fieldB8; uint64_t fieldC0;
    float radius;
};

struct Filter {
    Params* params;
};

struct __declspec(align(16)) CombatHandlePtr_Actor {
    ReferenceCopy* spObject;
};
void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(const uint32_t*,LocalReference**);
float CombatUtilities_CalculateDistanceSquared_NiPoint3(LocalReference*,const void*);

static inline const void* PointsOrNull(const PathSource* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius(const Filter* self, ReferenceCopy* reference)
{
    float distance = CombatUtilities_CalculateDistanceSquared_NiPoint3((LocalReference*)(reference), PointsOrNull(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x14113f220
int CombatBehaviorFlee_lambda_1ade0da6_operator_call(Filter* self, const layout::BSPointerHandle_Actor* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = ahPartner->iBits;
    CombatHandlePtr_Actor sppartner;
    sppartner.spObject = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&target, (LocalReference**)((Reference**)&sppartner.spObject));

    ReferenceCopy* reference = sppartner.spObject;
    if (!reference || IsBeyondRadius(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return BSContainer::Continue;
}
}   // namespace ns_CombatBehaviorFlee_lambda_1ade0da6_operator_call

// @f4 0x14113f3f0  game/ai/combat/CombatBehaviorExpression.h:63
namespace ns_CombatBehaviorExpression_operator_cast_bool_bool_SettingT {
class CallbackArgument;

// src: reasoned layout from this function: two callbacks (the second takes the argument at +0x10), run in turn
struct CombatBehaviorExpression {
    void (*Value_Function)();                          // 00
    void (*Value_Data1_Value_Function)(CallbackArgument* argument);   // 08
    CallbackArgument* Value_Data1_Value_Data1;                // 10
};

// src: the function's name is not known. Runs the +8 callback on the +0x10 argument, then the +0 callback.
void CombatBehaviorExpression_operator_cast_bool_bool_SettingT(CombatBehaviorExpression* owner)
{
    owner->Value_Data1_Value_Function(owner->Value_Data1_Value_Data1);
    owner->Value_Function();
}
}   // namespace ns_CombatBehaviorExpression_operator_cast_bool_bool_SettingT

// @f4 0x14113f410  game/ai/combat/CombatBehaviorExpression.h:63
extern "C" {
    void* CombatBehaviorController_GetCurrentAttacker(void* param);
}

void CombatBehaviorExpression_operator_cast_bool_bool_CombatBehaviorMemberFunc_Actor(void* param) {
    struct TargetStruct {
        void* vtable;
        int32_t offset;
    };

    TargetStruct* target = (TargetStruct*)param;
    void* func_ptr = CombatBehaviorController_GetCurrentAttacker(target);

    void (*func)(intptr_t) = (void (*)(intptr_t))target->vtable;
    func((intptr_t)func_ptr + target->offset);
}

// @f4 0x14113f480  game/ai/combat/CombatBehaviorExpression.h:63
namespace ns_CombatBehaviorExpression_operator_cast_bool_bool_CombatBehaviorMemberFunc_CombatState {
extern "C" {
    void* CombatBehaviorController_GetCurrentCombatState();
}

void CombatBehaviorExpression_operator_cast_bool_bool_CombatBehaviorMemberFunc_CombatState(void* self) {
    void* target_func = CombatBehaviorController_GetCurrentCombatState();
    void* vtable_entry = *(void**)self;

    typedef void (*FuncType)(void*);
    FuncType func = (FuncType)(*(void**)self);
    func(target_func);
}
}   // namespace ns_CombatBehaviorExpression_operator_cast_bool_bool_CombatBehaviorMemberFunc_CombatState

// @f4 0x14113f4a0  game/ai/combat/CombatBehaviorExpression.h:63
namespace ns_CombatBehaviorExpression_operator_cast_bool_bool_CombatBehaviorUnaryExpression_CombatState {
struct ThreadContext;
ThreadContext* CombatBehaviorController_GetCurrentCombatState();

struct CombatBehaviorExpression
{
    bool (*Value)(ThreadContext*);
};

bool CombatBehaviorExpression_operator_cast_bool_bool_CombatBehaviorUnaryExpression_CombatState(const CombatBehaviorExpression* predicate)
{
    return !predicate->Value(CombatBehaviorController_GetCurrentCombatState());
}
}   // namespace ns_CombatBehaviorExpression_operator_cast_bool_bool_CombatBehaviorUnaryExpression_CombatState

// @f4 0x14113f4c0  game/ai/combat/CombatBehaviorExpression.h:99
namespace ns_CombatBehaviorFunc1_operator_cast_bool_bool_SettingT {
class CallbackArgument;

// src: reasoned layout from this function: two callbacks (the second takes the argument at +0x10), run in turn
struct CombatBehaviorFunc1 {
    void (*Function)();                          // 00
    void (*Data1_Value_Function)(CallbackArgument* argument);   // 08
    CallbackArgument* Data1_Value_Data1;                // 10
};

// src: the function's name is not known. Runs the +8 callback on the +0x10 argument, then the +0 callback.
void CombatBehaviorFunc1_operator_cast_bool_bool_SettingT(CombatBehaviorFunc1* owner)
{
    owner->Data1_Value_Function(owner->Data1_Value_Data1);
    owner->Function();
}
}   // namespace ns_CombatBehaviorFunc1_operator_cast_bool_bool_SettingT

// @f4 0x14113f4e0  game/ai/combat/CombatBehaviorExpression.h:144
extern "C" {
    void* CombatBehaviorController_GetCurrentAttacker(void* param);
}

void CombatBehaviorMemberFunc_operator_cast_bool_bool_Actor(void* param) {
    struct TargetStruct {
        void* vtable;
        int32_t offset;
    };

    TargetStruct* target = (TargetStruct*)param;
    void* func_ptr = CombatBehaviorController_GetCurrentAttacker(target);

    void (*func)(intptr_t) = (void (*)(intptr_t))target->vtable;
    func((intptr_t)func_ptr + target->offset);
}

// @f4 0x14113f550  game/ai/combat/CombatBehaviorExpression.h:144
namespace ns_CombatBehaviorMemberFunc_operator_cast_bool_bool_CombatState {
// src: PDB 1.10.155  CombatBehaviorController::GetCurrentCombatState
struct CombatState;
CombatState* CombatBehaviorController_GetCurrentCombatState();

// src: PDB 1.10.155  CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)()>
struct CombatBehaviorMemberFunc
{
    bool (*Function)(CombatState*);
};

// src: PDB 1.10.155  CombatBehaviorMemberFunc<...>::operator bool
bool CombatBehaviorMemberFunc_operator_cast_bool_bool_CombatState(CombatBehaviorMemberFunc* pthis)
{
    CombatState* currentState = CombatBehaviorController_GetCurrentCombatState();
    return pthis->Function(currentState);
}
}   // namespace ns_CombatBehaviorMemberFunc_operator_cast_bool_bool_CombatState

// @f4 0x14113f570  game/ai/combat/CombatBehaviorExpression.h:50
namespace ns_CombatBehaviorUnaryExpression_operator_cast_bool_bool_CombatState {
struct CombatBehaviorUnaryExpression
{
    bool (*Value1)(void* self);
};

void* CombatBehaviorController_GetCurrentCombatState();

bool CombatBehaviorUnaryExpression_operator_cast_bool_bool_CombatBehaviorMemberFunc(CombatBehaviorUnaryExpression* table)
{
    void* self = CombatBehaviorController_GetCurrentCombatState();
    return !table->Value1(self);
}
}   // namespace ns_CombatBehaviorUnaryExpression_operator_cast_bool_bool_CombatState

// @f4 0x14113f870  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorContextHide {
class NiPoint3
{
public:
    NiPoint3() throw() {}
    NiPoint3(const NiPoint3& p) throw() : x(p.x), y(p.y), z(p.z) {}
    NiPoint3& operator=(const NiPoint3& p) throw() { x = p.x; y = p.y; z = p.z; return *this; }
    float x, y, z;
};

extern const NiPoint3 NiPoint3_ZERO;

struct CombatStaticBlackboardMemberArray
{
    char pad00[0x18];
    uint32_t uiMemberSize;             // 0x18
};

CombatStaticBlackboardMemberArray* GetSingletonArray() throw();


template <class T>
class Ptr
{
public:
    Ptr() throw() : p(0) {}
    T* p;
};

class CombatBehaviorContextHide
    : public CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextFlee, CombatBehaviorContextBase> >
{
public:
    CombatBehaviorContextHide() throw()
        : kPoint(NiPoint3_ZERO), uiFlags(0)
    {
    }
    static void* operator new(size_t, void* p) throw() { return p; }

    NiPoint3 kPoint;            // 0x00
    Ptr<void> spTarget;   // 0x10
    uint32_t uiFlags;           // 0x18
};

class CombatBehaviorStack
{
public:
    class ObjectPtr
    {
    public:
        const CombatBehaviorStack* pStack;
        uint32_t uiPosition;
    };

    template <class T>
    ObjectPtr Allocate();
    void CheckBuffer(uint32_t size) throw();

    unsigned char* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
};

// src: PC_PDB_2019 0x14113f870
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorContextHide>()
{
    uint32_t size = (((GetSingletonArray()->uiMemberSize + 3) & ~3u) + 0x20 + 3) & ~3u;
    uint32_t newSize = uiSize + size;
    CheckBuffer(newSize);
    uint32_t position = uiSize;
    uiSize = newSize;
    ObjectPtr result;
    result.pStack = this;
    result.uiPosition = position;
    new (pBuffer + position) CombatBehaviorContextHide();
    return result;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorContextHide

// @f4 0x14113f910  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorEnableBlackboardFlag {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);

struct CombatBehaviorStack_ObjectPtr {
    void* pStack;
    uint32_t uiPosition;
    uint32_t unk0c;
};

extern "C" CombatBehaviorStack_ObjectPtr* CombatBehaviorStack_Allocate_CombatBehaviorEnableBlackboardFlag(layout::CombatBehaviorStack* self, CombatBehaviorStack_ObjectPtr* out)
{
    uint32_t newSize = self->uiSize + 8;
    CombatBehaviorStack_CheckBuffer(self, newSize);
    uint32_t oldSize = self->uiSize;
    out->pStack = self;
    out->uiPosition = oldSize;
    self->uiSize = newSize;
    return out;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorEnableBlackboardFlag

// @f4 0x14113f9c0  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorFaceAngle {
class Elem_CombatBehaviorFaceAngle_ctor
{
public:
    Elem_CombatBehaviorFaceAngle_ctor(float a, int b) throw();
    char storage[0x10];
};

struct CombatBehaviorStack;
void CombatBehaviorStack_CheckBuffer(CombatBehaviorStack* self, uint32_t newSize);

struct CombatBehaviorStack;
struct Slot
{
    Slot(CombatBehaviorStack* b, uint32_t o) : buffer(b), offset(o) {}
    CombatBehaviorStack* buffer;   // 0
    uint32_t offset;            // 8
};

struct CombatBehaviorStack
{
    char* pBuffer;                 // 0
    char pad[4];
    uint32_t uiSize;              // 0xc

    Slot CombatBehaviorStack_Allocate_CombatBehaviorFaceAngle();
};
Slot CombatBehaviorStack::CombatBehaviorStack_Allocate_CombatBehaviorFaceAngle()
{
    uint32_t newSize = uiSize + 0x10;
    CombatBehaviorStack_CheckBuffer(this, newSize);
    uint32_t oldSize = uiSize;
    Slot result(this, oldSize);
    uiSize = newSize;
    new (pBuffer + oldSize) Elem_CombatBehaviorFaceAngle_ctor(0.0f, 0);
    return result;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorFaceAngle

// @f4 0x14113faa0  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorFlee {
struct CombatBehaviorStack;

struct BufferSlot {
    CombatBehaviorStack* buffer;
    uint32_t offset;
};

struct NearestEntry {
    __forceinline NearestEntry() : first(0), second(0), distance(3.402823466e+38f) {}

    uint64_t first;
    uint64_t second;
    float distance;
    uint32_t unk14;
};

struct CombatBehaviorStack {
    BufferSlot CombatBehaviorStack_Allocate_CombatBehaviorFlee();
    void CombatBehaviorStack_CheckBuffer(uint32_t size);

    char* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
};

// Appends a default entry and returns where it was placed.
BufferSlot CombatBehaviorStack::CombatBehaviorStack_Allocate_CombatBehaviorFlee() {
    uint32_t newSize = uiSize + sizeof(NearestEntry);
    CombatBehaviorStack_CheckBuffer(newSize);
    BufferSlot slot;
    slot.buffer = this;
    slot.offset = uiSize;
    uiSize = newSize;
    new (pBuffer + slot.offset) NearestEntry();
    return slot;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorFlee

// @f4 0x14113fb00  game/ai/combat/CombatBehaviorStack.inl:86
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorFlee_float {
// CombatBehaviorStack::Allocate<CombatBehaviorFlee,float>  // src: PDB 1.10.155

struct CombatBehaviorStack;

struct CombatBehaviorObjectPtr {
    CombatBehaviorStack* pStack;
    unsigned int uiPosition;
};

struct CombatBehaviorStack {
    unsigned char* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiSize;

    CombatBehaviorObjectPtr Allocate(float* arData1);
};

extern void CombatBehaviorStack_CheckBuffer(CombatBehaviorStack* aStack, unsigned int aSize);

CombatBehaviorObjectPtr CombatBehaviorStack::Allocate(float* arData1)
{
    unsigned int newSize = uiSize + 24;
    CombatBehaviorStack_CheckBuffer(this, newSize);
    unsigned int uiSize = this->uiSize;
    CombatBehaviorObjectPtr result;
    result.pStack = this;
    result.uiPosition = uiSize;
    this->uiSize = newSize;
    unsigned char* object = &this->pBuffer[uiSize];
    if (object != nullptr)
    {
        *(unsigned __int64*)object = 0;
        *((unsigned __int64*)object + 1) = 0;
        *((float*)object + 4) = *arData1;
    }
    return result;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorFlee_float

// @f4 0x14113fb70  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorFleeThroughDoor {
struct ZeroBlock16 { uint64_t a, b; };
struct CombatBehaviorStack;
void CombatBehaviorStack_CheckBuffer(CombatBehaviorStack* self, uint32_t size);
struct StackSlot { CombatBehaviorStack* owner; uint32_t offset; };
struct CombatBehaviorStack { char* pBuffer; uint32_t uiBufferSize; uint32_t uiSize; StackSlot Push16(); };
StackSlot CombatBehaviorStack::Push16() { uint32_t n = uiSize + 0x10; CombatBehaviorStack_CheckBuffer(this, n); StackSlot r; r.owner = this; r.offset = uiSize; uiSize = n; ZeroBlock16* p = (ZeroBlock16*)(pBuffer + r.offset); if (p) { p->a = 0; p->b = 0; } return r; }
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorFleeThroughDoor

// @f4 0x14113fbd0  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorFleeToAlly {
struct ZeroBlock16 { uint64_t a, b; };
struct CombatBehaviorStack;
void CombatBehaviorStack_CheckBuffer(CombatBehaviorStack* self, uint32_t size);
struct StackSlot { CombatBehaviorStack* owner; uint32_t offset; };
struct CombatBehaviorStack { char* pBuffer; uint32_t uiBufferSize; uint32_t uiSize; StackSlot Push16(); };
StackSlot CombatBehaviorStack::Push16() { uint32_t n = uiSize + 0x10; CombatBehaviorStack_CheckBuffer(this, n); StackSlot r; r.owner = this; r.offset = uiSize; uiSize = n; ZeroBlock16* p = (ZeroBlock16*)(pBuffer + r.offset); if (p) { p->a = 0; p->b = 0; } return r; }
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorFleeToAlly

// @f4 0x14113fc30  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorFleeToCover {
struct Block
{
    Block() throw() : a(0), b(0), c(0), d(0), e(0) {}

    void* a;    // 0x00
    void* b;    // 0x08
    void* c;    // 0x10
    void* d;    // 0x18
    void* e;    // 0x20
};

struct Handle;

struct CombatBehaviorStack
{
    Handle CombatBehaviorStack_Allocate_CombatBehaviorFleeToCover();

    char* pBuffer;                     // 0x00
    uint32_t uiBufferSize;
    uint32_t uiSize;                   // 0x0C
};

struct Handle
{
    Handle(CombatBehaviorStack* s, uint32_t o) throw() : stack(s), offset(o) {}
    CombatBehaviorStack* stack; // 0x00
    uint32_t offset;                // 0x08
};

void CombatBehaviorStack_CheckBuffer(CombatBehaviorStack* stack, uint32_t size);

Handle CombatBehaviorStack::CombatBehaviorStack_Allocate_CombatBehaviorFleeToCover()
{
    uint32_t newTop = uiSize + sizeof(Block);
    CombatBehaviorStack_CheckBuffer(this, newTop);
    uint32_t offset = uiSize;
    Handle handle(this, offset);
    uiSize = newTop;
    new (pBuffer + offset) Block;
    return handle;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorFleeToCover

// @f4 0x14113fc90  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorForceSuccess {
// A growable buffer with its used size at +0x0c.  src: PDB 1.10.155 (name)
struct CombatBehaviorStack {
    char unknown000[0xc];
    uint32_t uiSize;
};

// Where a reserved field lives.  src: reasoned name
struct CombatBehaviorStack_ObjectPtr {
    CombatBehaviorStack* pStack;
    uint32_t uiPosition;
};

void CombatBehaviorStack_CheckBuffer(CombatBehaviorStack* buffer, uint32_t size);

// Reserves four bytes at the end and returns where they are.
CombatBehaviorStack_ObjectPtr* CombatBehaviorStack_Allocate_CombatBehaviorForceSuccess(CombatBehaviorStack* buffer, CombatBehaviorStack_ObjectPtr* out)
{
    uint32_t newSize = buffer->uiSize + 4;
    CombatBehaviorStack_CheckBuffer(buffer, newSize);
    uint32_t offset = buffer->uiSize;
    out->pStack = buffer;
    out->uiPosition = offset;
    buffer->uiSize = newSize;
    return out;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorForceSuccess

// @f4 0x14113fce0  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorHide {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    template <class T>
    ObjectPtr Allocate();

    char* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::SetFailed(bool)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_SetFailed(bool failed);
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend_uint(uint32_t child);
    // CombatBehaviorThread::Ascend(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Ascend();

    // The running node's object.  src: reasoned
    template <class T>
    T* GetObject() { return (stack.pBuffer + objectOffset); }

    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    uint32_t objectOffset;  // src: reasoned (where the running node's object starts)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// The game time.  src: reasoned (a .data float read as "now" by several behaviors)
extern float AITimer_fTimer;

// A timer in the combat code: when it started and how long it runs.  src: reasoned
struct AITimer {
    AITimer() : startTime(-FLT_MAX), duration(-FLT_MAX) {}

    // Starts the timer now.  src: reasoned
    void Start(float length)
    {
        startTime = AITimer_fTimer;
        duration = length;
    }

    float startTime;
    float duration;
};

// A behavior that hides.  src: RTTI (name); layout src: reasoned (two timers)
class CombatBehaviorHide {
public:
    CombatBehaviorHide()
    {
        hideTimer.Start(10000.0f);
        checkTimer.Start(1.0f);
    }

    // CombatBehaviorHide::Enter(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorHide_Enter();
    void Enter() { CombatBehaviorHide_Enter(); }

    AITimer hideTimer;
    AITimer checkTimer;
};

// Makes room for a CombatBehaviorHide on top of the stack (rounded up to 4 bytes), constructs it there and returns where it is.
// src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorHide>()
{
    uint32_t newSize = uiSize + ((sizeof(CombatBehaviorHide) + 3) & ~3u);
    CombatBehaviorStack_CheckBuffer(newSize);
    ObjectPtr object = { this, uiSize };
    uiSize = newSize;
    new (pBuffer + object.offset) CombatBehaviorHide;
    return object;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorHide

// @f4 0x14113fdc0  game/ai/combat/CombatBehaviorStack.inl:99
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorMoveToReference_TESObjectREFR {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorMoveToReference_ctor_TESObjectREFR(void* dst, void* src, float val);

struct CombatBehaviorStack {
    void* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
};

struct CombatBehaviorStack_ObjectPtr {
    void* pStack;
    uint32_t uiPosition;
};

extern "C" CombatBehaviorStack_ObjectPtr* CombatBehaviorStack_Allocate_CombatBehaviorMoveToReference(CombatBehaviorStack* self, CombatBehaviorStack_ObjectPtr* out, void* (**arData1)(), const float* arData2)
{
    uint32_t ebx = self->uiSize + 8;
    CombatBehaviorStack_CheckBuffer(self, ebx);
    uint32_t eax = self->uiSize;
    self->uiSize = ebx;
    out->pStack = self;
    out->uiPosition = eax;
    uint8_t* rbx = static_cast<uint8_t*>(self->pBuffer) + eax;
    if (rbx != nullptr) {
        void* rax = (*arData1)();
        CombatBehaviorMoveToReference_ctor_TESObjectREFR(rbx, rax, *arData2);
    }
    return out;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorMoveToReference_TESObjectREFR

// @f4 0x14113fe40  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorPanic {
// A growable buffer with its used size at +0x0c.  src: PDB 1.10.155 (name)
struct CombatBehaviorStack {
    char unknown000[0xc];
    uint32_t uiSize;
};

// Where a reserved field lives.  src: reasoned name
struct CombatBehaviorStack_ObjectPtr {
    CombatBehaviorStack* pStack;
    uint32_t uiPosition;
};

void CombatBehaviorStack_CheckBuffer(CombatBehaviorStack* buffer, uint32_t size);

// Reserves four bytes at the end and returns where they are.
CombatBehaviorStack_ObjectPtr* CombatBehaviorStack_Allocate_CombatBehaviorPanic(CombatBehaviorStack* buffer, CombatBehaviorStack_ObjectPtr* out)
{
    uint32_t newSize = buffer->uiSize + 4;
    CombatBehaviorStack_CheckBuffer(buffer, newSize);
    uint32_t offset = buffer->uiSize;
    out->pStack = buffer;
    out->uiPosition = offset;
    buffer->uiSize = newSize;
    return out;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorPanic

// @f4 0x14113fe90  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorTrackTarget {
// src: shared allocator-growth helper, bound by address in the symbol map.
void CombatBehaviorStack_CheckBuffer(void* buffer, uint32_t byteCount);

// src: neighbour pushes build a ref-counted payload from a float seed and a flag.
void CombatBehaviorTrackTarget_ctor(void* slot, float seed, bool flag);

// Float seed stored alongside the other curve constants in the image.

// Growable byte arena: data pointer at +0, capacity at +8, byte count at +0xC.
struct CombatBehaviorStack
{
    uint8_t* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
};

// Handle handed back to the caller: owning arena at +0 and the count before
// the append at +8.
struct CombatBehaviorStack_ObjectPtr
{
    CombatBehaviorStack* pStack;
    uint32_t uiPosition;
};

CombatBehaviorStack_ObjectPtr* CombatBehaviorStack_Allocate_CombatBehaviorTrackTarget(CombatBehaviorStack* __restrict arena, CombatBehaviorStack_ObjectPtr* __restrict out)
{
    uint32_t count = arena->uiSize;
    uint32_t next = count + 8;
    CombatBehaviorStack_CheckBuffer(arena, next);

    uint32_t cur = arena->uiSize;
    out->pStack = arena;
    uintptr_t slot = (uintptr_t)arena->pBuffer + cur;
    out->uiPosition = cur;
    arena->uiSize = next;

    if (slot)
        CombatBehaviorTrackTarget_ctor((void*)slot, FLT_MAX, true);

    return out;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorTrackTarget

// @f4 0x14113fef0  game/ai/combat/CombatUtilities.h:209
namespace ns_CombatUtilities_CheckDistance_NiPointer {
// src: reasoned layout from this function: the returned value (a float and a cleared dword)
struct FloatResult {
    float value;      // 00
    uint32_t extra;   // 04

    FloatResult(float v) throw() : value(v), extra(0) {}
};

// src: reasoned layout from this function: the second argument (the queried object at +8)
struct CombatHandlePtr_Actor {
    uint8_t unk00[8];
    void* pObject;   // 08
};

float CombatUtilities_CalculateDistanceSquared_TESObjectREFR(void* object, void* key);   // the value

// src: the function's name is not known. Returns CombatUtilities_CalculateDistanceSquared_TESObjectREFR(the subject's +8 object, *key) with a cleared second dword.
FloatResult CombatUtilities_CheckDistance_NiPointer(CombatHandlePtr_Actor* arArg1, void* const* arArg2)
{
    return FloatResult(CombatUtilities_CalculateDistanceSquared_TESObjectREFR(arArg1->pObject, *arArg2));
}
}   // namespace ns_CombatUtilities_CheckDistance_NiPointer

// @f4 0x14113ff20  game/ai/combat/CombatUtilities.h:209
namespace ns_CombatUtilities_CheckDistance_CombatHandlePtr_Actor_BGSWorldLocation {
// src: reasoned layout from this function: the returned value (a float and a cleared dword)
struct FloatResult {
    float value;      // 00
    uint32_t extra;   // 04

    FloatResult(float v) throw() : value(v), extra(0) {}
};

// src: reasoned layout from this function: the second argument (the queried object at +8)
struct CombatHandlePtr_Actor {
    uint8_t unk00[8];
    void* pObject;   // 08
};

float CombatUtilities_CalculateDistanceSquared_TESObjectREFR_BGSWorldLocation(void* object, void* key);   // the value

// src: the function's name is not known. Returns CombatUtilities_CalculateDistanceSquared_TESObjectREFR_BGSWorldLocation(the subject's +8 object, key) with a cleared second dword.
FloatResult CombatUtilities_CheckDistance_CombatHandlePtr_Actor_BGSWorldLocation(CombatHandlePtr_Actor* arArg1, void* arArg2)
{
    return FloatResult(CombatUtilities_CalculateDistanceSquared_TESObjectREFR_BGSWorldLocation(arArg1->pObject, arArg2));
}
}   // namespace ns_CombatUtilities_CheckDistance_CombatHandlePtr_Actor_BGSWorldLocation

// @f4 0x14113ff50  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_1ade0da6 {
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long references;
  void release() {
    if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
      DeleteThis();
  }
};

struct Actor {
  char form[0x20];
  BSHandleRefObject handleRef;
};

extern bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(const unsigned &handle, Actor *&reference);

struct HandleList;
struct HandleIterator {
  unsigned *entry;
  HandleIterator(HandleList &list, unsigned index);
  HandleIterator(const HandleIterator &other) : entry(other.entry) {}
  ~HandleIterator() {}
  HandleIterator &operator=(const HandleIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const HandleIterator &other) const {
    return entry != other.entry;
  }
};

struct HandleList {
  BSTArrayHeapAllocator storage;
  unsigned *entries() const { return static_cast<unsigned *>(storage.data); }
  BSTArrayBase count;
};

inline HandleIterator::HandleIterator(HandleList &list, unsigned index) {
  entry = !list.count.size ? 0 : list.entries() + index;
}

enum VisitAction { Stop, Continue };

struct SearchRegion {
  char bounds[0x90];
  BSTArrayHeapAllocator points;
  BSTArrayBase pointCount;
  LocationPoint *begin() const {
    return !pointCount.size ? 0 : static_cast<LocationPoint *>(points.data);
  }
};
struct ProximityQuery {
  char request[0x78];
  SearchRegion *region;
  char settings[0x48];
  float radius;
};
extern float CombatUtilities_CalculateDistanceSquared_NiPoint3(Actor *, LocationPoint *);
// A lookup retains the actor until the visitor releases the reference.
struct ResolvedActor {
  Actor *retained;
  Actor *actor;
  explicit ResolvedActor(unsigned handle) : retained(0) {
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(handle, retained);
    actor = retained;
  }
  Actor *get() const { return actor; }
};
struct ProximityVisitor {
  ProximityQuery *query;
  bool outside(Actor *actor) const {
    float distance = CombatUtilities_CalculateDistanceSquared_NiPoint3(actor, query->region->begin());
    return distance > query->radius * query->radius;
  }
  VisitAction operator()(unsigned entry, bool &remove) const {
    ResolvedActor owner(entry);
    Actor *actor = owner.get();
    remove = !actor || outside(actor);
    if (actor)
      actor->handleRef.release();
    return Continue;
  }
};
// src: actor handle lookup, squared-distance test and array removal.
void BSTArray_ConditionalRemove_lambda_1ade0da6(HandleList &list, const ProximityVisitor &aFunctor,
                   bool abRemoveFast) {
  VisitAction action = Continue;
  HandleIterator curr(list, 0u);
  while (curr != HandleIterator(list, list.count.size) && action == Continue) {
    bool remove;
    action = aFunctor(*curr.entry, remove);
    if (remove) {
      if (abRemoveFast) {
        unsigned index = static_cast<unsigned>(curr.entry - list.entries());
        unsigned remaining = list.count.size - index - 1;
        unsigned moved = remaining < 1u ? remaining : 1u;
        unsigned source = list.count.size - moved;
        list.count.MoveItems(list.entries(), index, source, moved,
                             sizeof(unsigned));
        --list.count.size;
        curr = HandleIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(curr.entry - list.entries());
        if (list.count.size == 1) {
          if (list.entries())
            list.count.size = 0;
        } else {
          unsigned remaining = list.count.size - index - 1;
          list.count.MoveItems(list.entries(), index, index + 1, remaining,
                               sizeof(unsigned));
          --list.count.size;
        }
        curr = HandleIterator(list, index);
      }
    } else {
      ++curr.entry;
    }
  }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_1ade0da6

// @f4 0x141140160  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_97e47f21 {
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long references;
  void release() {
    if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
      DeleteThis();
  }
};

struct Actor {
  char form[0x20];
  BSHandleRefObject handleRef;
};

extern bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(unsigned &handle, Actor *&reference);

struct HandleList;
struct HandleIterator {
  unsigned *entry;
  HandleIterator(HandleList &list, unsigned index);
  HandleIterator(const HandleIterator &other) : entry(other.entry) {}
  ~HandleIterator() {}
  HandleIterator &operator=(const HandleIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const HandleIterator &other) const {
    return entry != other.entry;
  }
};

struct HandleList {
  BSTArrayHeapAllocator storage;
  unsigned *entries() const { return static_cast<unsigned *>(storage.data); }
  BSTArrayBase count;
};

inline HandleIterator::HandleIterator(HandleList &list, unsigned index) {
  entry = !list.count.size ? 0 : list.entries() + index;
}

enum VisitAction { Stop, Continue };

struct SearchRegion {
  char bounds[0x90];
  BSTArrayHeapAllocator points;
  BSTArrayBase pointCount;
  LocationPoint *begin() const {
    return !pointCount.size ? 0 : static_cast<LocationPoint *>(points.data);
  }
};
template <unsigned RequestSize> struct ProximityQuery {
  char request[RequestSize];
  SearchRegion *region;
  char settings[0x48];
  float radius;
};
extern float CombatUtilities_CalculateDistanceSquared_NiPoint3(Actor *, LocationPoint *);
// A lookup retains the actor until the visitor releases the reference.
struct ResolvedActor {
  Actor *retained;
  Actor *actor;
  explicit ResolvedActor(unsigned handle) : retained(0) {
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(handle, retained);
    actor = retained;
  }
  Actor *get() const { return actor; }
};
template <unsigned RequestSize> struct ProximityVisitor {
  ProximityQuery<RequestSize> *query;
  bool outside(Actor *actor) const {
    float distanceSquared = CombatUtilities_CalculateDistanceSquared_NiPoint3(actor, query->region->begin());
    return distanceSquared > query->radius * query->radius;
  }
  VisitAction operator()(unsigned entry, bool &remove) const {
    ResolvedActor owner(entry);
    Actor *actor = owner.get();
    remove = !actor || outside(actor);
    if (actor)
      actor->handleRef.release();
    return Continue;
  }
};
// src: actor handle lookup, squared-distance test and array removal.
void BSTArray_ConditionalRemove_lambda_97e47f21(HandleList &list, const ProximityVisitor<0x40> &aFunctor,
                   bool abRemoveFast) {
  VisitAction action = Continue;
  HandleIterator curr(list, 0u);
  while (curr != HandleIterator(list, list.count.size) && action == Continue) {
    bool remove;
    action = aFunctor(*curr.entry, remove);
    if (remove) {
      if (abRemoveFast) {
        unsigned index = static_cast<unsigned>(curr.entry - list.entries());
        unsigned remaining = list.count.size - index - 1;
        unsigned moved = remaining < 1u ? remaining : 1u;
        unsigned source = list.count.size - moved;
        list.count.MoveItems(list.entries(), index, source, moved,
                             sizeof(unsigned));
        --list.count.size;
        curr = HandleIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(curr.entry - list.entries());
        if (list.count.size == 1) {
          if (list.entries())
            list.count.size = 0;
        } else {
          unsigned remaining = list.count.size - index - 1;
          list.count.MoveItems(list.entries(), index, index + 1, remaining,
                               sizeof(unsigned));
          --list.count.size;
        }
        curr = HandleIterator(list, index);
      }
    } else {
      ++curr.entry;
    }
  }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_97e47f21

// @f4 0x141140570  game/ai/combat/CombatPathUtilities.inl:69
namespace ns_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFindCover {
// Factory: picks one of four object kinds from a type test and two flag bits,
// allocates it on the default heap, constructs it and runs its setup virtual.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct CombatPath;

struct Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFindCover
{
	uint64_t Flags;
};

struct MadeVtbl_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFindCover
{
	void* slots[21];
	void (*Setup)(CombatPath* self, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFindCover flags); // 0xA8
};

struct CombatPath
{
	MadeVtbl_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFindCover* vtbl;
};


bool CombatPathUtilities_CheckUseCoveredPath(Actor* source, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFindCover flags);
bool CombatPathUtilities_CheckUseSharedPath(Actor* source, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFindCover flags);
bool TESObjectREFR_IsCellAttached(Actor* source);
CombatPath* CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(void* memory, Actor* source, void* target, void* extra, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFindCover flags);
CombatPath* CombatPathT_ctor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover_CombatBehaviorFlee(void* memory, Actor* source, void* target, void* extra, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFindCover flags);
CombatPath* CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(void* memory, Actor* source, void* target, void* extra, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFindCover flags);
CombatPath* CombatPathT_ctor_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(void* memory, Actor* source, void* target, void* extra, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFindCover flags);

static void* HeapAllocate(unsigned int size)
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

CombatPath* CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFindCover(Actor* apActor, void* arRequest, void* arDestination, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFindCover aParameters)
{
	CombatPath* ppath;
	if (CombatPathUtilities_CheckUseCoveredPath(apActor, aParameters))
	{
		if (CombatPathUtilities_CheckUseSharedPath(apActor, aParameters))
		{
			void* memory = HeapAllocate(0x100);
			ppath = memory ? CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(memory, apActor, arRequest, arDestination, aParameters) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0xA8);
			ppath = memory ? CombatPathT_ctor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover_CombatBehaviorFlee(memory, apActor, arRequest, arDestination, aParameters) : 0;
		}
	}
	else
	{
		if (CombatPathUtilities_CheckUseSharedPath(apActor, aParameters))
		{
			void* memory = HeapAllocate(0xC8);
			ppath = memory ? CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(memory, apActor, arRequest, arDestination, aParameters) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0x70);
			ppath = memory ? CombatPathT_ctor_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(memory, apActor, arRequest, arDestination, aParameters) : 0;
		}
	}
	ppath->vtbl->Setup(ppath, aParameters);
	return ppath;
}
}   // namespace ns_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFindCover

// @f4 0x141140750  game/ai/combat/CombatPathUtilities.inl:69
namespace ns_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFlee {
// Factory: picks one of four object kinds from a type test and two flag bits,
// allocates it on the default heap, constructs it and runs its setup virtual.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct CombatPath;

struct Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFlee
{
	uint64_t Flags;
};

struct MadeVtbl_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFlee
{
	void* slots[21];
	void (*Setup)(CombatPath* self, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFlee flags); // 0xA8
};

struct CombatPath
{
	MadeVtbl_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFlee* vtbl;
};


bool CombatPathUtilities_CheckUseCoveredPath(Actor* source, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFlee flags);
bool CombatPathUtilities_CheckUseSharedPath(Actor* source, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFlee flags);
bool TESObjectREFR_IsCellAttached(Actor* source);
CombatPath* CombatPathT_ctor_CombatBehaviorFlee(void* memory, Actor* source, void* target, void* extra, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFlee flags);
CombatPath* CombatPathT_ctor_CombatBehaviorFlee_5(void* memory, Actor* source, void* target, void* extra, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFlee flags);
CombatPath* CombatPathT_ctor_CombatBehaviorFlee_3(void* memory, Actor* source, void* target, void* extra, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFlee flags);
CombatPath* CombatPathT_ctor_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee(void* memory, Actor* source, void* target, void* extra, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFlee flags);

static void* HeapAllocate(unsigned int size)
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

CombatPath* CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFlee(Actor* apActor, void* arRequest, void* arDestination, Flags_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFlee aParameters)
{
	CombatPath* ppath;
	if (CombatPathUtilities_CheckUseCoveredPath(apActor, aParameters))
	{
		if (CombatPathUtilities_CheckUseSharedPath(apActor, aParameters))
		{
			void* memory = HeapAllocate(0x108);
			ppath = memory ? CombatPathT_ctor_CombatBehaviorFlee(memory, apActor, arRequest, arDestination, aParameters) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0xB0);
			ppath = memory ? CombatPathT_ctor_CombatBehaviorFlee_5(memory, apActor, arRequest, arDestination, aParameters) : 0;
		}
	}
	else
	{
		if (CombatPathUtilities_CheckUseSharedPath(apActor, aParameters))
		{
			void* memory = HeapAllocate(0xD0);
			ppath = memory ? CombatPathT_ctor_CombatBehaviorFlee_3(memory, apActor, arRequest, arDestination, aParameters) : 0;
		}
		else
		{
			void* memory = HeapAllocate(0x78);
			ppath = memory ? CombatPathT_ctor_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee(memory, apActor, arRequest, arDestination, aParameters) : 0;
		}
	}
	ppath->vtbl->Setup(ppath, aParameters);
	return ppath;
}
}   // namespace ns_CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFlee

// @f4 0x141140930  game/ai/combat/CombatBehaviorTree.inl:178
namespace ns_CombatBehaviorTree_CreateConditionalNode_SettingT {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

extern "C" void MemoryManager_UpdateInitState(void* pool, int* initState);
extern "C" void* MemoryManager_Allocate(void* pool, size_t size, uint32_t alignment, bool aligned);
extern "C" void CombatBehaviorTreeNode_ctor(void* object);

extern const void* const CombatBehaviorTreeConditionalNode_vftable_SettingT[];

class CombatBehaviorTreeNode
{
public:
    CombatBehaviorTreeNode() {}

    virtual ~CombatBehaviorTreeNode() {}

    uint8_t pad08[0x20];
    void* field28;
    void* field30;
    void* field38;
    bool field40;
    uint8_t pad41[7];
};

template <class T>
class CombatBehaviorExpression
{
public:
    void* Value_Function;
    void* Value_Data1_Value_Function;
    void* Value_Data1_Value_Data1;
};


class CombatBehaviorTree
{
public:
    static CombatBehaviorTreeNode* CreateConditionalNode(
        const CombatBehaviorExpression<
            CombatBehaviorFunc1<
                bool (*)(float),
                CombatBehaviorExpression<
                    CombatBehaviorFunc1<
                        float (*)(SettingT<GameSettingCollection>*),
                        SettingT<GameSettingCollection>*
                    >
                >
            >
        >& arCondition,
        bool abFail);
};

// src: PC_PDB_2019 0x141140930
CombatBehaviorTreeNode* CombatBehaviorTree::CreateConditionalNode(
    const CombatBehaviorExpression<
        CombatBehaviorFunc1<
            bool (*)(float),
            CombatBehaviorExpression<
                CombatBehaviorFunc1<
                    float (*)(SettingT<GameSettingCollection>*),
                    SettingT<GameSettingCollection>*
                >
            >
        >
    >& arCondition,
    bool abFail)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    void* memory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x48, 0, false);
    CombatBehaviorTreeNode* node = static_cast<CombatBehaviorTreeNode*>(memory);
    if (node) {
        CombatBehaviorTreeNode_ctor(node);
        *reinterpret_cast<const void**>(node) = CombatBehaviorTreeConditionalNode_vftable_SettingT;
        node->field28 = arCondition.Value_Function;
        node->field30 = arCondition.Value_Data1_Value_Function;
        node->field38 = arCondition.Value_Data1_Value_Data1;
        node->field40 = abFail;
        return node;
    }
    return 0;
}
}   // namespace ns_CombatBehaviorTree_CreateConditionalNode_SettingT

// @f4 0x1411409d0  game/ai/combat/CombatBehaviorTree.inl:178
namespace ns_CombatBehaviorTree_CreateConditionalNode_CombatBehaviorMemberFunc_Actor {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

// Stand-in for CombatBehaviorTreeCreateContextNodeBase (src: RTTI); its default constructor is CombatBehaviorTreeNode_ctor.
class CombatBehaviorTreeCreateContextNodeBase_CombatBehaviorTreeNode_ctor
{
public:
    CombatBehaviorTreeCreateContextNodeBase_CombatBehaviorTreeNode_ctor() throw();
    virtual ~CombatBehaviorTreeCreateContextNodeBase_CombatBehaviorTreeNode_ctor();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* memory);

    char pad08[0x28 - 0x8];
};

// Template names from RTTI (vtable of the conditional node).
class ActorBase1 { public: virtual void a0(); };
class ActorBase2 { public: virtual void b0(); };

template <class Context, class Function>
class CombatBehaviorMemberFunc
{
public:
    Function function;
};

template <class Expression>
class CombatBehaviorTreeConditionalNode : public CombatBehaviorTreeCreateContextNodeBase_CombatBehaviorTreeNode_ctor
{
public:
    CombatBehaviorTreeConditionalNode(const Expression& expression, bool negate) : expression(expression), negate(negate) {}
    virtual ~CombatBehaviorTreeConditionalNode();

    Expression expression;   // 0x28
    bool negate;             // 0x38
};

typedef CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const> > ActorExpression;

CombatBehaviorTreeConditionalNode<ActorExpression>* CombatBehaviorTree_CreateConditionalNode_CombatBehaviorMemberFunc_Actor(const ActorExpression& arCondition, bool abFail)
{
    return new CombatBehaviorTreeConditionalNode<ActorExpression>(arCondition, abFail);
}
}   // namespace ns_CombatBehaviorTree_CreateConditionalNode_CombatBehaviorMemberFunc_Actor

// @f4 0x141140a70  game/ai/combat/CombatBehaviorTree.inl:178
namespace ns_CombatBehaviorTree_CreateConditionalNode_CombatBehaviorContextFlee {
// Heap that node allocations come from, and its initialisation flag.
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern char CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorContextFlee;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint32_t size, uint32_t alignment, bool clear);
void CombatBehaviorTreeNode_ctor(void* node);

// Node with a vtable, a 64-bit value and a flag byte, 0x38 bytes.
struct TreeNode {
    void* vtable;
    void* Name;
    void* pParent;
    void* pChildArray;
    void* field_20;
    uint64_t value;
    bool flag;
};

static inline void* AllocateFromHeap(uint32_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

// Allocates a node, constructs its base, and stores the flag and a copy of the source value.
TreeNode* CombatBehaviorTree_CreateConditionalNode_CombatBehaviorContextFlee(const uint64_t* arCondition, bool abFail)
{
    TreeNode* node = static_cast<TreeNode*>(AllocateFromHeap(0x38));
    if (node != 0) {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = &CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorContextFlee;
        node->value = *arCondition;
        node->flag = abFail;
        return node;
    }
    return 0;
}
}   // namespace ns_CombatBehaviorTree_CreateConditionalNode_CombatBehaviorContextFlee

// @f4 0x141140b00  game/ai/combat/CombatBehaviorTree.inl:186
namespace ns_CombatBehaviorTree_CreateContext_CombatBehaviorContextFlee {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* Name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* pParent; // 10
    void* pChildArray;                 // 18
    uint32_t uiChildCount;            // 20
};

// src: RTTI

// src: RTTI
class CombatBehaviorContextFlee;

// src: RTTI
template <class Context>
class CombatBehaviorTreeCreateContextNode : public CombatBehaviorTreeNode {
public:
    virtual ~CombatBehaviorTreeCreateContextNode();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node that creates the combat context)
template <class Context>
CombatBehaviorTreeNode* CombatBehaviorTreeCreateContextNode<Context>::Create()
{
    return new CombatBehaviorTreeCreateContextNode<Context>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeCreateContextNode<CombatBehaviorContextFlee>::Create();
}   // namespace ns_CombatBehaviorTree_CreateContext_CombatBehaviorContextFlee

// @f4 0x141140b70  game/ai/combat/CombatBehaviorTree.inl:186
namespace ns_CombatBehaviorTree_CreateContext_CombatBehaviorContextHide {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* Name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* pParent; // 10
    void* pChildArray;                 // 18
    uint32_t uiChildCount;            // 20
};

// src: RTTI

// src: RTTI
class CombatBehaviorContextHide;

// src: RTTI
template <class Context>
class CombatBehaviorTreeCreateContextNode : public CombatBehaviorTreeNode {
public:
    virtual ~CombatBehaviorTreeCreateContextNode();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node that creates the combat context)
template <class Context>
CombatBehaviorTreeNode* CombatBehaviorTreeCreateContextNode<Context>::Create()
{
    return new CombatBehaviorTreeCreateContextNode<Context>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeCreateContextNode<CombatBehaviorContextHide>::Create();
}   // namespace ns_CombatBehaviorTree_CreateContext_CombatBehaviorContextHide

// @f4 0x141140d20  game/ai/combat/CombatPathUtilities.h:59
namespace ns_CombatPathUtilities_CreateGenericPath_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyStandard {
struct CombatCoverSearch;
struct NiRefObject;
struct CombatPathingRequest;

class CombatNavmeshSearch;
struct CombatPathingGoalPolicyFindCover
{
    CombatNavmeshSearch* pSearch;
    CombatCoverSearch* spCoverSearch;
};

struct CombatCoverSearch
{
    uint8_t pad0[0x8];
    volatile long m_uiRefCount;
};

class CombatPathingRequest;
struct CombatPathingSearchPolicyStandard
{
    CombatNavmeshSearch* pSearch;
    CombatPathingRequest* pRequest;
    void* m10;
};

struct NiRefObject
{
    virtual void vf0();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

struct CombatPathingRequest
{
    virtual void vf0(int);
    volatile long uiRefCount;
};

struct CombatPathRequestGeneric
{
    CombatPathingRequest* spRequest;
    void* GoalData_pSearch;
    NiRefObject* GoalData_spCoverSearch;
    void* SearchData_pSearch;
    void* SearchData_pRequest;
    void* m28;
};

struct StackObj68
{
};

struct CombatFlagsT
{
    __int64 Flags;
};

extern "C" void* CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFindCover(void*, void*, void*, CombatFlagsT);

void* CombatPathUtilities_CreateGenericPath_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyStandard(void* apActor, CombatPathingGoalPolicyFindCover* arGoalPolicy, CombatPathingSearchPolicyStandard* arSearchPolicy, CombatFlagsT aParameters)
{
    CombatPathRequestGeneric request;
    StackObj68 destination;

    request.spRequest = 0;
    request.GoalData_pSearch = arGoalPolicy->pSearch;

    NiRefObject* goalPtr = (NiRefObject *)(arGoalPolicy->spCoverSearch);
    if (goalPtr != 0)
    {
        _InterlockedIncrement(&goalPtr->m_uiRefCount);
    }
    request.GoalData_spCoverSearch = goalPtr;

    request.SearchData_pSearch = arSearchPolicy->pSearch;
    request.SearchData_pRequest = arSearchPolicy->pRequest;
    request.m28 = arSearchPolicy->m10;

    void* result = CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFindCover(apActor, &request, &destination, aParameters);

    if (request.GoalData_spCoverSearch != 0)
    {
        if (_InterlockedDecrement(&request.GoalData_spCoverSearch->m_uiRefCount) == 0)
        {
            request.GoalData_spCoverSearch->DeleteThis();
        }
    }

    if (request.spRequest != 0)
    {
        if (_InterlockedDecrement(&request.spRequest->uiRefCount) == 0)
        {
            request.spRequest->vf0(1);
        }
    }

    return result;
}
}   // namespace ns_CombatPathUtilities_CreateGenericPath_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyStandard

// @f4 0x141140dd0  game/ai/combat/CombatPathUtilities.inl:19
namespace ns_CombatPathUtilities_CreateGenericPath_CombatPathingGoalPolicyFindCover_CombatPathDestinationNone {
struct CombatPathingGoalPolicyFindCover;
struct CombatCoverSearch;
struct CombatPathingSearchPolicyStandard;
struct NiRefObject;
struct CombatPathingRequest;

class CombatNavmeshSearch;
struct CombatPathingGoalPolicyFindCover
{
    CombatNavmeshSearch* pSearch; // +0x0
    CombatCoverSearch* spCoverSearch_m_pObject; // +0x8
};

struct CombatCoverSearch
{
    uint8_t pad0[0x8];
    int m_uiRefCount; // +0x8
};

class CombatPathingRequest;
struct CombatPathingSearchPolicyStandard
{
    CombatNavmeshSearch* pSearch; // +0x0
    CombatPathingRequest* pRequest; // +0x8
    void* m10; // +0x10
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};

struct CombatPathingRequest
{
    virtual void* vf0(int);
    int uiRefCount; // +0x8
};

struct CombatPathRequestGeneric
{
    CombatPathingRequest* spRequest; // +0x0
    void* GoalData_pSearch; // +0x8
    NiRefObject* GoalData_spCoverSearch; // +0x10
    void* SearchData_pSearch; // +0x18
    void* SearchData_pRequest; // +0x20
    void* m28; // +0x28
};


void* CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFindCover(void*, void*, void*, void*);

void* CombatPathUtilities_CreateGenericPath_CombatPathingGoalPolicyFindCover_CombatPathDestinationNone(void* apActor, CombatPathingGoalPolicyFindCover* arGoalPolicy, CombatPathingSearchPolicyStandard* arSearchPolicy, void* arDestination, void* aParameters)
{
    CombatPathRequestGeneric tmp;
    void* value = arGoalPolicy->pSearch;
    tmp.spRequest = 0;
    tmp.GoalData_pSearch = value;
    void* value3 = arGoalPolicy->spCoverSearch_m_pObject;
    if (arGoalPolicy->spCoverSearch_m_pObject != 0)
    {
        void* value2 = arGoalPolicy->spCoverSearch_m_pObject;
        _InterlockedIncrement((long*)&arGoalPolicy->spCoverSearch_m_pObject->m_uiRefCount);
        value3 = value2;
    }
    tmp.GoalData_spCoverSearch = (NiRefObject*)value3;
    tmp.SearchData_pSearch = arSearchPolicy->pSearch;
    tmp.SearchData_pRequest = arSearchPolicy->pRequest;
    tmp.m28 = arSearchPolicy->m10;
    void* result = CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFindCover(apActor, &tmp, arDestination, aParameters);
    if (tmp.GoalData_spCoverSearch != 0)
    {
        if (_InterlockedDecrement((long*)&tmp.GoalData_spCoverSearch->m_uiRefCount) == 0)
        {
            tmp.GoalData_spCoverSearch->DeleteThis();
        }
    }
    if (tmp.spRequest != 0)
    {
        if (_InterlockedDecrement((long*)&tmp.spRequest->uiRefCount) == 0)
        {
            tmp.spRequest->vf0(1);
        }
    }
    return result;
}
}   // namespace ns_CombatPathUtilities_CreateGenericPath_CombatPathingGoalPolicyFindCover_CombatPathDestinationNone

// @f4 0x141140e80  game/ai/combat/CombatPathUtilities.h:56
namespace ns_CombatPathUtilities_CreateGenericPath_CombatPathingGoalPolicyFlee {
struct Flags {
    int64_t val;
};

struct CombatPathingRequest {
    virtual void Destroy(uint32_t flags);
    long uiRefCount;
};

struct BSTSmartPointer_CombatPathingRequest {
    CombatPathingRequest* pPtr;
    BSTSmartPointer_CombatPathingRequest() : pPtr(0) {}
    ~BSTSmartPointer_CombatPathingRequest() {
        if (pPtr && _InterlockedDecrement(&pPtr->uiRefCount) == 0) {
            pPtr->Destroy(1);
        }
    }
};

struct RefObj2 {
    virtual void V0();
    virtual void ReleaseThis();
    long refCount;
};

struct SmartPtr2 {
    RefObj2* ptr;
    SmartPtr2(const SmartPtr2& o) {
        RefObj2* p = o.ptr;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        ptr = p;
    }
    ~SmartPtr2() {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            ptr->ReleaseThis();
        }
    }
};

struct CombatPathingSearchPolicyStandard {
    uint64_t pSearch;
    uint64_t pRequest;
    uint32_t f0;
    uint8_t bCanFloat;
    CombatPathingSearchPolicyStandard() : pSearch(0), pRequest(0), f0(0x10000), bCanFloat(0) {}
};

struct DestNone {
    DestNone() {}
};

struct CombatPathingGoalPolicyFlee {
    uint64_t pSearch;
    float Location_x, Location_y, Location_z, fMinDistance;
    CombatPathingGoalPolicyFlee(const CombatPathingGoalPolicyFlee& o) : pSearch(o.pSearch), Location_x(o.Location_x), Location_y(o.Location_y), Location_z(o.Location_z), fMinDistance(o.fMinDistance) {}
};
struct CombatPathRequestGeneric {
    BSTSmartPointer_CombatPathingRequest spRequest;
    CombatPathingGoalPolicyFlee GoalData;
    CombatPathingSearchPolicyStandard SearchData;
    CombatPathRequestGeneric(const CombatPathingGoalPolicyFlee& g, const CombatPathingSearchPolicyStandard& s) : spRequest(), GoalData(g), SearchData(s) {}
};
extern "C" void* CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFlee(void* actor, const CombatPathRequestGeneric& req, const DestNone& dest, Flags flags);
// src: PC_PDB_2019 0x141140e80
void* CombatPathUtilities_CreateGenericPath_CombatPathingGoalPolicyFlee(void* apActor, const CombatPathingGoalPolicyFlee& arGoalPolicy, Flags aParameters) {
    CombatPathRequestGeneric req(arGoalPolicy, CombatPathingSearchPolicyStandard());
    return CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFlee(apActor, req, DestNone(), aParameters);
}
}   // namespace ns_CombatPathUtilities_CreateGenericPath_CombatPathingGoalPolicyFlee

// @f4 0x141140f20  game/ai/combat/CombatPathUtilities.h:59
namespace ns_CombatPathUtilities_CreateGenericPath_CombatPathingGoalPolicyFlee_CombatPathingSearchPolicyStandard {
struct CombatPathingRequest {
    virtual void Destroy(uint32_t flags);
    long uiRefCount;
};

struct BSTSmartPointer_CombatPathingRequest {
    CombatPathingRequest* pPtr;
    BSTSmartPointer_CombatPathingRequest() : pPtr(0) {}
    ~BSTSmartPointer_CombatPathingRequest() {
        if (pPtr && _InterlockedDecrement(&pPtr->uiRefCount) == 0) {
            pPtr->Destroy(1);
        }
    }
};


struct CombatPathRequestGeneric {
    BSTSmartPointer_CombatPathingRequest spRequest;
    CombatPathingGoalPolicyFlee GoalData;
    CombatPathingSearchPolicyStandard SearchData;

    CombatPathRequestGeneric(const CombatPathingGoalPolicyFlee& g, const CombatPathingSearchPolicyStandard& s)
        : spRequest(), GoalData(g), SearchData(s) {}
};

struct DestNone {
};

extern "C" {
void* CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFlee(void* actor, const CombatPathRequestGeneric& req, const DestNone& dest, int64_t flags);
}

// src: PC_PDB_2019 0x141140f20
void* CombatPathUtilities_CreateGenericPath_CombatPathingGoalPolicyFlee_CombatPathingSearchPolicyStandard(void* apActor, const CombatPathingGoalPolicyFlee& goal, const CombatPathingSearchPolicyStandard& arSearchPolicy, int64_t aParameters) {
    CombatPathRequestGeneric req(goal, arSearchPolicy);
    DestNone dest;
    return CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFlee(apActor, req, dest, aParameters);
}
}   // namespace ns_CombatPathUtilities_CreateGenericPath_CombatPathingGoalPolicyFlee_CombatPathingSearchPolicyStandard

// @f4 0x141140fc0  game/ai/combat/CombatPathUtilities.inl:19
namespace ns_CombatPathUtilities_CreateGenericPath_CombatPathingGoalPolicyFlee_CombatPathDestinationNone {
class CombatPath;

template <typename T>
class CombatFlagsT;

template <>
class CombatFlagsT<__int64>
{
public:
    __int64 value;
};

class CombatPathUtilities
{
public:
    static CombatPath* CreateGenericPath(Actor* apActor, const CombatPathingGoalPolicyFlee& arGoalPolicy,
                                         const CombatPathingSearchPolicyStandard& arSearchPolicy,
                                         const CombatPathDestinationNone& arDestination,
                                         CombatFlagsT<__int64> aParameters);
};

class NiRefObject
{
public:
    virtual void DeleteThis(uint32_t free);

    volatile long refCount;
};

struct CombatPathingGoalPolicyFleeData
{
    uint64_t pSearch;
    float Location_x;
    float Location_y;
    float Location_z;
    float fMinDistance;
};

struct CombatPathingSearchPolicyStandardData
{
    uint64_t q00;
    uint64_t q08;
    uint64_t q10;
};

struct LocalCombatPathRequestGeneric
{
    LocalCombatPathRequestGeneric(const CombatPathingGoalPolicyFleeData& goal,
                                       const CombatPathingSearchPolicyStandardData& search)
        : result(NULL)
    {
        goalData.pSearch = goal.pSearch;
        goalData.Location_x = goal.Location_x;
        goalData.Location_y = goal.Location_y;
        goalData.Location_z = goal.Location_z;
        goalData.fMinDistance = goal.fMinDistance;
        searchData.q00 = search.q00;
        searchData.q08 = search.q08;
        searchData.q10 = search.q10;
    }

    ~LocalCombatPathRequestGeneric()
    {
        if (result && _InterlockedDecrement(&result->refCount) == 0)
            result->DeleteThis(1);
    }

    NiRefObject* result;
    CombatPathingGoalPolicyFleeData goalData;
    CombatPathingSearchPolicyStandardData searchData;
};

CombatPath* CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFlee(Actor* owner, const LocalCombatPathRequestGeneric& request,
                          const CombatPathDestinationNone& destination, CombatFlagsT<__int64> parameters) throw();

// src: PC_PDB_2019 0x141140fc0
CombatPath* CombatPathUtilities::CreateGenericPath(Actor* apActor, const CombatPathingGoalPolicyFlee& arGoalPolicy,
                                                   const CombatPathingSearchPolicyStandard& arSearchPolicy,
                                                   const CombatPathDestinationNone& arDestination,
                                                   CombatFlagsT<__int64> aParameters)
{
    LocalCombatPathRequestGeneric request(
        *reinterpret_cast<const CombatPathingGoalPolicyFleeData*>(&arGoalPolicy),
        *reinterpret_cast<const CombatPathingSearchPolicyStandardData*>(&arSearchPolicy));
    return CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyFlee(apActor, request, arDestination, aParameters);
}
}   // namespace ns_CombatPathUtilities_CreateGenericPath_CombatPathingGoalPolicyFlee_CombatPathDestinationNone

// @f4 0x141141060  game/ai/combat/CombatBehaviorTree.inl:109
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorEnableBlackboardFlag {
struct Node {
    void* vtable;
    uint8_t field_08[0x20];
    uint64_t field_28;
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern char CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorEnableBlackboardFlag;

extern void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool flag);
extern void MemoryManager_UpdateInitState(void* heap, void* state);
extern void CombatBehaviorTreeNode_ctor(Node* node);

// Allocates and constructs a node holding a copy of the source value.
Node* CombatBehaviorTree_CreateObject_CombatBehaviorEnableBlackboardFlag(uint64_t* arData1)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Node* node = static_cast<Node*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x30, 0, false));
    if (node != 0) {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = &CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorEnableBlackboardFlag;
        node->field_28 = *arData1;
        return node;
    }
    return 0;
}
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorEnableBlackboardFlag

// @f4 0x1411410e0  game/ai/combat/CombatBehaviorTree.inl:119
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorFaceAngle_float_bool {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();

class CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() throw();
    virtual void Unk00();

    void* operator new(size_t size) throw() {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
    }

    void* name;
    CombatBehaviorTreeNode* parent;
    CombatBehaviorTreeNode** children;
    uint32_t childCount;
    uint32_t childCapacity;
};

class CombatBehaviorFaceAngle;

template <class T, class A, class B>
class CombatBehaviorTreeNodeObject2 : public CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNodeObject2(const A& a, const B& b) : arg1(a), arg2(b) {}
    virtual void Unk00();
    A arg1;
    B arg2;
};

CombatBehaviorTreeNode* CombatBehaviorTree_CreateObject_CombatBehaviorFaceAngle_float_bool(const float* arData1, const bool* arData2)
{
    return new CombatBehaviorTreeNodeObject2<CombatBehaviorFaceAngle, float, bool>(*arData1, *arData2);
}
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorFaceAngle_float_bool

// @f4 0x141141170  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorFlee {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* Name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* pParent; // 10
    void* pChildArray;                 // 18
    uint32_t uiChildCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorFlee;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorFlee>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorFlee

// @f4 0x1411411e0  game/ai/combat/CombatBehaviorTree.inl:109
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorFlee_float {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
// Vtable of CombatBehaviorTreeNodeObject1<CombatBehaviorIdle, float>.
extern char CombatBehaviorTreeNodeObject1_CombatBehaviorFlee_float_vftable;

// A behaviour-tree node: its vtable and the value copied from the caller.
struct CombatBehaviorTreeNode {
    const void* vtable;
    uint8_t gap_08[0x20];
    uint32_t value;
};

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint32_t size, uint32_t alignment, bool aligned);
void CombatBehaviorTreeNode_ctor(CombatBehaviorTreeNode* node);

// Allocates a 0x30-byte node, runs the base initialiser on it, installs the node's vtable and copies a value.
CombatBehaviorTreeNode* CombatBehaviorTree_CreateObject_CombatBehaviorFlee_float(const uint32_t* arData1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    CombatBehaviorTreeNode* node = static_cast<CombatBehaviorTreeNode*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x30, 0, false));
    if (node != 0)
    {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = &CombatBehaviorTreeNodeObject1_CombatBehaviorFlee_float_vftable;
        node->value = *arData1;
        return node;
    }

    return 0;
}
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorFlee_float

// @f4 0x141141260  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorFleeThroughDoor {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* Name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* pParent; // 10
    void* pChildArray;                 // 18
    uint32_t uiChildCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorFleeThroughDoor;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorFleeThroughDoor>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorFleeThroughDoor

// @f4 0x1411412d0  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorFleeToAlly {
extern unsigned MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern const unsigned char CombatBehaviorTreeNodeObject_CombatBehaviorFleeToAlly_vftable[];

extern void MemoryManager_UpdateInitState(unsigned char* cbuffer, unsigned* initFence);
extern void* MemoryManager_Allocate(unsigned char* cbuffer, unsigned int size, int arg3, bool arg4);
extern void CombatBehaviorTreeNode_ctor(void* node);

// CombatBehaviorTree::CreateObject<CombatBehaviorFleeToAlly>  // src: PDB 1.10.155
void* CombatBehaviorTree_CreateObject_CombatBehaviorFleeToAlly()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* node = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x28, 0, false);
    if (node != nullptr)
    {
        CombatBehaviorTreeNode_ctor(node);
        *reinterpret_cast<const unsigned char**>(node) = CombatBehaviorTreeNodeObject_CombatBehaviorFleeToAlly_vftable;
        return node;
    }
    return nullptr;
}
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorFleeToAlly

// @f4 0x141141340  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorFleeToCover {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* Name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* pParent; // 10
    void* pChildArray;                 // 18
    uint32_t uiChildCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorFleeToCover;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorFleeToCover>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorFleeToCover

// @f4 0x1411413b0  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorForceSuccess {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* Name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* pParent; // 10
    void* pChildArray;                 // 18
    uint32_t uiChildCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorForceSuccess;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorForceSuccess>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorForceSuccess

// @f4 0x141141420  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorHide {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* Name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* pParent; // 10
    void* pChildArray;                 // 18
    uint32_t uiChildCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorHide;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorHide>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorHide

// @f4 0x141141490  game/ai/combat/CombatBehaviorTree.inl:119
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorMoveToReference {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern char CombatBehaviorTreeNodeObject2_vftable_CombatBehaviorMoveToReference[];
void CombatBehaviorTreeNode_ctor(void*);
void MemoryManager_UpdateInitState(void*, void*);
void* MemoryManager_Allocate(void*, size_t, int, bool);

void* CombatBehaviorTree_CreateObject_CombatBehaviorMoveToReference(void* arData1, void* arData2, int apArg3)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* rbx = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x38, 0, false);
    if (rbx)
    {
        CombatBehaviorTreeNode_ctor(rbx);
        *(void**)rbx = CombatBehaviorTreeNodeObject2_vftable_CombatBehaviorMoveToReference;
        *(void**)((char*)rbx + 0x28) = *(void**)arData1;
        *(int*)((char*)rbx + 0x30) = *(int*)arData2;
        return rbx;
    }
    return rbx;
}
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorMoveToReference

// @f4 0x141141520  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorPanic {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* Name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* pParent; // 10
    void* pChildArray;                 // 18
    uint32_t uiChildCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorPanic;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorPanic>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorPanic

// @f4 0x141141590  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorTrackTarget {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* Name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* pParent; // 10
    void* pChildArray;                 // 18
    uint32_t uiChildCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorTrackTarget;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorTrackTarget>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorTrackTarget

// @f4 0x141141600  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorContextFlee {
// src: PC_PDB_2019 0x141141600

class CombatStaticBlackboardMemberBase {
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void Destroy(void* apObject);

    uint64_t pad08;
    uint32_t uiOffset;
};

struct CombatStaticBlackboardMemberArray {
    CombatStaticBlackboardMemberBase** MemberArray_pBuffer;
    uint64_t pad08;
    uint32_t MemberArray_iSize;
    uint32_t pad14;
    uint32_t uiMemberSize;
};

extern CombatStaticBlackboardMemberArray* BSTSingletonImplicit_QInstance_CombatBehaviorContextFlee();

class CombatBehaviorStack {
public:
    uint8_t* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;

    void Deallocate();
};

void CombatBehaviorStack::Deallocate() {
    uint32_t uiobjectSize = ((BSTSingletonImplicit_QInstance_CombatBehaviorContextFlee()->uiMemberSize + 3u) & ~3u) + 4u;
    uint8_t* pBase = pBuffer + (uiSize - uiobjectSize);

    CombatStaticBlackboardMemberArray* pMembers = BSTSingletonImplicit_QInstance_CombatBehaviorContextFlee();
    if (pMembers->MemberArray_iSize != 0) {
        for (uint32_t i = 0; i < pMembers->MemberArray_iSize; ++i) {
            CombatStaticBlackboardMemberBase* pMember = pMembers->MemberArray_pBuffer[i];
            pMember->Destroy(pBase + pMember->uiOffset);
        }
    }

    uiSize -= (uiobjectSize + 3u) & ~3u;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorContextFlee

// @f4 0x141141690  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorContextHide {
// src: PC_PDB_2019 0x141141690

struct CombatStaticBlackboardMemberArray
{
    void** MemberArray_pBuffer;       // 0x00
    uint32_t MemberArray_iAllocSize;    // 0x08
    uint32_t unk0C;    // 0x0C
    uint32_t MemberArray_iSize;    // 0x10
    uint32_t unk14;    // 0x14
    uint32_t uiMemberSize;     // 0x18
};

CombatStaticBlackboardMemberArray* GetSingletonArray();

class CombatBehaviorContext
{
public:
    virtual void Unk0();
    virtual void Unk1();
    virtual void Unk2();
    virtual void Unk3();
    virtual void Relocate(void* address);

    uint32_t unk08;    // 0x08
    uint32_t unk0C;    // 0x0C
    uint32_t unk10;    // 0x10
};

class CombatBehaviorStack
{
public:
    void* pBuffer;      // 0x00
    uint32_t uiBufferSize;    // 0x08
    uint32_t uiSize;   // 0x0C

    template <class T>
    void Deallocate();
};


template <class T>
void CombatBehaviorStack::Deallocate()
{
    uint32_t uiobjectSize = ((GetSingletonArray()->uiMemberSize + 3) & 0xFFFFFFFC) + 0x20;
    char* base = static_cast<char*>(pBuffer) + (uiSize - uiobjectSize);

    CombatStaticBlackboardMemberArray* array = GetSingletonArray();
    if (array->MemberArray_iSize != 0)
    {
        for (uint32_t i = 0; i < array->MemberArray_iSize; ++i)
        {
            CombatBehaviorContext* context = static_cast<CombatBehaviorContext*>(array->MemberArray_pBuffer[i]);
            context->Relocate(base + context->unk10);
        }
    }

    uiSize -= (uiobjectSize + 3) & 0xFFFFFFFC;
}

template void CombatBehaviorStack::Deallocate<CombatBehaviorContextHide>();
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorContextHide

// @f4 0x141141730  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorFaceAngle {
extern "C" {
    void CombatBehaviorFaceAngle_dtor(void* param);
}

struct CombatBehaviorStack {
    void* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
    void Deallocate();
};

void CombatBehaviorStack::Deallocate() {
    uint32_t val = uiSize;
    val -= 0x10;

    void* base = pBuffer;
    void* param = (uint8_t*)base + val;

    CombatBehaviorFaceAngle_dtor(param);

    uiSize -= 0x10;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorFaceAngle

// @f4 0x141141760  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorFlee {
struct CombatBehaviorStack;
struct Object2;
struct NiRefObject;
struct Object4;

struct CombatBehaviorStack
{
    void* pBuffer; // +0x0
    uint8_t pad8[0x4];
    int uiSize; // +0xc
    void Deallocate();
};

struct Object2
{
    Object4* m0; // +0x0
    NiRefObject* m8; // +0x8
};

struct NiRefObject
{
    virtual void vf0();
    virtual void DeleteThis();
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

void CombatBehaviorStack::Deallocate()
{
    Object2* sub = (Object2*)((uint8_t*)pBuffer + ((unsigned __int64)(unsigned int)(uiSize - 0x18)));
    if (sub->m8 != 0)
    {
        NiRefObject* value2 = sub->m8;
        long count0 = _InterlockedDecrement((long*)&sub->m8->m8);
        if (count0 == 0)
        {
            value2->DeleteThis();
        }
    }
    if (sub->m0 != 0)
    {
        Object4* value3 = sub->m0;
        if (_InterlockedDecrement((long*)&sub->m0->m8) == 0)
        {
            value3->vf1();
        }
    }
    uiSize += -0x18;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorFlee

// @f4 0x1411417c0  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorFleeThroughDoor {
// A reference-counted object that removes itself when its last reference goes.
struct NiRefObject {
    long m_uiRefCount;
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;

    // Drops one reference; returns the decremented count.
    long DecRefCount() {
        long count = _InterlockedDecrement(&m_uiRefCount);
        return count;
    }
};

// Releases one reference; the object deletes itself when the count reaches zero.
static void ReleaseObject(NiRefObject* object) {
    if (object) {
        long count = object->DecRefCount();
        if (count == 0)
            object->DeleteThis();
    }
}

struct StackRecord {
    NiRefObject* first;
    NiRefObject* second;
};

// Byte-addressed stack of 16-byte records.
struct CombatBehaviorStack {
    char* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
    void Deallocate();
};

// Pops the last record from a byte-counted stack, releasing the two objects it
// holds, then drops the stack's used byte count.
void CombatBehaviorStack::Deallocate() {
    StackRecord* record = (StackRecord*)(pBuffer + (uiSize - 16));
    ReleaseObject(record->second);
    ReleaseObject(record->first);
    uiSize -= 16;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorFleeThroughDoor

// @f4 0x141141820  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorFleeToAlly {
// A reference-counted object that removes itself when its last reference goes.
struct NiRefObject {
    long m_uiRefCount;
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;

    // Drops one reference; returns the decremented count.
    long DecRefCount() {
        long count = _InterlockedDecrement(&m_uiRefCount);
        return count;
    }
};

// Releases one reference; the object deletes itself when the count reaches zero.
static void ReleaseObject(NiRefObject* object) {
    if (object) {
        long count = object->DecRefCount();
        if (count == 0)
            object->DeleteThis();
    }
}

struct StackRecord {
    NiRefObject* first;
    NiRefObject* second;
};

// Byte-addressed stack of 16-byte records.
struct CombatBehaviorStack {
    char* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
    void Deallocate();
};

// Pops the last record from a byte-counted stack, releasing the two objects it
// holds, then drops the stack's used byte count.
void CombatBehaviorStack::Deallocate() {
    StackRecord* record = (StackRecord*)(pBuffer + (uiSize - 16));
    ReleaseObject(record->second);
    ReleaseObject(record->first);
    uiSize -= 16;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorFleeToAlly

// @f4 0x141141880  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorFleeToCover {
// src: reasoned name. A 0x28-byte element of a byte stack; 0x1408634b0 destroys one.
struct StackElement {
    char bytes[0x28];

    void CombatBehaviorFleeToCover_dtor();
};

// src: PDB 1.10.155 (name). A byte stack: the block at +0 and the used size in bytes at +0xc.
struct CombatBehaviorStack {
    char* pBuffer;     // 00
    uint32_t uiBufferSize;  // 08
    uint32_t uiSize;   // 0c
    void Deallocate();
};

// src: PDB 1.10.155 (name) (one instance of a stack pop template). Destroys the top 0x28-byte element and pops it.
void CombatBehaviorStack::Deallocate()
{
    reinterpret_cast<StackElement*>(pBuffer + (uiSize - 0x28))->CombatBehaviorFleeToCover_dtor();
    uiSize -= 0x28;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorFleeToCover

// @f4 0x1411418d0  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorMoveToReference {
extern "C" {
    void CombatBehaviorFollowPath_dtor(void* param);
}

void CombatBehaviorStack_Deallocate_CombatBehaviorMoveToReference(CombatBehaviorStack* self) {
    uint32_t* field_ptr = (uint32_t*)((uint8_t*)self + 0xC);
    uint32_t val = *field_ptr;
    void* base_ptr = self->pBuffer;
    void* target_ptr = (void*)((uint8_t*)base_ptr + (uintptr_t)(val - 8));
    CombatBehaviorFollowPath_dtor(target_ptr);
    *field_ptr -= 8;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorMoveToReference

// @f4 0x141141910  game/ai/combat/CombatBehaviorStack.inl:138
extern "C" {
    void CombatBehaviorTrackTarget_dtor(void* param);
}

void CombatBehaviorStack_Deallocate_CombatBehaviorTrackTarget(CombatBehaviorStack* self) {
    uint32_t* field_ptr = (uint32_t*)((uint8_t*)self + 0xC);
    uint32_t val = *field_ptr;
    void* base_ptr = self->pBuffer;
    void* target_ptr = (void*)((uint8_t*)base_ptr + (uintptr_t)(val - 8));
    CombatBehaviorTrackTarget_dtor(target_ptr);
    *field_ptr -= 8;
}

// @f4 0x141141940  game/ai/combat/CombatBehaviorTree.inl:160
namespace ns_CombatBehaviorTree_EvaluateFunction_CombatBehaviorContextFlee {
struct Node {
    void* vtable;
    uint8_t field_08[0x20];
    uint64_t field_28;
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern char CombatBehaviorTreeNodeEvaluateFunction_vftable_CombatBehaviorContextFlee;

extern void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool flag);
extern void MemoryManager_UpdateInitState(void* heap, void* state);
extern void CombatBehaviorTreeNode_ctor(Node* node);

// Allocates and constructs a node holding a copy of the source value.
Node* CombatBehaviorTree_EvaluateFunction_CombatBehaviorContextFlee(uint64_t* arFunction)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Node* node = static_cast<Node*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x30, 0, false));
    if (node != 0) {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = &CombatBehaviorTreeNodeEvaluateFunction_vftable_CombatBehaviorContextFlee;
        node->field_28 = *arFunction;
        return node;
    }
    return 0;
}
}   // namespace ns_CombatBehaviorTree_EvaluateFunction_CombatBehaviorContextFlee

// @f4 0x1411419c0  game/ai/combat/CombatBehaviorTree.inl:160
namespace ns_CombatBehaviorTree_EvaluateFunction_CombatState {
struct Node {
    void* vtable;
    uint8_t field_08[0x20];
    uint64_t field_28;
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern char CombatBehaviorTreeNodeEvaluateFunction_vftable_CombatState;

extern void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool flag);
extern void MemoryManager_UpdateInitState(void* heap, void* state);
extern void CombatBehaviorTreeNode_ctor(Node* node);

// Allocates and constructs a node holding a copy of the source value.
Node* CombatBehaviorTree_EvaluateFunction_CombatState(uint64_t* arFunction)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Node* node = static_cast<Node*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x30, 0, false));
    if (node != 0) {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = &CombatBehaviorTreeNodeEvaluateFunction_vftable_CombatState;
        node->field_28 = *arFunction;
        return node;
    }
    return 0;
}
}   // namespace ns_CombatBehaviorTree_EvaluateFunction_CombatState

// @f4 0x141141a40  game/ai/combat/CombatBehaviorTree.inl:160
namespace ns_CombatBehaviorTree_EvaluateFunction_CombatBehaviorUnaryExpression_CombatState {
struct Node {
    void* vtable;
    uint8_t field_08[0x20];
    uint64_t field_28;
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern char CombatBehaviorTreeNodeEvaluateFunction_vftable_CombatBehaviorUnaryExpression_CombatState;

extern void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool flag);
extern void MemoryManager_UpdateInitState(void* heap, void* state);
extern void CombatBehaviorTreeNode_ctor(Node* node);

// Allocates and constructs a node holding a copy of the source value.
Node* CombatBehaviorTree_EvaluateFunction_CombatBehaviorUnaryExpression_CombatState(uint64_t* arFunction)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Node* node = static_cast<Node*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x30, 0, false));
    if (node != 0) {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = &CombatBehaviorTreeNodeEvaluateFunction_vftable_CombatBehaviorUnaryExpression_CombatState;
        node->field_28 = *arFunction;
        return node;
    }
    return 0;
}
}   // namespace ns_CombatBehaviorTree_EvaluateFunction_CombatBehaviorUnaryExpression_CombatState

// @f4 0x141141ac0  bscore/bstarrayalg.h:197
namespace ns_Find_lambda_8f8e5b62 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindWordKeyAt8Stride18FromIndex(const BSTArrayHeapAllocator* arArray, const uint16_t* arValue, uint32_t aiStartIndex) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(arArray + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = aiStartIndex; i < base->size && result == UINT32_MAX; ++i) {
        const uint16_t* data = static_cast<const uint16_t*>(arArray->data);
        if (data[static_cast<size_t>(i) * 12 + 4] == *arValue) {
            result = i;
        }
    }
    return result;
}
}   // namespace ns_Find_lambda_8f8e5b62

// @f4 0x141141b10  bscore/bstarrayalg.h:197
namespace ns_Find_lambda_ef5577b9 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindWordKeyAt8Stride18FromIndex(const BSTArrayHeapAllocator* arArray, const uint16_t* arValue, uint32_t aiStartIndex) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(arArray + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = aiStartIndex; i < base->size && result == UINT32_MAX; ++i) {
        const uint16_t* data = static_cast<const uint16_t*>(arArray->data);
        if (data[static_cast<size_t>(i) * 12 + 4] == *arValue) {
            result = i;
        }
    }
    return result;
}
}   // namespace ns_Find_lambda_ef5577b9

// @f4 0x141141b60  bscore/bstarrayalg.h:197
namespace ns_Find_lambda_fe08fb75 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindWordKeyAt8Stride18FromIndex(const BSTArrayHeapAllocator* arArray, const uint16_t* arValue, uint32_t aiStartIndex) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(arArray + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = aiStartIndex; i < base->size && result == UINT32_MAX; ++i) {
        const uint16_t* data = static_cast<const uint16_t*>(arArray->data);
        if (data[static_cast<size_t>(i) * 12 + 4] == *arValue) {
            result = i;
        }
    }
    return result;
}
}   // namespace ns_Find_lambda_fe08fb75

// @f4 0x141141bb0  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_0a22a504 {
namespace BSContainer {
// What a for-each functor tells the loop.  src: modding community (Buffout 4 PDB)
enum ForEachResult {
    Stop = 0,
    Continue = 1
};
}

namespace CombatMathUtilities {

// A shape the combat code tests against: a type and flags, then the shape data.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned (0xA0 bytes, type at +2, flags at +3)
struct GenericShape {
    uint8_t pad00[2];
    uint8_t type;
    uint8_t inverted : 1;  // src: reasoned (the test passes when the result differs from this bit)
    uint8_t flagBits : 6;
    uint8_t disabled : 1;  // src: reasoned (skipped shapes have the top bit set)
    uint8_t pad04[0x9C];
};

// Tests one shape against another (one function for each pair of shape types).  src: reasoned
typedef bool (*ShapeTestFunction)(const GenericShape& a, const GenericShape& b);

}

// The shape test functions, indexed by the two shape types.  src: reasoned (a table of tables)
extern CombatMathUtilities::ShapeTestFunction** CombatMathUtilities_pCheckIntersectionFunctionArray;

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? localData : heapData; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

template <class T, class Allocator>
class BSTArray;

// _lambda_0a22a504e3995bfb4e102a10165be93d_: stops at the first tested shape whose test result equals its inverted bit (its type has no name in C++).
struct ShapeTest0a22a504e3995bfb4e102a10165be93d {
    const CombatMathUtilities::GenericShape& other;

    BSContainer::ForEachResult operator()(const CombatMathUtilities::GenericShape& shape) const
    {
        if (shape.disabled) {
            return BSContainer::Continue;
        }
        bool hit = CombatMathUtilities_pCheckIntersectionFunctionArray[shape.type][other.type](shape, other);
        if (hit != shape.inverted) {
            return BSContainer::Continue;
        }
        return BSContainer::Stop;
    }
};

// BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>
template <>
class BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> > : public BSTSmallArrayHeapAllocator<320> {
public:
    typedef CombatMathUtilities::GenericShape* iterator;

    iterator begin() { return size == 0 ? 0 : static_cast<iterator>(GetData()); }
    iterator end() { return size == 0 ? 0 : static_cast<iterator>(GetData()) + size; }

    // BSTArray<GenericShape, BSTSmallArrayHeapAllocator<320>>::ForEach<_lambda_0a22a504e3995bfb4e102a10165be93d_>
    // src: modding community (Buffout 4 PDB)
    template <class Functor>
    BSContainer::ForEachResult BSTArray_ForEach_lambda_0a22a504(Functor& functor);

    uint32_t size;
};

// Calls functor on each shape until it asks to stop.
template <>
BSContainer::ForEachResult BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >::BSTArray_ForEach_lambda_0a22a504<ShapeTest0a22a504e3995bfb4e102a10165be93d>(ShapeTest0a22a504e3995bfb4e102a10165be93d& functor)
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    iterator it = begin();
    iterator last = end();
    for (; it != last; ++it) {
        result = functor(*it);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_0a22a504

// @f4 0x141141c90  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_fd3956f0 {
namespace BSContainer {
// What a for-each functor tells the loop.  src: modding community (Buffout 4 PDB)
enum ForEachResult {
    Stop = 0,
    Continue = 1
};
}

namespace CombatMathUtilities {

// A shape the combat code tests against: a type and flags, then the shape data.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned (0xA0 bytes, type at +2, flags at +3)
struct GenericShape {
    uint8_t pad00[2];
    uint8_t type;
    uint8_t inverted : 1;  // src: reasoned (the test passes when the result differs from this bit)
    uint8_t flagBits : 6;
    uint8_t disabled : 1;  // src: reasoned (skipped shapes have the top bit set)
    uint8_t pad04[0x9C];
};

// Tests one shape against another (one function for each pair of shape types).  src: reasoned
typedef bool (*ShapeTestFunction)(const GenericShape& a, const GenericShape& b);

}

// The shape test functions, indexed by the two shape types.  src: reasoned (a table of tables)
extern CombatMathUtilities::ShapeTestFunction** CombatMathUtilities_pCheckIntersectionFunctionArray;

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? localData : heapData; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

template <class T, class Allocator>
class BSTArray;

// _lambda_fd3956f02be3b027d566347719b512f0_: stops at the first flagged shape whose test result differs from its inverted bit (its type has no name in C++).
struct ShapeTestfd3956f02be3b027d566347719b512f0 {
    const CombatMathUtilities::GenericShape& other;

    BSContainer::ForEachResult operator()(const CombatMathUtilities::GenericShape& shape) const
    {
        if (!shape.disabled) {
            return BSContainer::Continue;
        }
        bool hit = CombatMathUtilities_pCheckIntersectionFunctionArray[shape.type][other.type](shape, other);
        if (hit == shape.inverted) {
            return BSContainer::Continue;
        }
        return BSContainer::Stop;
    }
};

// BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>
template <>
class BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> > : public BSTSmallArrayHeapAllocator<320> {
public:
    typedef CombatMathUtilities::GenericShape* iterator;

    iterator begin() { return size == 0 ? 0 : static_cast<iterator>(GetData()); }
    iterator end() { return size == 0 ? 0 : static_cast<iterator>(GetData()) + size; }

    // BSTArray<GenericShape, BSTSmallArrayHeapAllocator<320>>::ForEach<_lambda_fd3956f02be3b027d566347719b512f0_>
    // src: modding community (Buffout 4 PDB)
    template <class Functor>
    BSContainer::ForEachResult BSTArray_ForEach_lambda_fd3956f0(Functor& functor);

    uint32_t size;
};

// Calls functor on each shape until it asks to stop.
template <>
BSContainer::ForEachResult BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >::BSTArray_ForEach_lambda_fd3956f0<ShapeTestfd3956f02be3b027d566347719b512f0>(ShapeTestfd3956f02be3b027d566347719b512f0& functor)
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    iterator it = begin();
    iterator last = end();
    for (; it != last; ++it) {
        result = functor(*it);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_fd3956f0

// @f4 0x141141d60  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_fe76fa17 {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot_lambda_8de94765_lambda_43bf79a3(void* element, void* first, void* second);

// Returns the failing test result, or 1 when every entry passed.
int BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_fe76fa17(PointerList* list, MatchContext* functor) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot_lambda_8de94765_lambda_43bf79a3(element, functor->first, functor->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_fe76fa17

// @f4 0x141141de0  shared/tesforms/character/BGSEquipSlot.h:126
namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_8de94765_lambda_43bf79a3 {
struct BGSEquipSlot;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    BGSEquipSlot** begin() const { return base.size == 0 ? 0 : static_cast<BGSEquipSlot**>(allocator.data); }
    BGSEquipSlot** end() const { return base.size == 0 ? 0 : static_cast<BGSEquipSlot**>(allocator.data) + base.size; }
};

struct BGSEquipSlot {
    void* field_00[4];
    ItemArray ParentSlotA;
    uint32_t uiFlags;
    uint32_t field_3c;
    Key* pConditionActorValue;

    bool IsNotFlagged() const { return ((~(uiFlags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t BGSEquipSlot_ForEachBaseSlot_lambda_8de94765_lambda_43bf79a3(BGSEquipSlot* list, void* arCheckSlotFunctor, Key** arFunctor)
{
    if (list->ParentSlotA.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (BGSEquipSlot* item : list->ParentSlotA) {
                result = BGSEquipSlot_ForEachBaseSlot_lambda_8de94765_lambda_43bf79a3(item, arCheckSlotFunctor, arFunctor);
                if (result != 1)
                    break;
            }
            return result;
        }
        return BSContainer::Continue;
    }
    return list->pConditionActorValue != *reinterpret_cast<Key**>(*arFunctor);
}
}   // namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_8de94765_lambda_43bf79a3

// @f4 0x141141fa0  shared/tesforms/world/BGSLoadedReferenceCollection.h:59
namespace ns_LoadedReferenceMap_ForEachRef_lambda_074c1d2b {
class LoadedReferenceMap;
class KeyTable;

void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void BSTScatterTableBase_ForEachImpl_lambda_6f261b38(KeyTable* table, const uintptr_t* key);

// src: reasoned name from protecting the key-table operation with a read lock.
void AccessLockedKeyTable(LoadedReferenceMap* collection, uintptr_t arFunctor)
{
    BSSpinLock* lock = reinterpret_cast<BSSpinLock*>(collection);
    BSReadWriteLock_LockForRead(lock);

    const uintptr_t requestedKey = arFunctor;
    KeyTable* table = reinterpret_cast<KeyTable*>(reinterpret_cast<unsigned char*>(collection) + 0x10);
    BSTScatterTableBase_ForEachImpl_lambda_6f261b38(table, &requestedKey);

    if (lock) {
        BSReadWriteLock_UnlockRead(lock);
    }
}
}   // namespace ns_LoadedReferenceMap_ForEachRef_lambda_074c1d2b

// @f4 0x141142000  game/ai/combat/CombatPathBuilder.inl:82
namespace ns_CombatPathBuilderUtilities_GetBuilderType_CombatPathingRequestGeneric_CombatPathingGoalPolicyFlee {
extern void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* hash, const char* string, int unk1, int unk2);
// "CombatPathBuilderStandard"
extern uint32_t CombatPathBuilderStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathBuilderStandard_GetClassType_uiclassType;
extern uint32_t CombatPathBuilderOpen_GetClassType_local_static_guard;
extern uint32_t CombatPathBuilderOpen_GetClassType_uiclassType;

// Path object flags at +0x144.  src: reasoned layout (bit tests)
struct CombatPath {
    uint8_t unk000[0x144];
    union {
        uint32_t flags;
        uint8_t lowFlags;
    };

    inline bool IsBuilt() const { return ((flags >> 1) & 1) != 0; }
    inline bool IsOpen() const { return (lowFlags & 1) != 0; }
};

__forceinline uint32_t GetStandardBuilderTypeId()
{
    if (!(CombatPathBuilderStandard_GetClassType_local_static_guard & 1)) {
        CombatPathBuilderStandard_GetClassType_local_static_guard |= 1;
        uint32_t hash;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&hash, "CombatPathBuilderStandard", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathBuilderStandard_GetClassType_uiclassType = hash;
    }
    return CombatPathBuilderStandard_GetClassType_uiclassType;
}

__forceinline uint32_t GetOpenBuilderTypeId()
{
    if (!(CombatPathBuilderOpen_GetClassType_local_static_guard & 1)) {
        CombatPathBuilderOpen_GetClassType_local_static_guard |= 1;
        uint32_t hash;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&hash, "CombatPathBuilderOpen", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathBuilderOpen_GetClassType_uiclassType = hash;
    }
    return CombatPathBuilderOpen_GetClassType_uiclassType;
}

// src: reasoned name (name hash of the path builder type the path uses: standard when both flag bits are set, else open)
uint32_t CombatPath_GetPathBuilderTypeId(CombatPath* path)
{
    bool built = path->IsBuilt();
    if (built && path->IsOpen())
        return GetStandardBuilderTypeId();
    if (built && !path->IsOpen())
        return GetOpenBuilderTypeId();
    return GetOpenBuilderTypeId();
}
}   // namespace ns_CombatPathBuilderUtilities_GetBuilderType_CombatPathingRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x1411420b0  game/ai/combat/CombatPathBuilder.inl:78
namespace ns_CombatPathBuilderUtilities_GetBuilderType_CombatPathingGoalPolicyFlee {
extern unsigned int CombatPathBuilderOpen_GetClassType_local_static_guard;
extern unsigned int CombatPathBuilderOpen_GetClassType_uiclassType;
void BSCRC32_GenerateCRC_char_ForceCaseMode(unsigned int* crc, const char* text, int mode, unsigned int seed);

// src: string (CRC32 of "CombatPathBuilderOpen", cached in a function-local static)
unsigned int GetTypeCRC_CombatPathBuilderOpen()
{
    if (!(CombatPathBuilderOpen_GetClassType_local_static_guard & 1))
    {
        CombatPathBuilderOpen_GetClassType_local_static_guard |= 1;
        unsigned int crc;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&crc, "CombatPathBuilderOpen", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathBuilderOpen_GetClassType_uiclassType = crc;
    }
    return CombatPathBuilderOpen_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathBuilderUtilities_GetBuilderType_CombatPathingGoalPolicyFlee

// @f4 0x141142170  game/ai/combat/CombatBehaviorFlowControl.h:441
namespace ns_GetGameSettingValue_float {
// Same code as 0x14018a3c0 (matched). Original: GetGameSettingValue<float>

float GetGameSettingValue_float(float* apGameSetting)
{
    return apGameSetting[2];
}
}   // namespace ns_GetGameSettingValue_float

// @f4 0x141142180  game/ai/combat/CombatPathBuilder.h:325
namespace ns_CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyFlee {
class CombatNavmeshSearch
{
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual bool GetGoalPolicy(uint32_t typeID);
};

extern uint32_t CombatPathingGoalPolicyFlee_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyFlee_GetClassType_uiclassType;
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* typeID, const char* name, void* arg3, void* arg4);

// src: STRING "CombatPathingGoalPolicyFlee": hands the class's lazily registered type id to the sink
void WriteCombatPathingGoalPolicyFleeType(CombatNavmeshSearch* sink)
{
    uint32_t typeID;
    if (!(CombatPathingGoalPolicyFlee_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicyFlee_GetClassType_local_static_guard |= 1;
        typeID = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&typeID, "CombatPathingGoalPolicyFlee", nullptr, nullptr);
        CombatPathingGoalPolicyFlee_GetClassType_uiclassType = typeID;
    }
    sink->GetGoalPolicy(CombatPathingGoalPolicyFlee_GetClassType_uiclassType);
}
}   // namespace ns_CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyFlee

// @f4 0x141142380  game/ai/combat/CombatBehaviorStack.h:97
namespace ns_CombatBehaviorStack_GetObjectSize_CombatBehaviorContextFlee {
struct CombatStaticBlackboardMemberArray {
    uint64_t MemberArray_pBuffer;
    uint64_t unk08;
    uint32_t MemberArray_iSize;
    uint32_t unk14;
    uint32_t uiMemberSize;
    uint32_t unk1c;
};

extern "C" CombatStaticBlackboardMemberArray* BSTSingletonImplicit_QInstance_CombatBehaviorContextFlee();

uint32_t CombatBehaviorStack_GetObjectSize_CombatBehaviorContextFlee()
{
    CombatStaticBlackboardMemberArray* ptr = BSTSingletonImplicit_QInstance_CombatBehaviorContextFlee();
    uint32_t val = ptr->uiMemberSize;
    val += 3;
    val &= 0xfffffffc;
    val += 4;
    return val;
}
}   // namespace ns_CombatBehaviorStack_GetObjectSize_CombatBehaviorContextFlee

// @f4 0x1411423a0  game/ai/combat/CombatBehaviorStack.h:50
namespace ns_CombatBehaviorStackUtilities_GetObjectSize_CombatBehaviorContextFlee {
struct CombatStaticBlackboardMemberArray {
    uint64_t MemberArray_pBuffer;
    uint64_t unk08;
    uint32_t MemberArray_iSize;
    uint32_t unk14;
    uint32_t uiMemberSize;
    uint32_t unk1c;
};

extern "C" CombatStaticBlackboardMemberArray* BSTSingletonImplicit_QInstance_CombatBehaviorContextFlee();

uint32_t CombatBehaviorStackUtilities_GetObjectSize_CombatBehaviorContextFlee()
{
    CombatStaticBlackboardMemberArray* ptr = BSTSingletonImplicit_QInstance_CombatBehaviorContextFlee();
    uint32_t val = ptr->uiMemberSize;
    val += 3;
    val &= 0xfffffffc;
    val += 4;
    return val;
}
}   // namespace ns_CombatBehaviorStackUtilities_GetObjectSize_CombatBehaviorContextFlee

// @f4 0x1411423c0  game/ai/combat/CombatBehaviorStack.h:97
namespace ns_CombatBehaviorStack_GetObjectSize_CombatBehaviorContextHide {
struct CombatStaticBlackboardMemberArray {
    uint64_t MemberArray_pBuffer;
    uint64_t unk08;
    uint32_t MemberArray_iSize;
    uint32_t unk14;
    uint32_t uiMemberSize;
    uint32_t unk1c;
};

extern "C" CombatStaticBlackboardMemberArray* BSTSingletonImplicit_QInstance_CombatBehaviorContextFlee();

extern "C" uint32_t CombatBehaviorStack_GetObjectSize_CombatBehaviorContextHide()
{
    CombatStaticBlackboardMemberArray* ptr = BSTSingletonImplicit_QInstance_CombatBehaviorContextFlee();
    uint32_t val = ptr->uiMemberSize;
    val += 3;
    val &= 0xfffffffc;
    val += 0x20;
    return val;
}
}   // namespace ns_CombatBehaviorStack_GetObjectSize_CombatBehaviorContextHide

// @f4 0x1411423e0  game/ai/combat/CombatBehaviorStack.h:50
namespace ns_CombatBehaviorStackUtilities_GetObjectSize_CombatBehaviorContextHide {
struct CombatStaticBlackboardMemberArray {
    uint64_t MemberArray_pBuffer;
    uint64_t unk08;
    uint32_t MemberArray_iSize;
    uint32_t unk14;
    uint32_t uiMemberSize;
    uint32_t unk1c;
};

extern "C" CombatStaticBlackboardMemberArray* BSTSingletonImplicit_QInstance_CombatBehaviorContextFlee();

extern "C" uint32_t CombatBehaviorStackUtilities_GetObjectSize_CombatBehaviorContextHide()
{
    CombatStaticBlackboardMemberArray* ptr = BSTSingletonImplicit_QInstance_CombatBehaviorContextFlee();
    uint32_t val = ptr->uiMemberSize;
    val += 3;
    val &= 0xfffffffc;
    val += 0x20;
    return val;
}
}   // namespace ns_CombatBehaviorStackUtilities_GetObjectSize_CombatBehaviorContextHide

// @f4 0x141142560  game/ai/combat/CombatBlackboard.inl:89
namespace ns_CombatBlackboard_GetValue_BSTTuple_TESObjectREFR_AITimeStamp {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        const bool bfound = entry != 0;
        if (bfound)
            arValue = entry->value;
        return bfound;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
};


// Write-locks a BSReadWriteLock until Release().  src: reasoned name (BSAutoWriteLock)
struct BSAutoWriteLock
{
    BSAutoWriteLock(BSReadWriteLock* apLock) : m_lock(apLock) { m_lock->LockForWrite(); }
    void Release()
    {
        if (m_lock)
            m_lock->UnlockWrite();
    }
    BSReadWriteLock* m_lock;
};

// Read-locks a BSReadWriteLock until Release().  src: reasoned name (BSAutoReadLock)
struct BSAutoReadLock
{
    BSAutoReadLock(BSReadWriteLock* apLock) : m_lock(apLock) { m_lock->LockForRead(); }
    void Release()
    {
        if (m_lock)
            m_lock->UnlockRead();
    }
    BSReadWriteLock* m_lock;
};

// src: PC_PDB_2019
template <class T>
class CombatBlackboardKey : public CombatBlackboardMemberBase
{
};

// src: PC_PDB_2019
class AITimeStamp
{
public:
    AITimeStamp() : fTimeStamp(-FLT_MAX) {}

    float fTimeStamp;           // 00
};


// src: symbol map (BSTTuple<T1, T2>)
template <class T1, class T2>
struct BSTTuple
{
    BSTTuple() {}
    BSTTuple(const BSTTuple& arRHS) : first(arRHS.first), second(arRHS.second) {}
    BSTTuple& operator=(const BSTTuple& arRHS)
    {
        if (&arRHS != this) {
            first = arRHS.first;
            second = arRHS.second;
        }
        return *this;
    }

    T1 first;                   // 00
    T2 second;                  // 08
};

typedef BSTScatterTableTraits<const CombatBlackboardMemberBase*, uint32_t, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const CombatBlackboardMemberBase*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const CombatBlackboardMemberBase*, uint32_t,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    BlackboardMemberTraits;

// src: PC_PDB_2019 (BSTHashMap<const CombatBlackboardMemberBase*, uint32_t, BSTDefaultScatterTable>)
struct BlackboardMemberMap
{
    uint8_t pad00[0x08];
    BSTScatterTable<BlackboardMemberTraits> m_table;    // 08
};

// src: PC_PDB_2019
class CombatBehaviorStack
{
public:
    void CheckBuffer(uint32_t auiSize);

    // Address of the value stored at auiOffset.  src: reasoned name
    void* GetData(uint32_t auiOffset) const { return pBuffer + auiOffset; }
    // Reserves auiSize bytes (rounded up to 4) on top of the stack.  src: reasoned name
    uint32_t Allocate(uint32_t auiSize)
    {
        const uint32_t uinewSize = ((auiSize + 3) & ~3) + uiSize;
        CheckBuffer(uinewSize);
        const uint32_t uioffset = uiSize;
        uiSize = uinewSize;
        return uioffset;
    }

    char* pBuffer;              // 00
    uint32_t uiBufferSize;        // 08
    uint32_t uiSize;            // 0c
};

// src: PC_PDB_2019
class CombatBlackboard
{
public:
    template <class T>
    T GetValue(const CombatBlackboardKey<T>& arKey) const;

    BlackboardMemberMap Map;        // 00
    CombatBehaviorStack Stack;      // 30
    mutable BSReadWriteLock Lock;   // 40
    uint32_t uiFlags;               // 48
};

typedef BSTTuple<TESObjectREFR*, AITimeStamp> RefTimeStamp;

// src: PC_PDB_2019 0x141142560
template <>
BSTTuple<TESObjectREFR*, AITimeStamp> CombatBlackboard::GetValue<BSTTuple<TESObjectREFR*, AITimeStamp> >(
    const CombatBlackboardKey<BSTTuple<TESObjectREFR*, AITimeStamp> >& arKey) const
{
    BSAutoReadLock lock(&Lock);
    uint32_t uioffset = 0;
    char buffer[sizeof(RefTimeStamp)];      // cleared storage for the default value
    memset(buffer, 0, sizeof(buffer));
    const RefTimeStamp& rvalue = Map.m_table.GetAt(&arKey, uioffset) && !(uioffset & 0xf0000000)
                                    ? *(const RefTimeStamp*)Stack.GetData(uioffset)
                                    : *new (buffer) RefTimeStamp();
    RefTimeStamp value = rvalue;
    lock.Release();
    return value;
}
}   // namespace ns_CombatBlackboard_GetValue_BSTTuple_TESObjectREFR_AITimeStamp

// @f4 0x141142650  game/ai/combat/CombatBlackboard.inl:388
namespace ns_CombatBlackboardUtilities_LoadObject_TESObjectREFR {
uint64_t BGSLoadGameBuffer_LoadFormID(uint64_t, uint64_t);
uint64_t TESForm_GetFormByNumericID(uint32_t);
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char TESObjectREFR_RTTI_Type_Descriptor[];
extern unsigned char TESForm_RTTI_Type_Descriptor[];

void CombatBlackboardUtilities_LoadObject_TESObjectREFR(uint64_t apLoadGameBuffer, uint64_t arObject)
{
    uint32_t outputValue1;
    outputValue1 = 0;
    BGSLoadGameBuffer_LoadFormID(apLoadGameBuffer, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value3 = outputValue1;
    const uint64_t callResult2 = TESForm_GetFormByNumericID(value3);
    const uint64_t callResult3 = RTDynamicCast(callResult2, 0, reinterpret_cast<uintptr_t>(TESForm_RTTI_Type_Descriptor), reinterpret_cast<uintptr_t>(TESObjectREFR_RTTI_Type_Descriptor), 0);
    *reinterpret_cast<uint64_t*>(arObject) = callResult3;
}
}   // namespace ns_CombatBlackboardUtilities_LoadObject_TESObjectREFR

// @f4 0x1411426a0  game/ai/combat/CombatBlackboard.inl:396
namespace ns_CombatBlackboardUtilities_LoadObject_BSTTuple_TESObjectREFR_AITimeStamp {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev


// RTTI type descriptors of TESForm and TESObjectREFR
extern unsigned char TESForm_RTTI_Type_Descriptor[];
extern unsigned char TESObjectREFR_RTTI_Type_Descriptor[];
// __RTDynamicCast
void* RTDynamicCast(void*, int, void*, void*, int);

class BGSLoadGameBuffer;


template <class A, class B>
struct BSTTuple
{
    A First;
    B Second;
};

void BGSLoadGameBuffer_LoadFormID(BGSLoadGameBuffer*, unsigned int*);
TESForm* TESForm_GetFormByNumericID(unsigned int);
void AITimeStamp_LoadGame(AITimeStamp*, BGSLoadGameBuffer*);

namespace CombatBlackboardUtilities {
template <class T>
void LoadObject(BGSLoadGameBuffer* apLoadGameBuffer, T& arObject);

// src: PC_PDB_2019 0x1411426a0
template <>
void LoadObject<BSTTuple<TESObjectREFR*, AITimeStamp> >(BGSLoadGameBuffer* apLoadGameBuffer, BSTTuple<TESObjectREFR*, AITimeStamp>& arObject)
{
    TESForm* form;
    {
        unsigned int formID;
        formID = 0;
        BGSLoadGameBuffer_LoadFormID(apLoadGameBuffer, &formID);
        form = TESForm_GetFormByNumericID(formID);
    }
    arObject.First = static_cast<TESObjectREFR*>(RTDynamicCast(form, 0, TESForm_RTTI_Type_Descriptor, TESObjectREFR_RTTI_Type_Descriptor, 0));
    AITimeStamp_LoadGame(&arObject.Second, apLoadGameBuffer);
}
}
}   // namespace ns_CombatBlackboardUtilities_LoadObject_BSTTuple_TESObjectREFR_AITimeStamp

// @f4 0x141142760  game/ai/combat/CombatBlackboard.inl:395
namespace ns_CombatBlackboardUtilities_SaveObject_BSTTuple_TESObjectREFR_AITimeStamp {
struct BSTTuple_TESObjectREFR_ptr_AITimeStamp;


struct BSTTuple_TESObjectREFR_ptr_AITimeStamp
{
	unsigned __int64 First;
	AITimeStamp Second;
};

void BGSSaveGameBuffer_SaveFormID_TESForm(unsigned __int64, unsigned __int64, unsigned int);
void AITimeStamp_SaveGame(void*, unsigned __int64);

void CombatBlackboardUtilities_SaveObject_BSTTuple_TESObjectREFR_AITimeStamp(unsigned __int64 apSaveGameBuffer, BSTTuple_TESObjectREFR_ptr_AITimeStamp* arObject)
{
	BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, arObject->First, 0);
	AITimeStamp_SaveGame(&arObject->Second, apSaveGameBuffer);
}
}   // namespace ns_CombatBlackboardUtilities_SaveObject_BSTTuple_TESObjectREFR_AITimeStamp

// @f4 0x1411427a0  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorFlee {
struct CombatPathFactory;
struct FactoryEntry
{
    uint32_t Key;
    CombatPathFactory* Value;
    FactoryEntry* pNext;
};

struct FactoryTable
{
    uint32_t size;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    FactoryEntry* endOfChain;
    FactoryEntry inlineEntries[512];
    FactoryEntry* entries;
};

struct CombatFactoryManager
{
    uintptr_t managerState;
    FactoryTable factories;
};

extern const void* const AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_20[];
extern const void* const AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatCoveredPath_10[];

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee();
CombatFactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryTable* table, FactoryEntry* entries, uint32_t hash,
                   const uint32_t* key, CombatPathFactory* const* factory, bool* inserted);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryTable* table);

struct CombatPathFactory
{
    const void* const* vtable;

    CombatPathFactory* AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorFlee();
};

CombatPathFactory* CombatPathFactory::AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorFlee()
{
    const uint32_t type = CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee();
    CombatPathFactory* factory = this;
    const uint32_t key = type;
    vtable = AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_20;
    FactoryTable* table = &BSTSingletonImplicit_QInstance_CombatObjectBase()->factories;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, type, 0);
    const uint32_t keyHash = hash;
    bool inserted;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(table, table->entries, keyHash, &key, &factory, &inserted))
        BSTScatterTableBase_Rehash_CombatObjectBase_512(table);
    vtable = AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatCoveredPath_10;
    return this;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorFlee

// @f4 0x141142860  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorFlee {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_19;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatPath_10;

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorFlee(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_19;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatPath_10;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorFlee

// @f4 0x141142920  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee {
extern char AutoRegisterFactory_vftable_CombatCoveredPath_CombatPathingGoalPolicyFlee_CombatPathDestinationNone;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee;

uint32_t CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatCoveredPath_CombatPathingGoalPolicyFlee_CombatPathDestinationNone;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x1411429e0  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee {
extern char AutoRegisterFactory_vftable_CombatPath_CombatPathingGoalPolicyFlee_CombatPathDestinationNone;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee;

uint32_t CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee(ObjectRegistration* object)
{
    bool inserted;
    uint32_t key;
    uint32_t hash;
    ObjectRegistration* owner;

    uint32_t id = CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee();
    owner = object;
    key = id;
    object->vtable = &AutoRegisterFactory_vftable_CombatPath_CombatPathingGoalPolicyFlee_CombatPathDestinationNone;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x141142aa0  game/ai/combat/combatpathingrequestgeneric.h:98
namespace ns_AutoRegisterCombatPathingRequestGeneric_ctor_CombatPathingGoalPolicyFlee {
extern int CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFlee();
extern void AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyFlee(void* subobject, int value);
extern void AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyFlee(void* subobject, int value);
extern void AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyFlee(void* subobject);

extern char AutoRegisterCombatPathingRequestGeneric_vftable_51;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_52;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyFlee_CombatPath;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyFlee_CombatCoveredPath;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_53;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_54;

struct MultiBaseObject {
    void* vtable0;
    void* vtable1;
    void* vtable2;
    void* vtable3;
    void* vtable4;
    void* vtable5;
};

// Constructor of an object with several base sub-objects, each with its own vtable.
MultiBaseObject* AutoRegisterCombatPathingRequestGeneric_ctor_CombatPathingGoalPolicyFlee(MultiBaseObject* object)
{
    AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyFlee(&object->vtable0, CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFlee());
    AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyFlee(&object->vtable1, CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFlee());
    AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyFlee(&object->vtable2);
    object->vtable0 = &AutoRegisterCombatPathingRequestGeneric_vftable_51;
    object->vtable1 = &AutoRegisterCombatPathingRequestGeneric_vftable_52;
    object->vtable2 = &AutoRegisterCombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyFlee_CombatPath;
    object->vtable3 = &AutoRegisterCombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyFlee_CombatCoveredPath;
    object->vtable4 = &AutoRegisterCombatPathingRequestGeneric_vftable_53;
    object->vtable5 = &AutoRegisterCombatPathingRequestGeneric_vftable_54;
    return object;
}
}   // namespace ns_AutoRegisterCombatPathingRequestGeneric_ctor_CombatPathingGoalPolicyFlee

// @f4 0x141142b30
namespace ns_AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyFlee {
struct Part {
    void* vtable;
};

struct Request {
    Part part_00;
    Part part_08;
    Part part_10;
    Part part_18;
};

extern char AutoRegisterCombatPathingRequestGenericPath_vftable_37;
extern char AutoRegisterCombatPathingRequestGenericPath_vftable_38;
extern char AutoRegisterCombatPathingRequestGenericPath_vftable_39;
extern char AutoRegisterCombatPathingRequestGenericPath_vftable_40;

void AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee(Part* part);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee(Part* part);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorFlee(Part* part);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorFlee(Part* part);

// Constructs the four sub-objects, then installs their vtables.
Request* AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyFlee(Request* object)
{
    AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee(&object->part_00);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee(&object->part_08);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorFlee(&object->part_10);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorFlee(&object->part_18);
    object->part_00.vtable = &AutoRegisterCombatPathingRequestGenericPath_vftable_37;
    object->part_08.vtable = &AutoRegisterCombatPathingRequestGenericPath_vftable_38;
    object->part_10.vtable = &AutoRegisterCombatPathingRequestGenericPath_vftable_39;
    object->part_18.vtable = &AutoRegisterCombatPathingRequestGenericPath_vftable_40;
    return object;
}
}   // namespace ns_AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyFlee

// @f4 0x141142bb0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatBehaviorFlee {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationNone;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyFlee;
class CombatPathingSearchPolicyStandard;
template <class T0>
class CombatSharedPathT;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatBehaviorFlee

// @f4 0x141142c00  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationNone;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyFlee;
class CombatPathingSearchPolicyStandard;
template <class T0>
class CombatSharedPathT;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x141142c50  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatCoveredPath_CombatPathingGoalPolicyFlee_CombatPathDestinationNone {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationNone;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyFlee;
class CombatPathingSearchPolicyStandard;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatCoveredPath_CombatPathingGoalPolicyFlee_CombatPathDestinationNone

// @f4 0x141142ca0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatPath_CombatPathingGoalPolicyFlee_CombatPathDestinationNone {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const AutoRegisterFactory_vftable_CombatPath_CombatPathingGoalPolicyFlee_CombatPathDestinationNone[];
extern const void* const AutoRegisterCreator_vftable_CombatPathingGoalPolicyFlee[];

struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(void* factories, const FixedString& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct LocalAutoRegisterCreator {
    const void* const* vftable;

    LocalAutoRegisterCreator* AutoRegisterCreator_ctor_CombatPathingGoalPolicyFlee(const FixedString& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
LocalAutoRegisterCreator* LocalAutoRegisterCreator::AutoRegisterCreator_ctor_CombatPathingGoalPolicyFlee(const FixedString& arIdentifier)
{
    vftable = AutoRegisterFactory_vftable_CombatPath_CombatPathingGoalPolicyFlee_CombatPathDestinationNone;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(BSTSingletonImplicit_QInstance_CombatObjectBase()->factories, arIdentifier, self);
    vftable = AutoRegisterCreator_vftable_CombatPathingGoalPolicyFlee;
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPath_CombatPathingGoalPolicyFlee_CombatPathDestinationNone

// @f4 0x141142cf0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatPathingRequestGeneric_CombatPathingGoalPolicyFlee {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
template <class T0, class T1>
class CombatPathingRequestGeneric;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(uint32_t& key, IBSTCreator<BSPathingRequest>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_BSPathingRequest();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard >, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard >, BSPathingRequest > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<BSPathingRequest>* creator = this;
        BSTSingletonImplicit_QInstance_BSPathingRequest()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard >, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard >, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatPathingRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x141142d40  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorFlee {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationNone;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyFlee;
class CombatPathingSearchPolicyStandard;
template <class T0>
class CombatSharedPathT;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorFlee

// @f4 0x141142d90  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorFlee {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationNone;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyFlee;
class CombatPathingSearchPolicyStandard;
template <class T0>
class CombatSharedPathT;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath >, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorFlee

// @f4 0x141142de0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatCoveredPath_CombatPathingGoalPolicyFlee_CombatPathDestinationNone {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCoveredPath;
class CombatObjectBase;
class CombatPathDestinationNone;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyFlee;
class CombatPathingSearchPolicyStandard;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatCoveredPath_CombatPathingGoalPolicyFlee_CombatPathDestinationNone

// @f4 0x141142e30  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatPath_CombatPathingGoalPolicyFlee_CombatPathDestinationNone {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatPath;
class CombatPathDestinationNone;
template <class T0, class T1>
class CombatPathRequestGeneric;
template <class T0, class T1, class T2>
class CombatPathT;
class CombatPathingGoalPolicyFlee;
class CombatPathingSearchPolicyStandard;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard >, CombatPathDestinationNone >, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatPath_CombatPathingGoalPolicyFlee_CombatPathDestinationNone

// @f4 0x141142e80  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatPathingRequestGeneric_CombatPathingGoalPolicyFlee {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class CombatPathingGoalPolicyFlee;
template <class T0, class T1>
class CombatPathingRequestGeneric;
class CombatPathingSearchPolicyStandard;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(uint32_t& key, IBSTCreator<BSPathingRequest>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_BSPathingRequest();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard >, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingRequest>* creator = this;
    BSTSingletonImplicit_QInstance_BSPathingRequest()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatPathingRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x141142ed0  bspathfinding/BSPathfind.h:553
namespace ns_AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyFlee {
struct PathBuilderRegistrar;

struct PathBuilderEntry
{
    uint32_t Key;
    PathBuilderRegistrar* Value;
    PathBuilderEntry* pNext;
};

struct PathBuilderTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    PathBuilderEntry* chainEnd;
    PathBuilderEntry inlineEntries[64];
    PathBuilderEntry* entries;
};

struct PathBuilderManager
{
    const void* dispatch;
    PathBuilderTable factories;
};

struct PathBuilderRegistrar
{
    const void* const* dispatch;

    PathBuilderRegistrar* AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyFlee(uint32_t type);
};

extern const void* const AutoRegisterPathBuilderFactory_vftable_CombatPathingRequestGeneric[];
PathBuilderManager* BSTSingletonImplicit_QInstance_IPathBuilderFactoryBase();
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t type, uint32_t seed);
bool BSTScatterTableKernel_SetAt_QuestPathingRequest_2(PathBuilderTable* table, PathBuilderEntry* entries, uint32_t hash,
                   const uint32_t* type, PathBuilderRegistrar* const* creator, bool* inserted);
void BSTScatterTableBase_Rehash_IPathBuilderFactoryBase(PathBuilderTable* table);

PathBuilderRegistrar* PathBuilderRegistrar::AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyFlee(uint32_t aIdentifier)
{
    dispatch = AutoRegisterPathBuilderFactory_vftable_CombatPathingRequestGeneric;
    const uint32_t requestType = aIdentifier;
    PathBuilderRegistrar* creator = this;
    PathBuilderTable& table = BSTSingletonImplicit_QInstance_IPathBuilderFactoryBase()->factories;
    uint32_t hashValue;
    BSCRC32_GenerateCRC_2(&hashValue, requestType, 0);
    const uint32_t hash = hashValue;

    bool inserted;
    while (!BSTScatterTableKernel_SetAt_QuestPathingRequest_2(&table, table.entries, hash, &aIdentifier, &creator, &inserted))
    {
        BSTScatterTableBase_Rehash_IPathBuilderFactoryBase(&table);
    }
    return this;
}
}   // namespace ns_AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyFlee

// @f4 0x141142f90  bspathfinding/bstpathingfactory.h:127
namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyFlee {
extern const uint8_t AutoRegisterFactory_vftable_CombatPathingRequestGeneric_CombatPathingGoalPolicyFlee;
extern const uint8_t AutoRegisterSmartPtrDerivedPathingType_vftable_CombatPathingGoalPolicyFlee;

struct FactoryManager {
    uint8_t field_0[0x618];
    void* pTable;
};

struct FactoryInstance {
    uint64_t field_0;
    FactoryManager manager;
};

FactoryInstance* BSTSingletonImplicit_QInstance_BSPathingRequest();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
bool BSTScatterTableKernel_SetAt_QuestPathingRequest(FactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   Factory** owner, bool* inserted);
void BSTScatterTableBase_Rehash_BSPathingRequest_64(FactoryManager* manager);

// Registers the factory with the factory manager, retrying until the registration is accepted.
Factory* AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyFlee(Factory* factory, uint32_t aiIdentifier)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = aiIdentifier;
    factory->vtable = &AutoRegisterFactory_vftable_CombatPathingRequestGeneric_CombatPathingGoalPolicyFlee;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_BSPathingRequest()->manager;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_QuestPathingRequest(manager, manager->pTable, bucket, &aiIdentifier, &owner, &inserted)) {
        BSTScatterTableBase_Rehash_BSPathingRequest_64(manager);
    }
    factory->vtable = &AutoRegisterSmartPtrDerivedPathingType_vftable_CombatPathingGoalPolicyFlee;
    return factory;
}
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyFlee

// @f4 0x1411430f0
namespace ns_CombatBehaviorContext_CombatBehaviorContextFlee_ctor {
void CombatStaticBlackboard_ctor_CombatBehaviorContextFlee(void* apThis);

void* CombatBehaviorContext_CombatBehaviorContextFlee_ctor(void* apThis)
{
	CombatStaticBlackboard_ctor_CombatBehaviorContextFlee(apThis);
	return apThis;
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextFlee_ctor

// @f4 0x141143230
namespace ns_CombatBehaviorStaticBlackboard_ctor_CombatBehaviorContextFlee {
void CombatStaticBlackboard_ctor_CombatBehaviorContextFlee(void* apThis);

void* CombatBehaviorStaticBlackboard_ctor_CombatBehaviorContextFlee(void* apThis)
{
	CombatStaticBlackboard_ctor_CombatBehaviorContextFlee(apThis);
	return apThis;
}
}   // namespace ns_CombatBehaviorStaticBlackboard_ctor_CombatBehaviorContextFlee

// @f4 0x141143250  game/ai/combat/CombatBehaviorTreeNode.h:224
namespace ns_CombatBehaviorTreeConditionalNode_ctor_SettingT {
struct CombatBehaviorTreeConditionalNode;
struct Arg1;

struct CombatBehaviorTreeConditionalNode
{
	void** pVtable;
	char pad08[0x20];
	unsigned __int64 Condition_Value_Function;
	unsigned __int64 Condition_Value_Data1_Value_Function;
	unsigned __int64 Condition_Value_Data1_Value_Data1;
	unsigned char bFail;
};

struct Arg1
{
	unsigned __int64 Value_Function;
	unsigned __int64 Value_Data1_Value_Function;
	unsigned __int64 Value_Data1_Value_Data1;
};

extern void* CombatBehaviorTreeConditionalNode_vftable_SettingT[];
void CombatBehaviorTreeNode_ctor();

CombatBehaviorTreeConditionalNode* CombatBehaviorTreeConditionalNode_ctor_SettingT(CombatBehaviorTreeConditionalNode* apThis, Arg1* arCondition, unsigned char abFail)
{
	CombatBehaviorTreeNode_ctor();
	apThis->pVtable = CombatBehaviorTreeConditionalNode_vftable_SettingT;
	apThis->Condition_Value_Function = arCondition->Value_Function;
	apThis->Condition_Value_Data1_Value_Function = arCondition->Value_Data1_Value_Function;
	apThis->Condition_Value_Data1_Value_Data1 = arCondition->Value_Data1_Value_Data1;
	apThis->bFail = (unsigned char)((unsigned char)abFail);
	return apThis;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_ctor_SettingT

// @f4 0x1411432b0  game/ai/combat/CombatBehaviorTreeNode.h:224
namespace ns_CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorMemberFunc_Actor {
struct CombatBehaviorTreeConditionalNode;
struct Arg1;

struct CombatBehaviorTreeConditionalNode
{
	void** pVtable;
	char pad08[0x20];
	unsigned __int64 Condition_Value_Function;
	unsigned __int64 u30;
	unsigned char bFail;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

extern void* CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorMemberFunc_Actor[];
void CombatBehaviorTreeNode_ctor();

CombatBehaviorTreeConditionalNode* CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorMemberFunc_Actor(CombatBehaviorTreeConditionalNode* apThis, Arg1* arCondition, unsigned char abFail)
{
	CombatBehaviorTreeNode_ctor();
	apThis->pVtable = CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorMemberFunc_Actor;
	apThis->Condition_Value_Function = arCondition->u0;
	apThis->u30 = arCondition->u8;
	apThis->bFail = (unsigned char)((unsigned char)abFail);
	return apThis;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorMemberFunc_Actor

// @f4 0x141143300  game/ai/combat/CombatBehaviorTreeNode.h:224
namespace ns_CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorContextFlee {
struct CombatBehaviorTreeConditionalNode;
struct Arg1;

struct CombatBehaviorTreeConditionalNode
{
	void** pVtable;
	char pad08[0x20];
	unsigned __int64 Condition;
	unsigned char bFail;
};

struct Arg1
{
	unsigned __int64 u0;
};

extern void* CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorContextFlee[];
void CombatBehaviorTreeNode_ctor();

CombatBehaviorTreeConditionalNode* CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorContextFlee(CombatBehaviorTreeConditionalNode* apThis, Arg1* arCondition, unsigned char abFail)
{
	CombatBehaviorTreeNode_ctor();
	apThis->pVtable = CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorContextFlee;
	apThis->Condition = arCondition->u0;
	apThis->bFail = (unsigned char)((unsigned char)abFail);
	return apThis;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorContextFlee

// @f4 0x141143350
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextFlee_ctor {
// Base constructor of the object.
void CombatBehaviorTreeNode_ctor(ConstructedObject* object);

extern const char CombatBehaviorTreeCreateContextNode_CombatBehaviorContextFlee_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* CombatBehaviorTreeCreateContextNode_CombatBehaviorContextFlee_ctor(ConstructedObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeCreateContextNode_CombatBehaviorContextFlee_vftable;
    return object;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextFlee_ctor

// @f4 0x141143380
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextHide_ctor {
extern const char CombatBehaviorTreeCreateContextNode_CombatBehaviorContextHide_vftable[];
void CombatBehaviorTreeNode_ctor(DispatchObject* self);

DispatchObject* CombatBehaviorTreeCreateContextNode_CombatBehaviorContextHide_ctor(DispatchObject* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = CombatBehaviorTreeCreateContextNode_CombatBehaviorContextHide_vftable;
    return self;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextHide_ctor

// @f4 0x1411433b0  game/ai/combat/CombatBehaviorTreeNode.h:194
namespace ns_CombatBehaviorTreeNodeEvaluateFunction_ctor_CombatBehaviorContextFlee {
extern void* CombatBehaviorTreeNodeEvaluateFunction_vftable_CombatBehaviorContextFlee[];
void CombatBehaviorTreeNode_ctor(void* apThis);

void** CombatBehaviorTreeNodeEvaluateFunction_ctor_CombatBehaviorContextFlee(void** apThis, void* const* arFunc)
{
	CombatBehaviorTreeNode_ctor(apThis);
	*apThis = CombatBehaviorTreeNodeEvaluateFunction_vftable_CombatBehaviorContextFlee;
	apThis[5] = *arFunc;
	return apThis;
}
}   // namespace ns_CombatBehaviorTreeNodeEvaluateFunction_ctor_CombatBehaviorContextFlee

// @f4 0x1411433f0  game/ai/combat/CombatBehaviorTreeNode.h:194
namespace ns_CombatBehaviorTreeNodeEvaluateFunction_ctor_CombatState {
extern void* CombatBehaviorTreeNodeEvaluateFunction_vftable_CombatState[];
void CombatBehaviorTreeNode_ctor(void* apThis);

void** CombatBehaviorTreeNodeEvaluateFunction_ctor_CombatState(void** apThis, void* const* arFunc)
{
	CombatBehaviorTreeNode_ctor(apThis);
	*apThis = CombatBehaviorTreeNodeEvaluateFunction_vftable_CombatState;
	apThis[5] = *arFunc;
	return apThis;
}
}   // namespace ns_CombatBehaviorTreeNodeEvaluateFunction_ctor_CombatState

// @f4 0x141143430  game/ai/combat/CombatBehaviorTreeNode.h:194
namespace ns_CombatBehaviorTreeNodeEvaluateFunction_ctor_CombatBehaviorUnaryExpression_CombatState {
extern void* CombatBehaviorTreeNodeEvaluateFunction_vftable_CombatBehaviorUnaryExpression_CombatState[];
void CombatBehaviorTreeNode_ctor(void* apThis);

void** CombatBehaviorTreeNodeEvaluateFunction_ctor_CombatBehaviorUnaryExpression_CombatState(void** apThis, void* const* arFunc)
{
	CombatBehaviorTreeNode_ctor(apThis);
	*apThis = CombatBehaviorTreeNodeEvaluateFunction_vftable_CombatBehaviorUnaryExpression_CombatState;
	apThis[5] = *arFunc;
	return apThis;
}
}   // namespace ns_CombatBehaviorTreeNodeEvaluateFunction_ctor_CombatBehaviorUnaryExpression_CombatState

// @f4 0x141143470  game/ai/combat/CombatBehaviorTreeNode.h:110
namespace ns_CombatBehaviorTreeNodeObject1_ctor_CombatBehaviorEnableBlackboardFlag {
extern void* CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorEnableBlackboardFlag[];
void CombatBehaviorTreeNode_ctor(void* apThis);

void** CombatBehaviorTreeNodeObject1_ctor_CombatBehaviorEnableBlackboardFlag(void** apThis, void* const* arData1)
{
	CombatBehaviorTreeNode_ctor(apThis);
	*apThis = CombatBehaviorTreeNodeObject1_vftable_CombatBehaviorEnableBlackboardFlag;
	apThis[5] = *arData1;
	return apThis;
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_ctor_CombatBehaviorEnableBlackboardFlag

// @f4 0x1411434b0  game/ai/combat/CombatBehaviorTreeNode.h:110
namespace ns_CombatBehaviorTreeNodeObject1_CombatBehaviorFlee_float_ctor {
// CombatBehaviorTreeNodeObject1<T, float>: a behavior tree node object holding one float argument.  src: RTTI CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float>
struct CombatBehaviorTreeNodeObject1_CombatBehaviorFlee_float {
    const void* const* vtable;
    uint8_t node[0x20];
    float arg1;
};

// vtable of CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float> (src: RTTI)
extern const void* const CombatBehaviorTreeNodeObject1_CombatBehaviorFlee_float_vftable[];
// CombatBehaviorTreeNode base constructor
void CombatBehaviorTreeNode_ctor(void* node);

// src: RTTI: constructor of CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float> (base node, own vtable, the float argument)
CombatBehaviorTreeNodeObject1_CombatBehaviorFlee_float* ConstructCombatBehaviorTreeNodeObject1_CombatBehaviorFlee_float(CombatBehaviorTreeNodeObject1_CombatBehaviorFlee_float* object, const float& arData1)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = CombatBehaviorTreeNodeObject1_CombatBehaviorFlee_float_vftable;
    object->arg1 = arData1;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_CombatBehaviorFlee_float_ctor

// @f4 0x1411434f0  game/ai/combat/CombatBehaviorTreeNode.h:122
namespace ns_CombatBehaviorTreeNodeObject2_CombatBehaviorFaceAngle_float_bool_ctor {
extern "C" void CombatBehaviorTreeNode_ctor(void* self);
extern "C" void* CombatBehaviorTreeNodeObject2_CombatBehaviorFaceAngle_float_bool_vftable;

struct CombatBehaviorTreeNodeObject2 {
    void* vtable;
    uint64_t unk08[4];
    uint32_t unk28;
    uint8_t unk2c;
};

extern "C" CombatBehaviorTreeNodeObject2* CombatBehaviorTreeNodeObject2_CombatBehaviorFaceAngle_float_bool_ctor(
    CombatBehaviorTreeNodeObject2* self, uint32_t* arData1, uint8_t* arData2)
{
    CombatBehaviorTreeNode_ctor(self);
    self->vtable = &CombatBehaviorTreeNodeObject2_CombatBehaviorFaceAngle_float_bool_vftable;
    self->unk28 = *arData1;
    self->unk2c = *arData2;
    return self;
}
}   // namespace ns_CombatBehaviorTreeNodeObject2_CombatBehaviorFaceAngle_float_bool_ctor

// @f4 0x141143540  game/ai/combat/CombatBehaviorTreeNode.h:122
namespace ns_CombatBehaviorTreeNodeObject2_ctor_CombatBehaviorMoveToReference {
struct Object;
struct Arg1;
struct Arg2;

struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned __int64 u28;
	unsigned int u30;
};

struct Arg1
{
	unsigned __int64 Value;
};

struct Arg2
{
	unsigned int u0;
};

extern void* CombatBehaviorTreeNodeObject2_vftable_CombatBehaviorMoveToReference[];
void CombatBehaviorTreeNode_ctor();

Object* CombatBehaviorTreeNodeObject2_ctor_CombatBehaviorMoveToReference(Object* apThis, Arg1* arData1, Arg2* arData2)
{
	CombatBehaviorTreeNode_ctor();
	apThis->pVtable = CombatBehaviorTreeNodeObject2_vftable_CombatBehaviorMoveToReference;
	apThis->u28 = arData1->Value;
	apThis->u30 = arData2->u0;
	return apThis;
}
}   // namespace ns_CombatBehaviorTreeNodeObject2_ctor_CombatBehaviorMoveToReference

// @f4 0x141143590
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorFlee_ctor {
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorFlee_vftable[];
void CombatBehaviorTreeNode_ctor(DispatchObject* self);

DispatchObject* CombatBehaviorTreeNodeObject_CombatBehaviorFlee_ctor(DispatchObject* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = CombatBehaviorTreeNodeObject_CombatBehaviorFlee_vftable;
    return self;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorFlee_ctor

// @f4 0x1411435c0
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorFleeThroughDoor_ctor {
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorFleeThroughDoor_vftable[];
void CombatBehaviorTreeNode_ctor(DispatchObject* self);

DispatchObject* CombatBehaviorTreeNodeObject_CombatBehaviorFleeThroughDoor_ctor(DispatchObject* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = CombatBehaviorTreeNodeObject_CombatBehaviorFleeThroughDoor_vftable;
    return self;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorFleeThroughDoor_ctor

// @f4 0x1411435f0
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorFleeToAlly_ctor {
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorFleeToAlly_vftable[];
void CombatBehaviorTreeNode_ctor(DispatchObject* self);

DispatchObject* CombatBehaviorTreeNodeObject_CombatBehaviorFleeToAlly_ctor(DispatchObject* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = CombatBehaviorTreeNodeObject_CombatBehaviorFleeToAlly_vftable;
    return self;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorFleeToAlly_ctor

// @f4 0x141143620
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorFleeToCover_ctor {
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorFleeToCover_vftable[];
void CombatBehaviorTreeNode_ctor(DispatchObject* self);

DispatchObject* CombatBehaviorTreeNodeObject_CombatBehaviorFleeToCover_ctor(DispatchObject* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = CombatBehaviorTreeNodeObject_CombatBehaviorFleeToCover_vftable;
    return self;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorFleeToCover_ctor

// @f4 0x141143650
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorForceSuccess_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObject_CombatBehaviorForceSuccess_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_CombatBehaviorForceSuccess_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_CombatBehaviorForceSuccess_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObject_CombatBehaviorForceSuccess_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorForceSuccess_ctor

// @f4 0x141143680
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorHide_ctor {
// Stand-in for CombatBehaviorTreeCreateContextNodeBase (src: RTTI); its default constructor is CombatBehaviorTreeNode_ctor.
class CombatBehaviorTreeCreateContextNodeBase_CombatBehaviorTreeNode_ctor
{
public:
    CombatBehaviorTreeCreateContextNodeBase_CombatBehaviorTreeNode_ctor();
    virtual ~CombatBehaviorTreeCreateContextNodeBase_CombatBehaviorTreeNode_ctor();
};

class CombatBehaviorHide;

// src: RTTI (vtable ??_7?$CombatBehaviorTreeNodeObject@VCombatBehaviorHide@@@@6B@)
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeCreateContextNodeBase_CombatBehaviorTreeNode_ctor
{
public:
    CombatBehaviorTreeNodeObject();
    virtual ~CombatBehaviorTreeNodeObject();
};

template <>
CombatBehaviorTreeNodeObject<CombatBehaviorHide>::CombatBehaviorTreeNodeObject()
{
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorHide_ctor

// @f4 0x1411436b0
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorPanic_ctor {
// Stand-in for CombatBehaviorTreeCreateContextNodeBase (src: RTTI); its default constructor is CombatBehaviorTreeNode_ctor.
class CombatBehaviorTreeCreateContextNodeBase_CombatBehaviorTreeNode_ctor
{
public:
    CombatBehaviorTreeCreateContextNodeBase_CombatBehaviorTreeNode_ctor();
    virtual ~CombatBehaviorTreeCreateContextNodeBase_CombatBehaviorTreeNode_ctor();
};

class CombatBehaviorPanic;

// src: RTTI (vtable ??_7?$CombatBehaviorTreeNodeObject@VCombatBehaviorPanic@@@@6B@)
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeCreateContextNodeBase_CombatBehaviorTreeNode_ctor
{
public:
    CombatBehaviorTreeNodeObject();
    virtual ~CombatBehaviorTreeNodeObject();
};

template <>
CombatBehaviorTreeNodeObject<CombatBehaviorPanic>::CombatBehaviorTreeNodeObject()
{
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorPanic_ctor

// @f4 0x1411436e0
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorTrackTarget_ctor {
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorTrackTarget_vftable[];
void CombatBehaviorTreeNode_ctor(DispatchObject* self);

DispatchObject* CombatBehaviorTreeNodeObject_CombatBehaviorTrackTarget_ctor(DispatchObject* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = CombatBehaviorTreeNodeObject_CombatBehaviorTrackTarget_vftable;
    return self;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorTrackTarget_ctor

// @f4 0x141143710
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEnableBlackboardFlag_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObjectBase_vftable_CombatBehaviorEnableBlackboardFlag[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_CombatBehaviorEnableBlackboardFlag_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_CombatBehaviorEnableBlackboardFlag_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObjectBase_vftable_CombatBehaviorEnableBlackboardFlag;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEnableBlackboardFlag_ctor

// @f4 0x141143740
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFaceAngle_ctor {
extern const char CombatBehaviorTreeNodeObjectBase_CombatBehaviorFaceAngle_vftable[];
void CombatBehaviorTreeNode_ctor(DispatchObject* self);

DispatchObject* CombatBehaviorTreeNodeObjectBase_CombatBehaviorFaceAngle_ctor(DispatchObject* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = CombatBehaviorTreeNodeObjectBase_CombatBehaviorFaceAngle_vftable;
    return self;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFaceAngle_ctor

// @f4 0x141143770
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlee_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlee_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlee_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlee_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlee_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlee_ctor

// @f4 0x1411437a0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeThroughDoor_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeThroughDoor_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeThroughDoor_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeThroughDoor_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeThroughDoor_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeThroughDoor_ctor

// @f4 0x1411437d0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToAlly_ctor {
extern const char CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToAlly_vftable[];
void CombatBehaviorTreeNode_ctor(DispatchObject* self);

DispatchObject* CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToAlly_ctor(DispatchObject* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToAlly_vftable;
    return self;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToAlly_ctor

// @f4 0x141143800
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToCover_ctor {
extern const char CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToCover_vftable[];
void CombatBehaviorTreeNode_ctor(DispatchObject* self);

DispatchObject* CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToCover_ctor(DispatchObject* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToCover_vftable;
    return self;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToCover_ctor

// @f4 0x141143830
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceSuccess_ctor {
extern const char CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceSuccess_vftable[];
void CombatBehaviorTreeNode_ctor(DispatchObject* self);

DispatchObject* CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceSuccess_ctor(DispatchObject* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceSuccess_vftable;
    return self;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceSuccess_ctor

// @f4 0x141143860
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorHide_ctor {
extern const char CombatBehaviorTreeNodeObjectBase_CombatBehaviorHide_vftable[];
void CombatBehaviorTreeNode_ctor(DispatchObject* self);

DispatchObject* CombatBehaviorTreeNodeObjectBase_CombatBehaviorHide_ctor(DispatchObject* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = CombatBehaviorTreeNodeObjectBase_CombatBehaviorHide_vftable;
    return self;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorHide_ctor

// @f4 0x141143890
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorMoveToReference_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObjectBase_CombatBehaviorMoveToReference_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_CombatBehaviorMoveToReference_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_CombatBehaviorMoveToReference_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObjectBase_CombatBehaviorMoveToReference_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorMoveToReference_ctor

// @f4 0x1411438c0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPanic_ctor {
extern const char CombatBehaviorTreeNodeObjectBase_CombatBehaviorPanic_vftable[];
void CombatBehaviorTreeNode_ctor(DispatchObject* self);

DispatchObject* CombatBehaviorTreeNodeObjectBase_CombatBehaviorPanic_ctor(DispatchObject* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = CombatBehaviorTreeNodeObjectBase_CombatBehaviorPanic_vftable;
    return self;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPanic_ctor

// @f4 0x1411438f0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorTrackTarget_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObjectBase_CombatBehaviorTrackTarget_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_CombatBehaviorTrackTarget_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_CombatBehaviorTrackTarget_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObjectBase_CombatBehaviorTrackTarget_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorTrackTarget_ctor

// @f4 0x141143930  game/ai/combat/CombatBlackboard.inl:513
namespace ns_CombatBlackboardKey_BSTTuple_TESObjectREFR_AITimeStamp_ctor {
extern void* CombatBlackboardKey_BSTTuple_TESObjectREFR_AITimeStamp_vftable[];  // the vtable of CombatBlackboardKey<AITimeStamp> (src: RTTI)
extern __declspec(thread) uint32_t etMemContextS;  // this thread's context word

class CombatBlackboardKeyRegistry;

// src: RTTI (CombatBlackboardKey<AITimeStamp>), seen as its vtable.
struct CombatBlackboardKeyView_AITimeStamp {
    void** vtable;  // 00
};

void CombatBlackboardMemberBase_ctor(CombatBlackboardKeyView_AITimeStamp* key);  // the base part's constructor
CombatBlackboardKeyRegistry* BSTSingletonImplicit_CombatBlackboardManager_QInstance();  // the registry
void CombatBlackboardManager_AddMember(CombatBlackboardKeyRegistry* registry, CombatBlackboardKeyView_AITimeStamp* key);  // registers the key

// src: RTTI (CombatBlackboardKey<AITimeStamp>'s constructor, written out as a free function). Builds the base part,
// sets the vtable and registers the key with the thread's context word set to 0x71 for the call; returns it.
CombatBlackboardKeyView_AITimeStamp* CombatBlackboardKey_BSTTuple_TESObjectREFR_AITimeStamp_ctor(CombatBlackboardKeyView_AITimeStamp* key)
{
    CombatBlackboardMemberBase_ctor(key);
    key->vtable = CombatBlackboardKey_BSTTuple_TESObjectREFR_AITimeStamp_vftable;
    uint32_t saved = etMemContextS;
    etMemContextS = 0x71;
    CombatBlackboardManager_AddMember(BSTSingletonImplicit_CombatBlackboardManager_QInstance(), key);
    etMemContextS = saved;
    return key;
}
}   // namespace ns_CombatBlackboardKey_BSTTuple_TESObjectREFR_AITimeStamp_ctor

// @f4 0x1411439a0  game/ai/combat/CombatBlackboard.h:54
namespace ns_CombatBlackboardMember_ctor_BSTTuple {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBlackboardMember_vftable_BSTTuple[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBlackboardMember_ctor_BSTTuple();
};
// Base class constructor.
void CombatBlackboardMemberBase_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBlackboardMember_ctor_BSTTuple()
{
    CombatBlackboardMemberBase_ctor(this);
    vftable = CombatBlackboardMember_vftable_BSTTuple;
    return this;
}
}   // namespace ns_CombatBlackboardMember_ctor_BSTTuple

// @f4 0x1411439d0  game/ai/combat/CombatPathBuilder.inl:203
namespace ns_CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyFlee_CombatPathingSearchPolicyTunnel {
struct Object;
struct Object2;
struct CombatPathingRequest;
struct CombatNavmeshSearch;

struct Object
{
    void* m0;
    uint8_t pad8[0x168];
    CombatPathingRequest* spRequest;
    uint8_t pad178[0x50];
    int eState;
    uint8_t pad1cc[0x4];
    void* pSearch;
    float m1d8;
    float m1dc;
    float m1e0;
    int m1e4;
};

struct Object2
{
    CombatNavmeshSearch* m0;
    void* m8;
    int m10;
    unsigned char m14;
    uint8_t pad15[0x3];
    int m18;
    unsigned char m1c;
};

struct CombatPathingRequest
{
    virtual void vf0();
    virtual void GetType();
    virtual void CopyTo();
    virtual void Write();
    virtual void Read();
    virtual void CheckValid();
    virtual void PrintDebugText();
    virtual void UpdateRequest();
    virtual unsigned char SetupSearch(void*);
};

struct CombatNavmeshSearch
{
    uint8_t pad0[0x170];
    void* spRequest;
};

extern "C" {
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern unsigned char CombatNavmeshSearchT_vftable_CombatPathingGoalPolicyFlee[];

void CombatNavmeshSearch_ctor(void*);
void CombatPathingSearchPolicyStandard_Setup_CombatNavmeshSearch(Object2*, void*);
float CombatTunnelPathController_CalculateTunnelCost(void*);
}

void* CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyFlee_CombatPathingSearchPolicyTunnel(Object* apArg1)
{
    CombatNavmeshSearch_ctor(apArg1);
    apArg1->pSearch = 0;
    apArg1->m1d8 = NiPoint3_ZERO;
    apArg1->m1dc = NiPoint3_ZERO_y;
    apArg1->m1e0 = NiPoint3_ZERO_z;
    (&apArg1->m1e4)[0] = 0;

    Object2* sub = (Object2*)((uint8_t*)apArg1 + 0x1e8);
    sub->m0 = 0;
    sub->m8 = 0;
    sub->m14 = 0;
    sub->m18 = 0;
    sub->m1c = 0;
    sub->m10 = 0x10000;

    CombatPathingRequest* goalPolicy = apArg1->spRequest;
    apArg1->m0 = CombatNavmeshSearchT_vftable_CombatPathingGoalPolicyFlee;
    unsigned char result2 = goalPolicy->SetupSearch(apArg1);
    if (result2 == 0)
        apArg1->eState = 2;

    apArg1->pSearch = apArg1;
    CombatPathingSearchPolicyStandard_Setup_CombatNavmeshSearch(sub, apArg1);

    CombatNavmeshSearch* pathBuilder = sub->m0;
    void* request = pathBuilder->spRequest;
    float result4 = CombatTunnelPathController_CalculateTunnelCost(request);

    sub->m1c = 0;
    (*(float*)&sub->m18) = result4;
    return apArg1;
}
}   // namespace ns_CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyFlee_CombatPathingSearchPolicyTunnel

// @f4 0x141143b60  game/ai/combat/CombatTunnelPath.inl:96
namespace ns_CombatNavmeshSearchTunnel_ctor_CombatPathingGoalPolicyFlee {
class CombatNavmeshSearchBase_CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyFlee_CombatPathingSearchPolicyTunnel {
public:
    CombatNavmeshSearchBase_CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyFlee_CombatPathingSearchPolicyTunnel();
    virtual ~CombatNavmeshSearchBase_CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyFlee_CombatPathingSearchPolicyTunnel();
    char pad[0x40];
};


template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchTunnel : public CombatNavmeshSearchBase_CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyFlee_CombatPathingSearchPolicyTunnel {
public:
    CombatNavmeshSearchTunnel();
    virtual ~CombatNavmeshSearchTunnel();
};

template <>
CombatNavmeshSearchTunnel<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>::CombatNavmeshSearchTunnel()
{
}
}   // namespace ns_CombatNavmeshSearchTunnel_ctor_CombatPathingGoalPolicyFlee

// @f4 0x141143b90  game/ai/combat/CombatPathBuilder.h:175
namespace ns_CombatPathBuilderT_ctor_CombatPathingGoalPolicyFlee {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatPathBuilderT_vftable_CombatPathingGoalPolicyFlee[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatPathBuilderT_ctor_CombatPathingGoalPolicyFlee(
    const BSTSmartPointer<CombatPathingRequest,BSTSmartPointerIntrusiveRefCount>& arspRequest,
    const BSTSmartPointer<BSPathingSolution,BSTSmartPointerIntrusiveRefCount>& arspSolution);
};
// Base class constructor.
void CombatPathBuilderOpen_ctor(CombatInventoryItem* item, const BSTSmartPointer<CombatPathingRequest,BSTSmartPointerIntrusiveRefCount>&,
    const BSTSmartPointer<BSPathingSolution,BSTSmartPointerIntrusiveRefCount>&);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatPathBuilderT_ctor_CombatPathingGoalPolicyFlee(
    const BSTSmartPointer<CombatPathingRequest,BSTSmartPointerIntrusiveRefCount>& arspRequest,
    const BSTSmartPointer<BSPathingSolution,BSTSmartPointerIntrusiveRefCount>& arspSolution)
{
    CombatPathBuilderOpen_ctor(this, arspRequest, arspSolution);
    vftable = CombatPathBuilderT_vftable_CombatPathingGoalPolicyFlee;
    return this;
}
}   // namespace ns_CombatPathBuilderT_ctor_CombatPathingGoalPolicyFlee

// @f4 0x141143da0  game/ai/combat/CombatPath.h:256
namespace ns_CombatPathT_ctor_CombatBehaviorFlee {
struct CombatPathRequestGeneric   // the members used here
{
    layout::BSTSmartPointer_CombatPathingRequest spRequest;   // 0x00
    layout::CombatPathingGoalPolicyFindCover GoalData;   // 0x08
    layout::CombatPathingSearchPolicyStandard SearchData;   // 0x18
};
struct CombatPathT   // the members used here
{
    char pad00[0xd0];
    layout::BSTSmartPointer_CombatPathingRequest spRequest;   // 0xd0
    layout::CombatPathingGoalPolicyFindCover GoalData;   // 0xd8
    layout::CombatPathingSearchPolicyStandard SearchData;   // 0xe8
};

uint64_t CombatSharedPathT_CombatCoveredPath_ctor_Actor(uint64_t, uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};

extern unsigned char CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover[];

uint64_t CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(CombatPathT* self, uint64_t apActor, CombatPathRequestGeneric* arRequest, uint64_t arDestination, uint64_t aParameters)
{
    CombatSharedPathT_CombatCoveredPath_ctor_Actor(reinterpret_cast<uint64_t>(self), apActor, aParameters);
    CombatPathingRequest* value261 = arRequest->spRequest.pPtr;
    self->spRequest.pPtr = value261;
    CombatPathingRequest* value361 = arRequest->spRequest.pPtr;
    if (!(value361 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value361)->value);
    }
    CombatNavmeshSearch* value481 = arRequest->GoalData.pSearch;
    self->GoalData.pSearch = value481;
    CombatCoverSearch* value591 = arRequest->GoalData.spCoverSearch.m_pObject;
    self->GoalData.spCoverSearch.m_pObject = value591;
    CombatCoverSearch* value701 = arRequest->GoalData.spCoverSearch.m_pObject;
    if (!(value701 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value701)->value);
    }
    self->GoalData.spCoverSearch.m_pObject = value701;
    CombatNavmeshSearch* value901 = arRequest->SearchData.pSearch;
    self->SearchData.pSearch = value901;
    CombatPathingRequest* value1011 = arRequest->SearchData.pRequest;
    self->SearchData.pRequest = value1011;
    const uint64_t value1121 = *reinterpret_cast<const uint64_t*>(reinterpret_cast<uint64_t>(arRequest) + 0x28);
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint64_t>(self) + 0xf8) = value1121;
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover);
    return reinterpret_cast<uint64_t>(self);
}
}   // namespace ns_CombatPathT_ctor_CombatBehaviorFlee

// @f4 0x141143e40  game/ai/combat/CombatPath.h:256
namespace ns_CombatPathT_ctor_CombatBehaviorFlee_2 {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatPath_ctor_Actor(void* path, void* a, void* b) throw();

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { CombatPath_ctor(this, a, b); }
    char data[0x38];
};

// src: RTTI (CombatCoveredPath)
class __declspec(novtable) CombatCoveredPath {
public:
    virtual ~CombatCoveredPath();
    CombatCoveredPath(void* a, void* b) { CombatCoveredPath_ctor_Actor(this, a, b); }
    char data[0x70];
};

// src: RTTI (CombatSharedPathT<Path>: a path plus shared data; the real constructor per Path)
template <class Path>
class __declspec(novtable) CombatSharedPathT {
public:
    virtual ~CombatSharedPathT();
    CombatSharedPathT(void* a, void* b) { Construct(this, a, b); }
    static void Construct(CombatSharedPathT<CombatPath>* path, void* a, void* b) { CombatSharedPathT_CombatPath_ctor_Actor(path, a, b); }
    static void Construct(CombatSharedPathT<CombatCoveredPath>* path, void* a, void* b) { CombatSharedPathT_CombatCoveredPath_ctor_Actor(path, a, b); }
    char data[sizeof(Path) + 0x50];
};

// src: RTTI (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathSmartPointer request;
    Goal goal;
    Search search;
};

// src: RTTI (CombatPathDestinationNone). Empty, and defined by another function of this unit (0x14114b540): only its
// name is needed here, so the empty last base and its copy (no code) are left out of CombatPathT below.

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request {
public:
    virtual ~CombatPathT();
    CombatPathT(void* apActor, const Request* arRequest, const Destination* arDestination, void* aParameters)
        : Path(apActor, aParameters), Request(*arRequest) {}
};

// src: RTTI (constructor of the CombatPathT whose vtable it stores)
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT(void*, const CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>*, const CombatPathDestinationNone*, void*);
}   // namespace ns_CombatPathT_ctor_CombatBehaviorFlee_2

// @f4 0x141143ee0  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatBehaviorFlee_3 {
class NiPoint3
{
public:
    NiPoint3(const NiPoint3& arSrc) : x(arSrc.x), y(arSrc.y), z(arSrc.z) {}

    float x;
    float y;
    float z;
};

extern NiPoint3 NiPoint3_ZERO;


template <class Path>
class CombatSharedPathT
{
public:
    CombatSharedPathT();
    virtual ~CombatSharedPathT();

    void* pSharedPath08;
    uint8_t aucPathData[0xd0 - 0x10];
};


template <class GoalPolicy, class SearchPolicy>
class CombatPathRequestGeneric
{
public:
    CombatPathRequestGeneric()
        : pRequester(0), pTarget(0), kGoalLocation(NiPoint3_ZERO), uiGoalFlags(0), pPathRequest(0), pPathResult(0),
          uiSearchFlags(0x10000), bComplete(false)
    {
    }

    void* pRequester;
    void* pTarget;
    NiPoint3 kGoalLocation;
    uint32_t uiGoalFlags;
    void* pPathRequest;
    void* pPathResult;
    uint32_t uiSearchFlags;
    bool bComplete;
};

template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    CombatPathT();
    virtual ~CombatPathT();
};

// src: PC_PDB_2019 0x141143ee0
template <>
CombatPathT<CombatSharedPathT<CombatCoveredPath>,
            CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>,
            CombatPathDestinationNone>::CombatPathT()
{
}
}   // namespace ns_CombatPathT_ctor_CombatBehaviorFlee_3

// @f4 0x141143f70  game/ai/combat/CombatPath.h:256
namespace ns_CombatPathT_ctor_CombatBehaviorFlee_4 {
extern "C" long _InterlockedIncrement(volatile long* addend);


// src: PDB 1.10.155
class CombatNavmeshSearch;
struct CombatPathingGoalPolicyFindCover {
    CombatNavmeshSearch* pSearch;
    RefCounted* spCoverSearch;
};


// src: PDB 1.10.155
struct CombatPathRequestGeneric {
    void* spRequest;
    CombatPathingGoalPolicyFindCover GoalData;
    CombatPathingSearchPolicyStandard SearchData;
};

// src: PDB 1.10.155
struct CombatPathT {
    void* __vftable;
    char pad00[0x90];
    void* spRequest;
    void* GoalData_pSearch;
    RefCounted* spCoverSearch;
    CombatPathingSearchPolicyStandard SearchData;
};

void CombatSharedPathT_CombatPath_ctor_Actor(void* apSharedPath, void* apActor, __int64 aParameters);
extern const unsigned char CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover[];

// CombatPathT<CombatSharedPathT<CombatPath>,CombatPathRequestGeneric<...>,CombatPathDestinationNone>
//   ::CombatPathT<...>  // src: PDB 1.10.155
void* CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(CombatPathT* apThis, void* apActor,
                    const CombatPathRequestGeneric* arRequest, const void* arDestination,
                    __int64 aParameters)
{
    CombatSharedPathT_CombatPath_ctor_Actor(apThis, apActor, aParameters);

    apThis->spRequest = arRequest->spRequest;
    if (arRequest->spRequest)
        _InterlockedIncrement(&((RefCounted*)arRequest->spRequest)->refCount);

    apThis->GoalData_pSearch = arRequest->GoalData.pSearch;

    apThis->spCoverSearch = arRequest->GoalData.spCoverSearch;
    RefCounted* coverSearch = arRequest->GoalData.spCoverSearch;
    if (coverSearch)
        _InterlockedIncrement(&coverSearch->refCount);
    apThis->spCoverSearch = coverSearch;

    apThis->SearchData = arRequest->SearchData;

    apThis->__vftable = (void*)CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover;
    return apThis;
}
}   // namespace ns_CombatPathT_ctor_CombatBehaviorFlee_4

// @f4 0x141144010  game/ai/combat/CombatPath.h:256
namespace ns_CombatPathT_ctor_CombatBehaviorFlee_5 {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatPath_ctor_Actor(void* path, void* a, void* b) throw();

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { CombatPath_ctor(this, a, b); }
    char data[0x38];
};


// src: RTTI (CombatSharedPathT<Path>: a path plus shared data; the real constructor per Path)
template <class Path>
class __declspec(novtable) CombatSharedPathT {
public:
    virtual ~CombatSharedPathT();
    CombatSharedPathT(void* a, void* b) { Construct(this, a, b); }
    static void Construct(CombatSharedPathT<CombatPath>* path, void* a, void* b) { CombatSharedPathT_CombatPath_ctor_Actor(path, a, b); }
    static void Construct(CombatSharedPathT<CombatCoveredPath>* path, void* a, void* b) { CombatSharedPathT_CombatCoveredPath_ctor_Actor(path, a, b); }
    char data[sizeof(Path) + 0x50];
};

// src: RTTI (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathSmartPointer request;
    Goal goal;
    Search search;
};

// src: RTTI (CombatPathDestinationNone). Empty, and defined by another function of this unit (0x14114b540): only its
// name is needed here, so the empty last base and its copy (no code) are left out of CombatPathT below.

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request {
public:
    virtual ~CombatPathT();
    CombatPathT(void* apActor, const Request* arRequest, const Destination* arDestination, void* aParameters)
        : Path(apActor, aParameters), Request(*arRequest) {}
};

// src: RTTI (constructor of the CombatPathT whose vtable it stores)
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT(void*, const CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>*, const CombatPathDestinationNone*, void*);
}   // namespace ns_CombatPathT_ctor_CombatBehaviorFlee_5

// @f4 0x1411440b0  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatBehaviorFlee_6 {
// src: RTTI (CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee,
// CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>). Constructor: the path base, then the request
// part's fields (no target, position from the global default point, flags 0/1), then the final vtable.

struct NiPoint3
{
    NiPoint3(const NiPoint3& rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
    float x, y, z;
};

extern const NiPoint3 NiPoint3_ZERO;   // default point

class CombatPath;

template <class T> class __declspec(novtable) CombatSharedPathT;
void CombatSharedPathT_CombatPath_ctor_CombatBehaviorChargingMovement(CombatSharedPathT<CombatPath>* path) throw();   // CombatSharedPathT<CombatPath>()

// src: RTTI (CombatSharedPathT<T>)
template <class T>
class __declspec(novtable) CombatSharedPathT
{
public:
    CombatSharedPathT() { CombatSharedPathT_CombatPath_ctor_CombatBehaviorChargingMovement(this); }
    virtual ~CombatSharedPathT();

    char unk08[0x98 - 0x08];
};


// src: RTTI (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric
{
public:
    CombatPathRequestGeneric()
        : target(0), targetObject(0), position(NiPoint3_ZERO), unk1c(0), unk20(0), unk28(0), flagA(0), flagB(1),
          done(false) {}

    void* target;          // +00
    void* targetObject;    // +08
    NiPoint3 position;     // +10
    uint32_t unk1c;        // +1c
    void* unk20;           // +20
    void* unk28;           // +28
    uint16_t flagA;        // +30
    uint16_t flagB;        // +32
    bool done;             // +34
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    CombatPathT() {}
    virtual ~CombatPathT();
};

template CombatPathT<CombatSharedPathT<CombatPath>,
                     CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>,
                     CombatPathDestinationNone>::CombatPathT();
}   // namespace ns_CombatPathT_ctor_CombatBehaviorFlee_6

// @f4 0x141144140  game/ai/combat/CombatPath.h:256
namespace ns_CombatPathT_ctor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover_CombatBehaviorFlee {
struct CombatPathRequestGeneric   // the members used here
{
    layout::BSTSmartPointer_CombatPathingRequest spRequest;   // 0x00
    layout::CombatPathingGoalPolicyFindCover GoalData;   // 0x08
    layout::CombatPathingSearchPolicyStandard SearchData;   // 0x18
};
struct CombatPathT   // the members used here
{
    char pad00[0x78];
    layout::BSTSmartPointer_CombatPathingRequest spRequest;   // 0x78
    layout::CombatPathingGoalPolicyFindCover GoalData;   // 0x80
    layout::CombatPathingSearchPolicyStandard SearchData;   // 0x90
};

uint64_t CombatCoveredPath_ctor_Actor(uint64_t, uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};

extern unsigned char CombatPathT_vftable_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover[];

uint64_t CombatPathT_ctor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover_CombatBehaviorFlee(CombatPathT* self, uint64_t apActor, CombatPathRequestGeneric* arRequest, uint64_t arDestination, uint64_t aParameters)
{
    CombatCoveredPath_ctor_Actor(reinterpret_cast<uint64_t>(self), apActor, aParameters);
    CombatPathingRequest* value261 = arRequest->spRequest.pPtr;
    self->spRequest.pPtr = value261;
    CombatPathingRequest* value331 = arRequest->spRequest.pPtr;
    if (!(value331 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value331)->value);
    }
    CombatNavmeshSearch* value451 = arRequest->GoalData.pSearch;
    self->GoalData.pSearch = value451;
    CombatCoverSearch* value561 = arRequest->GoalData.spCoverSearch.m_pObject;
    self->GoalData.spCoverSearch.m_pObject = value561;
    CombatCoverSearch* value671 = arRequest->GoalData.spCoverSearch.m_pObject;
    if (!(value671 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value671)->value);
    }
    self->GoalData.spCoverSearch.m_pObject = value671;
    CombatNavmeshSearch* value871 = arRequest->SearchData.pSearch;
    self->SearchData.pSearch = value871;
    CombatPathingRequest* value981 = arRequest->SearchData.pRequest;
    self->SearchData.pRequest = value981;
    const uint64_t value1091 = *reinterpret_cast<const uint64_t*>(reinterpret_cast<uint64_t>(arRequest) + 0x28);
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint64_t>(self) + 0xa0) = value1091;
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(CombatPathT_vftable_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover);
    return reinterpret_cast<uint64_t>(self);
}
}   // namespace ns_CombatPathT_ctor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover_CombatBehaviorFlee

// @f4 0x1411441d0  game/ai/combat/CombatPath.h:256
namespace ns_CombatPathT_ctor_CombatBehaviorFlee_7 {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatPath_ctor_Actor(void* path, void* a, void* b) throw();

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { CombatPath_ctor(this, a, b); }
    char data[0x38];
};

// src: RTTI (CombatCoveredPath)
class __declspec(novtable) CombatCoveredPath {
public:
    virtual ~CombatCoveredPath();
    CombatCoveredPath(void* a, void* b) { CombatCoveredPath_ctor_Actor(this, a, b); }
    char data[0x70];
};


// src: RTTI (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathSmartPointer request;
    Goal goal;
    Search search;
};

// src: RTTI (CombatPathDestinationNone). Empty, and defined by another function of this unit (0x14114b540): only its
// name is needed here, so the empty last base and its copy (no code) are left out of CombatPathT below.

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request {
public:
    virtual ~CombatPathT();
    CombatPathT(void* apActor, const Request* arRequest, const Destination* arDestination, void* aParameters)
        : Path(apActor, aParameters), Request(*arRequest) {}
};

// src: RTTI (constructor of the CombatPathT whose vtable it stores)
template CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT(void*, const CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>*, const CombatPathDestinationNone*, void*);
}   // namespace ns_CombatPathT_ctor_CombatBehaviorFlee_7

// @f4 0x141144270  game/ai/combat/CombatPath.h:252
namespace ns_CombatPathT_ctor_CombatBehaviorFlee_8 {
// src: RTTI (CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee,
// CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>). Constructor: the covered-path base, then the
// request part's fields (no target, position from the global default point, flags 0/1), then the final vtable.

struct NiPoint3
{
    NiPoint3(const NiPoint3& rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
    float x, y, z;
};

extern const NiPoint3 NiPoint3_ZERO;   // default point

class CombatCoveredPath;
void CombatCoveredPath_ctor(CombatCoveredPath* path) throw();   // CombatCoveredPath()

// src: RTTI (CombatCoveredPath)
class __declspec(novtable) CombatCoveredPath
{
public:
    CombatCoveredPath() { CombatCoveredPath_ctor(this); }
    virtual ~CombatCoveredPath();

    char unk08[0x78 - 0x08];
};


// src: RTTI (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric
{
public:
    CombatPathRequestGeneric()
        : target(0), targetObject(0), position(NiPoint3_ZERO), unk94(0), unk98(0), unka0(0), flagA(0), flagB(1),
          done(false) {}

    void* target;          // 78
    void* targetObject;    // 80
    NiPoint3 position;     // 88
    uint32_t unk94;        // 94
    void* unk98;           // 98
    void* unka0;           // a0
    uint16_t flagA;        // a8
    uint16_t flagB;        // aa
    bool done;             // ac
};

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    CombatPathT() {}
    virtual ~CombatPathT();
};

template CombatPathT<CombatCoveredPath,
                     CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>,
                     CombatPathDestinationNone>::CombatPathT();
}   // namespace ns_CombatPathT_ctor_CombatBehaviorFlee_8

// @f4 0x141144300  game/ai/combat/CombatPath.h:256
namespace ns_CombatPathT_ctor_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover {

// The source state copied from.  src: reasoned name
struct CombatPathRequestGeneric {
    RefCounted* spRequest;       // +0x00
    void* GoalData_pSearch;             // +0x08
    RefCounted* GoalData_spCoverSearch;       // +0x10
    void* SearchData_pSearch;             // +0x18
    void* SearchData_pRequest;             // +0x20
    void* f28;             // +0x28
};

// The combat path object.  src: reasoned name
struct CombatPath {
    void* vtable;          // +0x00
    char pad08[0x38];
    RefCounted* spRequest;       // +0x40
    void* GoalData_pSearch;             // +0x48
    RefCounted* GoalData_spCoverSearch;       // +0x50
    void* SearchData_pSearch;             // +0x58
    void* SearchData_pRequest;             // +0x60
    void* f68;             // +0x68
};

// The path's vtable.  src: RTTI
extern "C" char CombatPathT_vftable_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover[];

extern "C" void CombatPath_ctor(CombatPath* self, void* arg2, void* arg5, void* arg4);

// Copy-constructs the path state from the source.  src: RTTI
CombatPath* CombatPathT_ctor_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover(CombatPath* self, void* apActor, const CombatPathRequestGeneric* arRequest, void* arDestination, void* aParameters)
{
    CombatPath_ctor(self, apActor, aParameters, arDestination);

    self->spRequest = arRequest->spRequest;
    if (arRequest->spRequest != NULL)
        _InterlockedIncrement((long*)&arRequest->spRequest->refCount);

    self->GoalData_pSearch = arRequest->GoalData_pSearch;

    self->GoalData_spCoverSearch = arRequest->GoalData_spCoverSearch;
    RefCounted* pointer = arRequest->GoalData_spCoverSearch;
    if (pointer != NULL)
        _InterlockedIncrement((long*)&pointer->refCount);
    self->GoalData_spCoverSearch = pointer;

    self->SearchData_pSearch = arRequest->SearchData_pSearch;
    self->SearchData_pRequest = arRequest->SearchData_pRequest;
    self->f68 = arRequest->f28;

    self->vtable = CombatPathT_vftable_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover;

    return self;
}
}   // namespace ns_CombatPathT_ctor_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindCover

// @f4 0x141144380  game/ai/combat/CombatPath.h:256
namespace ns_CombatPathT_ctor_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee {
void CombatPath_ctor(void* path, void* a, void* b) throw();
void CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatCoveredPath_ctor_Actor(void* path, void* a, void* b) throw();
void CombatSharedPathT_CombatPath_ctor_Actor(void* path, void* a, void* b) throw();

// src: RTTI (CombatPath)
class __declspec(novtable) CombatPath {
public:
    virtual ~CombatPath();
    CombatPath(void* a, void* b) { CombatPath_ctor(this, a, b); }
    char data[0x38];
};


// src: RTTI (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric {
public:
    CombatPathSmartPointer request;
    Goal goal;
    Search search;
};

// src: RTTI (CombatPathDestinationNone). Empty, and defined by another function of this unit (0x14114b540): only its
// name is needed here, so the empty last base and its copy (no code) are left out of CombatPathT below.

// src: RTTI (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request {
public:
    virtual ~CombatPathT();
    CombatPathT(void* apActor, const Request* arRequest, const Destination* arDestination, void* aParameters)
        : Path(apActor, aParameters), Request(*arRequest) {}
};

// src: RTTI (constructor of the CombatPathT whose vtable it stores)
template CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT(void*, const CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>*, const CombatPathDestinationNone*, void*);
}   // namespace ns_CombatPathT_ctor_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x1411444a0  game/ai/combat/combatpathingrequestgeneric.h:59
namespace ns_CombatPathingRequestGeneric_ctor_CombatBehaviorFlee {
struct Object;
struct CombatPathingGoalPolicyFlee;
struct CombatPathingSearchPolicyStandard;

struct Object
{
	void** pVtable;
	char pad08[0x160];
	unsigned __int64 GoalData_pSearch;
	unsigned int GoalData_Location_x;
	unsigned int GoalData_Location_y;
	unsigned int GoalData_Location_z;
	unsigned int GoalData_fMinDistance;
	unsigned __int64 SearchData_pSearch;
	unsigned __int64 SearchData_pRequest;
	unsigned __int64 u190;
};

struct CombatPathingGoalPolicyFlee
{
	unsigned __int64 pSearch;
	unsigned int Location_x;
	unsigned int Location_y;
	unsigned int Location_z;
	unsigned int fMinDistance;
};

struct CombatPathingSearchPolicyStandard
{
	unsigned __int64 pSearch;
	unsigned __int64 pRequest;
	unsigned __int64 u10;
};

extern void* CombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyFlee[];
void CombatPathingRequest_ctor();

Object* CombatPathingRequestGeneric_ctor_CombatBehaviorFlee(Object* apThis, CombatPathingGoalPolicyFlee* arGoalPolicy, CombatPathingSearchPolicyStandard* arSearchPolicy)
{
	CombatPathingRequest_ctor();
	apThis->pVtable = CombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyFlee;
	apThis->GoalData_pSearch = arGoalPolicy->pSearch;
	apThis->GoalData_Location_x = arGoalPolicy->Location_x;
	apThis->GoalData_Location_y = arGoalPolicy->Location_y;
	apThis->GoalData_Location_z = arGoalPolicy->Location_z;
	apThis->GoalData_fMinDistance = arGoalPolicy->fMinDistance;
	apThis->SearchData_pSearch = arSearchPolicy->pSearch;
	apThis->SearchData_pRequest = arSearchPolicy->pRequest;
	apThis->u190 = arSearchPolicy->u10;
	return apThis;
}
}   // namespace ns_CombatPathingRequestGeneric_ctor_CombatBehaviorFlee

// @f4 0x141144530  game/ai/combat/combatpathingrequestgeneric.h:58
namespace ns_CombatPathingRequestGeneric_ctor_CombatBehaviorFlee_2 {
extern "C" void CombatPathingRequest_ctor(void* self);
extern uint8_t CombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyFlee[];
extern const float NiPoint3_ZERO;
extern const float NiPoint3_ZERO_y;
extern const float NiPoint3_ZERO_z;

struct CombatPathingRequestGeneric { void* vptr; char pad[0x160]; uint64_t GoalData_pSearch; float GoalData_Location[3]; float GoalData_fMinDistance; uint64_t SearchData_pSearch,SearchData_pRequest; uint32_t f190; uint8_t SearchData_bCanFloat; };
CombatPathingRequestGeneric* CombatPathingRequestGeneric_ctor_CombatBehaviorCloseMovement_2(CombatPathingRequestGeneric* self)
{
    CombatPathingRequest_ctor(self);
    self->vptr = CombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyFlee;
    uint64_t z = 0;
    self->GoalData_pSearch = z;
    self->GoalData_Location[0] = NiPoint3_ZERO;
    self->GoalData_Location[1] = NiPoint3_ZERO_y;
    self->GoalData_Location[2] = NiPoint3_ZERO_z;
    self->GoalData_fMinDistance = (uint32_t)z;
    self->SearchData_pSearch = z;
    self->SearchData_pRequest = z;
    self->SearchData_bCanFloat = (uint8_t)z;
    self->f190 = 0x10000;
    return self;
}
}   // namespace ns_CombatPathingRequestGeneric_ctor_CombatBehaviorFlee_2

// @f4 0x1411445b0  game/ai/combat/CombatBlackboard.inl:580
namespace ns_CombatStaticBlackboard_ctor_CombatBehaviorContextFlee {
struct CombatStaticBlackboardMemberBase {
    void** vtbl;
    uint64_t Name;
    uint32_t uiOffset;
    void InitField(void* target) {
        typedef void (__fastcall *Fn)(void*, void*);
        ((Fn)vtbl[3])(this, target);
    }
};

struct CombatStaticBlackboardMemberArray {
    CombatStaticBlackboardMemberBase** MemberArray_pBuffer;
    uint64_t unk08;
    uint32_t MemberArray_iSize;
    uint32_t unk14;
    uint32_t uiMemberSize;
};

extern "C" CombatStaticBlackboardMemberArray* BSTSingletonImplicit_QInstance_CombatBehaviorContextFlee();

struct Obj {
    uint8_t unk00[0x4];
    uint8_t dataBlock[1];

    // Clears the dynamic field storage block and initializes each registered field.
    // src: reasoned name
    Obj* InitFields();
};

Obj* Obj::InitFields() {
    CombatStaticBlackboardMemberArray* memberArray = BSTSingletonImplicit_QInstance_CombatBehaviorContextFlee();
    if (memberArray->MemberArray_iSize) {
        memset(dataBlock, 0, memberArray->uiMemberSize);
        for (uint32_t i = 0; i < memberArray->MemberArray_iSize; ++i) {
            CombatStaticBlackboardMemberBase* pmember = memberArray->MemberArray_pBuffer[i];
            pmember->InitField((uint8_t*)this + pmember->uiOffset);
        }
    }
    return this;
}
}   // namespace ns_CombatStaticBlackboard_ctor_CombatBehaviorContextFlee

// @f4 0x141144630
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* CombatStaticBlackboardMemberArray_ctor_CombatBehaviorContextFlee(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}

// @f4 0x141144650
namespace ns_CombatBehaviorContextFlee_ctor {
class CombatBehaviorContextFlee;
void CombatStaticBlackboard_ctor_CombatBehaviorContextFlee(void* apThis);

void* CombatBehaviorContextFlee_ctor(CombatBehaviorContextFlee* apThis)
{
	CombatStaticBlackboard_ctor_CombatBehaviorContextFlee(apThis);
	return apThis;
}
}   // namespace ns_CombatBehaviorContextFlee_ctor

// @f4 0x141144670  game/ai/combat/CombatBehaviorFlee.h:136
namespace ns_CombatBehaviorContextHide_ctor {
class TESWorldSpace;

class NiPoint3
{
public:
    NiPoint3(const NiPoint3& pt) : x(pt.x), y(pt.y), z(pt.z) {}
    float x, y, z;
};

extern const NiPoint3 NiPoint3_ZERO;   // NiPoint3::ZERO

class BGSWorldLocation
{
public:
    BGSWorldLocation() : Location(NiPoint3_ZERO), pWorldSpace(0) {}

    NiPoint3 Location;              // 0x00
    TESWorldSpace* pWorldSpace;     // 0x10
};


class CombatBehaviorContextFlee : public CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextFlee, CombatBehaviorContextBase> >
{
};

class CombatBehaviorContextHide : public CombatBehaviorContextFlee
{
public:
    CombatBehaviorContextHide();

    BGSWorldLocation UnreachableTargetWorldLoc;     // 0x00
    float fUnreachableTargetDistance;               // 0x18
};

// src: PC_PDB_2019 0x141144670
CombatBehaviorContextHide::CombatBehaviorContextHide() : fUnreachableTargetDistance(0.0f)
{
}
}   // namespace ns_CombatBehaviorContextHide_ctor

// @f4 0x141144790  game/ai/combat/CombatBehaviorMisc.h:197
namespace ns_CombatBehaviorMoveToReference_ctor_CombatBehaviorFlee {
class CombatBehaviorMoveToReference;
void CombatBehaviorFollowPath_ctor_CombatBehaviorMisc(void* apThis);

void* CombatBehaviorMoveToReference_ctor_CombatBehaviorFlee(CombatBehaviorMoveToReference* apThis)
{
	CombatBehaviorFollowPath_ctor_CombatBehaviorMisc(apThis);
	return apThis;
}
}   // namespace ns_CombatBehaviorMoveToReference_ctor_CombatBehaviorFlee

// @f4 0x1411447b0  game/ai/combat/CombatBehaviorFlee.cpp:73
namespace ns_CombatBehaviorTreeFlee_ctor {
// The behavior tree object constructed here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeFlee {
    const void* const* vtable;
};

// vtable of CombatBehaviorTreeFlee (src: RTTI)
extern const void* const CombatBehaviorTreeFlee_vftable[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);

// src: RTTI + STRING "Flee": constructor of CombatBehaviorTreeFlee
CombatBehaviorTreeFlee* ConstructCombatBehaviorTreeFlee(CombatBehaviorTreeFlee* tree)
{
    CombatBehaviorTree_ctor(tree, "Flee");
    tree->vtable = CombatBehaviorTreeFlee_vftable;
    return tree;
}
}   // namespace ns_CombatBehaviorTreeFlee_ctor

// @f4 0x1411447e0  game/ai/combat/CombatBehaviorFlee.cpp:767
namespace ns_CombatBehaviorTreeHide_ctor {
// The behavior tree object constructed here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeHide {
    const void* const* vtable;
};

// vtable of CombatBehaviorTreeHide (src: RTTI)
extern const void* const CombatBehaviorTreeHide_vftable[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);

// src: RTTI + STRING "Hide": constructor of CombatBehaviorTreeHide
CombatBehaviorTreeHide* ConstructCombatBehaviorTreeHide(CombatBehaviorTreeHide* tree)
{
    CombatBehaviorTree_ctor(tree, "Hide");
    tree->vtable = CombatBehaviorTreeHide_vftable;
    return tree;
}
}   // namespace ns_CombatBehaviorTreeHide_ctor

// @f4 0x141144b20
namespace ns_CombatBehaviorContext_CombatBehaviorContextFlee_dtor {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

PointerArray* BSTSingletonImplicit_QInstance_CombatBehaviorContextFlee(void* object);

void CombatBehaviorContext_CombatBehaviorContextFlee_dtor(void* object) {
    PointerArray* children = BSTSingletonImplicit_QInstance_CombatBehaviorContextFlee(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->DestroyObject(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextFlee_dtor

// @f4 0x141144b80
namespace ns_CombatBehaviorStaticBlackboard_dtor_CombatBehaviorContextFlee {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

PointerArray* BSTSingletonImplicit_QInstance_CombatBehaviorContextFlee(void* object);

void CombatBehaviorStaticBlackboard_dtor_CombatBehaviorContextFlee(void* object) {
    PointerArray* children = BSTSingletonImplicit_QInstance_CombatBehaviorContextFlee(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->DestroyObject(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace ns_CombatBehaviorStaticBlackboard_dtor_CombatBehaviorContextFlee

// @f4 0x141144e20
namespace ns_CombatPathBuilderT_dtor_CombatPathingGoalPolicyFlee {
struct Object {
    char pad00[0x80];
    char RayCastPath_spRequest[8];  // 80

    void CombatPathBuilderT_dtor_CombatPathingGoalPolicyFlee();
};
// Destructor of the member at +0x80.
void CombatRayCastPath_dtor(void* member);
// Base class destructor.
void CombatPathBuilder_dtor(Object* object);

// Destructor: destroy the member at +0x80, then the base.
void Object::CombatPathBuilderT_dtor_CombatPathingGoalPolicyFlee()
{
    CombatRayCastPath_dtor(RayCastPath_spRequest);
    CombatPathBuilder_dtor(this);
}
}   // namespace ns_CombatPathBuilderT_dtor_CombatPathingGoalPolicyFlee

// @f4 0x141144e80  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee {
extern "C" void* CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee;
extern "C" void CombatPath_Fail(void* self);
extern "C" void CombatSharedPathT_CombatCoveredPath_dtor(void* self);


struct CombatPathT {
    void* vtable;
    uint8_t unk08[0x0c];
    uint32_t eState;
    uint8_t unk18[0xb8];
    RefCounted* spRequest;
};

extern "C" void CombatPathT_dtor_CombatSharedPathT_CombatPathingGoalPolicyFlee_CombatPathDestinationNone(CombatPathT* self)
{
    self->vtable = &CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee;
    uint32_t v = self->eState - 1;
    if (v <= 3) {
        CombatPath_Fail(self);
    }
    RefCounted* p = self->spRequest;
    if (p != nullptr) {
        if (_InterlockedDecrement(&p->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(p);
            reinterpret_cast<void(__fastcall*)(void*, int)>(vt[0])(p, 1);
        }
    }
    CombatSharedPathT_CombatCoveredPath_dtor(self);
}
}   // namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x141144ed0  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee {
// DestroyFleeCombatPath: destructor of the fleeing-goal shared combat path.
// The vftable installed here is CombatPathT<CombatSharedPathT<CombatPath>,
// CombatPathRequestGeneric<Flee, Standard>, CombatPathDestinationNone>.
// src: RTTI (vftable named in the executable's symbol map at 0x142d6e908); name is a reasoned description of that type.
extern "C" {
    extern void* CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee;
    void CombatPath_Fail(void* self);
    void CombatSharedPathT_CombatPath_dtor_CombatPath(void* self);
}

struct CombatPathingRequest {
    void (**vtable)(CombatPathingRequest* self, uint32_t flags); // +0x00
    volatile long uiRefCount;                                // +0x08
};

struct CombatPathT {
    void* vftable;                    // +0x00
    uint8_t pad08[0x0c];              // +0x08 .. 0x14
    uint32_t eState;               // +0x14
    uint8_t pad18[0x80];              // +0x18 .. 0x98
    CombatPathingRequest* spRequest;       // +0x98
};

void DestroyFleeCombatPath(CombatPathT* self)
{
    self->vftable = &CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee;
    uint32_t state = self->eState;
    if ((uint32_t)(state - 1) <= 3)
        CombatPath_Fail(self);

    CombatPathingRequest* shared = self->spRequest;
    if (shared && _InterlockedDecrement(&shared->uiRefCount) == 0)
        shared->vtable[0](shared, 1);

    CombatSharedPathT_CombatPath_dtor_CombatPath(self);
}
}   // namespace ns_CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x141144f20  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee {
// vftable of CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation>.  src: RTTI
extern const void* const CombatPathT_vftable_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee[];

// A reference-counted object (BSIntrusiveRefCounted with a virtual destructor).
struct CombatPathingRequest {
    virtual ~CombatPathingRequest();  // scalar deleting destructor
    volatile long uiRefCount;  // 08
};

struct CombatPath {
    const void* const* vftable;  // 00
    char pad08[0xc];
    uint32_t eState;              // 14
    char pad18[0x60];
    CombatPathingRequest* spRequest;   // 78

    void CombatPathT_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee();
};
// Stop the path while it is pending or running.
void CombatPath_Fail(CombatPath* path);
// Base class destructor.
void CombatCoveredPath_dtor(CombatPath* path);

// src: RTTI - CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation> destructor.
void CombatPath::CombatPathT_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee()
{
    vftable = CombatPathT_vftable_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee;
    if (eState >= 1 && eState <= 4)
    {
        CombatPath_Fail(this);
    }
    CombatPathingRequest* object = spRequest;
    if (object != NULL && _InterlockedDecrement(&object->uiRefCount) == 0)
    {
        delete object;
    }
    CombatCoveredPath_dtor(this);
}
}   // namespace ns_CombatPathT_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x141144f70  game/ai/combat/CombatPath.h:257
namespace ns_CombatPathT_dtor_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee {
extern char CombatPathT_vftable_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee;

void CombatPath_Fail(void* object);
void* CombatPath_dtor(void* object);

struct CombatPathingRequest {
    virtual ~CombatPathingRequest();
    long uiRefCount;
};

struct CombatPathT {
    void* vtable;
    uint64_t field_08;
    uint32_t hActor;
    int32_t eState;
    uint64_t field_18;
    uint64_t RetryTimer;
    uint64_t WaitTimer;
    uint64_t spPathController;
    uint64_t field_38;
    CombatPathingRequest* spRequest;
};

// Restores the vtable, releases the state owned by the path, then runs the base destructor.
void* CombatPathT_dtor_CombatPath_CombatPathingGoalPolicyFlee_CombatPathDestinationNone(CombatPathT* object)
{
    object->vtable = &CombatPathT_vftable_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee;

    if (object->eState >= 1 && object->eState <= 4)
    {
        CombatPath_Fail(object);
    }

    CombatPathingRequest* shared = object->spRequest;
    if (shared)
    {
        if (_InterlockedDecrement(&shared->uiRefCount) == 0)
        {
            delete shared;
        }
    }

    return CombatPath_dtor(object);
}
}   // namespace ns_CombatPathT_dtor_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x141144fd0  game/ai/combat/CombatBlackboard.inl:601
namespace ns_CombatStaticBlackboard_dtor_CombatBehaviorContextFlee {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

PointerArray* BSTSingletonImplicit_QInstance_CombatBehaviorContextFlee(void* object);

void CombatStaticBlackboard_dtor_CombatBehaviorContextFlee(void* object) {
    PointerArray* children = BSTSingletonImplicit_QInstance_CombatBehaviorContextFlee(object);
    if (children->base.size != 0) {
        for (uint32_t i = 0; i < children->base.size; ++i) {
            ChildLink* pmember = static_cast<ChildLink**>(children->allocator.data)[i];
            pmember->DestroyObject(static_cast<char*>(object) + pmember->offset);
        }
    }
}
}   // namespace ns_CombatStaticBlackboard_dtor_CombatBehaviorContextFlee

// @f4 0x141145030
namespace ns_CombatStaticBlackboardMemberArray_dtor_CombatBehaviorContextFlee {
// The same machine code as BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>::~BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>(void) (0x140010ad0); the declarations below are named after that copy's types.

struct BGSProcedureBase_ParameterArray_Parameter;  // BGSProcedureBase::ParameterArray::Parameter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>
struct BGSProcedureBase_ParameterArray_ParameterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void CombatStaticBlackboardMemberArray_dtor_CombatBehaviorContextFlee();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSProcedureBase_ParameterArray_ParameterArray::CombatStaticBlackboardMemberArray_dtor_CombatBehaviorContextFlee()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_CombatStaticBlackboardMemberArray_dtor_CombatBehaviorContextFlee

// @f4 0x141145070
namespace ns_CombatBehaviorContextFlee_dtor {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

PointerArray* BSTSingletonImplicit_QInstance_CombatBehaviorContextFlee(void* object);

void CombatBehaviorContextFlee_dtor(void* object) {
    PointerArray* children = BSTSingletonImplicit_QInstance_CombatBehaviorContextFlee(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->DestroyObject(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace ns_CombatBehaviorContextFlee_dtor

// @f4 0x1411450d0
namespace ns_CombatBehaviorContextHide_dtor {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

PointerArray* BSTSingletonImplicit_QInstance_CombatBehaviorContextFlee(void* object);

void CombatBehaviorContextHide_dtor(void* object) {
    PointerArray* children = BSTSingletonImplicit_QInstance_CombatBehaviorContextFlee(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->DestroyObject(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace ns_CombatBehaviorContextHide_dtor

// @f4 0x141145130
namespace ns_CombatBehaviorFlee_dtor {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_pObject) {
			m_pObject->DecRefCount();
		}
	}

	T* m_pObject;
};

// Two reference-counted pointers; CombatBehaviorFlee_dtor releases both, the second first.
struct CombatBehaviorFlee
{
	NiPointer<NiRefObject> spPath;   // 00
	NiPointer<NiRefObject> spAimController;  // 08

	void CombatBehaviorFlee_dtor();
};

void CombatBehaviorFlee::CombatBehaviorFlee_dtor()
{
	spAimController.Release();
	spPath.Release();
}
}   // namespace ns_CombatBehaviorFlee_dtor

// @f4 0x141145180
namespace ns_CombatBehaviorFleeBase_dtor {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_pObject) {
			m_pObject->DecRefCount();
		}
	}

	T* m_pObject;
};

// Two reference-counted pointers; CombatBehaviorFleeBase_dtor releases both, the second first.
struct CombatBehaviorFleeBase
{
	NiPointer<NiRefObject> spPath;   // 00
	NiPointer<NiRefObject> spAimController;  // 08

	void CombatBehaviorFleeBase_dtor();
};

void CombatBehaviorFleeBase::CombatBehaviorFleeBase_dtor()
{
	spAimController.Release();
	spPath.Release();
}
}   // namespace ns_CombatBehaviorFleeBase_dtor

// @f4 0x1411451d0
namespace ns_CombatBehaviorFleeThroughDoor_dtor {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_pObject) {
			m_pObject->DecRefCount();
		}
	}

	T* m_pObject;
};

// Two reference-counted pointers; CombatBehaviorFleeThroughDoor_dtor releases both, the second first.
struct CombatBehaviorFleeThroughDoor
{
	NiPointer<NiRefObject> spPath;   // 00
	NiPointer<NiRefObject> spAimController;  // 08

	void CombatBehaviorFleeThroughDoor_dtor();
};

void CombatBehaviorFleeThroughDoor::CombatBehaviorFleeThroughDoor_dtor()
{
	spAimController.Release();
	spPath.Release();
}
}   // namespace ns_CombatBehaviorFleeThroughDoor_dtor

// @f4 0x141145220
namespace ns_CombatBehaviorFleeToAlly_dtor {
// src: PDB 1.10.155
struct NiRefObject
{
  virtual void dtr_NiRefObject(); // vtable slot 0
  virtual void DeleteThis();      // vtable slot 1
  volatile long m_uiRefCount;     // offset 8
};

// src: PDB 1.10.155
struct CombatBehaviorFleeToAlly
{
  NiRefObject* spPath;           // offset 0
  NiRefObject* spAimController;  // offset 8

  // CombatBehaviorFleeToAlly::~CombatBehaviorFleeToAlly  // src: PDB 1.10.155
  void CombatBehaviorFleeToAlly_dtor();
};

void CombatBehaviorFleeToAlly::CombatBehaviorFleeToAlly_dtor()
{
  NiRefObject* object;
  long remaining;

  object = spAimController;
  if (object != nullptr)
  {
    remaining = _InterlockedDecrement(&object->m_uiRefCount);
    if (remaining == 0)
      object->DeleteThis();
  }

  object = spPath;
  if (object != nullptr)
  {
    remaining = _InterlockedDecrement(&object->m_uiRefCount);
    if (remaining == 0)
      object->DeleteThis();
  }
}
}   // namespace ns_CombatBehaviorFleeToAlly_dtor

// @f4 0x141145270
namespace ns_CombatBehaviorFleeToCover_dtor {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_pObject) {
			m_pObject->DecRefCount();
		}
	}

	T* m_pObject;
};

// Five reference-counted pointers; CombatBehaviorFleeToCover_dtor releases them last to first.
struct CombatBehaviorFleeToCover
{
	NiPointer<NiRefObject> spPath;  // 00
	NiPointer<NiRefObject> spAimController;  // 08
	NiPointer<NiRefObject> spCoverLocation;  // 10
	NiPointer<NiRefObject> spCoverSearch;  // 18
	NiPointer<NiRefObject> spCoverSearchResult;  // 20

	void CombatBehaviorFleeToCover_dtor();
};

void CombatBehaviorFleeToCover::CombatBehaviorFleeToCover_dtor()
{
	spCoverSearchResult.Release();
	spCoverSearch.Release();
	spCoverLocation.Release();
	spAimController.Release();
	spPath.Release();
}
}   // namespace ns_CombatBehaviorFleeToCover_dtor

// @f4 0x1411453c0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorFlee {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyFlee;

class CombatPathingSearchPolicyStandard;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlee@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlee@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlee@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlee@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>> : public AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorFlee

// @f4 0x141145410
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorFlee {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyFlee;

class CombatPathingSearchPolicyStandard;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlee@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlee@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlee@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlee@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>> : public AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorFlee

// @f4 0x141145460
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatBehaviorFlee {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyFlee;

class CombatPathingSearchPolicyStandard;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlee@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlee@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlee@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlee@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>> : public AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatBehaviorFlee

// @f4 0x1411454b0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatPath_CombatBehaviorFlee {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyFlee;

class CombatPathingSearchPolicyStandard;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlee@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlee@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlee@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlee@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>> : public AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatPath_CombatBehaviorFlee

// @f4 0x141145500
namespace ns_AutoRegisterCombatPathingRequestGeneric_scalar_deleting_dtor_CombatPathingGoalPolicyFlee {
extern const void* const IBSTCreator_CombatObjectBase_vftable[];
extern const void* const IPathBuilderFactoryBase_vftable[];
extern const void* const IBSTCreator_BSPathingRequest_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI AutoRegisterCombatPathingRequestGenericOfCombatPathingGoalPolicyFlee; REASONED destroys the object and conditionally releases its storage.
void* DeleteAutoRegisterCombatPathingRequestGenericOfCombatPathingGoalPolicyFlee(void* object, uint32_t flags) {
    auto vtables = static_cast<const void* const**>(object);
    vtables[5] = IBSTCreator_CombatObjectBase_vftable;
    vtables[4] = IBSTCreator_CombatObjectBase_vftable;
    vtables[3] = IBSTCreator_CombatObjectBase_vftable;
    vtables[2] = IBSTCreator_CombatObjectBase_vftable;
    vtables[1] = IPathBuilderFactoryBase_vftable;
    vtables[0] = IBSTCreator_BSPathingRequest_vftable;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatPathingRequestGeneric_scalar_deleting_dtor_CombatPathingGoalPolicyFlee

// @f4 0x141145580
namespace ns_AutoRegisterCombatPathingRequestGenericPath_scalar_deleting_dtor_CombatPathingGoalPolicyFlee {
extern const void* const IBSTCreator_CombatObjectBase_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI AutoRegisterCombatPathingRequestGenericPathOfCombatPathingGoalPolicyFlee; REASONED destroys the object and conditionally releases its storage.
void* DeleteAutoRegisterCombatPathingRequestGenericPathOfCombatPathingGoalPolicyFlee(void* object, uint32_t flags) {
    auto vtables = static_cast<const void* const**>(object);
    vtables[3] = IBSTCreator_CombatObjectBase_vftable;
    vtables[2] = IBSTCreator_CombatObjectBase_vftable;
    vtables[1] = IBSTCreator_CombatObjectBase_vftable;
    vtables[0] = IBSTCreator_CombatObjectBase_vftable;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatPathingRequestGenericPath_scalar_deleting_dtor_CombatPathingGoalPolicyFlee

// @f4 0x1411455e0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorFlee {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyFlee;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlee@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlee@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlee@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorFlee

// @f4 0x141145630
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorFlee {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyFlee;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlee@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlee@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlee@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorFlee

// @f4 0x141145680
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatBehaviorFlee {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyFlee;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlee@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlee@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlee@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatBehaviorFlee

// @f4 0x1411456d0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyFlee;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlee@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlee@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlee@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x141145720
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathingRequestGeneric_CombatPathingGoalPolicyFlee {
struct MemoryManager;
struct PathingRequestCreator
{
    const void* vtable;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const void* IBSTCreator_BSPathingRequest_vftable[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

PathingRequestCreator* AutoRegisterCreator_scalar_deleting_dtor_CombatPathingGoalPolicyFlee(PathingRequestCreator* creator, uint32_t flags)
{
    creator->vtable = IBSTCreator_BSPathingRequest_vftable;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, creator, false);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathingRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x141145770
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatBehaviorFlee {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyFlee;

class CombatPathingSearchPolicyStandard;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlee@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlee@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatBehaviorFlee

// @f4 0x1411457c0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorFlee {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyFlee;

class CombatPathingSearchPolicyStandard;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlee@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlee@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorFlee

// @f4 0x141145810
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatBehaviorFlee {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyFlee;

class CombatPathingSearchPolicyStandard;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlee@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlee@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatBehaviorFlee

// @f4 0x141145860
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatBehaviorFlee {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyFlee;

class CombatPathingSearchPolicyStandard;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlee@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlee@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatBehaviorFlee

// @f4 0x1411458b0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatPathingRequestGeneric_CombatPathingGoalPolicyFlee {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BSPathingRequest;

class CombatPathingGoalPolicyFlee;

class CombatPathingSearchPolicyStandard;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, int T1> class BSTSmartPointerPathingFactoryManager;

template <class T0, class T1> class CombatPathingRequestGeneric;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBSPathingRequest@@@@)
template <>
struct IBSTCreator<BSPathingRequest> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFlee@@VCombatPathingSearchPolicyStandard@@@@VBSPathingRequest@@@@)
template <>
struct BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, BSPathingRequest> : public IBSTCreator<BSPathingRequest> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFlee@@VCombatPathingSearchPolicyStandard@@@@VBSPathingRequest@@@@V?$BSTSmartPointerPathingFactoryManager@VBSPathingRequest@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>> : public BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, BSPathingRequest> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatPathingRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x141145900
namespace ns_AutoRegisterPathBuilderFactory_scalar_deleting_dtor_CombatPathingGoalPolicyFlee {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatPathingGoalPolicyFlee;

class CombatPathingSearchPolicyStandard;

template <class T0, class T1> class AutoRegisterPathBuilderFactory;

template <class T0, class T1> class CombatPathingRequestGeneric;

// src: RTTI (.?AV?$AutoRegisterPathBuilderFactory@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFlee@@VCombatPathingSearchPolicyStandard@@@@VCombatPathingRequestBuilder@@@@)
template <>
class AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder> : public CombatPathingRequestBuilder {
public:
    virtual ~AutoRegisterPathBuilderFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>* object, unsigned int flags)
{
    object->AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>::~AutoRegisterPathBuilderFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterPathBuilderFactory_scalar_deleting_dtor_CombatPathingGoalPolicyFlee

// @f4 0x141145950
namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_CombatPathingGoalPolicyFlee {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BSPathingRequest;

class CombatPathingGoalPolicyFlee;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class T0, class T1, int T2> struct AutoRegisterSmartPtrDerivedPathingType;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, int T1> class BSTSmartPointerPathingFactoryManager;

template <class T0, class T1> class CombatPathingRequestGeneric;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBSPathingRequest@@@@)
template <>
struct IBSTCreator<BSPathingRequest> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFlee@@VCombatPathingSearchPolicyStandard@@@@VBSPathingRequest@@@@)
template <>
struct BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, BSPathingRequest> : public IBSTCreator<BSPathingRequest> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFlee@@VCombatPathingSearchPolicyStandard@@@@VBSPathingRequest@@@@V?$BSTSmartPointerPathingFactoryManager@VBSPathingRequest@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>> : public BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, BSPathingRequest> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFlee@@VCombatPathingSearchPolicyStandard@@@@V?$BSTSmartPointerPathingFactoryManager@VBSPathingRequest@@$0EA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AU?$AutoRegisterSmartPtrDerivedPathingType@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFlee@@VCombatPathingSearchPolicyStandard@@@@VBSPathingRequest@@$0EA@@@)
template <>
struct AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, BSPathingRequest, 64> : public AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>> {
public:
    virtual ~AutoRegisterSmartPtrDerivedPathingType() {}
};

// src: RTTI (slot 0 of AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, BSPathingRequest, 64>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, BSPathingRequest, 64>* object, unsigned int flags)
{
    object->AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, BSPathingRequest, 64>::~AutoRegisterSmartPtrDerivedPathingType();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_CombatPathingGoalPolicyFlee

// @f4 0x1411459a0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorFlee {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyFlee;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlee@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorFlee

// @f4 0x1411459f0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorFlee {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyFlee;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlee@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorFlee

// @f4 0x141145a40
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatBehaviorFlee {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyFlee;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlee@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatBehaviorFlee

// @f4 0x141145a90
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationNone;

class CombatPathingGoalPolicyFlee;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlee@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x141145ae0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathingRequestGeneric_CombatPathingGoalPolicyFlee {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BSPathingRequest;

class CombatPathingGoalPolicyFlee;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathingRequestGeneric;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBSPathingRequest@@@@)
template <>
struct IBSTCreator<BSPathingRequest> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFlee@@VCombatPathingSearchPolicyStandard@@@@VBSPathingRequest@@@@)
template <>
struct BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, BSPathingRequest> : public IBSTCreator<BSPathingRequest> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, BSPathingRequest>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, BSPathingRequest>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, BSPathingRequest>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathingRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x141145b30
namespace ns_CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_SettingT {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class GameSettingCollection;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorFunc1;

template <class T> class CombatBehaviorTreeConditionalNode;

template <class T> class SettingT;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(SettingT<GameSettingCollection>*), SettingT<GameSettingCollection>*>>>>>* object);  // CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(SettingT<GameSettingCollection>*), SettingT<GameSettingCollection>*>>>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(SettingT<GameSettingCollection>*), SettingT<GameSettingCollection>*>>>>>'s vtable, .?AV?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6A_NM@ZV?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6AMPEAV?$SettingT@VGameSettingCollection@@@@@ZPEAV1@@@@@@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(SettingT<GameSettingCollection>*), SettingT<GameSettingCollection>*>>>>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_SettingT

// @f4 0x141145b90
namespace ns_CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_CombatBehaviorMemberFunc_Actor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T> class CombatBehaviorTreeConditionalNode;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>>>* object);  // CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>>>'s vtable, .?AV?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VActor@@P81@EBA_NXZ@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const>>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_CombatBehaviorMemberFunc_Actor

// @f4 0x141145bf0
namespace ns_CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_CombatBehaviorContextFlee {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorContextFlee;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T> class CombatBehaviorTreeConditionalNode;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextFlee, bool (CombatBehaviorContextFlee::*)() const>>>* object);  // CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextFlee, bool (CombatBehaviorContextFlee::*)() const>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextFlee, bool (CombatBehaviorContextFlee::*)() const>>>'s vtable, .?AV?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextFlee@@P81@EBA_NXZ@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextFlee, bool (CombatBehaviorContextFlee::*)() const>>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_CombatBehaviorContextFlee

// @f4 0x141145c50
namespace ns_CombatBehaviorTreeCreateContextNode_scalar_deleting_dtor_CombatBehaviorContextFlee {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorContextFlee;

template <class T> class CombatBehaviorTreeCreateContextNode;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeCreateContextNode<CombatBehaviorContextFlee>* object);  // CombatBehaviorTreeCreateContextNode<CombatBehaviorContextFlee>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeCreateContextNode<CombatBehaviorContextFlee>'s vtable, .?AV?$CombatBehaviorTreeCreateContextNode@VCombatBehaviorContextFlee@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeCreateContextNode<CombatBehaviorContextFlee>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_scalar_deleting_dtor_CombatBehaviorContextFlee

// @f4 0x141145cb0
namespace ns_CombatBehaviorTreeCreateContextNode_scalar_deleting_dtor_CombatBehaviorContextHide {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorContextHide;

template <class T> class CombatBehaviorTreeCreateContextNode;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeCreateContextNode<CombatBehaviorContextHide>* object);  // CombatBehaviorTreeCreateContextNode<CombatBehaviorContextHide>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeCreateContextNode<CombatBehaviorContextHide>'s vtable, .?AV?$CombatBehaviorTreeCreateContextNode@VCombatBehaviorContextHide@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeCreateContextNode<CombatBehaviorContextHide>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_scalar_deleting_dtor_CombatBehaviorContextHide

// @f4 0x141145d10
namespace ns_CombatBehaviorTreeNodeEvaluateFunction_scalar_deleting_dtor_CombatBehaviorContextFlee {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorContextFlee;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T> class CombatBehaviorTreeNodeEvaluateFunction;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextFlee, bool (CombatBehaviorContextFlee::*)() const>>>* object);  // CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextFlee, bool (CombatBehaviorContextFlee::*)() const>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextFlee, bool (CombatBehaviorContextFlee::*)() const>>>'s vtable, .?AV?$CombatBehaviorTreeNodeEvaluateFunction@V?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextFlee@@P81@EBA_NXZ@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextFlee, bool (CombatBehaviorContextFlee::*)() const>>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeEvaluateFunction_scalar_deleting_dtor_CombatBehaviorContextFlee

// @f4 0x141145d70
namespace ns_CombatBehaviorTreeNodeEvaluateFunction_scalar_deleting_dtor_CombatState {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatState;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T> class CombatBehaviorTreeNodeEvaluateFunction;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)()>>>* object);  // CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)()>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)()>>>'s vtable, .?AV?$CombatBehaviorTreeNodeEvaluateFunction@V?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatState@@P81@EAA_NXZ@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)()>>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeEvaluateFunction_scalar_deleting_dtor_CombatState

// @f4 0x141145dd0
namespace ns_CombatBehaviorTreeNodeEvaluateFunction_scalar_deleting_dtor_CombatBehaviorUnaryExpression {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatState;

struct OpNot;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T> class CombatBehaviorTreeNodeEvaluateFunction;

template <class T0, class T1> class CombatBehaviorUnaryExpression;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)()>, OpNot>>>* object);  // CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)()>, OpNot>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)()>, OpNot>>>'s vtable, .?AV?$CombatBehaviorTreeNodeEvaluateFunction@V?$CombatBehaviorExpression@V?$CombatBehaviorUnaryExpression@V?$CombatBehaviorMemberFunc@VCombatState@@P81@EAA_NXZ@@UOpNot@@@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)()>, OpNot>>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeEvaluateFunction_scalar_deleting_dtor_CombatBehaviorUnaryExpression

// @f4 0x141145e30
namespace ns_CombatBehaviorTreeNodeObject1_scalar_deleting_dtor_CombatBehaviorEnableBlackboardFlag {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorEnableBlackboardFlag;

class CombatBlackboardFlag;

template <class T0, class T1> class CombatBehaviorTreeNodeObject1;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject1<CombatBehaviorEnableBlackboardFlag, CombatBlackboardFlag*>* object);  // CombatBehaviorTreeNodeObject1<CombatBehaviorEnableBlackboardFlag, CombatBlackboardFlag*>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject1<CombatBehaviorEnableBlackboardFlag, CombatBlackboardFlag*>'s vtable, .?AV?$CombatBehaviorTreeNodeObject1@VCombatBehaviorEnableBlackboardFlag@@PEAVCombatBlackboardFlag@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject1<CombatBehaviorEnableBlackboardFlag, CombatBlackboardFlag*>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_scalar_deleting_dtor_CombatBehaviorEnableBlackboardFlag

// @f4 0x141145e90
namespace ns_CombatBehaviorTreeNodeObject1_scalar_deleting_dtor_CombatBehaviorFlee {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorFlee;

template <class T0, class T1> class CombatBehaviorTreeNodeObject1;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject1<CombatBehaviorFlee, float>* object);  // CombatBehaviorTreeNodeObject1<CombatBehaviorFlee, float>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject1<CombatBehaviorFlee, float>'s vtable, .?AV?$CombatBehaviorTreeNodeObject1@VCombatBehaviorFlee@@M@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject1<CombatBehaviorFlee, float>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_scalar_deleting_dtor_CombatBehaviorFlee

// @f4 0x141145ef0
namespace ns_CombatBehaviorTreeNodeObject2_scalar_deleting_dtor_CombatBehaviorFaceAngle {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorFaceAngle;

template <class T0, class T1, class T2> class CombatBehaviorTreeNodeObject2;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject2<CombatBehaviorFaceAngle, float, bool>* object);  // CombatBehaviorTreeNodeObject2<CombatBehaviorFaceAngle, float, bool>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject2<CombatBehaviorFaceAngle, float, bool>'s vtable, .?AV?$CombatBehaviorTreeNodeObject2@VCombatBehaviorFaceAngle@@M_N@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject2<CombatBehaviorFaceAngle, float, bool>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject2_scalar_deleting_dtor_CombatBehaviorFaceAngle

// @f4 0x141145f50
namespace ns_CombatBehaviorTreeNodeObject2_scalar_deleting_dtor_CombatBehaviorMoveToReference {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorMoveToReference;

class TESObjectREFR;

template <class T> class CombatBehaviorExpression;

template <class T> class CombatBehaviorFunc;

template <class T0, class T1, class T2> class CombatBehaviorTreeNodeObject2;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject2<CombatBehaviorMoveToReference, CombatBehaviorExpression<CombatBehaviorFunc<TESObjectREFR* (*)()>>, float>* object);  // CombatBehaviorTreeNodeObject2<CombatBehaviorMoveToReference, CombatBehaviorExpression<CombatBehaviorFunc<TESObjectREFR* (*)()>>, float>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject2<CombatBehaviorMoveToReference, CombatBehaviorExpression<CombatBehaviorFunc<TESObjectREFR* (*)()>>, float>'s vtable, .?AV?$CombatBehaviorTreeNodeObject2@VCombatBehaviorMoveToReference@@V?$CombatBehaviorExpression@V?$CombatBehaviorFunc@P6APEAVTESObjectREFR@@XZ@@@@M@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject2<CombatBehaviorMoveToReference, CombatBehaviorExpression<CombatBehaviorFunc<TESObjectREFR* (*)()>>, float>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject2_scalar_deleting_dtor_CombatBehaviorMoveToReference

// @f4 0x141145fb0
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorFlee_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorFlee;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorFlee>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorFlee>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorFlee>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorFlee@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorFlee>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorFlee_scalar_deleting_dtor

// @f4 0x141146010
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorFleeThroughDoor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorFleeThroughDoor;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorFleeThroughDoor>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorFleeThroughDoor>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorFleeThroughDoor>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorFleeThroughDoor@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorFleeThroughDoor>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorFleeThroughDoor

// @f4 0x141146070
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorFleeToAlly {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorFleeToAlly;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorFleeToAlly>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorFleeToAlly>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorFleeToAlly>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorFleeToAlly@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorFleeToAlly>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorFleeToAlly

// @f4 0x1411460d0
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorFleeToCover {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorFleeToCover;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorFleeToCover>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorFleeToCover>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorFleeToCover>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorFleeToCover@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorFleeToCover>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorFleeToCover

// @f4 0x141146130
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorForceSuccess {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorForceSuccess;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorForceSuccess>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorForceSuccess>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorForceSuccess>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorForceSuccess@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorForceSuccess>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorForceSuccess

// @f4 0x141146190
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorHide_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorHide;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorHide>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorHide>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorHide>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorHide@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorHide>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorHide_scalar_deleting_dtor

// @f4 0x1411461f0
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorPanic_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorPanic;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorPanic>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorPanic>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorPanic>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorPanic@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorPanic>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorPanic_scalar_deleting_dtor

// @f4 0x141146250
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorTrackTarget {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorTrackTarget;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorTrackTarget>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorTrackTarget>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorTrackTarget>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorTrackTarget@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorTrackTarget>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorTrackTarget

// @f4 0x1411462b0
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorEnableBlackboardFlag {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorEnableBlackboardFlag;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorEnableBlackboardFlag>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorEnableBlackboardFlag>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorEnableBlackboardFlag>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorEnableBlackboardFlag@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorEnableBlackboardFlag>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorEnableBlackboardFlag

// @f4 0x141146310
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorFaceAngle {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorFaceAngle;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFaceAngle>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorFaceAngle>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFaceAngle>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorFaceAngle@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFaceAngle>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorFaceAngle

// @f4 0x141146370
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlee_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorFlee;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFlee>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorFlee>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFlee>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorFlee@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFlee>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlee_scalar_deleting_dtor

// @f4 0x1411463d0
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorFleeThroughDoor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorFleeThroughDoor;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFleeThroughDoor>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorFleeThroughDoor>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFleeThroughDoor>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorFleeThroughDoor@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFleeThroughDoor>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorFleeThroughDoor

// @f4 0x141146430
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorFleeToAlly {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorFleeToAlly;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFleeToAlly>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorFleeToAlly>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFleeToAlly>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorFleeToAlly@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFleeToAlly>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorFleeToAlly

// @f4 0x141146490
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorFleeToCover {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorFleeToCover;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFleeToCover>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorFleeToCover>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFleeToCover>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorFleeToCover@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFleeToCover>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorFleeToCover

// @f4 0x1411464f0
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorForceSuccess {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorForceSuccess;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorForceSuccess>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorForceSuccess>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorForceSuccess>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorForceSuccess@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorForceSuccess>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorForceSuccess

// @f4 0x141146550
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorHide_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorHide;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorHide>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorHide>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorHide>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorHide@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorHide>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorHide_scalar_deleting_dtor

// @f4 0x1411465b0
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorMoveToReference {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorMoveToReference;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorMoveToReference>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorMoveToReference>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorMoveToReference>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorMoveToReference@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorMoveToReference>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorMoveToReference

// @f4 0x141146610
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorPanic {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorPanic;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorPanic>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorPanic>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorPanic>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorPanic@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorPanic>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorPanic

// @f4 0x141146670
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorTrackTarget {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorTrackTarget;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorTrackTarget>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorTrackTarget>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorTrackTarget>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorTrackTarget@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorTrackTarget>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorTrackTarget

// @f4 0x1411466d0
namespace ns_CombatBlackboardKey_scalar_deleting_dtor_BSTTuple {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class AITimeStamp;

class TESObjectREFR;

template <class T0, class T1> struct BSTTuple;

template <class T> class CombatBlackboardKey;

void CombatBlackboardMemberBase_dtor(CombatBlackboardKey<BSTTuple<TESObjectREFR*, AITimeStamp>>* object);  // CombatBlackboardKey<BSTTuple<TESObjectREFR*, AITimeStamp>>'s destructor

// src: RTTI (slot 0 of CombatBlackboardKey<BSTTuple<TESObjectREFR*, AITimeStamp>>'s vtable, .?AV?$CombatBlackboardKey@U?$BSTTuple@PEAVTESObjectREFR@@VAITimeStamp@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBlackboardKey<BSTTuple<TESObjectREFR*, AITimeStamp>>* object, unsigned int flags)
{
    CombatBlackboardMemberBase_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBlackboardKey_scalar_deleting_dtor_BSTTuple

// @f4 0x141146730
namespace ns_CombatBlackboardMember_scalar_deleting_dtor_BSTTuple {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class AITimeStamp;

class CombatBlackboardMemberBase;

class TESObjectREFR;

template <class T0, class T1> struct BSTTuple;

template <class T0, class T1> class CombatBlackboardMember;

void CombatBlackboardMemberBase_dtor(CombatBlackboardMember<CombatBlackboardMemberBase, BSTTuple<TESObjectREFR*, AITimeStamp>>* object);  // CombatBlackboardMember<CombatBlackboardMemberBase, BSTTuple<TESObjectREFR*, AITimeStamp>>'s destructor

// src: RTTI (slot 0 of CombatBlackboardMember<CombatBlackboardMemberBase, BSTTuple<TESObjectREFR*, AITimeStamp>>'s vtable, .?AV?$CombatBlackboardMember@VCombatBlackboardMemberBase@@U?$BSTTuple@PEAVTESObjectREFR@@VAITimeStamp@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBlackboardMember<CombatBlackboardMemberBase, BSTTuple<TESObjectREFR*, AITimeStamp>>* object, unsigned int flags)
{
    CombatBlackboardMemberBase_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBlackboardMember_scalar_deleting_dtor_BSTTuple

// @f4 0x141146790
namespace ns_CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyFlee_CombatPathingSearchPolicyTunnel {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatPathingGoalPolicyFlee;

class CombatPathingSearchPolicyStandard;

template <class T0, class T1> class CombatNavmeshSearchT;

template <class T> class CombatPathingSearchPolicyTunnel;

void CombatNavmeshSearch_dtor(CombatNavmeshSearchT<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>* object);  // CombatNavmeshSearchT<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>'s destructor

// src: RTTI (slot 0 of CombatNavmeshSearchT<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>'s vtable, .?AV?$CombatNavmeshSearchT@VCombatPathingGoalPolicyFlee@@V?$CombatPathingSearchPolicyTunnel@VCombatPathingSearchPolicyStandard@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatNavmeshSearchT<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>* object, unsigned int flags)
{
    CombatNavmeshSearch_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyFlee_CombatPathingSearchPolicyTunnel

// @f4 0x1411467f0
namespace ns_CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyFlee_CombatPathingSearchPolicyStandard {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatPathingGoalPolicyFlee;

class CombatPathingSearchPolicyStandard;

template <class T0, class T1> class CombatNavmeshSearchT;

void CombatNavmeshSearch_dtor(CombatNavmeshSearchT<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>* object);  // CombatNavmeshSearchT<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>'s destructor

// src: RTTI (slot 0 of CombatNavmeshSearchT<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>'s vtable, .?AV?$CombatNavmeshSearchT@VCombatPathingGoalPolicyFlee@@VCombatPathingSearchPolicyStandard@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatNavmeshSearchT<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>* object, unsigned int flags)
{
    CombatNavmeshSearch_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyFlee_CombatPathingSearchPolicyStandard

// @f4 0x141146850
namespace ns_CombatNavmeshSearchTunnel_scalar_deleting_dtor_CombatPathingGoalPolicyFlee {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatPathingGoalPolicyFlee;

class CombatPathingSearchPolicyStandard;

template <class T0, class T1> class CombatNavmeshSearchTunnel;

void CombatNavmeshSearch_dtor(CombatNavmeshSearchTunnel<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>* object);  // CombatNavmeshSearchTunnel<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>'s destructor

// src: RTTI (slot 0 of CombatNavmeshSearchTunnel<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>'s vtable, .?AV?$CombatNavmeshSearchTunnel@VCombatPathingGoalPolicyFlee@@VCombatPathingSearchPolicyStandard@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatNavmeshSearchTunnel<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>* object, unsigned int flags)
{
    CombatNavmeshSearch_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatNavmeshSearchTunnel_scalar_deleting_dtor_CombatPathingGoalPolicyFlee

// @f4 0x1411468b0
namespace ns_CombatPathBuilderT_scalar_deleting_dtor_CombatPathingGoalPolicyFlee {
void CombatRayCastPath_dtor(void* subobject);
void CombatPathBuilder_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI CombatPathBuilderTOfCombatPathBuilderOpen; REASONED; destroys the object and conditionally releases its storage.
void* CombatPathBuilderT_scalar_deleting_dtor_CombatPathingGoalPolicyFlee(void* object, uint32_t flags) {
    CombatRayCastPath_dtor(static_cast<unsigned char*>(object) + 0x80);
    CombatPathBuilder_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_CombatPathBuilderT_scalar_deleting_dtor_CombatPathingGoalPolicyFlee

// @f4 0x141146920
namespace ns_CombatPathT_scalar_deleting_dtor_CombatBehaviorFlee {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>.  src: RTTI
struct CombatPathT {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t eState;
    char unknown18[0xb8];
    CombatPathRefObject* spRequest;
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlee@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@6B@
extern const void* const CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee[];
void CombatPath_Fail(CombatPathT* path);
void CombatSharedPathT_CombatCoveredPath_dtor(CombatPathT* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT* CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicyFlee_SearchPolicyStandard_DestinationNone_ScalarDeletingDestructor(CombatPathT* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee;
    if (path->eState - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->spRequest;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatSharedPathT_CombatCoveredPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatBehaviorFlee

// @f4 0x1411469b0
namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee {
// src: RTTI (vtable symbol in the image) - CombatPathT<Flee/Standard/None> initializer, virtual slot 0.
extern "C" void CombatSharedPathT_CombatPath_dtor_CombatPath(void* self);
extern "C" void CombatPath_Fail(void* self);
extern "C" void MemoryManager_Deallocate(void* a, void* b, void* c);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);

extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

// Ref-counted destination handle: vtable at +0, intrusive count at +8.
struct CombatPathingRequest {
    virtual ~CombatPathingRequest();
    volatile long uiRefCount;
};

class CombatPath {};


template <class P, class R, class D>
class CombatPathT {
public:
    CombatPathT(unsigned int flags)
    {
        if (eState >= 1 && eState <= 4)
            CombatPath_Fail(this);

        CombatPathingRequest* destination = spRequest;
        if (destination && _InterlockedDecrement(&destination->uiRefCount) == 0)
            delete destination;

        CombatSharedPathT_CombatPath_dtor_CombatPath(this);

        if (flags & 1) {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
        }
    }

    virtual void reservedSlot() {}

    uint64_t field08;
    uint32_t hActor;
    uint32_t eState;
    uint64_t data00, RetryTimer, WaitTimer, spPathController, data04, spPath, spMeetPartnerPath, spPartnerPath;
    uint64_t spPartnerFollowPath, spMovementRequest, PartnerArray_pBuffer, data0b, data0c, data0d, UpdateTimer, data0f;
    CombatPathingRequest* spRequest;
};

// Emit the exact specialization named by the image's vtable symbol.
template class CombatPathT<CombatSharedPathT<CombatPath>,
                           CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>,
                           CombatPathDestinationNone>;
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x141146a40
namespace ns_CombatPathT_scalar_deleting_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>.  src: RTTI
struct CombatPathT {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t eState;
    char unknown18[0x60];
    CombatPathRefObject* spRequest;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlee@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@6B@
extern const void* const CombatPathT_vftable_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee[];
void CombatPath_Fail(CombatPathT* path);
void CombatCoveredPath_dtor(CombatPathT* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT* CombatPathT_CoveredPath_RequestGeneric_GoalPolicyFlee_SearchPolicyStandard_DestinationNone_ScalarDeletingDestructor(CombatPathT* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee;
    if (path->eState - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->spRequest;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatCoveredPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x141146ad0
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>.  src: RTTI
struct CombatPathT {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t eState;
    char unknown18[0x28];
    CombatPathRefObject* spRequest;
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFlee@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@6B@
extern const void* const CombatPathT_vftable_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee[];
void CombatPath_Fail(CombatPathT* path);
void CombatPath_dtor(CombatPathT* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT* CombatPathT_Path_RequestGeneric_GoalPolicyFlee_SearchPolicyStandard_DestinationNone_ScalarDeletingDestructor(CombatPathT* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee;
    if (path->eState - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathRefObject* shared = path->spRequest;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x141146b60
namespace ns_CombatPathingRequestGeneric_scalar_deleting_dtor_CombatPathingGoalPolicyFlee {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatPathingGoalPolicyFlee;

class CombatPathingSearchPolicyStandard;

template <class T0, class T1> class CombatPathingRequestGeneric;

void CombatPathingRequest_dtor(CombatPathingRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>* object);  // CombatPathingRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>'s destructor

// src: RTTI (slot 0 of CombatPathingRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>'s vtable, .?AV?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFlee@@VCombatPathingSearchPolicyStandard@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatPathingRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>* object, unsigned int flags)
{
    CombatPathingRequest_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatPathingRequestGeneric_scalar_deleting_dtor_CombatPathingGoalPolicyFlee

// @f4 0x141146bc0
namespace ns_CombatBehaviorContextFlee_scalar_deleting_dtor {
// src: PC_PDB_2019 0x141146bc0
// Game/AI/Combat/CombatBehaviorFlee.cpp: CombatBehaviorContextFlee::`scalar deleting destructor'

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

// The global memory manager and its initialization state.
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// A BSTArray<CombatStaticBlackboardMemberBase*>.
struct CombatStaticBlackboardMemberArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
    CombatStaticBlackboardMemberBase* GetAt(unsigned int uiIndex) const { return static_cast<CombatStaticBlackboardMemberBase**>(data)[uiIndex]; }
};

// BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<
//     CombatBehaviorContextFlee, CombatBehaviorContextBase>>>::QInstance
CombatStaticBlackboardMemberArray* BSTSingletonImplicit_QInstance_CombatBehaviorContextFlee();

template <class T>
class CombatBehaviorContext
{
public:
    ~CombatBehaviorContext()
    {
        CombatStaticBlackboardMemberArray* pArray = BSTSingletonImplicit_QInstance_CombatBehaviorContextFlee();
        if (pArray->size)
        {
            for (unsigned int i = 0; i < pArray->size; ++i)
            {
                CombatStaticBlackboardMemberBase* pMember = pArray->GetAt(i);
                pMember->Destruct(this + pMember->uiOffset);
            }
        }
    }
};

class CombatBehaviorContextFlee : public CombatBehaviorContext<CombatBehaviorContextFlee>
{
};

void* CombatBehaviorContextFlee_scalar_deleting_dtor(CombatBehaviorContextFlee* pContext, unsigned int uiFlags)
{
    pContext->~CombatBehaviorContextFlee();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(pContext, false);
    return pContext;
}
}   // namespace ns_CombatBehaviorContextFlee_scalar_deleting_dtor

// @f4 0x141146c60
namespace ns_CombatBehaviorContextHide_scalar_deleting_dtor {
// src: PC_PDB_2019 0x141146c60
// Game/AI/Combat/CombatBehaviorFlee.cpp: CombatBehaviorContextHide::`scalar deleting destructor'

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

// The global memory manager and its initialization state.
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// A BSTArray<CombatStaticBlackboardMemberBase*>.
struct CombatStaticBlackboardMemberArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
    CombatStaticBlackboardMemberBase* GetAt(unsigned int uiIndex) const { return static_cast<CombatStaticBlackboardMemberBase**>(data)[uiIndex]; }
};

// BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<
//     CombatBehaviorContextHide, CombatBehaviorContextBase>>>::QInstance
CombatStaticBlackboardMemberArray* BSTSingletonImplicit_QInstance_CombatBehaviorContextFlee();

template <class T>
class CombatBehaviorContext
{
public:
    ~CombatBehaviorContext()
    {
        CombatStaticBlackboardMemberArray* pArray = BSTSingletonImplicit_QInstance_CombatBehaviorContextFlee();
        if (pArray->size)
        {
            for (unsigned int i = 0; i < pArray->size; ++i)
            {
                CombatStaticBlackboardMemberBase* pMember = pArray->GetAt(i);
                pMember->Destruct(this + pMember->uiOffset);
            }
        }
    }
};

class CombatBehaviorContextHide : public CombatBehaviorContext<CombatBehaviorContextHide>
{
};

void* CombatBehaviorContextHide_scalar_deleting_dtor(CombatBehaviorContextHide* pContext, unsigned int uiFlags)
{
    pContext->~CombatBehaviorContextHide();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(pContext, false);
    return pContext;
}
}   // namespace ns_CombatBehaviorContextHide_scalar_deleting_dtor

// @f4 0x141146d00
namespace ns_CombatBehaviorFaceAngle_scalar_deleting_dtor {
// CombatBehaviorFaceAngle::`scalar deleting destructor' // src: PDB 1.10.155

struct CombatBehaviorFaceAngle; // src: PDB 1.10.155

void __fastcall CombatBehaviorFaceAngle_dtor(CombatBehaviorFaceAngle* thisptr);
void __fastcall MemoryManager_UpdateInitState(unsigned char* cbuffer, unsigned* uinitFence);
void __fastcall MemoryManager_Deallocate(unsigned char* cbuffer, void* ptr, int a3);

extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

CombatBehaviorFaceAngle* __fastcall CombatBehaviorFaceAngle_scalar_deleting_dtor(CombatBehaviorFaceAngle* thisptr, int deallocate) {
  CombatBehaviorFaceAngle_dtor(thisptr);
  if (deallocate & 1) {
    if (MemoryManager_Instance_uiinitFence != 2) {
      MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, thisptr, 0);
  }
  return thisptr;
}
}   // namespace ns_CombatBehaviorFaceAngle_scalar_deleting_dtor

// @f4 0x141146d60
namespace ns_CombatBehaviorFlee_scalar_deleting_dtor {
struct CombatBehaviorFlee;
struct CombatAimController;
struct CombatPath;

struct CombatBehaviorFlee
{
    CombatPath* spPath_m_pObject; // +0x0
    CombatAimController* spAimController_m_pObject; // +0x8
};

struct CombatAimController
{
    virtual void vf0();
    virtual void DeleteThis(int);
    int m_uiRefCount; // +0x8
};

struct CombatPath
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorFlee_scalar_deleting_dtor(CombatBehaviorFlee* apArg1, int apArg2)
{
    if (apArg1->spAimController_m_pObject != 0)
    {
        CombatAimController* value = apArg1->spAimController_m_pObject;
        long count0 = _InterlockedDecrement((long*)&apArg1->spAimController_m_pObject->m_uiRefCount);
        if (count0 == 0)
        {
            value->DeleteThis(apArg2);
        }
    }
    if (apArg1->spPath_m_pObject != 0)
    {
        CombatPath* value2 = apArg1->spPath_m_pObject;
        if (_InterlockedDecrement((long*)&apArg1->spPath_m_pObject->m_uiRefCount) == 0)
        {
            value2->DeleteThis();
        }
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
}   // namespace ns_CombatBehaviorFlee_scalar_deleting_dtor

// @f4 0x141146df0
namespace ns_CombatBehaviorFleeThroughDoor_scalar_deleting_dtor {
struct CombatBehaviorFleeThroughDoor;
struct CombatAimController;
struct CombatPath;

struct CombatBehaviorFleeThroughDoor
{
    CombatPath* spPath_m_pObject; // +0x0
    CombatAimController* spAimController_m_pObject; // +0x8
};

struct CombatAimController
{
    virtual void vf0();
    virtual void DeleteThis(int);
    int m_uiRefCount; // +0x8
};

struct CombatPath
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorFleeThroughDoor_scalar_deleting_dtor(CombatBehaviorFleeThroughDoor* apArg1, int apArg2)
{
    if (apArg1->spAimController_m_pObject != 0)
    {
        CombatAimController* value = apArg1->spAimController_m_pObject;
        long count0 = _InterlockedDecrement((long*)&apArg1->spAimController_m_pObject->m_uiRefCount);
        if (count0 == 0)
        {
            value->DeleteThis(apArg2);
        }
    }
    if (apArg1->spPath_m_pObject != 0)
    {
        CombatPath* value2 = apArg1->spPath_m_pObject;
        if (_InterlockedDecrement((long*)&apArg1->spPath_m_pObject->m_uiRefCount) == 0)
        {
            value2->DeleteThis();
        }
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
}   // namespace ns_CombatBehaviorFleeThroughDoor_scalar_deleting_dtor

// @f4 0x141146e80
namespace ns_CombatBehaviorFleeToAlly_scalar_deleting_dtor {
struct CombatBehaviorFleeToAlly;
struct CombatAimController;
struct CombatPath;

struct CombatBehaviorFleeToAlly
{
    CombatPath* spPath_m_pObject; // +0x0
    CombatAimController* spAimController_m_pObject; // +0x8
};

struct CombatAimController
{
    virtual void vf0();
    virtual void DeleteThis(int);
    int m_uiRefCount; // +0x8
};

struct CombatPath
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorFleeToAlly_scalar_deleting_dtor(CombatBehaviorFleeToAlly* apArg1, int apArg2)
{
    if (apArg1->spAimController_m_pObject != 0)
    {
        CombatAimController* value = apArg1->spAimController_m_pObject;
        long count0 = _InterlockedDecrement((long*)&apArg1->spAimController_m_pObject->m_uiRefCount);
        if (count0 == 0)
        {
            value->DeleteThis(apArg2);
        }
    }
    if (apArg1->spPath_m_pObject != 0)
    {
        CombatPath* value2 = apArg1->spPath_m_pObject;
        if (_InterlockedDecrement((long*)&apArg1->spPath_m_pObject->m_uiRefCount) == 0)
        {
            value2->DeleteThis();
        }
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
}   // namespace ns_CombatBehaviorFleeToAlly_scalar_deleting_dtor

// @f4 0x141146f10
namespace ns_CombatBehaviorFleeToCover_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorFleeToCover_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorFleeToCover_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatBehaviorFleeToCover_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorFleeToCover_scalar_deleting_dtor

// @f4 0x141146f70
namespace ns_CombatBehaviorMoveToReference_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorFollowPath_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorMoveToReference_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatBehaviorFollowPath_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorMoveToReference_scalar_deleting_dtor

// @f4 0x141146fd0
namespace ns_CombatBehaviorTrackTarget_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTrackTarget_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTrackTarget_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatBehaviorTrackTarget_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTrackTarget_scalar_deleting_dtor

// @f4 0x141147030  game/ai/combat/CombatBehaviorContext.inl:23
namespace ns_CombatBehaviorContext_CombatBehaviorContextFlee_Abort {
class CombatBehaviorContextFlee;
template <class T> class CombatBehaviorContext {
public:
    void Abort();
    void Fail();
};

// Partial layout: only the three fields needed by Abort are known here.
class CombatBehaviorThread {
public:
    enum State { Normal = 0, Failed = 1, Aborted = 2 };
    struct Flags {
        uint32_t bits;
        bool abortDuringUpdate() const { return (bits >> 3) & 1; }
        void clearAbort() { bits &= ~(1u << 3); }
    };
    State& state() { return *reinterpret_cast<State*>(reinterpret_cast<char*>(this) + 0x148); }
    Flags& flags() { return *reinterpret_cast<Flags*>(reinterpret_cast<char*>(this) + 0x150); }
    CombatBehaviorThread* parent() {
        return *reinterpret_cast<CombatBehaviorThread**>(reinterpret_cast<char*>(this) + 0x160);
    }
};

// Current behavior thread; no published name for this TLS variable.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
struct CombatBehaviorAccessors
{
    static CombatBehaviorThread* GetThread() { return CombatBehaviorController_pCurrentThread; }
};

// src: PC_PDB_2019 0x141147030
template <> void CombatBehaviorContext<CombatBehaviorContextFlee>::Abort() {
    CombatBehaviorThread* pthread = CombatBehaviorAccessors::GetThread();
    if (pthread->state() == CombatBehaviorThread::Aborted && pthread->flags().abortDuringUpdate() && (!pthread->parent() || pthread->parent()->state() != CombatBehaviorThread::Aborted)) {
            pthread->state() = CombatBehaviorThread::Normal;
            pthread->flags().clearAbort();
        }
    Fail();
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextFlee_Abort

// @f4 0x1411470a0  game/ai/combat/CombatBehaviorTreeNode.inl:287
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextFlee_Abort {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorContext_CombatBehaviorContextFlee_Abort(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeCreateContextNode_CombatBehaviorContextFlee_Abort(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeCreateContextNode_CombatBehaviorContextFlee_Abort(BehaviorThread* apThread)
{
    CombatBehaviorContext_CombatBehaviorContextFlee_Abort(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextFlee_Abort

// @f4 0x1411470b0  game/ai/combat/CombatBehaviorTreeNode.inl:287
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextHide_Abort {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorContext_CombatBehaviorContextFlee_Abort(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeCreateContextNode_CombatBehaviorContextHide_Abort(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeCreateContextNode_CombatBehaviorContextHide_Abort(BehaviorThread* apThread)
{
    CombatBehaviorContext_CombatBehaviorContextFlee_Abort(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextHide_Abort

// @f4 0x1411470c0  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_Abort_CombatBehaviorEnableBlackboardFlag {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorEnableBlackboardFlag;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorEnableBlackboardFlag>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorEnableBlackboardFlag>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Abort_CombatBehaviorEnableBlackboardFlag

// @f4 0x1411470f0  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFaceAngle_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorFaceAngle;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFaceAngle>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFaceAngle>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFaceAngle_Abort

// @f4 0x141147120  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlee_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorFlee;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFlee>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFlee>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlee_Abort

// @f4 0x141147150  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeThroughDoor_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorFleeThroughDoor;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFleeThroughDoor>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFleeThroughDoor>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeThroughDoor_Abort

// @f4 0x141147180  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToAlly_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorFleeToAlly;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFleeToAlly>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFleeToAlly>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToAlly_Abort

// @f4 0x1411471b0  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToCover_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorFleeToCover;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFleeToCover>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFleeToCover>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToCover_Abort

// @f4 0x1411471e0  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceSuccess_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorForceSuccess;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorForceSuccess>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorForceSuccess>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceSuccess_Abort

// @f4 0x141147210  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorHide_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorHide;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorHide>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorHide>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorHide_Abort

// @f4 0x141147240  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorMoveToReference_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorMoveToReference;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorMoveToReference>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorMoveToReference>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorMoveToReference_Abort

// @f4 0x141147270  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPanic_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorPanic;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorPanic>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorPanic>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPanic_Abort

// @f4 0x1411472a0  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorTrackTarget_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorTrackTarget;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorTrackTarget>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorTrackTarget>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorTrackTarget_Abort

// @f4 0x1411472d0  bssystem/BSTSmartPointer.h:416
namespace ns_BSTSmartPointerIntrusiveRefCount_Acquire_CombatPathingGoalPolicyFlee {
extern "C" long _InterlockedIncrement(long volatile*);
struct CombatPathingRequestGeneric {
    char m_pad_0x0[0x8];
    long uiRefCount;
};

CombatPathingRequestGeneric* BSTSmartPointerIntrusiveRefCount_Acquire_CombatPathingGoalPolicyFlee(CombatPathingRequestGeneric* apPtr) { if (apPtr) _InterlockedIncrement(&apPtr->uiRefCount); return apPtr; }
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_Acquire_CombatPathingGoalPolicyFlee

// @f4 0x141147a50  game/ai/combat/CombatPathBuilder.inl:219
namespace ns_CombatNavmeshSearchT_AddStartNode_CombatPathingGoalPolicyFlee_CombatPathingSearchPolicyTunnel {
// CombatNavmeshSearchT<CombatPathingGoalPolicyFlee,
//                      CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::AddStartNode
// Game/AI/Combat/CombatBehaviorFlee.cpp (CombatBehaviorFlee.obj)
//
// The start node is built in `node` (flags first) and copied; the copy is what goes to the key, the
// out-of-line heuristic and AddNode, so the copy's stores follow the member order and the key reloads
// the triangle index from the copy after the virtual QNavmeshID call.

template <class T>
class BSTSmartPointer
{
public:
    T* pPtr;  // +0x00

    T* operator->() const { return pPtr; }
};

class BSNavmesh
{
public:
    virtual ~BSNavmesh();
    virtual unsigned int QNavmeshID() const = 0;  // slot 1
};

struct BSFastNavmeshTriHandle
{
    BSNavmesh* pNavmesh;        // +0x00
    unsigned short iTriangle;   // +0x08

    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& arHandle) : pNavmesh(arHandle.pNavmesh), iTriangle(arHandle.iTriangle) {}

    unsigned int QKey() const { return (pNavmesh->QNavmeshID() << 16) | iTriangle; }
};

struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle
{
    NiPoint3 Location;  // +0x10
};

struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle
{
    int iEdge;  // +0x10
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
public:
    enum { FLAG_PREFERRED = 4 };

    float fDistance;            // +0x20
    unsigned short usUserData;  // +0x24
    unsigned char ucGoalIndex;  // +0x26
    unsigned char Flags;      // +0x27

    CombatNavmeshSearchNode() {}
    CombatNavmeshSearchNode(const BSFastNavmeshTriLocation& arLocation, bool abPreferred)
    {
        Flags = abPreferred ? FLAG_PREFERRED : 0;
        pNavmesh = arLocation.pNavmesh;
        iTriangle = arLocation.iTriangle;
        Location = arLocation.Location;
        fDistance = 0.0f;
        usUserData = 0;
        ucGoalIndex = 0;
    }
};

template <class NODE, class LINK>
class AStarNode;

class CombatPathingSearchArea
{
public:
    bool CheckPreferredLocation(const NiPoint3& arLocation, float afRadius) const;
};

class CombatPathingRequest
{
public:
    unsigned int uiRefCount;                           // +0x00
    unsigned int uiRequestID;                          // +0x04
    NiPoint3 kStartLocations[15];                      // +0x08
    float fActorHeight;                                // +0xBC
    float fRadius;                                     // +0xC0 (ActorAttributes.fRadius)
    NiPoint3 kGoalLocations[12];                       // +0xC4
    unsigned int uiFlags;                              // +0x154
    NiPointer<CombatPathingSearchArea> spSearchArea;   // +0x158
};

template <class NODE, class LINK, int SIZE>
class AStarSearch
{
public:
    virtual ~AStarSearch();

    AStarNode<NODE, LINK>* AddNode(unsigned __int64 auiKey, const NODE& arNode, float afCost, float afHeuristic);

    AStarNode<NODE, LINK>* AddStartNode(unsigned __int64 auiKey, const NODE& arNode, float afCost, float afHeuristic)
    {
        AStarNode<NODE, LINK>* pNode = AddNode(auiKey, arNode, afCost, afHeuristic);
        if (!pStartAStarNode)
            pStartAStarNode = pNode;
        return pNode;
    }

    void* apOpenList[35];                       // +0x008
    AStarNode<NODE, LINK>* pStartAStarNode;     // +0x120
    AStarNode<NODE, LINK>* pGoalAStarNode;      // +0x128
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>
{
public:
    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddStartNode(
        const BSFastNavmeshTriLocation& arStartNode, float afCost) = 0;

    bool IsPreferredLocation(const NiPoint3& arLocation) const
    {
        CombatPathingSearchArea* pSearchArea = spRequest->spSearchArea;
        return pSearchArea && pSearchArea->CheckPreferredLocation(arLocation, spRequest->fRadius);
    }

    void* apSearchData[8];                                // +0x130
    BSTSmartPointer<CombatPathingRequest> spRequest;      // +0x170
    void* apSearchState[11];                              // +0x178
};

// 24 bytes in PC_PDB_2019 (base at +464 of the search); GetHeuristic is out of line (0x1411fabc0).
class CombatPathingGoalPolicyRetreat
{
public:
    float GetHeuristic(const CombatNavmeshSearchNode& arNode);

    CombatNavmeshSearch* pSearch;  // +0x00
};

class CombatPathingGoalPolicyFlee : public CombatPathingGoalPolicyRetreat
{
};

class CombatPathingSearchPolicyStandard
{
public:
    unsigned int GetNodeKey(const CombatNavmeshSearchNode& arNode) const { return arNode.QKey(); }

    CombatNavmeshSearch* pSearch;    // +0x00
    float fCostMult;  // +0x08
};

template <class POLICY>
class CombatPathingSearchPolicyTunnel : public POLICY
{
public:
    float fTunnelCost;  // +0x0C
    bool bTunneled;     // +0x10
};

template <class GOAL_POLICY, class SEARCH_POLICY>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GOAL_POLICY, public SEARCH_POLICY
{
public:
    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddStartNode(
        const BSFastNavmeshTriLocation& arStartNode, float afCost);
};

// src: PC_PDB_2019 0x141147a50
template <>
AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*
CombatNavmeshSearchT<CombatPathingGoalPolicyFlee,
                     CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::AddStartNode(
    const BSFastNavmeshTriLocation& arStartNode, float afCost)
{
    CombatNavmeshSearchNode node(arStartNode, IsPreferredLocation(arStartNode.Location));
    CombatNavmeshSearchNode kStartNode(node);
    return AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::AddStartNode(
        GetNodeKey(kStartNode), kStartNode, afCost, GetHeuristic(kStartNode));
}
}   // namespace ns_CombatNavmeshSearchT_AddStartNode_CombatPathingGoalPolicyFlee_CombatPathingSearchPolicyTunnel

// @f4 0x141147b50  game/ai/combat/CombatPathBuilder.inl:219
namespace ns_CombatNavmeshSearchT_AddStartNode_CombatPathingGoalPolicyFlee_CombatPathingSearchPolicyStandard {
// CombatNavmeshSearchT<CombatPathingGoalPolicyFlee,
//                      CombatPathingSearchPolicyStandard>::AddStartNode
// Game/AI/Combat/CombatBehaviorFlee.cpp (CombatBehaviorFlee.obj)
//
// The start node is built in `node` (flags first) and copied; the copy is what goes to the key, the
// out-of-line heuristic and AddNode, so the copy's stores follow the member order and the key reloads
// the triangle index from the copy after the virtual QNavmeshID call.

template <class T>
class BSTSmartPointer
{
public:
    T* pPtr;  // +0x00

    T* operator->() const { return pPtr; }
};

class BSNavmesh
{
public:
    virtual ~BSNavmesh();
    virtual unsigned int QNavmeshID() const = 0;  // slot 1
};

struct BSFastNavmeshTriHandle
{
    BSNavmesh* pNavmesh;        // +0x00
    unsigned short iTriangle;   // +0x08

    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& arHandle) : pNavmesh(arHandle.pNavmesh), iTriangle(arHandle.iTriangle) {}

    unsigned int QKey() const { return (pNavmesh->QNavmeshID() << 16) | iTriangle; }
};

struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle
{
    NiPoint3 Location;  // +0x10
};

struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle
{
    int iEdge;  // +0x10
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
public:
    enum { FLAG_PREFERRED = 4 };

    float fDistance;            // +0x20
    unsigned short usUserData;  // +0x24
    unsigned char ucGoalIndex;  // +0x26
    unsigned char Flags;      // +0x27

    CombatNavmeshSearchNode() {}
    CombatNavmeshSearchNode(const BSFastNavmeshTriLocation& arLocation, bool abPreferred)
    {
        Flags = abPreferred ? FLAG_PREFERRED : 0;
        pNavmesh = arLocation.pNavmesh;
        iTriangle = arLocation.iTriangle;
        Location = arLocation.Location;
        fDistance = 0.0f;
        usUserData = 0;
        ucGoalIndex = 0;
    }
};

template <class NODE, class LINK>
class AStarNode;

class CombatPathingSearchArea
{
public:
    bool CheckPreferredLocation(const NiPoint3& arLocation, float afRadius) const;
};

class CombatPathingRequest
{
public:
    unsigned int uiRefCount;                           // +0x00
    unsigned int uiRequestID;                          // +0x04
    NiPoint3 kStartLocations[15];                      // +0x08
    float fActorHeight;                                // +0xBC
    float fRadius;                                     // +0xC0 (ActorAttributes.fRadius)
    NiPoint3 kGoalLocations[12];                       // +0xC4
    unsigned int uiFlags;                              // +0x154
    NiPointer<CombatPathingSearchArea> spSearchArea;   // +0x158
};

template <class NODE, class LINK, int SIZE>
class AStarSearch
{
public:
    virtual ~AStarSearch();

    AStarNode<NODE, LINK>* AddNode(unsigned __int64 auiKey, const NODE& arNode, float afCost, float afHeuristic);

    AStarNode<NODE, LINK>* AddStartNode(unsigned __int64 auiKey, const NODE& arNode, float afCost, float afHeuristic)
    {
        AStarNode<NODE, LINK>* pNode = AddNode(auiKey, arNode, afCost, afHeuristic);
        if (!pStartAStarNode)
            pStartAStarNode = pNode;
        return pNode;
    }

    void* apOpenList[35];                       // +0x008
    AStarNode<NODE, LINK>* pStartAStarNode;     // +0x120
    AStarNode<NODE, LINK>* pGoalAStarNode;      // +0x128
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>
{
public:
    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddStartNode(
        const BSFastNavmeshTriLocation& arStartNode, float afCost) = 0;

    bool IsPreferredLocation(const NiPoint3& arLocation) const
    {
        CombatPathingSearchArea* pSearchArea = spRequest->spSearchArea;
        return pSearchArea && pSearchArea->CheckPreferredLocation(arLocation, spRequest->fRadius);
    }

    void* apSearchData[8];                                // +0x130
    BSTSmartPointer<CombatPathingRequest> spRequest;      // +0x170
    void* apSearchState[11];                              // +0x178
};

// 24 bytes in PC_PDB_2019 (base at +464 of the search); GetHeuristic is out of line (0x1411fabc0).
class CombatPathingGoalPolicyRetreat
{
public:
    float GetHeuristic(const CombatNavmeshSearchNode& arNode);

    CombatNavmeshSearch* pSearch;  // +0x00
};

class CombatPathingGoalPolicyFlee : public CombatPathingGoalPolicyRetreat
{
};

class CombatPathingSearchPolicyStandard
{
public:
    unsigned int GetNodeKey(const CombatNavmeshSearchNode& arNode) const { return arNode.QKey(); }

    CombatNavmeshSearch* pSearch;    // +0x00
    float fCostMult;  // +0x08
};

template <class GOAL_POLICY, class SEARCH_POLICY>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GOAL_POLICY, public SEARCH_POLICY
{
public:
    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddStartNode(
        const BSFastNavmeshTriLocation& arStartNode, float afCost);
};

// src: PC_PDB_2019 0x141147b50
template <>
AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*
CombatNavmeshSearchT<CombatPathingGoalPolicyFlee,
                     CombatPathingSearchPolicyStandard>::AddStartNode(
    const BSFastNavmeshTriLocation& arStartNode, float afCost)
{
    CombatNavmeshSearchNode node(arStartNode, IsPreferredLocation(arStartNode.Location));
    CombatNavmeshSearchNode kStartNode(node);
    return AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::AddStartNode(
        GetNodeKey(kStartNode), kStartNode, afCost, GetHeuristic(kStartNode));
}
}   // namespace ns_CombatNavmeshSearchT_AddStartNode_CombatPathingGoalPolicyFlee_CombatPathingSearchPolicyStandard

// @f4 0x141147c50  game/ai/combat/CombatPathBuilder.inl:229
namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyFlee_CombatPathingSearchPolicyTunnel {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data);
    }
    Element* end() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size;
    }
};

struct Container {
    uint64_t pScrapHeap;
    ElementArray elements;
};

struct Handler {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void AddStartNode(Element* element, float value);
};

// Calls a virtual function on the handler for every element of the container.
void CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyFlee_CombatPathingSearchPolicyTunnel(Handler* handler, Container* arStartNodeArray)
{
    for (Element& element : arStartNodeArray->elements)
        handler->AddStartNode(&element, 0.0f);
}
}   // namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyFlee_CombatPathingSearchPolicyTunnel

// @f4 0x141147cb0  game/ai/combat/CombatPathBuilder.inl:229
namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyFlee_CombatPathingSearchPolicyStandard {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data);
    }
    Element* end() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size;
    }
};

struct Container {
    uint64_t pScrapHeap;
    ElementArray elements;
};

struct Handler {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void AddStartNode(Element* element, float value);
};

// Calls a virtual function on the handler for every element of the container.
void CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyFlee_CombatPathingSearchPolicyStandard(Handler* handler, Container* arStartNodeArray)
{
    for (Element& element : arStartNodeArray->elements)
        handler->AddStartNode(&element, 0.0f);
}
}   // namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyFlee_CombatPathingSearchPolicyStandard

// @f4 0x141147f90  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee {
// src: reasoned name

void* CombatPathRequest_Build_CombatPathingGoalPolicyFlee(void*, void*);

void* CombatPathT_BuildPath_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee(char* rcx)
{
    return CombatPathRequest_Build_CombatPathingGoalPolicyFlee(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x141147fa0  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee {
// src: reasoned name

void* CombatPathRequest_Build_CombatPathingGoalPolicyFlee(void*, void*);

void* CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee(char* rcx)
{
    return CombatPathRequest_Build_CombatPathingGoalPolicyFlee(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x141147fb0  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee {
// src: reasoned name

void* CombatPathRequest_Build_CombatPathingGoalPolicyFlee(void*, void*);

void* CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee(char* rcx)
{
    return CombatPathRequest_Build_CombatPathingGoalPolicyFlee(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x141147fc0  game/ai/combat/CombatPath.h:273
namespace ns_CombatPathT_BuildPath_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee {
// src: reasoned name

void* CombatPathRequest_Build_CombatPathingGoalPolicyFlee(void*, void*);

void* CombatPathT_BuildPath_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee(char* rcx)
{
    return CombatPathRequest_Build_CombatPathingGoalPolicyFlee(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_BuildPath_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x141147fd0  game/ai/combat/CombatPath.h:295
namespace ns_CombatPathRequest_CloneRequest_CombatPathingGoalPolicyFlee {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct CombatPathingRequest
{
    virtual ~CombatPathingRequest();
    virtual void Reset();
    virtual void CopyTo(CombatPathingRequest* replacement);

    volatile long uiRefCount;
};

CombatPathingRequest* CombatPathingRequestGeneric_ctor_CombatBehaviorFlee_2(void* storage);

struct RequestRef
{
    CombatPathingRequest* request;

    void Assign(CombatPathingRequest* replacement)
    {
        CombatPathingRequest* previous = request;
        if (replacement != previous)
        {
            if (replacement)
                _InterlockedIncrement(&replacement->uiRefCount);
            request = replacement;
            if (previous && _InterlockedDecrement(&previous->uiRefCount) == 0)
                delete previous;
        }
    }
};

CombatPathingRequest* CombatPathRequest_CloneRequest_CombatPathingGoalPolicyFlee(RequestRef* holder)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x198, 0, false);
    CombatPathingRequest* pnewRequest = storage ? CombatPathingRequestGeneric_ctor_CombatBehaviorFlee_2(storage) : 0;

    holder->request->CopyTo(pnewRequest);
    holder->Assign(pnewRequest);
    return holder->request;
}
}   // namespace ns_CombatPathRequest_CloneRequest_CombatPathingGoalPolicyFlee

// @f4 0x1411480a0  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void CombatPathRequest_CloneRequest_CombatPathingGoalPolicyFlee(void*);

void CombatPathT_CloneRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee(Object* apArg1)
{
    CombatPathRequest_CloneRequest_CombatPathingGoalPolicyFlee(&apArg1->md0);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x1411480b0  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void CombatPathRequest_CloneRequest_CombatPathingGoalPolicyFlee(void*);

void CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee(Object* apArg1)
{
    CombatPathRequest_CloneRequest_CombatPathingGoalPolicyFlee(&apArg1->m98);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x1411480c0  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void CombatPathRequest_CloneRequest_CombatPathingGoalPolicyFlee(void*);

void CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee(Object* apArg1)
{
    CombatPathRequest_CloneRequest_CombatPathingGoalPolicyFlee(&apArg1->m78);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x1411480d0  game/ai/combat/CombatPath.h:277
namespace ns_CombatPathT_CloneRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void CombatPathRequest_CloneRequest_CombatPathingGoalPolicyFlee(void*);

void CombatPathT_CloneRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee(Object* apArg1)
{
    CombatPathRequest_CloneRequest_CombatPathingGoalPolicyFlee(&apArg1->m40);
}
}   // namespace ns_CombatPathT_CloneRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x1411480e0  game/ai/combat/combatpathingrequestgeneric.inl:14
extern "C" void CombatPathingRequest_CopyTo(void* self, void* other);

struct CombatPathingRequestGeneric_CopyTo_CombatPathingGoalPolicyRetreat_Struct
{
    uint8_t unk000[0x168];
    uint64_t unk168;
    uint32_t unk170;
    uint32_t unk174;
    uint32_t unk178;
    uint32_t unk17c;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
};

extern "C" void CombatPathingRequestGeneric_CopyTo_CombatPathingGoalPolicyFlee(CombatPathingRequestGeneric_CopyTo_CombatPathingGoalPolicyRetreat_Struct* self, CombatPathingRequestGeneric_CopyTo_CombatPathingGoalPolicyRetreat_Struct* other)
{
    CombatPathingRequest_CopyTo(self, other);
    other->unk168 = self->unk168;
    other->unk170 = self->unk170;
    other->unk174 = self->unk174;
    other->unk178 = self->unk178;
    other->unk17c = self->unk17c;
    other->unk180 = self->unk180;
    other->unk188 = self->unk188;
    other->unk190 = self->unk190;
}

// @f4 0x141148170  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatBehaviorFlee {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed


void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatBehaviorFlee_2(void* memory);  // CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x108, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatBehaviorFlee_2(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatBehaviorFlee

// @f4 0x1411481c0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed


class CombatPath;


void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatBehaviorFlee_4(void* memory);  // CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xd0, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatBehaviorFlee_4(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x141148210  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatCoveredPath_CombatPathingGoalPolicyFlee_CombatPathDestinationNone {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed


void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatBehaviorFlee_6(void* memory);  // CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatBehaviorFlee_6(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatCoveredPath_CombatPathingGoalPolicyFlee_CombatPathDestinationNone

// @f4 0x141148260  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathingGoalPolicyFlee_CombatPathDestinationNone {
struct NiPoint3
{
    float x, y, z;
    NiPoint3& operator=(const NiPoint3& o) { x = o.x; y = o.y; z = o.z; return *this; }
};

extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)
extern long NiRefObject_ms_uiObjects;

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

class NiRefObject
{
public:
    NiRefObject() throw() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();

    uint32_t refCount;
};

extern NiPoint3 NiPoint3_ZERO;

class CombatObjectBase
{
};


class CombatPath : public NiRefObject
{
public:
    virtual void DummyPath();
    CombatPath() throw()
    {
        bounds[0] = -3.402823466e+38f;
        bounds[1] = -3.402823466e+38f;
        bounds[2] = -3.402823466e+38f;
        bounds[3] = -3.402823466e+38f;
        spPathController_m_pObject = 0;
        Flags_Flags = 0;
        field40 = 0;
        field48 = 0;
        field50 = NiPoint3_ZERO;
        field5c = 0;
        field60 = 0;
        field68 = 0;
        field74 = 0;
    }

    struct Field10 { uint32_t value; Field10() : value(0) {} } field10;
    uint32_t pad14[3];
    float bounds[4];
    CombatPathController* spPathController_m_pObject;
    uint32_t Flags_Flags;
    uint32_t pad3c;
    void* field40;
    void* field48;
    NiPoint3 field50;
    uint32_t field5c;
    void* field60;
    void* field68;
    uint32_t flags;
    uint8_t field74;
};

template <class Path, class Request, class Destination>
class CombatPathT : public CombatPath
{
public:
    CombatPathT() throw() { flags = 0x10000; }

    static void* operator new(size_t size) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }

    virtual void Dummy();
};

typedef CombatPathT<CombatPath,
                    CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>,
                    CombatPathDestinationNone> FleePath;

template <class Derived, class Base>
struct BSTDerivedCreator
{
    virtual void Dummy0();
    Base* Create();
};

template <>
CombatObjectBase* BSTDerivedCreator<FleePath, CombatObjectBase>::Create()
{
    return (CombatObjectBase*)new FleePath();
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathingGoalPolicyFlee_CombatPathDestinationNone

// @f4 0x141148350  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathingRequestGeneric_CombatPathingGoalPolicyFlee {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed


template <class T0, class T1> class CombatPathingRequestGeneric;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
BSPathingRequest* CombatPathingRequestGeneric_ctor_CombatBehaviorFlee_2(void* memory);  // CombatPathingRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, BSPathingRequest>'s vtable, shared by the factory classes built on it). Makes a new CombatPathingRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard> on the
// engine heap for this creator.
BSPathingRequest* Create(BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, BSPathingRequest>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x198, 0, false);
    if (memory) {
        return CombatPathingRequestGeneric_ctor_CombatBehaviorFlee_2(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathingRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x1411483a0  game/ai/combat/combatpathingrequestgeneric.h:63
namespace ns_CombatPathingRequestGeneric_CreateBuilder_CombatPathingGoalPolicyFlee {
class CombatPathBuilder;
class BSPathingSolution;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCountPolicy> class BSTSmartPointer;
typedef BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> PathingSolutionPtr;

class CombatPathingGoalPolicyFlee;
class CombatPathingSearchPolicyStandard;

template <class GoalPolicy, class SearchPolicy> class CombatPathingRequestGeneric {
public:
    virtual CombatPathBuilder* CreateBuilder(const PathingSolutionPtr& solution);
};

typedef CombatPathingRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard> Request;

namespace CombatPathBuilderUtilities {
    template <class RequestType, class GoalPolicy, class SearchPolicy>
    CombatPathBuilder* CreateBuilder(RequestType* request, const PathingSolutionPtr& solution);
}

extern "C" CombatPathBuilder* CombatPathBuilderUtilities_CreateBuilder_CombatPathingGoalPolicyFlee_CombatPathingGoalPolicyStandard(Request* request, const PathingSolutionPtr& solution);

struct CombatFlagsT_int {
    unsigned int Flags;
    bool useStandardGoal() const { return (Flags >> 1) & 1; }
    bool finishedBuilding() const { return (Flags & 1) != 0; }
};

// src: PC_PDB_2019 0x1411483a0
template <>
CombatPathBuilder* CombatPathingRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>::CreateBuilder(
    const PathingSolutionPtr& arspSolution)
{
    const CombatFlagsT_int& flags = *reinterpret_cast<const CombatFlagsT_int*>(reinterpret_cast<const char*>(this) + 0x144);
    bool standard = flags.useStandardGoal();
    if (standard && !flags.finishedBuilding())
        standard = false;
    if (standard)
        return CombatPathBuilderUtilities_CreateBuilder_CombatPathingGoalPolicyFlee_CombatPathingGoalPolicyStandard(this, arspSolution);
    return CombatPathBuilderUtilities::CreateBuilder<Request, CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>(this, arspSolution);
}
}   // namespace ns_CombatPathingRequestGeneric_CreateBuilder_CombatPathingGoalPolicyFlee

// @f4 0x1411483c0  game/ai/combat/CombatPathBuilder.inl:162
namespace ns_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyFlee {
// CombatPathBuilderT, virtual slot 6: makes the navmesh search for this
// builder. Mode 0 makes the plain search; modes 1-3 make the tunnel search.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
// vtable of CombatNavmeshSearchTunnel<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>
extern char CombatNavmeshSearchTunnel_vftable_CombatPathingGoalPolicyFlee;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct CombatPathingRequest
{
    char pad[0x144];
    int Flags;
};

struct CombatPathBuilderT
{
    void* vtbl;
    CombatPathingRequest* spRequest;
};

struct CombatNavmeshSearch
{
    void* vtbl;
};

void CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyFlee_CombatPathingSearchPolicyTunnel(void* memory, CombatPathBuilderT* builder, CombatPathingRequest** owner);
CombatNavmeshSearch* CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyFlee_CombatPathingSearchPolicyStandard(void* memory, CombatPathBuilderT* builder, CombatPathingRequest** owner);

CombatNavmeshSearch* CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyFlee(CombatPathBuilderT* self)
{
    switch ((self->spRequest->Flags >> 30) & 3)
    {
    case 0:
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x200, 0, false);
            if (memory)
                return CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyFlee_CombatPathingSearchPolicyStandard(memory, self, &self->spRequest);
            return 0;
        }
    case 1:
    case 2:
    case 3:
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            CombatNavmeshSearch* search = (CombatNavmeshSearch*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x208, 0, false);
            if (search)
            {
                CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyFlee_CombatPathingSearchPolicyTunnel(search, self, &self->spRequest);
                search->vtbl = &CombatNavmeshSearchTunnel_vftable_CombatPathingGoalPolicyFlee;
                return search;
            }
            return 0;
        }
    }
    return 0;
}
}   // namespace ns_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyFlee

// @f4 0x141148be0  game/ai/combat/CombatBlackboard.h:58
namespace ns_CombatBlackboardMember_CreateObject_CombatBlackboardMemberBase_BSTTuple_TESObjectREFR_CombatBehaviorFlee {
// A 12-byte record (a pointer and a value).
struct CombatBlackboardMember_CreateObject_CombatBlackboardMemberBase_BSTTuple_TESObjectREFR_CombatBehaviorFlee_Record
{
    CombatBlackboardMember_CreateObject_CombatBlackboardMemberBase_BSTTuple_TESObjectREFR_CombatBehaviorFlee_Record(const CombatBlackboardMember_CreateObject_CombatBlackboardMemberBase_BSTTuple_TESObjectREFR_CombatBehaviorFlee_Record& o) throw() : object(o.object), value(o.value) {}
    void*    object;
    uint32_t value;
};

// Reasoned: an allocator's construct for records (the storage may be NULL; the allocator is not used).
struct CombatBlackboardMember_CreateObject_CombatBlackboardMemberBase_BSTTuple_TESObjectREFR_CombatBehaviorFlee_Allocator
{
    void CombatBlackboardMember_CreateObject_CombatBlackboardMemberBase_BSTTuple_TESObjectREFR_CombatBehaviorFlee(CombatBlackboardMember_CreateObject_CombatBlackboardMemberBase_BSTTuple_TESObjectREFR_CombatBehaviorFlee_Record* storage, const CombatBlackboardMember_CreateObject_CombatBlackboardMemberBase_BSTTuple_TESObjectREFR_CombatBehaviorFlee_Record* value);
};

void CombatBlackboardMember_CreateObject_CombatBlackboardMemberBase_BSTTuple_TESObjectREFR_CombatBehaviorFlee_Allocator::CombatBlackboardMember_CreateObject_CombatBlackboardMemberBase_BSTTuple_TESObjectREFR_CombatBehaviorFlee(CombatBlackboardMember_CreateObject_CombatBlackboardMemberBase_BSTTuple_TESObjectREFR_CombatBehaviorFlee_Record* apObject, const CombatBlackboardMember_CreateObject_CombatBlackboardMemberBase_BSTTuple_TESObjectREFR_CombatBehaviorFlee_Record* apCopyObject)
{
    new (apObject) CombatBlackboardMember_CreateObject_CombatBlackboardMemberBase_BSTTuple_TESObjectREFR_CombatBehaviorFlee_Record(*apCopyObject);
}
}   // namespace ns_CombatBlackboardMember_CreateObject_CombatBlackboardMemberBase_BSTTuple_TESObjectREFR_CombatBehaviorFlee

// @f4 0x141148c00  game/ai/combat/CombatBlackboard.h:57
struct CombatBlackboardMember_CreateObject_CombatBlackboardMemberBase_BSTTuple_TESObjectREFR_CombatBehaviorFlee_2_Record
{
    uint64_t unk00;
    float    best; // 0x08
};

// Reasoned: resets a record's best value to -FLT_MAX (the record may be NULL).
struct CombatBlackboardMember_CreateObject_CombatBlackboardMemberBase_BSTTuple_TESObjectREFR_CombatBehaviorFlee_2_Owner
{
    void CombatBlackboardMember_CreateObject_CombatBlackboardMemberBase_BSTTuple_TESObjectREFR_CombatBehaviorFlee_2(CombatBlackboardMember_CreateObject_CombatBlackboardMemberBase_BSTTuple_TESObjectREFR_CombatBehaviorFlee_2_Record* apObject);
};

void CombatBlackboardMember_CreateObject_CombatBlackboardMemberBase_BSTTuple_TESObjectREFR_CombatBehaviorFlee_2_Owner::CombatBlackboardMember_CreateObject_CombatBlackboardMemberBase_BSTTuple_TESObjectREFR_CombatBehaviorFlee_2(CombatBlackboardMember_CreateObject_CombatBlackboardMemberBase_BSTTuple_TESObjectREFR_CombatBehaviorFlee_2_Record* apObject)
{
    if (apObject)
        apObject->best = -3.402823466e+38f;
}

// @f4 0x141148c10  game/ai/combat/CombatPath.h:478
namespace ns_CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyFlee {
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer[];
extern "C" void __fastcall MemoryManager_UpdateInitState(void* mgr, uint32_t* flag);
extern "C" void* __fastcall MemoryManager_Allocate(void* mgr, size_t sz, uint32_t align, bool b);

struct CombatPathingRequest {
    virtual ~CombatPathingRequest();
    int32_t uiRefCount;
};

extern "C" CombatPathingRequest* __fastcall CombatPathingRequestGeneric_ctor_CombatBehaviorFlee(void* mem, void* a, void* b);

struct BSTSmartPointer_CombatPathingRequest {
    CombatPathingRequest* pPtr;
    void operator=(CombatPathingRequest* rhs) {
        CombatPathingRequest* old = pPtr;
        if (rhs != old) {
            if (rhs) {
                _InterlockedIncrement((long*)&rhs->uiRefCount);
            }
            pPtr = rhs;
            if (old && _InterlockedDecrement((long*)&old->uiRefCount) == 0) {
                delete old;
            }
        }
    }
};

struct CombatPathRequestGeneric {
    BSTSmartPointer_CombatPathingRequest spRequest;
    uint8_t pad8[0x18];
    uint8_t SearchData_pSearch[8];

    // src: reasoned name
    CombatPathingRequest* __fastcall InitPtr();
};

CombatPathingRequest* __fastcall CombatPathRequestGeneric::InitPtr() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x198, 0, false);
    CombatPathingRequest* res = mem ? CombatPathingRequestGeneric_ctor_CombatBehaviorFlee(mem, pad8, SearchData_pSearch) : 0;
    spRequest = res;
    return spRequest.pPtr;
}
}   // namespace ns_CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyFlee

// @f4 0x141148ca0  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyFlee(void*);

void CombatPathT_CreateRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee(Object* apArg1)
{
    CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyFlee(&apArg1->md0);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x141148cb0  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyFlee(void*);

void CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee(Object* apArg1)
{
    CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyFlee(&apArg1->m98);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x141148cc0  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyFlee(void*);

void CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee(Object* apArg1)
{
    CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyFlee(&apArg1->m78);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x141148cd0  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyFlee(void*);

void CombatPathT_CreateRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee(Object* apArg1)
{
    CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyFlee(&apArg1->m40);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x141148ce0  game/ai/combat/CombatBlackboard.inl:706
namespace ns_CombatBehaviorStaticBlackboardBase_DeallocateBuffer_CombatBehaviorContextFlee {
// Does nothing (an empty override or callback).
void CombatBehaviorStaticBlackboardBase_DeallocateBuffer_CombatBehaviorContextFlee()
{
}
}   // namespace ns_CombatBehaviorStaticBlackboardBase_DeallocateBuffer_CombatBehaviorContextFlee

// @f4 0x141148cf0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatBehaviorFlee(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141148d10  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141148d30  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatCoveredPath_CombatPathingGoalPolicyFlee_CombatPathDestinationNone(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141148d50  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatPath_CombatPathingGoalPolicyFlee_CombatPathDestinationNone {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPath_CombatPathingGoalPolicyFlee_CombatPathDestinationNone(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPath_CombatPathingGoalPolicyFlee_CombatPathDestinationNone
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141148d70  bssystem/bstcreatefactory.h:111
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathingRequestGeneric_CombatPathingGoalPolicyFlee(void*, BSPathingRequest* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x141148d90  game/ai/combat/CombatBlackboard.h:59
namespace ns_CombatBlackboardMember_DestroyObject_BSTTuple {
// Does nothing (an empty override or callback).
void CombatBlackboardMember_DestroyObject_BSTTuple()
{
}
}   // namespace ns_CombatBlackboardMember_DestroyObject_BSTTuple

// @f4 0x141148da0  game/ai/combat/CombatBehaviorTreeNode.inl:214
namespace ns_CombatBehaviorTreeConditionalNode_Enter_SettingT {
typedef uint64_t (*Callback0R)(void);
typedef void (*Callback1V)(uint64_t);
extern void CombatBehaviorThread_Ascend(uint64_t);
extern void CombatBehaviorThread_Descend_uint(uint64_t, uint64_t);

void CombatBehaviorTreeConditionalNode_Enter_SettingT(int64_t self,int64_t apThread)
{
  char value1;

  ((Callback1V)(*(uint64_t *)(self + 0x30)))((uint64_t)(*(uint64_t *)(self + 0x38)));
  value1 = (char)(((Callback0R)(*(uint64_t *)(self + 0x28)))());
  if (value1 != '\0') {
    CombatBehaviorThread_Descend_uint((uint64_t)(apThread), (uint64_t)(0));
    return;
  }
  if (*(char *)(self + 0x40) != '\0') {
    *(uint32_t *)&((fields::CombatBehaviorThread *)apThread)->eStatus = 1;
  }
  CombatBehaviorThread_Ascend((uint64_t)(apThread));
  return;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_Enter_SettingT

// @f4 0x141148e00  game/ai/combat/CombatBehaviorTreeNode.inl:214
namespace ns_CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorMemberFunc_Actor {
typedef uint64_t (*Callback1R)(uint64_t);
extern uint64_t CombatBehaviorController_GetCurrentAttacker(void);
extern void CombatBehaviorThread_Ascend(uint64_t);
extern void CombatBehaviorThread_Descend_uint(uint64_t, uint64_t);

void CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorMemberFunc_Actor(int64_t self,int64_t apThread)
{
  int64_t currentAttacker;
  char value2;

  currentAttacker = CombatBehaviorController_GetCurrentAttacker();
  value2 = (char)(((Callback1R)(*(uint64_t *)(self + 0x28)))((uint64_t)(*(int *)(self + 0x30) + currentAttacker)));
  if (value2 != '\0') {
    CombatBehaviorThread_Descend_uint((uint64_t)(apThread), (uint64_t)(0));
    return;
  }
  if (*(char *)(self + 0x38) != '\0') {
    *(uint32_t *)&((fields::CombatBehaviorThread *)apThread)->eStatus = 1;
  }
  CombatBehaviorThread_Ascend((uint64_t)(apThread));
  return;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorMemberFunc_Actor

// @f4 0x141148e60  game/ai/combat/CombatBehaviorTreeNode.inl:214
namespace ns_CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorContextFlee {
typedef uint64_t code_t(...);


extern __declspec(thread) uint8_t CombatBehaviorController_pCurrentThread;
void CombatBehaviorThread_Ascend(int64_t a1);
void CombatBehaviorThread_Descend_uint(int64_t a1,uint32_t a2);

void CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorContextFlee(int64_t self,int64_t apThread)
{
  int64_t l1;
  int64_t *pl2;
  char c3;
  int64_t *pl4;

  l1 = *(int64_t *) ((int64_t)&CombatBehaviorController_pCurrentThread);
  pl2 = *(int64_t **)(l1 + 0x128);
  pl4 = pl2 + 3;
  if ((*(uint32_t *)(pl2 + 2) & 0x80000000) == 0) {
    pl4 = (int64_t *)(*(int64_t **)(l1 + 0x128))[3];
  }
  c3 = (char)((**(code_t **)(self + 0x28)) ((uint64_t)*(uint32_t *)(pl4 + (uint64_t)*(uint32_t *)(l1 + 0x130) * 2 + 1) + *(*(int64_t **)(l1 + 0x128))));
  if (c3 != '\0') {
    CombatBehaviorThread_Descend_uint(apThread,0);
    return;
  }
  if (*(char *)(self + 0x30) != '\0') {
    *(uint32_t *)&((fields::CombatBehaviorThread *)apThread)->eStatus = 1;
  }
  CombatBehaviorThread_Ascend(apThread);
  return;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorContextFlee

// @f4 0x141148f80  game/ai/combat/CombatBehaviorTreeNode.inl:260
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextHide_Enter {
class NiPoint3
{
public:
    NiPoint3() throw() {}
    NiPoint3(const NiPoint3& p) throw() : x(p.x), y(p.y), z(p.z) {}
    NiPoint3& operator=(const NiPoint3& p) throw() { x = p.x; y = p.y; z = p.z; return *this; }
    float x, y, z;
};

extern const NiPoint3 NiPoint3_ZERO;

struct CombatStaticBlackboardMemberArray
{
    char pad00[0x18];
    uint32_t uiMemberSize;             // 0x18
};

CombatStaticBlackboardMemberArray* GetSingletonArray() throw();


template <class T>
class Ptr
{
public:
    Ptr() throw() : p(0) {}
    T* p;
};

class CombatBehaviorContextHide
    : public CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextFlee, CombatBehaviorContextBase> >
{
public:
    CombatBehaviorContextHide() throw()
        : kPoint(NiPoint3_ZERO), uiFlags(0)
    {
    }
    static void* operator new(size_t, void* p) throw() { return p; }

    NiPoint3 kPoint;            // 0x00
    Ptr<void> spTarget;   // 0x10
    uint32_t uiFlags;           // 0x18
};

class CombatBehaviorStack
{
public:
    class ObjectPtr
    {
    public:
        const CombatBehaviorStack* pStack;
        uint32_t uiPosition;
    };

    template <class T>
    ObjectPtr Allocate();
    void CheckBuffer(uint32_t size) throw();

    unsigned char* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
};

template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorContextHide>()
{
    uint32_t size = (((GetSingletonArray()->uiMemberSize + 3) & ~3u) + 0x20 + 3) & ~3u;
    uint32_t newSize = uiSize + size;
    CheckBuffer(newSize);
    uint32_t position = uiSize;
    uiSize = newSize;
    ObjectPtr result;
    result.pStack = this;
    result.uiPosition = position;
    new (pBuffer + position) CombatBehaviorContextHide();
    return result;
}

class CombatBehaviorThread
{
public:
    CombatBehaviorStack Stack;      // 0x00
};


template <class T>
class CombatBehaviorTreeCreateContextNode : public CombatBehaviorTreeCreateContextNodeBase
{
public:
    virtual void Enter(CombatBehaviorThread* apThread) const;
protected:
    void EnterContext(CombatBehaviorThread* apThread, CombatBehaviorStack::ObjectPtr apContextPtr) const;
};

// src: PC_PDB_2019 0x141148f80
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextHide>::Enter(CombatBehaviorThread* apThread) const
{
    CombatBehaviorStack::ObjectPtr pcontextPtr = apThread->Stack.Allocate<CombatBehaviorContextHide>();
    EnterContext(apThread, pcontextPtr);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextHide_Enter

// @f4 0x141149030  game/ai/combat/CombatBehaviorTreeNode.inl:107
namespace ns_CombatBehaviorTreeNodeObject1_Enter_CombatBehaviorEnableBlackboardFlag {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorEnableBlackboardFlag_ctor(void* ptr, void* arg);
extern "C" void CombatBehaviorEnableBlackboardFlag_Enter(void* ptr);

struct CombatBehaviorThread {
    void* Stack_pBuffer;
    uint8_t unk08[0x04];
    uint32_t Stack_uiSize;
    uint8_t unk10[0x110];
    uint32_t uiStackPosition;
};

extern "C" void CombatBehaviorTreeNodeObject1_Enter_CombatBehaviorEnableBlackboardFlag(void* self, CombatBehaviorThread* apThread)
{
    uint32_t newOffset = apThread->Stack_uiSize + 8;
    CombatBehaviorStack_CheckBuffer(apThread, newOffset);
    uint32_t oldOffset = apThread->Stack_uiSize;
    apThread->Stack_uiSize = newOffset;
    uint8_t* p = reinterpret_cast<uint8_t*>(apThread->Stack_pBuffer) + oldOffset;
    if (p != nullptr) {
        CombatBehaviorEnableBlackboardFlag_ctor(p, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x28));
    }
    CombatBehaviorEnableBlackboardFlag_Enter(reinterpret_cast<uint8_t*>(apThread->Stack_pBuffer) + apThread->uiStackPosition);
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_Enter_CombatBehaviorEnableBlackboardFlag

// @f4 0x141149090  game/ai/combat/CombatBehaviorTreeNode.inl:107
namespace ns_CombatBehaviorTreeNodeObject1_CombatBehaviorFlee_float_Enter {
struct CombatBehaviorThread;
struct Object;
struct Blob2;
struct Blob3;

struct CombatBehaviorThread
{
	unsigned __int64 Stack_pBuffer;
	char pad08[0x4];
	unsigned int Stack_uiSize;
	char pad10[0x110];
	unsigned int uiStackPosition;
};

struct Object
{
	char pad00[0x28];
	unsigned int Data1;
};

struct Blob2
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
};

void CombatBehaviorStack_CheckBuffer(CombatBehaviorThread*, unsigned int);
void CombatBehaviorFlee_Enter(Blob3*, Blob2*);

void CombatBehaviorTreeNodeObject1_CombatBehaviorFlee_float_Enter(Object* apThis, CombatBehaviorThread* apThread)
{
	unsigned int v0 = apThread->Stack_uiSize + 0x18;
	CombatBehaviorStack_CheckBuffer(apThread, v0);
	unsigned int v1 = apThread->Stack_uiSize;
	apThread->Stack_uiSize = v0;
	Blob2* v2 = (Blob2*)(apThread->Stack_pBuffer + (unsigned __int64)v1);
	if (v2)
	{
	v2->u0 = 0;
	v2->u8 = 0;
	v2->u10 = apThis->Data1;
	}
	CombatBehaviorFlee_Enter((Blob3*)(apThread->Stack_pBuffer + (unsigned __int64)apThread->uiStackPosition), v2);
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_CombatBehaviorFlee_float_Enter

// @f4 0x1411490f0  game/ai/combat/CombatBehaviorTreeNode.inl:119
namespace ns_CombatBehaviorTreeNodeObject2_CombatBehaviorFaceAngle_float_bool_Enter {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorFaceAngle_ctor(void* ptr, float value, uint8_t flag);

struct CombatBehaviorTreeNodeObject2_CombatBehaviorFaceAngle_float_bool {
    uint8_t unk00[0x28];
    float f28;
    uint8_t unk2c;
};

struct CombatBehaviorThread {
    void* Stack_pBuffer;
    uint32_t Stack_uiBufferSize;
    uint32_t Stack_uiSize;
};

extern "C" void CombatBehaviorTreeNodeObject2_CombatBehaviorFaceAngle_float_bool_Enter(CombatBehaviorTreeNodeObject2_CombatBehaviorFaceAngle_float_bool* self, CombatBehaviorThread* apThread)
{
    uint32_t newSize = apThread->Stack_uiSize + 0x10;
    CombatBehaviorStack_CheckBuffer(apThread, newSize);
    uint32_t oldSize = apThread->Stack_uiSize;
    apThread->Stack_uiSize = newSize;
    uint8_t* ptr = static_cast<uint8_t*>(apThread->Stack_pBuffer) + oldSize;
    if (ptr != nullptr) {
        CombatBehaviorFaceAngle_ctor(ptr, self->f28, self->unk2c);
    }
}
}   // namespace ns_CombatBehaviorTreeNodeObject2_CombatBehaviorFaceAngle_float_bool_Enter

// @f4 0x1411491b0  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorFlee_Enter {
inline void* operator new(size_t, void* where) throw() { return where; }
inline void operator delete(void*, void*) throw() {}

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);

    // Pushes a new T (its size rounded up to 4 bytes).  src: reasoned
    template <class T>
    T* Allocate()
    {
        uint32_t newSize = uiSize + ((sizeof(T) + 3) & ~3u);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = uiSize;
        uiSize = newSize;
        return new (pBuffer + offset) T;
    }

    uint8_t* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack Stack;
    uint8_t pad010[0x110];
    // Stack offset of the current node's object.  src: reasoned
    uint32_t uiStackPosition;

    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(Stack.pBuffer + uiStackPosition); }
};

// class key unknown (no RTTI)
class CombatBehaviorFlee {
public:
    // The data it keeps on the behavior stack (24 bytes).  src: reasoned
    struct Context {
        // src: reasoned (the values the game stores, in its order)
        Context()
        {
            value10 = 3.402823466e+38f;
            value00 = 0;
            value08 = 0;
        }

        uint64_t value00;
        uint64_t value08;
        float value10;
        uint8_t pad14[0x4];
    };

    // CombatBehaviorFlee::Enter  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorFlee_Enter();
};

// A behavior tree node that runs a T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Pushes T's data and enters the current T.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorFlee>::Enter(CombatBehaviorThread* apThread)
{
    apThread->Stack.Allocate<CombatBehaviorFlee::Context>();
    apThread->GetObject<CombatBehaviorFlee>()->CombatBehaviorFlee_Enter();
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorFlee_Enter

// @f4 0x141149200  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorFleeThroughDoor_Enter {
void CombatBehaviorStack_CheckBuffer(void* object, int value);
void CombatBehaviorFleeThroughDoor_Enter(void* pointer);

struct Element
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct CombatBehaviorThread
{
    uint8_t* Stack_pBuffer;
    uint8_t unknown008[4];
    uint32_t Stack_uiSize;
    uint8_t unknown010[0x110];
    uint32_t uiStackPosition;
};

void CombatBehaviorTreeNodeObject_CombatBehaviorFleeThroughDoor_Enter(void* context, CombatBehaviorThread* apThread)
{
    uint32_t nextOffset = apThread->Stack_uiSize + 0x10;
    CombatBehaviorStack_CheckBuffer(apThread, nextOffset);
    uint32_t currentOffset = apThread->Stack_uiSize;
    apThread->Stack_uiSize = nextOffset;
    Element* element = (Element*)(apThread->Stack_pBuffer + currentOffset);
    if (element != nullptr)
    {
        element->unknown000 = 0;
        element->unknown008 = 0;
    }
    CombatBehaviorFleeThroughDoor_Enter(apThread->Stack_pBuffer + apThread->uiStackPosition);
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorFleeThroughDoor_Enter

// @f4 0x141149250  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorFleeToAlly_Enter {
// CombatBehaviorTreeNodeObject_CombatBehaviorFleeToAlly_Enter: CombatBehaviorTreeNodeObject<CombatBehaviorFleeToAlly>, virtual function slot 2.
// Pushes a zeroed 16-byte node object onto the behaviour stack, then starts the node with the
// current frame's data.

struct NodeObjectStorage
{
    NodeObjectStorage() : first(0), second(0) {}

    void* first;
    void* second;
};

struct CombatBehaviorThread
{
    void CombatBehaviorStack_CheckBuffer(uint32_t a_size);

    char* Stack_pBuffer;
    uint32_t Stack_uiBufferSize;
    uint32_t Stack_uiSize;
    unsigned char pad10[0x110];
    uint32_t uiStackPosition;
};

void CombatBehaviorFleeToAlly_Enter(char* a_frame);

class CombatBehaviorFleeToAllyNode
{
public:
    virtual void Unk_00();

    void CombatBehaviorTreeNodeObject_CombatBehaviorFleeToAlly_Enter(CombatBehaviorThread* a_stack);
};

void CombatBehaviorFleeToAllyNode::CombatBehaviorTreeNodeObject_CombatBehaviorFleeToAlly_Enter(CombatBehaviorThread* apThread)
{
    uint32_t newSize = apThread->Stack_uiSize + sizeof(NodeObjectStorage);
    apThread->CombatBehaviorStack_CheckBuffer(newSize);
    uint32_t offset = apThread->Stack_uiSize;
    apThread->Stack_uiSize = newSize;
    new (apThread->Stack_pBuffer + offset) NodeObjectStorage;
    CombatBehaviorFleeToAlly_Enter(apThread->Stack_pBuffer + apThread->uiStackPosition);
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorFleeToAlly_Enter

// @f4 0x1411492a0  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorFleeToCover_Enter {
// src: RTTI ?$CombatBehaviorTreeNodeObject@VCombatBehaviorFleeToCover, virtual slot 2
struct CombatBehaviorThread {
    char*   Stack_pBuffer;   // +0x00
    uint32_t Stack_uiBufferSize;    // +0x08
    uint32_t Stack_uiSize;    // +0x0c
};

void CombatBehaviorStack_CheckBuffer(void* self, uint32_t newCount);
void CombatBehaviorFleeToCover_Enter(void* p);

void CombatBehaviorTreeNodeObject_CombatBehaviorFleeToCover_Enter(void* unused, CombatBehaviorThread* apThread) {
    uint32_t newCount = apThread->Stack_uiSize + 0x28;
    CombatBehaviorStack_CheckBuffer(apThread, newCount);
    uint32_t oldCount = apThread->Stack_uiSize;
    apThread->Stack_uiSize = newCount;
    uint64_t* entry = (uint64_t*)(apThread->Stack_pBuffer + oldCount);
    if (entry != 0) {
        entry[0] = 0;
        entry[1] = 0;
        entry[2] = 0;
        entry[3] = 0;
        entry[4] = 0;
    }
    char* p = apThread->Stack_pBuffer + ((fields::CombatBehaviorThread *)apThread)->uiStackPosition;
    CombatBehaviorFleeToCover_Enter(p);
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorFleeToCover_Enter

// @f4 0x141149300  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorForceSuccess_Enter {
struct CombatBehaviorThread;

struct CombatBehaviorThread
{
	char pad00[0xc];
	unsigned int Stack_uiSize;
};

extern __declspec(thread) unsigned __int64 CombatBehaviorController_pCurrentThread;
void CombatBehaviorStack_CheckBuffer(CombatBehaviorThread*, unsigned int);
void CombatBehaviorThread_SetFailed(unsigned __int64, unsigned int);
void CombatBehaviorThread_Ascend(unsigned __int64);

void CombatBehaviorTreeNodeObject_CombatBehaviorForceSuccess_Enter(void*, CombatBehaviorThread* apThread)
{
	unsigned int v0 = apThread->Stack_uiSize + 4;
	CombatBehaviorStack_CheckBuffer(apThread, v0);
	apThread->Stack_uiSize = v0;
	unsigned __int64 v1 = CombatBehaviorController_pCurrentThread;
	CombatBehaviorThread_SetFailed(v1, 0);
	CombatBehaviorThread_Ascend(v1);
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorForceSuccess_Enter

// @f4 0x141149360  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorHide_Enter {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    // Makes room for bytes (rounded up to 4) on top of the stack; returns where they start.  src: reasoned
    void* Allocate(uint32_t bytes)
    {
        uint32_t newSize = uiSize + ((bytes + 3) & ~3u);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = uiSize;
        uiSize = newSize;
        return pBuffer + offset;
    }

    char* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::SetFailed(bool)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_SetFailed(bool failed);
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend_uint(uint32_t child);
    // CombatBehaviorThread::Ascend(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Ascend();

    // The running node's object.  src: reasoned
    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(Stack.pBuffer + uiStackPosition); }

    CombatBehaviorStack Stack;
    uint8_t pad010[0x110];
    uint32_t uiStackPosition;  // src: reasoned (where the running node's object starts)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// The game time.  src: reasoned (a .data float read as "now" by several behaviors)
extern float AITimer_fTimer;

// A timer in the combat code: when it started and how long it runs.  src: reasoned
struct AITimer {
    AITimer() : startTime(-FLT_MAX), duration(-FLT_MAX) {}

    // Starts the timer now.  src: reasoned
    void Start(float length)
    {
        startTime = AITimer_fTimer;
        duration = length;
    }

    float startTime;
    float duration;
};

// A behavior that hides.  src: RTTI (name); layout src: reasoned (two timers)
class CombatBehaviorHide {
public:
    CombatBehaviorHide()
    {
        hideTimer.Start(10000.0f);
        checkTimer.Start(1.0f);
    }

    // CombatBehaviorHide::Enter(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorHide_Enter();
    void Enter() { CombatBehaviorHide_Enter(); }

    AITimer hideTimer;
    AITimer checkTimer;
};

// A tree node that keeps a behavior object on the thread's stack.  src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Enters the node: makes its behavior object on top of the thread's stack and starts it.  src: modding community
// (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorHide>::Enter(CombatBehaviorThread* thread)
{
    new (thread->Stack.Allocate(sizeof(CombatBehaviorHide))) CombatBehaviorHide;
    thread->GetObject<CombatBehaviorHide>()->Enter();
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorHide_Enter

// @f4 0x1411493f0  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorPanic_Enter {
inline void* operator new(size_t, void* where) throw() { return where; }
inline void operator delete(void*, void*) throw() {}

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);

    // Pushes a new T (its size rounded up to 4 bytes).  src: reasoned
    template <class T>
    T* Allocate()
    {
        uint32_t newSize = uiSize + ((sizeof(T) + 3) & ~3u);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = uiSize;
        uiSize = newSize;
        return new (pBuffer + offset) T;
    }

    uint8_t* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack Stack;
    uint8_t pad010[0x110];
    // Stack offset of the current node's object.  src: reasoned
    uint32_t uiStackPosition;

    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(Stack.pBuffer + uiStackPosition); }
};

// class key unknown (no RTTI)
class CombatBehaviorPanic {
public:
    // The data it keeps on the behavior stack (4 bytes).  src: reasoned
    struct Context {
    };

    // CombatBehaviorPanic::Enter  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorPanic_Enter();
};

// A behavior tree node that runs a T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Pushes T's data and enters the current T.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorPanic>::Enter(CombatBehaviorThread* apThread)
{
    apThread->Stack.Allocate<CombatBehaviorPanic::Context>();
    apThread->GetObject<CombatBehaviorPanic>()->CombatBehaviorPanic_Enter();
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorPanic_Enter

// @f4 0x141149430  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorTrackTarget_Enter {
struct CombatBehaviorThread;
struct BehaviorState;

void CombatBehaviorStack_CheckBuffer(CombatBehaviorThread* arena, uint32_t requiredSize);

struct CombatBehaviorThread
{
    uint8_t* Stack_pBuffer;
    uint32_t Stack_uiBufferSize;
    uint32_t Stack_uiSize;

    void* Reserve(uint32_t size)
    {
        const uint32_t newSize = Stack_uiSize + size;
        CombatBehaviorStack_CheckBuffer(this, newSize);
        const uint32_t offset = Stack_uiSize;
        Stack_uiSize = newSize;
        return Stack_pBuffer + offset;
    }
};

struct BehaviorStateSlot
{
    BehaviorState* spAimController;

    BehaviorStateSlot(float limit, bool enabled) throw();
};

void CombatBehaviorTrackTarget_ctor(BehaviorStateSlot* slot, float limit, bool enabled) throw();

inline BehaviorStateSlot::BehaviorStateSlot(float limit, bool enabled) throw()
{
    CombatBehaviorTrackTarget_ctor(this, limit, enabled);
}

struct BehaviorNode
{
    void CombatBehaviorTreeNodeObject_CombatBehaviorTrackTarget_Enter(CombatBehaviorThread* arena);
};

void BehaviorNode::CombatBehaviorTreeNodeObject_CombatBehaviorTrackTarget_Enter(CombatBehaviorThread* apThread)
{
    new (apThread->Reserve(sizeof(BehaviorStateSlot))) BehaviorStateSlot(FLT_MAX, true);
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorTrackTarget_Enter

// @f4 0x141149480  game/ai/combat/CombatBehaviorFlowControl.h:427
namespace ns_CombatBehaviorForceSuccess_Enter {
uint64_t CombatBehaviorThread_SetFailed(uint64_t, uint32_t);
uint64_t CombatBehaviorThread_Ascend(uint64_t);

extern __declspec(thread) uint64_t CombatBehaviorController_pCurrentThread;

void CombatBehaviorForceSuccess_Enter()
{
    const uint64_t value321 = CombatBehaviorController_pCurrentThread;
    CombatBehaviorThread_SetFailed(value321, 0);
    CombatBehaviorThread_Ascend(value321);
}
}   // namespace ns_CombatBehaviorForceSuccess_Enter

// @f4 0x1411494c0  game/ai/combat/CombatBehaviorTreeNode.inl:332
namespace ns_CombatBehaviorTreeCreateContextNode_EnterContext_CombatBehaviorContextFlee {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        // The object, or none when the pointer has no stack.  src: reasoned
        template <class T>
        T* Get() const { return stack ? reinterpret_cast<T*>(stack->pBuffer + offset) : 0; }

        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    // Puts a copy of value on top of the stack.  src: reasoned
    template <class T>
    void Push(const T& value)
    {
        uint32_t newSize = uiSize + sizeof(T);
        CombatBehaviorStack_CheckBuffer(newSize);
        T* slot = reinterpret_cast<T*>(pBuffer + uiSize);
        uiSize = newSize;
        *slot = value;
    }

    char* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
};

// src: RTTI (class key)

// The combat state of an actor.  src: RTTI
class CombatState {
public:
    // CombatState::GetUnreachableTargetDistance(Actor*)  // src: modding community (Buffout 4 PDB)
    float CombatState_GetUnreachableTargetDistance(Actor* target);

    uint8_t pad000[0x6D];
    bool bFleeing;  // src: reasoned (set when a flee context starts)
};

// The items an actor uses in combat.  src: RTTI
class CombatInventory {
public:
    // CombatInventory::ForceEquipmentUpdate(void)  // src: modding community (Buffout 4 PDB)
    void CombatInventory_ForceEquipmentUpdate();
};

// Runs an actor's combat.  src: RTTI
class CombatController {
public:
    // CombatController::ForceUpdateCombatArea(void)  // src: modding community (Buffout 4 PDB)
    void CombatController_ForceUpdateCombatArea();

    uint8_t pad000[0x48];
    CombatState* pCombatState;
    CombatInventory* pCombatInventory;
};

// What a behavior thread belongs to.  src: reasoned (the combat controller at +0x68)
struct CombatBehaviorController {
    uint8_t pad000[0x68];
    CombatController* pCombatController;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend_uint(uint32_t child);

    CombatBehaviorStack Stack;
    uint8_t pad010[0x108];
    uint32_t StackFrameArray_iSize;  // src: reasoned (the new context is the object at this offset minus one)
    uint8_t pad11c[0xC];
    CombatBehaviorStack::ObjectPtr ContextPtr;
    CombatBehaviorTreeNode* pCurrentNode;  // src: reasoned (compared before and after the context's Enter)
    uint8_t pad140[0x8];
    uint32_t eStatus;  // src: reasoned (1: do not descend)
    uint8_t pad14c[0xC];
    CombatBehaviorController* pController;  // src: reasoned (leads to the combat controller)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// The context CombatBehaviorContextFlee behaviors run in.  src: RTTI
class CombatBehaviorContextFlee {
public:
    // The combat controller of the running behavior thread.  src: reasoned
    static CombatController* GetCombatController() { return CombatBehaviorController_pCurrentThread->pController->pCombatController; }

    // Marks the actor as fleeing and makes the controller look at its area and equipment again.  src: reasoned
    void Enter()
    {
        CombatController* controller = GetCombatController();
        controller->pCombatState->bFleeing = true;
        controller->CombatController_ForceUpdateCombatArea();
        controller->pCombatInventory->CombatInventory_ForceEquipmentUpdate();
    }
    // Nothing to do here for this context.  src: reasoned
    void Update() {}
};

// A tree node that makes a new context for its children.  src: RTTI
template <class Context>
class CombatBehaviorTreeCreateContextNode {
public:
    void EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object);
};

// Saves the thread's context and makes the newest stack object the context. The context starts; unless that changed
// the thread's node, it updates once and the thread enters the first child.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextFlee>::EnterContext(CombatBehaviorThread* apThread, CombatBehaviorStack::ObjectPtr apContextPtr)
{
    apThread->Stack.Push(apThread->ContextPtr);
    CombatBehaviorStack::ObjectPtr newContext = { &apThread->Stack, apThread->StackFrameArray_iSize - 1 };
    apThread->ContextPtr = newContext;
    void* node = apThread->pCurrentNode;
    CombatBehaviorContextFlee* context = apContextPtr.Get<CombatBehaviorContextFlee>();
    context->Enter();
    if (node == apThread->pCurrentNode) {
        context->Update();
        if (apThread->eStatus != 1) {
            apThread->CombatBehaviorThread_Descend_uint(0);
        }
    }
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_EnterContext_CombatBehaviorContextFlee

// @f4 0x1411495a0  game/ai/combat/CombatBehaviorTreeNode.inl:332
namespace ns_CombatBehaviorTreeCreateContextNode_EnterContext_CombatBehaviorContextHide {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        // The object, or none when the pointer has no stack.  src: reasoned
        template <class T>
        T* Get() const { return stack ? reinterpret_cast<T*>(stack->pBuffer + offset) : 0; }

        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    // Puts a copy of value on top of the stack.  src: reasoned
    template <class T>
    void Push(const T& value)
    {
        uint32_t newSize = uiSize + sizeof(T);
        CombatBehaviorStack_CheckBuffer(newSize);
        T* slot = reinterpret_cast<T*>(pBuffer + uiSize);
        uiSize = newSize;
        *slot = value;
    }

    char* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
};

// src: RTTI (class key)

// The combat state of an actor.  src: RTTI
class CombatState {
public:
    // CombatState::GetUnreachableTargetDistance(Actor*)  // src: modding community (Buffout 4 PDB)
    float CombatState_GetUnreachableTargetDistance(Actor* target);

    uint8_t pad000[0x6D];
    bool bFleeing;  // src: reasoned (set when a flee context starts)
};


// Runs an actor's combat.  src: RTTI
class CombatController {
public:
    // CombatController::ForceUpdateCombatArea(void)  // src: modding community (Buffout 4 PDB)
    void CombatController_ForceUpdateCombatArea();

    uint8_t pad000[0x48];
    CombatState* pCombatState;
    CombatInventory* pCombatInventory;
};

// What a behavior thread belongs to.  src: reasoned (the combat controller at +0x68)
struct CombatBehaviorController {
    uint8_t pad000[0x68];
    CombatController* pCombatController;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorTreeNode;
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend_uint(uint32_t child);

    CombatBehaviorStack Stack;
    uint8_t pad010[0x108];
    uint32_t StackFrameArray_iSize;  // src: reasoned (the new context is the object at this offset minus one)
    uint8_t pad11c[0xC];
    CombatBehaviorStack::ObjectPtr ContextPtr;
    CombatBehaviorTreeNode* pCurrentNode;  // src: reasoned (compared before and after the context's Enter)
    uint8_t pad140[0x8];
    uint32_t eStatus;  // src: reasoned (1: do not descend)
    uint8_t pad14c[0xC];
    CombatBehaviorController* pController;  // src: reasoned (leads to the combat controller)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// The context CombatBehaviorContextHide behaviors run in.  src: RTTI
class CombatBehaviorContextHide {
public:
    // The combat controller of the running behavior thread.  src: reasoned
    static CombatController* GetCombatController() { return CombatBehaviorController_pCurrentThread->pController->pCombatController; }

    // Keeps how far away an unreachable target is.  src: reasoned
    void Enter()
    {
        CombatState* state = GetCombatController()->pCombatState;
        fUnreachableTargetDistance = state->CombatState_GetUnreachableTargetDistance(0);
    }

    // CombatBehaviorContextHide::Update(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorContextHide_Update();
    void Update() { CombatBehaviorContextHide_Update(); }

    uint8_t pad000[0x18];
    float fUnreachableTargetDistance;
};

// A tree node that makes a new context for its children.  src: RTTI
template <class Context>
class CombatBehaviorTreeCreateContextNode {
public:
    void EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object);
};

// Saves the thread's context and makes the newest stack object the context. The context starts; unless that changed
// the thread's node, it updates once and the thread enters the first child.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextHide>::EnterContext(CombatBehaviorThread* apThread, CombatBehaviorStack::ObjectPtr apContextPtr)
{
    apThread->Stack.Push(apThread->ContextPtr);
    CombatBehaviorStack::ObjectPtr newContext = { &apThread->Stack, apThread->StackFrameArray_iSize - 1 };
    apThread->ContextPtr = newContext;
    void* node = apThread->pCurrentNode;
    CombatBehaviorContextHide* pcontext = apContextPtr.Get<CombatBehaviorContextHide>();
    pcontext->Enter();
    if (node == apThread->pCurrentNode) {
        pcontext->Update();
        if (apThread->eStatus != 1) {
            apThread->CombatBehaviorThread_Descend_uint(0);
        }
    }
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_EnterContext_CombatBehaviorContextHide

// @f4 0x141149690  game/ai/combat/CombatBehaviorTreeNode.inl:297
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextFlee_Exit {
class CombatBehaviorStack
{
public:
    class ObjectPtr
    {
    public:
        template <class T> T* Get() const { return pStack->GetData<T>(uiIndex); }

        CombatBehaviorStack* pStack;
        uint32_t uiIndex;
    };

    CombatBehaviorStackFrame* GetFrames() { return bLocal ? kLocal : pHeap; }
    template <class T> T* GetData(uint32_t uiFrame) { return (T*)(Stack_pBuffer + GetFrames()[uiFrame].uiDataOffset); }

    template <class T> T Pop()
    {
        uint32_t uiNewSize = uiSize - sizeof(T);
        T* pTop = (T*)(Stack_pBuffer + uiNewSize);
        T kResult = *pTop;
        uiSize -= sizeof(T);
        return kResult;
    }

    template <class T> void Deallocate();

    char* Stack_pBuffer;
    uint32_t Stack_uiBufferSize;
    uint32_t uiSize;
    uint32_t uiFrameCapacity : 31;
    uint32_t bLocal : 1;
    uint32_t unk14;
    union
    {
        CombatBehaviorStackFrame* pHeap;
        CombatBehaviorStackFrame kLocal[1];
    };
};


class CombatController
{
public:
    void CombatController_ClearStance(); // CombatController::ClearStance (pack callee_names)

    uint8_t pad00[0x48];
    CombatState* pCombatState;
};

class CombatBehaviorController
{
public:
    uint8_t pad00[0x68];
    CombatController* pCombatController;
};

class CombatBehaviorThread
{
public:
    CombatBehaviorStack::ObjectPtr GetCurrentObject() const { return ContextPtr; }

    CombatBehaviorStack Stack;
    uint8_t pad28[0x100];
    CombatBehaviorStack::ObjectPtr ContextPtr;
    uint8_t pad138[0x20];
    CombatBehaviorController* pController;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatBehaviorContextFlee
{
public:
    void Exit()
    {
        CombatBehaviorController_pCurrentThread->pController->pCombatController->pCombatState->bFleeing = false;
        CombatBehaviorController_pCurrentThread->pController->pCombatController->CombatController_ClearStance();
    }
};

class CombatBehaviorTreeNode
{
public:
    virtual ~CombatBehaviorTreeNode();
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

template <class T>
class CombatBehaviorTreeCreateContextNode : public CombatBehaviorTreeNode
{
public:
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

template <class T>
void CombatBehaviorTreeCreateContextNode<T>::Exit(CombatBehaviorThread* apThread) const
{
    CombatBehaviorStack::ObjectPtr ppreviousContextPtr = apThread->Stack.Pop<CombatBehaviorStack::ObjectPtr>();
    apThread->GetCurrentObject().Get<T>()->Exit();
    apThread->Stack.Deallocate<T>();
    apThread->ContextPtr = ppreviousContextPtr;
}

// src: PC_PDB_2019 0x141149690
template class CombatBehaviorTreeCreateContextNode<CombatBehaviorContextFlee>;
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextFlee_Exit

// @f4 0x141149730  game/ai/combat/CombatBehaviorTreeNode.inl:297
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextHide_Exit {
struct CombatBehaviorStack {
    uint8_t* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
};

struct CombatBehaviorThread {
    CombatBehaviorStack Stack;
    uint8_t pad_10[0x118];
    uint64_t ContextPtr_pThread;
    uint64_t savedSecond;
};

extern void CombatBehaviorStack_Deallocate_CombatBehaviorContextHide(CombatBehaviorStack* stack);

void CombatBehaviorTreeCreateContextNode_CombatBehaviorContextHide_Exit(uint64_t self, CombatBehaviorThread* apThread)
{
    uint64_t* entry = reinterpret_cast<uint64_t*>(apThread->Stack.pBuffer + (apThread->Stack.uiSize - 0x10));
    uint64_t first = entry[0];
    uint64_t second = entry[1];
    apThread->Stack.uiSize -= 0x10;
    CombatBehaviorStack_Deallocate_CombatBehaviorContextHide(&apThread->Stack);
    apThread->ContextPtr_pThread = first;
    apThread->savedSecond = second;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextHide_Exit

// @f4 0x141149780  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEnableBlackboardFlag_Exit {
// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    uint8_t* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack Stack;
    uint8_t pad010[0x110];
    // Stack offset of the current node's object.  src: reasoned
    uint32_t uiStackPosition;

    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(Stack.pBuffer + uiStackPosition); }
};

// class key unknown (no RTTI)
class CombatBehaviorEnableBlackboardFlag {
public:
    // The data it keeps on the behavior stack (8 bytes).  src: reasoned
    struct Context {
        uint8_t pad00[0x8];
    };

    // CombatBehaviorEnableBlackboardFlag::Exit  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorEnableBlackboardFlag_Exit();
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void Exit(CombatBehaviorThread* thread);
};

// Leaves the current T and pops its data.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorEnableBlackboardFlag>::Exit(CombatBehaviorThread* apThread)
{
    apThread->GetObject<CombatBehaviorEnableBlackboardFlag>()->CombatBehaviorEnableBlackboardFlag_Exit();
    CombatBehaviorStack& stack = apThread->Stack;
    const uint32_t popped = (sizeof(CombatBehaviorEnableBlackboardFlag::Context) + 3) & ~3u;
    CombatBehaviorEnableBlackboardFlag::Context* context = reinterpret_cast<CombatBehaviorEnableBlackboardFlag::Context*>(stack.pBuffer + (stack.uiSize - popped));
    (void)context;
    stack.uiSize -= popped;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEnableBlackboardFlag_Exit

// @f4 0x1411497b0  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFaceAngle_Exit {
struct CombatBehaviorThread
{
    char* Stack_pBuffer;             // 0x00
    char pad08[4];
    uint32_t Stack_uiSize;          // 0x0c
};

void CombatBehaviorFaceAngle_dtor(void* item);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFaceAngle_Exit(void* self, CombatBehaviorThread* apThread)
{
    CombatBehaviorFaceAngle_dtor(apThread->Stack_pBuffer + (apThread->Stack_uiSize - 0x10));
    apThread->Stack_uiSize -= 0x10;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFaceAngle_Exit

// @f4 0x141149840  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeThroughDoor_Exit {
// src: RTTI (?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorFlankDistant)
// Virtual function slot 3: release the two refcounted pointers of the last
// sixteen-byte element of a byte buffer and drop that element.

struct NiRefObject {
    virtual void slot0();
    virtual void DeleteThis();  // vtable slot 1
    long m_uiRefCount;           // +0x8
    void DecRef() {
        long count = _InterlockedDecrement(&m_uiRefCount);
        if (count == 0)
            DeleteThis();
    }
};

struct CombatBehaviorThread {
    uint8_t* Stack_pBuffer;      // +0x0
    uint32_t Stack_uiBufferSize;  // +0x8
    uint32_t Stack_uiSize;  // +0xc
};

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeThroughDoor_Exit(void*, CombatBehaviorThread* apThread) {
    NiRefObject** slot = reinterpret_cast<NiRefObject**>(apThread->Stack_pBuffer + (apThread->Stack_uiSize - 16));
    NiRefObject* second = slot[1];
    if (second)
        second->DecRef();
    NiRefObject* first = slot[0];
    if (first)
        first->DecRef();
    apThread->Stack_uiSize -= 16;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeThroughDoor_Exit

// @f4 0x1411498a0  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToAlly_Exit {
// src: RTTI (?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorFlankDistant)
// Virtual function slot 3: release the two refcounted pointers of the last
// sixteen-byte element of a byte buffer and drop that element.

struct NiRefObject {
    virtual void slot0();
    virtual void DeleteThis();  // vtable slot 1
    long m_uiRefCount;           // +0x8
    void DecRef() {
        long count = _InterlockedDecrement(&m_uiRefCount);
        if (count == 0)
            DeleteThis();
    }
};

struct CombatBehaviorThread {
    uint8_t* Stack_pBuffer;      // +0x0
    uint32_t Stack_uiBufferSize;  // +0x8
    uint32_t Stack_uiSize;  // +0xc
};

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToAlly_Exit(void*, CombatBehaviorThread* apThread) {
    NiRefObject** slot = reinterpret_cast<NiRefObject**>(apThread->Stack_pBuffer + (apThread->Stack_uiSize - 16));
    NiRefObject* second = slot[1];
    if (second)
        second->DecRef();
    NiRefObject* first = slot[0];
    if (first)
        first->DecRef();
    apThread->Stack_uiSize -= 16;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToAlly_Exit

// @f4 0x141149900  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToCover_Exit {
struct CombatBehaviorThread {
    unsigned char* Stack_pBuffer;
    unsigned Stack_uiBufferSize;
    unsigned Stack_uiSize;
    unsigned char StackFrameArray[0x110];
    unsigned uiStackPosition;
    unsigned char executionState[0x24];
    unsigned eStatus;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatCoverLocation;
class CombatBehaviorFleeToCover;
extern void CombatPath_Fail(CombatCoverLocation*);
extern void CombatBehaviorFleeToCover_dtor(CombatBehaviorFleeToCover*);


class CombatBehaviorFleeToCover {
public:
    CombatCoverLocation* cover;
    unsigned char fleeState[32];
};

template <class T>
class CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
public:
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

template <>
// src: PC_PDB_2019 0x141149900
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFleeToCover>::Exit(
    CombatBehaviorThread* apThread) const
{
    CombatBehaviorFleeToCover* current = reinterpret_cast<CombatBehaviorFleeToCover*>(
        apThread->Stack_pBuffer + apThread->uiStackPosition);
    if (current->cover && CombatBehaviorController_pCurrentThread->eStatus == 1)
        CombatPath_Fail(current->cover);
    CombatBehaviorFleeToCover* frame = reinterpret_cast<CombatBehaviorFleeToCover*>(
        apThread->Stack_pBuffer + (apThread->Stack_uiSize - static_cast<unsigned int>(sizeof(CombatBehaviorFleeToCover))));
    CombatBehaviorFleeToCover_dtor(frame);
    apThread->Stack_uiSize -= sizeof(CombatBehaviorFleeToCover);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToCover_Exit

// @f4 0x141149960  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceSuccess_Exit {
// Argument block whose counter field sits at offset 0x0C.
struct CombatBehaviorThread {
    int unk00;
    int unk04;
    int Stack_uiBufferSize;
    int Stack_uiSize;
};

// Stand-in for the behavior tree node object base (RTTI: CombatBehaviorTreeNodeObjectBase).
class CombatBehaviorTreeNodeObjectBase {
public:
    virtual void CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceSuccess_Exit(CombatBehaviorThread* a_arg);
};

// Virtual slot 3: lower the argument's counter by four.
void CombatBehaviorTreeNodeObjectBase::CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceSuccess_Exit(CombatBehaviorThread* apThread) {
    apThread->Stack_uiSize -= 4;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceSuccess_Exit

// @f4 0x141149970  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorHide_Exit {
// A scheduled entry whose remaining time is decremented here.  src: reasoned name
struct CombatBehaviorThread {
    uint8_t pad000[0xc];
    int32_t Stack_uiSize;       // 0x0c
};

// The per-thread holder (TLS offset 0x8f0).  src: reasoned name
struct TlsHolder;

struct TlsOwner {
    uint8_t pad000[0x158];
    void* m_pField158;          // 0x158
};

struct TlsHolder {
    uint8_t pad000[0x68];
    void* m_pField68;           // 0x68
};

// The per-thread holder pointer.  src: reasoned name
extern "C" __declspec(thread) TlsHolder* CombatBehaviorController_pCurrentThread;

extern "C" void CombatController_ClearStance(void* target);

// Retires the entry: clears the thread state and shortens the schedule.
// src: reasoned name
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorHide_Exit(void* unused, CombatBehaviorThread* apThread)
{
    TlsHolder* holder = CombatBehaviorController_pCurrentThread;
    CombatController_ClearStance(*(void**)((char*)((TlsOwner*)holder)->m_pField158 + 0x68));
    apThread->Stack_uiSize -= 0x10;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorHide_Exit

// @f4 0x1411499b0  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorMoveToReference_Exit {
extern "C" {
    void CombatBehaviorFollowPath_dtor(void* param1);
}

struct TargetObject {
    void* Stack_pBuffer;
    uint32_t Stack_uiBufferSize;
    uint32_t Stack_uiSize;
};

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorMoveToReference_Exit(TargetObject* self, TargetObject* apThread) {
    uint32_t size = apThread->Stack_uiSize;
    void* base = apThread->Stack_pBuffer;

    size -= 8;
    void* target_ptr = (uint8_t*)base + size;

    CombatBehaviorFollowPath_dtor(target_ptr);

    apThread->Stack_uiSize -= 8;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorMoveToReference_Exit

// @f4 0x1411499e0  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPanic_Exit {
class CombatBehaviorPanic;

// Behavior-tree node wrapper named by the game's RTTI as
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorPanic>; only the virtual
// slots up to the one defined here are declared.
template <class T>
class CombatBehaviorTreeNodeObjectBase
{
public:
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void CombatBehaviorTreeNodeObjectBase_CombatBehaviorPanic_Exit(layout::CombatBehaviorThread* node);
};

// Virtual function slot 3 (RTTI): subtracts 4 from the signed value at
// +0x0C of the node it is given.
// src: RTTI
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorPanic>::CombatBehaviorTreeNodeObjectBase_CombatBehaviorPanic_Exit(layout::CombatBehaviorThread* apThread)
{
    layout::CombatBehaviorThread* counter = apThread;
    counter->Stack.uiSize += -4;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPanic_Exit

// @f4 0x1411499f0  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorTrackTarget_Exit {
extern "C" {
    void CombatBehaviorTrackTarget_dtor(void* param1);
}

struct TargetObject {
    void* Stack_pBuffer;
    uint32_t Stack_uiBufferSize;
    uint32_t Stack_uiSize;
};

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorTrackTarget_Exit(TargetObject* self, TargetObject* apThread) {
    uint32_t size = apThread->Stack_uiSize;
    void* base = apThread->Stack_pBuffer;

    size -= 8;
    void* target_ptr = (uint8_t*)base + size;

    CombatBehaviorTrackTarget_dtor(target_ptr);

    apThread->Stack_uiSize -= 8;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorTrackTarget_Exit

// @f4 0x141149a30  game/ai/combat/CombatBehaviorContext.inl:35
namespace ns_CombatBehaviorContext_CombatBehaviorContextFlee_Fail {
struct ScrapStackEntry_141149a30
{
    void* data;            // 00
    unsigned int offset;   // 08
    unsigned int pad0C;    // 0C
};

struct ScrapStackEntryArray_141149a30
{
    unsigned int capacity;        // 00, high bit set while the entries are stored locally
    unsigned int pad04;           // 04
    union
    {
        ScrapStackEntry_141149a30* heap;
        ScrapStackEntry_141149a30 local[16];
    } storage;                    // 08
    unsigned int size;            // 108

    ScrapStackEntry_141149a30* GetData() { return (capacity & 0x80000000) ? storage.local : storage.heap; }
    ScrapStackEntry_141149a30& operator[](unsigned int i) { return GetData()[i]; }
};

struct CombatBehaviorThread
{
    char* Stack_pBuffer;                   // 000
    unsigned long long unk08;     // 008
    ScrapStackEntryArray_141149a30 StackFrameArray; // 010
};

__declspec(thread) extern CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_SetFailed(CombatBehaviorThread* stack, bool flag);
void CombatBehaviorThread_Ascend(CombatBehaviorThread* stack);
void CombatBehaviorThread_Abort(CombatBehaviorThread* stack);

void CombatBehaviorContext_CombatBehaviorContextFlee_Fail(void* address)
{
    CombatBehaviorThread* stack = CombatBehaviorController_pCurrentThread;
    unsigned int index = stack->StackFrameArray.size - 1;
    if (stack->Stack_pBuffer + stack->StackFrameArray[index].offset == address)
    {
        CombatBehaviorThread_SetFailed(stack, true);
        CombatBehaviorThread_Ascend(stack);
    }
    else
    {
        CombatBehaviorThread_Abort(stack);
    }
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextFlee_Fail

// @f4 0x141149aa0  game/ai/combat/CombatBlackboard.inl:568
namespace ns_CombatStaticBlackboardMemberArray_FindMember_CombatBehaviorContextFlee {
struct Entry;

struct EntryArray
{
    BSTArrayHeapAllocator storage;
    BSTArrayBase base;
};

bool FindCombatBlackboardMember(Entry* entry, void* key);

Entry* CombatStaticBlackboardMemberArray_FindMember_CombatBehaviorContextFlee(EntryArray* array, void* arName)
{
    uint32_t found = 0xFFFFFFFF;
    uint32_t count = array->base.size;
    for (uint32_t i = 0; i < count && found == 0xFFFFFFFF; ++i) {
        Entry** entries = static_cast<Entry**>(array->storage.data);
        if (FindCombatBlackboardMember(entries[i], arName)) {
            found = i;
        }
    }
    return found != 0xFFFFFFFF ? static_cast<Entry**>(array->storage.data)[found] : 0;
}
}   // namespace ns_CombatStaticBlackboardMemberArray_FindMember_CombatBehaviorContextFlee

// @f4 0x141149b20  game/ai/combat/CombatPathBuilder.inl:378
namespace ns_CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyFlee_CombatPathingSearchPolicyTunnel {
struct CombatPathingRequest
{
    virtual bool unk00();
    virtual bool GetType();
    virtual bool CopyTo();
    virtual bool Write();
    virtual bool Read();
    virtual bool CheckValid();
    virtual bool PrintDebugText();
    virtual bool UpdateRequest();
    virtual bool SetupSearch();
    virtual bool StartSearch();
    virtual bool FinishSearch(void* owner);
};

struct CombatNavmeshSearchT
{
    char unk00[0x170];
    CombatPathingRequest* spRequest;
    char unk178[0x50];
    int eState;
};

void CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyFlee_CombatPathingSearchPolicyTunnel(CombatNavmeshSearchT* self)
{
    if (!self->spRequest->FinishSearch(self))
        self->eState = 2;
}
}   // namespace ns_CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyFlee_CombatPathingSearchPolicyTunnel

// @f4 0x141149b50  game/ai/combat/CombatPathBuilder.inl:378
struct Virtual11
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual void F6();
	virtual void F7();
	virtual void F8();
	virtual void F9();
	virtual bool FinishSearch(void* apArg);
};

void CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyFlee_CombatPathingSearchPolicyStandard(char* apThis)
{
	if (!(*reinterpret_cast<Virtual11**>(apThis + 0x170))->FinishSearch(apThis))
		*reinterpret_cast<int*>(apThis + 0x1c8) = 2;
}

// @f4 0x141149b80  game/ai/combat/combatpathingrequestgeneric.inl:50
namespace ns_CombatPathingRequestGeneric_FinishedBuilding_CombatPathingGoalPolicyFlee {
void CombatPathingRequest_FinishedBuilding();

void CombatPathingRequestGeneric_FinishedBuilding_CombatPathingGoalPolicyFlee(void)
{
    CombatPathingRequest_FinishedBuilding();
    return;
}
}   // namespace ns_CombatPathingRequestGeneric_FinishedBuilding_CombatPathingGoalPolicyFlee

// @f4 0x141149b90  game/ai/combat/CombatBlackboard.inl:714
void* CombatBehaviorStaticBlackboardBase_GetBuffer_CombatBehaviorContextFlee(void* value)
{
    return value;
}

// @f4 0x141149ba0  game/ai/combat/combatpathingrequestgeneric.h:62
namespace ns_CombatPathingRequestGeneric_GetBuilderType_CombatPathingGoalPolicyFlee {
void CombatPathBuilderUtilities_GetBuilderType_CombatPathingGoalPolicyFlee();

void CombatPathingRequestGeneric_GetBuilderType_CombatPathingGoalPolicyFlee(void)
{
    CombatPathBuilderUtilities_GetBuilderType_CombatPathingGoalPolicyFlee();
    return;
}
}   // namespace ns_CombatPathingRequestGeneric_GetBuilderType_CombatPathingGoalPolicyFlee

// @f4 0x141149bb0  game/ai/combat/CombatBehaviorContext.inl:48
namespace ns_CombatBehaviorContext_CombatBehaviorContextFlee_GetClass {
// src: reasoned layout from this function: a 16-byte table entry (an offset at +8)
struct OffsetTableEntry {
    uint64_t unk00;    // 00
    uint32_t offset;   // 08
    uint32_t unk0C;    // 0C
};

// src: reasoned layout from this function: the table (a base, flags with 0x80000000 = entries stored in place at
// +0x18, else a pointer to them there)
struct CombatBehaviorThread {
    uint8_t* Stack_pBuffer;              // 00
    uint64_t unk08;             // 08
    uint32_t flags;             // 10
    uint32_t unk14;             // 14
    OffsetTableEntry* StackFrameArray_ExtendedBuffer_Core_Buffer;  // 18
};

// src: reasoned layout from this function: the owner (the table at +0x128, the index at +0x130)
struct OffsetTableOwner {
    uint8_t unk000[0x128];
    CombatBehaviorThread* ContextPtr_pThread;   // 128
    uint64_t index;       // 130
};

// src: the function's name is not known. Returns the table's base plus the offset of the owner's entry.
uint8_t* CombatBehaviorContext_CombatBehaviorContextFlee_GetClass(OffsetTableOwner* apThread)
{
    CombatBehaviorThread* table = apThread->ContextPtr_pThread;
    uint64_t index = apThread->index;
    OffsetTableEntry* entries = (table->flags & 0x80000000) ? reinterpret_cast<OffsetTableEntry*>(&table->StackFrameArray_ExtendedBuffer_Core_Buffer)
                                                            : table->StackFrameArray_ExtendedBuffer_Core_Buffer;
    return table->Stack_pBuffer + entries[static_cast<uint32_t>(index)].offset;
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextFlee_GetClass

// @f4 0x141149be0  game/ai/combat/CombatBehaviorTreeNode.h:231
namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_SettingT {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_SettingT;
extern unsigned char CombatBehaviorTreeConditionalNode_type_SettingT[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_SettingT();

void* CombatBehaviorTreeConditionalNode_GetClassType_SettingT()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_SettingT & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_SettingT = CombatBehaviorTreeConditionalNode_local_static_guard_SettingT | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_SettingT, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_SettingT);
    }
    return CombatBehaviorTreeConditionalNode_type_SettingT;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_SettingT

// @f4 0x141149c40  game/ai/combat/CombatBehaviorTreeNode.h:231
namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorMemberFunc_Actor {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorMemberFunc_Actor;
extern unsigned char CombatBehaviorTreeConditionalNode_type_CombatBehaviorMemberFunc_Actor[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorMemberFunc_Actor();

void* CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorMemberFunc_Actor()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorMemberFunc_Actor & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorMemberFunc_Actor = CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorMemberFunc_Actor | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_CombatBehaviorMemberFunc_Actor, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorMemberFunc_Actor);
    }
    return CombatBehaviorTreeConditionalNode_type_CombatBehaviorMemberFunc_Actor;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorMemberFunc_Actor

// @f4 0x141149ca0  game/ai/combat/CombatBehaviorTreeNode.h:231
namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorContextFlee {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextFlee;
extern unsigned char CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextFlee[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextFlee();

void* CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorContextFlee()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextFlee & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextFlee = CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextFlee | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextFlee, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextFlee);
    }
    return CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextFlee;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorContextFlee

// @f4 0x141149d00  game/ai/combat/CombatBehaviorTreeNode.h:199
namespace ns_CombatBehaviorTreeNodeEvaluateFunction_GetClassType_CombatBehaviorContextFlee {
class BSFixedString {
public:
    BSFixedString(const char* string) throw();

    const char* pData;
};

int atexit_atonexit(void (*handler)()) throw();
void atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorContextFlee();

extern BSFixedString CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorContextFlee;
extern uint32_t CombatBehaviorTreeNodeEvaluateFunction_local_static_guard_CombatBehaviorContextFlee;

// Returns the shared "CombatBehaviorTreeNodeEvaluateFunction" fixed string, creating it and registering its exit-time destructor on first use.
BSFixedString* CombatBehaviorTreeNodeEvaluateFunction_GetClassType_CombatBehaviorContextFlee()
{
    if (!(CombatBehaviorTreeNodeEvaluateFunction_local_static_guard_CombatBehaviorContextFlee & 1)) {
        CombatBehaviorTreeNodeEvaluateFunction_local_static_guard_CombatBehaviorContextFlee |= 1;
        new (&CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorContextFlee) BSFixedString("CombatBehaviorTreeNodeEvaluateFunction");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorContextFlee);
    }
    return &CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorContextFlee;
}
}   // namespace ns_CombatBehaviorTreeNodeEvaluateFunction_GetClassType_CombatBehaviorContextFlee

// @f4 0x141149d60  game/ai/combat/CombatBehaviorTreeNode.h:199
namespace ns_CombatBehaviorTreeNodeEvaluateFunction_GetClassType_CombatState {
extern int CombatBehaviorTreeNodeEvaluateFunction_local_static_guard_CombatState;
extern unsigned char CombatBehaviorTreeNodeEvaluateFunction_type_CombatState[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatState();

void* CombatBehaviorTreeNodeEvaluateFunction_GetClassType_CombatState()
{
    if ((CombatBehaviorTreeNodeEvaluateFunction_local_static_guard_CombatState & 1) == 0)
    {
        CombatBehaviorTreeNodeEvaluateFunction_local_static_guard_CombatState = CombatBehaviorTreeNodeEvaluateFunction_local_static_guard_CombatState | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeEvaluateFunction_type_CombatState, "CombatBehaviorTreeNodeEvaluateFunction");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatState);
    }
    return CombatBehaviorTreeNodeEvaluateFunction_type_CombatState;
}
}   // namespace ns_CombatBehaviorTreeNodeEvaluateFunction_GetClassType_CombatState

// @f4 0x141149dc0  game/ai/combat/CombatBehaviorTreeNode.h:199
namespace ns_CombatBehaviorTreeNodeEvaluateFunction_GetClassType_CombatBehaviorUnaryExpression_CombatState {
extern int CombatBehaviorTreeNodeEvaluateFunction_local_static_guard_CombatBehaviorUnaryExpression_CombatState;
extern unsigned char CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorUnaryExpression_CombatState[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorUnaryExpression_CombatState();

void* CombatBehaviorTreeNodeEvaluateFunction_GetClassType_CombatBehaviorUnaryExpression_CombatState()
{
    if ((CombatBehaviorTreeNodeEvaluateFunction_local_static_guard_CombatBehaviorUnaryExpression_CombatState & 1) == 0)
    {
        CombatBehaviorTreeNodeEvaluateFunction_local_static_guard_CombatBehaviorUnaryExpression_CombatState = CombatBehaviorTreeNodeEvaluateFunction_local_static_guard_CombatBehaviorUnaryExpression_CombatState | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorUnaryExpression_CombatState, "CombatBehaviorTreeNodeEvaluateFunction");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorUnaryExpression_CombatState);
    }
    return CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorUnaryExpression_CombatState;
}
}   // namespace ns_CombatBehaviorTreeNodeEvaluateFunction_GetClassType_CombatBehaviorUnaryExpression_CombatState

// @f4 0x141149e20  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorEnableBlackboardFlag {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorEnableBlackboardFlag;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorEnableBlackboardFlag[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorEnableBlackboardFlag();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorEnableBlackboardFlag()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorEnableBlackboardFlag & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorEnableBlackboardFlag = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorEnableBlackboardFlag | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorEnableBlackboardFlag, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorEnableBlackboardFlag);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorEnableBlackboardFlag;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorEnableBlackboardFlag

// @f4 0x141149e80  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFaceAngle_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFaceAngle;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFaceAngle[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFaceAngle();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorFaceAngle_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFaceAngle & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFaceAngle = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFaceAngle | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFaceAngle, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFaceAngle);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFaceAngle;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFaceAngle_GetClassType

// @f4 0x141149ee0  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlee_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFlee;
extern unsigned char CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlee_GetClassType_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlee();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlee_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFlee & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFlee = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFlee | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlee_GetClassType_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlee);
    }
    return CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlee_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlee_GetClassType

// @f4 0x141149f40  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorFleeThroughDoor {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFleeThroughDoor;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFleeThroughDoor[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFleeThroughDoor();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorFleeThroughDoor()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFleeThroughDoor & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFleeThroughDoor = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFleeThroughDoor | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFleeThroughDoor, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFleeThroughDoor);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFleeThroughDoor;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorFleeThroughDoor

// @f4 0x141149fa0  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToAlly_GetClassType {

extern BSFixedString CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFleeToAlly;
extern uint32_t CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFleeToAlly; // initialisation flags of the function-local name object

void BSFixedString_ctor_char(BSFixedString* name, const char* text);
int atexit_atonexit(void (*function)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFleeToAlly();

BSFixedString* CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToAlly_GetClassType()
{
    if (!(CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFleeToAlly & 1))
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFleeToAlly |= 1;
        BSFixedString_ctor_char(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFleeToAlly, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFleeToAlly);
    }
    return &CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFleeToAlly;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToAlly_GetClassType

// @f4 0x14114a000  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToCover_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFleeToCover;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFleeToCover[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFleeToCover();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToCover_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFleeToCover & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFleeToCover = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFleeToCover | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFleeToCover, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFleeToCover);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFleeToCover;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFleeToCover_GetClassType

// @f4 0x14114a060  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceSuccess_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorForceSuccess;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorForceSuccess[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorForceSuccess();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceSuccess_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorForceSuccess & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorForceSuccess = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorForceSuccess | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorForceSuccess, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorForceSuccess);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorForceSuccess;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceSuccess_GetClassType

// @f4 0x14114a0c0  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorHide_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorHide;
extern unsigned char CombatBehaviorTreeNodeObjectBase_CombatBehaviorHide_GetClassType_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorHide();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorHide_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorHide & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorHide = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorHide | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_CombatBehaviorHide_GetClassType_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorHide);
    }
    return CombatBehaviorTreeNodeObjectBase_CombatBehaviorHide_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorHide_GetClassType

// @f4 0x14114a120  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorMoveToReference {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorMoveToReference;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMoveToReference[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMoveToReference();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorMoveToReference()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorMoveToReference & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorMoveToReference = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorMoveToReference | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMoveToReference, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMoveToReference);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorMoveToReference;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorMoveToReference

// @f4 0x14114a180  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPanic_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorPanic;
extern unsigned char CombatBehaviorTreeNodeObjectBase_CombatBehaviorPanic_GetClassType_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorPanic();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorPanic_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorPanic & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorPanic = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorPanic | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_CombatBehaviorPanic_GetClassType_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorPanic);
    }
    return CombatBehaviorTreeNodeObjectBase_CombatBehaviorPanic_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPanic_GetClassType

// @f4 0x14114a1e0  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorTrackTarget_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorTrackTarget;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorTrackTarget[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorTrackTarget();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorTrackTarget_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorTrackTarget & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorTrackTarget = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorTrackTarget | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorTrackTarget, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorTrackTarget);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorTrackTarget;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorTrackTarget_GetClassType

// @f4 0x14114a240  game/ai/combat/CombatPath.h:488
namespace ns_CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFlee {
extern void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* hash, const char* string, int unk1, int unk2);
extern uint32_t CombatObjectBase_GenerateClassType(const char* name);
extern uint32_t CombatPathRequestGeneric_local_static_guard_CombatPathingGoalPolicyFlee;
extern uint32_t CombatPathRequestGeneric_uiclassType_CombatPathingGoalPolicyFlee;
extern uint32_t CombatPathingGoalPolicyFlee_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyFlee_GetClassType_uiclassType;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_uiclassType;

// src: STRING "CombatPathRequestGeneric" (type id of CombatPathRequestGeneric combined with its goal and search policy name hashes: CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard)
uint32_t GetCombatPathRequestGenericTypeId()
{
    if (!(CombatPathRequestGeneric_local_static_guard_CombatPathingGoalPolicyFlee & 1)) {
        CombatPathRequestGeneric_local_static_guard_CombatPathingGoalPolicyFlee |= 1;
        uint32_t goalHash;
        uint32_t searchHash;
        if (!(CombatPathingGoalPolicyFlee_GetClassType_local_static_guard & 1)) {
            CombatPathingGoalPolicyFlee_GetClassType_local_static_guard |= 1;
            goalHash = 0;
            BSCRC32_GenerateCRC_char_ForceCaseMode(&goalHash, "CombatPathingGoalPolicyFlee", BSCRC32::FORCE_CASE_NONE, 0);
            CombatPathingGoalPolicyFlee_GetClassType_uiclassType = goalHash;
        }
        uint32_t goalPolicy = CombatPathingGoalPolicyFlee_GetClassType_uiclassType;
        if (!(CombatPathingSearchPolicyStandard_GetClassType_local_static_guard & 1)) {
            CombatPathingSearchPolicyStandard_GetClassType_local_static_guard |= 1;
            searchHash = 0;
            BSCRC32_GenerateCRC_char_ForceCaseMode(&searchHash, "CombatPathingSearchPolicyStandard", BSCRC32::FORCE_CASE_NONE, 0);
            CombatPathingSearchPolicyStandard_GetClassType_uiclassType = searchHash;
        }
        uint32_t searchPolicy = CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
        CombatPathRequestGeneric_uiclassType_CombatPathingGoalPolicyFlee = CombatObjectBase_GenerateClassType("CombatPathRequestGeneric") ^ searchPolicy ^ goalPolicy;
    }
    return CombatPathRequestGeneric_uiclassType_CombatPathingGoalPolicyFlee;
}
}   // namespace ns_CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFlee

// @f4 0x14114a320  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee {
extern uint32_t CombatPathT_local_static_guard_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee;
extern uint32_t CombatPathT_uiclassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee;
extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;

uint32_t CombatObjectBase_GenerateClassType(const char* name);
uint32_t CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFlee();
uint32_t CombatSharedPathT_CombatCoveredPath_GetClassType();

// Lazily computes and caches a combined identifier.
uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee()
{
    if ((CombatPathT_local_static_guard_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee & 1) == 0) {
        CombatPathT_local_static_guard_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee |= 1;
        if ((CombatPathDestinationNone_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
            CombatPathDestinationNone_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
        }
        uint32_t base = CombatPathDestinationNone_GetClassType_uiclassType;
        uint32_t id = CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFlee() ^ CombatSharedPathT_CombatCoveredPath_GetClassType() ^ base;
        CombatPathT_uiclassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee = id;
        return id;
    }
    return CombatPathT_uiclassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee;
}
}   // namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x14114a3b0  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee {
extern uint32_t CombatPathT_local_static_guard_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee;
extern uint32_t CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee;
extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;

uint32_t CombatObjectBase_GenerateClassType(const char* name);
uint32_t CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFlee();
uint32_t CombatSharedPathT_CombatPath_GetClassType();

// Lazily computes and caches a combined identifier.
uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee()
{
    if ((CombatPathT_local_static_guard_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee & 1) == 0) {
        CombatPathT_local_static_guard_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee |= 1;
        if ((CombatPathDestinationNone_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
            CombatPathDestinationNone_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
        }
        uint32_t base = CombatPathDestinationNone_GetClassType_uiclassType;
        uint32_t id = CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFlee() ^ CombatSharedPathT_CombatPath_GetClassType() ^ base;
        CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee = id;
        return id;
    }
    return CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee;
}
}   // namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x14114a440  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee {
extern uint32_t CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee;
extern uint32_t CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee;
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard;
extern uint32_t CombatCoveredPath_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;

uint32_t CombatObjectBase_GenerateClassType(const char* name);
uint32_t CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFlee();

inline uint32_t GetCoveredPathId()
{
    uint32_t id;
    if (!(CombatCoveredPath_GetClassType_local_static_guard & 1)) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        id = CombatObjectBase_GenerateClassType("CombatCoveredPath");
        CombatCoveredPath_GetClassType_uiclassType = id;
    } else {
        id = CombatCoveredPath_GetClassType_uiclassType;
    }
    return id;
}

inline uint32_t GetNoDestinationId()
{
    uint32_t id;
    if (!(CombatPathDestinationNone_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
        id = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
        CombatPathDestinationNone_GetClassType_uiclassType = id;
    } else {
        id = CombatPathDestinationNone_GetClassType_uiclassType;
    }
    return id;
}

uint32_t CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee()
{
    if (!(CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee & 1)) {
        CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee |= 1;
        uint32_t pathId = GetCoveredPathId();
        uint32_t destinationId = GetNoDestinationId();
        return CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee = CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFlee() ^ destinationId ^ pathId;
    }
    return CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee;
}
}   // namespace ns_CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x14114a4f0  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee {
extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;
extern uint32_t CombatPath_GetClassType_uiclassType;
extern uint32_t CombatPath_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee;
extern uint32_t CombatPathT_local_static_guard_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee;

uint32_t CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFlee();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee()
{
    if ((CombatPathT_local_static_guard_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee & 1) == 0) {
        CombatPathT_local_static_guard_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee |= 1;
        if ((CombatPath_GetClassType_local_static_guard & 1) == 0) {
            CombatPath_GetClassType_local_static_guard |= 1;
            CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPath");
        }
        uint32_t value = CombatPath_GetClassType_uiclassType;
        if ((CombatPathDestinationNone_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
            CombatPathDestinationNone_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
        }
        uint32_t value2 = CombatPathDestinationNone_GetClassType_uiclassType;
        CombatPathT_uiclassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee = CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFlee() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x14114a5a0  game/ai/combat/combatpathingrequestgeneric.h:72
namespace ns_CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFlee {
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* out, const void* src, uint32_t mode, uint32_t seed);
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);

extern uint32_t CombatPathingRequestGeneric_local_static_guard_CombatPathingGoalPolicyFlee;
extern uint32_t CombatPathingRequestGeneric_uiclassType_CombatPathingGoalPolicyFlee;
extern uint32_t CombatPathingGoalPolicyFlee_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyFlee_GetClassType_uiclassType;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_uiclassType;

inline uint32_t StringHash(const char* text)
{
    uint32_t hash = 0;
    BSCRC32_GenerateCRC_char_ForceCaseMode(&hash, text, BSCRC32::FORCE_CASE_NONE, 0);
    return hash;
}

inline uint32_t KeyHash(uint64_t key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    return hash;
}

inline uint32_t GoalPolicy()
{
    if (!(CombatPathingGoalPolicyFlee_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicyFlee_GetClassType_local_static_guard |= 1;
        CombatPathingGoalPolicyFlee_GetClassType_uiclassType = StringHash("CombatPathingGoalPolicyFlee");
    }
    return CombatPathingGoalPolicyFlee_GetClassType_uiclassType;
}

inline uint32_t SearchPolicy()
{
    if (!(CombatPathingSearchPolicyStandard_GetClassType_local_static_guard & 1)) {
        CombatPathingSearchPolicyStandard_GetClassType_local_static_guard |= 1;
        CombatPathingSearchPolicyStandard_GetClassType_uiclassType = StringHash("CombatPathingSearchPolicyStandard");
    }
    return CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
}

uint32_t CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFlee()
{
    if (!(CombatPathingRequestGeneric_local_static_guard_CombatPathingGoalPolicyFlee & 1)) {
        CombatPathingRequestGeneric_local_static_guard_CombatPathingGoalPolicyFlee |= 1;
        uint64_t key = ((uint64_t)GoalPolicy() << 32) | SearchPolicy();
        CombatPathingRequestGeneric_uiclassType_CombatPathingGoalPolicyFlee = StringHash("CombatPathingRequestGeneric") ^ KeyHash(key);
    }
    return CombatPathingRequestGeneric_uiclassType_CombatPathingGoalPolicyFlee;
}
}   // namespace ns_CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFlee

// @f4 0x14114a6b0  game/ai/combat/CombatBehaviorFlee.cpp:502
namespace ns_CombatPathingGoalPolicyFlee_GetClassType {
extern unsigned int CombatPathingGoalPolicyFlee_GetClassType_local_static_guard;
extern unsigned int CombatPathingGoalPolicyFlee_GetClassType_uiclassType;
void BSCRC32_GenerateCRC_char_ForceCaseMode(unsigned int* crc, const char* text, int mode, unsigned int seed);

// src: string (CRC32 of "CombatPathingGoalPolicyFlee", cached in a function-local static)
unsigned int GetTypeCRC_CombatPathingGoalPolicyFlee()
{
    if (!(CombatPathingGoalPolicyFlee_GetClassType_local_static_guard & 1))
    {
        CombatPathingGoalPolicyFlee_GetClassType_local_static_guard |= 1;
        unsigned int crc = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&crc, "CombatPathingGoalPolicyFlee", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathingGoalPolicyFlee_GetClassType_uiclassType = crc;
    }
    return CombatPathingGoalPolicyFlee_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathingGoalPolicyFlee_GetClassType

// @f4 0x14114a7d0  game/ai/combat/CombatPathBuilder.inl:554
extern "C" {
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern uint32_t CombatPathingGoalPolicyFlee_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyFlee_GetClassType_uiclassType;
}

void* CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyFlee_CombatPathingSearchPolicyTunnel(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathingGoalPolicyFlee_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicyFlee_GetClassType_local_static_guard |= 1;
        uint32_t tmp = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&tmp, "CombatPathingGoalPolicyFlee", BSCRC32::FORCE_CASE_NONE, 0);
        val = tmp;
        CombatPathingGoalPolicyFlee_GetClassType_uiclassType = val;
    } else {
        val = CombatPathingGoalPolicyFlee_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 464;
    }
    return nullptr;
}

// @f4 0x14114a850  game/ai/combat/CombatPathBuilder.inl:554
extern "C" {
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern uint32_t CombatPathingGoalPolicyFlee_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyFlee_GetClassType_uiclassType;
}

void* CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyFlee_CombatPathingSearchPolicyStandard(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathingGoalPolicyFlee_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicyFlee_GetClassType_local_static_guard |= 1;
        uint32_t tmp = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&tmp, "CombatPathingGoalPolicyFlee", BSCRC32::FORCE_CASE_NONE, 0);
        val = tmp;
        CombatPathingGoalPolicyFlee_GetClassType_uiclassType = val;
    } else {
        val = CombatPathingGoalPolicyFlee_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 464;
    }
    return nullptr;
}

// @f4 0x14114a8e0  game/ai/combat/CombatBlackboard.inl:733
namespace ns_CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorContextFlee {
struct CombatStaticBlackboardMemberArray
{
    uint8_t pad0[0x18];
    int uiMemberSize;
};

CombatStaticBlackboardMemberArray* BSTSingletonImplicit_QInstance_CombatBehaviorContextFlee();

int CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorContextFlee()
{
    CombatStaticBlackboardMemberArray* obj = BSTSingletonImplicit_QInstance_CombatBehaviorContextFlee();
    return obj->uiMemberSize;
}
}   // namespace ns_CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorContextFlee

// @f4 0x14114b4d0  game/ai/combat/CombatBehaviorContext.inl:67
namespace ns_CombatBehaviorContext_CombatBehaviorContextFlee_GetObjectExtraSize {
struct CombatStaticBlackboardMemberArray {
    uint64_t MemberArray_pBuffer;
    uint64_t unk08;
    uint32_t MemberArray_iSize;
    uint32_t unk14;
    uint32_t uiMemberSize;
    uint32_t unk1c;
};

extern "C" CombatStaticBlackboardMemberArray* BSTSingletonImplicit_QInstance_CombatBehaviorContextFlee();

extern "C" uint32_t CombatBehaviorContext_CombatBehaviorContextFlee_GetObjectExtraSize()
{
    CombatStaticBlackboardMemberArray* ptr = BSTSingletonImplicit_QInstance_CombatBehaviorContextFlee();
    uint32_t val = ptr->uiMemberSize;
    val += 3;
    val &= 0xfffffffc;
    return val;
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextFlee_GetObjectExtraSize

// @f4 0x14114b4f0  game/ai/combat/CombatBlackboard.h:56
namespace ns_CombatBlackboardMember_GetObjectSize_BSTTuple {
// Returns the fixed value 0x10; what the value means is not known yet.
int CombatBlackboardMember_GetObjectSize_BSTTuple()
{
    return 0x10;
}
}   // namespace ns_CombatBlackboardMember_GetObjectSize_BSTTuple

// @f4 0x14114b500  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee {
void CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee();

void CombatPathT_GetObjectType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee(void)
{
    CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x14114b510  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee {
void CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee();

void CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee(void)
{
    CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x14114b520  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee {
void CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee();

void CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee(void)
{
    CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee

// @f4 0x14114b530  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee {
void CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee();

void CombatPathT_GetObjectType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee(void)
{
    CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlee
