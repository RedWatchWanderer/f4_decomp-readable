// Functions of Havok/geometry/internal/datastructures/dynamictree/hkcdDynamicAabbTree in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141f36080
namespace ns_hkcdDynamicAabbTree_queryAabb {
// addr: 0x141f36080
// src: reasoned

typedef struct
{
    int m_enum;
} hkResult;

class hkAabb;
struct hkContainerTempAllocator;
template <typename T, typename A> class hkArray;

namespace hkcdDynamicTree { class DefaultTree48Storage; }

template <typename T>
hkResult hkcdAabbTree_queryAabbHits(const void*, const hkAabb&, hkArray<unsigned int, hkContainerTempAllocator>&);

struct Source
{
    char unk00[0x18];
    const void* tree;
};

void* hkcdDynamicAabbTree_queryAabb(Source* src, void* out, hkArray<unsigned int, hkContainerTempAllocator>& arr)
{
    const void* tree = src->tree;
    if (!tree)
    {
        *(int*)out = 1;
        return out;
    }
    hkcdAabbTree_queryAabbHits<hkcdDynamicTree::DefaultTree48Storage>(out, *reinterpret_cast<const hkAabb*>(tree), arr);
    return out;
}
}   // namespace ns_hkcdDynamicAabbTree_queryAabb

// @f4 0x141f360d0
namespace ns_hkcdDynamicAabbTree_getClosestPoint {
extern void hkcdAabbTree_getClosestPoint_hkcdDynamicTree_DefaultTree48Storage(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void hkcdDynamicAabbTree_getClosestPoint(int64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4)
{
  hkcdAabbTree_getClosestPoint_hkcdDynamicTree_DefaultTree48Storage((uint64_t)(*(uint64_t *)(argument1 + 0x18)), (uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(0), (uint64_t)(argument4));
  return;
}
}   // namespace ns_hkcdDynamicAabbTree_getClosestPoint

// @f4 0x141f361c0
namespace ns_hkcdTreeQueries_aabbOverlapsNoEarlyExit_hkcdDynamicAabbTree {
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
void __fastcall hkcdTreeQueries_unary_hkcdDynamicAabbTree(void* tree, void* stack, void* query);
}

struct Elem {
    uint8_t raw[4];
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

struct Aabb {
    __m128 min;
    __m128 max;
};
struct Query {
    void* cb;
    uint64_t pad08;
    Aabb aabb;
};

// Runs a Havok tree AABB overlap query using a LIFO-backed traversal stack.
// src: PC_PDB_2019 0x141f361c0
void TreeQuery(void* tree, const Aabb* aabb, void* cb) {
    Query q;
    q.cb = cb;
    q.aabb = *aabb;
    hkLocalArray stack(0x40);
    hkcdTreeQueries_unary_hkcdDynamicAabbTree(tree, &stack, &q);
}
}   // namespace ns_hkcdTreeQueries_aabbOverlapsNoEarlyExit_hkcdDynamicAabbTree

// @f4 0x141f36300
namespace ns_hkcdTreeQueries_aabbOverlapsWithEarlyExit_hkcdDynamicAabbTree {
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

extern "C" void hkcdTreeQueries_unary_hkcdDynamicAabbTree_2(const void* tree, DynamicStack& stack, AabbEarlyExitWrap& wrap);

// src: PC_PDB_2019 0x141f36300
void aabbOverlapsWithEarlyExit(const void* tree, const hkAabb& aabb, void* query) {
    AabbEarlyExitWrap wrap;
    wrap.query = query;
    wrap.earlyExit = 1;
    wrap.aabb = aabb;
    DynamicStack stack(64);
    hkcdTreeQueries_unary_hkcdDynamicAabbTree_2(tree, stack, wrap);
}
}   // namespace ns_hkcdTreeQueries_aabbOverlapsWithEarlyExit_hkcdDynamicAabbTree

// @f4 0x141f36450
namespace ns_hkcdTreeQueries_allPairs_hkcdDynamicAabbTree {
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
void __fastcall hkcdTreeQueries_binary_hkcdDynamicAabbTree(bool flag, void* treeA, void* treeB, void* stack, void* cb, void* a5, void* a6);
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

// Allocates a LIFO-backed traversal stack and runs a self-overlap binary dynamic tree query.
// src: PC_PDB_2019 0x141f36450
void hkcdDynamicTree_self(void* tree, void* cb) {
    void* localCb = cb;
    hkLocalArray stack(0x40);
    hkcdTreeQueries_binary_hkcdDynamicAabbTree(true, tree, tree, &stack, &localCb, 0, 0);
}
}   // namespace ns_hkcdTreeQueries_allPairs_hkcdDynamicAabbTree

// @f4 0x141f365a0
namespace ns_hkcdTreeQueries_allPairs_hkcdDynamicAabbTree_2 {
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
void __fastcall hkcdTreeQueries_binary_hkcdDynamicAabbTree(bool flag, void* treeA, void* treeB, void* stack, void* cb, void* a5, void* a6);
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

// Allocates a LIFO-backed traversal stack and runs a two-tree binary dynamic tree query.
// src: PC_PDB_2019 0x141f365a0
void hkcdDynamicTree_pair(void* treeA, void* treeB, void* cb) {
    void* localCb = cb;
    hkLocalArray stack(0x40);
    hkcdTreeQueries_binary_hkcdDynamicAabbTree(false, treeA, treeB, &stack, &localCb, 0, 0);
}
}   // namespace ns_hkcdTreeQueries_allPairs_hkcdDynamicAabbTree_2

// @f4 0x141f366f0
namespace ns_hkcdTreeQueries_binary_hkcdDynamicAabbTree {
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
void __fastcall hkcdTreeQueries_binary_hkcdDynamicAabbTree(bool flag, void* treeA, void* treeB, void* stack, void* cb, void* a5, void* a6);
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

// Allocates a LIFO-backed traversal stack and invokes the binary dynamic tree query helper.
// src: PC_PDB_2019 0x141f366f0
void hkcdDynamicTree_binary(bool flag, void* treeA, void* treeB, void* cb, void* a5, void* a6) {
    hkLocalArray stack(0x40);
    hkcdTreeQueries_binary_hkcdDynamicAabbTree(flag, treeA, treeB, &stack, cb, a5, a6);
}
}   // namespace ns_hkcdTreeQueries_binary_hkcdDynamicAabbTree
