// Functions of Havok/common/internal/geometryprocessing/indexedmesh/hkgpIndexedMesh in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x14197d160
namespace ns_hkGeometryProcessing_HashTable_remove_int_hkgpIndexedMesh_EdgeMatch {
// hkGeometryProcessing::HashTable<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>::remove(int, const EdgeMatch&)
// src: PC_PDB_2019 0x14197d160 (function and parameter names)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/hkGeometryProcessing.h, hkGeometryProcessing.inl (HashTable, remove)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/IndexedMesh/hkgpIndexedMesh.h (hkgpIndexedMeshDefinitions, EdgeMatch)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/Topology/hkgpTopology.h (hkgpTopology::Edge: canBind, start, end)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h (hkgpAbstractMeshDefinitions)
// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/hkGeometryProcessing.h, hkGeometryProcessing.inl, Topology/hkgpTopology.h,
//      AbstractMesh/hkgpAbstractMesh.h (every line used from those files reads the same; hkgpIndexedMesh.h is only in the 2013.2.0 SDK)

struct hkgpAbstractMeshDefinitions
{
    typedef hkUlong Uid;

    template <typename T, typename BASE>
    struct List
    {
        struct Item : public BASE
        {
            __forceinline T* next() const { return (m_next); }
            __forceinline T* prev() const { return (m_prev); }

        private:
            T* m_next;
            T* m_prev;
        };
    };

    template <typename VERTEX, typename BASE>
    struct Vertex : public List<VERTEX, BASE>::Item
    {
        typedef typename List<VERTEX, BASE>::Item tBase;
    };

    template <typename TRIANGLE, typename BASE, typename VERTEX>
    struct Triangle : public List<TRIANGLE, BASE>::Item
    {
        typedef typename List<TRIANGLE, BASE>::Item tBase;

        __forceinline VERTEX vertex(int i) const { return (m_vertices[i]); }
        __forceinline VERTEX& vertex(int i) { return (m_vertices[i]); }
        __forceinline Uid link(int i) const { return (m_links[i]); }
        __forceinline Uid& link(int i) { return (m_links[i]); }

    private:
        VERTEX m_vertices[3];
        Uid m_links[3];
    };
};

class hkgpTopology
{
public:
    typedef hkUlong Uid;

    template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEX_MEMBER = VERTEX*>
    struct Edge
    {
    public:
        typedef VERTEX tVertex;
        typedef VERTEX_MEMBER tMVertex;
        typedef TRIANGLE tTriangle;

    protected:
        static __forceinline unsigned ip1mod3(unsigned i) { return ((0x09 >> (i << 1)) & 3); }

    public:
        __forceinline Edge() {}
        __forceinline Edge(tTriangle* t, unsigned i) : m_triangle(t), m_index(i) {}

        __forceinline TRIANGLE* triangle() const { return (m_triangle); }
        __forceinline tMVertex& start() const { return (m_triangle->vertex(m_index)); }
        __forceinline tMVertex& end() const { return (m_triangle->vertex(ip1mod3(m_index))); }
        __forceinline bool isValid() const { return (triangle() != 0); }

        /// check if this edge can be bound to another
        __forceinline bool canBind(const Edge& edge) const { return ((!edge.isValid()) || ((start() == edge.end()) && (end() == edge.start()))); }

    protected:
        tTriangle* m_triangle;
        hkUint32 m_index;
    };
};

struct hkgpIndexedMeshDefinitions
{
    struct VertexBase
    {
    };

    struct Vertex : public hkgpAbstractMeshDefinitions::Vertex<Vertex, VertexBase>
    {
        hkUlong m_index;
        hkInt32 m_lidx;
        hkInt32 m_numRefs;
    };

    struct BaseTriangle
    {
    };

    struct Triangle : public hkgpAbstractMeshDefinitions::Triangle<Triangle, BaseTriangle, Vertex*>
    {
        hkUlong m_index;
        hkInt32 m_set;
        hkInt32 m_material;
        hkInt32 m_flags;
        hkInt32 m_lidx;
    };

    struct Edge : public hkgpTopology::Edge<Edge, Vertex, Triangle>
    {
        Edge() : hkgpTopology::Edge<Edge, Vertex, Triangle>() {}
        Edge(Triangle* t, unsigned e) : hkgpTopology::Edge<Edge, Vertex, Triangle>(t, e) {}
    };
};

struct hkGeometryProcessing
{
    /// A simple hash table providing fast value lookup
    template <typename ItemType, typename ContainerAlloc = hkContainerHeapAllocator>
    class HashTable
    {
    public:
        /// lookup a bucket given an hash
        __forceinline hkArray<ItemType, ContainerAlloc>& lookupBucket(int hash) { return (m_buckets[((unsigned)hash) % m_buckets.getSize()]); }

        /// remove an item given an hash and a value
        void remove(int hash, const ItemType& value);

    public:
        hkArray<hkArray<ItemType, ContainerAlloc>, ContainerAlloc> m_buckets;
        int m_numItems;
    };
};

class hkgpIndexedMesh
{
public:
    typedef hkgpIndexedMeshDefinitions::Edge Edge;

    // Edge matching
    struct EdgeMatch
    {
        __forceinline bool operator==(const EdgeMatch& other) const { return (m_edge.canBind(other.m_edge)); }
        Edge m_edge;
    };
};

template <>
void hkGeometryProcessing::HashTable<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>::remove(int hash, const hkgpIndexedMesh::EdgeMatch& value)
{
    --m_numItems;
    hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>& values = lookupBucket(hash);
    const int index = values.indexOf(value);
    if (index >= 0)
        values.removeAt(values.indexOf(value));
}
}   // namespace ns_hkGeometryProcessing_HashTable_remove_int_hkgpIndexedMesh_EdgeMatch

// @f4 0x14197d3a0
namespace ns_hkgpIndexedMeshInternals_DefaultEdgeCollapseInterface_removeTriangle {
namespace hkgpIndexedMeshDefinitions
{
struct Vertex;
}

namespace hkgpIndexedMeshInternals
{

struct DefaultEdgeCollapseInterface
{
    virtual void removeTriangle(hkgpIndexedMeshDefinitions::Vertex* vertex);
};

// src: PC_PDB_2019 0x14197d3a0
void DefaultEdgeCollapseInterface::removeTriangle(hkgpIndexedMeshDefinitions::Vertex* vertex)
{
}

} // namespace hkgpIndexedMeshInternals
}   // namespace ns_hkgpIndexedMeshInternals_DefaultEdgeCollapseInterface_removeTriangle

// @f4 0x14197d3b0
namespace ns_hkgpIndexedMeshInternals_DefaultEdgeCollapseInterface_removeVertex {
namespace hkgpIndexedMeshDefinitions {
// src: PC_PDB_2019 (hkgpIndexedMeshDefinitions::Vertex), 32 bytes
struct Vertex {
    uint8_t m_data[32];
};
}

namespace hkgpIndexedMeshInternals {
// src: PC_PDB_2019 (DefaultEdgeCollapseInterface), 8 bytes
class DefaultEdgeCollapseInterface {
public:
    virtual void removeVertex(hkgpIndexedMeshDefinitions::Vertex* apVertex);
};
}

// The default collapse interface keeps no vertex state.
// src: PC_PDB_2019 0x14197d3b0
void hkgpIndexedMeshInternals::DefaultEdgeCollapseInterface::removeVertex(hkgpIndexedMeshDefinitions::Vertex* apVertex)
{
}
}   // namespace ns_hkgpIndexedMeshInternals_DefaultEdgeCollapseInterface_removeVertex

// @f4 0x14197d3c0
namespace ns_hkArray_reserve_hkgpIndexedMesh {
struct HashSlot_14197bf10;
struct HashTable_14197bf10;
struct HashSlot_1414b1e40;
struct HashTable_1414b1e40;

struct HashSlot_14197d3c0
{
    uint32_t value;
};

struct HashTable_14197d3c0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(HashSlot_14197bf10*, void*, HashTable_14197bf10*, int, int);

HashSlot_14197d3c0* hkArray_reserve_hkgpIndexedMesh(HashTable_14197d3c0* table, HashSlot_14197d3c0* slot, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(reinterpret_cast<HashSlot_14197bf10*>((HashSlot_1414b1e40*)slot), reinterpret_cast<char*>(&hkContainerHeapAllocator_s_alloc), reinterpret_cast<HashTable_14197bf10*>((HashTable_1414b1e40*)table), capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArray_reserve_hkgpIndexedMesh

// @f4 0x14197d440
namespace ns_hkArray_reserveExactly_hkgpIndexedMesh {
enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };

struct hkResult
{
    hkResult(hkResultEnum e) throw() : m_enum(e) {}
    hkResultEnum m_enum;
};

class hkMemoryAllocator;

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkgpIndexedMeshDefinitions { struct Triangle; };

template <typename T>
class hkArrayBase
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

    T* m_data;              // 0x00
    int m_size;             // 0x08
    int m_capacityAndFlags; // 0x0c
};

struct hkContainerHeapAllocator {};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    hkResult reserveExactly(int size);
};

// src: PC_PDB_2019 0x14197d440
template <>
hkResult hkArray<hkgpIndexedMeshDefinitions::Triangle*, hkContainerHeapAllocator>::reserveExactly(int size)
{
    if (this->getCapacity() < size)
        return hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, size, sizeof(void*));
    return hkResult(HK_SUCCESS);
}
}   // namespace ns_hkArray_reserveExactly_hkgpIndexedMesh

// @f4 0x14197d4a0
namespace ns_hkGeometryProcessing_HashTable_setBucketsCount_hkgpIndexedMesh {
struct Elem16 {
    hkUint64 a;
    hkUint64 b;
};

struct BucketTable {
    hkArray<hkArray<Elem16>> m_buckets;
    int m_count;

    void hkGeometryProcessing_HashTable_setBucketsCount_hkgpIndexedMesh(int numBuckets);
};

void BucketTable::hkGeometryProcessing_HashTable_setBucketsCount_hkgpIndexedMesh(int numBuckets) {
    m_buckets.clear();
    m_count = 0;
    m_buckets.setSize(numBuckets);
    for (int i = 0; i < numBuckets; ++i) {
        m_buckets[i].clear();
    }
}
}   // namespace ns_hkGeometryProcessing_HashTable_setBucketsCount_hkgpIndexedMesh

// @f4 0x14197d640
namespace ns_hkArray_setSize_hkgpIndexedMesh {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    // Resizes to n elements, destroying removed ones and default-constructing new ones.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x14197d640
    void setSize(int n)
    {
        this->_setSize(Allocator::get(this), n);
    }

    hkArray()
    {
        this->m_data = 0;
        this->m_size = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};

class hkgpIndexedMesh
{
public:
    // A 16-byte edge match record.
    struct EdgeMatch
    {
        uint64_t unk00;
        uint64_t unk08;
    };
};

template void hkArray<hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>, hkContainerHeapAllocator>::setSize(int n);
}   // namespace ns_hkArray_setSize_hkgpIndexedMesh

// @f4 0x14197d810
namespace ns_hkgpIndexedMeshInternals_DefaultEdgeCollapseInterface_validTriangleSet {
namespace hkgpIndexedMeshDefinitions {
// src: PC_PDB_2019 (hkgpIndexedMeshDefinitions::Vertex), 32 bytes
struct Vertex {
    uint8_t m_data[32];
};

// src: PC_PDB_2019 (hkgpIndexedMeshDefinitions::Triangle)
struct Triangle {
    uint8_t m_data[16];
};
}

// src: PC_PDB_2019 (hkArrayBase<T>)
template <class T>
class hkArrayBase {
public:
    uint8_t m_data[16];
};

namespace hkgpIndexedMeshInternals {
// src: PC_PDB_2019 (DefaultEdgeCollapseInterface), 8 bytes
class DefaultEdgeCollapseInterface {
public:
    virtual bool validTriangleSet(const hkArrayBase<hkgpIndexedMeshDefinitions::Triangle*>& triangles,
                                  const hkgpIndexedMeshDefinitions::Vertex* apVertexA,
                                  const hkgpIndexedMeshDefinitions::Vertex* apVertexB);
};
}

// Any triangle set is acceptable to the default interface.
// src: PC_PDB_2019 0x14197d810
bool hkgpIndexedMeshInternals::DefaultEdgeCollapseInterface::validTriangleSet(const hkArrayBase<hkgpIndexedMeshDefinitions::Triangle*>& triangles,
                                                                              const hkgpIndexedMeshDefinitions::Vertex* apVertexA,
                                                                              const hkgpIndexedMeshDefinitions::Vertex* apVertexB)
{
    return true;
}
}   // namespace ns_hkgpIndexedMeshInternals_DefaultEdgeCollapseInterface_validTriangleSet

// @f4 0x14197d820
namespace ns_hkgpAbstractMeshDefinitions_Triangle_vertex {
// src: PC_PDB_2019 0x14197d820

struct VertexBase
{
    int unk00;
    int unk04;
};

struct Vertex : VertexBase
{
    unsigned __int64 m_index;
    int m_lidx;
    int m_numRefs;
};

struct Triangle
{
    __int64 unk00;
    __int64 unk08;
    Vertex* m_vertices[1];
};

Vertex* hkgpAbstractMeshDefinitions_Triangle_vertex(const Triangle* p, int i)
{
    return p->m_vertices[i];
}
}   // namespace ns_hkgpAbstractMeshDefinitions_Triangle_vertex
