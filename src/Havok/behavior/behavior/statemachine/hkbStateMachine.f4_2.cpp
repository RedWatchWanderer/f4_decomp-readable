// Functions of Havok/behavior/behavior/statemachine/hkbStateMachine in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1418996b0
namespace ns_hkbStateMachine_isValid {
class hkbCharacter;
class hkbCondition;
class hkbEventPayload;
class hkbEventPropertyArray;
class hkbGeneratorSyncInfo;
class hkbNodeInfo;
class hkbStateListener;
class hkbStateMachineStateIdSelector;
class hkbTransitionEffect;
class hkbVariableBindingSet;

class hkbBindable : public hkReferencedObject
{
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

class hkbNode : public hkbBindable
{
    hkUlong m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkInt8 m_cloneState;
    hkUint8 m_type;
    hkbNodeInfo* m_nodeInfo;
};

struct hkbGeneratorPartitionInfo
{
    hkUint32 m_boneMask[8];
    hkUint32 m_partitionMask[1];
    hkInt16 m_numBones;
    hkInt16 m_numMaxPartitions;
};

class hkbGenerator : public hkbNode
{
    hkbGeneratorPartitionInfo m_partitionInfo;
    hkbGeneratorSyncInfo* m_syncInfo;
    hkInt8 m_pad[4];
};

class hkbEventBase
{
    int m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEvent : public hkbEventBase
{
    hkbNode* m_sender;
};

class hkbStateMachine : public hkbGenerator
{
    struct TimeInterval
    {
        int m_enterEventId;
        int m_exitEventId;
        float m_enterTime;
        float m_exitTime;
    };

    class TransitionInfo
    {
    public:
        TimeInterval m_triggerInterval;
        TimeInterval m_initiateInterval;
        hkRefPtr<hkbTransitionEffect> m_transition;
        hkRefPtr<hkbCondition> m_condition;
        int m_eventId;
        int m_toStateId;
        int m_fromNestedStateId;
        int m_toNestedStateId;
        hkInt16 m_priority;
        hkUint16 m_flags;
    };

    class TransitionInfoArray : public hkReferencedObject
    {
    public:
        hkArray<TransitionInfo> m_transitions;
        bool m_hasEventlessTransitions;
        bool m_hasTimeBoundedTransitions;
    };

    class StateInfo : public hkbBindable
    {
    public:
        hkArray<hkRefPtr<hkbStateListener>> m_listeners;
        hkRefPtr<hkbEventPropertyArray> m_enterNotifyEvents;
        hkRefPtr<hkbEventPropertyArray> m_exitNotifyEvents;
        hkRefPtr<TransitionInfoArray> m_transitions;
        hkRefPtr<hkbGenerator> m_generator;
        hkStringPtr m_name;
        int m_stateId;
        float m_probability;
        hkBool m_enable;
    };

    enum StartStateMode
    {
        START_STATE_MODE_DEFAULT = 0,
        START_STATE_MODE_CHOOSER = 3
    };
    enum StateMachineSelfTransitionMode : int;

    hkbEvent m_eventToSendWhenStateOrTransitionChanges;
    hkRefPtr<hkbStateMachineStateIdSelector> m_startStateIdSelector;
    int m_startStateId;
    int m_returnToPreviousStateEventId;
    int m_randomTransitionEventId;
    int m_transitionToNextHigherStateEventId;
    int m_transitionToNextLowerStateEventId;
    int m_syncVariableIndex;
    int m_currentStateId;
    hkBool m_wrapAroundStateId;
    hkInt8 m_maxSimultaneousTransitions;
    hkEnum<StartStateMode, hkInt8> m_startStateMode;
    hkEnum<StateMachineSelfTransitionMode, hkInt8> m_selfTransitionMode;
    hkBool m_isActive;
    hkArray<StateInfo*> m_states;
    hkRefPtr<TransitionInfoArray> m_wildcardTransitions;

    static_assert(sizeof(TransitionInfo) == 0x48, "TransitionInfo layout");

public:
    int getStateIndex(int stateId) const;
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorString) const;
};

static_assert(sizeof(hkbBindable) == 0x30, "hkbBindable layout");
static_assert(sizeof(hkbGenerator) == 0x88, "hkbGenerator layout");

// src: PC_PDB_2019 0x1418996b0
bool hkbStateMachine::isValid(const hkbCharacter*, hkStringPtr& errorString) const
{
    if (m_states.getSize() == 0) {
        errorString = "There must be at least one state.";
        return false;
    }
    if (m_startStateMode.val() == START_STATE_MODE_DEFAULT && getStateIndex(m_startStateId) == -1) {
        errorString = "The start state ID is invalid.";
        return false;
    }
    if (m_startStateMode.val() == START_STATE_MODE_CHOOSER && !m_startStateIdSelector.val()) {
        errorString = "You must provide a start state chooser.";
        return false;
    }
    if (m_states.getSize() > 32768) {
        errorString = "You have too many states in this graph for a state machine optimization.";
        return false;
    }

    hkStringBuf errors;
    for (int stateIndex = 0; stateIndex < m_states.getSize(); ++stateIndex) {
        const StateInfo* state = m_states[stateIndex];
        const TransitionInfoArray* transitions = state->m_transitions;
        if (transitions) {
            for (int transitionIndex = 0; transitionIndex < transitions->m_transitions.getSize(); ++transitionIndex) {
                const TransitionInfo& transition = transitions->m_transitions[transitionIndex];
                if (transition.m_eventId == -1 && !transition.m_condition.val()) {
                    hkStringBuf message("Transition from state ");
                    message += state->m_name.cString();
                    message += " to state ";
                    message += m_states[getStateIndex(transition.m_toStateId)]->m_name.cString();
                    message += " should have either have a valid event or a condition.\n";
                    errors += message.cString();
                }
            }
        }
    }

    const TransitionInfoArray* wildcardTransitions = m_wildcardTransitions;
    if (wildcardTransitions) {
        for (int transitionIndex = 0; transitionIndex < wildcardTransitions->m_transitions.getSize(); ++transitionIndex) {
            const TransitionInfo& transition = wildcardTransitions->m_transitions[transitionIndex];
            if (transition.m_eventId == -1 && !transition.m_condition.val()) {
                hkStringBuf message("Wildcard transition to state ");
                message += m_states[getStateIndex(transition.m_toStateId)]->m_name.cString();
                message += " should have either have a valid event or a condition.\n";
                errors += message.cString();
            }
        }
    }

    if (errors.getLength() == 0) {
        return true;
    }
    errorString = errors.cString();
    return false;
}
}   // namespace ns_hkbStateMachine_isValid

// @f4 0x141899a70
namespace ns_hkbStateMachine_cloneNode {
class hkMemoryAllocator
{
public:
	virtual void Unk00();
	virtual void* blockAlloc(int32_t a_numBytes);
};

struct hkMemoryRouter
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	uint64_t unk20;
	uint64_t unk28;
	uint64_t unk30;
	uint64_t unk38;
	uint64_t unk40;
	uint64_t unk48;
	uint64_t unk50;
	hkMemoryAllocator* heap;  // 58
};

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long a_index);
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkbBehaviorGraph;
class hkbNode;

class hkbStateMachine
{
public:
	static void* operator new(size_t a_size)
	{
		hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
		return router->heap->blockAlloc(static_cast<int32_t>(a_size));
	}
	static void operator delete(void*, size_t) {}

	virtual hkbNode* cloneNode(hkbBehaviorGraph& rootBehavior) const;

	uint8_t unk08[0x140];

protected:
	hkbStateMachine(const hkbStateMachine& sm, hkbBehaviorGraph& rootBehavior);
};

// src: PC_PDB_2019 0x141899a70
hkbNode* hkbStateMachine::cloneNode(hkbBehaviorGraph& rootBehavior) const
{
	return reinterpret_cast<hkbNode*>(new hkbStateMachine(*this, rootBehavior));
}
}   // namespace ns_hkbStateMachine_cloneNode

// @f4 0x141899ad0
namespace ns_hkbStateMachine_getInternalStateUser {
class hkbBehaviorGraph;
class hkbBindableCollector;
class hkbCharacter;
class hkbContext;
class hkbEvent;
class hkbGeneratorSyncInfo;
class hkbNode;
class hkbNodeInternalStateInfo;
struct hkbSyncVariableSetup;

class hkbBindable : public hkReferencedObject
{
public:
    virtual void collectBindables(hkbBindableCollector& collector);
    virtual unsigned int copyVariablesToMembers(hkbSyncVariableSetup& setup, hkbBehaviorGraph& graph, bool reverse);
    virtual void copyVariableToEnable(hkbSyncVariableSetup& setup, hkbBehaviorGraph& graph);

private:
    unsigned char m_bindingData[0x28];
};

struct hkbNodeInfo
{
    hkbNode* m_nodeTemplate;
    hkbNode* m_nodeClone;
    unsigned char m_childData[0x2c];
    char m_flags;

    enum FlagBit
    {
        ACTIVE = 4,
        SAVED_STATE_FLAG = 6
    };

    bool getFlag(FlagBit bit) const { return (static_cast<unsigned int>(m_flags) >> bit) & 1; }
};

class hkbNode : public hkbBindable
{
public:
    virtual void activate(const hkbContext& context);
    virtual void update(const hkbContext& context, float timestep);
    virtual void handleEvent(const hkbContext& context, hkbEvent event);
    virtual void deactivate(const hkbContext& context);
    virtual int getMaxNumChildren();
    virtual void getInternalStateUser(const hkbBehaviorGraph& graph, hkReferencedObject& state) const;
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& error) const;
    virtual void setInternalStateUser(const hkbContext& context, const hkReferencedObject& state,
        hkPointerMap<short, const hkbNodeInternalStateInfo*, hkContainerHeapAllocator>& stateInfo);
    virtual hkbNode* cloneNode(hkbBehaviorGraph& graph) const;
    virtual hkReferencedObject* createInternalState();
    virtual void getInternalState(hkReferencedObject& state) const;

    hkStringPtr m_name;
    short m_id;
    hkbNodeInfo* m_nodeInfo;
};

class hkbGenerator : public hkbNode
{
public:
    unsigned char m_generatorData[0x28];
    hkbGeneratorSyncInfo* m_syncInfo;
    unsigned char m_partitionData[0x18];
};

class hkbTransitionEffect : public hkbGenerator
{};

class hkbBehaviorGraph
{
public:
    hkbNode* getNodeClone(hkbNode* node) const;

    bool isActive(const hkbNode* node) const
    {
        const hkbNode* clone = getNodeClone(const_cast<hkbNode*>(node));
        return clone && clone->m_nodeInfo && clone->m_nodeInfo->getFlag(hkbNodeInfo::ACTIVE);
    }
};

class hkbGeneratorSyncInfo
{
    unsigned char m_syncState[0xa8];
};

class hkbReferencedGeneratorSyncInfo : public hkReferencedObject
{
public:
    explicit hkbReferencedGeneratorSyncInfo(const hkbGeneratorSyncInfo& syncInfo);

private:
    hkbGeneratorSyncInfo m_syncInfo;
};

class hkbNodeInternalStateInfo : public hkReferencedObject
{
public:
    hkbNodeInternalStateInfo() {}
    virtual ~hkbNodeInternalStateInfo();

    hkRefPtr<hkbReferencedGeneratorSyncInfo> m_syncInfo;
    hkStringPtr m_name;
    hkRefPtr<hkReferencedObject> m_internalState;
    short m_nodeId;
    bool m_isActive;
    bool m_savedStateFlag;
};

class hkbStateMachine : public hkbGenerator
{
public:
    struct ActiveTransitionInfo
    {
        ~ActiveTransitionInfo();

        hkbTransitionEffect* m_transitionEffect;
        hkbNodeInternalStateInfo* m_transitionEffectInternalState;
        unsigned char m_transitionData[0x18];
    };

    virtual void getInternalStateUser(const hkbBehaviorGraph& graph, hkReferencedObject& state) const;

private:
    unsigned char m_stateMachineData[0x58];
    hkArray<ActiveTransitionInfo> m_activeTransitions;
};

class hkbStateMachineInternalState : public hkReferencedObject
{
public:
    hkArray<hkbStateMachine::ActiveTransitionInfo> m_activeTransitions;

private:
    unsigned char m_stateData[0x48];
};

static_assert(sizeof(hkbNodeInfo) == 0x40, "node info layout");
static_assert(sizeof(hkbNodeInternalStateInfo) == 0x30, "node snapshot layout");
static_assert(sizeof(hkbReferencedGeneratorSyncInfo) == 0xb8, "sync snapshot layout");
static_assert(sizeof(hkbStateMachine::ActiveTransitionInfo) == 0x28, "active transition layout");
static_assert(sizeof(hkbStateMachineInternalState) == 0x68, "state machine snapshot layout");

// src: shared symbol map (hkbStateMachine::getInternalStateUser)
void hkbStateMachine::getInternalStateUser(const hkbBehaviorGraph& graph, hkReferencedObject& state) const
{
    hkbStateMachineInternalState& stateMachineState = static_cast<hkbStateMachineInternalState&>(state);
    for (int index = m_activeTransitions.getSize() - 1; index >= 0; --index) {
        hkbTransitionEffect* effect = m_activeTransitions[index].m_transitionEffect;
        if (graph.isActive(effect)) {
            hkReferencedObject* effectState = effect->createInternalState();
            if (effectState) {
                effect->getInternalState(*effectState);
                hkbNodeInternalStateInfo* stateInfo = new hkbNodeInternalStateInfo;
                stateInfo->m_internalState.setAndDontIncrementRefCount(effectState);
                const hkbNodeInfo& nodeInfo = *effect->m_nodeInfo;
                stateInfo->m_syncInfo.setAndDontIncrementRefCount(new hkbReferencedGeneratorSyncInfo(*effect->m_syncInfo));
                stateInfo->m_isActive = nodeInfo.getFlag(hkbNodeInfo::ACTIVE);
                stateInfo->m_savedStateFlag = nodeInfo.getFlag(hkbNodeInfo::SAVED_STATE_FLAG);
                stateInfo->m_name = effect->m_name;
                stateInfo->m_nodeId = effect->m_id;
                stateMachineState.m_activeTransitions[index].m_transitionEffectInternalState = stateInfo;
            }
        } else {
            stateMachineState.m_activeTransitions.removeAtAndCopy(index);
        }
    }
}
}   // namespace ns_hkbStateMachine_getInternalStateUser

// @f4 0x14189c300
namespace ns_hkbStateMachine_findValidTransitions_hkbStateMachine {
class hkbBehaviorGraph;
class hkbCharacter;
class hkbContext;
class hkbBindableCollector;
class hkbEvent;
class hkbStateListener;
class hkbTransitionEffect;
class hkbStateChooser;
struct hkbSyncVariableSetup;

class hkbBindable : public hkReferencedObject
{
public:
    virtual void collectBindables(hkbBindableCollector& collector);
    virtual unsigned int copyVariablesToMembers(hkbSyncVariableSetup& setup, hkbBehaviorGraph& graph, bool reverse);
    virtual void copyVariableToEnable(hkbSyncVariableSetup& setup, hkbBehaviorGraph& graph);

private:
    hkUint8 m_bindableData[0x20];
};

class hkbNode : public hkbBindable
{
public:
    struct ChildrenInfo;

    virtual void activate(const hkbContext& context);
    virtual void update(const hkbContext& context, hkReal timestep);
    virtual void handleEvent(const hkbContext& context, hkbEvent event);
    virtual void deactivate(const hkbContext& context);
    virtual int getMaxNumChildren(int flags);
    virtual void getChildren(int flags, ChildrenInfo& children);
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorString) const;

private:
    hkUint8 m_nodeData[0x20];
};

class hkbGenerator : public hkbNode
{
private:
    hkUint8 m_generatorData[0x38];
};

class hkbCharacter : public hkReferencedObject
{
public:
    __forceinline const hkbBehaviorGraph* getBehaviorGraph() const { return m_behaviorGraph; }

private:
    hkUint8 m_characterData[0x70];
    hkbBehaviorGraph* m_behaviorGraph;
};

class hkbBehaviorGraph : public hkbGenerator
{
public:
    __forceinline bool shouldValidateGenerators() const { return m_validateGenerators; }

private:
    hkUint8 m_behaviorGraphData[0x126];
    bool m_validateGenerators;
};

class hkbContext
{
public:
    __forceinline hkbCharacter* getCharacter() const { return m_character; }
    __forceinline const hkbBehaviorGraph* getBehavior() const
    {
        return m_behavior ? m_behavior : m_character->getBehaviorGraph();
    }

private:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_behavior;
};

class hkbCondition : public hkReferencedObject
{
public:
    virtual bool isTrue(const hkbContext& context) const = 0;
};

class hkbStateMachine : public hkbGenerator
{
public:
    int getStateIndex(int stateId) const;

    struct TimeInterval
    {
        int m_enterEventId;
        int m_exitEventId;
        hkReal m_enterTime;
        hkReal m_exitTime;
    };

    class TransitionInfo
    {
    public:
        enum TransitionFlags
        {
            FLAG_USE_TRIGGER_INTERVAL = 0x1,
            FLAG_DISABLED = 0x20,
            FLAG_DISALLOW_RETURN_TO_PREVIOUS_STATE = 0x40,
            FLAG_DISALLOW_RANDOM_TRANSITION = 0x80,
            FLAG_DISABLE_CONDITION = 0x100,
            FLAG_ALLOW_SELF_TRANSITION_BY_TRANSITION_FROM_ANY_STATE = 0x200,
            FLAG_IS_LOCAL_WILDCARD = 0x800,
            FLAG_FROM_NESTED_STATE_ID_IS_VALID = 0x1000,
        };

        TimeInterval m_triggerInterval;
        TimeInterval m_initiateInterval;
        hkRefPtr<hkbTransitionEffect> m_transition;
        hkRefPtr<hkbCondition> m_condition;
        int m_eventId;
        int m_toStateId;
        int m_fromNestedStateId;
        int m_toNestedStateId;
        hkInt16 m_priority;
        hkFlags<TransitionFlags, hkInt16> m_flags;
    };

    class TransitionInfoArray : public hkReferencedObject
    {
    public:
        hkArray<TransitionInfo> m_transitions;
    };

    class StateInfo : public hkbBindable
    {
    public:
        hkArray<hkRefPtr<hkbStateListener> > m_listeners;
        hkRefPtr<hkReferencedObject> m_enterNotifyEvents;
        hkRefPtr<hkReferencedObject> m_exitNotifyEvents;
        hkRefPtr<TransitionInfoArray> m_transitions;
        hkRefPtr<hkbGenerator> m_generator;
        hkStringPtr m_name;
        int m_stateId;
        hkReal m_probability;
        hkBool m_enable;
    };

    struct TransitionInfoReference
    {
        TransitionInfoReference() : m_fromStateIndex(-2), m_transitionIndex(-1), m_stateMachineId(-1) {}

        hkInt16 m_fromStateIndex;
        hkInt16 m_transitionIndex;
        hkInt16 m_stateMachineId;
    };

private:
    void findValidTransitions(const hkbStateMachine* nestedStateMachine, hkInt16 fromStateIndex, int eventId,
        int toStateId, bool ignoreEventId, bool ignoreToStateId, bool isLocalWildcard, const hkbContext& context,
        hkArray<TransitionInfoReference>& validTransitions);

    hkUint8 m_startStateData[0x24];
    int m_returnToPreviousStateEventId;
    int m_randomTransitionEventId;
    hkUint8 m_stateChangeEvents[0xc];
    int m_currentStateId;
    hkUint8 m_transitionSettings[0xc];
    hkArray<hkRefPtr<StateInfo> > m_states;
    hkRefPtr<TransitionInfoArray> m_wildcardTransitions;
    hkUint8 m_activeTransitionData[0x18];
    hkArray<hkUint8> m_transitionFlags;
    hkArray<hkUint8> m_wildcardTransitionFlags;
    hkUint8 m_delayedTransitionData[0x18];
    int m_previousStateId;
};

static_assert(sizeof(hkbGenerator) == 0x88, "hkbGenerator layout");
static_assert(sizeof(hkbStateMachine::TransitionInfo) == 0x48, "TransitionInfo layout");
static_assert(sizeof(hkbStateMachine::TransitionInfoReference) == 6, "TransitionInfoReference layout");

// src: reasoned from the assigned decorated symbol
void hkbStateMachine::findValidTransitions(const hkbStateMachine* nestedStateMachine, hkInt16 fromStateIndex, int eventId,
    int toStateId, bool ignoreEventId, bool ignoreToStateId, bool isLocalWildcard, const hkbContext& context,
    hkArray<TransitionInfoReference>& validTransitions)
{
    const TransitionInfoArray* transitionArray =
        fromStateIndex == -1 ? m_wildcardTransitions.val() : m_states[fromStateIndex]->m_transitions.val();
    const hkArray<hkUint8>& transitionFlags = fromStateIndex == -1 ? m_wildcardTransitionFlags : m_transitionFlags;
    if (!transitionArray) {
        return;
    }

    for (int i = 0; i < transitionArray->m_transitions.getSize(); ++i) {
        const TransitionInfo& transition = transitionArray->m_transitions[i];
        const bool inTriggerInterval = (transitionFlags[i] & TransitionInfo::FLAG_USE_TRIGGER_INTERVAL) != 0;
        if (!ignoreEventId && transition.m_eventId != eventId) {
            if (eventId == -1) {
                continue;
            }
            if (!(eventId == m_returnToPreviousStateEventId && transition.m_toStateId == m_previousStateId &&
                    m_previousStateId != m_currentStateId &&
                    transition.m_flags.noneIsSet(TransitionInfo::FLAG_DISALLOW_RETURN_TO_PREVIOUS_STATE)) &&
                !(eventId == m_randomTransitionEventId &&
                    transition.m_flags.noneIsSet(TransitionInfo::FLAG_DISALLOW_RANDOM_TRANSITION))) {
                continue;
            }
        }
        if (!ignoreToStateId && transition.m_toStateId != toStateId) {
            continue;
        }
        if (isLocalWildcard &&
            (transition.m_flags.noneIsSet(TransitionInfo::FLAG_IS_LOCAL_WILDCARD) ||
                (m_currentStateId == transition.m_toStateId &&
                    transition.m_flags.noneIsSet(TransitionInfo::FLAG_ALLOW_SELF_TRANSITION_BY_TRANSITION_FROM_ANY_STATE)))) {
            continue;
        }
        if (transition.m_flags.anyIsSet(TransitionInfo::FLAG_USE_TRIGGER_INTERVAL) && !inTriggerInterval) {
            continue;
        }
        if (transition.m_flags.anyIsSet(TransitionInfo::FLAG_DISABLED)) {
            continue;
        }
        if (transition.m_flags.anyIsSet(TransitionInfo::FLAG_FROM_NESTED_STATE_ID_IS_VALID) &&
            (!nestedStateMachine || transition.m_fromNestedStateId != nestedStateMachine->m_currentStateId)) {
            continue;
        }

        bool isValid;
        {
            hkStringPtr errorString;
            const StateInfo& toState = *m_states[getStateIndex(transition.m_toStateId)].val();
            isValid = toState.m_enable &&
                (!context.getBehavior()->shouldValidateGenerators() ||
                    (toState.m_generator.val() && toState.m_generator->isValid(context.getCharacter(), errorString))) &&
                (!transition.m_condition.val() || transition.m_flags.anyIsSet(TransitionInfo::FLAG_DISABLE_CONDITION) ||
                    transition.m_condition->isTrue(context));
        }
        if (isValid) {
            TransitionInfoReference& reference = validTransitions.expandOne();
            reference.m_transitionIndex = static_cast<hkInt16>(i);
            reference.m_fromStateIndex = fromStateIndex;
        }
    }
}
}   // namespace ns_hkbStateMachine_findValidTransitions_hkbStateMachine

// @f4 0x14189fa20
namespace ns_hkbStateMachine_updateActiveTransitions {
class hkbAttachmentManager;
class hkbBehaviorGraph;
class hkbBindableCollector;
class hkbCharacter;
class hkbContext;
class hkbCustomIdSelector;
class hkbEventPayload;
class hkbEventQueue;
class hkbGenerator;
class hkbGeneratorOutput;
class hkbGeneratorOutputListener;
class hkbGeneratorSyncInfo;
class hkbNode;
class hkbNodeInternalStateInfo;
class hkbPhysicsInterface;
class hkbSharedEventQueue;
class hkbSyncVariableSetup;
class hkbVariableBindingSet;

// src: reasoned layout of child traversal records
struct hkbNodeChildInfo
{
    hkbNode* m_node;
    hkbBehaviorGraph* m_behavior;
    int m_flags;
    int m_childIndex;
};

// src: reasoned layout of the node's runtime traversal state
struct hkbNodeInfo
{
    bool isActive() const { return ((static_cast<unsigned int>(m_flags) >> 4) & 1) != 0; }

    hkArray<hkbNodeChildInfo> m_children;
    hkArray<hkbNode*> m_parents;
    hkbBehaviorGraph* m_behavior;
    hkbNode* m_node;
    hkbGeneratorSyncInfo* m_syncInfo;
    int m_depth;
    signed char m_flags;
};

// src: modding community layouts and virtual names
class hkbBindable : public hkReferencedObject
{
public:
    virtual void collectBindables(hkbBindableCollector& collector);
    virtual unsigned int copyVariablesToMembers(hkbSyncVariableSetup& setup, hkbBehaviorGraph& behavior);
    virtual void copyVariableToEnable(hkbSyncVariableSetup& setup, hkbBehaviorGraph& behavior);

protected:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
};

// src: modding community layouts and virtual names
struct hkbEvent
{
    int m_id;
    hkbEventPayload* m_payload;
    hkbNode* m_sender;
};

// src: modding community layouts and virtual names
class hkbNode : public hkbBindable
{
public:
    enum GetChildrenFlag
    {
        ACTIVE_ONLY = 1
    };

    struct ChildrenInfo
    {
        hkArray<hkbNodeChildInfo>& m_childInfos;
    };

    virtual void activate(const hkbContext& context);
    virtual void update(const hkbContext& context, float timestep);
    virtual void deactivate(const hkbContext& context);
    virtual void handleEvent(const hkbContext& context, hkbEvent event);
    virtual int getMaxNumChildren(int flags);
    virtual void getChildren(int flags, ChildrenInfo& childrenInfo);
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& error) const;
    virtual hkbNode* cloneNode(hkbBehaviorGraph& behavior) const;
    virtual void precompute(const hkbContext& context);
    virtual hkReferencedObject* createInternalState();
    virtual void getInternalState(hkReferencedObject& state) const;
    virtual void setInternalState(const hkReferencedObject& state);
    virtual void getInternalStateUser(const hkbBehaviorGraph& graph, hkReferencedObject& state) const;
    virtual void getActiveVariablesSpecial(hkPointerMap<int, bool>& variables) const;

    bool isActive() const { return m_nodeInfo && m_nodeInfo->isActive(); }

protected:
    hkUlong m_userData;
    hkStringPtr m_name;
    short m_id;
    signed char m_cloneState;
    signed char m_nodeType;
    hkbNodeInfo* m_nodeInfo;
};

// src: reasoned layout of bone and partition masks
struct hkbGeneratorPartitionInfo
{
    hkUint32 m_boneMask[8];
    hkUint32 m_partitionMask;
    short m_numBones;
    short m_numPartitions;
    short m_numLodBones;
};

// src: modding community layouts and virtual names
class hkbGenerator : public hkbNode
{
public:
    virtual void generate(const hkbContext& context, hkbGeneratorOutput& output);
    virtual void updateSync(const hkbContext& context);
    virtual void preUpdate(const hkbContext& context, float timestep);
    virtual bool canRecycleOutput() const;
    virtual void setLocalTime(const hkbContext& context, float time);
    virtual void computePartitionInfo(const hkArray<hkbNodeChildInfo>& children, const hkbContext& context);

protected:
    hkbGeneratorSyncInfo* m_syncInfo;
    hkbGeneratorPartitionInfo m_partitionInfo;
    int m_cachedOutputIndex;
};

class hkbStateMachine;

// src: modding community virtual names
class hkbTransitionEffect : public hkbGenerator
{
public:
    virtual void setParentStateMachine(const hkbContext& context, const hkbStateMachine& stateMachine);
    virtual void computePatchedBindings(const hkbContext& context, const hkbBehaviorGraph& behavior);
    virtual void setFromGenerator(hkbGenerator* generator);
    virtual bool isDone();
};

// src: PC_PDB_2019 0x14173d880
class hkbBehaviorGraph
{
public:
    hkbNode* getNodeClone(hkbNode* node) const;
};

// src: reasoned layout of character setup and drivers
class hkbCharacter : public hkReferencedObject
{
public:
    hkArray<hkbCharacter*> m_nearbyCharacters;
    short m_currentLod;
    short m_numTracksInLod;
    hkStringPtr m_name;
    class hkbCharacterSetup* m_setup;
    class hkbProjectAssetManager* m_assetManager;
    class hkbRagdollDriver* m_ragdollDriver;
    class hkbCharacterControllerDriver* m_characterControllerDriver;
    class hkbFootIkDriver* m_footIkDriver;
    class hkbHandIkDriver* m_handIkDriver;
    class hkbDockingDriver* m_dockingDriver;
    class hkbAnimationBindingSet* m_animationBindingSet;
    class hkbWorld* m_world;
    hkbGeneratorOutput* m_output;
    hkbBehaviorGraph* m_behaviorGraph;
};

// src: PC_PDB_2019 0x14189fa20
class hkbContext
{
public:
    const hkbBehaviorGraph* getRootBehavior() const
    {
        const hkbBehaviorGraph* rootBehavior = m_rootBehavior;
        if (!rootBehavior) {
            rootBehavior = m_character->m_behaviorGraph;
        }
        return rootBehavior;
    }

private:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_rootBehavior;
    hkbBehaviorGraph* m_behavior;
    const hkPointerMap<const hkbNode*, int>* m_nodeToIndexMap;
    hkbEventQueue* m_eventQueue;
    hkbSharedEventQueue* m_sharedEventQueue;
    hkbGeneratorOutputListener* m_generatorOutputListener;
    hkbSyncVariableSetup* m_syncVariableSetup;
    hkBool m_eventTriggeredTransition;
    hkPointerMap<short, const hkbNodeInternalStateInfo*>* m_nodeIdToInternalState;
    hkRefPtr<hkbPhysicsInterface> m_physicsInterface;
    hkbAttachmentManager* m_attachmentManager;
};

// src: PC_PDB_2019 0x1416a5aa0
template <class T>
class hkLocalArray : public hkArray<T>
{
public:
    explicit __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        m_initialData = this->m_data;
        this->m_capacityAndFlags = capacity | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    __forceinline ~hkLocalArray()
    {
        if (m_initialData == this->m_data) {
            this->clear();
        }
        hkDeallocateStack(m_initialData, m_initialCapacity);
    }

private:
    T* m_initialData;
    int m_initialCapacity;
};

// src: PC_PDB_2019 0x14189fa20
class hkbStateMachine : public hkbGenerator
{
    struct StateInfo;
    struct TransitionInfoArray;
    struct DelayedTransitionInfo;
    enum StartStateMode { START_STATE_MODE_DEFAULT };
    enum StateMachineSelfTransitionMode { SELF_TRANSITION_MODE_DEFAULT };

    // src: reasoned layout of an active transition record
    struct ActiveTransitionInfo
    {
        hkRefPtr<hkbTransitionEffect> m_transitionEffect;
        hkbGenerator* m_fromGenerator;
        hkbGenerator* m_toGenerator;
        int m_fromStateId;
        int m_toStateId;
        int m_transitionIndex;
        float m_timeInTransition;
    };

    void updateActiveTransitions(const hkbContext& context);
    void endTransition(int transitionIndex, const hkbContext& context, bool deactivateEffect); // src: PC_PDB_2019 0x14189e970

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
    hkEnum<StartStateMode, signed char> m_startStateMode;
    hkEnum<StateMachineSelfTransitionMode, signed char> m_selfTransitionMode;
    hkBool m_isActive;
    hkArray<StateInfo*> m_states;
    TransitionInfoArray* m_wildcardTransitions;
    hkPointerMap<int, int>* m_stateIdToIndexMap;
    hkArray<ActiveTransitionInfo> m_activeTransitions;
    hkArray<unsigned char> m_transitionFlags;
    hkArray<unsigned char> m_wildcardTransitionFlags;
    hkArray<DelayedTransitionInfo> m_delayedTransitions;
    float m_timeInState;
    float m_lastLocalTime;
    int m_previousStateId;
    int m_nextStartStateIndexOverride;
    hkBool m_stateOrTransitionChanged;
    hkBool m_echoNextUpdate;
    hkBool m_hasEventlessWildcardTransitions;
    unsigned short m_sCurrentStateIndexAndEntered;
};

static_assert(sizeof(hkbGenerator) == 136, "Generator layout");
static_assert(sizeof(hkbStateMachine) == 328, "State machine layout");
static_assert(sizeof(hkbNodeChildInfo) == 24, "Child record layout");

// src: PC_PDB_2019 0x14189fa20
void hkbStateMachine::updateActiveTransitions(const hkbContext& context)
{
    const int numActiveTransitions = m_activeTransitions.getSize();
    const hkbBehaviorGraph* rootBehavior = context.getRootBehavior();
    for (int i = numActiveTransitions - 1; i >= 0; --i) {
        hkbTransitionEffect* effect = m_activeTransitions[i].m_transitionEffect;
        bool interrupted = false;
        hkbNode* clone = rootBehavior->getNodeClone(effect);
        if (!clone || !clone->isActive() || effect->isDone()) {
            interrupted = true;
        } else if (i < numActiveTransitions - 1) {
            hkbTransitionEffect* nextEffect = m_activeTransitions[i + 1].m_transitionEffect;
            hkLocalArray<hkbNodeChildInfo> childInfos(nextEffect->getMaxNumChildren(hkbNode::ACTIVE_ONLY));
            hkbNode::ChildrenInfo childrenInfo = {childInfos};
            nextEffect->getChildren(hkbNode::ACTIVE_ONLY, childrenInfo);

            const int numChildren = childInfos.getSize();
            for (int childIndex = 0; childIndex < numChildren; ++childIndex) {
                if (childInfos[childIndex].m_node == effect) {
                    goto foundTransitionChild;
                }
            }
            interrupted = true;
        foundTransitionChild:;
        }
        if (interrupted) {
            endTransition(i, context, true);
            break;
        }
    }
}
}   // namespace ns_hkbStateMachine_updateActiveTransitions
