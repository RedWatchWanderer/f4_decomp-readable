// Functions of Havok/behavior/behavior/generator/manualselector/hkbManualSelectorGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <cstdint>
#include <windows.h>

// @f4 0x141eed0e0
namespace ns_hkbManualSelectorGenerator_activate {
class hkbContext
{
public:
    char m_state[0x60];
};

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

// @f4 0x141eed440
namespace ns_hkbManualSelectorGenerator_getMaxNumChildren {
// src: PC_PDB_2019 0x141eed440
// hkbManualSelectorGenerator::getMaxNumChildren

class hkbContainerHeapAllocator
{
};

template <class T>
class hkArrayBase
{
protected:
    T* m_data;                  // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0C
};

template <class T, class A>
class hkArray : public hkArrayBase<T>
{
public:
    int getSize() const
    {
        return m_size;
    }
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

// @f4 0x141eed460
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
class hkbManualSelectorGenerator : public hkbGenerator {
public:
  hkArray<hkbGenerator *> m_generators;
  short m_selectedGeneratorIndex;
  void *m_indexSelector;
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

// @f4 0x141eed820
namespace ns_hkbManualSelectorGenerator_isValid {
// src: PC_PDB_2019 0x141eed820
class hkbCharacter;
class hkStringPtr {
public:
    hkStringPtr& operator=(const char* s);
    const char* m_stringAndFlag;
};
class hkbGenerator { public: virtual ~hkbGenerator(); char pad[0x80]; };
class hkbManualSelectorGenerator : public hkbGenerator {
public:
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorString) const;
    hkbGenerator** m_generators_data;
    int m_generators_size;
    int m_generators_cap;
    short m_selectedGeneratorIndex;
};
bool hkbManualSelectorGenerator::isValid(const hkbCharacter* character, hkStringPtr& errorString) const {
    int n = m_generators_size;
    if (n == 0) {
        errorString = "You must have at least one child generator.";
        return false;
    }
    for (int i = 0; i < n; ++i) {
        if (m_generators_data[i] == 0) {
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

// @f4 0x141eed8c0
namespace ns_hkbManualSelectorGenerator_cloneNode {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbManualSelectorGenerator_ctor(uint64_t, uint64_t);

void hkbManualSelectorGenerator_cloneNode(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0xd0));
  if (value1 == 0) {
    return;
  }
  hkbManualSelectorGenerator_ctor((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace ns_hkbManualSelectorGenerator_cloneNode

// @f4 0x141eed910
namespace ns_hkbManualSelectorGenerator_getInternalStateUser {
class hkbBehaviorGraph;
class hkbGeneratorSyncInfo;

extern void hkStringPtr_ctor(void *self) throw();
extern void *hkStringPtr_operator_assign(void *self, const void *string);
extern void *hkbReferencedGeneratorSyncInfo_ctor_hkbGeneratorSyncInfo(void *self, const hkbGeneratorSyncInfo &syncInfo);

struct StrPtr {
  void *m_stringAndFlag;
  StrPtr() throw() { hkStringPtr_ctor(this); }
  StrPtr &operator=(const StrPtr &string) {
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
  StrPtr m_name;
  hkRefPtr<hkReferencedObject> m_internalState;
  hkUint16 m_nodeId;
  hkBool m_hasActivateBeenCalled;
  hkBool m_isModifierEnabled;
};

class hkbNode : public hkReferencedObject {
public:
  char m_pad[0x28];
  StrPtr m_name;
  hkUint16 m_id;
  hkbNodeInfo *m_nodeInfo;
  char m_pad2[0x78 - 0x50];
  hkbGeneratorSyncInfo *m_syncInfo;
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual void v10();
  virtual void v11();
  virtual void v12();
  virtual void v13();
  virtual void v14();
  virtual void v15();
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

// @f4 0x141eedbb0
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
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual void v10();
  virtual void v11();
  virtual void v12();
  virtual void v14();
  virtual hkbNode *cloneNode(hkbBehaviorGraph &rootBehavior) const;
  virtual void v16();
  virtual void v17();
  virtual void v18();
  virtual void v19();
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
  void *m_indexSelector;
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
    const hkbContext &context, const hkReferencedObject &internalStateIn,
    hkPointerMap<hkInt16, const hkbNodeInternalStateInfo *> &nodeIdToInternalState) {
  const hkbManualSelectorGeneratorInternalState &state =
      static_cast<const hkbManualSelectorGeneratorInternalState &>(internalStateIn);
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

// @f4 0x141eedcf0
namespace ns_hkbManualSelectorGenerator_generate {
void hkbGeneratorOutputUtils_copyGeneratorOutput(void* a, void* b);

void hkbManualSelectorGenerator_generate(void* unused1, void* unused2, void** slot, void* value)
{
    void* current = *slot;
    if (value != current)
        hkbGeneratorOutputUtils_copyGeneratorOutput(current, value);
}
}   // namespace ns_hkbManualSelectorGenerator_generate

// @f4 0x141eedd10
namespace ns_hkbManualSelectorGenerator_canRecycleOutput {
// Constant affirmative answer for the interior-cell world location query.
bool hkbManualSelectorGenerator_canRecycleOutput()
{
    return true;
}
}   // namespace ns_hkbManualSelectorGenerator_canRecycleOutput

// @f4 0x141eedd20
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
    virtual void vf04() {}
    virtual void vf05() {}
    virtual void vf06() {}
    virtual void vf07() {}
    virtual void vf08() {}
    virtual void vf09() {}
    virtual void vf10() {}
    virtual void vf11() {}
    virtual void vf12() {}
    virtual void vf13() {}
    virtual void vf14() {}
    virtual void vf15() {}
    virtual void vf16() {}
    virtual void vf17() {}
    virtual void vf18() {}
    virtual void vf19() {}
    virtual void vf20() {}
    virtual void vf21() {}
    virtual void vf22() {}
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

// @f4 0x141eeddf0
namespace ns_hkbManualSelectorGenerator_setGenerator {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
};

enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult
{
    hkResult(hkResultEnum value) : m_enum(value) {}
    hkResultEnum m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
};

class hkReferencedObject
{
public:
    virtual void hkVirtual0() {}
    virtual void hkVirtual1() {}
    virtual void hkVirtual2() {}
    virtual void destroyIt() {}
    virtual ~hkReferencedObject();

    void addReference() const
    {
        if (m_memSizeAndFlags != 0)
        {
            long oldValue;
            long newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                const unsigned long value = static_cast<unsigned long>(oldValue);
                newValue = static_cast<long>((value & 0xffff0000UL) | ((value + 1) & 0xffffUL));
            } while (_InterlockedCompareExchange(
                         &m_memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference() const
    {
        if (m_memSizeAndFlags != 0)
        {
            long oldValue;
            long newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                const unsigned long value = static_cast<unsigned long>(oldValue);
                newValue = static_cast<long>((value & 0xffff0000UL) | ((value - 1) & 0xffffUL));
            } while (_InterlockedCompareExchange(
                         &m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((newValue & 0xffff) == 0)
                const_cast<hkReferencedObject*>(this)->destroyIt();
        }
    }

private:
    union
    {
        struct
        {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        mutable volatile long m_memSizeAndRefCount;
    };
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

// @f4 0x141eedf00
namespace ns_hkbManualSelectorGenerator_getSelectedGeneratorIndex {
struct Data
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
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint32_t count;
    uint32_t unk94;
    uint16_t word;
    uint16_t unk9a;
    uint32_t unk9c;
    void* target;
};

void hkbCustomIdSelector_computeId_short(void* target, void* arg2, void* owner, int flags, uint16_t word, uint32_t index);

void hkbManualSelectorGenerator_getSelectedGeneratorIndex(Data* owner, void* arg2)
{
    hkbCustomIdSelector_computeId_short(owner->target, arg2, owner, -1, owner->word, owner->count - 1);
}
}   // namespace ns_hkbManualSelectorGenerator_getSelectedGeneratorIndex

// @f4 0x141eedf40
namespace ns_hkbManualSelectorGenerator_ctor_hkFinishLoadedObjectFlag {
// src: PC_PDB_2019 0x141eedf40

extern char hkbGenerator_vftable[];
extern char hkbManualSelectorGenerator_vftable[];

struct hkFinishLoadedObjectFlag
{
    int m_finishing;
};

struct hkbNode
{
    void* vtable;
    unsigned char rest[0x3b];
    unsigned char flags;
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
        base.flags = 5;
}
}   // namespace ns_hkbManualSelectorGenerator_ctor_hkFinishLoadedObjectFlag

// @f4 0x141eedfb0
namespace ns_hkMemoryAllocator_bufAlloc_hkbGenerator {
struct Allocator {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* allocate(uint32_t* size);
};

void* hkMemoryAllocator_bufAlloc_hkbGenerator(Allocator* allocator, uint32_t* size)
{
    uint32_t bytes = *size << 3;
    void* result = allocator->allocate(&bytes);
    *size = (int)bytes / 8;
    return result;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_hkbGenerator

// @f4 0x141eee000
namespace ns_hkbCustomIdSelector_computeId_short {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hkbContext;
struct hkbNode;

class hkbCustomIdSelector
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual int unknown028(const hkbContext& context, const hkbNode& node, int id);
};

short hkbCustomIdSelector_computeId_short(hkbCustomIdSelector* object, const hkbContext& context, const hkbNode& node, int index, short currentId, int fallback)
{
    short result = currentId;
    if (object != NULL)
    {
        int computed = object->unknown028(context, node, -1);
        if (computed >= 0)
            result = (short)computed;
    }
    if (result < 0)
        return 0;
    short limit = (short)fallback;
    if (result > limit)
        result = limit;
    return result;
}
}   // namespace ns_hkbCustomIdSelector_computeId_short

// @f4 0x141eee070
namespace ns_hkbManualSelectorGenerator_operator_new {
// src: PC_PDB_2019 0x141eee070

// Thread-local block returned by TlsGetValue for the engine's allocator slot index.
extern unsigned long hkMemoryRouter_s_memoryRouter;

extern "C" __declspec(dllimport) void *TlsGetValue(unsigned long dwTlsIndex);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void *blockAlloc(int numBytes);
};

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

// @f4 0x141eee0a0
namespace ns_hkbManualSelectorGenerator_operator_delete {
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

void hkbManualSelectorGenerator_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbManualSelectorGenerator_operator_delete

// @f4 0x141eee0f0
namespace ns_hkArray_hkbGenerator_hkContainerHeapAllocator_operator_assign {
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

// src: PC_PDB_2019 0x141eee0f0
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
}   // namespace ns_hkArray_hkbGenerator_hkContainerHeapAllocator_operator_assign

// @f4 0x141eee1a0
namespace ns_hkbManualSelectorGenerator_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbManualSelectorGenerator_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkbManualSelectorGenerator_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xd0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbManualSelectorGenerator_scalar_deleting_dtor

// @f4 0x141eee200
namespace ns_hkArrayBase_hkbGenerator_setSize {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }

    // Allocates room for at least numInOut elements and returns how many fit.
    template <class T>
    T* _bufAlloc(int& numInOut)
    {
        int numBytes = numInOut * int(sizeof(T));
        T* p = static_cast<T*>(bufAlloc(numBytes));
        numInOut = numBytes / int(sizeof(T));
        return p;
    }
};

namespace hkTrait
{
template <bool B>
struct TraitBool
{
    enum
    {
        result = B
    };
};
}

struct hkResult
{
    enum hkResultEnum
    {
        HK_SUCCESS,
        HK_FAILURE
    };

    hkResult(hkResultEnum e) : m_enum(e) {}

    hkResultEnum m_enum;
};

struct hkArrayUtil
{
    // Destroys n elements, last first.
    template <class T>
    static __forceinline void destruct(T* ptr, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            ptr[i].~T();
    }

    // Copy-constructs n plain-data elements from one value.
    template <class T>
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    // Copies n plain-data elements.
    template <class T>
    static __forceinline void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }

    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>);

public:

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template <class T>
__forceinline void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(T)));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template <class T>
__forceinline void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n, const T& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(T)));
    }
    hkArrayUtil::destruct<T>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, n - m_size, fill);
    m_size = n;
}

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& t);
    void clearAndDeallocate();
    T* expandBy(int n);
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::pushBack(const T& t)
{
    this->_pushBack(Allocator::get(), t);
}

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    this->_clearAndDeallocate(Allocator::get());
}

template <class T, class Allocator>
__forceinline T* hkArray<T, Allocator>::expandBy(int n)
{
    const int oldSize = this->m_size;
    const int newSize = oldSize + n;
    const int cap = this->getCapacity();
    if (cap < newSize)
    {
        int cap2 = 2 * cap;
        hkArrayUtil::_reserve(Allocator::get(), this, (newSize < cap2) ? cap2 : newSize, int(sizeof(T)));
    }
    this->m_size += n;
    return this->m_data + oldSize;
}

class hkbGenerator;

// src: PC_PDB_2019 0x141eee200
template <>
void hkArrayBase<hkbGenerator*>::_setSize(hkMemoryAllocator& alloc, int n, hkbGenerator* const& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(hkbGenerator*)));
    }
    hkArrayUtil::destruct<hkbGenerator*>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<hkbGenerator*>(m_data + m_size, n - m_size, fill);
    m_size = n;
}
}   // namespace ns_hkArrayBase_hkbGenerator_setSize

// @f4 0x141eee2c0
namespace ns_hkArrayBase_hkbGenerator_copyFromArray {
// src: PC_PDB_2019 0x141eee2c0

struct hkMemoryAllocator {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void* bufAlloc(int32_t& reqNumBytesInOut);
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase {
    void** m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

hkArrayBase* target(hkArrayBase* self, hkMemoryAllocator& alloc, const hkArrayBase& other) {
    uint32_t capFlags = self->m_capacityAndFlags;
    int32_t cap = static_cast<int32_t>(capFlags & 0x3FFFFFFFu);
    if (cap < other.m_size) {
        if (static_cast<int32_t>(capFlags) >= 0) {
            alloc.blockFree(self->m_data, cap * 8);
        }
        int32_t req = other.m_size * 8;
        self->m_data = static_cast<void**>(alloc.bufAlloc(req));
        self->m_capacityAndFlags = static_cast<uint32_t>(req / 8);
    }
    int32_t n = other.m_size;
    self->m_size = n;
    void** dst = self->m_data;
    void* const* src = other.m_data;
    for (int32_t i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return self;
}
}   // namespace ns_hkArrayBase_hkbGenerator_copyFromArray

// @f4 0x141eee380
namespace ns_hkArray_hkbGenerator_hkContainerHeapAllocator_setSize {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
};

enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult
{
    hkResult(hkResultEnum value) : m_enum(value) {}
    hkResultEnum m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
};

class hkbGenerator;

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    void setSize(int size, const Element& fill);
};

// src: PC_PDB_2019 0x141eee380
template <>
void hkArray<hkbGenerator*, hkContainerHeapAllocator>::setSize(int size, hkbGenerator* const& fill)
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
    {
        dest[i] = fill;
    }
    m_size = size;
}
}   // namespace ns_hkArray_hkbGenerator_hkContainerHeapAllocator_setSize
