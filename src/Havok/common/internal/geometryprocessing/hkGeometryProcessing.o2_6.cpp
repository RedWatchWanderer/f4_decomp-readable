// Functions of Havok/common/internal/geometryprocessing/hkGeometryProcessing in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <cstdint>
#include <intrin.h>

// @f4 0x14180b2f0
namespace ns_hkcdTreeQueries_unary_hkGeometryProcessing {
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

extern "C" void hkcdTreeQueries_unary_hkGeometryProcessing(const void* tree, DynamicStack& stack, void* query);

// src: PC_PDB_2019 0x14180b2f0
void unary(const void* tree, void* query) {
    DynamicStack stack(64);
    hkcdTreeQueries_unary_hkGeometryProcessing(tree, stack, query);
}
}   // namespace ns_hkcdTreeQueries_unary_hkGeometryProcessing

// @f4 0x14180b7f0
namespace ns_hkcdTreeQueries_unary_hkGeometryProcessing_3 {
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

extern "C" void hkcdTreeQueries_unary_hkGeometryProcessing_2(const void* tree, DynamicStack& stack, void* query);

// src: PC_PDB_2019 0x14180b7f0
void unary(const void* tree, void* query) {
    DynamicStack stack(64);
    hkcdTreeQueries_unary_hkGeometryProcessing_2(tree, stack, query);
}
}   // namespace ns_hkcdTreeQueries_unary_hkGeometryProcessing_3

// @f4 0x14180bc30
namespace ns_hkcdTreeQueriesStacks_Dynamic_64_unsigned_int_ctor {
// src: PC_PDB_2019 0x14180bc30

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct LifoAlloc {
    uint8_t pad00[0x10];
    int32_t m_elemCap;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

extern "C" void* hkLifoAllocator_allocateFromNewSlab(LifoAlloc* alloc, int32_t size);

struct hkLocalArray {
    int32_t* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    int32_t* m_localMemory;
    int32_t m_initialCapacity;
};

hkLocalArray* hkcdTreeQueriesStacks_Dynamic_64_unsigned_int_ctor(hkLocalArray* self, int32_t capacity) {
    int32_t cap = (capacity > 0x40) ? capacity : 0x40;
    self->m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    self->m_data = nullptr;
    self->m_size = 0;
    self->m_initialCapacity = cap;
    int32_t* mem = nullptr;
    if (cap != 0) {
        auto* alloc = static_cast<LifoAlloc*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t bytes = (cap * 4 + 0x7f) & ~0x7f;
        uint8_t* cur = alloc->m_cur;
        uint8_t* nxt = cur + static_cast<int64_t>(bytes);
        if (bytes <= alloc->m_elemCap && nxt <= alloc->m_end) {
            alloc->m_cur = nxt;
            mem = reinterpret_cast<int32_t*>(cur);
        } else {
            mem = static_cast<int32_t*>(hkLifoAllocator_allocateFromNewSlab(alloc, bytes));
        }
    }
    self->m_data = mem;
    self->m_localMemory = mem;
    self->m_capacityAndFlags = cap | static_cast<int32_t>(0x80000000u);
    return self;
}
}   // namespace ns_hkcdTreeQueriesStacks_Dynamic_64_unsigned_int_ctor

// @f4 0x14180bcc0
namespace ns_hkcdTreeQueriesStacks_Dynamic_64_unsigned_int64_ctor {
extern unsigned long hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

class hkLifoAllocator
{
protected:
    void* allocateFromNewSlab(int bytes);

public:
    uint8_t pad0[0x10];
    int m10;
    uint8_t pad14[4];
    void* m18;
    void* m20;
};

class hkLifoAllocatorAccess : public hkLifoAllocator
{
public:
    void* callAllocate(int bytes)
    {
        return allocateFromNewSlab(bytes);
    }
};

namespace hkcdTreeQueriesStacks
{
template <int N, typename T>
class Dynamic
{
public:
    Dynamic(int reserve);

private:
    uint8_t m_stack[0x20];
};
}

// src: PC_PDB_2019 0x14180bcc0
hkcdTreeQueriesStacks::Dynamic<64, unsigned __int64>::Dynamic(int reserve)
{
    int capacity = 0x40;
    if (reserve > capacity)
        capacity = reserve;

    *(int*)(m_stack + 0xc) = 0x80000000;
    *(void**)m_stack = nullptr;
    *(int*)(m_stack + 8) = 0;
    *(int*)(m_stack + 0x18) = capacity;

    void* storage = nullptr;
    if (capacity != 0)
    {
        hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        int bytes = (capacity * 8 + 0x7f) & 0xffffff80;
        void* oldTop = allocator->m18;
        void* newTop = (void*)((uint8_t*)oldTop + (intptr_t)bytes);
        if (bytes <= allocator->m10 && newTop <= allocator->m20)
        {
            allocator->m18 = newTop;
            storage = oldTop;
        }
        else
        {
            storage = ((hkLifoAllocatorAccess*)allocator)->callAllocate(bytes);
        }
    }

    *(void**)m_stack = storage;
    *(void**)(m_stack + 0x10) = storage;
    *(int*)(m_stack + 0xc) = capacity | 0x80000000;
}
}   // namespace ns_hkcdTreeQueriesStacks_Dynamic_64_unsigned_int64_ctor

// @f4 0x14180bff0
namespace ns_hkLocalArray_unsigned_int64_ctor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// TLS slot holding the calling thread's hkMemoryRouter.
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkLifoAllocator : public hkMemoryAllocator
{
public:
    void* fastBlockAlloc(int numBytes)
    {
        const int alignedSize = (numBytes + 127) & ~127;
        void* result = m_cur;
        void* next = static_cast<char*>(m_cur) + alignedSize;
        if (alignedSize <= m_slabSize && next <= m_end)
        {
            m_cur = next;
        }
        else
        {
            result = allocateFromNewSlab(alignedSize);
        }
        return result;
    }

protected:
    void* allocateFromNewSlab(int nbytes);

public:
    void* m_impl;
    int m_slabSize;
    void* m_cur;
    void* m_end;
};

// The router's lifo stack allocator is its first member.
inline hkLifoAllocator& GetThreadStack()
{
    return *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

struct hkContainerHeapAllocator;

template <class T, class Allocator>
class hkArray
{
public:
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
    hkLocalArray(int capacity);

    T* m_localMemory;
    int m_initialCapacity;
};

// src: PC_PDB_2019 0x14180bff0
template <>
hkLocalArray<unsigned __int64>::hkLocalArray(int capacity)
    : m_initialCapacity(capacity)
{
    unsigned __int64* memory = 0;
    if (capacity)
    {
        memory = static_cast<unsigned __int64*>(GetThreadStack().fastBlockAlloc(capacity * static_cast<int>(sizeof(unsigned __int64))));
    }
    m_data = memory;
    m_localMemory = memory;
    m_capacityAndFlags = capacity | 0x80000000;
}
}   // namespace ns_hkLocalArray_unsigned_int64_ctor
