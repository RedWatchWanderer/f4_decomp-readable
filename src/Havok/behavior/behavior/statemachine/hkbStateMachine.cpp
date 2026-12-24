// Functions of Havok/behavior/behavior/statemachine/hkbStateMachine in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <cstdint>
#include <new>
#include <intrin.h>

// @f4 0x141898ab0
namespace ns_hkbStateMachine_collectBindables {
struct Visitor {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* arg);
};

struct VisitorVtable {
    void (*accept)(void* self, void* arg);
};

struct VisitorArg {
    VisitorVtable* vtable;
};

struct Child {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void accept(VisitorArg* visitor);
};

struct Container {
    uint8_t unk000[0xd0];
    Child** children;
    int childCount;
};

void hkbStateMachine_collectBindables(Container* container, VisitorArg* visitor)
{
    visitor->vtable->accept(visitor, container);

    int count = container->childCount;
    for (int i = 0; i < count; ++i) {
        Child* child = container->children[i];
        child->accept(visitor);
    }
}
}   // namespace ns_hkbStateMachine_collectBindables

// @f4 0x141898b30
namespace ns_hkbStateMachine_activate {
class hkbContext;
class hkbStateMachine;
class StateMachineListener {
public:
  virtual ~StateMachineListener();
  virtual void activate(const hkbContext &, hkbStateMachine *);
};
extern StateMachineListener *IStateMachineCallbackSingleton_pInstance;
class hkbStateMachine {
public:
  struct TransitionInfo;
  struct TransitionInfoArray : hkReferencedObject {
    hkArray<TransitionInfo> m_transitions;
    bool hasEventlessTransitions() const;
  };
  struct StateInfo {
    char m_bindingAndEventState[80];
    hkRefPtr<TransitionInfoArray> m_transitions;
    void *m_generator;
    hkStringPtr m_name;
    int m_stateId;
    float m_probability;
    hkBool m_enable, m_hasEventlessTransitions;
  };
  virtual void activate(const hkbContext &context);
  char m_bindableState[40];
  hkUlong m_userData;
  char m_generatorAndSettings[144];
  hkBool m_isActive;
  hkArray<StateInfo *> m_states;
  TransitionInfoArray *m_wildcardTransitions;
  void *m_stateIdToIndexMap;
  hkArray<void *> m_activeTransitions;
  hkArray<hkUint8> m_transitionFlags, m_wildcardTransitionFlags;
  hkArray<void *> m_delayedTransitions;
  float m_timeInState, m_lastLocalTime;
  int m_previousStateId, m_nextStartStateIndexOverride;
  hkBool m_stateOrTransitionChanged, m_echoNextUpdate,
      m_hasEventlessWildcardTransitions;

private:
  int getStartStateId(const hkbContext &);
  void setStateInternal(int, bool, const hkbContext &, bool);
  void setSyncVariable(const hkbContext &, int);
};
// src: PC_PDB_2019 0x141898b30
void hkbStateMachine::activate(const hkbContext &context) {
  if (m_isActive)
    return;
  if (m_userData && IStateMachineCallbackSingleton_pInstance)
    IStateMachineCallbackSingleton_pInstance->activate(context, this);
  if (m_wildcardTransitions) {
    int count = m_wildcardTransitions->m_transitions.getSize();
    m_wildcardTransitionFlags.reserveExactly(count);
    m_wildcardTransitionFlags.setSize(count);
    m_hasEventlessWildcardTransitions =
        m_wildcardTransitions->hasEventlessTransitions();
  }
  int maximum = 0;
  const int numStates = m_states.getSize();
  for (int i = 0; i < numStates; ++i) {
    StateInfo *state = m_states[i];
    TransitionInfoArray *transitions = state->m_transitions.val();
    int count = !transitions ? 0 : transitions->m_transitions.getSize();
    maximum = hkMath::max2(maximum, count);
    state->m_hasEventlessTransitions =
        count > 0 ? transitions->hasEventlessTransitions() : false;
  }
  if (maximum > 0) {
    m_transitionFlags.reserveExactly(maximum);
    m_transitionFlags.setSize(maximum, 0);
  }
  int stateId = getStartStateId(context);
  setStateInternal(stateId, true, context, false);
  setSyncVariable(context, stateId);
  m_isActive = true;
  m_echoNextUpdate = false;
}
}   // namespace ns_hkbStateMachine_activate

// @f4 0x14189e280
namespace ns_hkbStateMachine_beginTransition {
class hkbBehaviorGraph;
class hkbBindableCollector;
class hkbCharacter;
class hkbCondition;
class hkbContext;
class hkbEvent;
class hkbEventQueue;
class hkbGeneratorOutput;
class hkbGeneratorOutputListener;
class hkbGeneratorSyncInfo;
class hkbNode;
class hkbStateListener;
class hkbStateMachine;
class hkbVariableBindingSet;
struct hkbNodeChildInfo;
struct hkbSyncVariableSetup;

class hkbNodeInternalStateInfo : public hkReferencedObject
{
public:
    virtual ~hkbNodeInternalStateInfo();
};

class hkbBindable : public hkReferencedObject
{
public:
    virtual void collectBindables(hkbBindableCollector& collector);
    virtual unsigned int copyVariablesToMembers(hkbSyncVariableSetup& setup, hkbBehaviorGraph& behavior, bool force);
    virtual void copyVariableToEnable(hkbSyncVariableSetup& setup, hkbBehaviorGraph& behavior);

    hkbVariableBindingSet* getVariableBindingSet() const { return m_variableBindingSet.val(); }

protected:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    bool m_areBindablesCached;
    bool m_hasEnableChanged;
};

class hkbNode : public hkbBindable
{
public:
    struct ChildrenInfo;
    typedef hkPointerMap<hkInt16, const hkbNodeInternalStateInfo*> NodeStateMap;

    virtual void activate(const hkbContext& context);
    virtual void update(const hkbContext& context, float timeStep);
    virtual void handleEvent(const hkbContext& context, hkbEvent event);
    virtual void deactivate(const hkbContext& context);
    virtual int getMaxNumChildren(int flags);
    virtual void getChildren(int flags, ChildrenInfo& children);
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& error) const;
    virtual void restoreInternalState(const hkbContext& context, const hkReferencedObject& state, NodeStateMap& states);
    virtual hkbNode* cloneNode(hkbBehaviorGraph& behavior) const;
    virtual hkReferencedObject* createInternalState();
    virtual void getInternalState(hkReferencedObject& state) const;
    virtual void getInternalStateUser(const hkbBehaviorGraph& behavior, hkReferencedObject& state) const;
    virtual void setInternalState(const hkbContext& context, const hkReferencedObject& state);
    virtual void setInternalStateUser(const hkbContext& context, const hkReferencedObject& state, NodeStateMap& states);
    virtual void getActiveEvents(hkPointerMap<int, bool>& events) const;
    virtual void getActiveVariablesSpecial(hkPointerMap<int, bool>& variables) const;

    void setId(hkUint16 id) { m_id = id; }

protected:
    hkUlong m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkInt8 m_cloneState;
    hkUint8 m_type;
    struct hkbNodeInfo* m_nodeInfo;
};

class hkbGenerator : public hkbNode
{
public:
    virtual void generate(const hkbContext& context, const hkbGeneratorOutput** children,
        hkbGeneratorOutput& output, float timeOffset) const = 0;
    virtual bool canRecycleOutput() const;
    virtual void updateSync(const hkbContext& context);
    virtual void setLocalTime(const hkbContext& context, float time);
    virtual void startEcho(float duration);
    virtual void preUpdate(const hkbContext& context, float timeStep);
    virtual void computePartitionInfo(const hkArray<hkbNodeChildInfo>& children, const hkbContext& context);

protected:
    hkUint8 m_partitionInfo[0x28];
    hkbGeneratorSyncInfo* m_syncInfo;
    hkInt8 m_pad[4];
};

class hkbTransitionEffect : public hkbGenerator
{
public:
    virtual bool isDone() = 0;
    virtual void setFromGenerator(hkbGenerator* generator) = 0;
    virtual void setToGenerator(hkbGenerator* generator) = 0;
    virtual void setParentStateMachine(const hkbContext& context, const hkbStateMachine& stateMachine);
    virtual void computePatchedBindings(const hkbContext& context, const hkbBehaviorGraph& behavior);

    hkInt8 m_selfTransitionMode;
    hkInt8 m_eventMode;
    hkInt8 m_defaultEventMode;
    struct hkbPatchedBindingInfo* m_patchedBindingInfo;
    hkbGenerator* m_fromGenerator;
    hkbGenerator* m_toGenerator;
};

class hkbBehaviorGraph : public hkbGenerator
{
public:
    struct StateMachineInfo
    {
        const hkbStateMachine* m_stateMachineTemplate;
        hkbBehaviorGraph* m_behavior;
        hkUint8 m_nestedStateInfo[0x20];
    };

    class GlobalTransitionData : public hkReferencedObject
    {
    public:
        hkArray<StateMachineInfo> m_stateMachineInfos;
        hkUint8 m_transitionTables[0x10];
        hkPointerMap<const hkbNode*, int> m_stateMachineTemplateToIndex;
        hkUint8 m_stateMachineLinks[0x10];
        hkPointerMap<hkUint16, hkbStateMachine*> m_idToStateMachineTemplate;
    };

    hkbNode* getNodeClone(hkbNode* nodeTemplate) const;
    hkbNode* getOrCreateNodeClone(const hkbContext& context, hkbNode* nodeTemplate, bool createIfInactive);
    hkbNode* getNodeTemplate(const hkbNode* nodeClone) const;
    hkUint16 getUniqueIdForTransitionEffect();
    void requestUpdateActiveNodes(const hkbContext& context, hkbNode* node, bool stateOrTransitionChanged);
    static void traverseActiveStates(const hkbContext& context, hkbNode* node, bool entering);

    hkbStateMachine* getStateMachineTemplate(hkUint16 id) const
    {
        return m_globalTransitionData->m_idToStateMachineTemplate.getWithDefault(id, nullptr);
    }

    int getStateMachineIndex(const hkbNode* stateMachineTemplate) const
    {
        return m_globalTransitionData->m_stateMachineTemplateToIndex.getWithDefault(stateMachineTemplate, -1);
    }

    const StateMachineInfo& getStateMachineInfo(int index) const
    {
        return m_globalTransitionData->m_stateMachineInfos[index];
    }

private:
    friend class hkbStateMachine;
    hkUint8 m_behaviorConfiguration[0x60];
    GlobalTransitionData* m_globalTransitionData;
};

class hkbCharacter : public hkReferencedObject
{
public:
    hkbBehaviorGraph* getBehaviorGraph() const { return m_behaviorGraph.val(); }

private:
    hkUint8 m_characterConfiguration[0x70];
    hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;
};

class hkbContext
{
public:
    hkbBehaviorGraph& getRootBehavior() const
    {
        return *(m_rootBehavior.val() ? m_rootBehavior.val() : m_character->getBehaviorGraph());
    }

    hkbCharacter* m_character;
    hkRefPtr<hkbBehaviorGraph> m_rootBehavior;
    hkbBehaviorGraph* m_behavior;
    hkPointerMap<const hkbNode*, int>* m_nodeToIndexMap;
    hkbEventQueue* m_eventQueue;
    hkbEventQueue* m_sharedEventQueue;
    hkbGeneratorOutputListener* m_generatorOutputListener;
    hkbSyncVariableSetup* m_syncVariableSetup;
    mutable bool m_eventTriggeredTransition;
};

class hkbStateMachine : public hkbGenerator
{
public:
    struct TimeInterval
    {
        int m_enterEventId;
        int m_exitEventId;
        float m_enterTime;
        float m_exitTime;
    };

    enum TransitionFlags
    {
        FLAG_DELAY_STATE_CHANGE = 0x10,
        FLAG_TO_NESTED_STATE_ID_IS_VALID = 0x2000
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
        hkFlags<TransitionFlags, hkInt16> m_flags;
    };

    struct TransitionInfoReference
    {
        TransitionInfoReference() : m_fromStateIndex(-2), m_transitionIndex(-1), m_stateMachineId(-1) {}

        hkInt16 m_fromStateIndex;
        hkInt16 m_transitionIndex;
        hkInt16 m_stateMachineId;
    };

    struct ProspectiveTransitionInfo
    {
        TransitionInfoReference m_transitionInfoReference;
        TransitionInfoReference m_transitionInfoReferenceForTE;
        int m_toStateId;
    };

    struct ActiveTransitionInfo
    {
        ~ActiveTransitionInfo();

        hkbTransitionEffect* m_transitionEffect;
        hkRefPtr<hkbNodeInternalStateInfo> m_transitionEffectInternalStateInfo;
        TransitionInfoReference m_transitionInfoReference;
        TransitionInfoReference m_transitionInfoReferenceForTE;
        int m_fromStateId;
        int m_toStateId;
        bool m_isReturnToPreviousState;
    };

    struct DelayedTransitionInfo
    {
        ProspectiveTransitionInfo m_delayedTransition;
        float m_timeDelayed;
        bool m_isDelayedTransitionReturnToPreviousState;
        bool m_wasInAbutRangeLastFrame;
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
        hkArray<hkbStateListener*> m_listeners;
        class EventPropertyArray* m_enterNotifyEvents;
        class EventPropertyArray* m_exitNotifyEvents;
        hkRefPtr<TransitionInfoArray> m_transitions;
        hkRefPtr<hkbGenerator> m_generator;
    };

    int getStateIndex(int stateId) const;

    __forceinline TransitionInfo* getTransitionInfo(const hkbBehaviorGraph& behavior,
        const TransitionInfoReference& reference) const
    {
        if (reference.m_fromStateIndex == -1) {
            const hkbStateMachine* stateMachine = reference.m_stateMachineId == -1
                ? this
                : behavior.getStateMachineTemplate(static_cast<hkUint16>(reference.m_stateMachineId));
            return &stateMachine->m_wildcardTransitions->m_transitions.begin()[reference.m_transitionIndex];
        }
        return &m_states[reference.m_fromStateIndex]->m_transitions->m_transitions.begin()[reference.m_transitionIndex];
    }

    __forceinline hkbTransitionEffect* createTransitionEffect(const hkbContext& context,
        const TransitionInfoReference& reference) const
    {
        hkbBehaviorGraph& behavior = context.getRootBehavior();
        hkbTransitionEffect* effect = static_cast<hkbTransitionEffect*>(
            getTransitionInfo(behavior, reference)->m_transition->cloneNode(behavior));
        effect->setParentStateMachine(context, *this);
        if (reference.m_stateMachineId != -1 && effect->getVariableBindingSet()) {
            const int ownIndex = behavior.getStateMachineIndex(behavior.getNodeTemplate(this));
            const hkbBehaviorGraph::GlobalTransitionData& transitions = *behavior.m_globalTransitionData;
            const hkUint16 effectStateMachineId = static_cast<hkUint16>(reference.m_stateMachineId);
            hkbBehaviorGraph* ownBehavior = transitions.m_stateMachineInfos[ownIndex].m_behavior;
            const hkbStateMachine* effectTemplate =
                transitions.m_idToStateMachineTemplate.getWithDefault(effectStateMachineId, nullptr);
            const int effectIndex = behavior.getStateMachineIndex(effectTemplate);
            hkbBehaviorGraph* effectBehavior = behavior.getStateMachineInfo(effectIndex).m_behavior;
            if (effectBehavior != ownBehavior) {
                effect->computePatchedBindings(context, *effectBehavior);
            }
        }
        effect->addReference();
        effect->setId(behavior.getUniqueIdForTransitionEffect());
        return effect;
    }

private:
    void beginTransition(const hkbContext& context, ProspectiveTransitionInfo& prospectiveTransition,
        bool isReturnToPreviousState, bool suppressStateTraversal);
    void endTransition(int transitionIndex, const hkbContext& context, bool force);
    void setStateInternal(int stateId, bool isReturnToPreviousState, const hkbContext& context, bool inTransition);
    void setSyncVariable(const hkbContext& context, int stateId);
    hkbStateMachine* getNestedStateMachineTemplate(const hkbBehaviorGraph& behavior, int stateIndex);

    hkUint8 m_stateMachineConfiguration[0x38];
    int m_currentStateId;
    bool m_wrapAroundStateId;
    hkInt8 m_maxSimultaneousTransitions;
    hkInt8 m_startStateMode;
    hkInt8 m_selfTransitionMode;
    bool m_isActive;
    hkArray<StateInfo*> m_states;
    hkRefPtr<TransitionInfoArray> m_wildcardTransitions;
    hkPointerMap<int, int>* m_stateIdToIndexMap;
    hkArray<ActiveTransitionInfo> m_activeTransitions;
    hkArray<hkUint8> m_transitionFlags;
    hkArray<hkUint8> m_wildcardTransitionFlags;
    hkArray<DelayedTransitionInfo> m_delayedTransitions;
    float m_timeInState;
    float m_lastLocalTime;
    int m_previousStateId;
    int m_nextStartStateIndexOverride;
    bool m_stateOrTransitionChanged;
};

static_assert(sizeof(hkbBindable) == 0x30, "hkbBindable layout");
static_assert(sizeof(hkbNode) == 0x50, "hkbNode layout");
static_assert(sizeof(hkbGenerator) == 0x88, "hkbGenerator layout");
static_assert(sizeof(hkbTransitionEffect) == 0xa8, "hkbTransitionEffect layout");
static_assert(sizeof(hkbBehaviorGraph::StateMachineInfo) == 0x30, "StateMachineInfo layout");
static_assert(sizeof(hkbStateMachine::TransitionInfo) == 0x48, "TransitionInfo layout");
static_assert(sizeof(hkbStateMachine::TransitionInfoReference) == 6, "TransitionInfoReference layout");
static_assert(sizeof(hkbStateMachine::ProspectiveTransitionInfo) == 0x10, "ProspectiveTransitionInfo layout");
static_assert(sizeof(hkbStateMachine::ActiveTransitionInfo) == 0x28, "ActiveTransitionInfo layout");
static_assert(sizeof(hkbStateMachine::DelayedTransitionInfo) == 0x18, "DelayedTransitionInfo layout");

// src: PC_PDB_2019 0x14189e280
void hkbStateMachine::beginTransition(const hkbContext& context, ProspectiveTransitionInfo& prospectiveTransition,
    bool isReturnToPreviousState, bool suppressStateTraversal)
{
    hkbBehaviorGraph& behavior = context.getRootBehavior();
    if (getTransitionInfo(behavior, prospectiveTransition.m_transitionInfoReference)
            ->m_flags.anyIsSet(FLAG_TO_NESTED_STATE_ID_IS_VALID)) {
        hkbStateMachine* stateMachine;
        int stateIndex;
        if (prospectiveTransition.m_transitionInfoReference.m_stateMachineId == -1) {
            stateMachine = this;
            stateIndex = getStateIndex(prospectiveTransition.m_toStateId);
        } else {
            stateMachine = static_cast<hkbStateMachine*>(behavior.getNodeClone(behavior.getStateMachineTemplate(
                static_cast<hkUint16>(prospectiveTransition.m_transitionInfoReference.m_stateMachineId))));
            stateIndex = stateMachine->m_nextStartStateIndexOverride;
        }
        hkbStateMachine* nestedTemplate = stateMachine->getNestedStateMachineTemplate(behavior, stateIndex);
        if (nestedTemplate) {
            hkbStateMachine* nestedClone = static_cast<hkbStateMachine*>(
                behavior.getOrCreateNodeClone(context, nestedTemplate, true));
            nestedClone->m_nextStartStateIndexOverride = nestedClone->getStateIndex(
                getTransitionInfo(behavior, prospectiveTransition.m_transitionInfoReference)->m_toNestedStateId);
        }
    }

    if (m_isActive && !suppressStateTraversal) {
        hkbBehaviorGraph::traverseActiveStates(context, this, false);
    }
    setSyncVariable(context, prospectiveTransition.m_toStateId);

    if (getTransitionInfo(behavior, prospectiveTransition.m_transitionInfoReferenceForTE)->m_transition.val() == nullptr) {
        endTransition(m_activeTransitions.getSize() - 1, context, true);
        setStateInternal(prospectiveTransition.m_toStateId, isReturnToPreviousState, context, false);
    } else {
        if (m_activeTransitions.getSize() == m_maxSimultaneousTransitions) {
            endTransition(0, context, true);
        }
        hkbTransitionEffect* effect = createTransitionEffect(context, prospectiveTransition.m_transitionInfoReferenceForTE);
        const int transitionIndex = m_activeTransitions.getSize();
        m_activeTransitions.setSize(transitionIndex + 1);
        ActiveTransitionInfo& activeTransition = m_activeTransitions[transitionIndex];
        activeTransition.m_fromStateId = m_currentStateId;
        activeTransition.m_transitionInfoReference = prospectiveTransition.m_transitionInfoReference;
        activeTransition.m_transitionInfoReferenceForTE = prospectiveTransition.m_transitionInfoReferenceForTE;
        activeTransition.m_transitionEffect = effect;
        activeTransition.m_isReturnToPreviousState = isReturnToPreviousState;
        activeTransition.m_toStateId = prospectiveTransition.m_toStateId;
        effect->m_toGenerator = m_states[getStateIndex(activeTransition.m_toStateId)]->m_generator.val();
        if (transitionIndex == 0) {
            effect->m_fromGenerator = m_states[getStateIndex(activeTransition.m_fromStateId)]->m_generator.val();
        } else {
            effect->m_fromGenerator = m_activeTransitions[transitionIndex - 1].m_transitionEffect;
        }
        if (getTransitionInfo(behavior, prospectiveTransition.m_transitionInfoReference)
                ->m_flags.noneIsSet(FLAG_DELAY_STATE_CHANGE)) {
            setStateInternal(activeTransition.m_toStateId, isReturnToPreviousState, context, true);
        }
    }

    m_delayedTransitions.clear();
    m_stateOrTransitionChanged = true;
    context.getRootBehavior().requestUpdateActiveNodes(context, this, true);
    if (!suppressStateTraversal) {
        hkbBehaviorGraph::traverseActiveStates(context, this, true);
    }
    context.m_eventTriggeredTransition = true;
}
}   // namespace ns_hkbStateMachine_beginTransition

// @f4 0x14189e970
namespace ns_hkbStateMachine_endTransition {
class hkbBehaviorGraph;
class hkbContext;
class hkbStateMachine;
class hkbVariableBindingSet;
class hkbStateListener;
class hkbCondition;
class hkbEventPropertyArray;
struct hkbNodeInfo;
struct hkbGeneratorSyncInfo;

class hkbNodeInternalStateInfo : public hkReferencedObject
{
public:
    virtual ~hkbNodeInternalStateInfo();
};

class hkbBindable : public hkReferencedObject
{
protected:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    bool m_areBindablesCached;
    bool m_hasEnableChanged;
};

class hkbNode : public hkbBindable
{
protected:
    hkUlong m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkInt8 m_cloneState;
    hkUint8 m_type;
    hkbNodeInfo* m_nodeInfo;
};

class hkbGenerator : public hkbNode
{
protected:
    hkUint8 m_partitionInfo[0x28];
    hkbGeneratorSyncInfo* m_syncInfo;
    hkInt8 m_pad[4];
};

class hkbTransitionEffect : public hkbGenerator
{
public:
    hkInt8 m_selfTransitionMode;
    hkInt8 m_eventMode;
    hkInt8 m_defaultEventMode;
    struct hkbPatchedBindingInfo* m_patchedBindingInfo;
    hkbGenerator* m_fromGenerator;
    hkbGenerator* m_toGenerator;
};

class hkbBehaviorGraph : public hkbGenerator
{
public:
    hkbStateMachine* getStateMachineTemplate(hkUint16 id) const
    {
        return m_globalTransitionData->m_idToStateMachineTemplate.getWithDefault(id, nullptr);
    }

    void requestUpdateActiveNodes(const hkbContext& context, hkbNode* node, bool stateOrTransitionChanged);

private:
    class GlobalTransitionData : public hkReferencedObject
    {
    public:
        hkUint8 m_stateMachineTables[0x40];
        hkPointerMap<hkUint16, hkbStateMachine*> m_idToStateMachineTemplate;
    };

    hkUint8 m_behaviorConfiguration[0x60];
    GlobalTransitionData* m_globalTransitionData;
};

class hkbCharacter : public hkReferencedObject
{
public:
    hkbBehaviorGraph* getBehaviorGraph() const { return m_behaviorGraph.val(); }

private:
    hkUint8 m_characterConfiguration[0x70];
    hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;
};

class hkbContext
{
public:
    hkbBehaviorGraph& getRootBehavior() const
    {
        return *(m_rootBehavior.val() ? m_rootBehavior.val() : m_character->getBehaviorGraph());
    }

private:
    hkbCharacter* m_character;
    hkRefPtr<hkbBehaviorGraph> m_rootBehavior;
};

class hkbStateMachine : public hkbGenerator
{
public:
    struct TimeInterval
    {
        int m_enterEventId;
        int m_exitEventId;
        float m_enterTime;
        float m_exitTime;
    };

    enum TransitionFlags
    {
        FLAG_DELAY_STATE_CHANGE = 0x10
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
        hkFlags<TransitionFlags, hkInt16> m_flags;
    };

    struct TransitionInfoReference
    {
        TransitionInfoReference() : m_fromStateIndex(-2), m_transitionIndex(-1), m_stateMachineId(-1) {}

        hkInt16 m_fromStateIndex;
        hkInt16 m_transitionIndex;
        hkInt16 m_stateMachineId;
    };

    struct ActiveTransitionInfo
    {
        ~ActiveTransitionInfo();

        hkbTransitionEffect* m_transitionEffect;
        hkRefPtr<hkbNodeInternalStateInfo> m_transitionEffectInternalStateInfo;
        TransitionInfoReference m_transitionInfoReference;
        TransitionInfoReference m_transitionInfoReferenceForTE;
        int m_fromStateId;
        int m_toStateId;
        hkBool m_isReturnToPreviousState;
    };

    struct DelayedTransitionInfo;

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
        hkArray<hkbStateListener*> m_listeners;
        hkbEventPropertyArray* m_enterNotifyEvents;
        hkbEventPropertyArray* m_exitNotifyEvents;
        hkRefPtr<TransitionInfoArray> m_transitions;
        hkRefPtr<hkbGenerator> m_generator;
    };

    int getStateIndex(int stateId) const;

private:
    __forceinline TransitionInfo* getTransitionInfo(const hkbBehaviorGraph& behavior,
        const TransitionInfoReference& reference) const
    {
        if (reference.m_fromStateIndex == -1) {
            const hkbStateMachine* stateMachine = reference.m_stateMachineId == -1
                ? this
                : behavior.getStateMachineTemplate(static_cast<hkUint16>(reference.m_stateMachineId));
            return &stateMachine->m_wildcardTransitions->m_transitions[reference.m_transitionIndex];
        }
        return &m_states[reference.m_fromStateIndex]->m_transitions->m_transitions[reference.m_transitionIndex];
    }

    void endTransition(int transitionIndex, const hkbContext& context, bool updateActiveNodes);
    void setStateInternal(int stateId, bool isReturnToPreviousState, const hkbContext& context, bool inTransition);

    hkUint8 m_stateMachineConfiguration[0x38];
    int m_currentStateId;
    bool m_wrapAroundStateId;
    hkInt8 m_maxSimultaneousTransitions;
    hkInt8 m_startStateMode;
    hkInt8 m_selfTransitionMode;
    bool m_isActive;
    hkArray<StateInfo*> m_states;
    hkRefPtr<TransitionInfoArray> m_wildcardTransitions;
    hkPointerMap<int, int>* m_stateIdToIndexMap;
    hkArray<ActiveTransitionInfo> m_activeTransitions;
    hkArray<hkUint8> m_transitionFlags;
    hkArray<hkUint8> m_wildcardTransitionFlags;
    hkArray<DelayedTransitionInfo> m_delayedTransitions;
    float m_timeInState;
    float m_lastLocalTime;
    int m_previousStateId;
    int m_nextStartStateIndexOverride;
    bool m_stateOrTransitionChanged;
};

static_assert(sizeof(hkbGenerator) == 0x88, "hkbGenerator layout");
static_assert(sizeof(hkbStateMachine::TransitionInfo) == 0x48, "TransitionInfo layout");
static_assert(sizeof(hkbStateMachine::ActiveTransitionInfo) == 0x28, "ActiveTransitionInfo layout");

// src: PC_PDB_2019 0x14189e970
void hkbStateMachine::endTransition(int transitionIndex, const hkbContext& context, bool updateActiveNodes)
{
    if (transitionIndex < 0) {
        return;
    }

    hkbBehaviorGraph& behavior = context.getRootBehavior();
    const int numActiveTransitions = m_activeTransitions.getSize();
    const int lastTransition = numActiveTransitions - 1;
    const ActiveTransitionInfo* currentTransition = &m_activeTransitions[transitionIndex];
    const int toStateId = currentTransition->m_toStateId;
    while (transitionIndex < lastTransition && currentTransition[1].m_toStateId == toStateId) {
        ++transitionIndex;
        ++currentTransition;
    }

    const ActiveTransitionInfo& transition = m_activeTransitions[transitionIndex];
    if (transitionIndex == lastTransition &&
        getTransitionInfo(behavior, transition.m_transitionInfoReference)->m_flags.anyIsSet(FLAG_DELAY_STATE_CHANGE)) {
        setStateInternal(transition.m_toStateId, transition.m_isReturnToPreviousState, context, false);
    }

    if (transitionIndex < lastTransition) {
        const int stateIndex = getStateIndex(transition.m_toStateId);
        m_activeTransitions[transitionIndex + 1].m_transitionEffect->m_fromGenerator = m_states[stateIndex]->m_generator.val();
        m_activeTransitions[transitionIndex + 1].m_fromStateId = transition.m_toStateId;
    }

    for (int index = 0; index <= transitionIndex; ++index) {
        m_activeTransitions[index].m_transitionEffect->removeReference();
    }

    const int numEndedTransitions = transitionIndex + 1;
    for (int index = numEndedTransitions; index < numActiveTransitions; ++index) {
        memcpy(&m_activeTransitions[index - numEndedTransitions], &m_activeTransitions[index],
            sizeof(ActiveTransitionInfo));
    }
    m_activeTransitions.setSize(numActiveTransitions - numEndedTransitions);
    m_stateOrTransitionChanged = true;

    if (updateActiveNodes) {
        hkbNode* activeNode = this;
        if (m_activeTransitions.getSize() != 0) {
            activeNode = m_activeTransitions[0].m_transitionEffect;
        }
        behavior.requestUpdateActiveNodes(context, activeNode, true);
    }
}
}   // namespace ns_hkbStateMachine_endTransition

// @f4 0x14189ed00
namespace ns_hkbStateMachine_processEvent {
void hkbStateMachine_updateTransitions(void*, void*, int, int);
void hkbStateMachine_updateTransitionIntervalsForEvent_int(void*, int, int);

void hkbStateMachine_processEvent(void* apArg1, void* apArg2, int apArg3)
{
    if (apArg3 != -1)
    {
        hkbStateMachine_updateTransitionIntervalsForEvent_int(apArg1, apArg3, apArg3);
    }
    hkbStateMachine_updateTransitions(apArg1, apArg2, apArg3, 0);
}
}   // namespace ns_hkbStateMachine_processEvent

// @f4 0x14189ed50
namespace ns_hkbStateMachine_updateTransitions {
class hkbSymbolIdMap;
class hkbBehaviorGraph {
public:
  char m_graphData[240];
  hkbSymbolIdMap *m_eventIdMap;
  char m_runtimeData[191];
};
class hkbCharacter {
public:
  char m_characterData[0x80];
  hkbBehaviorGraph *m_behaviorGraph;
};
class hkbContext {
public:
  hkbCharacter *m_character;
  hkbBehaviorGraph *m_rootBehavior;
  hkbBehaviorGraph *m_behavior;
  hkbBehaviorGraph *root() const { return m_rootBehavior ? m_rootBehavior : m_character->m_behaviorGraph; }
};
class hkbNode {
public:
  virtual ~hkbNode();
  char m_nodeState[0x48];
};
class hkbStateMachine : public hkbNode {
public:
  struct TransitionInfoReference {
    short m_fromStateIndex, m_transitionIndex, m_stateMachineId;
  };
  struct ProspectiveTransitionInfo {
    TransitionInfoReference m_transitionInfoReference, m_transitionInfoReferenceForTE;
    int m_toStateId;
  };
  struct DelayedTransitionInfo {
    ProspectiveTransitionInfo m_delayedTransition;
    float m_timeDelayed;
    hkBool m_isDelayedTransitionReturnToPreviousState, m_wasInAbutRangeLastFrame;
  };
  char m_pad0[0xb4 - sizeof(hkbNode)];
  int m_transitionToNextHigherStateEventId;
  int m_transitionToNextLowerStateEventId;
  int m_syncVariableIndex;
  int m_currentStateId;
  hkBool m_wrapAroundStateId;
  hkInt8 m_maxSimultaneousTransitions;
  hkInt8 m_startStateMode;
  hkInt8 m_selfTransitionMode;
  hkBool m_isActive;
  char m_pad1[0xd0 - 0xc9];
  hkArray<void *> m_states;
  void *m_wildcardTransitions;
  void *m_stateIdToIndexMap;
  hkArray<char[0x30]> m_activeTransitions;
  hkArray<hkUint8> m_transitionFlags;
  hkArray<hkUint8> m_wildcardTransitionFlags;
  hkArray<DelayedTransitionInfo> m_delayedTransitions;
  char m_pad2[0x141 - 0x130];
  hkBool m_pendingStartState;

  void setState(int stateId, const hkbContext &context, bool ignoreTransitions, bool forceTransition,
                bool clearStateHistory) throw();
  void updateTransitions(const hkbContext &context, int eventId, bool startDelayedAbuttedTransition);

private:
  int getStartStateId(const hkbContext &context) throw();
  bool canTransition(const hkbBehaviorGraph &rootBehavior) const throw();
  void findBestTransitions(const hkbBehaviorGraph &behaviorGraph, int eventId, int fromStateId, int toStateId,
                           bool ignoreEvents, bool ignoreToState, hkbSymbolIdMap *eventIdMap,
                           const hkbContext &context, hkArray<ProspectiveTransitionInfo> &ptis) throw();
  void requestTransitions(const hkbContext &context, hkArray<ProspectiveTransitionInfo> &ptis, int eventId,
                          bool setClearHistory, bool clearHistoryValue, bool isGlobal) throw();
  void beginTransition(const hkbContext &context, ProspectiveTransitionInfo &pti, bool isReturnToPreviousState,
                       bool isGlobal) throw();
  bool isThereNextClosestStateId(int stateId, int eventId, int &nextClosestStateId) throw();
};

// src: PC_PDB_2019 0x14189ed50
void hkbStateMachine::updateTransitions(const hkbContext &context, int eventId, bool startDelayedAbuttedTransition) {
  if (m_pendingStartState && eventId == -1) {
    int startStateId = getStartStateId(context);
    if (startStateId != m_currentStateId && m_selfTransitionMode != 0) {
      setState(startStateId, context, false, m_selfTransitionMode == 2, false);
    }
    m_pendingStartState = false;
  }
  const int numDelayed = m_delayedTransitions.getSize();
  for (int i = 0; i < numDelayed; i++) {
    bool begin = startDelayedAbuttedTransition;
    if (!begin && m_delayedTransitions[i].m_delayedTransition.m_transitionInfoReference.m_stateMachineId == -1) {
      const TransitionInfoReference &ref = m_delayedTransitions[i].m_delayedTransition.m_transitionInfoReference;
      hkUint8 *flags;
      if (ref.m_fromStateIndex == -1)
        flags = &m_wildcardTransitionFlags[ref.m_transitionIndex];
      else
        flags = &m_transitionFlags[ref.m_transitionIndex];
      if (*flags & 2) begin = true;
    }
    if (begin) {
      beginTransition(context, m_delayedTransitions[i].m_delayedTransition,
                      m_delayedTransitions[i].m_isDelayedTransitionReturnToPreviousState, false);
      m_delayedTransitions.clear();
      break;
    }
  }
  if (eventId == -1) return;
  if (m_transitionToNextHigherStateEventId == eventId || m_transitionToNextLowerStateEventId == eventId) {
    if (m_states.getSize() > 1) {
      int nextStateId;
      if (isThereNextClosestStateId(m_currentStateId, eventId, nextStateId)) {
        setState(nextStateId, context, false, true, false);
      }
    }
  } else if (canTransition(*context.root())) {
    hkArray<ProspectiveTransitionInfo> ptis;
    hkbSymbolIdMap *eventIdMap = context.m_behavior->m_eventIdMap;
    findBestTransitions(*context.root(), eventId, m_currentStateId, 0, false, true, eventIdMap, context, ptis);
    if (ptis.getSize() > 0) {
      requestTransitions(context, ptis, eventId, false, false, false);
    }
  }
}
}   // namespace ns_hkbStateMachine_updateTransitions

// @f4 0x14189efc0
namespace ns_hkbStateMachine_removeTransitionsToState_int {
struct Object {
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
    void* target;
};

struct Owner {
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
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    Object** entries;
    int32_t count;
    uint32_t unkdc;
    void* fallback;
};

void hkbStateMachine_removeTransitionsToState_int_hkbStateMachine_TransitionInfoArray(uint32_t mode, void* target);

void hkbStateMachine_removeTransitionsToState_int(Owner* owner, uint32_t mode)
{
    for (int32_t i = 0; i < owner->count; ++i) {
        Object* entry = owner->entries[i];
        hkbStateMachine_removeTransitionsToState_int_hkbStateMachine_TransitionInfoArray(mode, entry->target);
    }

    if (owner->fallback != 0)
        hkbStateMachine_removeTransitionsToState_int_hkbStateMachine_TransitionInfoArray(mode, owner->fallback);
}
}   // namespace ns_hkbStateMachine_removeTransitionsToState_int

// @f4 0x14189f050
namespace ns_hkbStateMachine_removeTransitionsToState_int_hkbStateMachine_TransitionInfoArray {
class hkbTransitionEffect : public hkReferencedObject {};
class hkbCondition : public hkReferencedObject {};

class hkbStateMachine {
    struct TimeInterval {
        int m_enterEventId;
        int m_exitEventId;
        float m_enterTime;
        float m_exitTime;
    };

    class TransitionInfo {
    public:
        TimeInterval m_triggerInterval;
        TimeInterval m_initiateInterval;
        hkbTransitionEffect* m_transition;
        hkbCondition* m_condition;
        int m_eventId;
        int m_toStateId;
        int m_fromNestedStateId;
        int m_toNestedStateId;
        hkInt16 m_priority;
        hkUint16 m_flags;
    };

    class TransitionInfoArray : public hkReferencedObject {
    public:
        hkArray<TransitionInfo> m_transitions;
    };

    static void removeTransitionsToState(int stateId, TransitionInfoArray* transitions);
};

// src: PC_PDB_2019 0x14189f050
void hkbStateMachine::removeTransitionsToState(int stateId, TransitionInfoArray* transitions)
{
    if (transitions) {
        for (int i = 0; i < transitions->m_transitions.getSize();) {
            const TransitionInfo& transition = transitions->m_transitions[i];
            if (transition.m_toStateId == stateId) {
                if (transition.m_transition)
                    transition.m_transition->removeReference();
                if (transition.m_condition)
                    transition.m_condition->removeReference();
                transitions->m_transitions.removeAt(i);
            } else {
                ++i;
            }
        }
    }
}
}   // namespace ns_hkbStateMachine_removeTransitionsToState_int_hkbStateMachine_TransitionInfoArray

// @f4 0x14189f1b0
namespace ns_hkbStateMachine_setStateInternal {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xc0];
    int mc0;
    uint8_t padc4[0x4];
    unsigned char mc8;
    uint8_t padc9[0x7];
    Object2** md0;
    uint8_t padd8[0x8];
    void* me0;
    uint8_t pade8[0x18];
    unsigned char m100;
    uint8_t pad101[0xf];
    unsigned char m110;
    uint8_t pad111[0x1f];
    int m130;
    uint8_t pad134[0x4];
    int m138;
};

struct Object2
{
    uint8_t pad0[0x50];
    void* m50;
};

int hkbStateMachine_getStateIndex(void*, int);
void hkbStateMachine_initTransitionIntervals(void*, void*, void*);
void hkbStateMachine_sendCurrentStateOnEnter(void*, void*);
void hkbStateMachine_sendCurrentStateOnExit(void*, void*);
void hkbStateMachine_setCurrentStateID(void*, int);

void hkbStateMachine_setStateInternal(Object* apArg1, int apArg2, unsigned char apArg3, void* apArg4)
{
    int idx = hkbStateMachine_getStateIndex(apArg1, apArg2);
    hkbStateMachine_initTransitionIntervals(apArg1, apArg1->md0[idx]->m50, &apArg1->m100);
    if (apArg1->me0 != 0)
    {
        hkbStateMachine_initTransitionIntervals(apArg1, apArg1->me0, &apArg1->m110);
    }
    if (apArg1->mc8 != 0)
    {
        hkbStateMachine_sendCurrentStateOnExit(apArg1, apArg4);
    }
    if (apArg3 != 0)
    {
        apArg1->m138 = apArg2;
    }
    else
    {
        apArg1->m138 = apArg1->mc0;
    }
    hkbStateMachine_setCurrentStateID(apArg1, apArg2);
    apArg1->m130 = 0;
    hkbStateMachine_sendCurrentStateOnEnter(apArg1, apArg4);
}
}   // namespace ns_hkbStateMachine_setStateInternal

// @f4 0x14189f280
namespace ns_hkbStateMachine_addTransitionInternal {
struct Rec72 {
  int m_a0, m_a1;
  int m_b0, m_b1;
  int m_c0, m_c1;
  int m_d0, m_d1;
  hkReferencedObject *m_p;
  hkReferencedObject *m_q;
  int m_i;
  int m_j;
  long long m_e;
  int m_f;
};
// src: PC_PDB_2019 0x14189f280
Rec72 *hkbStateMachine_addTransitionInternal(void *unused, int i, int j, hkReferencedObject *p, hkReferencedObject *q,
                     hkArray<Rec72> &arr) {
  Rec72 t;
  t.m_p = p;
  t.m_q = q;
  t.m_i = i;
  t.m_e = 0;
  t.m_j = j;
  t.m_f = 0;
  t.m_d0 = t.m_d1 = 0;
  t.m_b0 = t.m_b1 = 0;
  t.m_c0 = t.m_c1 = -1;
  t.m_a0 = t.m_a1 = -1;
  arr.pushBack(t);
  Rec72 &r = arr[arr.getSize() - 1];
  if (p) p->addReference();
  if (q) q->addReference();
  return &r;
}
}   // namespace ns_hkbStateMachine_addTransitionInternal

// @f4 0x14189f3c0
namespace ns_hkbStateMachine_removeTransitionInternal {
// src: PDB 1.10.155

class hkbStateMachine
{
public:
    struct TransitionInfo
    {
        hkUint32 m_eventId;               // 0x00
        hkUint32 m_toStateId;             // 0x04
        hkUint32 m_fromStateId;           // 0x08
        hkUint32 m_flags;                 // 0x0C
        hkUint32 m_toNestedStateId;       // 0x10
        hkUint32 m_fromNestedStateId;     // 0x14
        hkUint32 m_priority;              // 0x18
        hkUint32 m_unused1C;              // 0x1C
        hkReferencedObject* m_transition; // 0x20
        hkReferencedObject* m_condition;  // 0x28
        hkUint32 m_fromId;                // 0x30
        hkUint32 m_toId;                  // 0x34
        hkUint32 m_unused38;              // 0x38
        hkUint32 m_unused3C;              // 0x3C
        hkUint32 m_unused40;              // 0x40
        hkUint32 m_unused44;              // 0x44
    };

    void removeTransitionInternal(int fromStateId, int toStateId, bool preserveOrder,
                                  hkArray<TransitionInfo>& transitions);
};

void hkbStateMachine::removeTransitionInternal(int fromStateId, int toStateId, bool preserveOrder,
                                               hkArray<TransitionInfo>& transitions)
{
    for (int i = 0; i < transitions.getSize(); ++i)
    {
        TransitionInfo& transitionInfo = transitions[i];
        if (transitionInfo.m_fromId == fromStateId && transitionInfo.m_toId == toStateId)
        {
            if (transitionInfo.m_transition)
            {
                transitionInfo.m_transition->removeReference();
            }
            if (transitionInfo.m_condition)
            {
                transitionInfo.m_condition->removeReference();
            }

            if (preserveOrder)
            {
                transitions.removeAtAndCopy(i);
            }
            else
            {
                transitions.removeAt(i);
            }
            break;
        }
    }
}
}   // namespace ns_hkbStateMachine_removeTransitionInternal

// @f4 0x14189f530
namespace ns_hkbStateMachine_initTransitionIntervals {
struct TimeInterval {
    int enterEventId, exitEventId;
    float enterTime, exitTime;
};

struct TransitionInfo {
    TimeInterval triggerInterval, initiateInterval;
    void* transitionEffect;
    void* condition;
    int eventId, toStateId, fromNestedStateId, toNestedStateId;
    short priority;
    unsigned short flags;
};

template<class T> struct StateArray {
    T* data;
    int size, capacityAndFlags;
};

struct TransitionInfoArray {
    void* vtable;
    unsigned short memorySize, referenceCount;
    StateArray<TransitionInfo> transitions;
    bool hasEventlessTransitions, hasTimeBoundedTransitions;
};

class hkbStateMachine {
public:
    void initTransitionIntervals(const TransitionInfoArray*, StateArray<unsigned char>&);
};

// src: PC_PDB_2019 0x14189f530
void hkbStateMachine::initTransitionIntervals(const TransitionInfoArray* transitions, StateArray<unsigned char>& flags)
{
    if (!transitions)
        return;
    const int count = transitions->transitions.size;
    for (int i = 0; i < count; ++i) {
        const TransitionInfo& entry = transitions->transitions.data[i];
        unsigned char active = 0;
        if (entry.flags & 2) {
            active &= ~2;
            if (entry.initiateInterval.enterEventId == -1) {
                if (entry.initiateInterval.exitEventId != -1) active |= 2;
                else if (entry.initiateInterval.enterTime <= 0.0f) active |= 2;
            }
        }
        if (entry.flags & 1) {
            active &= ~1;
            if (entry.triggerInterval.enterEventId == -1) {
                if (entry.triggerInterval.exitEventId != -1) active |= 1;
                else if (entry.triggerInterval.enterTime <= 0.0f) active |= 1;
            }
        }
        flags.data[i] = active;
    }
}
}   // namespace ns_hkbStateMachine_initTransitionIntervals

// @f4 0x14189f8a0
namespace ns_hkbStateMachine_updateTransitionIntervalsForTime_float {
struct Object
{
    char pad00[0x50];
    void* value50;
};

struct Table
{
    char pad00[0xd0];
    Object** entries;
    char padD8[0x8];
    void* secondE0;
    char padE8[0x18];
    char first100[0x10];
    char second110[0x10];
    char pad120[0x24];
    uint16_t index144;
};

void hkbStateMachine_updateTransitionIntervalsForTime_hkbStateMachine(Table* table, float value, void* entry, void* target);

void hkbStateMachine_updateTransitionIntervalsForTime_float(Table* table, float value)
{
    uint16_t index = table->index144 >> 1;
    Object* entry = table->entries[index];
    hkbStateMachine_updateTransitionIntervalsForTime_hkbStateMachine(table, value, entry->value50, table->first100);

    if (table->secondE0 != 0)
        hkbStateMachine_updateTransitionIntervalsForTime_hkbStateMachine(table, value, table->secondE0, table->second110);
}
}   // namespace ns_hkbStateMachine_updateTransitionIntervalsForTime_float

// @f4 0x14189f910
namespace ns_hkbStateMachine_updateTransitionIntervalsForEvent_hkbStateMachine {
struct hkbStateMachineTransitionInfo
{
    int enterEventId0;
    int exitEventId0;
    uint8_t pad08[8];
    int enterEventId1;
    int exitEventId1;
    uint8_t pad18[0x2a];
    uint8_t flags;
    uint8_t pad43[5];
};

struct hkbStateMachineTransitionInfoArray
{
    uint8_t pad00[0x10];
    hkbStateMachineTransitionInfo* data;
    int size;
};

struct hkByteArray
{
    uint8_t* data;
    int size;
    int capacityAndFlags;
};

class hkbStateMachine_89f910
{
public:
    void updateTransitionIntervalsForEvent(int eventId, hkbStateMachineTransitionInfoArray const* transitions, hkByteArray& flags);
};

// src: PC_PDB_2019 0x14189f910
void hkbStateMachine_89f910::updateTransitionIntervalsForEvent(int eventId, hkbStateMachineTransitionInfoArray const* transitions, hkByteArray& flags)
{
    if (!transitions)
        return;

    int count = transitions->size;
    for (int index = 0; index < count; ++index)
    {
        const hkbStateMachineTransitionInfo& transition = transitions->data[index];
        uint8_t& flag = flags.data[index];

        if (transition.flags & 2)
        {
            uint8_t mask = static_cast<uint8_t>(transition.enterEventId1 != eventId);
            flag |= static_cast<uint8_t>(static_cast<uint8_t>(mask - 1) & 2);

            mask = static_cast<uint8_t>(transition.exitEventId1 == eventId);
            flag &= static_cast<uint8_t>(static_cast<uint8_t>(mask - 1) | 0xfd);
        }

        if (transition.flags & 1)
        {
            uint8_t mask = static_cast<uint8_t>(transition.enterEventId0 != eventId);
            flag |= static_cast<uint8_t>(static_cast<uint8_t>(mask - 1) & 1);

            mask = static_cast<uint8_t>(transition.exitEventId0 == eventId);
            flag &= static_cast<uint8_t>(static_cast<uint8_t>(mask - 1) | 0xfe);
        }
    }
}
}   // namespace ns_hkbStateMachine_updateTransitionIntervalsForEvent_hkbStateMachine

// @f4 0x14189f9b0
namespace ns_hkbStateMachine_updateTransitionIntervalsForEvent_int {
struct Object
{
    char pad00[0x50];
    void* value50;
};

struct Owner
{
    char pad000[0xd0];
    Object** table0d0;
    char pad0d8[0x8];
    void* field0e0;
    char pad0e8[0x18];
    char payload100[0x10];
    char payload110[0x10];
    char pad120[0x24];
    uint16_t index144;
};

void hkbStateMachine_updateTransitionIntervalsForEvent_hkbStateMachine(void* owner, int value, void* entry, void* target);

void hkbStateMachine_updateTransitionIntervalsForEvent_int(Owner* owner, int value)
{
    uint32_t index = owner->index144 >> 1;
    Object* entry = owner->table0d0[index];
    hkbStateMachine_updateTransitionIntervalsForEvent_hkbStateMachine(owner, value, entry->value50, &owner->payload100);

    if (owner->field0e0 != 0)
        hkbStateMachine_updateTransitionIntervalsForEvent_hkbStateMachine(owner, value, owner->field0e0, &owner->payload110);
}
}   // namespace ns_hkbStateMachine_updateTransitionIntervalsForEvent_int

// @f4 0x14189fcc0
namespace ns_hkbStateMachine_setSyncVariable {
class hkbBehaviorGraphData;
class hkbCharacterSetup;
class hkbEventPayload;
class hkbGeneratorOutput;
class hkbGeneratorSyncInfo;
class hkbSymbolIdMap;
class hkbVariableBindingSet;
struct hkbNodeInfo;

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

class hkbVariableValue
{
public:
    int m_value;
};

class hkbVariableValueSet : public hkReferencedObject
{
public:
    hkArray<hkbVariableValue> m_wordVariableValues;
    hkArray<hkVector4f> m_quadVariableValues;
    hkArray<hkRefVariant> m_variantVariableValues;
};

// Member names and extents follow the executable's class reflection.
class hkbBehaviorGraph : public hkbGenerator
{
public:
    hkInt8 m_variableMode;
    hkArray<hkUint16> m_uniqueIdPool;
    void* m_idToStateMachineTemplateMap;
    hkArray<int> m_mirroredExternalIdMap;
    void* m_pseudoRandomGenerator;
    hkRefPtr<hkbGenerator> m_rootGenerator;
    hkRefPtr<hkbBehaviorGraphData> m_data;
    const hkbBehaviorGraph* m_template;
    hkbGenerator* m_rootGeneratorClone;
    void* m_activeNodes;
    void* m_globalTransitionData;
    const hkbSymbolIdMap* m_eventIdMap;
    const hkbSymbolIdMap* m_attributeIdMap;
    const hkbSymbolIdMap* m_variableIdMap;
    const hkbSymbolIdMap* m_characterPropertyIdMap;
    hkRefPtr<hkbVariableValueSet> m_variableValueSet;
    void* m_nodeTemplateToCloneMap;
    void* m_stateListenerTemplateToCloneMap;
    hkArray<hkbNode*> m_recentlyCreatedClones;
    void* m_nodePartitionInfo;
    int m_numIntermediateOutputs;
    hkArray<int> m_intermediateOutputSizes;
    hkArray<void*> m_jobs;
    hkArray<void*> m_allPartitionMemory;
    hkArray<int> m_internalToRootVariableIdMap;
};

class hkbCharacter : public hkReferencedObject
{
public:
    hkArray<hkbCharacter*> m_nearbyCharacters;
    hkUlong m_userData;
    hkInt16 m_currentLod;
    hkInt16 m_numTracksInLod;
    hkbGeneratorOutput* m_generatorOutput;
    hkStringPtr m_name;
    void* m_ragdollDriver;
    void* m_ragdollInterface;
    void* m_characterControllerDriver;
    void* m_footIkDriver;
    void* m_handIkDriver;
    void* m_dockingDriver;
    void* m_aiControlDriver;
    hkRefPtr<hkbCharacterSetup> m_setup;
    hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;
};

class hkbContext
{
public:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_rootBehavior;
    hkbBehaviorGraph* m_behavior;
};

static_assert(sizeof(hkbGenerator) == 0x88, "Generator layout");
static_assert(offsetof(hkbVariableValueSet, m_wordVariableValues) == 0x10, "Word variable array");
static_assert(offsetof(hkbBehaviorGraph, m_variableValueSet) == 0x110, "Behavior variable values");
static_assert(offsetof(hkbBehaviorGraph, m_internalToRootVariableIdMap) == 0x178, "Root variable ID map");
static_assert(offsetof(hkbCharacter, m_behaviorGraph) == 0x80, "Character behavior graph");

class hkbStateMachineStateIdSelector;

class hkbEvent
{
    int m_id;
    hkbEventPayload* m_payload;
    const hkbNode* m_sender;
};

class hkbStateMachine : public hkbGenerator
{
    void setSyncVariable(const hkbContext& context, int stateId);

    hkbEvent m_eventToSendWhenStateOrTransitionChanges;
    hkRefPtr<hkbStateMachineStateIdSelector> m_startStateIdSelector;
    int m_startStateId;
    int m_returnToPreviousStateEventId;
    int m_randomTransitionEventId;
    int m_transitionToNextHigherStateEventId;
    int m_transitionToNextLowerStateEventId;
    int m_syncVariableIndex;
};

// src: PC_PDB_2019 0x14189fcc0
void hkbStateMachine::setSyncVariable(const hkbContext& context, int stateId)
{
    if (m_syncVariableIndex == -1)
        return;

    const int rootId = context.m_behavior->m_internalToRootVariableIdMap[m_syncVariableIndex];
    hkbBehaviorGraph* root = context.m_rootBehavior ? context.m_rootBehavior : context.m_character->m_behaviorGraph.val();
    root->m_variableValueSet->m_wordVariableValues[rootId].m_value = stateId;
}
}   // namespace ns_hkbStateMachine_setSyncVariable

// @f4 0x14189fd10
namespace ns_hkbStateMachine_getNestedStateMachineTemplate {
// src: PC_PDB_2019 0x14189fd10
// hkbStateMachine::getNestedStateMachineTemplate

class hkbStateMachine;

class hkbBehaviorGraph
{
public:
    struct StateMachineInfo
    {
        hkbStateMachine* m_stateMachine;    // 0x00
    };
};

class hkbStateMachine
{
private:
    hkbStateMachine* getNestedStateMachineTemplate(const hkbBehaviorGraph& behaviorGraph, int stateIndex);
    const hkbBehaviorGraph::StateMachineInfo* getNestedStateMachineInfo(const hkbBehaviorGraph& behaviorGraph, int stateIndex);
};

hkbStateMachine* hkbStateMachine::getNestedStateMachineTemplate(const hkbBehaviorGraph& behaviorGraph, int stateIndex)
{
    const hkbBehaviorGraph::StateMachineInfo* info = getNestedStateMachineInfo(behaviorGraph, stateIndex);
    if (info)
        return info->m_stateMachine;
    return 0;
}
}   // namespace ns_hkbStateMachine_getNestedStateMachineTemplate

// @f4 0x14189fd40
namespace ns_hkbStateMachine_getNestedStateMachineInfo {
typedef unsigned __int64 hkUint64;
typedef unsigned __int64 hkUlong;

template <typename T>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename KEY>
struct hkMapOperations
{
};

template <typename KEY, typename VAL, typename OPS>
class hkMapBase
{
public:
    // src: PC_PDB_2019 0x1416dc990
    VAL getWithDefault(KEY key, VAL def) const;

    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

class hkbNode
{
public:
    void* vtable;
};

class hkbGenerator : public hkbNode
{
};

class hkbBehaviorGraph
{
public:
    struct StateMachineInfo
    {
        hkUint64 unk00;
        hkUint64 unk08;
        hkUint64 unk10;
        hkUint64 unk18;
        hkArray<int>* unk20;
        hkUint64 unk28;
    };

    class GlobalTransitionData
    {
    public:
        hkUint64 unk00;
        hkUint64 unk08;
        hkArray<StateMachineInfo> m_stateMachineInfos;
        hkUint64 unk20;
        hkUint64 unk28;
        hkMapBase<hkUint64, hkUint64, hkMapOperations<hkUint64> > m_nodeToIndexMap;
    };

    // src: PC_PDB_2019 0x14173df20
    const GlobalTransitionData* getGlobalTransitionData() const;
    // src: PC_PDB_2019 0x14173dbe0
    hkbNode* getNodeTemplate(const hkbNode* node) const;
};

class hkbStateMachine : public hkbGenerator
{
private:
    const hkbBehaviorGraph::StateMachineInfo* getNestedStateMachineInfo(const hkbBehaviorGraph& graph, int stateIndex);
};

// src: PC_PDB_2019 0x14189fd40
const hkbBehaviorGraph::StateMachineInfo* hkbStateMachine::getNestedStateMachineInfo(const hkbBehaviorGraph& graph, int stateIndex)
{
    if (graph.getGlobalTransitionData())
    {
        const hkbBehaviorGraph::GlobalTransitionData* data = graph.getGlobalTransitionData();
        int index = (int)data->m_nodeToIndexMap.getWithDefault((hkUlong)graph.getNodeTemplate(this), (hkUint64)-1);
        if (index >= 0)
        {
            const hkArray<int>* stateIndices = data->m_stateMachineInfos.m_data[index].unk20;
            if (stateIndices)
            {
                int nestedIndex = stateIndices->m_data[stateIndex];
                if (nestedIndex != -1)
                {
                    return &data->m_stateMachineInfos.m_data[nestedIndex];
                }
            }
        }
    }
    return 0;
}
}   // namespace ns_hkbStateMachine_getNestedStateMachineInfo

// @f4 0x14189fdf0
namespace ns_hkbStateMachine_getCurrentActiveChild {
// src: PC_PDB_2019 0x14189fdf0 (declaration types; members are read and written at byte offsets)

uint8_t* hkbStateMachine_getCurrentActiveChild(uint8_t* self)
{
    if (((int32_t)*(uint32_t*)(self + 0xf8) > 0)) {
        return (uint8_t*)*(uint64_t*)(((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0xf0) + ((uint64_t)(int64_t)(int32_t)(*(uint32_t*)(self + 0xf8) - 1) + ((uint64_t)(int64_t)(int32_t)(*(uint32_t*)(self + 0xf8) - 1) * (uint64_t)4)) * 8));
    } else {
        return (uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0xd0) + ((uint64_t)(uint32_t)*(uint16_t*)(self + 0x144) >> (uint8_t)0x1) * 8)) + 0x58);
    }
}
}   // namespace ns_hkbStateMachine_getCurrentActiveChild

// @f4 0x1418a04f0
namespace ns_hkbStateMachine_getRandomState {
template <class T> class hkFixedArray {
protected:
  hkPadSpu<T *> m_data;
  hkPadSpu<int> m_size;
  hkFixedArray(T *ptr, int size) : m_data(ptr), m_size(size) {}

public:
  T *begin() { return m_data; }
  T &operator[](int i) { return m_data[i]; }
  int getSize() const { return m_size; }
};
template <class T> class hkLocalBuffer : public hkFixedArray<T> {
public:
  hkLocalBuffer(int n) : hkFixedArray<T>(hkAllocateStack<T>(n), n) {}
  ~hkLocalBuffer() throw() { hkDeallocateStack(begin(), getSize()); }
};

class hkPseudoRandomGenerator {
public:
  float getRandReal01() throw();
};

class hkbBehaviorGraph {
public:
  char m_pad[0xb8];
  hkPseudoRandomGenerator *m_randomGenerator;
};

class hkbStateMachine {
public:
  struct StateInfo {
    char m_pad[0x6c];
    float m_probability;
  };
  char m_pad[0xd0];
  hkArray<StateInfo *> m_states;
  int getRandomState(const int *const stateIndices, int numStates, const hkbBehaviorGraph &behaviorGraph);
};

// src: PC_PDB_2019 0x1418a04f0
int hkbStateMachine::getRandomState(const int *const stateIndices, int numStates,
                                    const hkbBehaviorGraph &behaviorGraph) {
  float zero = 0.0f;
  float total = zero;
  hkLocalBuffer<float> probs(numStates);
  for (int i = 0; i < numStates; i++) {
    const int &index = stateIndices[i];
    probs[i] = m_states[index]->m_probability;
    total += probs[i];
  }
  float r = behaviorGraph.m_randomGenerator->getRandReal01();
  const int last = numStates - 1;
  int chosen = 0;
  float cumulative = zero;
  for (; chosen < last; chosen++) {
    cumulative += (1.0f / total) * probs[chosen];
    if (!(r > cumulative)) {
      return chosen;
    }
  }
  return last;
}
}   // namespace ns_hkbStateMachine_getRandomState

// @f4 0x1418a0700
namespace ns_hkbStateMachine_finish {
// src: PC_PDB_2019 0x1418a0700

extern "C" {
__declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern uint32_t hkMemoryRouter_s_memoryRouter;
}

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
};

extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

template <typename K, typename V, typename Ops>
struct hkMapBase {
    struct Pair;
    Pair* m_elem;
    int m_numElems;
    int m_hashMod;

    hkMapBase() : m_elem(0), m_numElems(0), m_hashMod(-1) {}
    void reserve(hkMemoryAllocator& alloc, int numElements);
    uint32_t insert(hkMemoryAllocator& alloc, K key, V val);
};

template <typename K>
struct hkMapOperations {};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    uint16_t m_memSizeAndFlags;
    int16_t m_referenceCount;
};

class hkbStateMachine {
public:
    struct StateInfo : public hkReferencedObject {
        void* m_unk10;
        void* m_unk18;
        void* m_unk20;
        void* m_unk28;
        void* m_unk30;
        void* m_unk38;
        void* m_unk40;
        void* m_unk48;
        void* m_unk50;
        void* m_unk58;
        void* m_unk60;
        int m_id;
    };

    void* m_vptr;
    uint16_t m_memSizeAndFlags;
    int16_t m_referenceCount;
    int32_t m_pad0C;
    void* m_userData;
    const char* m_name;
    int32_t m_id;
    int8_t m_cloneState;
    int8_t m_pad25[3];
    void* m_unk28;
    void* m_unk30;
    void* m_unk38;
    void* m_unk40;
    void* m_unk48;
    void* m_unk50;
    void* m_unk58;
    void* m_unk60;
    void* m_unk68;
    void* m_unk70;
    void* m_unk78;
    void* m_unk80;
    void* m_unk88;
    void* m_unk90;
    void* m_unk98;
    void* m_unkA0;
    int m_startStateId;
    int m_startStateMode;
    void* m_unkB0;
    void* m_unkB8;
    void* m_unkC0;
    void* m_unkC8;
    hkArray<StateInfo*> m_states;
    void* m_unkE0;
    hkMapBase<uint64_t, uint64_t, hkMapOperations<uint64_t> >* m_stateIdToIndexMap;
    void* m_unkF0;
    void* m_unkF8;
    void* m_unk100;
    void* m_unk108;
    void* m_unk110;
    void* m_unk118;
    void* m_unk120;
    void* m_unk128;
    void* m_unk130;
    int m_unk138;

    void finish();
private:
    void setCurrentStateID(int stateId);
};

void hkbStateMachine::finish() {
    void** tls = (void**)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    hkMemoryAllocator* lifo = (hkMemoryAllocator*)tls[11];
    void* mem = lifo->blockAlloc(sizeof(hkMapBase<uint64_t, uint64_t, hkMapOperations<uint64_t> >));
    hkMapBase<uint64_t, uint64_t, hkMapOperations<uint64_t> >* map =
        new (mem) hkMapBase<uint64_t, uint64_t, hkMapOperations<uint64_t> >();
    m_stateIdToIndexMap = map;
    if (m_states.m_size != 0) {
        map->reserve(hkContainerHeapAllocator_s_alloc, m_states.m_size);
        if (m_states.m_data[0]->m_id != 0) {
            m_stateIdToIndexMap->insert(hkContainerHeapAllocator_s_alloc, m_states.m_data[0]->m_id, 0);
        }
        for (int i = 1; i < m_states.m_size; ++i) {
            if (m_states.m_data[i]->m_id == 0) {
                m_states.m_data[i]->m_id = i;
            }
            m_stateIdToIndexMap->insert(hkContainerHeapAllocator_s_alloc, m_states.m_data[i]->m_id, i);
        }
    }
    setCurrentStateID(m_startStateId);
    m_unk138 = m_startStateId;
}
}   // namespace ns_hkbStateMachine_finish

// @f4 0x1418a0830
namespace ns_hkbStateMachine_insertActiveEvents {
class hkbTransitionEffect;
class hkbCondition;

extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

static void InsertActiveEvent(hkPointerMap<int, bool>& activeEvents, int eventId) {
    if (eventId >= 0) {
        // The map implementation is the pointer map's sole data member.
        typedef hkPointerMap<int, bool>::Storage Storage;
        hkMap<Storage, Storage>& map = reinterpret_cast<hkMap<Storage, Storage>&>(activeEvents);
        map.hkMapBase<Storage, Storage>::insert(hkContainerHeapAllocator_s_alloc, eventId, true);
    }
}

class hkbStateMachine {
    struct TimeInterval {
        int m_enterEventId;
        int m_exitEventId;
        float m_enterTime;
        float m_exitTime;
    };

    struct TransitionInfo {
        enum Flag {
            FLAG_USE_TRIGGER_INTERVAL = 1,
            FLAG_USE_INITIATE_INTERVAL = 2
        };

        TimeInterval m_triggerInterval;
        TimeInterval m_initiateInterval;
        hkbTransitionEffect* m_transition;
        hkbCondition* m_condition;
        int m_eventId;
        int m_toStateId;
        int m_fromNestedStateId;
        int m_toNestedStateId;
        int16_t m_priority;
        uint16_t m_flags;
    };

    class TransitionInfoArray : public hkReferencedObject {
    public:
        hkArray<TransitionInfo> m_transitions;
    };

    static void insertActiveEvents(const TransitionInfoArray* transitions, hkPointerMap<int, bool>& activeEvents);
};

// src: PC_PDB_2019 0x1418a0830
void hkbStateMachine::insertActiveEvents(const TransitionInfoArray* transitions, hkPointerMap<int, bool>& activeEvents) {
    if (!transitions)
        return;

    const int count = transitions->m_transitions.getSize();
    for (int index = 0; index < count; ++index) {
        const TransitionInfo& transition = transitions->m_transitions[index];
        InsertActiveEvent(activeEvents, transition.m_eventId);

        const uint16_t flags = transition.m_flags;
        if (flags & TransitionInfo::FLAG_USE_TRIGGER_INTERVAL) {
            InsertActiveEvent(activeEvents, transition.m_triggerInterval.m_enterEventId);
            InsertActiveEvent(activeEvents, transition.m_triggerInterval.m_exitEventId);
        }
        if (flags & TransitionInfo::FLAG_USE_INITIATE_INTERVAL) {
            InsertActiveEvent(activeEvents, transition.m_initiateInterval.m_enterEventId);
            InsertActiveEvent(activeEvents, transition.m_initiateInterval.m_exitEventId);
        }
    }
}
}   // namespace ns_hkbStateMachine_insertActiveEvents

// @f4 0x1418a0960
namespace ns_hkbStateMachine_sendCurrentStateOnEnter {
struct Object
{
    uint8_t unk00[0xd0];
    void** elements;
    uint8_t unk0d8[0x6c];
    uint16_t flags;
};

void hkbStateMachine_StateInfo_onEnter(void* element, void* arg, Object* self);

void hkbStateMachine_sendCurrentStateOnEnter(Object* self, void* arg)
{
    uint16_t flags = self->flags;
    if (flags & 1)
        return;

    void** elements = self->elements;
    uint64_t index = flags;
    hkbStateMachine_StateInfo_onEnter(elements[index >> 1], arg, self);
    self->flags |= 1;
}
}   // namespace ns_hkbStateMachine_sendCurrentStateOnEnter

// @f4 0x1418a09b0
namespace ns_hkbStateMachine_sendCurrentStateOnExit {
struct EntryOwner
{
    uint8_t unk00[0xd0];
    void** table;
    uint8_t unkd8[0x6c];
    uint16_t handle;
};

void hkbStateMachine_StateInfo_onExit(void* entry, void* arg, EntryOwner* owner);

void hkbStateMachine_sendCurrentStateOnExit(EntryOwner* owner, void* arg)
{
    uint16_t handle = owner->handle;
    if (handle & 1) {
        void* entry = owner->table[static_cast<size_t>(handle) >> 1];
        hkbStateMachine_StateInfo_onExit(entry, arg, owner);
        owner->handle &= 0xfffe;
    }
}
}   // namespace ns_hkbStateMachine_sendCurrentStateOnExit

// @f4 0x1418a0a00
namespace ns_hkbStateMachine_setCurrentStateID {
extern uint64_t hkbStateMachine_getStateIndex(void);

void hkbStateMachine_setCurrentStateID(int64_t argument1,uint32_t argument2)
{
  short value1;

  *(uint32_t *)(argument1 + 0xc0) = argument2;
  value1 = (short)hkbStateMachine_getStateIndex();
  *(short *)(argument1 + 0x144) = value1 * 2;
  return;
}
}   // namespace ns_hkbStateMachine_setCurrentStateID

// @f4 0x1418a0b30
namespace ns_hkMemoryAllocator_bufAlloc_hkbStateListener {
struct Allocator {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* allocate(uint32_t* size);
};

void* hkMemoryAllocator_bufAlloc_hkbStateListener(Allocator* allocator, uint32_t* size)
{
    uint32_t bytes = *size << 3;
    void* result = allocator->allocate(&bytes);
    *size = (int)bytes / 8;
    return result;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_hkbStateListener

// @f4 0x1418a0d10
namespace ns_hkArrayUtil_constructWithCopy_hkbEventProperty {
namespace hkTrait {

template <int N>
struct TraitBool {
};

}  // namespace hkTrait

struct hkReferencedObject {
    void* m_vtable;
    unsigned short m_referenceCount;
    unsigned short m_memSizeAndFlags;
};

struct hkbEventBase {
    int m_id;
};

struct hkbEventProperty : hkbEventBase {
    hkReferencedObject* m_payload;
};

class hkArrayUtil {
public:
    template <typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy, hkTrait::TraitBool<0>);
};

// src: PC_PDB_2019 0x1418a0d10
template <>
void hkArrayUtil::constructWithCopy<hkbEventProperty>(hkbEventProperty* t, int n, const hkbEventProperty& tcopy,
                                                      hkTrait::TraitBool<0>) {
    for (long long i = 0; i < n; ++i) {
        hkbEventProperty* p = t + i;
        if (p) {
            int id = tcopy.m_id;
            p->m_payload = nullptr;
            p->m_id = id;
            hkReferencedObject* incoming = tcopy.m_payload;
            if (incoming && incoming->m_memSizeAndFlags != 0) {
                long old;
                long next;
                do {
                    old = *reinterpret_cast<long*>(&incoming->m_referenceCount);
                    next = old ^ (((old + 1) ^ old) & 0xFFFF);
                } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&incoming->m_referenceCount), next, old) !=
                         old);
            }
            hkReferencedObject* previous = p->m_payload;
            if (previous && previous->m_memSizeAndFlags != 0) {
                long old;
                long next;
                do {
                    old = *reinterpret_cast<long*>(&previous->m_referenceCount);
                    next = old ^ (((old - 1) ^ old) & 0xFFFF);
                } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&previous->m_referenceCount), next, old) !=
                         old);
                if ((next & 0xFFFF) == 0) {
                    void** vtable = reinterpret_cast<void**>(previous->m_vtable);
                    reinterpret_cast<void (*)(void*)>(vtable[3])(previous);
                }
            }
            p->m_payload = incoming;
        }
    }
}
}   // namespace ns_hkArrayUtil_constructWithCopy_hkbEventProperty

// @f4 0x1418a0de0
namespace ns_hkbBehaviorGraph_copySyncInfo_1_1 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter TLS index

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

class hkbGeneratorSyncInfo
{
public:
    hkbGeneratorSyncInfo() throw();
    static void* operator new(size_t nbytes) throw()
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc((int)nbytes);
    }
    static void operator delete(void*, size_t) {}

    char pad00[0x8e];
    bool m_isSyncing;       // 0x8e
    char pad8f[0x19];
};

void hkString_memCpy(void* dst, const void* src, int size) throw();

class hkbGenerator
{
public:
    char pad00[0x78];
    hkbGeneratorSyncInfo* m_syncInfo;   // 0x78
    char pad80[8];
};

class hkbBehaviorGraph : public hkbGenerator
{
public:
    template <int A, int B>
    void copySyncInfo(const hkbGenerator* from, const hkbGenerator* to);
    char pad88[0x1b0 - 0x88];
};

// src: PC_PDB_2019 0x1418a0de0
template <>
void hkbBehaviorGraph::copySyncInfo<1, 1>(const hkbGenerator* from, const hkbGenerator* to)
{
    hkbGeneratorSyncInfo* source = from->m_syncInfo;
    hkbGenerator* dst = const_cast<hkbGenerator*>(to);
    if (!dst->m_syncInfo)
        dst->m_syncInfo = new hkbGeneratorSyncInfo();
    hkbGeneratorSyncInfo* dest = dst->m_syncInfo;
    hkString_memCpy(dest, source, 0xa8);
    dest->m_isSyncing = false;
}
}   // namespace ns_hkbBehaviorGraph_copySyncInfo_1_1

// @f4 0x1418a0ea0
namespace ns_hkArrayUtil_destruct_hkbEventProperty {
// src: PC_PDB_2019 0x1418a0ea0

namespace hkTrait
{
    template <int N>
    struct TraitBool
    {
    };
}

struct RefCount
{
    signed short m_referenceCount;
    unsigned short m_memSizeAndFlags;

    unsigned int &value()
    {
        return *reinterpret_cast<unsigned int *>(this);
    }
    unsigned int value() const
    {
        return *reinterpret_cast<const unsigned int *>(this);
    }
};

struct hkbEventPayload;

struct hkbEventPayloadVtbl
{
    void *m_unknown00;
    void *m_unknown08;
    void *m_unknown10;
    void (*m_deleteThis)(const hkbEventPayload *self);
};

struct hkbEventPayload
{
    hkbEventPayloadVtbl *m_vtbl;
    mutable RefCount m_referenceCount;

    __forceinline void removeReference() const
    {
        if (m_referenceCount.m_memSizeAndFlags != 0)
        {
            unsigned int oldValue = m_referenceCount.value();
            unsigned int newValue;
            do
            {
                oldValue = m_referenceCount.value();
                newValue = (oldValue - 1) ^ oldValue;
                newValue = (newValue & 0xFFFF) ^ oldValue;
            }
            while (_InterlockedCompareExchange((long *)&m_referenceCount.value(), (long)newValue, (long)oldValue) != (long)oldValue);

            if ((newValue & 0xFFFF) == 0)
                m_vtbl->m_deleteThis(this);
        }
    }
};

template <typename T>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_ptr)
            m_ptr->removeReference();
        m_ptr = 0;
    }

    T *m_ptr;
};

class hkbEventBase
{
public:
    int m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
};

class hkArrayUtil
{
public:
    template <typename T>
    static void destruct(T *t, int n, hkTrait::TraitBool<0> trait);
};

template <typename T>
void hkArrayUtil::destruct(T *t, int n, hkTrait::TraitBool<0> trait)
{
    for (int i = n - 1; i >= 0; --i)
        t[i].~T();
}

template void hkArrayUtil::destruct<hkbEventProperty>(hkbEventProperty *t, int n, hkTrait::TraitBool<0> trait);
}   // namespace ns_hkArrayUtil_destruct_hkbEventProperty

// @f4 0x1418a1220
namespace ns_hkLocalPointerMap_ctor_hkbStateMachine {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long a_index);
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkLifoAllocator
{
public:
	void* blockAlloc(int numBytes)
	{
		char* cur = static_cast<char*>(m_cur);
		char* next = cur + numBytes;
		if (numBytes <= m_slabSize && next <= m_end) {
			m_cur = next;
			return cur;
		}
		return allocateFromNewSlab(numBytes);
	}

	uint64_t unk00;   // 00
	uint64_t unk08;   // 08
	int m_slabSize;   // 10
	int pad14;
	void* m_cur;      // 18
	char* m_end;      // 20

protected:
	void* allocateFromNewSlab(int nbytes);
};

struct hkMemoryRouter
{
	static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
	hkLifoAllocator& stack() { return m_stack; }
	hkLifoAllocator m_stack;
};

template <class T> T* hkAllocateStack(int n)
{
	hkLifoAllocator& stack = hkMemoryRouter::getInstance().stack();
	const int bytes = (n * static_cast<int>(sizeof(T)) + 127) & ~127;
	return static_cast<T*>(stack.blockAlloc(bytes));
}

template <class K> struct hkMapOperations {};

template <class K, class V, class Ops>
class hkMapBase
{
public:
	static int getSizeInBytesFor(int numElements);
	void init(void* mem, int sizeInBytes);
	void* m_elem;
	int m_numElems;
	int m_hashMod;
};

struct hkContainerHeapAllocator;
class hkbStateMachine { public: struct TransitionInfo; };

template <class K, class V, class Allocator>
class hkLocalPointerMap : public hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> >
{
public:
	hkLocalPointerMap(int numKeys);
	char* m_mem;     // 10
	int m_memSize;   // 18
};

// src: PC_PDB_2019 0x1418a1220
template <>
hkLocalPointerMap<hkbStateMachine::TransitionInfo*, int, hkContainerHeapAllocator>::hkLocalPointerMap(int numKeys)
{
	m_memSize = getSizeInBytesFor(numKeys);
	m_mem = hkAllocateStack<char>(m_memSize);
	init(m_mem, m_memSize);
}
}   // namespace ns_hkLocalPointerMap_ctor_hkbStateMachine

// @f4 0x1418a1560
namespace ns_hkbEventProperty_ctor_hkbEventBase {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

class hkReferencedObject
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    void addReference()
    {
        if (((m_memSizeAndRefCount >> 16) & 0xffff) != 0)
        {
            long* word = (long*)&m_memSizeAndRefCount;
            long oldVal, newVal;
            do
            {
                oldVal = *word;
                newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }
    void removeReference()
    {
        if (((m_memSizeAndRefCount >> 16) & 0xffff) != 0)
        {
            long* word = (long*)&m_memSizeAndRefCount;
            long oldVal, newVal;
            do
            {
                oldVal = *word;
                newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if ((newVal & 0xffff) == 0)
            {
                vf3();
            }
        }
    }
    unsigned int m_memSizeAndRefCount;
};

class hkbEventPayload : public hkReferencedObject
{
};

template <class T>
class hkRefPtr
{
public:
    hkRefPtr& operator=(T* e)
    {
        if (e != 0)
        {
            e->addReference();
        }
        if (m_pntr != 0)
        {
            m_pntr->removeReference();
        }
        m_pntr = e;
        return *this;
    }
    T* m_pntr;
};

class hkbEventBase
{
public:
    int m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
public:
    hkbEventProperty(const hkbEventBase& e);
};

// src: PC_PDB_2019 0x1418a1560
hkbEventProperty::hkbEventProperty(const hkbEventBase& e)
{
    int id = e.m_id;
    m_payload.m_pntr = 0;
    m_id = id;
    hkbEventPayload* payload = e.m_payload.m_pntr;
    if (payload != 0)
    {
        payload->addReference();
    }
    if (m_payload.m_pntr != 0)
    {
        m_payload.m_pntr->removeReference();
    }
    m_payload.m_pntr = payload;
}
}   // namespace ns_hkbEventProperty_ctor_hkbEventBase

// @f4 0x1418a1600
namespace ns_hkArray_hkbStateMachine_StateInfo_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1418a1600)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkbStateMachine_StateInfo_hkContainerHeapAllocator_dtor

// @f4 0x1418a1660
namespace ns_hkArray_hkbBindable_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1418a1660)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkbBindable_hkContainerHeapAllocator_dtor

// @f4 0x1418a16c0
namespace ns_hkArray_dtor_hkbStateMachine {
class hkMemoryAllocator
{
public:
	virtual ~hkMemoryAllocator();
	virtual void* blockAlloc(int numBytes);
	virtual void blockFree(void* p, int numBytes);
	virtual void* bufAlloc(int& reqNumBytesInOut);
	virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
	static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

class hkbStateMachine
{
public:
	struct ActiveTransitionInfo
	{
		~ActiveTransitionInfo();

		uint64_t unk00;
		uint64_t unk08;
		uint64_t unk10;
		uint64_t unk18;
		uint64_t unk20;
	};
};

template <class T>
class hkArrayBase
{
public:
	int getCapacity() const { return m_capacityAndFlags & 0x3FFFFFFF; }

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
	~hkArray();
};

// src: PC_PDB_2019 0x1418a16c0
template <>
hkArray<hkbStateMachine::ActiveTransitionInfo, hkContainerHeapAllocator>::~hkArray()
{
	hkbStateMachine::ActiveTransitionInfo* data = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		data[i].~ActiveTransitionInfo();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkMemoryAllocator* alloc = &hkContainerHeapAllocator::get();
		alloc->bufFree(m_data, getCapacity() * static_cast<int>(sizeof(hkbStateMachine::ActiveTransitionInfo)));
	}
	m_data = 0;
	m_capacityAndFlags = static_cast<int>(0x80000000);
}
}   // namespace ns_hkArray_dtor_hkbStateMachine

// @f4 0x1418a1740
namespace ns_hkArray_dtor_hkbStateMachine_2 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1418a1740)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[3];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_dtor_hkbStateMachine_2

// @f4 0x1418a17a0
namespace ns_hkArray_dtor_hkbStateMachine_3 {
// src: PC_PDB_2019 0x1418a17a0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

struct Elem
{
	char m_pad[6];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x1418a17a0
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template hkArray<Elem, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_dtor_hkbStateMachine_3

// @f4 0x1418a1800
namespace ns_hkArray_hkbStateMachine_TransitionInfo_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1418a1800)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[9];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkbStateMachine_TransitionInfo_hkContainerHeapAllocator_dtor

// @f4 0x1418a1860
namespace ns_hkArray_hkbEventProperty_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x1418a1860
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hkReferencedObject
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void DeleteThis() const;

	union
	{
		mutable volatile long m_memSizeAndRefCount;
		struct
		{
			unsigned short m_refCount;
			unsigned short m_memSize;
		};
	};

	void removeReference() const
	{
		if (m_memSize == 0)
			return;
		for (;;)
		{
			long old = m_memSizeAndRefCount;
			long value = (long)((((unsigned int)old - 1) ^ (unsigned int)old) & 0xFFFF) ^ old;
			if (_InterlockedCompareExchange(&m_memSizeAndRefCount, value, old) == old)
			{
				if ((unsigned short)value == 0)
					DeleteThis();
				break;
			}
		}
	}
};

struct Elem
{
	char m_head[8];
	hkReferencedObject* m_ref;
	~Elem()
	{
		if (m_ref != 0)
			m_ref->removeReference();
		m_ref = 0;
	}
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x1418a1860
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArray<Elem, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_hkbEventProperty_hkContainerHeapAllocator_dtor

// @f4 0x1418a19a0
namespace ns_hkLocalPointerMap_dtor_hkbStateMachine {
// src: PC_PDB_2019 0x1418a19a0
extern "C" void hkMapBase_clearAndDeallocate_hkMap(void* self, void* alloc);
extern "C" void hkLifoAllocator_slowBlockFree(void* arena, void* p, int n);
extern "C" void hkMapBase_dtor_hkMap(void* self);
extern "C" void* (__stdcall *imp_TlsGetValue)(unsigned long idx);
extern "C" unsigned int hkMemoryRouter_s_memoryRouter;
extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];
struct TlsArena { char pad[0x10]; int limit; char pad2[0x4]; void* end; char pad3[0x8]; void* cur; };
namespace hkbStateMachine { class TransitionInfo; }
struct hkContainerHeapAllocator {};
template<class T, class I, class A> struct hkLocalPointerMap {
    void* reserved0;
    void* reserved1;
    void* data;
    int size;
    ~hkLocalPointerMap();
};
typedef hkLocalPointerMap<hkbStateMachine::TransitionInfo*, int, hkContainerHeapAllocator> Map;
Map::~hkLocalPointerMap() {
    hkMapBase_clearAndDeallocate_hkMap(this, hkContainerHeapAllocator_s_alloc);
    int n = ((int)size + 0x7f) & 0xffffff80;
    void* p = data;
    TlsArena* a = (TlsArena*)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int rounded = (n + 0xf) & 0xfffffff0;
    if (n <= a->limit && (char*)p + rounded == a->end && a->cur != p) {
        a->end = p;
    } else {
        hkLifoAllocator_slowBlockFree(a, p, rounded);
    }
    hkMapBase_clearAndDeallocate_hkMap(this, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_hkMap(this);
}
}   // namespace ns_hkLocalPointerMap_dtor_hkbStateMachine

// @f4 0x1418a1a30
namespace ns_hkPointerMap_dtor_hkbStateMachine {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_hkMap(void*);
void hkMapBase_clearAndDeallocate_hkMap(void*, void*);

void hkPointerMap_dtor_hkbStateMachine(void* apArg1)
{
    hkMapBase_clearAndDeallocate_hkMap(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_hkMap(apArg1);
}
}   // namespace ns_hkPointerMap_dtor_hkbStateMachine

// @f4 0x1418a1a60
namespace ns_hkRefPtr_hkbStateMachine_EventPropertyArray_dtor {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void vfunc1();
    virtual void vfunc2();
    virtual void deleteThisReferencedObject();

    union {
        volatile long m_refAndMem;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            hkReferencedObject* self = const_cast<hkReferencedObject*>(this);
            long oldVal;
            long newVal;
            do {
                oldVal = self->m_refAndMem;
                long dec = oldVal - 1;
                newVal = oldVal ^ ((dec ^ oldVal) & 0xffff);
            } while (_InterlockedCompareExchange(&self->m_refAndMem, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                self->deleteThisReferencedObject();
            }
        }
    }
};

class hkbStateMachine {
public:
    class EventPropertyArray : public hkReferencedObject {};
};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;

    ~hkRefPtr();
};

// src: PC_PDB_2019 0x1418a1a60
template <>
hkRefPtr<hkbStateMachine::EventPropertyArray>::~hkRefPtr() {
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = 0;
}
}   // namespace ns_hkRefPtr_hkbStateMachine_EventPropertyArray_dtor

// @f4 0x1418a1ac0
namespace ns_hkRefPtr_hkbStateMachine_TransitionInfoArray_dtor {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr {
    hkReferencedObject* m_pntr;
    ~hkRefPtr();
};

hkRefPtr::~hkRefPtr() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace ns_hkRefPtr_hkbStateMachine_TransitionInfoArray_dtor

// @f4 0x1418a1b20
namespace ns_hkRefPtr_hkbCustomIdSelector_dtor {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr {
    hkReferencedObject* m_pntr;
    ~hkRefPtr();
};

hkRefPtr::~hkRefPtr() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace ns_hkRefPtr_hkbCustomIdSelector_dtor

// @f4 0x1418a1b80
namespace ns_hkRefPtr_hkbVariableBindingSet_dtor {
// src: PC_PDB_2019 0x1418a1b80

// The base every referenced Havok object shares: its virtual table reaches the
// reference helpers, and the dword at +8 packs the 16-bit count above the
// memory size and flags word.
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();          // +0x00
    virtual const void* getClassType() const; // +0x08
    virtual int getReferenceCount() const;  // +0x10
    virtual void deleteThis();              // +0x18

    union
    {
        uint32_t m_referenceCountWord;      // +0x08
        struct
        {
            uint16_t m_referenceCount;      // low half: the count
            uint16_t m_memSizeAndFlags;     // high half: zero for objects that are not counted
        };
    };
};

class hkbVariableBindingSet : public hkReferencedObject
{
};

template <typename T>
class hkRefPtr
{
public:
    ~hkRefPtr();

private:
    T* m_pntr;
};

template <typename T>
hkRefPtr<T>::~hkRefPtr()
{
    T* owned = m_pntr;
    if (owned != nullptr && owned->m_memSizeAndFlags != 0)
    {
        uint32_t oldValue;
        uint32_t newValue;
        do
        {
            oldValue = owned->m_referenceCountWord;
            newValue = (oldValue & 0xFFFF0000) | ((oldValue - 1) & 0xFFFF);
        }
        while (_InterlockedCompareExchange((long*)&owned->m_referenceCountWord,
                                           (long)newValue, (long)oldValue) != (long)oldValue);
        if ((uint16_t)newValue == 0)
            owned->deleteThis();
    }
    m_pntr = nullptr;
}

template class hkRefPtr<hkbVariableBindingSet>;
}   // namespace ns_hkRefPtr_hkbVariableBindingSet_dtor

// @f4 0x1418a1be0
namespace ns_hkbStateMachine_EventPropertyArray_dtor {
class hkbEventPayload : public hkReferencedObject {};
class hkbEventProperty {
public:
  int m_id;
  hkbEventPayload *m_payload;
  void setPayload(hkbEventPayload *p) {
    if (p)
      p->addReference();
    if (m_payload)
      m_payload->removeReference();
    m_payload = p;
  }
  ~hkbEventProperty() throw() { setPayload(0); }
};

class hkbStateMachine {
public:
  class EventPropertyArray : public hkReferencedObject {
  public:
    hkArray<hkbEventProperty> m_events;
  };
};

// src: PC_PDB_2019 0x1418a1be0
void hkbStateMachine_EventPropertyArray_dtor(hkbStateMachine::EventPropertyArray *self) {
  self->m_events.hkArray<hkbEventProperty>::~hkArray();
  self->hkReferencedObject::~hkReferencedObject();
}
}   // namespace ns_hkbStateMachine_EventPropertyArray_dtor

// @f4 0x1418a1cc0
namespace ns_hkPointerMap_int_int_hkContainerHeapAllocator_operator_new {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

void* hkPointerMap_int_int_hkContainerHeapAllocator_operator_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace ns_hkPointerMap_int_int_hkContainerHeapAllocator_operator_new

// @f4 0x1418a1cf0
namespace ns_hkbStateMachine_EventPropertyArray_operator_new {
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

void hkbStateMachine_EventPropertyArray_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkbStateMachine_EventPropertyArray_operator_new

// @f4 0x1418a1d20
namespace ns_hkbStateMachine_StateInfo_operator_new {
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

void hkbStateMachine_StateInfo_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkbStateMachine_StateInfo_operator_new

// @f4 0x1418a1d50
namespace ns_hkbStateMachine_operator_new {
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

void hkbStateMachine_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkbStateMachine_operator_new

// @f4 0x1418a1d80
namespace ns_hkbStateMachine_EventPropertyArray_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkbStateMachine_EventPropertyArray_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbStateMachine_EventPropertyArray_operator_delete

// @f4 0x1418a1dd0
namespace ns_hkbStateMachine_StateInfo_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkbStateMachine_StateInfo_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbStateMachine_StateInfo_operator_delete

// @f4 0x1418a1e20
namespace ns_hkbStateMachine_TransitionInfoArray_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkbStateMachine_TransitionInfoArray_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbStateMachine_TransitionInfoArray_operator_delete

// @f4 0x1418a1e70
namespace ns_hkbBindable_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkMemoryAllocator& heap() { return *m_heap; }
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
    hkMemoryAllocator* m_heap;   // 58
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    uint16_t m_referenceCount;    // 08
    uint16_t m_memSizeAndFlags;   // 0a
    uint32_t m_pad;
};
class hkbBindable : public hkReferencedObject {
public:
    static void operator delete(void* p, size_t nbytes);
};

// src: PC_PDB_2019 0x1418a1e70 (HK_DECLARE_CLASS_ALLOCATOR sized delete)
void hkbBindable::operator delete(void* p, size_t nbytes) {
    hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
    hkMemoryRouter::getInstance().heap().blockFree(p, (b->m_memSizeAndFlags == 0xffff) ? static_cast<int>(nbytes) : b->m_memSizeAndFlags);
}
}   // namespace ns_hkbBindable_operator_delete

// @f4 0x1418a1ec0
namespace ns_hkbEventProperty_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkbEventProperty_operator_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkbEventProperty_operator_delete

// @f4 0x1418a1f00
namespace ns_hkbStateMachine_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkbStateMachine_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbStateMachine_operator_delete

// @f4 0x1418a1f50
namespace ns_hkArray_hkbStateListener_hkContainerHeapAllocator_operator_assign {
struct hkMemoryAllocator {
    virtual void f00();
    virtual void f08();
    virtual void f10();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" {
    extern char hkContainerHeapAllocator_s_alloc[];
}

struct hkArray {
    void** m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray& operator=(const hkArray& a);
};

// src: PC_PDB_2019 0x1418a1f50
hkArray& hkArray::operator=(const hkArray& a) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < a.m_size) {
        if (m_capacityAndFlags >= 0) {
            ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(m_data, cap * (int)sizeof(void*));
        }
        int req = a.m_size * (int)sizeof(void*);
        m_data = (void**)((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufAlloc(req);
        m_capacityAndFlags = req / (int)sizeof(void*);
    }
    int n = a.m_size;
    m_size = n;
    void** dst = m_data;
    void** src = a.m_data;
    for (int i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return *this;
}
}   // namespace ns_hkArray_hkbStateListener_hkContainerHeapAllocator_operator_assign
