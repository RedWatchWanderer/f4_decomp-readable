// Functions of Havok/behavior/behavior/sequence/hkbSequence in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <intrin.h>
#include "havok_base.h"
#include <stdint.h>

// @f4 0x1419cd0c0
namespace ns_hkbSequence_ctor {
// src: PC_PDB_2019 0x1419cd0c0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

enum hkbNodeType {};

class hkbNode
{
public:
    hkbNode(hkbNodeType);
    virtual ~hkbNode();
    uint8_t pad08[0x48];
};

class hkbModifier : public hkbNode
{
public:
    hkbModifier(hkbNodeType c0) : hkbNode(c0), unk50((uint8_t)0x1) {}

    uint8_t unk50;   // 50
    uint8_t pad51[0x7];
};

struct hkArray_hkbEventSequencedData_hkContainerHeapAll_65c5
{
    hkArray_hkbEventSequencedData_hkContainerHeapAll_65c5() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_hkbRealVariableSequencedData_hkContainer_5e13
{
    hkArray_hkbRealVariableSequencedData_hkContainer_5e13() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_hkbBoolVariableSequencedData_hkContainer_3b82
{
    hkArray_hkbBoolVariableSequencedData_hkContainer_3b82() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_hkbIntVariableSequencedData_hkContainerH_a72
{
    hkArray_hkbIntVariableSequencedData_hkContainerH_a72() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkRefPtr_hkbSequenceStringData
{
    hkRefPtr_hkbSequenceStringData() : unk00(0) {}

    uint64_t unk00;   // 00
};

struct hkRefPtr_hkbSymbolIdMap
{
    hkRefPtr_hkbSymbolIdMap() : unk00(0) {}

    uint64_t unk00;   // 00
};

struct hkRefPtr_hkbSymbolIdMap_B0
{
    hkRefPtr_hkbSymbolIdMap_B0() : unk00(0) {}

    uint64_t unk00;   // 00
};

struct hkArray_int_hkContainerHeapAllocator
{
    hkArray_int_hkContainerHeapAllocator() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_int_hkContainerHeapAllocator_C8
{
    hkArray_int_hkContainerHeapAllocator_C8() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_int_hkContainerHeapAllocator_D8
{
    hkArray_int_hkContainerHeapAllocator_D8() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_int_hkContainerHeapAllocator_E8
{
    hkArray_int_hkContainerHeapAllocator_E8() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkBool
{
    hkBool() : unk00(0) {}

    uint8_t unk00;   // 00
    uint8_t pad01[0x3];
};

class hkbSequence : public hkbModifier
{
public:
    hkbSequence();

    hkArray_hkbEventSequencedData_hkContainerHeapAll_65c5 m_eventSequencedData;   // 58 hkArray<hkbEventSequencedData *,hkContainerHeapAllocator>
    hkArray_hkbRealVariableSequencedData_hkContainer_5e13 m_realVariableSequencedData;   // 68 hkArray<hkbRealVariableSequencedData *,hkContainerHeapAllocator>
    hkArray_hkbBoolVariableSequencedData_hkContainer_3b82 m_boolVariableSequencedData;   // 78 hkArray<hkbBoolVariableSequencedData *,hkContainerHeapAllocator>
    hkArray_hkbIntVariableSequencedData_hkContainerH_a72 m_intVariableSequencedData;   // 88 hkArray<hkbIntVariableSequencedData *,hkContainerHeapAllocator>
    int m_enableEventId;   // 98
    int m_disableEventId;   // 9C
    hkRefPtr_hkbSequenceStringData m_stringData;   // A0 hkRefPtr<hkbSequenceStringData>
    hkRefPtr_hkbSymbolIdMap m_variableIdMap;   // A8 hkRefPtr<hkbSymbolIdMap>
    hkRefPtr_hkbSymbolIdMap_B0 m_eventIdMap;   // B0 hkRefPtr<hkbSymbolIdMap>
    hkArray_int_hkContainerHeapAllocator m_nextSampleEvents;   // B8 hkArray<int,hkContainerHeapAllocator>
    hkArray_int_hkContainerHeapAllocator_C8 m_nextSampleReals;   // C8 hkArray<int,hkContainerHeapAllocator>
    hkArray_int_hkContainerHeapAllocator_D8 m_nextSampleBools;   // D8 hkArray<int,hkContainerHeapAllocator>
    hkArray_int_hkContainerHeapAllocator_E8 m_nextSampleInts;   // E8 hkArray<int,hkContainerHeapAllocator>
    float m_time;   // F8
    hkBool m_isEnabled;   // FC hkBool
};

hkbSequence::hkbSequence()
    : hkbModifier((hkbNodeType)0x62), m_eventSequencedData(), m_realVariableSequencedData(), m_boolVariableSequencedData(), m_intVariableSequencedData(), m_enableEventId((int)0xffffffff), m_disableEventId((int)0xffffffff), m_stringData(), m_variableIdMap(), m_eventIdMap(), m_nextSampleEvents(), m_nextSampleReals(), m_nextSampleBools(), m_nextSampleInts(), m_time(0.0f), m_isEnabled()
{
}
}   // namespace ns_hkbSequence_ctor

// @f4 0x1419cda90
namespace ns_hkbSequence_activate {
class hkbContext;
class hkbBindable : public hkReferencedObject {
    class hkbVariableBindingSet* m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached, m_hasEnableChanged;
};
class hkbNode : public hkbBindable {
    hkUint64 m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkInt8 m_cloneState;
    hkUint8 m_type;
    class hkbNodeInfo* m_nodeInfo;
};
class hkbModifier : public hkbNode {
    hkBool m_enable, m_padModifier[3];
};
class hkbSequence : public hkbModifier {
    hkArray<class hkbEventSequencedData*> m_eventSequencedData;
    hkArray<class hkbRealVariableSequencedData*> m_realVariableSequencedData;
    hkArray<class hkbBoolVariableSequencedData*> m_boolVariableSequencedData;
    hkArray<class hkbIntVariableSequencedData*> m_intVariableSequencedData;
    int m_enableEventId, m_disableEventId;
    class hkbSequenceStringData* m_stringData;
    class hkbSymbolIdMap *m_variableIdMap, *m_eventIdMap;
    hkArray<int> m_nextSampleEvents, m_nextSampleReals, m_nextSampleBools, m_nextSampleInts;
    float m_time;
    hkBool m_isEnabled;
public:
    virtual void activate(const hkbContext& context);
};

// src: PC_PDB_2019 0x1419cda90
void hkbSequence::activate(const hkbContext& context)
{
    m_time = 0.0f;
    m_isEnabled = m_enableEventId == -1;
    {
        const int count = m_eventSequencedData.getSize();
        m_nextSampleEvents.reserveExactly(count);
        m_nextSampleEvents.setSize(count);
        hkString::memSet4(m_nextSampleEvents.begin(), 0, count);
    }
    {
        const int count = m_realVariableSequencedData.getSize();
        m_nextSampleReals.reserveExactly(count);
        m_nextSampleReals.setSize(count);
        hkString::memSet4(m_nextSampleReals.begin(), 0, count);
    }
    {
        const int count = m_boolVariableSequencedData.getSize();
        m_nextSampleBools.reserveExactly(count);
        m_nextSampleBools.setSize(count);
        hkString::memSet4(m_nextSampleBools.begin(), 0, count);
    }
    {
        const int count = m_intVariableSequencedData.getSize();
        m_nextSampleInts.reserveExactly(count);
        m_nextSampleInts.setSize(count);
        hkString::memSet4(m_nextSampleInts.begin(), 0, count);
    }
}
}   // namespace ns_hkbSequence_activate

// @f4 0x1419cdcd0
namespace ns_hkbSequence_handleEvent {
// src: PC_PDB_2019 0x1419cdcd0

class hkbContext;
class hkbSymbolIdMap
{
public:
    virtual ~hkbSymbolIdMap();
    virtual void __first_virtual_table_function__();
    virtual void unk10();
    virtual void deleteThisReferencedObject();
    virtual int getExternal(int) const;
    virtual int getInternal(int) const;
};

class hkbEventBase
{
public:
    int m_id;
    char m_pad04[12];
};

class hkbEvent : public hkbEventBase
{
public:
    void* m_sender;
};

class hkbSequence
{
public:
    virtual ~hkbSequence();
    virtual void handleEvent(hkbContext const& context, hkbEvent e);

    char m_pad08[0x90];
    int m_enableEventId;
    int m_disableEventId;
    char m_padA0[0x10];
    hkbSymbolIdMap* m_eventIdMap;
    char m_padB8[0x40];
    float m_time;
    bool m_isEnabled;
    char m_padFD[3];
};

void hkbSequence::handleEvent(hkbContext const& context, hkbEvent e)
{
    int eventId = m_eventIdMap ? m_eventIdMap->getInternal(e.m_id) : e.m_id;

    if (!m_isEnabled && m_enableEventId == eventId)
    {
        m_isEnabled = true;
        m_time = 0.0f;
    }
    else if (m_isEnabled && m_disableEventId == eventId)
    {
        m_isEnabled = false;
    }
}
}   // namespace ns_hkbSequence_handleEvent

// @f4 0x1419cdd40
namespace ns_hkbSequence_update {
struct SequenceEvent {
  virtual void reserved0() = 0;
  virtual void reserved1() = 0;
  virtual void reserved2() = 0;
  virtual void reserved3() = 0;
  virtual void update(int64_t *seq, int64_t *evt, float time, int64_t name, uint64_t a5, uint64_t a6, uint64_t a7) = 0;
};

void hkbSequence_update(int64_t argument1,int64_t *argument2,float argument3)
{
  int64_t *value1;
  int value2;
  int64_t value3;
  int value4;
  int64_t value5;

  if (*(char *)(argument1 + 0xfc) != '\0') {
    value3 = argument2[4];
    if (value3 == 0) {
      value3 = *(int64_t *)(*argument2 + 0xb8);
    }
    value4 = 0;
    value2 = 0;
    *(float *)(argument1 + 0xf8) = argument3 + *(float *)(argument1 + 0xf8);
    if (0 < *(int *)(argument1 + 0x60)) {
      value5 = 0;
      do {
        value1 = *(int64_t **)(value5 + *(int64_t *)(argument1 + 0x58));
        ((SequenceEvent *)value1)->update((int64_t *)argument1, argument2, *(float *)(argument1 + 0xf8), value3, *(uint64_t *)(argument1 + 0xa8), *(uint64_t *)(argument1 + 0xb0), (uint64_t)(*(int64_t *)(argument1 + 0xb8) + (int64_t)value2 * 4));
        value2 = value2 + 1;
        value5 = value5 + 8;
      } while (value2 < *(int *)(argument1 + 0x60));
    }
    value2 = 0;
    if (0 < *(int *)(argument1 + 0x70)) {
      value5 = 0;
      do {
        value1 = *(int64_t **)(value5 + *(int64_t *)(argument1 + 0x68));
        ((SequenceEvent *)value1)->update((int64_t *)argument1, argument2, *(float *)(argument1 + 0xf8), value3, *(uint64_t *)(argument1 + 0xa8), *(uint64_t *)(argument1 + 0xb0), (uint64_t)(*(int64_t *)(argument1 + 200) + (int64_t)value2 * 4));
        value2 = value2 + 1;
        value5 = value5 + 8;
      } while (value2 < *(int *)(argument1 + 0x70));
    }
    value2 = 0;
    if (0 < *(int *)(argument1 + 0x80)) {
      value5 = 0;
      do {
        value1 = *(int64_t **)(value5 + *(int64_t *)(argument1 + 0x78));
        ((SequenceEvent *)value1)->update((int64_t *)argument1, argument2, *(float *)(argument1 + 0xf8), value3, *(uint64_t *)(argument1 + 0xa8), *(uint64_t *)(argument1 + 0xb0), (uint64_t)(*(int64_t *)(argument1 + 0xd8) + (int64_t)value2 * 4));
        value2 = value2 + 1;
        value5 = value5 + 8;
      } while (value2 < *(int *)(argument1 + 0x80));
    }
    if (0 < *(int *)(argument1 + 0x90)) {
      value5 = 0;
      do {
        value1 = *(int64_t **)(value5 + *(int64_t *)(argument1 + 0x88));
        ((SequenceEvent *)value1)->update((int64_t *)argument1, argument2, *(float *)(argument1 + 0xf8), value3, *(uint64_t *)(argument1 + 0xa8), *(uint64_t *)(argument1 + 0xb0), (uint64_t)(*(int64_t *)(argument1 + 0xe8) + (int64_t)value4 * 4));
        value4 = value4 + 1;
        value5 = value5 + 8;
      } while (value4 < *(int *)(argument1 + 0x90));
    }
  }
  return;
}
}   // namespace ns_hkbSequence_update

// @f4 0x1419cdf70
namespace ns_hkbSequence_cloneNode {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbSequence_ctor(uint64_t, uint64_t);

void hkbSequence_cloneNode(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x100));
  if (value1 == 0) {
    return;
  }
  hkbSequence_ctor((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace ns_hkbSequence_cloneNode

// @f4 0x1419cdfc0
namespace ns_hkbSequence_ctor_hkFinishLoadedObjectFlag {
class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

struct hkContainerHeapAllocator;

template <typename T, typename ALLOCATOR>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray(hkFinishLoadedObjectFlag flag)
        : m_data(nullptr)
        , m_size(0)
        , m_capacityAndFlags(0x80000000)
    {
    }
};

struct hkbSymbolIdMap;

template <typename T>
struct hkRefPtr
{
    T* m_pointer;

    hkRefPtr(hkFinishLoadedObjectFlag flag)
        : m_pointer(nullptr)
    {
    }
};

class hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag);
    virtual ~hkbNode();

    unsigned char m_padding08_43[0x43 - 0x08];
    unsigned char m_flagsByte;
    unsigned char m_padding44_58[0x58 - 0x44];
};

class hkbSequence : public hkbNode
{
public:
    hkbSequence(hkFinishLoadedObjectFlag flag);

    unsigned char m_padding58_A8[0xa8 - 0x58];
    hkRefPtr<hkbSymbolIdMap> m_variableIdMap;
    hkRefPtr<hkbSymbolIdMap> m_eventIdMap;
    hkArray<int, hkContainerHeapAllocator> m_nextSampleEvents;
    hkArray<int, hkContainerHeapAllocator> m_nextSampleReals;
    hkArray<int, hkContainerHeapAllocator> m_nextSampleBools;
    hkArray<int, hkContainerHeapAllocator> m_nextSampleInts;
};

// src: PC_PDB_2019 0x1419cdfc0
hkbSequence::hkbSequence(hkFinishLoadedObjectFlag flag)
    : hkbNode(flag)
    , m_variableIdMap(flag)
    , m_eventIdMap(flag)
    , m_nextSampleEvents(flag)
    , m_nextSampleReals(flag)
    , m_nextSampleBools(flag)
    , m_nextSampleInts(flag)
{
    if (flag.m_finishing)
    {
        m_flagsByte = 0x62;
    }
}
}   // namespace ns_hkbSequence_ctor_hkFinishLoadedObjectFlag

// @f4 0x1419ce340
namespace ns_hkbModifier_ctor_hkbSequence {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    unsigned char m50; // +0x50
};

struct Object2
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
};

extern unsigned char hkbModifier_vftable[];
void hkbNode_ctor(void*, void*);

void* hkbModifier_ctor_hkbSequence(Object* apArg1, Object2* apArg2)
{
    hkbNode_ctor(apArg1, apArg2);
    apArg1->m0 = hkbModifier_vftable;
    apArg1->m50 = apArg2->m50;
    return apArg1;
}
}   // namespace ns_hkbModifier_ctor_hkbSequence

// @f4 0x1419ce380
namespace ns_hkbModifier_ctor_hkFinishLoadedObjectFlag {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkbModifier_vftable[];
void hkbNode_ctor_hkFinishLoadedObjectFlag(void*);

void* hkbModifier_ctor_hkFinishLoadedObjectFlag(Object* apArg1)
{
    hkbNode_ctor_hkFinishLoadedObjectFlag(apArg1);
    apArg1->m0 = hkbModifier_vftable;
    return apArg1;
}
}   // namespace ns_hkbModifier_ctor_hkFinishLoadedObjectFlag

// @f4 0x1419ce3b0
namespace ns_hkbModifier_ctor_hkbNodeType {
// src: PC_PDB_2019 0x1419ce3b0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

enum hkbNodeType : int;

class hkbNode
{
public:
    hkbNode(hkbNodeType);
    virtual ~hkbNode();
    uint8_t pad08[0x48];
};

struct hkBool
{
    hkBool() : unk00((uint8_t)0x1) {}

    uint8_t unk00;   // 00
};

class hkbModifier : public hkbNode
{
public:
    hkbModifier(hkbNodeType);

    hkBool m_enable;   // 50 hkBool
    uint8_t m_padModifier[0x7];   // 51 hkBool[3B]
};

hkbModifier::hkbModifier(hkbNodeType nodeType)
    : hkbNode(nodeType), m_enable()
{
}
}   // namespace ns_hkbModifier_ctor_hkbNodeType

// @f4 0x1419ce3e0
namespace ns_hkArray_hkbBoolVariableSequencedData_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1419ce3e0)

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
}   // namespace ns_hkArray_hkbBoolVariableSequencedData_hkContainerHeapAllocator_dtor

// @f4 0x1419ce440
namespace ns_hkArray_hkbEventSequencedData_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1419ce440)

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
}   // namespace ns_hkArray_hkbEventSequencedData_hkContainerHeapAllocator_dtor

// @f4 0x1419ce4a0
namespace ns_hkArray_hkbIntVariableSequencedData_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1419ce4a0)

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
}   // namespace ns_hkArray_hkbIntVariableSequencedData_hkContainerHeapAllocator_dtor

// @f4 0x1419ce500
namespace ns_hkArray_hkbRealVariableSequencedData_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1419ce500)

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
}   // namespace ns_hkArray_hkbRealVariableSequencedData_hkContainerHeapAllocator_dtor

// @f4 0x1419ce5a0
namespace ns_hkRefPtr_hkbSequenceStringData_dtor {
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
}   // namespace ns_hkRefPtr_hkbSequenceStringData_dtor

// @f4 0x1419ce610
namespace ns_hkbSequence_operator_new {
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

void hkbSequence_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkbSequence_operator_new

// @f4 0x1419ce640
namespace ns_hkbModifier_operator_delete {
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

void hkbModifier_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbModifier_operator_delete

// @f4 0x1419ce690
namespace ns_hkbSequence_operator_delete {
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

void hkbSequence_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbSequence_operator_delete

// @f4 0x1419ce760
namespace ns_hkbModifier_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbNode_dtor(void* self);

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
    hkbNode_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x58 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbModifier_scalar_deleting_dtor

// @f4 0x1419ce7c0
namespace ns_hkbSequence_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbSequence_dtor(void* self);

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
    hkbSequence_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x100 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbSequence_scalar_deleting_dtor

// @f4 0x1419ce820
namespace ns_hkArrayBase_hkbBoolVariableSequencedData_clearAndDeallocate {
// addr: 0x141505ed0
// src: reasoned name

class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkArrayBase_hkbBoolVariableSequencedData_clearAndDeallocate(ValueBuffer* buffer, Allocator* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_hkbBoolVariableSequencedData_clearAndDeallocate

// @f4 0x1419ce880
namespace ns_hkArrayBase_hkbEventSequencedData_clearAndDeallocate {
// addr: 0x141505ed0
// src: reasoned name

class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkArrayBase_hkbEventSequencedData_clearAndDeallocate(ValueBuffer* buffer, Allocator* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_hkbEventSequencedData_clearAndDeallocate

// @f4 0x1419ce8e0
namespace ns_hkArrayBase_hkbIntVariableSequencedData_clearAndDeallocate {
// addr: 0x141505ed0
// src: reasoned name

class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkArrayBase_hkbIntVariableSequencedData_clearAndDeallocate(ValueBuffer* buffer, Allocator* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_hkbIntVariableSequencedData_clearAndDeallocate

// @f4 0x1419ce940
namespace ns_hkArrayBase_hkbRealVariableSequencedData_clearAndDeallocate {
// addr: 0x141505ed0
// src: reasoned name

class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkArrayBase_hkbRealVariableSequencedData_clearAndDeallocate(ValueBuffer* buffer, Allocator* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_hkbRealVariableSequencedData_clearAndDeallocate

// @f4 0x1419ce9a0
namespace ns_hkArrayBase_hkbBoolVariableSequencedData_pushBack {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

class hkbBoolVariableSequencedData;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x1419ce9a0
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkbBoolVariableSequencedData*>::_pushBack(hkMemoryAllocator& alloc, hkbBoolVariableSequencedData* const& t);
}   // namespace ns_hkArrayBase_hkbBoolVariableSequencedData_pushBack

// @f4 0x1419ce9f0
namespace ns_hkArrayBase_hkbEventSequencedData_pushBack {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

class hkbEventSequencedData;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x1419ce9f0
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkbEventSequencedData*>::_pushBack(hkMemoryAllocator& alloc, hkbEventSequencedData* const& t);
}   // namespace ns_hkArrayBase_hkbEventSequencedData_pushBack

// @f4 0x1419cea40
namespace ns_hkArrayBase_hkbIntVariableSequencedData_pushBack {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

class hkbIntVariableSequencedData;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x1419cea40
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkbIntVariableSequencedData*>::_pushBack(hkMemoryAllocator& alloc, hkbIntVariableSequencedData* const& t);
}   // namespace ns_hkArrayBase_hkbIntVariableSequencedData_pushBack

// @f4 0x1419cea90
namespace ns_hkArrayBase_hkbRealVariableSequencedData_pushBack {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

class hkbRealVariableSequencedData;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x1419cea90
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkbRealVariableSequencedData*>::_pushBack(hkMemoryAllocator& alloc, hkbRealVariableSequencedData* const& t);
}   // namespace ns_hkArrayBase_hkbRealVariableSequencedData_pushBack

// @f4 0x1419ceb20
namespace ns_hkArray_clearAndDeallocate_hkbBoolVariableSequencedData_hkContainerHeapAllocator {
// src: PC_PDB_2019 0x140060630 (twin 0x1419ceb20)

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
}   // namespace ns_hkArray_clearAndDeallocate_hkbBoolVariableSequencedData_hkContainerHeapAllocator

// @f4 0x1419ceb80
namespace ns_hkArray_clearAndDeallocate_hkbEventSequencedData_hkContainerHeapAllocator {
// src: PC_PDB_2019 0x140060630 (twin 0x1419ceb80)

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
}   // namespace ns_hkArray_clearAndDeallocate_hkbEventSequencedData_hkContainerHeapAllocator

// @f4 0x1419cebe0
namespace ns_hkArray_clearAndDeallocate_hkbIntVariableSequencedData_hkContainerHeapAllocator {
// src: PC_PDB_2019 0x140060630 (twin 0x1419cebe0)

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
}   // namespace ns_hkArray_clearAndDeallocate_hkbIntVariableSequencedData_hkContainerHeapAllocator

// @f4 0x1419cec40
namespace ns_hkArray_clearAndDeallocate_hkbRealVariableSequencedData_hkContainerHeapAllocator {
// src: PC_PDB_2019 0x140060630 (twin 0x1419cec40)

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
}   // namespace ns_hkArray_clearAndDeallocate_hkbRealVariableSequencedData_hkContainerHeapAllocator

// @f4 0x1419ced20
namespace ns_initArray {
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

// src: PC_PDB_2019 0x1419ced20
void initArray(hkArray<int, hkContainerHeapAllocator>& a, int size)
{
    a._reserveExactly(hkContainerHeapAllocator_s_alloc, size);
    a._setSize(hkContainerHeapAllocator_s_alloc, size);
    hkString::memSet4(a.begin(), 0, size);
}
}   // namespace ns_initArray

// @f4 0x1419cedb0
namespace ns_hkbModifier_modify {
class hkbContext;
class hkbGeneratorOutput;

class hkbModifier {
public:
    uint8_t m_pad08[0x28];
    uint64_t m_flags;

    virtual void modify(hkbContext const& context, hkbGeneratorOutput& inOut);
};

// src: PC_PDB_2019 0x1419cedb0
void hkbModifier::modify(hkbContext const&, hkbGeneratorOutput&) {
    m_flags |= 2;
}
}   // namespace ns_hkbModifier_modify

// @f4 0x1419cedc0
namespace ns_hkbModifier_modifyPartitionInfo {
class hkbContext;
class hkbGeneratorOutput;

// src: PC_PDB_2019 (hkbModifier), 88 bytes
class hkbModifier {
public:
    virtual void predictiveModify(const hkbContext& context, hkbGeneratorOutput& inOut, float timeOffset);
};

// The base modifier does nothing predictively.
// src: PC_PDB_2019 0x1419cedc0
void hkbModifier::predictiveModify(const hkbContext& context, hkbGeneratorOutput& inOut, float timeOffset)
{
}
}   // namespace ns_hkbModifier_modifyPartitionInfo

// @f4 0x1419cedd0
namespace ns_hkbModifier_modifySyncInfo {
class hkbContext;
class hkbGeneratorSyncInfo;

// src: PC_PDB_2019 (hkbModifier), 88 bytes
class hkbModifier {
public:
    virtual void modifySyncInfo(const hkbContext& context, hkbGeneratorSyncInfo& syncInfo);
};

// The base modifier leaves the sync info untouched.
// src: PC_PDB_2019 0x1419cedd0
void hkbModifier::modifySyncInfo(const hkbContext& context, hkbGeneratorSyncInfo& syncInfo)
{
}
}   // namespace ns_hkbModifier_modifySyncInfo

// @f4 0x1419cede0
namespace ns_hkbModifier_predictiveModify {
// The duplicate entry of hkbModifier::predictiveModify: the real decorated name
// belongs to 0x1419cedc0, so this copy keeps its own name.
// src: PC_PDB_2019 0x1419cede0
extern "C" void hkbModifier_predictiveModify()
{
}
}   // namespace ns_hkbModifier_predictiveModify

// @f4 0x1419cedf0
namespace ns_hkArray_hkbBoolVariableSequencedData_hkContainerHeapAllocator_pushBack {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_hkbBoolVariableSequencedData_hkContainerHeapAllocator_pushBack

// @f4 0x1419cee50
namespace ns_hkArray_hkbEventSequencedData_hkContainerHeapAllocator_pushBack {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_hkbEventSequencedData_hkContainerHeapAllocator_pushBack

// @f4 0x1419ceeb0
namespace ns_hkArray_hkbIntVariableSequencedData_hkContainerHeapAllocator_pushBack {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_hkbIntVariableSequencedData_hkContainerHeapAllocator_pushBack

// @f4 0x1419cef10
namespace ns_hkArray_hkbRealVariableSequencedData_hkContainerHeapAllocator_pushBack {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_hkbRealVariableSequencedData_hkContainerHeapAllocator_pushBack
