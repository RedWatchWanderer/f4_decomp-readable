// Functions of Havok/common/internal/geometryprocessing/mesh/hkgpMesh in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <stdint.h>
#include <type_traits>
#include <new>

// @f4 0x14194aa10
namespace ns_hkgpMesh_squaredDistanceToPoint {
extern const __m128 g_vectorfConstants_33_m128_f32_0;
extern const __m128 g_vectorfConstants_1_m128_f32_0;

struct MeshEdge
{
    void* triangle;
    int index;
    static const MeshEdge& Invalid();
};

extern MeshEdge hkgpTopology_Edge_e_2;
extern uint32_t hkgpTopology_Edge_local_static_guard_2;

inline const MeshEdge& MeshEdge::Invalid()
{
    if ((hkgpTopology_Edge_local_static_guard_2 & 1) == 0)
    {
        hkgpTopology_Edge_local_static_guard_2 |= 1;
        hkgpTopology_Edge_e_2.triangle = 0;
        hkgpTopology_Edge_e_2.index = 0;
    }
    return hkgpTopology_Edge_e_2;
}

class hkgpMesh
{
public:
    struct Location
    {
        hkVector4f normal, point, weights, feature;
        hkSimdFloat32 distanceSquared, signedDistance;
        int type;
        MeshEdge edge;
        Location() : type(0), edge(MeshEdge::Invalid())
        {
            normal.m_quad = _mm_setzero_ps();
            point.m_quad = _mm_setzero_ps();
            weights.m_quad = _mm_setzero_ps();
            distanceSquared.m_real = g_vectorfConstants_33_m128_f32_0;
            signedDistance.m_real = g_vectorfConstants_1_m128_f32_0;
        }
    };
    void locate(const hkVector4f&, Location&, hkBool) const;
    hkSimdFloat32 squaredDistanceToPoint(const hkVector4f&, hkVector4f&, hkVector4fComparison&) const;
};

// src: PC_PDB_2019 0x14194aa10
hkSimdFloat32 hkgpMesh::squaredDistanceToPoint(const hkVector4f& x, hkVector4f& normal, hkVector4fComparison& inside) const
{
    Location location;
    locate(x, location, true);
    inside.m_mask = _mm_cmplt_ps(location.signedDistance.m_real, _mm_setzero_ps());
    normal = location.normal;
    return location.distanceSquared;
}
}   // namespace ns_hkgpMesh_squaredDistanceToPoint

// @f4 0x14194ab00
namespace ns_hkgpMesh_getConvexHull {
struct Object;

struct Object
{
    uint8_t pad0[0x80];
    void* m80; // +0x80
};


void* hkgpMesh_getConvexHull(Object* apArg1)
{
    return apArg1->m80;
}
}   // namespace ns_hkgpMesh_getConvexHull

// @f4 0x14194ab10
namespace ns_hkgpMesh_getConvexHullVolume {
class hkSimdFloat32 { public: hkSimdFloat32() {} __m128 m_real; };
class hkgpConvexHull { public: hkSimdFloat32 getVolume() const; };
class hkgpMesh {
public:
    hkgpConvexHull* getConvexHull() const;
    hkSimdFloat32 getConvexHullVolume() const;
};

// src: PC_PDB_2019 0x14194ab10
hkSimdFloat32 hkgpMesh::getConvexHullVolume() const {
    return getConvexHull()->getVolume();
}
}   // namespace ns_hkgpMesh_getConvexHullVolume

// @f4 0x141974700
namespace ns_hkgpMeshInternals_SimpleCollector_processLeaf {
// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

namespace hkcdDynamicTree {

struct DynamicStoragePtr {};

// CodecRawUlong node: a leaf keeps its user data where an internal node keeps its second child.
struct Node {
    hkVector4f m_aabbMin;
    hkVector4f m_aabbMax;
    hkUlong m_parent;
    hkUlong m_firstChild;
    void* m_leafData;
};

template <typename Storage>
struct Tree {
    struct NodeContext {
        hkVector4f m_aabbMin;
        hkVector4f m_aabbMax;
        const Node* m_node;
        uint32_t m_index;
    };
};

}  // namespace hkcdDynamicTree

namespace hkgpMeshInternals {

struct SimpleCollector {
    hkArrayBase<void*> m_triangles;

    unsigned int processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext& leaf);
};

// src: PC_PDB_2019 0x141974700
unsigned int SimpleCollector::processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext& leaf)
{
    m_triangles._pushBack(hkContainerHeapAllocator_s_alloc, leaf.m_node->m_leafData);
    return 1;
}

}  // namespace hkgpMeshInternals
}   // namespace ns_hkgpMeshInternals_SimpleCollector_processLeaf

// @f4 0x141974760
namespace ns_hkgpMeshInternals_TriangleOverlap_processLeaf {
class hkVector4f { public: __m128 m_quad; };

unsigned int hkcdIntersectTriangleTriangle(const hkVector4f (&a)[3], const hkVector4f (&b)[3]);

struct Vertex { char pad[0x20]; hkVector4f pos; };
struct Triangle { char pad[0x10]; Vertex* v0; Vertex* v1; Vertex* v2; };
struct Node { char pad[0x30]; Triangle* tri; };

struct NodeContext { char aabb[0x20]; Node* m_node; unsigned long long m_index; };

namespace hkgpMeshInternals {
struct TriangleOverlap
{
    unsigned int m_found;
    unsigned int pad[3];
    hkVector4f m_vertices[3];
    unsigned int processLeaf(const NodeContext& leaf);
};

// src: PC_PDB_2019 0x141974760
unsigned int TriangleOverlap::processLeaf(const NodeContext& leaf)
{
    const Triangle* t = leaf.m_node->tri;
    hkVector4f v[3];
    v[0] = t->v0->pos;
    v[1] = t->v1->pos;
    v[2] = t->v2->pos;
    m_found |= hkcdIntersectTriangleTriangle(m_vertices, v);
    return m_found == 0;
}
}
}   // namespace ns_hkgpMeshInternals_TriangleOverlap_processLeaf

// @f4 0x1419747c0
namespace ns_TrianglePairCollector_processLeaves {
extern uint8_t hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserveMore(uint64_t, uint64_t, uint64_t);

uint32_t TrianglePairCollector_processLeaves(int64_t *argument1,int64_t argument2,int64_t argument3)

{

  uint64_t *destination1;

  argument1 = (int64_t *)*argument1;

  if (*(uint32_t *)(argument1 + 1) == (*(uint32_t *)((int64_t)argument1 + 0xc) & 0x3fffffff)) {

    hkArrayUtil_reserveMore((uint64_t)(reinterpret_cast<uintptr_t>(hkContainerHeapAllocator_s_alloc)),(uint64_t)(argument1),(uint64_t)(0x10));

  }

  destination1 = (uint64_t *)((int64_t)(int)argument1[1] * 0x10 + *argument1);

  *(int *)(argument1 + 1) = (int)argument1[1] + 1;

  *destination1 = *(uint64_t *)(*(int64_t *)(argument2 + 0x20) + 0x30);

  destination1[1] = *(uint64_t *)(*(int64_t *)(argument3 + 0x20) + 0x30);

  return static_cast<uint32_t>(1);

}
}   // namespace ns_TrianglePairCollector_processLeaves

// @f4 0x141974840
namespace ns_hkcdTreeQueriesStacks_Dynamic_push_hkgpMesh {
struct Heap;
struct EntryArray;
extern Heap hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(Heap* heap, EntryArray* array, int32_t elementSize);

struct Entry
{
    std::aligned_storage<16, 8>::type data;
};

struct EntryArray
{
    Entry* entries;
    int32_t count;
    int32_t capacityAndFlags;

    Entry* hkcdTreeQueriesStacks_Dynamic_push_hkgpMesh();
};

Entry* EntryArray::hkcdTreeQueriesStacks_Dynamic_push_hkgpMesh()
{
    if (count == (capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, this, sizeof(Entry));

    Entry* entry = &entries[count];
    ++count;
    return entry;
}
}   // namespace ns_hkcdTreeQueriesStacks_Dynamic_push_hkgpMesh

// @f4 0x141974890
namespace ns_hkArray_pushBack_hkgpMeshInternals_ConcaveEdgeJob {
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
}   // namespace ns_hkArray_pushBack_hkgpMeshInternals_ConcaveEdgeJob

// @f4 0x1419748f0
namespace ns_hkArray_hkgpMeshBase_Triangle_hkContainerHeapAllocator_pushBack {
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
}   // namespace ns_hkArray_hkgpMeshBase_Triangle_hkContainerHeapAllocator_pushBack

// @f4 0x141974950
namespace ns_hkArray_hkgpMeshBase_Vertex_hkContainerHeapAllocator_pushBack {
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
}   // namespace ns_hkArray_hkgpMeshBase_Vertex_hkContainerHeapAllocator_pushBack

// @f4 0x1419749b0
namespace ns_hkArray_pushBack_hkArray_hkgpMeshBase_Edge_hkContainerHeapAllocator {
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
}   // namespace ns_hkArray_pushBack_hkArray_hkgpMeshBase_Edge_hkContainerHeapAllocator

// @f4 0x141974a10
namespace ns_hkArray_pushBack_hkgpMesh {
struct Elem
{
    uint64_t q[2];
};

inline void* operator new(size_t, void* p) throw() { return p; }

extern char hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void* allocator, void* array, int elemSize);

struct hkArray
{
    Elem* data;           // 0x00
    int size;                       // 0x08
    int capacityAndFlags;           // 0x0C

    void hkArray_pushBack_hkgpMesh(const Elem* value);
};

void hkArray::hkArray_pushBack_hkgpMesh(const Elem* value)
{
    if (size == (capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, this, 0x10);
    new (&data[size]) Elem(*value);
    ++size;
}
}   // namespace ns_hkArray_pushBack_hkgpMesh

// @f4 0x141974a70
namespace ns_hkArray_hkgpMeshBase_Edge_hkContainerHeapAllocator_pushBack {
struct PairEntry
{
    void* object;
    void* associatedObject;
};

struct EntryArray
{
    PairEntry* entries;
    int32_t size;
    uint32_t capacityAndFlags;
};

struct HeapAllocator;
extern HeapAllocator hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(HeapAllocator* allocator, EntryArray* array, uint32_t elementSize);

void hkArray_hkgpMeshBase_Edge_hkContainerHeapAllocator_pushBack(EntryArray* array, const PairEntry& entry)
{
    if (array->size == static_cast<int32_t>(array->capacityAndFlags & 0x3fffffffu))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, sizeof(PairEntry));
    new (array->entries + array->size) PairEntry(entry);
    ++array->size;
}
}   // namespace ns_hkArray_hkgpMeshBase_Edge_hkContainerHeapAllocator_pushBack

// @f4 0x141974ad0
namespace ns_hkArray_hkgpMeshInternals_Segment_hkContainerHeapAllocator_pushBack {
namespace hkgpMeshInternals {

__declspec(align(16)) struct Segment
{
    unsigned char m_vertices[32];
    unsigned char m_normals[32];
    unsigned char m_offsets[32];
    unsigned char m_offsetsValues[32];
    bool m_valid[2];
    bool m_planar;
    int m_depth;
};

}

class hkMemoryAllocator { };

class hkArrayUtil {
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int elemSize);
};

extern "C" { extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc; }

struct hkArrayBaseSeg
{
    hkgpMeshInternals::Segment* m_data;
    int m_size;
    int m_capacity;
};

// src: PC_PDB_2019 0x141974ad0
void hkArrayPushBack(hkArrayBaseSeg* arr, hkgpMeshInternals::Segment const& e)
{
    int capacity = arr->m_capacity & 0x3fffffff;
    if (arr->m_size == capacity)
    {
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, arr, 144);
    }

    hkgpMeshInternals::Segment* dest = arr->m_data + arr->m_size;
    if (dest)
    {
        *dest = e;
    }
    arr->m_size++;
}
}   // namespace ns_hkArray_hkgpMeshInternals_Segment_hkContainerHeapAllocator_pushBack

// @f4 0x141974c90
namespace ns_hkgpAbstractMeshDefinitions_List_release_hkgpMeshBase_Triangle {
// Frees one element of a block-pooled list: unlinks the element from the owner's list of live elements, then drops
// its block's use count; an unused 0x1020-byte block is unlinked from the owner's block list and returned to the
// Havok container heap. Name unknown.
struct hkgpAbstractMeshDefinitions_List_release_hkgpMeshBase_Triangle_Block
{
    char cStorage[0x1008];                // 000
    hkgpAbstractMeshDefinitions_List_release_hkgpMeshBase_Triangle_Block* pPrev;          // 1008
    hkgpAbstractMeshDefinitions_List_release_hkgpMeshBase_Triangle_Block* pNext;          // 1010
    int iUseCount;                       // 1018
    int iPad101C;                        // 101C
};

struct hkgpAbstractMeshDefinitions_List_release_hkgpMeshBase_Triangle_Element
{
    hkgpAbstractMeshDefinitions_List_release_hkgpMeshBase_Triangle_Element* pNext;        // 00
    hkgpAbstractMeshDefinitions_List_release_hkgpMeshBase_Triangle_Element* pPrev;        // 08
    char cData[0x60];                    // 10
    hkgpAbstractMeshDefinitions_List_release_hkgpMeshBase_Triangle_Block* pBlock;         // 70
};

struct hkgpAbstractMeshDefinitions_List_release_hkgpMeshBase_Triangle_Owner
{
    hkgpAbstractMeshDefinitions_List_release_hkgpMeshBase_Triangle_Block* pBlocks;        // 00
    hkgpAbstractMeshDefinitions_List_release_hkgpMeshBase_Triangle_Element* pElements;    // 08
    int iElementCount;                   // 10

    void hkgpAbstractMeshDefinitions_List_release_hkgpMeshBase_Triangle(hkgpAbstractMeshDefinitions_List_release_hkgpMeshBase_Triangle_Element* apElement);
};

void hkgpAbstractMeshDefinitions_List_release_hkgpMeshBase_Triangle_Owner::hkgpAbstractMeshDefinitions_List_release_hkgpMeshBase_Triangle(hkgpAbstractMeshDefinitions_List_release_hkgpMeshBase_Triangle_Element* apElement)
{
    hkgpAbstractMeshDefinitions_List_release_hkgpMeshBase_Triangle_Element* pNext = apElement->pNext;
    hkgpAbstractMeshDefinitions_List_release_hkgpMeshBase_Triangle_Element* pPrev = apElement->pPrev;
    if (pNext)
    {
        pNext->pPrev = pPrev;
    }
    if (pPrev)
    {
        pPrev->pNext = pNext;
    }
    else
    {
        pElements = pNext;
    }
    --iElementCount;

    hkgpAbstractMeshDefinitions_List_release_hkgpMeshBase_Triangle_Block* pBlock = apElement->pBlock;
    if (--pBlock->iUseCount == 0)
    {
        if (pBlock->pPrev)
        {
            pBlock->pPrev->pNext = pBlock->pNext;
        }
        else
        {
            pBlocks = pBlock->pNext;
        }
        if (pBlock->pNext)
        {
            pBlock->pNext->pPrev = pBlock->pPrev;
        }
        hkContainerHeapAllocator().get(pBlock).blockFree(pBlock, sizeof(hkgpAbstractMeshDefinitions_List_release_hkgpMeshBase_Triangle_Block));
    }
}
}   // namespace ns_hkgpAbstractMeshDefinitions_List_release_hkgpMeshBase_Triangle

// @f4 0x141974d10
namespace ns_hkgpAbstractMeshDefinitions_List_release_hkgpMesh {
// Frees one element of a block-pooled list: unlinks the element from the owner's list of live elements, then drops
// its block's use count; an unused 0x620-byte block is unlinked from the owner's block list and returned to the
// Havok container heap. Name unknown.
struct hkgpAbstractMeshDefinitions_List_release_hkgpMesh_Block
{
    char cStorage[0x608];                // 000
    hkgpAbstractMeshDefinitions_List_release_hkgpMesh_Block* pPrev;          // 608
    hkgpAbstractMeshDefinitions_List_release_hkgpMesh_Block* pNext;          // 610
    int iUseCount;                       // 618
    int iPad61C;                         // 61C
};

struct hkgpAbstractMeshDefinitions_List_release_hkgpMesh_Element
{
    hkgpAbstractMeshDefinitions_List_release_hkgpMesh_Element* pNext;        // 00
    hkgpAbstractMeshDefinitions_List_release_hkgpMesh_Element* pPrev;        // 08
    char cData[0x10];                    // 10
    hkgpAbstractMeshDefinitions_List_release_hkgpMesh_Block* pBlock;         // 20
};

struct hkgpAbstractMeshDefinitions_List_release_hkgpMesh_Owner
{
    hkgpAbstractMeshDefinitions_List_release_hkgpMesh_Block* pBlocks;        // 00
    hkgpAbstractMeshDefinitions_List_release_hkgpMesh_Element* pElements;    // 08
    int iElementCount;                   // 10

    void hkgpAbstractMeshDefinitions_List_release_hkgpMesh(hkgpAbstractMeshDefinitions_List_release_hkgpMesh_Element* apElement);
};

void hkgpAbstractMeshDefinitions_List_release_hkgpMesh_Owner::hkgpAbstractMeshDefinitions_List_release_hkgpMesh(hkgpAbstractMeshDefinitions_List_release_hkgpMesh_Element* apElement)
{
    hkgpAbstractMeshDefinitions_List_release_hkgpMesh_Element* pNext = apElement->pNext;
    hkgpAbstractMeshDefinitions_List_release_hkgpMesh_Element* pPrev = apElement->pPrev;
    if (pNext)
    {
        pNext->pPrev = pPrev;
    }
    if (pPrev)
    {
        pPrev->pNext = pNext;
    }
    else
    {
        pElements = pNext;
    }
    --iElementCount;

    hkgpAbstractMeshDefinitions_List_release_hkgpMesh_Block* pBlock = apElement->pBlock;
    if (--pBlock->iUseCount == 0)
    {
        if (pBlock->pPrev)
        {
            pBlock->pPrev->pNext = pBlock->pNext;
        }
        else
        {
            pBlocks = pBlock->pNext;
        }
        if (pBlock->pNext)
        {
            pBlock->pNext->pPrev = pBlock->pPrev;
        }
        hkContainerHeapAllocator().get(pBlock).blockFree(pBlock, sizeof(hkgpAbstractMeshDefinitions_List_release_hkgpMesh_Block));
    }
}
}   // namespace ns_hkgpAbstractMeshDefinitions_List_release_hkgpMesh

// @f4 0x141974d90
namespace ns_hkgpAbstractMeshDefinitions_List_release_hkgpMeshBase_Vertex {
struct Group {
    uint8_t body[0xe08];
    Group* prev;
    Group* next;
    int32_t count;
};

struct Node {
    Node* prev;
    Node* next;
    uint8_t body[0x50];
    Group* group;
};

struct Allocator {
    void** vtable;
};

struct List {
    Group* head;
    Node* tail;
    int32_t count;
    void Remove(Node* n);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

typedef void (*FreeFn)(Allocator*, Group*, uint32_t);

void List::Remove(Node* n)
{
    Node* p = n->prev;
    Node* nx = n->next;
    if (p) {
        p->next = nx;
    }
    if (nx) {
        nx->prev = p;
    } else {
        tail = p;
    }
    --count;
    Group* g = n->group;
    if (--g->count == 0) {
        Group* gp = g->prev;
        Group* gn = g->next;
        if (gp) {
            gp->next = gn;
        } else {
            head = gn;
        }
        if (g->next) {
            g->next->prev = g->prev;
        }
        ((FreeFn)hkContainerHeapAllocator_s_alloc.vtable[2])(&hkContainerHeapAllocator_s_alloc, g, 0xe20);
    }
}
}   // namespace ns_hkgpAbstractMeshDefinitions_List_release_hkgpMeshBase_Vertex

// @f4 0x141974e10
namespace ns_hkGeometryProcessing_PoolAllocator_release_hkgpMesh {
// The registry node owning a pool entry: doubly linked and reference counted.  src: reasoned name
struct PoolOwner {
    uint8_t pad000[0x608];
    PoolOwner* prev;    // 0x608
    PoolOwner* next;    // 0x610
    uint32_t refCount;  // 0x618
};

// A pool entry: the data block, the size/flags word, and the owning registry node.
// The size/flags word and the registry pointer are shared with the pool's readers.
// src: reasoned name
struct PoolEntry {
    void* data;                     // 0x00
    uint32_t field08;               // 0x08
    volatile int32_t sizeFlags;     // 0x0c
    uint8_t pad010[0x10];
    PoolOwner* volatile owner;      // 0x20
};

// The block allocator's virtual table.  src: reasoned name
struct AllocatorVTable {
    void* pad000[0x10 / 8];
    void (*releaseNode)(void* allocator, void* node, uint32_t size);  // 0x10
    void* pad018;
    void (*releaseBlock)(void* allocator, void* block, uint32_t size);  // 0x20
};

struct Allocator {
    AllocatorVTable* vtable;  // 0x00
};
extern "C" Allocator hkContainerHeapAllocator_s_alloc;

// Releases the entry's data block and unlinks and frees the owning registry node when
// this was its last entry.  src: reasoned name
void hkGeometryProcessing_PoolAllocator_release_hkgpMesh(PoolOwner** head, PoolEntry* entry)
{
    if (entry == NULL)
        return;

    int32_t sizeFlags = entry->sizeFlags;
    entry->field08 = 0;
    if (sizeFlags >= 0)
        hkContainerHeapAllocator_s_alloc.vtable->releaseBlock(&hkContainerHeapAllocator_s_alloc, entry->data,
                                           (uint32_t)(sizeFlags & 0x3fffffff) * 8);

    entry->data = NULL;
    entry->sizeFlags = 0x80000000;

    PoolOwner* owner = entry->owner;
    if (--owner->refCount == 0) {
        if (owner->prev != NULL)
            owner->prev->next = owner->next;
        else
            *head = owner->next;
        if (owner->next != NULL)
            owner->next->prev = owner->prev;
        hkContainerHeapAllocator_s_alloc.vtable->releaseNode(&hkContainerHeapAllocator_s_alloc, owner, 0x620);
    }
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_release_hkgpMesh
