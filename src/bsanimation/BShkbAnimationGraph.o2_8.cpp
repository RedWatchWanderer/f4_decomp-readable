// Functions of bsanimation/BShkbAnimationGraph in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSTEventSource.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <type_traits>

// @f4 0x14161b6b0
namespace ns_BSAnimationGraphEventUtils_QStateEnterPayload {
extern int S2_BShkbAnimationGraph;
extern unsigned char StateEnterPayloadNameSC[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_BSAnimationGraphEventUtils_QStateEnterPayload_StateEnterPayloadNameSC();

void* BSAnimationGraphEventUtils_QStateEnterPayload()
{
    if ((S2_BShkbAnimationGraph & 1) == 0)
    {
        S2_BShkbAnimationGraph = S2_BShkbAnimationGraph | 1;
        BSFixedString_ctor_char(StateEnterPayloadNameSC, "Enter");
        atexit_atonexit(atexit_BSAnimationGraphEventUtils_QStateEnterPayload_StateEnterPayloadNameSC);
    }
    return StateEnterPayloadNameSC;
}
}   // namespace ns_BSAnimationGraphEventUtils_QStateEnterPayload

// @f4 0x14161b710
namespace ns_BSAnimationGraphEventUtils_QStateExitPayload {
struct FixedString
{
    const char* text;
};

extern FixedString StateExitPayloadNameSC;
extern uint32_t S3_BShkbAnimationGraph;
void atexit_BSAnimationGraphEventUtils_QStateExitPayload_StateExitPayloadNameSC();

void BSFixedString_ctor_char(FixedString* destination, const char* text);
int atexit_atonexit(void (*cleanup)());

FixedString* BSAnimationGraphEventUtils_QStateExitPayload()
{
    const uint32_t initialized = 1;
    if (!(S3_BShkbAnimationGraph & initialized))
    {
        S3_BShkbAnimationGraph |= initialized;
        BSFixedString_ctor_char(&StateExitPayloadNameSC, "Exit");
        atexit_atonexit(atexit_BSAnimationGraphEventUtils_QStateExitPayload_StateExitPayloadNameSC);
    }
    return &StateExitPayloadNameSC;
}
}   // namespace ns_BSAnimationGraphEventUtils_QStateExitPayload

// @f4 0x14161bb00
namespace ns_BShkbAnimationGraph_dtor {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;

struct Object
{
    void* m0;
    uint8_t pad8[0x8];
    unsigned char m10;
    uint8_t pad11[0x57];
    unsigned char m68;
    uint8_t pad69[0x57];
    unsigned char mc0;
    uint8_t padc1[0x57];
    unsigned char m118;
    uint8_t pad119[0x57];
    unsigned char m170;
    uint8_t pad171[0x57];
    unsigned char m1c8;
    uint8_t pad1c9[0xb7];
    Object2* m280;
    uint8_t pad288[0x18];
    unsigned char m2a0;
    uint8_t pad2a1[0x17];
    void* m2b8;
    uint8_t pad2c0[0x8];
    int m2c8;
    uint8_t pad2cc[0x4];
    void* m2d0;
    uint8_t pad2d8[0x8];
    int m2e0;
    uint8_t pad2e4[0x4];
    unsigned char m2e8;
    uint8_t pad2e9[0xf];
    unsigned char m2f8;
    uint8_t pad2f9[0x7];
    int m300;
    uint8_t pad304[0x4];
    void* m308;
    uint8_t pad310[0x10];
    int m320;
    uint8_t pad324[0x4];
    unsigned char m328;
    uint8_t pad329[0x37];
    unsigned char m360;
    uint8_t pad361[0x7];
    void* m368;
    uint8_t pad370[0x8];
    Object8* m378;
    uint8_t pad380[0x8];
    Object7* m388;
    Object3* m390;
    Object6* m398;
};

struct Object2
{
    uint8_t pad0[0xc];
    void* mc;
    uint8_t pad14[0x4];
    int m14;
};

struct Object3
{
    void* m0;
    unsigned char m8;
};

struct Object4
{
    uint8_t pad0[0x58];
    Object5* m58;
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2(void*, int);
};

struct Object6
{
    void* m0;
    unsigned char m8;
};

struct Object7
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Object8
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void* vf3();
    int m8;
    unsigned short ma;
};

struct Object9
{
    uint8_t pad0[0x22a00];
    uint32_t m22a00;
};

extern Object9* BSTSingletonSDMBase_pinstanceS;
extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char BSIRagdollDriver_vftable[];
extern unsigned char BShkbAnimationGraph_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_100;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
void BSResource_EntryQueue_Push_BGSAIWorldLocation_3(void*, void*);
void hkMemoryRouter_easyFree(void*, void*);
void BShkbAnimationGraph_KillNonTransControllers(void*);
void SetRagdollInterfaceOnCharacter_hkbCharacter_hkbRagdollInterface(void*, int);
void BSTArray_dtor_BShkbAnimationGraph_5(void*);
void BSTArray_BSFlattenedBoneRef_BSTArrayHeapAllocator_dtor(void*);
void BSTEventSource_BSActiveGraphIfInactiveEvent_dtor(void*);
void BSTEventSource_BSAnimationGraphEvent_dtor(void*);
void BSTEventSource_BSMovementDataChangedEvent_dtor(void*);
void BSTEventSource_BSSubGraphActivationUpdate_dtor(void*);
void BSTEventSource_BSTransformDeltaEvent_dtor(void*);
void BSTArray_hkRefPtr_hkbEventPayload_BSTSmallArrayHeapAllocator_8_Clear(void*, bool);
void BSBehaviorGraphSwapSingleton_ReleaseAllSubGraphs(void*, void*);
void hkbCharacter_dtor(void*);
void hkbCharacter_deactivate(void*, int);
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayHeapAllocator_dtor(void*);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void*);
void BSFixedString_dtor(void*);
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void*);

void* BShkbAnimationGraph_dtor(Object* apArg1)
{
    apArg1->m0 = BShkbAnimationGraph_vftable;
    if (apArg1->m378 != 0)
    {
        hkbCharacter_deactivate(&apArg1->m1c8, 0);
        if (apArg1->m280 != 0)
        {
            Object2* value2 = apArg1->m280;
            *(void**)((uint8_t*)value2 + 0xc) = 0;
            *(int*)((uint8_t*)value2 + 0x14) = 0;
        }
    }
    if (BSTSingletonSDMBase_pinstanceS_100 != 0)
    {
        BSBehaviorGraphSwapSingleton_ReleaseAllSubGraphs(BSTSingletonSDMBase_pinstanceS_100, apArg1);
    }
    void* value11 = apArg1->m390;
    if (apArg1->m390 != 0)
    {
        void* value8 = apArg1->m390;
        if (apArg1->m390->m8 != 0)
        {
            void* value4 = apArg1->m390;
            void* value5 = apArg1->m390->m0;
            Object4* result3 = (Object4*)TlsGetValue((unsigned long)hkMemoryRouter_s_memoryRouter);
            hkMemoryRouter_easyFree(result3->m58, value5);
            value8 = value4;
        }
        {
            Object4* result5 = (Object4*)TlsGetValue((unsigned long)hkMemoryRouter_s_memoryRouter);
            result5->m58->vf2(value8, 0x10);
        }
        value11 = value8;
    }
    if (apArg1->m398 != 0)
    {
        void* value16 = apArg1->m398;
        if (apArg1->m398->m8 != 0)
        {
            void* value12 = apArg1->m398;
            void* value13 = apArg1->m398->m0;
            Object4* result7 = (Object4*)TlsGetValue((unsigned long)hkMemoryRouter_s_memoryRouter);
            hkMemoryRouter_easyFree(result7->m58, value13);
            value16 = value12;
        }
        Object4* result9 = (Object4*)TlsGetValue((unsigned long)hkMemoryRouter_s_memoryRouter);
        result9->m58->vf2(value16, 0x10);
    }
    apArg1->m398 = 0;
    apArg1->m390 = 0;
    SetRagdollInterfaceOnCharacter_hkbCharacter_hkbRagdollInterface(&apArg1->m1c8, 0);
    BShkbAnimationGraph_KillNonTransControllers(apArg1);
    if (apArg1->m388 != 0)
    {
        Object7* value22 = apArg1->m388;
        long newRefCount22 = _InterlockedDecrement((long*)&apArg1->m388->m8);
        if (newRefCount22 == 0)
        {
            value22->vf1();
        }
    }
    if (apArg1->m378 != 0 && *(uint16_t*)((uint8_t*)apArg1->m378 + 0xa) != 0)
    {
        Object8* value24 = apArg1->m378;
        long* refCount = (long*)&value24->m8;
        long oldRefCount;
        long newRefCount;
        do
        {
            oldRefCount = *refCount;
            newRefCount = (oldRefCount & 0xffff0000) | ((oldRefCount - 1) & 0xffff);
        } while (_InterlockedCompareExchange(refCount, newRefCount, oldRefCount) != oldRefCount);
        if ((newRefCount & 0xffff) == 0)
        {
            value24->vf3();
        }
    }
    (&apArg1->m378)[0] = 0;
    void* handle = apArg1->m368;
    if (handle != 0)
    {
        Object9* value26 = BSTSingletonSDMBase_pinstanceS;
        unsigned char result15 = BSResource_EntryDBBaseUtil_ReleaseEntryAction(handle);
        if (result15 != 0)
        {
            const uint32_t& q = value26->m22a00 + 0x1f;
            uint64_t slot = q % 32;
            uint64_t offset = slot * 3;
            offset = offset + 0x44e0;
            BSResource_EntryQueue_Push_BGSAIWorldLocation_3((uint8_t*)value26 + offset * 8, handle);
        }
    }
    BSFixedString_dtor(&apArg1->m360);
    BSTArray_dtor_BShkbAnimationGraph_5((uint8_t*)apArg1 + 0x328);
    uint8_t* queue = (uint8_t*)apArg1 + 0x300;
    void* value35 = ((*(uint32_t*)queue & 0x80000000) != 0) ? (void*)(queue + 8) : *(void**)(queue + 8);
    if (value35 != 0)
    {
        BSTSmallArrayHeapAllocatorCore_Deallocate(queue);
        *(uint32_t*)(queue + 0x20) = 0;
    }
    BSTArrayBase_dtor(queue + 0x20);
    BSTArray_hkRefPtr_hkbEventPayload_BSTSmallArrayHeapAllocator_8_Clear(&apArg1->m2e8, true);
    BSTArrayBase_dtor(&apArg1->m2f8);
    if (apArg1->m2d0 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->m2d0);
        apArg1->m2e0 = 0;
    }
    BSTArrayBase_dtor(&apArg1->m2e0);
    BSTArrayHeapAllocator_dtor(&apArg1->m2d0);
    if (apArg1->m2b8 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->m2b8);
        apArg1->m2c8 = 0;
    }
    BSTArrayBase_dtor(&apArg1->m2c8);
    BSTArrayHeapAllocator_dtor(&apArg1->m2b8);
    BSTArray_BSFlattenedBoneRef_BSTArrayHeapAllocator_dtor(&apArg1->m2a0);
    hkbCharacter_dtor(&apArg1->m1c8);
    BSTEventSource_BSTransformDeltaEvent_dtor(&apArg1->m170);
    BSTEventSource_BSSubGraphActivationUpdate_dtor(&apArg1->m118);
    BSTEventSource_BSMovementDataChangedEvent_dtor(&apArg1->mc0);
    BSTEventSource_BSAnimationGraphEvent_dtor(&apArg1->m68);
    BSTEventSource_BSActiveGraphIfInactiveEvent_dtor(&apArg1->m10);
    apArg1->m0 = BSIRagdollDriver_vftable;
    return BSIRagdollDriver_vftable;
}
}   // namespace ns_BShkbAnimationGraph_dtor

// @f4 0x14161be00
namespace ns_BShkbAnimationGraph_GetVariableSlot {
// A Havok behavior variable value (one word).
class hkbVariableValue {
public:
    int m_value;
};

class hkbBehaviorGraph;

// src: RTTI and Havok variable value storage.
class hkbVariableValueSet : public hkReferencedObject {
public:
    hkArray<hkbVariableValue> m_wordVariableValues;
};

namespace BShkbUtils {
    // src: PC_PDB_2019 0x1417043a0
    hkbVariableValueSet* GetCurrentVariableSetFromGraph(hkbBehaviorGraph* graph);
}

namespace BSCRC32 {
    // src: PC_PDB_2019 0x141b10830
    void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int seed);
}

// src: reasoned names from the string-to-index scatter table.
class VariableIndexMap {
public:
    struct Entry {
        BSFixedString key;
        int index;
        const Entry* next;
    };

    bool GetAt(const BSFixedString& key, int& index) const
    {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<uintptr_t>(key.pData), 0);
        const Entry* result = nullptr;
        const Entry* entry = entries ? &entries[crc & (capacity - 1)] : nullptr;
        if (entry && entry->next) {
            const BSStringPool::Entry* keyData = key.pData;
            do {
                if (entry->key.pData == keyData) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
        const bool found = result != nullptr;
        if (found) {
            index = result->index;
        }
        return found;
    }

private:
    unsigned int mutationCount;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    const Entry* sentinel;
    void* allocator;
    Entry* entries;
};

namespace BShkbHkxDB {
    // src: RTTI. The loader and project metadata precede the variable index map.
    class ProjectDBData {
        std::aligned_storage<0x80, 8>::type projectMetadata;
    public:
        VariableIndexMap variableIndices;
    };
}

// Bases and members of BShkbAnimationGraph (layout from the 2019 PC symbols; unmodelled members are opaque storage).
class BSIRagdollDriver {
public:
    virtual ~BSIRagdollDriver();
};

struct BSIntrusiveRefCounted {
    unsigned int refCount;
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
struct BSMovementDataChangedEvent;
struct BSSubGraphActivationUpdate;
struct BSTransformDeltaEvent;
struct BSFlattenedBoneRef;
class BShkNonTransformController;
struct BSBoneLODSetting;

class BShkbAnimationGraph :
    public BSIRagdollDriver,
    public BSIntrusiveRefCounted,
    public BSTEventSource<BSActiveGraphIfInactiveEvent>,
    public BSTEventSource<BSAnimationGraphEvent>,
    public BSTEventSource<BSMovementDataChangedEvent>,
    public BSTEventSource<BSSubGraphActivationUpdate>,
    public BSTEventSource<BSTransformDeltaEvent> {
    std::aligned_storage<216, 8>::type CharacterInstance;
    BSTArray<BSFlattenedBoneRef, BSTArrayHeapAllocator> BoneMappingA;
    BSTArray<BShkNonTransformController*, BSTArrayHeapAllocator> NonTransControllerA;
    BSTArray<BSBoneLODSetting, BSTArrayHeapAllocator> BoneLODA;
    std::aligned_storage<24, 8>::type LoadedEventPayloadA;
    std::aligned_storage<40, 8>::type iStateQueueA;
    std::aligned_storage<40, 8>::type SpeedContourQueueA;
    float fInterpolationTimeOffsetA[2];
    BSSpinLock SwapDataLock;
    BSFixedString ProjectName;
    void* ProjectHandle;
    BShkbHkxDB::ProjectDBData* pProjectDBData;
    hkRefPtr<hkbBehaviorGraph> sphkbBehaviorGraph;

public:
    hkbVariableValue* GetVariableSlot(const BSFixedString& arVarName) const;
};

// src: PC_PDB_2019 0x14161be00
hkbVariableValue* BShkbAnimationGraph::GetVariableSlot(const BSFixedString& arVarName) const
{
    hkbVariableValue* slot = nullptr;
    hkbVariableValueSet* variables = BShkbUtils::GetCurrentVariableSetFromGraph(sphkbBehaviorGraph.val());
    int index;
    if (variables && pProjectDBData->variableIndices.GetAt(arVarName, index) &&
        index >= 0 && index < variables->m_wordVariableValues.getSize()) {
        slot = &variables->m_wordVariableValues[index];
    }
    return slot;
}
}   // namespace ns_BShkbAnimationGraph_GetVariableSlot

// @f4 0x14161bee0
namespace ns_BShkbAnimationGraph_VisitGraph {
struct Object;
class Arg1;

struct Member1c8_Object
{
	char data[0x1b0];
};

struct Object
{
	char pad00[0x1c8];
	Member1c8_Object k1c8;
	unsigned __int64 u378;
};

class Arg1
{

public:
	virtual void V0();
	virtual void V1(unsigned __int64);
};

void BSAnimGraphVisit_BShkbVisitor_SetCharacter(Arg1*, void*);

void BShkbAnimationGraph_VisitGraph(Object* apThis, Arg1* apArg1)
{
	BSAnimGraphVisit_BShkbVisitor_SetCharacter(apArg1, &apThis->k1c8);
	apArg1->V1(apThis->u378);
}
}   // namespace ns_BShkbAnimationGraph_VisitGraph

// @f4 0x14161bf20
namespace ns_BShkbAnimationGraph_PushiState {
struct StateMachine {
    uint64_t unk00;
};

struct PushedState {
    int key;
    uint32_t unk04;
    const StateMachine* machine;
    int stateId;
    uint32_t unk14;
};

union StateStorage {
    PushedState* data;
    PushedState inlineState;
};

struct PushedStateArray {
    uint32_t flags;
    uint32_t unk04;
    StateStorage storage;
    uint32_t count;
};

static __forceinline PushedState* stateData(PushedStateArray* array)
{
    return (array->flags & 0x80000000u) ? &array->storage.inlineState : array->storage.data;
}

struct Object {
    uint8_t unk00;
};

struct MovementEvent {
    uint32_t unk00;
};

struct Object2 {
    const char* text;
};

struct Graph {
    uint8_t unk00[0xc0];
    Object eventSource;
    uint8_t unkC1[0x23f];
    PushedStateArray pushedStates;
    uint8_t unk328[0x9b];
    uint8_t flag3c3;
};

extern Object2 StateIDVariableNameSC;

bool BSTArray_Insert_u_int_BSTTuple_int_BShkbAnimationGraph_PushediStateInfo(PushedStateArray* array, uint32_t index, const PushedState& value);
bool BShkbAnimationGraph_SetWordVariableImplHelper_int(Graph* graph, const Object2& name, int value);
void BSTEventSource_BSMovementDataChangedEvent_Notify(Object* source, const MovementEvent& event);

void BShkbAnimationGraph_PushiState(Graph* self, int stateId, int key, const StateMachine* machine)
{
    int low = 0;
    int previousStateId;
    if (self->pushedStates.count > 0)
        previousStateId = stateData(&self->pushedStates)[0].stateId;
    else
        previousStateId = 0;

    PushedStateArray* states = &self->pushedStates;

    PushedState entry;
    entry.machine = machine;
    int insertionIndex = -1;
    entry.key = key;
    entry.stateId = stateId;

    if (states->count == 0) {
        insertionIndex = low;
    } else {
        int high = (int)states->count - 1;
        while (low <= high) {
            if (insertionIndex != -1)
                break;
            int mid = low + ((high - low) >> 1);
            int midKey = stateData(states)[(uint32_t)mid].key;
            if (key >= midKey) {
                if (midKey < key)
                    high = mid - 1;
                else
                    insertionIndex = mid;
            } else {
                low = mid + 1;
            }
        }
    }
    if (insertionIndex == -1)
        insertionIndex = low;

    if (insertionIndex != -1)
        BSTArray_Insert_u_int_BSTTuple_int_BShkbAnimationGraph_PushediStateInfo(states, (uint32_t)insertionIndex, entry);

    if (self->pushedStates.count == 1 || previousStateId != stateData(states)[0].stateId) {
        int newStateId = stateData(states)[0].stateId;
        BShkbAnimationGraph_SetWordVariableImplHelper_int(self, StateIDVariableNameSC, newStateId);
        if (!self->flag3c3) {
            MovementEvent event;
            BSTEventSource_BSMovementDataChangedEvent_Notify(&self->eventSource, event);
        }
    }
}
}   // namespace ns_BShkbAnimationGraph_PushiState
