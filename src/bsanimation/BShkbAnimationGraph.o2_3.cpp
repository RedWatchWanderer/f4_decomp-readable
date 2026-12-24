// Functions of bsanimation/BShkbAnimationGraph in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x14161c070
namespace ns_BShkbAnimationGraph_PopiState {
class hkbStateMachine;
struct BSFixedString;

struct BSMovementDataChangedEvent
{
    char data[8];
};

struct PushediStateInfo
{
    const hkbStateMachine* pMachine;
    int iStateToSet;
    int iPriority;
};

struct StateQueueEntry
{
    int first;
    PushediStateInfo second;
};

struct StateQueue
{
    uint32_t flags;
    union
    {
        void* data_;
        char inlineBuffer[24];
    };
    uint32_t size;
};

class BShkbAnimationGraph
{
public:
    char pad0[0x300];
    StateQueue iStateQueueA;
    char pad328[0x3c3 - 0x328];
    bool bIsInLoad;

    void PopiState(int aiiStateToSet, int aiPriority, hkbStateMachine const& arStateMachine);
};

extern BSFixedString StateIDVariableNameSC;

extern "C" void BSTArray_Remove_BShkbAnimationGraph(StateQueue* array, uint32_t index, uint32_t count);
extern "C" bool BShkbAnimationGraph_SetWordVariableImplHelper_int(BShkbAnimationGraph* graph, const BSFixedString& name, int value);
extern "C" void BSTEventSource_BSMovementDataChangedEvent_Notify(void* source, const BSMovementDataChangedEvent& event);


// src: PC_PDB_2019 0x14161c070
void BShkbAnimationGraph::PopiState(int aiiStateToSet, int aiPriority, hkbStateMachine const& arStateMachine)
{
    if (iStateQueueA.size > 0)
    {
        StateQueue* queue = &iStateQueueA;
        StateQueueEntry* entries = (queue->flags >> 31) ? (StateQueueEntry*)queue->inlineBuffer : (StateQueueEntry*)queue->data_;
        int oldState = entries[0].second.iStateToSet;
        uint32_t found = 0xffffffff;
        uint32_t index = 0;

        while (index < queue->size && found == 0xffffffff)
        {
            StateQueueEntry* entry = ((queue->flags >> 31) ? (StateQueueEntry*)queue->inlineBuffer : (StateQueueEntry*)queue->data_) + index;
            if (entry->first == aiPriority && entry->second.iStateToSet == aiiStateToSet && entry->second.pMachine == &arStateMachine)
                found = index;
            ++index;
        }

        if (found != 0xffffffff)
            BSTArray_Remove_BShkbAnimationGraph(queue, found, 1);

        bool notify = false;
        if (iStateQueueA.size > 0)
        {
            if (oldState == ((queue->flags >> 31) ? (StateQueueEntry*)queue->inlineBuffer : (StateQueueEntry*)queue->data_)[0].second.iStateToSet)
                return;
            BShkbAnimationGraph_SetWordVariableImplHelper_int(this, StateIDVariableNameSC, ((queue->flags >> 31) ? (StateQueueEntry*)queue->inlineBuffer : (StateQueueEntry*)queue->data_)[0].second.iStateToSet);
            notify = true;
        }
        else
        {
            BShkbAnimationGraph_SetWordVariableImplHelper_int(this, StateIDVariableNameSC, 0);
            notify = oldState != 0;
        }

        if (notify && !bIsInLoad)
        {
            BSMovementDataChangedEvent event;
            BSTEventSource_BSMovementDataChangedEvent_Notify((uint8_t*)this + 0xc0, event);
        }
    }
}
}   // namespace ns_BShkbAnimationGraph_PopiState

// @f4 0x14161c410
namespace ns_BShkbAnimationGraph_PopSpeedContour {
struct Object;

struct Object
{
    uint8_t pad0[0xc0];
    unsigned char mc0; // +0xc0
    uint8_t padc1[0x267];
    unsigned char m328; // +0x328
    uint8_t pad329[0x1f];
    int m348; // +0x348
    uint8_t pad34c[0x77];
    unsigned char m3c3; // +0x3c3
};

struct StackObj28
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void SubgraphIdentifier_ctor_void(void*, void*, void*);
unsigned char BShkbAnimationGraph_RemoveStateMachineFromContourQueue(void*, void*, void*, void*);
void BSTArray_Add_BShkbAnimationGraph_PushedSpeedContourInfo(void*, void*);
void BSTEventSource_BSMovementDataChangedEvent_Notify(void*, void*);
void BSFixedString_ctor_void(void*);
void BSFixedString_dtor(void*);

void BShkbAnimationGraph_PopSpeedContour(Object* apArg1, void* apArg2, void* apArg3)
{
    unsigned char tmp[8];
    StackObj28 tmp2;
    int tmp3;
    SubgraphIdentifier_ctor_void(tmp, apArg2, apArg3);
    BSFixedString_ctor_void(&tmp2);
    tmp2.m8 = 1;
    if ((BShkbAnimationGraph_RemoveStateMachineFromContourQueue(apArg1, apArg2, apArg3, tmp)) != 0)
    {
        if (apArg1->m348 == 0)
        {
            tmp2.m8 = 0;
            BSTArray_Add_BShkbAnimationGraph_PushedSpeedContourInfo(&apArg1->m328, tmp);
        }
        else
        {
            if (apArg1->m3c3 == 0)
            {
                BSTEventSource_BSMovementDataChangedEvent_Notify(&apArg1->mc0, &tmp3);
            }
        }
    }
    BSFixedString_dtor(&tmp2);
}
}   // namespace ns_BShkbAnimationGraph_PopSpeedContour

// @f4 0x14161c4c0
namespace ns_BShkbAnimationGraph_GetCurrentSpeedContourData {
void BSFixedString_operator_assign_BSFixedString(void* destination, void* source);

struct Object
{
    uint8_t unknown000[0x328];
    uint32_t flags;
    uint8_t unknown32c[0x4];
    void* first;
    void* second;
    uint8_t unknown340[0x8];
    uint32_t count;
};

bool BShkbAnimationGraph_GetCurrentSpeedContourData(Object* object, void* out, void* destination)
{
    bool active = object->count != 0;
    if (active)
    {
        void* source = (object->flags & 0x80000000) != 0 ? &object->first : object->first;
        *static_cast<void**>(out) = *static_cast<void**>(source);
        void* next = static_cast<uint8_t*>(source) + 8;
        BSFixedString_operator_assign_BSFixedString(destination, next);
    }
    return active;
}
}   // namespace ns_BShkbAnimationGraph_GetCurrentSpeedContourData

// @f4 0x14161c520
namespace ns_BShkbAnimationGraph_BeforeWholePhysicsUpdate {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern float bhkWorld_fPhysicsUpdateTimeS;
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct Object {
    uint32_t unk00;
    int32_t refCount;
    uint8_t unk08[0x30];
    float duration;
    uint8_t flags;
    uint8_t unk3d[3];
};

struct GeneratorOutput {
    Object* object;
    uint8_t flag;
};

inline bool IsOutputValid(GeneratorOutput* output)
{
    Object* object = output->object;
    if (object->refCount <= 2)
        return false;
    if (object->flags & 0x10)
        return false;
    return !(0.0f >= object->duration);
}

struct HkbCharacter {
    uint8_t unk00[8];
};

struct PhysicsWorld {
    uint8_t unk00[0x30];
    void* physicsInterface;
};

struct ScratchResult {
    void* ptr;
    uint8_t flag;
};

struct HkbContext {
    uint8_t unk00[0x60];
};

struct Graph {
    uint8_t unk000[0x1c8];
    HkbCharacter characterInstance;
    uint8_t unk1d0[0x38];
    void* ragdollDriver;
    uint8_t unk210[0x168];
    void* behaviorGraph;
    uint8_t unk380[0x10];
    GeneratorOutput* pOutput;
    GeneratorOutput* pLastOutput;
    uint8_t unk3a0[0xc];
    float currentWeight;
    uint8_t unk3b0[8];
    PhysicsWorld* physicsWorld;
};

struct ThreadStorage {
    uint8_t unk00[0x58];
    void* allocator;
};

struct Heap;
void MemoryManager_UpdateInitState(void*,void*);
Heap* MemoryManager_GetThreadScrapHeap(uint64_t* heap);
void ScrapHeap_Deallocate(Heap* heap, void* ptr);
void hkbContext_ctor_hkbCharacter_hkbPhysicsInterface_hkbAttachmentManager(HkbContext* context, HkbCharacter* character, void* physicsInterface, void* attachmentManager);
void BShkbAutoScrapTracks_ctor(ScratchResult* result, HkbCharacter* character, void* behaviorGraph, void* workingMemory);
uint16_t BShkbAnimationGraph_BlendPoses(Graph* graph, float weight, GeneratorOutput& output, uint16_t index);
void hkbRagdollDriver_driveToPose(void* driver, float weight, const HkbContext& context, GeneratorOutput& output);
void hkMemoryRouter_easyFree(void* allocator, void* ptr);
void hkbContext_dtor(HkbContext* context);


// src: PC_PDB_2019 0x14161c520
void BShkbAnimationGraph_BeforeWholePhysicsUpdate(Graph* graph, void* workingMemory)
{
    PhysicsWorld* physicsWorld = graph->physicsWorld;
    if (!physicsWorld)
        return;

    GeneratorOutput* output = graph->pOutput;
    if (!output || !IsOutputValid(output))
        return;

    GeneratorOutput blendedOutput;
    ScratchResult scratch;
    HkbContext context;

    hkbContext_ctor_hkbCharacter_hkbPhysicsInterface_hkbAttachmentManager(&context, &graph->characterInstance, physicsWorld->physicsInterface, 0);
    BShkbAutoScrapTracks_ctor(&scratch, &graph->characterInstance, graph->behaviorGraph, workingMemory);

    GeneratorOutput* lastOutput = graph->pLastOutput;
    void* scratchPtr = scratch.ptr;
    blendedOutput.object = (Object *)(scratchPtr);
    blendedOutput.flag = 0;

    GeneratorOutput* selected = output;
    if (lastOutput && graph->pOutput && IsOutputValid(lastOutput) && IsOutputValid(graph->pOutput)) {
        BShkbAnimationGraph_BlendPoses(graph, graph->currentWeight, blendedOutput, 0xffff);
        selected = &blendedOutput;
    }

    hkbRagdollDriver_driveToPose(graph->ragdollDriver, bhkWorld_fPhysicsUpdateTimeS, context, *selected);

    if (blendedOutput.flag) {
        void* held = blendedOutput.object;
        void* allocator = ((ThreadStorage*)TlsGetValue(hkMemoryRouter_s_memoryRouter))->allocator;
        hkMemoryRouter_easyFree(allocator, held);
    }

    if (!scratch.flag) {
        if ((*reinterpret_cast<int*>(&MemoryManager_Instance_uiinitFence)) != 2)
            MemoryManager_UpdateInitState((void*)(reinterpret_cast<uint64_t*>(&MemoryManager_Instance_cbuffer)), (void*)(reinterpret_cast<int*>(&MemoryManager_Instance_uiinitFence)));
        Heap* heap =MemoryManager_GetThreadScrapHeap(reinterpret_cast<uint64_t*>(&MemoryManager_Instance_cbuffer));
        ScrapHeap_Deallocate(heap, scratchPtr);
    }

    hkbContext_dtor(&context);
}
}   // namespace ns_BShkbAnimationGraph_BeforeWholePhysicsUpdate

// @f4 0x14161ca20
namespace ns_BShkbAnimationGraph_PerformDeferredMove {
struct Object;
struct Type1_208;

struct Object
{
	char pad00[0x208];
	Type1_208* p208;
};

struct Type1_208
{
	char pad00[0x1e];
	unsigned char u1e;
};

void BShkbAnimationGraph_MoveCharacter();

void BShkbAnimationGraph_PerformDeferredMove(Object* apThis)
{
	BShkbAnimationGraph_MoveCharacter();
	Type1_208* v0 = apThis->p208;
	apThis->p208->u1e = 0;
}
}   // namespace ns_BShkbAnimationGraph_PerformDeferredMove

// @f4 0x14161ccd0
namespace ns_BShkbAnimationGraph_PostGenerate {
uint64_t BShkbAnimationGraph_InterpPose(uint64_t, uint32_t, uint32_t);
class DispatchInterface_43 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t BShkbUtils_SyncSceneGraphs(uint64_t, uint64_t, uint32_t, uint64_t);
uint64_t BShkbAnimationGraph_SyncNonTransControllers(uint64_t, uint64_t);

uint64_t BShkbAnimationGraph_PostGenerate(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint64_t value141 = *reinterpret_cast<const uint64_t*>(arg1 + 0x390);
        const uint64_t value211 = *reinterpret_cast<const uint64_t*>(value141);
        *reinterpret_cast<uint32_t*>(value211 + 0x38) = 0x3f800000;
        const uint64_t value311 = *reinterpret_cast<const uint64_t*>(arg1 + 0x390);
        BShkbAnimationGraph_SyncNonTransControllers(arg1, value311);
    }
    const uint16_t value431 = *reinterpret_cast<const uint16_t*>(arg1 + 0x3c0);
    BShkbAnimationGraph_InterpPose(arg1, static_cast<uint32_t>(value431), 0);
    const uint64_t callResult671 = reinterpret_cast<DispatchInterface_43*>(arg1)->Invoke();
    if (static_cast<uint8_t>(callResult671) != 0) {
        return callResult671;
    } else {
        const uint16_t value771 = *reinterpret_cast<const uint16_t*>(arg1 + 0x3c0);
        if (static_cast<uint16_t>(static_cast<uint32_t>(value771)) == 0) {
            return callResult671;
        } else {
            const uint64_t value891 = *reinterpret_cast<const uint64_t*>(arg1 + 0x1f8);
            const uint64_t value1071 = *reinterpret_cast<const uint64_t*>(value891);
            const int16_t value1171 = *reinterpret_cast<const int16_t*>(value1071 + 0x34);
            return BShkbUtils_SyncSceneGraphs((static_cast<uint64_t>(static_cast<int64_t>(value1171)) + value1071), arg1 + 0x2a0, static_cast<uint32_t>(static_cast<uint16_t>(static_cast<uint32_t>(value771))), arg1 + 0x360);
        }
    }
}
}   // namespace ns_BShkbAnimationGraph_PostGenerate

// @f4 0x14163b040
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BShkbAnimationGraph_9 {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

struct HandleState
{
    void* handle;
    uint8_t state[0x18];
};

struct HandleOwner : HandleState
{
    void* owner;

    HandleOwner* BSTScatterTableEntry_scalar_deleting_dtor_BShkbAnimationGraph_9(uint32_t deleteFlags);
};

void BSFixedString_dtor(HandleState* state);

HandleOwner* HandleOwner::BSTScatterTableEntry_scalar_deleting_dtor_BShkbAnimationGraph_9(uint32_t deleteFlags)
{
    owner = 0;
    BSFixedString_dtor(this);
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BShkbAnimationGraph_9

// @f4 0x14163b0a0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BShkbAnimationGraph_10 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x1f];
    void* m28; // +0x28
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);

void* BSTScatterTableEntry_scalar_deleting_dtor_BShkbAnimationGraph_10(Object* apArg1, int apArg2)
{
    apArg1->m28 = 0;
    BSFixedString_dtor(&apArg1->m8);
    BSFixedString_dtor(apArg1);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BShkbAnimationGraph_10

// @f4 0x14163b110
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BShkbAnimationGraph_11 {
struct Object;

struct Object
{
    uint8_t pad0[0xa0];
    void* ma0; // +0xa0
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(Object*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_BShkbAnimationGraph_11(Object* apArg1, int apArg2)
{
    apArg1->ma0 = 0;
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BShkbAnimationGraph_11

// @f4 0x14163b170
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BShkbAnimationGraph_12 {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

struct Cls {
    uint8_t unk00[0x70];
    void* ptr70;
};

extern "C" Cls* BSTScatterTableEntry_scalar_deleting_dtor_BShkbAnimationGraph_12(Cls* self, uint32_t flags)
{
    self->ptr70 = nullptr;
    BSFixedString_dtor(self);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BShkbAnimationGraph_12

// @f4 0x14163b1d0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BShkbAnimationGraph_13 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_BShkbAnimationGraph_13(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BShkbAnimationGraph_13

// @f4 0x14163b230
namespace ns_BSTTuple_BSFixedString_short_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTTuple_BSFixedString_short_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTTuple_BSFixedString_short_scalar_deleting_dtor

// @f4 0x14163b290
namespace ns_BSTTuple_scalar_deleting_dtor_BShkbAnimationGraph {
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

void* BSTTuple_scalar_deleting_dtor_BShkbAnimationGraph(uint8_t* self, uint32_t flags) {
    BSFixedString_dtor(self + 8);
    BSFixedString_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTTuple_scalar_deleting_dtor_BShkbAnimationGraph

// @f4 0x14163b300
namespace ns_BSTTuple_scalar_deleting_dtor_BShkbAnimationGraph_2 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTTuple_scalar_deleting_dtor_BShkbAnimationGraph_2(void* apArg1, int apArg2)
{
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTTuple_scalar_deleting_dtor_BShkbAnimationGraph_2

// @f4 0x14163b360
namespace ns_BSTTuple_scalar_deleting_dtor_BShkbAnimationGraph_3 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTTuple_scalar_deleting_dtor_BShkbAnimationGraph_3(void* apArg1, int apArg2)
{
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTTuple_scalar_deleting_dtor_BShkbAnimationGraph_3

// @f4 0x14163b3c0
namespace ns_BSTTuple_scalar_deleting_dtor_BShkbAnimationGraph_4 {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

void BSScrapArrayAllocator_Deallocate(void* array);
void BSTArrayBase_dtor(void* base);
void MemoryManager_UpdateInitState(uint64_t* manager, int* state);

struct MemoryManager {
    void Deallocate(void* memory, bool aligned);
};

struct BSFixedString {
    ~BSFixedString();
    void* unk00;
};

struct Array {
    void* unk00;
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Destroy()
    {
        if (allocator.data) {
            BSScrapArrayAllocator_Deallocate(this);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }
};

struct Object {
    BSFixedString string;
    uint64_t unk08;
    uint64_t unk10;
    Array array2;
    Array array1;

    void* BSTTuple_scalar_deleting_dtor_BShkbAnimationGraph_4(uint32_t flags);
};

void* Object::BSTTuple_scalar_deleting_dtor_BShkbAnimationGraph_4(uint32_t flags)
{
    array1.Destroy();
    array2.Destroy();
    string.~BSFixedString();

    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTTuple_scalar_deleting_dtor_BShkbAnimationGraph_4

// @f4 0x14163b470
namespace ns_BSTTuple_scalar_deleting_dtor_BShkbAnimationGraph_5 {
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

void* BSTTuple_scalar_deleting_dtor_BShkbAnimationGraph_5(uint8_t* self, uint32_t flags) {
    BSFixedString_dtor(self + 8);
    BSFixedString_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTTuple_scalar_deleting_dtor_BShkbAnimationGraph_5

// @f4 0x14163b4e0
namespace ns_BSTTuple_scalar_deleting_dtor_BShkbAnimationGraph_6 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTTuple_scalar_deleting_dtor_BShkbAnimationGraph_6(void* apArg1, int apArg2)
{
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTTuple_scalar_deleting_dtor_BShkbAnimationGraph_6

// @f4 0x14163b540
namespace ns_BSTTuple_scalar_deleting_dtor_BShkbAnimationGraph_7 {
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

void* BSTTuple_scalar_deleting_dtor_BShkbAnimationGraph_7(uint8_t* self, uint32_t flags) {
    BSFixedString_dtor(self + 8);
    BSFixedString_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTTuple_scalar_deleting_dtor_BShkbAnimationGraph_7

// @f4 0x14163b5b0
namespace ns_BSTTuple_scalar_deleting_dtor_BShkbAnimationGraph_8 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTTuple_scalar_deleting_dtor_BShkbAnimationGraph_8(void* apArg1, int apArg2)
{
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTTuple_scalar_deleting_dtor_BShkbAnimationGraph_8

// @f4 0x14163b610
namespace ns_BSTTuple_scalar_deleting_dtor_BShkbAnimationGraph_9 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTTuple_scalar_deleting_dtor_BShkbAnimationGraph_9(void* apArg1, int apArg2)
{
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTTuple_scalar_deleting_dtor_BShkbAnimationGraph_9

// @f4 0x14163b670
namespace ns_hkRefPtr_hkbAssetBundle_scalar_deleting_dtor {
class Shared
{
public:
	virtual void v0();
	virtual void v1();
	virtual void v2();
	virtual void Destroy();

	union
	{
		volatile long state;        // 0x08
		struct
		{
			uint16_t count;
			uint16_t extra;
		};
	};

	void Release() throw()
	{
		if (extra)
		{
			long old, desired;
			do
			{
				old = state;
				desired = old ^ (((old - 1) ^ old) & 0xffff);
			} while (_InterlockedCompareExchange(&state, desired, old) != old);
			if ((uint16_t)desired == 0)
				Destroy();
		}
	}
};

struct Handle
{
	Shared* ptr;

	Handle* hkRefPtr_hkbAssetBundle_scalar_deleting_dtor();
};

Handle* Handle::hkRefPtr_hkbAssetBundle_scalar_deleting_dtor()
{
	if (ptr)
		ptr->Release();
	ptr = 0;
	return this;
}
}   // namespace ns_hkRefPtr_hkbAssetBundle_scalar_deleting_dtor

// @f4 0x14163b6e0
namespace ns_hkRefPtr_hkbEventPayload_scalar_deleting_dtor {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct hkRefPtr_14163b6e0 {
    hkRefPtr_14163b6e0& Clear();

    hkReferencedObject* object;
};

// src: reasoned name (drops the reference and clears the pointer)
hkRefPtr_14163b6e0& hkRefPtr_14163b6e0::Clear()
{
    if (object)
        object->removeReference();
    object = 0;
    return *this;
}
}   // namespace ns_hkRefPtr_hkbEventPayload_scalar_deleting_dtor

// @f4 0x14163b750
namespace ns_BSAnimationGraphLoadScrapper_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSAnimationGraphLoadScrapper, vtable slot 0 is its scalar deleting destructor)
class BSAnimationGraphLoadScrapper
{
public:
	virtual ~BSAnimationGraphLoadScrapper() {}

	void* BSAnimationGraphLoadScrapper_scalar_deleting_dtor(unsigned int flags);
};

void* BSAnimationGraphLoadScrapper::BSAnimationGraphLoadScrapper_scalar_deleting_dtor(unsigned int flags)
{
	this->BSAnimationGraphLoadScrapper::~BSAnimationGraphLoadScrapper();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSAnimationGraphLoadScrapper_scalar_deleting_dtor

// @f4 0x14163b7a0
namespace ns_BSFlattenedBoneRef_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSFlattenedBoneRef_scalar_deleting_dtor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSFlattenedBoneRef_scalar_deleting_dtor

// @f4 0x14163b810
namespace ns_BSIRagdollDriver_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSIRagdollDriver, vtable slot 0 is its scalar deleting destructor)
class BSIRagdollDriver
{
public:
	virtual ~BSIRagdollDriver() {}

	void* BSIRagdollDriver_scalar_deleting_dtor(unsigned int flags);
};

void* BSIRagdollDriver::BSIRagdollDriver_scalar_deleting_dtor(unsigned int flags)
{
	this->BSIRagdollDriver::~BSIRagdollDriver();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSIRagdollDriver_scalar_deleting_dtor

// @f4 0x14163b860
namespace ns_BShkbAnimationGraph_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BShkbAnimationGraph_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);

void* BShkbAnimationGraph_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BShkbAnimationGraph_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 1);
    }
    return apArg1;
}
}   // namespace ns_BShkbAnimationGraph_scalar_deleting_dtor

// @f4 0x14163b8c0
namespace ns_BShkbAnimationGraphLoadScrapper_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSAnimationGraphLoadScrapper, vtable slot 0 is its scalar deleting destructor)
class BSAnimationGraphLoadScrapper
{
public:
	virtual ~BSAnimationGraphLoadScrapper() {}

	void* BShkbAnimationGraphLoadScrapper_scalar_deleting_dtor(unsigned int flags);
};

void* BSAnimationGraphLoadScrapper::BShkbAnimationGraphLoadScrapper_scalar_deleting_dtor(unsigned int flags)
{
	this->BSAnimationGraphLoadScrapper::~BSAnimationGraphLoadScrapper();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BShkbAnimationGraphLoadScrapper_scalar_deleting_dtor

// @f4 0x14163b910
namespace ns_BSTScrapSet_Entry_scalar_deleting_dtor_BShkbAnimationGraph {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

// Heap object with nothing to tear down.
struct PlainHeapObject
{
    PlainHeapObject* BSTScrapSet_Entry_scalar_deleting_dtor_BShkbAnimationGraph(uint32_t flags);
};

// Deleting destructor: frees the object when asked to.
PlainHeapObject* PlainHeapObject::BSTScrapSet_Entry_scalar_deleting_dtor_BShkbAnimationGraph(uint32_t flags)
{
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_BSTScrapSet_Entry_scalar_deleting_dtor_BShkbAnimationGraph

// @f4 0x14163b960
namespace ns_GraphPhysicsStepListener_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void GraphPhysicsStepListener_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* GraphPhysicsStepListener_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    GraphPhysicsStepListener_dtor(apArg1, apArg2);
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
}   // namespace ns_GraphPhysicsStepListener_scalar_deleting_dtor

// @f4 0x14163b9c0
namespace ns_hkaSkeleton_LocalFrameOnBone_scalar_deleting_dtor {
struct Res {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void Destroy();
    union { volatile long refs; struct { unsigned short count; unsigned short flags; } parts; };
};
struct Heap { virtual void v0(); virtual void v1(); virtual void Free(void*, unsigned __int64); };
struct TlsBlock { char pad[0x58]; Heap* heap; };
extern DWORD hkMemoryRouter_s_memoryRouter;
struct Holder {
    Res* res; void* other;
    Holder* hkaSkeleton_LocalFrameOnBone_scalar_deleting_dtor(unsigned int flags);
};
Holder* Holder::hkaSkeleton_LocalFrameOnBone_scalar_deleting_dtor(unsigned int flags) {
    Res* r = res;
    if (r && r->parts.flags != 0) {
        long old, nv;
        do {
            old = r->refs;
            nv = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&r->refs, nv, old) != old);
        if ((unsigned short)nv == 0) r->Destroy();
    }
    res = 0;
    if (flags & 1) {
        ((TlsBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter))->heap->Free(this, 0x10);
    }
    return this;
}
}   // namespace ns_hkaSkeleton_LocalFrameOnBone_scalar_deleting_dtor

// @f4 0x14163ba50
namespace ns_hkaSkeleton_Partition_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkStringPtr_dtor(void* p);

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

void* hkaSkeleton_Partition_scalar_deleting_dtor(void* p, uint32_t flags) {
    hkStringPtr_dtor(p);
    if ((flags & 1) && p) {
        hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        r->m_heap->blockFree(p, 0x10);
    }
    return p;
}
}   // namespace ns_hkaSkeleton_Partition_scalar_deleting_dtor

// @f4 0x14163baa0
namespace ns_BShkbAnimationGraph_PushedSpeedContourInfo_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BShkbAnimationGraph_PushedSpeedContourInfo_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSFixedString_dtor((char*)apArg1 + 8, apArg2);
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
}   // namespace ns_BShkbAnimationGraph_PushedSpeedContourInfo_scalar_deleting_dtor

// @f4 0x14163bb00
namespace ns_BShkbUtils_SavedActiveTransitionInfo_scalar_deleting_dtor {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0xf];
    unsigned char m18; // +0x18
    uint8_t pad19[0xf];
    unsigned char m28; // +0x28
    uint8_t pad29[0x7];
    unsigned char m30; // +0x30
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);

void* BShkbUtils_SavedActiveTransitionInfo_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    BSFixedString_dtor(&apArg1->m30);
    BSFixedString_dtor(&apArg1->m28);
    BSFixedString_dtor(&apArg1->m18);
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
}   // namespace ns_BShkbUtils_SavedActiveTransitionInfo_scalar_deleting_dtor

// @f4 0x14163bb80
namespace ns_BShkbUtils_SavedIntervalTransitionInfo_scalar_deleting_dtor {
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

void* BShkbUtils_SavedIntervalTransitionInfo_scalar_deleting_dtor(uint8_t* self, uint32_t flags) {
    BSFixedString_dtor(self + 8);
    BSFixedString_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BShkbUtils_SavedIntervalTransitionInfo_scalar_deleting_dtor

// @f4 0x14163bbf0
namespace ns_BShkbUtils_SavedLayerData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BShkbUtils_SavedLayerData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace ns_BShkbUtils_SavedLayerData_scalar_deleting_dtor

// @f4 0x14163bc50
namespace ns_SynchronizedClipNameVisitor_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSAnimGraphVisit_BShkbVisitor_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* SynchronizedClipNameVisitor_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSAnimGraphVisit_BShkbVisitor_dtor(apArg1, apArg2);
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
}   // namespace ns_SynchronizedClipNameVisitor_scalar_deleting_dtor

// @f4 0x14163bcb0
namespace ns_bhkIWorldStepListener_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (bhkIWorldStepListener, vtable slot 0 is its scalar deleting destructor)
class bhkIWorldStepListener
{
public:
	virtual ~bhkIWorldStepListener() {}

	void* bhkIWorldStepListener_scalar_deleting_dtor(unsigned int flags);
};

void* bhkIWorldStepListener::bhkIWorldStepListener_scalar_deleting_dtor(unsigned int flags)
{
	this->bhkIWorldStepListener::~bhkIWorldStepListener();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_bhkIWorldStepListener_scalar_deleting_dtor

// @f4 0x14163bd00
namespace ns_hkBSFinishGraphPhysicsUpdateTask_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x20 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkBSFinishGraphPhysicsUpdateTask_scalar_deleting_dtor

// @f4 0x14163bd60
namespace ns_hkStringPtr_scalar_deleting_dtor {
extern uint32_t hkMemoryRouter_s_memoryRouter;

void hkStringPtr_dtor();

struct Reporter {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10(void* object, uint32_t size) = 0;
};

struct ThreadData {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    Reporter* reporter;
};

void* hkStringPtr_scalar_deleting_dtor(void* object, uint32_t flags)
{
    hkStringPtr_dtor();
    if ((flags & 1) != 0 && object != 0) {
        ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        data->reporter->unk10(object, 8);
    }
    return object;
}
}   // namespace ns_hkStringPtr_scalar_deleting_dtor

// @f4 0x14163bdb0
namespace ns_hkaBone_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkStringPtr_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target(void* self, uint32_t flags) {
    hkStringPtr_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x10);
    }
    return self;
}
}   // namespace ns_hkaBone_scalar_deleting_dtor

// @f4 0x14163be00
namespace ns_hkaSkeleton_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkaSkeleton_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkaSkeleton_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x88 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkaSkeleton_scalar_deleting_dtor

// @f4 0x14163be60
namespace ns_hkbAnimationBindingSet_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbAnimationBindingSet_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkbAnimationBindingSet_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbAnimationBindingSet_scalar_deleting_dtor

// @f4 0x14163bec0
namespace ns_hkbEventPayload_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbEventPayload_scalar_deleting_dtor

// @f4 0x14163bf20
namespace ns_hkbGeneratorOutput_scalar_deleting_dtor {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct TlsBlock
{
    uint8_t unk00[0x58];
    void* unk58;
};

struct Object
{
    void* unk00;
    uint8_t unk08;
};

void hkMemoryRouter_easyFree(void* context, void* value);

Object* hkbGeneratorOutput_scalar_deleting_dtor(Object* object, int flags)
{
    if (object->unk08)
    {
        void* value = object->unk00;
        TlsBlock* tls = (TlsBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        hkMemoryRouter_easyFree(tls->unk58, value);
    }

    if (flags & 1)
    {
        TlsBlock* tls = (TlsBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void** vtable = *(void***)tls->unk58;
        ((void (*)(void*, Object*, int))vtable[2])(tls->unk58, object, 0x10);
    }

    return object;
}
}   // namespace ns_hkbGeneratorOutput_scalar_deleting_dtor

// @f4 0x14163bf90
namespace ns_hkbStringEventPayload_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x2];
    unsigned short ma; // +0xa
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x58];
    Object3* m58; // +0x58
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(void*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkBaseObject_vftable[];
void hkStringPtr_dtor(void*, int);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

void* hkbStringEventPayload_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    hkStringPtr_dtor(&apArg1->m10, apArg2);
    apArg1->m0 = hkBaseObject_vftable;
    if ((apArg2 & 1) != 0)
    {
        int value = 0x18;
        if (apArg1->ma != 0xffff)
        {
            value = apArg1->ma;
        }
        TlsGetValue(hkMemoryRouter_s_memoryRouter)->m58->vf2(apArg1, value);
    }
    return apArg1;
}
}   // namespace ns_hkbStringEventPayload_scalar_deleting_dtor

// @f4 0x14164a090
namespace ns_hkQueue_hkbEvent_enqueue {
// src: PC_PDB_2019 0x14164a090

class hkbEventBase {
public:
    unsigned char m_reserved[16];
};

struct hkbNode;

class hkbEvent : public hkbEventBase {
public:
    hkbNode* m_sender;
};

template <typename T>
class hkQueue {
public:
    T* m_data;
    int m_capacity;
    int m_head;
    int m_tail;
    int m_elementsInUse;

    void setCapacity(int capacity);
};

void hkQueue_hkbEvent_enqueue(hkQueue<hkbEvent>* queue, hkbEvent const& element)
{
    if (queue->m_elementsInUse >= queue->m_capacity) {
        if (queue->m_capacity == 0) {
            queue->setCapacity(8);
        } else {
            queue->setCapacity(queue->m_capacity * 2);
        }
    }
    if (queue->m_tail == queue->m_capacity) {
        queue->m_tail = 0;
    }
    queue->m_data[queue->m_tail] = element;
    ++queue->m_tail;
    ++queue->m_elementsInUse;
}
}   // namespace ns_hkQueue_hkbEvent_enqueue

// @f4 0x14164a260
namespace ns_hkBSFinishGraphPhysicsUpdateTask_getName {
void hkStringBuf_operator_assign_char(void*, const char*);

void hkBSFinishGraphPhysicsUpdateTask_getName(void* apArg1, void* apArg2)
{
    hkStringBuf_operator_assign_char(apArg2, "Graph Finish Physics Step");
}
}   // namespace ns_hkBSFinishGraphPhysicsUpdateTask_getName

// @f4 0x14164a270
namespace ns_hkbGeneratorOutput_getNumBoneWeights {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct Tracks
{
    uint8_t unknown000[0x4];
    int32_t unknown004;
    uint8_t unknown008[0x2a];
    int16_t unknown032;
    uint8_t unknown034[0x8];
    uint8_t unknown03c;
};

struct hkbGeneratorOutput
{
    Tracks* m_tracks;
    bool m_deleteTracks;
};

int hkbGeneratorOutput_getNumBoneWeights_void(const hkbGeneratorOutput* object)
{
    Tracks* tracks = object->m_tracks;
    if (tracks->unknown004 > 2)
    {
        if ((tracks->unknown03c & 0x10) == 0)
            return tracks->unknown032 + 1;
    }
    return 0;
}
}   // namespace ns_hkbGeneratorOutput_getNumBoneWeights

// @f4 0x14164a290
namespace ns_hkbRagdollInterface_getNumBones {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual Object2* vf10();
};

struct Object2
{
    uint8_t pad0[0x30];
    unsigned short m30; // +0x30
};


int hkbRagdollInterface_getNumBones(Object* apArg1)
{
    return apArg1->vf10()->m30;
}
}   // namespace ns_hkbRagdollInterface_getNumBones

// @f4 0x14164a500
namespace ns_hkBSFinishGraphPhysicsUpdateTask_process {
extern uint32_t hkMonitorStream_m_instance;
extern char string_92[];

void BShkbAnimationGraph_AfterWholePhysicsUpdate(void* first, void* buffer, void* second);

struct ProfileEvent
{
    const char* name;
    uint32_t time;
    uint32_t unk0c;
};

struct ProfileData
{
    uint64_t unk00;
    ProfileEvent* current;
    uint64_t unk10;
    ProfileEvent* end;
};

static inline void PushEvent(ProfileData* data, const char* name)
{
    ProfileEvent* event = data->current;
    if (event < data->end)
    {
        event->name = name;
        event->time = (uint32_t)__rdtsc();
        data->current = event + 1;
    }
}

struct Context
{
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
    void* unk18;
};

void hkBSFinishGraphPhysicsUpdateTask_process(Context* context)
{
    uint8_t scratch[0x8000];
    uint8_t* aligned = (uint8_t*)(((uintptr_t)scratch + 15) & ~(uintptr_t)15);

    ProfileData* data = (ProfileData*)TlsGetValue(hkMonitorStream_m_instance);
    PushEvent(data, "TthkBSFinishGraphPhysicsStepTask");

    BShkbAnimationGraph_AfterWholePhysicsUpdate(context->unk10, aligned, context->unk18);

    data = (ProfileData*)TlsGetValue(hkMonitorStream_m_instance);
    PushEvent(data, string_92);
}
}   // namespace ns_hkBSFinishGraphPhysicsUpdateTask_process

// @f4 0x14164a5c0
namespace ns_hkbBehaviorGraph_publicUpdateActiveNodes {
uint64_t hkbBehaviorGraph_updateActiveNodes(uint64_t, uint64_t, uint32_t);
uint64_t hkbBehaviorGraph_updateSyncOnActiveNodes(uint64_t, uint64_t);

void hkbBehaviorGraph_publicUpdateActiveNodes(uint64_t arg1, uint64_t arg2)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x1ac);
    if (value1 == 0) {
        return;
    }
    hkbBehaviorGraph_updateActiveNodes(arg1, arg2, 0);
    hkbBehaviorGraph_updateSyncOnActiveNodes(arg1, arg2);
    return;
}
}   // namespace ns_hkbBehaviorGraph_publicUpdateActiveNodes

// @f4 0x14164a600
namespace ns_hkQueue_hkbEvent_releaseMemory {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator {
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void BlockFree(void* memory, int bytes);
};

struct hkMemoryRouter {
    char pad00[0x58];
    hkMemoryAllocator* heap;
};

struct Elem { char b[24]; };

struct Array {
    Elem* data;
    int size;
};

void hkQueue_hkbEvent_releaseMemory(Array* self) {
    int n = self->size;
    if (n != 0) {
        Elem* data = self->data;
        static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter))->heap->BlockFree(data, n * 24);
    }
}
}   // namespace ns_hkQueue_hkbEvent_releaseMemory

// @f4 0x14164a650
namespace ns_hkRefPtr_hkaSkeleton_setAndDontIncrementRefCount {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_hkaSkeleton_setAndDontIncrementRefCount(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace ns_hkRefPtr_hkaSkeleton_setAndDontIncrementRefCount

// @f4 0x14164a6c0
namespace ns_hkRefPtr_hkaSkeletonMapper_setAndDontIncrementRefCount {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_hkaSkeletonMapper_setAndDontIncrementRefCount(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace ns_hkRefPtr_hkaSkeletonMapper_setAndDontIncrementRefCount

// @f4 0x14164a730
namespace ns_hkRefPtr_hkbCharacterSetup_setAndDontIncrementRefCount_BShkbAnimationGraph {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_hkbCharacterSetup_setAndDontIncrementRefCount(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace ns_hkRefPtr_hkbCharacterSetup_setAndDontIncrementRefCount_BShkbAnimationGraph

// @f4 0x14164a7a0
namespace ns_hkRefPtr_hkTask_setAndDontIncrementRefCount {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_hkTask_setAndDontIncrementRefCount(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace ns_hkRefPtr_hkTask_setAndDontIncrementRefCount

// @f4 0x14164a810
namespace ns_hkRefPtr_hkbAnimationBindingSet_setAndDontIncrementRefCount {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_hkbAnimationBindingSet_setAndDontIncrementRefCount(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace ns_hkRefPtr_hkbAnimationBindingSet_setAndDontIncrementRefCount

// @f4 0x14164a880
namespace ns_hkRefPtr_hkbBehaviorGraph_setAndDontIncrementRefCount {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_hkbBehaviorGraph_setAndDontIncrementRefCount(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace ns_hkRefPtr_hkbBehaviorGraph_setAndDontIncrementRefCount

// @f4 0x14164a8f0
namespace ns_hkRefPtr_hkbEventPayload_setAndDontIncrementRefCount {
struct ReferencedResource
{
    virtual void Destroy();
    virtual void* GetClass() const;
    virtual void CalculateStatistics() const;
    virtual void DeleteThis();

    union ReferenceState
    {
        long word;
        struct Counts
        {
            uint16_t references;
            uint16_t allocationSize;
        } counts;
        struct Bits
        {
            unsigned long references : 16;
            unsigned long allocationSize : 16;
        } bits;
    };

    ReferenceState state;

    void Release()
    {
        ReferenceState before;
        ReferenceState after;
        do
        {
            before.word = state.word;
            after.word = before.word;
            --after.bits.references;
        } while (_InterlockedCompareExchange(&state.word, after.word, before.word) != before.word);

        if (!after.counts.references)
            DeleteThis();
    }
};

struct ResourceReference
{
    ReferencedResource* resource;
};

void hkRefPtr_hkbEventPayload_setAndDontIncrementRefCount(ResourceReference* reference, ReferencedResource* replacement)
{
    ReferencedResource* previous = reference->resource;
    if (previous && previous != replacement && previous->state.counts.allocationSize)
        previous->Release();
    reference->resource = replacement;
}
}   // namespace ns_hkRefPtr_hkbEventPayload_setAndDontIncrementRefCount

// @f4 0x14164a960
namespace ns_hkRefPtr_hkbSymbolIdMap_setAndDontIncrementRefCount {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_hkbSymbolIdMap_setAndDontIncrementRefCount(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace ns_hkRefPtr_hkbSymbolIdMap_setAndDontIncrementRefCount

// @f4 0x14164a9d0
namespace ns_hkQueue_hkbEvent_setCapacity {
struct Object {
    void* unk00;
    void* unk08;
    void* unk10;
};

struct Allocator {
    virtual void unk00();
    virtual void* unk08(int bytes);
    virtual void unk10(void* ptr, int bytes);
};

struct ThreadContext {
    uint8_t unk00[0x58];
    Allocator* allocator;
};

struct RingBuffer {
    Object* entries;
    int capacity;
    int start;
    int end;
    int count;
};

extern uint32_t hkMemoryRouter_s_memoryRouter;

const int EntrySize = 24;

void hkString_memCpy(void* dest, void* src, int bytes);

static inline void* Allocate(int bytes)
{
    ThreadContext* context = (ThreadContext*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    return context->allocator->unk08(bytes);
}

static inline void Deallocate(void* ptr, int bytes)
{
    ThreadContext* context = (ThreadContext*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    context->allocator->unk10(ptr, bytes);
}

void hkQueue_hkbEvent_setCapacity(RingBuffer* buffer, int requested)
{
    int capacity = buffer->capacity;
    int newCapacity = requested;
    if (capacity >= requested)
        return;
    if (capacity * 2 >= requested)
        newCapacity = capacity * 2;

    void* newData = Allocate(newCapacity * EntrySize);
    if (newData) {
        Object* oldData = buffer->entries;
        if (oldData) {
            int count = buffer->count;
            if (count) {
                int end = buffer->end;
                int start = buffer->start;
                if (end <= start) {
                    int first = buffer->capacity - start;
                    hkString_memCpy(newData, oldData + start, first * EntrySize);
                    hkString_memCpy((Object*)newData + first, buffer->entries, end * EntrySize);
                } else {
                    hkString_memCpy(newData, oldData + start, count * EntrySize);
                }
            }
            buffer->start = 0;
            buffer->end = buffer->count;
        }
    }

    int oldCapacity = buffer->capacity;
    if (oldCapacity)
        Deallocate(buffer->entries, oldCapacity * EntrySize);

    buffer->entries = (Object*)newData;
    buffer->capacity = newCapacity;
}
}   // namespace ns_hkQueue_hkbEvent_setCapacity

// @f4 0x14164aca0
namespace ns_hkbCharacter_setProjectData {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct hkRefPtr_14164aca0 {
    // Takes the new reference, drops the old one.
    __forceinline hkRefPtr_14164aca0& operator=(hkReferencedObject* pointer)
    {
        if (pointer)
            pointer->addReference();
        if (object)
            object->removeReference();
        object = pointer;
        return *this;
    }
    hkReferencedObject* object;
};

// An object holding an hkRefPtr<T> at +0x88.  src: reasoned
struct HavokReferenceOwner {
    void SetReference(hkReferencedObject* pointer);

    uint8_t unk000[0x88];
    hkRefPtr_14164aca0 object;
};

// src: reasoned name (replaces the held object)
void HavokReferenceOwner::SetReference(hkReferencedObject* pointer)
{
    object = pointer;
}
}   // namespace ns_hkbCharacter_setProjectData
