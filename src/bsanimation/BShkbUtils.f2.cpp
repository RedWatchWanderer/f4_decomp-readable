// Functions of bsanimation/BShkbUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSTArray.h"
#include <float.h>
#include "BSFixedString.h"
#include "shared/hkbVariableBindingSet.h"
#include "shared/hkbGeneratorPartitionInfo.h"
#include "shared/hkPseudoRandomGenerator.h"
#include "hkbGeneratorOutput.h"
#include "shared/hkbEventProperty.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/hkbEventPayload.h"

// @f4 0x141704fc0  bsanimation/BShkbUtils.cpp:1112
namespace ns_BShkbUtils_GetActiveSyncInfo {

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned int index) const { return static_cast<const T*>(this->data)[index]; }
};

template <class First, class Second> struct BSTTuple;

template <class T, class Allocator, unsigned int PageSize> class BSTObjectArena {
public:
    template <class First, class Second> unsigned int Add(First first, Second second);
};

class hkbGeneratorSyncInfo {
public:
    struct SyncPoint {
        int m_id;
        float m_time;
    };

    struct ActiveInterval {
        SyncPoint m_start;
        SyncPoint m_end;
        float m_fraction;
    };

    SyncPoint m_syncPoints[16];
    float m_duration;
    float m_localTime;
    float m_playbackSpeed;
    char m_numSyncPoints;
    hkBool m_isCyclic;
    hkBool m_isMirrored;
    hkBool m_isAdditive;
    ActiveInterval m_activeInterval;
    float m_nativePlaybackSpeed;
};

struct hkbNodeInfo;

class hkbBindable : public hkReferencedObject {
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

class hkbNode : public hkbBindable {
    hkUlong m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkInt8 m_cloneState;
    hkUint8 m_type;
    hkbNodeInfo* m_nodeInfo;
};


class hkbGenerator : public hkbNode {
public:
    hkbGeneratorPartitionInfo m_partitionInfo;
    hkbGeneratorSyncInfo* m_syncInfo;
    hkInt8 m_pad[4];
};

class hkbStateMachine;

class hkbBehaviorGraph : public hkbGenerator {
public:
    hkbNode* getNodeClone(hkbNode* nodeTemplate) const;

    hkInt8 m_variableMode;
    hkArray<hkUint16> m_uniqueIdPool;
    hkPointerMap<short, hkbStateMachine*>* m_idToStateMachineTemplateMap;
    hkArray<int> m_mirroredExternalIdMap;
    hkPseudoRandomGenerator* m_pseudoRandomGenerator;
    hkRefPtr<hkbGenerator> m_rootGenerator;
};

class hkbRagdollDriver;
class hkbRagdollInterface;
class hkbCharacterControllerDriver;
class hkbFootIkDriver;
class hkbHandIkDriver;
class hkbDockingDriver;
class hkbCharacterSetup;

class hkbCharacter : public hkReferencedObject {
public:
    hkArray<hkbCharacter*> m_nearbyCharacters;
    hkUlong m_userData;
    hkInt16 m_currentLod;
    hkInt16 m_numTracksInLod;
    hkbGeneratorOutput* m_generatorOutput;
    hkStringPtr m_name;
    hkRefPtr<hkbRagdollDriver> m_ragdollDriver;
    hkRefPtr<hkbRagdollInterface> m_ragdollInterface;
    hkRefPtr<hkbCharacterControllerDriver> m_characterControllerDriver;
    hkRefPtr<hkbFootIkDriver> m_footIkDriver;
    hkRefPtr<hkbHandIkDriver> m_handIkDriver;
    hkRefPtr<hkbDockingDriver> m_dockingDriver;
    hkRefPtr<hkReferencedObject> m_aiControlDriver;
    hkRefPtr<hkbCharacterSetup> m_setup;
    hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;
};

namespace BShkbUtils {
// src: PC_PDB_2019 0x141704fc0
bool GetActiveSyncInfo(const hkbCharacter& arCharacter, const BSTArray<BSFixedString, BSTArrayHeapAllocator>& arEventNamesAC,
                       float& arfCurrentTime, float& arfTimeMultiplier, float& arfDuration,
                       BSTObjectArena<BSTTuple<BSFixedString, float>, BSTObjectArenaScrapAlloc, 32>& arSyncPointA)
{
    const hkbBehaviorGraph* prootBehavior = arCharacter.m_behaviorGraph;
    if (prootBehavior) {
        const hkbGenerator* prootNodeClone = static_cast<hkbGenerator*>(prootBehavior->getNodeClone(prootBehavior->m_rootGenerator));
        if (prootNodeClone) {
            const hkbGeneratorSyncInfo& rsyncInfo = *prootNodeClone->m_syncInfo;
            if (rsyncInfo.m_duration != 0.0f) {
                arfCurrentTime = rsyncInfo.m_localTime;
                arfDuration = rsyncInfo.m_duration;
                arfTimeMultiplier = rsyncInfo.m_nativePlaybackSpeed;
                for (int i = 0; i < rsyncInfo.m_numSyncPoints; ++i) {
                    const hkbGeneratorSyncInfo::SyncPoint& point = rsyncInfo.m_syncPoints[i];
                    if (point.m_id >= 0 && static_cast<unsigned int>(point.m_id) < arEventNamesAC.size)
                        arSyncPointA.Add<const BSFixedString&, float>(arEventNamesAC[point.m_id], point.m_time);
                }
                return true;
            }
            return false;
        }
    }
    return false;
}
}
}   // namespace ns_BShkbUtils_GetActiveSyncInfo

// @f4 0x141705910  bsanimation/BShkbUtils.cpp:1584
namespace ns_BShkbUtils_GetTimeUntilEvent {

class hkbClipTrigger
{
public:
    float m_localTime;
    hkbEventProperty m_event;
    hkBool m_relativeToEndOfClip;
    hkBool m_acyclic;
    hkBool m_isAnnotation;

    float getTriggerTime(float duration) const
    {
        if (m_acyclic)
            return m_localTime;
        float time = m_relativeToEndOfClip ? duration + m_localTime : m_localTime;
        if (time < 0.0f)
            time = 0.0f;
        if (time > duration)
            time = duration;
        return time;
    }
};

class hkbClipTriggerArray : public hkReferencedObject
{
public:
    hkArray<hkbClipTrigger> m_triggers;
};

class hkaDefaultAnimationControl : public hkReferencedObject
{
public:
    float m_localTime;
};

class hkbNode
{
public:
    enum
    {
        CLIP_GENERATOR = 4
    };
    unsigned char nodeState[0x43];
    unsigned char m_type;
};

struct hkbNodeInfo
{
    hkbNode* m_nodeTemplate;
};

class hkbBehaviorGraph
{
public:
    unsigned char graphState[0xe0];
    hkArray<hkbNodeInfo*>* m_activeNodes;

    hkbNode* getNodeClone(hkbNode* nodeTemplate) const;
};

class hkbClipGenerator : public hkbNode
{
public:
    enum PlaybackMode
    {
        MODE_SINGLE_PLAY,
        MODE_LOOPING,
        MODE_USER_CONTROLLED,
        MODE_PING_PONG
    };

    unsigned char generatorState[0x98 - 0x44];
    hkbClipTriggerArray* m_triggers;
    unsigned int m_userPartitionMask;
    float m_cropStartAmountLocalTime;
    float m_cropEndAmountLocalTime;
    float m_startTime;
    float m_playbackSpeed;
    float m_enforcedDuration;
    float m_userControlledTimeFraction;
    short m_animationBindingIndex;
    hkEnum<PlaybackMode, signed char> m_mode;
    signed char m_flags;
    unsigned char m_animDatas[0x10];
    hkaDefaultAnimationControl* m_animationControl;
    unsigned char playbackState[0x78];
    hkBool m_atEnd;
    hkBool m_ignoreStartTime;
    hkBool m_pingPongBackward;

    float getDurationLocalTime() const;
};

namespace BShkbUtils
{
// src: PC_PDB_2019 0x141705910
float GetTimeUntilEvent(const hkbBehaviorGraph& arBehaviorGraph)
{
    const hkArray<hkbNodeInfo*>& ractive = *arBehaviorGraph.m_activeNodes;
    float best = FLT_MAX;
    for (int inode = 0; inode < ractive.getSize(); ++inode)
    {
        if (!ractive.begin()[inode] || !ractive.begin()[inode]->m_nodeTemplate ||
            ractive.begin()[inode]->m_nodeTemplate->m_type != hkbNode::CLIP_GENERATOR)
            continue;
        const hkbClipGenerator* pclip =
            static_cast<hkbClipGenerator*>(arBehaviorGraph.getNodeClone(ractive.begin()[inode]->m_nodeTemplate));
        if (!pclip || !pclip->m_triggers || !pclip->m_triggers->m_triggers.getSize())
            continue;

        float fspeed = pclip->m_playbackSpeed;
        float fduration = pclip->getDurationLocalTime();
        if (pclip->m_enforcedDuration > 0.0f)
        {
            fspeed *= fduration / pclip->m_enforcedDuration;
            fduration = pclip->m_enforcedDuration;
        }
        if (pclip->m_mode == hkbClipGenerator::MODE_PING_PONG && pclip->m_pingPongBackward)
            fspeed = -fspeed;
        if (fspeed == 0.0f || fduration <= 0.0f)
            continue;

        float flocalTime = pclip->m_animationControl->m_localTime;
        float flastEventTime = -FLT_MAX;
        float ffirstEventTime = FLT_MAX;
        float fnextEventTime = FLT_MAX;
        float fprevEventTime = -FLT_MAX;
        const hkArray<hkbClipTrigger>& triggers = pclip->m_triggers->m_triggers;
        for (int j = 0; j < triggers.getSize(); ++j)
        {
            float ftriggerTime = triggers[j].getTriggerTime(fduration);
            if (ftriggerTime < flocalTime)
            {
                if (ffirstEventTime >= ftriggerTime)
                    ffirstEventTime = ftriggerTime;
                if (fprevEventTime <= ftriggerTime)
                    fprevEventTime = ftriggerTime;
            }
            else
            {
                if (flastEventTime <= ftriggerTime)
                    flastEventTime = ftriggerTime;
                if (fnextEventTime >= ftriggerTime)
                    fnextEventTime = ftriggerTime;
            }
        }
        if (fspeed < 0.0f)
        {
            flocalTime = fduration - flocalTime;
            ffirstEventTime = fduration - flastEventTime;
            fnextEventTime = fduration - fprevEventTime;
            fspeed = -fspeed;
        }
        float delay;
        switch (pclip->m_mode)
        {
        case hkbClipGenerator::MODE_LOOPING: {
            float ftimeToNext = (fnextEventTime - flocalTime) / fspeed;
            float fwrappedTimeToFirst = ((fduration - flocalTime) + ffirstEventTime) / fspeed;
            delay = ftimeToNext < fwrappedTimeToFirst ? ftimeToNext : fwrappedTimeToFirst;
            if (delay < best)
                best = delay;
            break;
        }
        default:
            if (fduration < fnextEventTime)
                fnextEventTime = fduration;
            delay = (fnextEventTime - flocalTime) / fspeed;
            if (delay < best)
                best = delay;
            break;
        }
    }
    return best;
}
}
}   // namespace ns_BShkbUtils_GetTimeUntilEvent
