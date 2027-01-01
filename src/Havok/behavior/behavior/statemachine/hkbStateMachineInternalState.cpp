// Functions of Havok/behavior/behavior/statemachine/hkbStateMachineInternalState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <new>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "shared/hkbEventBase.h"
#include "shared/hkbEvent.h"

// @f4 0x1419a34c0  Havok/behavior/behavior/statemachine/hkbStateMachineInternalState.cpp:16
namespace ns_hkbStateMachine_createInternalState {
// src: PC_PDB_2019 0x1419a34c0

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;






class hkbStateMachineInternalState : public hkReferencedObject
{
public:
    hkArray<unsigned char> m_transitionFlags;
    hkArray<unsigned char> m_wildcardTransitionFlags;
    hkArray<unsigned char> m_delayedTransitions;
    hkArray<unsigned char> m_activeTransitions;
    unsigned char m_pad[0x68 - 0x50];

    hkbStateMachineInternalState() {}
    virtual ~hkbStateMachineInternalState();
};

class hkbNode : public hkReferencedObject
{
};

class hkbGenerator : public hkbNode
{
};

class hkbStateMachine : public hkbGenerator
{
public:
    virtual hkReferencedObject* createInternalState();
};

hkReferencedObject* hkbStateMachine::createInternalState()
{
    return new hkbStateMachineInternalState();
}
}   // namespace ns_hkbStateMachine_createInternalState

// @f4 0x1419a3550  Havok/behavior/behavior/statemachine/hkbStateMachineInternalState.cpp:21
namespace ns_hkbStateMachine_getInternalState {
class hkbEventPayload;
class hkbNode;
class hkbNodeInternalStateInfo;
class hkbStateChooser;
class hkbTransitionEffect;



class hkbGenerator : public hkReferencedObject
{
    // Inherited node and generator data is not used by state capture.
    hkUint8 m_generatorData[0x78];
};

class hkbStateMachine : public hkbGenerator
{
public:
    struct TransitionInfoReference
    {
        hkInt16 m_fromStateIndex;
        hkInt16 m_transitionIndex;
        hkInt16 m_stateMachineId;
    };

    struct ActiveTransitionInfo
    {
        ~ActiveTransitionInfo();

        hkbTransitionEffect* m_transitionEffect;
        hkbNodeInternalStateInfo* m_transitionEffectInternalStateInfo;
        TransitionInfoReference m_transitionInfoReference;
        TransitionInfoReference m_transitionInfoReferenceForTE;
        int m_fromStateId;
        int m_toStateId;
        hkBool m_isReturnToPreviousState;
    };

    struct ProspectiveTransitionInfo
    {
        TransitionInfoReference m_transitionInfoReference;
        TransitionInfoReference m_transitionInfoReferenceForTE;
        int m_toStateId;
    };

    struct DelayedTransitionInfo
    {
        ProspectiveTransitionInfo m_delayedTransition;
        hkReal m_timeDelayed;
        hkBool m_isDelayedTransitionReturnToPreviousState;
        hkBool m_wasInAbutRangeLastFrame;
    };

    virtual ~hkbStateMachine();
    virtual void getInternalState(hkReferencedObject& stateOut) const;

private:
    class StateInfo;
    class TransitionInfoArray;

    hkbEvent m_eventToSendWhenStateOrTransitionChanges;
    hkbStateChooser* m_startStateIdSelector;
    int m_startStateId;
    int m_returnToPreviousStateEventId;
    int m_randomTransitionEventId;
    int m_transitionToNextHigherStateEventId;
    int m_transitionToNextLowerStateEventId;
    int m_syncVariableIndex;
    int m_currentStateId;
    hkBool m_wrapAroundStateId;
    hkInt8 m_maxSimultaneousTransitions;
    hkInt8 m_startStateMode;
    hkInt8 m_selfTransitionMode;
    hkBool m_isActive;
    hkArray<StateInfo*> m_states;
    TransitionInfoArray* m_wildcardTransitions;
    hkPointerMap<int, int>* m_stateIdToIndexMap;
    hkArray<ActiveTransitionInfo> m_activeTransitions;
    hkArray<hkUint8> m_transitionFlags;
    hkArray<hkUint8> m_wildcardTransitionFlags;
    hkArray<DelayedTransitionInfo> m_delayedTransitions;
    hkReal m_timeInState;
    hkReal m_lastLocalTime;
    int m_previousStateId;
    int m_nextStartStateIndexOverride;
    hkBool m_stateOrTransitionChanged;
    hkBool m_echoNextUpdate;
    hkBool m_hasEventlessWildcardTransitions;
    hkUint16 m_sCurrentStateIndexAndEntered;
};

class hkbStateMachineInternalState : public hkReferencedObject
{
public:
    virtual ~hkbStateMachineInternalState();

    hkArray<hkbStateMachine::ActiveTransitionInfo> m_activeTransitions;
    hkArray<hkUint8> m_transitionFlags;
    hkArray<hkUint8> m_wildcardTransitionFlags;
    hkArray<hkbStateMachine::DelayedTransitionInfo> m_delayedTransitions;
    hkReal m_timeInState;
    hkReal m_lastLocalTime;
    int m_currentStateId;
    int m_previousStateId;
    int m_nextStartStateIndexOverride;
    hkBool m_stateOrTransitionChanged;
    hkBool m_echoNextUpdate;
    hkBool m_hasEventlessWildcardTransitions;
};

static_assert(sizeof(hkbStateMachine::ActiveTransitionInfo) == 0x28, "Active transition layout");
static_assert(sizeof(hkbStateMachine::DelayedTransitionInfo) == 0x18, "Delayed transition layout");
static_assert(sizeof(hkbStateMachine) == 0x148, "State machine layout");
static_assert(sizeof(hkbStateMachineInternalState) == 0x68, "Internal state layout");

// src: shared Havok behavior symbol
void hkbStateMachine::getInternalState(hkReferencedObject& internalStateOut) const
{
    hkbStateMachineInternalState& state = static_cast<hkbStateMachineInternalState&>(internalStateOut);
    state.m_activeTransitions = m_activeTransitions;
    state.m_transitionFlags = m_transitionFlags;
    state.m_wildcardTransitionFlags = m_wildcardTransitionFlags;
    state.m_delayedTransitions = m_delayedTransitions;
    state.m_timeInState = m_timeInState;
    state.m_lastLocalTime = m_lastLocalTime;
    state.m_currentStateId = m_currentStateId;
    state.m_previousStateId = m_previousStateId;
    state.m_nextStartStateIndexOverride = m_nextStartStateIndexOverride;
    state.m_stateOrTransitionChanged = m_stateOrTransitionChanged;
    state.m_echoNextUpdate = m_echoNextUpdate;
    state.m_hasEventlessWildcardTransitions = m_hasEventlessWildcardTransitions;
}
}   // namespace ns_hkbStateMachine_getInternalState

// @f4 0x1419a3920  Havok/behavior/behavior/statemachine/hkbStateMachineInternalState.cpp:41
namespace ns_hkbStateMachine_setInternalState {
class hkbNodeInternalStateInfo;
class hkbTransitionEffect;

class hkbStateMachine : public hkReferencedObject
{
public:
    struct TransitionInfoReference
    {
        hkInt16 m_fromStateIndex;
        hkInt16 m_transitionIndex;
        hkInt16 m_stateMachineId;
    };

    struct ActiveTransitionInfo
    {
        ~ActiveTransitionInfo();

        hkbTransitionEffect* m_transitionEffect;
        hkbNodeInternalStateInfo* m_transitionEffectInternalStateInfo;
        TransitionInfoReference m_transitionInfoReference;
        TransitionInfoReference m_transitionInfoReferenceForTE;
        int m_fromStateId;
        int m_toStateId;
        hkBool m_isReturnToPreviousState;
    };

    struct ProspectiveTransitionInfo
    {
        TransitionInfoReference m_transitionInfoReference;
        TransitionInfoReference m_transitionInfoReferenceForTE;
        int m_toStateId;
    };

    struct DelayedTransitionInfo
    {
        ProspectiveTransitionInfo m_delayedTransition;
        hkReal m_timeDelayed;
        hkBool m_isDelayedTransitionReturnToPreviousState;
        hkBool m_wasInAbutRangeLastFrame;
    };

    virtual void setInternalState(const hkReferencedObject& internalState);

private:
    void setCurrentStateID(int stateId);

    // The generator and state-machine configuration precede the runtime state.
    hkUint8 m_generatorAndConfiguration[0xe0];
    hkArray<ActiveTransitionInfo> m_activeTransitions;
    hkArray<hkUint8> m_transitionFlags;
    hkArray<hkUint8> m_wildcardTransitionFlags;
    hkArray<DelayedTransitionInfo> m_delayedTransitions;
    hkReal m_timeInState;
    hkReal m_lastLocalTime;
    int m_previousStateId;
    int m_nextStartStateIndexOverride;
    hkBool m_stateOrTransitionChanged;
    hkBool m_echoNextUpdate;
    hkBool m_hasEventlessWildcardTransitions;
};

class hkbStateMachineInternalState : public hkReferencedObject
{
public:
    hkArray<hkbStateMachine::ActiveTransitionInfo> m_activeTransitions;
    hkArray<hkUint8> m_transitionFlags;
    hkArray<hkUint8> m_wildcardTransitionFlags;
    hkArray<hkbStateMachine::DelayedTransitionInfo> m_delayedTransitions;
    hkReal m_timeInState;
    hkReal m_lastLocalTime;
    int m_currentStateId;
    int m_previousStateId;
    int m_nextStartStateIndexOverride;
    hkBool m_stateOrTransitionChanged;
    hkBool m_echoNextUpdate;
    hkBool m_hasEventlessWildcardTransitions;
};

static_assert(sizeof(hkbStateMachine::ActiveTransitionInfo) == 0x28, "Active transition layout");
static_assert(sizeof(hkbStateMachine::DelayedTransitionInfo) == 0x18, "Delayed transition layout");

// src: PC_PDB_2019 0x1419a3920
void hkbStateMachine::setInternalState(const hkReferencedObject& internalStateIn)
{
    const hkbStateMachineInternalState& state = static_cast<const hkbStateMachineInternalState&>(internalStateIn);
    m_activeTransitions = state.m_activeTransitions;
    m_transitionFlags = state.m_transitionFlags;
    m_wildcardTransitionFlags = state.m_wildcardTransitionFlags;
    m_delayedTransitions = state.m_delayedTransitions;
    m_timeInState = state.m_timeInState;
    m_lastLocalTime = state.m_lastLocalTime;
    setCurrentStateID(state.m_currentStateId);
    m_previousStateId = state.m_previousStateId;
    m_nextStartStateIndexOverride = state.m_nextStartStateIndexOverride;
    m_stateOrTransitionChanged = state.m_stateOrTransitionChanged;
    m_echoNextUpdate = state.m_echoNextUpdate;
    m_hasEventlessWildcardTransitions = state.m_hasEventlessWildcardTransitions;
}
}   // namespace ns_hkbStateMachine_setInternalState

// @f4 0x1419a3f30  Havok/behavior/behavior/statemachine/hkbStateMachineInternalState.h:24
namespace ns_hkbStateMachineInternalState_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void blockAlloc(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkbStateMachineInternalState_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->blockAlloc(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbStateMachineInternalState_operator_new

// @f4 0x1419a3f60  Havok/behavior/behavior/statemachine/hkbStateMachineInternalState.h:24
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbStateMachineInternalState_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x1419a3fb0  Havok/common/base/container/array/hkarray.inl:583
template hkArray<unsigned char,hkContainerHeapAllocator>& hkArray<unsigned char, hkContainerHeapAllocator>::operator=(const hkArray<unsigned char,hkContainerHeapAllocator>&);

// @f4 0x1419a4050  Havok/common/base/container/array/hkarray.inl:583
namespace ns_hkArray_operator_assign_ActiveTransitionInfo {
class hkbStateMachine {
public:
  struct ActiveTransitionInfo {
    ~ActiveTransitionInfo();
    void *m_transitionEffect;
    void *m_transitionEffectInternalStateInfo;
    void *m_transitionInfoReference;
    void *m_transitionInfoReferenceForTE;
    int m_fromStateId;
    int m_toStateId;
  };
};

// src: PC_PDB_2019 0x1419a4050
hkArray<hkbStateMachine::ActiveTransitionInfo> &
copyActiveTransitionInfos(hkArray<hkbStateMachine::ActiveTransitionInfo> &dst,
                          const hkArray<hkbStateMachine::ActiveTransitionInfo> &a) {
  dst = a;
  return dst;
}
}   // namespace ns_hkArray_operator_assign_ActiveTransitionInfo

// @f4 0x1419a41c0  Havok/common/base/container/array/hkarray.inl:583
#pragma push_macro("s_alloc")
namespace ns_hkArray_operator_assign_DelayedTransitionInfo {
extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];
#define s_alloc hkContainerHeapAllocator_s_alloc

namespace hkbStateMachine { struct DelayedTransitionInfo { unsigned int m_data[6]; }; }

typedef hkArray<hkbStateMachine::DelayedTransitionInfo,hkContainerHeapAllocator> Arr;

// src: PC_PDB_2019 0x1419a41c0
Arr& hkArray_operator_assign_hkbStateMachine(Arr* self, Arr const& a)
{
	*self = a;
	return *self;
}
}   // namespace ns_hkArray_operator_assign_DelayedTransitionInfo
#pragma pop_macro("s_alloc")

// @f4 0x1419a42e0
namespace ns_hkbStateMachineInternalState_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbStateMachineInternalState_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void blockFree(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkbStateMachineInternalState_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x68 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->blockFree(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbStateMachineInternalState_scalar_deleting_dtor

// @f4 0x1419a4410  Havok/common/base/container/array/hkarray.inl:119
template hkArrayBase<unsigned char>& hkArrayBase<unsigned char>::copyFromArray(hkMemoryAllocator&, const hkArrayBase<unsigned char>&, hkTrait::TraitBool<1>);

// @f4 0x1419a44b0  Havok/common/base/container/array/hkarray.inl:137
namespace ns_hkArrayBase_hkbStateMachine_ActiveTransitionInfo_copyFromArray {
class hkbStateMachine {
public:
    struct ActiveTransitionInfo {
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        ~ActiveTransitionInfo();
    };
};
}   // namespace ns_hkArrayBase_hkbStateMachine_ActiveTransitionInfo_copyFromArray
template hkArrayBase<ns_hkArrayBase_hkbStateMachine_ActiveTransitionInfo_copyFromArray::hkbStateMachine::ActiveTransitionInfo>& hkArrayBase<ns_hkArrayBase_hkbStateMachine_ActiveTransitionInfo_copyFromArray::hkbStateMachine::ActiveTransitionInfo>::copyFromArray(hkMemoryAllocator&, const hkArrayBase<ns_hkArrayBase_hkbStateMachine_ActiveTransitionInfo_copyFromArray::hkbStateMachine::ActiveTransitionInfo>&, hkTrait::TraitBool<0>);

// @f4 0x1419a4610  Havok/common/base/container/array/hkarray.inl:137
namespace ns_hkArrayBase_hkbStateMachine_DelayedTransitionInfo_copyFromArray {
class hkbStateMachine {
public:
    struct DelayedTransitionInfo {
        uint32_t unk00;
        uint32_t unk04;
        uint32_t unk08;
        uint32_t unk0c;
        uint32_t unk10;
        uint32_t unk14;
    };
};
}   // namespace ns_hkArrayBase_hkbStateMachine_DelayedTransitionInfo_copyFromArray
template hkArrayBase<ns_hkArrayBase_hkbStateMachine_DelayedTransitionInfo_copyFromArray::hkbStateMachine::DelayedTransitionInfo>& hkArrayBase<ns_hkArrayBase_hkbStateMachine_DelayedTransitionInfo_copyFromArray::hkbStateMachine::DelayedTransitionInfo>::copyFromArray(hkMemoryAllocator&, const hkArrayBase<ns_hkArrayBase_hkbStateMachine_DelayedTransitionInfo_copyFromArray::hkbStateMachine::DelayedTransitionInfo>&, hkTrait::TraitBool<0>);
