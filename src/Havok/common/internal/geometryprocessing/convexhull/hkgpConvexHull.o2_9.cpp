// Functions of Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x14182c260
namespace ns_hkgpConvexHullImpl_mustHaveIndex {
extern char string_1506;
extern char string_1507;
extern char string_1508;
void hkErrStream_ctor(void*,char*,uint32_t);
void* hkOstream_operator_shl_hkOStream_2(void* stream, const char* text);
void* hkOstream_operator_shl_u_int(void*,int32_t);
int hkError_messageError(uint32_t,char*,const char*,uint32_t);
void hkErrStream_dtor(void* buffer);

struct IndexedObject {
    uint8_t unk00[0x1e8];
    int index;
    uint8_t unk1ec;
    uint8_t unk1ed;
    uint8_t hasIndex;
};

void hkgpConvexHullImpl_mustHaveIndex(IndexedObject* object)
{
    if (object->hasIndex == 0) {
        uint8_t buffer[0x200];
        uint8_t stream[0x20];
        hkErrStream_ctor(stream, (char*)buffer, 0x200);
        void* s = hkOstream_operator_shl_hkOStream_2(stream, &string_1506);
        s = hkOstream_operator_shl_u_int(s, object->index);
        hkOstream_operator_shl_hkOStream_2(s, &string_1507);
        if (hkError_messageError(0x79f9d886, (char*)buffer, &string_1508, 0x166)) {
            __debugbreak();
        }
        hkErrStream_dtor(stream);
    }
}
}   // namespace ns_hkgpConvexHullImpl_mustHaveIndex

// @f4 0x14182c2f0
namespace ns_hkgpConvexHullImpl_mustHaveMassProperties {
struct MassProperties {
    uint8_t unk00[0x1e8];
    int32_t massIndex;
    uint8_t hasData;
};

struct MessageBuilder {
    uint8_t unk00[0x20];
    char buffer[0x200];
};

extern char string_1508;
extern char string_1510;

void hkErrStream_ctor(void* builder, char* buffer, uint32_t size);
void* hkOstream_operator_shl_hkOStream_2(void* cursor, const char* text);
void* hkOstream_operator_shl_u_int(void* cursor, int32_t value);
int hkError_messageError(uint32_t code, char* message, const char* file, uint32_t line);
void hkErrStream_dtor(void* builder);

void hkgpConvexHullImpl_mustHaveMassProperties(MassProperties* holder)
{
    if (holder->hasData == 0) {
        MessageBuilder builder;
        hkErrStream_ctor(builder.unk00, builder.buffer, 0x200);
        void* cursor = hkOstream_operator_shl_hkOStream_2(builder.unk00, "No mass properties available (");
        cursor = hkOstream_operator_shl_u_int(cursor, holder->massIndex);
        hkOstream_operator_shl_hkOStream_2(cursor, &string_1510);
        if (hkError_messageError(0x79f9d887, builder.buffer, &string_1508, 0x16e)) {
            __debugbreak();
        }
        hkErrStream_dtor(builder.unk00);
    }
}
}   // namespace ns_hkgpConvexHullImpl_mustHaveMassProperties

// @f4 0x14182c3f0
namespace ns_hkgpAbstractMesh_EdgeIterator_next_hkgpConvexHull {
namespace hkgpConvexHullImpl
{
    struct __declspec(align(16)) Vertex
    {
        Vertex* m_next;
        Vertex* m_prev;
        float m_source[4];
        int m_x[3];

        int compare(const Vertex& other) const
        {
            for (int coordinate = 0; coordinate < 3; ++coordinate)
            {
                if (m_x[coordinate] < other.m_x[coordinate])
                    return -1;
                if (m_x[coordinate] > other.m_x[coordinate])
                    return 1;
            }
            return 0;
        }

        static bool isOrdered(const Vertex* a, const Vertex* b)
        {
            const int comparison = a->compare(*b);
            if (comparison < 0)
                return true;
            if (comparison > 0)
                return false;
            return true;
        }
    };

    struct Triangle
    {
        Triangle* m_next;
        Triangle* m_prev;
        Vertex* m_vertices[3];
        unsigned __int64 m_links[3];

        Triangle* next() const { return m_next; }
        Vertex* vertex(int index) const { return m_vertices[index]; }
        Vertex*& vertex(int index) { return m_vertices[index]; }
        unsigned __int64 link(int index) const { return m_links[index]; }
        unsigned __int64& link(int index) { return m_links[index]; }
    };
}

class hkgpTopology
{
public:
    typedef unsigned __int64 Uid;

    template <class TEdge, class TVertex, class TTriangle, class TVertexMember = TVertex*>
    struct Edge
    {
        typedef TVertex tVertex;
        typedef TVertexMember tMVertex;
        typedef TTriangle tTriangle;

    protected:
        static unsigned int ip1mod3(unsigned int index)
        {
            return (9 >> (index << 1)) & 3;
        }

    public:
        Edge() {}
        Edge(tTriangle* triangle, unsigned int index) : m_triangle(triangle), m_index(index) {}
        Edge(const Uid& uid) : m_triangle(reinterpret_cast<tTriangle*>(uid & ~Uid(3))), m_index(static_cast<unsigned int>(uid & 3)) {}
        TEdge next() const { return TEdge(m_triangle, ip1mod3(m_index)); }
        tTriangle* triangle() const { return m_triangle; }
        int index() const { return static_cast<int>(m_index); }
        tMVertex& start() const { return m_triangle->vertex(m_index); }
        tMVertex& end() const { return m_triangle->vertex(ip1mod3(m_index)); }
        bool isValid() const { return triangle() != 0; }
        bool isMaster() const { return tVertex::isOrdered(start(), end()) || isNaked(); }
        bool isNaked() const { return !link().isValid(); }
        TEdge link() const { return TEdge(m_triangle->link(m_index)); }

    protected:
        tTriangle* m_triangle;
        unsigned int m_index;
    };
};

namespace hkgpConvexHullImpl
{
    struct Edge : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>
    {
        typedef hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*> Base;

        Edge() {}
        Edge(Triangle* triangle, unsigned int index) : Base(triangle, index) {}
        Edge(const hkgpTopology::Uid& uid) : Base(uid) {}
    };
}

template <class TEdge, class TVertex, class TTriangle, class TAllocator>
class hkgpAbstractMesh : public hkReferencedObject
{
public:
    typedef TEdge Edge;

    struct EdgeIterator
    {
    private:
        TEdge m_edge;

    public:
        void next();
    };
};

// src: PC_PDB_2019 0x14182c3f0
void hkgpAbstractMesh<hkgpConvexHullImpl::Edge, hkgpConvexHullImpl::Vertex, hkgpConvexHullImpl::Triangle, hkContainerHeapAllocator>::EdgeIterator::next()
{
    for (; m_edge.isValid();)
    {
        do
        {
            m_edge = m_edge.next();
        } while (m_edge.index() && !m_edge.isMaster());
        if (m_edge.index() == 0 || !m_edge.isMaster())
        {
            m_edge = Edge(m_edge.triangle()->next(), 0);
            if (m_edge.isValid() && m_edge.isMaster())
                break;
        }
        else
            break;
    }
}
}   // namespace ns_hkgpAbstractMesh_EdgeIterator_next_hkgpConvexHull

// @f4 0x14182c610
namespace ns_hkArray_hkVector4f_hkContainerHeapAllocator_optimizeCapacity {
struct ArrayHeader;

extern uint8_t hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reduce(void*, ArrayHeader*, uint32_t, uint32_t, int32_t);

struct Container
{
    void* data;
    uint32_t size;
    uint32_t capacityBits;
};

void hkArray_hkVector4f_hkContainerHeapAllocator_optimizeCapacity(Container* container, uint32_t count, uint32_t isAppend)
{
    uint32_t newCapacity;
    if (isAppend != 0)
    {
        newCapacity = count + container->size;
    }
    else
    {
        uint32_t v = (count - 1) + container->size;
        v |= v >> 16;
        v |= v >> 8;
        v |= v >> 4;
        v |= v >> 2;
        v |= v >> 1;
        newCapacity = v + 1;
    }

    if ((int32_t)newCapacity < (int32_t)(container->capacityBits & 0x3fffffff))
    {
        hkArrayUtil_reduce(reinterpret_cast<void**>(hkContainerHeapAllocator_s_alloc), reinterpret_cast<ArrayHeader*>(container), 0x10, 0, newCapacity);
    }
}
}   // namespace ns_hkArray_hkVector4f_hkContainerHeapAllocator_optimizeCapacity

// @f4 0x14182c690
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkgpConvexHullImpl_planeFromTriangle_hkVector4f_hkVector4f_hkVector4f_bool {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf  hkMath_hkSse_floatHalf

extern const __declspec(align(16)) int hkMath_hkSse_floatThree[4];
extern const __declspec(align(16)) int hkMath_hkSse_floatHalf[4];

// src: PC_PDB_2019 0x14182c690
// hkgpConvexHullImpl::planeFromTriangle
class hkgpConvexHullImpl
{
public:
    static hkVector4f planeFromTriangle(
        hkVector4f const& a, hkVector4f const& b, hkVector4f const& c, bool normalize);
};

hkVector4f hkgpConvexHullImpl::planeFromTriangle(
    hkVector4f const& a, hkVector4f const& b, hkVector4f const& c, bool normalize)
{
    __m128 first = _mm_sub_ps(c.m_quad, a.m_quad);
    __m128 second = _mm_sub_ps(b.m_quad, a.m_quad);
    hkVector4f ac, ab;
    ac.m_quad = second; ab.m_quad = first;
    hkVector4f plane; plane.setCross(ac, ab);
    if (normalize)
        plane.normalizeIfNotZero<3>();

    hkSimdFloat32 negDist; negDist.setSub(hkSimdFloat32::convert(_mm_setzero_ps()), plane.dot<3>(a));
    plane.setW(negDist);
    return plane;
}
}   // namespace ns_hkgpConvexHullImpl_planeFromTriangle_hkVector4f_hkVector4f_hkVector4f_bool
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14182c7d0
namespace ns_hkArray_int_hkContainerTempAllocator_pushBack {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
};

struct hkContainerTempAllocator {
    struct Allocator : public hkMemoryAllocator {};
    static hkMemoryAllocator& get(const void* array);
};

extern hkContainerTempAllocator::Allocator hkContainerTempAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerTempAllocator::get(const void*)
{
    return hkContainerTempAllocator_s_alloc;
}

class hkArrayUtil {
public:
    template <class T> static void constructWithCopy(T* items, int count, const T& value) {
        for (int i = 0; i < count; ++i) {
            items[i] = value;
        }
    }
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template <class T> class hkArrayBase {
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

    T* m_data;              // +0x00
    int m_size;             // +0x08
    int m_capacityAndFlags; // +0x0C
};

template <class T, class Allocator> class hkArray : public hkArrayBase<T> {
public:
    void pushBack(const T& e);
};

// Appends e, growing the buffer from the temporary allocator when it is full.
template <> void hkArray<int, hkContainerTempAllocator>::pushBack(const int& e) // src: PC_PDB_2019 0x14182c7d0
{
    if (m_size == getCapacity()) {
        hkArrayUtil::_reserveMore(hkContainerTempAllocator::get(this), this, sizeof(int));
    }
    hkArrayUtil::constructWithCopy<int>(m_data + m_size, 1, e);
    m_size++;
}
}   // namespace ns_hkArray_int_hkContainerTempAllocator_pushBack

// @f4 0x14182c820
namespace ns_hkArray_hkgpConvexHullImpl_Vertex_hkContainerHeapAllocator_pushBack {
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
}   // namespace ns_hkArray_hkgpConvexHullImpl_Vertex_hkContainerHeapAllocator_pushBack

// @f4 0x14182c880
namespace ns_hkArray_hkgpConvexHull_hkContainerHeapAllocator_pushBack {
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
}   // namespace ns_hkArray_hkgpConvexHull_hkContainerHeapAllocator_pushBack

// @f4 0x14182c8e0
namespace ns_hkArray_hkgpConvexHullImpl_Edge_hkContainerHeapAllocator_pushBack {
struct Entry
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacityAndFlags;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

void hkArrayUtil_reserveMore(unsigned char* allocator, Array* array, int entrySize);

void hkArray_hkgpConvexHullImpl_Edge_hkContainerHeapAllocator_pushBack(Array* array, const Entry* source)
{
    if (array->count == (array->capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, array, sizeof(Entry));
    Entry* entry = array->entries + array->count;
    if (entry != nullptr)
    {
        entry->unknown000 = source->unknown000;
        entry->unknown008 = source->unknown008;
    }
    array->count++;
}
}   // namespace ns_hkArray_hkgpConvexHullImpl_Edge_hkContainerHeapAllocator_pushBack

// @f4 0x14182c940
namespace ns_hkArray_hkVector4f_hkContainerTempAllocator_pushBack {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;

class hkContainerHeapAllocator;
class hkContainerTempAllocator;

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

class hkVector4f
{
public:
    __m128 m_quad;
};

class hkQuaternionf
{
public:
    hkVector4f m_vec;
};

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
    void pushBack(const Element& e);
};

// src: PC_PDB_2019 0x14182c940
template <>
void hkArray<hkVector4f, hkContainerTempAllocator>::pushBack(const hkVector4f& e)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(hkContainerTempAllocator_s_alloc, this, sizeof(hkVector4f));
    _mm_store_ps(reinterpret_cast<float*>(m_data + m_size), e.m_quad);
    ++m_size;
}
}   // namespace ns_hkArray_hkVector4f_hkContainerTempAllocator_pushBack

// @f4 0x14182ce30
namespace ns_hkgpAbstractMeshDefinitions_List_release_hkgpConvexHullImpl_Vertex {
// Frees one element of a block-pooled list: unlinks the element from the owner's list of live elements, then drops
// its block's use count; an unused 0xa20-byte block is unlinked from the owner's block list and returned to the
// Havok container heap. Name unknown.
struct hkgpAbstractMeshDefinitions_List_release_hkgpConvexHullImpl_Vertex_Block
{
    char cStorage[0xa08];                // 000
    hkgpAbstractMeshDefinitions_List_release_hkgpConvexHullImpl_Vertex_Block* pPrev;          // a08
    hkgpAbstractMeshDefinitions_List_release_hkgpConvexHullImpl_Vertex_Block* pNext;          // a10
    int iUseCount;                       // a18
    int iPadA1C;                         // a1C
};

struct hkgpAbstractMeshDefinitions_List_release_hkgpConvexHullImpl_Vertex_Element
{
    hkgpAbstractMeshDefinitions_List_release_hkgpConvexHullImpl_Vertex_Element* pNext;        // 00
    hkgpAbstractMeshDefinitions_List_release_hkgpConvexHullImpl_Vertex_Element* pPrev;        // 08
    char cData[0x30];                    // 10
    hkgpAbstractMeshDefinitions_List_release_hkgpConvexHullImpl_Vertex_Block* pBlock;         // 40
};

struct hkgpAbstractMeshDefinitions_List_release_hkgpConvexHullImpl_Vertex_Owner
{
    hkgpAbstractMeshDefinitions_List_release_hkgpConvexHullImpl_Vertex_Block* pBlocks;        // 00
    hkgpAbstractMeshDefinitions_List_release_hkgpConvexHullImpl_Vertex_Element* pElements;    // 08
    int iElementCount;                   // 10

    void hkgpAbstractMeshDefinitions_List_release_hkgpConvexHullImpl_Vertex(hkgpAbstractMeshDefinitions_List_release_hkgpConvexHullImpl_Vertex_Element* apElement);
};

void hkgpAbstractMeshDefinitions_List_release_hkgpConvexHullImpl_Vertex_Owner::hkgpAbstractMeshDefinitions_List_release_hkgpConvexHullImpl_Vertex(hkgpAbstractMeshDefinitions_List_release_hkgpConvexHullImpl_Vertex_Element* apElement)
{
    hkgpAbstractMeshDefinitions_List_release_hkgpConvexHullImpl_Vertex_Element* pNext = apElement->pNext;
    hkgpAbstractMeshDefinitions_List_release_hkgpConvexHullImpl_Vertex_Element* pPrev = apElement->pPrev;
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

    hkgpAbstractMeshDefinitions_List_release_hkgpConvexHullImpl_Vertex_Block* pBlock = apElement->pBlock;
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
        hkContainerHeapAllocator().get(pBlock).blockFree(pBlock, sizeof(hkgpAbstractMeshDefinitions_List_release_hkgpConvexHullImpl_Vertex_Block));
    }
}
}   // namespace ns_hkgpAbstractMeshDefinitions_List_release_hkgpConvexHullImpl_Vertex

// @f4 0x14182ceb0
namespace ns_hkGeometryProcessing_PoolAllocator_release_hkgpConvexHullImpl_Triangle {
// Releases one element's hold on the 0x1020-byte block it was carved from. When the block's use count reaches zero
// the block is unlinked from the owner's block list and returned to the Havok container heap. Name unknown.
struct hkGeometryProcessing_PoolAllocator_release_hkgpConvexHullImpl_Triangle_Block
{
    char cStorage[0x1008];               // 0000
    hkGeometryProcessing_PoolAllocator_release_hkgpConvexHullImpl_Triangle_Block* pPrev;          // 1008
    hkGeometryProcessing_PoolAllocator_release_hkgpConvexHullImpl_Triangle_Block* pNext;          // 1010
    int iUseCount;                       // 1018
    int iPad101C;                        // 101C
};

struct hkGeometryProcessing_PoolAllocator_release_hkgpConvexHullImpl_Triangle_Element
{
    char cData[0x70];                    // 00
    hkGeometryProcessing_PoolAllocator_release_hkgpConvexHullImpl_Triangle_Block* pBlock;         // 70
};

struct hkGeometryProcessing_PoolAllocator_release_hkgpConvexHullImpl_Triangle_Owner
{
    hkGeometryProcessing_PoolAllocator_release_hkgpConvexHullImpl_Triangle_Block* pBlocks;        // 00

    void hkGeometryProcessing_PoolAllocator_release_hkgpConvexHullImpl_Triangle(hkGeometryProcessing_PoolAllocator_release_hkgpConvexHullImpl_Triangle_Element* apElement);
};

void hkGeometryProcessing_PoolAllocator_release_hkgpConvexHullImpl_Triangle_Owner::hkGeometryProcessing_PoolAllocator_release_hkgpConvexHullImpl_Triangle(hkGeometryProcessing_PoolAllocator_release_hkgpConvexHullImpl_Triangle_Element* apElement)
{
    if (apElement)
    {
        hkGeometryProcessing_PoolAllocator_release_hkgpConvexHullImpl_Triangle_Block* pBlock = apElement->pBlock;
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
            hkContainerHeapAllocator().get(pBlock).blockFree(pBlock, sizeof(hkGeometryProcessing_PoolAllocator_release_hkgpConvexHullImpl_Triangle_Block));
        }
    }
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_release_hkgpConvexHullImpl_Triangle

// @f4 0x14182cf20
namespace ns_hkGeometryProcessing_PoolAllocator_release_hkgpConvexHullImpl_Vertex {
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
namespace hkgpConvexHullImpl { struct Vertex { uint8_t m_data[0x40]; }; }
namespace hkGeometryProcessing {
template <class T, int N, class Allocator>
class PoolAllocator {
public:
    struct Block;
    struct Item { T m_data; Block* m_block; };
    struct Block {
        uint8_t m_storage[0xa08];
        Block* m_prev;     // a08
        Block* m_next;     // a10
        int m_numUsed;     // a18
        int m_pad;
    };
    void release(T* item);
    void releaseBlock(Block* b) {
        if (b->m_prev)
            b->m_prev->m_next = b->m_next;
        else
            m_firstBlock = b->m_next;
        if (b->m_next)
            b->m_next->m_prev = b->m_prev;
        Allocator::get().blockFree(b, sizeof(Block));
    }
    Block* m_firstBlock;
};
}
typedef hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Vertex, 32, hkContainerHeapAllocator> HullVertexPool;

// src: PC_PDB_2019 0x14182cf20
template <>
void HullVertexPool::release(hkgpConvexHullImpl::Vertex* item) {
    if (item) {
        Block* b = reinterpret_cast<Item*>(item)->m_block;
        if (--b->m_numUsed == 0)
            releaseBlock(b);
    }
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_release_hkgpConvexHullImpl_Vertex

// @f4 0x14182cf90
namespace ns_hkGeometryProcessing_PoolAllocator_releasePool_hkgpConvexHull {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x1008];
    Object2* m1008; // +0x1008
    Object4* m1010; // +0x1010
};

struct Object2
{
    uint8_t pad0[0x1010];
    void* m1010; // +0x1010
};

struct Object3
{
    void* m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0x1008];
    void* m1008; // +0x1008
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(Object*, int);
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

void hkGeometryProcessing_PoolAllocator_releasePool_hkgpConvexHull(Object3* apArg1, Object* apArg2)
{
    if (apArg2->m1008 != 0)
    {
        apArg2->m1008->m1010 = apArg2->m1010;
    }
    else
    {
        apArg1->m0 = apArg2->m1010;
    }
    if (apArg2->m1010 != 0)
    {
        apArg2->m1010->m1008 = apArg2->m1008;
    }
    ((Object5*)hkContainerHeapAllocator_s_alloc)->vf2(apArg2, 0x1020);
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_releasePool_hkgpConvexHull

// @f4 0x14182cff0
namespace ns_hkGeometryProcessing_PoolAllocator_releasePool_hkgpConvexHull_2 {
struct Node
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4a0;
    uint64_t unk4a8;
    uint64_t unk4b0;
    uint64_t unk4b8;
    uint64_t unk4c0;
    uint64_t unk4c8;
    uint64_t unk4d0;
    uint64_t unk4d8;
    uint64_t unk4e0;
    uint64_t unk4e8;
    uint64_t unk4f0;
    uint64_t unk4f8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5a0;
    uint64_t unk5a8;
    uint64_t unk5b0;
    uint64_t unk5b8;
    uint64_t unk5c0;
    uint64_t unk5c8;
    uint64_t unk5d0;
    uint64_t unk5d8;
    uint64_t unk5e0;
    uint64_t unk5e8;
    uint64_t unk5f0;
    uint64_t unk5f8;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t unk610;
    uint64_t unk618;
    uint64_t unk620;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t unk638;
    uint64_t unk640;
    uint64_t unk648;
    uint64_t unk650;
    uint64_t unk658;
    uint64_t unk660;
    uint64_t unk668;
    uint64_t unk670;
    uint64_t unk678;
    uint64_t unk680;
    uint64_t unk688;
    uint64_t unk690;
    uint64_t unk698;
    uint64_t unk6a0;
    uint64_t unk6a8;
    uint64_t unk6b0;
    uint64_t unk6b8;
    uint64_t unk6c0;
    uint64_t unk6c8;
    uint64_t unk6d0;
    uint64_t unk6d8;
    uint64_t unk6e0;
    uint64_t unk6e8;
    uint64_t unk6f0;
    uint64_t unk6f8;
    uint64_t unk700;
    uint64_t unk708;
    uint64_t unk710;
    uint64_t unk718;
    uint64_t unk720;
    uint64_t unk728;
    uint64_t unk730;
    uint64_t unk738;
    uint64_t unk740;
    uint64_t unk748;
    uint64_t unk750;
    uint64_t unk758;
    uint64_t unk760;
    uint64_t unk768;
    uint64_t unk770;
    uint64_t unk778;
    uint64_t unk780;
    uint64_t unk788;
    uint64_t unk790;
    uint64_t unk798;
    uint64_t unk7a0;
    uint64_t unk7a8;
    uint64_t unk7b0;
    uint64_t unk7b8;
    uint64_t unk7c0;
    uint64_t unk7c8;
    uint64_t unk7d0;
    uint64_t unk7d8;
    uint64_t unk7e0;
    uint64_t unk7e8;
    uint64_t unk7f0;
    uint64_t unk7f8;
    uint64_t unk800;
    uint64_t unk808;
    uint64_t unk810;
    uint64_t unk818;
    uint64_t unk820;
    uint64_t unk828;
    uint64_t unk830;
    uint64_t unk838;
    uint64_t unk840;
    uint64_t unk848;
    uint64_t unk850;
    uint64_t unk858;
    uint64_t unk860;
    uint64_t unk868;
    uint64_t unk870;
    uint64_t unk878;
    uint64_t unk880;
    uint64_t unk888;
    uint64_t unk890;
    uint64_t unk898;
    uint64_t unk8a0;
    uint64_t unk8a8;
    uint64_t unk8b0;
    uint64_t unk8b8;
    uint64_t unk8c0;
    uint64_t unk8c8;
    uint64_t unk8d0;
    uint64_t unk8d8;
    uint64_t unk8e0;
    uint64_t unk8e8;
    uint64_t unk8f0;
    uint64_t unk8f8;
    uint64_t unk900;
    uint64_t unk908;
    uint64_t unk910;
    uint64_t unk918;
    uint64_t unk920;
    uint64_t unk928;
    uint64_t unk930;
    uint64_t unk938;
    uint64_t unk940;
    uint64_t unk948;
    uint64_t unk950;
    uint64_t unk958;
    uint64_t unk960;
    uint64_t unk968;
    uint64_t unk970;
    uint64_t unk978;
    uint64_t unk980;
    uint64_t unk988;
    uint64_t unk990;
    uint64_t unk998;
    uint64_t unk9a0;
    uint64_t unk9a8;
    uint64_t unk9b0;
    uint64_t unk9b8;
    uint64_t unk9c0;
    uint64_t unk9c8;
    uint64_t unk9d0;
    uint64_t unk9d8;
    uint64_t unk9e0;
    uint64_t unk9e8;
    uint64_t unk9f0;
    uint64_t unk9f8;
    uint64_t unka00;
    Node* previous;
    Node* next;
};

struct AllocatorView
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void deallocate(void* ptr, uint32_t size) = 0;
};

struct AllocatorObject
{
    void* vtable;
};

extern AllocatorObject hkContainerHeapAllocator_s_alloc;

void hkGeometryProcessing_PoolAllocator_releasePool_hkgpConvexHull_2(Node** head, Node* node)
{
    Node* previous = node->previous;
    Node* next = node->next;
    if (previous != 0)
        previous->next = next;
    else
        *head = next;

    Node* following = node->next;
    if (following != 0)
        following->previous = node->previous;

    reinterpret_cast<AllocatorView*>(&hkContainerHeapAllocator_s_alloc)->deallocate(node, 0xa20);
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_releasePool_hkgpConvexHull_2
