// Functions of Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14173b260
#pragma push_macro("TIMER_INTERN")
#pragma push_macro("TIMER_LIST")
namespace ns_hkbBehaviorGraph_update {
extern unsigned long hkMonitorStream_m_instance;
extern const char string_92[];
extern const char string_1374[];
class hkMonitorStream {
public:
  struct TimerCommand {
    const char *m_commandAndMonitor;
    unsigned m_time0, m_time1;
    __forceinline void setTime() throw() { m_time0 = static_cast<unsigned>(__rdtsc()); }
  };
  struct TimerBeginListCommand : public TimerCommand {
    const char *m_nameOfFirstSplit;
  };
  static __forceinline hkMonitorStream &getInstance() throw() {
    return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
  }
  __forceinline char *getEnd() throw() { return m_end.val(); }
  __forceinline char *getCapacityMinus16() throw() { return m_capacityMinus16.val(); }
  __forceinline hkBool memoryAvailable() throw() { return getEnd() < getCapacityMinus16(); }
  __forceinline void setEnd(char *ptr) throw() { m_end = ptr; }

private:
  hkPadSpu<char *> m_start, m_end, m_capacity, m_capacityMinus16;
};
#define TIMER_INTERN(NAME) { hkMonitorStream &mStream = hkMonitorStream::getInstance(); if (mStream.memoryAvailable()) { hkMonitorStream::TimerCommand *__restrict h = reinterpret_cast<hkMonitorStream::TimerCommand *>(mStream.getEnd()); h->m_commandAndMonitor = NAME; h->setTime(); mStream.setEnd((char *)(h + 1)); } }
#define TIMER_LIST(NAME1, NAME2) { hkMonitorStream &mStream = hkMonitorStream::getInstance(); if (mStream.memoryAvailable()) { hkMonitorStream::TimerBeginListCommand *__restrict h = reinterpret_cast<hkMonitorStream::TimerBeginListCommand *>(mStream.getEnd()); h->m_commandAndMonitor = NAME1; h->m_nameOfFirstSplit = NAME2; h->setTime(); mStream.setEnd((char *)(h + 1)); } }

class hkbBehaviorGraph;
class hkbCharacterSetup;
class hkbEventPayload;
class hkbNode;
class hkbNodeInternalStateInfo;

class hkbEvent {
public:
  int m_id;
  hkbEventPayload *m_payload;
  hkbNode *m_sender;
};

template <typename T> class hkQueue {
public:
  hkQueue() throw();
  ~hkQueue() throw();
  T *m_data;
  int m_capacity;
  int m_head;
  int m_tail;
  int m_elementsInUse;
};

class hkbEventQueue {
public:
  hkQueue<hkbEvent> m_queue;
};

class hkbCharacter {
public:
  char m_state[0x78];
  hkbCharacterSetup *m_setup;
};

class hkbContext {
public:
  hkbCharacter *m_character;
  hkbBehaviorGraph *m_rootBehavior;
  mutable hkbBehaviorGraph *m_behavior;
  mutable const void *m_nodeToIndexMap;
  mutable hkbEventQueue *m_eventQueue;
};

struct hkbSyncVariableSetup {
  void setRootBehavior(hkbBehaviorGraph &rootBehavior) throw();
  void setCharacterSetup(const hkbCharacterSetup &characterSetup) throw();
  void setCurrentBehavior(hkbBehaviorGraph &currentBehavior) throw();
  char m_data[0x50];
};

struct hkbNodeChildInfo {
  hkbNode *m_node;
  hkbNode *m_nodeClone;
  hkBool m_ignoreEvents, m_reset, m_syncToParent, m_stopped;
};

struct hkbNodeInfo {
  hkbNode *m_nodeTemplate;
  hkbNode *m_nodeClone;
  hkbBehaviorGraph *m_behavior;
  hkbNode *m_rootwardmostParentClone;
  hkbNode *m_parentClone;
  hkArray<hkbNodeChildInfo> m_activeChildren;
  hkInt16 m_index;
  hkUint8 m_numParents;
  hkUint8 m_countParents;
  enum Flags { FLAG_NONE = 0, FLAG_IGNORE_EVENTS = 1, FLAG_IS_GENERATOR = 1 << 1 };
  hkFlags<Flags, hkInt8> m_flags;
  bool ignoreEvents() const { return m_flags.anyIsSet(FLAG_IGNORE_EVENTS); }
  bool isGenerator() const { return m_flags.anyIsSet(FLAG_IS_GENERATOR); }
};

class hkbBindable : public hkReferencedObject {
public:
  virtual void collectBindables(void *);
  virtual hkBool32 copyVariablesToMembers(hkbSyncVariableSetup &syncVariableSetup, hkbBehaviorGraph &rootBehavior,
                                          bool reverse);
  virtual void copyVariableToEnable(hkbSyncVariableSetup &, hkbBehaviorGraph &);
  void *m_variableBindingSet;
  hkArray<hkbBindable *> m_cachedBindables;
  hkBool m_areBindablesCached, m_hasEnableChanged;
};

class hkbNode : public hkbBindable {
public:
  virtual void activate(const hkbContext &);
  virtual void update(const hkbContext &context, hkReal timestep);
  virtual void handleEvent(const hkbContext &);
  virtual void deactivate(const hkbContext &);
  virtual int getMaxNumChildren(int);
  virtual void getChildren(int, void *);
  virtual bool isValid(const hkbCharacter *character, hkStringPtr &errorString) const;
  virtual void precompute(const hkbContext &);
  virtual void cloneNode();
  virtual void createInternalState();
  virtual void getInternalState();
  virtual void getInternalStateUser();
  virtual void setInternalState();
  virtual void setInternalStateUser();
  virtual void getActiveEvents();
  virtual void getActiveVariablesSpecial();
  hkUint64 m_userData;
  hkStringPtr m_name;
  hkUint16 m_id;
  hkInt8 m_cloneState;
  hkUint8 m_type;
  hkbNodeInfo *m_nodeInfo;
};

class hkbGenerator : public hkbNode {
public:
  virtual void generate();
  virtual bool canRecycleOutput() const;
  virtual void updateSync(const hkbContext &);
  virtual void setLocalTime(const hkbContext &, hkReal);
  virtual void startEcho(hkReal);
  virtual void preUpdate(const hkbContext &context, hkReal timestep);
};

class hkbModifier : public hkbNode {};

class hkbModifierUtils {
public:
  static void update(const hkbContext &context, hkbModifier &modifier, float timestep,
                     hkbSyncVariableSetup &syncVariableSetup) throw();
};

class hkbBehaviorGraph {
public:
  virtual void update(const hkbContext &context, hkReal timestep);

private:
  void copyVariablesToMembersRoot(const hkbContext &context, bool reverse, bool onlyEnable) throw();
  void updateActiveNodes(const hkbContext &context,
                         hkPointerMap<hkInt16, const hkbNodeInternalStateInfo *> *nodeIdToInternalState) throw();
  void updateSyncOnActiveNodes(const hkbContext &context) throw();
  void computeTimestepForActiveNodes(float rootTimestep, float *nodeTimesteps) throw();
  void processEventlessGlobalTransitions(const hkbContext &context) throw();

  char m_pad[0xe0 - 8];
  hkArray<hkbNodeInfo *> *m_activeNodes;
  char m_pad2[0x1ac - 0xe8];
  hkBool m_updateActiveNodes;
  hkBool m_updateActiveNodesForEnable;
  hkBool m_checkNodeValidity;
};

// src: PC_PDB_2019 0x14173b260
void hkbBehaviorGraph::update(const hkbContext &context, hkReal timestep) {
  if (context.m_behavior) {
    return;
  }
  TIMER_LIST("LthkbBehaviorGraph::update", "StcopyVariablesToMembersRoot")
  copyVariablesToMembersRoot(context, false, true);
  if (m_updateActiveNodes) {
    TIMER_INTERN("StupdateActiveNodes1")
    updateActiveNodes(context, 0);
    TIMER_INTERN("StupdateSyncOnActiveNodes")
    updateSyncOnActiveNodes(context);
  }
  const int numActiveNodes = m_activeNodes->getSize();
  TIMER_INTERN("StcomputeTimestepForActiveNodes")
  hkReal *nodeTimesteps = hkAllocateStack<hkReal>(numActiveNodes);
  computeTimestepForActiveNodes(timestep, nodeTimesteps);
  TIMER_INTERN("StpreUpdate")
  {
  hkStringPtr errorString;
  {
    hkbEventQueue preUpdateEvents;
    for (int i = numActiveNodes - 1; i >= 0; i--) {
      hkbNodeInfo *nodeInfo = (*m_activeNodes)[i];
      if (nodeInfo->isGenerator()) {
        if (!m_checkNodeValidity || nodeInfo->m_nodeClone->isValid(context.m_character, errorString)) {
          context.m_behavior = nodeInfo->m_behavior;
          hkbEventQueue *oldEventQueue = context.m_eventQueue;
          if (nodeInfo->ignoreEvents()) {
            context.m_eventQueue = &preUpdateEvents;
          }
          static_cast<hkbGenerator *>(nodeInfo->m_nodeClone)->preUpdate(context, nodeTimesteps[i]);
          context.m_eventQueue = oldEventQueue;
        }
      }
    }
    context.m_behavior = 0;
  }
  TIMER_INTERN("StUpdateNodes")
  hkbSyncVariableSetup syncVariableSetup;
  syncVariableSetup.setRootBehavior(*this);
  syncVariableSetup.setCharacterSetup(*context.m_character->m_setup);
  hkbBehaviorGraph *currentBehavior = 0;
  for (int i = 0; i < numActiveNodes; i++) {
    hkbNodeInfo *nodeInfo = (*m_activeNodes)[i];
    const hkReal nodeTimestep = nodeTimesteps[i];
    hkbNode *node = nodeInfo->m_nodeClone;
    context.m_behavior = nodeInfo->m_behavior;
    if (nodeInfo->m_behavior != currentBehavior) {
      currentBehavior = nodeInfo->m_behavior;
      syncVariableSetup.setCurrentBehavior(*currentBehavior);
    }
    hkbEventQueue *oldEventQueue = context.m_eventQueue;
    hkbEventQueue updateEvents;
    if (nodeInfo->ignoreEvents()) {
      context.m_eventQueue = &updateEvents;
    }
    if (!(node->m_userData & 1)) {
      if (nodeInfo->isGenerator()) {
        TIMER_LIST("Ltupdate single generator", "StcopyVariablesToMembers")
        const hkBool32 hasBindings = node->copyVariablesToMembers(syncVariableSetup, *this, false);
        if (!m_checkNodeValidity || node->isValid(context.m_character, errorString)) {
          TIMER_INTERN("Stupdate")
          node->update(context, nodeTimestep);
          if (hasBindings) {
            TIMER_INTERN("StcopyVariablesToMembers OUTPUT")
            node->copyVariablesToMembers(syncVariableSetup, *this, true);
          }
        }
        TIMER_INTERN(string_1374)
      } else {
        TIMER_INTERN("TthkbModifierUtils::update")
        hkbModifierUtils::update(context, *static_cast<hkbModifier *>(node), nodeTimestep, syncVariableSetup);
        TIMER_INTERN(string_92)
      }
    }
    context.m_eventQueue = oldEventQueue;
  }
  context.m_behavior = 0;
  TIMER_INTERN("StprocessEventlessGlobalTransitions")
  processEventlessGlobalTransitions(context);
  if (m_updateActiveNodes) {
    TIMER_INTERN("StupdateActiveNodes2")
    updateActiveNodes(context, 0);
  }
  TIMER_INTERN("StupdateSyncOnActiveNodes2")
  updateSyncOnActiveNodes(context);
  TIMER_INTERN(string_1374)
  }
  hkDeallocateStack(nodeTimesteps, numActiveNodes);
}
}   // namespace ns_hkbBehaviorGraph_update
#pragma pop_macro("TIMER_INTERN")
#pragma pop_macro("TIMER_LIST")

// @f4 0x14173bce0
namespace ns_hkbBehaviorGraph_GlobalTransitionData_dtor {
extern "C" {
    __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
    extern uint32_t hkMemoryRouter_s_memoryRouter;
    extern char hkContainerHeapAllocator_s_alloc[];
}

class hkMemoryAllocator {
public:
    virtual void f00();
    virtual void f08();
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkMemoryRouter {
public:
    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;

    static __forceinline hkMemoryRouter& getInstance() {
        return *reinterpret_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    }
};

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
    }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    uint64_t m_refCountAndSize;
};

template <class T>
struct hkPodArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkPodArray() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }

    static __forceinline void operator delete(void* p) {
        hkMemoryRouter::getInstance().m_heap->blockFree(p, static_cast<int>(sizeof(hkPodArray<T>)));
    }
};

template <class KEY>
struct hkMapOperations {};

template <class KEY, class VAL, class OPS>
class hkMapBase {
public:
    struct Dummy;
    typedef Dummy* Iterator;

    struct Pair {
        uint64_t key;
        uint64_t val;
    };

    ~hkMapBase();
    void clearAndDeallocate(hkMemoryAllocator& alloc);

    Pair* m_elem;
    int32_t m_numElems;
    int32_t m_hashMod;

    __forceinline Iterator getIterator() const {
        int32_t i = 0;
        for (; i <= m_hashMod; ++i) {
            if (m_elem[i].key != static_cast<uint64_t>(-1)) {
                break;
            }
        }
        return reinterpret_cast<Iterator>(static_cast<intptr_t>(i));
    }

    __forceinline bool isValid(Iterator it) const {
        return static_cast<int32_t>(reinterpret_cast<intptr_t>(it)) <= m_hashMod;
    }

    __forceinline Iterator getNext(Iterator it) const {
        int32_t i = static_cast<int32_t>(reinterpret_cast<intptr_t>(it)) + 1;
        for (; i <= m_hashMod; ++i) {
            if (m_elem[i].key != static_cast<uint64_t>(-1)) {
                break;
            }
        }
        return reinterpret_cast<Iterator>(static_cast<intptr_t>(i));
    }

    __forceinline uint64_t getValue(Iterator it) const {
        return m_elem[static_cast<int32_t>(reinterpret_cast<intptr_t>(it))].val;
    }
};

template <class KEY, class VAL, class OPS, class ALLOC>
class hkMap : public hkMapBase<KEY, VAL, OPS> {
public:
    __forceinline ~hkMap() {
        this->clearAndDeallocate(ALLOC::get());
    }

    static __forceinline void operator delete(void* p) {
        hkMemoryRouter::getInstance().m_heap->blockFree(p, static_cast<int>(sizeof(hkMap)));
    }
};

class hkbBehaviorGraph {
public:
    struct StateMachineInfo {
        uint8_t m_prefix[0x18];
        hkMap<uint64_t, uint64_t, hkMapOperations<uint64_t>, hkContainerHeapAllocator>* m_eventToTransitionIndexMap;
        hkPodArray<int32_t>* m_eventlessTransitionIndices;
        uint64_t m_tail;
    };

    // src: PC_PDB_2019 0x14173bce0
    class GlobalTransitionData : public hkReferencedObject {
    public:
        virtual ~GlobalTransitionData();

        hkPodArray<StateMachineInfo> m_stateMachineInfos;
        hkPodArray<int32_t> m_eventlessGlobalTransitionStateMachineIndices;
        hkMap<uint64_t, uint64_t, hkMapOperations<uint64_t>, hkContainerHeapAllocator> m_stateMachineTemplateToIndexMap;
        hkMap<uint64_t, uint64_t, hkMapOperations<uint64_t>, hkContainerHeapAllocator> m_eventToStateMachineInfoIndices;
        hkMap<uint64_t, uint64_t, hkMapOperations<uint64_t>, hkContainerHeapAllocator> m_idToStateMachineTemplateMap;
    };
};

// src: PC_PDB_2019 0x14173bce0
hkbBehaviorGraph::GlobalTransitionData::~GlobalTransitionData() {
    for (int i = 0; i < m_stateMachineInfos.m_size; ++i) {
        delete m_stateMachineInfos.m_data[i].m_eventlessTransitionIndices;
        delete m_stateMachineInfos.m_data[i].m_eventToTransitionIndexMap;
    }

    for (hkMapBase<uint64_t, uint64_t, hkMapOperations<uint64_t> >::Iterator it = m_eventToStateMachineInfoIndices.getIterator();
         m_eventToStateMachineInfoIndices.isValid(it);
         it = m_eventToStateMachineInfoIndices.getNext(it)) {
        hkPodArray<int32_t>* arr = reinterpret_cast<hkPodArray<int32_t>*>(m_eventToStateMachineInfoIndices.getValue(it));
        delete arr;
    }
}
}   // namespace ns_hkbBehaviorGraph_GlobalTransitionData_dtor

// @f4 0x14173c040
namespace ns_hkbBehaviorGraph_cloneShallow {
class hkbBehaviorGraphData;
class hkbSymbolIdMap;
class hkbVariableValueSet;


class hkbGenerator : public hkReferencedObject
{
protected:
    unsigned char m_nodeData[0x28];
    hkStringPtr m_name;
    unsigned char m_generatorData[0x38];
};

class hkbBehaviorGraph : public hkbGenerator
{
public:
    class GlobalTransitionData;

    hkbBehaviorGraph* cloneShallow(hkbGenerator* rootGenerator);
    void setEventIdMap(hkbSymbolIdMap* map);
    void setAttributeIdMap(hkbSymbolIdMap* map);
    void setVariableIdMap(hkbSymbolIdMap* map);
    void setCharacterPropertyIdMap(hkbSymbolIdMap* map);
    void setGlobalTransitionData(GlobalTransitionData* data);

private:
    hkbBehaviorGraph(hkbGenerator* rootGenerator, hkbBehaviorGraphData* data, bool cloning);

    typedef hkPointerMap<hkbGenerator*, hkbGenerator*> NodeCloneMap;

    unsigned char m_graphProperties[0x10];
    hkUint8 m_variableMode;
    unsigned char m_graphEvents[0x17];
    const void* m_sharedNodeData;
    unsigned char m_graphVariables[0x18];
    hkRefPtr<hkbGenerator> m_rootGenerator;
    hkRefPtr<hkbBehaviorGraphData> m_data;
    hkRefPtr<hkbBehaviorGraph> m_template;
    unsigned char m_activeNodeData[0x10];
    GlobalTransitionData* m_globalTransitionData;
    hkbSymbolIdMap* m_eventIdMap;
    hkbSymbolIdMap* m_attributeIdMap;
    hkbSymbolIdMap* m_variableIdMap;
    hkbSymbolIdMap* m_characterPropertyIdMap;
    hkbVariableValueSet* m_variableValueSet;
    NodeCloneMap* m_nodeTemplateToClone;
    unsigned char m_runtimeData[0x88];
    hkUint16 m_nextUniqueIdForTransitionEffect;
};

// src: shared Havok symbol name
hkbBehaviorGraph* hkbBehaviorGraph::cloneShallow(hkbGenerator* rootGenerator)
{
    hkbBehaviorGraph* clone = new hkbBehaviorGraph(rootGenerator ? rootGenerator : m_rootGenerator.val(), m_data.val(), true);
    clone->m_name.setPointerAligned(m_name.cString());
    clone->m_variableMode = m_variableMode;
    clone->setEventIdMap(m_eventIdMap);
    clone->setAttributeIdMap(m_attributeIdMap);
    clone->setVariableIdMap(m_variableIdMap);
    clone->setCharacterPropertyIdMap(m_characterPropertyIdMap);
    clone->setGlobalTransitionData(m_globalTransitionData);
    clone->m_nextUniqueIdForTransitionEffect = m_nextUniqueIdForTransitionEffect ? 0xfc00 : 0;
    clone->m_sharedNodeData = m_sharedNodeData;
    clone->m_template = this;
    clone->m_nodeTemplateToClone = new NodeCloneMap;
    return clone;
}
}   // namespace ns_hkbBehaviorGraph_cloneShallow

// @f4 0x14173c200
namespace ns_hkbBehaviorGraph_cloneDeep {
// hkbBehaviorGraph::cloneDeep, written after the Havok 2014.1.0 SDK headers; private
// stand-ins until the shared headers have these Behavior classes.

class hkbBehaviorGraph;
class hkbBehaviorGraphData;
class hkbSymbolIdMap;
class hkTypeInfoRegistry;
class hkaAnimationBinding;

// src: Havok 2014.1.0 SDK, Common/Base/Reflection/hkClass.h
class hkClass
{
public:
    hkBool isSuperClass(const hkClass& cls) const;
};

extern const hkClass hkbGeneratorClass;
extern const hkClass hkbClipGeneratorClass;
extern const hkClass hkbBehaviorReferenceGeneratorClass_2;
extern const hkClass hkbBehaviorGraphClass_2;
extern const hkClass hkbSequenceClass;

// src: Havok 2014.1.0 SDK, Common/Serialize/Util/hkVtableClassRegistry.h
class hkVtableClassRegistry : public hkReferencedObject
{
public:
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual const hkClass* getClassFromVirtualInstance(const void* obj) const = 0;
};

// src: Havok 2014.1.0 SDK, Common/Serialize/Util/hkBuiltinTypeRegistry.h
class hkBuiltinTypeRegistry : public hkReferencedObject
{
public:
    virtual hkTypeInfoRegistry* getTypeInfoRegistry() = 0;
    virtual void unknown028() = 0;
    virtual hkVtableClassRegistry* getVtableClassRegistry() = 0;
};

extern hkBuiltinTypeRegistry* hkSingleton_hkBuiltinTypeRegistry_s_instance;

// src: Havok 2014.1.0 SDK, Common/Serialize/Copier/hkObjectCopier.h
class hkObjectCopier
{
public:
    enum ObjectCopierFlagBits
    {
        FLAG_RESPECT_SERIALIZE_IGNORED = 0x2
    };
};

// src: Havok 2014.1.0 SDK, Common/Serialize/Copier/hkDeepCopier.h
namespace hkDeepCopier
{
    void* deepCopy(const void* source, const hkClass& klass,
                          hkPointerMap<const void*, void*, hkContainerHeapAllocator>* copyFromOriginal,
                          hkVtableClassRegistry* vtableClassRegistry, hkTypeInfoRegistry* loadedObjectRegistry,
                          hkFlags<hkObjectCopier::ObjectCopierFlagBits, hkUint32> flags);
}

class hkbNode : public hkReferencedObject
{
public:
    uint64_t unk0x10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    hkStringPtr m_name;
    uint64_t unk0x40;
    uint64_t unk48;
};

class hkbGenerator : public hkbNode
{
public:
    uint64_t unk0x50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    char m_pad[4];
};

class hkaDefaultAnimationControl : public hkReferencedObject
{
public:
    hkaDefaultAnimationControl(const hkaAnimationBinding* binding, hkBool startEasedIn, int maxCycles);

    uint64_t unk0x10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    const hkaAnimationBinding* m_binding;
    uint64_t unk0x40;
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
};

class hkbClipGenerator : public hkbGenerator
{
public:
    void setAnimationControl(hkaDefaultAnimationControl* control);

    uint64_t unk0x88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    hkRefPtr<hkaDefaultAnimationControl> m_animationControl;
};

class hkbBehaviorReferenceGenerator : public hkbGenerator
{
public:
    void setBehavior(hkbBehaviorGraph* behavior);

    uint64_t unk88;
    hkRefPtr<hkbBehaviorGraph> m_behavior;
};

class hkbSymbolIdMap : public hkReferencedObject
{
};

class hkbSequence : public hkbGenerator
{
public:
    uint64_t unk0x88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    hkRefPtr<hkbSymbolIdMap> m_variableIdMap;
    hkRefPtr<hkbSymbolIdMap> m_eventIdMap;
};

class hkbBehaviorGraph : public hkbGenerator
{
public:
    hkbBehaviorGraph* cloneDeep(bool copyAnimationBindings, bool copyIdMappers, bool copyReferencedBehaviors,
                                hkVtableClassRegistry* vtableClassRegistry, hkTypeInfoRegistry* loadedObjectRegistry,
                                hkbGenerator* replacementRootGenerator,
                                hkPointerMap<hkbBehaviorGraph*, hkbBehaviorGraph*, hkContainerHeapAllocator>*
                                    behaviorToCloneMap);

    void setEventIdMap(hkbSymbolIdMap* map);
    void setAttributeIdMap(hkbSymbolIdMap* map);
    void setVariableIdMap(hkbSymbolIdMap* map);
    void setCharacterPropertyIdMap(hkbSymbolIdMap* map);

private:
    hkbBehaviorGraph(hkbGenerator* rootGenerator, hkbBehaviorGraphData* data, bool isTemplate);

public:
    hkEnum<signed char, signed char> m_variableMode;
    hkArray<hkUint16> m_uniqueIdPool;
    void* m_idToStateMachineTemplateMap;
    hkArray<int> m_mirroredExternalIdMap;
    void* m_pseudoRandomGenerator;
    hkRefPtr<hkbGenerator> m_rootGenerator;
    hkRefPtr<hkbBehaviorGraphData> m_data;
    hkRefPtr<hkbBehaviorGraph> m_template;
    hkbGenerator* m_rootGeneratorClone;
    void* m_activeNodes;
    hkRefPtr<hkReferencedObject> m_globalTransitionData;
    hkRefPtr<hkbSymbolIdMap> m_eventIdMap;
    hkRefPtr<hkbSymbolIdMap> m_attributeIdMap;
    hkRefPtr<hkbSymbolIdMap> m_variableIdMap;
    hkRefPtr<hkbSymbolIdMap> m_characterPropertyIdMap;
    void* m_variableValueSet;
    void* m_nodeTemplateToCloneMap;
    void* m_stateListenerTemplateToCloneMap;
    hkArray<void*> m_recentlyCreatedClones;
    void* m_nodePartitionInfo;
    int m_numIntermediateOutputs;
    hkArray<short> m_intermediateOutputSizes;
    hkArray<void*> m_jobs;
    hkArray<void*> m_allPartitionMemory;
    hkArray<int> m_internalToRootVariableIdMap;
    hkArray<int> m_internalToCharacterCharacterPropertyIdMap;
    hkArray<int> m_internalToRootAttributeIdMap;
    hkUint16 m_nextUniqueId;
    hkBool m_isActive;
    hkBool m_isLinked;
    hkBool m_updateActiveNodes;
    hkBool m_updateActiveNodesForEnable;
    hkBool m_checkNodeValidity;
    hkBool m_stateOrTransitionChanged;
};

// src: PC_PDB_2019 0x14173c200
hkbBehaviorGraph* hkbBehaviorGraph::cloneDeep(
    bool copyAnimationBindings, bool copyIdMappers, bool copyReferencedBehaviors,
    hkVtableClassRegistry* vtableClassRegistry, hkTypeInfoRegistry* loadedObjectRegistry,
    hkbGenerator* replacementRootGenerator,
    hkPointerMap<hkbBehaviorGraph*, hkbBehaviorGraph*, hkContainerHeapAllocator>* behaviorToCloneMap)
{
    if (!vtableClassRegistry)
        vtableClassRegistry = hkSingleton_hkBuiltinTypeRegistry_s_instance->getVtableClassRegistry();
    if (!loadedObjectRegistry)
        loadedObjectRegistry = hkSingleton_hkBuiltinTypeRegistry_s_instance->getTypeInfoRegistry();

    if (!replacementRootGenerator)
        replacementRootGenerator = m_rootGenerator;

    hkPointerMap<const void*, void*, hkContainerHeapAllocator> copyFromOriginal;
    hkPointerMap<hkbBehaviorGraph*, hkbBehaviorGraph*, hkContainerHeapAllocator> _behaviorToCloneMap;
    if (!behaviorToCloneMap)
        behaviorToCloneMap = &_behaviorToCloneMap;

    hkbBehaviorGraph* existing = behaviorToCloneMap->getWithDefault(this, 0);
    if (existing)
        return existing;

    hkbGenerator* rootClone = static_cast<hkbGenerator*>(
        hkDeepCopier::deepCopy(replacementRootGenerator, hkbGeneratorClass, &copyFromOriginal, vtableClassRegistry,
                               loadedObjectRegistry, hkObjectCopier::FLAG_RESPECT_SERIALIZE_IGNORED));

    typedef hkPointerMap<const void*, void*, hkContainerHeapAllocator> CopyMap;
    for (CopyMap::Iterator it = copyFromOriginal.getIterator(); copyFromOriginal.isValid(it);
         it = copyFromOriginal.getNext(it)) {
        const void* original = copyFromOriginal.getKey(it);
        const hkClass* klass = vtableClassRegistry->getClassFromVirtualInstance(original);
        if (!klass)
            continue;

        if (copyAnimationBindings && hkbClipGeneratorClass.isSuperClass(*klass)) {
            const hkbClipGenerator* originalClip = static_cast<const hkbClipGenerator*>(original);
            const hkaDefaultAnimationControl* originalControl = originalClip->m_animationControl;
            if (originalControl) {
                hkbClipGenerator* clip = static_cast<hkbClipGenerator*>(copyFromOriginal.getValue(it));
                hkaDefaultAnimationControl* control =
                    new hkaDefaultAnimationControl(originalControl->m_binding, true, -1);
                clip->setAnimationControl(control);
                control->removeReference();
            }
        }
        else if (copyReferencedBehaviors && hkbBehaviorReferenceGeneratorClass_2.isSuperClass(*klass)) {
            const hkbBehaviorReferenceGenerator* originalRef =
                static_cast<const hkbBehaviorReferenceGenerator*>(original);
            if (originalRef->m_behavior) {
                hkbBehaviorReferenceGenerator* ref =
                    static_cast<hkbBehaviorReferenceGenerator*>(copyFromOriginal.getValue(it));
                hkbBehaviorGraph* behavior = behaviorToCloneMap->getWithDefault(originalRef->m_behavior, 0);
                if (!behavior) {
                    behavior = originalRef->m_behavior->cloneDeep(copyAnimationBindings, copyIdMappers,
                                                                  copyReferencedBehaviors, vtableClassRegistry,
                                                                  loadedObjectRegistry, 0, behaviorToCloneMap);
                    behaviorToCloneMap->insert(originalRef->m_behavior, behavior);
                    ref->setBehavior(behavior);
                    behavior->removeReference();
                }
                else {
                    ref->setBehavior(behavior);
                }
            }
        }
        else if (copyIdMappers && hkbBehaviorGraphClass_2.isSuperClass(*klass)) {
            const hkbBehaviorGraph* originalGraph = static_cast<const hkbBehaviorGraph*>(original);
            if (originalGraph) {
                hkbBehaviorGraph* graph = static_cast<hkbBehaviorGraph*>(copyFromOriginal.getValue(it));
                graph->setEventIdMap(originalGraph->m_eventIdMap);
                graph->setAttributeIdMap(originalGraph->m_attributeIdMap);
                graph->setVariableIdMap(originalGraph->m_variableIdMap);
            }
        }
        else if (hkbSequenceClass.isSuperClass(*klass)) {
            const hkbSequence* originalSequence = static_cast<const hkbSequence*>(original);
            if (originalSequence) {
                hkbSequence* sequence = static_cast<hkbSequence*>(copyFromOriginal.getValue(it));
                sequence->m_eventIdMap = originalSequence->m_eventIdMap.val();
                sequence->m_variableIdMap = originalSequence->m_variableIdMap.val();
            }
        }
    }

    hkbBehaviorGraph* clone = new hkbBehaviorGraph(rootClone, m_data, true);
    clone->m_rootGeneratorClone = rootClone;
    rootClone->removeReference();
    clone->m_name = m_name;
    clone->m_variableMode = m_variableMode;
    if (copyIdMappers) {
        clone->setEventIdMap(m_eventIdMap);
        clone->setAttributeIdMap(m_attributeIdMap);
        clone->setVariableIdMap(m_variableIdMap);
        clone->setCharacterPropertyIdMap(m_characterPropertyIdMap);
    }
    behaviorToCloneMap->insert(this, clone);
    return clone;
}
}   // namespace ns_hkbBehaviorGraph_cloneDeep

// @f4 0x14173c880
namespace ns_hkbBehaviorGraph_generate_hkbContext_hkbGeneratorOutput_bool_float_bool {
extern unsigned long hkMonitorStream_m_instance;
extern const char string_1429[];
extern const char string_1430[];
extern const char string_1374[];

class hkMonitorStream
{
public:
    static hkMonitorStream& getInstance()
    {
        return *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    }

    void timerBeginList(const char* command, const char* firstTimer)
    {
        TimerBeginListCommand* timer = reinterpret_cast<TimerBeginListCommand*>(m_end);
        if (m_end < m_capacityEnd) {
            timer->m_command = command;
            timer->m_name = firstTimer;
            timer->m_time0 = static_cast<unsigned int>(__rdtsc());
            m_end = reinterpret_cast<char*>(timer + 1);
        }
    }

    void addTimerCommand(const char* command)
    {
        TimerCommand* timer = reinterpret_cast<TimerCommand*>(m_end);
        if (m_end < m_capacityEnd) {
            timer->m_command = command;
            timer->m_time0 = static_cast<unsigned int>(__rdtsc());
            m_end = reinterpret_cast<char*>(timer + 1);
        }
    }

private:
    struct TimerCommand
    {
        const char* m_command;
        unsigned int m_time0;
        unsigned int m_time1;
    };

    struct TimerBeginListCommand : TimerCommand
    {
        const char* m_name;
    };

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityEnd;
};

class hkbContext;
class hkbGenerator;
class hkbGeneratorOutput;
struct hkbNodeInfo;

class hkbBehaviorGraph
{
public:
    class GenerateWorkingData
    {
    public:
        GenerateWorkingData(hkbBehaviorGraph* graph, const hkbContext* context, hkbGeneratorOutput* output)
            : m_behavior(graph), m_context(context), m_output(output), m_activeNodes(0), m_outputBuffer(0),
              m_firstNodeIndex(0), m_lastNodeIndex(-1)
        {
            _mm_store_si128(reinterpret_cast<__m128i*>(&m_temporaryOutputs), _mm_setzero_si128());
        }

    private:
        struct TemporaryOutputs
        {
            hkbGeneratorOutput* m_output;
            float* m_nodeTimesteps;
        };

        hkPointerMap<hkbGenerator*, hkbGeneratorOutput*> m_nodeOutputs;
        hkbBehaviorGraph* m_behavior;
        const hkbContext* m_context;
        hkbGeneratorOutput* m_output;
        hkArray<hkbNodeInfo*>* m_activeNodes;
        __declspec(align(16)) TemporaryOutputs m_temporaryOutputs;
        hkbGeneratorOutput* m_outputBuffer;
    public:
        float m_timeOffset;
    private:
        int m_firstNodeIndex;
        short m_lastNodeIndex;
    public:
        bool m_expandPartialPose;
        bool m_generateOnCpu;
    };

    void generate(const hkbContext& context, hkbGeneratorOutput& output, bool expandPartialPose, float timeOffset,
                  bool updateActiveNodes);
    void preGenerate(GenerateWorkingData& data, bool updateActiveNodes, bool setupCpuGenerate);
    void generateInternal(GenerateWorkingData& data);
    void postGenerate(GenerateWorkingData& data);
};

// src: PC_PDB_2019 0x14173c880
void hkbBehaviorGraph::generate(const hkbContext& context, hkbGeneratorOutput& output, bool expandPartialPose,
                                float timeOffset, bool updateActiveNodes)
{
    hkMonitorStream::getInstance().timerBeginList("LthkbBehaviorGraph::generate", "StpreGenerate");
    GenerateWorkingData data(this, &context, &output);
    data.m_timeOffset = timeOffset;
    data.m_generateOnCpu = true;
    data.m_expandPartialPose = expandPartialPose;
    preGenerate(data, updateActiveNodes, true);
    hkMonitorStream::getInstance().addTimerCommand(string_1429);
    generateInternal(data);
    hkMonitorStream::getInstance().addTimerCommand(string_1430);
    postGenerate(data);
    hkMonitorStream::getInstance().addTimerCommand(string_1374);
}
}   // namespace ns_hkbBehaviorGraph_generate_hkbContext_hkbGeneratorOutput_bool_float_bool

// @f4 0x14173d510
namespace ns_hkbBehaviorGraph_startEchoOnSubgraph {
class hkbNode;
class hkbGenerator;

struct hkbNodeInfo
{
    char m_pad[0x3c];
    unsigned char m_flags;
    __forceinline void clearTouched() { m_flags &= 0xdf; }
};

template <class T>
struct hkLocalArray : hkArray<T>
{
    __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        if (capacity)
        {
            this->m_data = hkAllocateStack<T>(capacity);
        }
        else
        {
            this->m_data = 0;
        }
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }
    __forceinline ~hkLocalArray()
    {
        if (m_localMemory == this->m_data)
        {
            this->clear();
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

class hkbBehaviorGraph
{
public:
    bool startEchoOnSubgraph(float echoDuration, hkbGenerator* generatorTemplate);
    hkbNode* getNodeClone(hkbNode* nodeTemplate) const throw();

private:
    bool startEchoOnSubgraphInternal(float echoDuration, hkbNode* nodeClone, hkArray<hkbNodeInfo*>& touched, bool abStateMachinesOnly) throw();
    char m_pad[0xe0];
    hkArray<hkbNodeInfo*>* m_activeNodes;
};

// src: PC_PDB_2019 0x14173d510
bool hkbBehaviorGraph::startEchoOnSubgraph(float echoDuration, hkbGenerator* generatorTemplate)
{
    hkLocalArray<hkbNodeInfo*> touched(m_activeNodes->getSize());
    bool result = startEchoOnSubgraphInternal(echoDuration, getNodeClone(reinterpret_cast<hkbNode*>(generatorTemplate)), touched, false);
    const int count = touched.getSize();
    for (long long i = 0; i < count; i++)
    {
        touched.begin()[i]->clearTouched();
    }
    return result;
}
}   // namespace ns_hkbBehaviorGraph_startEchoOnSubgraph

// @f4 0x14173d6b0
namespace ns_hkbBehaviorGraph_startEchoOnSubStateMachines {
struct hkbNodeInfo
{
    enum { TOUCHED = 0x20 };
    char reserved[0x3c];
    unsigned char m_flags;
};

// A stack-backed array which can grow into heap storage.
template <class T>
class hkLocalArray : public hkArray<T>
{
public:
    explicit hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        m_initialData = this->m_data;
        this->m_capacityAndFlags = capacity | this->DONT_DEALLOCATE_FLAG;
    }

    ~hkLocalArray()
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

class hkbNode {};
class hkbGenerator : public hkbNode {};

class hkbBehaviorGraph
{
public:
    bool startEchoOnSubStateMachines(float echoDuration, hkbGenerator* rootGenerator, hkbGenerator* excludedGenerator);
    hkbNode* getNodeClone(hkbNode* node) const;

private:
    void setNodeTouchedInternal(hkbNode* node, hkArray<hkbNodeInfo*>& touchedNodes);
    bool startEchoOnSubgraphInternal(float echoDuration, hkbNode* root, hkArray<hkbNodeInfo*>& touchedNodes,
                                     bool stateMachinesOnly);

    char reserved[0xe0];
    hkArray<hkbNodeInfo*>* m_activeNodes;
};

// src: PC_PDB_2019 0x14173d6b0
bool hkbBehaviorGraph::startEchoOnSubStateMachines(float echoDuration, hkbGenerator* rootGenerator,
                                                   hkbGenerator* excludedGenerator)
{
    hkLocalArray<hkbNodeInfo*> touchedNodes(m_activeNodes->getSize());
    hkbNode* excludedClone = getNodeClone(excludedGenerator);
    if (excludedClone) {
        setNodeTouchedInternal(excludedClone, touchedNodes);
    }
    const bool started = startEchoOnSubgraphInternal(echoDuration, getNodeClone(rootGenerator), touchedNodes, true);
    const hkLong numTouchedNodes = touchedNodes.getSize();
    for (hkLong i = 0; i < numTouchedNodes; ++i) {
        touchedNodes.begin()[i]->m_flags &= ~hkbNodeInfo::TOUCHED;
    }
    return started;
}
}   // namespace ns_hkbBehaviorGraph_startEchoOnSubStateMachines

// @f4 0x14173da20
namespace ns_hkbBehaviorGraph_getOrCreateStateListenerClone {
class hkbBehaviorGraphData;
class hkbContext;
class hkbGeneratorSyncInfo;
class hkbStateMachine;
class hkbSymbolIdMap;
class hkbVariableBindingSet;
class hkbVariableValueSet;
class hkPseudoRandomGenerator;
struct hkbNodeInfo;

class hkbStateListener : public hkReferencedObject
{
public:
    virtual void onUpdateImplementation(const hkbContext& context, float timestep, hkbStateMachine& stateMachine);
    virtual void onEnterImplementation(const hkbContext& context, hkbStateMachine& stateMachine);
    virtual void onExitImplementation(const hkbContext& context, hkbStateMachine& stateMachine);
    virtual hkbStateListener* clone();
};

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

class hkbBehaviorGraph : public hkbGenerator
{
public:
    hkbStateListener* getOrCreateStateListenerClone(hkbStateListener* stateListenerTemplate);

private:
    class GlobalTransitionData;
    typedef hkPointerMap<hkbStateListener*, hkbStateListener*> StateListenerCloneMap;

    hkInt8 m_variableMode;
    hkArray<hkUint16> m_uniqueIdPool;
    hkPointerMap<hkInt16, hkbStateMachine*>* m_idToStateMachineTemplateMap;
    hkArray<int> m_mirroredExternalIdMap;
    hkPseudoRandomGenerator* m_pseudoRandomGenerator;
    hkRefPtr<hkbGenerator> m_rootGenerator;
    hkRefPtr<hkbBehaviorGraphData> m_data;
    const hkbBehaviorGraph* m_template;
    hkbGenerator* m_rootGeneratorClone;
    hkArray<hkbNodeInfo*>* m_activeNodes;
    hkRefPtr<GlobalTransitionData> m_globalTransitionData;
    const hkbSymbolIdMap* m_eventIdMap;
    const hkbSymbolIdMap* m_attributeIdMap;
    const hkbSymbolIdMap* m_variableIdMap;
    const hkbSymbolIdMap* m_characterPropertyIdMap;
    hkRefPtr<hkbVariableValueSet> m_variableValueSet;
    hkPointerMap<hkbNode*, hkbNode*>* m_nodeTemplateToCloneMap;
    StateListenerCloneMap* m_stateListenerTemplateToCloneMap;
};

// src: Shared symbol registry
hkbStateListener* hkbBehaviorGraph::getOrCreateStateListenerClone(hkbStateListener* stateListenerTemplate)
{
    hkbStateListener* clone = m_stateListenerTemplateToCloneMap
                                  ? m_stateListenerTemplateToCloneMap->getWithDefault(stateListenerTemplate, nullptr)
                                  : nullptr;
    if (!clone) {
        clone = stateListenerTemplate->clone();
        if (!clone) {
            return nullptr;
        }
        if (!m_stateListenerTemplateToCloneMap) {
            m_stateListenerTemplateToCloneMap = new StateListenerCloneMap;
        }
        m_stateListenerTemplateToCloneMap->insert(stateListenerTemplate, clone);
    }
    clone->addReference();
    return clone;
}
}   // namespace ns_hkbBehaviorGraph_getOrCreateStateListenerClone

// @f4 0x14173dc10
namespace ns_hkbBehaviorGraph_setStateOfStateMachine {
class hkbNode;
class hkbCharacter;
class hkbBehaviorGraph;
class hkbNodeInternalStateInfo;
struct hkContainerHeapAllocator;

// src: Havok (class name)
template <class K, class V, class Allocator>
class hkPointerMap;

// src: Havok (class name)
class hkStringPtr {
public:
    // src: PC_PDB_2019 0x1414b0100
    hkStringPtr();
    // src: PC_PDB_2019 0x1414b01c0
    ~hkStringPtr();

    const char* m_stringAndFlag;  // src: Havok
};

// src: Havok (class name)
class hkbContext {
public:
    hkbCharacter* m_character;  // src: Havok
    uint64_t unk08;
    mutable hkbBehaviorGraph* m_behavior;  // src: Havok
};

// src: Havok (class name)
class hkbNode {
public:
    virtual ~hkbNode();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    // src: PC_PDB_2019 0x1418bb680
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorString) const;
};

// src: Havok (class name)
class hkbStateMachine : public hkbNode {
public:
    // src: PC_PDB_2019 0x14170e8c0
    void setState(int stateId, const hkbContext& context, bool resetLocalTime, bool ignoreTransitionDelays, bool forceTransition);
};

// src: Havok (class name)
class hkbBehaviorGraph {
public:
    virtual ~hkbBehaviorGraph();

    // src: PC_PDB_2019 0x14173d880
    hkbNode* getNodeClone(hkbNode* nodeTemplate) const;

    void setStateOfStateMachine(hkbBehaviorGraph* rootBehavior, hkbStateMachine* stateMachine, int stateId, const hkbContext& context, bool resetLocalTime, bool ignoreTransitionDelays, bool forceTransition);

private:
    void updateActiveNodes(const hkbContext& context, hkPointerMap<short, const hkbNodeInternalStateInfo*, hkContainerHeapAllocator>* internalStateInfoMap);
    void updateSyncOnActiveNodes(const hkbContext& context);

public:
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint32_t unk1a8;
    bool m_isActive;  // src: reasoned name
    uint8_t unk1ad;
    bool m_isLinked;  // src: reasoned name
};

// src: PC_PDB_2019 0x14173dc10
void hkbBehaviorGraph::setStateOfStateMachine(hkbBehaviorGraph* rootBehavior, hkbStateMachine* stateMachine, int stateId, const hkbContext& context, bool resetLocalTime, bool ignoreTransitionDelays, bool forceTransition)
{
    context.m_behavior = rootBehavior;

    hkbStateMachine* stateMachineClone = static_cast<hkbStateMachine*>(getNodeClone(stateMachine));

    hkStringPtr errorString;
    if (!m_isLinked || stateMachineClone->isValid(context.m_character, errorString)) {
        stateMachineClone->setState(stateId, context, resetLocalTime, ignoreTransitionDelays, forceTransition);
    }

    context.m_behavior = 0;

    if (m_isActive) {
        updateActiveNodes(context, 0);
        updateSyncOnActiveNodes(context);
    }

    context.m_behavior = 0;
}
}   // namespace ns_hkbBehaviorGraph_setStateOfStateMachine

// @f4 0x14173dce0
namespace ns_hkbBehaviorGraph_initializeGlobalTransitionData {
class hkbVariableBindingSet;
class hkbGeneratorSyncInfo;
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

class hkbStateMachine;
class hkbBehaviorGraphData;
struct hkbNodeInfo;

class hkbBehaviorGraph : public hkbGenerator
{
public:
    class GlobalTransitionData : public hkReferencedObject
    {
    public:
        ~GlobalTransitionData();

    private:
        struct StateMachineInfo
        {
            hkbStateMachine* m_stateMachine;
            hkbGenerator* m_behaviorReference;
            hkArray<hkInt16>* m_wildcardTransitionIndices;
            hkPointerMap<int, hkInt16>* m_eventToTransitionIndex;
            hkArray<int>* m_childStateMachineIndices;
            int m_parentStateMachineIndex;
            int m_parentStateIndex;
        };

        hkArray<StateMachineInfo> m_stateMachineInfos;
        hkArray<int> m_stateMachinesWithWildcardTransitions;
        hkPointerMap<hkbGenerator*, int> m_stateMachineToIndex;
        hkPointerMap<int, hkArray<int>*> m_eventToStateMachineIndices;
        hkPointerMap<hkbGenerator*, int> m_generatorToStateMachineIndex;
    };

    void initializeGlobalTransitionData();

private:
    int collectStateMachinesRootFirstInternal(hkbGenerator* generator, hkbBehaviorGraph* behaviorReference,
        int parentStateMachineIndex, int parentStateIndex, hkPointerMap<hkbGenerator*, int>& visited,
        bool& hasNestedTransitions, hkPointerMap<hkbGenerator*, int>& generatorToStateMachineIndex,
        bool collectGlobalTransitions);

    hkInt8 m_variableMode;
    hkArray<hkUint16> m_uniqueIdPool;
    hkPointerMap<hkUint16, hkbStateMachine*>* m_idToStateMachineTemplateMap;
    hkArray<int> m_mirroredExternalIdMap;
    class hkPseudoRandomGenerator* m_pseudoRandomGenerator;
    hkRefPtr<hkbGenerator> m_rootGenerator;
    hkRefPtr<hkbBehaviorGraphData> m_data;
    const hkbBehaviorGraph* m_template;
    hkbGenerator* m_rootGeneratorClone;
    hkArray<hkbNodeInfo>* m_activeNodes;
    hkRefPtr<GlobalTransitionData> m_globalTransitionData;
};

static_assert(sizeof(hkbBehaviorGraph::GlobalTransitionData) == 0x60, "Global transition data size");

// src: PDB 1.10.155
void hkbBehaviorGraph::initializeGlobalTransitionData()
{
    hkPointerMap<hkbGenerator*, int> visited;
    hkPointerMap<hkbGenerator*, int> generatorToStateMachineIndex;

    if (!m_globalTransitionData)
        m_globalTransitionData.setAndDontIncrementRefCount(new GlobalTransitionData);

    bool hasNestedTransitions = false;

    collectStateMachinesRootFirstInternal(m_rootGenerator, 0, -1, 0, visited, hasNestedTransitions,
        generatorToStateMachineIndex, true);
}
}   // namespace ns_hkbBehaviorGraph_initializeGlobalTransitionData

// @f4 0x1417418a0
namespace ns_hkbBehaviorGraph_discardUnusedStateListenerClones {
class hkbStateListener : public hkReferencedObject {};

template <class T>
struct hkLocalArray : hkArray<T>
{
    __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        if (capacity)
        {
            this->m_data = hkAllocateStack<T>(capacity);
        }
        else
        {
            this->m_data = 0;
        }
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }
    __forceinline ~hkLocalArray()
    {
        if (m_localMemory == this->m_data)
        {
            this->clear();
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

class hkbBehaviorGraph {
  char graphState[0x120];
  hkPointerMap<hkbStateListener*, hkbStateListener*> *m_stateListenerTemplateToCloneMap;
  void discardUnusedStateListenerClones();
};

// src: PC_PDB_2019 0x1417418a0
void hkbBehaviorGraph::discardUnusedStateListenerClones() {
  if (!m_stateListenerTemplateToCloneMap) return;
  hkLocalArray<hkbStateListener*> unusedStateListeners(m_stateListenerTemplateToCloneMap->getSize());
  for (auto it = m_stateListenerTemplateToCloneMap->getIterator();
       m_stateListenerTemplateToCloneMap->isValid(it);
       it = m_stateListenerTemplateToCloneMap->getNext(it)) {
    hkbStateListener *clone = m_stateListenerTemplateToCloneMap->getValue(it);
    hkbStateListener *original = m_stateListenerTemplateToCloneMap->getKey(it);
    if (clone->getReferenceCount() == 1) {
      clone->removeReference();
      unusedStateListeners.pushBack(original);
    }
  }
  const int count = unusedStateListeners.getSize();
  for (int i = 0; i < count; ++i)
    m_stateListenerTemplateToCloneMap->remove(unusedStateListeners[i]);
}
}   // namespace ns_hkbBehaviorGraph_discardUnusedStateListenerClones

// @f4 0x141741c70
namespace ns_hkbBehaviorGraph_updateSyncOnActiveNodes {
extern unsigned long hkMonitorStream_m_instance;
extern const char string_92[];
struct hkMonitorStream {
    struct TimerCommand {
        const char *name;
        unsigned ticks;
    };
    char *m_start;
    TimerCommand *m_end;
    char *m_capacity;
    TimerCommand *m_capacityMinus16;
    void timer(const char *name) throw() {
        TimerCommand *entry = m_end;
        if (entry < m_capacityMinus16) {
            entry->name = name;
            entry->ticks = static_cast<unsigned>(__rdtsc());
            m_end = entry + 1;
        }
    }
    static hkMonitorStream &getInstance() throw() {
        return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
    }
};

class hkbBehaviorGraph;
class hkbCharacter;
class hkbNode;

class hkbContext {
public:
    hkbCharacter *m_character;
    hkbBehaviorGraph *m_rootBehavior;
    mutable hkbBehaviorGraph *m_behavior;
};

struct hkbGeneratorSyncInfo {
    __forceinline void *operator new(hk_size_t nbytes) throw() {
        return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
    }
    hkbGeneratorSyncInfo() throw();
    void setUnsyncable() throw() {
        m_numSyncPoints = 0;
        m_duration = 0.0f;
        m_localTime = 0.0f;
        m_playbackSpeed = 1.0f;
        m_nativePlaybackSpeed = 1.0f;
        m_fraction = -1.0f;
    }
    char m_syncPoints[0x80];
    hkReal m_duration, m_localTime, m_playbackSpeed;
    hkInt8 m_numSyncPoints;
    hkBool m_isCyclic, m_isMirrored, m_isAdditive;
    char m_syncPointsOfInterval[0x10];
    hkReal m_fraction;
    hkReal m_nativePlaybackSpeed;
};

struct hkbNodeChildInfo {
    hkbNode *m_node;
    hkbNode *m_nodeClone;
    hkBool m_ignoreEvents, m_reset, m_syncToParent, m_stopped;
};
struct hkbNodeInfo {
    hkbNode *m_nodeTemplate;
    hkbNode *m_nodeClone;
    hkbBehaviorGraph *m_behavior;
    hkbNode *m_rootwardmostParentClone;
    hkbNode *m_parentClone;
    hkArray<hkbNodeChildInfo> m_activeChildren;
    hkInt16 m_index;
    hkUint8 m_numParents;
    hkUint8 m_countParents;
    hkInt8 m_flags;
    static bool bitSet(unsigned v, int bit) { return ((v >> bit) & 1) != 0; }
    bool isGenerator() const { return bitSet(m_flags, 1); }
};

extern void hkStringPtr_ctor_void(void *self) throw();
extern void hkStringPtr_dtor(void *self) throw();
struct ErrorString {
    __forceinline ErrorString() throw() { hkStringPtr_ctor_void(this); }
    __forceinline ~ErrorString() throw() { hkStringPtr_dtor(this); }
    char m_data[8];
};

class hkbNode {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12();
    virtual bool isValid(const hkbCharacter *character, ErrorString &errorString) const;
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void v22(); virtual void v23(); virtual void v24();
    virtual void updateSync(const hkbContext &context);
    char m_pad[0x78 - 8];
    hkbGeneratorSyncInfo *m_syncInfo;
    __forceinline bool isValidSafe(const hkbCharacter *character, ErrorString &errorString) throw() {
        return isValid(character, errorString);
    }
    __forceinline void updateSyncSafe(const hkbContext &context) throw() { updateSync(context); }
    __forceinline hkbGeneratorSyncInfo &accessSyncInfo() throw() {
        if (!m_syncInfo)
            m_syncInfo = new hkbGeneratorSyncInfo();
        return *m_syncInfo;
    }
};

class hkbBehaviorGraph {
public:
    void updateSyncOnActiveNodes(const hkbContext &context);
    char m_pad[0xe0];
    hkArray<hkbNodeInfo *> *m_activeNodes;
    char m_pad2[0x1ae - 0xe8];
    hkBool m_checkNodeValidity;
};

// src: PC_PDB_2019 0x141741c70
void hkbBehaviorGraph::updateSyncOnActiveNodes(const hkbContext &context) {
    hkMonitorStream::getInstance().timer("TtupdateSyncOnActiveNodes");
    if (m_checkNodeValidity) {
        ErrorString errorString;
        const int numNodes = m_activeNodes->getSize();
        for (long long i = 0; i < numNodes; i++) {
            hkbNodeInfo *nodeInfo = m_activeNodes->begin()[i];
            if (nodeInfo->isGenerator()) {
                hkbNode *nodeClone = nodeInfo->m_nodeClone;
                if (nodeClone->isValidSafe(context.m_character, errorString)) {
                    context.m_behavior = nodeInfo->m_behavior;
                    nodeClone->updateSyncSafe(context);
                } else {
                    nodeClone->accessSyncInfo().setUnsyncable();
                }
            }
        }
    } else {
        ErrorString errorString;
        const int numNodes = m_activeNodes->getSize();
        for (long long i = 0; i < numNodes; i++) {
            hkbNodeInfo *nodeInfo = m_activeNodes->begin()[i];
            if (nodeInfo->isGenerator()) {
                hkbNode *nodeClone = nodeInfo->m_nodeClone;
                context.m_behavior = nodeInfo->m_behavior;
                nodeClone->updateSyncSafe(context);
            }
        }
    }
    context.m_behavior = 0;
    hkMonitorStream::getInstance().timer(string_92);
}
}   // namespace ns_hkbBehaviorGraph_updateSyncOnActiveNodes

// @f4 0x141741eb0
namespace ns_hkbBehaviorGraph_setSyncOnActiveNodes {
// Copies bytes; the symbol map labels this wrapper as hkString::memSet.
void hkString_memCpy(void* destination, const void* source, int numBytes);

class hkbGeneratorSyncInfo {
public:
    hkbGeneratorSyncInfo();

    void* operator new(hk_size_t bytes)
    {
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        return router->heap().blockAlloc(static_cast<int>(bytes));
    }
    void operator delete(void* ptr, hk_size_t bytes)
    {
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->heap().blockFree(ptr, static_cast<int>(bytes));
    }

    hkbGeneratorSyncInfo& operator=(const hkbGeneratorSyncInfo& other)
    {
        hkString_memCpy(this, &other, sizeof(*this));
        m_isMirrored = false;
        return *this;
    }

private:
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

class hkbReferencedGeneratorSyncInfo : public hkReferencedObject {
public:
    hkbGeneratorSyncInfo m_syncInfo;
};

class hkbNodeInternalStateInfo : public hkReferencedObject {
public:
    hkRefPtr<hkbReferencedGeneratorSyncInfo> m_syncInfo;
    hkStringPtr m_nodeName;
    hkRefPtr<hkReferencedObject> m_internalState;
};

class hkbVariableBindingSet;
struct hkbNodeInfo;

class hkbBindable : public hkReferencedObject {
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

class hkbNode : public hkbBindable {
public:
    hkUlong m_userData;
    hkStringPtr m_name;
    hkInt16 m_id;
    hkInt8 m_cloneState;
    hkUint8 m_type;
    hkbNodeInfo* m_nodeInfo;
};

struct hkbGeneratorPartitionInfo {
    hkUint32 m_boneMask[8];
    hkUint32 m_partitionMask[1];
    hkInt16 m_numBones;
    hkInt16 m_numMaxPartitions;
};

class hkbGenerator : public hkbNode {
public:
    hkbGeneratorSyncInfo& accessSyncInfo()
    {
        if (!m_syncInfo)
            m_syncInfo = new hkbGeneratorSyncInfo;
        return *m_syncInfo;
    }

private:
    hkbGeneratorPartitionInfo m_partitionInfo;
    hkbGeneratorSyncInfo* m_syncInfo;
    hkInt8 m_pad[4];
};

struct hkbNodeInfo {
    hkbNode* m_nodeTemplate;
    hkbNode* m_node;
    unsigned char m_traversalData[0x2c];
    hkInt8 m_flags;

    bool isGenerator() const
    {
        enum { GENERATOR_BIT = 1 };
        const hkUint32 flags = m_flags;
        return ((flags >> GENERATOR_BIT) & 1) != 0;
    }
};

class hkbStateMachine;
class hkPseudoRandomGenerator;
class hkbBehaviorGraphData;

class hkbBehaviorGraph : public hkbGenerator {
    void setSyncOnActiveNodes(hkPointerMap<short, const hkbNodeInternalStateInfo*>& nodeIdToInternalState);

    hkInt8 m_variableMode;
    hkArray<hkUint16> m_uniqueIdPool;
    hkPointerMap<short, hkbStateMachine*>* m_idToStateMachineTemplateMap;
    hkArray<int> m_mirroredExternalIdMap;
    hkPseudoRandomGenerator* m_pseudoRandomGenerator;
    hkRefPtr<hkbGenerator> m_rootGenerator;
    hkRefPtr<hkbBehaviorGraphData> m_data;
    const hkbBehaviorGraph* m_template;
    hkbGenerator* m_rootGeneratorClone;
    hkArray<hkbNodeInfo*>* m_activeNodes;
};

// src: PC_PDB_2019 0x141741eb0
void hkbBehaviorGraph::setSyncOnActiveNodes(hkPointerMap<short, const hkbNodeInternalStateInfo*>& nodeIdToInternalState)
{
    for (int i = 0; i < m_activeNodes->getSize(); ++i) {
        hkbNodeInfo* nodeInfo = (*m_activeNodes)[i];
        if (nodeInfo->isGenerator()) {
            const hkbNodeInternalStateInfo* state = nodeIdToInternalState.getWithDefault(nodeInfo->m_nodeTemplate->m_id, NULL);
            if (state) {
                hkbGenerator* generator = static_cast<hkbGenerator*>(nodeInfo->m_node);
                hkbGeneratorSyncInfo& syncInfo = generator->accessSyncInfo();
                syncInfo = state->m_syncInfo->m_syncInfo;
            }
        }
    }
}
}   // namespace ns_hkbBehaviorGraph_setSyncOnActiveNodes

// @f4 0x141742ad0
namespace ns_hkbBehaviorGraph_addNodeReference {
class hkbBehaviorGraph;
class hkbNode;
class hkbSyncVariableSetup;

extern void hkbSyncVariableSetup_setCurrentBehavior(hkbSyncVariableSetup *self, hkbBehaviorGraph &currentBehavior);
extern unsigned __int64 hkMapBase_getWithDefault_u_int64_u_int64(void *self, unsigned __int64 key, unsigned __int64 def);
extern void hkStringPtr_ctor_void(void *self) throw();
extern void hkStringPtr_dtor(void *self) throw();

class hkbCharacter {
public:
  char m_pad[0x80];
  hkbBehaviorGraph *m_behavior;
};

struct hkbNodeInfo {
  char m_pad[0x3a];
  hkUint8 m_numParents;
  hkUint8 m_countParents;
  enum Flags {
    FLAG_NONE = 0,
    FLAG_HAS_ACTIVATE_BEEN_CALLED = 1 << 4,
    FLAG_IS_MODIFIER_ENABLED = 1 << 6
  };
  hkFlags<Flags, hkInt8> m_flags;
  bool hasActivateBeenCalled() const { return m_flags.anyIsSet(FLAG_HAS_ACTIVATE_BEEN_CALLED); }
  void clearHasActivateBeenCalled() { m_flags.andWith(~FLAG_HAS_ACTIVATE_BEEN_CALLED); }
  void clearIsModifierEnabled() { m_flags.andWith(~FLAG_IS_MODIFIER_ENABLED); }
  void setHasActivateBeenCalled() { m_flags.orWith(FLAG_HAS_ACTIVATE_BEEN_CALLED); }
  void assignHasActivateBeenCalled(bool b) {
    m_flags.setWithMask((hkInt8)((~((hkUint32)b - 1)) & FLAG_HAS_ACTIVATE_BEEN_CALLED), FLAG_HAS_ACTIVATE_BEEN_CALLED);
  }
  void assignIsModifierEnabled(bool b) {
    m_flags.setWithMask((hkInt8)((~((hkUint32)b - 1)) & FLAG_IS_MODIFIER_ENABLED), FLAG_IS_MODIFIER_ENABLED);
  }
};

struct hkbNodeInternalStateInfo {
  char m_pad[0x20];
  hkReferencedObject *m_internalState;
  hkUint16 m_nodeId;
  hkBool m_hasActivateBeenCalled;
  hkBool m_isModifierEnabled;
};

class hkbContext {
public:
  hkbCharacter *m_character;
  hkbBehaviorGraph *m_rootBehavior;
  mutable hkbBehaviorGraph *m_behavior;
  char m_pad[0x38 - 0x18];
  mutable hkbSyncVariableSetup *m_syncVariableSetup;
  char m_pad2[0x48 - 0x40];
  void *m_nodeIdToInternalState;
  hkbBehaviorGraph *getRootBehavior() const { return m_rootBehavior != 0 ? m_rootBehavior : m_character->m_behavior; }
};

struct StrBuf {
  char m_s[8];
  StrBuf() throw() { hkStringPtr_ctor_void(this); }
  ~StrBuf() throw() { hkStringPtr_dtor(this); }
};

class hkbNode {
public:
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual hkBool32 copyVariablesToMembers(hkbSyncVariableSetup &sync, hkbBehaviorGraph &root, bool reverse);
  virtual void v6();
  virtual void activate(const hkbContext &context);
  virtual void v8();
  virtual void v9();
  virtual void deactivate(const hkbContext &context);
  virtual void v11();
  virtual void v12();
  virtual bool isValid(const hkbCharacter *character, StrBuf &errorString) const;
  virtual void v14();
  virtual void v15();
  virtual void v16();
  virtual void v17();
  virtual void v18();
  virtual void setInternalState(const hkReferencedObject &internalState);
  virtual void setInternalStateUser(const hkbContext &context, const hkReferencedObject &internalState, void *map);
  char m_pad[0x40 - 8];
  hkUint16 m_id;
  hkInt8 m_cloneState;
  hkUint8 m_type;
  hkbNodeInfo *m_nodeInfo;
};

struct hkbModifier : hkbNode {
  hkBool m_enable;
};

class hkbBehaviorGraph {
public:
  char m_pad[0x1ae];
  hkBool m_checkNodeValidity;
  hkbNode *getOrCreateNodeClone(const hkbContext &context, hkbNode *nodeTemplate, bool mightBeOrphan);
private:
  hkbNode *addNodeReference(const hkbContext &context, hkbNode *nodeTemplate, bool reset);
  void requestUpdateActiveNodesInternal(const hkbContext &context, hkbNode *nodeClone, bool reset);
};

// src: PC_PDB_2019 0x141742ad0
hkbNode *hkbBehaviorGraph::addNodeReference(const hkbContext &context, hkbNode *nodeTemplate, bool reset) {
  hkbNode *nodeClone = getOrCreateNodeClone(context, nodeTemplate, false);
  hkbNodeInfo &nodeInfo = *nodeClone->m_nodeInfo;
  if (reset || !nodeInfo.hasActivateBeenCalled()) {
    hkBool32 hasOutputBindings =
        nodeClone->copyVariablesToMembers(*context.m_syncVariableSetup, *context.getRootBehavior(), false);
    if (reset && nodeInfo.hasActivateBeenCalled()) {
      nodeClone->deactivate(context);
      nodeInfo.clearHasActivateBeenCalled();
      nodeInfo.clearIsModifierEnabled();
      if (hasOutputBindings) {
        nodeClone->copyVariablesToMembers(*context.m_syncVariableSetup, *context.getRootBehavior(), true);
      }
    }
    nodeInfo.setHasActivateBeenCalled();
    StrBuf errorString;
    if (!m_checkNodeValidity || nodeClone->isValid(context.m_character, errorString)) {
      nodeClone->activate(context);
      if (nodeClone->m_type >= 64) {
        nodeInfo.assignIsModifierEnabled(static_cast<bool>(static_cast<hkbModifier *>(nodeClone)->m_enable));
      }
      void *map = context.m_nodeIdToInternalState;
      if (map) {
        hkbNodeInternalStateInfo *info =
            (hkbNodeInternalStateInfo *)hkMapBase_getWithDefault_u_int64_u_int64(map, (unsigned __int64)(__int64)(hkInt16)nodeTemplate->m_id, 0);
        if (info) {
          if (info->m_internalState) {
            nodeClone->setInternalState(*info->m_internalState);
            nodeClone->setInternalStateUser(context, *info->m_internalState, map);
          }
          nodeInfo.assignHasActivateBeenCalled(static_cast<bool>(info->m_hasActivateBeenCalled));
          nodeInfo.assignIsModifierEnabled(static_cast<bool>(info->m_isModifierEnabled));
        }
      }
      if (hasOutputBindings) {
        nodeClone->copyVariablesToMembers(*context.m_syncVariableSetup, *context.getRootBehavior(), true);
      }
      hkbBehaviorGraph *prevBehavior = context.m_behavior;
      if (nodeClone->m_type == 1) {
        context.m_behavior = (hkbBehaviorGraph *)nodeClone;
        hkbSyncVariableSetup_setCurrentBehavior(context.m_syncVariableSetup, *(hkbBehaviorGraph *)nodeClone);
      }
      requestUpdateActiveNodesInternal(context, nodeClone, reset);
      context.m_behavior = prevBehavior;
      hkbSyncVariableSetup_setCurrentBehavior(context.m_syncVariableSetup, *prevBehavior);
    }
  }
  nodeInfo.m_numParents++;
  return nodeClone;
}
}   // namespace ns_hkbBehaviorGraph_addNodeReference
