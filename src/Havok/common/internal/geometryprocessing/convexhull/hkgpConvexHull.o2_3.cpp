// Functions of Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <windows.h>
#include <cstdint>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1418251a0
namespace ns_hkgpAbstractMesh_EdgeIterator_operator_inc_hkgpConvexHull {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void hkgpAbstractMesh_EdgeIterator_next_hkgpConvexHull(Object*);

Object* hkgpAbstractMesh_EdgeIterator_operator_inc_hkgpConvexHull(Object* apArg1)
{
    if (apArg1->m0 != 0)
    {
        hkgpAbstractMesh_EdgeIterator_next_hkgpConvexHull(apArg1);
    }
    return apArg1;
}
}   // namespace ns_hkgpAbstractMesh_EdgeIterator_operator_inc_hkgpConvexHull

// @f4 0x141825240
namespace ns_hkgpConvexHullImpl_FanVolume_operator_call {
class hkFourTransposedPointsf;

class hkGeometryProcessing {
public:
    static __forceinline hkSimdFloat32 tetrahedronVolume6(const hkVector4f& a, const hkVector4f& b,
                                                          const hkVector4f& c, const hkVector4f& d) {
        hkMatrix3f m;
        m.getColumn<0>().setSub(b, a);
        m.getColumn<1>().setSub(c, a);
        m.getColumn<2>().setSub(d, a);
        return m.getDeterminant();
    }
};

namespace hkgpTopology {
template<class Derived, class Vertex, class Triangle, class VertexRef> struct Edge {
    Triangle* m_triangle;
    unsigned m_index;
    int index() const { return static_cast<int>(m_index); }
    VertexRef start() const { return m_triangle->m_vertices[index()]; }
    VertexRef end() const { return m_triangle->m_vertices[(hkLong(9) >> (2 * index())) & 3]; }
    VertexRef apex() const { return m_triangle->m_vertices[(hkLong(18) >> (2 * index())) & 3]; }
    Derived across() const {
        hkUlong link = m_triangle->m_links[index()];
        Derived other;
        other.m_index = static_cast<unsigned>(link) & 3;
        other.m_triangle = reinterpret_cast<Triangle*>(link & ~hkUlong(3));
        return other;
    }
};
}

class hkgpConvexHullImpl {
public:
  struct Vertex {
    Vertex *m_next;
    Vertex *m_prev;
    hkVector4f m_source;
    int m_x[3];
  };
  struct Triangle {
    Triangle *m_next;
    Triangle *m_prev;
    Vertex *m_vertices[3];
    hkUlong m_links[3];
    struct {
      int m_c[3];
      hkInt64 m_d;
      int m_index;
    } m_plane;
  };
  struct Edge : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*> {};
  struct PositionAsTransform {};
  template <class Transform> struct FanVolume;
  struct {
    hkBool m_allowLowerDimensions, m_alwaysComputeProjectionPlane;
    float m_minCosAngle;
    hkBool m_setSourceIndices, m_buildIndices, m_buildMassProperties,
        m_sortInputs, m_internalInputs, m_checkForDegeneratedMassProperties,
        m_ensurePlaneEnclosing;
  } m_config;
  void *m_hull;
  struct Mesh {
    void *vtable;
    int referenceInfo[2];
    struct VertexList {
      void *allocator;
      Vertex *first;
      int count;
    } vertices;
    struct TriangleList {
      void *allocator;
      Triangle *first;
      int count;
    } triangles;
  } m_mesh;
  hkArray<Vertex> m_pendings;
  hkArray<hkVector4f> m_planes;
  hkArray<hkFourTransposedPointsf> m_supportCache;
  hkVector4f m_centroids[2];
  hkAabb m_boundingBoxes[2];
  hkVector4f m_projectionAxis, m_projectionPlane, m_origin, m_scale, m_scaleInv;
  __forceinline hkVector4f worldPosition(const Vertex &v) const {
    hkIntVector i;
    i.load<3>(reinterpret_cast<const unsigned*>(v.m_x));
    hkVector4f point;
    i.convertS32ToF32(point);
    point.zeroComponent<3>();
    hkVector4f pos;
    pos.setAddMul(m_origin, point, m_scaleInv);
    return pos;
  }
};


template<class Transform>
struct hkgpConvexHullImpl::FanVolume {
  hkgpConvexHullImpl* m_hull;
  float m_volume;

  bool operator()(Edge edge);
};

// src: PC_PDB_2019 0x141825240
template<> bool hkgpConvexHullImpl::FanVolume<hkgpConvexHullImpl::PositionAsTransform>::operator()(Edge edge) {
    const hkVector4f origin = m_hull->worldPosition(*edge.end());
    const hkVector4f start = m_hull->worldPosition(*edge.start());
    const hkVector4f apex = m_hull->worldPosition(*edge.apex());
    const hkVector4f oppositeApex = m_hull->worldPosition(*edge.across().apex());
    const hkSimdFloat32 volume = hkGeometryProcessing::tetrahedronVolume6(origin, start, apex, oppositeApex);
    m_volume += volume.getReal();
    return true;
}
}   // namespace ns_hkgpConvexHullImpl_FanVolume_operator_call

// @f4 0x1418254b0
namespace ns_hkArray_hkVector4f_hkContainerHeapAllocator_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct HeapAlloc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* p, uint32_t size);
};

extern "C" void* hkContainerHeapAllocator_s_alloc[];

struct TlsAlloc {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};

struct hkArr {
    void* data;
    uint32_t size;
    uint32_t capAndFlags;
};

hkArr* target(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(16)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x10);
    }
    return self;
}
}   // namespace ns_hkArray_hkVector4f_hkContainerHeapAllocator_scalar_deleting_dtor

// @f4 0x141825530
namespace ns_hkgpAbstractMesh_scalar_deleting_dtor_hkgpConvexHull {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x2];
    unsigned short ma; // +0xa
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0x17];
    unsigned char m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x58];
    Object3* m58; // +0x58
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(void*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkBaseObject_vftable[];
extern unsigned char hkgpAbstractMesh_vftable_2[];
void hkGeometryProcessing_PoolAllocator_dtor_hkgpConvexHull(void*);
void hkGeometryProcessing_PoolAllocator_dtor_hkgpConvexHull_2(void*);
void hkgpAbstractMeshDefinitions_List_reset_hkgpConvexHull(void*, int);
void hkgpAbstractMeshDefinitions_List_reset_hkgpConvexHull_2(void*);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

void* hkgpAbstractMesh_scalar_deleting_dtor_hkgpConvexHull(Object* apArg1, int apArg2)
{
    apArg1->m0 = hkgpAbstractMesh_vftable_2;
    hkgpAbstractMeshDefinitions_List_reset_hkgpConvexHull(&apArg1->m28, apArg2);
    hkGeometryProcessing_PoolAllocator_dtor_hkgpConvexHull(&apArg1->m28);
    hkgpAbstractMeshDefinitions_List_reset_hkgpConvexHull_2(&apArg1->m10);
    hkGeometryProcessing_PoolAllocator_dtor_hkgpConvexHull_2(&apArg1->m10);
    apArg1->m0 = hkBaseObject_vftable;
    if ((apArg2 & 1) != 0)
    {
        int value5 = 0x40;
        if (apArg1->ma != 0xffff)
        {
            value5 = apArg1->ma;
        }
        Object2* result5 = (Object2*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result5->m58->vf2(apArg1, value5);
    }
    return apArg1;
}
}   // namespace ns_hkgpAbstractMesh_scalar_deleting_dtor_hkgpConvexHull

// @f4 0x1418255d0
namespace ns_hkgpConvexHull_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

class hkMemoryRouter {
public:
    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;  // 58
};

// Thread-local slot that holds the calling thread's memory router.
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();

    // Upper half: allocation size (0xffff = use the static size); lower half: reference count.
    uint32_t m_memSizeAndRefCount;  // 08

    int GetAllocatedSize(int staticSize) const {
        uint16_t memSize = static_cast<uint16_t>(m_memSizeAndRefCount >> 16);
        return memSize == 0xffff ? staticSize : memSize;
    }
};

class hkgpConvexHullImpl;

class hkgpConvexHull : public hkReferencedObject {
public:
    class IUserObject;

    virtual ~hkgpConvexHull();
    void* hkgpConvexHull_scalar_deleting_dtor(unsigned int flags);

    hkgpConvexHullImpl* m_data;   // 10
    void* m_userData;             // 18
    IUserObject* m_userObject;    // 20
};

// hkgpConvexHull::`scalar deleting destructor' (src: PC_PDB_2019 0x1418255d0)
void* hkgpConvexHull::hkgpConvexHull_scalar_deleting_dtor(unsigned int flags)
{
    this->hkgpConvexHull::~hkgpConvexHull();
    if (flags & 1) {
        int size = GetAllocatedSize(sizeof(hkgpConvexHull));
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->m_heap->blockFree(this, size);
    }
    return this;
}
}   // namespace ns_hkgpConvexHull_scalar_deleting_dtor

// @f4 0x141825630
namespace ns_hkgpConvexHullImpl_scalar_deleting_dtor {
extern uint32_t hkMemoryRouter_s_memoryRouter;

void hkgpConvexHullImpl_dtor(void* object, uint32_t flag);

struct VirtualTarget
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

struct TlsData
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
    VirtualTarget* target;
};

void* hkgpConvexHullImpl_scalar_deleting_dtor(void* object, uint32_t flag)
{
    hkgpConvexHullImpl_dtor(object, flag);
    if ((flag & 1) != 0 && object != 0)
    {
        TlsData* tls = (TlsData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        tls->target->unk10(object, 0x1f0);
    }
    return object;
}
}   // namespace ns_hkgpConvexHullImpl_scalar_deleting_dtor

// @f4 0x1418256b0
namespace ns_hkArrayBase_int_append {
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
    hkResult _reserve(hkMemoryAllocator& alloc, int n) {
        const int cap = getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(alloc, this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    static void copy(T* dst, const T* src, int n) {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }
    void _append(hkMemoryAllocator& alloc, const T* a, int numtoinsert);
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

// src: PC_PDB_2019 0x1418256b0
template <>
void hkArrayBase<int>::_append(hkMemoryAllocator& alloc, const int* a, int numtoinsert) {
    const int newsize = m_size + numtoinsert;
    if (newsize > getCapacity())
        _reserve(alloc, newsize);
    copy(m_data + m_size, a, numtoinsert);
    m_size = newsize;
}
}   // namespace ns_hkArrayBase_int_append

// @f4 0x141825750
namespace ns_hkArrayBase_hkgpConvexHullImpl_Triangle_clearAndDeallocate {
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

void hkArrayBase_hkgpConvexHullImpl_Triangle_clearAndDeallocate(ValueBuffer* buffer, Allocator* allocator)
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
}   // namespace ns_hkArrayBase_hkgpConvexHullImpl_Triangle_clearAndDeallocate

// @f4 0x1418257b0
namespace ns_hkArrayBase_hkgpConvexHullImpl_Vertex_clearAndDeallocate_hkgpConvexHull {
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

void hkArrayBase_hkgpConvexHullImpl_Vertex_clearAndDeallocate(ValueBuffer* buffer, Allocator* allocator)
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
}   // namespace ns_hkArrayBase_hkgpConvexHullImpl_Vertex_clearAndDeallocate_hkgpConvexHull

// @f4 0x141825810
namespace ns_hkArrayBase_hkgpConvexHullImpl_Edge_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141825810)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_hkgpConvexHullImpl_Edge_clearAndDeallocate

// @f4 0x141825870
namespace ns_hkArrayBase_EdgeCollapseData_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141825870)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_EdgeCollapseData_clearAndDeallocate

// @f4 0x1418258d0
namespace ns_hkArrayBase_EdgeData_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x1418258d0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_EdgeData_clearAndDeallocate

// @f4 0x141825930
namespace ns_hkArrayBase_hkgpConvexHullImpl_SortedEdge_clearAndDeallocate {
// src: PC_PDB_2019 0x141825930

struct hkMemoryAllocator {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target(hkArrayBase* self, hkMemoryAllocator* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 24u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace ns_hkArrayBase_hkgpConvexHullImpl_SortedEdge_clearAndDeallocate

// @f4 0x141825980
namespace ns_hkArrayBase_hkgpConvexHullImpl_SortedTriangle_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141825980)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_hkgpConvexHullImpl_SortedTriangle_clearAndDeallocate

// @f4 0x1418259e0
namespace ns_hkArrayBase_hkgpConvexHullImpl_Vertex_clearAndDeallocate_hkgpConvexHull_2 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
    virtual void* bufAlloc(int& reqNumBytesInOut) = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct hkgpConvexHullImpl {
    struct Vertex {
        uint8_t pad[0x40];
    };
};

template <typename T>
class hkArrayBase {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    void _clearAndDeallocate(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x1418259e0
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc) {
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
        int cap = m_capacityAndFlags & CAPACITY_MASK;
        alloc.bufFree(m_data, cap * static_cast<int>(sizeof(T)));
    }
    m_data = nullptr;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template void hkArrayBase<hkgpConvexHullImpl::Vertex>::_clearAndDeallocate(hkMemoryAllocator& alloc);
}   // namespace ns_hkArrayBase_hkgpConvexHullImpl_Vertex_clearAndDeallocate_hkgpConvexHull_2

// @f4 0x141825a40
namespace ns_hkArrayBase_VertexInfo_clearAndDeallocate {
// src: PC_PDB_2019 0x141825a40

struct hkMemoryAllocator {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target(hkArrayBase* self, hkMemoryAllocator* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 48u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace ns_hkArrayBase_VertexInfo_clearAndDeallocate

// @f4 0x141825a90
namespace ns_hkArrayBase_hkArray_int_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x141571400 (twin 0x141825a90)

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~Elem() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 4);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArrayBase {
    Elem* m_data;
    int m_size;
    int m_capacityAndFlags;

    void hkArrayBase_hkArray_int_hkContainerHeapAllocator_clearAndDeallocate(hkMemoryAllocator& alloc) {
        Elem* p = m_data;
        for (int i = m_size - 1; i >= 0; --i) {
            p[i].~Elem();
        }
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(Elem)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

void call(hkArrayBase* a, hkMemoryAllocator& alloc) {
    a->hkArrayBase_hkArray_int_hkContainerHeapAllocator_clearAndDeallocate(alloc);
}
}   // namespace ns_hkArrayBase_hkArray_int_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141825b60
namespace ns_hkArrayBase_clearAndDeallocate_hkgpConvexHull {
class Allocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Free(void* block, uint32_t size);
};

struct Item {
    uint64_t unk00;
    uint64_t unk08;
};

struct ItemList {
    Item* data;   // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0C
};

struct ListArray {
    ItemList* data;   // 0x00
    uint32_t size;              // 0x08
    uint32_t capacity;          // 0x0C
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

static inline Allocator* GlobalAllocator()
{
    return reinterpret_cast<Allocator*>(hkContainerHeapAllocator_s_alloc);
}

void hkArrayBase_clearAndDeallocate_hkgpConvexHull(ListArray* array, Allocator* allocator)
{
    ItemList* lists = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList& list = lists[index];
        uint32_t capacity = list.capacity;
        list.size = 0;
        if ((int)capacity >= 0)
            GlobalAllocator()->Free(list.data, (capacity & 0x3fffffff) * 16);
        list.data = 0;
        list.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        allocator->Free(array->data, (capacity & 0x3fffffff) * 16);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hkgpConvexHull

// @f4 0x141825c30
namespace ns_hkArrayBase_hkFourTransposedPointsf_clearAndDeallocate {
// src: PC_PDB_2019 0x141825c30

struct hkMemoryAllocator {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target(hkArrayBase* self, hkMemoryAllocator* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 48u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace ns_hkArrayBase_hkFourTransposedPointsf_clearAndDeallocate

// @f4 0x141825c80
namespace ns_hkArrayBase_hkSphere_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141825c80)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_hkSphere_clearAndDeallocate

// @f4 0x141825ce0
namespace ns_hkArrayBase_EdgeData_expandOne {
struct Object
{
    __m128 unk00;
    __m128 unk10;
};

struct EntryArray
{
    Object* data;
    int32_t size;
    uint32_t flags;
};

extern __m128 g_vectorfConstants_34_m128_f32_0;
void hkArrayUtil_reserveMore(void*,void*,int);

Object* hkArrayBase_EdgeData_expandOne(EntryArray* array, void* lock)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, (void*)array, 0x20);

    Object* entry = array->data + array->size;
    if (entry != 0)
    {
        entry->unk00 = _mm_setzero_ps();
        entry->unk10 = g_vectorfConstants_34_m128_f32_0;
    }

    return array->data + array->size++;
}
}   // namespace ns_hkArrayBase_EdgeData_expandOne

// @f4 0x141825d50
namespace ns_hkArrayBase_hkgpConvexHullImpl_SortedEdge_expandOne {
// src: PC_PDB_2019 0x141825d50
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

namespace hkgpConvexHullImpl
{
	struct SortedEdge
	{
		char m_pad[24];
	};
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& _expandOne(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141825d50
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<hkgpConvexHullImpl::SortedEdge>;
}   // namespace ns_hkArrayBase_hkgpConvexHullImpl_SortedEdge_expandOne

// @f4 0x141825da0
namespace ns_hkArrayBase_hkSphere_expandOne {
// addr: 0x1414f8f70
// src: reasoned name -- Havok array expand-by-one for a 16-byte element type

class hkMemoryAllocator;

// Grows the array storage when it is full.
void hkArrayUtil_reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);

struct hkVector4f {
    float x;
    float y;
    float z;
    float w;
};

struct hkArrayBase {
    hkVector4f* m_data;
    int m_size;
    int m_capacityAndFlags;
};

hkVector4f& hkArrayBase_hkSphere_expandOne(hkArrayBase* array, hkMemoryAllocator& allocator)
{
    if (array->m_size == (array->m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil_reserveMore(allocator, array, sizeof(hkVector4f));
    }
    return array->m_data[array->m_size++];
}
}   // namespace ns_hkArrayBase_hkSphere_expandOne

// @f4 0x141825df0
namespace ns_hkArrayBase_hkVector4f_optimizeCapacity {
struct ArrayHeader
{
    void* data;
    uint32_t size;
    uint32_t capacityBits;
};

void hkArrayUtil_reduce(void* allocator, ArrayHeader* array, uint32_t newCapacity, uint32_t itemSize, int32_t shift);

void hkArrayBase_hkVector4f_optimizeCapacity(ArrayHeader* array, void* allocator, uint32_t count, int32_t shift)
{
    uint32_t newCapacity;

    if (shift != 0)
    {
        newCapacity = count + array->size;
    }
    else
    {
        uint32_t v = (count - 1) + array->size;
        v |= v >> 0x10;
        v |= v >> 8;
        v |= v >> 4;
        v |= v >> 2;
        v |= v >> 1;
        newCapacity = v + 1;
    }

    if ((int32_t)newCapacity < (int32_t)(array->capacityBits & 0x3fffffff))
    {
        uint32_t local = newCapacity;
        hkArrayUtil_reduce(allocator, array, 0x10, 0, (int32_t)local);
    }
}
}   // namespace ns_hkArrayBase_hkVector4f_optimizeCapacity

// @f4 0x141825e60
namespace ns_hkArrayBase_hkgpConvexHullImpl_Vertex_pushBack {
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

namespace hkgpConvexHullImpl { struct Vertex; }

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141825e60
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

template void hkArrayBase<hkgpConvexHullImpl::Vertex*>::_pushBack(hkMemoryAllocator& alloc, hkgpConvexHullImpl::Vertex* const& t);
}   // namespace ns_hkArrayBase_hkgpConvexHullImpl_Vertex_pushBack

// @f4 0x141825eb0
namespace ns_hkArrayBase_hkgpConvexHull_pushBack {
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

class hkgpConvexHull;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141825eb0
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

template void hkArrayBase<hkgpConvexHull*>::_pushBack(hkMemoryAllocator& alloc, hkgpConvexHull* const& t);
}   // namespace ns_hkArrayBase_hkgpConvexHull_pushBack

// @f4 0x141825f00
namespace ns_hkArrayBase_hkgpConvexHullImpl_Edge_pushBack {
struct TwoQwordEntry
{
    uint64_t unk00;
    uint64_t unk08;
};

struct TwoQwordEntryArray
{
    TwoQwordEntry* data;
    int32_t size;
    uint32_t capacityBits;
};

void hkArrayUtil_reserveMore(void* lock, void* owner, int size);

void hkArrayBase_hkgpConvexHullImpl_Edge_pushBack(TwoQwordEntryArray* array, void* lock, const TwoQwordEntry* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, array, 0x10);

    TwoQwordEntry* slot = array->data + array->size;
    if (slot != 0)
        *slot = *entry;

    array->size++;
}
}   // namespace ns_hkArrayBase_hkgpConvexHullImpl_Edge_pushBack

// @f4 0x141825f60
namespace ns_hkArrayBase_hkgpConvexHullImpl_Triangle_reserve {
struct HashSlot_141826190;
struct HashTable_141826190;

struct HashSlot_141825f60
{
    uint32_t value;
};

struct HashTable_141825f60
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_141826190*,void*,HashTable_141826190*,int,int);

HashSlot_141825f60* hkArrayBase_hkgpConvexHullImpl_Triangle_reserve(HashTable_141825f60* table, HashSlot_141825f60* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_141826190*)slot, key, (HashTable_141826190*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkgpConvexHullImpl_Triangle_reserve

// @f4 0x141825fb0
namespace ns_hkArrayBase_hkgpConvexHullImpl_Vertex_reserve_hkgpConvexHull {
struct HashSlot_141826190;
struct HashTable_141826190;

struct HashSlot_141825fb0
{
    uint32_t value;
};

struct HashTable_141825fb0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_141826190*,void*,HashTable_141826190*,int,int);

HashSlot_141825fb0* hkArrayBase_hkgpConvexHullImpl_Vertex_reserve(HashTable_141825fb0* table, HashSlot_141825fb0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_141826190*)slot, key, (HashTable_141826190*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkgpConvexHullImpl_Vertex_reserve_hkgpConvexHull
