// Functions of Havok/behavior/behavior/transitioneffect/blending/extrapolating/hkbExtrapolatingTransitionEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "fields/hkbExtrapolatingTransitionEffect.h"

// @f4 0x141ed5770
namespace ns_hkbExtrapolatingTransitionEffect_getChildren {
class hkbNode;
class hkbGenerator;
struct hkbGeneratorSyncInfo;

struct hkbNodeChildInfo {
    hkbNodeChildInfo()
        : m_node(0)
        , m_syncInfo(0)
        , m_ignoreEvents(false)
        , m_syncToParent(false)
        , m_ignorePose(false)
        , m_pad13(false)
    {}

    hkbNode* m_node;
    hkbGeneratorSyncInfo* m_syncInfo;
    bool m_ignoreEvents;
    bool m_syncToParent;
    bool m_ignorePose;
    bool m_pad13;
};

class hkbNode : public hkReferencedObject {
public:
    struct ChildrenInfo {
        hkArray<hkbNodeChildInfo, hkContainerHeapAllocator>& m_childInfos;
    };

    uint8_t m_nodePad[0x38];
};

class hkbGenerator : public hkbNode {
};

class hkbTransitionEffect : public hkbGenerator {
protected:
    int getEventMode();

public:
    uint8_t m_transPad[0x50];
    hkbGenerator* m_fromGenerator;
    hkbGenerator* m_toGenerator;
};

class hkbBlendingTransitionEffect : public hkbTransitionEffect {
public:
    float m_duration;
    float m_toGeneratorStartTimeFraction;
    uint16_t m_flags;
    uint8_t m_blendPad[0x7E];
    float m_timeRemaining;
    float m_timeInTransition;
    int8_t m_applySelfTransitionMode;
    uint8_t m_blendPad2[0x07];
};

class hkbExtrapolatingTransitionEffect : public hkbBlendingTransitionEffect {
public:
    uint8_t m_extrapPad[0x130];
    hkArray<hkQsTransformf, hkContainerHeapAllocator> m_pose;
    hkArray<hkQsTransformf, hkContainerHeapAllocator> m_additivePose;
    hkArray<float, hkContainerHeapAllocator> m_boneWeights;
    float m_toGeneratorDuration;
    bool m_isFromGeneratorActive;
    bool m_gotPose;
    bool m_gotAdditivePose;

    virtual void getChildren(int flags, hkbNode::ChildrenInfo& childrenInfo);
};

// src: PC_PDB_2019 0x141ed5770
void hkbExtrapolatingTransitionEffect::getChildren(int flags, hkbNode::ChildrenInfo& childrenInfo) {
    if ((flags & 1) == 0) {
        return;
    }

    childrenInfo.m_childInfos.setSize(1);
    childrenInfo.m_childInfos[0].m_node = m_toGenerator;
    childrenInfo.m_childInfos[0].m_syncToParent = (m_applySelfTransitionMode == 2);

    if (m_fromGenerator != m_toGenerator) {
        if (m_additivePose.getSize() == 0 && m_timeRemaining >= 0.0f) {
            childrenInfo.m_childInfos[0].m_node = m_fromGenerator;
        } else if (m_isFromGeneratorActive && m_additivePose.getSize() > 0 && m_timeRemaining > 0.0f) {
            m_toGeneratorDuration = m_duration - m_timeInTransition;
            m_timeInTransition = 0.0f;
            m_timeRemaining = m_toGeneratorDuration;
            m_isFromGeneratorActive = false;
        } else if (m_isFromGeneratorActive && m_timeRemaining <= 0.0f) {
            m_isFromGeneratorActive = false;
        }

        if ((m_flags & 2) != 0) {
            childrenInfo.m_childInfos[0].m_ignorePose = true;
        }
    }

    const int eventMode = getEventMode();
    const bool ignoreFromEvents = (eventMode == 2);
    const bool ignoreToEvents = (eventMode == 3);
    if (ignoreFromEvents || ignoreToEvents) {
        if (m_fromGenerator == m_toGenerator) {
            childrenInfo.m_childInfos[0].m_ignoreEvents = false;
        } else {
            childrenInfo.m_childInfos[0].m_ignoreEvents = m_isFromGeneratorActive ? ignoreFromEvents : ignoreToEvents;
        }
    }
}
}   // namespace ns_hkbExtrapolatingTransitionEffect_getChildren

// @f4 0x141ed6bb0
namespace ns_hkbExtrapolatingTransitionEffect_isSyncable {
struct hkbGeneratorSyncInfo
{
    char pad00[0x80];
    float m_syncSpeed;      // 0x80
};

// src: RTTI
class hkbNode
{
public:
    virtual ~hkbNode();
    char pad08[0x43 - 0x8];
    uint8_t m_type;                     // 0x43
    char pad44[0x78 - 0x44];
    hkbGeneratorSyncInfo* m_syncInfo;   // 0x78
};

// src: RTTI
class hkbBehaviorGraph
{
public:
    hkbNode* getNodeClone(hkbNode* apNode) const throw();
};

class hkbTransitionEffect : public hkbNode
{
public:
    virtual void vf1(); virtual void vf2(); virtual void vf3(); virtual void vf4(); virtual void vf5();
    virtual void vf6(); virtual void vf7(); virtual void vf8(); virtual void vf9(); virtual void vf10();
    virtual void vf11(); virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
    virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19(); virtual void vf20();
    virtual void vf21(); virtual void vf22(); virtual void vf23(); virtual void vf24(); virtual void vf25();
    virtual void vf26(); virtual void vf27(); virtual void vf28(); virtual void vf29(); virtual void vf30();
    virtual void vf31(); virtual void vf32(); virtual void vf33(); virtual void vf34();
    virtual bool isSyncable(hkbBehaviorGraph& behaviorGraph);   // slot 35

    char pad80[0x98 - 0x80];
    hkbNode* m_fromGenerator;           // 0x98
    hkbNode* m_toGenerator;             // 0xa0
    char pada8[0x1c0 - 0xa8];
    float m_toGeneratorDuration;        // 0x1c0
    char pad1c4[0x2a4 - 0x1c4];
    bool m_isFromGeneratorActive;       // 0x2a4
};

// src: RTTI
class hkbExtrapolatingTransitionEffect : public hkbTransitionEffect
{
public:
    virtual bool isSyncable(hkbBehaviorGraph& behaviorGraph);
};

static inline bool HasSyncSpeed(hkbNode* node, hkbBehaviorGraph& graph)
{
    hkbGeneratorSyncInfo* info = (uint8_t)(node->m_type - 0x30) <= 0xf ? node->m_syncInfo : graph.getNodeClone(node)->m_syncInfo;
    return info->m_syncSpeed != 0.0f;
}

// src: PC_PDB_2019 0x141ed6bb0
bool hkbExtrapolatingTransitionEffect::isSyncable(hkbBehaviorGraph& behaviorGraph)
{
    if (m_isFromGeneratorActive)
        return HasSyncSpeed(m_fromGenerator, behaviorGraph);
    return m_toGeneratorDuration != 0.0f && HasSyncSpeed(m_toGenerator, behaviorGraph);
}
}   // namespace ns_hkbExtrapolatingTransitionEffect_isSyncable

// @f4 0x141ed6c60
namespace ns_hkbExtrapolatingTransitionEffect_hasToGeneratorBeenActivatedInThisFrame {
uint8_t hkbExtrapolatingTransitionEffect_hasToGeneratorBeenActivatedInThisFrame(int64_t self)
{
  if (((((fields::hkbExtrapolatingTransitionEffect *)self)->m_timeInTransition == 0.0) || (((fields::hkbExtrapolatingTransitionEffect *)self)->m_additivePose_m_size == 0)) &&
     (((fields::hkbExtrapolatingTransitionEffect *)self)->m_isFromGeneratorActive_m_bool == '\0')) {
    return 1;
  }
  return 0;
}
}   // namespace ns_hkbExtrapolatingTransitionEffect_hasToGeneratorBeenActivatedInThisFrame

// @f4 0x141ed6c90
namespace ns_hkbExtrapolatingTransitionEffect_useFromGeneratorToSyncOnly {
uint8_t hkbExtrapolatingTransitionEffect_useFromGeneratorToSyncOnly(int64_t self)
{
  if (((((fields::hkbExtrapolatingTransitionEffect *)self)->m_isFromGeneratorActive_m_bool == '\0') && (((fields::hkbExtrapolatingTransitionEffect *)self)->m_timeInTransition != 0.0)) &&
     (((fields::hkbExtrapolatingTransitionEffect *)self)->m_additivePose_m_size != 0)) {
    return 0;
  }
  return 1;
}
}   // namespace ns_hkbExtrapolatingTransitionEffect_useFromGeneratorToSyncOnly
