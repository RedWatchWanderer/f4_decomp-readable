// Functions of Havok/common/internal/geometryprocessing/hkGeometryProcessing in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <emmintrin.h>
#include <stdint.h>
#include <xmmintrin.h>
#include <cstdint>

// @f4 0x141809380
namespace ns_hkcdPointSegmentDistanceSquared_hkGeometryProcessing {
// src: PC_PDB_2019 0x141809380
hkSimdFloat32 hkcdPointSegmentDistanceSquared_hkGeometryProcessing(hkVector4fParameter point, hkVector4fParameter lineStart,
    hkVector4fParameter lineEnd, hkVector4f* projectionOut)
{
    hkVector4f projectionOnLine;
    projectionOnLine.setSub(lineStart, lineEnd);
    hkVector4f delta;
    delta.setSub(lineStart, point);

    hkSimdFloat32 fraction = delta.dot<3>(projectionOnLine) / projectionOnLine.lengthSquared<3>();
    fraction.setClampedZeroOne(fraction);

    hkVector4f projection;
    projection.setSubMul(delta, projectionOnLine, fraction);

    hkSimdFloat32 distSq = projection.lengthSquared<3>();
    if (projectionOut)
    {
        hkVector4f closest;
        closest.setAdd(point, projection);
        projectionOut->setXYZ_W(closest, fraction);
    }
    return distSq;
}
}   // namespace ns_hkcdPointSegmentDistanceSquared_hkGeometryProcessing

// @f4 0x1418094c0
namespace ns_hkGeometryProcessingInternals_generateRandomDistribution {
struct Context;

struct Range
{
    __m128 start;
    __m128 end;
};

struct PointArray
{
    __m128* data;
    int32_t count;
    int32_t capacityFlags;
};

extern "C"
{
    extern __m128 g_vectorfConstants_3_m128_f32_0;
    extern uint8_t hkContainerHeapAllocator_s_alloc;
}

void hkgpMesh_getBoundingBox(Context* context, Range* range);
void hkPseudoRandomGenerator_getRandomVector01(void* generator, __m128* out);
void hkgpMesh_squaredDistanceToPoint(Context* context, __m128* out1, const __m128* point, __m128* out2, __m128* mask);
void hkArrayUtil_reserveMore(void* allocator, PointArray* array, uint32_t itemSize);

// src: PC_PDB_2019 0x1418094c0
bool generateRandomDistribution(Context* context, int32_t count, PointArray* array, void* generator)
{
    Range range;
    __m128 out1;
    __m128 out2;
    __m128 mask;
    __m128 sample;

    hkgpMesh_getBoundingBox(context, &range);

    __m128 start = _mm_load_ps(reinterpret_cast<const float*>(&range.start));
    __m128 delta = _mm_sub_ps(_mm_load_ps(reinterpret_cast<const float*>(&range.end)), start);

    int32_t failures = 0;
    const int32_t maxFailures = count * 8;

    while (count != 0)
    {
        sample = _mm_setzero_ps();
        hkPseudoRandomGenerator_getRandomVector01(generator, &sample);

        sample = _mm_add_ps(_mm_mul_ps(sample, delta), start);

        hkgpMesh_squaredDistanceToPoint(context, &out1, &sample, &out2, &mask);

        if (_mm_movemask_ps(mask) != 0)
        {
            int32_t capacity = array->capacityFlags & 0x3fffffff;
            __m128 current = sample;
            __m128 unpacked = _mm_unpackhi_ps(current, g_vectorfConstants_3_m128_f32_0);
            current = _mm_shuffle_ps(current, unpacked, 0xc4);
            sample = current;

            if (array->count == capacity)
                hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 16);

            _mm_store_ps((float*)((char*)array->data + (uint64_t)array->count * 16), sample);
            ++array->count;
            failures = 0;
            --count;
        }
        else
        {
            if (++failures > maxFailures)
                break;
        }
    }

    return count == 0;
}
}   // namespace ns_hkGeometryProcessingInternals_generateRandomDistribution

// @f4 0x141809690
namespace ns_hkcdTreeQueries_aabbOverlapsWithEarlyExit_hkGeometryProcessing {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

typedef uint32_t Slot;

struct DynamicStack {
    Slot* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack(int32_t cap);
    __forceinline ~DynamicStack();
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator* self, int32_t numBytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc(hkLifoAllocator* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(alloc, numBytes);
}

static __forceinline void FastBlockFree(hkLifoAllocator* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    hkLifoAllocator_slowBlockFree(alloc, p, aligned);
}

__forceinline DynamicStack::DynamicStack(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator* alloc = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t bytes = (cap * (int32_t)sizeof(Slot) + 0x7f) & ~0x7f;
    Slot* p = (Slot*)FastBlockAlloc(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack::~DynamicStack() {
    Slot* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot) + 0x7f) & ~0x7f;
    hkLifoAllocator* alloc = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    FastBlockFree(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        hkContainerHeapAllocator_s_alloc.bufFree(data, cap * (int32_t)sizeof(Slot));
    }
}

struct hkAabb {
    __m128 min;
    __m128 max;
};

struct AabbEarlyExitWrap {
    void* query;
    int32_t earlyExit;
    uint32_t unk0c;
    hkAabb aabb;
};

extern "C" void hkcdTreeQueries_unary_hkGeometryProcessing(const void* tree, DynamicStack& stack, AabbEarlyExitWrap& wrap);

// src: PC_PDB_2019 0x141809690
void aabbOverlapsWithEarlyExit(const void* tree, const hkAabb& aabb, void* query) {
    AabbEarlyExitWrap wrap;
    wrap.query = query;
    wrap.earlyExit = 1;
    wrap.aabb = aabb;
    DynamicStack stack(64);
    hkcdTreeQueries_unary_hkGeometryProcessing(tree, stack, wrap);
}
}   // namespace ns_hkcdTreeQueries_aabbOverlapsWithEarlyExit_hkGeometryProcessing

// @f4 0x141809c90
namespace ns_hkcdTreeQueries_closest_hkGeometryProcessing {
struct hkMemoryAllocator {
    virtual void Pad0() = 0;
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual void Pad3() = 0;
    virtual void BlockFree(void* p, int32_t numBytes) = 0;
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern uint8_t hkContainerHeapAllocator_s_alloc[];

__declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
void* __fastcall hkLifoAllocator_allocateFromNewSlab(void* lifo, int32_t alignedBytes);
void __fastcall hkLifoAllocator_slowBlockFree(void* lifo, void* ptr, int32_t numBytes);
void __fastcall hkcdTreeQueries_unary_hkGeometryProcessing_2(const void* tree, void* stack, void* wrapper);
}

struct Elem {
    uint8_t raw[8];
};

struct hkLifoAllocator {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
    void* m_firstNonCachedChunk;
};

struct hkLocalArray {
    Elem* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    Elem* m_localMemory;
    int32_t m_initialCapacity;

    __forceinline hkLocalArray(int32_t capacity)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
        , m_initialCapacity(capacity)
    {
        hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(Elem))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        Elem* mem;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<Elem*>(cur);
        } else {
            mem = static_cast<Elem*>(hkLifoAllocator_allocateFromNewSlab(lifo, alignedBytes));
        }
        m_data = mem;
        m_localMemory = mem;
        m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
    }

    __forceinline ~hkLocalArray() {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        Elem* mem = m_localMemory;
        int32_t alignedBytes = ((m_initialCapacity * static_cast<int32_t>(sizeof(Elem))) + 0x7f) & ~0x7f;
        hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t chunkSize = (alignedBytes + 0xf) & ~0xf;
        if (alignedBytes <= lifo->m_slabSize
            && reinterpret_cast<uint8_t*>(mem) + chunkSize == lifo->m_cur
            && lifo->m_firstNonCachedChunk != mem) {
            lifo->m_cur = reinterpret_cast<uint8_t*>(mem);
        } else {
            hkLifoAllocator_slowBlockFree(lifo, mem, chunkSize);
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Elem)));
        }
    }
};

struct Simd {
    __m128 v;
};

struct Wrapper {
    void* collector;
    uint64_t pad08;
    __m128 point;
    Simd maxDist;
    uint32_t pad30;
};

// Allocates a LIFO-backed traversal stack and runs a closest-point tree query.
// src: PC_PDB_2019 0x141809c90
Simd hkcdTreeQueries_closest(const void* tree, const __m128& point, void* collector, const __m128& maxDist) {
    Wrapper w;
    w.collector = collector;
    w.point = point;
    w.maxDist.v = maxDist;
    w.pad30 = 0;
    {
        hkLocalArray stack(0x40);
        hkcdTreeQueries_unary_hkGeometryProcessing_2(tree, &stack, &w);
    }
    return w.maxDist;
}
}   // namespace ns_hkcdTreeQueries_closest_hkGeometryProcessing

// @f4 0x141809e00
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdDynamicTree_Tree_collectLeavesData {
#define HK_DISABLE_MATH_CONSTRUCTORS
namespace hkcdDynamicTree {
template<class T> struct CodecRaw {hkAabb m_aabb;T m_parent,m_children[2];};
struct CodecRawUint:CodecRaw<hkUint32>{};
struct DynamicStorage32 {hkArray<CodecRawUint> m_nodes;};
template<class Storage> struct Tree:Storage {
 __forceinline hkUint32 getNext(hkUint32 node,hkUint32 root)const {
  if(!node)return 0;
  hkUint32 child=this->m_nodes.begin()[node].m_children[0];
  if(child)return child;
  hkUint32 parent=this->m_nodes.begin()[node].m_parent;
  hkUint32 previous=node;
  while(parent!=root && this->m_nodes.begin()[parent].m_children[1]==previous){
   previous=parent;parent=this->m_nodes.begin()[parent].m_parent;
  }
  hkUint32 sibling=parent?this->m_nodes.begin()[parent].m_children[1]:previous;
  if(parent==root && sibling==previous)return 0;
  return sibling;
 }
 __forceinline void collectLeaves(hkUint32 node,hkArray<hkUint32>& data)const {
  if(node){
   hkUint32 child=this->m_nodes.begin()[node].m_children[0];
   if(child){
    do {
     if(!this->m_nodes.begin()[child].m_children[0])data.pushBack(child);
     child=getNext(child,node);
    }while(child);
   }else data.pushBack(node);
  }
 }
 template<class T> void collectLeavesData(hkUint32 node,hkArray<T>& data)const;
};
// src: PC_PDB_2019 0x141809e00
template<> template<>
void Tree<DynamicStorage32>::collectLeavesData<int>(hkUint32 node,hkArray<int>& data)const {
 int first=data.getSize();
 collectLeaves(node,reinterpret_cast<hkArray<hkUint32>&>(data));
 for(int i=first;i<data.getSize();++i)data[i]=this->m_nodes.begin()[hkUint32(data[i])].m_children[1];
}// src: PC_PDB_2019 0x141809e00

}

}   // namespace ns_hkcdDynamicTree_Tree_collectLeavesData
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14180c080
namespace ns_hkSortedTree_ctor_hkGeometryProcessing {
// src: PC_PDB_2019 0x14180c080

// The sorted tree and its node type are not in the shared headers; only the header fields this
// constructor initialises are declared here.
namespace hkGeometryProcessingInternals
{
struct ClusterQueueNode;
}

struct hkSortedTreeBase
{
    struct CompareValues;

    struct Prng
    {
        unsigned int state[5];  // 0x00
    };
};

template <typename T, typename C, typename I, int N>
struct hkSortedTree : hkSortedTreeBase
{
    struct Node;

    T* m_nodes;            // 0x00
    int m_numNodes;        // 0x08
    int m_size;            // 0x0c
    int m_root;            // 0x10
    int m_free;            // 0x14
    int m_unk18;           // 0x18
    hkSortedTreeBase::Prng m_prng;  // 0x1c

    hkSortedTree(int numNodes);
};

void hkSortedTree_clear_hkGeometryProcessing(void* tree, int numNodes);

hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode, hkSortedTreeBase::CompareValues, int, 16>::
    hkSortedTree(int numNodes)
{
    m_size = 0x80000000;
    m_nodes = 0;
    m_numNodes = 0;
    m_prng.state[0] = 0x75bcd15;
    m_prng.state[1] = 0xdfb38d3;
    m_prng.state[2] = 0x149aa440;
    *reinterpret_cast<unsigned __int64*>(&m_prng.state[3]) = 0x1b3a0c83;
    hkSortedTree_clear_hkGeometryProcessing(this, numNodes);
}
}   // namespace ns_hkSortedTree_ctor_hkGeometryProcessing

// @f4 0x14180c0d0
namespace ns_hkGeometryProcessingInternals_ClusterQueueNode_ctor {
namespace hkcdDynamicTree
{
    // One node of a dynamic AABB tree: its box, parent and two children (a leaf has no first child).
    // src: PC_PDB_2019 (hkcdDynamicTree::CodecRawUint, 0x30 bytes); the box is not read here
    struct CodecRawUint
    {
        unsigned char m_aabb[0x20];      // 0x00 hkAabb
        unsigned int m_parent;           // 0x20
        unsigned int m_children[2];      // 0x24
        unsigned int m_pad2c;            // 0x2c
    };

    // src: PC_PDB_2019 (hkcdDynamicTree::DynamicStorage32, 0x18 bytes): the node array and its free list
    struct DynamicStorage32
    {
        typedef unsigned int Index;

        CodecRawUint* m_nodes;           // 0x00 hkArray data
        int m_size;                      // 0x08
        int m_capacityAndFlags;          // 0x0c
        unsigned int m_firstFree;        // 0x10
        unsigned int m_pad14;            // 0x14
    };

    // src: PC_PDB_2019 (hkcdDynamicTree::Tree<STORAGE>)
    template <class STORAGE>
    struct Tree : public STORAGE
    {
        typedef typename STORAGE::Index Index;

        // The node after the leaf aLeaf in a depth-first walk of the branch below aRoot, or 0 at the walk's end.
        // src: reasoned name
        Index getNextAfterLeaf(Index aLeaf, Index aRoot) const
        {
            Index parent = this->m_nodes[aLeaf].m_parent;
            Index last = aLeaf;
            while (parent != aRoot && this->m_nodes[parent].m_children[1] == last)
            {
                last = parent;
                parent = this->m_nodes[parent].m_parent;
            }
            const Index next = parent ? this->m_nodes[parent].m_children[1] : last;
            if (parent == aRoot && next == last)
                return 0;
            return next;
        }

        unsigned int m_numLeaves;        // 0x18
        unsigned int m_path;             // 0x1c
        Index m_root;                    // 0x20
        unsigned int m_pad24;            // 0x24
    };
}

namespace hkGeometryProcessingInternals
{
    // A branch of the tree waiting to be clustered, with its leaf count.  src: PC_PDB_2019 (ClusterQueueNode, 8 bytes)
    struct ClusterQueueNode
    {
        ClusterQueueNode(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>& tree, unsigned int index);

        unsigned int m_index;   // 0x0
        int m_value;            // 0x4
    };

    // src: PC_PDB_2019 0x14180c0d0
    // Queues a branch with the number of leaves below it (the walk of Tree::countLeaves, kept copy 0x14180e9e0).
    ClusterQueueNode::ClusterQueueNode(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>& tree,
                                       unsigned int index)
    {
        m_index = index;
        int numLeaves = 0;
        if (index)
        {
            unsigned int node = tree.m_nodes[index].m_children[0];
            if (node)
            {
                do
                {
                    const unsigned int child = tree.m_nodes[node].m_children[0];
                    numLeaves += (child == 0);
                    node = child ? child : tree.getNextAfterLeaf(node, index);
                } while (node);
                m_value = numLeaves;
                return;
            }
            m_value = 1;
            return;
        }
        m_value = numLeaves;
    }
}
}   // namespace ns_hkGeometryProcessingInternals_ClusterQueueNode_ctor

// @f4 0x14180c200
namespace ns_hkgpAbstractMesh_EdgeIterator_ctor_hkgpIndexedMeshDefinitions_Edge {
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h and hkgpAbstractMesh.inl (EdgeIterator, getEdgeIterator), Topology/hkgpTopology.h, IndexedMesh/hkgpIndexedMesh.h (hkgpIndexedMeshDefinitions)

class hkgpTopology
{
public:
    static __forceinline hkUlong uid2ulong(void* t, hkUint32 i) { return (*(const hkUlong*)&t) + (hkUlong)i; }
    template <typename T>
    static __forceinline void ulong2uid(hkUlong uid, T*& t, hkUint32& i)
    {
        i = (hkUint32)(uid & 3);
        uid = hkClearBits(uid, 3);
        t = *(T**)&uid;
    }

    typedef hkUlong Uid;

    static __forceinline Uid packUid(void* t, hkUint32 i) { return uid2ulong(t, i); }
    template <typename T>
    static __forceinline void unpackUid(Uid uid, T*& t, hkUint32& i) { ulong2uid(uid, t, i); }

    template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEX_MEMBER = VERTEX*>
    struct Edge
    {
    public:
        typedef VERTEX tVertex;
        typedef VERTEX_MEMBER tMVertex;
        typedef TRIANGLE tTriangle;

    protected:
        static __forceinline unsigned ip1mod3(unsigned i) { return ((0x09 >> (i << 1)) & 3); }
        static __forceinline unsigned ip2mod3(unsigned i) { return ((0x12 >> (i << 1)) & 3); }

    public:
        __forceinline Edge() {}
        __forceinline Edge(tTriangle* t, unsigned i) : m_triangle(t), m_index(i) {}
        __forceinline Edge(const Uid& id) { unpackUid(id, m_triangle, m_index); }

        __forceinline EDGE next() const { return (EDGE(m_triangle, ip1mod3(m_index))); }
        __forceinline EDGE link() const { return (EDGE(m_triangle->link(m_index))); }
        __forceinline TRIANGLE* triangle() const { return (m_triangle); }
        __forceinline int index() const { return ((int)m_index); }
        __forceinline tMVertex& start() const { return (m_triangle->vertex(m_index)); }
        __forceinline tMVertex& end() const { return (m_triangle->vertex(ip1mod3(m_index))); }
        __forceinline bool isValid() const { return (triangle() != 0); }
        __forceinline bool isNaked() const { return (!link().isValid()); }
        __forceinline bool isMaster() const { return (tVertex::isOrdered(start(), end()) || isNaked()); }

    protected:
        tTriangle* m_triangle;
        hkUint32 m_index;
    };
};

struct hkGeometryProcessing
{
    template <typename T, const int PoolSize, typename ItemAlloc = hkContainerHeapAllocator>
    struct PoolAllocator
    {
        struct Pool;

    private:
        Pool* m_firstPool;
    };
};

struct hkgpAbstractMeshDefinitions
{
    typedef hkgpTopology::Uid Uid;

    template <typename T, typename BASE, typename ListAlloc = hkGeometryProcessing::PoolAllocator<T, 32> >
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

        __forceinline T* getFirst() const { return (m_used); }

    private:
        ListAlloc m_allocator;
        T* m_used;
        int m_numUsed;
        hkUint32 m_uid;
    };

    template <typename VERTEX, typename BASE>
    struct Vertex : public List<VERTEX, BASE>::Item
    {
        typedef typename List<VERTEX, BASE>::Item tBase;
        static __forceinline bool isOrdered(const VERTEX* a, const VERTEX* b)
        {
            const int c((*a).compare(*b));
            if (c < 0) return (true);
            if (c > 0) return (false);
            return (true);
        }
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

template <typename EDGE, typename VERTEX, typename TRIANGLE, typename MeshAlloc = hkContainerHeapAllocator>
class hkgpAbstractMesh : public hkReferencedObject
{
public:
    typedef TRIANGLE Triangle;
    typedef VERTEX Vertex;
    typedef EDGE Edge;

    typedef hkGeometryProcessing::PoolAllocator<VERTEX, 32, MeshAlloc> VertexPoolAllocator;
    typedef hkGeometryProcessing::PoolAllocator<TRIANGLE, 32, MeshAlloc> TrianglePoolAllocator;

    typedef hkgpAbstractMeshDefinitions::List<VERTEX, typename VERTEX::tBase, VertexPoolAllocator> VertexList;
    typedef hkgpAbstractMeshDefinitions::List<TRIANGLE, typename VERTEX::tBase, TrianglePoolAllocator> TriangleList;

    /// Edge iterator
    /// \note Only iterate over master edges
    struct EdgeIterator
    {
    private:
        friend class hkgpAbstractMesh;
        EdgeIterator() {}
        EdgeIterator(Edge first);
        Edge m_edge;

    private:
        void next();
    };

    __forceinline EdgeIterator getEdgeIterator() const { return (EdgeIterator(EDGE(m_triangles.getFirst(), 0))); }

    VertexList m_vertices;
    TriangleList m_triangles;
};

struct hkgpIndexedMeshDefinitions
{
    struct VertexBase
    {
    };
    struct Vertex : public hkgpAbstractMeshDefinitions::Vertex<Vertex, VertexBase>
    {
        __forceinline int compare(const Vertex& other) const { return m_index < other.m_index ? -1 : (m_index > other.m_index ? +1 : 0); }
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
        Edge(hkgpTopology::Uid id) : hkgpTopology::Edge<Edge, Vertex, Triangle>(id) {}
    };
};

typedef hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle> IndexedMeshBase;

template <>
IndexedMeshBase::EdgeIterator::EdgeIterator(Edge first) : m_edge(first)
{
    if (m_edge.isValid() && !m_edge.isMaster()) next();
}
}   // namespace ns_hkgpAbstractMesh_EdgeIterator_ctor_hkgpIndexedMeshDefinitions_Edge

// @f4 0x14180c310
namespace ns_hkGeometryProcessingInternals_TJunctionsQuery_ctor {
class hkSimdFloat32
{
public:
    __m128 m_real;
};

class hkVector4f
{
public:
    hkVector4f& operator=(const hkVector4f& other)
    {
        m_quad = other.m_quad;
        return *this;
    }

    __m128 m_quad;
};

template <class T>
class hkArray
{
public:
    T& operator[](int index) const { return m_data[index]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    uint32_t m_memSizeAndRefCount;
};

struct hkGeometry : public hkReferencedObject
{
    struct Triangle
    {
        int m_a, m_b, m_c, m_material;
    };

    hkArray<hkVector4f> m_vertices;   // +0x10
    hkArray<Triangle> m_triangles;    // +0x20
};

struct hkgpIndexedMeshDefinitions
{
    struct Vertex
    {
        Vertex* m_prev;
        Vertex* m_next;
        int m_index;  // +0x10
    };

    struct Triangle
    {
        Triangle* m_prev;
        Triangle* m_next;
        Vertex* m_vertices[3];  // +0x10
    };

    struct Edge
    {
        // Successor and predecessor of a corner index (0..2), packed two bits per entry.
        static int NextIndex(int index) { return static_cast<int>((static_cast<int64_t>(9) >> (index * 2)) & 3); }
        static int PrevIndex(int index) { return static_cast<int>((static_cast<int64_t>(0x12) >> (index * 2)) & 3); }

        Vertex* start() const { return m_triangle->m_vertices[m_index]; }
        Vertex* end() const { return m_triangle->m_vertices[NextIndex(m_index)]; }
        Vertex* apex() const { return m_triangle->m_vertices[PrevIndex(m_index)]; }

        Triangle* m_triangle;
        int m_index;
    };
};

namespace hkGeometryProcessingInternals
{
    struct TJunctionsQuery
    {
        TJunctionsQuery(const hkSimdFloat32& distanceSq, hkGeometry& geometry, hkgpIndexedMeshDefinitions::Edge edge);

        bool m_found;                                // +0x00
        hkSimdFloat32 m_distanceSq;                  // +0x10
        hkGeometry& m_geometry;                      // +0x20
        hkgpIndexedMeshDefinitions::Edge m_edge;     // +0x28
        int m_verticesIndex[3];                      // +0x38
        hkVector4f m_verticesPosition[3];            // +0x50
    };

    // src: PC_PDB_2019 0x14180c310
    TJunctionsQuery::TJunctionsQuery(const hkSimdFloat32& distanceSq, hkGeometry& geometry, hkgpIndexedMeshDefinitions::Edge edge)
        : m_found(false), m_distanceSq(distanceSq), m_geometry(geometry), m_edge(edge)
    {
        const int startIndex = edge.start()->m_index;
        m_verticesIndex[0] = startIndex;
        const int endIndex = edge.end()->m_index;
        m_verticesIndex[1] = endIndex;
        const int apexIndex = edge.apex()->m_index;
        m_verticesIndex[2] = apexIndex;
        m_verticesPosition[0] = m_geometry.m_vertices[startIndex];
        m_verticesPosition[1] = m_geometry.m_vertices[endIndex];
        m_verticesPosition[2] = m_geometry.m_vertices[apexIndex];
    }
}
}   // namespace ns_hkGeometryProcessingInternals_TJunctionsQuery_ctor

// @f4 0x14180c570
namespace ns_hkGeometryProcessing_HashTable_dtor_hkGeometryProcessing {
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

void hkGeometryProcessing_HashTable_dtor_hkGeometryProcessing(ListArray* array)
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
}   // namespace ns_hkGeometryProcessing_HashTable_dtor_hkGeometryProcessing

// @f4 0x14180c630
namespace ns_hkGeometryProcessing_HashTable_dtor_hkGeometryProcessing_2 {
// src: PC_PDB_2019 0x1415d7ad0 (twin 0x14180c630)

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
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 12);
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
}   // namespace ns_hkGeometryProcessing_HashTable_dtor_hkGeometryProcessing_2

// @f4 0x14180c700
namespace ns_hkgpAbstractMeshDefinitions_List_dtor_hkGeometryProcessing {
void hkGeometryProcessing_PoolAllocator_dtor_hkGeometryProcessing(void*);
void hkgpAbstractMeshDefinitions_List_reset_hkGeometryProcessing(void*);

void hkgpAbstractMeshDefinitions_List_dtor_hkGeometryProcessing(void* apArg1)
{
    hkgpAbstractMeshDefinitions_List_reset_hkGeometryProcessing(apArg1);
    hkGeometryProcessing_PoolAllocator_dtor_hkGeometryProcessing(apArg1);
}
}   // namespace ns_hkgpAbstractMeshDefinitions_List_dtor_hkGeometryProcessing

// @f4 0x14180c720
namespace ns_hkgpAbstractMeshDefinitions_List_dtor_hkGeometryProcessing_2 {
void hkGeometryProcessing_PoolAllocator_dtor_hkGeometryProcessing_2(void*);
void hkgpAbstractMeshDefinitions_List_reset_hkGeometryProcessing_2(void*);

void hkgpAbstractMeshDefinitions_List_dtor_hkGeometryProcessing_2(void* apArg1)
{
    hkgpAbstractMeshDefinitions_List_reset_hkGeometryProcessing_2(apArg1);
    hkGeometryProcessing_PoolAllocator_dtor_hkGeometryProcessing_2(apArg1);
}
}   // namespace ns_hkgpAbstractMeshDefinitions_List_dtor_hkGeometryProcessing_2

// @f4 0x14180c740
namespace ns_hkGeometryProcessing_PoolAllocator_dtor_hkGeometryProcessing {
// src: PC_PDB_2019 0x14180c740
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
	char m_data[0xe08];
	PoolBlock* m_pPrev;
	PoolBlock* m_pNext;
	char m_tail[8];
};

class PoolD
{
public:
	PoolBlock* m_pFreeList;

	~PoolD();
};

// src: PC_PDB_2019 0x14180c740
PoolD::~PoolD()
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
}   // namespace ns_hkGeometryProcessing_PoolAllocator_dtor_hkGeometryProcessing

// @f4 0x14180c7b0
namespace ns_hkGeometryProcessing_PoolAllocator_dtor_hkGeometryProcessing_2 {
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
namespace hkgpIndexedMeshDefinitions { struct Vertex; }
namespace hkGeometryProcessing {
template <class T, int N, class Allocator>
class PoolAllocator {
public:
    struct Block {
        uint8_t m_storage[0x608];
        Block* m_prev;        // 608
        Block* m_next;        // 610
        uint64_t m_numUsed;   // 618
    };
    ~PoolAllocator();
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
typedef hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Vertex, 32, hkContainerHeapAllocator> VertexPool;

// src: PC_PDB_2019 0x14180c7b0
template <>
VertexPool::~PoolAllocator() {
    while (m_firstBlock)
        releaseBlock(m_firstBlock);
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_dtor_hkGeometryProcessing_2

// @f4 0x14180c820
namespace ns_hkArray_hkgpIndexedMesh_EdgeMatch_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x14180c820)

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
}   // namespace ns_hkArray_hkgpIndexedMesh_EdgeMatch_hkContainerHeapAllocator_dtor

// @f4 0x14180c880
namespace ns_hkArray_dtor_hkGeometryProcessing {
// src: PC_PDB_2019 0x1400653a0 (twin 0x14180c880)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f[3];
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
}   // namespace ns_hkArray_dtor_hkGeometryProcessing

// @f4 0x14180c8e0
namespace ns_hkArray_dtor_hkGeometryProcessing_2 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x14180c8e0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f[5];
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
}   // namespace ns_hkArray_dtor_hkGeometryProcessing_2

// @f4 0x14180c940
namespace ns_hkArray_hkgpIndexedMesh_SetInfos_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x141572400 (twin 0x14180c940)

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
}   // namespace ns_hkArray_hkgpIndexedMesh_SetInfos_hkContainerHeapAllocator_dtor

// @f4 0x14180ca00
namespace ns_hkArray_dtor_hkGeometryProcessing_3 {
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

void hkArray_dtor_hkGeometryProcessing(ListArray* array)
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
}   // namespace ns_hkArray_dtor_hkGeometryProcessing_3

// @f4 0x14180cac0
namespace ns_hkArray_dtor_hkGeometryProcessing_4 {
// src: PC_PDB_2019 0x1415d7ad0 (twin 0x14180cac0)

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
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 12);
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
}   // namespace ns_hkArray_dtor_hkGeometryProcessing_4

// @f4 0x14180cca0
namespace ns_hkPointerMap_dtor_hkGeometryProcessing {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_hkMap(void*);
void hkMapBase_clearAndDeallocate_hkMap(void*, void*);

void hkPointerMap_dtor_hkGeometryProcessing(void* apArg1)
{
    hkMapBase_clearAndDeallocate_hkMap(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_hkMap(apArg1);
}
}   // namespace ns_hkPointerMap_dtor_hkGeometryProcessing

// @f4 0x14180ccd0
namespace ns_hkSortedTree_dtor_hkGeometryProcessing {
// src: PC_PDB_2019 0x1400653a0 (twin 0x14180ccd0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f[5];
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
}   // namespace ns_hkSortedTree_dtor_hkGeometryProcessing

// @f4 0x14180cd30
namespace ns_hkgpAbstractMesh_dtor_hkGeometryProcessing {
extern void* hkgpAbstractMesh_vftable;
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

void hkgpAbstractMeshDefinitions_List_reset_hkGeometryProcessing(MeshPartB* part);
void hkGeometryProcessing_PoolAllocator_dtor_hkGeometryProcessing(MeshPartB* part);
void hkgpAbstractMeshDefinitions_List_reset_hkGeometryProcessing_2(MeshPartA* part);
void hkGeometryProcessing_PoolAllocator_dtor_hkGeometryProcessing_2(MeshPartA* part);

void hkgpAbstractMesh_dtor_hkGeometryProcessing(MeshObject* self)
{
    self->vtable = &hkgpAbstractMesh_vftable;
    hkgpAbstractMeshDefinitions_List_reset_hkGeometryProcessing(&self->partB);
    hkGeometryProcessing_PoolAllocator_dtor_hkGeometryProcessing(&self->partB);
    hkgpAbstractMeshDefinitions_List_reset_hkGeometryProcessing_2(&self->partA);
    hkGeometryProcessing_PoolAllocator_dtor_hkGeometryProcessing_2(&self->partA);
    self->vtable = &hkBaseObject_vftable;
}
}   // namespace ns_hkgpAbstractMesh_dtor_hkGeometryProcessing

// @f4 0x14180cd90
namespace ns_hkgpIndexedMesh_SetInfos_dtor {
// The heap every buffer's block comes from: an object with a virtual free entry.
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

// A block of values with the count of them and the flags that count carries.
struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

// Frees the buffer's block and marks the buffer empty.
void hkgpIndexedMesh_SetInfos_dtor(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkgpIndexedMesh_SetInfos_dtor

// @f4 0x14180cdf0
namespace ns_hkgpIndexedMesh_dtor {
class Allocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Free(void* block, uint32_t size);
};

struct Item {
    void* data;
    uint32_t size;
    uint32_t capacity;
};

struct Arr {
    Item* data;
    uint32_t size;
    uint32_t capacity;
};

struct Vec {
    void* data;
    uint32_t size;
    uint32_t capacity;
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];
extern uint8_t hkgpAbstractMesh_vftable[];
extern uint8_t hkBaseObject_vftable[];

static inline Allocator* alloc()
{
    return (Allocator*)hkContainerHeapAllocator_s_alloc;
}

struct Mesh {
    void** vptr;            // 0x00
    uint8_t pad08[8];       // 0x08
    uint8_t m10[0x18];      // 0x10
    uint8_t m28[0x18];      // 0x28
    Arr m40;      // 0x40
    Arr m50;      // 0x50
    uint8_t pad60[8];       // 0x60
    Vec m68;      // 0x68
    uint8_t pad78[8];       // 0x78
    Arr m80;      // 0x80
};

void hkMapBase_clearAndDeallocate_hkMap(void* map, void* allocator);
void hkMapBase_dtor_hkMap(void* map);
void hkgpAbstractMeshDefinitions_List_reset_hkGeometryProcessing(void* list);
void hkGeometryProcessing_PoolAllocator_dtor_hkGeometryProcessing(void* pool);
void hkgpAbstractMeshDefinitions_List_reset_hkGeometryProcessing_2(void* list);
void hkGeometryProcessing_PoolAllocator_dtor_hkGeometryProcessing_2(void* pool);

// src: PC_PDB_2019 0x14180cdf0
void hkgpIndexedMesh_dtor(Mesh* mesh)
{
    Arr* a80 = &mesh->m80;
    Arr* a50 = &mesh->m50;
    Item* items = a80->data;
    for (int i = (int)a80->size - 1; i >= 0; --i) {
        Item& it = items[i];
        uint32_t cap = it.capacity;
        it.size = 0;
        if ((int)cap >= 0)
            alloc()->Free(it.data, (cap & 0x3fffffff) * 4);
        it.data = 0;
        it.capacity = 0x80000000;
    }
    uint32_t cap = a80->capacity;
    a80->size = 0;
    if ((int)cap >= 0)
        alloc()->Free(a80->data, (cap & 0x3fffffff) * 16);
    a80->data = 0;
    a80->capacity = 0x80000000;

    cap = mesh->m68.capacity;
    mesh->m68.size = 0;
    if ((int)cap >= 0)
        alloc()->Free(mesh->m68.data, (cap & 0x3fffffff) * 8);
    mesh->m68.data = 0;
    mesh->m68.capacity = 0x80000000;

    items = a50->data;
    for (int i = (int)a50->size - 1; i >= 0; --i) {
        Item& it = items[i];
        cap = it.capacity;
        it.size = 0;
        if ((int)cap >= 0)
            alloc()->Free(it.data, (cap & 0x3fffffff) * 16);
        it.data = 0;
        it.capacity = 0x80000000;
    }
    cap = a50->capacity;
    a50->size = 0;
    if ((int)cap >= 0)
        alloc()->Free(a50->data, (cap & 0x3fffffff) * 16);
    a50->data = 0;
    a50->capacity = 0x80000000;

    hkMapBase_clearAndDeallocate_hkMap(&mesh->m40, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_hkMap(&mesh->m40);
    mesh->vptr = (void**)hkgpAbstractMesh_vftable;
    hkgpAbstractMeshDefinitions_List_reset_hkGeometryProcessing(&mesh->m28);
    hkGeometryProcessing_PoolAllocator_dtor_hkGeometryProcessing(&mesh->m28);
    hkgpAbstractMeshDefinitions_List_reset_hkGeometryProcessing_2(&mesh->m10);
    hkGeometryProcessing_PoolAllocator_dtor_hkGeometryProcessing_2(&mesh->m10);
    mesh->vptr = (void**)hkBaseObject_vftable;
}
}   // namespace ns_hkgpIndexedMesh_dtor

// @f4 0x14180cff0
namespace ns_hkArrayBase_hkgpIndexedMesh_EdgeMatch_operator_delete {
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

void hkArrayBase_hkgpIndexedMesh_EdgeMatch_operator_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkArrayBase_hkgpIndexedMesh_EdgeMatch_operator_delete

// @f4 0x1418100f0
namespace ns_hkGeometryProcessing_Prng_nextBaryCenter3D {
// hkGeometryProcessing::Prng::nextBaryCenter3D(hkVector4f&)
// src: PC_PDB_2019 0x1418100f0 (function name)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/hkGeometryProcessing.h (Prng: nextUint32, nextReal, nextBaryCenter3D)
// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/hkGeometryProcessing.h (every line used here reads the same)

struct hkGeometryProcessing
{
    /// KISS Based PRNG (http://www.cs.ucl.ac.uk/staff/d.jones/GoodPracticeRNG.pdf)
    struct Prng
    {
        /// Return the next unsigned int, range: [0,4294967295]
        __forceinline hkUint32 nextUint32()
        {
            m_y ^= (m_y << 5);
            m_y ^= (m_y >> 7);
            m_y ^= (m_y << 22);
            const hkInt32 t = (hkInt32)(m_z + m_w + m_c);
            m_z = m_w;
            m_c = t < 0 ? 1 : 0;
            m_w = (hkUint32)(t & 2147483647);
            m_x += 1411392427;

            return m_x + m_y + m_w;
        }

        /// Return the next hkReal, range: [0,1]
        __forceinline hkReal nextReal()
        {
            return nextUint32() / 4294967296.0f;
        }

        /// Return the next 3d bary-center.
        void nextBaryCenter3D(hkVector4f& bc);

        hkUint32 m_x, m_y, m_z, m_w, m_c;
    };
};

void hkGeometryProcessing::Prng::nextBaryCenter3D(hkVector4f& bc)
{
    const hkSimdReal x = hkSimdReal::fromFloat(nextReal()).sqrt<HK_ACC_FULL, HK_SQRT_SET_ZERO>();
    const hkSimdReal y = hkSimdReal::fromFloat(nextReal());
    bc.set(hkSimdReal::getConstant<HK_QUADREAL_1>() - x, x * (hkSimdReal::getConstant<HK_QUADREAL_1>() - y), x * y, hkSimdReal::getConstant<HK_QUADREAL_0>());
}
}   // namespace ns_hkGeometryProcessing_Prng_nextBaryCenter3D

// @f4 0x141810420
namespace ns_hkSortedTree_preAllocateNodes_hkGeometryProcessing {
extern "C" {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserve(void* result, unsigned char* alloc, void** data, int n, int elemSize);
}

struct hkResult { int m_res; };

#pragma pack(push, 4)
struct Node {
    unsigned __int64 m_value;
    int m_children[2];
    int m_parent;
};
#pragma pack(pop)

struct hkArray {
    Node* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    __forceinline int getSize() const { return m_size; }

    __forceinline void reserve(int n) {
        int capacity = getCapacity();
        if (capacity < n) {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkResult result;
            hkArrayUtil_reserve(&result, hkContainerHeapAllocator_s_alloc, (void**)this, newSize, sizeof(Node));
        }
    }

    __forceinline void expandBy(int n) {
        int oldSize = m_size;
        reserve(m_size + n);
        Node* p = m_data + m_size;
        __int64 count64 = n;
        if (n > 0) {
            do {
                if (p)
                    p->m_value = 0;
                ++p;
            } while (--count64 != 0);
        }
        m_size += n;
    }

    __forceinline Node& operator[](int idx) { return m_data[idx]; }
};

struct SortedTree {
    hkArray m_nodes;
    int m_size;
    int m_root;
    int m_free;
};

// src: PC_PDB_2019 0x141810420
void hkSortedTree_preAllocateNodes_hkGeometryProcessing(SortedTree* self, int count) {
    if (count) {
        int first = self->m_nodes.getSize();
        int last = first + count - 1;
        self->m_nodes.expandBy(count);
        for (int i = first; i < last; ++i) {
            self->m_nodes[i].m_parent = i + 1;
            self->m_nodes[i].m_children[0] = i;
        }
        self->m_nodes[last].m_parent = self->m_free;
        self->m_nodes[last].m_children[0] = last;
        self->m_free = first;
    }
}
}   // namespace ns_hkSortedTree_preAllocateNodes_hkGeometryProcessing

// @f4 0x1418107c0
namespace ns_hkcdTreeQueriesStacks_Dynamic_64_unsigned_int_push {
struct IntArray
{
    int32_t* data;
    int32_t size;
    uint32_t flags;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lockBase, IntArray* array, uint32_t allocatorTag);

int32_t* hkcdTreeQueriesStacks_Dynamic_64_unsigned_int_push(IntArray* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 4);

    int64_t index = (int64_t)(int32_t)array->size;
    int32_t* slot = array->data + index;
    array->size = (int32_t)array->size + 1;
    return slot;
}
}   // namespace ns_hkcdTreeQueriesStacks_Dynamic_64_unsigned_int_push

// @f4 0x141810810
namespace ns_hkcdTreeQueriesStacks_Dynamic_64_unsigned_int64_push {
struct IntArray;

struct QwordArray {
    uint64_t* data;
    int32_t size;
    uint32_t flags;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,IntArray*,uint32_t);

uint64_t* hkcdTreeQueriesStacks_Dynamic_64_unsigned_int64_push(QwordArray* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (IntArray*)array, 8);

    uint64_t* slot = &array->data[array->size];
    array->size++;
    return slot;
}
}   // namespace ns_hkcdTreeQueriesStacks_Dynamic_64_unsigned_int64_push

// @f4 0x141810b00
namespace ns_hkSortedTree_remove_hkGeometryProcessing {
struct Object;

struct Object
{
    void* __restrict m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
    uint8_t pad14[0x4];
    int m18; // +0x18
    void hkSortedTree_remove_hkGeometryProcessing(int32_t apArg2);
};

void hkSortedTree_removeNode_hkGeometryProcessing(void*, int);

void Object::hkSortedTree_remove_hkGeometryProcessing(int apArg2)
{
    hkSortedTree_removeNode_hkGeometryProcessing(this, apArg2);
    int value2;
    (((int*)this->m0))[(__int64)apArg2 * 5 + 4] = this->m18;
    value2 = this->m18;
    this->m18 = apArg2;
    --this->m10;
}
}   // namespace ns_hkSortedTree_remove_hkGeometryProcessing

// @f4 0x141810b40
namespace ns_hkSortedTree_removeNode_hkGeometryProcessing {
typedef unsigned int hkUint32;
typedef int          hkInt32;

namespace hkGeometryProcessingInternals
{
    // Entry of the cluster merging queue: the cost it was queued with and the cluster it stands for.
    struct ClusterQueueNode
    {
        float m_cost;    // +0
        int   m_index;   // +4, the sort key
    };
}

template <typename T>
class hkContainerHeapAllocator
{
};

template <typename T, typename ALLOCATOR>
class hkArray
{
public:
    T* m_data;                  // +0
    int m_size;                 // +8
    int m_capacityAndFlags;     // +12

    T& operator[](int index) { return m_data[index]; }
};

class hkSortedTreeBase
{
public:
    // Three way comparison of two keys: negative, zero or positive.
    struct CompareValues
    {
        static int compare(const int& a, const int& b) { return a < b ? -1 : (b < a ? 1 : 0); }
    };

    // Keep it simple random number source: the bit it hands out picks a side of the tree.
    struct Prng
    {
        Prng() { reset(); }
        void reset() { m_x = 123456789; m_y = 234567891; m_z = 345678912; m_w = 456789123; m_c = 0; }

        hkUint32 nextUint32()
        {
            m_y ^= (m_y<<5);
            m_y ^= (m_y>>7);
            m_y ^= (m_y<<22);
            const hkInt32 t = (hkInt32) (m_z + m_w + m_c);
            m_z = m_w;
            m_c = t < 0 ? 1 : 0;
            m_w = (hkUint32) (t & 2147483647);
            m_x += 1411392427;

            return m_x + m_y + m_w;
        }

        hkInt32 nextInt32() { return hkInt32(nextUint32() >> 1); }

        hkUint32 m_x, m_y, m_z, m_w, m_c;
    };
};

// Binary search tree over node indices, stored inside one array of fixed size nodes.
template <typename VALUE, typename COMPARE, typename INDEX, int NODE_SIZE>
class hkSortedTree : public hkSortedTreeBase
{
public:
    struct Node
    {
        VALUE m_value;        // +0
        INDEX m_children[2];  // +8
        INDEX m_parent;       // +16
    };

    hkArray<Node, hkContainerHeapAllocator<Node> > m_nodes;   // +0
    int m_size;                                              // +16
    INDEX m_root;                                            // +20
    INDEX m_free;                                            // +24
    hkSortedTreeBase::Prng m_prng;                            // +28

    void removeNode(INDEX nodeIndex);
};

// src: PC_PDB_2019 0x141810b40
template <typename VALUE, typename COMPARE, typename INDEX, int NODE_SIZE>
void hkSortedTree<VALUE, COMPARE, INDEX, NODE_SIZE>::removeNode(INDEX nodeIndex)
{
    Node& node = m_nodes[nodeIndex];
    INDEX parentIndex = node.m_parent;
    // Slot that holds this node: one of its parent's children, or the root when it has no parent.
    INDEX& parentRef = parentIndex ? (m_nodes[parentIndex].m_children[0] == nodeIndex ? m_nodes[parentIndex].m_children[0] : m_nodes[parentIndex].m_children[1]) : m_root;

    if (node.m_children[0])
    {
        if (node.m_children[1])
        {
            // Two children: promote the subtree on a random side and hang the other one on its
            // deepest slot, so that repeated removals stay balanced.
            const int side = m_prng.nextInt32() & 1;
            const int opp = 1 - side;

            INDEX sideIndex = node.m_children[side];
            while (m_nodes[sideIndex].m_children[opp]) sideIndex = m_nodes[sideIndex].m_children[opp];

            m_nodes[sideIndex].m_children[opp]      =   node.m_children[opp];
            m_nodes[node.m_children[opp]].m_parent  =   sideIndex;

            parentRef                   =   node.m_children[side];
            m_nodes[parentRef].m_parent =   parentIndex;
        }
        else
        {
            parentRef                   =   node.m_children[0];
            m_nodes[parentRef].m_parent =   parentIndex;
        }
    }
    else
    {
        if (node.m_children[1])
        {
            parentRef                   =   node.m_children[1];
            m_nodes[parentRef].m_parent =   parentIndex;
        }
        else
        {
            parentRef   =   0;
        }
    }

    node.m_parent       =   0;
    node.m_children[0]  =   nodeIndex;
}

template class hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode, hkSortedTreeBase::CompareValues, int, 16>;
}   // namespace ns_hkSortedTree_removeNode_hkGeometryProcessing

// @f4 0x141810cf0
namespace ns_hkArray_reserve_hkGeometryProcessing {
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
extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserve(HashSlot* slot, void* key, HashTable* table, int capacity, int mode);

HashSlot* hkArray_reserve_hkGeometryProcessing(HashTable* table, HashSlot* slot, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, &hkContainerHeapAllocator_s_alloc, table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArray_reserve_hkGeometryProcessing

// @f4 0x141810d50
namespace ns_hkArray_hkVector4f_hkContainerHeapAllocator_reserveExactly {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct hkContainerHeapAllocator {};

enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult
{
    hkResult(hkResultEnum value) : m_enum(value) {}
    hkResultEnum m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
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
    hkResult reserveExactly(int size);
};

class hkVector4f { public: __m128 m_quad; };
// src: PC_PDB_2019 0x141810d50
template <>
hkResult hkArray<hkVector4f, hkContainerHeapAllocator>::reserveExactly(int size)
{
    if ((m_capacityAndFlags & 0x3fffffff) < size)
        return hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, size, sizeof(hkVector4f));
    return HK_SUCCESS;
}
}   // namespace ns_hkArray_hkVector4f_hkContainerHeapAllocator_reserveExactly

// @f4 0x141810da0
namespace ns_hkgpAbstractMeshDefinitions_List_reset_hkGeometryProcessing {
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

struct hkContainerHeapAllocator {};

namespace hkGeometryProcessing {

template <typename T, int N, typename Allocator>
struct PoolAllocator
{
    struct Pool
    {
        char data[0xe08];
        Pool* m_prev;       // 0xe08
        Pool* m_next;       // 0xe10
        char pad[8];
    };

    Pool* m_firstPool;
};

}

namespace hkgpIndexedMeshDefinitions {
struct Triangle { char data[0x10]; };
struct Vertex { char data[0x10]; };
struct VertexBase { char data[0x10]; };
}

namespace hkgpAbstractMeshDefinitions {

template <typename T, typename Base, typename Allocator>
struct List
{
    struct Item : Base { };

    void reset();

    Allocator m_allocator;      // 0x00
    T* m_used;                  // 0x08
    int m_numUsed;              // 0x10
    unsigned int m_uid;         // 0x14
};

}

using namespace hkGeometryProcessing;
using namespace hkgpIndexedMeshDefinitions;
using namespace hkgpAbstractMeshDefinitions;

typedef PoolAllocator<Vertex, 32, hkContainerHeapAllocator> VertexPool;
typedef PoolAllocator<Triangle, 32, hkContainerHeapAllocator> TrianglePool;

// src: PC_PDB_2019 0x141810da0
template <>
void List<Triangle, List<Vertex, VertexBase, VertexPool>::Item, TrianglePool>::reset()
{
    while (m_allocator.m_firstPool)
    {
        TrianglePool::Pool* pool = m_allocator.m_firstPool;
        if (pool->m_prev)
            pool->m_prev->m_next = pool->m_next;
        else
            m_allocator.m_firstPool = pool->m_next;
        if (pool->m_next)
            pool->m_next->m_prev = pool->m_prev;
        hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
        allocator.Free(pool, sizeof(TrianglePool::Pool));
    }
    m_used = 0;
    m_numUsed = 0;
}
}   // namespace ns_hkgpAbstractMeshDefinitions_List_reset_hkGeometryProcessing

// @f4 0x141810e30
namespace ns_hkgpAbstractMeshDefinitions_List_reset_hkGeometryProcessing_2 {
// Clears a doubly linked list of pool-allocated items and resets its counters.
// src: PC_PDB_2019 0x141810e30

struct hkgpVertexItem {
    char vertex[0x608];
    hkgpVertexItem* pPrev;   // +0x608
    hkgpVertexItem* pNext;   // +0x610
};

struct hkPoolAllocatorVtbl {
    void (*slot0)();
    void (*slot1)();
    void (*deallocate)(void* self, void* p, unsigned int size);
};

struct hkPoolAllocator {
    hkPoolAllocatorVtbl* vtbl;
};

struct hkgpVertexList {
    hkgpVertexItem* pHead;   // +0x00
    uint64_t count;          // +0x08
    uint32_t extra;          // +0x10
};

extern "C" hkPoolAllocator hkContainerHeapAllocator_s_alloc;

void hkgpAbstractMeshDefinitions_List_reset_hkGeometryProcessing_2(hkgpVertexList* list)
{
    while (list->pHead != 0)
    {
        hkgpVertexItem* p = list->pHead;
        if (p->pPrev != 0)
            p->pPrev->pNext = p->pNext;
        else
            list->pHead = p->pNext;
        if (p->pNext != 0)
            p->pNext->pPrev = p->pPrev;
        hkContainerHeapAllocator_s_alloc.vtbl->deallocate(&hkContainerHeapAllocator_s_alloc, p, 0x620);
    }
    list->count = 0;
    list->extra = 0;
}
}   // namespace ns_hkgpAbstractMeshDefinitions_List_reset_hkGeometryProcessing_2

// @f4 0x141810ec0
namespace ns_hkgpAbstractMesh_reset_hkGeometryProcessing {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x17];
    unsigned char m28; // +0x28
};

void hkgpAbstractMeshDefinitions_List_reset_hkGeometryProcessing(void*);
void hkgpAbstractMeshDefinitions_List_reset_hkGeometryProcessing_2(void*);

void hkgpAbstractMesh_reset_hkGeometryProcessing(Object* apArg1)
{
    hkgpAbstractMeshDefinitions_List_reset_hkGeometryProcessing_2(&apArg1->m10);
    hkgpAbstractMeshDefinitions_List_reset_hkGeometryProcessing(&apArg1->m28);
}
}   // namespace ns_hkgpAbstractMesh_reset_hkGeometryProcessing

// @f4 0x141810f10
namespace ns_hkGeometryProcessing_HashTable_setBucketsCount_hkGeometryProcessing {
struct Elem12 {
    char pad[12];
};

struct BucketTable {
    hkArray<hkArray<Elem12>> m_buckets;
    int m_count;

    void hkGeometryProcessing_HashTable_setBucketsCount_hkGeometryProcessing(int numBuckets);
};

void BucketTable::hkGeometryProcessing_HashTable_setBucketsCount_hkGeometryProcessing(int numBuckets) {
    m_buckets.clear();
    m_count = 0;
    m_buckets.setSize(numBuckets);
    for (int i = 0; i < numBuckets; ++i) {
        m_buckets[i].clear();
    }
}
}   // namespace ns_hkGeometryProcessing_HashTable_setBucketsCount_hkGeometryProcessing
