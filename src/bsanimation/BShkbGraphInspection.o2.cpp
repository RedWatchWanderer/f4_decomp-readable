// Functions of bsanimation/BShkbGraphInspection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>
#include <xmmintrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSScrapArray.h"
#include "havok_base.h"
#include <type_traits>

// @f4 0x14172a9b0
namespace ns_BShkbUtils_GraphInspectionFunctor_operator_call_BShkbGraphInspection {
// Always false (a trivial override).
bool BShkbUtils_GraphInspectionFunctor_operator_call_BShkbGraphInspection()
{
    return false;
}
}   // namespace ns_BShkbUtils_GraphInspectionFunctor_operator_call_BShkbGraphInspection

// @f4 0x14172a9c0
namespace ns_BShkbUtils_GraphInspectionFunctor_operator_call_BShkbGraphInspection_2 {
// Always true (a trivial override).
bool BShkbUtils_GraphInspectionFunctor_operator_call_BShkbGraphInspection_2()
{
    return true;
}
}   // namespace ns_BShkbUtils_GraphInspectionFunctor_operator_call_BShkbGraphInspection_2

// @f4 0x14172a9d0
namespace ns_BShkbUtils_GraphInspectionFunctor_operator_call_hkbContext_hkbModifier_BShkbUtils_RecursionParameters {
// Always true (a trivial override).
bool BShkbUtils_GraphInspectionFunctor_operator_call_hkbContext_hkbModifier_BShkbUtils_RecursionParameters()
{
    return true;
}
}   // namespace ns_BShkbUtils_GraphInspectionFunctor_operator_call_hkbContext_hkbModifier_BShkbUtils_RecursionParameters

// @f4 0x14172a9e0
namespace ns_BShkbUtils_GraphInspectionFunctor_operator_call_hkbContext_hkbGenerator_BShkbUtils_RecursionParameters {
// Does nothing (an empty override or callback).
void BShkbUtils_GraphInspectionFunctor_operator_call_hkbContext_hkbGenerator_BShkbUtils_RecursionParameters()
{
}
}   // namespace ns_BShkbUtils_GraphInspectionFunctor_operator_call_hkbContext_hkbGenerator_BShkbUtils_RecursionParameters

// @f4 0x14172a9f0
namespace ns_BShkbUtils_GraphInspectionFunctor_ActivateBlenderGeneratorChild {
// Does nothing (an empty override or callback).
void BShkbUtils_GraphInspectionFunctor_ActivateBlenderGeneratorChild()
{
}
}   // namespace ns_BShkbUtils_GraphInspectionFunctor_ActivateBlenderGeneratorChild

// @f4 0x14172aa00
namespace ns_BShkbUtils_SearchAllStateMachineChildrenFunctor_operator_call {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

class ScrapHeap;

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown_Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A BSTArray.  src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* Data() const { return static_cast<T*>(this->data); }

    void Reserve(uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        BSTArrayBase_SetAllocSize(this, functor, this->capacity, count, sizeof(T));
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), this->capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (Data() + index) T(item);
        }
    }
};

// A BSTArray on the scrap heap.  src: PC_PDB_2019
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

class hkbVariableBindingSet;
class hkbBindable;
class hkbNodeInfo;
class hkbGeneratorSyncInfo;
class hkbEventPayload;
class hkbCustomIdSelector;
class hkbCharacter;
class hkbBehaviorGraph;
class hkbEventQueue;
class hkbSharedEventQueue;
class hkbGeneratorOutputListener;
class hkbSyncVariableSetup;
class hkbAttachmentManager;
class hkbStateListener;
class hkbNode;

// src: PC_PDB_2019 hkReferencedObject (layout)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();

    uint32_t m_memSizeAndRefCount;
};

// src: PC_PDB_2019 hkbBindable (layout)
class hkbBindable : public hkReferencedObject {
public:
    hkbVariableBindingSet* m_variableBindingSet;
    hkbBindable** m_cachedBindablesData;
    int m_cachedBindablesSize;
    int m_cachedBindablesCapacity;
    bool m_areBindablesCached;
    bool m_hasEnableChanged;
};

// src: PC_PDB_2019 hkbNode (layout)
class hkbNode : public hkbBindable {
public:
    uint64_t m_userData;
    const char* m_name;
    uint16_t m_id;
    int8_t m_cloneState;
    uint8_t m_type;
    hkbNodeInfo* m_nodeInfo;
};

// src: PC_PDB_2019 hkbGeneratorPartitionInfo (layout)
struct hkbGeneratorPartitionInfo {
    uint32_t m_boneMask[8];
    uint32_t m_partitionMask[1];
    int16_t m_numBones;
    int16_t m_numMaxPartitions;
};

// src: PC_PDB_2019 hkbGenerator (layout)
class hkbGenerator : public hkbNode {
public:
    hkbGeneratorPartitionInfo m_partitionInfo;
    hkbGeneratorSyncInfo* m_syncInfo;
    char m_pad[4];  // declared so in the game's class
};

// src: PC_PDB_2019 hkbEvent (layout)
struct hkbEvent {
    int m_id;
    hkbEventPayload* m_payload;
    hkbNode* m_sender;
};

// src: PC_PDB_2019 hkbStateMachine (layout, up to the states)
class hkbStateMachine : public hkbGenerator {
public:
    // src: PC_PDB_2019 hkbStateMachine::StateInfo (layout)
    class StateInfo : public hkbBindable {
    public:
        hkbStateListener** m_listenersData;
        int m_listenersSize;
        int m_listenersCapacity;
        void* m_enterNotifyEvents;
        void* m_exitNotifyEvents;
        void* m_transitions;
        hkbGenerator* m_generator;
        const char* m_name;
        int m_stateId;
        float m_probability;
        bool m_enable;
        bool m_hasEventlessTransitions;
    };

    hkbEvent m_eventToSendWhenStateOrTransitionChanges;
    hkbCustomIdSelector* m_startStateIdSelector;
    int m_startStateId;
    int m_returnToPreviousStateEventId;
    int m_randomTransitionEventId;
    int m_transitionToNextHigherStateEventId;
    int m_transitionToNextLowerStateEventId;
    int m_syncVariableIndex;
    int m_currentStateId;
    bool m_wrapAroundStateId;
    char m_maxSimultaneousTransitions;
    int8_t m_startStateMode;
    int8_t m_selfTransitionMode;
    bool m_isActive;
    StateInfo** m_statesData;
    int m_statesSize;
    int m_statesCapacity;
};

// src: PC_PDB_2019 hkbContext (layout, up to the behavior)
class hkbContext {
public:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_rootBehavior;
    hkbBehaviorGraph* m_behavior;
};

namespace BShkbUtils {

// src: PC_PDB_2019 BShkbUtils::RecursionParameters (layout)
struct RecursionParameters {
    float fBlendWeight;
    float fMotionWeight;
    uint16_t usUserData;
    uint8_t InactiveAndDepth;
    bool bUseNodeMap;
};

// src: PC_PDB_2019 BShkbUtils::StateRecursionData (layout)
struct StateRecursionData {
    StateRecursionData() {}
    StateRecursionData(const StateRecursionData& other)
        : pStateGenerator(other.pStateGenerator), pLocalBehavior(other.pLocalBehavior), iStateIDToActivate(other.iStateIDToActivate), usUserData(other.usUserData)
    {
    }

    hkbGenerator* pStateGenerator;
    hkbBehaviorGraph* pLocalBehavior;
    int iStateIDToActivate;
    uint16_t usUserData;
};

// Visits the nodes of a behavior graph.  src: PC_PDB_2019 (vtable at 0x142d447b0)
class GraphInspectionFunctor {
public:
    virtual ~GraphInspectionFunctor();
    virtual void BShkbUtils_GraphInspectionFunctor_operator_call_hkbContext_hkbGenerator_BShkbUtils_RecursionParameters();
    virtual void BShkbUtils_GraphInspectionFunctor_operator_call_hkbContext_hkbModifier_BShkbUtils_RecursionParameters();
    virtual void BShkbUtils_GraphInspectionFunctor_operator_call_BShkbGraphInspection_2();
    virtual bool operator()(const hkbContext& arContext, hkbStateMachine& arStateMachine, RecursionParameters& arRecursionParams, BSScrapArray<StateRecursionData>& arNodesToRecurse);
    virtual void BShkbUtils_GraphInspectionFunctor_ActivateBlenderGeneratorChild();

protected:
    virtual hkbGenerator* CheckStateInfo(hkbStateMachine& arStateMachine, int aiStateIndex);
};

// src: PC_PDB_2019 BShkbUtils::SearchAllStateMachineChildrenFunctor
class SearchAllStateMachineChildrenFunctor : public GraphInspectionFunctor {
public:
    virtual bool operator()(const hkbContext& arContext, hkbStateMachine& arStateMachine, RecursionParameters& arRecursionParams, BSScrapArray<StateRecursionData>& arNodesToRecurse);

protected:
    virtual hkbGenerator* CheckStateInfo(hkbStateMachine& arStateMachine, int aiStateIndex);
};

// Queues every state of the state machine whose generator CheckStateInfo accepts.
// src: PC_PDB_2019 0x14172aa00
bool SearchAllStateMachineChildrenFunctor::operator()(const hkbContext& arContext, hkbStateMachine& arStateMachine, RecursionParameters& arRecursionParams, BSScrapArray<StateRecursionData>& arNodesToRecurse)
{
    int numStates = arStateMachine.m_statesSize;
    hkbBehaviorGraph* behavior = arContext.m_behavior;
    if (arNodesToRecurse.size + numStates > arNodesToRecurse.capacity) {
        arNodesToRecurse.Reserve(arNodesToRecurse.size + numStates);
    }
    for (int i = 0; i < numStates; ++i) {
        hkbStateMachine::StateInfo* state = arStateMachine.m_statesData[i];
        hkbGenerator* generator = CheckStateInfo(arStateMachine, i);
        if (generator) {
            StateRecursionData data;
            data.pStateGenerator = generator;
            data.pLocalBehavior = behavior;
            data.iStateIDToActivate = state->m_stateId;
            data.usUserData = arRecursionParams.usUserData;
            arNodesToRecurse.Add(data);
        }
    }
    return true;
}

}
}   // namespace ns_BShkbUtils_SearchAllStateMachineChildrenFunctor_operator_call

// @f4 0x14172ab60
namespace ns_BShkbUtils_SearchAllStateMachineChildrenFunctor_CheckStateInfo {
uint64_t BShkbUtils_SearchAllStateMachineChildrenFunctor_CheckStateInfo(uint64_t argument1,int64_t argument2,int argument3)
{
  uint64_t result = 0;
  if ((argument3 >= 0) && (argument3 < *(int *)(argument2 + 0xd8))) {
    result = *(uint64_t *)(*(int64_t *)(*(int64_t *)(argument2 + 0xd0) + (int64_t)argument3 * 8) + 0x58);
  }
  return result;
}
}   // namespace ns_BShkbUtils_SearchAllStateMachineChildrenFunctor_CheckStateInfo

// @f4 0x14172ab90
namespace ns_BShkbUtils_CopyVariablesToMembersToNode {
template <typename T> static __forceinline T *allocateStack(int n) throw() {
  return hkAllocateStack<T>(n);
}
template <typename T>
static __forceinline void deallocateStack(T *p, int n) throw() {
  hkDeallocateStack<T>(p, n);
}

template <typename T> class hkLocalArray : public hkArray<T> {
public:
  __forceinline hkLocalArray(int capacity) throw()
      : m_initialCapacity(capacity) {
    this->m_data = capacity ? allocateStack<T>(capacity) : 0;
    this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() throw() {
    if (m_localMemory == this->m_data)
      this->clear();
    deallocateStack(m_localMemory, m_initialCapacity);
  }
  __forceinline void pushBack(const T &e) throw() { hkArray<T>::pushBack(e); }

  __forceinline hkResult reserve(int n) throw() {
    return hkArray<T>::reserve(n);
  }
  T *m_localMemory;
  int m_initialCapacity;
};

class hkbSymbolIdMap {
public:
  virtual void slot0();
  virtual void slot1();
  virtual void slot2();
  virtual void slot3();
  virtual int internalToExternal(int) const;
  virtual int externalToInternal(int) const;
  static __forceinline int translate(const hkbSymbolIdMap *from,
                                     const hkbSymbolIdMap *to,
                                     int index) throw() {
    if (from == to)
      return index;
    int external = !from ? index : from->internalToExternal(index);
    return !to ? external : to->externalToInternal(external);
  }
};
class hkbVariableInfo;
class hkbBehaviorGraphData {
public:
  char m_header[0x20];
  hkArray<hkbVariableInfo> m_variableInfos, m_characterPropertyInfos;
};
class hkbBehaviorGraph {
public:
  char m_nodeAndState[0xc8];
  hkbBehaviorGraphData *m_data;
  char m_graphState[0x30];
  hkbSymbolIdMap *m_variableIdMap, *m_characterPropertyIdMap;
};
class hkbCharacterSetup;
class hkbCharacter {
public:
  char m_configuration[0x30];
  void *m_generatorOutput;
  char m_runtime[0x40];
  hkbCharacterSetup *m_setup;
  hkbBehaviorGraph *m_behaviorGraph;
};
class hkbSyncVariableSetup {
public:
  __declspec(align(16)) class hkbVariableValueSet *m_variableValues;
  hkbVariableValueSet *m_characterPropertyValues;
  const int *m_variableIdMap, *m_characterPropertyIdMap;
  class hkbVariableInfo *m_variableInfos, *m_characterPropertyInfos;
  class hkbVariableBounds *m_variableBounds;
  int m_numVariableInfos, m_numCharacterPropertyInfos,
      m_numMinMaxVariableValues;
  bool m_hasEnableChanged;
  void setRootBehavior(hkbBehaviorGraph &);
  void setCurrentBehavior(hkbBehaviorGraph &);
  void setCharacterSetup(const hkbCharacterSetup &);
};
class hkbContext {
public:
  hkbCharacter *m_character;
  hkbBehaviorGraph *m_rootBehavior, *m_behavior;
  __forceinline hkbBehaviorGraph *root() const {
    return m_rootBehavior ? m_rootBehavior : m_character->m_behaviorGraph;
  }
};

class hkbNode {
public:
  virtual void slot0();
  virtual void slot1();
  virtual void slot2();
  virtual void slot3();
  virtual void slot4();
  virtual int copyVariablesToMembers(hkbSyncVariableSetup &, hkbBehaviorGraph &,
                                     bool);
  __forceinline void sync(hkbSyncVariableSetup &s,
                          hkbBehaviorGraph &g) throw() {
    copyVariablesToMembers(s, g, false);
  }
};
namespace BShkbUtils {
void CopyVariablesToMembersToNode(hkbNode &, const hkbContext &) throw();
}
// src: PC_PDB_2019 0x14172ab90
void BShkbUtils::CopyVariablesToMembersToNode(
    hkbNode &arNode, const hkbContext &arContextC) throw() {
  if (!arContextC.root() || !arContextC.m_character->m_setup ||
      !arContextC.m_behavior)
    return;
  hkbSyncVariableSetup syncVariableSetup;
  syncVariableSetup.setRootBehavior(*arContextC.root());
  syncVariableSetup.setCharacterSetup(*arContextC.m_character->m_setup);
  syncVariableSetup.setCurrentBehavior(*arContextC.m_behavior);
  hkLocalArray<int> variableBindingA(0), characterBindingA(0);
  if (!syncVariableSetup.m_variableIdMap &&
      !syncVariableSetup.m_characterPropertyIdMap &&
      arContextC.m_behavior->m_data &&
      arContextC.m_behavior->m_data->m_variableInfos.getSize() &&
      arContextC.m_behavior->m_data->m_characterPropertyInfos.getSize()) {
    variableBindingA.reserve(
        arContextC.m_behavior->m_data->m_variableInfos.getSize());
    for (int i = 0;
         i < arContextC.m_behavior->m_data->m_variableInfos.getSize(); ++i) {
      int mapped =
          hkbSymbolIdMap::translate(arContextC.m_behavior->m_variableIdMap,
                                    arContextC.root()->m_variableIdMap, i);
      variableBindingA.pushBack(mapped);
    }
    characterBindingA.reserve(
        arContextC.m_behavior->m_data->m_characterPropertyInfos.getSize());
    for (int i = 0;
         i < arContextC.m_behavior->m_data->m_characterPropertyInfos.getSize();
         ++i) {
      int mapped = hkbSymbolIdMap::translate(
          arContextC.m_behavior->m_characterPropertyIdMap,
          arContextC.root()->m_characterPropertyIdMap, i);
      characterBindingA.pushBack(mapped);
    }
    syncVariableSetup.m_variableIdMap = variableBindingA.begin();
    syncVariableSetup.m_characterPropertyIdMap = characterBindingA.begin();
  }
  arNode.sync(syncVariableSetup, *arContextC.root());
}
}   // namespace ns_BShkbUtils_CopyVariablesToMembersToNode

// @f4 0x14172aff0
namespace ns_BShkbUtils_GraphInspection {
struct CollisionWorld;
struct CollisionConfig;
struct CollisionFilter;
struct Query;
struct QueryResult;

struct WorldObject
{
    std::aligned_storage<0x80, 8>::type objectState;
    CollisionWorld* world;
};

struct QueryContext
{
    WorldObject* object;
    CollisionWorld* world;
    std::aligned_storage<0x40, 8>::type queryState;
    CollisionFilter* filter;
    CollisionConfig* config;
};

QueryContext* hkbContext_ctor_hkbCharacter_hkbPhysicsInterface_hkbAttachmentManager(QueryContext* context, WorldObject* object, CollisionFilter* filter, CollisionConfig* config);
void hkbContext_dtor(QueryContext* context);
bool BShkbUtils_GraphInspectionFromNode(const Query* query, QueryResult* result, QueryContext* context, CollisionWorld* world);

bool BShkbUtils_GraphInspection(const Query* query, WorldObject* object, QueryResult* result)
{
    QueryContext context;
    hkbContext_ctor_hkbCharacter_hkbPhysicsInterface_hkbAttachmentManager(&context, object, 0, 0);
    CollisionWorld* world = object->world;
    const bool hit = world && BShkbUtils_GraphInspectionFromNode(query, result, &context, world);
    hkbContext_dtor(&context);
    return hit;
}
}   // namespace ns_BShkbUtils_GraphInspection
