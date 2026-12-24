// Functions of Havok/physics/internal/collide/shape/composite/mesh/extern/hknpExternMeshShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <cstdint>
#include <intrin.h>
#include <stdint.h>
#include <new>

// @f4 0x1416665c0
namespace ns_hkcdTreeQueries_aabbOverlapsNearMiss_hknpExternMeshShape {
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

extern "C" void hkcdTreeQueries_unary_hknpExternMeshShape_2(const void* tree, DynamicStack& stack, AabbNearMissWrap& wrap);

// src: PC_PDB_2019 0x1416665c0
void aabbOverlapsNearMiss(const void* tree, const hkAabb& aabb, void* query, hkAabb& nearMissOut) {
    AabbNearMissWrap wrap;
    wrap.query = query;
    wrap.aabb = aabb;
    wrap.nearMiss = nearMissOut;
    {
        DynamicStack stack(64);
        hkcdTreeQueries_unary_hknpExternMeshShape_2(tree, stack, wrap);
    }
    nearMissOut.set(wrap.nearMiss.min, wrap.nearMiss.max);
}
}   // namespace ns_hkcdTreeQueries_aabbOverlapsNearMiss_hknpExternMeshShape

// @f4 0x141666740
namespace ns_hkcdTreeQueries_aabbOverlapsNearMiss_hknpExternMeshShape_2 {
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

extern "C" void hkcdTreeQueries_unary_hknpExternMeshShape_3(const void* tree, DynamicStack& stack, AabbNearMissWrap& wrap);

// src: PC_PDB_2019 0x141666740
void aabbOverlapsNearMiss(const void* tree, const hkAabb& aabb, void* query, hkAabb& nearMissOut) {
    AabbNearMissWrap wrap;
    wrap.query = query;
    wrap.aabb = aabb;
    wrap.nearMiss = nearMissOut;
    {
        DynamicStack stack(64);
        hkcdTreeQueries_unary_hknpExternMeshShape_3(tree, stack, wrap);
    }
    nearMissOut.set(wrap.nearMiss.min, wrap.nearMiss.max);
}
}   // namespace ns_hkcdTreeQueries_aabbOverlapsNearMiss_hknpExternMeshShape_2

// @f4 0x1416668c0
namespace ns_hkcdTreeQueries_aabbOverlapsNoEarlyExit_hknpExternMeshShape {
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

extern "C" void hkcdTreeQueries_unary_hknpExternMeshShape_4(const void* tree, DynamicStack& stack, AabbWrap& wrap);

// src: PC_PDB_2019 0x1416668c0
void aabbOverlaps(const void* tree, const hkAabb& aabb, void* query) {
    AabbWrap wrap;
    wrap.query = query;
    wrap.aabb = aabb;
    DynamicStack stack(64);
    hkcdTreeQueries_unary_hknpExternMeshShape_4(tree, stack, wrap);
}
}   // namespace ns_hkcdTreeQueries_aabbOverlapsNoEarlyExit_hknpExternMeshShape

// @f4 0x141666a00
namespace ns_hkcdTreeQueries_aabbOverlapsNoEarlyExit_hknpExternMeshShape_2 {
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

extern "C" void hkcdTreeQueries_unary_hknpExternMeshShape_5(const void* tree, DynamicStack& stack, AabbWrap& wrap);

// src: PC_PDB_2019 0x141666a00
void aabbOverlaps(const void* tree, const hkAabb& aabb, void* query) {
    AabbWrap wrap;
    wrap.query = query;
    wrap.aabb = aabb;
    DynamicStack stack(64);
    hkcdTreeQueries_unary_hknpExternMeshShape_5(tree, stack, wrap);
}
}   // namespace ns_hkcdTreeQueries_aabbOverlapsNoEarlyExit_hknpExternMeshShape_2

// @f4 0x141685120
namespace ns_hkcdTreeQueries_unary_hknpExternMeshShape_5 {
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

extern "C" void hkcdTreeQueries_unary_hknpExternMeshShape_5(const void* tree, DynamicStack& stack, void* query);

// src: PC_PDB_2019 0x141685120
void unary(const void* tree, void* query) {
    DynamicStack stack(64);
    hkcdTreeQueries_unary_hknpExternMeshShape_5(tree, stack, query);
}
}   // namespace ns_hkcdTreeQueries_unary_hknpExternMeshShape_5

// @f4 0x14168d310
namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage32_ctor {
// src: PC_PDB_2019 0x14168d310

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator {
    static inline hkMemoryAllocator& get() {
        return hkContainerHeapAllocator_s_alloc;
    }
};

template <typename T>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    enum {
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    inline hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    inline void clearAndDeallocate() {
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
};

namespace hkcdDynamicTree {

    struct Codec32 {
        char pad[48];
    };

    struct DynamicStorage32 {
        hkArray<Codec32> m_nodes;
        unsigned int m_firstFree;

        inline DynamicStorage32() : m_firstFree(0) {}

        inline void clear() {
            m_nodes.clearAndDeallocate();
            m_firstFree = 0;
        }
    };

    template <typename Storage>
    struct Tree : public Storage {
        unsigned int m_numLeaves;
        unsigned int m_root;
        unsigned int m_path;
        unsigned int m_pad;

        Tree();
        inline void clear() {
            Storage::clear();
            m_path = 0;
            m_root = 0;
            m_numLeaves = 0;
        }
    };

    template <>
    Tree<DynamicStorage32>::Tree() {
        clear();
    }
}
}   // namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage32_ctor

// @f4 0x14168d400
namespace ns_hkArray_hkAabb_hkContainerTempAllocator_ctor_int {
class hkMemoryAllocator {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void* bufAlloc(int& reqNumBytesInOut);
};

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;  // hkContainerTempAllocator::s_alloc

inline hkMemoryAllocator& getAllocator()
{
    return hkContainerTempAllocator_s_alloc;
}

struct Element {
    char bytes[0x20];
};

struct Array {
    Element* m_data;   // 00
    int m_size;              // 08
    int m_capacityAndFlags;  // 0c
};

// src: PC_PDB_2019 0x14168d400 (hkArray<hkAabb,hkContainerTempAllocator>::hkArray<hkAabb,hkContainerTempAllocator>)
// An array of n elements: a buffer from the container allocator (its capacity is what the allocator gave), or empty for 0.
Array* hkArray_hkAabb_hkContainerTempAllocator_ctor(Array* array, int n)
{
    array->m_data = 0;
    array->m_size = 0;
    array->m_capacityAndFlags = 0x80000000;
    int size = n;
    Element* data = 0;
    if (n) {
        int numBytes = n * (int)sizeof(Element);
        data = (Element*)getAllocator().bufAlloc(numBytes);
        n = numBytes / (int)sizeof(Element);
    }
    array->m_size = size;
    array->m_data = data;
    array->m_capacityAndFlags = n ? n : 0x80000000;
    return array;
}
}   // namespace ns_hkArray_hkAabb_hkContainerTempAllocator_ctor_int

// @f4 0x14168d5e0
namespace ns_hknpExternMeshShapeBuildContext_ctor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    __int64 m10; // +0x10
    int m18; // +0x18
    unsigned char m1c; // +0x1c
    uint8_t pad1d[0x3];
    void* m20; // +0x20
    int m28; // +0x28
    unsigned int m2c; // +0x2c
    unsigned char m30; // +0x30
    uint8_t pad31[0x17];
    void* m48; // +0x48
    void* m50; // +0x50
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    unsigned int m14; // +0x14
};

extern unsigned char hkcdSimdTree_vftable[];
extern unsigned char hknpExternMeshShapeBuildContext_vftable[];
void hkcdSimdTree_clear(Object2*);

Object* hknpExternMeshShapeBuildContext_ctor(Object* apArg1)
{
    apArg1->m10 = 1;
    (&apArg1->m18)[0] = 0x20;
    apArg1->m8 = 0;
    apArg1->m1c = 0;
    apArg1->m20 = 0;
    apArg1->m28 = 0;
    (&apArg1->m2c)[0] = 0x80000000;
    apArg1->m0 = hknpExternMeshShapeBuildContext_vftable;
    Object2* sub = (Object2*)&apArg1->m30;
    sub->m0 = hkcdSimdTree_vftable;
    sub->m8 = 0;
    sub->m10 = 0;
    sub->m14 = 0x80000000;
    hkcdSimdTree_clear(sub);
    apArg1->m48 = 0;
    apArg1->m50 = 0;
    return apArg1;
}
}   // namespace ns_hknpExternMeshShapeBuildContext_ctor

// @f4 0x14168d6f0
namespace ns_hkcdDynamicTree_DefaultDynamicStorage_hkcdDynamicTree_CodecRawUint_dtor {
// src: PC_PDB_2019 0x1400653a0 (twin 0x14168d6f0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[6];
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
}   // namespace ns_hkcdDynamicTree_DefaultDynamicStorage_hkcdDynamicTree_CodecRawUint_dtor

// @f4 0x14168d750
namespace ns_hkcdDynamicTree_DynamicStorage_dtor_hknpExternMeshShape {
class hkContainerHeapAllocator
{
public:
    struct Allocator
    {
        virtual ~Allocator() {}
        virtual void* blockAlloc(int numBytes);
        virtual void blockFree(void* p, int numBytes);
        virtual void* bufAlloc(int& reqNumBytesInOut);
        virtual void bufFree(void* p, int numBytes);
    };
};

extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

namespace hkcdDynamicTree
{
struct AnisotropicMetric
{
};

struct CodecRawUint
{
    unsigned int bits[12];
};

template <int N, typename Metric, typename Codec>
struct DynamicStorage;

template <typename T, typename A>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <>
struct DynamicStorage<0, AnisotropicMetric, CodecRawUint> : public AnisotropicMetric
{
    ~DynamicStorage();

    hkArray<CodecRawUint, hkContainerHeapAllocator> m_nodes;
    unsigned int m_firstFree;
};
}

// src: PC_PDB_2019 0x14168d750
hkcdDynamicTree::DynamicStorage<0, hkcdDynamicTree::AnisotropicMetric, hkcdDynamicTree::CodecRawUint>::~DynamicStorage()
{
    m_nodes.m_size = 0;
    if (m_nodes.m_capacityAndFlags >= 0) {
        hkContainerHeapAllocator::Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(m_nodes.m_data, (m_nodes.m_capacityAndFlags & 0x3fffffff) * 48);
    }
    m_nodes.m_data = nullptr;
    m_nodes.m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkcdDynamicTree_DynamicStorage_dtor_hknpExternMeshShape

// @f4 0x14168d7b0
namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage32_dtor {
// src: PC_PDB_2019 0x1400653a0 (twin 0x14168d7b0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[6];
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
}   // namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage32_dtor

// @f4 0x14168d810
namespace ns_hkArray_hkcdDynamicTree_CodecRawUint_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x1400653a0 (twin 0x14168d810)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[6];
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
}   // namespace ns_hkArray_hkcdDynamicTree_CodecRawUint_hkContainerHeapAllocator_dtor

// @f4 0x14168d870
namespace ns_hkArray_dtor_hknpExternMeshShape {
// src: PC_PDB_2019 0x141572400 (twin 0x14168d870)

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
    uint32_t f10;
    uint32_t f14;
    uint32_t f18;
    uint32_t f1c;
    uint32_t f20;
    uint32_t f24;
    uint32_t f28;
    uint32_t f2c;
    uint32_t f30;
    uint32_t f34;
    uint32_t f38;
    uint32_t f3c;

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
}   // namespace ns_hkArray_dtor_hknpExternMeshShape

// @f4 0x14168d930
namespace ns_hkArray_dtor_hknpExternMeshShape_2 {
// src: PC_PDB_2019 0x14168d930
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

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

struct Elem
{
	hkArray<int, hkContainerHeapAllocator> m_nodes;
	char m_pad[8];
};

template <typename T, typename A>
class hkArrOut
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrOut();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x14168d930
template <typename T, typename A>
void hkArrOut<T, A>::clearAndDeallocate()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x14168d930
template <typename T, typename A>
hkArrOut<T, A>::~hkArrOut()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template hkArrOut<Elem, hkContainerHeapAllocator>::~hkArrOut();
}   // namespace ns_hkArray_dtor_hknpExternMeshShape_2

// @f4 0x14168d9f0
namespace ns_hkArray_hkAabb_hkContainerTempAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x14168d9f0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkAabb_hkContainerTempAllocator_dtor

// @f4 0x14168da80
namespace ns_hkInplaceArray_unsigned_int_64_hkContainerHeapAllocator_dtor {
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
void hkInplaceArray_unsigned_int_64_hkContainerHeapAllocator_dtor(ValueBuffer* buffer)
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
}   // namespace ns_hkInplaceArray_unsigned_int_64_hkContainerHeapAllocator_dtor

// @f4 0x14168dae0
namespace ns_hkcdSimdTree_BuildContext_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    void* m20; // +0x20
    int m28; // +0x28
    int m2c; // +0x2c
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

extern unsigned char hkcdSimdTree_BuildContext_vftable[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];

void hkcdSimdTree_BuildContext_dtor(Object* apArg1)
{
    apArg1->m0 = hkcdSimdTree_BuildContext_vftable;
    int value = (&apArg1->m2c)[0];
    apArg1->m28 = 0;
    if (value >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m20, (value & 0x3fffffff) * 0x10);
        apArg1->m20 = 0;
        apArg1->m2c = 0x80000000;
        return;
    }
    apArg1->m20 = 0;
    apArg1->m2c = 0x80000000;
}
}   // namespace ns_hkcdSimdTree_BuildContext_dtor

// @f4 0x14168db50
namespace ns_hkcdDynamicTree_DynamicStorage32_dtor {
// src: PC_PDB_2019 0x1400653a0 (twin 0x14168db50)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[6];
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
}   // namespace ns_hkcdDynamicTree_DynamicStorage32_dtor

// @f4 0x14168dbb0
namespace ns_hkcdDynamicTree_Tree_SAHBin_dtor_hknpExternMeshShape {
// src: PC_PDB_2019 0x140060630 (twin 0x14168dbb0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f;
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
}   // namespace ns_hkcdDynamicTree_Tree_SAHBin_dtor_hknpExternMeshShape

// @f4 0x14168dc10
namespace ns_hkcdDynamicTree_Tree_SAHTask_dtor_hknpExternMeshShape {
// src: PC_PDB_2019 0x140060630 (twin 0x14168dc10)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f;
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
}   // namespace ns_hkcdDynamicTree_Tree_SAHTask_dtor_hknpExternMeshShape

// @f4 0x14168dcf0
namespace ns_hknpExternMeshShapeData_dtor {
extern unsigned char hkBaseObject_vftable[];
extern unsigned char hkcdSimdTree_vftable[];
extern unsigned char hknpExternMeshShapeData_vftable[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];

struct Object2
{
    virtual void vf0(int);
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

struct hkBaseObject
{
    void* vftable;

    void destroyBase()
    {
        ((void**)this)[0] = hkBaseObject_vftable;
    }
};

template<int Stride>
struct hkArray
{
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    void destroy()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
        {
            ((Object3*)hkContainerHeapAllocator_s_alloc)->vf4(m_data, (m_capacityAndFlags & 0x3fffffff) * Stride);
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkcdSimdTree : hkBaseObject
{
    hkArray<0x70> m_nodes;

    void destroy()
    {
        ((void**)this)[0] = hkcdSimdTree_vftable;
        m_nodes.destroy();
        destroyBase();
    }
};

struct hknpExternMeshShapeData : hkBaseObject
{
    uint8_t pad08[0x8];
    hkArray<6> m_triangles;
    uint8_t pad20[0x20];
    hkcdSimdTree m_tree;
    Object2* m_mesh;

    void hknpExternMeshShapeData_dtor();
};

void hknpExternMeshShapeData::hknpExternMeshShapeData_dtor()
{
    ((void**)this)[0] = hknpExternMeshShapeData_vftable;
    if (m_mesh != 0)
    {
        m_mesh->vf0(1);
    }
    m_tree.destroy();
    m_triangles.destroy();
    destroyBase();
}
}   // namespace ns_hknpExternMeshShapeData_dtor

// @f4 0x14168ddc0
namespace ns_hknpExternMeshShapeBuildContext_operator_new {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hknpExternMeshShapeBuildContext_operator_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x58));
  return;
}
}   // namespace ns_hknpExternMeshShapeBuildContext_operator_new

// @f4 0x14168ddf0
namespace ns_hknpExternMeshShapeData_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hknpExternMeshShapeData_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hknpExternMeshShapeData_operator_new

// @f4 0x14168de20
namespace ns_hkcdSimdTree_BuildContext_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkcdSimdTree_BuildContext_operator_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x30));
  }
  return;
}
}   // namespace ns_hkcdSimdTree_BuildContext_operator_delete

// @f4 0x14168de60
namespace ns_hkcdDynamicTree_Tree_SAHBin_operator_delete_hknpExternMeshShape {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkcdDynamicTree_Tree_SAHBin_operator_delete_hknpExternMeshShape(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x40));
  }
  return;
}
}   // namespace ns_hkcdDynamicTree_Tree_SAHBin_operator_delete_hknpExternMeshShape

// @f4 0x14168dea0
namespace ns_hkcdDynamicTree_Tree_SAHTask_operator_delete_hknpExternMeshShape {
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

void hkcdDynamicTree_Tree_SAHTask_operator_delete_hknpExternMeshShape(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkcdDynamicTree_Tree_SAHTask_operator_delete_hknpExternMeshShape

// @f4 0x14168dee0
namespace ns_hknpExternMeshShapeBuildContext_operator_delete {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern void *imp_TlsGetValue;

struct DeferredTask
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
};

struct ThreadContext
{
    uint8_t unk00[0x58];
    DeferredTask* unk58;
};

void hknpExternMeshShapeBuildContext_operator_delete(DeferredTask* task)
{
    if (task == 0)
        return;
    void* tls = ((void* (*)(uint32_t))imp_TlsGetValue)(hkMemoryRouter_s_memoryRouter);
    ThreadContext* context = (ThreadContext*)tls;
    DeferredTask* queue = context->unk58;
    void** vtable = *(void***)queue;
    ((void (__stdcall *)(DeferredTask*, DeferredTask*, uint32_t))vtable[2])(queue, task, 0x58);
}
}   // namespace ns_hknpExternMeshShapeBuildContext_operator_delete

// @f4 0x14168df20
namespace ns_hknpExternMeshShapeData_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hknpExternMeshShapeData_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hknpExternMeshShapeData_operator_delete

// @f4 0x14168df70
namespace ns_hkArray_unsigned_int_hkContainerHeapAllocator_operator_assign {
// Havok container allocator: a hkMemoryAllocator with buffer helpers.
struct hkContainerHeapAllocatorAllocator {
    virtual ~hkContainerHeapAllocatorAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" hkContainerHeapAllocatorAllocator hkContainerHeapAllocator_s_alloc;

inline hkContainerHeapAllocatorAllocator& ContainerHeapAllocator() { return hkContainerHeapAllocator_s_alloc; }

template <typename T>
inline void hkArrayUtilCopy(T* dst, const T* src, int n)
{
    for (int i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
}

struct hkArrayUint {
    enum {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    unsigned int* m_data;       // +0x00
    int m_size;                 // +0x08
    int m_capacityAndFlags;     // +0x0c

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    hkArrayUint& hkArray_unsigned_int_hkContainerHeapAllocator_operator_assign(const hkArrayUint& a);
};

// src: PC_PDB_2019 0x14168df70
// hkArray<unsigned int, hkContainerHeapAllocator>::operator=
hkArrayUint& hkArrayUint::hkArray_unsigned_int_hkContainerHeapAllocator_operator_assign(const hkArrayUint& a)
{
    const int capacity = getCapacity();
    if (capacity < a.m_size) {
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
            ContainerHeapAllocator().bufFree(m_data, capacity * sizeof(unsigned int));
        }
        int n = a.m_size * sizeof(unsigned int);
        m_data = static_cast<unsigned int*>(ContainerHeapAllocator().bufAlloc(n));
        m_capacityAndFlags = n / (int)sizeof(unsigned int);
    }
    m_size = a.m_size;
    hkArrayUtilCopy(m_data, a.m_data, m_size);
    return *this;
}
}   // namespace ns_hkArray_unsigned_int_hkContainerHeapAllocator_operator_assign

// @f4 0x1416933e0
namespace ns_hknpExternMeshShapeInternals_AabbOverlaps_processSimdTreeLeaves_hknpExternMeshShape {
struct Key
{
    uint16_t unk00;
    uint32_t unk04;
    uint64_t unk08;

    Key() : unk00(0xffff), unk04(0), unk08(0) {}

    Key& operator=(const Key& other)
    {
        unk00 = other.unk00;
        unk04 = other.unk04;
        unk08 = other.unk08;
        return *this;
    }
};

struct Body
{
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
    uint32_t unk18;

    Body& operator=(const Body& other)
    {
        unk00 = other.unk00;
        unk08 = other.unk08;
        unk10 = other.unk10;
        unk18 = other.unk18;
        return *this;
    }
};

struct Context
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    int unk1c;
};

struct HitInfo
{
    Key key;
    Body body;
    uint64_t unk30;

    HitInfo() {}

    HitInfo(const Key& hitKey, const Context* context, void* shape, uint32_t shapeKey)
    {
        key = hitKey;
        body.unk00 = context->unk00;
        body.unk08 = context->unk08;
        body.unk10 = shape;
        body.unk18 = shapeKey;
        unk30 = 0;
    }
};

struct Filter
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual bool Accept(int type, bool flag, const HitInfo* first, const HitInfo* second);
};

struct FilterRef
{
    Filter* object;
    Key key;
};

struct Listener
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void AddHit(uint16_t material, int type, uint64_t context0, uint64_t context8, void* shape, uint32_t key,
                        void* extra, const Key* hitKey);
};

struct MaterialSource
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual uint16_t GetMaterial(uint32_t index);
};

struct Shape
{
    void* unk00;
    uint64_t unk08;
    uint16_t unk10;
    uint8_t unk12;
    uint8_t unk13;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    MaterialSource* unk60;
};

struct Collector
{
    uint64_t unk00;
    uint64_t unk08;
};

struct KeyArray
{
    uint32_t* data;
    int size;
    int capacityAndFlags;
};

struct Captures
{
    Shape* shape;
    Collector* collector;
    FilterRef* filter;
    Body* body;
    Context* context;
    Listener* listener;
    Key* hitKey;
    KeyArray* keys;
};

extern const uint32_t hknpShapeKeyPath_usedBitsMaskTable[];
extern uint8_t hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserveMore(void* allocator, KeyArray* array, int elementSize);

static __forceinline void AddKey(Captures* captures, uint32_t index)
{
    Context* context = captures->context;
    Shape* shape = captures->shape;
    const int contextBits = context->unk1c;
    const int keyBits = shape->unk12 + contextBits;
    uint32_t key = (((index + 1) << (sizeof(uint32_t) * 8 - keyBits)) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[contextBits] & context->unk18);
    if (captures->collector->unk08)
    {
        Key hitKey = *captures->hitKey;
        uint16_t material = captures->shape->unk60->GetMaterial(index);
        captures->listener->AddHit(material, 5, captures->context->unk00, captures->context->unk08, captures->shape, key, 0,
                                   &hitKey);
        FilterRef* filter = captures->filter;
        if (filter->object)
        {
            HitInfo first;
            first.key = captures->filter->key;
            first.body = *captures->body;
            first.unk30 = 0;
            HitInfo second(hitKey, captures->context, captures->shape, key);
            if (!filter->object->Accept(5, true, &first, &second))
                return;
        }
    }
    KeyArray* keys = captures->keys;
    if (keys->size == (keys->capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, keys, 4);
    keys->data[keys->size] = key;
    keys->size++;
}

// Adds the keys of up to four hits, given as the lanes of an index vector, highest lane first.
void hknpExternMeshShapeInternals_AabbOverlaps_processSimdTreeLeaves(Captures* captures, const __m128i* indices, int count)
{
    switch (count)
    {
    case 4:
        AddKey(captures, _mm_cvtsi128_si32(_mm_shuffle_epi32(*indices, 0xff)));
    case 3:
        AddKey(captures, _mm_cvtsi128_si32(_mm_shuffle_epi32(*indices, 0xaa)));
    case 2:
        AddKey(captures, _mm_cvtsi128_si32(_mm_shuffle_epi32(*indices, 0x55)));
    case 1:
        AddKey(captures, _mm_cvtsi128_si32(*indices));
    }
}
}   // namespace ns_hknpExternMeshShapeInternals_AabbOverlaps_processSimdTreeLeaves_hknpExternMeshShape

// @f4 0x141694540
namespace ns_hkArray_pushBack_hknpExternMeshShape {
struct KeyArray;

struct Entry
{
    __m128 position;
    __m128 rotation;
    uint32_t flags;
    uint32_t unk24;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

struct EntryArray
{
    Entry* data;
    int32_t size;
    uint32_t capacity;
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserveMore(void*,KeyArray*,int);

void hkArray_pushBack_hknpExternMeshShape(EntryArray* array, const Entry* entry)
{
    if (array->size == (int32_t)(array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (KeyArray*)array, 0x40);

    Entry* slot = array->data + array->size;
    slot->position = entry->position;
    slot->rotation = entry->rotation;
    slot->flags = entry->flags;
    slot->unk30 = entry->unk30;

    ++array->size;
}
}   // namespace ns_hkArray_pushBack_hknpExternMeshShape

// @f4 0x141696970
namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage32_rebuildSAH {
struct Owner {
    uint8_t unk00[0x20];
    uint32_t unk20;
};

struct Result {
    uint32_t value;
};

void hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage32_rebuildBranchSAH(Owner* owner, uint32_t* found, uint32_t key, uint8_t flag, uint32_t arg1, uint32_t arg2);
void hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage32_compactIndices(Owner* owner);

Result* hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage32_rebuildSAH(Owner* owner, Result* result, uint32_t flags, uint32_t arg1, uint32_t arg2)
{
    uint32_t found;
    hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage32_rebuildBranchSAH(owner, &found, owner->unk20, (uint8_t)(flags & 1), arg1, arg2);
    if (found)
    {
        result->value = 1;
        return result;
    }
    if (flags & 2)
        hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage32_compactIndices(owner);
    result->value = 0;
    return result;
}
}   // namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage32_rebuildSAH

// @f4 0x141696a00
namespace ns_hkcdDynamicTree_DynamicStorage_releaseAll_hknpExternMeshShape {
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

struct RecordBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
    uint32_t unk10;
};

void hkcdDynamicTree_DynamicStorage_releaseAll_hknpExternMeshShape(RecordBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t records = static_cast<uint32_t>(count & 0x3fffffff);
        uint32_t bytes = records * 3 * 16;
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
    buffer->unk10 = 0;
}
}   // namespace ns_hkcdDynamicTree_DynamicStorage_releaseAll_hknpExternMeshShape

// @f4 0x141696ad0
namespace ns_hkArray_hkcdDynamicTree_CodecRawUint_hkContainerHeapAllocator_reserve {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray32 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* hkArray_hkcdDynamicTree_CodecRawUint_hkContainerHeapAllocator_reserve(hkArray32* self, int32_t* res, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, hkContainerHeapAllocator_s_alloc, self, (numElem < cap2) ? cap2 : numElem, 0x30);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArray_hkcdDynamicTree_CodecRawUint_hkContainerHeapAllocator_reserve

// @f4 0x141696b30
namespace ns_hkArray_reserve_hknpExternMeshShape {
// The plain layout of an hkArrayBase: the heap block, the element count and the
// capacity with its flag bits packed into the top two.  src: RTTI
// (hkContainerHeapAllocator::Allocator vtable at hkContainerHeapAllocator_s_alloc).
struct hkArrayLayout {
    void* data;                 // 0x00
    int32_t size;               // 0x08
    int32_t capacityAndFlags;   // 0x0c
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

// Grow the block of an hkArray through its allocator; result is 1 when the
// block was reallocated.  src: reasoned name
extern "C" uint32_t* hkArrayUtil_reserve(uint32_t* result, void* allocator, hkArrayLayout* array, int32_t count, int32_t itemSize);

// Make room for count items of 24 bytes, doubling the capacity when possible.
// result is 0 when the array was already large enough.  src: reasoned name
uint32_t* hkArrayBase_Reserve24(hkArrayLayout* array, uint32_t* result, int32_t count)
{
    int32_t capacity = array->capacityAndFlags & 0x3fffffff;
    if (capacity < count) {
        int32_t grown = capacity * 2;
        if (count < grown)
            count = grown;
        hkArrayUtil_reserve(result, hkContainerHeapAllocator_s_alloc, array, count, 0x18);
    } else {
        *result = 0;
    }
    return result;
}
}   // namespace ns_hkArray_reserve_hknpExternMeshShape

// @f4 0x141696b90
namespace ns_hkArray_reserveExactly_hknpExternMeshShape {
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
class hkcdDynamicTree {
public:
    // class key unknown (no RTTI)
    struct CodecRawUint {
        uint8_t data[0x30];  // src: reasoned (the size the code uses)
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

// Grows the block to room for exactly n items.  src: modding community (Buffout 4 PDB)
template <>
hkResult hkArray<hkcdDynamicTree::CodecRawUint, hkContainerHeapAllocator>::reserveExactly(int n)
{
    if (getCapacity() < n) {
        return hkArrayUtil::hkArrayUtil_reserve(hkContainerHeapAllocator::get(), this, n, sizeof(hkcdDynamicTree::CodecRawUint));
    }
    return HK_SUCCESS;
}
}   // namespace ns_hkArray_reserveExactly_hknpExternMeshShape

// @f4 0x141696be0
namespace ns_hkcdDynamicTree_DynamicStorage_reserveLeaves_hknpExternMeshShape {
void hkcdDynamicTree_DynamicStorage_reserveNodes_hknpExternMeshShape(void* object, void* result, int count);

// src: reasoned; hkcdDynamicTree_DynamicStorage_reserveNodes_hknpExternMeshShape with the count doubled, returning the result pointer. Name unknown.
void* hkcdDynamicTree_DynamicStorage_reserveLeaves_hknpExternMeshShape(void* object, void* result, int count)
{
    hkcdDynamicTree_DynamicStorage_reserveNodes_hknpExternMeshShape(object, result, count * 2);
    return result;
}
}   // namespace ns_hkcdDynamicTree_DynamicStorage_reserveLeaves_hknpExternMeshShape

// @f4 0x141696c00
namespace ns_hkcdDynamicTree_DynamicStorage_reserveNodes_hknpExternMeshShape {
// Havok collision: grows the node storage of a dynamic AABB tree and links the new nodes into the free list.

// src: Havok (class name)
struct hkResult {
    enum {
        HK_SUCCESS = 0,  // src: Havok
        HK_FAILURE = 1   // src: Havok
    };

    hkResult(int result) : m_enum(result) {}
    bool isSuccess() const { return m_enum == HK_SUCCESS; }

    int m_enum;
};

// src: Havok (class name)
class hkMemoryAllocator;

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// src: Havok (class name)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// src: Havok (class name)
class hkArrayUtil {
public:
    // src: PC_PDB_2019 (symbol name)
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int elementSize);
};

// Fills numBytes bytes at dst with value.
void hkString_memSet(void* dst, int value, int numBytes);

// src: Havok (class name)
template <class T, class Allocator>
class hkArray {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF  // src: Havok
    };

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T& operator[](int index) { return m_data[index]; }

    hkResult reserve(int n)
    {
        const int capacity = getCapacity();
        if (capacity < n) {
            const int doubled = capacity * 2;
            const int newCapacity = n < doubled ? doubled : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, newCapacity, sizeof(T));
        }
        return hkResult(hkResult::HK_SUCCESS);
    }

    T* expandBy(int n)
    {
        const int oldSize = m_size;
        const int newSize = oldSize + n;
        const int capacity = getCapacity();
        if (capacity < newSize) {
            const int doubled = capacity * 2;
            hkArrayUtil::_reserve(Allocator::get(), this, newSize < doubled ? doubled : newSize, sizeof(T));
        }
        m_size += n;
        return m_data + oldSize;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkcdDynamicTree {
    // src: Havok (class name)
    struct AnisotropicMetric {
    };

    // src: Havok (class name)
    struct CodecRawUint {
        typedef uint32_t Index;

        // One node of the tree; while the node is free its first word links to the next free node.
        struct Node {
            Index m_nextFree;  // src: reasoned name
            uint32_t unk04;
            uint64_t unk08;
            uint64_t unk10;
            uint64_t unk18;
            uint64_t unk20;
            uint64_t unk28;
        };
    };

    // src: Havok (class name)
    template <int Unknown, class Metric, class Codec>
    struct DynamicStorage {
        typedef typename Codec::Node Node;
        typedef typename Codec::Index Index;

        hkResult reserveNodes(int numNodes);

        hkArray<Node, hkContainerHeapAllocator> m_nodes;
        Index m_firstFree;
    };

    // src: PC_PDB_2019 0x141696c00
    template <>
    hkResult DynamicStorage<0, AnisotropicMetric, CodecRawUint>::reserveNodes(int numNodes)
    {
        if (numNodes) {
            const int firstNew = m_nodes.getSize() < 1 ? 1 : m_nodes.getSize();
            if (!m_nodes.reserve(m_nodes.getSize() + numNodes + 1).isSuccess()) {
                return hkResult(hkResult::HK_FAILURE);
            }
            const int oldSize = m_nodes.getSize();
            Node* newNodes = m_nodes.expandBy(m_nodes.getCapacity() - oldSize);
            hkString_memSet(newNodes, 0, (m_nodes.getSize() - oldSize) * sizeof(Node));
            const int last = m_nodes.getSize() - 1;
            for (int i = firstNew; i <= last; ++i) {
                m_nodes[i].m_nextFree = i < last ? Index(i + 1) : m_firstFree;
            }
            m_firstFree = firstNew;
        }
        return hkResult(hkResult::HK_SUCCESS);
    }
}
}   // namespace ns_hkcdDynamicTree_DynamicStorage_reserveNodes_hknpExternMeshShape

// @f4 0x141696db0
namespace ns_hkArray_unsigned_int_hkContainerHeapAllocator_swap {
// Havok heap allocator tag; carries no state.  // src: PDB 1.10.155
struct hkContainerHeapAllocator
{
};

// Growable array header: data pointer, element count, capacity with flags.  // src: PDB 1.10.155
template <typename T, typename Allocator>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// hkArray<unsigned int, hkContainerHeapAllocator>::swap  // src: PDB 1.10.155
void hkArray_unsigned_int_hkContainerHeapAllocator_swap(hkArray<unsigned int, hkContainerHeapAllocator>* self,
                   hkArray<unsigned int, hkContainerHeapAllocator>* a)
{
    unsigned int* data = self->m_data;
    self->m_data = a->m_data;
    a->m_data = data;

    int size = self->m_size;
    self->m_size = a->m_size;
    a->m_size = size;

    int capacityAndFlags = self->m_capacityAndFlags;
    self->m_capacityAndFlags = a->m_capacityAndFlags;
    a->m_capacityAndFlags = capacityAndFlags;
}
}   // namespace ns_hkArray_unsigned_int_hkContainerHeapAllocator_swap

// @f4 0x141696de0
namespace ns_hkArray_hkcdDynamicTree_CodecRawUint_hkContainerHeapAllocator_swap {
struct DataBlockSwap
{
    uint64_t field00;
    uint32_t field08;
    uint32_t field0c;
};

extern "C" void hkArray_hkcdDynamicTree_CodecRawUint_hkContainerHeapAllocator_swap(DataBlockSwap* dest, DataBlockSwap* src)
{
    uint64_t src_f00 = src->field00;
    uint64_t dest_f00 = dest->field00;
    dest->field00 = src_f00;
    src->field00 = dest_f00;

    uint32_t src_f08 = src->field08;
    uint32_t dest_f08 = dest->field08;
    dest->field08 = src_f08;
    src->field08 = dest_f08;

    uint32_t src_f0c = src->field0c;
    uint32_t dest_f0c = dest->field0c;
    dest->field0c = src_f0c;
    src->field0c = dest_f0c;
}
}   // namespace ns_hkArray_hkcdDynamicTree_CodecRawUint_hkContainerHeapAllocator_swap

// @f4 0x141696e10
namespace ns_hkArray_hkcdSimdTree_Node_hkContainerHeapAllocator_swap {
struct DataBlockSwap
{
    uint64_t field00;
    uint32_t field08;
    uint32_t field0c;
};

extern "C" void hkArray_hkcdSimdTree_Node_hkContainerHeapAllocator_swap(DataBlockSwap* dest, DataBlockSwap* src)
{
    uint64_t src_f00 = src->field00;
    uint64_t dest_f00 = dest->field00;
    dest->field00 = src_f00;
    src->field00 = dest_f00;

    uint32_t src_f08 = src->field08;
    uint32_t dest_f08 = dest->field08;
    dest->field08 = src_f08;
    src->field08 = dest_f08;

    uint32_t src_f0c = src->field0c;
    uint32_t dest_f0c = dest->field0c;
    dest->field0c = src_f0c;
    src->field0c = dest_f0c;
}
}   // namespace ns_hkArray_hkcdSimdTree_Node_hkContainerHeapAllocator_swap

// @f4 0x141696e40
namespace ns_hkcdDynamicTree_DynamicStorage_tryAllocateNode_hknpExternMeshShape {
uint64_t hkcdDynamicTree_DynamicStorage_reserveNodes_hknpExternMeshShape(uint64_t, uint64_t, uint64_t);

int64_t hkcdDynamicTree_DynamicStorage_tryAllocateNode_hknpExternMeshShape(int64_t *argument1,int *argument2)

{

  int value1;

  int64_t value2;

  int *value3;

  uint8_t auStackX_8 [8];

  if ((int)argument1[2] == 0) {

    value3 = (int *)hkcdDynamicTree_DynamicStorage_reserveNodes_hknpExternMeshShape((uint64_t)(argument1),(uint64_t)(auStackX_8),(uint64_t)(1));

    value1 = *value3;

    *argument2 = value1;

    if (value1 != 0) {

      return 0;

    }

  }

  else {

    *argument2 = 0;

  }

  value2 = argument1[2];

  *(uint32_t *)(argument1 + 2) = *(uint32_t *)(*argument1 + (int64_t)(int)value2 * 0x30);

  return (int64_t)(int)value2;

}
}   // namespace ns_hkcdDynamicTree_DynamicStorage_tryAllocateNode_hknpExternMeshShape

// @f4 0x141696eb0
namespace ns_hkArray_trySetSize_hknpExternMeshShape {
// The Havok heap allocator used by the arrays below.
class Unknown14382a4d0 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void BufFree(void* data, int numBytes);
};

extern Unknown14382a4d0 hkContainerHeapAllocator_s_alloc;

inline Unknown14382a4d0& GetArrayAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct Unknown_Result {
    int value;
};

// An array of 4-byte items: data, size, capacity with flags in the top bits.
struct Unknown_Inner {
    Unknown_Inner() : data(nullptr), size(0), capacityAndFlags(0x80000000) {}
    ~Unknown_Inner()
    {
        size = 0;
        if (capacityAndFlags >= 0) {
            GetArrayAllocator().BufFree(data, (capacityAndFlags & 0x3fffffff) * 4);
        }
        data = nullptr;
        capacityAndFlags = 0x80000000;
    }

    int* data;
    int size;
    int capacityAndFlags;
};

// A 0x40-byte element whose first member is an inner array.
struct Unknown_Item {
    Unknown_Inner unk00;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

void hkArrayUtil_reserve(Unknown_Result* result, Unknown14382a4d0* allocator, void* array, int capacity, int itemSize);

// An array of 0x40-byte items.
class Unknown141696eb0 {
public:
    Unknown_Item* data;
    int size;
    int capacityAndFlags;

    Unknown_Result* hkArray_trySetSize(Unknown_Result* result, int newSize);
};

__forceinline void DestroyItems(Unknown_Item* items, int count)
{
    for (int i = count - 1; i >= 0; i--) {
        items[i].~Unknown_Item();
    }
}

__forceinline void ConstructItems(Unknown_Item* items, int count)
{
    for (int i = 0; i < count; i++) {
        new (items + i) Unknown_Item();
    }
}

// Grows the storage if needed, destroys the items past the new size and builds the new ones.
Unknown_Result* Unknown141696eb0::hkArray_trySetSize(Unknown_Result* result, int newSize)
{
    int capacity = capacityAndFlags & 0x3fffffff;
    if (capacity < newSize) {
        int doubled = capacity * 2;
        hkArrayUtil_reserve(result, &hkContainerHeapAllocator_s_alloc, this, newSize < doubled ? doubled : newSize, 0x40);
        if (result->value != 0) {
            return result;
        }
    } else {
        result->value = 0;
    }
    DestroyItems(data + newSize, size - newSize);
    ConstructItems(data + size, newSize - size);
    size = newSize;
    return result;
}
}   // namespace ns_hkArray_trySetSize_hknpExternMeshShape
