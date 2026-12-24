// Functions of Havok/common/internal/geometryprocessing/mesh/hkgpMesh in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <emmintrin.h>
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x14194d350
namespace ns_hkgpMesh_removeOrphanVertices {
struct hkgpMesh_VertexBlock {
    char pad_00[0xe08];
    hkgpMesh_VertexBlock* m_prev;
    hkgpMesh_VertexBlock* m_next;
    int m_used;
    int m_pad;
};

struct hkgpMesh_Vertex {
    hkgpMesh_Vertex* m_next;
    hkgpMesh_Vertex* m_prev;
    char pad_10[0x30];
    hkVector4f m_pos;
    char pad_50[0x10];
    hkgpMesh_VertexBlock* m_block;
};

struct hkgpMesh_Triangle {
    hkgpMesh_Triangle* m_next;
    hkgpMesh_Triangle* m_prev;
    hkgpMesh_Vertex* m_v[3];
};

class hkgpMesh {
public:
    char pad_00[0x10];
    hkgpMesh_VertexBlock* m_blocks;
    hkgpMesh_Vertex* m_vertices;
    int m_numVertices;
    char pad_24[0xc];
    hkgpMesh_Triangle* m_triangles;

    void invalidateConvexHull();
    int removeUnusedVertices();
};

int hkgpMesh::removeUnusedVertices() {
    int removed = 0;
    for (hkgpMesh_Vertex* v = m_vertices; v; v = v->m_next) {
        hkSimdFloat32 zero;
        zero.setZero();
        v->m_pos.setComponent<0>(zero);
    }
    for (hkgpMesh_Triangle* t = m_triangles; t; t = t->m_next) {
        t->m_v[0]->m_pos.setComponent<0>(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
        t->m_v[1]->m_pos.setComponent<0>(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
        t->m_v[2]->m_pos.setComponent<0>(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    }
    hkgpMesh_Vertex* v = m_vertices;
    while (v) {
        hkgpMesh_Vertex* cur = v;
        v = v->m_next;
        if (cur->m_pos.getComponent<0>().isEqualZero()) {
            hkgpMesh_Vertex* next = cur->m_next;
            hkgpMesh_Vertex* prev = cur->m_prev;
            if (next) {
                next->m_prev = prev;
            }
            if (prev) {
                prev->m_next = next;
            } else {
                m_vertices = next;
            }
            --m_numVertices;
            hkgpMesh_VertexBlock* blk = cur->m_block;
            if (--blk->m_used == 0) {
                if (blk->m_prev) {
                    blk->m_prev->m_next = blk->m_next;
                } else {
                    m_blocks = blk->m_next;
                }
                if (blk->m_next) {
                    blk->m_next->m_prev = blk->m_prev;
                }
                hkContainerHeapAllocator().get(blk).blockFree(blk, 0xe20);
            }
            ++removed;
        }
    }
    if (removed) {
        invalidateConvexHull();
    }
    return removed;
}
}   // namespace ns_hkgpMesh_removeOrphanVertices

// @f4 0x14194d880
namespace ns_hkgpMesh_setVerticesTag {
void hkgpMesh_setVerticesTag(int64_t argument1,uint32_t argument2)
{
  uint64_t *value1;

  for (value1 = *(uint64_t **)(argument1 + 0x18); value1 != (uint64_t *)0x0;
      value1 = (uint64_t *)*value1) {
    *(uint32_t *)((int64_t)value1 + 0x54) = argument2;
  }
  return;
}
}   // namespace ns_hkgpMesh_setVerticesTag

// @f4 0x14194d8b0
namespace ns_hkgpMesh_copyPartIdToVerticesW {
struct Target {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1C;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t value;
};

struct Node {
    Node* next;
    void* unk08;
    Target* targetA;
    Target* targetB;
    Target* targetC;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    uint32_t flags;
};

struct Owner {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    Node* head;
};

void hkgpMesh_copyPartIdToVerticesW(Owner* owner)
{
    Node* node = owner->head;
    while (node != 0)
    {
        node->targetA->value = node->flags | 0x3f000000;
        node->targetB->value = node->flags | 0x3f000000;
        node->targetC->value = node->flags | 0x3f000000;
        node = node->next;
    }
}
}   // namespace ns_hkgpMesh_copyPartIdToVerticesW

// @f4 0x141951420
namespace ns_hkgpMesh_reportBadAreaTriangle {
struct Object;

struct Object
{
    uint8_t pad0[0x88];
    unsigned char m88; // +0x88
};


void hkgpMesh_reportBadAreaTriangle(Object* apArg1)
{
    apArg1->m88 = 1;
}
}   // namespace ns_hkgpMesh_reportBadAreaTriangle

// @f4 0x141951430
namespace ns_hkgpMesh_reportBadEdgeLength {
struct Object;

struct Object
{
    uint8_t pad0[0x88];
    unsigned char m88; // +0x88
};


void hkgpMesh_reportBadEdgeLength(Object* apArg1)
{
    apArg1->m88 = 1;
}
}   // namespace ns_hkgpMesh_reportBadEdgeLength

// @f4 0x141951440
namespace ns_hkgpMesh_reportDuplicatedEdge {
struct Object;

struct Object
{
    uint8_t pad0[0x88];
    unsigned char m88; // +0x88
};


void hkgpMesh_reportDuplicatedEdge(Object* apArg1)
{
    apArg1->m88 = 1;
}
}   // namespace ns_hkgpMesh_reportDuplicatedEdge

// @f4 0x141951450
namespace ns_hkgpMesh_reportInvalidEdgeWinding {
struct Object;

struct Object
{
    uint8_t pad0[0x88];
    unsigned char m88; // +0x88
};


void hkgpMesh_reportInvalidEdgeWinding(Object* apArg1)
{
    apArg1->m88 = 1;
}
}   // namespace ns_hkgpMesh_reportInvalidEdgeWinding

// @f4 0x141951460
namespace ns_hkgpMesh_hasValidTopology {
struct StringBuilder
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    char text[0x200];
};

extern const char string_12[];

int hkgpAbstractMesh_checkTopology(void* object, bool flag);
void hkErrStream_ctor(StringBuilder* builder, char* buffer, uint32_t capacity);
StringBuilder* hkOstream_operator_shl_hkOStream_2(StringBuilder* message, const char* text);
StringBuilder* hkOstream_operator_shl_int(StringBuilder* message, int value);
int hkError_messageError(uint32_t id, char* message, const char* file, uint32_t line);
void hkErrStream_dtor(StringBuilder* builder);

bool hkgpMesh_hasValidTopology(void* object, bool verbose)
{
    int result = hkgpAbstractMesh_checkTopology(object, true);
    if (verbose && result)
    {
        StringBuilder builder;
        hkErrStream_ctor(&builder, builder.text, 0x200);
        hkOstream_operator_shl_hkOStream_2(hkOstream_operator_shl_int(hkOstream_operator_shl_hkOStream_2(&builder, "Invalid mesh topology ("), result), string_12);
        if (hkError_messageError(0x4c5c2afa, builder.text, "GeometryProcessing\\Mesh\\hkgpMesh.cpp", 0x98a))
            __debugbreak();
        hkErrStream_dtor(&builder);
    }
    return result == 0;
}
}   // namespace ns_hkgpMesh_hasValidTopology

// @f4 0x141951650
namespace ns_hkgpMesh_bindEdgeList {
struct hkgpMeshBase
{
    struct Vertex;

    struct Triangle
    {
        uint64_t unk00;
        uint64_t unk08;
        Vertex* m_vertices[3];
        hkUlong m_links[3];
    };

    struct Edge
    {
        Triangle* m_triangle;
        int m_index;

        inline hkUlong uid() const
        {
            return reinterpret_cast<hkUlong>(m_triangle) + static_cast<hkUint32>(m_index);
        }

        inline int nextIndex() const
        {
            return static_cast<int>((static_cast<hkInt64>(9) >> (m_index * 2)) & 3);
        }

        inline Vertex* start() const
        {
            return m_triangle->m_vertices[m_index];
        }

        inline Vertex* end() const
        {
            return m_triangle->m_vertices[nextIndex()];
        }
    };
};

class hkgpMesh
{
public:
    void bindEdgeList(hkArray<hkgpMeshBase::Edge, hkContainerHeapAllocator>& edges);
};

// src: PC_PDB_2019 0x141951650
void hkgpMesh::bindEdgeList(hkArray<hkgpMeshBase::Edge, hkContainerHeapAllocator>& edges)
{
    for (int i = 0; i < edges.getSize(); ++i)
    {
        for (int j = i + 1; j < edges.getSize(); ++j)
        {
            const hkgpMeshBase::Edge& ei = edges[i];
            const hkgpMeshBase::Edge& ej = edges[j];
            bool bound = false;
            if (!ej.m_triangle || (ei.start() == ej.end() && ei.end() == ej.start()))
            {
                ei.m_triangle->m_links[ei.m_index] = ej.uid();
                if (ej.m_triangle)
                {
                    ej.m_triangle->m_links[ej.m_index] = ei.uid();
                }
                bound = true;
            }
            if (bound)
            {
                edges.removeAt(j);
                edges.removeAt(i);
                --i;
                break;
            }
        }
    }
}
}   // namespace ns_hkgpMesh_bindEdgeList

// @f4 0x141955c00
namespace ns_hkgpMesh_checkEdgeCollapseConvex_hkgpMesh_FanEdgeCollector_hkgpMeshBase_Edge {
// hkgpMesh::checkEdgeCollapseConvex (0x141955c00); minimal class copy (PDB layouts: Triangle vertex ptrs at 0x10, links at 0x28; Vertex position at 0x20)
// ref: Havok 2014.1 SDK Common/Internal/GeometryProcessing/Topology/hkgpTopology.h:21-23 (uid2ulong/ulong2uid), :54-100 (Edge next/link), hkgpTopology.inl:14,22 (ip1mod3/ip2mod3)

struct hkgpMeshBase
{
    struct Vertex
    {
        char m_head[0x20];
        hkVector4f m_position;
        char m_tail[0x40];
    };
    struct Triangle
    {
        Triangle* m_next;
        Triangle* m_prev;
        Vertex* m_vertices[3];
        hkUlong m_links[3];
        char m_rest[0x48];
        __forceinline Vertex* vertex(int i) const { return m_vertices[i]; }
        __forceinline hkUlong link(int i) const { return m_links[i]; }
    };
    struct Edge
    {
        __forceinline Edge(Triangle* t, unsigned i) : m_triangle(t), m_index(i) {}
        __forceinline Edge(hkUlong uid) { m_index = (hkUint32)(uid & 3); uid = hkClearBits(uid, 3); m_triangle = *(Triangle**)&uid; }
        static __forceinline unsigned ip1mod3(unsigned i) { return ((0x09 >> (i << 1)) & 3); }
        static __forceinline unsigned ip2mod3(unsigned i) { return ((0x12 >> (i << 1)) & 3); }
        __forceinline Edge next() const { return Edge(m_triangle, ip1mod3(m_index)); }
        __forceinline Edge link() const { return Edge(m_triangle->link(m_index)); }
        __forceinline Vertex* start() const { return m_triangle->vertex(m_index); }
        __forceinline Vertex* end() const { return m_triangle->vertex(ip1mod3(m_index)); }
        Triangle* m_triangle;
        hkUint32 m_index;
    };
};

class hkgpMesh
{
public:
    struct FanEdgeCollector
    {
        hkInplaceArray<hkgpMeshBase::Edge, 16, hkContainerHeapAllocator> m_edges;
    };
    hkBool checkEdgeCollapseConvex(const FanEdgeCollector& fan, hkgpMeshBase::Edge edge) const;
};

hkBool hkgpMesh::checkEdgeCollapseConvex(const FanEdgeCollector& fan, hkgpMeshBase::Edge edge) const
{
    const hkgpMeshBase::Triangle* t0 = edge.m_triangle;
    const hkgpMeshBase::Triangle* t1 = edge.link().m_triangle;
    const hkVector4f& p = edge.end()->m_position;
    for (int i = 0; i < fan.m_edges.getSize(); ++i)
    {
        hkgpMeshBase::Edge e = fan.m_edges[i];
        if (e.m_triangle == t0 || e.m_triangle == t1) continue;
        const hkVector4f& a = e.start()->m_position;
        const hkVector4f& b = e.m_triangle->vertex(hkgpMeshBase::Edge::ip1mod3(e.m_index))->m_position;
        const hkVector4f& c = e.m_triangle->vertex(hkgpMeshBase::Edge::ip2mod3(e.m_index))->m_position;
        hkVector4f e0, e1, n0, f0, f1, n1;
        e0.setSub(b, a);
        e1.setSub(c, a);
        n0.setCross(e0, e1);
        f0.setSub(b, p);
        f1.setSub(c, p);
        n1.setCross(f0, f1);
        hkSimdFloat32 z; z.setZero();
        if (n1.dot<3>(n0).isLess(z)) return false;
    }
    return true;
}
}   // namespace ns_hkgpMesh_checkEdgeCollapseConvex_hkgpMesh_FanEdgeCollector_hkgpMeshBase_Edge

// @f4 0x1419575d0
namespace ns_hkcdTreeQueries_aabbOverlapsWithEarlyExit_hkgpMesh {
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

typedef uint64_t Slot;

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

extern "C" void hkcdTreeQueries_unary_hkgpMesh(const void* tree, DynamicStack& stack, AabbEarlyExitWrap& wrap);

// src: PC_PDB_2019 0x1419575d0
void aabbOverlapsWithEarlyExit(const void* tree, const hkAabb& aabb, void* query) {
    AabbEarlyExitWrap wrap;
    wrap.query = query;
    wrap.earlyExit = 1;
    wrap.aabb = aabb;
    DynamicStack stack(64);
    hkcdTreeQueries_unary_hkgpMesh(tree, stack, wrap);
}
}   // namespace ns_hkcdTreeQueries_aabbOverlapsWithEarlyExit_hkgpMesh

// @f4 0x141957720
namespace ns_hkcdTreeQueries_aabbOverlapsWithEarlyExit_hkgpMesh_2 {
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

typedef uint64_t Slot;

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

extern "C" void hkcdTreeQueries_unary_hkgpMesh_2(const void* tree, DynamicStack& stack, AabbEarlyExitWrap& wrap);

// src: PC_PDB_2019 0x141957720
void aabbOverlapsWithEarlyExit(const void* tree, const hkAabb& aabb, void* query) {
    AabbEarlyExitWrap wrap;
    wrap.query = query;
    wrap.earlyExit = 1;
    wrap.aabb = aabb;
    DynamicStack stack(64);
    hkcdTreeQueries_unary_hkgpMesh_2(tree, stack, wrap);
}
}   // namespace ns_hkcdTreeQueries_aabbOverlapsWithEarlyExit_hkgpMesh_2

// @f4 0x141957870
namespace ns_hkcdTreeQueries_aabbOverlapsWithEarlyExit_hkgpMesh_3 {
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

typedef uint64_t Slot;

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

extern "C" void hkcdTreeQueries_unary_hkgpMesh_3(const void* tree, DynamicStack& stack, AabbEarlyExitWrap& wrap);

// src: PC_PDB_2019 0x141957870
void aabbOverlapsWithEarlyExit(const void* tree, const hkAabb& aabb, void* query) {
    AabbEarlyExitWrap wrap;
    wrap.query = query;
    wrap.earlyExit = 1;
    wrap.aabb = aabb;
    DynamicStack stack(64);
    hkcdTreeQueries_unary_hkgpMesh_3(tree, stack, wrap);
}
}   // namespace ns_hkcdTreeQueries_aabbOverlapsWithEarlyExit_hkgpMesh_3

// @f4 0x141957b10
namespace ns_hkgpJobQueue_appendJob_hkgpMeshInternals_ConcaveEdgeJob_Handle {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint8_t hkgpJobQueue_Box_hkgpMeshInternals_ConcaveEdgeJob_Handle_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkgpJobQueue_push(uint64_t, uint64_t);

void hkgpJobQueue_appendJob_hkgpMeshInternals_ConcaveEdgeJob_Handle(uint64_t argument1,uint64_t *argument2,uint32_t argument3)
{
  int64_t value1;
  uint64_t *value2;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value2 = (uint64_t *)
           ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x48));
  if (value2 != (uint64_t *)0x0) {
    *(uint32_t *)(value2 + 1) = 0xffffffff;
    *(uint32_t *)((int64_t)value2 + 0xc) = argument3;
    *(uint32_t *)(value2 + 3) = 0;
    *(uint32_t *)((int64_t)value2 + 0x1c) = 0x80000008;
    value2[2] = (uint64_t)(value2 + 4);
    *value2 = reinterpret_cast<uint64_t>(hkgpJobQueue_Box_hkgpMeshInternals_ConcaveEdgeJob_Handle_vftable);
    value2[8] = *argument2;
  }
  hkgpJobQueue_push((uint64_t)(argument1), (uint64_t)(value2));
  return;
}
}   // namespace ns_hkgpJobQueue_appendJob_hkgpMeshInternals_ConcaveEdgeJob_Handle

// @f4 0x141957ba0
namespace ns_hkgpTopology_Edge_applyFan_hkgpMesh_CollapseEdgePolicy {
// hkgpTopology::Edge<hkgpMeshBase::Edge, hkgpMeshBase::Vertex, hkgpMeshBase::Triangle, hkgpMeshBase::Vertex*>::applyFan<hkgpMesh::CollapseEdgePolicy>(hkgpMesh::CollapseEdgePolicy&) const
// src: PC_PDB_2019 0x141957ba0 (function and parameter names)
// src: PDB 1.10.155 (hkgpMeshBase::Edge, Vertex, Triangle and hkgpMesh::CollapseEdgePolicy: members and layouts; reduced stand-ins, no header of hkgpMesh ships)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/Topology/hkgpTopology.h, hkgpTopology.inl (hkgpTopology, Edge, applyFan)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h (hkgpAbstractMeshDefinitions)
// src: Havok 2014.1.0 SDK, the same files (every line used here reads the same in both SDKs)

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
        __forceinline EDGE prev() const { return (EDGE(m_triangle, ip2mod3(m_index))); }
        __forceinline EDGE link() const { return (EDGE(m_triangle->link(m_index))); }
        __forceinline EDGE turnCcw() const { return (link().next()); }
        __forceinline EDGE turnCw() const { return (prev().link()); }
        __forceinline TRIANGLE* triangle() const { return (m_triangle); }
        __forceinline int index() const { return ((int)m_index); }
        __forceinline tMVertex& start() const { return (m_triangle->vertex(m_index)); }
        __forceinline tMVertex& end() const { return (m_triangle->vertex(ip1mod3(m_index))); }
        __forceinline tMVertex& apex() const { return (m_triangle->vertex(ip2mod3(m_index))); }
        __forceinline bool isValid() const { return (triangle() != 0); }
        __forceinline Uid uid() const { return packUid(m_triangle, m_index); }
        __forceinline EDGE self() const { return (EDGE(m_triangle, m_index)); }
        __forceinline bool operator==(const EDGE& e) const { return (uid() == e.uid()); }
        __forceinline bool operator!=(const EDGE& e) const { return (uid() != e.uid()); }

        template <typename FNC>
        bool applyFan(FNC& fnc) const;

    protected:
        tTriangle* m_triangle;
        hkUint32 m_index;
    };
};

struct hkgpAbstractMeshDefinitions
{
    typedef hkgpTopology::Uid Uid;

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
    };};

struct hkgpMeshBase
{
    struct Vertex
    {
    };

    struct Triangle;
    struct Edge;

    struct EmptyBase
    {
    };

    struct Triangle : public hkgpAbstractMeshDefinitions::Triangle<Triangle, EmptyBase, Vertex*>
    {
    };

    struct Edge : public hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>
    {
        Edge() {}
        Edge(Triangle* t, unsigned i) : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>(t, i) {}
        Edge(const hkgpTopology::Uid& id) : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>(id) {}
    };
};

class hkgpMesh
{
public:
    bool updatePlane(hkgpMeshBase::Triangle* t);

    struct CollapseEdgePolicy
    {
        bool operator()(const hkgpMeshBase::Edge& e)
        {
            e.start() = m_vertex;
            if (m_updatePlanes)
            {
                m_mesh->updatePlane(e.triangle());
            }
            return true;
        }

        hkgpMesh* m_mesh;
        hkgpMeshBase::Vertex* m_vertex;
        bool m_updatePlanes;
    };
};

// The SDK's applyFan, the library-template body, for this instance.
template <>
template <>
bool hkgpTopology::Edge<hkgpMeshBase::Edge, hkgpMeshBase::Vertex, hkgpMeshBase::Triangle, hkgpMeshBase::Vertex*>::applyFan<hkgpMesh::CollapseEdgePolicy>(hkgpMesh::CollapseEdgePolicy& fnc) const
{
    hkgpMeshBase::Edge base(self());
    hkgpMeshBase::Edge curr(base);
    do
    {
        if (fnc(curr))
            curr = curr.turnCw();
        else
            return false;
    } while (curr.isValid() && (curr != base));
    if (!curr.isValid())
    {
        curr = base.turnCcw();
        while (curr.isValid())
        {
            if (fnc(curr))
                curr = curr.turnCcw();
            else
                return false;
        }
    }
    return true;
}
}   // namespace ns_hkgpTopology_Edge_applyFan_hkgpMesh_CollapseEdgePolicy

// @f4 0x141957d00
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkgpTopology_Edge_applyFan_hkgpMesh_CollapseMetric {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

extern const hkSimdFloat32 g_vectorfConstants_35_m128_f32_0; // Float epsilon, broadcast to all lanes.

struct hkgpMeshBase
{
    struct Vertex;

    struct Triangle
    {
        Triangle* m_next;
        Triangle* m_previous;
        Vertex* m_vertices[3];
        hkUlong m_links[3]; // Adjacent triangle pointer plus its two-bit edge index.
    };

    struct Edge;
};

struct hkgpMeshBase::Vertex
{
    Vertex* m_next;
    Vertex* m_previous;
    char m_attributes[0x10];
    hkVector4f m_position;
};

namespace hkgpTopology
{
template <class Derived, class Vertex, class Triangle, class VertexHandle>
struct Edge
{
    typedef Derived MeshEdge;

    Edge(Triangle* triangle, int index) : m_triangle(triangle), m_index(index) {}
    explicit Edge(hkUlong link)
    {
        m_index = int(link) & 3;
        m_triangle = linkedTriangle(link);
    }

    // Two bits per edge store the next and previous indices in a triangle.
    static int nextIndex(int index) { return (9 >> (index * 2)) & 3; }
    static int previousIndex(int index) { return (0x12 >> (index * 2)) & 3; }
    static Triangle* linkedTriangle(hkUlong link) { return reinterpret_cast<Triangle*>(link & ~hkUlong(3)); }

    VertexHandle start() const { return m_triangle->m_vertices[m_index]; }
    bool isValid() const { return m_triangle != 0; }
    hkUlong key() const { return hkUint32(m_index) + reinterpret_cast<hkUlong>(m_triangle); }

    MeshEdge previous() const { return MeshEdge(m_triangle, previousIndex(m_index)); }
    MeshEdge inverse() const { return MeshEdge(m_triangle->m_links[m_index]); }
    MeshEdge nextAroundStart() const { return previous().inverse(); }

    MeshEdge previousAroundStart() const
    {
        MeshEdge opposite = inverse();
        opposite.m_index = nextIndex(opposite.m_index);
        return opposite;
    }

    template <class Operation>
    bool applyFan(Operation& operation) const;

    Triangle* m_triangle;
    int m_index;
};
}

struct hkgpMeshBase::Edge : hkgpTopology::Edge<hkgpMeshBase::Edge, Vertex, Triangle, Vertex*>
{
    typedef hkgpTopology::Edge<hkgpMeshBase::Edge, Vertex, Triangle, Vertex*> Base;

    Edge(Triangle* triangle, int index) : Base(triangle, index) {}
    explicit Edge(hkUlong link) : Base(link) {}
};

class hkgpMesh
{
public:
    bool setPlane(const hkgpMeshBase::Triangle* triangle, hkVector4f& plane, bool normalize);

    struct CollapseMetric
    {
        __forceinline bool operator()(const hkgpMeshBase::Edge& edge)
        {
            hkgpMeshBase::Triangle* triangle = edge.m_triangle;
            hkVector4f sideA, sideB, normal;
            {
                sideA.setSub(triangle->m_vertices[1]->m_position, triangle->m_vertices[0]->m_position);
                sideB.setSub(triangle->m_vertices[2]->m_position, triangle->m_vertices[0]->m_position);
                normal.setCross(sideA, sideB);
                hkSimdFloat32 oldArea;
                oldArea = normal.length<3>();
                m_oldArea.add(oldArea);
            }
            hkVector4f oldPlane;
            m_mesh->setPlane(triangle, oldPlane, true);

            // Measure the proposed collapse without leaving the vertex moved.
            const hkVector4f oldPosition = edge.start()->m_position;
            edge.start()->m_position = m_position;
            sideA.setSub(triangle->m_vertices[1]->m_position, triangle->m_vertices[0]->m_position);
            sideB.setSub(triangle->m_vertices[2]->m_position, triangle->m_vertices[0]->m_position);
            normal.setCross(sideA, sideB);
            hkSimdFloat32 newArea;
            newArea = normal.length<3>();
            hkVector4f newPlane;
            m_mesh->setPlane(triangle, newPlane, true);
            edge.start()->m_position = oldPosition;

            if (newArea.isGreater(g_vectorfConstants_35_m128_f32_0))
            {
                m_minNormalDot.setMin(m_minNormalDot, oldPlane.dot<3>(newPlane));
                m_newArea.add(newArea);
            }
            return true;
        }

        hkgpMesh* m_mesh;
        hkVector4f m_position;
        hkSimdFloat32 m_minNormalDot;
        hkSimdFloat32 m_oldArea;
        hkSimdFloat32 m_newArea;
    };
};

// src: shared symbol map 0x141957d00
template <class Derived, class Vertex, class Triangle, class VertexHandle>
template <class Operation>
bool hkgpTopology::Edge<Derived, Vertex, Triangle, VertexHandle>::applyFan(Operation& operation) const
{
    const MeshEdge first(m_triangle, m_index);
    MeshEdge edge = first;
    do
    {
        if (!operation(edge))
            return false;
        edge = edge.nextAroundStart();
    } while (edge.isValid() && edge.key() != first.key());

    if (edge.isValid())
        return true;

    // At an open boundary, visit the rest of the fan in the other direction.
    for (edge = first.previousAroundStart(); edge.isValid(); edge = edge.previousAroundStart())
    {
        if (!operation(edge))
            return false;
    }
    return true;
}

template bool hkgpMeshBase::Edge::Base::applyFan<hkgpMesh::CollapseMetric>(hkgpMesh::CollapseMetric&) const;
}   // namespace ns_hkgpTopology_Edge_applyFan_hkgpMesh_CollapseMetric
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141958150
namespace ns_hkgpTopology_Edge_applyFan_hkgpMesh_FanEdgeCollector {
namespace hkgpTopology
{
    template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEXREF>
    struct Edge
    {
        TRIANGLE* m_triangle;
        int m_index;

        Edge() {}
        Edge(TRIANGLE* t, int i) : m_triangle(t), m_index(i) {}

        static int next(int i) { return (9 >> (i << 1)) & 3; }
        static int prev(int i) { return (18 >> (i << 1)) & 3; }

        hkUlong uid() const { return (hkUlong)m_triangle + (hkUlong)(unsigned)m_index; }
        bool operator!=(const Edge& o) const { return uid() != o.uid(); }
        bool isValid() const { return m_triangle != 0; }

        EDGE link() const
        {
            EDGE e;
            const hkUlong l = m_triangle->m_links[m_index];
            e.m_index = (int)(l & 3);
            e.m_triangle = (TRIANGLE*)(l & ~(hkUlong)3);
            return e;
        }
        EDGE next() const { return EDGE(m_triangle, next(m_index)); }
        EDGE prev() const { return EDGE(m_triangle, prev(m_index)); }
        EDGE turnCw() const { EDGE l = link(); l.m_index = next(l.m_index); return l; }
        EDGE turnCcw() const { return prev().link(); }

        template <typename FNC>
        bool applyFan(FNC& fnc) const;
    };
}

namespace hkgpMeshBase
{
    struct Vertex;
    struct Triangle;
    struct Edge : public hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>
    {
        Edge() {}
        Edge(Triangle* t, int i) : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>(t, i) {}
    };
    struct Triangle
    {
        void* pUnknown00;
        void* pUnknown08;
        void* pUnknown10;
        void* pUnknown18;
        void* pUnknown20;
        hkUlong m_links[3];
    };
}

namespace hkgpMesh
{
    struct FanEdgeCollector
    {
        hkInplaceArray<hkgpMeshBase::Edge, 16, hkContainerHeapAllocator> m_edges;
        void operator()(const hkgpMeshBase::Edge& e) { m_edges.pushBack(e); }
    };
}

// src: PC_PDB_2019 0x141958150
template <>
template <>
bool hkgpTopology::Edge<hkgpMeshBase::Edge, hkgpMeshBase::Vertex, hkgpMeshBase::Triangle, hkgpMeshBase::Vertex*>::applyFan<hkgpMesh::FanEdgeCollector>(hkgpMesh::FanEdgeCollector& fnc) const
{
    const hkgpMeshBase::Edge base(m_triangle, m_index);
    hkgpMeshBase::Edge curr = base;
    do
    {
        fnc(curr);
        curr = curr.turnCcw();
        if (!curr.isValid())
        {
            for (curr = base.turnCw(); curr.isValid(); curr = curr.turnCw())
            {
                fnc(curr);
            }
            return true;
        }
    } while (curr != base);
    return true;
}
}   // namespace ns_hkgpTopology_Edge_applyFan_hkgpMesh_FanEdgeCollector

// @f4 0x141958390
namespace ns_hkcdTreeQueries_binary_hkgpMesh {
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
void __fastcall hkcdTreeQueries_binary_hkgpMesh(bool flag, void* treeA, void* treeB, void* stack, void* cb, void* a5, void* a6);
}

struct Elem {
    uint8_t raw[16];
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

// Allocates a LIFO-backed traversal stack and invokes the binary dynamic tree query helper.
// src: PC_PDB_2019 0x141958390
void hkcdDynamicTree_binary(bool flag, void* treeA, void* treeB, void* cb, void* a5, void* a6) {
    hkLocalArray stack(0x40);
    hkcdTreeQueries_binary_hkgpMesh(flag, treeA, treeB, &stack, cb, a5, a6);
}
}   // namespace ns_hkcdTreeQueries_binary_hkgpMesh

// @f4 0x14195f7d0
namespace ns_hkcdTreeQueriesStacks_Dynamic_ctor_hkgpMesh {
// hkcdTreeQueriesStacks::Dynamic<64, SlotPair<...> >::Dynamic(int), 133 bytes.
// src: PDB 1.10.155

extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter's thread-local slot

// A query slot: the pair of tree pointers the stack hands out (16 bytes).
struct hkcdTreeQueriesSlotPair
{
    void* m_treeA;
    void* m_treeB;
};

// The dynamic stack object: an hkArray-shaped header, the current slot and the slot count.
struct hkcdTreeQueriesDynamicStack
{
    hkcdTreeQueriesSlotPair* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkcdTreeQueriesSlotPair* m_cur;
    int m_capacity;
};

void* hkcdTreeQueriesStacks_Dynamic_ctor_hkgpMesh(hkcdTreeQueriesDynamicStack* self, int numSlots)
{
    int capacity = numSlots > 64 ? numSlots : 64;

    hkcdTreeQueriesSlotPair* slots = 0;
    self->m_data = slots;
    self->m_size = 0;
    self->m_capacityAndFlags = hkArrayBase<hkcdTreeQueriesSlotPair>::DONT_DEALLOCATE_FLAG;
    self->m_capacity = capacity;

    if (capacity != 0)
    {
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int numBytes = (capacity * static_cast<int>(sizeof(hkcdTreeQueriesSlotPair)) + 127) & ~127;
        slots = static_cast<hkcdTreeQueriesSlotPair*>(router->stack().fastBlockAlloc(numBytes));
    }

    self->m_data = slots;
    self->m_cur = slots;
    self->m_capacityAndFlags = capacity | hkArrayBase<hkcdTreeQueriesSlotPair>::DONT_DEALLOCATE_FLAG;
    return self;
}
}   // namespace ns_hkcdTreeQueriesStacks_Dynamic_ctor_hkgpMesh

// @f4 0x141963200
namespace ns_hkgpMesh_FanEdgeCollector_operator_call {
extern unsigned char hkContainerHeapAllocator_s_alloc[];

struct hkContainerHeapAllocator;

namespace hkgpMeshBase
{
    struct Edge
    {
        uint64_t unk00;
        uint64_t unk08;
    };
}

template <class T, class Allocator>
class hkInplaceArray
{
public:
    void pushBack(const T& e);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkContainerHeapAllocator& alloc, void* array, int elementSize);

namespace hkgpMesh
{
    struct FanEdgeCollector
    {
        hkInplaceArray<hkgpMeshBase::Edge, hkContainerHeapAllocator> m_edges;

        bool operator()(const hkgpMeshBase::Edge& e);
    };
}

// src: PC_PDB_2019 0x141963200
bool hkgpMesh::FanEdgeCollector::operator()(const hkgpMeshBase::Edge& e)
{
    if (m_edges.m_size == (m_edges.m_capacityAndFlags & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(*(hkContainerHeapAllocator*)hkContainerHeapAllocator_s_alloc, &m_edges, sizeof(hkgpMeshBase::Edge));
    }

    hkgpMeshBase::Edge* slot = m_edges.m_data + m_edges.m_size;
    if (slot != 0)
    {
        *slot = e;
    }
    ++m_edges.m_size;
    return true;
}
}   // namespace ns_hkgpMesh_FanEdgeCollector_operator_call

// @f4 0x141963260
namespace ns_hkgpMesh_SortByArea_operator_call {
// hkgpMesh::SortByArea::operator() (0x141963260); minimal class copy, only the members used (PDB layouts: Triangle vertex ptrs at 0x10, Vertex position at 0x20)

struct hkgpMeshBase
{
    struct Vertex
    {
        char m_head[0x20];
        hkVector4f m_position;
        char m_tail[0x40];
    };
    struct Triangle
    {
        Triangle* m_next;
        Triangle* m_prev;
        Vertex* m_vertices[3];
        char m_rest[0x50];
    };
};

class hkgpMesh
{
public:
    struct SortByArea
    {
        bool operator()(const hkgpMeshBase::Triangle* a, const hkgpMeshBase::Triangle* b) const;
    };
};

static __forceinline hkSimdFloat32 area(const hkgpMeshBase::Triangle* t)
{
    hkVector4f e0, e1, c;
    e0.setSub(t->m_vertices[1]->m_position, t->m_vertices[0]->m_position);
    e1.setSub(t->m_vertices[2]->m_position, t->m_vertices[0]->m_position);
    c.setCross(e0, e1);
    return c.length<3>();
}

bool hkgpMesh::SortByArea::operator()(const hkgpMeshBase::Triangle* a, const hkgpMeshBase::Triangle* b) const
{
    hkSimdFloat32 ab, aa;
    ab = area(b);
    aa = area(a);
    return aa.isGreater(ab);
}
}   // namespace ns_hkgpMesh_SortByArea_operator_call

// @f4 0x141963390
namespace ns_hkgpJobQueue_Box_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkgpJobQueue_IJob_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target(void* self, uint32_t flags) {
    hkgpJobQueue_IJob_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x48);
    }
    return self;
}
}   // namespace ns_hkgpJobQueue_Box_scalar_deleting_dtor

// @f4 0x1419633e0
namespace ns_hkgpTriangulatorBase_DefaultEdgeData_scalar_deleting_dtor {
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
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(8)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x20);
    }
    return self;
}
}   // namespace ns_hkgpTriangulatorBase_DefaultEdgeData_scalar_deleting_dtor

// @f4 0x141963460
namespace ns_hkGeometryProcessing_HashTable_scalar_deleting_dtor {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t auiTlsIndex);

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* BlockAlloc(int32_t aiNumBytes);
    virtual void BlockFree(void* apPtr, int32_t aiNumBytes);
    virtual void* BufAlloc(int32_t& ariReqNumBytesInOut);
    virtual void BufFree(void* apPtr, int32_t aiNumBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& GetHeapAllocator() {
    return hkContainerHeapAllocator_s_alloc;
}

struct hkMemoryRouter {
    uint8_t ucPad00[0x58];
    hkMemoryAllocator* pHeap;
};

struct EdgeDataBox {
    uint8_t ucData[0x20];
};

struct InnerBucketArray {
    EdgeDataBox* pData;
    int32_t iSize;
    uint32_t uiCapacityAndFlags;

    void ClearAndDeallocate() {
        iSize = 0;
        if ((uiCapacityAndFlags & 0x80000000u) == 0) {
            GetHeapAllocator().BufFree(pData, static_cast<int32_t>((uiCapacityAndFlags & 0x3fffffffu) * sizeof(EdgeDataBox)));
        }
        pData = 0;
        uiCapacityAndFlags = 0x80000000u;
    }
};

template <class T>
inline void DestructArray(T* apData, int32_t aiCount) {
    for (int32_t i = aiCount - 1; i >= 0; --i) {
        apData[i].ClearAndDeallocate();
    }
}

struct HashTableBuckets {
    InnerBucketArray* pData;
    int32_t iSize;
    uint32_t uiCapacityAndFlags;
    uint64_t uiPad10;

    void* hkGeometryProcessing_HashTable_scalar_deleting_dtor(uint32_t auiFlags);
};

void* HashTableBuckets::hkGeometryProcessing_HashTable_scalar_deleting_dtor(uint32_t auiFlags) {
    InnerBucketArray* pBuckets = pData;
    for (int32_t i = iSize - 1; i >= 0; --i) {
        pBuckets[i].ClearAndDeallocate();
    }
    iSize = 0;
    if ((uiCapacityAndFlags & 0x80000000u) == 0) {
        GetHeapAllocator().BufFree(pData, static_cast<int32_t>((uiCapacityAndFlags & 0x3fffffffu) * sizeof(InnerBucketArray)));
    }
    pData = 0;
    uiCapacityAndFlags = 0x80000000u;
    if (auiFlags & 1) {
        hkMemoryRouter* pRouter = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        pRouter->pHeap->BlockFree(this, sizeof(HashTableBuckets));
    }
    return this;
}
}   // namespace ns_hkGeometryProcessing_HashTable_scalar_deleting_dtor

// @f4 0x141963560
namespace ns_hkcdDynamicTree_Tree_scalar_deleting_dtor_hkgpMesh {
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
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(64)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x28);
    }
    return self;
}
}   // namespace ns_hkcdDynamicTree_Tree_scalar_deleting_dtor_hkgpMesh

// @f4 0x1419635e0
namespace ns_hkArray_hkgpMeshBase_Edge_hkContainerHeapAllocator_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
    virtual void* bufAlloc(int& reqNumBytesInOut) = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct hkContainerHeapAllocatorImpl : hkMemoryAllocator {
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkMemoryRouter {
    uint8_t pad00[0x58];
    hkMemoryAllocator* m_heap;
};

extern hkContainerHeapAllocatorImpl hkContainerHeapAllocator_s_alloc;
extern unsigned long hkMemoryRouter_s_memoryRouter;

struct hkContainerHeapAllocator {
    hkMemoryAllocator& get(const void*) {
        return hkContainerHeapAllocator_s_alloc;
    }
};

struct hkgpMeshBase {
    struct Edge {
        uint8_t data[0x10];
    };
};

template <class T>
class hkArrayBase {
public:
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T> {};

// src: PC_PDB_2019 0x1419635e0
void* hkArray_hkgpMeshBase_Edge_hkContainerHeapAllocator_scalar_deleting_dtor(hkArray<hkgpMeshBase::Edge, hkContainerHeapAllocator>* self, unsigned int flags) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000) == 0) {
        hkContainerHeapAllocator alloc;
        alloc.get(self).bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(hkgpMeshBase::Edge)));
    }
    self->m_data = 0;
    self->m_capacityAndFlags = static_cast<int32_t>(0x80000000);
    if (flags & 1) {
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->m_heap->blockFree(self, static_cast<int>(sizeof(*self)));
    }
    return self;
}
}   // namespace ns_hkArray_hkgpMeshBase_Edge_hkContainerHeapAllocator_scalar_deleting_dtor

// @f4 0x141963660
namespace ns_hkArray_scalar_deleting_dtor_hkgpMesh {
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
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(32)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x10);
    }
    return self;
}
}   // namespace ns_hkArray_scalar_deleting_dtor_hkgpMesh

// @f4 0x1419636e0
namespace ns_hkArray_scalar_deleting_dtor_hkgpMesh_2 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter::s_memoryRouter (TLS index)

class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void*, int) throw();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hkMemoryRouterAllocator
{
public:
    virtual ~hkMemoryRouterAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);     // 0x10
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryRouterAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryRouterAllocator* m_heap;          // 0x58
};

namespace hkgpMesh {
struct SingleEdge
{
    char data[40];
};
}

template <class T, class Allocator>
class hkArray
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    ~hkArray() throw()
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
            allocator.Free(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    void operator delete(void* p, size_t) throw()
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 16);
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator {};

typedef hkArray<hkgpMesh::SingleEdge, hkContainerHeapAllocator> EdgeArray;

// src: PC_PDB_2019 0x1419636e0
void* hkArray_scalar_deleting_dtor_hkgpMesh(EdgeArray* self, unsigned int flags) throw()
{
    self->~EdgeArray();
    if (flags & 1)
        EdgeArray::operator delete(self, sizeof(*self));
    return self;
}
}   // namespace ns_hkArray_scalar_deleting_dtor_hkgpMesh_2

// @f4 0x141963760
namespace ns_hkArray_scalar_deleting_dtor_hkgpMesh_3 {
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
}   // namespace ns_hkArray_scalar_deleting_dtor_hkgpMesh_3

// @f4 0x1419637e0
namespace ns_hkPointerMap_scalar_deleting_dtor_hkgpMesh {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hkContainerHeapAllocator_s_alloc[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkMapBase_dtor_hkMap(uint64_t);
extern void hkMapBase_clearAndDeallocate_hkMap(uint64_t, uint64_t);

int64_t hkPointerMap_scalar_deleting_dtor_hkgpMesh(int64_t argument1,uint32_t argument2)
{
  int64_t value1;

  hkMapBase_clearAndDeallocate_hkMap((uint64_t)(argument1), (uint64_t)(hkContainerHeapAllocator_s_alloc));
  hkMapBase_dtor_hkMap((uint64_t)(argument1));
  if (((argument2 & 1) != 0) && (argument1 != 0)) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x10));
  }
  return argument1;
}
}   // namespace ns_hkPointerMap_scalar_deleting_dtor_hkgpMesh

// @f4 0x141963840
namespace ns_hkgpAbstractMesh_scalar_deleting_dtor_hkgpMesh {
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
extern unsigned char hkgpAbstractMesh_vftable_4[];
void hkGeometryProcessing_PoolAllocator_dtor_hkgpMesh_2(void*);
void hkGeometryProcessing_PoolAllocator_dtor_hkgpMesh_4(void*);
void hkgpAbstractMeshDefinitions_List_reset_hkgpMesh(void*, int);
void hkgpAbstractMeshDefinitions_List_reset_hkgpMesh_3(void*);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

void* hkgpAbstractMesh_scalar_deleting_dtor_hkgpMesh(Object* apArg1, int apArg2)
{
    apArg1->m0 = hkgpAbstractMesh_vftable_4;
    hkgpAbstractMeshDefinitions_List_reset_hkgpMesh(&apArg1->m28, apArg2);
    hkGeometryProcessing_PoolAllocator_dtor_hkgpMesh_2(&apArg1->m28);
    hkgpAbstractMeshDefinitions_List_reset_hkgpMesh_3(&apArg1->m10);
    hkGeometryProcessing_PoolAllocator_dtor_hkgpMesh_4(&apArg1->m10);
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
}   // namespace ns_hkgpAbstractMesh_scalar_deleting_dtor_hkgpMesh

// @f4 0x141963980
namespace ns_hkgpTriangulatorType_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x2];
    unsigned short ma; // +0xa
    uint8_t padc[0x4];
    void* m10; // +0x10
    uint8_t pad18[0x8];
    unsigned char m20; // +0x20
    uint8_t pad21[0x17];
    unsigned char m38; // +0x38
    uint8_t pad39[0x17];
    void* m50; // +0x50
    int m58; // +0x58
    int m5c; // +0x5c
    uint8_t pad60[0x400];
    unsigned char m460; // +0x460
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*, int);
};

struct Object3
{
    uint8_t pad0[0x58];
    Object4* m58; // +0x58
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2(Object*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkBaseObject_vftable[];
extern unsigned char hkgpAbstractMesh_vftable_4[];
extern unsigned char hkgpTriangulatorType_vftable[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void* hkGeometryProcessing_PoolAllocator_dtor_hkgpMesh_2(void*);
void* hkGeometryProcessing_PoolAllocator_dtor_hkgpMesh_4(void*);
void* hkgpTriangulatorBase_SparseEdgeDataPolicy_dtor(void*);
void* hkgpAbstractMeshDefinitions_List_reset_hkgpMesh(void*);
void* hkgpAbstractMeshDefinitions_List_reset_hkgpMesh_3(void*);
void* hkgpTriangulatorType_reset(Object*, unsigned char);
extern "C" __declspec(dllimport) Object3* __stdcall TlsGetValue(int);

Object* hkgpTriangulatorType_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = hkgpTriangulatorType_vftable;
    hkgpTriangulatorType_reset(apArg1, 1);
    hkgpTriangulatorBase_SparseEdgeDataPolicy_dtor(&apArg1->m460);
    int value3 = apArg1->m5c;
    apArg1->m58 = 0;
    if (value3 >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m50, (value3 & 0x3fffffff) * 0x10);
    }
    apArg1->m50 = 0;
    apArg1->m5c = 0x80000000;
    (&apArg1->m10)[0] = hkgpAbstractMesh_vftable_4;
    hkgpAbstractMeshDefinitions_List_reset_hkgpMesh(&apArg1->m38);
    hkGeometryProcessing_PoolAllocator_dtor_hkgpMesh_2(&apArg1->m38);
    hkgpAbstractMeshDefinitions_List_reset_hkgpMesh_3(&apArg1->m20);
    hkGeometryProcessing_PoolAllocator_dtor_hkgpMesh_4(&apArg1->m20);
    apArg1->m10 = hkBaseObject_vftable;
    apArg1->m0 = hkBaseObject_vftable;
    int value12 = 0;
    if ((apArg2 & 1) != 0)
    {
        int value9 = 0xd00;
        if (apArg1->ma != 0xffff)
        {
            value9 = apArg1->ma;
        }
        Object3* result8 = (Object3*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result8->m58->vf2(apArg1, value9);
        value12 = value9;
    }
    return apArg1;
}
}   // namespace ns_hkgpTriangulatorType_scalar_deleting_dtor

// @f4 0x141963a80
namespace ns_hkgpMeshInternals_ConcaveEdgeJob_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkgpMeshInternals_ConcaveEdgeJob_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target(void* self, uint32_t flags) {
    hkgpMeshInternals_ConcaveEdgeJob_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x28);
    }
    return self;
}
}   // namespace ns_hkgpMeshInternals_ConcaveEdgeJob_scalar_deleting_dtor

// @f4 0x141963ad0
namespace ns_hkgpMesh_ExternShape_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hkgpMesh_IConvexOverlap_IConvexShape_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hkgpMesh_ExternShape_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(hkgpMesh_IConvexOverlap_IConvexShape_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x18));
  }
  return argument1;
}
}   // namespace ns_hkgpMesh_ExternShape_scalar_deleting_dtor

// @f4 0x141963b10
namespace ns_hkgpMesh_IConvexOverlap_scalar_deleting_dtor {
void operator_delete_void(void *object);

extern void *hkgpMesh_IConvexOverlap_vftable;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *hkgpMesh_IConvexOverlap_scalar_deleting_dtor(UnkObject *object, unsigned char flags)
{
    object->vftable = &hkgpMesh_IConvexOverlap_vftable;
    if (flags & 1)
        operator_delete_void(object);
    return object;
}
}   // namespace ns_hkgpMesh_IConvexOverlap_scalar_deleting_dtor

// @f4 0x141963b40
namespace ns_IConvexOverlapImpl_scalar_deleting_dtor {
extern const void* const hkgpMesh_IConvexOverlap_vftable[];
void operator_delete_void(void* storage);

// src: RTTI IConvexOverlapImpl; REASONED destroys the object and conditionally releases its storage.
void* DeleteIConvexOverlapImpl(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkgpMesh_IConvexOverlap_vftable;
    if (flags & 1) {
        operator_delete_void(object);
    }
    return object;
}
}   // namespace ns_IConvexOverlapImpl_scalar_deleting_dtor

// @f4 0x141963b70
namespace ns_hkgpMesh_IConvexOverlap_IConvexShape_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkgpMesh_IConvexOverlap_IConvexShape_vftable[];
void operator_delete_void(Object*, unsigned char);

void* hkgpMesh_IConvexOverlap_IConvexShape_scalar_deleting_dtor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = hkgpMesh_IConvexOverlap_IConvexShape_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_void(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_hkgpMesh_IConvexOverlap_IConvexShape_scalar_deleting_dtor

// @f4 0x141963ba0
namespace ns_hkgpJobQueue_IJob_scalar_deleting_dtor {
void operator_delete_void(void*);
void hkgpJobQueue_IJob_dtor(void*, int);

void* hkgpJobQueue_IJob_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    hkgpJobQueue_IJob_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        operator_delete_void(apArg1);
    }
    return apArg1;
}
}   // namespace ns_hkgpJobQueue_IJob_scalar_deleting_dtor

// @f4 0x141963bd0
namespace ns_hkgpMeshInternals_Ring_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok memory allocator interface.  src: Havok SDK (vtable order)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern unsigned long hkMemoryRouter_s_memoryRouter;  // hkMemoryRouter TLS slot

// src: Havok SDK
class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char               pad00[0x58];
    hkMemoryAllocator* m_heap;  // 58
};

// hkContainerHeapAllocator::s_alloc
class hkContainerHeapAllocatorImpl : public hkMemoryAllocator
{
public:
    virtual ~hkContainerHeapAllocatorImpl();
};
extern hkContainerHeapAllocatorImpl hkContainerHeapAllocator_s_alloc;

// src: Havok SDK
struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// The 64-byte element of this array.
struct hkArrayElement
{
    float m_values[16];
};

// src: Havok SDK (hkArray layout and flags)
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray()
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;              // 00
    int m_size;              // 08
    int m_capacityAndFlags;  // 0C
};

// src: compiler-generated scalar deleting destructor of hkArray<hkArrayElement>
void* ScalarDeletingDestructor(hkArray<hkArrayElement>* array, unsigned int flags)
{
    array->~hkArray();
    if (flags & 1)
        hkMemoryRouter::getInstance().heap().blockFree(array, sizeof(*array));
    return array;
}
}   // namespace ns_hkgpMeshInternals_Ring_scalar_deleting_dtor

// @f4 0x141963c50
namespace ns_IConvexOverlapImpl_ShapeInterface_scalar_deleting_dtor {
extern const void* const hkcdGskBase_ShapeInterface_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI IConvexOverlapImplShapeInterface; REASONED destroys the object and conditionally releases its storage.
void* DeleteIConvexOverlapImplShapeInterface(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkcdGskBase_ShapeInterface_vftable;
    if (flags & 1) {
        const uint32_t size = 8;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_IConvexOverlapImpl_ShapeInterface_scalar_deleting_dtor

// @f4 0x141963c90
namespace ns_hkgpMesh_TriangleShape_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hkgpMesh_IConvexOverlap_IConvexShape_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hkgpMesh_TriangleShape_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(hkgpMesh_IConvexOverlap_IConvexShape_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x10));
  }
  return argument1;
}
}   // namespace ns_hkgpMesh_TriangleShape_scalar_deleting_dtor

// @f4 0x141963cd0
namespace ns_hkgpMesh_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkgpMesh_dtor(void* self);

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
    hkgpMesh_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x98 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkgpMesh_scalar_deleting_dtor

// @f4 0x141963d30
namespace ns_hkgpTriangulatorBase_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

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
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkgpTriangulatorBase_scalar_deleting_dtor

// @f4 0x141963dc0
namespace ns_hkArrayBase_hkArray_hkgpMeshBase_Edge_hkContainerHeapAllocator_append {
// src: Havok (hkArrayBase<T>::_append(alloc, a, numElems) for a 8-byte element): reserves room (max(new size, twice
// the capacity) through hkArrayUtil::_reserve) when needed, copies the elements to the end and grows the size.

class hkMemoryAllocator;

// src: Havok (hkResult)
class hkResult
{
public:
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;
};

struct Element
{
    char data[0x8];
};

// src: Havok (hkArrayUtil::_reserve)
hkResult hkArrayUtil_reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

// src: Havok (hkArrayUtil::copy)
template <class T>
inline void Copy(T* dst, const T* src, int n)
{
    for (int i = 0; i < n; ++i)
        dst[i] = src[i];
}

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase141963dc0
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        if (getCapacity() < n) {
            int capacity2 = 2 * getCapacity();
            int newCapacity = (n < capacity2) ? capacity2 : n;
            hkArrayUtil_reserve(alloc, this, newCapacity, sizeof(T));
        }
    }
    void _append(hkMemoryAllocator& alloc, const T* a, int numElems);

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

template <class T>
void hkArrayBase141963dc0<T>::_append(hkMemoryAllocator& alloc, const T* a, int numElems)
{
    int newSize = m_size + numElems;
    if (newSize > getCapacity())
        _reserve(alloc, newSize);
    Copy(m_data + m_size, a, numElems);
    m_size = newSize;
}

template class hkArrayBase141963dc0<Element>;
}   // namespace ns_hkArrayBase_hkArray_hkgpMeshBase_Edge_hkContainerHeapAllocator_append

// @f4 0x141963e60
namespace ns_hkArrayBase_hkgpMeshBase_Edge_append {
class hkMemoryAllocator {
public:
    void* vftable;
};

namespace hkgpMeshBase {
struct Edge {
    void* m_triangle;
    uint64_t m_index;
};
}

extern "C" void hkArrayUtil_reserve(void* result, hkMemoryAllocator* alloc, void* array, int reqElem, int sizeElem);

template <typename T> class hkArrayBase;

template <> class hkArrayBase<hkgpMeshBase::Edge> {
public:
    hkgpMeshBase::Edge* m_data;
    int m_size;
    int m_capacityAndFlags;

    int getCapacity() const {
        return m_capacityAndFlags & 0x3fffffff;
    }

    void reserve(hkMemoryAllocator& alloc, int n) {
        const int capacity = getCapacity();
        if (capacity < n) {
            const int cap2 = 2 * capacity;
            const int newCapacity = (n < cap2) ? cap2 : n;
            int result;
            hkArrayUtil_reserve(&result, &alloc, this, newCapacity, sizeof(hkgpMeshBase::Edge));
        }
    }

    // Appends numtoinsert elements copied from a.
    void _append(hkMemoryAllocator& alloc, const hkgpMeshBase::Edge* a, int numtoinsert);
};

// src: PC_PDB_2019 0x141963e60
void hkArrayBase<hkgpMeshBase::Edge>::_append(hkMemoryAllocator& alloc, const hkgpMeshBase::Edge* a, int numtoinsert) {
    const int newsize = m_size + numtoinsert;
    if (newsize > getCapacity()) {
        reserve(alloc, newsize);
    }
    int64_t count = numtoinsert;
    hkgpMeshBase::Edge* const dest = m_data + m_size;
    if (numtoinsert > 0) {
        int64_t i = 0;
        do {
            if (dest + i) {
                dest[i] = a[i];
            }
            ++i;
            --count;
        } while (count != 0);
    }
    m_size = newsize;
}
}   // namespace ns_hkArrayBase_hkgpMeshBase_Edge_append

// @f4 0x141963f10
namespace ns_hkArrayBase_unsigned_int64_2_clearAndDeallocate {
struct Element { void* agent; void* collidable; };
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_unsigned_int64_2_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_unsigned_int64_2_clearAndDeallocate(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_unsigned_int64_2_clearAndDeallocate

// @f4 0x141963f70
namespace ns_hkArrayBase_hkgpMeshInternals_ConcaveEdgeJob_clearAndDeallocate {
typedef void* Element;
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_hkgpMeshInternals_ConcaveEdgeJob_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_hkgpMeshInternals_ConcaveEdgeJob_clearAndDeallocate(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hkgpMeshInternals_ConcaveEdgeJob_clearAndDeallocate

// @f4 0x141963fd0
namespace ns_hkArrayBase_hkgpMeshBase_Triangle_clearAndDeallocate {
typedef void* Element;
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_hkgpMeshBase_Triangle_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_hkgpMeshBase_Triangle_clearAndDeallocate(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hkgpMeshBase_Triangle_clearAndDeallocate

// @f4 0x141968490
namespace ns_hkgpMesh_FanEdgeCollector_countPlanes {
struct Object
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
    uint32_t unk50;
    int32_t value54;
};

struct Element
{
    Object* object;
    uint64_t unk08;
};

struct Container
{
    Element* elements;
    int32_t count;
};

struct Context
{
    uint64_t unk00;
    int32_t result;
    int32_t unk0C;
};

extern uint8_t hkContainerHeapAllocator_s_alloc;

void hkMapBase_reserve_hkMap(Context* context, void* data, uint32_t capacity);
int hkMapBase_getWithDefault_u_int64_u_int64(Context* context, int64_t value, int flag);
void hkMapBase_insert_hkMemoryAllocator_u_int64_u_int64(Context* context, void* data, int64_t value, int flag);
void hkMapBase_clearAndDeallocate_hkMap(Context* context, void* data);
void hkMapBase_dtor_hkMap(Context* context);

int hkgpMesh_FanEdgeCollector_countPlanes(Container* container)
{
    Context context;
    context.unk0C = -1;
    context.unk00 = 0;
    context.result = 0;
    hkMapBase_reserve_hkMap(&context, &hkContainerHeapAllocator_s_alloc, 16);

    for (int i = 0; i < container->count; ++i)
    {
        if (hkMapBase_getWithDefault_u_int64_u_int64(&context, container->elements[i].object->value54, 0) == 0)
            hkMapBase_insert_hkMemoryAllocator_u_int64_u_int64(&context, &hkContainerHeapAllocator_s_alloc, container->elements[i].object->value54, 1);
    }

    int result = context.result;
    result &= ~(1u << 31);
    hkMapBase_clearAndDeallocate_hkMap(&context, &hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_hkMap(&context);
    return result;
}
}   // namespace ns_hkgpMesh_FanEdgeCollector_countPlanes

// @f4 0x141968770
namespace ns_hkgpMeshInternals_createRing {
class hkgpMeshBase
{
public:
    struct Vertex;
    struct Triangle;

    struct Edge
    {
        Triangle* m_triangle;
        int m_index;

        Edge() {}
        Edge(int index, Triangle* triangle) : m_triangle(triangle), m_index(index) {}

        bool hasLink() const;
        bool operator!=(const Edge& other) const { return key() != other.key(); }
        Vertex* start() const;
        Vertex* end() const;
        bool closesWith(const Edge& leading) const;

    private:
        hkUlong key() const { return reinterpret_cast<hkUlong>(m_triangle) + static_cast<hkUint32>(m_index); }
    };

    struct Triangle
    {
        char m_privateHeader[0x10];
        Vertex* m_vertices[3];
        hkUlong m_links[3];   // The low two bits hold the adjacent edge index.
    };
};

inline bool hkgpMeshBase::Edge::hasLink() const
{
    return (m_triangle->m_links[m_index] & ~hkUlong(3)) != 0;
}

inline hkgpMeshBase::Vertex* hkgpMeshBase::Edge::start() const
{
    return m_triangle->m_vertices[m_index];
}

inline hkgpMeshBase::Vertex* hkgpMeshBase::Edge::end() const
{
    // The two-bit fields of 9 encode the next edge: 1, 2, 0.
    return m_triangle->m_vertices[(hkLong(9) >> (2 * m_index)) & 3];
}

__forceinline bool hkgpMeshBase::Edge::closesWith(const Edge& leading) const
{
    const Triangle* triangle = m_triangle;
    if (!triangle) {
        return true;
    }
    const int trailingIndex = m_index;
    const int leadingIndex = leading.m_index;
    const Triangle* leadingTriangle = leading.m_triangle;
    return leadingTriangle->m_vertices[leadingIndex] == triangle->m_vertices[(hkLong(9) >> (2 * trailingIndex)) & 3] &&
           leadingTriangle->m_vertices[(hkLong(9) >> (2 * leadingIndex)) & 3] == triangle->m_vertices[trailingIndex];
}

class hkgpMeshInternals
{
public:
    struct Ring
    {
        __forceinline void* operator new(hk_size_t size)
        {
            return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(size));
        }
        __forceinline void operator delete(void* ring, hk_size_t size)
        {
            hkMemoryRouter::getInstance().heap().blockFree(ring, static_cast<int>(size));
        }
        __forceinline ~Ring() {}

        struct Element
        {
            hkgpMeshBase::Edge m_edge;
            char m_privateData[0x30];
        };

        hkArray<Element> m_edges;
    };

    static Ring* createRing(hkgpMeshBase::Edge edge);
};

// src: PC_PDB_2019 0x141968770
hkgpMeshInternals::Ring* hkgpMeshInternals::createRing(hkgpMeshBase::Edge edge)
{
    Ring* ring = 0;
    if (!edge.hasLink()) {
        const hkgpMeshBase::Edge first = edge;
        ring = new Ring;
        do {
            ring->m_edges.expandOne().m_edge = edge;
            const int index = edge.m_index;
            const int shift = index + index;
            hkgpMeshBase::Triangle* triangle = edge.m_triangle;
            if (triangle->m_vertices[(hkLong(9) >> static_cast<hkUint8>(shift)) & 3] == first.start()) {
                break;
            }
            edge = hkgpMeshBase::Edge((9 >> shift) & 3, triangle);
            while (edge.hasLink()) {
                hkUlong packed = edge.m_triangle->m_links[edge.m_index];
                int linkedIndex = static_cast<int>(packed);
                packed &= ~hkUlong(3);
                linkedIndex &= 3;
                hkgpMeshBase::Triangle* linkedTriangle = reinterpret_cast<hkgpMeshBase::Triangle*>(packed);
                edge = hkgpMeshBase::Edge((9 >> (linkedIndex + linkedIndex)) & 3, linkedTriangle);
            }
        } while (edge != first);

        if (ring->m_edges.getSize() > 0 && ring->m_edges[0].m_edge.start() != ring->m_edges.back().m_edge.end()) {
            ring->m_edges.clear();
        }
        if (ring->m_edges.getSize() < 3) {
            if (ring->m_edges.getSize() != 2 || !ring->m_edges[1].m_edge.closesWith(ring->m_edges[0].m_edge)) {
                ring->~Ring();
                Ring::operator delete(ring, sizeof(Ring));
                ring = 0;
            }
        }
    }
    return ring;
}
}   // namespace ns_hkgpMeshInternals_createRing

// @f4 0x141975270
namespace ns_hkGeometryProcessing_HashTable_remove_hkgpMesh {
// src: PC_PDB_2019 0x141975270
// Havok/Common/Internal/GeometryProcessing/Mesh/hkgpMesh.cpp

struct EdgeDataBox {
    void* m_vertices[2];
    unsigned long long m_hash;
    void* m_data;
    bool operator==(EdgeDataBox const& o) const {
        return m_vertices[0] == o.m_vertices[0] && m_vertices[1] == o.m_vertices[1];
    }
};

struct Table {
    hkArray< hkArray<EdgeDataBox, hkContainerHeapAllocator>, hkContainerHeapAllocator > m_buckets;
    int m_numItems;
};

void hkGeometryProcessing_HashTable_remove(Table* t, EdgeDataBox const& value) {
    unsigned long long hash = value.m_hash;
    --t->m_numItems;
    int idx = (unsigned int)hash % t->m_buckets.getSize();
    hkArray<EdgeDataBox, hkContainerHeapAllocator>& bucket = t->m_buckets[idx];
    if (bucket.indexOf(value) >= 0)
        bucket.removeAt(bucket.indexOf(value));
}
}   // namespace ns_hkGeometryProcessing_HashTable_remove_hkgpMesh

// @f4 0x1419755a0
namespace ns_hkArray_unsigned_int64_2_hkContainerHeapAllocator_reserve {
// The global allocator used by the array.  src: reasoned name
extern "C" char hkContainerHeapAllocator_s_alloc[];

// Resizes the array from the source array.  src: traced callee
extern "C" void hkArrayUtil_reserve(void* out, void* allocator, void* array,
                              int32_t count, int32_t elementSize);

// The source array: the capacity word with its high flag bits at 0x0c.
// src: reasoned name
struct CountArray {
    uint8_t pad00[0x0c];
    uint32_t capacity;  // 0x0c
};

// Grows the destination to the requested size, doubling the source capacity
// when that is larger.  src: reasoned name
void* hkArray_unsigned_int64_2_hkContainerHeapAllocator_reserve(CountArray* source, void* out, int32_t requested)
{
    int32_t capacity = (int32_t)(source->capacity & 0x3fffffff);
    if (capacity < requested) {
        int32_t doubled = capacity + capacity;
        if (requested < doubled)
            requested = doubled;

        hkArrayUtil_reserve(out, hkContainerHeapAllocator_s_alloc, source, requested, 0x10);
    } else {
        *(int32_t*)out = 0;
    }

    return out;
}
}   // namespace ns_hkArray_unsigned_int64_2_hkContainerHeapAllocator_reserve

// @f4 0x141975600
namespace ns_hkArray_reserve_hkgpMesh {
uint64_t hkArrayUtil_reserve(uint64_t, uint64_t, uint64_t, uint32_t, uint32_t);

extern unsigned char hkContainerHeapAllocator_s_alloc[];

uint64_t hkArray_reserve_hkgpMesh(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    if (!(static_cast<int32_t>((value1 & 0x3fffffff)) >= static_cast<int32_t>(static_cast<uint32_t>(arg3)))) {
        hkArrayUtil_reserve(arg2, reinterpret_cast<uintptr_t>(hkContainerHeapAllocator_s_alloc), arg1, (static_cast<int32_t>(static_cast<uint32_t>(arg3)) < static_cast<int32_t>(((value1 & 0x3fffffff) + (value1 & 0x3fffffff)))) ? ((value1 & 0x3fffffff) + (value1 & 0x3fffffff)) : static_cast<uint32_t>(arg3), 16);
        return arg2;
    }
    *reinterpret_cast<uint32_t*>(arg2) = 0;
    return arg2;
}
}   // namespace ns_hkArray_reserve_hkgpMesh

// @f4 0x141975660
namespace ns_hkArray_hkgpMeshBase_Edge_hkContainerHeapAllocator_reserve {
// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator;

// Success or failure.  src: modding community (Buffout 4 PDB)
enum hkResultEnum {
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

// src: modding community (Buffout 4 PDB)
struct hkResult {
    hkResult(hkResultEnum value) : m_enum(value) {}

    hkResultEnum m_enum;
};

// Havok's untyped array growth.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // hkArrayUtil::_reserve  // src: modding community (Buffout 4 PDB)
    static hkResult hkArrayUtil_reserve(hkMemoryAllocator& allocator, void* array, int requestedCapacity, int elementSize);
    // hkArrayUtil::_reserveMore  // src: modding community (Buffout 4 PDB)
    static void hkArrayUtil_reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

// class key unknown (no RTTI)
class hkgpMeshBase {
public:
    // class key unknown (no RTTI)
    struct Edge {
        uint8_t data[0x10];  // src: reasoned (the size the code uses)
    };
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    hkResult _reserve(hkMemoryAllocator& allocator, int n);
    T& _expandOne(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator Havok containers use)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
    hkResult reserveExactly(int n);
    void setSize(int n);
};

// Grows the block to room for at least n items (doubling).  src: modding community (Buffout 4 PDB)
template <>
hkResult hkArray<hkgpMeshBase::Edge, hkContainerHeapAllocator>::reserve(int n)
{
    int capacity = getCapacity();
    if (capacity < n) {
        int doubled = capacity * 2;
        int newCapacity = n < doubled ? doubled : n;
        return hkArrayUtil::hkArrayUtil_reserve(hkContainerHeapAllocator::get(), this, newCapacity, sizeof(hkgpMeshBase::Edge));
    }
    return HK_SUCCESS;
}
}   // namespace ns_hkArray_hkgpMeshBase_Edge_hkContainerHeapAllocator_reserve

// @f4 0x1419756d0
namespace ns_hkArray_hkgpMeshBase_Triangle_hkContainerHeapAllocator_reserveExactly {
uint64_t hkArrayUtil_reserve(uint64_t, uint64_t, uint64_t, uint32_t, uint32_t);

extern unsigned char hkContainerHeapAllocator_s_alloc[];

uint64_t hkArray_hkgpMeshBase_Triangle_hkContainerHeapAllocator_reserveExactly(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    if (!(static_cast<int32_t>((value1 & 0x3fffffff)) >= static_cast<int32_t>(static_cast<uint32_t>(arg3)))) {
        hkArrayUtil_reserve(arg2, reinterpret_cast<uintptr_t>(hkContainerHeapAllocator_s_alloc), arg1, static_cast<uint32_t>(arg3), 8);
        return arg2;
    }
    *reinterpret_cast<uint32_t*>(arg2) = 0;
    return arg2;
}
}   // namespace ns_hkArray_hkgpMeshBase_Triangle_hkContainerHeapAllocator_reserveExactly

// @f4 0x141975720
namespace ns_hkgpAbstractMeshDefinitions_List_reset_hkgpMesh {
struct MeshPool
{
    char m_items[0xc08];
    MeshPool* m_links[2];
};

struct MeshAllocatorVtable
{
    void* m_unused0;
    void* m_unused1;
    void (*m_blockFree)(void* allocator, void* block, unsigned int size);
};

struct AllocatorObject
{
    MeshAllocatorVtable* m_vtable;
};

extern AllocatorObject hkContainerHeapAllocator_s_alloc;

struct MeshList
{
    MeshPool* m_firstPool;
    void* m_used;
    unsigned int m_numUsed;

    void hkgpAbstractMeshDefinitions_List_reset_hkgpMesh();  // hkgpAbstractMeshDefinitions::List<...>::reset()  // src: PDB 1.10.155
};

void MeshList::hkgpAbstractMeshDefinitions_List_reset_hkgpMesh()
{
    if (m_firstPool)
    {
        while (m_firstPool)
        {
            MeshPool* pool = m_firstPool;
            MeshPool* previous = pool->m_links[0];
            MeshPool* next = pool->m_links[1];
            if (previous != nullptr)
                previous->m_links[1] = next;
            else
                m_firstPool = next;
            if (pool->m_links[1] != nullptr)
                pool->m_links[1]->m_links[0] = pool->m_links[0];
            hkContainerHeapAllocator_s_alloc.m_vtable->m_blockFree(&hkContainerHeapAllocator_s_alloc, pool, 0xc20);
        }
    }
    m_used = nullptr;
    m_numUsed = 0;
}
}   // namespace ns_hkgpAbstractMeshDefinitions_List_reset_hkgpMesh

// @f4 0x1419757b0
namespace ns_hkgpAbstractMeshDefinitions_List_reset_hkgpMesh_2 {
struct Node {
    char pad[0x1008];
    Node* prev;           // 0x1008
    Node* next;           // 0x1010
};

struct Allocator {
    virtual void d0();
    virtual void d1();
    virtual void Free(void* block, size_t size);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

struct List {
    Node* head;           // 0x00
    void* tail;                     // 0x08
    uint32_t count;                 // 0x10

    void hkgpAbstractMeshDefinitions_List_reset_hkgpMesh_2();
};

void List::hkgpAbstractMeshDefinitions_List_reset_hkgpMesh_2()
{
    while (head) {
        Node* node = head;
        if (node->prev)
            node->prev->next = node->next;
        else
            head = node->next;
        if (node->next)
            node->next->prev = node->prev;
        Allocator& allocator = hkContainerHeapAllocator_s_alloc;
        allocator.Free(node, 0x1020);
    }
    tail = 0;
    count = 0;
}
}   // namespace ns_hkgpAbstractMeshDefinitions_List_reset_hkgpMesh_2

// @f4 0x141975840
namespace ns_hkgpAbstractMeshDefinitions_List_reset_hkgpMesh_3 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int32_t size);
    virtual void blockFree(void* block, int32_t size);
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

__forceinline hkMemoryAllocator* GetAllocator() {
    return reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
}

struct PoolBlock {
    uint8_t unk00[0x608];
    PoolBlock* prev;
    PoolBlock* next;
    uint8_t unk618[8];
};

struct BlockPool {
    void hkgpAbstractMeshDefinitions_List_reset_hkgpMesh_3();

    PoolBlock* head;
    uint64_t used;
    uint32_t count;
};

// Unlinks and frees every block.
void BlockPool::hkgpAbstractMeshDefinitions_List_reset_hkgpMesh_3() {
    while (head) {
        PoolBlock* block = head;
        if (block->prev) {
            block->prev->next = block->next;
        } else {
            head = block->next;
        }
        if (block->next) {
            block->next->prev = block->prev;
        }
        GetAllocator()->blockFree(block, sizeof(PoolBlock));
    }
    used = 0;
    count = 0;
}
}   // namespace ns_hkgpAbstractMeshDefinitions_List_reset_hkgpMesh_3

// @f4 0x1419758d0
namespace ns_hkgpAbstractMeshDefinitions_List_reset_hkgpMesh_4 {
// hkGeometryProcessing::PoolAllocator<T,N,A>::Pool: a 0xe20-byte chunk whose
// link pair sits at the tail of the chunk (previous, next). // src: PDB 1.10.155
struct MeshPool
{
    char m_items[0xe08];
    MeshPool* m_links[2];
};

struct MeshAllocatorVtable
{
    void* m_unused0;
    void* m_unused1;
    void (*m_blockFree)(void* allocator, void* block, unsigned int size);
};

struct AllocatorObject
{
    MeshAllocatorVtable* m_vtable;
};

extern AllocatorObject hkContainerHeapAllocator_s_alloc; // hkContainerHeapAllocator::s_alloc // src: PDB 1.10.155

// hkgpAbstractMeshDefinitions::List<...>: allocator state, current item and
// count of items in use. // src: PDB 1.10.155
struct MeshList
{
    MeshPool* m_firstPool;
    void* m_used;
    unsigned int m_numUsed;

    void hkgpAbstractMeshDefinitions_List_reset_hkgpMesh_4();  // hkgpAbstractMeshDefinitions::List<...>::reset()  // src: PDB 1.10.155
};

void MeshList::hkgpAbstractMeshDefinitions_List_reset_hkgpMesh_4()
{
    if (m_firstPool)
    {
        while (m_firstPool)
        {
            MeshPool* pool = m_firstPool;
            MeshPool* previous = pool->m_links[0];
            MeshPool* next = pool->m_links[1];
            if (previous != nullptr)
                previous->m_links[1] = next;
            else
                m_firstPool = next;
            if (pool->m_links[1] != nullptr)
                pool->m_links[1]->m_links[0] = pool->m_links[0];
            hkContainerHeapAllocator_s_alloc.m_vtable->m_blockFree(&hkContainerHeapAllocator_s_alloc, pool, 0xe20);
        }
    }
    m_used = nullptr;
    m_numUsed = 0;
}
}   // namespace ns_hkgpAbstractMeshDefinitions_List_reset_hkgpMesh_4

// @f4 0x141975a10
namespace ns_hkgpAbstractMesh_reset_hkgpMesh {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x17];
    unsigned char m28; // +0x28
};

void hkgpAbstractMeshDefinitions_List_reset_hkgpMesh(void*);
void hkgpAbstractMeshDefinitions_List_reset_hkgpMesh_3(void*);

void hkgpAbstractMesh_reset_hkgpMesh(Object* apArg1)
{
    hkgpAbstractMeshDefinitions_List_reset_hkgpMesh_3(&apArg1->m10);
    hkgpAbstractMeshDefinitions_List_reset_hkgpMesh(&apArg1->m28);
}
}   // namespace ns_hkgpAbstractMesh_reset_hkgpMesh

// @f4 0x141975a30
namespace ns_hkgpAbstractMesh_reset_hkgpMesh_2 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x17];
    unsigned char m28; // +0x28
};

void hkgpAbstractMeshDefinitions_List_reset_hkgpMesh_2(void*);
void hkgpAbstractMeshDefinitions_List_reset_hkgpMesh_4(void*);

void hkgpAbstractMesh_reset_hkgpMesh_2(Object* apArg1)
{
    hkgpAbstractMeshDefinitions_List_reset_hkgpMesh_4(&apArg1->m10);
    hkgpAbstractMeshDefinitions_List_reset_hkgpMesh_2(&apArg1->m28);
}
}   // namespace ns_hkgpAbstractMesh_reset_hkgpMesh_2

// @f4 0x141975e40
namespace ns_hkgpJobQueue_Box_hkgpMeshInternals_ConcaveEdgeJob_Handle_run {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
};

void hkgpMeshInternals_ConcaveEdgeJob_run(void*);

void hkgpJobQueue_Box_hkgpMeshInternals_ConcaveEdgeJob_Handle_run(Object* apArg1)
{
    hkgpMeshInternals_ConcaveEdgeJob_run(apArg1->m40);
}
}   // namespace ns_hkgpJobQueue_Box_hkgpMeshInternals_ConcaveEdgeJob_Handle_run

// @f4 0x141976720
namespace ns_hkGeometryProcessing_HashTable_setBucketsCount_hkgpMesh_2 {
struct Elem40 {
    char pad[40];
};

struct BucketTable {
    hkArray<hkArray<Elem40>> m_buckets;
    int m_count;

    void hkGeometryProcessing_HashTable_setBucketsCount_hkgpMesh(int numBuckets);
};

void BucketTable::hkGeometryProcessing_HashTable_setBucketsCount_hkgpMesh(int numBuckets) {
    m_buckets.clear();
    m_count = 0;
    m_buckets.setSize(numBuckets);
    for (int i = 0; i < numBuckets; ++i) {
        m_buckets[i].clear();
    }
}
}   // namespace ns_hkGeometryProcessing_HashTable_setBucketsCount_hkgpMesh_2

// @f4 0x1419768b0
namespace ns_hkGeometryProcessing_HashTable_setBucketsCount_hkgpMesh_3 {
struct Elem16 {
    hkUint64 a;
    hkUint64 b;
};

struct BucketTable {
    hkArray<hkArray<Elem16>> m_buckets;
    int m_count;

    void reset(int numBuckets);
};

void BucketTable::reset(int numBuckets) {
    m_buckets.clear();
    m_count = 0;
    m_buckets.setSize(numBuckets);
    for (int i = 0; i < numBuckets; ++i) {
        m_buckets[i].clear();
    }
}
}   // namespace ns_hkGeometryProcessing_HashTable_setBucketsCount_hkgpMesh_3

// @f4 0x142bfcb20
namespace ns_atexit_gIConvexOverlapImpl {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char hkgpMesh_IConvexOverlap_vftable;
extern void* gIConvexOverlapImpl;

void atexit_gIConvexOverlapImpl()
{
    gIConvexOverlapImpl = &hkgpMesh_IConvexOverlap_vftable;
}
}   // namespace ns_atexit_gIConvexOverlapImpl
