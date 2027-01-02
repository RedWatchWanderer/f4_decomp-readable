// Functions of Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "shared/hkbEventBase.h"
#include "shared/hkBitFieldBase.h"
#include "shared/hkBitFieldStorage.h"
#include "shared/hkCachedHashMap.h"
#include "shared/hkPseudoRandomGenerator.h"
#include "shared/hkStringMapOperations.h"
#include "hkbContext.h"
#include "shared/hkbEvent.h"
#include "hkbGeneratorOutput.h"
#include "shared/hkbGeneratorPartitionInfo.h"
#include "shared/hkbVariableBindingSet.h"
#include "shared/hkbVariableBounds.h"
#include "shared/hkbVariableValue.h"
#include "types/hkbBindableCollector.h"
#include "types/hkbCharacterSetup.h"
#include "types/hkbVariableValueSet.h"
#include "types/hkClass.h"
#include "enums/hkbNodeType.h"

// @f4 0x1417415d0  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph.cpp:1615
namespace ns_hkbBehaviorGraph_copyVariablesToMembersRoot {
class hkbBehaviorGraph;
class hkbVariableInfo;

struct hkbSyncVariableSetup
{
    void setRootBehavior(hkbBehaviorGraph& behavior);
    void setCurrentBehavior(hkbBehaviorGraph& behavior);
    void setCharacterSetup(const hkbCharacterSetup& setup);

    hkbVariableValueSet* m_variableValues;
    hkbVariableValueSet* m_characterPropertyValues;
    const int* m_variableIdMap;
    const int* m_characterPropertyIdMap;
    const hkbVariableInfo* m_variableInfos;
    const hkbVariableInfo* m_characterPropertyInfos;
    const hkbVariableInfo* m_rootVariableInfos;
    int m_numVariableInfos;
    int m_numCharacterPropertyInfos;
    int m_numMinMaxVariableValues;
};

class hkbBindable : public hkReferencedObject
{
public:
    virtual void collectBindables(hkbBindableCollector& collector);
    virtual unsigned int copyVariablesToMembers(hkbSyncVariableSetup& setup, hkbBehaviorGraph& rootBehavior,
                                                bool reverse);
    virtual void copyVariableToEnable(hkbSyncVariableSetup& setup, hkbBehaviorGraph& rootBehavior);
};

class hkbNode;
struct hkbNodeInfo
{
    hkbNode* m_nodeTemplate;
    hkbBindable* m_nodeClone;
    hkbBehaviorGraph* m_behavior;
};

class hkbCharacter : public hkReferencedObject
{
public:
    unsigned char m_characterData[0x68];
    const hkbCharacterSetup* m_setup;
};

class hkbContext
{
public:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_rootBehavior;
    mutable hkbBehaviorGraph* m_behavior;
};

class hkMonitorStream
{
public:
    struct TimerCommand
    {
        const char* m_command;
        hkUint32 m_time0;
        hkUint32 m_time1;
    };

    static hkMonitorStream* getInstancePtr();

    char* m_start;
    TimerCommand* m_end;
    char* m_capacity;
    TimerCommand* m_capacityMinus16;
};

extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream_m_instance;

inline hkMonitorStream* hkMonitorStream::getInstancePtr()
{
    return hkMonitorStream_m_instance.getData();
}

class hkbBehaviorGraph : public hkbBindable
{
private:
    void copyVariablesToMembersRoot(const hkbContext& context, bool reverse, bool enableOnly);

    unsigned char m_graphData[0xd0];
    const hkArray<hkbNodeInfo*>* m_activeNodes;
    unsigned char m_symbolMaps[0x28];
    hkbVariableValueSet* m_variableValueSet;
};

// src: STRING "TthkbBehaviorGraph::copyVariablesToMembersRoot"
void hkbBehaviorGraph::copyVariablesToMembersRoot(const hkbContext& context, bool reverse, bool onlyEnable)
{
    hkMonitorStream* stream = hkMonitorStream::getInstancePtr();
    hkMonitorStream::TimerCommand* command = stream->m_end;
    if (command < stream->m_capacityMinus16) {
        command->m_command = "TthkbBehaviorGraph::copyVariablesToMembersRoot";
        command->m_time0 = static_cast<hkUint32>(__rdtsc());
        stream->m_end = command + 1;
    }

    hkbBehaviorGraph* previousBehavior = context.m_behavior;
    if (m_variableValueSet) {
        hkbSyncVariableSetup syncVariableSetup;
        syncVariableSetup.setRootBehavior(*this);
        syncVariableSetup.setCharacterSetup(*context.m_character->m_setup);
        hkbBehaviorGraph* currentBehavior = 0;
        const int numActiveNodes = m_activeNodes->getSize();
        for (int i = 0; i < numActiveNodes; ++i) {
            const hkbNodeInfo& info = *(*m_activeNodes)[i];
            hkbBindable* node = info.m_nodeClone;
            context.m_behavior = info.m_behavior;
            if (info.m_behavior != currentBehavior) {
                currentBehavior = info.m_behavior;
                syncVariableSetup.setCurrentBehavior(*currentBehavior);
            }
            if (onlyEnable) {
                node->copyVariableToEnable(syncVariableSetup, *this);
            } else {
                node->copyVariablesToMembers(syncVariableSetup, *this, reverse);
            }
        }
    }
    context.m_behavior = previousBehavior;

    stream = hkMonitorStream::getInstancePtr();
    command = stream->m_end;
    if (command < stream->m_capacityMinus16) {
        command->m_command = "Et";
        command->m_time0 = static_cast<hkUint32>(__rdtsc());
        stream->m_end = command + 1;
    }
}
}   // namespace ns_hkbBehaviorGraph_copyVariablesToMembersRoot

// @f4 0x141741b50  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph.cpp:478
namespace ns_hkbBehaviorGraph_cleanupOrphanedNodes {
class hkbNode;

struct hkbNodeInfo
{
    hkbNode* m_nodeTemplate;
    char pad08[0x32];
    uint8_t m_numParents;
};

struct hkbNode
{
    char pad00[0x48];
    hkbNodeInfo* m_nodeInfo;
};

class hkbBehaviorGraph
{
public:
    void deleteNodeClone(hkbNode* node) const;
    void cleanupOrphanedNodes();

private:
    char pad00[0x128];
    hkbNode** m_recentlyCreatedClones_m_data;
    int m_recentlyCreatedClones_m_size;
};

// src: PC_PDB_2019 0x141741b50
void hkbBehaviorGraph::cleanupOrphanedNodes()
{
    int count = m_recentlyCreatedClones_m_size;
    int index = 0;
    if (count > 0)
    {
        do
        {
            hkbNodeInfo* info = m_recentlyCreatedClones_m_data[index]->m_nodeInfo;
            if (info->m_numParents == 0)
                deleteNodeClone(info->m_nodeTemplate);
            ++index;
        } while (index < count);
        m_recentlyCreatedClones_m_size = 0;
    }
    else
    {
        m_recentlyCreatedClones_m_size = index;
    }
}
}   // namespace ns_hkbBehaviorGraph_cleanupOrphanedNodes

// @f4 0x141741bd0  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph.cpp:498
namespace ns_hkbBehaviorGraph_deleteOnDeactivate {
struct hkbBehaviorGraph;
struct hkArray_hkbNodeInfo_ptr;
struct hkMemoryAllocator;
struct Object4;
struct Object5;

struct hkbBehaviorGraph
{
    uint8_t pad0[0xe0];
    hkArray_hkbNodeInfo_ptr* m_activeNodes; // +0xe0
    void deleteOnDeactivate();
};

struct hkArray_hkbNodeInfo_ptr
{
    void* m_data; // +0x0
    int m_size; // +0x8
    int m_capacityAndFlags; // +0xc
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void*, int);
};

struct Object4
{
    uint8_t pad0[0x58];
    Object5* m58; // +0x58
};

struct Object5
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree(void*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkbBehaviorGraph_cleanupOrphanedNodes(void*);
extern "C" __declspec(dllimport) Object4* __stdcall TlsGetValue(int);

void hkbBehaviorGraph::deleteOnDeactivate()
{
    hkbBehaviorGraph_cleanupOrphanedNodes(this);
    void* value7 = m_activeNodes;
    if (m_activeNodes != 0)
    {
        hkArray_hkbNodeInfo_ptr* activeNodes = m_activeNodes;
        int capacityAndFlags = m_activeNodes->m_capacityAndFlags;
        m_activeNodes->m_size = 0;
        if (capacityAndFlags >= 0)
        {
            ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(activeNodes->m_data, (capacityAndFlags & 0x3fffffff) * 8);
        }
        activeNodes->m_data = 0;
        activeNodes->m_capacityAndFlags = 0x80000000;
        Object4* memoryRouter = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        memoryRouter->m58->blockFree(activeNodes, 0x10);
        value7 = activeNodes;
    }
    m_activeNodes = 0;
}
}   // namespace ns_hkbBehaviorGraph_deleteOnDeactivate

// @f4 0x141741fb0  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph.cpp:3310
namespace ns_hkbBehaviorGraph_initCachedIdMaps {
class hkbSymbolIdMap : public hkReferencedObject
{
public:
    virtual int getExternal(int internalId) const;
    virtual int getInternal(int externalId) const;

    static inline int convertId(const hkbSymbolIdMap* sourceMap, int id, const hkbSymbolIdMap* targetMap)
    {
        if (sourceMap == targetMap) {
            return id;
        }
        if (sourceMap) {
            id = sourceMap->getExternal(id);
        }
        int mappedId = id;
        if (targetMap) {
            mappedId = targetMap->getInternal(id);
        }
        return mappedId;
    }
};

class hkbVariableInfo;

class hkbBehaviorGraphData : public hkReferencedObject
{
public:
    hkArray<float> m_attributeDefaults;
    hkArray<hkbVariableInfo> m_variableInfos;
    hkArray<hkbVariableInfo> m_characterPropertyInfos;
};

class hkbCharacterSetup;

class hkbCharacter : public hkReferencedObject
{
    unsigned char m_unrecoveredCharacterFields[0x68];

public:
    hkRefPtr<hkbCharacterSetup> m_setup;
};

class hkbCharacterSetup : public hkReferencedObject
{
public:
    const hkbSymbolIdMap* getCharacterPropertyIdMap() const;
};

class hkbBehaviorGraph : public hkReferencedObject
{
    unsigned char m_unrecoveredGraphFields[0xb8];
    hkRefPtr<hkbBehaviorGraphData> m_data;
    unsigned char m_unrecoveredLinkFields[0x28];
    hkRefPtr<hkbSymbolIdMap> m_attributeIdMap;
    hkRefPtr<hkbSymbolIdMap> m_variableIdMap;
    hkRefPtr<hkbSymbolIdMap> m_characterPropertyIdMap;
    unsigned char m_unrecoveredRuntimeFields[0x68];
    hkArray<int> m_internalToRootVariableIdMap;
    hkArray<int> m_internalToCharacterCharacterPropertyIdMap;
    hkArray<int> m_internalToRootAttributeIdMap;

    void initCachedIdMaps(hkbCharacter& character, hkbBehaviorGraph& rootBehavior);
};

// src: PC_PDB_2019 0x141741fb0
void hkbBehaviorGraph::initCachedIdMaps(hkbCharacter& character, hkbBehaviorGraph& rootBehaviorGraph)
{
    if (!m_data) {
        return;
    }

    const int numVariables = m_data->m_variableInfos.getSize();
    if (numVariables != 0) {
        m_internalToRootVariableIdMap.reserveExactly((numVariables + 3) & ~3);
        m_internalToRootVariableIdMap.setSize(numVariables);
        for (int id = 0; id < numVariables; ++id) {
            const int mappedId = hkbSymbolIdMap::convertId(m_variableIdMap, id, rootBehaviorGraph.m_variableIdMap);
            m_internalToRootVariableIdMap[id] = mappedId;
        }
    }

    const int numCharacterProperties = m_data->m_characterPropertyInfos.getSize();
    if (numCharacterProperties != 0) {
        m_internalToCharacterCharacterPropertyIdMap.reserveExactly((numCharacterProperties + 3) & ~3);
        m_internalToCharacterCharacterPropertyIdMap.setSize(numCharacterProperties);
        for (int id = 0; id < numCharacterProperties; ++id) {
            const int mappedId =
                hkbSymbolIdMap::convertId(m_characterPropertyIdMap, id, character.m_setup->getCharacterPropertyIdMap());
            m_internalToCharacterCharacterPropertyIdMap[id] = mappedId;
        }
    }

    const int numAttributes = m_data->m_attributeDefaults.getSize();
    if (numAttributes != 0) {
        m_internalToRootAttributeIdMap.reserveExactly((numAttributes + 3) & ~3);
        m_internalToRootAttributeIdMap.setSize(numAttributes);
        for (int id = 0; id < numAttributes; ++id) {
            const int mappedId = hkbSymbolIdMap::convertId(m_attributeIdMap, id, rootBehaviorGraph.m_attributeIdMap);
            m_internalToRootAttributeIdMap[id] = mappedId;
        }
    }
}
}   // namespace ns_hkbBehaviorGraph_initCachedIdMaps

// @f4 0x141742480  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph.cpp:1002
namespace ns_hkbBehaviorGraph_startEchoOnSubgraphInternal {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?startEchoOnSubgraphInternal@hkbBehaviorGraph@@AEAA_NMPEAVhkbNode@@AEAV?$hkArray@PEAUhkbNodeInfo@@UhkContainerHeapAllocator@@@@_N@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuBehavior/Behavior/hkbBehavior.h -Gd -TP
// source: Havok/Behavior/Behavior/BehaviorGraph/hkbBehaviorGraph.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
template<class T0, class T1> class hkStringMap;
class hkBitField;
struct hkJob;
class hkaBone;
class hkaFootPlacementIkSolver;
class hkaMirroredSkeleton;
class hkaSkeleton;
class hkbAttachmentManager;
class hkbBehaviorGraph;
class hkbBehaviorGraphData;
class hkbBehaviorGraphStringData;
class hkbBehaviorJob;
class hkbBindable;
class hkbBindableCollector;
class hkbCharacter;
class hkbCustomIdSelector;
class hkbEventInfo;
class hkbEventQueue;
class hkbFootIkDriver;
class hkbGenerateNodesJob;
struct hkbGenerateNodesJobNodeSetup;
class hkbGenerator;
class hkbGeneratorOutputListener;
class hkbGeneratorSyncInfo;
class hkbNode;
struct hkbNodeChildInfo;
struct hkbNodeInfo;
class hkbNodeInternalStateInfo;
struct hkbNodePartitionInfo;
class hkbPhysicsInterface;
struct hkbRoleAttribute;
class hkbSharedEventQueue;
class hkbStateListener;
class hkbStateMachine;
class hkbSymbolIdMap;
struct hkbSyncVariableSetup;
class hkbTransitionEffect;
class hkbVariableInfo;
class hkbVariableValueSet;
enum hkJobSpuType {};
enum hkJobType {};
enum hkbNodeType {};
class hkbBindable : public hkReferencedObject
{
public:
	hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
	hkArray<hkbBindable *,hkContainerHeapAllocator> m_cachedBindables;
	hkBool m_areBindablesCached;
	hkBool m_hasEnableChanged;
};
class hkbNode : public hkbBindable
{
public:
	enum CloneState {};
	unsigned __int64 m_userData;
	hkStringPtr m_name;
	unsigned short m_id;
	hkEnum<hkbNode::CloneState,signed char> m_cloneState;
	hkEnum<hkbNodeType,unsigned char> m_type;
	hkbNodeInfo* m_nodeInfo;
	virtual void hkbNodePad7();
	virtual void hkbNodePad8();
	virtual void hkbNodePad9();
	virtual void hkbNodePad10();
	virtual void hkbNodePad11();
	virtual void hkbNodePad12();
	virtual void hkbNodePad13();
	virtual void hkbNodePad14();
	virtual void hkbNodePad15();
	virtual void hkbNodePad16();
	virtual void hkbNodePad17();
	virtual void hkbNodePad18();
	virtual void hkbNodePad19();
	virtual void hkbNodePad20();
	virtual void hkbNodePad21();
	virtual void hkbNodePad22();
	virtual void hkbNodePad23();
	virtual void hkbNodePad24();
	virtual void hkbNodePad25();
	virtual void hkbNodePad26();
	virtual void hkbNodePad27();
	virtual void hkbNodePad28();
	virtual void hkbNodePad29();
	virtual void startEcho(float echoDuration);
};
class hkbGenerator : public hkbNode
{
public:
	hkbGeneratorPartitionInfo m_partitionInfo;
	hkbGeneratorSyncInfo* m_syncInfo;
	char m_pad[4];
};
class hkbBehaviorGraph : public hkbGenerator
{
public:
	class GenerateWorkingData;
	class GlobalTransitionData;
	struct StateMachineInfo;
	enum VariableMode {};
private:
	bool startEchoOnSubgraphInternal(float echoDuration, hkbNode * nodeClone, hkArray<hkbNodeInfo *,hkContainerHeapAllocator> & touched, bool abStateMachinesOnly);
public:
	hkEnum<hkbBehaviorGraph::VariableMode,signed char> m_variableMode;
	hkArray<unsigned short,hkContainerHeapAllocator> m_uniqueIdPool;
	hkPointerMap<unsigned short,hkbStateMachine *,hkContainerHeapAllocator>* m_idToStateMachineTemplateMap;
	hkArray<int,hkContainerHeapAllocator> m_mirroredExternalIdMap;
	hkPseudoRandomGenerator* m_pseudoRandomGenerator;
	hkRefPtr<hkbGenerator> m_rootGenerator;
	hkRefPtr<hkbBehaviorGraphData> m_data;
	hkRefPtr<hkbBehaviorGraph> m_template;
	hkbGenerator* m_rootGeneratorClone;
	hkArray<hkbNodeInfo *,hkContainerHeapAllocator>* m_activeNodes;
	hkRefPtr<hkbBehaviorGraph::GlobalTransitionData> m_globalTransitionData;
	hkRefPtr<hkbSymbolIdMap> m_eventIdMap;
	hkRefPtr<hkbSymbolIdMap> m_attributeIdMap;
	hkRefPtr<hkbSymbolIdMap> m_variableIdMap;
	hkRefPtr<hkbSymbolIdMap> m_characterPropertyIdMap;
	hkbVariableValueSet* m_variableValueSet;
	hkPointerMap<hkbNode *,hkbNode *,hkContainerHeapAllocator>* m_nodeTemplateToCloneMap;
	hkPointerMap<hkbStateListener *,hkbStateListener *,hkContainerHeapAllocator>* m_stateListenerTemplateToCloneMap;
	hkArray<hkbNode *,hkContainerHeapAllocator> m_recentlyCreatedClones;
	hkbNodePartitionInfo* m_nodePartitionInfo;
	int m_numIntermediateOutputs;
	hkArray<short,hkContainerHeapAllocator> m_intermediateOutputSizes;
	hkArray<hkbGenerateNodesJob *,hkContainerHeapAllocator> m_jobs;
	hkArray<void *,hkContainerHeapAllocator> m_allPartitionMemory;
	hkArray<int,hkContainerHeapAllocator> m_internalToRootVariableIdMap;
	hkArray<int,hkContainerHeapAllocator> m_internalToCharacterCharacterPropertyIdMap;
	hkArray<int,hkContainerHeapAllocator> m_internalToRootAttributeIdMap;
	unsigned short m_nextUniqueId;
	hkBool m_isActive;
	hkBool m_isLinked;
	hkBool m_updateActiveNodes;
	hkBool m_updateActiveNodesForEnable;
	hkBool m_checkNodeValidity;
	hkBool m_stateOrTransitionChanged;
};
struct hkbNodeInfo
{
	enum Flags {};
	hkbNode* m_nodeTemplate;
	hkbNode* m_nodeClone;
	hkbBehaviorGraph* m_behavior;
	hkbNode* m_rootwardmostParentClone;
	hkbNode* m_parentClone;
	hkArray<hkbNodeChildInfo,hkContainerHeapAllocator> m_activeChildren;
	short m_index;
	unsigned char m_numParents;
	unsigned char m_countParents;
	hkFlags<hkbNodeInfo::Flags,signed char> m_flags;
};
struct hkbNodeChildInfo
{
	hkbNode* m_node;
	hkbNode* m_nodeClone;
	hkBool m_ignoreEvents;
	hkBool m_reset;
	hkBool m_syncToParent;
	hkBool m_stopped;
};
class hkbStateMachine : public hkbGenerator
{
public:
	struct ActiveTransitionInfo;
	struct DelayedTransitionInfo;
	class EventPropertyArray;
	struct ProspectiveTransitionInfo;
	class StateInfo;
	class TransitionInfo;
	class TransitionInfoArray;
	struct TransitionInfoReference;
	enum StartStateMode {};
	enum StateMachineSelfTransitionMode {};
	hkbEvent m_eventToSendWhenStateOrTransitionChanges;
	hkRefPtr<hkbCustomIdSelector> m_startStateIdSelector;
	int m_startStateId;
	int m_returnToPreviousStateEventId;
	int m_randomTransitionEventId;
	int m_transitionToNextHigherStateEventId;
	int m_transitionToNextLowerStateEventId;
	int m_syncVariableIndex;
	int m_currentStateId;
	hkBool m_wrapAroundStateId;
	char m_maxSimultaneousTransitions;
	hkEnum<hkbStateMachine::StartStateMode,signed char> m_startStateMode;
	hkEnum<hkbStateMachine::StateMachineSelfTransitionMode,signed char> m_selfTransitionMode;
	hkBool m_isActive;
	hkArray<hkbStateMachine::StateInfo *,hkContainerHeapAllocator> m_states;
	hkbStateMachine::TransitionInfoArray* m_wildcardTransitions;
	hkPointerMap<int,int,hkContainerHeapAllocator>* m_stateIdToIndexMap;
	hkArray<hkbStateMachine::ActiveTransitionInfo,hkContainerHeapAllocator> m_activeTransitions;
	hkArray<unsigned char,hkContainerHeapAllocator> m_transitionFlags;
	hkArray<unsigned char,hkContainerHeapAllocator> m_wildcardTransitionFlags;
	hkArray<hkbStateMachine::DelayedTransitionInfo,hkContainerHeapAllocator> m_delayedTransitions;
	float m_timeInState;
	float m_lastLocalTime;
	int m_previousStateId;
	int m_nextStartStateIndexOverride;
	hkBool m_stateOrTransitionChanged;
	hkBool m_echoNextUpdate;
	hkBool m_hasEventlessWildcardTransitions;
	unsigned short m_sCurrentStateIndexAndEntered;
};
bool hkbBehaviorGraph::startEchoOnSubgraphInternal(float echoDuration, hkbNode * nodeClone, hkArray<hkbNodeInfo *,hkContainerHeapAllocator> & touched, bool abStateMachinesOnly)
{
    bool anyStateMachine = false;
    hkbNodeInfo* nodeInfo = nodeClone->m_nodeInfo;
    if (hkBool(nodeInfo->m_flags.get() & 2) && !hkBool(nodeInfo->m_flags.get() & 0x20))
    {
        nodeInfo->m_flags.orWith(0x20);
        touched.pushBack(nodeInfo);
        bool shouldEcho = !abStateMachinesOnly;
        bool isStateMachine = nodeClone->m_type == HKB_NODE_TYPE_STATE_MACHINE;
        if (!shouldEcho && isStateMachine)
        {
            shouldEcho = ((hkbStateMachine*)nodeClone)->m_startStateMode != (hkbStateMachine::StartStateMode)2;
        }
        if (shouldEcho)
        {
            nodeClone->startEcho(echoDuration);
            anyStateMachine = isStateMachine;
        }
        const int n = nodeInfo->m_activeChildren.getSize();
        for (int i = 0; i < n; i++)
        {
            if (startEchoOnSubgraphInternal(echoDuration, nodeInfo->m_activeChildren[i].m_nodeClone, touched, abStateMachinesOnly) || anyStateMachine)
            {
                anyStateMachine = true;
            }
        }
    }
    return anyStateMachine;
}
}   // namespace ns_hkbBehaviorGraph_startEchoOnSubgraphInternal

// @f4 0x1417425d0  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph.cpp:1063
namespace ns_hkbBehaviorGraph_setNodeTouchedInternal {
class hkbNode;
struct hkbNodeChildInfo {
    hkbNode *m_node;
    hkbNode *m_nodeClone;
    hkBool m_ignoreEvents, m_reset, m_syncToParent, m_stopped;
};

struct hkbNodeInfo {
    hkbNode *m_nodeTemplate;
    hkbNode *m_nodeClone;
    class hkbBehaviorGraph *m_behavior;
    hkbNode *m_rootwardmostParentClone;
    hkbNode *m_parentClone;
    hkArray<hkbNodeChildInfo> m_activeChildren;
    hkInt16 m_index;
    hkUint8 m_numParents;
    hkUint8 m_countParents;
    enum Flags { FLAG_NONE = 0, FLAG_IS_GENERATOR = 1 << 1, FLAG_TOUCHED = 1 << 5 };
    hkFlags<Flags, hkInt8> m_flags;
    bool isGenerator() const { return m_flags.anyIsSet(FLAG_IS_GENERATOR); }
    bool touched() const { return m_flags.anyIsSet(FLAG_TOUCHED); }
    void setTouched() { m_flags.orWith(FLAG_TOUCHED); }
};

class hkbBindable : public hkReferencedObject {
    class hkbVariableBindingSet *m_variableBindingSet;
    hkArray<hkbBindable *> m_cachedBindables;
    hkBool m_areBindablesCached, m_hasEnableChanged;
};
class hkbNode : public hkbBindable {
public:
    hkUint64 m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkInt8 m_cloneState;
    hkUint8 m_type;
    hkbNodeInfo *m_nodeInfo;
};

class hkbBehaviorGraph {
public:
    void setNodeTouchedInternal(hkbNode *nodeClone, hkArray<hkbNodeInfo *> &touchedNodeInfos);
};

// src: PC_PDB_2019 0x1417425d0
void hkbBehaviorGraph::setNodeTouchedInternal(hkbNode *nodeClone, hkArray<hkbNodeInfo *> &touchedNodeInfos) {
    hkbNodeInfo *nodeInfo = nodeClone->m_nodeInfo;
    if (nodeInfo->isGenerator() && !nodeInfo->touched()) {
        nodeInfo->setTouched();
        touchedNodeInfos.pushBack(nodeInfo);
        const int numChildren = nodeInfo->m_activeChildren.getSize();
        for (int i = 0; i < numChildren; ++i) {
            setNodeTouchedInternal(nodeInfo->m_activeChildren[i].m_nodeClone, touchedNodeInfos);
        }
    }
}
}   // namespace ns_hkbBehaviorGraph_setNodeTouchedInternal

// @f4 0x1417426a0  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph.cpp:3434
extern void hkbBehaviorGraph_addNodeReference(uint64_t, uint64_t, uint64_t, uint64_t);
extern void hkbSyncVariableSetup_setRootBehavior(uint64_t, uint64_t);
extern void hkbSyncVariableSetup_setCurrentBehavior(uint64_t, uint64_t);
extern void hkbSyncVariableSetup_setCharacterSetup(uint64_t, uint64_t);

void hkbBehaviorGraph_addRootNodeReference(int64_t self,int64_t *context,uint64_t nodeTemplate)
{
  hkbContext* pHkbContext = reinterpret_cast<hkbContext*>(context);
  uint8_t buffer58 [80];

  reinterpret_cast<int64_t&>(pHkbContext->m_behavior) = self;
  hkbSyncVariableSetup_setCharacterSetup((uint64_t)(buffer58), *(uint64_t *)(*context + 0x78));
  int64_t value1 = reinterpret_cast<int64_t&>(pHkbContext->m_rootBehavior);
  if (value1 == 0) {
    value1 = *(int64_t *)(*context + 0x80);
  }
  hkbSyncVariableSetup_setRootBehavior((uint64_t)(buffer58), (uint64_t)(value1));
  hkbSyncVariableSetup_setCurrentBehavior((uint64_t)(buffer58), (uint64_t)(reinterpret_cast<int64_t&>(pHkbContext->m_behavior)));
  reinterpret_cast<int64_t&>(pHkbContext->m_syncVariableSetup) = (int64_t)buffer58;
  hkbBehaviorGraph_addNodeReference((uint64_t)(self), (uint64_t)(context), nodeTemplate, (uint64_t)(0));
  reinterpret_cast<int64_t&>(pHkbContext->m_syncVariableSetup) = 0;
  reinterpret_cast<int64_t&>(pHkbContext->m_behavior) = 0;
}

// @f4 0x141742740  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph.cpp:3552
extern void hkbBehaviorGraph_removeNodeReference(uint64_t, uint64_t, uint64_t);
extern void hkbSyncVariableSetup_setRootBehavior(uint64_t, uint64_t);
extern void hkbSyncVariableSetup_setCurrentBehavior(uint64_t, uint64_t);
extern void hkbSyncVariableSetup_setCharacterSetup(uint64_t, uint64_t);

void hkbBehaviorGraph_removeRootNodeReference(int64_t self,int64_t *context,uint64_t nodeClone)
{
  hkbContext* pHkbContext = reinterpret_cast<hkbContext*>(context);
  uint8_t buffer58 [80];

  reinterpret_cast<int64_t&>(pHkbContext->m_behavior) = self;
  hkbSyncVariableSetup_setCharacterSetup((uint64_t)(buffer58), *(uint64_t *)(*context + 0x78));
  int64_t value1 = reinterpret_cast<int64_t&>(pHkbContext->m_rootBehavior);
  if (value1 == 0) {
    value1 = *(int64_t *)(*context + 0x80);
  }
  hkbSyncVariableSetup_setRootBehavior((uint64_t)(buffer58), (uint64_t)(value1));
  hkbSyncVariableSetup_setCurrentBehavior((uint64_t)(buffer58), (uint64_t)(reinterpret_cast<int64_t&>(pHkbContext->m_behavior)));
  reinterpret_cast<int64_t&>(pHkbContext->m_syncVariableSetup) = (int64_t)buffer58;
  hkbBehaviorGraph_removeNodeReference((uint64_t)(self), (uint64_t)(context), nodeClone);
  reinterpret_cast<int64_t&>(pHkbContext->m_syncVariableSetup) = 0;
  reinterpret_cast<int64_t&>(pHkbContext->m_behavior) = 0;
}

// @f4 0x141742cf0  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph.cpp:3575
namespace ns_hkbBehaviorGraph_removeNodeReference {
struct hkMemoryAllocator {
    virtual void Reserved0();
    virtual void blockAlloc();
    virtual void blockFree(void*, int);
    virtual void bufAlloc();
    virtual void bufFree(void*, int);
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
extern unsigned long hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
void hkArrayUtil_reserveMore(hkMemoryAllocator&, void*, int);
struct Router { char arenas[0x58]; hkMemoryAllocator* heap; };
template<class T> struct Array {
    T* data;
    int size, capacityAndFlags;
    void Append(const T& value) {
        if (size == (capacityAndFlags & 0x3fffffff))
            hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(T));
        data[size++] = value;
    }
    int Find(const T& value) {
        for (int i = 0; i < size; ++i) if (data[i] == value) return i;
        return -1;
    }
    static void Copy(T* dst, const T* src, int count) { for (int i = 0; i < count; ++i) dst[i] = src[i]; }
    void RemoveAt(int index) {
        if (--size != index) Copy(data + index, data + size, 1);
    }
    void ClearAndDeallocate(hkMemoryAllocator& allocator) {
        size = 0;
        if (capacityAndFlags >= 0) allocator.bufFree(data, (capacityAndFlags & 0x3fffffff)*sizeof(T));
        data = 0;
        capacityAndFlags = 0x80000000;
    }
};
struct hkbNode;
struct hkbBehaviorGraph;
struct ErrorString {
    const char* m_stringAndFlag;
    void hkStringPtr_ctor();
    void hkStringPtr_dtor();
};
struct Child { hkbNode* nodeTemplate; hkbNode* clone; void* edge; };
struct hkbNodeInfo {
    hkbNode* m_nodeTemplate;
    char activationData[0x20];
    Array<Child> m_activeChildren;
    short m_index;
    unsigned char m_numParents;
};
struct hkbSyncVariableSetup { void hkbSyncVariableSetup_setCurrentBehavior(hkbBehaviorGraph*); };
struct hkbCharacter { char state[0x80]; hkbBehaviorGraph* m_behaviorGraph; };
class hkbEventQueue;
class hkbSharedEventQueue;
class hkbGeneratorOutputListener;
struct hkbContext {
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_rootBehavior;
    hkbBehaviorGraph* m_behavior;
    void* m_nodeToIndexMap;
    hkbEventQueue* m_eventQueue;
    hkbSharedEventQueue* m_sharedEventQueue;
    hkbGeneratorOutputListener* m_generatorOutputListener;
    hkbSyncVariableSetup* m_syncVariableSetup;
    void SetBehavior(hkbBehaviorGraph* graph) { m_behavior = graph; m_syncVariableSetup->hkbSyncVariableSetup_setCurrentBehavior(graph); }
    hkbBehaviorGraph* GetRoot() const { return m_rootBehavior ? m_rootBehavior : m_character->m_behaviorGraph; }
};
struct hkbNode {
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void getClassType();
    virtual void DeleteThis();
    virtual void collectBindables();
    virtual int copyVariablesToMembers(hkbSyncVariableSetup*,hkbBehaviorGraph*,bool) = 0;
    virtual void copyVariableToEnable();
    virtual void activate();
    virtual void update();
    virtual void handleEvent();
    virtual void deactivate(hkbContext&) = 0;
    virtual void getMaxNumChildren();
    virtual void getChildren();
    virtual bool isValid(hkbCharacter*, ErrorString&) = 0;
    union { volatile long m_memSizeAndRefCount; struct { unsigned short refCount, memFlags; }; };
    char bindableData[0x24];
    uint64_t m_userData;
    const char* m_name;
    uint16_t m_id;
    uint8_t m_cloneState, m_type;
    hkbNodeInfo* m_nodeInfo;
    bool IsState() const { return (uint8_t)(m_type - 0x30) <= 0xf; }
    void Release() {
        if (memFlags) {
            long previous, replacement;
            do {
                previous = m_memSizeAndRefCount;
                replacement = (previous & ~0xffff) | ((previous - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, replacement, previous) != previous);
            if ((unsigned short)replacement == 0) DeleteThis();
        }
    }
};
struct Result { int m_enum; Result(const Result& other) : m_enum(other.m_enum) {} };
struct Map { Result hkMapBase_remove_uint64_hkMapOperations(hkbNode*); };
class hkPseudoRandomGenerator;
class hkbBehaviorGraphData;
class hkbSymbolIdMap;
class hkbVariableValueSet;
class hkbNodePartitionInfo;
struct hkbBehaviorGraph : hkbNode {
    char generatorData[0x40];
    Array<uint16_t> m_uniqueIdPool;
    Map* m_idToStateMachineTemplateMap;
    Array<int> m_mirroredExternalIdMap;
    hkPseudoRandomGenerator* m_pseudoRandomGenerator;
    hkbNode* m_rootGenerator;
    hkbBehaviorGraphData* m_data;
    hkbBehaviorGraph* m_template;
    hkbNode* m_rootGeneratorClone;
    Array<hkbNodeInfo*>* m_activeNodes;
    void* m_globalTransitionData;
    hkbSymbolIdMap* m_eventIdMap;
    hkbSymbolIdMap* m_attributeIdMap;
    hkbSymbolIdMap* m_variableIdMap;
    hkbSymbolIdMap* m_characterPropertyIdMap;
    hkbVariableValueSet* m_variableValueSet;
    Map* m_nodeTemplateToCloneMap;
    Map* m_stateListenerTemplateToCloneMap;
    Array<hkbNode*> m_recentlyCreatedClones;
    hkbNodePartitionInfo* m_nodePartitionInfo;
    int m_numIntermediateOutputs;
    Array<short> m_intermediateOutputSizes;
    Array<void*> m_jobs;
    Array<void*> m_allPartitionMemory;
    Array<int> m_internalToRootVariableIdMap;
    Array<int> m_internalToCharacterCharacterPropertyIdMap;
    Array<int> m_internalToRootAttributeIdMap;
    uint16_t m_nextUniqueId;
    bool m_isActive, m_isLinked, m_updateActiveNodes, m_updateActiveNodesForEnable;
    bool m_checkNodeValidity;
    void hkbBehaviorGraph_removeNodeReference(hkbContext& context, hkbNode* node);
};
void hkbBehaviorGraph::hkbBehaviorGraph_removeNodeReference(hkbContext& context, hkbNode* nodeClone) {
    hkbNodeInfo* info = nodeClone->m_nodeInfo;
    if (--info->m_numParents) return;
    ErrorString errorString;
    errorString.hkStringPtr_ctor();
    if (!m_checkNodeValidity || nodeClone->isValid(context.m_character, errorString)) {
        hkbBehaviorGraph* previousBehavior = context.m_behavior;
        if (nodeClone->m_type == 1) context.SetBehavior(static_cast<hkbBehaviorGraph*>(nodeClone));
        for (int i = 0, count = info->m_activeChildren.size; i < count; ++i)
            hkbBehaviorGraph_removeNodeReference(context, info->m_activeChildren.data[i].clone);
        context.SetBehavior(previousBehavior);
        int synchronized = nodeClone->copyVariablesToMembers(context.m_syncVariableSetup, context.GetRoot(), false);
        nodeClone->deactivate(context);
        if (synchronized) nodeClone->copyVariablesToMembers(context.m_syncVariableSetup, context.GetRoot(), true);
    }
    if (info->m_index >= 0) m_activeNodes->data[info->m_index] = 0;
    if (nodeClone->IsState()) {
        uint16_t id = nodeClone->m_id;
        m_uniqueIdPool.Append(id);
    }
    if (m_nodeTemplateToCloneMap) {
        m_nodeTemplateToCloneMap->hkMapBase_remove_uint64_hkMapOperations(info->m_nodeTemplate);
        int index = m_recentlyCreatedClones.Find(nodeClone);
        if (index != -1) m_recentlyCreatedClones.RemoveAt(index);
        hkbNodeInfo* old = nodeClone->m_nodeInfo;
        if (old) {
            old->m_activeChildren.ClearAndDeallocate(hkContainerHeapAllocator_s_alloc);
            Router* router = static_cast<Router*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
            router->heap->blockFree(old, 0x40);
        }
        nodeClone->m_nodeInfo = 0;
        nodeClone->Release();
    } else {
        hkbNodeInfo* old = nodeClone->m_nodeInfo;
        if (old) {
            old->m_activeChildren.ClearAndDeallocate(hkContainerHeapAllocator_s_alloc);
            Router* router = static_cast<Router*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
            router->heap->blockFree(old, 0x40);
        }
        nodeClone->m_nodeInfo = 0;
        if (nodeClone->IsState()) nodeClone->Release();
    }
    errorString.hkStringPtr_dtor();
}
}   // namespace ns_hkbBehaviorGraph_removeNodeReference
