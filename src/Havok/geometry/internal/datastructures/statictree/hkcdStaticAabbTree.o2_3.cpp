// Functions of Havok/geometry/internal/datastructures/statictree/hkcdStaticAabbTree in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141f401e0
namespace ns_hkcdTreeQueries_rayCast_hkcdStaticAabbTree {
extern DWORD hkMemoryRouter_s_memoryRouter;

struct SimdFloat {
    float v[4];
};

struct RayData {
    SimdFloat origin;
    SimdFloat direction;
    SimdFloat extra;
};

struct LifoAllocator {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t unk14[4];
    uint8_t* stackTop;
    uint8_t* stackEnd;
    void* lastBlock;
};

void* hkLifoAllocator_allocateFromNewSlab(LifoAllocator* allocator, int32_t size);
void hkLifoAllocator_slowBlockFree(LifoAllocator* allocator, void* ptr, int32_t size);

struct QueryStack {
    void* base;
    uint32_t count;
    int32_t flags;
    void* current;
    int32_t capacity;
};

struct WrappedQuery {
    void* callback;
    uint8_t unk08[8];
    RayData ray;
    int32_t result;
};

void hkcdTreeQueries_unary_hkcdStaticAabbTree_4(void* tree, QueryStack* stack, WrappedQuery* query);

struct VTable {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void (*unk20)(void* self, void* buffer, int32_t byteCount);
};

struct HitProcessor {
    VTable* vtable;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

SimdFloat* hkcdTreeQueries_rayCast(SimdFloat* output, void* tree,
                                   const RayData* ray, void* callback)
{
    QueryStack stack;
    WrappedQuery query;

    query.callback = callback;
    query.result = -1;
    stack.flags = 0x80000000;
    _mm_store_ps(query.ray.origin.v, _mm_load_ps(ray->origin.v));
    _mm_store_ps(query.ray.direction.v, _mm_load_ps(ray->direction.v));
    stack.base = 0;
    stack.count = 0;
    stack.capacity = 0x40;
    _mm_store_ps(query.ray.extra.v, _mm_load_ps(ray->extra.v));

    LifoAllocator* allocator =
        (LifoAllocator*)TlsGetValue((*reinterpret_cast<uint32_t*>(&hkMemoryRouter_s_memoryRouter)));
    uint8_t* top = allocator->stackTop;
    uint8_t* newTop = top + 0xc00;
    if (allocator->slabSize < 0xc00 || newTop > allocator->stackEnd)
        top = (uint8_t*)hkLifoAllocator_allocateFromNewSlab(allocator, 0xc00);
    else
        allocator->stackTop = newTop;
    stack.base = top;
    stack.current = top;
    stack.flags = 0x80000040;

    hkcdTreeQueries_unary_hkcdStaticAabbTree_4(tree, &stack, &query);

    uint32_t count = stack.count;
    void* current = stack.current;
    if (current == stack.base)
        count = 0;
    stack.count = count;

    int32_t freeSize = (stack.capacity * 48 + 127) & ~127;
    LifoAllocator* allocator2 =
        (LifoAllocator*)TlsGetValue((*reinterpret_cast<uint32_t*>(&hkMemoryRouter_s_memoryRouter)));
    int32_t alignedSize = (freeSize + 15) & ~15;
    if (freeSize <= allocator2->slabSize &&
        (uint8_t*)current + alignedSize == allocator2->stackTop &&
        allocator2->lastBlock != current)
        allocator2->stackTop = (uint8_t*)current;
    else
        hkLifoAllocator_slowBlockFree(allocator2, current, alignedSize);

    int32_t flags = stack.flags;
    stack.count = 0;
    if (flags >= 0) {
        int32_t index = flags & 0x3fffffff;
        (*reinterpret_cast<HitProcessor*>(&hkContainerHeapAllocator_s_alloc)).vtable->unk20(reinterpret_cast<HitProcessor*>(&hkContainerHeapAllocator_s_alloc), stack.base, index * 48);
    }

    __m128 d = _mm_load_ps(query.ray.direction.v);
    _mm_store_ps(output->v, _mm_shuffle_ps(d, d, _MM_SHUFFLE(3, 3, 3, 3)));
    return output;
}
}   // namespace ns_hkcdTreeQueries_rayCast_hkcdStaticAabbTree

// @f4 0x141f40360
namespace ns_hkcdTreeQueries_rayCast_hkcdStaticAabbTree_2 {
namespace hkcdStaticTree { class DefaultTreeStorage6; }
namespace hkcdAabbTreeQueries { class RaycastCollector; }
namespace hkcdTreeQueriesStacks { struct Dynamic; }

struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

template <class Tree>
struct WrappedRaycastQuery
{
    hkcdAabbTreeQueries::RaycastCollector* m_collector;
    unsigned int m_hasHit;
};

template <class Stack, int Capacity, int Flags>
struct hkcdTreeQueries
{
    template <class Tree, class Query>
    static hkSimdFloat32 rayCast(const Tree& tree, const hkcdRay& ray, Query& query);

    template <class Tree, class Query>
    static hkSimdFloat32 rayCast(const Tree& tree, const hkVector4f& from, const hkVector4f& to, Query& query,
                                 const hkSimdFloat32& fraction);
};

// src: PC_PDB_2019 0x141f40360
template <class Stack, int Capacity, int Flags>
template <class Tree, class Query>
hkSimdFloat32 hkcdTreeQueries<Stack, Capacity, Flags>::rayCast(const Tree& tree, const hkVector4f& from,
                                                               const hkVector4f& to, Query& query,
                                                               const hkSimdFloat32& fraction)
{
    hkcdRay ray;
    hkVector4f direction;
    direction.setSub(to, from);
    direction.setW(fraction);
    direction.zeroIfTrue(direction.equalZero());
    hkVector4f inverse;
    inverse.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(direction);
    inverse.setInt24W(direction.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
    ray.m_origin = from;
    ray.m_direction = direction;
    ray.m_invDirection = inverse;
    return rayCast(tree, ray, query);
}

template hkSimdFloat32 hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::rayCast<
    hkcdStaticTree::DefaultTreeStorage6, WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> >(
    const hkcdStaticTree::DefaultTreeStorage6&, const hkVector4f&, const hkVector4f&,
    WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6>&, const hkSimdFloat32&);
}   // namespace ns_hkcdTreeQueries_rayCast_hkcdStaticAabbTree_2

// @f4 0x141f40450
namespace ns_hkcdTreeQueries_sphereCast_hkcdStaticAabbTree {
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
void __fastcall hkcdTreeQueries_unary_hkcdStaticAabbTree_5(const void* tree, void* stack, void* wrapper);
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

struct hkSimdFloat32 {
    __m128 m_real;
};

struct Wrapper {
    void* collector;
    uint64_t pad08;
    Ray ray;
    __m128 v3;
    uint32_t pad50;
};

// Allocates a LIFO-backed traversal stack and runs a ray cast tree query.
// src: reasoned name
hkSimdFloat32 hkcdTreeQueries_rayCast(const void* tree, const Ray& ray, const __m128& v3, void* collector) {
    Wrapper w;
    w.collector = collector;
    w.ray = ray;
    w.v3 = v3;
    w.pad50 = 0xffffffffu;
    {
        hkLocalArray stack(0x40);
        hkcdTreeQueries_unary_hkcdStaticAabbTree_5(tree, &stack, &w);
    }
    hkSimdFloat32 res;
    res.m_real = _mm_shuffle_ps(w.ray.v1, w.ray.v1, _MM_SHUFFLE(3, 3, 3, 3));
    return res;
}
}   // namespace ns_hkcdTreeQueries_sphereCast_hkcdStaticAabbTree

// @f4 0x141f405e0
namespace ns_hkcdTreeQueries_unary_hkcdStaticAabbTree {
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

extern "C" void hkcdTreeQueries_unary_hkcdStaticAabbTree(const void* tree, DynamicStack& stack, void* query);

// src: PC_PDB_2019 0x141f405e0
void unary(const void* tree, void* query) {
    DynamicStack stack(64);
    hkcdTreeQueries_unary_hkcdStaticAabbTree(tree, stack, query);
}
}   // namespace ns_hkcdTreeQueries_unary_hkcdStaticAabbTree

// @f4 0x141f40710
namespace ns_hkcdTreeQueries_unary_hkcdStaticAabbTree_2 {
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

extern "C" void hkcdTreeQueries_unary_hkcdStaticAabbTree_2(const void* tree, DynamicStack& stack, void* query);

// src: PC_PDB_2019 0x141f40710
void unary(const void* tree, void* query) {
    DynamicStack stack(64);
    hkcdTreeQueries_unary_hkcdStaticAabbTree_2(tree, stack, query);
}
}   // namespace ns_hkcdTreeQueries_unary_hkcdStaticAabbTree_2

// @f4 0x141f40840
namespace ns_hkcdTreeQueries_unary_hkcdStaticAabbTree_3 {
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

extern "C" void hkcdTreeQueries_unary_hkcdStaticAabbTree_3(const void* tree, DynamicStack& stack, void* query);

// src: PC_PDB_2019 0x141f40840
void unary(const void* tree, void* query) {
    DynamicStack stack(64);
    hkcdTreeQueries_unary_hkcdStaticAabbTree_3(tree, stack, query);
}
}   // namespace ns_hkcdTreeQueries_unary_hkcdStaticAabbTree_3
