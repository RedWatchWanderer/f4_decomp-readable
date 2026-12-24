// Functions of Havok/behavior/behavior/modifier/eventsfromrange/hkbEventsFromRangeModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141ed3f10
namespace ns_hkbEventsFromRangeModifier_ctor {
extern uint8_t hkbEventsFromRangeModifier_vftable[];
extern void hkbNode_ctor_hkbNodeType(uint64_t, uint64_t);

uint64_t * hkbEventsFromRangeModifier_ctor(uint64_t *argument1)
{
  hkbNode_ctor_hkbNodeType((uint64_t)(argument1), (uint64_t)(0x4a));
  *(uint8_t *)(argument1 + 10) = 1;
  *argument1 = reinterpret_cast<uint64_t>(hkbEventsFromRangeModifier_vftable);
  argument1[0xb] = 0;
  argument1[0xc] = 0;
  argument1[0xd] = 0;
  *(uint32_t *)(argument1 + 0xe) = 0;
  *(uint32_t *)((int64_t)argument1 + 0x74) = 0x80000000;
  return argument1;
}
}   // namespace ns_hkbEventsFromRangeModifier_ctor

// @f4 0x141ed3f60
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkbEventsFromRangeModifier_ctor_2 {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* buffer, int numBytes);
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
// The result of a Havok operation.  src: modding community (Buffout 4 PDB)
enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult {
    hkResult(hkResultEnum b) : m_enum(b) {}
    hkResultEnum m_enum;
};
// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // src: PC_PDB_2019 (bound name)
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    // src: PC_PDB_2019 (bound name)
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;
// The allocators of one thread.  src: modding community (Buffout 4 PDB)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    // The stack, temp and solver allocators before the heap.  src: reasoned
    uint8_t pad00[0x58];
    hkMemoryAllocator* m_heap;
};

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject();
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject() const;

    hkReferencedObject(const hkReferencedObject&) : m_memSizeAndRefCount(0xffff0001) {}

    // Havok objects come from the thread's heap.  src: reasoned
    void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }

    // Adds one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void addReference() const
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_memSizeAndRefCount), newValue, oldValue) != oldValue);
        }
    }
    // Drops one reference.  src: reasoned
    HK_FORCE_INLINE void removeReference() const
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_memSizeAndRefCount), newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSize;
        };
    };
};

// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    hkRefPtr() : m_pntr(0) {}
    HK_FORCE_INLINE hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        m_pntr = rp.m_pntr;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(T* e)
    {
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
        return *this;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = rp.m_pntr;
        return *this;
    }
    HK_FORCE_INLINE void setAndDontIncrementRefCount(T* e)
    {
        if (m_pntr && m_pntr != e)
            m_pntr->removeReference();
        m_pntr = e;
    }
    HK_FORCE_INLINE ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }
    T* val() const { return m_pntr; }
    T* operator->() const { return m_pntr; }
    operator T*() const { return m_pntr; }
    T* m_pntr;
};

class hkbVariableBindingSet : public hkReferencedObject {
};
// An object whose properties can be bound to behavior variables.  src: modding community (Buffout 4 PDB)
class hkbBindable : public hkReferencedObject {
public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;  // +10
    uint8_t m_cachedBindables[0x10];                       // +18
    bool m_areBindablesCached;                             // +28
    bool m_hasEnableChanges;                               // +29
};
// A node of a behavior graph.  src: modding community (Buffout 4 PDB)
class hkbNode : public hkbBindable {
protected:
    // src: PC_PDB_2019 (bound name)
    hkbNode(const hkbNode& other);
public:
    uint64_t m_userData;    // +30
    const char* m_name;     // +38
    uint8_t pad40[0x10];
};
// A node that changes the pose or the character.  src: modding community (Buffout 4 PDB)
class hkbModifier : public hkbNode {
protected:
    hkbModifier(const hkbModifier& other) : hkbNode(other), m_enable(other.m_enable) {}
public:
    bool m_enable;          // +50
};
// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
class hkVector4f {
public:
    HK_FORCE_INLINE hkVector4f() {}
    HK_FORCE_INLINE hkVector4f(const hkVector4f& v) { m_quad = v.m_quad; }
    HK_FORCE_INLINE void operator=(const hkVector4f& v) { m_quad = v.m_quad; }
    __m128 m_quad;
};
// Havok's one-byte boolean.  src: modding community (Buffout 4 PDB)
class hkBool {
public:
    HK_FORCE_INLINE hkBool() {}
    HK_FORCE_INLINE hkBool(bool b) { m_bool = static_cast<char>(b); }
    HK_FORCE_INLINE operator bool() const { return m_bool != 0; }
    char m_bool;
};
// A rotation.  src: modding community (Buffout 4 PDB)
class hkQuaternionf {
public:
    hkVector4f m_vec;
};
// A translation, rotation and scale.  src: modding community (Buffout 4 PDB)
class hkQsTransformf {
public:
    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;
};
// Whether Havok copies a type as plain memory.  src: modding community (Havok headers)
struct hkTypeIsPod {};
struct hkTypeIsClass {};
template <class T> struct hkIsPodType { typedef hkTypeIsClass type; };
template <class T> struct hkIsPodType<T*> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<bool> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<hkBool> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<signed char> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned char> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<short> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned short> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<int> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned int> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<float> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<hkQsTransformf> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<hkVector4f> { typedef hkTypeIsPod type; };

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    int getSize() const { return m_size; }
    HK_FORCE_INLINE hkArray& operator=(const hkArray& a)
    {
        copyFromArray(a, typename hkIsPodType<T>::type());
        return *this;
    }
    // Plain elements: a new buffer when the old one is too small, then a plain copy.  src: reasoned
    HK_FORCE_INLINE void copyFromArray(const hkArray& a, hkTypeIsPod)
    {
        if (getCapacity() < a.m_size) {
            if (m_capacityAndFlags >= 0)
                Allocator::get().bufFree(m_data, getCapacity() * (int)sizeof(T));
            int n = a.m_size * (int)sizeof(T);
            m_data = static_cast<T*>(Allocator::get().bufAlloc(n));
            m_capacityAndFlags = n / (int)sizeof(T);
        }
        m_size = a.m_size;
        copy(m_data, a.m_data, m_size);
    }
    // Elements with their own copy code: assign the overlap, construct the rest.  src: reasoned
    HK_FORCE_INLINE void copyFromArray(const hkArray& a, hkTypeIsClass)
    {
        const int n = a.m_size;
        const int oldSize = m_size;
        const int numAssigned = n > oldSize ? oldSize : n;
        if (getCapacity() < n) {
            int capacity = 2 * getCapacity();
            hkArrayUtil::_reserve(Allocator::get(), &m_data, n < capacity ? capacity : n, sizeof(T));
        }
        destruct(m_data + n, oldSize - n);
        copy(m_data, a.m_data, numAssigned);
        copyConstruct(m_data + numAssigned, a.m_data + numAssigned, n - numAssigned);
        m_size = n;
    }
    static HK_FORCE_INLINE void destruct(T* p, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    static HK_FORCE_INLINE void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }
    static HK_FORCE_INLINE void copyConstruct(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            new (dst + i) T(src[i]);
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// The ranges of an event-driven modifier.  src: PC_PDB_2019 (class name)
class hkbEventRangeDataArray : public hkReferencedObject {
};

// Sends events when a value enters ranges.  src: PC_PDB_2019 (class name)
class hkbEventsFromRangeModifier : public hkbModifier {
public:
    // src: PC_PDB_2019 0x141ed3f60
    hkbEventsFromRangeModifier(const hkbEventsFromRangeModifier& eventsFromRangeModifier);

    float m_inputValue;                                               // +58
    float m_lowerBound;                                               // +5C
    hkRefPtr<hkbEventRangeDataArray> m_eventRanges;                   // +60
    hkArray<hkBool, hkContainerHeapAllocator> m_wasActiveInPreviousFrame;  // +68
};

// src: PC_PDB_2019 0x141ed3f60
hkbEventsFromRangeModifier::hkbEventsFromRangeModifier(const hkbEventsFromRangeModifier& eventsFromRangeModifier) :
    hkbModifier(eventsFromRangeModifier), m_inputValue(eventsFromRangeModifier.m_inputValue), m_lowerBound(eventsFromRangeModifier.m_lowerBound), m_eventRanges(eventsFromRangeModifier.m_eventRanges)
{
}
}   // namespace ns_hkbEventsFromRangeModifier_ctor_2
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141ed4000
namespace ns_hkbEventsFromRangeModifier_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x58];
    void* m60; // +0x60
    void* m68; // +0x68
    int m70; // +0x70
    int m74; // +0x74
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};


extern unsigned char hkbEventsFromRangeModifier_vftable[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkbNode_dtor(void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void hkbEventsFromRangeModifier_dtor(Object* apArg1)
{
    apArg1->m0 = hkbEventsFromRangeModifier_vftable;
    int value = (&apArg1->m74)[0];
    apArg1->m70 = 0;
    if (value >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m68, value & 0x3fffffff);
    }
    apArg1->m68 = 0;
    (&apArg1->m74)[0] = 0x80000000;
    if (apArg1->m60 != 0)
    {
        HkRemoveReference(apArg1->m60);
    }
    apArg1->m60 = 0;
    hkbNode_dtor(apArg1);
}
}   // namespace ns_hkbEventsFromRangeModifier_dtor

// @f4 0x141ed40c0
namespace ns_hkbEventsFromRangeModifier_activate {
// Behavior graph: sizes the per-range activity flags when the modifier is activated.

// src: Havok (class name)
class hkMemoryAllocator;

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// src: Havok (class name)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// src: Havok (class name)
struct hkResult {
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;  // src: Havok
};

// src: Havok (class name)
struct hkArrayUtil {
    // src: PC_PDB_2019
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int elemSize);
};

// src: Havok (class name)
struct hkBool {
    char m_bool;  // src: Havok
};

// src: Havok (class name)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF  // src: Havok
    };

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    hkResult reserve(int n)
    {
        const int cap = getCapacity();
        if (cap < n) {
            const int cap2 = 2 * cap;
            const int newCap = (n < cap2) ? cap2 : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, newCap, sizeof(T));
        }
        return hkResult(0);
    }

    hkResult reserveExactly(int n)
    {
        if (getCapacity() < n) {
            return hkArrayUtil::_reserve(Allocator::get(), this, n, sizeof(T));
        }
        return hkResult(0);
    }

    void setSize(int n)
    {
        reserve(n);
        m_size = n;
    }

    void setSize(int n, const T& fill)
    {
        reserve(n);
        const int numToAssign = n - m_size;
        T* dst = m_data + m_size;
        for (int i = 0; i < numToAssign; ++i) {
            dst[i] = fill;
        }
        m_size = n;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: Havok (class name)
class hkBaseObject {
public:
    virtual ~hkBaseObject();
};

// src: Havok (class name)
class hkReferencedObject : public hkBaseObject {
public:
    uint32_t unk08;
    uint32_t unk0C;
};

// src: Havok (class name)
class hkbContext;

// src: Havok (class name)
class hkbBindable : public hkReferencedObject {
public:
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

// src: Havok (class name)
class hkbNode : public hkbBindable {
public:
    virtual void activate(const hkbContext& context);

    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
};

// src: Havok (class name)
class hkbModifier : public hkbNode {
public:
    uint64_t unk48;
    uint64_t unk50;
};

// src: Havok (class name)
class hkbEventRangeData;

// src: Havok (class name)
class hkbEventRangeDataArray : public hkReferencedObject {
public:
    hkArray<hkbEventRangeData> m_eventData;  // src: Havok
};

// src: Havok (class name)
class hkbEventsFromRangeModifier : public hkbModifier {
public:
    // src: PC_PDB_2019 0x141ed40c0
    virtual void activate(const hkbContext& context);

    float m_inputValue;                       // src: Havok
    float m_lowerBound;                       // src: Havok
    hkbEventRangeDataArray* m_eventRanges;    // src: Havok
    hkArray<hkBool> m_wasActiveInPreviousFrame;  // src: Havok
};

// src: PC_PDB_2019 0x141ed40c0
void hkbEventsFromRangeModifier::activate(const hkbContext& context)
{
    if (m_eventRanges) {
        const int numRanges = m_eventRanges->m_eventData.getSize();
        hkBool notActive = { false };
        m_wasActiveInPreviousFrame.setSize(0);
        m_wasActiveInPreviousFrame.reserveExactly(numRanges);
        m_wasActiveInPreviousFrame.setSize(numRanges, notActive);
    }
}
}   // namespace ns_hkbEventsFromRangeModifier_activate

// @f4 0x141ed41c0
namespace ns_hkbEventsFromRangeModifier_update {
class hkbNode {
public:
  virtual ~hkbNode();
  char m_nodeState[0x48];
};
class hkbSymbolIdMap : public hkReferencedObject {
public:
  virtual int getExternalId(int) const;
};
class hkbBehaviorGraph {
public:
  char m_graphData[240];
  hkbSymbolIdMap *m_eventIdMap;
  char m_runtimeData[191];
  hkbNode *getNodeTemplate(const hkbNode *) const;
};
class hkbEventPayload : public hkReferencedObject {};
class hkbEvent {
public:
  int m_id;
  hkbEventPayload *m_payload;
  hkbNode *m_sender;
};
class hkbEventProperty {
public:
  int m_id;
  hkbEventPayload *m_payload;
};
class hkbEventQueue {
public:
  void enqueue(const hkbEvent &);
};
extern void hkQueue_hkbEvent_enqueue(void *, const hkbEvent &);
class hkbCharacter {
public:
  char m_characterData[0x80];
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
class hkbModifier : public hkbNode {
public:
  hkBool m_enable;
  char pad[7];
};
struct hkbEventRangeData {
  float m_upperBound;
  char m_padA[4];
  hkbEventProperty m_event;
  char m_eventMode;
  char m_padB[7];
};
class hkbEventRangeDataArray : public hkReferencedObject {
public:
  hkArray<hkbEventRangeData> m_eventData;
};
class hkbEventsFromRangeModifier : public hkbModifier {
public:
  float m_inputValue;
  float m_lowerBound;
  hkbEventRangeDataArray *m_eventRanges;
  hkArray<hkBool> m_wasActiveInPreviousFrame;
  virtual void update(const hkbContext &, float);
};

static __forceinline void sendEventProperty(const hkbContext &context, hkbEventQueue *queue, const hkbNode *node, const hkbEventProperty &prop)
{
  hkbSymbolIdMap *map = context.m_behavior->m_eventIdMap;
  hkbBehaviorGraph *root = context.root();
  hkbNode *sender = root->getNodeTemplate(node);
  hkbEvent event = {prop.m_id, prop.m_payload, sender};
  if (map)
    event.m_id = map->getExternalId(prop.m_id);
  hkQueue_hkbEvent_enqueue(queue, event);
}

// src: PC_PDB_2019 0x141ed41c0
void hkbEventsFromRangeModifier::update(const hkbContext &context, float timestep)
{
  if (m_eventRanges && m_eventRanges->m_eventData.getSize() > 0) {
    const bool lowerOk = !(m_lowerBound > m_inputValue);
    bool found = false;
    for (int i = 0; i < m_eventRanges->m_eventData.getSize(); ++i) {
      const hkbEventRangeData &range = m_eventRanges->m_eventData[i];
      if (range.m_upperBound >= m_inputValue && lowerOk && !found) {
        if (range.m_eventMode == 1 || (!m_wasActiveInPreviousFrame[i] && range.m_eventMode == 0)) {
          if (range.m_event.m_id != -1) {
            hkbEventQueue *queue = context.events();
            sendEventProperty(context, queue, this, range.m_event);
          }
        }
        m_wasActiveInPreviousFrame[i] = true;
        found = true;
      } else {
        m_wasActiveInPreviousFrame[i] = false;
      }
    }
  }
}
}   // namespace ns_hkbEventsFromRangeModifier_update

// @f4 0x141ed4350
namespace ns_hkbEventsFromRangeModifier_isValid {
extern const char str_The_first_range_s_upper_bound_must_be_la[];   // error: first upper bound below lower bound
extern const char str_Each_range_s_upper_bound_must_be_larger[];   // error: upper bounds not increasing
class hkStringPtr { public: hkStringPtr& operator=(const char* s); const char* m_stringAndFlag; };
class hkbCharacter;
struct hkbEventRangeData { float m_upperBound; uint32_t unk04; uint64_t unk08; uint64_t unk10; uint64_t unk18; };
class hkbEventRangeDataArray {
public:
    uint64_t unk00;
    uint64_t unk08;
    hkbEventRangeData* m_eventData;   // 10 (hkArray)
    int m_size;                       // 18
    int m_capacityAndFlags;           // 1c
};
class hkbEventsFromRangeModifier {
public:
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorString) const;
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
    uint32_t unk58;
    float m_lowerBound;                        // 5c
    hkbEventRangeDataArray* m_eventRanges;     // 60
};

// src: PC_PDB_2019 0x141ed4350
bool hkbEventsFromRangeModifier::isValid(const hkbCharacter* character, hkStringPtr& errorString) const {
    if (m_eventRanges) {
        for (int i = 0; i < m_eventRanges->m_size; i++) {
            if (i == 0) {
                if (m_lowerBound >= m_eventRanges->m_eventData[0].m_upperBound) {
                    errorString = str_The_first_range_s_upper_bound_must_be_la;
                    return false;
                }
            } else if (m_eventRanges->m_eventData[i].m_upperBound <= m_eventRanges->m_eventData[i - 1].m_upperBound) {
                errorString = str_Each_range_s_upper_bound_must_be_larger;
                return false;
            }
        }
    }
    return true;
}
}   // namespace ns_hkbEventsFromRangeModifier_isValid

// @f4 0x141ed43f0
namespace ns_hkbEventsFromRangeModifier_cloneNode {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbEventsFromRangeModifier_ctor_2(uint64_t, uint64_t);

void hkbEventsFromRangeModifier_cloneNode(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x78));
  if (value1 == 0) {
    return;
  }
  hkbEventsFromRangeModifier_ctor_2((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace ns_hkbEventsFromRangeModifier_cloneNode

// @f4 0x141ed4440
namespace ns_hkbEventsFromRangeModifier_ctor_hkFinishLoadedObjectFlag {
// src: PC_PDB_2019 0x141ed4440 hkbEventsFromRangeModifier::hkbEventsFromRangeModifier
class hkFinishLoadedObjectFlag { public: int m_finishing; };
class hkbNode {
public:
  virtual ~hkbNode();
  char pad[0x3b];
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
class hkbEventsFromRangeModifier : public hkbModifier {
public:
  virtual ~hkbEventsFromRangeModifier();
  char pad3[0x10];      // 0x58 inputValue, lowerBound, eventRanges
  void* m_wasActiveData; // 0x68
  int m_wasActiveSize;   // 0x70
  uint32_t m_wasActiveCap; // 0x74
  hkbEventsFromRangeModifier(hkFinishLoadedObjectFlag f);
};
hkbEventsFromRangeModifier::hkbEventsFromRangeModifier(hkFinishLoadedObjectFlag f)
  : hkbModifier(f)
{
  m_wasActiveData = 0;
  m_wasActiveSize = 0;
  m_wasActiveCap = 0x80000000;
  if (f.m_finishing) m_flagByte = 0x4a;
}
}   // namespace ns_hkbEventsFromRangeModifier_ctor_hkFinishLoadedObjectFlag

// @f4 0x141ed4490
namespace ns_hkArrayUtil_constructWithArray_hkbEventRangeData {
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void vfn0() {}
    virtual void vfn1() {}
    virtual void vfn2() {}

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
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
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
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((newValue & 0xffff) == 0)
                vfn2();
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

class hkbEventPayload : public hkReferencedObject
{
public:
    virtual ~hkbEventPayload();
};

struct hkbEventBase
{
    int m_id;
    hkbEventPayload* m_payload;

    __declspec(nothrow) hkbEventBase() : m_id(0), m_payload(nullptr) {}

    __forceinline __declspec(nothrow) hkbEventBase(const hkbEventBase& other)
        : m_id(other.m_id), m_payload(nullptr)
    {
        hkbEventPayload* const newPayload = other.m_payload;
        if (newPayload)
            newPayload->addReference();
        if (m_payload)
            m_payload->removeReference();
        m_payload = newPayload;
    }
};

class hkbEventProperty : public hkbEventBase
{
public:
    __declspec(nothrow) hkbEventProperty() : hkbEventBase() {}
    __forceinline __declspec(nothrow) hkbEventProperty(const hkbEventProperty& other) : hkbEventBase(other) {}
};

struct hkbEventRangeData
{
    float m_upperBound;
    hkbEventProperty m_event;
    signed char m_eventMode;
};

namespace hkTrait
{
template <int Value>
struct TraitBool {};
}

class hkArrayUtil
{
public:
    template <class T>
    static void constructWithArray(T* t, int n, const T* tcopy, hkTrait::TraitBool<0>);
};

// src: PC_PDB_2019 0x141ed4490
template <>
void hkArrayUtil::constructWithArray<hkbEventRangeData>(
    hkbEventRangeData* t, int n, const hkbEventRangeData* tcopy, hkTrait::TraitBool<0>)
{
    for (int i = 0; i < n; ++i)
        new (t + i) hkbEventRangeData(tcopy[i]);
}
}   // namespace ns_hkArrayUtil_constructWithArray_hkbEventRangeData

// @f4 0x141ed4620
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkbEventRangeData_ctor {
// src: PC_PDB_2019 0x141ed4620
// hkbEventRangeData::hkbEventRangeData(const hkbEventRangeData&) (hkbEventsFromRangeModifier.cpp): the implicit copy
// constructor; the event's payload is shared through its reference count.

// src: Havok (hkReferencedObject, reduced: 16-bit reference count in the low half of the word at +8, memory size
// and flags in the high half; a size of 0 marks an object that is never freed)
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void deleteThisReferencedObject() const;   // slot 3

    void addReference() const
    {
        if (m_memSizeAndFlags != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_countAndSize;
                newValue = ((oldValue + 1) ^ oldValue) & 0xffff ^ oldValue;
            } while (_InterlockedCompareExchange(&m_countAndSize, newValue, oldValue) != oldValue);
        }
    }

    void removeReference() const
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
        mutable volatile long m_countAndSize;   // 08
        struct
        {
            short m_referenceCount;             // 08
            unsigned short m_memSizeAndFlags;   // 0a
        };
    };
};

#define HK_FORCE_INLINE __forceinline

// src: Havok (hkRefPtr<T>; its members are HK_FORCE_INLINE in Havok's hkRefPtr.h)
template <class T>
class hkRefPtr
{
public:
    HK_FORCE_INLINE hkRefPtr() : m_pntr(0) {}

    HK_FORCE_INLINE void operator=(const hkRefPtr& rp) { *this = rp.m_pntr; }

    HK_FORCE_INLINE void operator=(T* e)
    {
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
    }

    T* m_pntr;
};

// src: Havok (hkbEventPayload)
class hkbEventPayload : public hkReferencedObject
{
};

// src: Havok (hkbEventBase)
class hkbEventBase
{
public:
    HK_FORCE_INLINE explicit hkbEventBase(int id) { m_id = id; }

    int m_id;                              // 00
    hkRefPtr<hkbEventPayload> m_payload;   // 08
};

// src: PC_PDB_2019 (hkbEventProperty)
class hkbEventProperty : public hkbEventBase
{
public:
    HK_FORCE_INLINE hkbEventProperty(const hkbEventProperty& ep) : hkbEventBase(ep.m_id) { m_payload = ep.m_payload; }
};

// src: Havok (hkEnum<ENUM, STORAGE>)
template <typename ENUM, typename STORAGE>
class hkEnum
{
public:
    STORAGE m_storage;
};

// src: PC_PDB_2019 (hkbEventRangeData)
struct hkbEventRangeData
{
    enum EventRangeMode
    {
        EVENT_MODE_SEND_ON_ENTER_RANGE = 0,
        EVENT_MODE_SEND_WHEN_IN_RANGE = 1
    };

    hkbEventRangeData(const hkbEventRangeData& __that);

    float m_upperBound;                                  // 00
    hkbEventProperty m_event;                            // 08
    hkEnum<EventRangeMode, signed char> m_eventMode;     // 18
};

hkbEventRangeData::hkbEventRangeData(const hkbEventRangeData& __that)
    : m_upperBound(__that.m_upperBound), m_event(__that.m_event), m_eventMode(__that.m_eventMode)
{
}
}   // namespace ns_hkbEventRangeData_ctor
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141ed46e0
namespace ns_hkRefPtr_hkbEventRangeDataArray_dtor {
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
}   // namespace ns_hkRefPtr_hkbEventRangeDataArray_dtor

// @f4 0x141ed4740
namespace ns_hkbEventsFromRangeModifier_operator_new {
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

void hkbEventsFromRangeModifier_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkbEventsFromRangeModifier_operator_new

// @f4 0x141ed4770
namespace ns_hkbEventsFromRangeModifier_operator_delete {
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

void hkbEventsFromRangeModifier_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbEventsFromRangeModifier_operator_delete

// @f4 0x141ed4910
namespace ns_hkbEventRangeData_operator_assign {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    unsigned char m18; // +0x18
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    unsigned char m18; // +0x18
};

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void* hkbEventRangeData_operator_assign(Object2* apArg1, Object* apArg2)
{
    apArg1->m0 = apArg2->m0;
    apArg1->m8 = apArg2->m8;
    void* value3 = apArg2->m10;
    if (apArg2->m10 != 0)
    {
        void* value2 = apArg2->m10;
        HkAddReference(apArg2->m10);
        value3 = value2;
    }
    if (apArg1->m10 != 0)
    {
        HkRemoveReference(apArg1->m10);
    }
    apArg1->m10 = value3;
    apArg1->m18 = apArg2->m18;
    return apArg1;
}
}   // namespace ns_hkbEventRangeData_operator_assign

// @f4 0x141ed4a00
namespace ns_hkbEventsFromRangeModifier_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbEventsFromRangeModifier_dtor(void* self);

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
    hkbEventsFromRangeModifier_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x78 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbEventsFromRangeModifier_scalar_deleting_dtor

// @f4 0x141ed4a60
namespace ns_hkArrayBase_hkbEventRangeData_reserve {
struct HashSlot;
struct HashTable;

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
void hkArrayUtil_reserve(HashSlot*,void*,HashTable*,int,int);

LocalHashSlot* hkArrayBase_hkbEventRangeData_reserve(LocalHashTable* table, LocalHashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot*)slot, key, (HashTable*)table, capacity, 0x20);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkbEventRangeData_reserve

// @f4 0x141ed4ab0
namespace ns_hkArrayBase_hkBool_reserveExactly {
// src: placeholder name hkArrayBase_hkBool_reserveExactly (the real member is an hkArray method; shape and callee from local disassembly)
class hkMemoryAllocator;
struct hkResult { int res; hkResult(int r) : res(r) {} };
struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator &allocator, void *array, int numElem, int sizeElem); };
struct hkArrayStub {
    void *data; int size; int capacityAndFlags;
    hkResult hkArrayBase_hkBool_reserveExactly(hkMemoryAllocator &allocator, int numElem);
};
hkResult hkArrayStub::hkArrayBase_hkBool_reserveExactly(hkMemoryAllocator &allocator, int numElem)
{
    if ((capacityAndFlags & 0x3fffffff) < numElem)
        return hkArrayUtil::_reserve(allocator, this, numElem, 1);
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_hkBool_reserveExactly

// @f4 0x141ed4b00
namespace ns_hkArrayBase_hkBool_setSize_hkbEventsFromRangeModifier {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[1];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141ed4b00
template <>
void hkArrayBase<Elem>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArrayBase_hkBool_setSize_hkbEventsFromRangeModifier

// @f4 0x141ed4da0
namespace ns_hkArray_hkBool_hkContainerHeapAllocator_reserveExactly {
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
    void clear() { m_size = 0; }
    static __forceinline void destruct(T* p, int n) {
        for (int64_t i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    void clearAndDeallocate();
    hkResult reserveExactly(int n);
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
class hkBool { public: char m_bool; };

// src: PC_PDB_2019 0x141ed4da0
template <>
hkResult hkArray<hkBool, hkContainerHeapAllocator>::reserveExactly(int n) {
    if (this->getCapacity() < n)
        return hkArrayUtil::_reserve(hkContainerHeapAllocator::get(), this, n, sizeof(hkBool));
    return hkResult(0);
}
}   // namespace ns_hkArray_hkBool_hkContainerHeapAllocator_reserveExactly

// @f4 0x141ed4df0
namespace ns_hkArray_hkBool_hkContainerHeapAllocator_setSize_hkbEventsFromRangeModifier {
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
    uint8_t unk00[1];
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

// src: PC_PDB_2019 0x141ed4df0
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
}   // namespace ns_hkArray_hkBool_hkContainerHeapAllocator_setSize_hkbEventsFromRangeModifier
