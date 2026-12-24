// Functions of game/ai/FaceEmotionalIdles in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <cstdint>
#include <string.h>

// @f4 0x1409c2340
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
uint32_t CatmullRomSplineEnd_float_InternalInstanceData_float(void* owner, LimitedValue* tracked, float delta)
{
    if (tracked->limit - (delta + tracked->value) >= 0.0f) {
        CatmullRomInterpolate(tracked->part, tracked->id, delta, owner);
        return 0;
    }
    return 1;
}
}   // namespace ns_CatmullRomSplineEnd

// @f4 0x1409c2390
namespace ns_CatmullRomSplineStartOrContinue {
enum StateTransitionResult {
    STATE_TRANSITION_CONTINUE = 0,
    STATE_TRANSITION_COMPLETE = 1
};

struct SplineData {
    uint32_t f00;
    float fCurrentTime;
    float fDuration;
};

struct InternalInstanceData {
    int iNumValues;
    int eState;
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
        CatmullRomInterpolate(arData.Spline, arData.iNumValues, afUpdateTime, apCurrentValues);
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
    StateTransitionResult eResult = STATE_TRANSITION_CONTINUE;
    float fRemainingTime = arData.Spline.fDuration - (afUpdateTime + arData.Spline.fCurrentTime);
    if (fRemainingTime >= 0.0f) {
        CatmullRomInterpolate(arData.Spline, arData.iNumValues, afUpdateTime, apCurrentValues);
    } else {
        PickNewTransition_InternalInstanceData(arData);
        switch (arData.eState) {
        case 6:
            eResult = CatmullRomSplineStartOrContinue(apCurrentValues, arData, -fRemainingTime);
            break;
        case 7:
            eResult = CatmullRomSplineEnd(apCurrentValues, arData, -fRemainingTime);
            break;
        default:
            eResult = STATE_TRANSITION_COMPLETE;
            break;
        }
    }
    return eResult;
}
}   // namespace ns_CatmullRomSplineStartOrContinue

// @f4 0x1409c24c0
namespace ns_RetrieveInternalHandle_void {
extern BSSpinLock ProtectInternalDataLock_2;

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
    GlobalLock() throw() { BSSpinLock_Lock(&ProtectInternalDataLock_2, 0); }
    ~GlobalLock() throw()
    {
        uint32_t expected = ProtectInternalDataLock_2.lockCount;
        uint32_t count = expected - 1;
        if (count == 0)
        {
            ProtectInternalDataLock_2.owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&ProtectInternalDataLock_2.lockCount, count, expected);
        }
        else
        {
            _InterlockedDecrement((long*)&ProtectInternalDataLock_2.lockCount);
        }
    }
};

uint32_t RetrieveInternalHandle_void()
{
    uint32_t index = 0xffffffff;
    {
        GlobalLock guard;
        uint32_t head = uiNextAvailable;
        if (head < 0x30)
        {
            index = head;
            uiNextAvailable = (uint32_t)pInternalDataA[head].head;
        }
    }
    if (index != 0xffffffff)
        pInternalDataA[index].head = -1;
    return index;
}
}   // namespace ns_RetrieveInternalHandle_void

// @f4 0x1409c2550
namespace ns_ReleaseInternalHandle_u_int {
struct Slot {
    uint32_t f[9];
};

extern "C" {
    extern BSSpinLock ProtectInternalDataLock_2;
    extern uint32_t uiNextAvailable;
    extern Slot pInternalDataA[];
}

void __fastcall ReleaseInternalHandle_u_int(uint32_t idx) {
    if (idx >= 0x30) {
        return;
    }
    ProtectInternalDataLock_2.Lock();
    pInternalDataA[idx].f[0] = uiNextAvailable;
    uiNextAvailable = idx;
    ProtectInternalDataLock_2.Unlock();
}
}   // namespace ns_ReleaseInternalHandle_u_int

// @f4 0x1409c27e0
namespace ns_FreeRawData {
extern "C" void MemoryManager_UpdateInitState(void* lock, void* arg);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void BSFixedString_dtor(void* self);

extern "C" void* pRawData_2;
extern "C" void* state_pStateNamesA;
extern "C" uint32_t state_uiNumStates;
extern "C" void* state_pStateDataA;
extern "C" void* state_pTransitionOffsetsPerStateA;
extern "C" void* state_pTransitionData;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

extern "C" void FreeRawData()
{
    void* rbx = pRawData_2;
    if (rbx == nullptr) {
        return;
    }
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rbx, false);
    void* rcx = state_pStateNamesA;
    pRawData_2 = nullptr;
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
}   // namespace ns_FreeRawData

// @f4 0x1409c28e0
namespace ns_FaceEmotionalIdles_ReplaceStateValues {
class BSFixedString {
public:
  const char *QString() const;
  const char *pData;
};

extern unsigned int state_uiNumStates;   // state count
extern BSFixedString *state_pStateNamesA; // state names
extern float *state_pStateDataA;         // state data, 54 floats per state

namespace FaceEmotionalIdles {
void ReplaceStateValues(const char *apStateName, float *afValues);
}

// src: PC_PDB_2019 0x1409c28e0
void FaceEmotionalIdles::ReplaceStateValues(const char *apStateName, float *afValues) {
  for (unsigned int i = 0; i < state_uiNumStates; ++i) {
    const BSFixedString *pName = &state_pStateNamesA[i];
    if (!strcmp(apStateName, pName->QString())) {
      memcpy(&state_pStateDataA[i * 54], afValues, 54 * sizeof(float));
      return;
    }
  }
}
}   // namespace ns_FaceEmotionalIdles_ReplaceStateValues

// @f4 0x1409c2a40
namespace ns_FaceEmotionalIdles_FillPhonemesAndModifiersFromStates {
class BSFixedString {
public:
  const char *QString() const;
  const char *pData;
};

enum SEX { SEX_MALE = 0, SEX_FEMALE = 1, SEX_COUNT = 2 };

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
  for (unsigned int i = 0; i < state_uiNumStates; ++i) {
    bool bFound = false;
    for (int iSex = 0; !bFound && iSex < SEX_COUNT; ++iSex) {
      for (unsigned int j = 0; !bFound && j < 43; ++j) {
        if (!strcmp(LIP_SYNC_pFXPhonemeNames[iSex][j], state_pStateNamesA[i].QString())) {
          LipSynchUtility_UpdateOldPhoneme(j, &state_pStateDataA[i * 54], (SEX)iSex);
          bFound = true;
        }
      }
      for (unsigned int j = 0; !bFound && j < 17; ++j) {
        if (!strcmp(LIP_SYNC_pFaceGenModifierText[iSex][j], state_pStateNamesA[i].QString())) {
          LipSynchUtility_UpdateOldModifier(j, &state_pStateDataA[i * 54], (SEX)iSex);
          bFound = true;
        }
      }
    }
  }
}
}   // namespace ns_FaceEmotionalIdles_FillPhonemesAndModifiersFromStates

// @f4 0x1409c2d90
namespace ns_BSFixedString_vector_deleting_dtor {
struct StringEntry;
struct FixedString
{
    StringEntry* entry;

    void* BSFixedString_vector_deleting_dtor(uint32_t flags);
};

struct StringArrayHeader
{
    int32_t count;
    uint32_t reserved;
};

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSFixedString_dtor(FixedString* string);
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

void* FixedString::BSFixedString_vector_deleting_dtor(uint32_t flags)
{
    if (flags & 2)
    {
        StringArrayHeader* header = reinterpret_cast<StringArrayHeader*>(this) - 1;
        int32_t count = header->count;
        FixedString* end = this + count;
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

// @f4 0x142a73bd0
namespace ns_init_ProtectInternalDataLock_FaceEmotionalIdles {
extern int ProtectInternalDataLock_uiLockCount_FaceEmotionalIdles;

void init_ProtectInternalDataLock_FaceEmotionalIdles()
{
    ProtectInternalDataLock_uiLockCount_FaceEmotionalIdles = 0;
}
}   // namespace ns_init_ProtectInternalDataLock_FaceEmotionalIdles
