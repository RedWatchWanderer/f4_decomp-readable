// Functions of Havok/behavior/behavior/generator/manualselector/hkbManualSelectorGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <cstdint>
#include <windows.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "hkbContext.h"
#include "types/hkbCustomIdSelector.h"

// @f4 0x141eed0e0  Havok/behavior/behavior/generator/manualselector/hkbManualSelectorGenerator.cpp:83
namespace ns_hkbManualSelectorGenerator_activate {

class hkbManualSelectorGenerator
{
public:
    virtual void activate(hkbContext const& context);

private:
    short getSelectedGeneratorIndex(hkbContext const& context);

    char  m_pad08[0xb0];               // 0x08: base class and array/reference fields
    short m_currentGeneratorIndex;     // 0xb8
    short m_generatorIndexAtActivate;  // 0xba
    char  m_padBC[4];
};

// src: PC_PDB_2019 0x141eed0e0
void hkbManualSelectorGenerator::activate(hkbContext const& context)
{
    m_currentGeneratorIndex = getSelectedGeneratorIndex(context);
    m_generatorIndexAtActivate = m_currentGeneratorIndex;
}
}   // namespace ns_hkbManualSelectorGenerator_activate

// @f4 0x141eed440  Havok/behavior/behavior/generator/manualselector/hkbManualSelectorGenerator.cpp:177
namespace ns_hkbManualSelectorGenerator_getMaxNumChildren {
// src: PC_PDB_2019 0x141eed440
// hkbManualSelectorGenerator::getMaxNumChildren

class hkbContainerHeapAllocator
{
};



class hkbGenerator
{
public:
    virtual ~hkbGenerator();

private:
    unsigned char m_state[0x80];    // 0x08, the generator's own state
};

class hkbManualSelectorGenerator : public hkbGenerator
{
public:
    virtual void reservedSlot();
    virtual int getMaxNumChildren(int flags);

private:
    hkArray<hkbGenerator*, hkbContainerHeapAllocator> m_generators;    // 0x88
};

int hkbManualSelectorGenerator::getMaxNumChildren(int flags)
{
    if (flags & 1)
        return 1;
    return m_generators.getSize();
}
}   // namespace ns_hkbManualSelectorGenerator_getMaxNumChildren

// @f4 0x141eed460  Havok/behavior/behavior/generator/manualselector/hkbManualSelectorGenerator.cpp:189
namespace ns_hkbManualSelectorGenerator_getChildren {
class hkbNode;
struct hkbNodeChildInfo {
  hkbNode *m_node;
  hkbNode *m_nodeClone;
  hkBool m_ignoreEvents, m_reset, m_syncToParent, m_stopped;
  hkbNodeChildInfo()
      : m_node(0), m_nodeClone(0), m_ignoreEvents(false), m_reset(false), m_syncToParent(false),
        m_stopped(false) {}
};
class hkbNode : public hkReferencedObject {
public:
  struct ChildrenInfo {
    hkArray<hkbNodeChildInfo> &m_childInfos;
  };
};
class hkbGenerator : public hkbNode {
  char m_generatorState[120];
};
class hkbTransitionEffect : public hkbGenerator {};
class hkbCustomIdSelector;
class hkbManualSelectorGenerator : public hkbGenerator {
public:
  hkArray<hkbGenerator *> m_generators;
  short m_selectedGeneratorIndex;
  hkbCustomIdSelector* m_indexSelector;
  hkBool m_selectedIndexCanChangeAfterActivate;
  hkbTransitionEffect *m_generatorChangedTransitionEffect;
  short m_currentGeneratorIndex, m_generatorIndexAtActivate;
  struct ActiveTransitionInfo {
    hkbTransitionEffect *m_transitionEffect;
    void *m_transitionEffectInternalStateInfo;
    short m_transitionReferences[6];
    int m_fromStateId, m_toStateId;
    hkBool m_isReturnToPreviousState;
  };
  hkArray<ActiveTransitionInfo> m_activeTransitions;
  virtual void getChildren(int flags, ChildrenInfo &childrenInfo);
};
// src: PC_PDB_2019 0x141eed460
void hkbManualSelectorGenerator::getChildren(int flags, ChildrenInfo &childrenInfo) {
  if (m_activeTransitions.getSize() > 0) {
    childrenInfo.m_childInfos.setSize(1);
    childrenInfo.m_childInfos[0].m_node = m_activeTransitions.back().m_transitionEffect;
    childrenInfo.m_childInfos[0].m_syncToParent = true;
  } else if (flags & 1) {
    if (m_selectedIndexCanChangeAfterActivate) {
      if (m_generators.getSize() > 0 && m_currentGeneratorIndex >= 0 &&
          m_currentGeneratorIndex < m_generators.getSize() &&
          m_generators[m_currentGeneratorIndex]) {
        childrenInfo.m_childInfos.setSize(1);
        childrenInfo.m_childInfos[0].m_node = m_generators[m_currentGeneratorIndex];
      }
    } else if (m_generators.getSize() > 0 && m_generatorIndexAtActivate >= 0 &&
               m_generatorIndexAtActivate < m_generators.getSize() &&
               m_generators[m_generatorIndexAtActivate]) {
      childrenInfo.m_childInfos.setSize(1);
      childrenInfo.m_childInfos[0].m_node = m_generators[m_generatorIndexAtActivate];
    }
  } else {
    int count = 0;
    for (int i = 0, n = m_generators.getSize(); i < n; ++i) {
      if (m_generators[i]) {
        childrenInfo.m_childInfos.setSize(count + 1);
        childrenInfo.m_childInfos[count++].m_node = m_generators[i];
      }
    }
  }
}
}   // namespace ns_hkbManualSelectorGenerator_getChildren

// @f4 0x141eed820  Havok/behavior/behavior/generator/manualselector/hkbManualSelectorGenerator.cpp:244
namespace ns_hkbManualSelectorGenerator_isValid {
// src: PC_PDB_2019 0x141eed820
class hkbCharacter;
class hkbGenerator { public: virtual ~hkbGenerator(); char pad[0x80]; };
class hkbManualSelectorGenerator : public hkbGenerator {
public:
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorString) const;
    hkbGenerator** m_generators_m_data;
    int m_generators_m_size;
    int m_generators_m_capacityAndFlags;
    short m_selectedGeneratorIndex;
};
bool hkbManualSelectorGenerator::isValid(const hkbCharacter* character, hkStringPtr& errorString) const {
    int n = m_generators_m_size;
    if (n == 0) {
        errorString = "You must have at least one child generator.";
        return false;
    }
    for (int i = 0; i < n; ++i) {
        if (m_generators_m_data[i] == 0) {
            errorString = "At least one of the child generators is null.";
            return false;
        }
    }
    if (m_selectedGeneratorIndex < 0 || m_selectedGeneratorIndex >= n) {
        errorString = "The selected generator is out of range.";
        return false;
    }
    return true;
}
}   // namespace ns_hkbManualSelectorGenerator_isValid

// @f4 0x141eed8c0  Havok/behavior/behavior/generator/manualselector/hkbManualSelectorGenerator.cpp:274
namespace ns_hkbManualSelectorGenerator_cloneNode {
struct hkMemoryRouter
{
    char pad0[0x58];
    hkMemoryAllocator* m_heap; // +0x58
};

extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbManualSelectorGenerator_ctor(uint64_t, uint64_t);

void hkbManualSelectorGenerator_cloneNode(uint64_t self)
{
  int64_t value1 = (int64_t)TlsGetValue(hkMemoryRouter_s_memoryRouter);
  value1 = (uint64_t)(reinterpret_cast<hkMemoryRouter*>(value1)->m_heap)->blockAlloc(0xd0);
  if (value1 == 0) {
    return;
  }
  hkbManualSelectorGenerator_ctor((uint64_t)(value1), self);
}
}   // namespace ns_hkbManualSelectorGenerator_cloneNode

// @f4 0x141eed910  Havok/behavior/behavior/generator/manualselector/hkbManualSelectorGenerator.cpp:279
namespace ns_hkbManualSelectorGenerator_getInternalStateUser {
class hkbBehaviorGraph;
class hkbGeneratorSyncInfo;

extern void hkStringPtr_ctor(void *self) throw();
extern void *hkStringPtr_operator_assign(void *self, const void *string);
extern void *hkbReferencedGeneratorSyncInfo_ctor_hkbGeneratorSyncInfo(void *self, const hkbGeneratorSyncInfo &syncInfo);

struct hkStringPtr {
  void *m_stringAndFlag;
  hkStringPtr() throw() { hkStringPtr_ctor(this); }
  hkStringPtr &operator=(const hkStringPtr &string) {
    hkStringPtr_operator_assign(this, &string);
    return *this;
  }
};

struct hkbNodeInfo {
  char m_pad[0x3c];
  enum Flags {
    FLAG_NONE = 0,
    FLAG_HAS_ACTIVATE_BEEN_CALLED = 1 << 4,
    FLAG_IS_MODIFIER_ENABLED = 1 << 6
  };
  hkFlags<Flags, hkInt8> m_flags;
  bool hasActivateBeenCalled() const { return m_flags.anyIsSet(FLAG_HAS_ACTIVATE_BEEN_CALLED); }
  bool isModifierEnabled() const { return m_flags.anyIsSet(FLAG_IS_MODIFIER_ENABLED); }
};

class hkbReferencedGeneratorSyncInfo : public hkReferencedObject {
public:
  char m_syncInfo[0xb8 - 0x10];
};

class hkbNodeInternalStateInfo : public hkReferencedObject {
public:
  hkbNodeInternalStateInfo() : m_internalState(0) {}
  virtual ~hkbNodeInternalStateInfo();
  hkRefPtr<hkbReferencedGeneratorSyncInfo> m_syncInfo;
  hkStringPtr m_name;
  hkRefPtr<hkReferencedObject> m_internalState;
  hkUint16 m_nodeId;
  hkBool m_hasActivateBeenCalled;
  hkBool m_isModifierEnabled;
};

class hkbNode : public hkReferencedObject {
public:
  char m_pad[0x28];
  hkStringPtr m_name;
  hkUint16 m_id;
  hkbNodeInfo *m_nodeInfo;
  char m_pad2[0x78 - 0x50];
  hkbGeneratorSyncInfo *m_syncInfo;
  virtual void collectBindables();
  virtual void copyVariablesToMembers();
  virtual void copyVariableToEnable();
  virtual void activate();
  virtual void update();
  virtual void handleEvent();
  virtual void deactivate();
  virtual void getMaxNumChildren();
  virtual void getChildren();
  virtual void isValid();
  virtual void precompute();
  virtual void cloneNode();
  virtual hkReferencedObject *createInternalState();
  virtual void getInternalState(hkReferencedObject &internalState) const;
};

class hkbBehaviorGraph {
public:
  hkbNode *getNodeClone(hkbNode *nodeTemplate) const;
};

class hkbStateMachine {
public:
  struct ActiveTransitionInfo {
    ~ActiveTransitionInfo();
    hkbNode *m_transitionEffect;
    hkbNodeInternalStateInfo *m_transitionEffectInternalStateInfo;
    short m_transitionReferences[6];
    int m_fromStateId, m_toStateId;
    hkBool m_isReturnToPreviousState;
  };
};

class hkbGenerator : public hkbNode {};

class hkbManualSelectorGeneratorInternalState : public hkReferencedObject {
public:
  hkInt8 m_currentGeneratorIndex, m_generatorIndexAtActivate;
  hkArray<hkbStateMachine::ActiveTransitionInfo> m_activeTransitions;
};

class hkbManualSelectorGenerator : public hkbGenerator {
public:
  char m_pad4[0xc0 - 0x80];
  hkArray<hkbStateMachine::ActiveTransitionInfo> m_activeTransitions;
  virtual void getInternalStateUser(const hkbBehaviorGraph &rootBehavior, hkReferencedObject &internalState) const;
};

// src: PC_PDB_2019 0x141eed910
void hkbManualSelectorGenerator::getInternalStateUser(const hkbBehaviorGraph &rootBehavior,
                                                      hkReferencedObject &_internalState) const {
  hkbManualSelectorGeneratorInternalState &internalState =
      static_cast<hkbManualSelectorGeneratorInternalState &>(_internalState);
  for (int i = m_activeTransitions.getSize() - 1; i >= 0; i--) {
    hkbNode *te = m_activeTransitions[i].m_transitionEffect;
    hkbNode *clone = rootBehavior.getNodeClone(te);
    if (clone && clone->m_nodeInfo && clone->m_nodeInfo->hasActivateBeenCalled()) {
      hkReferencedObject *state = te->createInternalState();
      if (state) {
        te->getInternalState(*state);
        hkbNodeInternalStateInfo *info = new hkbNodeInternalStateInfo;
        info->m_internalState.setAndDontIncrementRefCount(state);
        hkbNodeInfo *nodeInfo = te->m_nodeInfo;
        hkbReferencedGeneratorSyncInfo *sync;
        void *mem = hkbReferencedGeneratorSyncInfo::operator new(sizeof(hkbReferencedGeneratorSyncInfo));
        if (mem)
          sync = (hkbReferencedGeneratorSyncInfo *)hkbReferencedGeneratorSyncInfo_ctor_hkbGeneratorSyncInfo(mem, *te->m_syncInfo);
        else
          sync = 0;
        info->m_syncInfo.setAndDontIncrementRefCount(sync);
        info->m_hasActivateBeenCalled = nodeInfo->hasActivateBeenCalled();
        info->m_isModifierEnabled = nodeInfo->isModifierEnabled();
        info->m_name = te->m_name;
        info->m_nodeId = te->m_id;
        internalState.m_activeTransitions[i].m_transitionEffectInternalStateInfo = info;
      }
    } else {
      internalState.m_activeTransitions.removeAtAndCopy(i);
    }
  }
}
}   // namespace ns_hkbManualSelectorGenerator_getInternalStateUser

// @f4 0x141eedbb0  Havok/behavior/behavior/generator/manualselector/hkbManualSelectorGenerator.cpp:319
namespace ns_hkbManualSelectorGenerator_setInternalStateUser {
class hkbNodeInternalStateInfo;
class hkbBehaviorGraph {
public:
  hkUint16 getUniqueIdForTransitionEffect();
};
class hkbCharacter {
public:
  char m_pad[0x80];
  hkbBehaviorGraph *m_behaviorGraph;
};
class hkbContext {
public:
  hkbCharacter *m_character;
  hkbBehaviorGraph *m_rootBehavior;
  __forceinline hkbBehaviorGraph *getRootBehavior() const {
    return m_rootBehavior ? m_rootBehavior : m_character->m_behaviorGraph;
  }
};
class hkbNode : public hkReferencedObject {
public:
  char m_pad[0x30];
  hkUint16 m_id;
  char m_pad2[0x88 - 0x10 - 0x30 - 2];
  virtual void collectBindables();
  virtual void copyVariablesToMembers();
  virtual void copyVariableToEnable();
  virtual void activate();
  virtual void update();
  virtual void handleEvent();
  virtual void deactivate();
  virtual void getMaxNumChildren();
  virtual void getChildren();
  virtual void isValid();
  virtual void precompute();
  virtual hkbNode *cloneNode(hkbBehaviorGraph &rootBehavior) const;
  virtual void createInternalState();
  virtual void getInternalState();
  virtual void getInternalStateUser();
  virtual void setInternalState();
  virtual void setInternalStateUser(const hkbContext &context, const hkReferencedObject &internalState,
                                    hkPointerMap<hkInt16, const hkbNodeInternalStateInfo *> &nodeIdToInternalState);
};
class hkbGenerator : public hkbNode {
};
class hkbTransitionEffect : public hkbGenerator {};
class hkbBlendingTransitionEffect : public hkbTransitionEffect {
public:
  char m_blendState[0x10];
  hkbGenerator *m_fromGenerator;
  hkbGenerator *m_toGenerator;
};
class hkbManualSelectorGenerator : public hkbGenerator {
public:
  hkArray<hkbGenerator *> m_generators;
  short m_selectedGeneratorIndex;
  hkbCustomIdSelector* m_indexSelector;
  hkBool m_selectedIndexCanChangeAfterActivate;
  hkbTransitionEffect *m_generatorChangedTransitionEffect;
  short m_currentGeneratorIndex, m_generatorIndexAtActivate;
  struct ActiveTransitionInfo {
    hkbTransitionEffect *m_transitionEffect;
    const hkbNodeInternalStateInfo *m_transitionEffectInternalStateInfo;
    short m_transitionReferences[6];
    int m_fromStateId, m_toStateId;
    hkBool m_isReturnToPreviousState;
  };
  hkArray<ActiveTransitionInfo> m_activeTransitions;
  virtual void setInternalStateUser(const hkbContext &context, const hkReferencedObject &internalState,
                                    hkPointerMap<hkInt16, const hkbNodeInternalStateInfo *> &nodeIdToInternalState);
};
class hkbManualSelectorGeneratorInternalState : public hkReferencedObject {
public:
  hkInt8 m_currentGeneratorIndex, m_generatorIndexAtActivate;
  hkArray<hkbManualSelectorGenerator::ActiveTransitionInfo> m_activeTransitions;
};

// src: PC_PDB_2019 0x141eedbb0
void hkbManualSelectorGenerator::setInternalStateUser(
    const hkbContext &context, const hkReferencedObject &_internalState,
    hkPointerMap<hkInt16, const hkbNodeInternalStateInfo *> &nodeIdToInternalState) {
  const hkbManualSelectorGeneratorInternalState &state =
      static_cast<const hkbManualSelectorGeneratorInternalState &>(_internalState);
  const int numTransitions = m_activeTransitions.getSize();
  for (int i = 0; i < numTransitions; ++i) {
    ActiveTransitionInfo &active = m_activeTransitions[i];
    hkbBlendingTransitionEffect *te = static_cast<hkbBlendingTransitionEffect *>(
        m_generatorChangedTransitionEffect->cloneNode(*context.getRootBehavior()));
    te->m_id = context.getRootBehavior()->getUniqueIdForTransitionEffect();
    active.m_transitionEffect = te;
    const hkbNodeInternalStateInfo *info = state.m_activeTransitions[i].m_transitionEffectInternalStateInfo;
    if (info) {
      nodeIdToInternalState.insert(te->m_id, info);
      active.m_transitionEffectInternalStateInfo = 0;
    }
    te->m_toGenerator = m_generators[active.m_toStateId];
    te->m_fromGenerator = active.m_fromStateId < 0
                              ? m_activeTransitions[-(active.m_fromStateId + 1)].m_transitionEffect
                              : m_generators[active.m_fromStateId];
  }
}
}   // namespace ns_hkbManualSelectorGenerator_setInternalStateUser

// @f4 0x141eedcf0  Havok/behavior/behavior/generator/manualselector/hkbManualSelectorGenerator.cpp:374
void hkbGeneratorOutputUtils_copyGeneratorOutput(void* a, void* b);

void hkbManualSelectorGenerator_generate(void* unused1, void* context, void** activeChildrenOutput, void* output)
{
    void* current = *activeChildrenOutput;
    if (output != current)
        hkbGeneratorOutputUtils_copyGeneratorOutput(current, output);
}

// @f4 0x141eedd10  Havok/behavior/behavior/generator/manualselector/hkbManualSelectorGenerator.cpp:382
// Constant affirmative answer for the interior-cell world location query.
bool hkbManualSelectorGenerator_canRecycleOutput()
{
    return true;
}

// @f4 0x141eedd20  Havok/behavior/behavior/generator/manualselector/hkbManualSelectorGenerator.cpp:387
namespace ns_hkbManualSelectorGenerator_updateSync {
class hkbBehaviorGraph;
class hkbCharacter;
class hkbGeneratorSyncInfo;

class hkbGeneratorSyncInfo {
public:
    hkbGeneratorSyncInfo() throw();

    static void* operator new(hk_size_t nbytes) throw()
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
    }
    static void operator delete(void*, hk_size_t) {}

    uint8_t pad00[0x8e];
    bool m_isSyncing;
    uint8_t pad8f[0x19];
};

void hkString_memCpy(void* dst, const void* src, int size) throw();

class hkbContext {
public:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_rootBehavior;
    hkbBehaviorGraph* m_behavior;
};

class hkbCharacter {
public:
    uint8_t pad00[0x80];
    hkbBehaviorGraph* m_behaviorGraph;
};

class hkbNode : public hkReferencedObject {
public:
    virtual ~hkbNode();
    virtual void collectBindables() {}
    virtual void copyVariablesToMembers() {}
    virtual void copyVariableToEnable() {}
    virtual void activate() {}
    virtual void update() {}
    virtual void handleEvent() {}
    virtual void deactivate() {}
    virtual void getMaxNumChildren() {}
    virtual void getChildren() {}
    virtual void isValid() {}
    virtual void precompute() {}
    virtual void cloneNode() {}
    virtual void createInternalState() {}
    virtual void getInternalState() {}
    virtual void getInternalStateUser() {}
    virtual void setInternalState() {}
    virtual void setInternalStateUser() {}
    virtual void getActiveEvents() {}
    virtual void getActiveVariablesSpecial() {}
    virtual void vf23() {}
    virtual void vf24() {}

    uint8_t pad10[0x68];
    hkbGeneratorSyncInfo* m_syncInfo;
};

class hkbBehaviorGraph : public hkbNode {
public:
    hkbNode* getNodeClone(hkbNode* node) const throw();
};

class hkbGenerator : public hkbNode {
public:
    virtual void updateSync(const hkbContext& context);

    hkbGeneratorSyncInfo& accessSyncInfo()
    {
        if (!m_syncInfo) {
            m_syncInfo = new hkbGeneratorSyncInfo();
        }
        return *m_syncInfo;
    }
};

struct ActiveTransitionInfo {
    hkbNode* m_transitionEffect;
    uint8_t pad08[0x20];
};

class hkbManualSelectorGenerator : public hkbGenerator {
public:
    virtual void updateSync(const hkbContext& context);

    uint8_t pad80[8];
    hkArray<hkbNode*, hkContainerHeapAllocator> m_generators;
    short m_selectedGeneratorIndex;
    uint8_t pad9a[0x1e];
    short m_currentGeneratorIndex;
    uint8_t padba[6];
    hkArray<ActiveTransitionInfo, hkContainerHeapAllocator> m_activeTransitions;
};

// src: PC_PDB_2019 0x141eedd20
void hkbManualSelectorGenerator::updateSync(const hkbContext& context)
{
    if (m_activeTransitions.getSize() > 0) {
        hkbGeneratorSyncInfo* source = m_activeTransitions.back().m_transitionEffect->m_syncInfo;
        hkbGeneratorSyncInfo& dest = accessSyncInfo();
        hkString_memCpy(&dest, source, sizeof(hkbGeneratorSyncInfo));
        dest.m_isSyncing = false;
    } else {
        hkbBehaviorGraph* graph = context.m_rootBehavior;
        if (!graph) {
            graph = context.m_character->m_behaviorGraph;
        }
        hkbGeneratorSyncInfo* source = graph->getNodeClone(m_generators[m_currentGeneratorIndex])->m_syncInfo;
        hkbGeneratorSyncInfo& dest = accessSyncInfo();
        hkString_memCpy(&dest, source, sizeof(hkbGeneratorSyncInfo));
        dest.m_isSyncing = false;
    }
}
}   // namespace ns_hkbManualSelectorGenerator_updateSync

// @f4 0x141eeddf0  Havok/behavior/behavior/generator/manualselector/hkbManualSelectorGenerator.cpp:399
namespace ns_hkbManualSelectorGenerator_setGenerator {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;



class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
};


class hkbGenerator : public hkReferencedObject
{
public:
};

template <class Element>
class hkArrayBase
{
public:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    void setSize(int size);
};

template <>
__forceinline void hkArray<hkbGenerator*, hkContainerHeapAllocator>::setSize(int size)
{
    int capacity = m_capacityAndFlags & 0x3fffffff;
    if (capacity < size)
    {
        int doubled = capacity + capacity;
        int newCapacity = (size < doubled) ? doubled : size;
        hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, newCapacity, sizeof(hkbGenerator*));
    }
    int count = size - m_size;
    hkbGenerator** dest = m_data + m_size;
    for (int i = 0; i < count; ++i)
        dest[i] = nullptr;
    m_size = size;
}

class hkbManualSelectorGenerator
{
public:
    void setGenerator(int index, hkbGenerator* generator);

private:
    unsigned char m_padding[0x88];
    hkArray<hkbGenerator*, hkContainerHeapAllocator> m_generators;
};

// src: PC_PDB_2019 0x141eeddf0
void hkbManualSelectorGenerator::setGenerator(int index, hkbGenerator* generator)
{
    if (m_generators.m_size <= index)
    {
        m_generators.setSize(index + 1);
    }
    else
    {
        hkbGenerator* old = m_generators.m_data[index];
        if (old)
            old->removeReference();
    }
    m_generators.m_data[index] = generator;
    generator->addReference();
}
}   // namespace ns_hkbManualSelectorGenerator_setGenerator

// @f4 0x141eedf00  Havok/behavior/behavior/generator/manualselector/hkbManualSelectorGenerator.cpp:416
namespace ns_hkbManualSelectorGenerator_getSelectedGeneratorIndex {
struct hkbManualSelectorGenerator
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_variableBindingSet;
    uint64_t m_cachedBindables_m_data;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t m_userData;
    uint64_t m_name;
    uint64_t unk40;
    uint64_t m_nodeInfo;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t m_syncInfo;
    uint64_t unk80;
    uint64_t m_generators_m_data;
    uint32_t m_generators_m_size;
    uint32_t m_generators_m_capacityAndFlags;
    uint16_t m_selectedGeneratorIndex;
    uint16_t unk9a;
    uint32_t unk9c;
    void* m_indexSelector;
    void getSelectedGeneratorIndex(void* context);
};

void hkbCustomIdSelector_computeId_short(void* target, void* arg2, void* owner, int flags, uint16_t word, uint32_t index);

void hkbManualSelectorGenerator::getSelectedGeneratorIndex(void* context)
{
    hkbCustomIdSelector_computeId_short(m_indexSelector, context, this, -1, m_selectedGeneratorIndex, m_generators_m_size - 1);
}
}   // namespace ns_hkbManualSelectorGenerator_getSelectedGeneratorIndex

// @f4 0x141eedf40  Havok/behavior/behavior/generator/manualselector/hkbManualSelectorGenerator.cpp:59
// src: PC_PDB_2019 0x141eedf40

extern char hkbGenerator_vftable[];
extern char hkbManualSelectorGenerator_vftable[];


struct hkbNode
{
    void* vtable;
    unsigned char rest[0x3b];
    unsigned char m_type;
    unsigned char tail[0x0c];
};

struct hkbGeneratorPartitionInfo
{
    unsigned char data[0x38];
};

extern void hkbNode_ctor_hkFinishLoadedObjectFlag(hkbNode* node, hkFinishLoadedObjectFlag flag);
extern void hkbGeneratorPartitionInfo_ctor(void* partitionInfo);

struct hkbManualSelectorGenerator
{
    hkbNode base;
    hkbGeneratorPartitionInfo partitionInfo;
    unsigned char tail[0x48];

    hkbManualSelectorGenerator(hkFinishLoadedObjectFlag flag);
};

hkbManualSelectorGenerator::hkbManualSelectorGenerator(hkFinishLoadedObjectFlag flag)
{
    hkbNode_ctor_hkFinishLoadedObjectFlag(&base, flag);
    base.vtable = hkbGenerator_vftable;
    hkbGeneratorPartitionInfo_ctor(&partitionInfo);
    base.vtable = hkbManualSelectorGenerator_vftable;
    if (flag.m_finishing != 0)
        base.m_type = 5;
}

// @f4 0x141eedfb0  Havok/common/base/memory/allocator/hkMemoryAllocator.h:187
namespace ns_hkMemoryAllocator_bufAlloc_hkbGenerator {
struct hkMemoryAllocator {
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void* bufAlloc(uint32_t* size);
};

void* hkMemoryAllocator_bufAlloc_hkbGenerator(hkMemoryAllocator* allocator, uint32_t* reqNumInOut)
{
    uint32_t bytes = *reqNumInOut << 3;
    void* result = allocator->bufAlloc(&bytes);
    *reqNumInOut = (int)bytes / 8;
    return result;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_hkbGenerator

// @f4 0x141eee000  Havok/behavior/behavior/utils/hkbCustomIdSelector.inl:17
namespace ns_hkbCustomIdSelector_computeId_short {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hkbNode;

class hkbCustomIdSelector
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void canSelect();
    virtual int selectCustomId(const hkbContext& context, const hkbNode& node, int id);
};

short hkbCustomIdSelector_computeId_short(hkbCustomIdSelector* customSelector, const hkbContext& context, const hkbNode& source, int propertyId, short currentIdx, int maxIdx)
{
    short result = currentIdx;
    if (customSelector != NULL)
    {
        int computed = customSelector->selectCustomId(context, source, -1);
        if (computed >= 0)
            result = (short)computed;
    }
    if (result < 0)
        return 0;
    short limit = (short)maxIdx;
    if (result > limit)
        result = limit;
    return result;
}
}   // namespace ns_hkbCustomIdSelector_computeId_short

// @f4 0x141eee070  Havok/behavior/behavior/generator/manualselector/hkbManualSelectorGenerator.h:23
namespace ns_hkbManualSelectorGenerator_operator_new {
// src: PC_PDB_2019 0x141eee070

// Thread-local block returned by TlsGetValue for the engine's allocator slot index.
extern unsigned long hkMemoryRouter_s_memoryRouter;

extern "C" __declspec(dllimport) void *TlsGetValue(unsigned long dwTlsIndex);


class hkThreadMemory
{
public:
    void *m_unmodelled[11];                 // 0x00 - 0x57
    hkMemoryAllocator *m_memoryAllocator;   // 0x58
};

class hkbManualSelectorGenerator
{
public:
    static void *operator new(unsigned __int64 nbytes);
};

void *hkbManualSelectorGenerator::operator new(unsigned __int64 nbytes)
{
    hkThreadMemory *memory = (hkThreadMemory *)TlsGetValue(hkMemoryRouter_s_memoryRouter);

    return memory->m_memoryAllocator->blockAlloc((int)nbytes);
}
}   // namespace ns_hkbManualSelectorGenerator_operator_new

// @f4 0x141eee0a0  Havok/behavior/behavior/generator/manualselector/hkbManualSelectorGenerator.h:23
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbManualSelectorGenerator_operator_delete(GameObject* object, uint64_t nbytes)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->blockFree(object, (unsigned int)nbytes);
}

// @f4 0x141eee0f0  Havok/common/base/container/array/hkarray.inl:583
class hkbGenerator;
template hkArray<hkbGenerator*,hkContainerHeapAllocator>& hkArray<hkbGenerator*, hkContainerHeapAllocator>::operator=(const hkArray<hkbGenerator*,hkContainerHeapAllocator>&);

// @f4 0x141eee1a0
namespace ns_hkbManualSelectorGenerator_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbManualSelectorGenerator_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void blockFree(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkbManualSelectorGenerator_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xd0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->blockFree(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbManualSelectorGenerator_scalar_deleting_dtor

// @f4 0x141eee200  Havok/common/base/container/array/hkarray.inl:319
class hkbGenerator;
template void hkArrayBase<hkbGenerator*>::_setSize(hkMemoryAllocator&, int, hkbGenerator* const&);

// @f4 0x141eee2c0  Havok/common/base/container/array/hkarray.inl:119
class hkbGenerator;
template hkArrayBase<hkbGenerator*>& hkArrayBase<hkbGenerator*>::copyFromArray(hkMemoryAllocator&, const hkArrayBase<hkbGenerator*>&, hkTrait::TraitBool<1>);

// @f4 0x141eee380  Havok/common/base/container/array/hkarray.h:349
class hkbGenerator;
template void hkArray<hkbGenerator*, hkContainerHeapAllocator>::setSize(int, hkbGenerator* const&);
