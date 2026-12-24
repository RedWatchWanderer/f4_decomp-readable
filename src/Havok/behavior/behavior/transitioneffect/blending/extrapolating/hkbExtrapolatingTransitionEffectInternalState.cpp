// Functions of Havok/behavior/behavior/transitioneffect/blending/extrapolating/hkbExtrapolatingTransitionEffectInternalState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x141ed71e0
namespace ns_hkbExtrapolatingTransitionEffect_setInternalState {
extern void hkString_memCpy(void* dst, const void* src, int bytes);
struct hkbGeneratorSyncInfo {
    struct SyncPoint { int m_id; float m_time; };
    struct ActiveInterval { SyncPoint m_syncPoints[2]; float m_fraction; };
    SyncPoint m_syncPoints[16];
    float m_duration, m_localTime, m_playbackSpeed;
    char m_numSyncPoints;
    hkBool m_isCyclic, m_isMirrored, m_isAdditive;
    ActiveInterval m_activeInterval;
    float m_nativePlaybackSpeed;

    void copyFrom(const hkbGeneratorSyncInfo& from) {
        hkString_memCpy(this, &from, sizeof(*this));
        m_isMirrored = false;
    }
};
struct hkbGeneratorPartitionInfo {
    unsigned m_boneMask[8], m_partitionMask;
    short m_numBones, m_numMaxPartitions;
};
class hkbExtrapolatingTransitionEffectInternalState : public hkReferencedObject {
public:
    hkbGeneratorSyncInfo m_fromGeneratorSyncInfo;
    hkbGeneratorPartitionInfo m_fromGeneratorPartitionInfo;
    hkQsTransformf m_worldFromModel, m_motion;
    hkArray<hkQsTransformf> m_pose, m_additivePose;
    hkArray<float> m_boneWeights;
    float m_toGeneratorDuration;
    hkBool m_isFromGeneratorActive, m_gotPose, m_gotAdditivePose;
};
class hkbExtrapolatingTransitionEffect : public hkReferencedObject {
public:
    char transitionState[304];
    hkbGeneratorSyncInfo m_fromGeneratorSyncInfo;
    hkbGeneratorPartitionInfo m_fromGeneratorPartitionInfo;
    hkQsTransformf m_worldFromModel, m_motion;
    hkArray<hkQsTransformf> m_pose, m_additivePose;
    hkArray<float> m_boneWeights;
    float m_toGeneratorDuration;
    hkBool m_isFromGeneratorActive, m_gotPose, m_gotAdditivePose;
    virtual void getInternalState(hkReferencedObject& internalStateOut) const;
    virtual void setInternalState(const hkReferencedObject& internalStateIn);
};

// src: PC_PDB_2019 0x141ed71e0
void hkbExtrapolatingTransitionEffect::setInternalState(const hkReferencedObject& internalStateIn)
{
    const hkbExtrapolatingTransitionEffectInternalState& state = static_cast<const hkbExtrapolatingTransitionEffectInternalState&>(internalStateIn);
    m_fromGeneratorSyncInfo.copyFrom(state.m_fromGeneratorSyncInfo);
    m_fromGeneratorPartitionInfo = state.m_fromGeneratorPartitionInfo;
    m_worldFromModel = state.m_worldFromModel;
    m_motion = state.m_motion;
    m_pose = state.m_pose;
    m_additivePose = state.m_additivePose;
    m_boneWeights = state.m_boneWeights;
    m_toGeneratorDuration = state.m_toGeneratorDuration;
    m_isFromGeneratorActive = state.m_isFromGeneratorActive;
    m_gotPose = state.m_gotPose;
    m_gotAdditivePose = state.m_gotAdditivePose;
}
}   // namespace ns_hkbExtrapolatingTransitionEffect_setInternalState

// @f4 0x141ed75e0
namespace ns_hkbExtrapolatingTransitionEffectInternalState_ctor_void {
extern uint8_t hkbExtrapolatingTransitionEffectInternalState_vftable[];
extern void hkbGeneratorPartitionInfo_ctor_void(uint64_t);
extern void hkbGeneratorSyncInfo_ctor_void(uint64_t);

uint64_t * hkbExtrapolatingTransitionEffectInternalState_ctor(uint64_t *argument1)
{
  *(uint32_t *)(argument1 + 1) = 0xffff0001;
  *argument1 = reinterpret_cast<uint64_t>(hkbExtrapolatingTransitionEffectInternalState_vftable);
  hkbGeneratorSyncInfo_ctor_void((uint64_t)(argument1 + 2));
  hkbGeneratorPartitionInfo_ctor_void((uint64_t)(argument1 + 0x17));
  *(uint32_t *)((int64_t)argument1 + 0x14c) = 0x80000000;
  argument1[0x28] = 0;
  *(uint32_t *)(argument1 + 0x29) = 0;
  argument1[0x2a] = 0;
  *(uint32_t *)(argument1 + 0x2b) = 0;
  *(uint32_t *)((int64_t)argument1 + 0x15c) = 0x80000000;
  argument1[0x2c] = 0;
  *(uint32_t *)(argument1 + 0x2d) = 0;
  *(uint32_t *)((int64_t)argument1 + 0x16c) = 0x80000000;
  return argument1;
}
}   // namespace ns_hkbExtrapolatingTransitionEffectInternalState_ctor_void

// @f4 0x141ed7660
namespace ns_hkbExtrapolatingTransitionEffectInternalState_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkbExtrapolatingTransitionEffectInternalState_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkbExtrapolatingTransitionEffectInternalState_operator_new
