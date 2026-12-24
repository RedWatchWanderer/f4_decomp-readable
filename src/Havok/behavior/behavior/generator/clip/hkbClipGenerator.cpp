// Functions of Havok/behavior/behavior/generator/clip/hkbClipGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <stdlib.h>
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x1418ac5f0
namespace ns_hkbClipGenerator_setAnimationControl {
struct Object;

struct Object
{
    uint8_t pad0[0xbc];
    short mbc; // +0xbc
    uint8_t padbe[0x12];
    void* md0; // +0xd0
};

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3() throw();
    int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if ((((&o->m8)[0] >> 16) & 0xffff) != 0)
    {
        int oldVal, newVal;
        long* word = (long*)&o->m8;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        int oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void hkbClipGenerator_setAnimationControl(Object* apArg1, void* apArg2)
{
    if (apArg2)
    {
        HkAddReference(apArg2);
    }
    if (apArg1->md0)
    {
        auto t1 = apArg1->md0;
        HkRemoveReference(t1);
    }
    (&apArg1->md0)[0] = apArg2;
    apArg1->mbc = 0xffffu;
}
}   // namespace ns_hkbClipGenerator_setAnimationControl

// @f4 0x1418ac690
namespace ns_hkbClipGenerator_getDurationLocalTime {
class hkbClipGenerator;
class hkbClipGenerator {
public:
    float getDurationLocalTime() const;
};

// src: PC_PDB_2019 0x1418ac690
float hkbClipGenerator::getDurationLocalTime() const
{
    uint8_t *self = (uint8_t *)this;
    int64_t v1;
    float v2;

    if ((*(int64_t *)(self + 0xd0) != 0) && (v1 = *(int64_t *)(*(int64_t *)(self + 0xd0) + 0x38), v1 != 0)) {
        v1 = *(int64_t *)(v1 + 0x18);
        if (v1 != 0) {
            v2 = *(float *)(v1 + 0x14);
        }
        else {
            v2 = 0.01333f;
        }
        v2 = v2 - (*(float *)(self + 0xa8) + *(float *)(self + 0xa4));
        if (!(0.0f <= v2)) {
            v2 = 0.0f;
        }
        return v2;
    }
    return 0.0f;
}
}   // namespace ns_hkbClipGenerator_getDurationLocalTime

// @f4 0x1418ac940
namespace ns_hkbClipGenerator_removeAnnotationTriggers {
class hkbEventPayload : public hkReferencedObject
{
};

class hkbEventBase
{
public:
    int m_id;
    hkbEventPayload* m_payload;
};

class hkbEventProperty : public hkbEventBase
{
public:
    __forceinline hkbEventProperty() { m_id = -1; m_payload = 0; }
    __forceinline hkbEventProperty(const hkbEventProperty& e)
    {
        m_id = e.m_id;
        m_payload = 0;
        setPayload(e.m_payload);
    }
    __forceinline ~hkbEventProperty() { setPayload(0); }
    __forceinline void setPayload(hkbEventPayload* payload)
    {
        if (payload) payload->addReference();
        if (m_payload) m_payload->removeReference();
        m_payload = payload;
    }
};

class hkbClipTrigger
{
public:
    __forceinline hkbClipTrigger() : m_localTime(0.0f), m_relativeToEndOfClip(false), m_acyclic(false), m_isAnnotation(false) {}
    hkbClipTrigger& operator=(const hkbClipTrigger& t);
    float m_localTime;
    hkbEventProperty m_event;
    hkBool m_relativeToEndOfClip;
    hkBool m_acyclic;
    hkBool m_isAnnotation;
};

class hkbClipTriggerArray : public hkReferencedObject
{
public:
    hkArray<hkbClipTrigger> m_triggers;
};

class hkbClipGenerator
{
public:
    void removeAnnotationTriggers();
    char m_pad[0x98];
    hkRefPtr<hkbClipTriggerArray> m_triggers;
};

// src: PC_PDB_2019 0x1418ac940
void hkbClipGenerator::removeAnnotationTriggers()
{
    if (m_triggers.val())
    {
        hkArray<hkbClipTrigger>& triggers = m_triggers->m_triggers;
        int i = 0;
        int numKept = 0;
        const int count = triggers.getSize();
        for (; i < count; i++)
        {
            if (!triggers[i].m_isAnnotation)
            {
                if (i != numKept)
                {
                    triggers[numKept] = triggers[i];
                }
                numKept++;
            }
        }
        triggers.setSize(numKept);
    }
}
}   // namespace ns_hkbClipGenerator_removeAnnotationTriggers

// @f4 0x1418acae0
namespace ns_hkbClipGenerator_computeAnimationData {
class hkbContext;

// src: PC_PDB_2019 (hkbClipGenerator), 352 bytes
class hkbClipGenerator {
public:
    void computeAnimationData(const hkbContext& context, int numPoseLocal);
};

// The base clip generator has no animation data to compute.
// src: PC_PDB_2019 0x1418acae0
void hkbClipGenerator::computeAnimationData(const hkbContext& context, int numPoseLocal)
{
}
}   // namespace ns_hkbClipGenerator_computeAnimationData

// @f4 0x1418acc70
namespace ns_hkbClipGenerator_setLocalLocalTime {
class hkbClipGenerator
{
public:
    void setLocalLocalTime(float localTime);

    char m_generatorData[320];
    float m_localTime;
};

// Stores the clip's local playback time.
// (The 2019 symbols put getLocalLocalTime here, but this code is a setter.)
void hkbClipGenerator::setLocalLocalTime(float localTime)
{
    m_localTime = localTime;
}
}   // namespace ns_hkbClipGenerator_setLocalLocalTime

// @f4 0x1418acc80
namespace ns_hkbClipGenerator_getLocalLocalTime {
struct Object;

struct Object
{
    uint8_t pad0[0x140];
    float m140; // +0x140
};


float hkbClipGenerator_getLocalLocalTime(Object* apArg1)
{
    return apArg1->m140;
}
}   // namespace ns_hkbClipGenerator_getLocalLocalTime

// @f4 0x1418acc90
namespace ns_hkbClipGenerator_processCyclicTriggers {
class hkbEventQueue;
class hkbContext;

class hkbClipTriggerArray : public hkReferencedObject
{
public:
    hkArray<int> m_triggers;
};

class hkaDefaultAnimationControl
{
public:
    char m_controlData[0x9c];
    float m_cropStartAmountLocalTime;
};

class hkbClipGenerator
{
public:
    void processCyclicTriggers(float beginLocalTime, float endLocalTime, int loops, hkbEventQueue& eventQueue, const hkbContext& context);
    float getDurationLocalTime() const;
private:
    void processCyclicTriggersNoLoop(float beginLocalTime, float endLocalTime, bool endInclusive, hkbEventQueue& eventQueue, const hkbContext& context);
    float computeSpeed() const;

    char m_pad0[0x98];
    hkRefPtr<hkbClipTriggerArray> m_triggers;
    char m_pad1[0xbe - 0xa0];
    signed char m_mode;
    signed char m_flags;
    char m_pad2[0xd0 - 0xc0];
    hkaDefaultAnimationControl* m_animationControl;
    char m_pad3[0x150 - 0xd8];
    hkBool m_atEnd;
    hkBool m_ignoreStartTime;
    hkBool m_pingPongBackward;
};

// src: PC_PDB_2019 0x1418acc90
void hkbClipGenerator::processCyclicTriggers(float beginLocalTime, float endLocalTime, int loops, hkbEventQueue& eventQueue, const hkbContext& context)
{
    if (m_triggers && m_triggers->m_triggers.getSize() > 0)
    {
        hkBool pingPongBackward = m_pingPongBackward;
        int absLoops = abs(loops);
        if (absLoops == 0)
        {
            processCyclicTriggersNoLoop(beginLocalTime, endLocalTime, (bool)m_atEnd, eventQueue, context);
        }
        else
        {
            float startTime = m_animationControl->m_cropStartAmountLocalTime;
            float endTime = getDurationLocalTime() + startTime;
            if (computeSpeed() > 0.0f)
                processCyclicTriggersNoLoop(beginLocalTime, endTime, true, eventQueue, context);
            else
                processCyclicTriggersNoLoop(beginLocalTime, startTime, true, eventQueue, context);
            if (m_mode == 3)
            {
                m_pingPongBackward = !m_pingPongBackward;
            }
            for (int i = 1; i < absLoops; i++)
            {
                if (computeSpeed() > 0.0f)
                {
                    processCyclicTriggersNoLoop(m_animationControl->m_cropStartAmountLocalTime, endTime, true, eventQueue, context);
                }
                else
                {
                    processCyclicTriggersNoLoop(endTime, m_animationControl->m_cropStartAmountLocalTime, true, eventQueue, context);
                }
                if (m_mode == 3)
                {
                    m_pingPongBackward = !m_pingPongBackward;
                }
            }
            if (computeSpeed() > 0.0f)
                processCyclicTriggersNoLoop(m_animationControl->m_cropStartAmountLocalTime, endLocalTime, (bool)m_atEnd, eventQueue, context);
            else
                processCyclicTriggersNoLoop(endTime, endLocalTime, (bool)m_atEnd, eventQueue, context);
        }
        m_pingPongBackward = pingPongBackward;
    }
}
}   // namespace ns_hkbClipGenerator_processCyclicTriggers

// @f4 0x1418aceb0
namespace ns_hkbClipGenerator_processAcyclicTriggers {
// src: rebuilt from the listing and PDB layouts

template<class T0> class hkQueue;
struct _RTL_CRITICAL_SECTION;
struct _RTL_CRITICAL_SECTION_DEBUG;
class hkClass;
class hkCriticalSection;
struct hkJob;
class hkPseudoRandomGenerator;
class hkSemaphore;
class hkaAnimatedReferenceFrame;
class hkaAnimation;
class hkaAnimationBinding;
class hkaAnimationControl;
class hkaAnimationControlListener;
class hkaAnimationSampleAndCombineJobBase;
class hkaAnimationSampleOnlyJob;
class hkaAnnotationTrack;
class hkaBoneAttachment;
class hkaDefaultAnimationControl;
class hkaDefaultAnimationControlListener;
class hkaDefaultAnimationControlMapperData;
struct hkaJobDoneNotifier;
class hkaRaycastInterface;
class hkaSkeleton;
class hkaSkeletonMapper;
class hkaSkeletonMapperData;
class hkbAnimationBindingSet;
struct hkbAttachmentInstance;
class hkbAttachmentManager;
class hkbBehaviorGraph;
class hkbBehaviorGraphData;
class hkbBehaviorGraphStringData;
class hkbBehaviorJob;
class hkbBindable;
class hkbBindableCollector;
class hkbCharacter;
class hkbCharacterControllerDriver;
class hkbCharacterSetup;
class hkbClipGenerator;
class hkbClipTrigger;
class hkbClipTriggerArray;
class hkbContext;
class hkbCustomIdSelector;
class hkbDockingDriver;
class hkbEvent;
class hkbEventBase;
class hkbEventInfo;
class hkbEventPayload;
class hkbEventProperty;
class hkbEventQueue;
class hkbFootIkDriver;
class hkbGenerateNodesJob;
struct hkbGenerateNodesJobNodeSetup;
class hkbGenerator;
class hkbGeneratorOutput;
class hkbGeneratorOutputListener;
class hkbGeneratorPartitionInfo;
class hkbGeneratorSyncInfo;
class hkbHandIkDriver;
class hkbNode;
struct hkbNodeChildInfo;
struct hkbNodeInfo;
class hkbNodeInternalStateInfo;
struct hkbNodePartitionInfo;
class hkbPhysicsInterface;
class hkbProjectAssetManager;
class hkbProjectData;
class hkbRagdollDriver;
class hkbRagdollInterface;
class hkbReferencedGeneratorSyncInfo;
class hkbSharedEventQueue;
class hkbSpatialQueryInterface;
class hkbStateListener;
class hkbStateMachine;
class hkbSymbolIdMap;
struct hkbSyncVariableSetup;
class hkbVariableBindingSet;
struct hkbVariableBounds;
class hkbVariableInfo;
class hkbVariableValue;
class hkbVariableValueSet;
class hkbWorld;
enum hkJobSpuType {};   // enumerators are not in the PDB facts
enum hkJobType {};   // enumerators are not in the PDB facts
enum hkbNodeType {};   // enumerators are not in the PDB facts
class hkaAnimation : public hkReferencedObject
{
public:
    struct DataChunk;
    enum AnimationType {};   // enumerators are not in the PDB facts
    struct DataChunk
    {
        const unsigned char* m_data;   // 0x0
        unsigned int m_size;   // 0x8
    };
    hkEnum<hkaAnimation::AnimationType,int> m_type;   // 0x10
    float m_duration;   // 0x14
    int m_numberOfTransformTracks;   // 0x18
    int m_numberOfFloatTracks;   // 0x1c
    hkRefPtr<hkaAnimatedReferenceFrame const > m_extractedMotion;   // 0x20
    hkArray<hkaAnnotationTrack,hkContainerHeapAllocator> m_annotationTracks;   // 0x28
};
struct hkJob
{
    unsigned char m_jobSubType;   // 0x0
    hkEnum<hkJobType,unsigned char> m_jobType;   // 0x1
    hkEnum<hkJobSpuType,unsigned char> m_jobSpuType;   // 0x2
    unsigned short m_size;   // 0x4
    short m_threadAffinity;   // 0x6
    unsigned char pad_0008[0x8];
};
struct hkaJobDoneNotifier
{
    hkSemaphore* m_semaphore;   // 0x0
    unsigned int* m_flag;   // 0x8
};
class hkaAnimationSampleAndCombineJobBase : public hkJob
{
public:
    unsigned int m_bufferSize;   // 0x10
    hkaJobDoneNotifier m_jobDoneNotifier;   // 0x18
    unsigned char pad_0028[0x8];
};
class hkaAnimationSampleOnlyJob : public hkaAnimationSampleAndCombineJobBase
{
public:
    struct AnimationData;
    struct AnimationData
    {
        unsigned int m_frameIndex;   // 0x0
        float m_frameDelta;   // 0x4
        unsigned int m_maxTransformTrack;   // 0x8
        unsigned int m_maxFloatTrack;   // 0xc
        const hkaAnimation* m_animationOnCPU;   // 0x10
        hkaAnimation::AnimationType m_animationType;   // 0x18
        hkaAnimation::DataChunk m_chunks[11];   // 0x20
        int m_numValidChunks;   // 0xd0
        hkQsTransformf* m_poseOut;   // 0xd8
        float* m_floatSlotsOut;   // 0xe0
        unsigned char pad_00e8[0x8];
    };
    hkaAnimationSampleOnlyJob::AnimationData* m_animData;   // 0x30
    int m_numAnims;   // 0x38
};
class hkbGeneratorPartitionInfo
{
public:
    unsigned int m_boneMask[8];   // 0x0
    unsigned int m_partitionMask[1];   // 0x20
    short m_numBones;   // 0x24
    short m_numMaxPartitions;   // 0x26
};
class hkbBindable : public hkReferencedObject
{
public:
    virtual ~hkbBindable();   // slot 0 (+0x0)
    virtual void collectBindables(hkbBindableCollector & collector);   // slot 4 (+0x20)
    virtual unsigned int copyVariablesToMembers(hkbSyncVariableSetup & syncVariableSetup, hkbBehaviorGraph & rootBehavior, bool reverse);   // slot 5 (+0x28)
    virtual void copyVariableToEnable(hkbSyncVariableSetup & syncVariableSetup, hkbBehaviorGraph & rootBehavior);   // slot 6 (+0x30)
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;   // 0x10
    hkArray<hkbBindable *,hkContainerHeapAllocator> m_cachedBindables;   // 0x18
    hkBool m_areBindablesCached;   // 0x28
    hkBool m_hasEnableChanged;   // 0x29
};
class hkbNode : public hkbBindable
{
public:
    enum CloneState {};   // enumerators are not in the PDB facts
    unsigned __int64 m_userData;   // 0x30
    hkStringPtr m_name;   // 0x38
    unsigned short m_id;   // 0x40
    hkEnum<hkbNode::CloneState,signed char> m_cloneState;   // 0x42
    hkEnum<hkbNodeType,unsigned char> m_type;   // 0x43
    hkbNodeInfo* m_nodeInfo;   // 0x48
};
class hkbGenerator : public hkbNode
{
public:
    hkbGeneratorPartitionInfo m_partitionInfo;   // 0x50
    hkbGeneratorSyncInfo* m_syncInfo;   // 0x78
    char m_pad[4];   // 0x80
};
class hkbClipGenerator : public hkbGenerator
{
public:
    struct Echo;
    enum PlaybackMode {};   // enumerators are not in the PDB facts
    struct Echo
    {
        float m_offsetLocalTime;   // 0x0
        float m_weight;   // 0x4
        float m_dwdt;   // 0x8
        unsigned char pad_000c[0x4];
    };
private:
    void processAcyclicTriggers(float beginTime, float endTime, hkbEventQueue & eventQueue, hkbContext const & context);   // the target
public:
    hkStringPtr m_animationBundleName;   // 0x88
    hkStringPtr m_animationName;   // 0x90
    hkRefPtr<hkbClipTriggerArray> m_triggers;   // 0x98
    unsigned int m_userPartitionMask;   // 0xa0
    float m_cropStartAmountLocalTime;   // 0xa4
    float m_cropEndAmountLocalTime;   // 0xa8
    float m_startTime;   // 0xac
    float m_playbackSpeed;   // 0xb0
    float m_enforcedDuration;   // 0xb4
    float m_userControlledTimeFraction;   // 0xb8
    short m_animationBindingIndex;   // 0xbc
    hkEnum<hkbClipGenerator::PlaybackMode,signed char> m_mode;   // 0xbe
    char m_flags;   // 0xbf
    hkArray<hkaAnimationSampleOnlyJob::AnimationData,hkContainerHeapAllocator> m_animDatas;   // 0xc0
    hkRefPtr<hkaDefaultAnimationControl> m_animationControl;   // 0xd0
    hkRefPtr<hkbClipTriggerArray> m_originalTriggers;   // 0xd8
    hkaDefaultAnimationControlMapperData* m_mapperData;   // 0xe0
    hkaAnimationBinding* m_binding;   // 0xe8
    int m_numAnimationTracks;   // 0xf0
    hkQsTransformf m_extractedMotion;   // 0x100
    hkArray<hkbClipGenerator::Echo,hkContainerHeapAllocator> m_echos;   // 0x130
    float m_localTime;   // 0x140
    float m_time;   // 0x144
    float m_previousUserControlledTimeFraction;   // 0x148
    int m_bufferSize;   // 0x14c
    hkBool m_atEnd;   // 0x150
    hkBool m_ignoreStartTime;   // 0x151
    hkBool m_pingPongBackward;   // 0x152
};
class hkbVariableBindingSet : public hkReferencedObject
{
public:
    struct Binding;
    struct Binding
    {
        enum BindingType {};   // enumerators are not in the PDB facts
        enum InternalBindingFlags {};   // enumerators are not in the PDB facts
        hkStringPtr m_memberPath;   // 0x0
        const hkClass* m_memberClass;   // 0x8
        int m_offsetInObjectPlusOne;   // 0x10
        int m_offsetInArrayPlusOne;   // 0x14
        int m_rootVariableIndex;   // 0x18
        int m_variableIndex;   // 0x1c
        char m_bitIndex;   // 0x20
        hkEnum<hkbVariableBindingSet::Binding::BindingType,signed char> m_bindingType;   // 0x21
        hkEnum<hkClassMember::Type,unsigned char> m_memberType;   // 0x22
        char m_variableType;   // 0x23
        hkFlags<hkbVariableBindingSet::Binding::InternalBindingFlags,signed char> m_flags;   // 0x24
    };
    virtual ~hkbVariableBindingSet();   // slot 0 (+0x0)
    hkArray<hkbVariableBindingSet::Binding,hkContainerHeapAllocator> m_bindings;   // 0x10
    int m_indexOfBindingToEnable;   // 0x20
    hkBool m_hasOutputBinding;   // 0x24
    hkBool m_initializedOffsets;   // 0x25
};
struct hkbNodeInfo
{
    enum Flags {};   // enumerators are not in the PDB facts
    hkbNode* m_nodeTemplate;   // 0x0
    hkbNode* m_nodeClone;   // 0x8
    hkbBehaviorGraph* m_behavior;   // 0x10
    hkbNode* m_rootwardmostParentClone;   // 0x18
    hkbNode* m_parentClone;   // 0x20
    hkArray<hkbNodeChildInfo,hkContainerHeapAllocator> m_activeChildren;   // 0x28
    short m_index;   // 0x38
    unsigned char m_numParents;   // 0x3a
    unsigned char m_countParents;   // 0x3b
    hkFlags<hkbNodeInfo::Flags,signed char> m_flags;   // 0x3c
};
class hkbBehaviorGraph : public hkbGenerator
{
public:
    class GenerateWorkingData;
    class GlobalTransitionData;
    struct StateMachineInfo;
    enum VariableMode {};   // enumerators are not in the PDB facts
    class GlobalTransitionData : public hkReferencedObject
    {
    public:
        hkArray<hkbBehaviorGraph::StateMachineInfo,hkContainerHeapAllocator> m_stateMachineInfos;   // 0x10
        hkArray<int,hkContainerHeapAllocator> m_eventlessGlobalTransitionStateMachineIndices;   // 0x20
        hkPointerMap<hkbStateMachine *,int,hkContainerHeapAllocator> m_stateMachineTemplateToIndexMap;   // 0x30
        hkPointerMap<int,hkArray<int,hkContainerHeapAllocator> *,hkContainerHeapAllocator> m_eventToStateMachineInfoIndices;   // 0x40
        hkPointerMap<unsigned short,hkbStateMachine *,hkContainerHeapAllocator> m_idToStateMachineTemplateMap;   // 0x50
    };
    hkbNode * getNodeTemplate(hkbNode const * nodeClone) const;   // callee 0x14173dbe0
    hkEnum<hkbBehaviorGraph::VariableMode,signed char> m_variableMode;   // 0x88
    hkArray<unsigned short,hkContainerHeapAllocator> m_uniqueIdPool;   // 0x90
    hkPointerMap<unsigned short,hkbStateMachine *,hkContainerHeapAllocator>* m_idToStateMachineTemplateMap;   // 0xa0
    hkArray<int,hkContainerHeapAllocator> m_mirroredExternalIdMap;   // 0xa8
    hkPseudoRandomGenerator* m_pseudoRandomGenerator;   // 0xb8
    hkRefPtr<hkbGenerator> m_rootGenerator;   // 0xc0
    hkRefPtr<hkbBehaviorGraphData> m_data;   // 0xc8
    hkRefPtr<hkbBehaviorGraph> m_template;   // 0xd0
    hkbGenerator* m_rootGeneratorClone;   // 0xd8
    hkArray<hkbNodeInfo *,hkContainerHeapAllocator>* m_activeNodes;   // 0xe0
    hkRefPtr<hkbBehaviorGraph::GlobalTransitionData> m_globalTransitionData;   // 0xe8
    hkRefPtr<hkbSymbolIdMap> m_eventIdMap;   // 0xf0
    hkRefPtr<hkbSymbolIdMap> m_attributeIdMap;   // 0xf8
    hkRefPtr<hkbSymbolIdMap> m_variableIdMap;   // 0x100
    hkRefPtr<hkbSymbolIdMap> m_characterPropertyIdMap;   // 0x108
    hkbVariableValueSet* m_variableValueSet;   // 0x110
    hkPointerMap<hkbNode *,hkbNode *,hkContainerHeapAllocator>* m_nodeTemplateToCloneMap;   // 0x118
    hkPointerMap<hkbStateListener *,hkbStateListener *,hkContainerHeapAllocator>* m_stateListenerTemplateToCloneMap;   // 0x120
    hkArray<hkbNode *,hkContainerHeapAllocator> m_recentlyCreatedClones;   // 0x128
    hkbNodePartitionInfo* m_nodePartitionInfo;   // 0x138
    int m_numIntermediateOutputs;   // 0x140
    hkArray<short,hkContainerHeapAllocator> m_intermediateOutputSizes;   // 0x148
    hkArray<hkbGenerateNodesJob *,hkContainerHeapAllocator> m_jobs;   // 0x158
    hkArray<void *,hkContainerHeapAllocator> m_allPartitionMemory;   // 0x168
    hkArray<int,hkContainerHeapAllocator> m_internalToRootVariableIdMap;   // 0x178
    hkArray<int,hkContainerHeapAllocator> m_internalToCharacterCharacterPropertyIdMap;   // 0x188
    hkArray<int,hkContainerHeapAllocator> m_internalToRootAttributeIdMap;   // 0x198
    unsigned short m_nextUniqueId;   // 0x1a8
    hkBool m_isActive;   // 0x1aa
    hkBool m_isLinked;   // 0x1ab
    hkBool m_updateActiveNodes;   // 0x1ac
    hkBool m_updateActiveNodesForEnable;   // 0x1ad
    hkBool m_checkNodeValidity;   // 0x1ae
    hkBool m_stateOrTransitionChanged;   // 0x1af
};
struct hkbNodeChildInfo
{
    hkbNode* m_node;   // 0x0
    hkbNode* m_nodeClone;   // 0x8
    hkBool m_ignoreEvents;   // 0x10
    hkBool m_reset;   // 0x11
    hkBool m_syncToParent;   // 0x12
    hkBool m_stopped;   // 0x13
};
class hkbGeneratorSyncInfo
{
public:
    struct ActiveInterval;
    struct SyncPoint;
    struct SyncPoint
    {
        int m_id;   // 0x0
        float m_time;   // 0x4
    };
    struct ActiveInterval
    {
        hkbGeneratorSyncInfo::SyncPoint m_syncPoints[2];   // 0x0
        float m_fraction;   // 0x10
    };
    hkbGeneratorSyncInfo::SyncPoint m_syncPoints[16];   // 0x0
    float m_duration;   // 0x80
    float m_localTime;   // 0x84
    float m_playbackSpeed;   // 0x88
    char m_numSyncPoints;   // 0x8c
    hkBool m_isCyclic;   // 0x8d
    hkBool m_isMirrored;   // 0x8e
    hkBool m_isAdditive;   // 0x8f
    hkbGeneratorSyncInfo::ActiveInterval m_activeInterval;   // 0x90
    float m_nativePlaybackSpeed;   // 0xa4
};
class hkbClipTriggerArray : public hkReferencedObject
{
public:
    virtual ~hkbClipTriggerArray();   // slot 0 (+0x0)
    hkArray<hkbClipTrigger,hkContainerHeapAllocator> m_triggers;   // 0x10
};
class hkbEventBase
{
public:
    int m_id;   // 0x0
    hkbEventPayload* m_payload;   // 0x8
};
class hkbEventProperty : public hkbEventBase
{
public:
};
class hkbClipTrigger
{
public:
    float m_localTime;   // 0x0
    hkbEventProperty m_event;   // 0x8
    hkBool m_relativeToEndOfClip;   // 0x18
    hkBool m_acyclic;   // 0x19
    hkBool m_isAnnotation;   // 0x1a
};
class hkSemaphore
{
public:
    void* m_semaphore;   // 0x0
};
class hkaAnimatedReferenceFrame : public hkReferencedObject
{
public:
    enum hkaReferenceFrameTypeEnum {};   // enumerators are not in the PDB facts
    hkEnum<hkaAnimatedReferenceFrame::hkaReferenceFrameTypeEnum,signed char> m_frameType;   // 0x10
};
class hkaAnnotationTrack
{
public:
    struct Annotation;
    struct Annotation
    {
        float m_time;   // 0x0
        hkStringPtr m_text;   // 0x8
    };
    hkStringPtr m_trackName;   // 0x0
    hkArray<hkaAnnotationTrack::Annotation,hkContainerHeapAllocator> m_annotations;   // 0x8
};
class hkaAnimationControl : public hkReferencedObject
{
public:
    float m_localTime;   // 0x10
    float m_weight;   // 0x14
    hkArray<unsigned char,hkContainerHeapAllocator> m_transformTrackWeights;   // 0x18
    hkArray<unsigned char,hkContainerHeapAllocator> m_floatTrackWeights;   // 0x28
    hkRefPtr<hkaAnimationBinding const > m_binding;   // 0x38
    hkArray<hkaAnimationControlListener *,hkContainerHeapAllocator> m_listeners;   // 0x40
    float m_motionTrackWeight;   // 0x50
};
class hkaDefaultAnimationControl : public hkaAnimationControl
{
public:
    enum EaseStatus {};   // enumerators are not in the PDB facts
    float m_masterWeight;   // 0x58
    float m_playbackSpeed;   // 0x5c
    unsigned int m_overflowCount;   // 0x60
    unsigned int m_underflowCount;   // 0x64
    int m_maxCycles;   // 0x68
    hkVector4f m_easeInCurve;   // 0x70
    hkVector4f m_easeOutCurve;   // 0x80
    float m_easeInvDuration;   // 0x90
    float m_easeT;   // 0x94
    hkaDefaultAnimationControl::EaseStatus m_easeStatus;   // 0x98
    float m_cropStartAmountLocalTime;   // 0x9c
    float m_cropEndAmountLocalTime;   // 0xa0
    hkArray<hkaDefaultAnimationControlListener *,hkContainerHeapAllocator> m_defaultListeners;   // 0xa8
    hkaDefaultAnimationControlMapperData* m_mapper;   // 0xb8
};
class hkaAnimationBinding : public hkReferencedObject
{
public:
    enum BlendHint {};   // enumerators are not in the PDB facts
    virtual ~hkaAnimationBinding();   // slot 0 (+0x0)
    hkStringPtr m_originalSkeletonName;   // 0x10
    hkRefPtr<hkaAnimation> m_animation;   // 0x18
    hkArray<short,hkContainerHeapAllocator> m_transformTrackToBoneIndices;   // 0x20
    hkArray<short,hkContainerHeapAllocator> m_floatTrackToFloatSlotIndices;   // 0x30
    hkArray<short,hkContainerHeapAllocator> m_partitionIndices;   // 0x40
    hkEnum<hkaAnimationBinding::BlendHint,signed char> m_blendHint;   // 0x50
};
class hkaAnimationControlListener
{
public:
    virtual ~hkaAnimationControlListener();   // the vptr at 0 (declared only)
};
class hkaDefaultAnimationControlListener
{
public:
    virtual ~hkaDefaultAnimationControlListener();   // the vptr at 0 (declared only)
};
class hkaDefaultAnimationControlMapperData : public hkReferencedObject
{
public:
    virtual ~hkaDefaultAnimationControlMapperData();   // slot 0 (+0x0)
    const hkaSkeletonMapper* m_mapper;   // 0x10
    hkArray<short,hkContainerHeapAllocator> m_srcBoneToTrackIndices;   // 0x18
    hkArray<short,hkContainerHeapAllocator> m_dstBoneToTrackIndices;   // 0x28
    hkArray<short,hkContainerHeapAllocator> m_dstTrackToBoneIndices;   // 0x38
};
class hkaSkeletonMapperData
{
public:
    struct ChainMapping;
    struct PartitionMappingRange;
    struct SimpleMapping;
    enum MappingType {};   // enumerators are not in the PDB facts
    hkRefPtr<hkaSkeleton const > m_skeletonA;   // 0x0
    hkRefPtr<hkaSkeleton const > m_skeletonB;   // 0x8
    hkArray<short,hkContainerHeapAllocator> m_partitionMap;   // 0x10
    hkArray<hkaSkeletonMapperData::PartitionMappingRange,hkContainerHeapAllocator> m_simpleMappingPartitionRanges;   // 0x20
    hkArray<hkaSkeletonMapperData::PartitionMappingRange,hkContainerHeapAllocator> m_chainMappingPartitionRanges;   // 0x30
    hkArray<hkaSkeletonMapperData::SimpleMapping,hkContainerHeapAllocator> m_simpleMappings;   // 0x40
    hkArray<hkaSkeletonMapperData::ChainMapping,hkContainerHeapAllocator> m_chainMappings;   // 0x50
    hkArray<short,hkContainerHeapAllocator> m_unmappedBones;   // 0x60
    hkQsTransformf m_extractedMotionMapping;   // 0x70
    hkBool m_keepUnmappedLocal;   // 0xa0
    hkEnum<hkaSkeletonMapperData::MappingType,int> m_mappingType;   // 0xa4
};
class hkaSkeletonMapper : public hkReferencedObject
{
public:
    hkaSkeletonMapperData m_mapping;   // 0x10
};
class hkbEventPayload : public hkReferencedObject
{
public:
};
template<> class hkQueue<hkbEvent>
{
public:
    void enqueue(hkbEvent const & element);   // callee 0x14164a090
    hkbEvent* m_data;   // 0x0
    int m_capacity;   // 0x8
    int m_head;   // 0xc
    int m_tail;   // 0x10
    int m_elementsInUse;   // 0x14
};
class hkbEvent : public hkbEventBase
{
public:
    hkbNode* m_sender;   // 0x10
};
class hkbEventQueue
{
public:
    hkQueue<hkbEvent> m_queue;   // 0x0
};
class hkbContext
{
public:
    hkbCharacter* m_character;   // 0x0
    hkbBehaviorGraph* m_rootBehavior;   // 0x8
    hkbBehaviorGraph* m_behavior;   // 0x10
    const hkPointerMap<hkbNode const *,int,hkContainerHeapAllocator>* m_nodeToIndexMap;   // 0x18
    hkbEventQueue* m_eventQueue;   // 0x20
    hkbSharedEventQueue* m_sharedEventQueue;   // 0x28
    hkbGeneratorOutputListener* m_generatorOutputListener;   // 0x30
    hkbSyncVariableSetup* m_syncVariableSetup;   // 0x38
    hkBool m_eventTriggeredTransition;   // 0x40
    hkPointerMap<short,hkbNodeInternalStateInfo const *,hkContainerHeapAllocator>* m_nodeIdToInternalState;   // 0x48
    hkRefPtr<hkbPhysicsInterface> m_physicsInterface;   // 0x50
    hkbAttachmentManager* m_attachmentManager;   // 0x58
};
class hkbCharacter : public hkReferencedObject
{
public:
    hkArray<hkbCharacter *,hkContainerHeapAllocator> m_nearbyCharacters;   // 0x10
    unsigned __int64 m_userData;   // 0x20
    short m_currentLod;   // 0x28
    short m_numTracksInLod;   // 0x2a
    hkbGeneratorOutput* m_generatorOutput;   // 0x30
    hkStringPtr m_name;   // 0x38
    hkRefPtr<hkbRagdollDriver> m_ragdollDriver;   // 0x40
    hkRefPtr<hkbRagdollInterface> m_ragdollInterface;   // 0x48
    hkRefPtr<hkbCharacterControllerDriver> m_characterControllerDriver;   // 0x50
    hkRefPtr<hkbFootIkDriver> m_footIkDriver;   // 0x58
    hkRefPtr<hkbHandIkDriver> m_handIkDriver;   // 0x60
    hkRefPtr<hkbDockingDriver> m_dockingDriver;   // 0x68
    hkRefPtr<hkReferencedObject> m_aiControlDriver;   // 0x70
    hkRefPtr<hkbCharacterSetup> m_setup;   // 0x78
    hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;   // 0x80
    hkRefPtr<hkbProjectData> m_projectData;   // 0x88
    hkRefPtr<hkbAnimationBindingSet> m_animationBindingSet;   // 0x90
    hkbSpatialQueryInterface* m_spatialQueryInterface;   // 0x98
    hkbWorld* m_world;   // 0xa0
    hkArray<hkaBoneAttachment *,hkContainerHeapAllocator> m_boneAttachments;   // 0xa8
    hkbEventQueue* m_eventQueue;   // 0xb8
    void* m_characterLuaState;   // 0xc0
    hkbProjectAssetManager* m_assetManager;   // 0xc8
    int m_capabilities;   // 0xd0
    int m_effectiveCapabilities;   // 0xd4
};
struct _RTL_CRITICAL_SECTION
{
    _RTL_CRITICAL_SECTION_DEBUG* DebugInfo;   // 0x0
    long LockCount;   // 0x8
    long RecursionCount;   // 0xc
    void* OwningThread;   // 0x10
    void* LockSemaphore;   // 0x18
    unsigned __int64 SpinCount;   // 0x20
};
class hkCriticalSection
{
public:
    _RTL_CRITICAL_SECTION m_section;   // 0x0
};
class hkbSharedEventQueue
{
public:
    struct QueueEntry;
    hkArray<hkbSharedEventQueue::QueueEntry,hkContainerHeapAllocator> m_queue;   // 0x0
    hkCriticalSection m_criticalSection;   // 0x10
};
class hkbGeneratorOutputListener : public hkReferencedObject
{
public:
};
struct hkbSyncVariableSetup
{
    hkbVariableValueSet* m_variableValues;   // 0x0
    hkbVariableValueSet* m_characterPropertyValues;   // 0x8
    const int* m_variableIdMap;   // 0x10
    const int* m_characterPropertyIdMap;   // 0x18
    hkbVariableInfo* m_variableInfos;   // 0x20
    hkbVariableInfo* m_characterPropertyInfos;   // 0x28
    hkbVariableBounds* m_variableBounds;   // 0x30
    int m_numVariableInfos;   // 0x38
    int m_numCharacterPropertyInfos;   // 0x3c
    int m_numMinMaxVariableValues;   // 0x40
    bool m_hasEnableChanged;   // 0x44
    unsigned char pad_0045[0xb];
};
class hkbNodeInternalStateInfo : public hkReferencedObject
{
public:
    hkRefPtr<hkbReferencedGeneratorSyncInfo> m_syncInfo;   // 0x10
    hkStringPtr m_name;   // 0x18
    hkRefPtr<hkReferencedObject> m_internalState;   // 0x20
    unsigned short m_nodeId;   // 0x28
    hkBool m_hasActivateBeenCalled;   // 0x2a
    hkBool m_isModifierEnabled;   // 0x2b
};
class hkaRaycastInterface
{
public:
    virtual ~hkaRaycastInterface();   // the vptr at 0 (declared only)
};
class hkbSpatialQueryInterface : public hkaRaycastInterface
{
public:
};
class hkbPhysicsInterface : public hkReferencedObject, public hkbSpatialQueryInterface
{
public:
};
class hkbAttachmentManager
{
public:
    hkArray<hkbAttachmentInstance *,hkContainerHeapAllocator> m_attachments;   // 0x0
    hkRefPtr<hkbPhysicsInterface> m_physicsInterface;   // 0x10
    hkCriticalSection* m_criticalSection;   // 0x18
};
class hkbStateMachine : public hkbGenerator
{
public:
    struct ActiveTransitionInfo;
    struct DelayedTransitionInfo;
    class StateInfo;
    class TransitionInfoArray;
    enum StartStateMode {};   // enumerators are not in the PDB facts
    enum StateMachineSelfTransitionMode {};   // enumerators are not in the PDB facts
    hkbEvent m_eventToSendWhenStateOrTransitionChanges;   // 0x88
    hkRefPtr<hkbCustomIdSelector> m_startStateIdSelector;   // 0xa0
    int m_startStateId;   // 0xa8
    int m_returnToPreviousStateEventId;   // 0xac
    int m_randomTransitionEventId;   // 0xb0
    int m_transitionToNextHigherStateEventId;   // 0xb4
    int m_transitionToNextLowerStateEventId;   // 0xb8
    int m_syncVariableIndex;   // 0xbc
    int m_currentStateId;   // 0xc0
    hkBool m_wrapAroundStateId;   // 0xc4
    char m_maxSimultaneousTransitions;   // 0xc5
    hkEnum<hkbStateMachine::StartStateMode,signed char> m_startStateMode;   // 0xc6
    hkEnum<hkbStateMachine::StateMachineSelfTransitionMode,signed char> m_selfTransitionMode;   // 0xc7
    hkBool m_isActive;   // 0xc8
    hkArray<hkbStateMachine::StateInfo *,hkContainerHeapAllocator> m_states;   // 0xd0
    hkbStateMachine::TransitionInfoArray* m_wildcardTransitions;   // 0xe0
    hkPointerMap<int,int,hkContainerHeapAllocator>* m_stateIdToIndexMap;   // 0xe8
    hkArray<hkbStateMachine::ActiveTransitionInfo,hkContainerHeapAllocator> m_activeTransitions;   // 0xf0
    hkArray<unsigned char,hkContainerHeapAllocator> m_transitionFlags;   // 0x100
    hkArray<unsigned char,hkContainerHeapAllocator> m_wildcardTransitionFlags;   // 0x110
    hkArray<hkbStateMachine::DelayedTransitionInfo,hkContainerHeapAllocator> m_delayedTransitions;   // 0x120
    float m_timeInState;   // 0x130
    float m_lastLocalTime;   // 0x134
    int m_previousStateId;   // 0x138
    int m_nextStartStateIndexOverride;   // 0x13c
    hkBool m_stateOrTransitionChanged;   // 0x140
    hkBool m_echoNextUpdate;   // 0x141
    hkBool m_hasEventlessWildcardTransitions;   // 0x142
    unsigned short m_sCurrentStateIndexAndEntered;   // 0x144
};
class hkPseudoRandomGenerator
{
public:
    unsigned int m_seed;   // 0x0
    unsigned int m_current;   // 0x4
};
class hkbBehaviorGraphData : public hkReferencedObject
{
public:
    hkArray<float,hkContainerHeapAllocator> m_attributeDefaults;   // 0x10
    hkArray<hkbVariableInfo,hkContainerHeapAllocator> m_variableInfos;   // 0x20
    hkArray<hkbVariableInfo,hkContainerHeapAllocator> m_characterPropertyInfos;   // 0x30
    hkArray<hkbEventInfo,hkContainerHeapAllocator> m_eventInfos;   // 0x40
    hkArray<hkbVariableBounds,hkContainerHeapAllocator> m_variableBounds;   // 0x50
    hkbVariableValueSet* m_variableInitialValues;   // 0x60
    hkRefPtr<hkbBehaviorGraphStringData> m_stringData;   // 0x68
};
class hkbSymbolIdMap : public hkReferencedObject
{
public:
    virtual int getExternal(int internalId);
    hkArray<int,hkContainerHeapAllocator> m_internalToExternalMap;   // 0x10
    hkPointerMap<int,int,hkContainerHeapAllocator> m_externalToInternalMap;   // 0x20
};
class hkbVariableValueSet : public hkReferencedObject
{
public:
    hkArray<hkbVariableValue,hkContainerHeapAllocator> m_wordVariableValues;   // 0x10
    hkArray<hkVector4f,hkContainerHeapAllocator> m_quadVariableValues;   // 0x20
    hkArray<hkRefVariant,hkContainerHeapAllocator> m_variantVariableValues;   // 0x30
};
class hkbStateListener : public hkReferencedObject
{
public:
};
struct hkbNodePartitionInfo
{
    int m_cpuOutputIndex;   // 0x0
    int m_numNodesInPartition;   // 0x4
    int m_numGeneratorsInPartition;   // 0x8
    hkBool m_runOnSpu;   // 0xc
    hkBool m_requiresOwnOutput;   // 0xd
};
class hkbBehaviorJob : public hkJob
{
public:
    hkbBehaviorGraph::GenerateWorkingData* m_behaviorGenerateData;   // 0x10
    unsigned char pad_0018[0x8];
};
class hkbGeneratorOutput
{
public:
    struct Tracks;
    hkbGeneratorOutput::Tracks* m_tracks;   // 0x0
    bool m_deleteTracks;   // 0x8
};
class hkbGenerateNodesJob : public hkbBehaviorJob
{
public:
    struct CharacterInfo;
    struct VariableAndAttributeSetup;
    hkbGenerateNodesJob::CharacterInfo* m_characterInfo;   // 0x20
    hkbGenerateNodesJobNodeSetup* m_nodeSetups;   // 0x28
    hkbGeneratorOutput::Tracks* m_tracksTemplate;   // 0x30
    hkbGenerateNodesJob::VariableAndAttributeSetup* m_variableAndAttributeSetups;   // 0x38
    hkVector4f* m_intermediateOutputTracksBufferCpu;   // 0x40
    short* m_intermediateOutputSizesSpu;   // 0x48
    unsigned int* m_intermediateOutputTracksBufferOffsetCpu;   // 0x50
    int* m_childrenIndices;   // 0x58
    float* m_attributes;   // 0x60
    unsigned int m_intermediateOutputTotalTracksBufferSizeSpu;   // 0x68
    unsigned int m_numIntermediateOutputsCpu;   // 0x6c
    unsigned short m_tracksTemplateSizeBytes;   // 0x70
    short m_childrenIndicesSizeBytes;   // 0x72
    short m_numVariableAndAttributeSetups;   // 0x74
    unsigned short m_numAttributes;   // 0x76
    unsigned char m_numNodes;   // 0x78
    unsigned char m_numIntermediateOutputsSpu;   // 0x79
    char m_nodeSetupIndexOfRootNode;   // 0x7a
};

class hkbEventInfo
{
public:
    int m_flags;
    hkbEventInfo() : m_flags(0) {}
};

static inline hkbEventInfo getEventInfo(hkbBehaviorGraphData* data, int eventId)
{
    if (eventId < data->m_eventInfos.getSize())
        return data->m_eventInfos[eventId];
    return hkbEventInfo();
}

// src: rebuilt from the listing and PDB layouts
void hkbClipGenerator::processAcyclicTriggers(float beginTime, float endTime, hkbEventQueue& eventQueue, const hkbContext& context)
{
    if (m_triggers && m_triggers->m_triggers.getSize() > 0)
    {
        const int numTriggers = m_triggers->m_triggers.getSize();
        hkbBehaviorGraphData* data = context.m_behavior->m_data;
        const bool hasData = data != 0;
        for (int i = 0; i < numTriggers; i++)
        {
            const hkbClipTrigger& trigger = m_triggers->m_triggers[i];
            const int eventId = trigger.m_event.m_id;
            if (trigger.m_acyclic && hasData)
            {
                if (!(getEventInfo(data, eventId).m_flags & 1) && !(beginTime > trigger.m_localTime) && trigger.m_localTime < endTime)
                {
                    hkbSymbolIdMap* idMap = context.m_behavior->m_eventIdMap;
                    hkbBehaviorGraph* root = context.m_rootBehavior ? context.m_rootBehavior : context.m_character->m_behaviorGraph;
                    hkbNode* sender = root->getNodeTemplate(this);
                    hkbEvent event;
                    event.m_id = trigger.m_event.m_id;
                    event.m_payload = trigger.m_event.m_payload;
                    event.m_sender = sender;
                    if (idMap)
                        event.m_id = idMap->getExternal(event.m_id);
                    eventQueue.m_queue.enqueue(event);
                }
            }
        }
    }
}
}   // namespace ns_hkbClipGenerator_processAcyclicTriggers

// @f4 0x1418b0000
namespace ns_hkArrayBase_hkbClipTrigger_clearAndDeallocate {
// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject();
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject();

    // Drops one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    void removeReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSize;
        };
    };
};


// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    ~hkRefPtr()
    {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};


// class key unknown (no RTTI)
class hkbClipTrigger {
public:
    uint8_t pad00[0x10];  // src: reasoned (the pointer's offset)
    hkRefPtr<hkReferencedObject> m_object;  // src: reasoned (the one member with a destructor)
    uint8_t pad18[0x8];  // src: reasoned (the loop step)
};

// Type traits Havok's array code selects on.  src: modding community (Buffout 4 PDB)
namespace hkTrait {
template <int VALUE>
struct TraitBool {
};
}

// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    template <class T>
    static void destruct(T* elements, int count, hkTrait::TraitBool<0> hasTrivialDestructor)
    {
        for (int i = count - 1; i >= 0; i--) {
            elements[i].~T();
        }
    }
};

// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufFree is slot 4)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* buffer, int numBytes);
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void clear();
    void _clearAndDeallocate(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Destroys every item and frees the heap block (unless the array does not own it).  src: modding community (Buffout 4 PDB)
template <>
void hkArrayBase<hkbClipTrigger>::_clearAndDeallocate(hkMemoryAllocator& allocator)
{
    hkbClipTrigger* elements = m_data;
    for (int i = m_size - 1; i >= 0; i--) {
        elements[i].~hkbClipTrigger();
    }
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(hkbClipTrigger)));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArrayBase_hkbClipTrigger_clearAndDeallocate

// @f4 0x1418b00e0
namespace ns_hkArrayBase_hkbClipTrigger_pushBack {
extern "C" void hkArrayUtil_reserveMore(hkMemoryAllocator& alloc, void* array, int size);

class hkbEventPayload : public hkReferencedObject
{
public:
    virtual ~hkbEventPayload();
};

struct hkbEventBase
{
    int m_id;
    uint8_t pad4[0x4];
    hkbEventPayload* m_payload;

    __forceinline __declspec(nothrow) hkbEventBase(const hkbEventBase& other)
        : m_id(other.m_id), m_payload(nullptr)
    {
        hkbEventPayload* const newPayload = other.m_payload;
        if (newPayload)
            newPayload->addReference();
        if (m_payload)
            m_payload->removeReference();
        m_payload = newPayload;
    }
};

struct hkbEventProperty : public hkbEventBase
{
    __forceinline __declspec(nothrow) hkbEventProperty(const hkbEventProperty& other)
        : hkbEventBase(other)
    {
    }
};

struct hkbClipTrigger
{
    float m_localTime;
    hkbEventProperty m_event;
    signed char m_relativeToEndOfClip;
    signed char m_acyclic;
    signed char m_isAnnotation;

    __forceinline __declspec(nothrow) hkbClipTrigger(const hkbClipTrigger& other)
        : m_localTime(other.m_localTime),
          m_event(other.m_event),
          m_relativeToEndOfClip(other.m_relativeToEndOfClip),
          m_acyclic(other.m_acyclic),
          m_isAnnotation(other.m_isAnnotation)
    {
    }
};

class ArrayBase
{
public:
    void hkArrayBase_hkbClipTrigger_pushBack(hkMemoryAllocator& alloc, const hkbClipTrigger& t);

private:
    hkbClipTrigger* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void ArrayBase::hkArrayBase_hkbClipTrigger_pushBack(hkMemoryAllocator& alloc, const hkbClipTrigger& t)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(alloc, this, sizeof(hkbClipTrigger));
    }
    hkbClipTrigger* const dst = m_data + m_size;
    if (dst)
    {
        new (dst) hkbClipTrigger(t);
    }
    ++m_size;
}
}   // namespace ns_hkArrayBase_hkbClipTrigger_pushBack

// @f4 0x1418b01f0
namespace ns_hkArrayBase_hkbClipGenerator_Echo_reserve {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_hkbClipGenerator_Echo_reserve(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x10);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_hkbClipGenerator_Echo_reserve

// @f4 0x1418b0240
namespace ns_hkArrayBase_hkbClipTrigger_reserve {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_hkbClipTrigger_reserve(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x20);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_hkbClipTrigger_reserve

// @f4 0x1418b0290
namespace ns_hkArrayBase_hkbClipGenerator_Echo_setSize {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);
struct hkArray16 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void hkArrayBase_hkbClipGenerator_Echo_setSize(hkArray16* self, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int32_t res;
        int cap2 = cap + cap;
        hkArrayUtil_reserve(&res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x10);
    }
    self->m_size = numElem;
}
}   // namespace ns_hkArrayBase_hkbClipGenerator_Echo_setSize

// @f4 0x1418b0440
namespace ns_hkArrayBase_hkbClipTrigger_clear {
// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject();
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject();

    // Drops one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    void removeReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSize;
        };
    };
};


// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    ~hkRefPtr()
    {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};


// class key unknown (no RTTI)
class hkbClipTrigger {
public:
    uint8_t pad00[0x10];  // src: reasoned (the pointer's offset)
    hkRefPtr<hkReferencedObject> m_object;  // src: reasoned (the one member with a destructor)
    uint8_t pad18[0x8];  // src: reasoned (the loop step)
};

// Type traits Havok's array code selects on.  src: modding community (Buffout 4 PDB)
namespace hkTrait {
template <int VALUE>
struct TraitBool {
};
}

// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    template <class T>
    static void destruct(T* elements, int count, hkTrait::TraitBool<0> hasTrivialDestructor)
    {
        for (int i = count - 1; i >= 0; i--) {
            elements[i].~T();
        }
    }
};

// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufFree is slot 4)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* buffer, int numBytes);
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void clear();
    void _clearAndDeallocate(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Destroys every item; keeps the block.  src: modding community (Buffout 4 PDB)
template <>
void hkArrayBase<hkbClipTrigger>::clear()
{
    hkbClipTrigger* elements = m_data;
    for (int i = m_size - 1; i >= 0; i--) {
        elements[i].~hkbClipTrigger();
    }
    m_size = 0;
}
}   // namespace ns_hkArrayBase_hkbClipTrigger_clear

// @f4 0x1418b04f0
namespace ns_hkArray_clearAndDeallocate_hkbClipGenerator {
struct _1418b04f0_Alloc {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Free(void* p, int32_t bytes) = 0;
};

extern "C" uint8_t hkContainerHeapAllocator_s_alloc[];

struct _1418b04f0_Array {
    void* data;
    int32_t size;
    int32_t capAndFlags;

    // Resets element count to zero and deallocates owned array storage.
    // src: reasoned name
    void ClearAndDeallocate();
};

void _1418b04f0_Array::ClearAndDeallocate() {
    int32_t cap = capAndFlags;
    size = 0;
    if (cap >= 0) {
        ((_1418b04f0_Alloc*)hkContainerHeapAllocator_s_alloc)->Free(data, (cap & 0x3fffffff) * 0xf0);
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    } else {
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    }
}
}   // namespace ns_hkArray_clearAndDeallocate_hkbClipGenerator

// @f4 0x1418b0560
namespace ns_hkArray_clearAndDeallocate_hkbClipGenerator_2 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate_hkbClipGenerator(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 16);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkbClipGenerator_2

// @f4 0x1418b05c0
namespace ns_hkArray_hkbClipTrigger_hkContainerHeapAllocator_clearAndDeallocate {
// Havok base class: one virtual destructor plus the dummy entry that pins the vtable layout.  // src: reasoned
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

// The packed size and reference count of a reference-counted object.  // src: PDB 1.10.155
union hkMemSizeAndRefCount
{
    unsigned int m_packed;  // +0x00

    struct hkMemSizeAndRefCountParts
    {
        unsigned short m_referenceCount;  // +0x00
        unsigned short m_memSize;         // +0x02
    } m_parts;
};

// Reference-counted Havok object; the high 16 bits hold the allocation size, the low 16 bits the count.  // src: PDB 1.10.155
class hkReferencedObject : public hkBaseObject
{
public:
    virtual const void* getClassType() const { return nullptr; }
    virtual void deleteThisReferencedObject() {}

    void removeReference();

    hkMemSizeAndRefCount m_memSizeAndRefCount;  // +0x08
};

inline void hkReferencedObject::removeReference()
{
    if (m_memSizeAndRefCount.m_parts.m_memSize == 0)
        return;

    unsigned int previous;
    unsigned int updated;
    do
    {
        previous = m_memSizeAndRefCount.m_packed;
        updated = previous ^ ((previous ^ (previous - 1)) & 0xFFFF);
    } while (_InterlockedCompareExchange((long*)&m_memSizeAndRefCount.m_packed, updated, previous) != previous);

    if ((unsigned short)updated == 0)
        deleteThisReferencedObject();
}

// Payload of a behavior event, e.g. a clip trigger.  // src: PDB 1.10.155
class hkbEventPayload : public hkReferencedObject
{
};

// Event id plus its release-counted payload.  // src: PDB 1.10.155
struct hkbEventBase
{
    int m_id;                    // +0x00
    hkbEventPayload* m_payload;  // +0x08

    ~hkbEventBase()
    {
        if (m_payload != nullptr)
            m_payload->removeReference();
        m_payload = nullptr;
    }
};

struct hkbEventProperty : hkbEventBase
{
};

struct hkBool
{
    char m_bool;
};

// One time-stamped event of a clip generator.  // src: PDB 1.10.155
struct hkbClipTrigger
{
    float m_localTime;             // +0x00
    hkbEventProperty m_event;      // +0x08
    hkBool m_relativeToEndOfClip;  // +0x18
    hkBool m_acyclic;              // +0x19
    hkBool m_isAnnotation;         // +0x1A
};

// The heap allocator the Havok containers use: an object whose first word is its vtable.  // src: PDB 1.10.155
struct hkContainerHeapAllocator
{
    void* m_vtable;  // +0x00
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;  // s_alloc

typedef void (*hkBufFreeFn)(hkContainerHeapAllocator* allocator, void* p, int numBytes);

// Growable array header shared by all Havok arrays.  // src: PDB 1.10.155
template <typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    T* m_data;               // +0x00
    int m_size;              // +0x08
    int m_capacityAndFlags;  // +0x0C

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void clearAndDeallocate();
};

// Drops every element and releases the storage.  // src: PDB 1.10.155
template <typename T, typename Allocator>
void hkArray<T, Allocator>::clearAndDeallocate()
{
    int count = this->m_size;
    T* data = this->m_data;
    for (__int64 i = count - 1; i >= 0; --i)
        data[i].~T();

    this->m_size = 0;
    if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
    {
        hkBufFreeFn bufFree = (hkBufFreeFn)((const void**)hkContainerHeapAllocator_s_alloc.m_vtable)[4];
        bufFree(&hkContainerHeapAllocator_s_alloc, this->m_data, this->getCapacity() * (int)sizeof(T));
    }
    this->m_data = nullptr;
    this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
}

template class hkArray<hkbClipTrigger, hkContainerHeapAllocator>;
}   // namespace ns_hkArray_hkbClipTrigger_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1418b09d0
namespace ns_hkbClipGenerator_getEndOfClipLocalTime {
float hkbClipGenerator_getDurationLocalTime(void* object);

struct Data {
    char unk00[0x9c];
    float bonus;  // 9c
};

struct Object {
    char unk00[0xd0];
    Data* data;  // d0
};

// src: reasoned; hkbClipGenerator_getDurationLocalTime's value plus the data +0x9c bonus. Name unknown.
float hkbClipGenerator_getEndOfClipLocalTime(Object* object)
{
    return hkbClipGenerator_getDurationLocalTime(object) + object->data->bonus;
}
}   // namespace ns_hkbClipGenerator_getEndOfClipLocalTime

// @f4 0x1418b0ad0
namespace ns_hkArray_hkbClipTrigger_hkContainerHeapAllocator_pushBack {
extern "C" void hkArrayUtil_reserveMore(void* self, void* src, uint32_t count);
extern "C" float hkContainerHeapAllocator_s_alloc;

struct Cls {
    void* data;
    int32_t size;
    uint32_t capacity;
};

struct Src {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    void* unk10;
    uint8_t unk18;
    uint8_t unk19;
    uint8_t unk1a;
};

struct RefCounted {
    uint8_t unk00[8];
    volatile long refCount;
    uint16_t unk0c;
};

extern "C" void hkArray_hkbClipTrigger_hkContainerHeapAllocator_pushBack(Cls* self, Src* src)
{
    uint32_t cap = self->capacity & 0x3fffffff;
    if (self->size == cap) {
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, self, 0x20);
    }
    uint8_t* slot = reinterpret_cast<uint8_t*>(self->data) + (static_cast<int64_t>(self->size) << 5);
    if (slot != nullptr) {
        *reinterpret_cast<uint32_t*>(slot) = src->unk00;
        *reinterpret_cast<uint32_t*>(slot + 8) = src->unk08;
        *reinterpret_cast<void**>(slot + 0x10) = nullptr;
        void* rsi = src->unk10;
        if (rsi != nullptr && *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(rsi) + 0xa) != 0) {
            RefCounted* rc = reinterpret_cast<RefCounted*>(rsi);
            long old;
            do {
                old = rc->refCount;
                long next = old + 1;
                long delta = (next ^ old) & 0xffff;
                long desired = old ^ delta;
                if (_InterlockedCompareExchange(&rc->refCount, desired, old) == old) break;
            } while (true);
        }
        void* rdx = *reinterpret_cast<void**>(slot + 0x10);
        if (rdx != nullptr && *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(rdx) + 0xa) != 0) {
            RefCounted* rc2 = reinterpret_cast<RefCounted*>(rdx);
            long old2;
            long result;
            do {
                old2 = rc2->refCount;
                long next = old2 - 1;
                long delta = (next ^ old2) & 0xffff;
                result = old2 ^ delta;
                if (_InterlockedCompareExchange(&rc2->refCount, result, old2) == old2) break;
            } while (true);
            if ((result & 0xffff) == 0) {
                void** vtbl = *reinterpret_cast<void***>(rdx);
                reinterpret_cast<void(*)(void*)>(vtbl[3])(rdx);
            }
        }
        *reinterpret_cast<void**>(slot + 0x10) = rsi;
        *reinterpret_cast<uint8_t*>(slot + 0x18) = src->unk18;
        *reinterpret_cast<uint8_t*>(slot + 0x19) = src->unk19;
        *reinterpret_cast<uint8_t*>(slot + 0x1a) = src->unk1a;
    }
    self->size++;
}
}   // namespace ns_hkArray_hkbClipTrigger_hkContainerHeapAllocator_pushBack

// @f4 0x1418b0c30
namespace ns_hkRefPtr_hkaAnimation_setAndDontIncrementRefCount {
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

void hkRefPtr_hkaAnimation_setAndDontIncrementRefCount(RefCountedObject** slot, RefCountedObject* object)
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
}   // namespace ns_hkRefPtr_hkaAnimation_setAndDontIncrementRefCount

// @f4 0x1418b0ca0
namespace ns_hkRefPtr_hkaAnimationBinding_setAndDontIncrementRefCount {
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

void hkRefPtr_hkaAnimationBinding_setAndDontIncrementRefCount(RefCountedObject** slot, RefCountedObject* object)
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
}   // namespace ns_hkRefPtr_hkaAnimationBinding_setAndDontIncrementRefCount

// @f4 0x1418b0d10
namespace ns_hkRefPtr_hkaDefaultAnimationControl_setAndDontIncrementRefCount {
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

void hkRefPtr_hkaDefaultAnimationControl_setAndDontIncrementRefCount(RefCountedObject** slot, RefCountedObject* object)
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
}   // namespace ns_hkRefPtr_hkaDefaultAnimationControl_setAndDontIncrementRefCount

// @f4 0x1418b0d80
namespace ns_hkRefPtr_hkbClipTriggerArray_setAndDontIncrementRefCount {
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

void hkRefPtr_hkbClipTriggerArray_setAndDontIncrementRefCount(RefCountedObject** slot, RefCountedObject* object)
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
}   // namespace ns_hkRefPtr_hkbClipTriggerArray_setAndDontIncrementRefCount

// @f4 0x1418b0e60
namespace ns_hkArray_hkbClipGenerator_Echo_hkContainerHeapAllocator_setSize {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray16 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void hkArray_hkbClipGenerator_Echo_hkContainerHeapAllocator_setSize(hkArray16* self, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int32_t res;
        int cap2 = cap + cap;
        hkArrayUtil_reserve(&res, hkContainerHeapAllocator_s_alloc, self, (numElem < cap2) ? cap2 : numElem, 0x10);
    }
    self->m_size = numElem;
}
}   // namespace ns_hkArray_hkbClipGenerator_Echo_hkContainerHeapAllocator_setSize

// @f4 0x1418b0ec0
namespace ns_hkArray_hkbClipTrigger_hkContainerHeapAllocator_setSize {
// A game-side payload object; its reference-counting behaviour comes from the shared Havok base.
struct hkbEventPayload : hkReferencedObject
{
};

struct hkbEventBase
{
    int m_id;
    hkRefPtr<hkbEventPayload> m_payload;

    hkbEventBase()
      : m_id(-1), m_payload(nullptr)
    {
    }
};

struct hkbEventProperty : hkbEventBase
{
};

// src: PDB 1.10.155
struct hkbClipTrigger
{
    float m_localTime;
    hkbEventProperty m_event;
    bool m_relativeToEndOfClip;
    bool m_acyclic;
    bool m_isAnnotation;

    hkbClipTrigger()
      : m_localTime(0.0f), m_event(), m_relativeToEndOfClip(false), m_acyclic(false), m_isAnnotation(false)
    {
    }
};

// The clip-trigger array; its kept copy of the header's force-inlined setSize is 0x1418b0ec0.
struct hkbClipTriggerArray : hkArray<hkbClipTrigger, hkContainerHeapAllocator>
{
    void hkArray_hkbClipTrigger_hkContainerHeapAllocator_setSize(int size);
};

// src: PC_PDB_2019 0x1418b0ec0 (hkArray<hkbClipTrigger, hkContainerHeapAllocator>::setSize; sibling 0x1418b02f0)
void hkbClipTriggerArray::hkArray_hkbClipTrigger_hkContainerHeapAllocator_setSize(int size)
{
    setSize(size);
}
}   // namespace ns_hkArray_hkbClipTrigger_hkContainerHeapAllocator_setSize
