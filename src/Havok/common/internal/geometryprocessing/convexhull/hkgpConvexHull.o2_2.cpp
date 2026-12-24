// Functions of Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <cstdint>
#include <emmintrin.h>

// @f4 0x141811850
namespace ns_hkgpConvexHull_BuildConfig_ctor {
// src: PC_PDB_2019 0x141811850 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

struct hkBool
{
    hkBool() : unk00(0) {}

    uint8_t unk00;   // 00
};

struct hkBool_01
{
    hkBool_01() : unk00(0) {}

    uint8_t unk00;   // 00
    uint8_t pad01[0x2];
};

struct hkBool_08
{
    hkBool_08() : unk00(0) {}

    uint8_t unk00;   // 00
};

struct hkBool_09
{
    hkBool_09() : unk00((uint8_t)0x1) {}

    uint8_t unk00;   // 00
};

struct hkBool_0A
{
    hkBool_0A() : unk00(0) {}

    uint8_t unk00;   // 00
};

struct hkBool_0B
{
    hkBool_0B() : unk00((uint8_t)0x1) {}

    uint8_t unk00;   // 00
};

struct hkBool_0C
{
    hkBool_0C() : unk00(0) {}

    uint8_t unk00;   // 00
};

struct hkBool_0D
{
    hkBool_0D() : unk00(0) {}

    uint8_t unk00;   // 00
};

struct hkBool_0E
{
    hkBool_0E() : unk00(0) {}

    uint8_t unk00;   // 00
    uint8_t pad01[0x1];
};

namespace hkgpConvexHull {
class BuildConfig
{
public:
    BuildConfig();

    hkBool m_allowLowerDimensions;   // 00 hkBool
    hkBool_01 m_alwaysComputeProjectionPlane;   // 01 hkBool
    float m_minCosAngle;   // 04
    hkBool_08 m_setSourceIndices;   // 08 hkBool
    hkBool_09 m_buildIndices;   // 09 hkBool
    hkBool_0A m_buildMassProperties;   // 0A hkBool
    hkBool_0B m_sortInputs;   // 0B hkBool
    hkBool_0C m_internalInputs;   // 0C hkBool
    hkBool_0D m_checkForDegeneratedMassProperties;   // 0D hkBool
    hkBool_0E m_ensurePlaneEnclosing;   // 0E hkBool
};
}


hkgpConvexHull::BuildConfig::BuildConfig()
    : m_allowLowerDimensions(), m_alwaysComputeProjectionPlane(), m_minCosAngle(0.999989986f), m_setSourceIndices(), m_buildIndices(), m_buildMassProperties(), m_sortInputs(), m_internalInputs(), m_checkForDegeneratedMassProperties(), m_ensurePlaneEnclosing()
{
}
}   // namespace ns_hkgpConvexHull_BuildConfig_ctor

// @f4 0x141811880
namespace ns_hkgpConvexHull_SimplifyConfig_ctor {
struct Object;

struct Object
{
    unsigned int m0; // +0x0
    unsigned char m4; // +0x4
    uint8_t pad5[0x3];
    void* m8; // +0x8
    unsigned short m10; // +0x10
};


Object* hkgpConvexHull_SimplifyConfig_ctor(Object* apArg1)
{
    apArg1->m0 = 0xffffffff;
    apArg1->m4 = 1;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace ns_hkgpConvexHull_SimplifyConfig_ctor

// @f4 0x1418118a0
namespace ns_hkgpConvexHull_AbsoluteScaleConfig_ctor {
// src: PC_PDB_2019 0x1418118a0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

namespace hkgpConvexHull {
class AbsoluteScaleConfig
{
public:
    AbsoluteScaleConfig();

    struct { uint32_t unk00; } m_method;   // 00 hkgpConvexHull::AbsoluteScaleConfig::Method
    float m_minComDistance;   // 04
    float m_featurePreservationFactor;   // 08
};
}


hkgpConvexHull::AbsoluteScaleConfig::AbsoluteScaleConfig()
{
    m_method.unk00 = (uint32_t)0x1;
    m_minComDistance = 9.99999975e-06f;
    m_featurePreservationFactor = 0.0f;
}
}   // namespace ns_hkgpConvexHull_AbsoluteScaleConfig_ctor

// @f4 0x1418118c0
namespace ns_hkgpConvexHull_ctor {
// src: PC_PDB_2019 0x1418118c0 (declaration types; members are read and written at byte offsets)

extern uint32_t hkMemoryRouter_s_memoryRouter;
extern uint8_t hkgpConvexHull_vftable[];
extern "C" __declspec(dllimport) uint64_t __stdcall TlsGetValue(uint32_t);
uint8_t* hkgpConvexHullImpl_ctor(uint8_t*);

uint64_t hkgpConvexHull_ctor(uint8_t* a0)
{
    uint8_t* v0;
    uint32_t t0;
    uint64_t r1;
    uint64_t t2;
    uint64_t t3;
    uint64_t r4;
    uint8_t* t5;
    uint8_t* r6;
    *(uint32_t*)(a0 + 0x8) = 0xffff0001u;
    *(uint64_t*)(a0) = (uint64_t)hkgpConvexHull_vftable;
    t0 = hkMemoryRouter_s_memoryRouter;
    r1 = TlsGetValue(t0);
    t2 = *(uint64_t*)((uint8_t*)(uint8_t*)r1 + 0x58);
    t3 = *(uint64_t*)((uint8_t*)(uint8_t*)t2);
    r4 = ((uint64_t (*)(uint64_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)t3 + 0x8))(t2, 0x1f0);
    t5 = *(uint8_t**)((uint8_t*)(uint8_t*)t3 + 0x8);
    if ((r4 != (uint64_t)0)) {
        r6 = hkgpConvexHullImpl_ctor((uint8_t*)r4);
        v0 = r6;
    } else {
        v0 = 0;
    }
    *(uint64_t*)(a0 + 0x10) = (uint64_t)v0;
    *(uint64_t*)(v0 + 0x10) = (uint64_t)a0;
    *(uint64_t*)(a0 + 0x18) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x20) = (uint64_t)0;
    return (uint64_t)a0;
}
}   // namespace ns_hkgpConvexHull_ctor

// @f4 0x141811930
namespace ns_hkgpConvexHull_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hkBaseObject_vftable[];
extern uint8_t hkgpConvexHull_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkgpConvexHull_deleteUserObject(uint64_t);
extern void hkgpConvexHullImpl_dtor(uint64_t);

void hkgpConvexHull_dtor(uint64_t *argument1)
{
  int64_t value1;
  int64_t value2;

  value1 = argument1[2];
  *argument1 = reinterpret_cast<uint64_t>(hkgpConvexHull_vftable);
  if (value1 != 0) {
    hkgpConvexHullImpl_dtor((uint64_t)(value1));
    value2 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value2 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value2 + 0x58)), (uint64_t)(value1), (uint64_t)(0x1f0));
  }
  hkgpConvexHull_deleteUserObject((uint64_t)(argument1));
  *argument1 = reinterpret_cast<uint64_t>(hkBaseObject_vftable);
  return;
}
}   // namespace ns_hkgpConvexHull_dtor

// @f4 0x1418119e0
namespace ns_hkgpConvexHull_reset {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void hkgpConvexHull_deleteUserObject(void*);
void hkgpConvexHullImpl_reset(void*, int);

void hkgpConvexHull_reset(Object* apArg1)
{
    hkgpConvexHullImpl_reset(apArg1->m10, 0);
    hkgpConvexHull_deleteUserObject(apArg1);
}
}   // namespace ns_hkgpConvexHull_reset

// @f4 0x141811a10
namespace ns_hkgpConvexHull_clone {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object;
struct Object2;
struct Object3;
struct hkgpConvexHull;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x58];
    Object2* m58; // +0x58
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1(int);
    virtual void* vf2(void*, int);
};

struct Object3
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
};

struct hkgpConvexHull
{
    Object3* clone() const;
    uint8_t pad0[0x10];
    void* m10; // +0x10
    void* m18; // +0x18
    Object6* m20; // +0x20
};

struct Object5
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

struct Object6
{
    virtual void vf0();
    virtual void* vf1();
};

extern int hkMemoryRouter_s_memoryRouter;
Object3* hkgpConvexHull_ctor(void*);
void* hkgpConvexHullImpl_dtor(void*);
Object5* hkgpConvexHullImpl_clone(void*);
extern "C" __declspec(dllimport) Object* __stdcall TlsGetValue(int);

// src: PC_PDB_2019 0x141811a10
Object3* hkgpConvexHull::clone() const
{
    Object* result = (Object*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* result2 = result->m58->vf1(0x28);
    Object3* value5;
    if (result2 != 0)
    {
        Object3* result3 = (Object3*)hkgpConvexHull_ctor(result2);
        value5 = result3;
    }
    else
    {
        value5 = 0;
    }
    void* value10 = value5->m10;
    if (value5->m10 != 0)
    {
        void* value6 = value5->m10;
        hkgpConvexHullImpl_dtor(value5->m10);
        Object* result5 = (Object*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result5->m58->vf2(value6, 0x1f0);
        value10 = value6;
    }
    value5->m10 = 0;
    Object5* result7 = (Object5*)hkgpConvexHullImpl_clone(this->m10);
    value5->m10 = result7;
    result7->m10 = value5;
    value5->m18 = this->m18;
    if (this->m20 != 0)
    {
        void* result8 = this->m20->vf1();
        value5->m20 = result8;
        return value5;
    }
    value5->m20 = 0;
    return value5;
}
}   // namespace ns_hkgpConvexHull_clone

// @f4 0x141811b10
namespace ns_hkgpConvexHull_deleteUserObject {
typedef void (*Callback2V)(uint64_t, uint64_t);

void hkgpConvexHull_deleteUserObject(int64_t argument1)
{
  uint64_t *value1;

  value1 = *(uint64_t **)(argument1 + 0x20);
  if (value1 != (uint64_t *)0x0) {
    ((Callback2V)(*(uint64_t *)*value1))((uint64_t)(value1), (uint64_t)(1));
  }
  *(uint64_t *)(argument1 + 0x20) = 0;
  return;
}
}   // namespace ns_hkgpConvexHull_deleteUserObject

// @f4 0x141811b40
namespace ns_hkgpConvexHull_build_hkVector4f_int_hkgpConvexHull_BuildConfig {
extern void hkgpConvexHullImpl_build(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void hkgpConvexHull_build_hkVector4f_int_hkgpConvexHull_BuildConfig(int64_t argument1,uint64_t argument2,uint64_t argument3,uint32_t *argument4)
{
  uint32_t *value1;

  value1 = *(uint32_t **)(argument1 + 0x10);
  *value1 = *argument4;
  value1[1] = argument4[1];
  value1[2] = argument4[2];
  value1[3] = argument4[3];
  hkgpConvexHullImpl_build((uint64_t)(*(uint64_t *)(argument1 + 0x10)), (uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(0), (uint64_t)(0));
  return;
}
}   // namespace ns_hkgpConvexHull_build_hkVector4f_int_hkgpConvexHull_BuildConfig

// @f4 0x141811b90
namespace ns_hkgpConvexHull_build_hkStridedVertices_hkgpConvexHull_BuildConfig {
struct hkStridedVertices
{
    const hkReal* m_vertices;
    int m_numVertices;
    int m_striding;
};

class hkgpConvexHull : public hkReferencedObject
{
public:
    struct BuildConfig;
    int build(const hkStridedVertices& vertices, const BuildConfig& config);
    int build(const hkVector4f* vertices, int numVertices, const BuildConfig& config);
};

// src: PC_PDB_2019 0x141811b90
int hkgpConvexHull::build(const hkStridedVertices& vertices, const BuildConfig& config)
{
    if (vertices.m_striding == sizeof(hkVector4f) && (reinterpret_cast<hkUlong>(vertices.m_vertices) & 15) == 0) {
        return build(reinterpret_cast<const hkVector4f*>(vertices.m_vertices), vertices.m_numVertices, config);
    } else {
        const hkReal* vertex = vertices.m_vertices;
        hkArrayBase<hkVector4f> positions;
        positions._setSize(hkContainerHeapAllocator::s_alloc, vertices.m_numVertices);
        for (int i = 0; i < vertices.m_numVertices; ++i) {
            positions[i].load<3, HK_IO_BYTE_ALIGNED>(vertex);
            positions[i].zeroComponent<3>();
            vertex = reinterpret_cast<const hkReal*>(reinterpret_cast<const char*>(vertex) + vertices.m_striding);
        }
        const int result = build(positions.getSize() ? positions.begin() : 0, positions.getSize(), config);
        positions._clearAndDeallocate(hkContainerHeapAllocator::s_alloc);
        return result;
    }
}
}   // namespace ns_hkgpConvexHull_build_hkStridedVertices_hkgpConvexHull_BuildConfig

// @f4 0x141811cf0
namespace ns_hkgpConvexHull_buildPlanar_hkVector4f_int_hkVector4f_hkgpConvexHull_BuildConfig {
struct Vec4
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
};

struct TargetObject
{
    Vec4 vec00;
    uint8_t unk10[0xf0];
    __m128 vec100;
};

struct RootObject
{
    uint64_t unk00;
    uint64_t unk08;
    TargetObject* target;
};

void hkgpConvexHullImpl_build(TargetObject* target, void* arg2, void* arg3, bool flag, void* extra);

void hkgpConvexHull_buildPlanar_hkVector4f_int_hkVector4f_hkgpConvexHull_BuildConfig(RootObject* root, void* arg2, void* arg3,
                   __m128* arg4, Vec4* arg5)
{
    root->target->vec00 = *arg5;
    root->target->vec100 = *arg4;
    hkgpConvexHullImpl_build(root->target, arg2, arg3, true, 0);
}
}   // namespace ns_hkgpConvexHull_buildPlanar_hkVector4f_int_hkVector4f_hkgpConvexHull_BuildConfig

// @f4 0x141826000
namespace ns_hkArrayBase_EdgeData_reserve {
struct HashSlot_141826190;
struct HashTable_141826190;

struct HashSlot_141826000
{
    uint32_t value;
};

struct HashTable_141826000
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_141826190*,void*,HashTable_141826190*,int,int);

HashSlot_141826000* hkArrayBase_EdgeData_reserve(HashTable_141826000* table, HashSlot_141826000* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_141826190*)slot, key, (HashTable_141826190*)table, capacity, 0x20);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_EdgeData_reserve

// @f4 0x141826050
namespace ns_hkArrayBase_hkgpConvexHullImpl_Vertex_reserve_hkgpConvexHull_2 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[64];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141826050
template <>
hkResult hkArrayBase<Elem>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_hkgpConvexHullImpl_Vertex_reserve_hkgpConvexHull_2

// @f4 0x1418260a0
namespace ns_hkArrayBase_VertexInfo_reserve {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[48];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1418260a0
template <>
hkResult hkArrayBase<Elem>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_VertexInfo_reserve

// @f4 0x1418260f0
namespace ns_hkArrayBase_hkArray_int_hkContainerHeapAllocator_reserve {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1418260f0
template <>
hkResult hkArrayBase<Elem>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_hkArray_int_hkContainerHeapAllocator_reserve

// @f4 0x141826140
namespace ns_hkArrayBase_hkSphere_reserve {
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
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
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
class hkSphere { public: __m128 m_pos; };

// src: PC_PDB_2019 0x141826140
template <>
hkResult hkArrayBase<hkSphere>::_reserve(hkMemoryAllocator& alloc, int n) {
    const int cap = getCapacity();
    if (cap < n) {
        int cc = (n < 2 * cap) ? 2 * cap : n;
        return hkArrayUtil::_reserve(alloc, this, cc, sizeof(hkSphere));
    }
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_hkSphere_reserve

// @f4 0x141826190
namespace ns_hkArrayBase_hkgpConvexHullImpl_SortedEdge_reserveExactly {
struct HashSlot_141826190
{
    uint32_t value;
};

struct HashTable_141826190
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot_141826190* slot, void* key, HashTable_141826190* table, int capacity, int mode);

HashSlot_141826190* hkArrayBase_hkgpConvexHullImpl_SortedEdge_reserveExactly(HashTable_141826190* table, HashSlot_141826190* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        hkArrayUtil_reserve(slot, key, table, capacity, 0x18);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkgpConvexHullImpl_SortedEdge_reserveExactly

// @f4 0x1418261e0
namespace ns_hkArrayBase_hkgpConvexHullImpl_SortedTriangle_reserveExactly {
struct HashSlot_141826190;
struct HashTable_141826190;

struct HashSlot_1418261e0
{
    uint32_t value;
};

struct HashTable_1418261e0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_141826190*,void*,HashTable_141826190*,int,int);

HashSlot_1418261e0* hkArrayBase_hkgpConvexHullImpl_SortedTriangle_reserveExactly(HashTable_1418261e0* table, HashSlot_1418261e0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
        hkArrayUtil_reserve((HashSlot_141826190*)slot, key, (HashTable_141826190*)table, capacity, 0x10);
    else
        slot->value = 0;
    return slot;
}
}   // namespace ns_hkArrayBase_hkgpConvexHullImpl_SortedTriangle_reserveExactly

// @f4 0x1418262f0
namespace ns_hkArrayBase_VertexInfo_setSize {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

struct hkResult
{
    int m_value;
};

extern hkResult hkArrayUtil_reserve(hkResult* result, hkMemoryAllocator& alloc, void* array, int minCapacity, int elementSize);

extern __m128 g_vectorfConstants_2_m128_f32_0;

namespace
{
    struct VertexInfo
    {
        int index;
        int pad04;
        int pad08;
        int pad0c;
        __m128 value;
        unsigned __int64 pad20;
        unsigned __int64 pad28;
    };
}

class hkArrayBaseVertexInfo
{
public:
    void _setSize(hkMemoryAllocator& alloc, int n);

    VertexInfo* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x1418262f0
void hkArrayBaseVertexInfo::_setSize(hkMemoryAllocator& alloc, int n)
{
    int capacity = m_capacityAndFlags & 0x3fffffff;
    if (capacity < n)
    {
        int doubled = capacity + capacity;
        hkResult result;
        hkArrayUtil_reserve(&result, alloc, this, n < doubled ? doubled : n, 0x30);
    }

    int count = n - m_size;
    VertexInfo* dst = m_data + m_size;
    __int64 remaining = count;
    if (count > 0)
    {
        do
        {
            if (dst)
            {
                dst->index = 0;
                dst->value = g_vectorfConstants_2_m128_f32_0;
            }
            ++dst;
            --remaining;
        } while (remaining);
    }
    m_size = n;
}
}   // namespace ns_hkArrayBase_VertexInfo_setSize

// @f4 0x141826380
namespace ns_hkArrayBase_hkArray_int_hkContainerHeapAllocator_setSize {
// src: PC_PDB_2019 0x1417607b0 (twin 0x141826380)

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct CellData {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    CellData() : m_data(nullptr), m_size(0), m_capacityAndFlags(0x80000000) {}
    ~CellData() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 4);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkResult {
    int m_enum;
};

extern "C" void hkArrayUtil_reserve(hkResult* out, hkMemoryAllocator& alloc, void* arr, int reqCap, int elemSize);

struct hkArrayBase {
    CellData* m_data;
    int m_size;
    int m_capacityAndFlags;

    void hkArrayBase_hkArray_int_hkContainerHeapAllocator_setSize(hkMemoryAllocator& alloc, int n) {
        int cap = m_capacityAndFlags & 0x3FFFFFFF;
        if (cap < n) {
            int cap2 = cap * 2;
            hkResult res;
            hkArrayUtil_reserve(&res, alloc, this, (n < cap2) ? cap2 : n, sizeof(CellData));
        }
        int numDestruct = m_size - n;
        CellData* p = m_data + n;
        for (int i = numDestruct - 1; i >= 0; --i) {
            p[i].~CellData();
        }
        int numConstruct = n - m_size;
        CellData* q = m_data + m_size;
        for (int i = 0; i < numConstruct; ++i) {
            ::new (static_cast<void*>(q + i)) CellData();
        }
        m_size = n;
    }
};

void call(hkArrayBase* a, hkMemoryAllocator& alloc, int n) {
    a->hkArrayBase_hkArray_int_hkContainerHeapAllocator_setSize(alloc, n);
}
}   // namespace ns_hkArrayBase_hkArray_int_hkContainerHeapAllocator_setSize

// @f4 0x1418264f0
namespace ns_hkgpAbstractMeshDefinitions_List_allocate_hkgpConvexHullImpl_Triangle {
// src: PC_PDB_2019 0x1418264f0 (declaration types; members are read and written at byte offsets)

uint8_t* hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpConvexHull(uint8_t*);

uint8_t* hkgpAbstractMeshDefinitions_List_allocate_hkgpConvexHullImpl_Triangle(uint8_t* self, uint8_t* a1)
{
    uint8_t* v0;
    uint8_t* v1;
    uint64_t v2;
    uint64_t t0;
    uint8_t* r1;
    uint8_t* r2;
    uint64_t t3;
    uint64_t t4;
    t0 = *(uint64_t*)(self);
    if ((t0 != (uint64_t)0)) {
        if ((*(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x1000) == (uint64_t)0)) {
            r1 = hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpConvexHull(self);
            v0 = r1;
        } else {
            v0 = (uint8_t*)t0;
        }
        v1 = v0;
    } else {
        r2 = hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpConvexHull(self);
        v1 = r2;
    }
    if (((uint64_t)v1 != (uint64_t)0)) {
        t3 = *(uint64_t*)(v1 + 0x1000);
        *(uint64_t*)(v1 + 0x1000) = *(uint64_t*)((uint8_t*)(uint8_t*)t3);
        *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x70) = (uint64_t)v1;
        *(uint32_t*)(v1 + 0x1018) = (*(uint32_t*)(v1 + 0x1018) + 1);
        *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x10) = *(uint64_t*)(a1 + 0x10);
        *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x18) = *(uint64_t*)(a1 + 0x18);
        *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x20) = *(uint64_t*)(a1 + 0x20);
        *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x28) = *(uint64_t*)(a1 + 0x28);
        *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x30) = *(uint64_t*)(a1 + 0x30);
        *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x38) = *(uint64_t*)(a1 + 0x38);
        *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x40) = *(uint64_t*)(a1 + 0x40);
        *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x48) = *(uint64_t*)(a1 + 0x48);
        *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x50) = *(uint64_t*)(a1 + 0x50);
        *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x58) = *(uint64_t*)(a1 + 0x58);
        *(uint32_t*)((uint8_t*)(uint8_t*)t3 + 0x60) = *(uint32_t*)(a1 + 0x60);
        *(uint32_t*)((uint8_t*)(uint8_t*)t3 + 0x64) = *(uint32_t*)(a1 + 0x64);
        ((uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x8))[0] = (uint64_t)0;
        *(uint64_t*)((uint8_t*)(uint8_t*)t3) = *(uint64_t*)(self + 0x8);
        t4 = *(uint64_t*)(self + 0x8);
        if ((t4 != (uint64_t)0)) {
            *(uint64_t*)((uint8_t*)(uint8_t*)t4 + 0x8) = t3;
            v2 = t4;
        } else {
            v2 = (uint64_t)0;
        }
        *(uint32_t*)(self + 0x10) = (*(uint32_t*)(self + 0x10) + 1);
        *(uint64_t*)(self + 0x8) = t3;
        return (uint8_t*)t3;
    } else {
        return 0;
    }
}
}   // namespace ns_hkgpAbstractMeshDefinitions_List_allocate_hkgpConvexHullImpl_Triangle

// @f4 0x1418265e0
namespace ns_hkgpAbstractMeshDefinitions_List_allocate_hkgpConvexHullImpl_Vertex {
// src: PC_PDB_2019 0x1418265e0 (declaration types; members are read and written at byte offsets)

uint8_t* hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpConvexHull_2(uint8_t*);

uint8_t* hkgpAbstractMeshDefinitions_List_allocate_hkgpConvexHullImpl_Vertex(uint8_t* self, uint8_t* a1)
{
    uint8_t* v0;
    uint8_t* v1;
    uint64_t v2;
    uint64_t t0;
    uint8_t* r1;
    uint8_t* r2;
    uint64_t t3;
    uint64_t t4;
    t0 = *(uint64_t*)(self);
    if ((t0 != (uint64_t)0)) {
        if ((*(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0xa00) == (uint64_t)0)) {
            r1 = hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpConvexHull_2(self);
            v0 = r1;
        } else {
            v0 = (uint8_t*)t0;
        }
        v1 = v0;
    } else {
        r2 = hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpConvexHull_2(self);
        v1 = r2;
    }
    if (((uint64_t)v1 != (uint64_t)0)) {
        t3 = *(uint64_t*)(v1 + 0xa00);
        *(uint64_t*)(v1 + 0xa00) = *(uint64_t*)((uint8_t*)(uint8_t*)t3);
        *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x40) = (uint64_t)v1;
        *(uint32_t*)(v1 + 0xa18) = (*(uint32_t*)(v1 + 0xa18) + 1);
        _mm_storeu_ps((float*)((uint8_t*)(uint8_t*)t3 + 0x10), *(__m128*)(a1 + 0x10));
        *(uint32_t*)((uint8_t*)(uint8_t*)t3 + 0x20) = *(uint32_t*)(a1 + 0x20);
        *(uint32_t*)((uint8_t*)(uint8_t*)t3 + 0x24) = *(uint32_t*)(a1 + 0x24);
        *(uint32_t*)((uint8_t*)(uint8_t*)t3 + 0x28) = *(uint32_t*)(a1 + 0x28);
        *(uint32_t*)((uint8_t*)(uint8_t*)t3 + 0x2c) = *(uint32_t*)(a1 + 0x2c);
        *(uint32_t*)((uint8_t*)(uint8_t*)t3 + 0x30) = *(uint32_t*)(a1 + 0x30);
        *(uint32_t*)((uint8_t*)(uint8_t*)t3 + 0x34) = *(uint32_t*)(a1 + 0x34);
        ((uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x8))[0] = (uint64_t)0;
        *(uint64_t*)((uint8_t*)(uint8_t*)t3) = *(uint64_t*)(self + 0x8);
        t4 = *(uint64_t*)(self + 0x8);
        if ((t4 != (uint64_t)0)) {
            *(uint64_t*)((uint8_t*)(uint8_t*)t4 + 0x8) = t3;
            v2 = t4;
        } else {
            v2 = (uint64_t)0;
        }
        *(uint32_t*)(self + 0x10) = (*(uint32_t*)(self + 0x10) + 1);
        *(uint64_t*)(self + 0x8) = t3;
        return (uint8_t*)t3;
    } else {
        return 0;
    }
}
}   // namespace ns_hkgpAbstractMeshDefinitions_List_allocate_hkgpConvexHullImpl_Vertex

// @f4 0x141826690
namespace ns_hkGeometryProcessing_PoolAllocator_allocate_hkgpConvexHullImpl_Triangle {
// hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Triangle, 32, hkContainerHeapAllocator>::allocate(const Triangle& value)
// src: PC_PDB_2019 0x141826690 (Havok/Common/Internal/GeometryProcessing/ConvexHull/hkgpConvexHull.cpp)
// Takes a free item from the first pool (or a new pool) and copy-constructs the value into it.

struct hkContainerHeapAllocator;

namespace hkgpConvexHull
{
    struct Triangle;
}

namespace hkgpAbstractMeshDefinitions
{
    // src: Havok (intrusive list links of mesh elements; copies keep their own links)
    template <typename T>
    struct Links
    {
        Links() {}
        Links(const Links&) {}

        T* m_next;      // 00
        T* m_prev;      // 08
    };

    // src: PC_PDB_2019 (base of hkgpConvexHullImpl::Triangle)
    template <typename T, typename BASE, typename VERTEX>
    struct Triangle : public Links<T>
    {
        VERTEX m_vertices[3];       // 10
        unsigned __int64 m_links[3];// 28
    };
}

namespace hkgpConvexHullImpl
{
    struct Vertex;

    // src: PC_PDB_2019 (32 bytes, exact integer plane)
    struct Plane
    {
        __int64 m_n[3];
        __int64 m_d;
    };

    // src: PC_PDB_2019
    struct Triangle : public hkgpAbstractMeshDefinitions::Triangle<Triangle, hkgpConvexHull::Triangle, Vertex*>
    {
        Plane m_plane;      // 40
        int m_pid;          // 60
        int m_index;        // 64
    };
}

namespace hkGeometryProcessing
{
    // src: PC_PDB_2019
    template <typename T, int N, typename ALLOCATOR>
    struct PoolAllocator
    {
        struct Pool;

        struct Item : public T
        {
            __declspec(align(16)) Pool* m_pool;     // 70
        };

        struct Pool
        {
            Item m_items[N];        // 0000
            Item* m_free;           // 1000
            Pool* m_prev;           // 1008
            Pool* m_next;           // 1010
            int m_used;             // 1018
        };

        T* allocate(const T& value);

    private:
        Pool* allocateNewPool();

    public:
        Pool* m_firstPool;
    };

    template <typename T, int N, typename ALLOCATOR>
    T* PoolAllocator<T, N, ALLOCATOR>::allocate(const T& value)
    {
        Pool* pool = m_firstPool;
        if (!pool || !pool->m_free)
            pool = allocateNewPool();
        if (pool)
        {
            Item* item = pool->m_free;
            pool->m_free = static_cast<Item*>(item->m_next);
            item->m_pool = pool;
            pool->m_used++;
            return new (static_cast<T*>(item)) T(value);
        }
        return 0;
    }

    template hkgpConvexHullImpl::Triangle* PoolAllocator<hkgpConvexHullImpl::Triangle, 32, hkContainerHeapAllocator>::allocate(
        const hkgpConvexHullImpl::Triangle& value);
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_allocate_hkgpConvexHullImpl_Triangle

// @f4 0x141826740
namespace ns_hkGeometryProcessing_PoolAllocator_allocate_hkgpConvexHullImpl_Vertex {
struct Pool;

struct Node;

struct Source {
    __m128 unk00;
    __m128 unk10;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
    uint32_t unk34;
};

struct Node {
    Node* next;
    uint64_t unk08;
    __m128 unk10;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
    uint32_t unk34;
    uint64_t unk38;
    void* arena;
};

struct Arena {
    uint8_t unk000[0xa00];
    Node* freeList;
    uint8_t unka08[0x10];
    uint32_t count;
};

struct Context {
    Arena* arena;
};
Pool* hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpConvexHull_2(Pool**);

Node* hkGeometryProcessing_PoolAllocator_allocate_hkgpConvexHullImpl_Vertex(Context* context, Source* source)
{
    Arena* arena = context->arena;
    if (arena == 0 || arena->freeList == 0)
        arena = reinterpret_cast<Arena*>(hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpConvexHull_2(reinterpret_cast<Pool**>(context)));
    if (arena != 0) {
        Node* node = arena->freeList;
        arena->freeList = node->next;
        node->arena = arena;
        ++arena->count;

        _mm_storeu_ps((float*)&node->unk10, source->unk10);
        node->unk20 = source->unk20;
        node->unk24 = source->unk24;
        node->unk28 = source->unk28;
        node->unk2c = source->unk2c;
        node->unk30 = source->unk30;
        node->unk34 = source->unk34;
        return node;
    }
    return 0;
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_allocate_hkgpConvexHullImpl_Vertex

// @f4 0x1418267c0
namespace ns_hkGeometryProcessing_PoolAllocator_allocateItem_hkgpConvexHull {
struct Node;

struct Link
{
    Link* next;
    uint8_t unknown008[0x68];
    Node* node;
};

struct Node
{
    uint8_t unknown000[0x1000];
    Link* link;
    uint8_t unknown1008[0x10];
    uint32_t count;
};

struct Wrapper
{
    Node* node;
};

extern Node* hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpConvexHull();

Link* hkGeometryProcessing_PoolAllocator_allocateItem_hkgpConvexHull(Wrapper* wrapper)
{
    Node* node = wrapper->node;
    if (node == NULL || node->link == NULL)
        node = hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpConvexHull();
    if (node != NULL)
    {
        Link* link = node->link;
        node->link = link->next;
        link->node = node;
        node->count++;
        return link;
    }
    return NULL;
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_allocateItem_hkgpConvexHull

// @f4 0x141826810
namespace ns_hkGeometryProcessing_PoolAllocator_allocateItem_hkgpConvexHull_2 {
struct Pool;

struct Node
{
    Node* next;
    uint8_t unk08[0x38];
    Pool* owner;
};

struct Pool
{
    uint8_t unk00[0xa00];
    Node* freeList;
    uint8_t unkA08[0x10];
    uint32_t count;
};

Pool* hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpConvexHull_2(Pool** handle);

Node* hkGeometryProcessing_PoolAllocator_allocateItem_hkgpConvexHull_2(Pool** handle)
{
    Pool* pool = *handle;
    if (!pool || !pool->freeList)
        pool = hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpConvexHull_2(handle);
    if (pool)
    {
        Node* node = pool->freeList;
        pool->freeList = node->next;
        node->owner = pool;
        ++pool->count;
        return node;
    }
    return 0;
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_allocateItem_hkgpConvexHull_2

// @f4 0x141826860
namespace ns_hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpConvexHull {
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct Triangle
{
	Triangle* m_nextFree;
	uint64_t m_unk08;
	uint64_t m_unk10;
	uint64_t m_unk18;
	uint64_t m_unk20;
	uint64_t m_unk28;
	uint64_t m_unk30;
	uint64_t m_unk38;
	uint64_t m_unk40;
	uint64_t m_unk48;
	uint64_t m_unk50;
	uint64_t m_unk58;
	uint64_t m_unk60;
	uint64_t m_unk68;
	uint64_t m_unk70;
	uint64_t m_unk78;
};

struct Pool
{
	Triangle m_items[32];
	Triangle* m_free;
	Pool* m_next;
	Pool* m_prev;
	int m_used;
};

struct PoolAllocator
{
	Pool* m_pools;
	Pool* hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpConvexHull();
};

// src: PC_PDB_2019 0x141826860
Pool* PoolAllocator::hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpConvexHull()
{
	hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
	Triangle* head = 0;
	Pool* pool = static_cast<Pool*>(allocator.blockAlloc(sizeof(Pool)));
	if (pool) {
		for (__int64 i = 31; i >= 0; --i) {
			Triangle* tri = &pool->m_items[i];
			tri->m_nextFree = head;
			head = tri;
		}
		pool->m_used = 0;
		pool->m_free = head;
		pool->m_next = 0;
		pool->m_prev = m_pools;
		m_pools = pool;
		if (pool->m_prev)
			pool->m_prev->m_next = pool;
	}
	return pool;
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpConvexHull

// @f4 0x141826900
namespace ns_hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpConvexHull_2 {
// The interface of a Havok memory allocator.
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// The allocator of Havok's containers: the heap allocator.
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

struct hkgpConvexHullImpl {
    struct Vertex {
        char m_data[0x50];
    };
};

namespace hkGeometryProcessing {

// A pool allocator handing out items from fixed-size pools linked in a list.
template <class T, int N, class ALLOCATOR>
struct PoolAllocator {
    union Item {
        Item* m_next;
        char m_data[sizeof(T)];
    };
    struct Pool {
        Item m_items[N];
        Item* m_free;
        Pool* m_links[2];
        int m_used;
    };

private:
    Pool* allocateNewPool();

public:
    Pool* m_firstPool;
};

// src: PC_PDB_2019 0x141826900
// Allocates a pool, threads its items into a free list and pushes it in front of the pool list.
template <class T, int N, class ALLOCATOR>
typename PoolAllocator<T, N, ALLOCATOR>::Pool* PoolAllocator<T, N, ALLOCATOR>::allocateNewPool()
{
    Item* f = 0;
    Pool* p = (Pool*)ALLOCATOR::get().blockAlloc(sizeof(Pool));
    if (p) {
        for (__int64 i = N - 1; i >= 0; --i) {
            Item* it = &p->m_items[i];
            it->m_next = f;
            f = it;
        }
        p->m_used = 0;
        p->m_free = f;
        p->m_links[0] = 0;
        p->m_links[1] = m_firstPool;
        m_firstPool = p;
        if (p->m_links[1]) p->m_links[1]->m_links[0] = p;
    }
    return p;
}

template struct PoolAllocator<hkgpConvexHullImpl::Vertex, 32, hkContainerHeapAllocator>;

}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpConvexHull_2

// @f4 0x141826e40
namespace ns_hkgpConvexHullImpl_buildMassProperties_hkgpConvexHull_2 {
void hkgpConvexHullImpl_buildMassProperties_hkgpConvexHull(void*, void*);

void* hkgpConvexHullImpl_buildMassProperties_hkgpConvexHull_2(void* apArg1, void* apArg2)
{
    hkgpConvexHullImpl_buildMassProperties_hkgpConvexHull(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_hkgpConvexHullImpl_buildMassProperties_hkgpConvexHull_2

// @f4 0x141826e60
namespace ns_VertexInfo_calculateDeterminant {
// `anonymous namespace'::VertexInfo::calculateDeterminant
// src: PC_PDB_2019 0x141826e60
class hkVector4f
{
public:
    __m128 m_quad;
};

class hkSimdFloat32
{
public:
    __m128 m_real;
};

class hkgpConvexHull
{
public:
    const hkVector4f& getPlane(int index) const;
};

namespace {

struct VertexInfo
{
    int m_vertex;
    int m_planes[3];      // +0x04
    hkSimdFloat32 m_det;  // +0x10
    hkSimdFloat32 m_absDet; // +0x20
    void calculateDeterminant(const hkgpConvexHull* hull);
};

void VertexInfo::calculateDeterminant(const hkgpConvexHull* hull)
{
    const hkVector4f& a = hull->getPlane(m_planes[1]);
    const hkVector4f& b = hull->getPlane(m_planes[0]);
    __m128 diff = _mm_sub_ps(_mm_mul_ps(_mm_shuffle_ps(a.m_quad, a.m_quad, 0xc9), b.m_quad),
                             _mm_mul_ps(_mm_shuffle_ps(b.m_quad, b.m_quad, 0xc9), a.m_quad));
    __m128 cross = _mm_shuffle_ps(diff, diff, 0xc9);
    const hkVector4f& c = hull->getPlane(m_planes[2]);
    __m128 x2 = _mm_mul_ps(cross, c.m_quad);
    __m128 xy = _mm_add_ps(_mm_shuffle_ps(x2, x2, 0x55), _mm_shuffle_ps(x2, x2, 0x00));
    __m128 det = _mm_add_ps(xy, _mm_shuffle_ps(x2, x2, 0xaa));
    m_det.m_real = det;
    m_absDet.m_real = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(m_det.m_real), 1), 1));
}

}
}   // namespace ns_VertexInfo_calculateDeterminant

// @f4 0x141826f10
#pragma push_macro("g_vectorfConstants")
namespace ns_EdgeCollapseData_checkMatrixInversion {
#define g_vectorfConstants g_vectorfConstants_2


class EdgeCollapseData {
public:
    static bool checkMatrixInversion(const hkMatrix4f &m, const hkMatrix4f &mInv, const hkSimdFloat32 &epsilon);
};
// src: PC_PDB_2019 0x141826f10
bool EdgeCollapseData::checkMatrixInversion(const hkMatrix4f &m, const hkMatrix4f &mInv, const hkSimdFloat32 &epsilon) {
    hkMatrix4f check1, check2, id;
    check1.setMul(m, mInv);
    check2.setMul(mInv, m);
    id.setIdentity();
    check1.sub(id);
    check2.sub(id);
    hkMxVectorf<4> first, second, maximum;
    first.moveLoad(&check1.getColumn(0));
    second.moveLoad(&check2.getColumn(0));
    first.setAbs(first);
    second.setAbs(second);
    maximum.setMax(first, second);
    hkVector4f columns;
    maximum.horizontalMax<4>(columns);
    return columns.horizontalMax<4>().isLess(epsilon);
}
}   // namespace ns_EdgeCollapseData_checkMatrixInversion
#pragma pop_macro("g_vectorfConstants")
