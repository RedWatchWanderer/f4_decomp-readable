// Functions of Havok/common/internal/geometryprocessing/mesh/hkgpMesh in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x14194e020
namespace ns_hkgpMesh_fetchAreaSortedTriangles {
// src: PC_PDB_2019 0x14194e020
// Havok/Common/Internal/GeometryProcessing/Mesh/hkgpMesh.cpp: collects every triangle of the mesh (optionally
// resetting its plane id) and sorts them by area.

class hkMemoryAllocator;

// src: Havok (hkContainerHeapAllocator::s_alloc)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// src: Havok (hkResult)
struct hkResult
{
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;
};

// src: Havok (hkArrayUtil)
struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

// src: PC_PDB_2019 (hkArray<T, hkContainerHeapAllocator>)
template <class T>
class hkArray
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    int getSize() const { return m_size; }
    T* begin() { return m_data; }
    void clear() { m_size = 0; }
    void reserve(int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
            hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, n, sizeof(T));
    }
    void pushBackUnchecked(const T& t)
    {
        constructWithCopy(m_data + m_size, 1, t);
        m_size++;
    }
    static void constructWithCopy(T* p, int n, const T& t)
    {
        for (int i = 0; i < n; ++i)
            p[i] = t;
    }

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: PC_PDB_2019 (hkgpMeshBase)
namespace hkgpMeshBase
{
    struct Triangle
    {
        Triangle* m_next;      // 00
        Triangle* m_prev;      // 08
        char m_vertexData[0x44];
        int m_planeId;         // 54
    };
}

// src: PC_PDB_2019 (hkgpAbstractMesh<...>::List)
template <class T>
struct hkgpMeshList
{
    T* m_used;                 // 00
    int m_numUsed;             // 08
    T* m_free;                 // 10
    int m_numFree;             // 18
};

// src: PC_PDB_2019 (hkAlgorithm)
namespace hkAlgorithm
{
    template <class T, class L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess);

    template <class T, class L>
    inline void quickSort(T* pArr, int numElem, L cmpLess)
    {
        if (numElem > 1)
            quickSortRecursive(pArr, 0, numElem - 1, cmpLess);
    }
}

// src: PC_PDB_2019 (hkgpMesh)
class hkgpMesh
{
public:
    struct SortByArea
    {
        bool operator()(const hkgpMeshBase::Triangle* a, const hkgpMeshBase::Triangle* b) const;
    };

    void fetchAreaSortedTriangles(hkArray<hkgpMeshBase::Triangle*>& triangles, bool resetPlaneId) const;

    void* m_vtable;                                  // 00 hkReferencedObject
    int m_memSizeAndRefCount;                        // 08
    hkgpMeshList<hkgpMeshBase::Triangle> m_vertices; // 10
    hkgpMeshList<hkgpMeshBase::Triangle> m_triangles;// 30
};

void hkgpMesh::fetchAreaSortedTriangles(hkArray<hkgpMeshBase::Triangle*>& triangles, bool resetPlaneId) const
{
    triangles.clear();
    triangles.reserve(m_triangles.m_numUsed);
    for (hkgpMeshBase::Triangle* t = m_triangles.m_used; t; t = t->m_next)
    {
        if (resetPlaneId)
            t->m_planeId = -1;
        triangles.pushBackUnchecked(t);
    }
    hkAlgorithm::quickSort(triangles.begin(), triangles.getSize(), SortByArea());
}
}   // namespace ns_hkgpMesh_fetchAreaSortedTriangles

// @f4 0x14194e7f0
namespace ns_hkgpMesh_checkOverlap {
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
void __fastcall hkcdTreeQueries_unary_hkgpMesh(const void* tree, void* stack, void* wrapper);
}

struct __declspec(align(16)) hkAabb {
    __m128 m_min;
    __m128 m_max;
};

struct IConvexShape {
    virtual void Pad0() = 0;
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual const hkAabb& getAabb(hkAabb& out) const = 0;
};

struct __declspec(align(16)) CollideShapeTriangle {
    __m128 m_margin;
    void* m_mesh;
    IConvexShape* m_shape;
    void* m_outTriangles;
    bool m_overlaps;
    bool m_earlyExit;
};

struct __declspec(align(16)) AabbWrapper {
    CollideShapeTriangle* m_query;
    int32_t m_flag;
    uint32_t m_pad0c;
    hkAabb m_aabb;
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
    uint64_t* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    uint64_t* m_localMemory;
    int32_t m_initialCapacity;

    __forceinline hkLocalArray(int32_t capacity)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
        , m_initialCapacity(capacity)
    {
        hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(uint64_t))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        uint64_t* mem;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<uint64_t*>(cur);
        } else {
            mem = static_cast<uint64_t*>(hkLifoAllocator_allocateFromNewSlab(lifo, alignedBytes));
        }
        m_data = mem;
        m_localMemory = mem;
        m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
    }

    __forceinline ~hkLocalArray() {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        uint64_t* mem = m_localMemory;
        int32_t alignedBytes = ((m_initialCapacity * static_cast<int32_t>(sizeof(uint64_t))) + 0x7f) & ~0x7f;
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
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(uint64_t)));
        }
    }
};

struct hkgpMesh {
    uint8_t pad00[0x40];
    void* m_mesh;
    void* m_tree;

    bool checkOverlap(IConvexShape* shape, float margin, bool earlyExit) const;
};

// Checks whether a convex shape overlaps the mesh dynamic tree using a LIFO-backed traversal stack.
// src: PC_PDB_2019 0x14194e7f0
bool hkgpMesh::checkOverlap(IConvexShape* shape, float margin, bool earlyExit) const {
    CollideShapeTriangle query;
    query.m_margin = _mm_shuffle_ps(_mm_load_ss(&margin), _mm_load_ss(&margin), 0);
    query.m_mesh = m_mesh;
    query.m_shape = shape;
    query.m_outTriangles = 0;
    query.m_overlaps = false;
    query.m_earlyExit = earlyExit;

    hkAabb tmpAabb;
    const hkAabb& aabb = shape->getAabb(tmpAabb);
    const void* tree = m_tree;
    {
        AabbWrapper wrapper;
        wrapper.m_query = &query;
        wrapper.m_flag = 1;
        wrapper.m_aabb = aabb;
        hkLocalArray stack(0x40);
        hkcdTreeQueries_unary_hkgpMesh(tree, &stack, &wrapper);
    }
    return query.m_overlaps;
}
}   // namespace ns_hkgpMesh_checkOverlap

// @f4 0x14194e990
namespace ns_hkgpMesh_enumerateOverlaps {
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
void __fastcall hkcdTreeQueries_unary_hkgpMesh(const void* tree, void* stack, void* wrapper);
}

struct __declspec(align(16)) hkAabb {
    __m128 m_min;
    __m128 m_max;
};

struct IConvexShape {
    virtual void Pad0() = 0;
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual const hkAabb& getAabb(hkAabb& out) const = 0;
};

struct __declspec(align(16)) CollideShapeTriangle {
    __m128 m_margin;
    void* m_mesh;
    IConvexShape* m_shape;
    void* m_outTriangles;
    bool m_overlaps;
    bool m_earlyExit;
};

struct __declspec(align(16)) AabbWrapper {
    CollideShapeTriangle* m_query;
    int32_t m_flag;
    uint32_t m_pad0c;
    hkAabb m_aabb;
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
    uint64_t* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    uint64_t* m_localMemory;
    int32_t m_initialCapacity;

    __forceinline hkLocalArray(int32_t capacity)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
        , m_initialCapacity(capacity)
    {
        hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(uint64_t))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        uint64_t* mem;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<uint64_t*>(cur);
        } else {
            mem = static_cast<uint64_t*>(hkLifoAllocator_allocateFromNewSlab(lifo, alignedBytes));
        }
        m_data = mem;
        m_localMemory = mem;
        m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
    }

    __forceinline ~hkLocalArray() {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        uint64_t* mem = m_localMemory;
        int32_t alignedBytes = ((m_initialCapacity * static_cast<int32_t>(sizeof(uint64_t))) + 0x7f) & ~0x7f;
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
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(uint64_t)));
        }
    }
};

struct hkgpMesh {
    uint8_t pad00[0x40];
    void* m_mesh;
    void* m_tree;

    bool enumerateOverlaps(IConvexShape* shape, void* outTriangles, float margin, bool earlyExit) const;
};

// Enumerates mesh triangles overlapping a convex shape using a LIFO-backed traversal stack.
// src: PC_PDB_2019 0x14194e990
bool hkgpMesh::enumerateOverlaps(IConvexShape* shape, void* outTriangles, float margin, bool earlyExit) const {
    CollideShapeTriangle query;
    query.m_margin = _mm_shuffle_ps(_mm_load_ss(&margin), _mm_load_ss(&margin), 0);
    query.m_mesh = m_mesh;
    query.m_shape = shape;
    query.m_earlyExit = earlyExit;
    query.m_overlaps = false;
    query.m_outTriangles = outTriangles;

    hkAabb tmpAabb;
    const hkAabb& aabb = shape->getAabb(tmpAabb);
    const void* tree = m_tree;
    {
        AabbWrapper wrapper;
        wrapper.m_query = &query;
        wrapper.m_flag = 1;
        wrapper.m_aabb = aabb;
        hkLocalArray stack(0x40);
        hkcdTreeQueries_unary_hkgpMesh(tree, &stack, &wrapper);
    }
    return query.m_overlaps;
}
}   // namespace ns_hkgpMesh_enumerateOverlaps

// @f4 0x14194eb30
namespace ns_hkgpMesh_isConcave {
struct hkgpMeshBase
{
    struct Triangle;

    struct Edge
    {
        Triangle* m_triangle;
        int m_index;
    };
};

class hkgpMesh : public hkgpMeshBase
{
public:
    static hkSimdFloat32 tetrahedronVolume6(Edge edge);
    bool isConcave(Edge edge, float tolerance) const;
};

// src: PC_PDB_2019 0x14194eb30
bool hkgpMesh::isConcave(Edge edge, float tolerance) const
{
    return tetrahedronVolume6(edge).isLess(hkSimdFloat32::fromFloat(tolerance));
}
}   // namespace ns_hkgpMesh_isConcave

// @f4 0x14194eb80
namespace ns_hkgpMesh_tetrahedronVolume6 {
struct hkgpMeshBaseVertex
{
    char pad00[0x20];
    hkVector4f m_position;      // 0x20
};

struct hkgpMeshBaseTriangle
{
    char pad00[0x10];
    hkgpMeshBaseVertex* m_vertices[3];  // 0x10
    hkUint64 m_links[3];                // 0x28 (pointer + 2 tag bits)
};

namespace hkgpMeshBase
{
struct Edge
{
    hkgpMeshBaseTriangle* m_triangle;
    int m_index;
    static int prev(int i) { return (0x12 >> (i * 2)) & 3; }
};
}

class hkgpMesh
{
public:
    static hkSimdFloat32 tetrahedronVolume6(hkgpMeshBase::Edge edge);
};

// Havok header helper (real: ?tetrahedronVolume6@hkGeometryProcessing@@SA?AVhkSimdFloat32@@AEBVhkVector4f@@000@Z,
// out-of-line copy at 0x14182ec10 has this exact body); inlined into the target.
class hkGeometryProcessing
{
public:
    static hkSimdFloat32 tetrahedronVolume6(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, const hkVector4f& d)
    {
        hkMatrix3f m;
        m.getColumn(0).setSub(b, a);
        m.getColumn(1).setSub(c, a);
        m.getColumn(2).setSub(d, a);
        return m.getDeterminant();
    }
};

// src: PC_PDB_2019 0x14194eb80
hkSimdFloat32 hkgpMesh::tetrahedronVolume6(hkgpMeshBase::Edge edge)
{
    hkUint64 link = edge.m_triangle->m_links[edge.m_index];
    int otherIndex = (int)(link & 3);
    hkgpMeshBaseTriangle* other = (hkgpMeshBaseTriangle*)(link & ~(hkUint64)3);
    if (!other)
        return hkSimdFloat32::getConstant<HK_QUADREAL_0>();
    const hkVector4f& a = edge.m_triangle->m_vertices[edge.m_index]->m_position;
    const hkVector4f& b = other->m_vertices[otherIndex]->m_position;
    const hkVector4f& c = edge.m_triangle->m_vertices[hkgpMeshBase::Edge::prev(edge.m_index)]->m_position;
    const hkVector4f& d = other->m_vertices[hkgpMeshBase::Edge::prev(otherIndex)]->m_position;
    return hkGeometryProcessing::tetrahedronVolume6(a, b, c, d);
}
}   // namespace ns_hkgpMesh_tetrahedronVolume6

// @f4 0x14194ec30
namespace ns_hkgpMesh_createTriangle {
struct Payload;

struct Vec3 {
    float x;
    float y;
    float z;
    float unk0c;
    float unk10;
    float unk14;
    float unk18;
    float unk1c;
};

struct Node {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    int32_t unk50;
};

Node* hkgpAbstractMeshDefinitions_List_allocate_hkgpMesh_2(void* owner);
void hkgpMesh_setPlane_hkVector4f_hkVector4f_hkVector4f_hkVector4f_bool(void*,Payload*,Payload*,Payload*,void*,bool);

Node* hkgpMesh_createTriangle(void* owner, Vec3* a, Vec3* b, Vec3* c)
{
    Node* node = hkgpAbstractMeshDefinitions_List_allocate_hkgpMesh_2((uint8_t*)owner + 0x28);
    node->unk50 = -1;

    uint64_t* zeroSlots = &node->unk28;
    zeroSlots[0] = 0;
    zeroSlots[1] = 0;
    zeroSlots[2] = 0;

    node->unk10 = a;
    node->unk18 = b;
    node->unk20 = c;
    hkgpMesh_setPlane_hkVector4f_hkVector4f_hkVector4f_hkVector4f_bool(owner, (Payload*)((Vec3*)((uint8_t*)a + 0x20)), (Payload*)((Vec3*)((uint8_t*)b + 0x20)),
                  (Payload*)((Vec3*)((uint8_t*)c + 0x20)), (void*)&node->unk40, 1);
    return node;
}
}   // namespace ns_hkgpMesh_createTriangle

// @f4 0x14194ecd0
namespace ns_hkgpMesh_findEdge {
struct Node {
    Node* next;
    void* prev;
    uint64_t vertices[3];
};

static inline const uint64_t* slotPtr(const Node* node, uint64_t offset)
{
    return reinterpret_cast<const uint64_t*>(reinterpret_cast<const uint8_t*>(node) + 16 + offset);
}

struct Context {
    uint8_t pad00[0x30];
    Node* head;
};

struct Result {
    Node* node;
    union {
        struct {
            uint32_t index;
            uint32_t unk0c;
        } pair;
        uint64_t raw;
    } data;
};

namespace hkgpMeshBase {
struct Vertex;
struct Edge {
    void* triangle;
    uint32_t index;
    uint32_t pad;
};
}
struct hkgpMesh {
    hkgpMeshBase::Edge findEdge(const hkgpMeshBase::Vertex* s, const hkgpMeshBase::Vertex* e) const;
};

extern "C" {
extern Result hkgpTopology_Edge_e_2;
extern uint32_t hkgpTopology_Edge_local_static_guard_2;
}

// src: PC_PDB_2019 0x14194ecd0
hkgpMeshBase::Edge hkgpMesh::findEdge(const hkgpMeshBase::Vertex* s, const hkgpMeshBase::Vertex* e) const
{
    const Context* context = reinterpret_cast<const Context*>(this);
    const uint64_t first = reinterpret_cast<uint64_t>(s);
    const uint64_t second = reinterpret_cast<uint64_t>(e);
    hkgpMeshBase::Edge edge;
    Result* result = reinterpret_cast<Result*>(&edge);
    for (Node* node = context->head; node; node = node->next) {
        int j = 2;
        for (int i = 0; i < 3; ++i) {
            if (node->vertices[j] == first && node->vertices[i] == second) {
                result->node = node;
                result->data.pair.index = j;
                return edge;
            }
            j = i;
        }
    }
    Result* out = result;
    uint32_t guard = hkgpTopology_Edge_local_static_guard_2;
    Node* fallbackNode;
    if ((guard & 1u) == 0) {
        hkgpTopology_Edge_e_2.node = 0;
        hkgpTopology_Edge_e_2.data.pair.index = 0;
        hkgpTopology_Edge_local_static_guard_2 = guard | 1u;
        fallbackNode = 0;
    } else {
        fallbackNode = hkgpTopology_Edge_e_2.node;
    }
    uint64_t cachedRaw = hkgpTopology_Edge_e_2.data.raw;
    out->node = fallbackNode;
    out->data.raw = cachedRaw;
    return edge;
}
}   // namespace ns_hkgpMesh_findEdge

// @f4 0x14194ed90
namespace ns_hkgpMesh_flipEdge {
// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/Topology/hkgpTopology.h
typedef unsigned __int64 Uid;

class hkgpMeshBase
{
public:
    class Vertex;
    class Triangle;
    struct Edge;
};

// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h (vertices and links after the list item)
class hkgpMeshBase::Triangle
{
public:
    hkgpMeshBase::Triangle* m_next;
    hkgpMeshBase::Triangle* m_prev;
    hkgpMeshBase::Vertex* m_vertices[3];
    Uid m_links[3];

    hkgpMeshBase::Vertex*& vertex(int i) { return m_vertices[i]; }
    Uid& link(int i) { return m_links[i]; }
};

// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/Topology/hkgpTopology.h and hkgpTopology.inl
struct hkgpMeshBase::Edge
{
public:
    Edge(hkgpMeshBase::Triangle* t, unsigned i) : m_triangle(t), m_index(i) {}
    Edge(Uid uid)
    {
        m_index = (unsigned)(uid & 3);
        m_triangle = (hkgpMeshBase::Triangle*)(uid & ~(Uid)3);
    }

    bool isValid() const { return m_triangle != 0; }

    Edge link() const { return Edge(m_triangle->link(m_index)); }
    Edge next() const { return Edge(m_triangle, ip1mod3(m_index)); }
    Edge prev() const { return Edge(m_triangle, ip2mod3(m_index)); }

    hkgpMeshBase::Vertex*& start() const { return m_triangle->vertex(m_index); }
    hkgpMeshBase::Vertex*& apex() const { return m_triangle->vertex(ip2mod3(m_index)); }
    Uid uid() const { return (Uid)m_triangle + m_index; }

    void bind(const Edge& edge) const
    {
        m_triangle->link(m_index) = edge.uid();
        if (edge.isValid())
            edge.m_triangle->link(edge.m_index) = uid();
    }

    static unsigned ip1mod3(unsigned i) { return (0x09 >> (i << 1)) & 3; }
    static unsigned ip2mod3(unsigned i) { return (0x12 >> (i << 1)) & 3; }

    hkgpMeshBase::Triangle* m_triangle;
    unsigned m_index;
};

// The empty edge of Edge::null() and its initialization guard, shared with the other users of that helper,
// written out here as the compiler generates them (guard test, zero construction), because the checker
// binds only placeholders for them. The human form, with the static inside null(), does not bind to the
// shared static and guard, so it cannot be used here.
extern hkgpMeshBase::Edge hkgpTopology_Edge_e_2; // ?e@?6??removePartFromClassification@hkgpMesh@@QEAAXHAEBVhkTransformf@@PEBV2@_N@Z@4UEdge@hkgpMeshBase@@A
extern unsigned int hkgpTopology_Edge_local_static_guard_2;

class hkgpConvexHull;

// src: PDB 1.10.155 (member layout of hkgpMesh)
class hkgpMesh
{
public:
    struct IConvexOverlap;

    hkgpMeshBase::Edge flipEdge(hkgpMeshBase::Edge e) const;

    uint8_t unknown000[0x40];
    const IConvexOverlap* m_iconvexoverlap;
    void* m_trianglesTree;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_randSamples;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_planes;
    hkArray<hkgpMeshBase::Triangle*, hkContainerHeapAllocator> m_planeRoots;
    hkgpConvexHull* m_convexHull;
    bool m_hasErrors;
    bool m_hasPerVertexNormals;
    float m_epsMinEdgeSqLength;
    float m_epsMinTwiceTriangleArea;
};

// src: PC_PDB_2019 0x14194ed90
hkgpMeshBase::Edge hkgpMesh::flipEdge(hkgpMeshBase::Edge e) const
{
    const hkgpMeshBase::Edge lk = e.link();
    if (lk.isValid())
    {
        const hkgpMeshBase::Edge sideA = e.next().link(); // Q14: link across the next edge, kept for the bytes (the PDB lists no such local); written inline at its bind the text differs (measured)
        const hkgpMeshBase::Edge sideB = e.prev().link(); // link across the previous edge, read before the first rebinding changes it
        const hkgpMeshBase::Edge farA = lk.next().link(); // Q14: link across the linked edge's next edge, kept for the bytes (the PDB lists no such local); written inline at its bind the text differs (measured)
        const hkgpMeshBase::Edge farB = lk.prev().link(); // link across the linked edge's previous edge, read before the first rebinding changes it
        e.start() = lk.apex();
        lk.start() = e.apex();
        e.prev().bind(lk.prev());
        e.next().bind(sideA);
        e.bind(farB);
        lk.next().bind(farA);
        lk.bind(sideB);
        return e.prev();
    }

    if ((hkgpTopology_Edge_local_static_guard_2 & 1) == 0)
    {
        hkgpTopology_Edge_local_static_guard_2 |= 1;
        hkgpTopology_Edge_e_2.m_triangle = 0;
        hkgpTopology_Edge_e_2.m_index = 0;
    }
    return hkgpTopology_Edge_e_2;
}
}   // namespace ns_hkgpMesh_flipEdge
