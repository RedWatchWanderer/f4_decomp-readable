// Functions of game/ai/FaceEmotionalIdles in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include "BSFixedString.h"
#include <atomic>
#include <math.h>
#include <xmmintrin.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include <cstdint>
#include "SEX.h"
#include "MemoryManager.h"
#include "enums/NV_COOLER_ACTIVITY_LEVEL.h"
#include "layout/FaceEmotionalIdles_InstanceData.h"

// @f4 0x1409c1030  game/ai/FaceEmotionalIdles.cpp:628
struct Object
{
    Object* FaceEmotionalIdles_InstanceData_ctor();

    uint32_t uiInstanceHandle; // 0x00
};

// Constructor: sets the field at 0x0 to 0xffffffff.
Object* Object::FaceEmotionalIdles_InstanceData_ctor()
{
    uiInstanceHandle = 0xffffffff;
    return this;
}

// @f4 0x1409c1040  game/ai/FaceEmotionalIdles.cpp:630
namespace ns_FaceEmotionalIdles_InstanceData_dtor {
void ReleaseInternalHandle_uint(int index);

void FaceEmotionalIdles_InstanceData_dtor(layout::FaceEmotionalIdles_InstanceData* value)
{
    ReleaseInternalHandle_uint(value->uiInstanceHandle);
}
}   // namespace ns_FaceEmotionalIdles_InstanceData_dtor

// @f4 0x1409c1050  game/ai/FaceEmotionalIdles.cpp:636
namespace ns_FaceEmotionalIdles_InstanceData_ctor_2 {
// src: reasoned name. The fields this function touches.
struct InstanceData {
    uint32_t uiInstanceHandle;  // 0
};

// src: reasoned name. Takes the other's value and leaves -1 behind (a move constructor, written out).
InstanceData* FaceEmotionalIdles_InstanceData_ctor_2(InstanceData* record, InstanceData* arData)
{
    record->uiInstanceHandle = arData->uiInstanceHandle;
    arData->uiInstanceHandle = 0xFFFFFFFF;
    return record;
}
}   // namespace ns_FaceEmotionalIdles_InstanceData_ctor_2

// @f4 0x1409c1070  game/ai/FaceEmotionalIdles.cpp:642
namespace ns_FaceEmotionalIdles_InstanceData_operator_assign {
void ReleaseInternalHandle_uint(uint32_t handle);  // releases a handle

// src: reasoned name. A held handle (-1 when none).
struct FaceEmotionalIdles_InstanceData {
    uint32_t uiInstanceHandle;
};

// src: reasoned name (a move assignment, written out). Releases the current handle, takes the other's and leaves
// -1 behind; returns this one.
FaceEmotionalIdles_InstanceData* FaceEmotionalIdles_InstanceData_operator_assign(FaceEmotionalIdles_InstanceData* held, FaceEmotionalIdles_InstanceData* arData)
{
    ReleaseInternalHandle_uint(held->uiInstanceHandle);
    held->uiInstanceHandle = arData->uiInstanceHandle;
    arData->uiInstanceHandle = 0xFFFFFFFF;
    return held;
}
}   // namespace ns_FaceEmotionalIdles_InstanceData_operator_assign

// @f4 0x1409c10b0  game/ai/FaceEmotionalIdles.cpp:657
void ReleaseInternalHandle_uint(uint32_t id);  // releases the old id
uint32_t RetrieveInternalHandle_FaceEmotionalIdles();         // takes a new id

// src: reasoned name. Replaces the id with a fresh one; 0 on success, -1 when none was available.
int32_t FaceEmotionalIdles_RequestInstanceHandle(layout::FaceEmotionalIdles_InstanceData* id)
{
    ReleaseInternalHandle_uint(id->uiInstanceHandle);
    uint32_t uihandle = RetrieveInternalHandle_FaceEmotionalIdles();
    id->uiInstanceHandle = uihandle;
    return (uihandle != 0xffffffff) - 1;
}

// @f4 0x1409c10e0  game/ai/FaceEmotionalIdles.cpp:682
namespace ns_FaceEmotionalIdles_TransitionToState {
struct GraphState {
  unsigned uiCurrentState;
  unsigned stateData[8];
};
struct Transition {
  unsigned target;
  int operation;
  unsigned flags;
  unsigned arguments[1];
};
struct MemoryManager_AutoScrapBuffer {
  void *pPtr;
};
extern GraphState pInternalDataA[];
struct GraphTransitions {
  unsigned stride, count;
  const void **names;
  void *nameStorage;
  unsigned *offsets;
  char *records;
};
extern GraphTransitions state;
typedef void (*TransitionFn)(unsigned, const void *, GraphState *);
extern TransitionFn pEnterStatesA[8];
extern void MemoryManager_AutoScrapBuffer_ctor_uint64(MemoryManager_AutoScrapBuffer *, size_t, size_t);
extern void MemoryManager_AutoScrapBuffer_dtor(MemoryManager_AutoScrapBuffer *);
int FaceEmotionalIdles_TransitionToState(const BSFixedString &arState, const unsigned &stateIndex,
                  float afTransitionTime) {
  GraphTransitions &table = state;
  int result = -1;
  if (stateIndex != ~0u) {
    GraphState &realdata = pInternalDataA[stateIndex];
    result = -3;
    for (unsigned i = 0; i < table.count; ++i) {
      if (table.names[i] == arState.pData) {
        unsigned uigoalstate = i;
        i = table.count;
        unsigned active = realdata.uiCurrentState;
        if (active != uigoalstate) {
          char *begin;
          if (active == ~0u)
            begin = table.records;
          else
            begin = table.records + table.offsets[active] * table.stride;
          char *pstopAt;
          if (realdata.uiCurrentState == ~0u)
            pstopAt = table.records + table.offsets[0] * table.stride;
          else
            pstopAt = table.records + table.offsets[active + 1] * table.stride;
          for (char *cursor = begin; cursor < pstopAt; cursor += table.stride) {
            Transition *transition = reinterpret_cast<Transition *>(cursor);
            if (transition->target == uigoalstate &&
                static_cast<unsigned>(transition->operation) <= 7) {
              pEnterStatesA[transition->operation](
                  uigoalstate, transition->arguments, &realdata);
              cursor = pstopAt;
              result = 0;
            }
          }
          if (result) {
            MemoryManager_AutoScrapBuffer scratch;
            MemoryManager_AutoScrapBuffer_ctor_uint64(&scratch, table.stride, 8);
            *static_cast<float *>(scratch.pPtr) =
                afTransitionTime > 0.0f ? 1.0f / afTransitionTime : 60.0f;
            pEnterStatesA[0](uigoalstate, scratch.pPtr, &realdata);
            result = 0;
            MemoryManager_AutoScrapBuffer_dtor(&scratch);
          }
        } else
          result = 0;
      }
    }
  }
  return result;
}
}   // namespace ns_FaceEmotionalIdles_TransitionToState

// @f4 0x1409c1330  game/ai/FaceEmotionalIdles.cpp:871
namespace ns_FaceEmotionalIdles_GetValuesForState {
struct Record {
    uint32_t words[0x36];
};

extern uint32_t state_uiNumStates;
extern uint64_t* state_pStateNamesA;
extern uint32_t* state_pStateDataA;

bool FaceEmotionalIdles_GetValuesForState(BSFixedString* arState, Record* apInto)
{
    bool bresult = false;
    if (apInto) {
        for (uint32_t i = 0; i < state_uiNumStates; ++i) {
            if (state_pStateNamesA[i] == reinterpret_cast<uint64_t>(arState->pData)) {
                bresult = true;
                memcpy_s(apInto, sizeof(Record), state_pStateDataA + i * 0x36, sizeof(Record));
            }
        }
    }
    return bresult;
}
}   // namespace ns_FaceEmotionalIdles_GetValuesForState

// @f4 0x1409c1400  game/ai/FaceEmotionalIdles.cpp:740
namespace ns_FaceEmotionalIdles_TransitionForDialogue {
namespace BSStringPool
{
    struct Entry;
}

namespace MemoryManager
{
    // src: PC_PDB_2019 0x141b0ecc0
    class AutoScrapBuffer
    {
    public:
        void* pPtr; // src: reasoned from the buffer passed to the transition
    };
}

namespace FaceEmotionalIdles
{
    // src: PC_PDB_2019 0x1409c1400
    struct InstanceData
    {
        unsigned int uiInstanceHandle;
    };

    // src: PC_PDB_2019 0x1409c1400; enumerators named for their return conditions
    enum TransitionRequestResult
    {
        TransitionQueuedSuccessfully = 0,
        HandleIsInvalid = -1,
        NoDirectTransitionExists = -2,
        NoSuchState = -3
    };

    // src: reasoned from the fixed-size runtime storage selected by the instance handle
    typedef uint32_t InternalData[9];

    // src: reasoned from the two fields read before dispatching an action
    struct StateAction
    {
        unsigned int id;
        unsigned int kind;
    };

    // src: reasoned from the action kind selected for dialogue transitions
    enum { kDialogueAction = 3 };

    // src: reasoned from the adjacent action table pointers
    struct StateTable
    {
        unsigned int actionSize;
        unsigned int stateCount;
        BSFixedString* stateNames;
        const void* stateData;
        unsigned int* offsets;
        unsigned char* actions;
    };

    extern "C"
    {
        void MemoryManager_AutoScrapBuffer_ctor_uint64(MemoryManager::AutoScrapBuffer* buffer, size_t size, size_t alignment);
        void MemoryManager_AutoScrapBuffer_dtor(MemoryManager::AutoScrapBuffer* buffer);
        extern InternalData pInternalDataA[];
        extern StateTable state;
        extern void (*pEnterStatesA_3)(unsigned int actionID, void* parameters, InternalData* instance);
    }

    // src: PC_PDB_2019 0x1409c1400
    TransitionRequestResult TransitionForDialogue(const BSFixedString& arFromState, const InstanceData& arData,
                                                  float afTransitionTime)
    {
        TransitionRequestResult result = HandleIsInvalid;
        if (arData.uiInstanceHandle != static_cast<unsigned int>(-1))
        {
            InternalData* instance = &pInternalDataA[arData.uiInstanceHandle];
            result = NoSuchState;
            unsigned int i = 0;
            if (i < state.stateCount)
            {
                const float immediateRate = 60.0f;
                do
                {
                    if (state.stateNames[i].pData == arFromState.pData)
                    {
                        unsigned int first = state.offsets[i];
                        unsigned int next = state.offsets[i + 1];
                        result = NoDirectTransitionExists;
                        unsigned char* action = state.actions + first * state.actionSize;
                        unsigned char* pstopAt = state.actions + next * state.actionSize;
                        for (; action < pstopAt && result != TransitionQueuedSuccessfully; action += state.actionSize)
                        {
                            const StateAction& entry = *reinterpret_cast<const StateAction*>(action);
                            unsigned int actionID = entry.id;
                            if (entry.kind == kDialogueAction)
                            {
                                MemoryManager::AutoScrapBuffer buffer;
                                MemoryManager_AutoScrapBuffer_ctor_uint64(&buffer, state.actionSize, 8);
                                *static_cast<float*>(buffer.pPtr) =
                                    afTransitionTime > 0.0f ? 1.0f / afTransitionTime : immediateRate;
                                pEnterStatesA_3(actionID, buffer.pPtr, instance);
                                result = TransitionQueuedSuccessfully;
                                MemoryManager_AutoScrapBuffer_dtor(&buffer);
                            }
                        }
                        i = state.stateCount;
                    }
                } while (++i < state.stateCount);
            }
        }
        return result;
    }
}
}   // namespace ns_FaceEmotionalIdles_TransitionForDialogue

// @f4 0x1409c15c0  game/ai/FaceEmotionalIdles.cpp:666
namespace ns_FaceEmotionalIdles_UpdateInstance {
namespace FaceEmotionalIdles
{
    struct InstanceData
    {
        unsigned int uiInstanceHandle;
    };

    struct Instance
    {
        unsigned int uiCurrentState;
        unsigned int uiCurrentTactic;
        unsigned int pTransitionData[7];
    };

    typedef int (*StateUpdateFunc)(float* apCurrentValues, Instance& arInstance, float afDeltaTimeInSeconds);

    void UpdateInstance(float* apCurrentValues, InstanceData const& arData, float afDeltaTimeInSeconds);
}

extern FaceEmotionalIdles::Instance pInternalDataA[];
extern FaceEmotionalIdles::StateUpdateFunc pExecuteStatesA[8];
void PickNewTransition_InternalInstanceData(FaceEmotionalIdles::Instance& arInstance);

// src: PC_PDB_2019 0x1409c15c0
void FaceEmotionalIdles::UpdateInstance(float* apCurrentValues, InstanceData const& arData, float afDeltaTimeInSeconds)
{
    unsigned int uiinstanceIndex = arData.uiInstanceHandle;
    if (uiinstanceIndex != 0xFFFFFFFFu)
    {
        Instance& realdata = pInternalDataA[uiinstanceIndex];
        unsigned int uiState = realdata.uiCurrentTactic;
        if (uiState < 8)
        {
            if (pExecuteStatesA[uiState](apCurrentValues, realdata, afDeltaTimeInSeconds) == 1)
            {
                PickNewTransition_InternalInstanceData(realdata);
            }
        }
    }
}
}   // namespace ns_FaceEmotionalIdles_UpdateInstance

// @f4 0x1409c1640  game/ai/FaceEmotionalIdles.cpp:781
namespace ns_FaceEmotionalIdles_InitSDM {
// src: reasoned name. One 0x24-byte slot of a fixed table: its id first.
struct NumberedSlot {
    uint32_t id;  // 00
    char unk04[0x20];
};

extern NumberedSlot pInternalDataA[47];  // the table
extern int32_t pInternalDataA_47_uiCurrentState;           // the selected slot (-1 for none)
extern uint32_t uiNextAvailable;          // the used count

// src: reasoned name. Numbers the slots from one and clears the selection.
void FaceEmotionalIdles_InitSDM()
{
    for (uint32_t i = 0; i < 47; ++i) {
        pInternalDataA[i].id = i + 1;
    }
    pInternalDataA_47_uiCurrentState = -1;
    uiNextAvailable = 0;
}
}   // namespace ns_FaceEmotionalIdles_InitSDM

// @f4 0x1409c1680  game/ai/FaceEmotionalIdles.cpp:859
namespace ns_FaceEmotionalIdles_KillSDM {
void FreeRawData();

void FaceEmotionalIdles_KillSDM(void)
{
    FreeRawData();
    return;
}
}   // namespace ns_FaceEmotionalIdles_KillSDM

// @f4 0x1409c1690  game/ai/FaceEmotionalIdles.cpp:885
namespace ns_FaceEmotionalIdles_GetCurrentExpression {
// One slot of the shared face-morph pool: the row index the slot currently
// names, the slot kind, and the rest of the per-slot state.
struct MorphSlot {
    uint32_t nameIndex;
    uint32_t kind;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1C;
    uint32_t unk20;
};

extern MorphSlot pInternalDataA[];
extern uint32_t state_uiNumStates;
extern BSFixedString* state_pStateNamesA;

// The shared empty name, and the flag that records that it has been built.
extern BSFixedString BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern void atexit_BSFixedString_QEmptyString_empty();

void BSFixedString_ctor_char(BSFixedString* self, const char* name);
int atexit_atonexit(void (*destructor)());
BSFixedString* BSFixedString_QEmptyString();

// Resolves a pool slot index to the name the slot currently holds.
BSFixedString* FaceEmotionalIdles_GetCurrentExpression(layout::FaceEmotionalIdles_InstanceData* arData)
{
    if (arData->uiInstanceHandle != 0xFFFFFFFF) {
        uint32_t nameIndex = pInternalDataA[arData->uiInstanceHandle].nameIndex;
        if (nameIndex < state_uiNumStates)
            return &state_pStateNamesA[nameIndex];
        return BSFixedString_QEmptyString();
    }

    // The empty name is built once, the first time a slot has no index.
    uint32_t init = BSFixedString_QEmptyString_local_static_guard;
    if ((init & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard = init | 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
        atexit_atonexit(&atexit_BSFixedString_QEmptyString_empty);
    }
    return &BSFixedString_QEmptyString_empty;
}
}   // namespace ns_FaceEmotionalIdles_GetCurrentExpression

// @f4 0x1409c1720  game/ai/FaceEmotionalIdles.cpp:461
namespace ns_PickNewTransition {
// src: PC_PDB_2019 0x1409c1720
struct InternalInstanceData
{
    uint32_t uiCurrentState;
};

extern uint32_t state_2;
extern uint32_t* state_pTransitionOffsetsPerStateA;
extern uint8_t* state_pTransitionData;
typedef void (*EnterState)(int, uint8_t*, InternalInstanceData&);
extern EnterState pEnterStatesA[8];
namespace BSRandom { float Float0To1(); }

template <class T> static T Read(uint8_t*& cursor)
{
    T value = *reinterpret_cast<T*>(cursor);
    cursor += sizeof(T);
    return value;
}

// src: PC_PDB_2019 0x1409c1720
void PickNewTransition(InternalInstanceData& arData)
{
    uint8_t* pstopAt = state_pTransitionData + state_pTransitionOffsetsPerStateA[arData.uiCurrentState + 1] * state_2;
    float fval = BSRandom::Float0To1();
    for (uint8_t* pcurr = state_pTransitionData + state_pTransitionOffsetsPerStateA[arData.uiCurrentState] * state_2;
         pcurr < pstopAt; pcurr += state_2)
    {
        uint8_t* cursor = pcurr;
        int state = Read<int>(cursor);
        int handler = Read<int>(cursor);
        float threshold = Read<float>(cursor);
        if (threshold >= fval || pcurr + state_2 >= pstopAt)
        {
            if (static_cast<unsigned>(handler) <= 7)
            {
                pEnterStatesA[handler](state, cursor, arData);
                pcurr = pstopAt;
            }
        }
    }
}
}   // namespace ns_PickNewTransition

// @f4 0x1409c1800  game/ai/FaceEmotionalIdles.cpp:93
namespace ns_StartBlendInState {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
};

extern "C" void StartBlendInState(uint32_t auiState, uint32_t* apSourceTransitionData, TargetStruct* arData)
{
    arData->unk04 = 0;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    arData->unk08 = auiState;
    arData->unk0c = 0;
    arData->unk10 = *apSourceTransitionData;
}
}   // namespace ns_StartBlendInState

// @f4 0x1409c1a20  game/ai/FaceEmotionalIdles.cpp:163
namespace ns_BlendIn {
namespace
{
    enum StateTransitionResult
    {
        STATE_TRANSITION_NOT_DONE = 0,
        STATE_TRANSITION_DONE = 1
    };

    struct InternalInstanceData
    {
        unsigned int uiCurrentState;
        unsigned int uiCurrentTactic;
        unsigned char pTransitionData[28];
    };

    StateTransitionResult BlendInHelper(
        float* apCurrentValues,
        InternalInstanceData& arData,
        float afCurrentTime,
        float afTotalTimeInv,
        unsigned int auiTargetState,
        float afUpdateTime);

    // src: PC_PDB_2019 0x1409c1a20
    StateTransitionResult BlendIn(
        float* apCurrentValues,
        InternalInstanceData& arData,
        float afUpdateTime)
    {
        // Q14: sequential cursor over pTransitionData matches the game's r8d allocation for uiTargetState
        unsigned char* pCursor = arData.pTransitionData;
        const unsigned int uiTargetState = *reinterpret_cast<unsigned int*>(pCursor);
        pCursor += sizeof(unsigned int);
        float& rfCurrentTime = *reinterpret_cast<float*>(pCursor);
        pCursor += sizeof(float);
        const float ftotalTimeInv = *reinterpret_cast<float*>(pCursor);

        const float fCurrentTime = rfCurrentTime;
        rfCurrentTime += afUpdateTime;
        return BlendInHelper(
            apCurrentValues,
            arData,
            fCurrentTime,
            ftotalTimeInv,
            uiTargetState,
            afUpdateTime);
    }
}
}   // namespace ns_BlendIn

// @f4 0x1409c1a60  game/ai/FaceEmotionalIdles.cpp:175
namespace ns_StartSinusoidState {
namespace BSRandom { unsigned int UnsignedInt(); }
struct SinusoidState { unsigned int id; unsigned int elapsed; unsigned int frequency; float amplitude; };
struct InternalInstanceData { unsigned int unknown; unsigned int active; SinusoidState state; };
namespace
{
// src: PC_PDB_2019 0x1409c1a60
void StartSinusoidState(unsigned int auiState, void* apSourceTransitionData, InternalInstanceData& arData)
{
    arData.active = NVAPI_ACTIVE;
    unsigned int* ptransitionData = &arData.state.id;
    *ptransitionData++ = auiState;
    *ptransitionData++ = 0;
    *ptransitionData = *reinterpret_cast<unsigned int*>(apSourceTransitionData);
    float fvalue = reinterpret_cast<float*>(apSourceTransitionData)[1];
    if (BSRandom::UnsignedInt() & 1)
        fvalue = -fvalue;
    reinterpret_cast<float*>(ptransitionData)[1] = fvalue;
}
}
}   // namespace ns_StartSinusoidState

// @f4 0x1409c1ac0  game/ai/FaceEmotionalIdles.cpp:189
namespace ns_Sinusoid {
extern float* state_pStateDataA;
extern const float TWOPI_FaceEmotionalIdles; // TWOPI

namespace
{
    enum StateTransitionResult
    {
        STATE_TRANSITION_NOT_DONE = 0,
        STATE_TRANSITION_DONE = 1
    };

    struct InternalInstanceData
    {
        unsigned int uiCurrentState;
        unsigned int uiCurrentTactic;
        unsigned char pTransitionData[28];
    };

    // src: PC_PDB_2019 0x1409c1ac0
    StateTransitionResult Sinusoid(
        float* apCurrentValues,
        InternalInstanceData& arData,
        float afUpdateTime)
    {
        // Q14: sequential cursor over pTransitionData reading fCurrentTime by value while retaining its write pointer
        // preserves movss/addss operand order, xmm6 for ftotalTime, and the callee-saved register layout
        unsigned char* pCursor = arData.pTransitionData;
        const unsigned int uiTargetState = *reinterpret_cast<unsigned int*>(pCursor);
        pCursor += sizeof(unsigned int);
        float* const pfCurrentTime = reinterpret_cast<float*>(pCursor);
        const float fCurrentTime = *reinterpret_cast<float*>(pCursor);
        pCursor += sizeof(float);
        const float ftotalTime = *reinterpret_cast<float*>(pCursor);
        pCursor += sizeof(float);
        const float& rfAmplitude = *reinterpret_cast<float*>(pCursor);

        const float fNewTime = fCurrentTime + afUpdateTime;
        const float fSin = sinf((fNewTime / ftotalTime) * TWOPI_FaceEmotionalIdles);
        const float ffraction = fSin * rfAmplitude;
        *pfCurrentTime = fNewTime;
        const float* const ptargetStateValuesA = &state_pStateDataA[54 * uiTargetState];
        const StateTransitionResult result =
            fNewTime > ftotalTime ? STATE_TRANSITION_DONE : STATE_TRANSITION_NOT_DONE;

        float newvalues[54];
        if (result == STATE_TRANSITION_DONE)
        {
            arData.uiCurrentState = uiTargetState;
            memcpy_s(apCurrentValues, sizeof(newvalues), ptargetStateValuesA, sizeof(newvalues));
        }
        else
        {
            for (int i = 0; i < 54; ++i)
            {
                // Q14: separate multiply and add prevents /fp:fast from factoring into ptargetStateValuesA[i] * (ffraction + 1.0f)
                const float fDelta = ptargetStateValuesA[i] * ffraction;
                const float fValue = fDelta + ptargetStateValuesA[i];
                newvalues[i] = fValue > 1.0f ? 1.0f : (fValue > 0.0f ? fValue : 0.0f);
            }
            memcpy_s(apCurrentValues, sizeof(newvalues), newvalues, sizeof(newvalues));
        }

        return result;
    }
}
}   // namespace ns_Sinusoid

// @f4 0x1409c1cd0  game/ai/FaceEmotionalIdles.cpp:228
// Fills a message record: kind 2, the given id, no flags, and the value read from the pointer.
// src: reasoned name unknown; kept as the placeholder.

struct Message {
    uint32_t unk00;
    uint32_t kind;
    uint32_t id;
    uint32_t flags;
    uint32_t value;
};

void StartMaintainState(uint32_t auiState, const uint32_t* apSourceTransitionData, Message* arData)
{
    arData->kind = 2;
    arData->id = auiState;
    arData->flags = 0;
    arData->value = *apSourceTransitionData;
}

// @f4 0x1409c1d00  game/ai/FaceEmotionalIdles.cpp:237
namespace ns_Maintain {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dst, size_t dstSize, const void* src, size_t count);

extern unsigned __int64 state_pStateDataA;

namespace
{
    // src: PDB 1.10.155 (FaceEmotionalIdles.obj)
    struct InternalInstanceData {
        uint8_t pTransitionData[0x14]; // +0x00
    };
}

// `anonymous namespace'::Maintain  // src: PC_PDB_2019 0x1409c1d00
unsigned __int64 Maintain(void* apCurrentValues, InternalInstanceData& arData, float afUpdateTime)
{
    const int* pIndex = reinterpret_cast<const int*>(&arData.pTransitionData[8]);
    const float* pLimit = reinterpret_cast<const float*>(&arData.pTransitionData[0x10]);
    float* pCurrent = reinterpret_cast<float*>(&arData.pTransitionData[0xc]);
    int transitionIndex = 54 * *pIndex;
    float ftotalTime = *pLimit;
    float updated = afUpdateTime + *pCurrent;
    *pCurrent = updated;
    const uint32_t* states = reinterpret_cast<const uint32_t*>(static_cast<uintptr_t>(state_pStateDataA));
    memcpy_s(apCurrentValues, 0xd8, states + (unsigned __int64)(unsigned int)transitionIndex, 0xd8);
    return updated > ftotalTime;
}
}   // namespace ns_Maintain

// @f4 0x1409c1d60  game/ai/FaceEmotionalIdles.cpp:252
namespace ns_StartDialogueState {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
};

extern "C" void StartDialogueState(uint32_t auiState, uint32_t* apSourceTransitionData, TargetStruct* arData)
{
    arData->unk04 = 0;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    arData->unk08 = auiState;
    arData->unk0c = 0;
    arData->unk10 = *apSourceTransitionData;
    arData->unk04 = 3;
}
}   // namespace ns_StartDialogueState

// @f4 0x1409c1d90  game/ai/FaceEmotionalIdles.cpp:259

struct StartMaintainThenBlendState_Struct {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    float unk14;
};

extern "C" void StartMaintainThenBlendState(uint32_t auiState, uint32_t* apSourceTransitionData, StartMaintainThenBlendState_Struct* arData)
{
    arData->unk04 = 4;
    arData->unk08 = auiState;
    arData->unk0c = 0;
    arData->unk10 = apSourceTransitionData[0];
    float blendTime = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(apSourceTransitionData) + 4);
    if (blendTime >= 0.0f) {
        arData->unk14 = 1.0f / blendTime;
    } else {
        arData->unk14 = 60.0f;
    }
}

// @f4 0x1409c1de0  game/ai/FaceEmotionalIdles.cpp:274
namespace ns_MaintainThenBlend {
namespace
{
    enum StateTransitionResult
    {
        STATE_TRANSITION_NOT_DONE = 0,
        STATE_TRANSITION_DONE = 1
    };

    struct InternalInstanceData
    {
        unsigned int uiCurrentState;
        unsigned int uiCurrentTactic;
        unsigned char pTransitionData[28];
    };

    StateTransitionResult BlendInHelper(
        float* apCurrentValues,
        InternalInstanceData& arData,
        float afCurrentTime,
        float afTotalTimeInv,
        unsigned int auiTargetState,
        float afUpdateTime);

    // src: PC_PDB_2019 0x1409c1de0
    StateTransitionResult MaintainThenBlend(
        float* apCurrentValues,
        InternalInstanceData& arData,
        float afUpdateTime)
    {
        // Q14: sequential cursor over pTransitionData matches the game's r8d state temp and lea rbx, [rdx+0xc]
        unsigned char* pCursor = arData.pTransitionData;
        const unsigned int uiTargetState = *reinterpret_cast<unsigned int*>(pCursor);
        pCursor += sizeof(unsigned int);
        float& rfCurrentTime = *reinterpret_cast<float*>(pCursor);
        pCursor += sizeof(float);
        const float ftimeToMaintain = *reinterpret_cast<float*>(pCursor);
        pCursor += sizeof(float);

        const float fCurrentTime = rfCurrentTime;
        const float fnewtime = fCurrentTime + afUpdateTime;
        if (fCurrentTime > ftimeToMaintain)
        {
            const float fTotalTimeInv = *reinterpret_cast<float*>(pCursor);
            const StateTransitionResult result = BlendInHelper(
                apCurrentValues,
                arData,
                fCurrentTime - ftimeToMaintain,
                fTotalTimeInv,
                uiTargetState,
                afUpdateTime);
            rfCurrentTime = fnewtime;
            return result;
        }

        rfCurrentTime = fnewtime;
        return STATE_TRANSITION_NOT_DONE;
    }
}
}   // namespace ns_MaintainThenBlend

// @f4 0x1409c1e50  game/ai/FaceEmotionalIdles.cpp:297
namespace ns_EnterCatmullRomSplineStart {
// src: PC_PDB_2019 0x1409c1e50

namespace A0xe76c1dd7
{
    // Per-instance state of an emotional-idle animation instance. The whole
    // record is rewritten here one field at a time, so each field is pinned
    // where it lands.
    struct InternalInstanceData
    {
        unsigned int volatile uiState;        // 0x00
        int volatile iType;                   // 0x04
        float fValue;                         // 0x08
        int volatile iIndex;                  // 0x0c
        int volatile iAnimId;                 // 0x10
        int volatile iHandle;                 // 0x14
        unsigned int volatile uiPrevState;    // 0x18
        int volatile iLast;                   // 0x1c
    };
}

namespace
{
    // Transition data handed in for a Catmull-Rom spline start.
    struct CatmullRomSplineStartData
    {
        float fValue;   // 0x00
        int iAnimId;    // 0x04
        int iLast;      // 0x08
    };

    void EnterCatmullRomSplineStart(unsigned int auiState, void* apSourceTransitionData,
                                    A0xe76c1dd7::InternalInstanceData& arData)
    {
        CatmullRomSplineStartData* pStart = (CatmullRomSplineStartData*)apSourceTransitionData;

        arData.iType = 5;
        // The spline value is copied as a single scalar float.
        _mm_store_ss(&arData.fValue, _mm_load_ss(&pStart->fValue));
        arData.iIndex = 0;
        arData.iAnimId = pStart->iAnimId;
        arData.iHandle = -1;
        arData.uiPrevState = arData.uiState;
        arData.iLast = pStart->iLast;
        arData.uiState = auiState;
    }
}
}   // namespace ns_EnterCatmullRomSplineStart

// @f4 0x1409c1ea0  game/ai/FaceEmotionalIdles.cpp:315
struct Src
{
    float    m_f0;
    uint32_t m_u4;
    uint32_t m_u8;
};

struct Dst
{
    volatile uint32_t m_u0;
    uint32_t m_u4;
    uint32_t m_u8;
    uint32_t m_uc;
    float    m_f10;
    uint32_t m_u14;
    uint32_t m_u18;
    uint32_t m_u1c;
};

void EnterCatmullRomSplineContinue(uint32_t auiState, Src* apSourceTransitionData, Dst* arData)
{
    arData->m_u4 = 6;
    arData->m_uc = 0;
    _mm_store_ss(&arData->m_f10, _mm_load_ss(&apSourceTransitionData->m_f0));
    arData->m_u14 = apSourceTransitionData->m_u4;
    arData->m_u18 = arData->m_u0;
    arData->m_u1c = apSourceTransitionData->m_u8;
    arData->m_u0 = auiState;
}

// @f4 0x1409c1ee0  game/ai/FaceEmotionalIdles.cpp:332
namespace ns_EnterCatmullRomSplineEnd {
// src: PDB 1.10.155
struct InternalInstanceData
{
    unsigned int uiCurrentState;
    unsigned int uiCurrentTactic;
    unsigned __int8 pTransitionData[28];
};

// Enters the end of a Catmull-Rom spline segment: records the transition that
// brought the instance here and sets the new current state.
void EnterCatmullRomSplineEnd(unsigned int auiState, unsigned int *apSourceTransitionData,
                              InternalInstanceData *arData)  // src: PDB 1.10.155
{
    arData->uiCurrentTactic = 7;
    *(unsigned int *)&arData->pTransitionData[4] = 0;
    *(unsigned int *)&arData->pTransitionData[8] = apSourceTransitionData[0];
    *(unsigned int *)&arData->pTransitionData[12] = apSourceTransitionData[1];
    int iPreviousState = arData->uiCurrentState;
    *(unsigned int *)&arData->pTransitionData[16] = iPreviousState;
    memset(&arData->pTransitionData[20], 0xFF, sizeof(unsigned int));
    arData->uiCurrentState = auiState;
}
}   // namespace ns_EnterCatmullRomSplineEnd

// @f4 0x1409c1f20  game/ai/FaceEmotionalIdles.cpp:351
namespace ns_CatmullRomInterpolate {
union ChannelValue {
    float scalar;
    unsigned frame;
};
extern float *state_pStateDataA;

void CatmullRomInterpolate(ChannelValue *channel, unsigned end, float delta, float *apResult) {
    const ChannelValue &tension = *channel++;
    const float s = tension.scalar;
    ChannelValue &pcurrTime = *channel++;
    const float time = pcurrTime.scalar;
    const float duration = (channel++)->scalar;
    unsigned uiP0 = (channel++)->frame;
    unsigned start = (channel++)->frame;
    unsigned uiP3 = channel->frame;

    const float negative = -s;
    const float t = (time + delta) / duration;
    const float tp2 = t * t;
    const float twice = 2.0f * s;
    const float tangent = tension.scalar * t;
    const float tp3 = tp2 * t;
    float i0 = negative * tp3 + twice * tp2 - tangent;
    float i1 = (2.0f - s) * tp3 + (s - 3.0f) * tp2 + 1.0f;
    float i2 = (s - 2.0f) * tp3 + (3.0f - twice) * tp2 + tangent;
    float i3 = tension.scalar * tp3 - tension.scalar * tp2;

    if (uiP0 == ~0u) {
        uiP0 = end;
        i0 = -i0;
    } else if (uiP3 == ~0u) {
        uiP3 = start;
        i3 = -i3;
    }

    const float *frames = state_pStateDataA;
    const float *pp0 = frames + 54 * uiP0;
    const float *pp1 = frames + 54 * start;
    const float *pp2 = frames + 54 * end;
    const float *d = frames + 54 * uiP3;
    for (unsigned i = 0; i < 54; ++i)
        *apResult++ = i0 * *pp0++ + i1 * *pp1++ + i2 * *pp2++ + i3 * *d++;
    pcurrTime.scalar = time + delta;
}
}   // namespace ns_CatmullRomInterpolate

// @f4 0x1409c2340  game/ai/FaceEmotionalIdles.cpp:411
namespace ns_CatmullRomSplineEnd {
// src: reasoned name. A tracked value: an id, a part at +8, the value at +0xc and a limit at +0x10.
struct LimitedValue {
    uint32_t id;    // 00
    char unk04[4];
    char part[4];   // 08
    float value;    // 0C
    float limit;    // 10
};

void CatmullRomInterpolate(void* part, uint32_t id, float delta, void* owner);  // applies the change

// src: reasoned name. Applies the delta when it stays within the limit (0); otherwise 1.
uint32_t CatmullRomSplineEnd_float_InternalInstanceData(void* apCurrentValues, LimitedValue* arData, float afUpdateTime)
{
    if (arData->limit - (afUpdateTime + arData->value) >= 0.0f) {
        CatmullRomInterpolate(arData->part, arData->id, afUpdateTime, apCurrentValues);
        return 0;
    }
    return 1;
}
}   // namespace ns_CatmullRomSplineEnd

// @f4 0x1409c2390  game/ai/FaceEmotionalIdles.cpp:424
namespace ns_CatmullRomSplineStartOrContinue {
enum StateTransitionResult {
    STATE_TRANSITION_CONTINUE = 0,
    STATE_TRANSITION_COMPLETE = 1
};

struct SplineData {
    uint32_t fNumTiles;
    float fCurrentTime;
    float fDuration;
};

struct InternalInstanceData {
    int uiCurrentState;
    int uiCurrentTactic;
    SplineData Spline;
};

extern void PickNewTransition_InternalInstanceData(InternalInstanceData& arData);
extern void CatmullRomInterpolate(SplineData& arSpline, int aiNumValues, float afUpdateTime, float* apCurrentValues);

static StateTransitionResult CatmullRomSplineEnd(
    float* apCurrentValues,
    InternalInstanceData& arData,
    float afUpdateTime)
{
    StateTransitionResult eResult = STATE_TRANSITION_CONTINUE;
    if (arData.Spline.fDuration - (afUpdateTime + arData.Spline.fCurrentTime) >= 0.0f) {
        CatmullRomInterpolate(arData.Spline, arData.uiCurrentState, afUpdateTime, apCurrentValues);
    } else {
        eResult = STATE_TRANSITION_COMPLETE;
    }
    return eResult;
}

// src: PC_PDB_2019 0x1409c2390
StateTransitionResult CatmullRomSplineStartOrContinue(
    float* apCurrentValues,
    InternalInstanceData& arData,
    float afUpdateTime)
{
    StateTransitionResult result = STATE_TRANSITION_CONTINUE;
    float ftimeLeft = arData.Spline.fDuration - (afUpdateTime + arData.Spline.fCurrentTime);
    if (ftimeLeft >= 0.0f) {
        CatmullRomInterpolate(arData.Spline, arData.uiCurrentState, afUpdateTime, apCurrentValues);
    } else {
        PickNewTransition_InternalInstanceData(arData);
        switch (arData.uiCurrentTactic) {
        case 6:
            result = CatmullRomSplineStartOrContinue(apCurrentValues, arData, -ftimeLeft);
            break;
        case 7:
            result = CatmullRomSplineEnd(apCurrentValues, arData, -ftimeLeft);
            break;
        default:
            result = STATE_TRANSITION_COMPLETE;
            break;
        }
    }
    return result;
}
}   // namespace ns_CatmullRomSplineStartOrContinue

// @f4 0x1409c24c0  game/ai/FaceEmotionalIdles.cpp:507
namespace ns_RetrieveInternalHandle_FaceEmotionalIdles {
extern BSSpinLock ProtectInternalDataLock;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

#pragma pack(push,4)
struct PoolEntry
{
    int64_t head;                     // 0x00
    char pad08[0x24 - 8];
};
#pragma pack(pop)

extern uint32_t uiNextAvailable;
extern PoolEntry pInternalDataA[0x30];

struct GlobalLock
{
    GlobalLock() throw() { BSSpinLock_Lock(&ProtectInternalDataLock, 0); }
    ~GlobalLock() throw()
    {
        uint32_t expected = ProtectInternalDataLock.lockCount;
        uint32_t count = expected - 1;
        if (count == 0)
        {
            ProtectInternalDataLock.owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&ProtectInternalDataLock.lockCount, count, expected);
        }
        else
        {
            _InterlockedDecrement((long*)&ProtectInternalDataLock.lockCount);
        }
    }
};

uint32_t RetrieveInternalHandle_FaceEmotionalIdles()
{
    uint32_t uiresult = 0xffffffff;
    {
        GlobalLock guard;
        uint32_t head = uiNextAvailable;
        if (head < 0x30)
        {
            uiresult = head;
            uiNextAvailable = (uint32_t)pInternalDataA[head].head;
        }
    }
    if (uiresult != 0xffffffff)
        pInternalDataA[uiresult].head = -1;
    return uiresult;
}
}   // namespace ns_RetrieveInternalHandle_FaceEmotionalIdles

// @f4 0x1409c2550  game/ai/FaceEmotionalIdles.cpp:539
namespace ns_ReleaseInternalHandle_uint {
struct Slot {
    uint32_t f[9];
};

extern "C" {
    extern BSSpinLock ProtectInternalDataLock;
    extern uint32_t uiNextAvailable;
    extern Slot pInternalDataA[];
}

void __fastcall ReleaseInternalHandle_uint(uint32_t auiHandle) {
    if (auiHandle >= 0x30) {
        return;
    }
    ProtectInternalDataLock.Lock();
    pInternalDataA[auiHandle].f[0] = uiNextAvailable;
    uiNextAvailable = auiHandle;
    ProtectInternalDataLock.Unlock();
}
}   // namespace ns_ReleaseInternalHandle_uint

// @f4 0x1409c27e0  game/ai/FaceEmotionalIdles.cpp:612
extern "C" void MemoryManager_UpdateInitState(void* lock, void* arg);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void BSFixedString_dtor(void* self);

extern "C" void* pRawData;
extern "C" void* state_pStateNamesA;
extern "C" uint32_t state_uiNumStates;
extern "C" void* state_pStateDataA;
extern "C" void* state_pTransitionOffsetsPerStateA;
extern "C" void* state_pTransitionData;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

extern "C" void FreeRawData()
{
    void* rbx = pRawData;
    if (rbx == nullptr) {
        return;
    }
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rbx, false);
    void* rcx = state_pStateNamesA;
    pRawData = nullptr;
    if (rcx != nullptr) {
        int32_t rdi = *reinterpret_cast<int32_t*>(reinterpret_cast<uint8_t*>(rcx) - 8);
        uint8_t* rsi = reinterpret_cast<uint8_t*>(rcx) - 8;
        uint8_t* rbx2 = reinterpret_cast<uint8_t*>(rcx) + static_cast<int64_t>(rdi) * 8;
        --rdi;
        if (rdi >= 0) {
            do {
                rbx2 -= 8;
                BSFixedString_dtor(rbx2);
                --rdi;
            } while (rdi >= 0);
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rsi, false);
    }
    state_uiNumStates = 0;
    state_pStateNamesA = nullptr;
    state_pStateDataA = nullptr;
    state_pTransitionOffsetsPerStateA = nullptr;
    state_pTransitionData = nullptr;
}

// @f4 0x1409c28e0  game/ai/FaceEmotionalIdles.cpp:788
namespace ns_FaceEmotionalIdles_ReplaceStateValues {
extern unsigned int state_uiNumStates;   // state count
extern BSFixedString *state_pStateNamesA; // state names
extern float *state_pStateDataA;         // state data, 54 floats per state

namespace FaceEmotionalIdles {
void ReplaceStateValues(const char *apStateName, float *afValues);
}

// src: PC_PDB_2019 0x1409c28e0
void FaceEmotionalIdles::ReplaceStateValues(const char *apStateName, float *afValues) {
  for (unsigned int uistate = 0; uistate < state_uiNumStates; ++uistate) {
    const BSFixedString *pName = &state_pStateNamesA[uistate];
    if (!strcmp(apStateName, pName->QString())) {
      memcpy(&state_pStateDataA[uistate * 54], afValues, 54 * sizeof(float));
      return;
    }
  }
}
}   // namespace ns_FaceEmotionalIdles_ReplaceStateValues

// @f4 0x1409c2a40  game/ai/FaceEmotionalIdles.cpp:800
namespace ns_FaceEmotionalIdles_FillPhonemesAndModifiersFromStates {

extern void LipSynchUtility_UpdateOldPhoneme(unsigned int auiPhoneme, const float *apData,
                          SEX aeSex); // LipSynchUtility::UpdateOldPhoneme
extern void LipSynchUtility_UpdateOldModifier(unsigned int auiModifier, const float *apData,
                          SEX aeSex); // LipSynchUtility::UpdateOldModifier

extern unsigned int state_uiNumStates;   // state count
extern BSFixedString *state_pStateNamesA; // state names
extern float *state_pStateDataA;         // state data, 54 floats per state
extern const char *LIP_SYNC_pFXPhonemeNames[SEX_COUNT][43]; // phoneme names
extern const char *LIP_SYNC_pFaceGenModifierText[SEX_COUNT][17]; // modifier names

namespace FaceEmotionalIdles {
void FillPhonemesAndModifiersFromStates();
}

// src: PC_PDB_2019 0x1409c2a40
void FaceEmotionalIdles::FillPhonemesAndModifiersFromStates() {
  for (unsigned int uistate = 0; uistate < state_uiNumStates; ++uistate) {
    bool bfound = false;
    for (int esex = 0; !bfound && esex < SEX_COUNT; ++esex) {
      for (unsigned int i = 0; !bfound && i < 43; ++i) {
        if (!strcmp(LIP_SYNC_pFXPhonemeNames[esex][i], state_pStateNamesA[uistate].QString())) {
          LipSynchUtility_UpdateOldPhoneme(i, &state_pStateDataA[uistate * 54], (SEX)esex);
          bfound = true;
        }
      }
      for (unsigned int i = 0; !bfound && i < 17; ++i) {
        if (!strcmp(LIP_SYNC_pFaceGenModifierText[esex][i], state_pStateNamesA[uistate].QString())) {
          LipSynchUtility_UpdateOldModifier(i, &state_pStateDataA[uistate * 54], (SEX)esex);
          bfound = true;
        }
      }
    }
  }
}
}   // namespace ns_FaceEmotionalIdles_FillPhonemesAndModifiersFromStates

// @f4 0x1409c2d90
namespace ns_BSFixedString_vector_deleting_dtor {
struct StringEntry;
struct BSFixedString
{
    StringEntry* pData;

    void* BSFixedString_vector_deleting_dtor(uint32_t flags);
};

struct StringArrayHeader
{
    int32_t count;
    uint32_t reserved;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSFixedString_dtor(BSFixedString* string);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

inline void FreeStringStorage(void* allocation)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, allocation, false);
}

void* BSFixedString::BSFixedString_vector_deleting_dtor(uint32_t flags)
{
    if (flags & 2)
    {
        StringArrayHeader* header = reinterpret_cast<StringArrayHeader*>(this) - 1;
        int32_t count = header->count;
        BSFixedString* end = this + count;
        while (--count >= 0)
        {
            BSFixedString_dtor(--end);
        }
        if (flags & 1)
        {
            FreeStringStorage(header);
        }
        return header;
    }

    BSFixedString_dtor(this);
    if (flags & 1)
    {
        FreeStringStorage(this);
    }
    return this;
}
}   // namespace ns_BSFixedString_vector_deleting_dtor

// @f4 0x142a73bd0  game/ai/FaceEmotionalIdles.cpp:487
extern int ProtectInternalDataLock_uiLockCount_FaceEmotionalIdles;

void init_ProtectInternalDataLock_FaceEmotionalIdles()
{
    ProtectInternalDataLock_uiLockCount_FaceEmotionalIdles = 0;
}
