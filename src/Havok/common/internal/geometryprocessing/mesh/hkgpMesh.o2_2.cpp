// Functions of Havok/common/internal/geometryprocessing/mesh/hkgpMesh in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include <emmintrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x141953ea0
namespace ns_hkgpMesh_removePartTriangles {
namespace hkgpMeshBase { struct Triangle { Triangle* m_next; uint8_t m_data[0x48]; int m_partId; }; }
class hkgpMesh {
public:
    void removeTriangle(hkgpMeshBase::Triangle* t);
    void removePartTriangles(int id);
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    hkgpMeshBase::Triangle* m_triangles;   // 30 (list head)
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
    uint8_t unk88;
    bool m_hasPartIds;                     // 89
};

// src: PC_PDB_2019 0x141953ea0
void hkgpMesh::removePartTriangles(int id) {
    for (hkgpMeshBase::Triangle* t = m_triangles; t;) {
        hkgpMeshBase::Triangle* next = t->m_next;
        if (t->m_partId == id)
            removeTriangle(t);
        t = next;
    }
    m_hasPartIds = false;
}
}   // namespace ns_hkgpMesh_removePartTriangles

// @f4 0x141953f10
namespace ns_hkgpMesh_removePlaneTriangles {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkgpMeshBase
{
    struct Triangle
    {
        Triangle* next;
        uint8_t unknown008[0x4C];
        int32_t plane;
    };
}

class hkgpMesh
{
public:
    void removeTriangle(hkgpMeshBase::Triangle* triangle);

    uint8_t unknown000[0x30];
    hkgpMeshBase::Triangle* planeTriangles;
    uint8_t unknown038[0x51];
    uint8_t unknown089;
};

void hkgpMesh_removePlaneTriangles(hkgpMesh* object, int32_t plane)
{
    hkgpMeshBase::Triangle* triangle = object->planeTriangles;
    if (triangle != NULL)
    {
        while (triangle != NULL)
        {
            hkgpMeshBase::Triangle* next = triangle->next;
            if (triangle->plane == plane)
                object->removeTriangle(triangle);
            triangle = next;
        }
        object->unknown089 = (uint8_t)triangle;
    }
    else
    {
        object->unknown089 = 0;
    }
}
}   // namespace ns_hkgpMesh_removePlaneTriangles

// @f4 0x141953f80
namespace ns_hkgpMesh_remapPlaneIndex {
void hkgpMesh_remapPlaneIndex(int64_t argument1,int argument2,uint32_t argument3)
{
  uint64_t *value1;
  uint64_t *value2;

  value2 = *(uint64_t **)(argument1 + 0x30);
  while (value1 = value2, value1 != (uint64_t *)0x0) {
    value2 = (uint64_t *)*value1;
    if (*(int *)((int64_t)value1 + 0x54) == argument2) {
      *(uint32_t *)((int64_t)value1 + 0x54) = argument3;
    }
  }
  return;
}
}   // namespace ns_hkgpMesh_remapPlaneIndex

// @f4 0x141953fb0
namespace ns_hkgpMesh_removePartFromClassification {
extern uint32_t hkgpTopology_Edge_local_static_guard_2;
extern uint64_t e_m_index_hkgpMesh;
struct Edge { uint64_t m_triangle; uint32_t m_index; };
extern Edge hkgpTopology_Edge_e_2;
extern const __m128 g_vectorfConstants_19_m128_f32_0;
extern const __m128 g_vectorfConstants_33_m128_f32_0;
extern const __m128 g_vectorfConstants_1_m128_f32_0;

__declspec(align(16)) struct Vec4
{
    float x;
    float y;
    float z;
    float w;
};

struct Transform
{
    Vec4 col0;
    Vec4 col1;
    Vec4 col2;
    Vec4 col3;
};

struct VertexHolder
{
    uint8_t unk00[0x20];
    Vec4 position;
};

struct Triangle
{
    Triangle* next;
    uint8_t unk08[0x08];
    VertexHolder* vertexA;
    VertexHolder* vertexB;
    VertexHolder* vertexC;
    uint8_t unk28[0x28];
    int32_t classification;
};

struct Mesh
{
    uint8_t unk00[0x30];
    Triangle* triangles;
    uint8_t unk38[0x51];
    uint8_t flag89;
};

struct Location
{
    Vec4 field00;
    Vec4 field10;
    Vec4 field20;
    Vec4 field30;
    Vec4 field40;
    Vec4 field50;
    uint32_t field60;
    uint64_t field68;
    uint64_t field70;
};

void hkgpMesh_locate(const Mesh* mesh, const Vec4& point, Location& location, bool check);
void hkgpMesh_removeTriangle(Mesh* mesh, Triangle* triangle);

void hkgpMesh_removePartFromClassification(Mesh* self, int classification, const Transform& transform,
                   const Mesh* other, bool check)
{
    Triangle* triangle = self->triangles;
    if (triangle != 0)
    {
        const bool input = check;
        Location location;

        while (triangle != 0)
        {
            Triangle* next = triangle->next;
            if (triangle->classification == classification)
            {
                VertexHolder* vertexA = triangle->vertexA;
                VertexHolder* vertexB = triangle->vertexB;
                location.field60 = 0;
                __m128 bpos = _mm_load_ps(&vertexB->position.x);
                __m128 sum = _mm_add_ps(bpos, _mm_load_ps(&vertexA->position.x));
                Vec4 point;
                _mm_store_ps(&point.x, sum);
                __m128 cpos = _mm_load_ps(&triangle->vertexC->position.x);
                __m128 centroid = _mm_mul_ps(_mm_add_ps(cpos, sum), g_vectorfConstants_19_m128_f32_0);
                uint32_t flags = hkgpTopology_Edge_local_static_guard_2;

                __m128 yv = _mm_shuffle_ps(centroid, centroid, 0x55);
                __m128 xv = _mm_shuffle_ps(centroid, centroid, 0x00);
                __m128 zv = _mm_shuffle_ps(centroid, centroid, 0xaa);
                __m128 transformed = _mm_mul_ps(yv, _mm_load_ps(&transform.col1.x));
                transformed = _mm_add_ps(transformed, _mm_mul_ps(xv, _mm_load_ps(&transform.col0.x)));
                transformed = _mm_add_ps(transformed, _mm_mul_ps(zv, _mm_load_ps(&transform.col2.x)));
                transformed = _mm_add_ps(transformed, _mm_load_ps(&transform.col3.x));
                _mm_store_ps(&point.x, transformed);

                if ((flags & 1) == 0)
                {
                    *(uint32_t*)&e_m_index_hkgpMesh = 0;
                    hkgpTopology_Edge_local_static_guard_2 = flags | 1;
                    hkgpTopology_Edge_e_2.m_triangle = 0;
                }
                uint64_t context = hkgpTopology_Edge_e_2.m_triangle;

                __m128 constant0 = g_vectorfConstants_33_m128_f32_0;
                __m128 constant1 = g_vectorfConstants_1_m128_f32_0;
                __m128 zero = _mm_setzero_ps();
                location.field68 = context;
                uint64_t extra = e_m_index_hkgpMesh;
                _mm_store_ps(&location.field00.x, zero);
                _mm_store_ps(&location.field10.x, zero);
                _mm_store_ps(&location.field20.x, zero);
                _mm_store_ps(&location.field40.x, constant0);
                _mm_store_ps(&location.field50.x, constant1);
                location.field70 = extra;

                hkgpMesh_locate(other, point, location, true);

                bool less = _mm_ucomilt_ss(_mm_load_ps(&location.field50.x), zero) != 0;
                if (less == input)
                    hkgpMesh_removeTriangle(self, triangle);
            }
            triangle = next;
        }
        self->flag89 = 0;
        return;
    }
    self->flag89 = 0;
}
}   // namespace ns_hkgpMesh_removePartFromClassification

// @f4 0x14195a260
namespace ns_hkgpMesh_floodFill {
struct hkMemoryAllocator {
    virtual void Pad0() = 0;
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual void Pad3() = 0;
    virtual void BlockFree(void* p, int32_t numBytes) = 0;
};

extern "C" {
extern uint8_t hkContainerHeapAllocator_s_alloc[];
void __fastcall hkArrayUtil_reserveMore(void* alloc, void* arr, int32_t elemSize);
}

struct Triangle {
    Triangle* m_next;
    uint8_t pad08[0x20];
    uintptr_t m_links[3];
    uint8_t pad40[0x10];
    int32_t m_part;
    uint32_t pad54;
    int32_t m_mat;

    __forceinline Triangle* GetLinkedTriangle(int32_t idx) const {
        return reinterpret_cast<Triangle*>(m_links[idx] & ~3ull);
    }
    __forceinline int32_t GetIndex(int32_t idx) const {
        return static_cast<int32_t>(m_links[idx] & 3);
    }
    __forceinline int32_t GetMaterial() const {
        return m_mat;
    }
    __forceinline int32_t GetPart() const {
        return m_part;
    }
    __forceinline void SetPart(int32_t p) {
        m_part = p;
    }
};

struct Edge {
    Triangle* m_triangle;
    int32_t m_index;

    __forceinline Edge() {}
    __forceinline Edge(Triangle* t, int32_t i) : m_triangle(t), m_index(i) {}

    __forceinline Edge link() const {
        Triangle* lt = m_triangle->GetLinkedTriangle(m_index);
        int32_t idx = m_triangle->GetIndex(m_index);
        return Edge(lt, idx);
    }

    __forceinline bool isMaterialBoundary() const {
        Triangle* lt = m_triangle->GetLinkedTriangle(m_index);
        return lt != 0 && m_triangle->GetMaterial() != lt->GetMaterial();
    }

    __forceinline Edge next() const {
        return Edge(m_triangle, (0x09 >> (m_index * 2)) & 3);
    }

    __forceinline Edge prev() const {
        return Edge(m_triangle, (0x12 >> (m_index * 2)) & 3);
    }
};

struct EdgeArray {
    Edge* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline EdgeArray()
        : m_data(0), m_size(0), m_capacityAndFlags(static_cast<int32_t>(0x80000000u)) {}

    __forceinline ~EdgeArray() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Edge)));
        }
    }

    __forceinline void pushBack(const Edge& e) {
        if (m_size == (m_capacityAndFlags & 0x3fffffff)) {
            hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, this, static_cast<int32_t>(sizeof(Edge)));
        }
        new (&m_data[m_size]) Edge(e);
        ++m_size;
    }
};

struct Mesh {
    uint8_t pad00[0x30];
    Triangle* m_triangles;

    int32_t floodFill();
};

// Flood-fills connected mesh triangle components separated by open or material boundaries.
// src: PC_PDB_2019 0x14195a260
int32_t Mesh::floodFill() {
    int32_t numParts = 0;
    for (Triangle* t = m_triangles; t; t = t->m_next) {
        t->SetPart(-1);
    }
    EdgeArray stack;
    for (Triangle* t = m_triangles; t; t = t->m_next) {
        if (t->GetPart() == -1) {
            stack.m_size = 0;
            stack.pushBack(Edge(t, 0));
            stack.pushBack(Edge(t, 1));
            stack.pushBack(Edge(t, 2));
            t->SetPart(numParts++);
            do {
                Edge e = stack.m_data[stack.m_size - 1];
                Edge l = e.link();
                --stack.m_size;
                if (l.m_triangle && l.m_triangle->GetPart() == -1 && !e.isMaterialBoundary()) {
                    l.m_triangle->SetPart(numParts - 1);
                    stack.pushBack(l.next());
                    stack.pushBack(l.prev());
                }
            } while (stack.m_size != 0);
        }
    }
    return numParts;
}
}   // namespace ns_hkgpMesh_floodFill

// @f4 0x14195a550
namespace ns_hkgpMesh_floodFill_hkgpMesh_FloodFillDetachedPartsPolicy {
struct hkMemoryAllocator {
    virtual void Pad0() = 0;
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual void Pad3() = 0;
    virtual void BlockFree(void* p, int32_t numBytes) = 0;
};

extern "C" {
extern uint8_t hkContainerHeapAllocator_s_alloc[];
void __fastcall hkArrayUtil_reserveMore(void* alloc, void* arr, int32_t elemSize);
}

struct Triangle {
    Triangle* m_next;
    uint8_t pad08[0x20];
    uintptr_t m_links[3];
    uint8_t pad40[0x10];
    int32_t m_part;
    uint32_t pad54;
    int32_t m_mat;

    __forceinline Triangle* GetLinkedTriangle(int32_t idx) const {
        return reinterpret_cast<Triangle*>(m_links[idx] & ~3ull);
    }
    __forceinline int32_t GetIndex(int32_t idx) const {
        return static_cast<int32_t>(m_links[idx] & 3);
    }
    __forceinline int32_t GetMaterial() const {
        return m_mat;
    }
    __forceinline int32_t GetPart() const {
        return m_part;
    }
    __forceinline void SetPart(int32_t p) {
        m_part = p;
    }
};

struct Edge {
    Triangle* m_triangle;
    int32_t m_index;

    __forceinline Edge() {}
    __forceinline Edge(Triangle* t, int32_t i) : m_triangle(t), m_index(i) {}

    __forceinline Edge link() const {
        Triangle* lt = m_triangle->GetLinkedTriangle(m_index);
        int32_t idx = m_triangle->GetIndex(m_index);
        return Edge(lt, idx);
    }

    __forceinline bool isMaterialBoundary() const {
        Triangle* lt = m_triangle->GetLinkedTriangle(m_index);
        return lt != 0 && m_triangle->GetMaterial() != lt->GetMaterial();
    }

    __forceinline Edge next() const {
        return Edge(m_triangle, (0x09 >> (m_index * 2)) & 3);
    }

    __forceinline Edge prev() const {
        return Edge(m_triangle, (0x12 >> (m_index * 2)) & 3);
    }
};

struct EdgeArray {
    Edge* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline EdgeArray()
        : m_data(0), m_size(0), m_capacityAndFlags(static_cast<int32_t>(0x80000000u)) {}

    __forceinline ~EdgeArray() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Edge)));
        }
    }

    __forceinline void pushBack(const Edge& e) {
        if (m_size == (m_capacityAndFlags & 0x3fffffff)) {
            hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, this, static_cast<int32_t>(sizeof(Edge)));
        }
        new (&m_data[m_size]) Edge(e);
        ++m_size;
    }
};

struct Mesh {
    uint8_t pad00[0x30];
    Triangle* m_triangles;

    int32_t floodFill();
};

// Flood-fills connected mesh triangle components separated by open edges.
// src: PC_PDB_2019 0x14195a550
int32_t Mesh::floodFill() {
    int32_t numParts = 0;
    for (Triangle* t = m_triangles; t; t = t->m_next) {
        t->SetPart(-1);
    }
    EdgeArray stack;
    for (Triangle* t = m_triangles; t; t = t->m_next) {
        if (t->GetPart() == -1) {
            stack.m_size = 0;
            stack.pushBack(Edge(t, 0));
            stack.pushBack(Edge(t, 1));
            stack.pushBack(Edge(t, 2));
            t->SetPart(numParts++);
            do {
                Edge e = stack.m_data[stack.m_size - 1];
                Edge l = e.link();
                --stack.m_size;
                if (l.m_triangle && l.m_triangle->GetPart() == -1) {
                    l.m_triangle->SetPart(numParts - 1);
                    stack.pushBack(l.next());
                    stack.pushBack(l.prev());
                }
            } while (stack.m_size != 0);
        }
    }
    return numParts;
}
}   // namespace ns_hkgpMesh_floodFill_hkgpMesh_FloodFillDetachedPartsPolicy

// @f4 0x14195e2c0
namespace ns_hkAlgorithm_quickSortRecursive_hkgpMesh_hkgpMeshInternals_CompareSetSize {
// src: PC_PDB_2019 0x14195e2c0

class hkgpMesh
{
public:
	void* m_pad0[6];                    // 0x00: base-class state
	void* m_verticesData;               // 0x30
	int m_verticesSize;                 // 0x38: number of vertices in the set
	unsigned int m_verticesCapacity;    // 0x3c
	int getNumVertices() const { return m_verticesSize; }
};

namespace hkgpMeshInternals
{
	struct CompareSetSize
	{
		bool operator()(const hkgpMesh* a, const hkgpMesh* b) const
		{
			return a->getNumVertices() < b->getNumVertices();
		}
	};
}

namespace hkAlgorithm
{
	// Hoare partition of pArr[d..h]: the lower part is recursed into, the upper part is
	// handled by the loop, which restarts at the pivot of the remaining range.
	template<typename T, typename LESS>
	void quickSortRecursive(T* pArr, int d, int h, LESS cmpLess)
	{
		int i, j;
		T pivot;
	loop:
		j = h;
		pivot = pArr[(d + h) >> 1];
		i = d;
		do
		{
			while (cmpLess(pArr[i], pivot))
				i++;
			while (cmpLess(pivot, pArr[j]))
				j--;
			if (j >= i)
			{
				if (j != i)
				{
					T tmp = pArr[j];
					pArr[j] = pArr[i];
					pArr[i] = tmp;
				}
				j--;
				i++;
			}
		} while (i <= j);
		if (d < j)
			quickSortRecursive(pArr, d, j, cmpLess);
		if (i >= h)
			return;
		d = i;
		goto loop;
	}

	template void quickSortRecursive<hkgpMesh*, hkgpMeshInternals::CompareSetSize>(hkgpMesh** pArr, int d, int h, hkgpMeshInternals::CompareSetSize cmpLess);
}
}   // namespace ns_hkAlgorithm_quickSortRecursive_hkgpMesh_hkgpMeshInternals_CompareSetSize

// @f4 0x14195e3a0
namespace ns_hkgpTriangulatorBase_EdgeDataPolicy_restoreBothEdgeData {
struct TriangulatorTriangle;

// A half-edge: a triangle and the index (0-2) of the edge within it.
struct TriangulatorEdge
{
    TriangulatorEdge() {}
    TriangulatorEdge(TriangulatorTriangle* apTriangle, int aIndex) : m_triangle(apTriangle), m_index(aIndex) {}

    uintptr_t linkValue() const;
    bool isNaked() const { return (linkValue() & ~uintptr_t(3)) == 0; }
    TriangulatorEdge link() const
    {
        const uintptr_t value = linkValue();
        TriangulatorEdge twin;
        twin.m_index = static_cast<int>(value & 3);
        twin.m_triangle = reinterpret_cast<TriangulatorTriangle*>(value & ~uintptr_t(3));
        return twin;
    }

    TriangulatorTriangle* m_triangle;
    int m_index;
};

// Each link packs the neighbouring triangle pointer with the neighbour's edge index in the low two bits.
struct TriangulatorTriangle
{
    void* m_vertices[3];
    TriangulatorTriangle* m_next;
    TriangulatorTriangle* m_prev;
    uintptr_t m_links[3];
};

inline uintptr_t TriangulatorEdge::linkValue() const { return m_triangle->m_links[m_index]; }

struct DefaultEdgeData
{
    uint64_t m_values[4];
};

struct Triangulator
{
    void hkgpTriangulatorType_setEdgeData(const TriangulatorEdge& arEdge, const DefaultEdgeData& arData);
};

struct EdgeDataPolicy
{
    struct EdgeDataValue
    {
        bool m_hasData;
        DefaultEdgeData m_data;
    };

    struct EdgeDataState
    {
        EdgeDataValue m_values[2];
    };

    void restoreBothEdgeData(Triangulator& arTriangulator, TriangulatorEdge aEdge, const EdgeDataState& arState);
};

// Restores the saved data of an edge and of its twin across the shared side.
void EdgeDataPolicy::restoreBothEdgeData(Triangulator& arTriangulator, TriangulatorEdge aEdge, const EdgeDataState& arState)
{
    for (int i = 0; i < 2; ++i)
    {
        if (arState.m_values[i].m_hasData)
            arTriangulator.hkgpTriangulatorType_setEdgeData(aEdge, arState.m_values[i].m_data);
        if (aEdge.isNaked())
            break;
        aEdge = aEdge.link();
    }
}
}   // namespace ns_hkgpTriangulatorBase_EdgeDataPolicy_restoreBothEdgeData

// @f4 0x14195e7b0
namespace ns_hkcdTreeQueries_unary_hkgpMesh {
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

struct Slot { uint8_t data[8]; };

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

extern "C" void hkcdTreeQueries_unary_hkgpMesh(const void* tree, DynamicStack& stack, void* query);

// src: PC_PDB_2019 0x14195e7b0
void unary(const void* tree, void* query) {
    DynamicStack stack(64);
    hkcdTreeQueries_unary_hkgpMesh(tree, stack, query);
}
}   // namespace ns_hkcdTreeQueries_unary_hkgpMesh

// @f4 0x14195e8e0
namespace ns_hkcdTreeQueries_unary_hkgpMesh_2 {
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

struct Slot { uint8_t data[8]; };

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

extern "C" void hkcdTreeQueries_unary_hkgpMesh_2(const void* tree, DynamicStack& stack, void* query);

// src: PC_PDB_2019 0x14195e8e0
void unary(const void* tree, void* query) {
    DynamicStack stack(64);
    hkcdTreeQueries_unary_hkgpMesh_2(tree, stack, query);
}
}   // namespace ns_hkcdTreeQueries_unary_hkgpMesh_2

// @f4 0x14195ea10
namespace ns_hkcdTreeQueries_unary_hkgpMesh_3 {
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

struct Slot { uint8_t data[8]; };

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

extern "C" void hkcdTreeQueries_unary_hkgpMesh_3(const void* tree, DynamicStack& stack, void* query);

// src: PC_PDB_2019 0x14195ea10
void unary(const void* tree, void* query) {
    DynamicStack stack(64);
    hkcdTreeQueries_unary_hkgpMesh_3(tree, stack, query);
}
}   // namespace ns_hkcdTreeQueries_unary_hkgpMesh_3

// @f4 0x14195eb40
namespace ns_hkcdTreeQueries_unary_hkgpMesh_4 {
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

struct Slot { uint8_t data[8]; };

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

extern "C" void hkcdTreeQueries_unary_hkgpMesh_4(const void* tree, DynamicStack& stack, void* query);

// src: PC_PDB_2019 0x14195eb40
void unary(const void* tree, void* query) {
    DynamicStack stack(64);
    hkcdTreeQueries_unary_hkgpMesh_4(tree, stack, query);
}
}   // namespace ns_hkcdTreeQueries_unary_hkgpMesh_4

// @f4 0x141967050
namespace ns_hkArrayBase_hkArray_hkgpMeshBase_Edge_hkContainerHeapAllocator_clear {
// The allocator's interface table: the block-release entry takes the owning
// allocator, the block and its byte count.  src: RTTI
struct AllocatorVtable {
    void* allocate;
    void* deallocate;
    void* allocateCleared;
    void* reallocate;
    void (*freeBlock)(void* owner, void* block, int32_t bytes);
};

// The allocator singleton at 0x14382a4d0; its interface table comes first.  src: RTTI
struct BlockAllocator {
    AllocatorVtable* vtable;
};

extern BlockAllocator hkContainerHeapAllocator_s_alloc;

// One engine dynamic array: its block, its element count and its capacity
// together with the two high flag bits the allocator records.  src: RTTI
struct ArrayBlock {
    ArrayBlock* data;
    int32_t size;
    int32_t capacityAndFlags;
};

void hkArrayBase_hkArray_hkgpMeshBase_Edge_hkContainerHeapAllocator_clear(ArrayBlock* list)
{
    ArrayBlock* data = list->data;
    int32_t count = list->size;
    for (int32_t i = count - 1; i >= 0; --i)
    {
        ArrayBlock* block = &data[i];
        int32_t capacityAndFlags = block->capacityAndFlags;
        block->size = 0;
        if (capacityAndFlags >= 0)
        {
            hkContainerHeapAllocator_s_alloc.vtable->freeBlock(&hkContainerHeapAllocator_s_alloc, block->data,
                (capacityAndFlags & 0x3fffffff) * 16);
        }
        block->data = 0;
        block->capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
    list->size = 0;
}
}   // namespace ns_hkArrayBase_hkArray_hkgpMeshBase_Edge_hkContainerHeapAllocator_clear

// @f4 0x1419670f0
namespace ns_hkArrayBase_clear_hkgpMesh {
class MemoryAllocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Free(void* block, uint32_t size);
};

struct ItemList {
    void* data;
    uint32_t size;
    uint32_t capacity;
};

struct ListArray {
    ItemList* data;
    uint32_t size;
    uint32_t capacity;
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

static inline MemoryAllocator* Allocator()
{
    return reinterpret_cast<MemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
}

void hkArrayBase_clear_hkgpMesh(ListArray* array)
{
    ItemList* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList& entry = items[index];
        uint32_t capacity = entry.capacity;
        entry.size = 0;
        if ((int)capacity >= 0)
            Allocator()->Free(entry.data, (capacity & 0x3fffffff) * 32);
        entry.data = 0;
        entry.capacity = 0x80000000;
    }
    array->size = 0;
}
}   // namespace ns_hkArrayBase_clear_hkgpMesh

// @f4 0x141967190
namespace ns_hkArrayBase_hkArray_hkgpMesh_SingleEdge_hkContainerHeapAllocator_clear {
class hkMemoryAllocator
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void BufFree(void* data, int bytes);   // 0x20
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // container heap allocator

struct Element
{
    char data[0x28];
};

struct InnerArray
{
    Element* data;    // 0x00
    int size;                   // 0x08
    int capacityAndFlags;       // 0x0C: 0x80000000 = do not deallocate

    void ClearAndDeallocate()
    {
        size = 0;
        if (capacityAndFlags >= 0)
        {
            hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
            allocator.BufFree(data, (capacityAndFlags & 0x3fffffff) * (int)sizeof(Element));
        }
        data = 0;
        capacityAndFlags = 0x80000000;
    }
};

struct OuterArray
{
    InnerArray* data;   // 0x00
    int size;                     // 0x08
    int capacityAndFlags;         // 0x0C

    void hkArrayBase_hkArray_hkgpMesh_SingleEdge_hkContainerHeapAllocator_clear();
};

// Deallocates every inner array (last to first) and empties the outer array.
void OuterArray::hkArrayBase_hkArray_hkgpMesh_SingleEdge_hkContainerHeapAllocator_clear()
{
    InnerArray* items = data;
    for (__int64 i = size - 1; i >= 0; --i)
        items[i].ClearAndDeallocate();
    size = 0;
}
}   // namespace ns_hkArrayBase_hkArray_hkgpMesh_SingleEdge_hkContainerHeapAllocator_clear

// @f4 0x141967230
namespace ns_hkArrayBase_clear_hkgpMesh_2 {
// The allocator's interface table: the block-release entry takes the owning
// allocator, the block and its byte count.  src: RTTI
struct AllocatorVtable {
    void* allocate;
    void* deallocate;
    void* allocateCleared;
    void* reallocate;
    void (*freeBlock)(void* owner, void* block, int32_t bytes);
};

// The allocator singleton at 0x14382a4d0; its interface table comes first.  src: RTTI
struct BlockAllocator {
    AllocatorVtable* vtable;
};

extern BlockAllocator hkContainerHeapAllocator_s_alloc;

// One engine dynamic array: its block, its element count and its capacity
// together with the two high flag bits the allocator records.  src: RTTI
struct ArrayBlock {
    ArrayBlock* data;
    int32_t size;
    int32_t capacityAndFlags;
};

void hkArrayBase_clear_hkgpMesh_2(ArrayBlock* list)
{
    ArrayBlock* data = list->data;
    int32_t count = list->size;
    for (int32_t i = count - 1; i >= 0; --i)
    {
        ArrayBlock* block = &data[i];
        int32_t capacityAndFlags = block->capacityAndFlags;
        block->size = 0;
        if (capacityAndFlags >= 0)
        {
            hkContainerHeapAllocator_s_alloc.vtable->freeBlock(&hkContainerHeapAllocator_s_alloc, block->data,
                (capacityAndFlags & 0x3fffffff) * 16);
        }
        block->data = 0;
        block->capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
    list->size = 0;
}
}   // namespace ns_hkArrayBase_clear_hkgpMesh_2

// @f4 0x1419672d0
namespace ns_hkArray_unsigned_int64_2_hkContainerHeapAllocator_clearAndDeallocate {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_unsigned_int64_2_hkContainerHeapAllocator_clearAndDeallocate(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 16);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_unsigned_int64_2_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141967330
namespace ns_hkArray_clearAndDeallocate_hkgpMesh {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_clearAndDeallocate_hkgpMesh();
};

void BufferStub::hkArray_clearAndDeallocate_hkgpMesh()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&hkContainerHeapAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkgpMesh

// @f4 0x141967390
namespace ns_hkArray_clearAndDeallocate_hkgpMesh_2 {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_clearAndDeallocate_hkgpMesh_2();
};

void BufferStub::hkArray_clearAndDeallocate_hkgpMesh_2()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&hkContainerHeapAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkgpMesh_2

// @f4 0x1419673f0
namespace ns_hkArray_hkgpMeshBase_Vertex_hkContainerHeapAllocator_clearAndDeallocate {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_hkgpMeshBase_Vertex_hkContainerHeapAllocator_clearAndDeallocate();
};

void BufferStub::hkArray_hkgpMeshBase_Vertex_hkContainerHeapAllocator_clearAndDeallocate()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&hkContainerHeapAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace ns_hkArray_hkgpMeshBase_Vertex_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141967450
namespace ns_hkArray_clearAndDeallocate_hkgpMesh_3 {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_clearAndDeallocate_hkgpMesh_3();
};

void BufferStub::hkArray_clearAndDeallocate_hkgpMesh_3()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&hkContainerHeapAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkgpMesh_3

// @f4 0x1419674b0
namespace ns_hkArray_clearAndDeallocate_hkgpMesh_4 {
// Empties an hkArray of 8-byte elements and gives its buffer back to the container allocator, unless the array
// does not own its buffer.


// src: CommonLibF4 (RE/Havok/hkMemoryAllocator.h); a private stand-in until include/ has the type.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* BlockAlloc(int32_t numBytes);
    virtual void BlockFree(void* block, int32_t numBytes);
    virtual void* BufAlloc(int32_t& numBytes);
    virtual void BufFree(void* buffer, int32_t numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;  // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: CommonLibF4 (RE/Havok/hkArray.h); a private stand-in until include/ has the type.
class hkArray
{
public:
    enum
    {
        kCapacityMask = 0x3FFFFFFF,
        kDontDeallocate = (int32_t)0x80000000
    };

    void clearAndDeallocate();

    uint64_t* _data;
    int32_t _size;
    int32_t _capacityAndFlags;
};

void hkArray::clearAndDeallocate()
{
    _size = 0;
    if ((_capacityAndFlags & kDontDeallocate) == 0)
        ContainerAllocator().BufFree(_data, (_capacityAndFlags & kCapacityMask) * sizeof(uint64_t));
    _data = 0;
    _capacityAndFlags = kDontDeallocate;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkgpMesh_4

// @f4 0x141967510
namespace ns_hkArray_clearAndDeallocate_hkgpMesh_5 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate_hkgpMesh_5(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 16);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkgpMesh_5

// @f4 0x141967570
namespace ns_hkArray_clearAndDeallocate_hkgpMesh_6 {
// The Havok container heap allocator; slot 4 frees a buffer.
struct HeapAllocator {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void BufFree(void* buffer, int32_t bytes);
};
// The allocator instance (hkContainerHeapAllocator::s_alloc).
extern char hkContainerHeapAllocator_s_alloc[];

// A 16-byte element.
struct Item141967570 {
    float v[4];
};

// hkArray<Item>: data, size, capacity (top bit = buffer not owned).
struct HavokArray {
    Item141967570* data;  // 00
    int32_t size;         // 08
    int32_t capacity;     // 0C

    void hkArray_clearAndDeallocate_hkgpMesh_6();
};

// hkArray::clearAndDeallocate.
void HavokArray::hkArray_clearAndDeallocate_hkgpMesh_6()
{
    size = 0;
    if (capacity >= 0)
    {
        reinterpret_cast<HeapAllocator*>(hkContainerHeapAllocator_s_alloc)->BufFree(data, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(Item141967570)));
    }
    data = NULL;
    capacity = static_cast<int32_t>(0x80000000);
}
}   // namespace ns_hkArray_clearAndDeallocate_hkgpMesh_6

// @f4 0x1419675d0
namespace ns_hkArray_hkgpMeshBase_Edge_hkContainerHeapAllocator_clearAndDeallocate {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hkgpMeshBase_Edge_hkContainerHeapAllocator_clearAndDeallocate(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 16);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hkgpMeshBase_Edge_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141967630
namespace ns_hkArray_clearAndDeallocate_hkgpMesh_7 {
// The heap allocator of Havok containers.
struct ContainerAllocator
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void Free(void* block, int32_t size); // slot 4
};

extern ContainerAllocator hkContainerHeapAllocator_s_alloc;

inline ContainerAllocator& GetAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// A Havok-style array of 0x30-byte items: capacityAndFlags is negative when the storage is not owned.
struct Array
{
    void hkArray_clearAndDeallocate_hkgpMesh_7();

    void*   data;             // 0x00
    int32_t size;             // 0x08
    int32_t capacityAndFlags; // 0x0C
};

// Empties the array and frees its storage.
void Array::hkArray_clearAndDeallocate_hkgpMesh_7()
{
    size = 0;
    if (capacityAndFlags >= 0)
    {
        GetAllocator().Free(data, (capacityAndFlags & 0x3FFFFFFF) * 0x20);
    }
    data = NULL;
    capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkgpMesh_7

// @f4 0x141967690
namespace ns_hkArray_clearAndDeallocate_hkgpMesh_8 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate_hkgpMesh_8(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 64);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkgpMesh_8

// @f4 0x1419676f0
namespace ns_hkArray_clearAndDeallocate_hkgpMesh_9 {
struct _1419676f0_Alloc {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void __fastcall Free(void* p, uint32_t bytes) = 0;
};

extern "C" uint8_t hkContainerHeapAllocator_s_alloc[];

struct _1419676f0_Arr {
    void* data;
    uint32_t size;
    int32_t capAndFlags;

    // src: reasoned name
    void Clear();
};

void _1419676f0_Arr::Clear() {
    int32_t cap = capAndFlags;
    size = 0;
    if (cap >= 0) {
        ((_1419676f0_Alloc*)hkContainerHeapAllocator_s_alloc)->Free(data, (uint32_t)(cap & 0x3fffffff) * 0x90);
    }
    data = 0;
    capAndFlags = (int32_t)0x80000000u;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkgpMesh_9

// @f4 0x141967750
namespace ns_hkArray_hkgpMesh_SingleEdge_hkContainerHeapAllocator_clearAndDeallocate {
struct _141967750_Alloc {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void __fastcall Free(void* p, uint32_t bytes) = 0;
};

extern "C" uint8_t hkContainerHeapAllocator_s_alloc[];

struct _141967750_Arr {
    void* data;
    uint32_t size;
    int32_t capAndFlags;

    // src: reasoned name
    void Clear();
};

void _141967750_Arr::Clear() {
    int32_t cap = capAndFlags;
    size = 0;
    if (cap >= 0) {
        ((_141967750_Alloc*)hkContainerHeapAllocator_s_alloc)->Free(data, (uint32_t)(cap & 0x3fffffff) * 0x28);
    }
    data = 0;
    capAndFlags = (int32_t)0x80000000u;
}
}   // namespace ns_hkArray_hkgpMesh_SingleEdge_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1419677b0
namespace ns_hkArray_clearAndDeallocate_hkgpMesh_10 {
// The Havok container heap allocator; slot 4 frees a buffer.
struct HeapAllocator {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void BufFree(void* buffer, int32_t bytes);
};
// The allocator instance (hkContainerHeapAllocator::s_alloc).
extern char hkContainerHeapAllocator_s_alloc[];

// A 16-byte element.
struct Item1419677b0 {
    float v[4];
};

// hkArray<Item>: data, size, capacity (top bit = buffer not owned).
struct HavokArray {
    Item1419677b0* data;  // 00
    int32_t size;         // 08
    int32_t capacity;     // 0C

    void hkArray_clearAndDeallocate_hkgpMesh_9();
};

// hkArray::clearAndDeallocate.
void HavokArray::hkArray_clearAndDeallocate_hkgpMesh_9()
{
    size = 0;
    if (capacity >= 0)
    {
        reinterpret_cast<HeapAllocator*>(hkContainerHeapAllocator_s_alloc)->BufFree(data, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(Item1419677b0)));
    }
    data = NULL;
    capacity = static_cast<int32_t>(0x80000000);
}
}   // namespace ns_hkArray_clearAndDeallocate_hkgpMesh_10

// @f4 0x141967810
namespace ns_hkArray_clearAndDeallocate_hkgpMesh_11 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate_hkgpMesh_10(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 16);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkgpMesh_11

// @f4 0x141967870
namespace ns_hkArray_clearAndDeallocate_hkgpMesh_12 {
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

void hkArray_clearAndDeallocate_hkgpMesh_11(ListArray* array)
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
}   // namespace ns_hkArray_clearAndDeallocate_hkgpMesh_12

// @f4 0x141967930
namespace ns_hkArray_clearAndDeallocate_hkgpMesh_13 {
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

void hkArray_clearAndDeallocate_hkgpMesh_12(ListArray* array)
{
    ItemList* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList& entry = items[index];
        uint32_t capacity = entry.capacity;
        entry.size = 0;
        if ((int)capacity >= 0)
            Allocator()->Free(entry.data, (capacity & 0x3fffffff) * 32);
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
}   // namespace ns_hkArray_clearAndDeallocate_hkgpMesh_13

// @f4 0x1419679f0
namespace ns_hkArray_clearAndDeallocate_hkgpMesh_14 {
class ScrapAllocator {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Deallocate(void* memory, uint32_t size);
};

extern uint8_t hkContainerHeapAllocator_s_alloc;

template <class T>
struct ScrapArray {
    void Free() {
        size = 0;
        int32_t current = capacity;
        if (current >= 0) {
            reinterpret_cast<ScrapAllocator*>(&hkContainerHeapAllocator_s_alloc)->Deallocate(data, (current & 0x3fffffff) * static_cast<uint32_t>(sizeof(T)));
        }
        data = 0;
        capacity = 0x80000000;
    }

    T* data;
    uint32_t size;
    int32_t capacity;
};

struct PathNode {
    uint8_t unk00[0x28];
};

struct PathGroups {
    void hkArray_clearAndDeallocate_hkgpMesh_13();

    ScrapArray<ScrapArray<PathNode> > groups;
};

// Frees every group and then the group list.
void PathGroups::hkArray_clearAndDeallocate_hkgpMesh_13() {
    ScrapArray<PathNode>* items = groups.data;
    for (int32_t i = static_cast<int32_t>(groups.size) - 1; i >= 0; --i) {
        items[i].Free();
    }
    groups.Free();
}
}   // namespace ns_hkArray_clearAndDeallocate_hkgpMesh_14

// @f4 0x141967ab0
namespace ns_hkArray_clearAndDeallocate_hkgpMesh_15 {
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

void hkArray_clearAndDeallocate_hkgpMesh_14(ListArray* array)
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
}   // namespace ns_hkArray_clearAndDeallocate_hkgpMesh_15

// @f4 0x141967b70
namespace ns_hkgpTriangulatorType_clearEdgeData {
struct Object;

struct Object
{
    uint8_t pad0[0x460];
    unsigned char m460; // +0x460
};

void hkgpTriangulatorBase_SparseEdgeDataPolicy_clearEdgeData(void*);

void hkgpTriangulatorType_clearEdgeData(Object* apArg1)
{
    hkgpTriangulatorBase_SparseEdgeDataPolicy_clearEdgeData(&apArg1->m460);
}
}   // namespace ns_hkgpTriangulatorType_clearEdgeData

// @f4 0x141967b80
namespace ns_hkgpTriangulatorType_Vertex_compare {
struct Key {
    char unk00[0x10];
    int major;  // 10
    int minor;  // 14
};

// src: reasoned; three-way comparison of two keys (major, then minor). Name unknown.
int hkgpTriangulatorType_Vertex_compare(const Key* a, const Key* b)
{
    if (a->major < b->major) {
        return -1;
    }
    if (a->major > b->major) {
        return 1;
    }
    if (a->minor < b->minor) {
        return -1;
    }
    return a->minor > b->minor;
}
}   // namespace ns_hkgpTriangulatorType_Vertex_compare

// @f4 0x14196ad20
namespace ns_hkArray_hkgpMesh_hkContainerHeapAllocator_expandBy {
// src: Havok (hkArray<T>::expandBy -> hkArrayBase<T>::_expandBy for a 8-byte element): grows the array by n elements (reserving
// max(new size, twice the capacity) through hkArrayUtil::_reserve when needed) and returns the first new element.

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

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase14196ad20
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    T* _expandBy(hkMemoryAllocator& alloc, int n);

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkArrayUtil::_reserve)
hkResult hkArrayUtil_reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

template <class T>
T* hkArrayBase14196ad20<T>::_expandBy(hkMemoryAllocator& alloc, int n)
{
    int oldSize = m_size;
    int newSize = oldSize + n;
    if (getCapacity() < newSize) {
        int capacity2 = 2 * getCapacity();
        int newCapacity = (newSize < capacity2) ? capacity2 : newSize;
        hkArrayUtil_reserve(alloc, this, newCapacity, sizeof(T));
    }
    m_size += n;
    return m_data + oldSize;
}

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc

// src: Havok (hkArray<T, hkContainerHeapAllocator>::expandBy)
template <class T>
class hkArray14196ad20 : public hkArrayBase14196ad20<T>
{
public:
    T* expandBy(int n) { return this->_expandBy(hkContainerHeapAllocator_s_alloc, n); }
};

template class hkArray14196ad20<Element>;
}   // namespace ns_hkArray_hkgpMesh_hkContainerHeapAllocator_expandBy

// @f4 0x14196adb0
namespace ns_hkArray_unsigned_int64_2_hkContainerHeapAllocator_expandOne {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserveMore(const void** alloc, void* arr, int elemSize);
struct Elem16 { uint64_t a, b; };
struct hkArray16 { Elem16* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
Elem16* hkArray_unsigned_int64_2_hkContainerHeapAllocator_expandOne(hkArray16* self) {
    if (self->m_size == (self->m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, self, (int)sizeof(Elem16));
    }
    return &self->m_data[self->m_size++];
}
}   // namespace ns_hkArray_unsigned_int64_2_hkContainerHeapAllocator_expandOne

// @f4 0x14196ae00
namespace ns_hkArray_expandOne_hkgpMesh {
// Havok memory allocator interface.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

// The container heap allocator (hkContainerHeapAllocator::s_alloc).
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// A 16-byte array element.
struct Element16
{
    uint64_t data[2];
};

struct Element16Array;

void hkArrayUtil_reserveMore(hkMemoryAllocator* allocator, Element16Array* array, int itemSize);

// hkArray<Element16> (data, size, capacity with flags in the top two bits).
struct Element16Array
{
    Element16* m_data;
    int m_size;              // 0x08
    int m_capacityAndFlags;  // 0x0c

    Element16& hkArray_expandOne_hkgpMesh();
};

// Appends one uninitialised element, growing the buffer from the container heap when full.
Element16& Element16Array::hkArray_expandOne_hkgpMesh()
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, this, sizeof(Element16));
    return m_data[m_size++];
}
}   // namespace ns_hkArray_expandOne_hkgpMesh

// @f4 0x14196ae50
namespace ns_hkArray_expandOne_hkgpMesh_2 {
struct FieldEntry
{
    void* unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct FieldEntryArray
{
    FieldEntry* data;
    int32_t size;
    uint32_t flags;
};

extern uint8_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lock, FieldEntryArray* array, uint32_t count);

FieldEntry* hkArray_expandOne_hkgpMesh_2(FieldEntryArray* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0x20);

    FieldEntry* entry = array->data + array->size;
    if (entry != 0)
    {
        entry->unk18 = 0;
        entry->unk08 = 0;
        entry->unk00 = 0;
    }

    return array->data + array->size++;
}
}   // namespace ns_hkArray_expandOne_hkgpMesh_2

// @f4 0x14196aeb0
namespace ns_hkArray_expandOne_hkgpMesh_3 {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserveMore(const void** alloc, void* arr, int elemSize);
struct Elem16 { uint64_t d[8]; };
struct hkArray16 { Elem16* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
Elem16* hkArray_expandOne_hkgpMesh_3(hkArray16* self) {
    if (self->m_size == (self->m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, self, (int)sizeof(Elem16));
    }
    return &self->m_data[self->m_size++];
}
}   // namespace ns_hkArray_expandOne_hkgpMesh_3

// @f4 0x14196af00
namespace ns_hkArray_hkgpMeshInternals_Segment_hkContainerHeapAllocator_expandOne {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// Grows the array storage by at least one element of the given size.
void hkArrayUtil_reserveMore(hkMemoryAllocator* allocator, void* array, int elementSize);

// 0x90-byte element; only its size matters here.
struct Entry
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
};

struct EntryArray
{
    Entry* data;
    int size;
    int capacityAndFlags;

    Entry& hkArray_hkgpMeshInternals_Segment_hkContainerHeapAllocator_expandOne();
};

// Appends one uninitialised element, growing the storage when it is full.
Entry& EntryArray::hkArray_hkgpMeshInternals_Segment_hkContainerHeapAllocator_expandOne()
{
    if (size == (capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, this, sizeof(Entry));
    return data[size++];
}
}   // namespace ns_hkArray_hkgpMeshInternals_Segment_hkContainerHeapAllocator_expandOne

// @f4 0x14196af50
namespace ns_hkArray_hkgpMesh_SingleEdge_hkContainerHeapAllocator_expandOne {
// src: Havok (hkArray<T, hkContainerHeapAllocator>::expandOne) for a 40-byte element: grows the array when full
// (hkArrayUtil::_reserveMore, hkArrayUtil_reserveMore), default-constructs the new last element and returns it.

class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc

// src: Havok (hkArrayUtil::_reserveMore)
void hkArrayUtil_reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

struct Element
{
    Element() : first(0), second(0), third(0), count(0), flags(0) {}

    void* first;      // 00
    void* second;     // 08
    void* third;      // 10
    int32_t count;    // 18
    int32_t unk1c;    // 1c
    int32_t flags;    // 20
    int32_t unk24;    // 24
};

// src: Havok (hkArray<T>)
template <class T>
class hkArray14196af50
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

    T& expandOne()
    {
        if (m_size == getCapacity())
            hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(T));
        ::new ((void*)(m_data + m_size)) T();
        return m_data[m_size++];
    }

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

template class hkArray14196af50<Element>;
}   // namespace ns_hkArray_hkgpMesh_SingleEdge_hkContainerHeapAllocator_expandOne

// @f4 0x14196afc0
namespace ns_hkArray_hkgpMesh_TrianglePair_hkContainerHeapAllocator_expandOne {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserveMore(const void** alloc, void* arr, int elemSize);
struct Elem16 { uint64_t a, b; };
struct hkArray16 { Elem16* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
Elem16* hkArray_hkgpMesh_TrianglePair_hkContainerHeapAllocator_expandOne(hkArray16* self) {
    if (self->m_size == (self->m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, self, (int)sizeof(Elem16));
    }
    return &self->m_data[self->m_size++];
}
}   // namespace ns_hkArray_hkgpMesh_TrianglePair_hkContainerHeapAllocator_expandOne

// @f4 0x14196f020
namespace ns_hkPointerMap_hasKey_hkgpMeshBase_Vertex {
int hkMapBase_findKey_u_int64(void* object, long long key);

struct Object {
    char unk00[0xc];
    int limit;  // 0c
};

// src: reasoned; writes whether hkMapBase_findKey_u_int64's value stays within the limit to *result and returns result (a second copy). Name unknown.
bool* hkPointerMap_hasKey_hkgpMeshBase_Vertex(Object* object, bool* result, long long key)
{
    *result = hkMapBase_findKey_u_int64(object, key) <= object->limit;
    return result;
}
}   // namespace ns_hkPointerMap_hasKey_hkgpMeshBase_Vertex

// @f4 0x14196f0f0
namespace ns_hkgpMesh_FanEdgeCollector_incVerticesTag {
struct Entry {
    void* object;
    uint32_t flags;
    uint32_t unk0c;
};

struct Container {
    Entry* entries;
    int count;
};

struct Target {
    char unk00[0x54];
    int value;
};

void hkgpMesh_FanEdgeCollector_incVerticesTag(Container* container, int amount)
{
    int index = 0;
    if (container->count > 0) {
        uint64_t offset = 0;
        do {
            Entry* base = container->entries;
            uint32_t shift = *(uint32_t*)((char*)base + offset + 8) * 2;
            int slot = (9 >> shift) & 3;
            void* object = *(void**)((char*)base + offset);
            Target* target = *(Target**)((char*)object + slot * 8 + 0x10);
            target->value += amount;
            ++index;
            offset += 0x10;
        } while (index < container->count);
    }
}
}   // namespace ns_hkgpMesh_FanEdgeCollector_incVerticesTag

// @f4 0x14196f200
namespace ns_hkArrayBase_hkgpMesh_SingleEdge_indexOf {
// Source-level names for the lookup structures.

struct LookupKey
{
    uint64_t first;
    uint64_t second;
};

struct LookupEntry
{
    uint64_t first;
    uint64_t second;
    uint64_t unused0;
    uint64_t unused1;
    uint64_t unused2;
};

struct LookupList
{
    LookupEntry* data;
    int32_t count;
};

// hkArrayBase_hkgpMesh_SingleEdge_indexOf: linear search for a key that matches an entry's two
// quadwords in either order, starting at the given index.
int hkArrayBase_hkgpMesh_SingleEdge_indexOf(LookupList* list, const LookupKey* key, int start, int end)
{
    if (end < 0)
        end = list->count;

    for (int i = start; i < end; ++i)
    {
        const LookupEntry& entry = list->data[i];
        if (key->first == entry.first && key->second == entry.second)
            return i;
        if (key->first == entry.second && key->second == entry.first)
            return i;
    }
    return -1;
}
}   // namespace ns_hkArrayBase_hkgpMesh_SingleEdge_indexOf

// @f4 0x14196f310
namespace ns_hkGeometryProcessing_HashTable_insert_hkgpMesh {
extern uint8_t hkContainerHeapAllocator_s_alloc[]; // the heap allocator

// src: reasoned (a 32-byte entry keyed at 0x10)
struct Entry
{
    Entry()
    {
        unk18 = NULL;
        unk08 = NULL;
        unk00 = NULL;
    }

    void*    unk00; // 0x00
    void*    unk08; // 0x08
    void*    key;   // 0x10
    void*    unk18; // 0x18
};

// src: modding community (hkArray)
struct hkArray_14196f310
{
    Entry* data;             // 0x00
    int32_t          size;             // 0x08
    int32_t          capacityAndFlags; // 0x0C
};

void hkArrayUtil_reserveMore(void* allocator, hkArray_14196f310* array, int32_t itemSize); // grows the array

// src: reasoned (buckets of entries)
struct BucketMap
{
    Entry* hkGeometryProcessing_HashTable_insert_hkgpMesh(const Entry& entry);

    hkArray_14196f310* buckets;    // 0x00
    uint32_t           numBuckets; // 0x08
    uint32_t           unk0C;
    int32_t            count;      // 0x10
};

// Adds the entry to its key's bucket; returns the stored copy.
Entry* BucketMap::hkGeometryProcessing_HashTable_insert_hkgpMesh(const Entry& entry)
{
    void* key = entry.key;
    ++count;
    int32_t index = (uint32_t)(uintptr_t)key % numBuckets;
    hkArray_14196f310& bucket = buckets[index];
    if (bucket.size == (bucket.capacityAndFlags & 0x3FFFFFFF))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, &bucket, sizeof(Entry));
    new (&bucket.data[bucket.size]) Entry();
    Entry& dest = bucket.data[bucket.size++];
    dest = entry;
    return &bucket.data[bucket.size - 1];
}
}   // namespace ns_hkGeometryProcessing_HashTable_insert_hkgpMesh

// @f4 0x14196f3c0
namespace ns_hkGeometryProcessing_HashTable_insert_hkgpMesh_2 {
struct Elem
{
    uint64_t a;     // 0x00
    uint64_t b;     // 0x08
    uint64_t c;     // 0x10
    uint64_t d;     // 0x18

    Elem() throw() { d = 0; b = 0; a = 0; }
};

struct Bucket
{
    Elem* data;       // 0x00
    int size;                   // 0x08
    uint32_t capacityAndFlags;  // 0x0c
};

extern char hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void* allocator, Bucket* bucket, int elemSize);

struct Table
{
    Bucket* buckets;  // 0x00
    uint32_t bucketCount;       // 0x08
    uint32_t count;             // 0x0c
    uint32_t pad10;

    Elem* hkGeometryProcessing_HashTable_insert_hkgpMesh_2(uint32_t hash, const Elem* item);
};

Elem* Table::hkGeometryProcessing_HashTable_insert_hkgpMesh_2(uint32_t hash, const Elem* item)
{
    ++pad10;
    Bucket* bucket = &buckets[(int)(hash % bucketCount)];
    if (bucket->size == (int)(bucket->capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, bucket, 0x20);
    Elem* slot = &bucket->data[bucket->size];
    if (slot)
        new (slot) Elem();
    Elem* dst = &bucket->data[bucket->size];
    ++bucket->size;
    *dst = *item;
    return &bucket->data[bucket->size - 1];
}
}   // namespace ns_hkGeometryProcessing_HashTable_insert_hkgpMesh_2

// @f4 0x14196f470
namespace ns_hkGeometryProcessing_HashTable_insert_int_hkgpMesh_SingleEdge {
extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserveMore(void*, void*, int);

struct Object {
    void* buckets;
    int32_t bucketCount;
    int32_t padC;
    int32_t numItems;
};

struct Entry {
    uint64_t m0;
    uint64_t m8;
    uint64_t m10;
    uint64_t m18;
    uint64_t m20;
};

struct Bucket {
    Entry* data;
    int32_t size;
    uint32_t capacityAndFlags;
};

Entry* hkGeometryProcessing_HashTable_insert_int_hkgpMesh_SingleEdge(Object* table, uint32_t hash, const Entry* value)
{
    table->numItems++;
    Bucket* bucket = (Bucket*)((uint8_t*)table->buckets + (uint64_t)(int64_t)(int32_t)(hash % (uint32_t)table->bucketCount) * 16);
    if (bucket->size == (int32_t)(bucket->capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, bucket, 40);
    }
    Entry* newEntry = (Entry*)((uint8_t*)bucket->data + (uint64_t)(int64_t)bucket->size * 40);
    if (newEntry != nullptr) {
        newEntry->m0 = 0;
        newEntry->m8 = 0;
        newEntry->m10 = 0;
        *(uint32_t*)((uint8_t*)newEntry + 0x18) = 0;
        *(uint32_t*)((uint8_t*)newEntry + 0x20) = 0;
    }
    Entry* dst = (Entry*)((uint8_t*)bucket->data + (uint64_t)(int64_t)bucket->size * 40);
    bucket->size = bucket->size + 1;
    dst->m0 = value->m0;
    dst->m8 = value->m8;
    dst->m10 = value->m10;
    dst->m18 = value->m18;
    dst->m20 = value->m20;
    return (Entry*)((uint8_t*)bucket->data + (uint64_t)(int64_t)(bucket->size - 1) * 40);
}
}   // namespace ns_hkGeometryProcessing_HashTable_insert_int_hkgpMesh_SingleEdge

// @f4 0x14196f540
namespace ns_hkGeometryProcessing_HashTable_insert_hkgpMeshInternals_VertexPointer {
// Spatial hash insert: hashes the item's position (bit patterns of x, y, z) to a bucket, appends the 16-byte item to
// that bucket's array (growing it through the container heap allocator when full) and returns the stored copy.

struct HashItem
{
	const float* position;  // 00
	uint64_t data;          // 08
};

struct Bucket
{
	HashItem& ExpandOne() { return data[size++]; }

	HashItem* data;              // 00
	int32_t size;                // 08
	int32_t capacityAndFlags;    // 0C
};

struct hkContainerHeapAllocator;
extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(hkContainerHeapAllocator* a_allocator, Bucket* a_array, int32_t a_elementSize);

union PositionKey
{
	float f[3];
	uint32_t bits[3];
};

struct SpatialHash
{
	HashItem* hkGeometryProcessing_HashTable_insert_hkgpMeshInternals_VertexPointer(const HashItem& a_item);

	Bucket* buckets;      // 00
	uint32_t numBuckets;  // 08
	uint32_t unk0C;       // 0C
	int32_t count;        // 10
};

HashItem* SpatialHash::hkGeometryProcessing_HashTable_insert_hkgpMeshInternals_VertexPointer(const HashItem& a_item)
{
	PositionKey key;
	key.f[0] = a_item.position[0];
	key.f[1] = a_item.position[1];
	key.f[2] = a_item.position[2];
	++count;
	uint32_t hash = (key.bits[0] * 0x402E2F4B) ^ (key.bits[1] * 0x4037BAD5) ^ (key.bits[2] * 0x728EEBF3);
	Bucket* bucket = &buckets[static_cast<int32_t>(hash % numBuckets)];
	if (bucket->size == (bucket->capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, bucket, sizeof(HashItem));
	bucket->ExpandOne() = a_item;
	return &bucket->data[bucket->size - 1];
}
}   // namespace ns_hkGeometryProcessing_HashTable_insert_hkgpMeshInternals_VertexPointer

// @f4 0x14196f610
namespace ns_hkGeometryProcessing_HashTable_insert_int_hkgpMeshInternals_VertexPointer {
extern "C" void hkArrayUtil_reserveMore(void* a, void* b, uint32_t c);
extern "C" float hkContainerHeapAllocator_s_alloc;

struct Cls {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
};

struct Entry {
    uint64_t unk00;
    uint64_t unk08;
};

struct Bucket {
    Entry* data;
    uint32_t count;
    uint32_t flags;
};

extern "C" Entry* hkGeometryProcessing_HashTable_insert_int_hkgpMeshInternals_VertexPointer(Cls* self, uint32_t key, Entry* value)
{
    ++self->unk10;
    uint32_t idx = key % self->unk08;
    int64_t off = static_cast<int64_t>(static_cast<int32_t>(idx)) * 16;
    Bucket* bucket = reinterpret_cast<Bucket*>(
        static_cast<uint8_t*>(self->unk00) + off);
    uint32_t masked = bucket->flags & 0x3FFFFFFF;
    if (bucket->count == masked) {
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, bucket, 0x10);
    }
    int32_t n = static_cast<int32_t>(bucket->count);
    Entry* slot = reinterpret_cast<Entry*>(
        reinterpret_cast<uint8_t*>(bucket->data) + static_cast<int64_t>(n) * 16);
    bucket->count = static_cast<uint32_t>(n + 1);
    slot->unk00 = value->unk00;
    slot->unk08 = value->unk08;
    int32_t last = static_cast<int32_t>(bucket->count) - 1;
    return reinterpret_cast<Entry*>(
        reinterpret_cast<uint8_t*>(bucket->data) + static_cast<int64_t>(last) * 16);
}
}   // namespace ns_hkGeometryProcessing_HashTable_insert_int_hkgpMeshInternals_VertexPointer

// @f4 0x14196f6f0
namespace ns_hkgpTriangulatorType_insertEdge_hkgpMesh {
struct Arg3;
struct Arg2;

struct Arg3
{
	char pad00[0x10];
	unsigned int u10;
	unsigned int u14;
};

struct Arg2
{
	char pad00[0x10];
	unsigned int u10;
	unsigned int u14;
};

void hkgpTriangulatorType_insertEdge_hkgpMesh_3(unsigned __int64, unsigned __int64, unsigned int, unsigned int, unsigned int, unsigned int, unsigned char, unsigned __int64);

unsigned __int64 hkgpTriangulatorType_insertEdge_hkgpMesh(unsigned __int64 auiArg0, unsigned __int64 auiArg1, Arg2* apArg2, Arg3* apArg3, unsigned char auiArg4, unsigned __int64 auiArg5)
{
	hkgpTriangulatorType_insertEdge_hkgpMesh_3(auiArg0, auiArg1, apArg2->u10, apArg2->u14, apArg3->u10, apArg3->u14, (unsigned char)((unsigned char)auiArg4), auiArg5);
	return auiArg1;
}
}   // namespace ns_hkgpTriangulatorType_insertEdge_hkgpMesh

// @f4 0x14196f740
namespace ns_hkgpTriangulatorType_insertEdge_hkgpMesh_2 {
struct QueryResult;
struct QueryOptions;

struct GridPosition
{
    struct Coordinates
    {
        int32_t x;
        int32_t y;
    };

    static const size_t CoordinatesOffset = 0x10;

    const Coordinates& GetCoordinates() const
    {
        const char* storage = reinterpret_cast<const char*>(this);
        return *reinterpret_cast<const Coordinates*>(storage + CoordinatesOffset);
    }
};

struct GridQuery
{
    QueryResult* hkgpTriangulatorType_insertEdge_hkgpMesh_2(QueryResult* result, const GridPosition* start,
                              const GridPosition* destination, bool allowPartial,
                              const QueryOptions* options);
};

void hkgpTriangulatorType_insertEdge_hkgpMesh_3(GridQuery* query, QueryResult* result, int32_t startX, int32_t startY,
                   int32_t destinationX, int32_t destinationY, bool allowPartial,
                   const QueryOptions* options);

QueryResult* GridQuery::hkgpTriangulatorType_insertEdge_hkgpMesh_2(QueryResult* result, const GridPosition* start,
                                     const GridPosition* destination, bool allowPartial,
                                     const QueryOptions* options)
{
    hkgpTriangulatorType_insertEdge_hkgpMesh_3(this, result, start->GetCoordinates().x, start->GetCoordinates().y,
                  destination->GetCoordinates().x, destination->GetCoordinates().y,
                  allowPartial, options);
    return result;
}
}   // namespace ns_hkgpTriangulatorType_insertEdge_hkgpMesh_2

// @f4 0x141970d20
namespace ns_hkgpTriangulatorType_insertVertex_hkgpMesh {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    int m10; // +0x10
    int m14; // +0x14
};

void hkgpTriangulatorType_insertVertex_hkgpMesh_2(void*, void*, int, int, unsigned char, void*, unsigned char);
void hkgpTriangulatorType_locateVertex(void*, void*, int, int);

void* hkgpTriangulatorType_insertVertex_hkgpMesh(void* apArg1, void* apArg2, Object* apArg3, unsigned char apArg4)
{
    unsigned char tmp[32];
    int value2 = apArg3->m10;
    int value = apArg3->m14;
    hkgpTriangulatorType_locateVertex(apArg1, tmp, apArg3->m10, apArg3->m14);
    hkgpTriangulatorType_insertVertex_hkgpMesh_2(apArg1, apArg2, value2, value, apArg4, tmp, 0);
    return apArg2;
}
}   // namespace ns_hkgpTriangulatorType_insertVertex_hkgpMesh

// @f4 0x141970da0
namespace ns_hkgpTriangulatorType_insertVertex_int_int_bool {
// The scratch block the first helper fills.  src: reasoned name
struct TempBlock
{
    uint8_t m_auField[0x20];
};

extern "C" void hkgpTriangulatorType_locateVertex(void* self, TempBlock* pTemp);
extern "C" void hkgpTriangulatorType_insertVertex_hkgpMesh_2(void* self, void* pArg2, uint32_t uiArg3, uint32_t uiArg4,
                              uint8_t ucArg5, TempBlock* pTemp, uint8_t ucArg7);

// Prepares the scratch block and forwards the request.  src: reasoned name
void* hkgpTriangulatorType_insertVertex_int_int_bool(void* self, void* pArg2, uint32_t uiArg3, uint32_t uiArg4, uint8_t ucArg5)
{
    TempBlock temp;
    hkgpTriangulatorType_locateVertex(self, &temp);
    hkgpTriangulatorType_insertVertex_hkgpMesh_2(self, pArg2, uiArg3, uiArg4, ucArg5, &temp, 0);

    return pArg2;
}
}   // namespace ns_hkgpTriangulatorType_insertVertex_int_int_bool

// @f4 0x141973630
namespace ns_hkgpTopology_Edge_master {
// src: PC_PDB_2019 0x141973630

struct Vertex
{
    char pad00[0x10];
    int m_x;   // 0x10
    int m_y;   // 0x14

    int compare(const Vertex& other) const
    {
        if (m_x < other.m_x) return -1;
        if (m_x > other.m_x) return 1;
        if (m_y < other.m_y) return -1;
        if (m_y > other.m_y) return 1;
        return 0;
    }
};

struct Triangle
{
    char pad00[0x10];
    Vertex* m_vertices[3];   // 0x10
    uintptr_t m_links[3];              // 0x28

    Vertex* vertex(int i) const { return m_vertices[i]; }
    unsigned ip1mod3(unsigned i) const { return (0x09 >> (i << 1)) & 3; }
    uintptr_t link(int i) const { return m_links[i]; }
};

struct Edge
{
    Triangle* m_triangle;   // 0x00
    int m_index;                      // 0x08

    Edge(Triangle* t, int i) : m_triangle(t), m_index(i) {}
    Edge(uintptr_t uid) : m_triangle(nullptr), m_index(0)
    {
        m_index = (int)(uid & 3);
        uintptr_t cleared = uid & ~(uintptr_t)3;
        m_triangle = *(Triangle**)&cleared;
    }

    Triangle* triangle() const { return m_triangle; }
    bool isValid() const { return triangle() != nullptr; }
    Edge link() const { return Edge(m_triangle->link(m_index)); }
    Vertex& start() const { return *m_triangle->vertex(m_index); }
    Vertex& end() const { return *m_triangle->vertex((int)m_triangle->ip1mod3((unsigned)m_index)); }
    bool isNaked() const { return !link().isValid(); }
    bool isOrdered() const
    {
        int c = start().compare(end());
        if (c < 0) return true;
        if (c > 0) return false;
        return true;
    }
    bool isMaster() const { return isOrdered() || isNaked(); }

    Edge master() const;
};

Edge Edge::master() const
{
    if (isMaster()) return Edge(m_triangle, m_index);
    return link();
}
}   // namespace ns_hkgpTopology_Edge_master

// @f4 0x1419737f0
namespace ns_hkgpTriangulatorType_newTriangleNoRoot {
// Layouts this function needs; include/ does not declare these types yet. Field names are
// offsets, not meanings: this function only writes the fields named here.

struct Owner {
    char unknown_00[0x38];
    char field_38;   // the sub-object the called function takes; only its address is used here
};

// The record the called function returns. The entry is dropped when it returns null.
#pragma pack(push, 1)
struct EntryNode {
    char unknown_00[0x10];
    void* field_10;
    void* field_18;
    void* field_20;
    char unknown_28[0x1a];
    unsigned short field_42;
    unsigned short field_44;
};
#pragma pack(pop)

extern EntryNode* hkgpAbstractMeshDefinitions_List_allocate_hkgpMesh(void* container, void* value10, void* value18, void* value20);

void hkgpTriangulatorType_newTriangleNoRoot(Owner* self, void* value10, void* value18, void* value20)
{
    EntryNode* node = hkgpAbstractMeshDefinitions_List_allocate_hkgpMesh(&self->field_38, value10, value18, value20);

    if (node != 0) {
        node->field_10 = value10;
        node->field_18 = value18;
        node->field_42 = 0;
        node->field_44 = 0;
        node->field_20 = value20;
    }
}
}   // namespace ns_hkgpTriangulatorType_newTriangleNoRoot

// @f4 0x141973840
namespace ns_hkgpTriangulatorType_newVertex {
struct hkContainerHeapAllocator;
struct hkgpTriangulatorBase;
struct hkgpTriangulatorBase__TriangleBase;
struct hkgpTriangulatorBase__DefaultEdgeData_hkContainerHeapAllocator_;
struct hkgpTriangulatorBase__SparseEdgeDataPolicy_hkgpTriangulatorBase__DefaultEdgeData_hkContainerHeapAllocator__hkContainerHeapAllocator_;

template <typename A, typename V, typename T, typename E, typename P, int I, int J, int K, int L>
struct hkgpTriangulatorType;

struct hkgpTriangulatorBase__VertexBase
{
    unsigned char pad00[0x10];
    int x;
    int y;
    unsigned __int64 flags;
};

typedef hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase__VertexBase, hkgpTriangulatorBase__TriangleBase, hkgpTriangulatorBase__DefaultEdgeData_hkContainerHeapAllocator_, hkgpTriangulatorBase__SparseEdgeDataPolicy_hkgpTriangulatorBase__DefaultEdgeData_hkContainerHeapAllocator__hkContainerHeapAllocator_, -1, 4, 15, 0> Triangulator;

struct TriangulatorVertex
{
    unsigned char pad00[0x10];
    int x;
    int y;
    unsigned __int64 flags;
};

struct VertexList
{
    unsigned char pad00[0x20];
};

extern "C" TriangulatorVertex* hkgpAbstractMeshDefinitions_List_allocate_hkgpMesh_3(VertexList* list);

template <>
struct hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase__VertexBase, hkgpTriangulatorBase__TriangleBase, hkgpTriangulatorBase__DefaultEdgeData_hkContainerHeapAllocator_, hkgpTriangulatorBase__SparseEdgeDataPolicy_hkgpTriangulatorBase__DefaultEdgeData_hkContainerHeapAllocator__hkContainerHeapAllocator_, -1, 4, 15, 0>
{
    typedef TriangulatorVertex Vertex;

    Vertex* newVertex(int x, int y, unsigned int constraint);
};

// src: PC_PDB_2019 0x141973840
Triangulator::Vertex* Triangulator::newVertex(int x, int y, unsigned int constraint)
{
    Vertex* vertex = hkgpAbstractMeshDefinitions_List_allocate_hkgpMesh_3((VertexList*)((unsigned char*)this + 0x20));
    if (vertex)
    {
        unsigned int value = constraint;
        vertex->x = x;
        vertex->y = y;
        unsigned int low = value & 1;
        unsigned __int64 wide = low;
        unsigned __int64 shifted = wide;
        unsigned __int64 masked = wide;
        shifted >>= 2;
        masked &= 3;
        shifted = ~shifted;
        shifted <<= 2;
        vertex->flags = masked | shifted;
    }
    return vertex;
}
}   // namespace ns_hkgpTriangulatorType_newVertex

// @f4 0x141973b90
namespace ns_hkgpTriangulatorType_notInCircle {
// src: Havok 2014 SDK Common/Internal/GeometryProcessing/Triangulator/hkgpTriangulator.inl:169-182 (notInCircle); minimal class shell, names per PDB
struct hkContainerHeapAllocator;
template<class T0, class T1, class T2, class T3, class T4, int V5, int V6, int V7, int V8> class hkgpTriangulatorType;
class hkgpTriangulatorBase
{
public:
    struct TriangleBase { };
    struct VertexBase { };
    template<class T0> struct DefaultEdgeData { };
    template<class T0, class T1> struct SparseEdgeDataPolicy { };
};
template<> class hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkContainerHeapAllocator>,-1,4,15,0>
{
public:
    static unsigned int notInCircle(int ax, int ay, int bx, int by, int cx, int cy, int dx, int dy);
};
typedef hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkContainerHeapAllocator>,-1,4,15,0> hkgpTri;

unsigned int hkgpTri::notInCircle(int ax, int ay, int bx, int by, int cx, int cy, int dx, int dy)
{
    ax -= dx; ay -= dy;
    bx -= dx; by -= dy;
    cx -= dx; cy -= dy;
    const __int64 d0 = (__int64)(ax * by - bx * ay);
    const __int64 d1 = (__int64)(bx * cy - cx * by);
    const __int64 d2 = (__int64)(cx * ay - ax * cy);
    const __int64 l0 = (__int64)(ax * ax + ay * ay);
    const __int64 l1 = (__int64)(bx * bx + by * by);
    const __int64 l2 = (__int64)(cx * cx + cy * cy);
    return (unsigned int)(((l0 * d1 + l1 * d2 + l2 * d0) * (__int64)(-1)) >= 0);
}
}   // namespace ns_hkgpTriangulatorType_notInCircle
