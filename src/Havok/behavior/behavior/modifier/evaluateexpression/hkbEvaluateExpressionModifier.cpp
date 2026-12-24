// Functions of Havok/behavior/behavior/modifier/evaluateexpression/hkbEvaluateExpressionModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>
#include <xmmintrin.h>
#include <cstdint>

// @f4 0x141ed09a0
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkbEvaluateExpressionModifier_ctor {
#define HK_FORCE_INLINE __forceinline

// src: PC_PDB_2019 0x141ed09a0
// hkbEvaluateExpressionModifier::hkbEvaluateExpressionModifier()
// (Havok/Behavior/Behavior/Modifier/EvaluateExpression/hkbEvaluateExpressionModifier.cpp):
// builds the modifier node, then gives it a fresh, empty expression array.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;  // hkMemoryRouter::s_memoryRouter (TLS slot of the thread's router)

// src: Havok (hkMemoryAllocator)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) throw();
};

// src: Havok (hkMemoryRouter, one per thread, found through a TLS slot)
class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryAllocator& heap() { return *m_heap; }

    void* m_stack[11];          // 00 hkMemoryRouter::Stack, not used here
    hkMemoryAllocator* m_heap;  // 58
};

// src: Havok (hkReferencedObject: 16-bit reference count in the low half of the word at +8, memory size
// and flags in the high half; a size of 0 marks an object that is never freed)
class __declspec(novtable) hkReferencedObject
{
public:
    static void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }

    hkReferencedObject() : m_countAndSize(0xffff0001) {}
    virtual ~hkReferencedObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void deleteThisReferencedObject() const;   // slot 3

    HK_FORCE_INLINE void removeReference() const
    {
        if (m_memSizeAndFlags != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_countAndSize;
                newValue = ((oldValue - 1) ^ oldValue) & 0xffff ^ oldValue;
            } while (_InterlockedCompareExchange(&m_countAndSize, newValue, oldValue) != oldValue);
            if ((short)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        mutable long m_countAndSize;   // 08
        struct
        {
            short m_referenceCount;             // 08
            unsigned short m_memSizeAndFlags;   // 0a
        };
    };
};

// src: Havok (hkArray: data, size, capacity and flags)
template <class T>
class hkArray
{
public:
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    T* m_data;                  // 00
    int m_size;                 // 08
    int m_capacityAndFlags;     // 0C
};

// src: Havok (hkRefPtr<T>)
template <class T>
class hkRefPtr
{
public:
    hkRefPtr() : m_pntr(0) {}

    HK_FORCE_INLINE void setAndDontIncrementRefCount(T* e)
    {
        if (m_pntr && m_pntr != e)
            m_pntr->removeReference();
        m_pntr = e;
    }

    T* m_pntr;
};

// src: PC_PDB_2019 (hkbExpressionDataArray)
class hkbExpressionDataArray : public hkReferencedObject
{
public:
    struct hkbExpressionData;

    hkbExpressionDataArray() {}
    virtual ~hkbExpressionDataArray();

    hkArray<hkbExpressionData> m_expressionsData;   // 10
};

class hkbCompiledExpressionSet;

// src: Havok (hkbNodeType)
enum hkbNodeType
{
    HKB_NODE_TYPE_EVALUATE_EXPRESSION_MODIFIER = 0x49,
};

// src: PC_PDB_2019 (hkbNode, reduced)
class __declspec(novtable) hkbNode
{
public:
    hkbNode(hkbNodeType nodeType);
    virtual ~hkbNode();

    char unk08[0x30 - 0x08];
    unsigned __int64 m_userData;   // 30
    char unk38[0x50 - 0x38];
};

// src: PC_PDB_2019 (hkbModifier)
class __declspec(novtable) hkbModifier : public hkbNode
{
public:
    hkbModifier(hkbNodeType nodeType) : hkbNode(nodeType) { m_enable = true; }

    bool m_enable;   // 50
};

// src: PC_PDB_2019 (hkbEvaluateExpressionModifier)
class hkbEvaluateExpressionModifier : public hkbModifier
{
public:
    struct InternalExpressionData;

    hkbEvaluateExpressionModifier() throw();
    virtual ~hkbEvaluateExpressionModifier();

    hkRefPtr<hkbExpressionDataArray> m_expressions;                  // 58
    hkRefPtr<hkbCompiledExpressionSet> m_compiledExpressionSet;      // 60
    hkArray<InternalExpressionData> m_internalExpressionsData;       // 68
};

hkbEvaluateExpressionModifier::hkbEvaluateExpressionModifier() throw()
    : hkbModifier(HKB_NODE_TYPE_EVALUATE_EXPRESSION_MODIFIER)
{
    m_userData |= 2;
    m_expressions.setAndDontIncrementRefCount(new hkbExpressionDataArray());
}
}   // namespace ns_hkbEvaluateExpressionModifier_ctor
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141ed0bb0
#pragma push_macro("TIMER_INTERN")
#pragma push_macro("TIMER_LIST")
namespace ns_hkbEvaluateExpressionModifier_update {
extern unsigned long hkMonitorStream_m_instance;
extern const char str_Et[];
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

class hkbNode;
class hkbEventPayload : public hkReferencedObject {};
class hkbSymbolIdMap : public hkReferencedObject {
public:
  virtual int getExternalId(int) const;
};
struct hkbEvent {
  int m_id;
  hkbEventPayload *m_payload;
  hkbNode *m_sender;
};
class hkbEventQueue {};
class hkbBehaviorGraph {
public:
  char m_graphData[240];
  hkbSymbolIdMap *m_eventIdMap;
  hkbNode *getNodeTemplate(const hkbNode *) const throw();
};
class hkbCharacter {
public:
  char m_characterData[128];
  hkbBehaviorGraph *m_behaviorGraph;
  char m_runtimeData[48];
  hkbEventQueue *m_eventQueue;
};
class hkbContext {
public:
  hkbCharacter *m_character;
  hkbBehaviorGraph *m_rootBehavior, *m_behavior;
  void *m_nodeToIndexMap;
  hkbEventQueue *m_eventQueue;
  __forceinline hkbBehaviorGraph *root() const {
    return m_rootBehavior ? m_rootBehavior : m_character->m_behaviorGraph;
  }
  __forceinline hkbEventQueue *events() const {
    return m_eventQueue ? m_eventQueue : m_character->m_eventQueue;
  }
};

extern void hkQueue_hkbEvent_enqueue(void *self, const hkbEvent &element) throw();

class hkbCompiledExpressionSet : public hkReferencedObject {
public:
  bool evaluateExpression(const hkbContext &context, int expressionIndex, float &result) const throw();
};

struct hkbExpressionData {
  enum ExpressionEventMode { EVENT_MODE_SEND_ONCE, EVENT_MODE_SEND_ON_TRUE, EVENT_MODE_SEND_ON_FALSE_TO_TRUE, EVENT_MODE_SEND_EVERY_FRAME_ONCE_TRUE };
  hkStringPtr m_expression;
  hkInt32 m_assignmentVariableIndex;
  hkInt32 m_assignmentEventIndex;
  hkEnum<ExpressionEventMode, hkInt8> m_eventMode;
  hkBool m_raisedEvent;
  hkBool m_wasTrueInPreviousFrame;
};
class hkbExpressionDataArray : public hkReferencedObject {
public:
  hkArray<hkbExpressionData> m_expressionsData;
};

extern void hkbEvaluateExpressionModifier_setVariableValue(int variableIndex, const hkbContext &context, float variableValue) throw();

class hkbEvaluateExpressionModifier : public hkReferencedObject {
public:
  virtual void update(const hkbContext &context, float timestep) throw();
  char m_pad[0x48];
  hkRefPtr<hkbExpressionDataArray> m_expressions;
  hkRefPtr<hkbCompiledExpressionSet> m_compiledExpressionSet;
};

// src: PC_PDB_2019 0x141ed0bb0
void hkbEvaluateExpressionModifier::update(const hkbContext &context, float timestep) throw() {
  if (m_expressions && !m_expressions->m_expressionsData.isEmpty()) {
    TIMER_INTERN("TthkbEvaluateExpressionModifier::update")
    hkbEventQueue *queue = context.events();
    for (int i = 0; i < m_expressions->m_expressionsData.getSize(); i++) {
      float result = 0.0f;
      TIMER_INTERN("TtevaluateExpression")
      bool ok = m_compiledExpressionSet->evaluateExpression(context, i, result);
      TIMER_INTERN(str_Et)
      if (ok) {
        TIMER_INTERN("TtsetVariableValue")
        if (m_expressions->m_expressionsData[i].m_assignmentVariableIndex != -1)
          hkbEvaluateExpressionModifier_setVariableValue(m_expressions->m_expressionsData[i].m_assignmentVariableIndex, context, result);
        TIMER_INTERN(str_Et)
        TIMER_INTERN("Ttsend event")
        hkbExpressionData &data = m_expressions->m_expressionsData[i];
        int eventId = m_expressions->m_expressionsData[i].m_assignmentEventIndex;
        const hkEnum<hkbExpressionData::ExpressionEventMode, hkInt8> mode = data.m_eventMode;
        if (eventId != -1) {
          bool send = false;
          if (mode == hkbExpressionData::EVENT_MODE_SEND_ONCE)
            send = !data.m_raisedEvent && result > 0.0f;
          else if (mode == hkbExpressionData::EVENT_MODE_SEND_ON_TRUE) {
            if (result > 0.0f)
              send = true;
            else
              send = false;
          } else if (mode == hkbExpressionData::EVENT_MODE_SEND_ON_FALSE_TO_TRUE)
            send = !data.m_wasTrueInPreviousFrame && result > 0.0f;
          else if (mode == hkbExpressionData::EVENT_MODE_SEND_EVERY_FRAME_ONCE_TRUE)
            send = data.m_raisedEvent || result > 0.0f;
          if (send) {
            hkbSymbolIdMap *map = context.m_behavior->m_eventIdMap;
            hkbBehaviorGraph *root = context.root();
            hkbEvent event;
            event.m_id = eventId;
            event.m_payload = 0;
            event.m_sender = root->getNodeTemplate(reinterpret_cast<hkbNode *>(this));
            if (map)
              event.m_id = map->getExternalId(eventId);
            hkQueue_hkbEvent_enqueue(queue, event);
            data.m_raisedEvent = 1;
          }
        }
        data.m_wasTrueInPreviousFrame = result > 0.0f;
        TIMER_INTERN(str_Et)
      }
    }
    TIMER_INTERN(str_Et)
  }
}
}   // namespace ns_hkbEvaluateExpressionModifier_update
#pragma pop_macro("TIMER_INTERN")
#pragma pop_macro("TIMER_LIST")

// @f4 0x141ed0f90
namespace ns_hkbEvaluateExpressionModifier_activate {
// The context the behaviour graph activates a modifier in.
class hkbContext;

// One expression of an evaluate-expression modifier.
struct hkbExpressionData
{
    uint64_t unk00;                  // 0x00
    uint64_t unk08;                  // 0x08
    uint8_t unk10;                   // 0x10
    uint8_t m_assignmentType;        // 0x11
    uint8_t m_falloffType;           // 0x12
    uint8_t unk13;                   // 0x13
    uint32_t unk14;                  // 0x14
};

// The expression array of the modifier: its block, its element count.
struct hkbExpressionDataArray
{
    uint64_t unk00;                  // 0x00
    uint64_t unk08;                  // 0x08
    hkbExpressionData* m_pData;      // 0x10
    uint32_t m_uiSize;               // 0x18
    uint32_t m_uiCapacity;           // 0x1c
};

// src: PC_PDB_2019 0x141ed0f90 (Havok/Behavior/Behavior/Modifier/EvaluateExpression/hkbEvaluateExpressionModifier.cpp)
class hkbEvaluateExpressionModifier
{
public:
    virtual void activate(hkbContext const& context);

    uint64_t unk08;                  // 0x08
    uint64_t unk10;                  // 0x10
    uint64_t unk18;                  // 0x18
    uint64_t unk20;                  // 0x20
    uint64_t unk28;                  // 0x28
    uint64_t unk30;                  // 0x30
    uint64_t unk38;                  // 0x38
    uint64_t unk40;                  // 0x40
    uint64_t unk48;                  // 0x48
    uint64_t unk50;                  // 0x50
    hkbExpressionDataArray* m_pExpressions;   // 0x58
};

// Every expression starts out with no assignment type and no falloff type.
void hkbEvaluateExpressionModifier::activate(hkbContext const& context)
{
    if (!m_pExpressions)
        return;
    const int iCount = m_pExpressions->m_uiSize;
    for (int i = 0; i < iCount; ++i) {
        hkbExpressionData& expr = m_pExpressions->m_pData[i];
        expr.m_assignmentType = 0;
        expr.m_falloffType = 0;
    }
}
}   // namespace ns_hkbEvaluateExpressionModifier_activate

// @f4 0x141ed0fd0
namespace ns_hkbEvaluateExpressionModifier_precompute {
extern hkContainerTempAllocator::Allocator hkContainerTempAllocator_s_alloc;
inline hkMemoryAllocator &getTempAllocator() throw() { return hkContainerTempAllocator_s_alloc; }

class StrBuf;
extern void hkStringBuf_ctor_hkStringPtr(StrBuf *self, const hkStringPtr &s) throw();
class StrBuf {
public:
  StrBuf() throw() {
    m_data = m_inplace;
    m_capacityAndFlags = 0x80000080;
    m_size = 1;
    m_inplace[0] = 0;
  }
  explicit StrBuf(const hkStringPtr &s) throw() { hkStringBuf_ctor_hkStringPtr(this, s); }
  ~StrBuf() throw() {
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
      getTempAllocator().bufFree(m_data, m_capacityAndFlags & 0x3fffffff);
    }
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
  }
  const char *cString() const throw() { return m_data; }
  char *m_data;
  int m_size;
  int m_capacityAndFlags;
  char m_inplace[128];
};

struct hkStringMapOperations {};
template <class Ops, class A> class hkCachedHashMap {
public:
  hkCachedHashMap(Ops ops) throw();
  ~hkCachedHashMap() throw();
  void insert(hkUlong key, hkUlong val) throw();
  hkUlong m_pad[3];
};
template <class V, class A> class hkStringMap {
public:
  hkStringMap() throw() : m_map(hkStringMapOperations()) {}
  void insert(const char *key, V val) throw() { m_map.insert((hkUlong)key, (hkUlong)val); }
  hkCachedHashMap<hkStringMapOperations, A> m_map;
};

class hkbContext;
extern bool hkbEvaluateExpressionModifier_parseLHS(StrBuf &expression, StrBuf &errorStr, int &assignmentEventIndex,
                          int &assignmentVariableIndex, const hkbContext *context,
                          const hkStringMap<int, hkContainerHeapAllocator> *varNameToIdMap) throw();
extern bool hkbCompiledExpressionSet_addExpression(void *self, const char *expression, void *varNameToIdMap, void *characterPropertyNameToIdMap,
                          StrBuf &errorStr) throw();

class hkbCompiledExpressionSet : public hkReferencedObject {
public:
  __forceinline void *operator new(hk_size_t nbytes) throw() {
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
  }
  hkbCompiledExpressionSet() throw();
  bool addExpression(const char *expression, hkStringMap<int, hkContainerHeapAllocator> *varNameToIdMap,
                     hkStringMap<int, hkContainerHeapAllocator> *characterPropertyNameToIdMap, StrBuf &errorStr) throw() {
    return hkbCompiledExpressionSet_addExpression(this, expression, varNameToIdMap, characterPropertyNameToIdMap, errorStr);
  }
  char m_pad[0x38 - 0x10];
};

struct hkbBehaviorGraphStringData {
  char m_pad[0x30];
  hkArray<hkStringPtr> m_variableNames;
  hkArray<hkStringPtr> m_characterPropertyNames;
};
struct hkbBehaviorGraphData {
  char m_pad[0x68];
  hkbBehaviorGraphStringData *m_stringData;
};
class hkbBehaviorGraph {
public:
  char m_pad[0xc8];
  hkbBehaviorGraphData *m_data;
};
class hkbContext {
public:
  char m_pad[0x10];
  hkbBehaviorGraph *m_behavior;
};

struct hkbExpressionData {
  hkStringPtr m_expression;
  hkInt32 m_assignmentVariableIndex;
  hkInt32 m_assignmentEventIndex;
  hkInt8 m_eventMode;
  hkBool m_raisedEvent;
  hkBool m_wasTrueInPreviousFrame;
};

class hkbExpressionDataArray : public hkReferencedObject {
public:
  hkArray<hkbExpressionData> m_expressionsData;
};

class hkbEvaluateExpressionModifier : public hkReferencedObject {
public:
  virtual void precompute(const hkbContext &context) throw();
  char m_pad[0x48];
  hkRefPtr<hkbExpressionDataArray> m_expressions;
  hkRefPtr<hkbCompiledExpressionSet> m_compiledExpressionSet;
};

// src: PC_PDB_2019 0x141ed0fd0
void hkbEvaluateExpressionModifier::precompute(const hkbContext &context) throw() {
  if (m_compiledExpressionSet == 0) {
    m_compiledExpressionSet.setAndDontIncrementRefCount(new hkbCompiledExpressionSet());
    if (m_expressions && !m_expressions->m_expressionsData.isEmpty()) {
      hkStringMap<int, hkContainerHeapAllocator> variableNameToIdMap;
      hkStringMap<int, hkContainerHeapAllocator> characterPropertyNameToIdMap;
      const hkbBehaviorGraphData *data = context.m_behavior->m_data;
      if (data) {
        const hkbBehaviorGraphStringData *stringData = data->m_stringData;
        const int numVariables = stringData->m_variableNames.getSize();
        for (int i = 0; i < numVariables; i++)
          variableNameToIdMap.insert(stringData->m_variableNames[i].cString(), i);
        const int numProperties = stringData->m_characterPropertyNames.getSize();
        for (int i = 0; i < numProperties; i++)
          characterPropertyNameToIdMap.insert(stringData->m_characterPropertyNames[i].cString(), i);
      }
      StrBuf errorStr;
      for (int i = 0; i < m_expressions->m_expressionsData.getSize(); i++) {
        StrBuf expression(m_expressions->m_expressionsData[i].m_expression);
        hkbEvaluateExpressionModifier_parseLHS(expression, errorStr, m_expressions->m_expressionsData[i].m_assignmentEventIndex,
                      m_expressions->m_expressionsData[i].m_assignmentVariableIndex, &context, &variableNameToIdMap);
        m_compiledExpressionSet->addExpression(expression.cString(), &variableNameToIdMap,
                                               &characterPropertyNameToIdMap, errorStr);
      }
    }
  }
}
}   // namespace ns_hkbEvaluateExpressionModifier_precompute

// @f4 0x141ed15b0
namespace ns_hkbEvaluateExpressionModifier_cloneNode {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbEvaluateExpressionModifier_ctor(uint64_t, uint64_t);

void hkbEvaluateExpressionModifier_cloneNode(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x78));
  if (value1 == 0) {
    return;
  }
  hkbEvaluateExpressionModifier_ctor((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace ns_hkbEvaluateExpressionModifier_cloneNode

// @f4 0x141ed1600
namespace ns_hkbEvaluateExpressionModifier_getActiveVariablesSpecial {
extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];
unsigned hkMapBase_insert_uint64(void* map, void* allocator, unsigned __int64 key, unsigned __int64 value);   // hkMapBase<uint64,uint64>::insert

struct hkContainerHeapAllocator;
template <typename K, typename V, typename A>
class hkPointerMap
{
public:
    void* m_elem;
    unsigned m_numElems;
    unsigned m_hashMod;
};

class hkbCompiledExpressionSet { public: void getVariables(hkPointerMap<int, bool, hkContainerHeapAllocator>& vars) const; };

struct hkbExpressionData { char pad[8]; int m_assignmentVariableIndex; char pad2[12]; };
struct hkbExpressionDataArray { char pad[0x10]; hkbExpressionData* m_data; int m_size; };

class hkbEvaluateExpressionModifier
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    char pad[0x50];
    hkbExpressionDataArray* m_expressions;
    hkbCompiledExpressionSet* m_compiledExpressionSet;
    virtual void getActiveVariablesSpecial(hkPointerMap<int, bool, hkContainerHeapAllocator>& activeVariables) const;
};

// src: PC_PDB_2019 0x141ed1600
void hkbEvaluateExpressionModifier::getActiveVariablesSpecial(hkPointerMap<int, bool, hkContainerHeapAllocator>& activeVariables) const
{
    if (m_compiledExpressionSet)
        m_compiledExpressionSet->getVariables(activeVariables);
    if (m_expressions)
    {
        int n = m_expressions->m_size;
        for (int i = 0; i < n; ++i)
        {
            int v = m_expressions->m_data[i].m_assignmentVariableIndex;
            if (v >= 0)
                hkMapBase_insert_uint64(&activeVariables, hkContainerHeapAllocator_s_alloc, v, 1);
        }
    }
}
}   // namespace ns_hkbEvaluateExpressionModifier_getActiveVariablesSpecial

// @f4 0x141ed1690
namespace ns_hkbEvaluateExpressionModifier_getInternalStateUser {
class hkbBehaviorGraph;
struct hkbExpressionData {
    char pad[0x11];
    hkBool m_raisedEvent;
    hkBool m_wasTrueInPreviousFrame;
    char pad2[5];
};
class hkbExpressionDataArray : public hkReferencedObject {
public:
    hkArray<hkbExpressionData, hkContainerHeapAllocator> m_expressionsData;
};
struct InternalExpressionData {
    hkBool m_raisedEvent;
    hkBool m_wasTrueInPreviousFrame;
};
class hkbEvaluateExpressionModifierInternalState : public hkReferencedObject {
public:
    hkArray<InternalExpressionData, hkContainerHeapAllocator> m_internalExpressionsData;
};
class hkbEvaluateExpressionModifier {
public:
    virtual void v0();
    virtual void getInternalStateUser(const hkbBehaviorGraph& rootBehavior, hkReferencedObject& internalState) const;
    char pad[0x50];
    hkbExpressionDataArray* m_expressions;
};

// src: PC_PDB_2019 0x141ed1690
void hkbEvaluateExpressionModifier::getInternalStateUser(const hkbBehaviorGraph& rootBehavior, hkReferencedObject& internalState) const
{
    if (m_expressions) {
        int n = m_expressions->m_expressionsData.getSize();
        hkArray<InternalExpressionData, hkContainerHeapAllocator>& dst = static_cast<hkbEvaluateExpressionModifierInternalState&>(internalState).m_internalExpressionsData;
        dst.setSize(n);
        for (int i = 0; i < n; ++i) {
            const hkbExpressionData& e = m_expressions->m_expressionsData[i];
            InternalExpressionData& d = dst[i];
            d.m_raisedEvent = e.m_raisedEvent;
            d.m_wasTrueInPreviousFrame = e.m_wasTrueInPreviousFrame;
        }
    }
}
}   // namespace ns_hkbEvaluateExpressionModifier_getInternalStateUser

// @f4 0x141ed1750
namespace ns_hkbEvaluateExpressionModifier_setInternalStateUser {
// src: PC_PDB_2019 (class name)
struct hkbExpressionData {
    uint8_t unk00[0x11];
    hkBool m_raisedEvent;
    hkBool m_wasTrueInPreviousFrame;
    uint8_t unk13[0x18 - 0x13];
};

// src: PC_PDB_2019 (class name)
class hkbExpressionDataArray : public hkReferencedObject {
public:
    hkArray<hkbExpressionData> m_expressionsData;
};

// src: PC_PDB_2019 (class name)
struct hkbEvaluateExpressionModifierInternalExpressionData {
    hkBool m_raisedEvent;
    hkBool m_wasTrueInPreviousFrame;
};

// src: PC_PDB_2019 (class name)
class hkbEvaluateExpressionModifierInternalState : public hkReferencedObject {
public:
    hkArray<hkbEvaluateExpressionModifierInternalExpressionData> m_internalExpressionsData;
};

class hkbContext;
struct hkbNodeInternalStateInfo;

// src: PC_PDB_2019 (class name)
class hkbEvaluateExpressionModifier {
public:
    struct InternalExpressionData {
        hkBool m_raisedEvent;
        hkBool m_wasTrueInPreviousFrame;
    };

    virtual void setInternalStateUser(const hkbContext& context, const hkReferencedObject& _internalState,
                                      hkPointerMap<short, const hkbNodeInternalStateInfo*, hkContainerHeapAllocator>& nodeIdToInternalStateMap);

    uint8_t unk08[0x58 - 0x08];
    hkRefPtr<hkbExpressionDataArray> m_expressions;
    void* m_compiledExpressionSet;
    hkArray<InternalExpressionData> m_internalExpressionsData;
};

// src: PC_PDB_2019 0x141ed1750
void hkbEvaluateExpressionModifier::setInternalStateUser(const hkbContext& context, const hkReferencedObject& _internalState,
                                                         hkPointerMap<short, const hkbNodeInternalStateInfo*, hkContainerHeapAllocator>& nodeIdToInternalStateMap)
{
    const hkbEvaluateExpressionModifierInternalState* internalState =
        static_cast<const hkbEvaluateExpressionModifierInternalState*>(&_internalState);
    const int numExpressions = m_expressions->m_expressionsData.getSize();
    for (int i = 0; i < numExpressions; i++) {
        hkbExpressionData& expression = m_expressions->m_expressionsData[i];
        const hkbEvaluateExpressionModifierInternalExpressionData& internalData = internalState->m_internalExpressionsData[i];
        expression.m_raisedEvent = internalData.m_raisedEvent;
        expression.m_wasTrueInPreviousFrame = internalData.m_wasTrueInPreviousFrame;
    }
    m_internalExpressionsData.clear();
}
}   // namespace ns_hkbEvaluateExpressionModifier_setInternalStateUser

// @f4 0x141ed1a30
namespace ns_hkbEvaluateExpressionModifier_getEventId {
extern uint64_t hkString_strCmp(uint64_t, uint64_t);

int hkbEvaluateExpressionModifier_getEventId(int64_t argument1,uint64_t argument2)
{
  int64_t value1;
  int value2;
  int64_t value3;
  int64_t value4;
  int value5;

  value5 = 0;
  value1 = *(int64_t *)(*(int64_t *)(argument1 + 200) + 0x68);
  value3 = 0;
  value4 = (int64_t)*(int *)(value1 + 0x18);
  if (0 < value4) {
    do {
      value2 = (int)hkString_strCmp((uint64_t)(argument2), (uint64_t)(*(uint64_t *)(*(int64_t *)(value1 + 0x10) + value3 * 8) &
                                    0xfffffffffffffffe));
      if (value2 == 0) {
        return value5;
      }
      value3 = value3 + 1;
      value5 = value5 + 1;
    } while (value3 < value4);
  }
  return -1;
}
}   // namespace ns_hkbEvaluateExpressionModifier_getEventId

// @f4 0x141ed1cd0
namespace ns_hkbEvaluateExpressionModifier_removeWhiteSpacesFromBeginAndEnd {
// src: PC_PDB_2019 0x141ed1cd0

struct hkInplaceArrayChar128
{
    char* m_data;
    int m_size;
    int m_capacityAndFlags;
    char m_storage[128];
};

class hkStringBuf
{
public:
    void slice(int startIndex, int numCharacters);

    hkInplaceArrayChar128 m_string;
};

class hkbEvaluateExpressionModifier
{
public:
    static void removeWhiteSpacesFromBeginAndEnd(hkStringBuf& str);
};

void hkbEvaluateExpressionModifier::removeWhiteSpacesFromBeginAndEnd(hkStringBuf& str)
{
    const char* text = str.m_string.m_data;
    int start = 0;
    while (text[start] == ' ')
    {
        ++start;
    }
    if (start > 0)
    {
        str.slice(start, str.m_string.m_size - start - 1);
    }

    int last = str.m_string.m_size - 2;
    while (str.m_string.m_data[last] == ' ')
    {
        --last;
    }
    if (last < str.m_string.m_size - 2)
    {
        str.slice(0, last + 1);
    }
}
}   // namespace ns_hkbEvaluateExpressionModifier_removeWhiteSpacesFromBeginAndEnd

// @f4 0x141ed1d50
namespace ns_hkbEvaluateExpressionModifier_ctor_hkFinishLoadedObjectFlag {
// src: PC_PDB_2019 0x141ed1d50 hkbEvaluateExpressionModifier::hkbEvaluateExpressionModifier
class hkFinishLoadedObjectFlag { public: int m_finishing; };
class hkbNode {
public:
  virtual ~hkbNode();
  char pad[0x28];
  uint64_t m_flags; // 0x30
  char pad1[0xb];
  char m_flagByte; // 0x43
  char pad2[0xc];
  hkbNode(hkFinishLoadedObjectFlag f);
};
class hkbModifier : public hkbNode {
public:
  virtual ~hkbModifier();
  char m_enable; // 0x50
  hkbModifier(hkFinishLoadedObjectFlag f) : hkbNode(f) { }
};
class hkbEvaluateExpressionModifier : public hkbModifier {
public:
  virtual ~hkbEvaluateExpressionModifier();
  char pad3[0x10];
  void* m_wasActiveData; // 0x68
  int m_wasActiveSize;   // 0x70
  uint32_t m_wasActiveCap; // 0x74
  hkbEvaluateExpressionModifier(hkFinishLoadedObjectFlag f);
};
hkbEvaluateExpressionModifier::hkbEvaluateExpressionModifier(hkFinishLoadedObjectFlag f)
  : hkbModifier(f)
{
  m_wasActiveData = 0;
  m_wasActiveSize = 0;
  m_wasActiveCap = 0x80000000;
  if (f.m_finishing) m_flagByte = 0x49;
  m_flags |= 2;
}
}   // namespace ns_hkbEvaluateExpressionModifier_ctor_hkFinishLoadedObjectFlag

// @f4 0x141ed1ea0
namespace ns_hkbEvaluateExpressionModifier_copyResultToVariable_signed_char {
// src: reasoned hkbEvaluateExpressionModifier::copyResultToVariable<signed char>
struct Range { signed char min; char pad[3]; signed char max; char pad2[3]; };
struct VarInfos { char pad[0x50]; Range* data; int size; };
struct VarValues { char pad[0x10]; int* words; };
struct hkbBehaviorGraph {
  char pad0[0xc8]; VarInfos* infos;
  char pad1[0x110 - 0xd0]; VarValues* values;
};
void hkbEvaluateExpressionModifier_copyResultToVariable_signed_char(float variableValue, int rootVariableIndex, hkbBehaviorGraph& rootBehavior)
{
  signed char v = (signed char)(int)variableValue;
  VarInfos* infos = rootBehavior.infos;
  if (infos->size) {
    signed char lo = infos->data[rootVariableIndex].min;
    signed char hi = infos->data[rootVariableIndex].max;
    if (v < lo) v = lo;
    else if (v > hi) v = hi;
  }
  rootBehavior.values->words[rootVariableIndex] = v;
}
}   // namespace ns_hkbEvaluateExpressionModifier_copyResultToVariable_signed_char

// @f4 0x141ed1f00
namespace ns_hkbEvaluateExpressionModifier_copyResultToVariable_short {
// src: reasoned hkbEvaluateExpressionModifier::copyResultToVariable<short>
struct Range { short min; short pad; short max; short pad2; };
struct VarInfos { char pad[0x50]; Range* data; int size; };
struct VarValues { char pad[0x10]; int* words; };
struct hkbBehaviorGraph {
  char pad0[0xc8]; VarInfos* infos;
  char pad1[0x110 - 0xd0]; VarValues* values;
};
void hkbEvaluateExpressionModifier_copyResultToVariable_short(float variableValue, int rootVariableIndex, hkbBehaviorGraph& rootBehavior)
{
  short v = (short)(int)variableValue;
  VarInfos* infos = rootBehavior.infos;
  if (infos->size) {
    short lo = infos->data[rootVariableIndex].min;
    short hi = infos->data[rootVariableIndex].max;
    if (v < lo) v = lo;
    else if (v > hi) v = hi;
  }
  rootBehavior.values->words[rootVariableIndex] = v;
}
}   // namespace ns_hkbEvaluateExpressionModifier_copyResultToVariable_short

// @f4 0x141ed2130
namespace ns_hkbExpressionData_ctor_hkbEvaluateExpressionModifier {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    int mc; // +0xc
    unsigned char m10; // +0x10
    unsigned char m11; // +0x11
    unsigned char m12; // +0x12
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    int mc; // +0xc
    unsigned char m10; // +0x10
    unsigned char m11; // +0x11
    unsigned char m12; // +0x12
};

void hkStringPtr_ctor_2(void*, void*);

void* hkbExpressionData_ctor_hkbEvaluateExpressionModifier(Object2* apArg1, Object* apArg2)
{
    hkStringPtr_ctor_2(apArg1, apArg2);
    apArg1->m8 = apArg2->m8;
    apArg1->mc = apArg2->mc;
    apArg1->m10 = apArg2->m10;
    apArg1->m11 = apArg2->m11;
    apArg1->m12 = apArg2->m12;
    return apArg1;
}
}   // namespace ns_hkbExpressionData_ctor_hkbEvaluateExpressionModifier

// @f4 0x141ed21b0
namespace ns_hkRefPtr_hkbExpressionDataArray_dtor {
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
}   // namespace ns_hkRefPtr_hkbExpressionDataArray_dtor

// @f4 0x141ed2210
namespace ns_hkbEvaluateExpressionModifier_dtor {
class hkbNode : public hkReferencedObject
{
public:
    virtual ~hkbNode();

    hkUint64 unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;
};

class hkbModifier : public hkbNode
{
};

class hkbExpressionDataArray : public hkReferencedObject
{
};

class hkbCompiledExpressionSet : public hkReferencedObject
{
};

class hkbEvaluateExpressionModifier : public hkbModifier
{
public:
    struct InternalExpressionData
    {
        hkInt8 m_assignmentVariableIndex;
        hkInt8 m_assignmentEventIndex;
    };

    void hkbEvaluateExpressionModifier_dtor();

    hkRefPtr<hkbExpressionDataArray> m_expressions;
    hkRefPtr<hkbCompiledExpressionSet> m_compiledExpressionSet;
    hkArray<hkbEvaluateExpressionModifier::InternalExpressionData, hkContainerHeapAllocator> m_internalExpressionsData;
};

// src: PC_PDB_2019 0x141ed2210 (virtual hkbEvaluateExpressionModifier::~hkbEvaluateExpressionModifier, as its teardown)
void hkbEvaluateExpressionModifier::hkbEvaluateExpressionModifier_dtor()
{
    m_internalExpressionsData.clearAndDeallocate();
    m_compiledExpressionSet.~hkRefPtr<hkbCompiledExpressionSet>();
    m_expressions.~hkRefPtr<hkbExpressionDataArray>();
    this->hkbNode::~hkbNode();
}
}   // namespace ns_hkbEvaluateExpressionModifier_dtor

// @f4 0x141ed22f0
namespace ns_hkbEvaluateExpressionModifier_operator_new {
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

void hkbEvaluateExpressionModifier_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkbEvaluateExpressionModifier_operator_new

// @f4 0x141ed2320
namespace ns_hkbExpressionDataArray_operator_new {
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

void hkbExpressionDataArray_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkbExpressionDataArray_operator_new

// @f4 0x141ed2350
namespace ns_hkbEvaluateExpressionModifier_operator_delete {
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

void hkbEvaluateExpressionModifier_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbEvaluateExpressionModifier_operator_delete

// @f4 0x141ed2530
namespace ns_hkbExpressionData_operator_assign {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    int mc; // +0xc
    unsigned char m10; // +0x10
    unsigned char m11; // +0x11
    unsigned char m12; // +0x12
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    int mc; // +0xc
    unsigned char m10; // +0x10
    unsigned char m11; // +0x11
    unsigned char m12; // +0x12
};

void hkStringPtr_operator_assign(void*, void*);

void* hkbExpressionData_operator_assign(Object2* apArg1, Object* apArg2)
{
    hkStringPtr_operator_assign(apArg1, apArg2);
    apArg1->m8 = apArg2->m8;
    apArg1->mc = apArg2->mc;
    apArg1->m10 = apArg2->m10;
    apArg1->m11 = apArg2->m11;
    apArg1->m12 = apArg2->m12;
    return apArg1;
}
}   // namespace ns_hkbExpressionData_operator_assign

// @f4 0x141ed25e0
namespace ns_hkbEvaluateExpressionModifier_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbEvaluateExpressionModifier_dtor(void* self);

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
    hkbEvaluateExpressionModifier_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x78 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbEvaluateExpressionModifier_scalar_deleting_dtor

// @f4 0x141ed2640
namespace ns_hkArrayBase_hkbEvaluateExpressionModifier_InternalExpressionData_reserve {
struct LocalHashSlot
{
    uint32_t value;
};

struct LocalHashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(LocalHashSlot* slot, void* key, LocalHashTable* table, int capacity, int mode);

LocalHashSlot* hkArrayBase_hkbEvaluateExpressionModifier_InternalExpressionData_reserve(LocalHashTable* table, LocalHashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 2);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkbEvaluateExpressionModifier_InternalExpressionData_reserve

// @f4 0x141ed2690
namespace ns_hkArrayBase_hkbExpressionData_reserve {
struct LocalHashSlot;
struct LocalHashTable;

struct HashSlot
{
    uint32_t value;
};

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(LocalHashSlot*,void*,LocalHashTable*,int,int);

HashSlot* hkArrayBase_hkbExpressionData_reserve(HashTable* table, HashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((LocalHashSlot*)slot, key, (LocalHashTable*)table, capacity, 0x18);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkbExpressionData_reserve

// @f4 0x141ed26e0
namespace ns_hkArrayBase_hkbEvaluateExpressionModifier_InternalExpressionData_setSize {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void _setSize(hkMemoryAllocator& alloc, int n);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
class hkbEvaluateExpressionModifier { public: struct InternalExpressionData { uint8_t a, b; }; };
typedef hkbEvaluateExpressionModifier::InternalExpressionData IED;

// src: PC_PDB_2019 0x141ed26e0
template <>
void hkArrayBase<IED>::_setSize(hkMemoryAllocator& alloc, int n) {
    const int cap = getCapacity();
    if (cap < n) {
        int cc = (n < 2 * cap) ? 2 * cap : n;
        hkArrayUtil::_reserve(alloc, this, cc, sizeof(IED));
    }
    m_size = n;
}
}   // namespace ns_hkArrayBase_hkbEvaluateExpressionModifier_InternalExpressionData_setSize

// @f4 0x141ed2740
namespace ns_hkArrayBase_hkbExpressionData_copy {
// Copies n expression entries from one Havok array buffer to another, element by element.

// src: PC_PDB_2019 (class name)
class hkStringPtr {
public:
    // src: PC_PDB_2019 0x1414b0210
    hkStringPtr& operator=(const hkStringPtr& other);

    const char* m_stringAndFlag;
};

// src: PC_PDB_2019 (class name); field names: Havok SDK
struct hkbExpressionData {
    hkStringPtr m_expression;
    int32_t m_assignmentVariableIndex;
    int32_t m_assignmentEventIndex;
    int8_t m_eventMode;
    bool m_raisedEvent;
    bool m_wasTrueInPreviousFrame;
};

// src: PC_PDB_2019 (class name)
template <typename T>
class hkArrayBase {
public:
    static void copy(T* dst, const T* src, int n);
};

// src: PC_PDB_2019 0x141ed2740
template <typename T>
void hkArrayBase<T>::copy(T* dst, const T* src, int n)
{
    for (int i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
}

template class hkArrayBase<hkbExpressionData>;
}   // namespace ns_hkArrayBase_hkbExpressionData_copy

// @f4 0x141ed2960
namespace ns_hkRefPtr_hkbExpressionDataArray_setAndDontIncrementRefCount {
class hkReferencedObject {
public:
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

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

struct Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x141ed2960
template <>
void hkRefPtr<Obj>::setAndDontIncrementRefCount(Obj* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkbExpressionDataArray_setAndDontIncrementRefCount

// @f4 0x141ed29d0
namespace ns_hkArray_setSize_hkbEvaluateExpressionModifier {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[2];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141ed29d0
template <>
void hkArray<Elem, LocalAlloc>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(LocalAlloc::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArray_setSize_hkbEvaluateExpressionModifier
