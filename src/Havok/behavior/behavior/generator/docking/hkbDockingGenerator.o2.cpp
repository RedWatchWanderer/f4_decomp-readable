// Functions of Havok/behavior/behavior/generator/docking/hkbDockingGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <new>

// @f4 0x141ecfa20
namespace ns_hkbDockingGenerator_activate {
extern float HK_INTERVAL_UNINITALIZED_2;     // HK_INTERVAL_UNINITALIZED

class hkbContext;

class hkbGenerator_Base
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    char pad08[0xc0 - 0x8];
};

// src: RTTI
class hkbDockingGenerator : public hkbGenerator_Base
{
public:
    virtual void activate(const hkbContext& context);

    int m_intervalStart;                // 0xc0
    int m_intervalEnd;                  // 0xc4
    float m_localTime;                  // 0xc8
    float m_previousLocalTime;          // 0xcc
    float m_intervalStartLocalTime;     // 0xd0
    float m_intervalEndLocalTime;       // 0xd4
};

// src: PC_PDB_2019 0x141ecfa20
void hkbDockingGenerator::activate(const hkbContext& context)
{
    m_localTime = 0.0f;
    m_previousLocalTime = 0.0f;
    m_intervalStartLocalTime = HK_INTERVAL_UNINITALIZED_2;
    m_intervalEndLocalTime = HK_INTERVAL_UNINITALIZED_2;
}
}   // namespace ns_hkbDockingGenerator_activate

// @f4 0x141ecfac0
namespace ns_hkbDockingGenerator_getMaxNumChildren {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int hkbDockingGenerator_getMaxNumChildren()
{
    return 1;
}
}   // namespace ns_hkbDockingGenerator_getMaxNumChildren

// @f4 0x141ecfad0
namespace ns_hkbDockingGenerator_getChildren {
extern "C" {
extern void* hkContainerHeapAllocator_s_alloc;
void __fastcall hkArrayUtil_reserve(void* result, void* alloc, void* arr, int reqCap, int elemSize);
}

struct ChildInfo {
    void* m_node;
    void* m_propertyBag;
    uint16_t m_flags;
    uint8_t m_syncToParent;
    uint8_t m_ignoreEvents;
    uint32_t pad14;
    ChildInfo() : m_node(0), m_propertyBag(0), m_flags(0), m_syncToParent(0), m_ignoreEvents(0) {}
};

__forceinline void construct(ChildInfo* p, int n) {
    for (int i = 0; i < n; ++i) {
        new (&p[i]) ChildInfo();
    }
}

struct ChildInfoArray {
    ChildInfo* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline void setSize(int n) {
        int cap = m_capacityAndFlags & 0x3fffffff;
        if (cap < n) {
            int cap2 = cap + cap;
            int newCap = (cap2 > n) ? cap2 : n;
            int res;
            hkArrayUtil_reserve(&res, &hkContainerHeapAllocator_s_alloc, this, newCap, (int)sizeof(ChildInfo));
        }
        construct(m_data + m_size, n - m_size);
        m_size = n;
    }
};

struct ChildrenInfo {
    ChildInfoArray* m_childInfos;
};

struct Node {
    uint8_t pad00[0xb8];
    void* m_child;

    void getChildren(int flags, ChildrenInfo& childrenInfo);
};

// Populates the child info list with the node's single child generator.
// src: PC_PDB_2019 0x141ecfad0
void Node::getChildren(int flags, ChildrenInfo& childrenInfo) {
    if (m_child != 0) {
        childrenInfo.m_childInfos->setSize(1);
        childrenInfo.m_childInfos->m_data[0].m_node = m_child;
        if (flags & 1) {
            childrenInfo.m_childInfos->m_data[0].m_syncToParent = 1;
        }
    }
}
}   // namespace ns_hkbDockingGenerator_getChildren

// @f4 0x141ecfbc0
namespace ns_hkbDockingGenerator_isValid {
extern float real_3a83126f;
extern const char string_2329[];
extern const char string_2330[];
extern const char string_2331[];

struct GeneratorData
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
    float position[3];
    float unk9c;
    float rotation[4];
    uint64_t unkB0;
    void* childGenerator;
};

void hkStringPtr_operator_assign_char(void* context, const char* message);
int hkQuaternionf_isOk(float* rotation, float tolerance);

bool hkbDockingGenerator_isValid(GeneratorData* data, void* unused, void* context)
{
    __m128 position = _mm_load_ps(data->position);
    if ((_mm_movemask_ps(_mm_cmpord_ps(position, position)) & 7) != 7) {
        hkStringPtr_operator_assign_char(context, string_2329);
        return false;
    }

    if (!hkQuaternionf_isOk(data->rotation, real_3a83126f)) {
        hkStringPtr_operator_assign_char(context, string_2330);
        return false;
    }

    if (data->childGenerator == 0) {
        hkStringPtr_operator_assign_char(context, string_2331);
        return false;
    }

    return true;
}
}   // namespace ns_hkbDockingGenerator_isValid

// @f4 0x141ecfc70
namespace ns_hkbDockingGenerator_cloneNode {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbDockingGenerator_ctor_hkbDockingGenerator(uint64_t, uint64_t);

void hkbDockingGenerator_cloneNode(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0xe0));
  if (value1 == 0) {
    return;
  }
  hkbDockingGenerator_ctor_hkbDockingGenerator((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace ns_hkbDockingGenerator_cloneNode
