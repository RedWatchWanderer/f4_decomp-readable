// Functions of game/ai/combat/CombatBehaviorSearch in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <cstdint>
#include "BSTArray.h"
#include <stdint.h>
#include "shared/AStarNode.h"
#include "shared/BGSSaveGameBuffer.h"
#include "shared/BSFastNavmeshTriHandle.h"
#include "shared/BSTFactoryManager.h"
#include "shared/BSTScatterTable.h"
#include "shared/BehaviorThread.h"
#include "shared/Blob.h"
#include "shared/CombatBehaviorStack.h"
#include "shared/CombatPathBuilder.h"
#include "shared/CombatPathingSearchPolicyCharge.h"
#include "shared/CombatPathingSearchPolicyCovered.h"
#include "shared/CombatPathingSearchPolicyDistract.h"
#include "shared/CombatPathingSearchPolicyFlank.h"
#include "shared/CombatPathingSearchPolicyTunnel.h"
#include "shared/CombatPathingSearchPolicyWithdraw.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/IPathBuilderFactoryBase.h"
#include "shared/OpNot.h"
#include "shared/BSPathingRequest.h"
#include "shared/CombatObjectBase.h"
#include "shared/CombatPathingSearchPolicyStandard.h"
#include "shared/BehaviorFrame.h"
#include "shared/BehaviorFrames.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/CombatObjectSaveLoadManager.h"
#include "types/BSNavmesh.h"
#include "types/BSFastNavmeshEdgeHandle.h"
#include "types/CombatBehaviorContextSearch.h"
#include "types/CombatBehaviorTreeNode.h"
#include "types/CombatPathingGoalPolicySearch.h"
#include "types/CombatPathingGoalPolicyInvestigateLocation.h"
#include "enums/BSCRC32.h"
#include "NiRefObject.h"
#include "enums/BSContainer.h"
#include "types/CombatPath.h"
#include "types/CombatNavmeshSearch.h"
#include "types/CombatBehaviorThread.h"
#include "layout/BSTSmartPointer_CombatPathingRequest.h"
#include "layout/CombatNavmeshSearch.h"
#include "layout/CombatPathingGoalPolicyInvestigateLocation.h"
#include "layout/CombatPathingGoalPolicyLocation.h"
#include "layout/CombatPathingSearchPolicyStandard.h"
#include "layout/NiPointer_CombatCoverSearch.h"

// @f4 0x1411b6760  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchCenter_SaveGame {
void CombatObjectT_Save_CombatObject(void* apA, void* apB);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchCenter_SaveGame(void* apUnused, CombatBehaviorThread* apThread, void* apSaveGameBuffer)
{
	CombatObjectT_Save_CombatObject(apSaveGameBuffer, *reinterpret_cast<void**>(reinterpret_cast<char*>(apThread->Stack.pBuffer) + apThread->uiStackPosition));
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchCenter_SaveGame

// @f4 0x1411b6780  game/ai/combat/CombatBehaviorTreeNode.inl:59
struct Context;
struct BGSSaveFormBuffer;

void CombatBehaviorSearchInvestigateDoor_SaveGame(char* data, BGSSaveFormBuffer* arg);

// Passes the data at the blob's stored offset on.
void CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorSearchInvestigateDoor(Context* context, Blob* blob, BGSSaveFormBuffer* arg)
{
    CombatBehaviorSearchInvestigateDoor_SaveGame(blob->base + blob->offset, arg);
}

// @f4 0x1411b67a0  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorSearchInvestigateFromCover {
// A save buffer for one form.  src: RTTI
class BGSSaveFormBuffer : public BGSSaveGameBuffer {
};

// src: RTTI (class key)

// class key unknown (no RTTI)
class CombatBehaviorIdle {
public:
    // CombatBehaviorIdle::SaveGame  // src: modding community (Buffout 4 PDB)
    void SaveGame(BGSSaveGameBuffer* buffer);

    uint8_t data[0x8];  // src: reasoned (the gap to the next field)
};

// src: RTTI (class key)
class CombatObject;
// class key unknown (no RTTI)

// Saves and loads combat objects by id.  src: modding community (Buffout 4 PDB)
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT;

template <>
class CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {
public:
    // CombatObjectT<CombatObject,CombatObjectSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>::Save  // src: modding community (Buffout 4 PDB)
    static void CombatObjectT_Save_CombatObject(BGSSaveGameBuffer* buffer, CombatObject* object);
};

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
class CombatBehaviorSearchInvestigateFromCover {
public:
    CombatBehaviorIdle combatBehaviorIdle00;
    CombatObject* combatObject08;
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void SaveGame(CombatBehaviorThread* thread, BGSSaveFormBuffer* buffer);
};

// Saves the current CombatBehaviorSearchInvestigateFromCover's state.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchInvestigateFromCover>::SaveGame(CombatBehaviorThread* apThread, BGSSaveFormBuffer* apSaveGameBuffer)
{
    CombatBehaviorSearchInvestigateFromCover* object = apThread->GetObject<CombatBehaviorSearchInvestigateFromCover>();
    object->combatBehaviorIdle00.SaveGame(apSaveGameBuffer);
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::CombatObjectT_Save_CombatObject(apSaveGameBuffer, object->combatObject08);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorSearchInvestigateFromCover

// @f4 0x1411b67e0  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchLocation_SaveGame {
struct Context;
struct BGSSaveFormBuffer;

void CombatBehaviorSearchLocation_SaveGame(char* data, BGSSaveFormBuffer* arg);

// Passes the data at the blob's stored offset on.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchLocation_SaveGame(Context* context, Blob* apThread, BGSSaveFormBuffer* apSaveGameBuffer)
{
    CombatBehaviorSearchLocation_SaveGame(apThread->base + apThread->offset, apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchLocation_SaveGame

// @f4 0x1411b6800  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchTakeCover_SaveGame {
struct SaveContext;
struct BGSSaveFormBuffer;
struct SavedObject;

struct SavedObjectRecord
{
    SavedObject* object;
    SavedObject* parent;
    SavedObject* owner;
    SavedObject* target;
    SavedObject* attachment;
    float angle;
};

struct SaveRecordLocation
{
    uint32_t offset;
};

struct CombatBehaviorThread
{
    uint8_t* Stack_pBuffer;

    const SavedObjectRecord& Record() const
    {
        const SaveRecordLocation& location =
            *reinterpret_cast<const SaveRecordLocation*>(reinterpret_cast<const uint8_t*>(this) + 0x120);
        return *reinterpret_cast<const SavedObjectRecord*>(Stack_pBuffer + location.offset);
    }
};

void CombatObjectT_Save_CombatObject(BGSSaveFormBuffer* stream, SavedObject* object);
void AITimer_SaveGame(const float* angle, BGSSaveFormBuffer* stream);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchTakeCover_SaveGame(SaveContext* context, const CombatBehaviorThread& apThread, BGSSaveFormBuffer* apSaveGameBuffer)
{
    const SavedObjectRecord& record = apThread.Record();
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, record.object);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, record.parent);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, record.owner);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, record.target);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, record.attachment);
    AITimer_SaveGame(&record.angle, apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchTakeCover_SaveGame

// @f4 0x1411b6870  game/ai/combat/CombatBehaviorTreeNode.inl:59
void CombatObjectT_Save_CombatObject(void* apA, void* apB);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchWander_SaveGame(void* apUnused, CombatBehaviorThread* apThis, void* apArg)
{
	CombatObjectT_Save_CombatObject(apArg, *reinterpret_cast<void**>(reinterpret_cast<char*>(apThis->Stack.pBuffer) + apThis->uiStackPosition));
}

// @f4 0x1411b7670  game/ai/combat/CombatBlackboard.inl:623
namespace ns_CombatStaticBlackboard_SaveGame_CombatBehaviorContextSearch {
struct BGSSaveGameBuffer {
    uint8_t field_00[0x14];
    uint32_t iBufferPosition;
};

struct Entry;

struct EntryVtable {
    void* slots_00[6];
    void (*SaveObject)(Entry* entry, BGSSaveGameBuffer* stream, uintptr_t base);
};

struct Entry {
    EntryVtable* vtable;
    uint8_t field_08[8];
    uint32_t offset;
};

struct EntryList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry** begin() { return static_cast<Entry**>(allocator.data); }
};

struct Owner;

EntryList* BSTSingletonImplicit_QInstance_CombatBehaviorContextSearch(Owner* owner);
void* BSFixedString_QString(void* object);
void BGSSaveGameBuffer_SaveString(BGSSaveGameBuffer* stream, void* value, int flag);
uint32_t BGSSaveGameBuffer_StartVariableSizedValue(BGSSaveGameBuffer* stream);
void BGSSaveGameBuffer_SaveVariableSizedValue(BGSSaveGameBuffer* stream, uint32_t count);
void BGSSaveGameBuffer_SaveVariableSizedValue_2(BGSSaveGameBuffer* stream, uint32_t size, uint32_t mark);

// Writes every entry of the owner's list to a stream, bracketed by its element count.
void CombatStaticBlackboard_SaveGame_CombatBehaviorContextSearch(Owner* owner, BGSSaveGameBuffer* apSaveGameBuffer)
{
    EntryList* memberArray = BSTSingletonImplicit_QInstance_CombatBehaviorContextSearch(owner);
    BGSSaveGameBuffer_SaveVariableSizedValue(apSaveGameBuffer, memberArray->base.size);
    for (uint32_t i = 0; i < memberArray->base.size; ++i) {
        Entry* pmember = memberArray->begin()[i];
        BGSSaveGameBuffer_SaveString(apSaveGameBuffer, BSFixedString_QString(&pmember->field_08), 0);
        uint32_t isizePosition = BGSSaveGameBuffer_StartVariableSizedValue(apSaveGameBuffer);
        uint32_t iposition1 = apSaveGameBuffer->iBufferPosition;
        pmember->vtable->SaveObject(pmember, apSaveGameBuffer, pmember->offset + reinterpret_cast<uintptr_t>(owner));
        BGSSaveGameBuffer_SaveVariableSizedValue_2(apSaveGameBuffer, apSaveGameBuffer->iBufferPosition - iposition1, isizePosition);
    }
}
}   // namespace ns_CombatStaticBlackboard_SaveGame_CombatBehaviorContextSearch

// @f4 0x1411b8c20  game/ai/combat/CombatBehaviorSearch.cpp:655
struct CombatPathingGoalPolicyInvestigateLocation_SetData_Ref {
    void* vtable;
    long m_uiRefCount;
};

struct CombatPathingGoalPolicyInvestigateLocation_SetData_Obj {
    uint64_t pSearch;
    CombatPathingGoalPolicyInvestigateLocation_SetData_Ref* spCoverSearch;
    uint64_t GoalLocation_pSearch;
    uint64_t GoalLocation_Goal_pNavMesh;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    float fLOSDistance;
};

extern "C" void CombatPathingGoalPolicyInvestigateLocation_SetData(CombatPathingGoalPolicyInvestigateLocation_SetData_Obj* self, CombatPathingGoalPolicyInvestigateLocation_SetData_Ref* apCoverSearch, float afLOSDistance)
{
    CombatPathingGoalPolicyInvestigateLocation_SetData_Ref* old = self->spCoverSearch;
    if (old != apCoverSearch) {
        if (apCoverSearch != nullptr) {
            _InterlockedIncrement(&apCoverSearch->m_uiRefCount);
        }
        self->spCoverSearch = apCoverSearch;
        if (old != nullptr) {
            reinterpret_cast<NiRefObject*>(old)->DecRefCount();
        }
    }
    self->fLOSDistance = afLOSDistance;
}

// @f4 0x1411b8d40  game/ai/combat/CombatBehaviorSearch.h:77
namespace ns_CombatBehaviorSearchAction_SetSearchPriority {
struct CombatSearchOffsetEntry
{
    void* owner;
    uint32_t offset;
};

struct CombatSearchOffsetTable
{
    char* base;
    uint64_t unk08;
    uint32_t sizeAndFlags;
    uint32_t unk14;
    CombatSearchOffsetEntry* entries;
};

struct CombatSearchContext
{
    char unk000[0x128];
    CombatSearchOffsetTable* table;
    uint64_t index;
};

extern __declspec(thread) CombatSearchContext* CombatBehaviorController_pCurrentThread;
extern float AITimer_fTimer;

class CombatBehaviorSearchAction : public CombatBehaviorContextSearch
{
public:
    void SetSearchPriority(unsigned int auiPriority);
};

// src: PC_PDB_2019 0x1411b8d40
void CombatBehaviorSearchAction::SetSearchPriority(unsigned int auiPriority)
{
    CombatSearchContext* context = CombatBehaviorController_pCurrentThread;
    CombatSearchOffsetTable* table = context->table;
    uint64_t index = context->index;
    CombatSearchOffsetEntry* entries;
    if (table->sizeAndFlags & 0x80000000)
        entries = (CombatSearchOffsetEntry*)&table->entries;
    else
        entries = table->entries;
    char* entry = table->base + entries[(uint32_t)index].offset;
    *(uint32_t*)(entry + 0x2c) = auiPriority;
    float value = AITimer_fTimer;
    *(uint32_t*)(entry + 0x28) = *(uint32_t*)&value;
}
}   // namespace ns_CombatBehaviorSearchAction_SetSearchPriority

// @f4 0x1411b8db0  game/ai/combat/CombatPathBuilder.h:273
struct UnkObject {
    uint64_t pNavMesh;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    float fDistance;
    uint16_t usUserData;
};

void CombatNavmeshSearchNode_SetUserData(UnkObject* self, uint16_t ausUserData) {
    self->usUserData = ausUserData;
}

// @f4 0x1411b8dc0  game/ai/combat/CombatBehaviorSearch.cpp:657
uint64_t CombatCoverSearch_SetRequest(CombatCoverSearch*, CombatPathingRequest*);
uint64_t CombatPathingGoalPolicyLocation_SetupGoal(uint64_t, CombatPathingRequest*);

void CombatPathingGoalPolicyInvestigateLocation_Setup(layout::CombatPathingGoalPolicyInvestigateLocation* self, layout::CombatNavmeshSearch* apSearch)
{
    self->pSearch = reinterpret_cast<CombatNavmeshSearch*>(apSearch);
    CombatPathingRequest* value2 = apSearch->spRequest.pPtr;
    CombatCoverSearch* value3 = self->spCoverSearch.m_pObject;
    CombatCoverSearch_SetRequest(value3, value2);
    layout::CombatNavmeshSearch* value5 = reinterpret_cast<layout::CombatNavmeshSearch*>(self->pSearch);
    self->GoalLocation.pSearch = reinterpret_cast<CombatNavmeshSearch*>(apSearch);
    CombatPathingRequest* value7 = value5->spRequest.pPtr;
    CombatPathingGoalPolicyLocation_SetupGoal(reinterpret_cast<uint64_t>(&self->GoalLocation), value7);
}

void* CombatPathDestinationNone_SetupRequest(void*, void*);

void* CombatPathDestinationNone_SetupRequest(void*, void*);

void* CombatPathDestinationLocation_SetupRequest(void*, void*);

void* CombatPathDestinationNone_SetupRequest(void*, void*);

void* CombatPathDestinationNone_SetupRequest(void*, void*);

// @f4 0x1411b90c0  game/ai/combat/combatpathingrequestgeneric.inl:30
namespace ns_CombatPathingRequestGeneric_SetupSearch_CombatPathingGoalPolicySearchWander {

struct CombatPathingRequestGeneric {
    uint8_t unk000[0x168];
    uint8_t unk168[0x30];
    CombatPathingSearchPolicyStandard SearchData;
};

bool CombatPathingRequest_SetupSearch(CombatPathingRequestGeneric* owner, void* target);
void* CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicySearchWander(void* target);
void CombatPathingGoalPolicySearchWander_operator_assign(void* object, void* data);
CombatPathingSearchPolicyStandard* CombatNavmeshSearch_GetSearchPolicy_CombatPathingSearchPolicyStandard(void* target);

bool CombatPathingRequestGeneric_SetupSearch_CombatPathingGoalPolicySearchWander(CombatPathingRequestGeneric* owner, void* apSearch)
{
    bool bresult = CombatPathingRequest_SetupSearch(owner, apSearch);
    if (bresult)
    {
        void* pgoalPolicy = CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicySearchWander(apSearch);
        if (pgoalPolicy)
            CombatPathingGoalPolicySearchWander_operator_assign(pgoalPolicy, owner->unk168);
        CombatPathingSearchPolicyStandard* psearchPolicy = CombatNavmeshSearch_GetSearchPolicy_CombatPathingSearchPolicyStandard(apSearch);
        if (psearchPolicy)
            *psearchPolicy = owner->SearchData;
    }
    return bresult;
}
}   // namespace ns_CombatPathingRequestGeneric_SetupSearch_CombatPathingGoalPolicySearchWander

void* CombatPathRequest_Start_CombatPathingGoalPolicySearch(void*, void*);

void* CombatPathRequest_Start_CombatPathingGoalPolicyInvestigateLocation(void*, void*);

void* CombatPathRequest_Start_CombatPathingGoalPolicySearchWander(void*, void*);

void* CombatPathRequest_Start_CombatPathingGoalPolicySearch(void*, void*);

void* CombatPathRequest_Start_CombatPathingGoalPolicyInvestigateLocation(void*, void*);

void* CombatPathRequest_Start_CombatPathingGoalPolicySearchWander(void*, void*);

// @f4 0x1411b96b0  game/ai/combat/CombatBehaviorTreeNode.inl:199
namespace ns_CombatBehaviorTreeNodeExecuteFunction_Update_CombatBehaviorContextSearch {
struct CombatCoverLocation;

struct TableEntry
{
    uint64_t unk00;
    uint32_t offset;
    uint32_t unk0c;
};

struct SharedData
{
    uint8_t* base;
    uint64_t unk08;
    uint32_t flags;
    uint32_t unk14;
    uint64_t inlineOrPtr;
};

struct SearchContext
{
    uint64_t unk00[0x25];
    SharedData* shared;
    uint32_t index;
};

extern "C" __declspec(thread) SearchContext* CombatBehaviorController_pCurrentThread;

struct CombatBehaviorThread
{
    uint64_t unk00[0x27];
    const CombatBehaviorTreeNode* pCurrentNode;
};

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

struct CombatBehaviorTreeNodeExecuteFunction
{
    uint64_t unk00[5];
    void (*Func_Value_Function)(void* context, CombatCoverLocation* cover);
};

void CombatBehaviorTreeNodeExecuteFunction_Update(CombatBehaviorTreeNodeExecuteFunction* self, CombatBehaviorThread* apThread)
{
    uint32_t index = CombatBehaviorController_pCurrentThread->index;
    const CombatBehaviorTreeNode* currentNode = apThread->pCurrentNode;
    SharedData* shared = CombatBehaviorController_pCurrentThread->shared;

    TableEntry* table = (shared->flags & 0x80000000)
        ? reinterpret_cast<TableEntry*>(&shared->inlineOrPtr)
        : reinterpret_cast<TableEntry*>(shared->inlineOrPtr);

    uint32_t offset = table[index].offset;
    self->Func_Value_Function(shared->base + offset, nullptr);

    if (currentNode == apThread->pCurrentNode)
        CombatBehaviorThread_Ascend(apThread);
}
}   // namespace ns_CombatBehaviorTreeNodeExecuteFunction_Update_CombatBehaviorContextSearch

// @f4 0x1411b9730  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearch_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorSearch_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearch_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearch_Update(BehaviorThread* apThread)
{
    CombatBehaviorSearch_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearch_Update

// @f4 0x1411b9740  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchCenter_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorSearchCenter_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchCenter_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchCenter_Update(BehaviorThread* apThread)
{
    CombatBehaviorSearchCenter_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchCenter_Update

// @f4 0x1411b9750  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorSearchInvestigateDoor {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorSearchInvestigateDoor_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorSearchInvestigateDoor(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorSearchInvestigateDoor(BehaviorThread* apThread)
{
    CombatBehaviorSearchInvestigateDoor_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorSearchInvestigateDoor

// @f4 0x1411b9760  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorSearchInvestigateFromCover {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorIdle_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorSearchInvestigateFromCover(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorSearchInvestigateFromCover(BehaviorThread* apThread)
{
    CombatBehaviorIdle_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorSearchInvestigateFromCover

// @f4 0x1411b9770  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchLocation_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorSearchLocation_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchLocation_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchLocation_Update(BehaviorThread* apThread)
{
    CombatBehaviorSearchLocation_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchLocation_Update

// @f4 0x1411b9780  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchTakeCover_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorSearchTakeCover_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchTakeCover_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchTakeCover_Update(BehaviorThread* apThread)
{
    CombatBehaviorSearchTakeCover_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchTakeCover_Update

// @f4 0x1411b9790  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchWander_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorSearchWander_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchWander_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchWander_Update(BehaviorThread* apThread)
{
    CombatBehaviorSearchWander_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchWander_Update

// @f4 0x1411b97a0  game/ai/combat/CombatBehaviorTreeNode.inl:167
namespace ns_CombatBehaviorTreeNodeUpdateFunction_Update {
class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };
    static CombatBehaviorThread* Current();
    CombatBehaviorStack Stack;
    BehaviorFrames StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
    const CombatBehaviorTreeNode* pActiveNode;
    char pad140[8];
    int eStatus;
    void Ascend();
    void Descend(unsigned int auiChild);
};
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
inline CombatBehaviorThread* CombatBehaviorThread::Current(){return CombatBehaviorController_pCurrentThread;}
template<class Context, class F> class CombatBehaviorMemberFunc {
public:
    F Function;
};
template<class E, class Op> class CombatBehaviorUnaryExpression {
public:
    E Operand;
};
template<class E> class CombatBehaviorExpression {
public:
    E Expression;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
template<class E> class CombatBehaviorTreeNodeUpdateFunction : public CombatBehaviorTreeNode {
public:
    E Value;
    virtual void Update(CombatBehaviorThread* apThread) const;
};
// src: PC_PDB_2019 0x1411b97a0
template<>
void CombatBehaviorTreeNodeUpdateFunction<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextSearch, bool (CombatBehaviorContextSearch::*)()>, OpNot> > >::Update(CombatBehaviorThread* apThread) const {
    const void* pNode = apThread->pActiveNode;
    if (!(!(CurrentBehaviorContext<CombatBehaviorContextSearch>()->*Value.Expression.Operand.Function)()) && pNode == apThread->pActiveNode)
        apThread->Ascend();
}
}   // namespace ns_CombatBehaviorTreeNodeUpdateFunction_Update

// @f4 0x1411b9830  game/ai/combat/CombatBehaviorTreeNode.inl:271
namespace ns_CombatBehaviorTreeCreateContextNode_UpdateContext_CombatBehaviorContextSearch {
extern __declspec(thread) void* volatile CombatBehaviorController_pCurrentThread;
void CreateContextNode_Search_SyncThreadSlot() { CombatBehaviorController_pCurrentThread = CombatBehaviorController_pCurrentThread; }
}   // namespace ns_CombatBehaviorTreeCreateContextNode_UpdateContext_CombatBehaviorContextSearch

// @f4 0x1411b9aa0  game/ai/combat/CombatBehaviorTreeNode.inl:231
namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorContextSearch {

struct Object {
    uint64_t unk00;  // 00

    bool CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorContextSearch(const CombatBehaviorTreeNode* a_other);
};

bool Object::CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorContextSearch(const CombatBehaviorTreeNode* apNode)
{
    return apNode->uiChildCount == 1;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorContextSearch

// @f4 0x1411b9ab0  game/ai/combat/CombatBehaviorTreeNode.inl:231
namespace ns_CombatBehaviorTreeConditionalNode_Validate_Actor_ActorState {

struct Object {
    uint64_t unk00;  // 00

    bool CombatBehaviorTreeConditionalNode_Validate_Actor_ActorState(const CombatBehaviorTreeNode* a_other);
};

bool Object::CombatBehaviorTreeConditionalNode_Validate_Actor_ActorState(const CombatBehaviorTreeNode* apNode)
{
    return apNode->uiChildCount == 1;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_Validate_Actor_ActorState

// @f4 0x1411b9ac0  game/ai/combat/CombatBehaviorTreeNode.inl:231
namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatGroup {

struct Object
{
    bool CombatBehaviorTreeConditionalNode_Validate_CombatGroup(const CombatBehaviorTreeNode* other) const;
};

// Whether the other object is in state 1.
bool Object::CombatBehaviorTreeConditionalNode_Validate_CombatGroup(const CombatBehaviorTreeNode* apNode) const
{
    return apNode->uiChildCount == 1;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatGroup

// @f4 0x1411b9ad0  game/ai/combat/CombatBehaviorTreeNode.inl:319
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextSearch_Validate {

struct Object {
    uint64_t unk00;  // 00

    bool CombatBehaviorTreeCreateContextNode_CombatBehaviorContextSearch_Validate(const CombatBehaviorTreeNode* a_other);
};

bool Object::CombatBehaviorTreeCreateContextNode_CombatBehaviorContextSearch_Validate(const CombatBehaviorTreeNode* apNode)
{
    return apNode->uiChildCount == 1;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextSearch_Validate

// @f4 0x1411b9ae0  game/ai/combat/CombatBehaviorTreeNode.h:89
class CombatBehaviorSearch;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearch>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearch_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearch>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorAction_Validate(apNode);
}

// @f4 0x1411b9af0  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchCenter_Validate {
class CombatBehaviorSearchCenter;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchCenter>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchCenter_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchCenter>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchCenter_Validate

// @f4 0x1411b9b00  game/ai/combat/CombatBehaviorTreeNode.h:89
class CombatBehaviorSearchInvestigateDoor;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchInvestigateDoor>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorSearchInvestigateDoor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchInvestigateDoor>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorAction_Validate(apNode);
}

// @f4 0x1411b9b10  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorSearchInvestigateFromCover {
class CombatBehaviorSearchInvestigateFromCover;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchInvestigateFromCover>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorSearchInvestigateFromCover(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchInvestigateFromCover>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorSearchInvestigateFromCover

// @f4 0x1411b9b20  game/ai/combat/CombatBehaviorTreeNode.h:89
class CombatBehaviorSearchLocation;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchLocation>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchLocation_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchLocation>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorAction_Validate(apNode);
}

// @f4 0x1411b9b30  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchTakeCover_Validate {
class CombatBehaviorSearchTakeCover;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchTakeCover>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchTakeCover_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchTakeCover>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchTakeCover_Validate

// @f4 0x1411b9b40  game/ai/combat/CombatBehaviorTreeNode.h:89
class CombatBehaviorSearchWander;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchWander>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchWander_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchWander>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorAction_Validate(apNode);
}

// @f4 0x142abf530  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorSearch {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorSearch();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorSearch() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorSearch);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorSearch

// @f4 0x142abf560  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorSearch()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142abf570  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorSearch {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorSearch();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorSearch()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorSearch);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorSearch

// @f4 0x142abf580  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorSearch();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorSearch()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorSearch);
}

// @f4 0x142abf590  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatBehaviorSearch {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatBehaviorSearch();

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatBehaviorSearch()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatBehaviorSearch);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatBehaviorSearch

// @f4 0x142abf5a0  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorSearch();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorSearch()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorSearch);
}

// @f4 0x142abf5b0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_CombatBehaviorSearch {
extern float DEG_1_CombatBehaviorSearch;
extern float DEG_15_CombatBehaviorSearch;

// Derives one global setting from another at startup.
void init_DEG_15_CombatBehaviorSearch()
{
    DEG_15_CombatBehaviorSearch = DEG_1_CombatBehaviorSearch * 15.0f;
}
}   // namespace ns_init_DEG_15_CombatBehaviorSearch

// @f4 0x142abf5d0  bscore/bscoremath.h:56
extern float DEG_1_CombatBehaviorSearch;
extern float DEG_180_CombatBehaviorSearch;

// Derives one global setting from another at startup.
void init_DEG_180_CombatBehaviorSearch()
{
    DEG_180_CombatBehaviorSearch = DEG_1_CombatBehaviorSearch * 180.0f;
}

// @f4 0x142abf5f0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_CombatBehaviorSearch {
extern float DEG_TO_RAD_CombatBehaviorSearch;
extern float DEG_1_CombatBehaviorSearch;

void init_DEG_1_CombatBehaviorSearch()
{
    DEG_1_CombatBehaviorSearch = DEG_TO_RAD_CombatBehaviorSearch;
}
}   // namespace ns_init_DEG_1_CombatBehaviorSearch

// @f4 0x142abf610  bscore/bscoremath.h:58
extern float DEG_1_CombatBehaviorSearch;
extern float DEG_360_CombatBehaviorSearch;

// Derives one global setting from another at startup.
void init_DEG_360_CombatBehaviorSearch()
{
    DEG_360_CombatBehaviorSearch = DEG_1_CombatBehaviorSearch * 360.0f;
}

// @f4 0x142abf630  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_CombatBehaviorSearch[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorSearch()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatBehaviorSearch, 0);
}

// @f4 0x142abf640  game/ai/combat/CombatBehaviorSearch.cpp:143
namespace ns_init_SearchTree {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeSearch {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeSearch SearchTree;
// vtable of CombatBehaviorTreeSearch (src: RTTI)
extern const void* const CombatBehaviorTreeSearch_vftable[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);
// destroys the global tree at exit
extern void atexit_SearchTree();
int atexit_atonexit(void (*func)());

// src: RTTI + STRING "Search": dynamic initializer of the global CombatBehaviorTreeSearch
void InitCombatBehaviorTreeSearch()
{
    CombatBehaviorTree_ctor(&SearchTree, "Search");
    SearchTree.vtable = CombatBehaviorTreeSearch_vftable;
    atexit_atonexit(atexit_SearchTree);
}
}   // namespace ns_init_SearchTree

// @f4 0x142abf680  game/ai/combat/CombatBehaviorSearch.cpp:672
extern "C" int CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyInvestigateLocation();
extern "C" void AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyInvestigateLocation(void *obj, int typeId);
extern "C" void AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyInvestigateLocation(void *obj, int typeId);
extern "C" void AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyInvestigateLocation(void *obj);
extern "C" void atexit_atonexit(void *obj);

extern "C" void *autoRegisterCombatPathingRequestInvestigateLocation;
extern "C" void *autoRegisterCombatPathingRequestInvestigateLocation_at_8;
extern "C" void *autoRegisterCombatPathingRequestInvestigateLocation_at_10;
extern "C" void *autoRegisterCombatPathingRequestInvestigateLocation_at_18;
extern "C" void *autoRegisterCombatPathingRequestInvestigateLocation_at_20;
extern "C" void *autoRegisterCombatPathingRequestInvestigateLocation_at_28;

extern "C" char AutoRegisterCombatPathingRequestGeneric_vftable_75;
extern "C" char AutoRegisterCombatPathingRequestGeneric_vftable_76;
extern "C" char AutoRegisterCombatPathingRequestGeneric_vftable_77;
extern "C" char AutoRegisterCombatPathingRequestGeneric_vftable_78;
extern "C" char AutoRegisterCombatPathingRequestGeneric_vftable_79;
extern "C" char AutoRegisterCombatPathingRequestGeneric_vftable_80;
extern "C" char atexit_autoRegisterCombatPathingRequestInvestigateLocation;

// Original: dynamic initializer for 'autoRegisterCombatPathingRequestInvestigateLocation'. src: reasoned name - static initializer that registers the investigate-location combat pathing request types.
void InitInvestigateLocationPathingRegistrations()
{
    AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyInvestigateLocation(&autoRegisterCombatPathingRequestInvestigateLocation, CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyInvestigateLocation());
    AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyInvestigateLocation(&autoRegisterCombatPathingRequestInvestigateLocation_at_8, CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyInvestigateLocation());
    AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyInvestigateLocation(&autoRegisterCombatPathingRequestInvestigateLocation_at_10);

    autoRegisterCombatPathingRequestInvestigateLocation = &AutoRegisterCombatPathingRequestGeneric_vftable_75;
    autoRegisterCombatPathingRequestInvestigateLocation_at_8 = &AutoRegisterCombatPathingRequestGeneric_vftable_76;
    autoRegisterCombatPathingRequestInvestigateLocation_at_10 = &AutoRegisterCombatPathingRequestGeneric_vftable_77;
    autoRegisterCombatPathingRequestInvestigateLocation_at_18 = &AutoRegisterCombatPathingRequestGeneric_vftable_78;
    autoRegisterCombatPathingRequestInvestigateLocation_at_20 = &AutoRegisterCombatPathingRequestGeneric_vftable_79;
    autoRegisterCombatPathingRequestInvestigateLocation_at_28 = &AutoRegisterCombatPathingRequestGeneric_vftable_80;

    atexit_atonexit(&atexit_autoRegisterCombatPathingRequestInvestigateLocation);
}

// @f4 0x142abf720  game/ai/combat/CombatBehaviorSearch.cpp:247
namespace ns_init_autoRegisterCombatPathingRequestSearch {
struct StaticSlot {
    void* vtable;
};

int CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicySearch();
void AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicySearch(StaticSlot* slot, int value);
void AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicySearch(StaticSlot* slot, int value);
void AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicySearch(StaticSlot* slot);
int atexit_atonexit(void (*callback)());
void atexit_autoRegisterCombatPathingRequestSearch();

extern StaticSlot autoRegisterCombatPathingRequestSearch;
extern StaticSlot autoRegisterCombatPathingRequestSearch_at_8;
extern StaticSlot autoRegisterCombatPathingRequestSearch_at_10;
extern StaticSlot autoRegisterCombatPathingRequestSearch_at_18;
extern StaticSlot autoRegisterCombatPathingRequestSearch_at_20;
extern StaticSlot autoRegisterCombatPathingRequestSearch_at_28;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_66;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_67;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_CombatPathingGoalPolicySearch_CombatPath;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_CombatPathingGoalPolicySearch_CombatCoveredPath;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_68;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_69;

// Static initialiser: sets up six registered slots and their vtables, then registers cleanup.
void init_autoRegisterCombatPathingRequestSearch() {
    AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicySearch(&autoRegisterCombatPathingRequestSearch, CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicySearch());
    AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicySearch(&autoRegisterCombatPathingRequestSearch_at_8, CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicySearch());
    AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicySearch(&autoRegisterCombatPathingRequestSearch_at_10);
    autoRegisterCombatPathingRequestSearch.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_66;
    autoRegisterCombatPathingRequestSearch_at_8.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_67;
    autoRegisterCombatPathingRequestSearch_at_10.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_CombatPathingGoalPolicySearch_CombatPath;
    autoRegisterCombatPathingRequestSearch_at_18.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_CombatPathingGoalPolicySearch_CombatCoveredPath;
    autoRegisterCombatPathingRequestSearch_at_20.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_68;
    autoRegisterCombatPathingRequestSearch_at_28.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_69;
    atexit_atonexit(atexit_autoRegisterCombatPathingRequestSearch);
}
}   // namespace ns_init_autoRegisterCombatPathingRequestSearch

// @f4 0x142abf7c0  game/ai/combat/CombatBehaviorSearch.cpp:517
namespace ns_init_autoRegisterCombatPathingRequestSearchWander {
struct StaticSlot {
    void* vtable;
};

int CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicySearchWander();
void AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicySearchWander(StaticSlot* slot, int value);
void AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicySearchWander(StaticSlot* slot, int value);
void AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicySearchWander(StaticSlot* slot);
int atexit_atonexit(void (*callback)());
void atexit_autoRegisterCombatPathingRequestSearchWander();

extern StaticSlot autoRegisterCombatPathingRequestSearchWander;
extern StaticSlot autoRegisterCombatPathingRequestSearchWander_at_8;
extern StaticSlot autoRegisterCombatPathingRequestSearchWander_at_10;
extern StaticSlot autoRegisterCombatPathingRequestSearchWander_at_18;
extern StaticSlot autoRegisterCombatPathingRequestSearchWander_at_20;
extern StaticSlot autoRegisterCombatPathingRequestSearchWander_at_28;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_70;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_71;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_CombatPathingGoalPolicySearchWander_CombatPath;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_72;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_73;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_74;

// Static initialiser: sets up six registered slots and their vtables, then registers cleanup.
void init_autoRegisterCombatPathingRequestSearchWander() {
    AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicySearchWander(&autoRegisterCombatPathingRequestSearchWander, CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicySearchWander());
    AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicySearchWander(&autoRegisterCombatPathingRequestSearchWander_at_8, CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicySearchWander());
    AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicySearchWander(&autoRegisterCombatPathingRequestSearchWander_at_10);
    autoRegisterCombatPathingRequestSearchWander.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_70;
    autoRegisterCombatPathingRequestSearchWander_at_8.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_71;
    autoRegisterCombatPathingRequestSearchWander_at_10.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_CombatPathingGoalPolicySearchWander_CombatPath;
    autoRegisterCombatPathingRequestSearchWander_at_18.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_72;
    autoRegisterCombatPathingRequestSearchWander_at_20.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_73;
    autoRegisterCombatPathingRequestSearchWander_at_28.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_74;
    atexit_atonexit(atexit_autoRegisterCombatPathingRequestSearchWander);
}
}   // namespace ns_init_autoRegisterCombatPathingRequestSearchWander

// @f4 0x142abf860  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorSearch {
extern float fHk2BSScaleSC_CombatBehaviorSearch;
extern float fBS2HkScaleSC_CombatBehaviorSearch;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_CombatBehaviorSearch()
{
    fBS2HkScaleSC_CombatBehaviorSearch = 1.0f / fHk2BSScaleSC_CombatBehaviorSearch;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorSearch

// @f4 0x142abf880  bspathfinding/MovementDefines.h:247
extern float DEG_15_CombatBehaviorSearch;
extern float fMaxAngleToConsiderForwardC_CombatBehaviorSearch;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorSearch()
{
    fMaxAngleToConsiderForwardC_CombatBehaviorSearch = DEG_15_CombatBehaviorSearch;
}

// @f4 0x142abf8a0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorSearch {
extern float DEG_1_CombatBehaviorSearch;
extern float fSmallAngleS_CombatBehaviorSearch;

void init_Movement_Constants_fSmallAngleS_CombatBehaviorSearch()
{
    fSmallAngleS_CombatBehaviorSearch = DEG_1_CombatBehaviorSearch;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorSearch

// @f4 0x142abf8c0  bspathfinding/MovementDefines.h:208
extern float DEG_1_CombatBehaviorSearch;
extern float fSmallAngleSpeedS_CombatBehaviorSearch;

void init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorSearch()
{
    fSmallAngleSpeedS_CombatBehaviorSearch = DEG_1_CombatBehaviorSearch;
}

// @f4 0x142abf8e0  game/ai/combat/CombatBehaviorSearch.cpp:353
namespace BSCRC32 {
void GenerateCRC(uint32_t& outCrc, uint32_t value, uint32_t seed);
}

extern "C" {
extern uint32_t CombatSearchLockData_GetClassType_local_static_guard;
extern uint32_t CombatSearchLockData_GetClassType_uiclassType;
extern void* registerCombatSearchLockData;
extern const void* AutoRegisterFactory_vftable_CombatSearchLockData;
extern const void* AutoRegisterCreator_vftable_CombatSearchLockData;
void atexit_registerCombatSearchLockData();
int atexit(void (*func)(void));
uint32_t BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t& outCrc, const char* str, int caseMode, uint32_t seed);
BSTFactoryManager& BSTSingletonImplicit_QInstance_BSPathingLockData();
bool BSTScatterTableKernel_SetAt_PathingLockData(BSTScatterTable* table, void* entries, uint32_t hash, const uint32_t& key, void* const& value, NoOpPreviousValueFunctor& functor);
void BSTScatterTableBase_Rehash_BSPathingLockData(BSTScatterTable* table);
}

static inline uint32_t HashUInt32(uint32_t val) {
    uint32_t crc;
    BSCRC32::GenerateCRC(crc, val, 0);
    return crc;
}

static inline void InsertEntry(BSTScatterTable* table, const uint32_t& key, void* const& value) {
    uint32_t hash = HashUInt32(key);
    NoOpPreviousValueFunctor functor;
    while (!BSTScatterTableKernel_SetAt_PathingLockData(table, table->entries, hash, key, value, functor)) {
        BSTScatterTableBase_Rehash_BSPathingLockData(table);
    }
}

// Dynamic initializer for AutoRegisterCreator<CombatSearchLockData>.
// src: PC_PDB_2019 0x142abf8e0
void InitCombatSearchLockDataCreator() {
    {
        uint32_t key;
        if ((CombatSearchLockData_GetClassType_local_static_guard & 1) == 0) {
            CombatSearchLockData_GetClassType_local_static_guard |= 1;
            uint32_t crc = 0;
            BSCRC32_GenerateCRC_char_ForceCaseMode(crc, "CombatSearchLockData", BSCRC32::FORCE_CASE_NONE, 0);
            CombatSearchLockData_GetClassType_uiclassType = crc;
            key = crc;
        } else {
            key = CombatSearchLockData_GetClassType_uiclassType;
        }
        registerCombatSearchLockData = const_cast<void*>(static_cast<const void*>(&AutoRegisterFactory_vftable_CombatSearchLockData));
        void* creator = &registerCombatSearchLockData;
        BSTFactoryManager& mgr = BSTSingletonImplicit_QInstance_BSPathingLockData();
        InsertEntry(&mgr.table, key, creator);
        registerCombatSearchLockData = const_cast<void*>(static_cast<const void*>(&AutoRegisterCreator_vftable_CombatSearchLockData));
    }
    atexit(atexit_registerCombatSearchLockData);
}

// @f4 0x142abf9f0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorSearch {
extern float fBS2HkScaleSC_CombatBehaviorSearch;
extern float vBS2HkScaleSC_CombatBehaviorSearch;
extern float vBS2HkScaleSC_m128_f32_1_CombatBehaviorSearch;
extern float vBS2HkScaleSC_m128_f32_2_CombatBehaviorSearch;

void init_bhkConvert_vBS2HkScaleSC_CombatBehaviorSearch()
{
	vBS2HkScaleSC_CombatBehaviorSearch = fBS2HkScaleSC_CombatBehaviorSearch;
	vBS2HkScaleSC_m128_f32_1_CombatBehaviorSearch = fBS2HkScaleSC_CombatBehaviorSearch;
	vBS2HkScaleSC_m128_f32_2_CombatBehaviorSearch = fBS2HkScaleSC_CombatBehaviorSearch;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorSearch

// @f4 0x142abfa20  bshavok/bhkconvert.h:55
extern float fHk2BSScaleSC_CombatBehaviorSearch;
extern float vHk2BSScaleSC_CombatBehaviorSearch;
extern float vHk2BSScaleSC_m128_f32_1_CombatBehaviorSearch;
extern float vHk2BSScaleSC_m128_f32_2_CombatBehaviorSearch;

void init_bhkConvert_vHk2BSScaleSC_CombatBehaviorSearch()
{
	vHk2BSScaleSC_CombatBehaviorSearch = fHk2BSScaleSC_CombatBehaviorSearch;
	vHk2BSScaleSC_m128_f32_1_CombatBehaviorSearch = fHk2BSScaleSC_CombatBehaviorSearch;
	vHk2BSScaleSC_m128_f32_2_CombatBehaviorSearch = fHk2BSScaleSC_CombatBehaviorSearch;
}

// @f4 0x142bed140
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorSearch {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorSearch()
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorSearch

// @f4 0x142bed1a0
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::Entr...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorSearch()
{
}

// @f4 0x142bed1b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorSearch {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BS...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorSearch()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorSearch

// @f4 0x142bed1c0
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSync...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatBehaviorSearch()
{
}

// @f4 0x142bed1d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorSearch {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSMo...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorSearch()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorSearch

// @f4 0x142bed1e0
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'SearchTree'

extern char SearchTree;
void CombatBehaviorTree_dtor(void *object);

void atexit_SearchTree() { CombatBehaviorTree_dtor(&SearchTree); }

// @f4 0x142bed1f0
namespace ns_atexit_autoRegisterCombatPathingRequestInvestigateLocation {

// Creates objects of one kind for a factory.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// Objects that register combat path and creator types while the program starts.
struct CreatorRegistrations
{
    IBSTCreator<BSPathingRequest> creator0;
    IPathBuilderFactoryBase creator1;
    IBSTCreator<CombatObjectBase> creator2;
    IBSTCreator<CombatObjectBase> creator3;
    IBSTCreator<CombatObjectBase> creator4;
    IBSTCreator<CombatObjectBase> creator5;
};
extern CreatorRegistrations autoRegisterCombatPathingRequestInvestigateLocation;

// Exit-time destructor of the registrations: the last one is destroyed first.
void atexit_autoRegisterCombatPathingRequestInvestigateLocation()
{
    autoRegisterCombatPathingRequestInvestigateLocation.~CreatorRegistrations();
}
}   // namespace ns_atexit_autoRegisterCombatPathingRequestInvestigateLocation

// @f4 0x142bed230
namespace ns_atexit_autoRegisterCombatPathingRequestSearch {

// Creates objects of one kind for a factory.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// Objects that register combat path and creator types while the program starts.
struct CreatorRegistrations
{
    IBSTCreator<BSPathingRequest> creator0;
    IPathBuilderFactoryBase creator1;
    IBSTCreator<CombatObjectBase> creator2;
    IBSTCreator<CombatObjectBase> creator3;
    IBSTCreator<CombatObjectBase> creator4;
    IBSTCreator<CombatObjectBase> creator5;
};
extern CreatorRegistrations autoRegisterCombatPathingRequestSearch;

// Exit-time destructor of the registrations: the last one is destroyed first.
void atexit_autoRegisterCombatPathingRequestSearch()
{
    autoRegisterCombatPathingRequestSearch.~CreatorRegistrations();
}
}   // namespace ns_atexit_autoRegisterCombatPathingRequestSearch

// @f4 0x142bed270
namespace ns_atexit_autoRegisterCombatPathingRequestSearchWander {

// Creates objects of one kind for a factory.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// Objects that register combat path and creator types while the program starts.
struct CreatorRegistrations
{
    IBSTCreator<BSPathingRequest> creator0;
    IPathBuilderFactoryBase creator1;
    IBSTCreator<CombatObjectBase> creator2;
    IBSTCreator<CombatObjectBase> creator3;
    IBSTCreator<CombatObjectBase> creator4;
    IBSTCreator<CombatObjectBase> creator5;
};
extern CreatorRegistrations autoRegisterCombatPathingRequestSearchWander;

// Exit-time destructor of the registrations: the last one is destroyed first.
void atexit_autoRegisterCombatPathingRequestSearchWander()
{
    autoRegisterCombatPathingRequestSearchWander.~CreatorRegistrations();
}
}   // namespace ns_atexit_autoRegisterCombatPathingRequestSearchWander

// @f4 0x142bed2b0
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray BSTSingletonImplicit_instance_CombatBehaviorContextSearch;
void BSTArray_DestructItems_CombatStaticBlackboardMemberBase(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_BSTSingletonImplicit_instance_CombatBehaviorContextSearch()
{
    if (BSTSingletonImplicit_instance_CombatBehaviorContextSearch.heap.data) {
        BSTArray_DestructItems_CombatStaticBlackboardMemberBase(&BSTSingletonImplicit_instance_CombatBehaviorContextSearch, 0, BSTSingletonImplicit_instance_CombatBehaviorContextSearch.base.size);
        BSTSingletonImplicit_instance_CombatBehaviorContextSearch.heap.Deallocate();
        BSTSingletonImplicit_instance_CombatBehaviorContextSearch.base.size = 0;
    }
    BSTArrayBase_dtor(&BSTSingletonImplicit_instance_CombatBehaviorContextSearch.base);
    BSTArrayHeapAllocator_dtor(&BSTSingletonImplicit_instance_CombatBehaviorContextSearch.heap);
}

// @f4 0x142bed310
namespace ns_atexit_registerCombatSearchLockData {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'registerCombatSearchLockData'

extern char IBSTCreator_BSPathingLockData_vftable;
extern void* registerCombatSearchLockData;

void atexit_registerCombatSearchLockData()
{
    registerCombatSearchLockData = &IBSTCreator_BSPathingLockData_vftable;
}
}   // namespace ns_atexit_registerCombatSearchLockData

// @f4 0x142bed320
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Co...'

extern char CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextSearch;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextSearch() { BSFixedString_dtor(&CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextSearch); }

// @f4 0x142bed330
namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_Actor_ActorState {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<Actor,bool (__cdecl ActorState::*...'

extern char CombatBehaviorTreeConditionalNode_type_Actor_ActorState;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeConditionalNode_type_Actor_ActorState() { BSFixedString_dtor(&CombatBehaviorTreeConditionalNode_type_Actor_ActorState); }
}   // namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_Actor_ActorState

// @f4 0x142bed340
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc1<Co...'

extern char CombatBehaviorTreeConditionalNode_type_CombatGroup;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeConditionalNode_type_CombatGroup() { BSFixedString_dtor(&CombatBehaviorTreeConditionalNode_type_CombatGroup); }

// @f4 0x142bed350
namespace ns_atexit_CombatBehaviorTreeNodeExecuteFunction_type_CombatBehaviorContextSearch {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'CombatBehaviorTreeNodeExecuteFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc1<CombatBehaviorContextSearch,...'

extern char CombatBehaviorTreeNodeExecuteFunction_type_CombatBehaviorContextSearch;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeExecuteFunction_type_CombatBehaviorContextSearch() { BSFixedString_dtor(&CombatBehaviorTreeNodeExecuteFunction_type_CombatBehaviorContextSearch); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeExecuteFunction_type_CombatBehaviorContextSearch

// @f4 0x142bed360
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearch>::GetClassType::type'

extern char CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearch_GetClassType_type;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearch() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearch_GetClassType_type); }

// @f4 0x142bed370
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchCenter {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchCenter>::GetClassType::type'

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchCenter;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchCenter() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchCenter); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchCenter

// @f4 0x142bed380
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchInvestigateDoor>::GetClassType::type'

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchInvestigateDoor;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchInvestigateDoor() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchInvestigateDoor); }

// @f4 0x142bed390
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchInvestigateFromCover {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchInvestigateFromCover>::GetClassType::type'

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchInvestigateFromCover;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchInvestigateFromCover() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchInvestigateFromCover); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchInvestigateFromCover

// @f4 0x142bed3a0
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchLocation>::GetClassType::type'

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchLocation;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchLocation() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchLocation); }

// @f4 0x142bed3b0
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchTakeCover {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchTakeCover>::GetClassType::type'

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchTakeCover;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchTakeCover() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchTakeCover); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchTakeCover

// @f4 0x142bed3c0
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchWander>::GetClassType::type'

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchWander;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchWander() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchWander); }

// @f4 0x142bed3d0
namespace ns_atexit_CombatBehaviorTreeNodeUpdateFunction_type {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'CombatBehaviorTreeNodeUpdateFunction<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<...'

extern char CombatBehaviorTreeNodeUpdateFunction_type;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeUpdateFunction_type() { BSFixedString_dtor(&CombatBehaviorTreeNodeUpdateFunction_type); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeUpdateFunction_type
