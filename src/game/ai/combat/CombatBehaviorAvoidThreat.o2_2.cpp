// Functions of game/ai/combat/CombatBehaviorAvoidThreat in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <windows.h>
#include <intrin.h>
#include <emmintrin.h>
#include <stdint.h>
#include <new>
#include <float.h>
#include "NiPoint3.h"
#include "MemoryManager.h"

// @f4 0x1410dfef0
namespace ns_lambda_3763db3e_ctor_CombatBehaviorAvoidThreat {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor_CombatBehaviorAvoidThreat(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_lambda_3763db3e_ctor_CombatBehaviorAvoidThreat

// @f4 0x1410dff10
namespace ns_lambda_3763db3e_operator_call_CombatBehaviorAvoidThreat {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_operator_call_CombatBehaviorAvoidThreat(void **item);
};

bool HolderStub::lambda_3763db3e_operator_call_CombatBehaviorAvoidThreat(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace ns_lambda_3763db3e_operator_call_CombatBehaviorAvoidThreat

// @f4 0x1410dff50
namespace ns_lambda_3917b636_ctor_CombatBehaviorAvoidThreat {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor_CombatBehaviorAvoidThreat(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_lambda_3917b636_ctor_CombatBehaviorAvoidThreat

// @f4 0x1410dff60
namespace ns_lambda_3917b636_operator_call_CombatBehaviorAvoidThreat {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_operator_call_CombatBehaviorAvoidThreat(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_3917b636_operator_call_CombatBehaviorAvoidThreat

// @f4 0x1410dffb0
namespace ns_lambda_4b841932_operator_call_CombatBehaviorAvoidThreat {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_CombatBehaviorAvoidThreat(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_4b841932_operator_call_CombatBehaviorAvoidThreat

// @f4 0x1410ef020
namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatBehaviorAvoidThreat {
// AStarNode holds navigation data for one A* search node.
struct AStarNodeData
{
    uint64_t reserved[4];
};

struct AStarNode
{
    uint64_t reserved[1];
    AStarNodeData nodeData; // +0x08
};

// Goal policy subobject used to classify a candidate goal node.
struct CombatPathingGoalPolicyAvoidThreat
{
    bool CombatPathingGoalPolicyAvoidThreat_IsGoal(const AStarNodeData* data);
};

struct CombatNavmeshSearchT
{
    uint64_t reserved[0x1c0 / 8];
    const AStarNode* pAlternateGoalNode; // +0x1c0
    uint64_t reserved2[8 / 8];           // +0x1c8
    CombatPathingGoalPolicyAvoidThreat goalPolicy; // +0x1d0
};

void CombatNavmeshSearch_AddWaypoint(CombatNavmeshSearchT* search, const AStarNode* node);
void AStarSearch_BuildPathStart_CombatBehaviorChargingMovement(CombatNavmeshSearchT* search);

// CombatNavmeshSearchT<...>::IsGoalNode  // src: PDB 1.10.155
bool CombatNavmeshSearchT_IsGoalNode_CombatBehaviorAvoidThreat(CombatNavmeshSearchT* search, const AStarNode* apNode)
{
    int isGoal = search->goalPolicy.CombatPathingGoalPolicyAvoidThreat_IsGoal(&apNode->nodeData);
    if (isGoal == 5)
    {
        CombatNavmeshSearch_AddWaypoint(search, apNode);
        AStarSearch_BuildPathStart_CombatBehaviorChargingMovement(search);
    }
    else if (isGoal == 2)
    {
        search->pAlternateGoalNode = apNode;
    }
    return isGoal == 1;
}
}   // namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatBehaviorAvoidThreat

// @f4 0x1410ef090
namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatBehaviorAvoidThreat_2 {
struct SearchPayload
{
    uint8_t unk00[8];
};

struct SearchNode
{
    uint64_t unk00;
    SearchPayload unk08;
};

struct SearchState
{
    uint8_t unk00[8];
};

struct NavSearch
{
    uint8_t pad[0x1c0];
    SearchNode* unk1C0;
    uint8_t pad2[8];
    SearchState unk1D0;
};

uint8_t CombatPathingGoalPolicyAvoidThreat_IsGoal(SearchState* state, SearchPayload* payload);
void CombatNavmeshSearch_AddWaypoint(NavSearch* self, SearchNode* node);
void AStarSearch_BuildPathStart_CombatBehaviorChargingMovement(NavSearch* self);

bool CombatNavmeshSearchT_IsGoalNode_CombatBehaviorAvoidThreat_2(NavSearch* self, SearchNode* node)
{
    uint32_t result = CombatPathingGoalPolicyAvoidThreat_IsGoal(&self->unk1D0, &node->unk08);
    if (result == 5) {
        CombatNavmeshSearch_AddWaypoint(self, node);
        AStarSearch_BuildPathStart_CombatBehaviorChargingMovement(self);
    } else if (result == 2) {
        self->unk1C0 = node;
    }
    return result == 1;
}
}   // namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatBehaviorAvoidThreat_2

// @f4 0x1410ef120
namespace ns_CombatBehaviorImmediateFallbackSelector_NextChildSelector_LoadGame {
struct Object;

struct Member4_Object
{
	char data[0x4];
};

struct Member8_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x4];
	Member4_Object k4;
	Member8_Object k8;
};

void BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);
void AITimer_LoadGame(void*, unsigned __int64);

void CombatBehaviorImmediateFallbackSelector_NextChildSelector_LoadGame(Object* apThis, unsigned __int64 auiArg1)
{
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k4, 4, 4);
	AITimer_LoadGame(&apThis->k8, auiArg1);
}
}   // namespace ns_CombatBehaviorImmediateFallbackSelector_NextChildSelector_LoadGame

// @f4 0x1410ef270
namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorAvoidThreat {
struct Arg1;
struct Blob1;
struct Blob2;

struct Arg1
{
	unsigned __int64 u0;
	char pad08[0x4];
	unsigned int uc;
	char pad10[0x110];
	unsigned int u120;
};

struct Blob1
{
	char pad00[0x4];
	unsigned int u4;
	float f8;
	unsigned int uc;
};

struct Member4_Blob2
{
	char data[0x4];
};

struct Member8_Blob2
{
	char data[0x8];
};

struct Blob2
{
	char pad00[0x4];
	Member4_Blob2 k4;
	Member8_Blob2 k8;
};

extern float AITimer_fTimer;
void CombatBehaviorStack_CheckBuffer(Arg1*, unsigned int);
void BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);
void AITimer_LoadGame(void*, unsigned __int64);

void CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorAvoidThreat(void*, Arg1* apArg1, unsigned __int64 auiArg2)
{
	unsigned int v0 = apArg1->uc + 0x10;
	CombatBehaviorStack_CheckBuffer(apArg1, v0);
	unsigned int v1 = apArg1->uc;
	apArg1->uc = v0;
	Blob1* v2 = (Blob1*)((char*)apArg1->u0 + (unsigned __int64)v1);
	if (v2)
	{
	v2->u4 = 0xffffffff;
	float v3 = AITimer_fTimer;
	v2->uc = 0;
	v2->f8 = v3;
	}
	Blob2* v4 = (Blob2*)((char*)apArg1->u0 + (unsigned __int64)apArg1->u120);
	BGSLoadGameBuffer_LoadDataEndian(auiArg2, &v4->k4, 4, 4);
	AITimer_LoadGame(&v4->k8, auiArg2);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorAvoidThreat

// @f4 0x1410ef300
namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorAvoidThreat_2 {
struct SaveStream;
struct ContextNode;

struct Record
{
    uint8_t header;
    uint8_t context[3];
    uint32_t value;
};

struct RecordBuffer
{
    uint8_t* data;
    uint32_t capacity;
    uint32_t used;
    uint8_t writerState[0x110];
    uint32_t recordOffset;

    void CombatBehaviorStack_CheckBuffer(uint32_t required);
};

void CombatBehaviorEventSink_ctor_CombatBehaviorAvoidThreat(uint8_t* context);
void CombatFlagsT_int_LoadGame(void* destination, SaveStream* stream);

void CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorAvoidThreat_2(ContextNode*, RecordBuffer* buffer, SaveStream* stream)
{
    const uint32_t newSize = buffer->used + sizeof(Record);
    buffer->CombatBehaviorStack_CheckBuffer(newSize);
    const uint32_t offset = buffer->used;
    buffer->used = newSize;
    Record* appended = reinterpret_cast<Record*>(buffer->data + offset);
    if (appended)
    {
        CombatBehaviorEventSink_ctor_CombatBehaviorAvoidThreat(appended->context);
        appended->value = 3;
    }

    Record* current = reinterpret_cast<Record*>(buffer->data + buffer->recordOffset);
    CombatFlagsT_int_LoadGame(&current->value, stream);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorAvoidThreat_2

// @f4 0x1410ef370
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAvoidThreat_LoadGame {
// Pair of values starting unset (lowest value).
struct UnsetTimer {
    float start;
    float end;
    UnsetTimer() : start(-FLT_MAX), end(-FLT_MAX) {}
};

// Pointer starting empty.
struct EmptyPointer {
    void* object;
    EmptyPointer() : object(0) {}
};

// Counter starting at zero.
struct ZeroCount {
    uint32_t value;
    ZeroCount() : value(0) {}
};

class CombatBehaviorAvoidThreat {  // src: RTTI
public:
    CombatBehaviorAvoidThreat() : unk08(0) {
        unk10 = 0;
    }

    EmptyPointer unk00;
    void* unk08;
    void* unk10;
    UnsetTimer unk18;
    UnsetTimer unk20;
    ZeroCount unk28;
};

// Behavior-tree context: a byte stack (data, capacity, size) and the current frame offset at +0x120.
struct CombatBehaviorContext {
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;

    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);
    uint32_t& FrameOffset() { return *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(this) + 0x120); }
};

void CombatBehaviorAvoidThreat_LoadGame(void* frame, void* argument);

template <class T>
class CombatBehaviorTreeNodeObjectBase {  // src: RTTI
public:
    void LoadGame(CombatBehaviorContext& context, void* argument);
};

// Pushes a new behavior object onto the context's stack, then continues with the current frame.
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorAvoidThreat>::LoadGame(CombatBehaviorContext& context,
                                                                                  void* argument) {
    uint32_t newSize = context.size + sizeof(CombatBehaviorAvoidThreat);
    context.CombatBehaviorStack_CheckBuffer(newSize);
    uint32_t offset = context.size;
    context.size = newSize;
    new (context.data + offset) CombatBehaviorAvoidThreat();
    CombatBehaviorAvoidThreat_LoadGame(context.data + context.FrameOffset(), argument);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAvoidThreat_LoadGame

// @f4 0x1410ef3f0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAvoidThreatCover_LoadGame {
struct Arg1;
struct Blob1;
struct Blob2;

struct Arg1
{
	unsigned __int64 u0;
	char pad08[0x4];
	unsigned int uc;
	char pad10[0x110];
	unsigned int u120;
};

struct Blob1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
	unsigned int u14;
};

struct Member10_Blob2
{
	char data[0x8];
};

struct Blob2
{
	char pad00[0x10];
	Member10_Blob2 k10;
};

void CombatBehaviorStack_CheckBuffer(Arg1*, unsigned int);
void CombatBehaviorAvoidThreatBase_LoadGame(Blob2*, unsigned __int64);
void AITimer_LoadGame(void*, unsigned __int64);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorAvoidThreatCover_LoadGame(void*, Arg1* apArg1, unsigned __int64 auiArg2)
{
	unsigned int v0 = apArg1->uc + 0x18;
	CombatBehaviorStack_CheckBuffer(apArg1, v0);
	unsigned int v1 = apArg1->uc;
	apArg1->uc = v0;
	Blob1* v2 = (Blob1*)((char*)apArg1->u0 + (unsigned __int64)v1);
	if (v2)
	{
	v2->u10 = 0xff7fffff;
	v2->u14 = 0xff7fffff;
	v2->u0 = 0;
	v2->u8 = 0;
	}
	Blob2* v3 = (Blob2*)((char*)apArg1->u0 + (unsigned __int64)apArg1->u120);
	CombatBehaviorAvoidThreatBase_LoadGame(v3, auiArg2);
	AITimer_LoadGame(&v3->k10, auiArg2);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAvoidThreatCover_LoadGame

// @f4 0x1410ef540
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEvadeThreat_LoadGame {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    // Makes room for bytes (rounded up to 4) on top of the stack; returns where they start.  src: reasoned
    void* Allocate(uint32_t bytes)
    {
        uint32_t newSize = size + ((bytes + 3) & ~3u);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = size;
        size = newSize;
        return buffer + offset;
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// A buffer a saved game is read from.  src: RTTI
class BGSLoadFormBuffer;

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::SetFailed(bool)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_SetFailed(bool failed);
    // CombatBehaviorThread::Ascend(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Ascend_void();

    // The running node's object.  src: reasoned
    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }

    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    uint32_t objectOffset;  // src: reasoned (where the running node's object starts)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// A behavior that evades a threat.  src: RTTI (name); layout src: reasoned (0x18 bytes, cleared)
class CombatBehaviorEvadeThreat {
public:
    CombatBehaviorEvadeThreat() : first(0), second(0), third(0) {}

    // CombatBehaviorEvadeThreat::Enter(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorEvadeThreat_Enter();
    void Enter() { CombatBehaviorEvadeThreat_Enter(); }
    // CombatBehaviorAvoidThreatBase::LoadGame(BGSLoadFormBuffer*)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorAvoidThreatBase_LoadGame(BGSLoadFormBuffer* buffer);
    void LoadGame(BGSLoadFormBuffer* buffer) { CombatBehaviorAvoidThreatBase_LoadGame(buffer); }

    void* first;  // src: reasoned (three values, cleared)
    void* second;
    void* third;
};

// The part of a behavior tree node that keeps its behavior object on the thread's stack.  src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObjectBase {
public:
    void LoadGame(CombatBehaviorThread* thread, BGSLoadFormBuffer* buffer);
};

// Loads the node: makes its behavior object on top of the thread's stack and lets it read its saved state.
// src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorEvadeThreat>::LoadGame(CombatBehaviorThread* thread, BGSLoadFormBuffer* buffer)
{
    new (thread->stack.Allocate(sizeof(CombatBehaviorEvadeThreat))) CombatBehaviorEvadeThreat;
    thread->GetObject<CombatBehaviorEvadeThreat>()->LoadGame(buffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEvadeThreat_LoadGame

// @f4 0x1410ef5a0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorResetResource_LoadGame {
struct RecordSource;
struct Record
{
    uint64_t address;
};

struct RecordBuffer
{
    uint8_t* data;
    uint32_t capacity;
    uint32_t used;
    uint8_t writerState[0x110];
    uint32_t recordOffset;

    void CombatBehaviorStack_CheckBuffer(uint32_t required);
};

void CombatBehaviorResetResource_LoadGame(Record* record, const RecordSource* source);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorResetResource_LoadGame(void*, RecordBuffer* buffer, const RecordSource* source)
{
    uint32_t newSize = buffer->used + sizeof(Record);
    buffer->CombatBehaviorStack_CheckBuffer(newSize);
    uint32_t offset = buffer->used;
    buffer->used = newSize;
    Record* appended = reinterpret_cast<Record*>(buffer->data + offset);
    if (appended)
        appended->address = 0;
    return CombatBehaviorResetResource_LoadGame(reinterpret_cast<Record*>(buffer->data + buffer->recordOffset), source);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorResetResource_LoadGame

// @f4 0x1410ef6b0
namespace ns_CombatPathRequestGeneric_LoadGame_CombatBehaviorAvoidThreat {
struct Object;

struct Member10_Object
{
	char data[0x4];
};

struct Member14_Object
{
	char data[0x4];
};

struct Member18_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
	Member14_Object k14;
	Member18_Object k18;
};

void CombatPathRequest_LoadGame_CombatBehaviorAvoidThreat();
void BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);
void CombatPathingSearchPolicyStandard_LoadGame(void*, unsigned __int64);

void CombatPathRequestGeneric_LoadGame_CombatBehaviorAvoidThreat(Object* apThis, unsigned __int64 auiArg1)
{
	CombatPathRequest_LoadGame_CombatBehaviorAvoidThreat();
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k10, 4, 4);
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k14, 4, 4);
	CombatPathingSearchPolicyStandard_LoadGame(&apThis->k18, auiArg1);
}
}   // namespace ns_CombatPathRequestGeneric_LoadGame_CombatBehaviorAvoidThreat

// @f4 0x1410ef710
namespace ns_CombatPathT_LoadGame_CombatBehaviorAvoidThreat {
// src: symbol map (BGSLoadGameBuffer)
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

class Actor;

class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();

    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& handle);
};

void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);     // UpdateInitState: creates the singleton
extern MemoryManager MemoryManager_Instance_cbuffer;                               // the memory manager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// src: RTTI (BSPathingRequest)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy() { delete this; }

    volatile long m_refCount;   // 08
};

// src: PC_PDB_2019 (BSPathingSolution)
class BSPathingSolution
{
public:
    void BSPathingSolution_dtor();                                         // destructor

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy()
    {
        BSPathingSolution_dtor();
        GetMemoryManager().Deallocate(this, false);
    }

    volatile long m_refCount;   // 00
};

// src: symbol map (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pointer(0) {}
    explicit BSTSmartPointer(T* pointer) : m_pointer(pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    // src: reasoned name (drops the reference without the destructor)
    void Release()
    {
        T* pointer = m_pointer;
        if (pointer && _InterlockedDecrement(&pointer->m_refCount) == 0)
            pointer->Destroy();
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamRead)
class BSPathingStreamRead
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    // src: reasoned name (slot 13, reads a pathing request smart pointer)
    virtual void ReadRequest(BSTSmartPointer<BSPathingRequest>& request);
    // src: reasoned name (slot 14, reads a pathing solution smart pointer)
    virtual void ReadSolution(BSTSmartPointer<BSPathingSolution>& solution);
};

// src: symbol map (PathingStreamLoadGame); constructor and destructor are out of line
struct PathingStreamLoadGame
{
    void PathingStreamLoadGame_ctor(BGSLoadGameBuffer* buffer);                // constructor
    void PathingStreamLoadGame_dtor();                                         // destructor

    BSPathingStreamRead& Stream() { return *reinterpret_cast<BSPathingStreamRead*>(this); }

    void* m_vtable;                 // 00
    BGSLoadGameBuffer* m_buffer;    // 08
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath
{
public:
    virtual ~CombatPath();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    // src: reasoned name (slot 18, the pathing request of the path)
    virtual BSPathingRequest* GetPathingRequest() const;

    // src: reasoned name (the request state of the path)
    int32_t GetState() const { return eState; }

    uint8_t pad08[0x14 - 0x08];
    int32_t eState;                 // 14
    uint8_t pad18[0x40 - 0x18];
};

// src: PC_PDB_2019 (CombatPathManager)
class CombatPathManager
{
public:
    bool SetPath(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request, const BSTSmartPointer<BSPathingSolution>& solution);
    bool QueueRequest(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request);
};

extern CombatPathManager* BSTSingletonSDMBase_pinstanceS_112;    // the combat path manager


class BSPathingLOSGridMap;
class BSPathingLOSMap;

// src: PC_PDB_2019 (CombatCoveredPath)
class CombatCoveredPath : public CombatPath
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    // src: reasoned name (the request state of the covered path)
    int32_t GetState() const { return m_coveredState; }

    int32_t m_coveredState;         // 40
    uint8_t pad44[0x78 - 0x44];
};

// src: PC_PDB_2019 (CombatSharedPathT<T>)
template <class T>
class CombatSharedPathT : public T
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    // src: reasoned name (the request state of the shared path)
    int32_t GetState() const { return m_sharedState; }

    uint8_t padShared[0x40];
    int32_t m_sharedState;          // +40
    uint8_t padShared44[0x58 - 0x44];
};

// src: PC_PDB_2019 (CombatPathingGoalPolicy)
class CombatPathingGoalPolicy
{
public:
    void* pSearch;                  // 00 (reasoned name: the search the policy belongs to)
};

// src: PC_PDB_2019 (CombatPathingGoalPolicyAvoidThreat)
class CombatPathingGoalPolicyAvoidThreat : public CombatPathingGoalPolicy
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        apLoadGameBuffer->LoadDataEndian(&fCurrentThreatScore, sizeof(fCurrentThreatScore), sizeof(fCurrentThreatScore));
        apLoadGameBuffer->LoadDataEndian(&fActorHealth, sizeof(fActorHealth), sizeof(fActorHealth));
    }

    float fCurrentThreatScore;      // 08
    float fActorHealth;             // 0c
};

// src: symbol map (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad00[0x18];
};

// src: PC_PDB_2019 (CombatPathDestinationNone)
class CombatPathDestinationNone
{
public:
    void LoadGame(BGSLoadGameBuffer*) {}
};
// src: symbol map (CombatPathingRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathingRequestGeneric
{
};

// src: symbol map (CombatPathRequest<T>)
template <class T>
class CombatPathRequest
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    void* m_request;                // 00
};

// src: PC_PDB_2019 (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >::LoadGame(apLoadGameBuffer);
        GoalPolicy.LoadGame(apLoadGameBuffer);
        SearchPolicy.LoadGame(apLoadGameBuffer);
    }

    Goal GoalPolicy;                // 08
    Search SearchPolicy;            // 20
};


// src: PC_PDB_2019 (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 0x1410ef710
template <class Path, class Request, class Destination>
void CombatPathT<Path, Request, Destination>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    Path::LoadGame(apLoadGameBuffer);
    Request::LoadGame(apLoadGameBuffer);
    Destination::LoadGame(apLoadGameBuffer);
    if (this->GetState() == 8) {
        PathingStreamLoadGame stream;
        stream.PathingStreamLoadGame_ctor(apLoadGameBuffer);
        BSTSmartPointer<BSPathingSolution> sppath;
        stream.Stream().ReadSolution(sppath);
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        BSTSingletonSDMBase_pinstanceS_112->SetPath(this, request, sppath);
        request.Release();
        sppath.Release();
        stream.PathingStreamLoadGame_dtor();
    } else if (this->GetState() == 7) {
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        BSTSingletonSDMBase_pinstanceS_112->QueueRequest(this, request);
        request.Release();
    }
}

template class CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>;
}   // namespace ns_CombatPathT_LoadGame_CombatBehaviorAvoidThreat

// @f4 0x1410ef8b0
namespace ns_CombatPathT_LoadGame_CombatBehaviorAvoidThreat_2 {
// src: symbol map (BGSLoadGameBuffer)
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

class Actor;

class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();

    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& handle);
};

void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);     // UpdateInitState: creates the singleton
extern MemoryManager MemoryManager_Instance_cbuffer;                               // the memory manager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// src: RTTI (BSPathingRequest)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy() { delete this; }

    volatile long m_refCount;   // 08
};

// src: PC_PDB_2019 (BSPathingSolution)
class BSPathingSolution
{
public:
    void BSPathingSolution_dtor();                                         // destructor

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy()
    {
        BSPathingSolution_dtor();
        GetMemoryManager().Deallocate(this, false);
    }

    volatile long m_refCount;   // 00
};

// src: symbol map (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pointer(0) {}
    explicit BSTSmartPointer(T* pointer) : m_pointer(pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    // src: reasoned name (drops the reference without the destructor)
    void Release()
    {
        T* pointer = m_pointer;
        if (pointer && _InterlockedDecrement(&pointer->m_refCount) == 0)
            pointer->Destroy();
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamRead)
class BSPathingStreamRead
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    // src: reasoned name (slot 13, reads a pathing request smart pointer)
    virtual void ReadRequest(BSTSmartPointer<BSPathingRequest>& request);
    // src: reasoned name (slot 14, reads a pathing solution smart pointer)
    virtual void ReadSolution(BSTSmartPointer<BSPathingSolution>& solution);
};

// src: symbol map (PathingStreamLoadGame); constructor and destructor are out of line
struct PathingStreamLoadGame
{
    void PathingStreamLoadGame_ctor(BGSLoadGameBuffer* buffer);                // constructor
    void PathingStreamLoadGame_dtor();                                         // destructor

    BSPathingStreamRead& Stream() { return *reinterpret_cast<BSPathingStreamRead*>(this); }

    void* m_vtable;                 // 00
    BGSLoadGameBuffer* m_buffer;    // 08
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath
{
public:
    virtual ~CombatPath();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    // src: reasoned name (slot 18, the pathing request of the path)
    virtual BSPathingRequest* GetPathingRequest() const;

    // src: reasoned name (the request state of the path)
    int32_t GetState() const { return eState; }

    uint8_t pad08[0x14 - 0x08];
    int32_t eState;                 // 14
    uint8_t pad18[0x40 - 0x18];
};

// src: PC_PDB_2019 (CombatPathManager)
class CombatPathManager
{
public:
    bool SetPath(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request, const BSTSmartPointer<BSPathingSolution>& solution);
    bool QueueRequest(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request);
};

extern CombatPathManager* BSTSingletonSDMBase_pinstanceS_112;    // the combat path manager


class BSPathingLOSGridMap;
class BSPathingLOSMap;

// src: PC_PDB_2019 (CombatSharedPathT<T>)
template <class T>
class CombatSharedPathT : public T
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    // src: reasoned name (the request state of the shared path)
    int32_t GetState() const { return m_sharedState; }

    uint8_t padShared[0x40];
    int32_t m_sharedState;          // +40
    uint8_t padShared44[0x58 - 0x44];
};

// src: PC_PDB_2019 (CombatPathingGoalPolicy)
class CombatPathingGoalPolicy
{
public:
    void* pSearch;                  // 00 (reasoned name: the search the policy belongs to)
};

// src: PC_PDB_2019 (CombatPathingGoalPolicyAvoidThreat)
class CombatPathingGoalPolicyAvoidThreat : public CombatPathingGoalPolicy
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        apLoadGameBuffer->LoadDataEndian(&fCurrentThreatScore, sizeof(fCurrentThreatScore), sizeof(fCurrentThreatScore));
        apLoadGameBuffer->LoadDataEndian(&fActorHealth, sizeof(fActorHealth), sizeof(fActorHealth));
    }

    float fCurrentThreatScore;      // 08
    float fActorHealth;             // 0c
};

// src: symbol map (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad00[0x18];
};

// src: PC_PDB_2019 (CombatPathDestinationNone)
class CombatPathDestinationNone
{
public:
    void LoadGame(BGSLoadGameBuffer*) {}
};
// src: symbol map (CombatPathingRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathingRequestGeneric
{
};

// src: symbol map (CombatPathRequest<T>)
template <class T>
class CombatPathRequest
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    void* m_request;                // 00
};

// src: PC_PDB_2019 (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >::LoadGame(apLoadGameBuffer);
        GoalPolicy.LoadGame(apLoadGameBuffer);
        SearchPolicy.LoadGame(apLoadGameBuffer);
    }

    Goal GoalPolicy;                // 08
    Search SearchPolicy;            // 20
};


// src: PC_PDB_2019 (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 0x1410ef8b0
template <class Path, class Request, class Destination>
void CombatPathT<Path, Request, Destination>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    Path::LoadGame(apLoadGameBuffer);
    Request::LoadGame(apLoadGameBuffer);
    Destination::LoadGame(apLoadGameBuffer);
    if (this->GetState() == 8) {
        PathingStreamLoadGame stream;
        stream.PathingStreamLoadGame_ctor(apLoadGameBuffer);
        BSTSmartPointer<BSPathingSolution> sppath;
        stream.Stream().ReadSolution(sppath);
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        BSTSingletonSDMBase_pinstanceS_112->SetPath(this, request, sppath);
        request.Release();
        sppath.Release();
        stream.PathingStreamLoadGame_dtor();
    } else if (this->GetState() == 7) {
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        BSTSingletonSDMBase_pinstanceS_112->QueueRequest(this, request);
        request.Release();
    }
}

template class CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>;
}   // namespace ns_CombatPathT_LoadGame_CombatBehaviorAvoidThreat_2

// @f4 0x1410efa50
namespace ns_CombatPathT_LoadGame_CombatBehaviorAvoidThreat_3 {
// src: symbol map (BGSLoadGameBuffer)
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

class Actor;

class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();

    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& handle);
};

void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);     // UpdateInitState: creates the singleton
extern MemoryManager MemoryManager_Instance_cbuffer;                               // the memory manager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// src: RTTI (BSPathingRequest)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy() { delete this; }

    volatile long m_refCount;   // 08
};

// src: PC_PDB_2019 (BSPathingSolution)
class BSPathingSolution
{
public:
    void BSPathingSolution_dtor();                                         // destructor

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy()
    {
        BSPathingSolution_dtor();
        GetMemoryManager().Deallocate(this, false);
    }

    volatile long m_refCount;   // 00
};

// src: symbol map (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pointer(0) {}
    explicit BSTSmartPointer(T* pointer) : m_pointer(pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    // src: reasoned name (drops the reference without the destructor)
    void Release()
    {
        T* pointer = m_pointer;
        if (pointer && _InterlockedDecrement(&pointer->m_refCount) == 0)
            pointer->Destroy();
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamRead)
class BSPathingStreamRead
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    // src: reasoned name (slot 13, reads a pathing request smart pointer)
    virtual void ReadRequest(BSTSmartPointer<BSPathingRequest>& request);
    // src: reasoned name (slot 14, reads a pathing solution smart pointer)
    virtual void ReadSolution(BSTSmartPointer<BSPathingSolution>& solution);
};

// src: symbol map (PathingStreamLoadGame); constructor and destructor are out of line
struct PathingStreamLoadGame
{
    void PathingStreamLoadGame_ctor(BGSLoadGameBuffer* buffer);                // constructor
    void PathingStreamLoadGame_dtor();                                         // destructor

    BSPathingStreamRead& Stream() { return *reinterpret_cast<BSPathingStreamRead*>(this); }

    void* m_vtable;                 // 00
    BGSLoadGameBuffer* m_buffer;    // 08
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath
{
public:
    virtual ~CombatPath();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    // src: reasoned name (slot 18, the pathing request of the path)
    virtual BSPathingRequest* GetPathingRequest() const;

    // src: reasoned name (the request state of the path)
    int32_t GetState() const { return eState; }

    uint8_t pad08[0x14 - 0x08];
    int32_t eState;                 // 14
    uint8_t pad18[0x40 - 0x18];
};

// src: PC_PDB_2019 (CombatPathManager)
class CombatPathManager
{
public:
    bool SetPath(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request, const BSTSmartPointer<BSPathingSolution>& solution);
    bool QueueRequest(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request);
};

extern CombatPathManager* BSTSingletonSDMBase_pinstanceS_112;    // the combat path manager


class BSPathingLOSGridMap;
class BSPathingLOSMap;

// src: PC_PDB_2019 (CombatCoveredPath)
class CombatCoveredPath : public CombatPath
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    // src: reasoned name (the request state of the covered path)
    int32_t GetState() const { return m_coveredState; }

    int32_t m_coveredState;         // 40
    uint8_t pad44[0x78 - 0x44];
};

// src: PC_PDB_2019 (CombatPathingGoalPolicy)
class CombatPathingGoalPolicy
{
public:
    void* pSearch;                  // 00 (reasoned name: the search the policy belongs to)
};

// src: PC_PDB_2019 (CombatPathingGoalPolicyAvoidThreat)
class CombatPathingGoalPolicyAvoidThreat : public CombatPathingGoalPolicy
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        apLoadGameBuffer->LoadDataEndian(&fCurrentThreatScore, sizeof(fCurrentThreatScore), sizeof(fCurrentThreatScore));
        apLoadGameBuffer->LoadDataEndian(&fActorHealth, sizeof(fActorHealth), sizeof(fActorHealth));
    }

    float fCurrentThreatScore;      // 08
    float fActorHealth;             // 0c
};

// src: symbol map (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad00[0x18];
};

// src: PC_PDB_2019 (CombatPathDestinationNone)
class CombatPathDestinationNone
{
public:
    void LoadGame(BGSLoadGameBuffer*) {}
};
// src: symbol map (CombatPathingRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathingRequestGeneric
{
};

// src: symbol map (CombatPathRequest<T>)
template <class T>
class CombatPathRequest
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    void* m_request;                // 00
};

// src: PC_PDB_2019 (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >::LoadGame(apLoadGameBuffer);
        GoalPolicy.LoadGame(apLoadGameBuffer);
        SearchPolicy.LoadGame(apLoadGameBuffer);
    }

    Goal GoalPolicy;                // 08
    Search SearchPolicy;            // 20
};


// src: PC_PDB_2019 (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 0x1410efa50
template <class Path, class Request, class Destination>
void CombatPathT<Path, Request, Destination>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    Path::LoadGame(apLoadGameBuffer);
    Request::LoadGame(apLoadGameBuffer);
    Destination::LoadGame(apLoadGameBuffer);
    if (this->GetState() == 8) {
        PathingStreamLoadGame stream;
        stream.PathingStreamLoadGame_ctor(apLoadGameBuffer);
        BSTSmartPointer<BSPathingSolution> sppath;
        stream.Stream().ReadSolution(sppath);
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        BSTSingletonSDMBase_pinstanceS_112->SetPath(this, request, sppath);
        request.Release();
        sppath.Release();
        stream.PathingStreamLoadGame_dtor();
    } else if (this->GetState() == 7) {
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        BSTSingletonSDMBase_pinstanceS_112->QueueRequest(this, request);
        request.Release();
    }
}

template class CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>;
}   // namespace ns_CombatPathT_LoadGame_CombatBehaviorAvoidThreat_3

// @f4 0x1410efbe0
namespace ns_CombatPathT_LoadGame_CombatBehaviorAvoidThreat_4 {
// src: symbol map (BGSLoadGameBuffer)
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

class Actor;

class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();

    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& handle);
};

void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);     // UpdateInitState: creates the singleton
extern MemoryManager MemoryManager_Instance_cbuffer;                               // the memory manager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// src: RTTI (BSPathingRequest)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy() { delete this; }

    volatile long m_refCount;   // 08
};

// src: PC_PDB_2019 (BSPathingSolution)
class BSPathingSolution
{
public:
    void BSPathingSolution_dtor();                                         // destructor

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy()
    {
        BSPathingSolution_dtor();
        GetMemoryManager().Deallocate(this, false);
    }

    volatile long m_refCount;   // 00
};

// src: symbol map (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pointer(0) {}
    explicit BSTSmartPointer(T* pointer) : m_pointer(pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    // src: reasoned name (drops the reference without the destructor)
    void Release()
    {
        T* pointer = m_pointer;
        if (pointer && _InterlockedDecrement(&pointer->m_refCount) == 0)
            pointer->Destroy();
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamRead)
class BSPathingStreamRead
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    // src: reasoned name (slot 13, reads a pathing request smart pointer)
    virtual void ReadRequest(BSTSmartPointer<BSPathingRequest>& request);
    // src: reasoned name (slot 14, reads a pathing solution smart pointer)
    virtual void ReadSolution(BSTSmartPointer<BSPathingSolution>& solution);
};

// src: symbol map (PathingStreamLoadGame); constructor and destructor are out of line
struct PathingStreamLoadGame
{
    void PathingStreamLoadGame_ctor(BGSLoadGameBuffer* buffer);                // constructor
    void PathingStreamLoadGame_dtor();                                         // destructor

    BSPathingStreamRead& Stream() { return *reinterpret_cast<BSPathingStreamRead*>(this); }

    void* m_vtable;                 // 00
    BGSLoadGameBuffer* m_buffer;    // 08
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath
{
public:
    virtual ~CombatPath();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    // src: reasoned name (slot 18, the pathing request of the path)
    virtual BSPathingRequest* GetPathingRequest() const;

    // src: reasoned name (the request state of the path)
    int32_t GetState() const { return eState; }

    uint8_t pad08[0x14 - 0x08];
    int32_t eState;                 // 14
    uint8_t pad18[0x40 - 0x18];
};

// src: PC_PDB_2019 (CombatPathManager)
class CombatPathManager
{
public:
    bool SetPath(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request, const BSTSmartPointer<BSPathingSolution>& solution);
    bool QueueRequest(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request);
};

extern CombatPathManager* BSTSingletonSDMBase_pinstanceS_112;    // the combat path manager


// src: symbol map (CombatPathingGoalPolicyAvoidThreat)
class CombatPathingGoalPolicyAvoidThreat
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        apLoadGameBuffer->LoadDataEndian(&m_field08, sizeof(m_field08), sizeof(m_field08));
        apLoadGameBuffer->LoadDataEndian(&m_field0c, sizeof(m_field0c), sizeof(m_field0c));
    }

    uint8_t pad08[0x8];
    uint32_t m_field08;    // 08
    uint32_t m_field0c;    // 0c
};

// src: symbol map (CombatPathingSearchPolicyStandard)
class CombatPathingSearchPolicyStandard
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint8_t pad00[0x18];
};

// src: PC_PDB_2019 (CombatPathDestinationNone)
class CombatPathDestinationNone
{
public:
    void LoadGame(BGSLoadGameBuffer*) {}
};
// src: symbol map (CombatPathingRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathingRequestGeneric
{
};

// src: symbol map (CombatPathRequest<T>)
template <class T>
class CombatPathRequest
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    void* m_request;                // 00
};

// src: PC_PDB_2019 (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >::LoadGame(apLoadGameBuffer);
        GoalPolicy.LoadGame(apLoadGameBuffer);
        SearchPolicy.LoadGame(apLoadGameBuffer);
    }

    Goal GoalPolicy;                // 08
    Search SearchPolicy;            // 20
};


// src: PC_PDB_2019 (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 0x1410efbe0
template <class Path, class Request, class Destination>
void CombatPathT<Path, Request, Destination>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    Path::LoadGame(apLoadGameBuffer);
    Request::LoadGame(apLoadGameBuffer);
    Destination::LoadGame(apLoadGameBuffer);
    if (this->GetState() == 8) {
        PathingStreamLoadGame stream;
        stream.PathingStreamLoadGame_ctor(apLoadGameBuffer);
        BSTSmartPointer<BSPathingSolution> sppath;
        stream.Stream().ReadSolution(sppath);
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        BSTSingletonSDMBase_pinstanceS_112->SetPath(this, request, sppath);
        request.Release();
        sppath.Release();
        stream.PathingStreamLoadGame_dtor();
    } else if (this->GetState() == 7) {
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        BSTSingletonSDMBase_pinstanceS_112->QueueRequest(this, request);
        request.Release();
    }
}

template class CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>;
}   // namespace ns_CombatPathT_LoadGame_CombatBehaviorAvoidThreat_4

// @f4 0x1410efd70
namespace ns_CombatPathingRequestGeneric_LoadGame_CombatBehaviorAvoidThreat {
struct Object;

struct Member170_Object
{
	char data[0x4];
};

struct Member174_Object
{
	char data[0x4];
};

struct Member178_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x170];
	Member170_Object k170;
	Member174_Object k174;
	Member178_Object k178;
};

void CombatPathingRequest_LoadGame();
void BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);
void CombatPathingSearchPolicyStandard_LoadGame(void*, unsigned __int64);

void CombatPathingRequestGeneric_LoadGame_CombatBehaviorAvoidThreat(Object* apThis, unsigned __int64 auiArg1)
{
	CombatPathingRequest_LoadGame();
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k170, 4, 4);
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k174, 4, 4);
	CombatPathingSearchPolicyStandard_LoadGame(&apThis->k178, auiArg1);
}
}   // namespace ns_CombatPathingRequestGeneric_LoadGame_CombatBehaviorAvoidThreat

// @f4 0x1410efdd0
namespace ns_CombatStaticBlackboard_LoadGame_CombatBehaviorAvoidThreat {
// addr: 0x140886780
// src: reasoned name

extern "C" {
void* BSTSingletonImplicit_QInstance_CombatBehaviorAvoidThreat(void*);
uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(void*);
void BSFixedString_ctor_void(void*);
void BGSLoadGameBuffer_LoadStringA_BSFixedString(void*, void*);
bool FindCombatBlackboardMember(void*, void*);
void BSFixedString_dtor(void*);
}

static inline bool cmpslot(void** data, uint64_t off, void* local) { return FindCombatBlackboardMember(*(void**)((char*)data+off), local); }
struct ShapeList {
    void** data;
    char pad[8];
    uint32_t count;
};

struct ShapeOwner {
    char pad[0x24];
    uint32_t value;
};

struct Context {
    void CombatStaticBlackboard_LoadGame_CombatBehaviorAvoidThreat(void* arg2);
};

void Context::CombatStaticBlackboard_LoadGame_CombatBehaviorAvoidThreat(void* arg2)
{
    void* arg1 = this;
    uint64_t local;
    ShapeList* list = (ShapeList*)BSTSingletonImplicit_QInstance_CombatBehaviorAvoidThreat(arg1);
    uint32_t num = BGSLoadGameBuffer_LoadVariableSizedValue(arg2);
    if (num == 0) return;

    uint64_t count = num;
    do {
        BSFixedString_ctor_void(&local);
        BGSLoadGameBuffer_LoadStringA_BSFixedString(arg2, &local);

        uint32_t n = list->count;
        uint32_t index = 0xffffffff;
        for (uint32_t i = 0; i < n && index == 0xffffffff; ++i) {
            if (cmpslot(list->data, (uint64_t)i*8, &local))
                index = i;
        }

        void* item;
        if (index != 0xffffffff)
            item = *(void**)((char*)list->data + (uint64_t)index*8);
        else
            item = nullptr;

        uint32_t newVal = BGSLoadGameBuffer_LoadVariableSizedValue(arg2);
        uint32_t oldVal = ((ShapeOwner*)arg2)->value;
        if (item) {
            void** vt = *(void***)item;
            uintptr_t off = *(uint32_t*)((char*)item + 0x10) + (uintptr_t)arg1;
            ((void(*)(void*, void*, uintptr_t))vt[7])(item, arg2, off);
        }
        uint32_t total = oldVal + newVal;
        if (((ShapeOwner*)arg2)->value < total)
            ((ShapeOwner*)arg2)->value = total;

        BSFixedString_dtor(&local);
    } while (--count != 0);
}
}   // namespace ns_CombatStaticBlackboard_LoadGame_CombatBehaviorAvoidThreat

// @f4 0x1410effb0
namespace ns_BSTSingletonImplicit_QInstance_CombatBehaviorAvoidThreat {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" int atexit_atonexit(void (*function)());
void atexit_BSTSingletonImplicit_instance_CombatBehaviorAvoidThreat();

// BSTArray<T> with the heap allocator.  src: shared header layout
struct SingletonArray {
    SingletonArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// one-time initialization state: 0 = not started, 1 = in progress, 2 = done; shared between threads.  src: reasoned
extern volatile long BSTSingletonImplicit_initBarrier_32;
extern uint32_t BSTSingletonImplicit_local_static_guard_38;
extern SingletonArray BSTSingletonImplicit_instance_32;

// src: reasoned name (thread-safe accessor of a function-static BSTArray singleton)
SingletonArray* GetSingletonArray()
{
    long state = BSTSingletonImplicit_initBarrier_32;
    if (state != 2) {
        state = _InterlockedCompareExchange(&BSTSingletonImplicit_initBarrier_32, 1, 0);
        if (state == 1) {
            uint32_t spins = 0;
            do {
                Sleep(spins < 10000 ? (++spins, 0) : 1);
                state = BSTSingletonImplicit_initBarrier_32;
            } while (state == 1);
        }
    }
    if (!(BSTSingletonImplicit_local_static_guard_38 & 1)) {
        BSTSingletonImplicit_local_static_guard_38 |= 1;
        BSTSingletonImplicit_instance_32.SingletonArray::SingletonArray();
        atexit_atonexit(atexit_BSTSingletonImplicit_instance_CombatBehaviorAvoidThreat);
    }
    if (state == 0) {
        _mm_mfence();
        BSTSingletonImplicit_initBarrier_32 = 2;
    }
    return &BSTSingletonImplicit_instance_32;
}
}   // namespace ns_BSTSingletonImplicit_QInstance_CombatBehaviorAvoidThreat
