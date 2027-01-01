// Functions of shared/camera/TESCameraState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "NiMatrix3.h"
#include "shared/NiQuaternion.h"

// @f4 0x14082eba0  shared/camera/TESCameraState.cpp:19
struct TESCameraState;
struct TransformSourceDispatch
{
    void (*destroy)(TESCameraState* source, uint32_t flags);
    void (*operations[11])();
    void (*GetOrientation)(TESCameraState* source, float* orientation);
    void (*GetPosition)(TESCameraState* source, float* position);
};

struct TESCameraState
{
    const TransformSourceDispatch* dispatch;
    uint64_t objectState;
    volatile long uiRefCount;
};

struct TransformSourcePtr
{
    TESCameraState* pPtr;

    void Assign(TESCameraState* replacement)
    {
        TESCameraState* previous = pPtr;
        if (replacement != previous)
        {
            if (replacement)
            {
                _InterlockedIncrement(&replacement->uiRefCount);
            }
            pPtr = replacement;
            if (previous && !_InterlockedDecrement(&previous->uiRefCount))
            {
                previous->dispatch->destroy(previous, 1);
            }
        }
    }
};

struct TransformFollower
{
    uint8_t controllerState[0x38];
    float orientation[7];
    float EndTranslation[3];
    uint64_t uiStartTime;
    float fDuration;
    uint8_t trackingState[0x14];
    TransformSourcePtr spTargetState;

    void TransitionState_SetTarget(const TransformSourcePtr& replacement, float weight);
};

void TransformFollower::TransitionState_SetTarget(const TransformSourcePtr& aspTargetState, float afDuration)
{
    spTargetState.Assign(aspTargetState.pPtr);
    if (spTargetState.pPtr)
    {
        spTargetState.pPtr->dispatch->GetOrientation(spTargetState.pPtr, orientation);
        spTargetState.pPtr->dispatch->GetPosition(spTargetState.pPtr, EndTranslation);
    }
    fDuration = afDuration;
}

// @f4 0x14082ef50  shared/camera/TESCameraState.cpp:33
class TransitionState;
class TransitionState {
public:
    static void CorrectQuaternion(NiQuaternion &, NiQuaternion const &);
protected:
    virtual void Begin();
};

extern uint64_t appTimer_uiLastTime;
bool TESCamera_GetCameraRoot(uint8_t *, uint8_t *);

inline uint32_t decref_16(int64_t * v1, int64_t * home_10)
{
    uint32_t count = _InterlockedDecrement((long *)&*v1);
    if (count == 0) {
        (*(void (**)(int64_t *))(*home_10 + 8))(home_10);
    }
    return count;
}

// src: PC_PDB_2019 0x14082ef50
void TransitionState::Begin()
{
    uint8_t *self = (uint8_t *)this;
    int64_t *v1;
    bool cameraRoot;
    int64_t *spcameraRoot;

    spcameraRoot = (int64_t *)0x0;
    cameraRoot = TESCamera_GetCameraRoot(*(uint8_t **)(self + 0x18),(uint8_t *)&spcameraRoot);
    if (cameraRoot) {
        ((NiQuaternion *)((uint8_t *)(self + 0x28)))->FromRotation(*(NiMatrix3 const *)((uint8_t *)(spcameraRoot + 6)));
        TransitionState::CorrectQuaternion(*(NiQuaternion *)((uint8_t *)(self + 0x28)), *(NiQuaternion const *)((uint8_t *)(self + 0x38)));
        *(int *)(self + 0x48) = (int)spcameraRoot[0x14];
        *(uint32_t *)(self + 0x4c) = *(uint32_t *)((int64_t)spcameraRoot + 0xa4);
        *(int *)(self + 0x50) = (int)spcameraRoot[0x15];
        *(uint64_t *)(self + 0x60) = appTimer_uiLastTime;
    }
    if (spcameraRoot != (int64_t *)0x0) {
        v1 = spcameraRoot + 1;
        decref_16(v1, spcameraRoot);
    }
    return;
}

// @f4 0x14082eff0  bssystem/BSTSmartPointer.h:194
struct RefCounted {
    virtual ~RefCounted();
    uint8_t unk08[8];
    volatile long uiRefCount;
};

extern "C" RefCounted** BSTSmartPointer_operator_assign_TESCameraState(RefCounted** self, RefCounted** aRhs)
{
    RefCounted* incoming = *aRhs;
    RefCounted* current = *self;
    if (incoming != current) {
        if (incoming != nullptr) {
            _InterlockedIncrement(&incoming->uiRefCount);
        }
        *self = incoming;
        if (current != nullptr) {
            if (_InterlockedDecrement(&current->uiRefCount) == 0) {
                delete current;
            }
        }
    }
    return self;
}
