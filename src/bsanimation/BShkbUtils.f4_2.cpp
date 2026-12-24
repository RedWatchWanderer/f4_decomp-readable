// Functions of bsanimation/BShkbUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSTArray.h"
#include <new>
#include <string.h>

// @f4 0x1417036f0
namespace ns_BShkbUtils_LinkSubBehaviorSymbols {
struct hkStringMapOperations {};
template <class Operations, class Allocator> class hkCachedHashMap {
  void *m_elem;
  int m_numElems, m_hashMod;
  Operations m_operations;

public:
  hkCachedHashMap(Operations);
  ~hkCachedHashMap();
};
class hkbSymbolLinker {
  hkArray<hkStringPtr, hkContainerHeapAllocator> m_idToNameMap;
  hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_nameToIdMap;

public:
  hkbSymbolLinker() : m_nameToIdMap(hkStringMapOperations()) {}
};
class hkbBehaviorGraph {
public:
  char graphState[0xc8];
  struct Data {
    char graphData[0x68];
    void *m_stringData;
  } *m_data;
};
struct LoadedBehavior {
  hkbBehaviorGraph *behavior;
};
template <class T, unsigned N> class BSTSmallArray {
  unsigned capacity;
  union {
    T *heap;
    T storage[N];
  };

public:
  unsigned size;
  const T &operator[](unsigned i) const { return (capacity >> 31 ? storage : heap)[i]; }
};
extern void hkbBehaviorLinkingUtils_linkBehaviorAttributes(class hkbBehaviorGraph &behavior, class hkbSymbolLinker &attributeLinker);
extern void hkbBehaviorLinkingUtils_linkBehaviorVariables(class hkbBehaviorGraph &behavior, class hkbSymbolLinker &variableLinker);
extern void hkbBehaviorLinkingUtils_linkBehaviorEvents(class hkbBehaviorGraph &behavior, class hkbSymbolLinker &eventLinker);
extern void hkbBehaviorLinkingUtils_linkBehaviorCharacterProperties(class hkbBehaviorGraph &behavior, class hkbSymbolLinker &characterPropertyLinker);
extern void hkbBehaviorLinkingUtils_linkSubBehavior(class hkbBehaviorGraph &rootBehavior, class hkbBehaviorGraph &subBehavior,
                          class hkbSymbolLinker *attributeLinker, class hkbSymbolLinker *variableLinker,
                          class hkbSymbolLinker *eventLinker, class hkbSymbolLinker *characterPropertyLinker);
namespace BShkbUtils {
// src: PC_PDB_2019 0x1417036f0
void LinkSubBehaviorSymbols(hkbBehaviorGraph &arRootSubBehavior,
                            const BSTSmallArray<LoadedBehavior, 1> &arLoadedSubBehaviorA) {
  if (arRootSubBehavior.m_data && arRootSubBehavior.m_data->m_stringData) {
    hkbSymbolLinker hkbattributeSymbolLinker, hkbvariableSymbolLinker, hkbeventSymbolLinker,
        hkbcharacterPropertySymbolLinker;
    hkbBehaviorLinkingUtils_linkBehaviorAttributes(arRootSubBehavior, hkbattributeSymbolLinker);
    hkbBehaviorLinkingUtils_linkBehaviorVariables(arRootSubBehavior, hkbvariableSymbolLinker);
    hkbBehaviorLinkingUtils_linkBehaviorEvents(arRootSubBehavior, hkbeventSymbolLinker);
    hkbBehaviorLinkingUtils_linkBehaviorCharacterProperties(arRootSubBehavior, hkbcharacterPropertySymbolLinker);
    for (unsigned i = 1; i < arLoadedSubBehaviorA.size; ++i)
      if (arLoadedSubBehaviorA[i].behavior)
        hkbBehaviorLinkingUtils_linkSubBehavior(arRootSubBehavior, *arLoadedSubBehaviorA[i].behavior, &hkbattributeSymbolLinker,
                      &hkbvariableSymbolLinker, &hkbeventSymbolLinker, &hkbcharacterPropertySymbolLinker);
  }
}
}
}   // namespace ns_BShkbUtils_LinkSubBehaviorSymbols

// @f4 0x141703c80
namespace ns_BShkbUtils_RetrieveEventNamesAndIDsFromSymbolLinker {
class BSFixedString {
public:
  BSFixedString(const char *);
  BSFixedString(const BSFixedString &);
  BSFixedString &operator=(const BSFixedString &);
  ~BSFixedString();
  const char *data;
};

extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned int &aiCRC, unsigned __int64 auiData,
                          unsigned int aInitialValue);
extern void BSTScatterTableBase_Rehash_BShkbUtils_2(void *self);

class hkbSymbolLinker {
public:
  hkArray<hkStringPtr> m_idToNameMap;
};

struct BSTDefaultScatterTable;

template <class K, class V, class S> class BSTHashMap;

struct BSTScatterTableBase {
  struct Entry {
    BSFixedString key;
    int value;
    Entry *next;
    Entry(const BSFixedString &k, const int &v, Entry *n)
        : key(k), value(v), next(n) {}
  };
  unsigned metadata, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;

  Entry *getFree(Entry *cells) {
    Entry *slot = 0;
    unsigned remaining = freeCount;
    if (remaining) {
      do {
        freeIndex = (freeIndex - 1) & (capacity - 1);
        Entry *entry = cells + freeIndex;
        if (!entry->next)
          slot = entry;
      } while (!slot);
      freeCount = remaining - 1;
    }
    return slot;
  }
  bool updateExisting(Entry *entry, const BSFixedString &key,
                      const int &value) {
    do {
      if (entry->key.data == key.data) {
        entry->value = value;
        return true;
      }
      entry = entry->next;
    } while (entry != sentinel);
    return false;
  }
  __forceinline void SetAt(const BSFixedString &key, const int &value) {
    unsigned secondHash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(secondHash, (unsigned __int64)key.data, 0);
    const unsigned hash = secondHash;
    for (;;) {
      Entry *cells = entries;
      if (cells) {
        Entry *entry = cells + (size_t(hash) & (capacity - 1));
        if (!entry->next) {
          new (entry) Entry(key, value, sentinel);
          --freeCount;
          break;
        }
        if (updateExisting(entry, key, value))
          break;
        Entry *slot = getFree(cells);
        if (slot) {
          unsigned homeHash;
          BSCRC32_GenerateCRC_u_int_u_int64_u_int(homeHash, (unsigned __int64)entry->key.data, 0);
          Entry *home = cells + (size_t(homeHash) & (capacity - 1));
          if (entry == home) {
            new (slot) Entry(key, value, entry->next);
            entry->next = slot;
          } else {
            while (home->next != entry)
              home = home->next;
            memcpy_s(slot, sizeof(Entry), entry, sizeof(Entry));
            home->next = slot;
            new (entry) Entry(key, value, sentinel);
          }
          break;
        }
      }
      BSTScatterTableBase_Rehash_BShkbUtils_2(this);
    }
  }
};

template <> class BSTHashMap<BSFixedString, int, BSTDefaultScatterTable> {
public:
  void *vptr;
  BSTScatterTableBase table;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  bool SetSize(unsigned);
  void Clear() {
    T *items = static_cast<T *>(this->data);
    if (items) {
      unsigned count = size;
      for (unsigned i = 0; i < count; ++i)
        items[i].~T();
      this->Deallocate();
      size = 0;
    }
  }
  T &operator[](unsigned i) { return static_cast<T *>(this->data)[i]; }
};
namespace BShkbUtils {
// src: PC_PDB_2019 0x141703c80
void RetrieveEventNamesAndIDsFromSymbolLinker(
    const hkbSymbolLinker &arEventLinker,
    BSTHashMap<BSFixedString, int, BSTDefaultScatterTable> &armEventToID,
    BSTArray<BSFixedString, BSTArrayHeapAllocator> &arEventNamesA,
    const char *apNameToPrint) {
  arEventNamesA.Clear();
  arEventNamesA.SetSize(arEventLinker.m_idToNameMap.getSize());
  for (int i = 0; i < arEventLinker.m_idToNameMap.getSize(); ++i) {
    BSFixedString eventName(arEventLinker.m_idToNameMap[i].cString());
    arEventNamesA[i] = eventName;
    armEventToID.table.SetAt(eventName, i);
  }
}
} // namespace BShkbUtils
}   // namespace ns_BShkbUtils_RetrieveEventNamesAndIDsFromSymbolLinker

// @f4 0x141703ed0
namespace ns_BShkbUtils_RetrieveVariableNamesAndIDsFromSymbolLinker {
class BSFixedString {
public:
  BSFixedString(const char *);
  BSFixedString(const BSFixedString &);
  ~BSFixedString();
  const char *data;
};

extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned int &aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
extern void BSTScatterTableBase_Rehash_BShkbUtils_2(void *self);

class hkbSymbolLinker {
public:
  hkArray<hkStringPtr> m_idToNameMap;
};

struct BSTDefaultScatterTable;

template <class K, class V, class S> class BSTHashMap;

struct BSTScatterTableBase {
  struct Entry {
    BSFixedString key;
    int value;
    Entry *next;
    Entry(const BSFixedString &k, const int &v, Entry *n) : key(k), value(v), next(n) {}
  };
  unsigned metadata, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;

  Entry *getFree(Entry *cells) {
    Entry *slot = 0;
    unsigned remaining = freeCount;
    if (remaining) {
      do {
        freeIndex = (freeIndex - 1) & (capacity - 1);
        Entry *entry = cells + freeIndex;
        if (!entry->next)
          slot = entry;
      } while (!slot);
      freeCount = remaining - 1;
    }
    return slot;
  }
  bool updateExisting(Entry *entry, const BSFixedString &key, const int &value) {
    do {
      if (entry->key.data == key.data) {
        entry->value = value;
        return true;
      }
      entry = entry->next;
    } while (entry != sentinel);
    return false;
  }
  __forceinline void SetAt(const BSFixedString &key, const int &value) {
    unsigned secondHash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(secondHash, (unsigned __int64)key.data, 0);
    const unsigned hash = secondHash;
    for (;;) {
      Entry *cells = entries;
      if (cells) {
        Entry *entry = cells + (size_t(hash) & (capacity - 1));
        if (!entry->next) {
          new (entry) Entry(key, value, sentinel);
          --freeCount;
          break;
        }
        if (updateExisting(entry, key, value))
          break;
        Entry *slot = getFree(cells);
        if (slot) {
          unsigned homeHash;
          BSCRC32_GenerateCRC_u_int_u_int64_u_int(homeHash, (unsigned __int64)entry->key.data, 0);
          Entry *home = cells + (size_t(homeHash) & (capacity - 1));
          if (entry == home) {
            new (slot) Entry(key, value, entry->next);
            entry->next = slot;
          } else {
            while (home->next != entry)
              home = home->next;
            memcpy_s(slot, sizeof(Entry), entry, sizeof(Entry));
            home->next = slot;
            new (entry) Entry(key, value, sentinel);
          }
          break;
        }
      }
      BSTScatterTableBase_Rehash_BShkbUtils_2(this);
    }
  }
};

template <> class BSTHashMap<BSFixedString, int, BSTDefaultScatterTable> {
public:
  void *vptr;
  BSTScatterTableBase table;
};

namespace BShkbUtils {
// src: PC_PDB_2019 0x141703ed0
void RetrieveVariableNamesAndIDsFromSymbolLinker(
    const hkbSymbolLinker &arVariableLinker,
    BSTHashMap<BSFixedString, int, BSTDefaultScatterTable> &armVariableToID,
    const BSFixedString &arProjectName) {
  for (int i = 0; i < arVariableLinker.m_idToNameMap.getSize(); ++i) {
    BSFixedString variableName(arVariableLinker.m_idToNameMap[i].cString());
    armVariableToID.table.SetAt(variableName, i);
  }
}
}
}   // namespace ns_BShkbUtils_RetrieveVariableNamesAndIDsFromSymbolLinker

// @f4 0x1417050c0
namespace ns_BShkbUtils_IsGraphInTransition {
// src: PC_PDB_2019 0x1417050c0 (function name, parameter and local names)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T0) are ours; bytes no member names are
// gaps named by their offset)
class hkaBoneAttachment;
class hkbBindableCollector;
class hkbCharacterControllerDriver;
class hkbDockingDriver;
class hkbEventQueue;
class hkbFootIkDriver;
class hkbBehaviorGraph;
class hkbGeneratorOutput;
class hkbNode;
class hkbHandIkDriver;
class hkbPhysicsInterface;
class hkbProjectAssetManager;
class hkbRagdollDriver;
class hkbRagdollInterface;
class hkbSpatialQueryInterface;
class hkbStateListener;
class hkbSyncVariableSetup;
class hkbWorld;
struct hkbBehaviorGraphData;
struct hkbGenerateNodesJob;
struct hkbNodeInternalStateInfo;
struct hkbNodePartitionInfo;

class hkbAnimationBindingSet;
class hkbCharacter;
class hkbCharacterSetup;
class hkbContext;
class hkbEvent;
class hkbProjectData;
class hkbStateMachine;
class hkbSymbolIdMap;
class hkbVariableValueSet;
class hkPseudoRandomGenerator;

// src: PDB 1.10.155 (enumeration hkbNodeType; the values the code uses)
enum hkbNodeType
{
    HKB_NODE_TYPE_FIRST_TRANSITION_EFFECT = 0x30,
    HKB_NODE_TYPE_BLENDING_TRANSITION_EFFECT = 0x30,
    HKB_NODE_TYPE_GENERATOR_TRANSITION_EFFECT = 0x31,
    HKB_NODE_TYPE_END_OF_SPU_TRANSITION_EFFECTS = 0x32,
    HKB_NODE_TYPE_MANUAL_SELECTOR_TRANSITION_EFFECT = 0x32
};

// src: PDB 1.10.155 (struct and members; the size, 0x18)
struct hkbNodeChildInfo
{
    hkbNode* m_node;
    hkbNode* m_nodeClone;
    hkBool m_ignoreEvents;
    hkBool m_reset;
    hkBool m_syncToParent;
    hkBool m_stopped;
    unsigned char unknown014[0x4];
};

// src: Havok 2014.1.0 SDK, hkLocalArray.h (class template, constructor, destructor, wasReallocated and members;
// __forceinline is HK_FORCE_INLINE there)
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline hkLocalArray(int capacity)
        : m_initialCapacity(capacity)
    {
        this->m_data = (capacity ? hkAllocateStack<T>(capacity) : 0);
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    __forceinline ~hkLocalArray()
    {
        if (wasReallocated() != true)
        {
            hkArray<T>::clear();
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    __forceinline hkBool wasReallocated() const { return m_localMemory != this->m_data; }

    T* m_localMemory;
    int m_initialCapacity;
};


// src: PDB 1.10.155 (struct and members; the size, 0x40)
struct hkbNodeInfo
{
    enum Flags
    {
        FLAG_NONE = 0,
        FLAG_IGNORE_EVENTS = 1,
        FLAG_IS_GENERATOR = 2,
        FLAG_SYNC_TO_PARENT = 4,
        FLAG_STOPPED = 8,
        FLAG_HAS_ACTIVATE_BEEN_CALLED = 0x10,
        FLAG_TOUCHED = 0x20,
        FLAG_IS_MODIFIER_ENABLED = 0x40
    };

    hkbNode* m_nodeTemplate;
    hkbNode* m_nodeClone;
    hkbBehaviorGraph* m_behavior;
    hkbNode* m_rootwardmostParentClone;
    hkbNode* m_parentClone;
    hkArray<hkbNodeChildInfo, hkContainerHeapAllocator> m_activeChildren;
    short m_index;
    unsigned char m_numParents;
    unsigned char m_countParents;
    hkFlags<Flags, signed char> m_flags;
};

// src: PDB 1.10.155 (class, base and virtual slots 4 to 6; the size, 0x30)
class hkbBindable : public hkReferencedObject
{
public:
    virtual void collectBindables(hkbBindableCollector&);
    virtual unsigned int copyVariablesToMembers(hkbSyncVariableSetup&, hkbBehaviorGraph&, bool);
    virtual void copyVariableToEnable(hkbSyncVariableSetup&, hkbBehaviorGraph&);

    unsigned char unknown010[0x20];
};

// src: PDB 1.10.155 (class, base, members, virtual slots 7 to 22, the nested ChildrenInfo and isTransitionEffect; the size, 0x50)
class hkbNode : public hkbBindable
{
public:
    enum CloneState
    {
        CLONE_STATE_DEFAULT = 0,
        CLONE_STATE_TEMPLATE = 1,
        CLONE_STATE_CLONE = 2
    };

    struct ChildrenInfo
    {
        ChildrenInfo(hkArray<hkbNodeChildInfo, hkContainerHeapAllocator>& childInfos)
            : m_childInfos(childInfos)
        {
        }

        hkArray<hkbNodeChildInfo, hkContainerHeapAllocator>& m_childInfos;
    };

    virtual void activate(const hkbContext&);
    virtual void update(const hkbContext&, float);
    virtual void handleEvent(const hkbContext&, const hkbEvent&);
    virtual void deactivate(const hkbContext&);
    virtual int getMaxNumChildren(int);
    virtual void getChildren(int, ChildrenInfo&);
    virtual bool isValid(const hkbCharacter*, hkStringPtr&) const;
    virtual void precompute(const hkbContext&);
    virtual hkbNode* cloneNode(hkbBehaviorGraph&) const;
    virtual hkReferencedObject* createInternalState();
    virtual void getInternalState(hkReferencedObject&) const;
    virtual void getInternalStateUser(const hkbBehaviorGraph&, hkReferencedObject&) const;
    virtual void setInternalState(const hkReferencedObject&);
    virtual void setInternalStateUser(const hkbContext&, const hkReferencedObject&, const hkPointerMap<short, hkbNodeInternalStateInfo const*, hkContainerHeapAllocator>&);
    virtual void getActiveEvents(hkPointerMap<int, bool, hkContainerHeapAllocator>&) const;
    virtual void getActiveVariablesSpecial(hkPointerMap<int, bool, hkContainerHeapAllocator>&) const;

    bool isTransitionEffect() const
    {
        return m_type >= HKB_NODE_TYPE_FIRST_TRANSITION_EFFECT && m_type <= HKB_NODE_TYPE_FIRST_TRANSITION_EFFECT + 15;
    }

    static const hkInternalClassMember Members[0];

    unsigned __int64 m_userData;
    hkStringPtr m_name;
    unsigned short m_id;
    hkEnum<CloneState, signed char> m_cloneState;
    hkEnum<hkbNodeType, unsigned char> m_type;
    hkbNodeInfo* m_nodeInfo;
};

// src: PDB 1.10.155 (class, base, members, virtual slots 4 to 5; the size, 0xd8)
class hkbCharacter : public hkReferencedObject
{
public:
    virtual ~hkbCharacter();
    hkbCharacterSetup* accessSetup() { return m_setup.val(); }
    virtual void getNearbyRigidBodies(const hkVector4f& sensorPosWS, float maxDistance, hkbPhysicsInterface* physicsInterface, hkArray<hkReferencedObject*, hkContainerHeapAllocator>& rigidBodies, unsigned int collisionFilterInfo, bool excludeThisCharacter, bool inCharactersOnly);
    virtual void getNearbyCharacters(float maxDistance, hkArray<hkbCharacter*, hkContainerHeapAllocator>& characters);

    static const hkInternalClassMember Members[0];

    hkArray<hkbCharacter*, hkContainerHeapAllocator> m_nearbyCharacters;  // 0x10
    unsigned __int64 m_userData;                                          // 0x20
    short m_currentLod;
    short m_numTracksInLod;
    hkbGeneratorOutput* m_generatorOutput;
    hkStringPtr m_name;
    hkRefPtr<hkbRagdollDriver> m_ragdollDriver;
    hkRefPtr<hkbRagdollInterface> m_ragdollInterface;
    hkRefPtr<hkbCharacterControllerDriver> m_characterControllerDriver;
    hkRefPtr<hkbFootIkDriver> m_footIkDriver;
    hkRefPtr<hkbHandIkDriver> m_handIkDriver;
    hkRefPtr<hkbDockingDriver> m_dockingDriver;
    hkRefPtr<hkReferencedObject> m_aiControlDriver;
    hkRefPtr<hkbCharacterSetup> m_setup;                                  // 0x78
    hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;
    hkRefPtr<hkbProjectData> m_projectData;
    hkRefPtr<hkbAnimationBindingSet> m_animationBindingSet;
    hkbSpatialQueryInterface* m_spatialQueryInterface;
    hkbWorld* m_world;
    hkArray<hkaBoneAttachment*, hkContainerHeapAllocator> m_boneAttachments;
    hkbEventQueue* m_eventQueue;
    void* m_characterLuaState;
    hkbProjectAssetManager* m_assetManager;
    int m_capabilities;
    int m_effectiveCapabilities;
};

// src: PDB 1.10.155 (class, base, members; the size, 0x88)
class hkbGenerator : public hkReferencedObject
{
public:
    unsigned char unknown010[0x78];
};

// src: PDB 1.10.155 (enumeration hkbBehaviorGraph::VariableMode)
class hkbBehaviorGraph : public hkbGenerator
{
public:
    class GlobalTransitionData;

    enum VariableMode
    {
        VARIABLE_MODE_DISCARD_WHEN_INACTIVE = 0,
        VARIABLE_MODE_MAINTAIN_VALUES_WHEN_INACTIVE = 1
    };

    virtual void collectBindables(hkbBindableCollector& arCollector);
    virtual unsigned int copyVariablesToMembers(hkbSyncVariableSetup& arSetup, hkbBehaviorGraph& arGraph, bool abFrom);
    virtual void copyVariableToEnable(hkbSyncVariableSetup& arSetup, hkbBehaviorGraph& arGraph);
    virtual void activate(const hkbContext& arContext);
    virtual void update(const hkbContext& arContext, float afDeltaTime);
    virtual void handleEvent(const hkbContext& arContext, const hkbEvent& arEvent);
    virtual void deactivate(const hkbContext& arContext);
    virtual int getMaxNumChildren(int aiMaxChildren);
    virtual void getChildren(int aiChildIndex, hkbNode::ChildrenInfo& arChildrenInfo);
    virtual bool isValid(const hkbCharacter* apCharacter, hkStringPtr& arString) const;
    virtual void precompute(const hkbContext& arContext);
    virtual hkbNode* cloneNode(hkbBehaviorGraph& arGraph) const;
    virtual hkReferencedObject* createInternalState();
    virtual void getInternalState(hkReferencedObject& arState) const;
    virtual void getInternalStateUser(const hkbBehaviorGraph& arGraph, hkReferencedObject& arState) const;
    virtual void setInternalState(const hkReferencedObject& arState);
    virtual void setInternalStateUser(const hkbContext& arContext, const hkReferencedObject& arState, const hkPointerMap<short, hkbNodeInternalStateInfo const*, hkContainerHeapAllocator>& arMap);
    virtual void getActiveEvents(hkPointerMap<int, bool, hkContainerHeapAllocator>& arEvents) const;
    virtual void getActiveVariablesSpecial(hkPointerMap<int, bool, hkContainerHeapAllocator>& arVariables) const;
    virtual void generate(const hkbContext& arContext, const hkbGeneratorOutput** appOutputs, hkbGeneratorOutput& arOutput, float afTime) const;
    virtual bool canRecycleOutput() const;
    virtual void updateSync(const hkbContext& arContext);
    virtual void setLocalTime(const hkbContext& arContext, float afTime);
    virtual void startEcho(float afDeltaTime);
    virtual void preUpdate(const hkbContext& arContext, float afTime);
    virtual void computePartitionInfo(const hkArray<hkbNodeChildInfo, hkContainerHeapAllocator>& arChildren, const hkbContext& arContext);

    void initVariablesBeforeActivate();

    static const hkInternalClassMember Members[0];

    hkEnum<VariableMode, signed char> m_variableMode;                             // 0x88
    unsigned char unknown089[0x7];
    hkArray<unsigned short, hkContainerHeapAllocator> m_uniqueIdPool;             // 0x90
    hkPointerMap<unsigned short, hkbStateMachine*, hkContainerHeapAllocator>* m_idToStateMachineTemplateMap;
    hkArray<int, hkContainerHeapAllocator> m_mirroredExternalIdMap;
    hkPseudoRandomGenerator* m_pseudoRandomGenerator;
    hkRefPtr<hkbGenerator> m_rootGenerator;
    hkRefPtr<hkbBehaviorGraphData> m_data;
    hkRefPtr<hkbBehaviorGraph> m_template;
    hkbGenerator* m_rootGeneratorClone;
    hkArray<hkbNodeInfo*, hkContainerHeapAllocator>* m_activeNodes;
    hkRefPtr<GlobalTransitionData> m_globalTransitionData;
    hkRefPtr<hkbSymbolIdMap> m_eventIdMap;
    hkRefPtr<hkbSymbolIdMap> m_attributeIdMap;
    hkRefPtr<hkbSymbolIdMap> m_variableIdMap;
    hkRefPtr<hkbSymbolIdMap> m_characterPropertyIdMap;
    hkbVariableValueSet* m_variableValueSet;                                      // 0x110
    hkPointerMap<hkbNode*, hkbNode*, hkContainerHeapAllocator>* m_nodeTemplateToCloneMap;
    hkPointerMap<hkbStateListener*, hkbStateListener*, hkContainerHeapAllocator>* m_stateListenerTemplateToCloneMap;
    hkArray<hkbNode*, hkContainerHeapAllocator> m_recentlyCreatedClones;
    hkbNodePartitionInfo* m_nodePartitionInfo;
    int m_numIntermediateOutputs;
    unsigned char unknown144[0x4];
    hkArray<short, hkContainerHeapAllocator> m_intermediateOutputSizes;
    hkArray<hkbGenerateNodesJob*, hkContainerHeapAllocator> m_jobs;
    hkArray<void*, hkContainerHeapAllocator> m_allPartitionMemory;
    hkArray<int, hkContainerHeapAllocator> m_internalToRootVariableIdMap;
    hkArray<int, hkContainerHeapAllocator> m_internalToCharacterCharacterPropertyIdMap;
    hkArray<int, hkContainerHeapAllocator> m_internalToRootAttributeIdMap;
    unsigned short m_nextUniqueId;
    hkBool m_isActive;                                                            // 0x1aa
    hkBool m_isLinked;
    hkBool m_updateActiveNodes;
    hkBool m_updateActiveNodesForEnable;
    hkBool m_checkNodeValidity;
    hkBool m_stateOrTransitionChanged;
};

namespace BShkbUtils
{
    // src: PC_PDB_2019 0x1417050c0
    bool IsGraphInTransition(const hkbCharacter& arCharacter)
    {
        bool bInTransition = false;
        hkbBehaviorGraph* pGraph = arCharacter.m_behaviorGraph.val();
        if (pGraph && pGraph->m_isActive)
        {
            hkArray<hkbNodeInfo*, hkContainerHeapAllocator>& activeNodes = *pGraph->m_activeNodes;
            for (int i = 0; !bInTransition && i < activeNodes.getSize(); ++i)
            {
                hkbNodeInfo* pNodeInfo = activeNodes[i];
                if (!pNodeInfo || !pNodeInfo->m_nodeTemplate || !pNodeInfo->m_nodeTemplate->isTransitionEffect())
                {
                    bInTransition = false;
                    continue;
                }
                hkbNode* pNodeClone = pNodeInfo->m_nodeClone;
                bInTransition = true;
                if (!pNodeClone || pNodeClone->m_type != HKB_NODE_TYPE_GENERATOR_TRANSITION_EFFECT)
                    continue;
                hkLocalArray<hkbNodeChildInfo> childInfos(pNodeClone->getMaxNumChildren(1));
                hkbNode::ChildrenInfo childInfo(childInfos);
                pNodeClone->getChildren(1, childInfo);
                unsigned int uiNumNotStopped = 0;
                const int numChildren = childInfo.m_childInfos.getSize();
                for (int j = 0; j < numChildren; ++j)
                {
                    uiNumNotStopped += childInfo.m_childInfos[j].m_stopped == false;
                }
                bInTransition = uiNumNotStopped > 1;
            }
        }
        return bInTransition;
    }
}
}   // namespace ns_BShkbUtils_IsGraphInTransition

// @f4 0x141705d60
namespace ns_BShkbUtils_GraphTraverser_Next {
class hkbNode;
struct ChildInfo {
    hkbNode *node;
    void *context;
    void *behavior;
};
template <class T> class hkLocalArray : public hkArray<T> {
    T *m_localMemory;
    int m_initialCapacity;

  public:
    hkLocalArray(int capacity) : m_initialCapacity(capacity) {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        m_localMemory = this->m_data;
        this->m_capacityAndFlags = capacity | this->DONT_DEALLOCATE_FLAG;
    }
    ~hkLocalArray() {
        if (m_localMemory == this->m_data)
            this->m_size = 0;
        hkDeallocateStack(m_localMemory, m_initialCapacity);
    }
};
struct ChildCollector {
    hkArray<ChildInfo> *children;
};
struct NodeMethods {
    void *inherited[11];
    int (*childCount)(hkbNode *, int);
    void (*getChildren)(hkbNode *, int, ChildCollector &);
};
class hkbNode {
  public:
    NodeMethods *methods;
};

struct BSTObjectArenaScrapAlloc {
    void *allocator;
};
template <class T, class Alloc, unsigned N> struct BSTObjectArena : private Alloc {
    struct Page {
        char cBuffer[sizeof(T) * N];
        Page *pNext;
    };
    Page *pHead;
    Page **ppTail;
    Page *pCurr;
    Page *pAvail;
    char *pCurrAddPos;
    char *pCurrHeadPos;
    unsigned Size;
    void removeFront() {
        pCurrHeadPos += sizeof(T);
        if (pCurrHeadPos >= pHead->cBuffer + sizeof(pHead->cBuffer)) {
            Page *pNext = pHead->pNext;
            if (pHead == pCurr) {
                pCurrAddPos = 0;
                pCurrHeadPos = 0;
                ppTail = &pHead;
                pCurr = 0;
            } else
                pCurrHeadPos = pNext->cBuffer;
            pHead->pNext = pAvail;
            pAvail = pHead;
            pHead = pNext;
        }
        --Size;
    }
};
namespace BShkbUtils {
class GraphTraverser {
    BSTObjectArena<hkbNode *, BSTObjectArenaScrapAlloc, 32> VisitQueue;
    char SeenNodes[32];
    int Flags;

  public:
    hkbNode *Next();
};
} // namespace BShkbUtils
extern bool BSTBTreePolicy_SetAtIfNotPresentImpl_hkbNode_hkbNode(void *, hkbNode *const &, hkbNode *const &);
extern void *BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_Reserve(void *);
// src: PC_PDB_2019 0x141705d60
hkbNode *BShkbUtils::GraphTraverser::Next() {
    hkbNode *node = 0;
    if (VisitQueue.Size) {
        node = *reinterpret_cast<hkbNode **>(VisitQueue.pCurrHeadPos);
        VisitQueue.removeFront();

        hkLocalArray<ChildInfo> storage(node->methods->childCount(node, Flags));
        ChildCollector childInfos = {&storage};
        node->methods->getChildren(node, Flags, childInfos);
        for (int i = 0; i < childInfos.children->getSize(); ++i) {
            hkbNode *childInfo = (*childInfos.children)[i].node;
            if (BSTBTreePolicy_SetAtIfNotPresentImpl_hkbNode_hkbNode(SeenNodes, childInfo, childInfo)) {
                hkbNode **slot = static_cast<hkbNode **>(BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_Reserve(&VisitQueue));
                if (slot)
                    *slot = childInfo;
            }
        }
    }
    return node;
}
}   // namespace ns_BShkbUtils_GraphTraverser_Next
