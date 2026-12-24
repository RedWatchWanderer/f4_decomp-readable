// Functions of Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpCompressedMeshShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>
#include <atomic>

// @f4 0x1415853f0
namespace ns_hkcdTreeQueries_aabbCastExternal_hknpCompressedMeshShape {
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
void __fastcall hkcdTreeQueries_unary_hknpCompressedMeshShape_11(const void* tree, void* stack, void* wrapper);
}

struct Elem {
    uint8_t raw[48];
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

struct Ray {
    __m128 v0;
    __m128 v1;
    __m128 v2;
};

struct Wrapper {
    void* collector;
    uint64_t pad08;
    Ray ray;
    __m128 halfExtents;
    uint32_t pad50;
};

// Allocates a LIFO-backed traversal stack and runs an AABB cast tree query.
// src: PC_PDB_2019 0x1415853f0
void hkcdTreeQueries_aabbCast(const void* tree, const Ray& ray, const __m128& halfExtents, void* collector) {
    Wrapper w;
    w.collector = collector;
    w.ray = ray;
    w.halfExtents = halfExtents;
    hkLocalArray stack(0x40);
    hkcdTreeQueries_unary_hknpCompressedMeshShape_11(tree, &stack, &w);
}
}   // namespace ns_hkcdTreeQueries_aabbCastExternal_hknpCompressedMeshShape

// @f4 0x141585550
namespace ns_hkcdTreeQueries_aabbOverlapsNearMiss_hknpCompressedMeshShape {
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

struct Slot { uint8_t data[48]; };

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
    __forceinline void set(__m128 a, __m128 b) { min = a; max = b; }
};

struct AabbNearMissWrap {
    void* query;
    uint64_t unk08;
    hkAabb aabb;
    hkAabb nearMiss;
};

extern "C" void hkcdTreeQueries_unary_hknpCompressedMeshShape_12(const void* tree, DynamicStack& stack, AabbNearMissWrap& wrap);

// src: PC_PDB_2019 0x141585550
void aabbOverlapsNearMiss(const void* tree, const hkAabb& aabb, void* query, hkAabb& nearMissOut) {
    AabbNearMissWrap wrap;
    wrap.query = query;
    wrap.aabb = aabb;
    wrap.nearMiss = nearMissOut;
    {
        DynamicStack stack(64);
        hkcdTreeQueries_unary_hknpCompressedMeshShape_12(tree, stack, wrap);
    }
    nearMissOut.set(wrap.nearMiss.min, wrap.nearMiss.max);
}
}   // namespace ns_hkcdTreeQueries_aabbOverlapsNearMiss_hknpCompressedMeshShape

// @f4 0x1415856d0
namespace ns_hkcdTreeQueries_aabbOverlapsNearMiss_hknpCompressedMeshShape_2 {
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

struct Slot { uint8_t data[48]; };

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
    __forceinline void set(__m128 a, __m128 b) { min = a; max = b; }
};

struct AabbNearMissWrap {
    void* query;
    uint64_t unk08;
    hkAabb aabb;
    hkAabb nearMiss;
};

extern "C" void hkcdTreeQueries_unary_hknpCompressedMeshShape_13(const void* tree, DynamicStack& stack, AabbNearMissWrap& wrap);

// src: PC_PDB_2019 0x1415856d0
void aabbOverlapsNearMiss(const void* tree, const hkAabb& aabb, void* query, hkAabb& nearMissOut) {
    AabbNearMissWrap wrap;
    wrap.query = query;
    wrap.aabb = aabb;
    wrap.nearMiss = nearMissOut;
    {
        DynamicStack stack(64);
        hkcdTreeQueries_unary_hknpCompressedMeshShape_13(tree, stack, wrap);
    }
    nearMissOut.set(wrap.nearMiss.min, wrap.nearMiss.max);
}
}   // namespace ns_hkcdTreeQueries_aabbOverlapsNearMiss_hknpCompressedMeshShape_2

// @f4 0x141585850
namespace ns_hkcdTreeQueries_aabbOverlapsNoEarlyExit_hknpCompressedMeshShape {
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

struct Slot { uint8_t data[48]; };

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

struct AabbWrap {
    void* query;
    uint64_t unk08;
    hkAabb aabb;
};

extern "C" void hkcdTreeQueries_unary_hknpCompressedMeshShape_14(const void* tree, DynamicStack& stack, AabbWrap& wrap);

// src: PC_PDB_2019 0x141585850
void aabbOverlaps(const void* tree, const hkAabb& aabb, void* query) {
    AabbWrap wrap;
    wrap.query = query;
    wrap.aabb = aabb;
    DynamicStack stack(64);
    hkcdTreeQueries_unary_hknpCompressedMeshShape_14(tree, stack, wrap);
}
}   // namespace ns_hkcdTreeQueries_aabbOverlapsNoEarlyExit_hknpCompressedMeshShape

// @f4 0x141585990
namespace ns_hkcdTreeQueries_aabbOverlapsNoEarlyExit_hknpCompressedMeshShape_2 {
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

struct Slot { uint8_t data[48]; };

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

struct AabbWrap {
    void* query;
    uint64_t unk08;
    hkAabb aabb;
};

extern "C" void hkcdTreeQueries_unary_hknpCompressedMeshShape_15(const void* tree, DynamicStack& stack, AabbWrap& wrap);

// src: PC_PDB_2019 0x141585990
void aabbOverlaps(const void* tree, const hkAabb& aabb, void* query) {
    AabbWrap wrap;
    wrap.query = query;
    wrap.aabb = aabb;
    DynamicStack stack(64);
    hkcdTreeQueries_unary_hknpCompressedMeshShape_15(tree, stack, wrap);
}
}   // namespace ns_hkcdTreeQueries_aabbOverlapsNoEarlyExit_hknpCompressedMeshShape_2

// @f4 0x1415ab9d0
namespace ns_hknpCompressedMeshShapeInternals_GetClosestPointsToConvexQueryUnscaled_processLeaf {
extern const __m128 g_vectorfConstants_2_m128_f32_0;  // lower bound for the early-out distance

class hkAabb;

class hkSimdFloat32
{
public:
	__m128 m_real;
};

namespace hkcdStaticTree
{
	class DynamicStorage4;

	template <class Storage>
	class Tree
	{
	public:
		struct NodeContext
		{
			uint8_t unk00[0x30];
			const uint8_t* m_node;  // 30
		};
	};
}

namespace hknpCompressedMeshShapeInternals
{
	struct QueryCollector
	{
		uint8_t unk00[0x10];
		hkSimdFloat32 m_earlyOutHitFraction;  // 10
	};

	class GetClosestPointsToConvexQueryBase
	{
	public:
		unsigned processLeaf(int key);

		uint8_t unk000[0x128];
		QueryCollector* m_collector;  // 128
	};

	class GetClosestPointsToConvexQueryUnscaled : public GetClosestPointsToConvexQueryBase
	{
	public:
		template <class T> unsigned processLeaf(const T& leaf, const hkAabb&, hkSimdFloat32& distanceSquaredOut);
	};

	// src: PC_PDB_2019 0x1415ab9d0
	template <>
	unsigned GetClosestPointsToConvexQueryUnscaled::processLeaf<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext>(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext& leaf, const hkAabb&, hkSimdFloat32& distanceSquaredOut)
	{
		const unsigned result = GetClosestPointsToConvexQueryBase::processLeaf(leaf.m_node[3] >> 1);
		const __m128 d = _mm_max_ps(g_vectorfConstants_2_m128_f32_0, m_collector->m_earlyOutHitFraction.m_real);
		distanceSquaredOut.m_real = _mm_mul_ps(d, d);
		return result;
	}
}
}   // namespace ns_hknpCompressedMeshShapeInternals_GetClosestPointsToConvexQueryUnscaled_processLeaf

// @f4 0x1415c2b10
namespace ns_hkcdTreeQueries_rayCastExternal_hknpCompressedMeshShape {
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
void __fastcall hkcdTreeQueries_unary_hknpCompressedMeshShape_17(const void* tree, void* stack, void* wrapper);
}

struct Elem {
    uint8_t raw[48];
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

struct Ray {
    __m128 v0;
    __m128 v1;
    __m128 v2;
};

struct Wrapper {
    void* collector;
    uint64_t pad08;
    Ray ray;
    uint32_t pad40;
};

// Allocates a LIFO-backed traversal stack and runs a ray cast tree query.
// src: PC_PDB_2019 0x1415c2b10
void hkcdTreeQueries_rayCast(const void* tree, const Ray& ray, void* collector) {
    Wrapper w;
    w.collector = collector;
    w.ray = ray;
    w.pad40 = 0xffffffffu;
    hkLocalArray stack(0x40);
    hkcdTreeQueries_unary_hknpCompressedMeshShape_17(tree, &stack, &w);
}
}   // namespace ns_hkcdTreeQueries_rayCastExternal_hknpCompressedMeshShape

// @f4 0x1415d4320
namespace ns_hkcdTreeQueries_unary_hknpCompressedMeshShape_35 {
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

struct Slot { uint8_t data[48]; };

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

extern "C" void hkcdTreeQueries_unary_hknpCompressedMeshShape_17(const void* tree, DynamicStack& stack, void* query);

// src: PC_PDB_2019 0x1415d4320
void unary(const void* tree, void* query) {
    DynamicStack stack(64);
    hkcdTreeQueries_unary_hknpCompressedMeshShape_17(tree, stack, query);
}
}   // namespace ns_hkcdTreeQueries_unary_hknpCompressedMeshShape_35

// @f4 0x1415d4450
namespace ns_hkcdTreeQueries_unary_hknpCompressedMeshShape_36 {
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

struct Slot { uint8_t data[48]; };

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

extern "C" void hkcdTreeQueries_unary_hknpCompressedMeshShape_18(const void* tree, DynamicStack& stack, void* query);

// src: PC_PDB_2019 0x1415d4450
void unary(const void* tree, void* query) {
    DynamicStack stack(64);
    hkcdTreeQueries_unary_hknpCompressedMeshShape_18(tree, stack, query);
}
}   // namespace ns_hkcdTreeQueries_unary_hknpCompressedMeshShape_36

// @f4 0x1415d4580
namespace ns_hkcdTreeQueries_unary_hknpCompressedMeshShape_37 {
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

struct Slot { uint8_t data[48]; };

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

extern "C" void hkcdTreeQueries_unary_hknpCompressedMeshShape_19(const void* tree, DynamicStack& stack, void* query);

// src: PC_PDB_2019 0x1415d4580
void unary(const void* tree, void* query) {
    DynamicStack stack(64);
    hkcdTreeQueries_unary_hknpCompressedMeshShape_19(tree, stack, query);
}
}   // namespace ns_hkcdTreeQueries_unary_hknpCompressedMeshShape_37

// @f4 0x1415d46b0
namespace ns_hkcdTreeQueries_unary_hknpCompressedMeshShape_38 {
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

struct Slot { uint8_t data[48]; };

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

extern "C" void hkcdTreeQueries_unary_hknpCompressedMeshShape_20(const void* tree, DynamicStack& stack, void* query);

// src: PC_PDB_2019 0x1415d46b0
void unary(const void* tree, void* query) {
    DynamicStack stack(64);
    hkcdTreeQueries_unary_hknpCompressedMeshShape_20(tree, stack, query);
}
}   // namespace ns_hkcdTreeQueries_unary_hknpCompressedMeshShape_38

// @f4 0x1415d47e0
namespace ns_hkcdTreeQueries_unary_hknpCompressedMeshShape_39 {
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

struct Slot { uint8_t data[48]; };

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

extern "C" void hkcdTreeQueries_unary_hknpCompressedMeshShape_21(const void* tree, DynamicStack& stack, void* query);

// src: PC_PDB_2019 0x1415d47e0
void unary(const void* tree, void* query) {
    DynamicStack stack(64);
    hkcdTreeQueries_unary_hknpCompressedMeshShape_21(tree, stack, query);
}
}   // namespace ns_hkcdTreeQueries_unary_hknpCompressedMeshShape_39

// @f4 0x1415d4910
namespace ns_hkcdTreeQueries_unary_hknpCompressedMeshShape_40 {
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

struct Slot { uint8_t data[48]; };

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

extern "C" void hkcdTreeQueries_unary_hknpCompressedMeshShape_22(const void* tree, DynamicStack& stack, void* query);

// src: PC_PDB_2019 0x1415d4910
void unary(const void* tree, void* query) {
    DynamicStack stack(64);
    hkcdTreeQueries_unary_hknpCompressedMeshShape_22(tree, stack, query);
}
}   // namespace ns_hkcdTreeQueries_unary_hknpCompressedMeshShape_40

// @f4 0x1415d4a40
namespace ns_hkcdTreeQueries_unary_hknpCompressedMeshShape_41 {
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

struct Slot { uint8_t data[48]; };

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

extern "C" void hkcdTreeQueries_unary_hknpCompressedMeshShape_23(const void* tree, DynamicStack& stack, void* query);

// src: PC_PDB_2019 0x1415d4a40
void unary(const void* tree, void* query) {
    DynamicStack stack(64);
    hkcdTreeQueries_unary_hknpCompressedMeshShape_23(tree, stack, query);
}
}   // namespace ns_hkcdTreeQueries_unary_hknpCompressedMeshShape_41

// @f4 0x1415d4b70
namespace ns_hkcdTreeQueries_unary_hknpCompressedMeshShape_42 {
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

struct Slot { uint8_t data[48]; };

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

extern "C" void hkcdTreeQueries_unary_hknpCompressedMeshShape_24(const void* tree, DynamicStack& stack, void* query);

// src: PC_PDB_2019 0x1415d4b70
void unary(const void* tree, void* query) {
    DynamicStack stack(64);
    hkcdTreeQueries_unary_hknpCompressedMeshShape_24(tree, stack, query);
}
}   // namespace ns_hkcdTreeQueries_unary_hknpCompressedMeshShape_42

// @f4 0x1415d4ca0
namespace ns_hkcdTreeQueries_visible_hknpCompressedMeshShape {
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
void __fastcall hkcdTreeQueries_unary_hknpCompressedMeshShape_18(const void* tree, void* stack, void* wrapper);
}

struct Elem {
    uint8_t raw[48];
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

struct Ray {
    __m128 v0;
    __m128 v1;
    __m128 v2;
};

struct Wrapper {
    void* collector;
    uint64_t pad08;
    Ray ray;
    bool isVisible;
};

// Allocates a LIFO-backed traversal stack and tests ray visibility against the tree.
// src: PC_PDB_2019 0x1415d4ca0
bool hkcdTreeQueries_visible(const void* tree, const Ray& ray, void* collector) {
    Wrapper w;
    w.collector = collector;
    w.ray = ray;
    w.isVisible = true;
    {
        hkLocalArray stack(0x40);
        hkcdTreeQueries_unary_hknpCompressedMeshShape_18(tree, &stack, &w);
    }
    return w.isVisible;
}
}   // namespace ns_hkcdTreeQueries_visible_hknpCompressedMeshShape

// @f4 0x1415dec70
namespace ns_hknpCompressedMeshShapeInternals_KeyMask_calcSize {
struct Obj
{
    int hknpCompressedMeshShapeInternals_KeyMask_calcSize();
};

int Obj::hknpCompressedMeshShapeInternals_KeyMask_calcSize()
{
    return 0x20;
}
}   // namespace ns_hknpCompressedMeshShapeInternals_KeyMask_calcSize

// @f4 0x1415dec80
namespace ns_hkcdStaticTree_DynamicStorage_hkcdStaticTree_Codec3Axis4_clear {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void hkcdStaticTree_DynamicStorage_hkcdStaticTree_Codec3Axis4_clear(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace ns_hkcdStaticTree_DynamicStorage_hkcdStaticTree_Codec3Axis4_clear

// @f4 0x1415dec90
namespace ns_hkcdStaticTree_DynamicStorage_hkcdStaticTree_Codec3Axis5_clear {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void hkcdStaticTree_DynamicStorage_hkcdStaticTree_Codec3Axis5_clear(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace ns_hkcdStaticTree_DynamicStorage_hkcdStaticTree_Codec3Axis5_clear

// @f4 0x1415deca0
namespace ns_hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage4_clear {
extern const __m128 g_vectorfConstants_33_m128_f32_0;

struct VectorState_1415deca0
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    __m128 stored;
    __m128 flipped;
};

void hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage4_clear(VectorState_1415deca0* object)
{
    object->unk08 = 0;
    __m128 value = g_vectorfConstants_33_m128_f32_0;
    __m128 zero = _mm_setzero_ps();
    (&object->stored)[0] = value;
    __m128i inserted = _mm_insert_epi16(_mm_castps_si128(zero), 0x8000, 1);
    __m128 mask = _mm_castsi128_ps(_mm_shuffle_epi32(inserted, 0));
    object->flipped = _mm_xor_ps(mask, object->stored);
}
}   // namespace ns_hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage4_clear

// @f4 0x1415decd0
namespace ns_hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage5_clear {
// src: PC_PDB_2019 0x1415decd0
// Empties the compressed static tree: the node array loses its size and the domain box goes back to empty.

extern __m128 g_vectorfConstants_33_m128_f32_0;    // the largest finite value in every lane

class hkVector4f
{
public:
    __m128 m_quad;
};

class hkAabb
{
public:
    hkVector4f m_min;   // 0x00
    hkVector4f m_max;   // 0x10

    void setEmpty()
    {
        // Every corner at the largest finite value; the maximum corner is the minimum with all sign bits flipped.
        m_min.m_quad = g_vectorfConstants_33_m128_f32_0;

        __m128i signBits = _mm_setzero_si128();
        signBits = _mm_insert_epi16(signBits, 0x8000, 1);
        m_max.m_quad = _mm_xor_ps(m_min.m_quad, _mm_castsi128_ps(_mm_shuffle_epi32(signBits, 0)));
    }
};

namespace hkcdStaticTree
{
    template <typename T>
    class hkArray
    {
    public:
        T* m_data;                 // 0x00
        int m_size;                // 0x08
        int m_capacityAndFlags;    // 0x0c

        void clear() { m_size = 0; }
    };

    class DynamicStorage5
    {
    public:
        hkArray<unsigned int> m_nodes;   // 0x00

        void setEmpty() { m_nodes.clear(); }
    };

    template <typename Storage>
    class Tree : public Storage
    {
    public:
        hkAabb m_domain;   // 0x10

        void clear();
    };

    template <typename Storage>
    void Tree<Storage>::clear()
    {
        setEmpty();
        m_domain.setEmpty();
    }

    template class Tree<DynamicStorage5>;
}
}   // namespace ns_hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage5_clear

// @f4 0x1415ded00
namespace ns_hkArrayBase_short_clear {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void hkArrayBase_short_clear(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace ns_hkArrayBase_short_clear

// @f4 0x1415ded10
namespace ns_hkArrayBase_clear_hknpCompressedMeshShape {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void hkArrayBase_clear_hknpCompressedMeshShape(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace ns_hkArrayBase_clear_hknpCompressedMeshShape

// @f4 0x1415ded20
namespace ns_hkArrayBase_clear_hknpCompressedMeshShape_2 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void hkArrayBase_clear_hknpCompressedMeshShape_2(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace ns_hkArrayBase_clear_hknpCompressedMeshShape_2

// @f4 0x1415ded30
namespace ns_hkArrayBase_clear_hknpCompressedMeshShape_3 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void hkArrayBase_clear_hknpCompressedMeshShape_3(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace ns_hkArrayBase_clear_hknpCompressedMeshShape_3

// @f4 0x1415ded40
namespace ns_hkArrayBase_clear_hknpCompressedMeshShape_4 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void hkArrayBase_clear_hknpCompressedMeshShape_4(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace ns_hkArrayBase_clear_hknpCompressedMeshShape_4

// @f4 0x1415ded50
namespace ns_hkArrayBase_hkcdStaticTree_Codec3Axis4_clear {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void hkArrayBase_hkcdStaticTree_Codec3Axis4_clear(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace ns_hkArrayBase_hkcdStaticTree_Codec3Axis4_clear

// @f4 0x1415ded60
namespace ns_hkArrayBase_hkcdStaticTree_Codec3Axis5_clear {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void hkArrayBase_hkcdStaticTree_Codec3Axis5_clear(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace ns_hkArrayBase_hkcdStaticTree_Codec3Axis5_clear

// @f4 0x1415ded70
namespace ns_hkArrayBase_clear_hknpCompressedMeshShape_5 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void hkArrayBase_clear_hknpCompressedMeshShape_5(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace ns_hkArrayBase_clear_hknpCompressedMeshShape_5

// @f4 0x1415ded80
namespace ns_hkArrayBase_InternalEdgeSortingStruct_clear {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void hkArrayBase_InternalEdgeSortingStruct_clear(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace ns_hkArrayBase_InternalEdgeSortingStruct_clear

// @f4 0x1415ded90
namespace ns_hkArrayBase_hkcdStaticMeshTreeBase_Links_clear {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void hkArrayBase_hkcdStaticMeshTreeBase_Links_clear(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace ns_hkArrayBase_hkcdStaticMeshTreeBase_Links_clear

// @f4 0x1415deda0
namespace ns_hkArrayBase_hkcdSimdTree_Node_clear {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void hkArrayBase_hkcdSimdTree_Node_clear(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace ns_hkArrayBase_hkcdSimdTree_Node_clear

// @f4 0x1415dedb0
namespace ns_hkArrayBase_clear_hknpCompressedMeshShape_6 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void hkArrayBase_clear_hknpCompressedMeshShape_6(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace ns_hkArrayBase_clear_hknpCompressedMeshShape_6

// @f4 0x1415dedc0
namespace ns_hkArrayBase_hkcdStaticMeshTreeBase_Primitive_clear {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void hkArrayBase_hkcdStaticMeshTreeBase_Primitive_clear(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace ns_hkArrayBase_hkcdStaticMeshTreeBase_Primitive_clear

// @f4 0x1415dedd0
namespace ns_hkArrayBase_clear_hknpCompressedMeshShape_7 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void hkArrayBase_clear_hknpCompressedMeshShape_7(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace ns_hkArrayBase_clear_hknpCompressedMeshShape_7

// @f4 0x1415dede0
namespace ns_hkArrayBase_clear_hknpCompressedMeshShape_8 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void hkArrayBase_clear_hknpCompressedMeshShape_8(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace ns_hkArrayBase_clear_hknpCompressedMeshShape_8

// @f4 0x1415dedf0
namespace ns_hkArrayBase_hkcdStaticMeshTreeBase_Section_clear {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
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

namespace hkArrayUtil
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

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

    // Destroys the elements.
    // src: PC_PDB_2019 0x1415dedf0
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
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

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkVector4f
{
public:
    __m128 m_quad;
};

struct hkBool
{
    char m_bool;
};

class hkbEventPayload : public hkReferencedObject
{
};

class hkbEventBase
{
public:
    int                       m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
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
    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};

class hkAabb
{
public:
    hkVector4f m_min;
    hkVector4f m_max;
};

namespace hkcdStaticTree
{
    // A 4-byte compressed tree node.
    struct Codec3Axis4
    {
        unsigned char m_xyz[3];
        unsigned char m_data;
    };
}

class hkcdStaticMeshTreeBase
{
public:
    struct Section
    {
        hkArray<hkcdStaticTree::Codec3Axis4, hkContainerHeapAllocator> m_nodes;
        hkAabb                                                         m_domain;
        uint64_t                                                       unk30;
        uint64_t                                                       unk38;
        uint64_t                                                       unk40;
        uint64_t                                                       unk48;
        uint64_t                                                       unk50;
        uint64_t                                                       unk58;
    };
};

template void hkArrayBase<hkcdStaticMeshTreeBase::Section>::clear();
}   // namespace ns_hkArrayBase_hkcdStaticMeshTreeBase_Section_clear

// @f4 0x1415deee0
namespace ns_hkArrayBase_clear_hknpCompressedMeshShape_9 {
// src: PC_PDB_2019 0x1415deee0
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkContainerHeapAllocator : public hkMemoryAllocator
{
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

struct BuildEdge
{
	char m_pad[12];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clear();
};

// src: PC_PDB_2019 0x1415deee0
template <typename T>
void hkArrayBase<T>::clear()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
}

template class hkArrayBase<hkArray<BuildEdge, hkContainerHeapAllocator> >;
}   // namespace ns_hkArrayBase_clear_hknpCompressedMeshShape_9

// @f4 0x141601230
namespace ns_hkArray_reserve_hknpCompressedMeshShape {
struct HashSlot_141601230
{
    uint32_t value;
};

struct HashTable_141601230
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

extern uint64_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserve(HashSlot_141601230* slot, uint64_t* key, HashTable_141601230* table, int capacity, int mode);

HashSlot_141601230* hkArray_reserve_hknpCompressedMeshShape(HashTable_141601230* table, HashSlot_141601230* slot, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, &hkContainerHeapAllocator_s_alloc, table, capacity, 0xc);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArray_reserve_hknpCompressedMeshShape

// @f4 0x141601290
namespace ns_hkArray_InternalEdgeSortingStruct_hkContainerHeapAllocator_reserve {
struct HashSlot_141601230;
struct HashTable_141601230;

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
extern uint64_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(HashSlot_141601230*,uint64_t*,HashTable_141601230*,int,int);

HashSlot* hkArray_InternalEdgeSortingStruct_hkContainerHeapAllocator_reserve(HashTable* table, HashSlot* slot, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_141601230*)slot, (uint64_t*)&hkContainerHeapAllocator_s_alloc, (HashTable_141601230*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArray_InternalEdgeSortingStruct_hkContainerHeapAllocator_reserve

// @f4 0x1416012f0
namespace ns_hkArray_reserve_hknpCompressedMeshShape_2 {
struct HashSlot_141601230;
struct HashTable_141601230;

struct HashSlot_1416012f0
{
    uint32_t value;
};

struct HashTable_1416012f0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
extern uint64_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(HashSlot_141601230*,uint64_t*,HashTable_141601230*,int,int);

HashSlot_1416012f0* hkArray_reserve_hknpCompressedMeshShape_2(HashTable_1416012f0* table, HashSlot_1416012f0* slot, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_141601230*)slot, (uint64_t*)&hkContainerHeapAllocator_s_alloc, (HashTable_141601230*)table, capacity, 4);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArray_reserve_hknpCompressedMeshShape_2

// @f4 0x141601350
namespace ns_hkArray_reserve_hknpCompressedMeshShape_3 {
struct HashSlot_141601230;
struct HashTable_141601230;

struct HashSlot_141601350
{
    uint32_t value;
};

struct HashTable_141601350
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

extern uint64_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(HashSlot_141601230*, uint64_t*, HashTable_141601230*, int, int);

HashSlot_141601350* hkArray_reserve_hknpCompressedMeshShape_3(HashTable_141601350* table, HashSlot_141601350* slot, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(reinterpret_cast<HashSlot_141601230*>(slot), &hkContainerHeapAllocator_s_alloc, reinterpret_cast<HashTable_141601230*>(table), capacity, 0xc);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArray_reserve_hknpCompressedMeshShape_3

// @f4 0x1416013b0
namespace ns_hkArray_hkGeometry_Triangle_hkContainerHeapAllocator_reserve {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_1416013b0 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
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
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x1416013b0
template <>
hkResult hkArray<Elem, Alloc_1416013b0>::reserve(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(Alloc_1416013b0::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArray_hkGeometry_Triangle_hkContainerHeapAllocator_reserve

// @f4 0x141601430
namespace ns_hkcdStaticTree_DynamicStorage_hkcdStaticTree_Codec3Axis4_reserveNodes {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_141601430 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[4];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141601430
template <>
void hkArray<Elem, Alloc_141601430>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141601430::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkcdStaticTree_DynamicStorage_hkcdStaticTree_Codec3Axis4_reserveNodes

// @f4 0x141601490
namespace ns_hkcdStaticTree_DynamicStorage_hkcdStaticTree_Codec3Axis5_reserveNodes {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_141601490 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[5];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141601490
template <>
void hkArray<Elem, Alloc_141601490>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141601490::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkcdStaticTree_DynamicStorage_hkcdStaticTree_Codec3Axis5_reserveNodes

// @f4 0x141601650
namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_rotateRight {
namespace hkcdDynamicTree {

struct Aabb {
    __m128 m_min;
    __m128 m_max;

    void setUnion(const Aabb& a, const Aabb& b) {
        __m128 maxA = a.m_max;
        __m128 minA = a.m_min;
        __m128 maxB = b.m_max;
        __m128 minB;
        minB = b.m_min;
        __m128 minVal = _mm_min_ps((a.m_min), minB);
        m_min = minVal;
        __m128 maxVal = _mm_max_ps(maxA, maxB);
        m_min = minVal;
        m_max = maxVal;
    }
};

struct CodecRawUint64 {
    Aabb m_aabb;
    uint64_t m_parent;
    uint64_t m_children[2];

    bool isLeaf() const {
        return static_cast<uint32_t>(m_children[0]) == 0;
    }
};

struct DynamicStoragePtr {
    CodecRawUint64* m_nodes;
    int m_size;
    int m_capacityAndFlags;
    uint64_t m_firstFree;

    CodecRawUint64* getNode(uint64_t handle) {
        return &m_nodes[handle];
    }

    uint64_t getIndex(const CodecRawUint64* node) const {
        return static_cast<uint64_t>(node - m_nodes);
    }

    void setChild(uint64_t parent, int idx, uint64_t child) {
        getNode(parent)->m_children[idx] = child;
    }
};

template <class Storage>
struct Tree : public Storage {
    uint32_t m_numLeaves;
    uint32_t m_path;
    uint64_t m_root;

    void updateAabbFromChildren(uint64_t handle) {
        CodecRawUint64* n = getNode(handle);
        const CodecRawUint64* c0 = getNode(n->m_children[0]);
        const CodecRawUint64* c1 = getNode(n->m_children[1]);
        auto t1 = c0->m_aabb;
        auto t2 = c1->m_aabb;
        n->m_aabb.setUnion(t1, t2);
    }

    uint64_t rotateRight(uint64_t node);
};

// src: PC_PDB_2019 0x141601650
template <>
uint64_t Tree<DynamicStoragePtr>::rotateRight(uint64_t node) {
    CodecRawUint64* n = getNode(node);
    if (n->isLeaf()) {
        return 0;
    }

    CodecRawUint64* l = getNode(n->m_children[0]);
    if (l->isLeaf()) {
        return 0;
    }

    CodecRawUint64* lr = getNode(l->m_children[1]);
    uint64_t parent = n->m_parent;

    lr->m_parent = getIndex(n);
    n->m_children[0] = getIndex(lr);
    n->m_parent = getIndex(l);
    l->m_children[1] = getIndex(n);
    std::atomic_signal_fence(std::memory_order_seq_cst);
    l->m_parent = parent;

    updateAabbFromChildren(getIndex(n));
    updateAabbFromChildren(getIndex(l));

    if (parent != 0) {
        int childIndex = (getNode(parent)->m_children[1] == node) ? 1 : 0;
        setChild(parent, childIndex, getIndex(l));
    } else {
        m_root = getIndex(l);
    }

    return getIndex(l);
}

}
}   // namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_rotateRight

// @f4 0x141601fc0
namespace ns_hknpCompressedMeshShapeInternals_KeyMask_setShapeKeyEnabled {
struct Object
{
    uint64_t unk00;
    uint64_t unk08;
};

struct Inner
{
    uint8_t unk00[0x12];
    uint8_t bitCount;
    uint8_t unk13[0x4d];
    Object* buffer;
};

struct Context
{
    uint64_t unk00;
    Inner* inner;
};

void hkcdStaticMeshTreeBase_setKeyFilter(Object* buffer, Context* context, uint32_t field, bool flag);

void hknpCompressedMeshShapeInternals_KeyMask_setShapeKeyEnabled(Context* context, uint32_t value, bool flag)
{
    Inner* inner = context->inner;
    uint8_t shift = 32 - inner->bitCount;
    uint32_t field = (value >> shift) & ((1u << inner->bitCount) - 1);
    hkcdStaticMeshTreeBase_setKeyFilter(inner->buffer + 1, context + 1, field, flag);
}
}   // namespace ns_hknpCompressedMeshShapeInternals_KeyMask_setShapeKeyEnabled
