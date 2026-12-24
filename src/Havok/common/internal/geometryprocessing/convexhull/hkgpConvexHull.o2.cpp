// Functions of Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "havok_base.h"
#include <cstdint>
#include <Windows.h>
#include <xmmintrin.h>
#include <windows.h>

// @f4 0x141824060
namespace ns_hkgpAbstractMesh_EdgeIterator_ctor_hkgpConvexHullImpl_Edge {
struct hkgpConvexHullImpl
{
    struct Vertex;
    struct Triangle;
    struct Edge;
};

struct hkgpConvexHullImpl::Vertex
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    int32_t m_coords[3];
};

struct hkgpConvexHullImpl::Triangle
{
    uint64_t unk00;
    uint64_t unk08;
    Vertex* m_vertices[3];
    uint64_t m_links[3];
};

struct hkgpConvexHullImpl::Edge
{
    Triangle* m_triangle;
    int32_t m_index;
    uint32_t m_pad;

    bool isValid() const { return m_triangle != 0; }
    bool isBound() const { return (m_triangle->m_links[m_index] & ~3ULL) != 0; }

    bool isMaster() const
    {
        const Vertex* v0 = m_triangle->m_vertices[m_index];
        const int32_t nextIdx = static_cast<int32_t>((9LL >> (m_index + m_index)) & 3);
        const Vertex* v1 = m_triangle->m_vertices[nextIdx];
        for (int i = 0; i < 3; ++i)
        {
            if (v0->m_coords[i] < v1->m_coords[i])
            {
                return true;
            }
            if (v0->m_coords[i] > v1->m_coords[i])
            {
                return !isBound();
            }
        }
        return true;
    }
};

template <class EDGE, class VERTEX, class TRIANGLE, class ALLOCATOR>
struct hkgpAbstractMesh
{
    struct EdgeIterator
    {
    private:
        EDGE m_edge;

        EdgeIterator(EDGE first);
        void next();
    };
};

// src: PC_PDB_2019 0x141824060
template <>
hkgpAbstractMesh<hkgpConvexHullImpl::Edge, hkgpConvexHullImpl::Vertex, hkgpConvexHullImpl::Triangle, hkContainerHeapAllocator>::EdgeIterator::EdgeIterator(hkgpConvexHullImpl::Edge first)
    : m_edge(first)
{
    if (m_edge.isValid())
    {
        const hkgpConvexHullImpl::Triangle* tri = m_edge.m_triangle;
        const int32_t idx = m_edge.m_index;
        const int32_t nextIdx = static_cast<int32_t>((9LL >> (idx + idx)) & 3);
        const hkgpConvexHullImpl::Vertex* v1 = tri->m_vertices[nextIdx];
        const hkgpConvexHullImpl::Vertex* v0 = tri->m_vertices[idx];
        for (int i = 0; i < 3; ++i)
        {
            if (v0->m_coords[i] < v1->m_coords[i])
            {
                return;
            }
            if (v0->m_coords[i] > v1->m_coords[i])
            {
                if ((tri->m_links[idx] & ~3ULL) != 0)
                {
                    next();
                }
                return;
            }
        }
    }
}
}   // namespace ns_hkgpAbstractMesh_EdgeIterator_ctor_hkgpConvexHullImpl_Edge

// @f4 0x1418242d0
namespace ns_hkgpAbstractMeshDefinitions_List_dtor_hkgpConvexHull {
void hkGeometryProcessing_PoolAllocator_dtor_hkgpConvexHull(void*);
void hkgpAbstractMeshDefinitions_List_reset_hkgpConvexHull(void*);

void hkgpAbstractMeshDefinitions_List_dtor_hkgpConvexHull(void* apArg1)
{
    hkgpAbstractMeshDefinitions_List_reset_hkgpConvexHull(apArg1);
    hkGeometryProcessing_PoolAllocator_dtor_hkgpConvexHull(apArg1);
}
}   // namespace ns_hkgpAbstractMeshDefinitions_List_dtor_hkgpConvexHull

// @f4 0x1418242f0
namespace ns_hkgpAbstractMeshDefinitions_List_dtor_hkgpConvexHull_2 {
void hkGeometryProcessing_PoolAllocator_dtor_hkgpConvexHull_2(void*);
void hkgpAbstractMeshDefinitions_List_reset_hkgpConvexHull_2(void*);

void hkgpAbstractMeshDefinitions_List_dtor_hkgpConvexHull_2(void* apArg1)
{
    hkgpAbstractMeshDefinitions_List_reset_hkgpConvexHull_2(apArg1);
    hkGeometryProcessing_PoolAllocator_dtor_hkgpConvexHull_2(apArg1);
}
}   // namespace ns_hkgpAbstractMeshDefinitions_List_dtor_hkgpConvexHull_2

// @f4 0x141824310
namespace ns_hkGeometryProcessing_PoolAllocator_dtor_hkgpConvexHull {
class hkMemoryAllocator
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Free(void* block, int numBytes) throw();   // 0x10
};

class hkMemoryAllocatorImpl : public hkMemoryAllocator
{
public:
    virtual void Slot0();
};

extern hkMemoryAllocatorImpl hkContainerHeapAllocator_s_alloc;

struct hkgpConvexHullImpl
{
    struct Triangle { char data[0x80]; };
};

namespace hkGeometryProcessing {

template <typename T, int N, typename Allocator>
struct PoolAllocator
{
    struct Pool
    {
        char data[0x1008];
        Pool* m_prev;       // 0x1008
        Pool* m_next;       // 0x1010
        char pad[8];
    };

    ~PoolAllocator();
    Pool* m_firstPool;
};

struct hkContainerHeapAllocator {};

}

using namespace hkGeometryProcessing;

// src: PC_PDB_2019 0x141824310
template <>
PoolAllocator<hkgpConvexHullImpl::Triangle, 32, hkContainerHeapAllocator>::~PoolAllocator()
{
    while (m_firstPool)
    {
        Pool* pool = m_firstPool;
        if (pool->m_prev)
            pool->m_prev->m_next = pool->m_next;
        else
            m_firstPool = pool->m_next;
        if (pool->m_next)
            pool->m_next->m_prev = pool->m_prev;
        hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
        allocator.Free(pool, sizeof(Pool));
    }
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_dtor_hkgpConvexHull

// @f4 0x141824380
namespace ns_hkGeometryProcessing_PoolAllocator_dtor_hkgpConvexHull_2 {
// src: PC_PDB_2019 0x141824380
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

struct PoolBlock
{
	char m_data[0xa08];
	PoolBlock* m_pPrev;
	PoolBlock* m_pNext;
	char m_tail[8];
};

class PoolD2
{
public:
	PoolBlock* m_pFreeList;

	~PoolD2();
};

PoolD2::~PoolD2()
{
	while (m_pFreeList)
	{
		PoolBlock* p = m_pFreeList;
		if (p->m_pPrev)
			p->m_pPrev->m_pNext = p->m_pNext;
		else
			m_pFreeList = p->m_pNext;
		if (p->m_pNext)
			p->m_pNext->m_pPrev = p->m_pPrev;
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(p, sizeof(PoolBlock));
	}
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_dtor_hkgpConvexHull_2

// @f4 0x1418243f0
namespace ns_hkArray_hkgpConvexHullImpl_Triangle_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1418243f0)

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
}   // namespace ns_hkArray_hkgpConvexHullImpl_Triangle_hkContainerHeapAllocator_dtor

// @f4 0x141824450
namespace ns_hkArray_hkgpConvexHullImpl_Vertex_hkContainerHeapAllocator_dtor_hkgpConvexHull {
// src: PC_PDB_2019 0x140060630 (twin 0x141824450)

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
}   // namespace ns_hkArray_hkgpConvexHullImpl_Vertex_hkContainerHeapAllocator_dtor_hkgpConvexHull

// @f4 0x1418244b0
namespace ns_hkArray_hkgpConvexHullImpl_Edge_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x1418244b0

struct hkContainerHeapAllocator
{
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqSize);
    virtual void bufFree(void* buf, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hkgpConvexHullImpl
{
public:
    struct Edge
    {
        int m_vertexA;
        int m_vertexB;
        int m_triangleA;
        int m_triangleB;
    };
};

template <typename T>
class hkArrayBase
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename A>
class hkArray : public hkArrayBase<T>
{
public:
    ~hkArray();
};

template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
    int capacityAndFlags = this->m_capacityAndFlags;
    this->m_size = 0;
    if (capacityAndFlags >= 0)
    {
        hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
        allocator.bufFree(this->m_data, (capacityAndFlags & 0x3FFFFFFF) * (int)sizeof(T));
    }
    this->m_data = 0;
    this->m_capacityAndFlags = (int)0x80000000u;
}

template class hkArray<hkgpConvexHullImpl::Edge, hkContainerHeapAllocator>;
}   // namespace ns_hkArray_hkgpConvexHullImpl_Edge_hkContainerHeapAllocator_dtor

// @f4 0x141824510
namespace ns_hkArray_EdgeCollapseData_hkContainerTempAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141824510)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_EdgeCollapseData_hkContainerTempAllocator_dtor

// @f4 0x141824570
namespace ns_hkArray_EdgeData_hkContainerTempAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141824570)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_EdgeData_hkContainerTempAllocator_dtor

// @f4 0x1418245d0
namespace ns_hkArray_hkgpConvexHullImpl_SortedEdge_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1418245d0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[3];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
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
}   // namespace ns_hkArray_hkgpConvexHullImpl_SortedEdge_hkContainerHeapAllocator_dtor

// @f4 0x141824630
namespace ns_hkArray_hkgpConvexHullImpl_SortedTriangle_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141824630)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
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
}   // namespace ns_hkArray_hkgpConvexHullImpl_SortedTriangle_hkContainerHeapAllocator_dtor

// @f4 0x141824690
namespace ns_hkArray_hkgpConvexHullImpl_Vertex_hkContainerHeapAllocator_dtor_hkgpConvexHull_2 {
// src: PC_PDB_2019 0x140060630 (twin 0x141824690)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[8];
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
}   // namespace ns_hkArray_hkgpConvexHullImpl_Vertex_hkContainerHeapAllocator_dtor_hkgpConvexHull_2

// @f4 0x1418246f0
namespace ns_hkArray_VertexInfo_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1418246f0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[6];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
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
}   // namespace ns_hkArray_VertexInfo_hkContainerHeapAllocator_dtor

// @f4 0x141824750
namespace ns_hkArray_dtor_hkgpConvexHull {
// src: PC_PDB_2019 0x141572400 (twin 0x141824750)

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct InnerArr {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;


    ~InnerArr() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 4);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArray {
    InnerArr* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray();
};

hkArray::~hkArray() {
    InnerArr* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~InnerArr();
    }
    m_size = 0;
    if ((m_capacityAndFlags & 0x80000000) == 0) {
        reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
            m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(InnerArr)));
    }
    m_data = nullptr;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_dtor_hkgpConvexHull

// @f4 0x141824810
namespace ns_hkArray_dtor_hkgpConvexHull_2 {
// The engine's memory manager: releases a block of the given size.
class MemoryAllocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Free(void* block, uint32_t size);
};

// A small growable list; the top bit of capacity marks storage that must not be freed.
struct ItemList {
    void* data;             // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0C
};

struct ListArray {
    ItemList* data;   // 0x00
    uint32_t size;              // 0x08
    uint32_t capacity;          // 0x0C
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

static inline MemoryAllocator* Allocator()
{
    return reinterpret_cast<MemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
}

void hkArray_dtor_hkgpConvexHull(ListArray* array)
{
    ItemList* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList& entry = items[index];
        uint32_t capacity = entry.capacity;
        entry.size = 0;
        if ((int)capacity >= 0)
            Allocator()->Free(entry.data, (capacity & 0x3fffffff) * 16);
        entry.data = 0;
        entry.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        Allocator()->Free(array->data, (capacity & 0x3fffffff) * 16);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace ns_hkArray_dtor_hkgpConvexHull_2

// @f4 0x1418248d0
namespace ns_hkArray_hkFourTransposedPointsf_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1418248d0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[6];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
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
}   // namespace ns_hkArray_hkFourTransposedPointsf_hkContainerHeapAllocator_dtor

// @f4 0x141824930
namespace ns_hkArray_hkSphere_hkContainerTempAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141824930)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkSphere_hkContainerTempAllocator_dtor

// @f4 0x141824a60
namespace ns_hkInplaceArray_unsigned_short_32_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x141824a60
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkContainerTempAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;
extern hkContainerTempAllocator hkContainerTempAllocator_s_alloc;

class Unnamed;

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x141824a60
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x141824a60
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArray<Unnamed, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace ns_hkInplaceArray_unsigned_short_32_hkContainerHeapAllocator_dtor

// @f4 0x141824ac0
namespace ns_hkLocalArray_VertexInfo_dtor {
// src: placeholder name for hkLocalArray destructor hkLocalArray_VertexInfo_dtor (hkLifoAllocator inline blockFree; shape from local disassembly)
extern "C" __declspec(dllimport) void *__stdcall TlsGetValue(unsigned long index);
extern unsigned int hkMemoryRouter_s_memoryRouter;
struct hkMemoryAllocatorStub {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void bufFree(void *p, int numBytes);
};
struct hkContainerHeapAllocatorStub : hkMemoryAllocatorStub { };
extern hkContainerHeapAllocatorStub hkContainerHeapAllocator_s_alloc;
class hkLifoAllocator {
public:
    void blockFree(void *p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (char *)p + numBytes == m_cur && m_firstNonLifoEnd != p)
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }
protected:
    void slowBlockFree(void *p, int numBytes);
    char pad0[0x10];
    int m_slabSize; int pad1;
    void *m_cur; char pad2[8];
    void *m_firstNonLifoEnd;
};
struct hkLocalArrayStub {
    char *m_data; int m_size; int m_capacityAndFlags; char *m_localMemory; int m_initialCapacity;
    ~hkLocalArrayStub();
};
hkLocalArrayStub::~hkLocalArrayStub()
{
    if (m_localMemory == m_data) m_size = 0;
    int numBytes = (m_initialCapacity * (3 << 4) + 127) & ~127;
    ((hkLifoAllocator *)TlsGetValue(hkMemoryRouter_s_memoryRouter))->blockFree(m_localMemory, numBytes);
    m_size = 0;
    if (m_capacityAndFlags >= 0)
        static_cast<hkMemoryAllocatorStub &>(hkContainerHeapAllocator_s_alloc).bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (3 << 4));
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkLocalArray_VertexInfo_dtor

// @f4 0x141824b80
namespace ns_hkLocalBuffer_hkMxVector_4_dtor {
extern DWORD hkMemoryRouter_s_memoryRouter;

class hkLifoAllocator
{
public:
    class Implementation;
    Implementation* m_impl;
    void* m_slabAllocator;
    int m_slabSize;
    char* m_cur;
    char* m_end;
    char* m_firstNonLifoEnd;

protected:
    void slowBlockFree(void* p, int numBytes);

public:
    void blockFree(void* p, int numBytes)
    {
        int alignedSize = (numBytes + 15) & ~15;
        if (numBytes <= m_slabSize &&
            static_cast<char*>(p) + alignedSize == m_cur &&
            m_firstNonLifoEnd != p)
            m_cur = static_cast<char*>(p);
        else
            slowBlockFree(p, alignedSize);
    }
};

template <typename T>
class hkFixedArray
{
protected:
    T* m_data;
    int m_size;
};

template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
    ~hkLocalBuffer();
};

template <int M>
class hkMxVector {
    __m128 m_vec[M];
};

// src: PC_PDB_2019 0x141824b80
template <>
hkLocalBuffer<hkMxVector<4>>::~hkLocalBuffer()
{
    int numBytes = (m_size * static_cast<int>(sizeof(hkMxVector<4>)) + 127) & ~127;
    hkMxVector<4>* p = m_data;
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    allocator->blockFree(p, numBytes);
}
}   // namespace ns_hkLocalBuffer_hkMxVector_4_dtor

// @f4 0x141824bf0
namespace ns_hkPointerMap_dtor_hkgpConvexHull {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_hkMap(void*);
void hkMapBase_clearAndDeallocate_hkMap(void*, void*);

void hkPointerMap_dtor_hkgpConvexHull(void* apArg1)
{
    hkMapBase_clearAndDeallocate_hkMap(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_hkMap(apArg1);
}
}   // namespace ns_hkPointerMap_dtor_hkgpConvexHull

// @f4 0x141824c20
namespace ns_hkPointerMap_hkgpConvexHullImpl_Vertex_int_hkContainerHeapAllocator_dtor {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_hkMap(void*);
void hkMapBase_clearAndDeallocate_hkMap(void*, void*);

void hkPointerMap_hkgpConvexHullImpl_Vertex_int_hkContainerHeapAllocator_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate_hkMap(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_hkMap(apArg1);
}
}   // namespace ns_hkPointerMap_hkgpConvexHullImpl_Vertex_int_hkContainerHeapAllocator_dtor

// @f4 0x141824c50
namespace ns_hkPointerMap_dtor_hkgpConvexHull_2 {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_hkMap(void*);
void hkMapBase_clearAndDeallocate_hkMap(void*, void*);

void hkPointerMap_dtor_hkgpConvexHull_2(void* apArg1)
{
    hkMapBase_clearAndDeallocate_hkMap(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_hkMap(apArg1);
}
}   // namespace ns_hkPointerMap_dtor_hkgpConvexHull_2

// @f4 0x141824c80
namespace ns_hkgpAbstractMesh_dtor_hkgpConvexHull {
extern void* hkgpAbstractMesh_vftable_2;
extern void* hkBaseObject_vftable;

struct MeshPartA
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct MeshPartB
{
    uint64_t unk00;
};

struct MeshObject
{
    void** vtable;
    uint64_t unk08;
    MeshPartA partA;
    MeshPartB partB;
};

void hkgpAbstractMeshDefinitions_List_reset_hkgpConvexHull(MeshPartB* part);
void hkGeometryProcessing_PoolAllocator_dtor_hkgpConvexHull(MeshPartB* part);
void hkgpAbstractMeshDefinitions_List_reset_hkgpConvexHull_2(MeshPartA* part);
void hkGeometryProcessing_PoolAllocator_dtor_hkgpConvexHull_2(MeshPartA* part);

void hkgpAbstractMesh_dtor_hkgpConvexHull(MeshObject* self)
{
    self->vtable = &hkgpAbstractMesh_vftable_2;
    hkgpAbstractMeshDefinitions_List_reset_hkgpConvexHull(&self->partB);
    hkGeometryProcessing_PoolAllocator_dtor_hkgpConvexHull(&self->partB);
    hkgpAbstractMeshDefinitions_List_reset_hkgpConvexHull_2(&self->partA);
    hkGeometryProcessing_PoolAllocator_dtor_hkgpConvexHull_2(&self->partA);
    self->vtable = &hkBaseObject_vftable;
}
}   // namespace ns_hkgpAbstractMesh_dtor_hkgpConvexHull

// @f4 0x141824ce0
namespace ns_hkgpConvexHullImpl_dtor {
// src: PC_PDB_2019 0x141824ce0

// The hull keeps its state in a small mesh of lists, three growable arrays and a
// cached build configuration; the destructor clears the hull and releases the arrays.

extern "C" void hkgpConvexHullImpl_reset(void* self, bool clear);   // hkgpConvexHullImpl::reset
extern "C" void hkgpAbstractMeshDefinitions_List_reset_hkgpConvexHull(void* list);               // List<Triangle>::reset
extern "C" void hkgpAbstractMeshDefinitions_List_reset_hkgpConvexHull_2(void* list);               // List<Vertex>::reset
extern "C" void hkGeometryProcessing_PoolAllocator_dtor_hkgpConvexHull(void* allocator);          // ~PoolAllocator<Triangle>
extern "C" void hkGeometryProcessing_PoolAllocator_dtor_hkgpConvexHull_2(void* allocator);          // ~PoolAllocator<Vertex>

extern "C" unsigned char hkgpAbstractMesh_vftable_2[];   // hkgpAbstractMesh vftable
extern "C" unsigned char hkBaseObject_vftable[];   // hkBaseObject vftable

// The Havok heap allocator interface; the block release entry is vtable slot 4.
class hkMemoryAllocator
{
public:
    virtual void unused00();
    virtual void unused08();
    virtual void unused10();
    virtual void unused18();
    virtual void blockFree(void* memory, int numBytes);
};

// The heap allocator the hull arrays release their storage to.
extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];

// A growable Havok array: the top bit of the capacity word marks storage the array
// does not own and must not release.
template <typename T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray() throw()
    {
        m_size = 0;

        if (m_capacityAndFlags >= 0)
        {
            hkMemoryAllocator& alloc = *(hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
            alloc.blockFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        }

        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;                  // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0c
};

struct hkVector4f
{
    float m_quad[4];
};

// Three transposed points held as three 16-byte vectors.
struct hkFourTransposedPointsf
{
    hkVector4f m_planes[3];
};

// A pool-backed list of the mesh: the pool allocator object sits at its start.
struct hkgpMeshList
{
    void* m_pool00;
    void* m_pool08;
    void* m_pool10;
};

// One vertex of the mesh.
struct hkgpMeshVertex
{
    unsigned char m_bytes[64];
};

// The working mesh of the hull: a referenced object of vertices and triangles.
struct hkgpConvexHullMesh
{
    void* m_vfptr;                          // 0x00
    unsigned int m_referenceCount;          // 0x08
    unsigned short m_memSize;               // 0x0c
    unsigned short m_memFlags;              // 0x0e
    hkgpMeshList m_vertices;                // 0x10
    hkgpMeshList m_triangles;               // 0x28

    ~hkgpConvexHullMesh() throw()
    {
        m_vfptr = hkgpAbstractMesh_vftable_2;

        hkgpAbstractMeshDefinitions_List_reset_hkgpConvexHull(&m_triangles);
        hkGeometryProcessing_PoolAllocator_dtor_hkgpConvexHull(&m_triangles);
        hkgpAbstractMeshDefinitions_List_reset_hkgpConvexHull_2(&m_vertices);
        hkGeometryProcessing_PoolAllocator_dtor_hkgpConvexHull_2(&m_vertices);

        m_vfptr = hkBaseObject_vftable;
    }
};

// Cached settings the hull was built with.
struct hkgpConvexHullBuildConfig
{
    unsigned char m_bytes[16];
};

class hkgpConvexHullImpl
{
public:
    ~hkgpConvexHullImpl();

    hkgpConvexHullBuildConfig m_config;             // 0x00
    void* m_hull;                                   // 0x10
    hkgpConvexHullMesh m_mesh;                      // 0x18
    hkArray<hkgpMeshVertex> m_pendings;             // 0x58
    hkArray<hkVector4f> m_planes;                   // 0x68
    hkArray<hkFourTransposedPointsf> m_supportCache; // 0x78
};

// src: PC_PDB_2019 0x141824ce0
hkgpConvexHullImpl::~hkgpConvexHullImpl()
{
    hkgpConvexHullImpl_reset(this, false);
}
}   // namespace ns_hkgpConvexHullImpl_dtor

// @f4 0x141824e30
namespace ns_hkgpConvexHull_operator_new {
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

void hkgpConvexHull_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkgpConvexHull_operator_new

// @f4 0x141824e60
namespace ns_hkgpConvexHullImpl_operator_new {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkgpConvexHullImpl_operator_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x1f0));
  return;
}
}   // namespace ns_hkgpConvexHullImpl_operator_new

// @f4 0x141824e90
namespace ns_hkArrayBase_hkVector4f_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkArrayBase_hkVector4f_operator_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkArrayBase_hkVector4f_operator_delete

// @f4 0x141824ed0
namespace ns_hkgpAbstractMesh_operator_delete_hkgpConvexHull {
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

void hkgpAbstractMesh_operator_delete_hkgpConvexHull(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkgpAbstractMesh_operator_delete_hkgpConvexHull

// @f4 0x141824f20
namespace ns_hkgpConvexHull_operator_delete {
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

void hkgpConvexHull_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkgpConvexHull_operator_delete

// @f4 0x141824f70
namespace ns_hkgpConvexHullImpl_operator_delete {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct Dispatcher
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t value);
};

struct ThreadState
{
    uint8_t unk00[0x58];
    Dispatcher* unk58;
};

void hkgpConvexHullImpl_operator_delete(void* object)
{
    if (object == 0)
        return;

    ThreadState* state = (ThreadState*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    state->unk58->unk10(object, 0x1f0);
}
}   // namespace ns_hkgpConvexHullImpl_operator_delete
