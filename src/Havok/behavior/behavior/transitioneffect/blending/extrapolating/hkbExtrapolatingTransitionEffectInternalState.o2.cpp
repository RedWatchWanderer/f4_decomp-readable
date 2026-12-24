// Functions of Havok/behavior/behavior/transitioneffect/blending/extrapolating/hkbExtrapolatingTransitionEffectInternalState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141ed6da0
namespace ns_hkbExtrapolatingTransitionEffect_createInternalState {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbExtrapolatingTransitionEffectInternalState_ctor(uint64_t);

void hkbExtrapolatingTransitionEffect_createInternalState(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x180));
  if (value1 == 0) {
    return;
  }
  hkbExtrapolatingTransitionEffectInternalState_ctor((uint64_t)(value1));
  return;
}
}   // namespace ns_hkbExtrapolatingTransitionEffect_createInternalState

// @f4 0x141ed6de0
namespace ns_hkbExtrapolatingTransitionEffect_getInternalState {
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

// src: PC_PDB_2019 0x141ed6de0
void hkbExtrapolatingTransitionEffect::getInternalState(hkReferencedObject& internalStateOut) const
{
    hkbExtrapolatingTransitionEffectInternalState& state = static_cast<hkbExtrapolatingTransitionEffectInternalState&>(internalStateOut);
    state.m_fromGeneratorSyncInfo.copyFrom(m_fromGeneratorSyncInfo);
    state.m_fromGeneratorPartitionInfo = m_fromGeneratorPartitionInfo;
    state.m_worldFromModel = m_worldFromModel;
    state.m_motion = m_motion;
    state.m_pose = m_pose;
    state.m_additivePose = m_additivePose;
    state.m_boneWeights = m_boneWeights;
    state.m_toGeneratorDuration = m_toGeneratorDuration;
    state.m_isFromGeneratorActive = m_isFromGeneratorActive;
    state.m_gotPose = m_gotPose;
    state.m_gotAdditivePose = m_gotAdditivePose;
}
}   // namespace ns_hkbExtrapolatingTransitionEffect_getInternalState
