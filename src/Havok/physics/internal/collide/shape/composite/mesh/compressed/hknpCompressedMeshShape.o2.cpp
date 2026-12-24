// Functions of Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpCompressedMeshShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <emmintrin.h>
#include <cstdint>
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x1415830c0
namespace ns_hkMemoryAllocator_bufAlloc_short {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkMemoryAllocator
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void* unknown018(int& n);
};

unsigned short* hkMemoryAllocator_bufAlloc_short(hkMemoryAllocator* object, int& reqNumInOut)
{
    int n = reqNumInOut + reqNumInOut;
    void* result = object->unknown018(n);
    reqNumInOut = n / 2;
    return (unsigned short*)result;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_short

// @f4 0x141583100
namespace ns_hkMemoryAllocator_bufAlloc_hknpCompressedMeshShape {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hkcdStaticMeshTreeCommonConfig;
struct hknpCompressedMeshShapeTreeDataRun;

struct hkcdStaticMeshTree
{
    uint8_t unknown000[0x30];
};

struct RootToSectionData
{
    uint8_t unknown000[0x18];
};

struct hkMemoryAllocator
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void* unknown018(int& size);
};

RootToSectionData* hkMemoryAllocator_bufAlloc_hknpCompressedMeshShape(hkMemoryAllocator* object, uint32_t& value)
{
    int bytes = (int)(value * 0x830);
    void* memory = object->unknown018(bytes);
    value = bytes / 0x830;
    return static_cast<RootToSectionData*>(memory);
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_hknpCompressedMeshShape

// @f4 0x141583150
namespace ns_hkMemoryAllocator_bufAlloc_hknpCompressedMeshShape_2 {
struct Object {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* unk18(uint32_t* size);
};

void* hkMemoryAllocator_bufAlloc_hknpCompressedMeshShape_2(Object* allocator, uint32_t* size)
{
    uint32_t bytes = *size << 3;
    void* result = allocator->unk18(&bytes);
    *size = (int)bytes / 8;
    return result;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_hknpCompressedMeshShape_2

// @f4 0x14158a400
namespace ns_hkcdTreeQueries_binary_hknpCompressedMeshShape_5 {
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
void __fastcall hkcdTreeQueries_binary_hknpCompressedMeshShape_3(bool flag, void* treeA, void* treeB, void* stack, void* cb, void* a5, void* a6);
}

struct Elem {
    uint8_t raw[96];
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
// src: PC_PDB_2019 0x14158a400
void hkcdDynamicTree_binary(bool flag, void* treeA, void* treeB, void* cb, void* a5, void* a6) {
    hkLocalArray stack(0x40);
    hkcdTreeQueries_binary_hknpCompressedMeshShape_3(flag, treeA, treeB, &stack, cb, a5, a6);
}
}   // namespace ns_hkcdTreeQueries_binary_hknpCompressedMeshShape_5

// @f4 0x14158a570
namespace ns_hkcdTreeQueries_binary_hknpCompressedMeshShape_6 {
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
void __fastcall hkcdTreeQueries_binary_hknpCompressedMeshShape_4(bool flag, void* treeA, void* treeB, void* stack, void* cb, void* a5, void* a6);
}

struct Elem {
    uint8_t raw[96];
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
// src: PC_PDB_2019 0x14158a570
void hkcdDynamicTree_binary(bool flag, void* treeA, void* treeB, void* cb, void* a5, void* a6) {
    hkLocalArray stack(0x40);
    hkcdTreeQueries_binary_hknpCompressedMeshShape_4(flag, treeA, treeB, &stack, cb, a5, a6);
}
}   // namespace ns_hkcdTreeQueries_binary_hknpCompressedMeshShape_6

// @f4 0x1415cf120
namespace ns_hkcdTreeQueries_unary_hknpCompressedMeshShape_15 {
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

extern "C" void hkcdTreeQueries_unary_hknpCompressedMeshShape_11(const void* tree, DynamicStack& stack, void* query);

// src: PC_PDB_2019 0x1415cf120
void unary(const void* tree, void* query) {
    DynamicStack stack(64);
    hkcdTreeQueries_unary_hknpCompressedMeshShape_11(tree, stack, query);
}
}   // namespace ns_hkcdTreeQueries_unary_hknpCompressedMeshShape_15

// @f4 0x1415cf250
namespace ns_hkcdTreeQueries_unary_hknpCompressedMeshShape_16 {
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

extern "C" void hkcdTreeQueries_unary_hknpCompressedMeshShape_12(const void* tree, DynamicStack& stack, void* query);

// src: PC_PDB_2019 0x1415cf250
void unary(const void* tree, void* query) {
    DynamicStack stack(64);
    hkcdTreeQueries_unary_hknpCompressedMeshShape_12(tree, stack, query);
}
}   // namespace ns_hkcdTreeQueries_unary_hknpCompressedMeshShape_16

// @f4 0x1415cf380
namespace ns_hkcdTreeQueries_unary_hknpCompressedMeshShape_17 {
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

extern "C" void hkcdTreeQueries_unary_hknpCompressedMeshShape_13(const void* tree, DynamicStack& stack, void* query);

// src: PC_PDB_2019 0x1415cf380
void unary(const void* tree, void* query) {
    DynamicStack stack(64);
    hkcdTreeQueries_unary_hknpCompressedMeshShape_13(tree, stack, query);
}
}   // namespace ns_hkcdTreeQueries_unary_hknpCompressedMeshShape_17

// @f4 0x1415cf4b0
namespace ns_hkcdTreeQueries_unary_hknpCompressedMeshShape_18 {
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

extern "C" void hkcdTreeQueries_unary_hknpCompressedMeshShape_14(const void* tree, DynamicStack& stack, void* query);

// src: PC_PDB_2019 0x1415cf4b0
void unary(const void* tree, void* query) {
    DynamicStack stack(64);
    hkcdTreeQueries_unary_hknpCompressedMeshShape_14(tree, stack, query);
}
}   // namespace ns_hkcdTreeQueries_unary_hknpCompressedMeshShape_18

// @f4 0x1415cf5e0
namespace ns_hkcdTreeQueries_unary_hknpCompressedMeshShape_19 {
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

extern "C" void hkcdTreeQueries_unary_hknpCompressedMeshShape_15(const void* tree, DynamicStack& stack, void* query);

// src: PC_PDB_2019 0x1415cf5e0
void unary(const void* tree, void* query) {
    DynamicStack stack(64);
    hkcdTreeQueries_unary_hknpCompressedMeshShape_15(tree, stack, query);
}
}   // namespace ns_hkcdTreeQueries_unary_hknpCompressedMeshShape_19

// @f4 0x1415cf710
namespace ns_hkcdTreeQueries_unary_hknpCompressedMeshShape_20 {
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

extern "C" void hkcdTreeQueries_unary_hknpCompressedMeshShape_16(const void* tree, DynamicStack& stack, void* query);

// src: PC_PDB_2019 0x1415cf710
void unary(const void* tree, void* query) {
    DynamicStack stack(64);
    hkcdTreeQueries_unary_hknpCompressedMeshShape_16(tree, stack, query);
}
}   // namespace ns_hkcdTreeQueries_unary_hknpCompressedMeshShape_20

// @f4 0x1415d61a0
namespace ns_hkcdStaticMeshTree_DynamicTree_ctor {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);   // 0x20
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

struct TreeNode64 { char data[64]; };

struct hkArrayNodes
{
    hkArrayNodes() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
    void clearAndDeallocate()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
            hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(TreeNode64));
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
    TreeNode64* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct DynamicTree
{
    DynamicTree();

    hkArrayNodes m_nodes;       // 0x00
    void* m_firstFree;          // 0x10
    void* m_numLeaves;          // 0x18
    void* m_root;               // 0x20
};

// src: PC_PDB_2019 0x1415d61a0
DynamicTree::DynamicTree()
{
    m_firstFree = 0;
    m_nodes.clearAndDeallocate();
    m_firstFree = 0;
    m_root = 0;
    m_numLeaves = 0;
}
}   // namespace ns_hkcdStaticMeshTree_DynamicTree_ctor

// @f4 0x1415d67d0
namespace ns_hknpCompressedMeshShapeInternals_KeyMask_ctor {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    unsigned char m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};

struct Object3
{
    uint8_t pad0[0x60];
    Object4* m60; // +0x60
};

struct Object4
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

extern unsigned char hknpCompressedMeshShapeInternals_KeyMask_vftable[];
void hkcdStaticMeshTreeBase_initializeFilter(void*, Object2*);

void* hknpCompressedMeshShapeInternals_KeyMask_ctor(Object* apArg1, Object3* apArg2)
{
    apArg1->m0 = hknpCompressedMeshShapeInternals_KeyMask_vftable;
    Object2* sub = (Object2*)&apArg1->m10;
    sub->m0 = 0;
    sub->m8 = 0;
    sub->mc = 0x80000000;
    apArg1->m8 = apArg2;
    hkcdStaticMeshTreeBase_initializeFilter(&apArg2->m60->m10, sub);
    return apArg1;
}
}   // namespace ns_hknpCompressedMeshShapeInternals_KeyMask_ctor

// @f4 0x1415d6c30
namespace ns_hkcdSimdTree_ctor_void {
// src: PC_PDB_2019 0x1415d6c30
extern const unsigned char hkcdSimdTree_vftable[];
extern "C" void hkcdSimdTree_clear(void* self);

struct hkBaseObject {
    virtual void vf();
    hkBaseObject();
};

struct hkArray {
    void* m_data;
    int m_size;
    int m_capacity;
    hkArray();
};

struct hkcdSimdTree : hkBaseObject {
    hkArray m_nodes;
    hkcdSimdTree();
};

inline hkBaseObject::hkBaseObject() { *(const unsigned char**)(this) = hkcdSimdTree_vftable; }
inline hkArray::hkArray() { m_capacity = 0x80000000; m_data = 0; m_size = 0; }

hkcdSimdTree::hkcdSimdTree() { hkcdSimdTree_clear(this); }
}   // namespace ns_hkcdSimdTree_ctor_void

// @f4 0x1415d6ee0
namespace ns_hkcdStaticMeshTree_BuildGeometryProvider_dtor {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0;
    uint8_t pad8[0x8];
    void* m10;
    int m18;
    int m1c;
    void* m20;
    int m28;
    int m2c;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

extern unsigned char hkGeometryUtils_IVertices_vftable[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];

void hkcdStaticMeshTree_BuildGeometryProvider_dtor(Object* apArg1)
{
    int value = apArg1->m2c;
    apArg1->m28 = 0;
    if (value >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m20, (value & 0x3fffffff) * 4);
    }
    apArg1->m20 = 0;
    (&apArg1->m2c)[0] = 0x80000000;
    int value2 = apArg1->m1c;
    apArg1->m18 = 0;
    if (value2 >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m10, (value2 & 0x3fffffff) * 4);
    }
    apArg1->m10 = 0;
    (&apArg1->m1c)[0] = 0x80000000;
    apArg1->m0 = hkGeometryUtils_IVertices_vftable;
}
}   // namespace ns_hkcdStaticMeshTree_BuildGeometryProvider_dtor

// @f4 0x1415d6f80
namespace ns_hkcdTreeQueriesStacks_Dynamic_dtor_hknpCompressedMeshShape {
// src: placeholder name for hkLocalArray destructor hkcdTreeQueriesStacks_Dynamic_dtor_hknpCompressedMeshShape (hkLifoAllocator inline blockFree; shape from local disassembly)
extern "C" __declspec(dllimport) void *__stdcall TlsGetValue(unsigned long index);
extern unsigned int hkMemoryRouter_s_memoryRouter;
struct hkMemoryAllocatorStub {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void bufFree(void *p, int numBytes);
};
struct hkContainerHeapAllocatorStub : hkMemoryAllocatorStub { };
extern hkContainerHeapAllocatorStub hkContainerHeapAllocator_s_alloc;
class hkLifoAllocator {
public:
    void blockFree(void *p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (char *)p + numBytes == m_cur && m_firstNonLifoEnd != p)
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }
protected:
    void slowBlockFree(void *p, int numBytes);
    char pad0[0x10];
    int m_slabSize; int pad1;
    void *m_cur; char pad2[8];
    void *m_firstNonLifoEnd;
};
struct hkLocalArrayStub {
    char *m_data; int m_size; int m_capacityAndFlags; char *m_localMemory; int m_initialCapacity;
    ~hkLocalArrayStub();
};
hkLocalArrayStub::~hkLocalArrayStub()
{
    if (m_localMemory == m_data) m_size = 0;
    int numBytes = (m_initialCapacity * (3 << 5) + 127) & ~127;
    ((hkLifoAllocator *)TlsGetValue(hkMemoryRouter_s_memoryRouter))->blockFree(m_localMemory, numBytes);
    m_size = 0;
    if (m_capacityAndFlags >= 0)
        static_cast<hkMemoryAllocatorStub &>(hkContainerHeapAllocator_s_alloc).bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (3 << 5));
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkcdTreeQueriesStacks_Dynamic_dtor_hknpCompressedMeshShape

// @f4 0x1415d7040
namespace ns_hkcdTreeQueriesStacks_Dynamic_dtor_hknpCompressedMeshShape_2 {
namespace hkcdTreeQueriesStacks { template <int N, class T> struct Dynamic; }

class hkLifoAllocator
{
protected:
    void slowBlockFree(void* block, int numBytes);
    template <int N, class T> friend struct hkcdTreeQueriesStacks::Dynamic;
public:
    char pad[0x10];
    int slabSize;               // 0x10
    int pad14;
    char* current;              // 0x18
    char* end;                  // 0x20
    char* firstNonLifoEnd;      // 0x28
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);   // 0x20
};

namespace hkcdStaticTree
{
    class DynamicStorage5;

    template <class Storage>
    struct Tree
    {
        struct Slot
        {
            char data[0x30];
        };
    };
}

extern uint32_t hkMemoryRouter_s_memoryRouter;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);

template <typename T>
class hkLocalArray
{
public:
    T* m_data;                  // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0c
    T* m_localMemory;           // 0x10
    int m_initialCapacity;      // 0x18
};

namespace hkcdTreeQueriesStacks
{
    template <int N, class T>
    struct Dynamic
    {
        ~Dynamic();

        hkLocalArray<T> m_stack;    // 0x00
    };

    // src: PC_PDB_2019 0x1415d7040
    template <>
    Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>::~Dynamic()
    {
        typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot Slot;
        Slot* local = m_stack.m_localMemory;
        if (local == m_stack.m_data)
            m_stack.m_size = 0;
        int bytes = (m_stack.m_initialCapacity * (int)sizeof(Slot) + 127) & 0xffffff80;
        hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        int aligned = (bytes + 15) & 0xfffffff0;
        if (bytes > allocator->slabSize || (char*)local + aligned != allocator->current || allocator->firstNonLifoEnd == (char*)local)
            allocator->slowBlockFree(local, aligned);
        else
            allocator->current = (char*)local;
        int flags = m_stack.m_capacityAndFlags;
        m_stack.m_size = 0;
        if (flags >= 0)
        {
            hkMemoryAllocator& container = hkContainerHeapAllocator_s_alloc;
            container.bufFree(m_stack.m_data, (flags & 0x3fffffff) * (int)sizeof(Slot));
        }
        m_stack.m_data = 0;
        m_stack.m_capacityAndFlags = 0x80000000;
    }
}
}   // namespace ns_hkcdTreeQueriesStacks_Dynamic_dtor_hknpCompressedMeshShape_2

// @f4 0x1415d7100
namespace ns_hkcdStaticTree_DynamicStorage_hkcdStaticTree_Codec3Axis4_dtor {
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
void hkcdStaticTree_DynamicStorage_hkcdStaticTree_Codec3Axis4_dtor(ValueBuffer* buffer)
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
}   // namespace ns_hkcdStaticTree_DynamicStorage_hkcdStaticTree_Codec3Axis4_dtor

// @f4 0x1415d7160
namespace ns_hkcdStaticTree_DynamicStorage_hkcdStaticTree_Codec3Axis5_dtor {
// addr: 0x1415d7160
// src: reasoned name; array clear-and-deallocate, element size 5

class Allocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

struct Buffer {
    void* data;
    uint32_t field08;
    int32_t count;
};

void hkcdStaticTree_DynamicStorage_hkcdStaticTree_Codec3Axis5_dtor(Buffer* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 5;
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkcdStaticTree_DynamicStorage_hkcdStaticTree_Codec3Axis5_dtor

// @f4 0x1415d71c0
namespace ns_hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage4_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1415d71c0)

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
}   // namespace ns_hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage4_dtor

// @f4 0x1415d7220
namespace ns_hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage5_dtor {
// addr: 0x1415d7160
// src: reasoned name; array clear-and-deallocate, element size 5

class Allocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

struct Buffer {
    void* data;
    uint32_t field08;
    int32_t count;
};

void hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage5_dtor(Buffer* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 5;
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage5_dtor

// @f4 0x1415d7280
namespace ns_hkArray_short_hkContainerTempAllocator_dtor {
// src: PC_PDB_2019 0x1415d7280
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkContainerTempAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;
extern hkContainerTempAllocator hkContainerTempAllocator_s_alloc;


template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x1415d7280
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerTempAllocator& alloc = hkContainerTempAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x1415d7280
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerTempAllocator& alloc = hkContainerTempAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template hkArray<short, hkContainerTempAllocator>::~hkArray();
}   // namespace ns_hkArray_short_hkContainerTempAllocator_dtor

// @f4 0x1415d72e0
namespace ns_hkArray_dtor_hknpCompressedMeshShape {
// src: PC_PDB_2019 0x140060630 (twin 0x1415d72e0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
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
}   // namespace ns_hkArray_dtor_hknpCompressedMeshShape

// @f4 0x1415d7340
namespace ns_hkArray_dtor_hknpCompressedMeshShape_2 {
// src: PC_PDB_2019 0x140060630 (twin 0x1415d7340)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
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
}   // namespace ns_hkArray_dtor_hknpCompressedMeshShape_2

// @f4 0x1415d73a0
namespace ns_hkArray_dtor_hknpCompressedMeshShape_3 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1415d73a0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[12];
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
}   // namespace ns_hkArray_dtor_hknpCompressedMeshShape_3

// @f4 0x1415d7400
namespace ns_hkArray_dtor_hknpCompressedMeshShape_4 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1415d7400)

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
}   // namespace ns_hkArray_dtor_hknpCompressedMeshShape_4

// @f4 0x1415d7460
namespace ns_hkArray_hkcdStaticTree_Codec3Axis4_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1415d7460)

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
}   // namespace ns_hkArray_hkcdStaticTree_Codec3Axis4_hkContainerHeapAllocator_dtor

// @f4 0x1415d74c0
namespace ns_hkArray_hkcdStaticTree_Codec3Axis5_hkContainerHeapAllocator_dtor {
// addr: 0x1415d7160
// src: reasoned name; array clear-and-deallocate, element size 5

class Allocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

struct Buffer {
    void* data;
    uint32_t field08;
    int32_t count;
};

void hkArray_hkcdStaticTree_Codec3Axis5_hkContainerHeapAllocator_dtor(Buffer* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 5;
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_hkcdStaticTree_Codec3Axis5_hkContainerHeapAllocator_dtor

// @f4 0x1415d7520
namespace ns_hkArray_dtor_hknpCompressedMeshShape_5 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1415d7520)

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
}   // namespace ns_hkArray_dtor_hknpCompressedMeshShape_5

// @f4 0x1415d7580
namespace ns_hkArray_InternalEdgeSortingStruct_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1415d7580)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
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
}   // namespace ns_hkArray_InternalEdgeSortingStruct_hkContainerHeapAllocator_dtor

// @f4 0x1415d75e0
namespace ns_hkArray_hkcdStaticMeshTreeBase_Links_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1415d75e0)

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
}   // namespace ns_hkArray_hkcdStaticMeshTreeBase_Links_hkContainerHeapAllocator_dtor

// @f4 0x1415d7640
namespace ns_hkArray_hkcdSimdTree_Node_hkContainerHeapAllocator_dtor {
// addr: 0x1400603a0
// src: reasoned name

class Allocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

struct Buffer {
    void* data;
    uint32_t field08;
    int32_t count;
};


void hkArray_hkcdSimdTree_Node_hkContainerHeapAllocator_dtor(Buffer* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 0x70;
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_hkcdSimdTree_Node_hkContainerHeapAllocator_dtor

// @f4 0x1415d76a0
namespace ns_hkArray_dtor_hknpCompressedMeshShape_6 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1415d76a0)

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
}   // namespace ns_hkArray_dtor_hknpCompressedMeshShape_6

// @f4 0x1415d7700
namespace ns_hkArray_hkcdStaticMeshTreeBase_Primitive_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1415d7700)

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
}   // namespace ns_hkArray_hkcdStaticMeshTreeBase_Primitive_hkContainerHeapAllocator_dtor

// @f4 0x1415d7760
namespace ns_hkArray_dtor_hknpCompressedMeshShape_7 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1415d7760)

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
}   // namespace ns_hkArray_dtor_hknpCompressedMeshShape_7

// @f4 0x1415d77c0
namespace ns_hkArray_dtor_hknpCompressedMeshShape_8 {
// src: PC_PDB_2019 0x1415d77c0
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

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

struct Elem
{
	char m_pad[2096];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x1415d77c0
template <typename T, typename A>
hkArray<T, A>::~hkArray()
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
template hkArray<Elem, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_dtor_hknpCompressedMeshShape_8

// @f4 0x1415d7830
namespace ns_hkArray_hkcdStaticMeshTreeBase_Section_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x1415d7830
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

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

template <typename T, typename A>
class hkArrayIn
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayIn()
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

struct Inner
{
	char m_pad[4];
};

namespace hkcdStaticMeshTreeBase
{
	struct Section
	{
	public:
		hkArrayIn<Inner, hkContainerHeapAllocator> m_items;
		char m_pad[80];

		~Section() {}
	};
}

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x1415d7830
template <typename T, typename A>
hkArray<T, A>::~hkArray()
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
template hkArray<hkcdStaticMeshTreeBase::Section, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_hkcdStaticMeshTreeBase_Section_hkContainerHeapAllocator_dtor

// @f4 0x1415d78f0
namespace ns_hkArray_dtor_hknpCompressedMeshShape_9 {
// src: PC_PDB_2019 0x140060630 (twin 0x1415d78f0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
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
}   // namespace ns_hkArray_dtor_hknpCompressedMeshShape_9

// @f4 0x1415d7950
namespace ns_hkArray_dtor_hknpCompressedMeshShape_10 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1415d7950)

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
}   // namespace ns_hkArray_dtor_hknpCompressedMeshShape_10

// @f4 0x1415d79b0
namespace ns_hkArray_dtor_hknpCompressedMeshShape_11 {
class Object_1415d79b0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Object_1415d79b0 hkContainerHeapAllocator_s_alloc;

struct RecordBuffer {
    void* data;
    uint32_t field08;
    int32_t count;
};

void hkArray_dtor_hknpCompressedMeshShape(RecordBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 24;
        Object_1415d79b0* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_dtor_hknpCompressedMeshShape_11

// @f4 0x1415d7a10
namespace ns_hkArray_dtor_hknpCompressedMeshShape_12 {
class Object_1415d79b0;

// The heap every array's block comes from: an object with a virtual free entry.
class Object_1415d7a10 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Object_1415d79b0 hkContainerHeapAllocator_s_alloc;

// An array of pointers: its block, the number in use, and the capacity with its flag bits.
struct PointerArray {
    void** data;
    uint32_t size;
    int32_t capacityAndFlags;
};

// Empties the array, frees its block when the array owns it, and marks it as owning nothing.
void hkArray_dtor_hknpCompressedMeshShape_2(PointerArray* array)
{
    int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(capacityAndFlags & 0x3fffffff) * sizeof(void*);
        Object_1415d7a10* allocator = reinterpret_cast<Object_1415d7a10*>(&hkContainerHeapAllocator_s_alloc);
        allocator->unk20(array->data, bytes);
    }
    array->data = 0;
    array->capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_dtor_hknpCompressedMeshShape_12

// @f4 0x1415d7a70
namespace ns_hkArray_hknpCompressedMeshShapeTreeDataRun_hkContainerHeapAllocator_dtor {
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
    ~hkArray();
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
struct hknpCompressedMeshShapeTreeDataRun { uint8_t m_value[4]; };

// src: PC_PDB_2019 0x1415d7a70
template <>
hkArray<hknpCompressedMeshShapeTreeDataRun, hkContainerHeapAllocator>::~hkArray() {
    this->m_size = 0;
    releaseMemory();
}
}   // namespace ns_hkArray_hknpCompressedMeshShapeTreeDataRun_hkContainerHeapAllocator_dtor

// @f4 0x1415d7ad0
namespace ns_hkArray_dtor_hknpCompressedMeshShape_13 {
// src: PC_PDB_2019 0x1415d7ad0 (twin 0x1415d7ad0)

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
}   // namespace ns_hkArray_dtor_hknpCompressedMeshShape_13

// @f4 0x1415d7b90
namespace ns_hkArray_dtor_hknpCompressedMeshShape_14 {
// src: PC_PDB_2019 0x1415d7b90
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

template <typename K>
struct hkMapOperations
{
};

template <typename K, typename V, typename OPS>
class hkMapBase
{
public:
	void clearAndDeallocate(hkMemoryAllocator& alloc) throw();
	~hkMapBase();

	char m_pad[16];
};

template <typename K, typename V, typename OPS>
class hkPointerMap : public hkMapBase<K, V, OPS>
{
public:
	~hkPointerMap()
	{
		this->clearAndDeallocate(hkContainerHeapAllocator_s_alloc);
	}
};

template <typename T, typename A>
class hkArrayOut
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayOut();
};

// src: PC_PDB_2019 0x1415d7b90
template <typename T, typename A>
hkArrayOut<T, A>::~hkArrayOut()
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
template hkArrayOut<hkPointerMap<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> >, hkContainerHeapAllocator>::~hkArrayOut();
}   // namespace ns_hkArray_dtor_hknpCompressedMeshShape_14

// @f4 0x1415d7da0
namespace ns_hkInplaceArray_int_32_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1415d7da0)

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
}   // namespace ns_hkInplaceArray_int_32_hkContainerHeapAllocator_dtor

// @f4 0x1415d7e00
namespace ns_hkInplaceArray_dtor_hknpCompressedMeshShape {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1415d7e00)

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
}   // namespace ns_hkInplaceArray_dtor_hknpCompressedMeshShape

// @f4 0x1415d7e60
namespace ns_hkInplaceArray_dtor_hknpCompressedMeshShape_2 {
// src: PC_PDB_2019 0x1415d7e60
class Allocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Free(void* block, uint32_t size);
};
struct Item { void* data; uint32_t size; uint32_t capacity; };
struct Object { Item* data; uint32_t size; uint32_t capacity; Item embedded[64]; };
extern uint8_t hkContainerHeapAllocator_s_alloc[];
static inline Allocator* GlobalAllocator()
{ return reinterpret_cast<Allocator*>(hkContainerHeapAllocator_s_alloc); }
void hkInplaceArray_dtor_hknpCompressedMeshShape(Object* object)
{
    int i = 63;
    uint32_t* cap = &object->embedded[64].capacity;
    for (; i >= 0; --i) {
        cap -= 4;
        uint32_t c = *cap;
        *(uint32_t*)((char*)cap - 4) = 0;
        if ((int)c >= 0)
            GlobalAllocator()->Free(*(void**)((char*)cap - 12), (c & 0x3fffffff) * 12);
        *(void**)((char*)cap - 12) = 0;
        *cap = 0x80000000u;
    }
    Item* items = object->data;
    for (int index = (int)object->size - 1; index >= 0; --index) {
        Item& current = items[index];
        uint32_t cap = current.capacity;
        current.size = 0;
        if ((int)cap >= 0)
            GlobalAllocator()->Free(current.data, (cap & 0x3fffffff) * 12);
        current.data = 0;
        current.capacity = 0x80000000u;
    }
    uint32_t cc = object->capacity;
    object->size = 0;
    if ((int)cc >= 0)
        GlobalAllocator()->Free(object->data, (cc & 0x3fffffff) * 16);
    object->data = 0;
    object->capacity = 0x80000000u;
}
}   // namespace ns_hkInplaceArray_dtor_hknpCompressedMeshShape_2

// @f4 0x1415da040
namespace ns_hkArrayBase_clearAndDeallocate_hknpCompressedMeshShape_9 {
// addr: 0x1415da040
// src: reasoned -- releases a scrap-style buffer through its allocator

class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkArrayBase_clearAndDeallocate_hknpCompressedMeshShape_4(ValueBuffer* buffer, Allocator* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hknpCompressedMeshShape_9

// @f4 0x1415da0a0
namespace ns_hkArrayBase_clearAndDeallocate_hknpCompressedMeshShape_10 {
// src: PC_PDB_2019 0x1415da0a0

struct hkMemoryAllocator {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target(hkArrayBase* self, hkMemoryAllocator* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 48u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hknpCompressedMeshShape_10

// @f4 0x1415da0f0
namespace ns_hkArrayBase_clearAndDeallocate_hknpCompressedMeshShape_11 {
// src: PC_PDB_2019 0x1415da0f0

struct hkMemoryAllocator {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target(hkArrayBase* self, hkMemoryAllocator* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 24u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hknpCompressedMeshShape_11

// @f4 0x1415da140
namespace ns_hkArrayBase_clearAndDeallocate_hknpCompressedMeshShape_12 {
// addr: 0x1415da140
// src: reasoned array buffer release

class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkArrayBase_clearAndDeallocate_hknpCompressedMeshShape_5(ValueBuffer* buffer, Allocator* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hknpCompressedMeshShape_12

// @f4 0x1415da1a0
namespace ns_hkArrayBase_hknpCompressedMeshShapeTreeDataRun_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x1415da1a0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint32_t f;
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_hknpCompressedMeshShapeTreeDataRun_clearAndDeallocate

// @f4 0x1415da200
namespace ns_hkArrayBase_clearAndDeallocate_hknpCompressedMeshShape_13 {
// src: PC_PDB_2019 0x1415da200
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

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x1415da200
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template class hkArrayBase<hkArray<BuildEdge, hkContainerHeapAllocator> >;
}   // namespace ns_hkArrayBase_clearAndDeallocate_hknpCompressedMeshShape_13

// @f4 0x1415da370
namespace ns_hkArrayBase_unsigned_char_expandBy {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Appends n uninitialized elements and returns the first (POD).
    // src: PC_PDB_2019 0x1415da370
    T* _expandBy(hkMemoryAllocator& alloc, int n)
    {
        int oldsize = m_size;
        _reserve(alloc, oldsize + n);
        m_size += n;
        return m_data + oldsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};


template unsigned char* hkArrayBase<unsigned char>::_expandBy(hkMemoryAllocator& alloc, int n);
}   // namespace ns_hkArrayBase_unsigned_char_expandBy

// @f4 0x1415da3e0
namespace ns_hkArrayBase_unsigned_int_expandBy {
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
    T* _expandBy(hkMemoryAllocator& alloc, int n);
    void _reserveImpl(hkMemoryAllocator& alloc, int n) {
        const int cap = getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            hkArrayUtil::_reserve(alloc, this, cc, sizeof(T));
        }
    }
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

// src: PC_PDB_2019 0x1415da3e0
template <>
unsigned int* hkArrayBase<unsigned int>::_expandBy(hkMemoryAllocator& alloc, int n) {
    int oldsize = m_size;
    int newsize = oldsize + n;
    _reserveImpl(alloc, newsize);
    m_size += n;
    return m_data + oldsize;
}
}   // namespace ns_hkArrayBase_unsigned_int_expandBy

// @f4 0x1415da450
namespace ns_hkArrayBase_unsigned_int64_expandBy {
struct Buffer {
    uint64_t* data;
    int32_t count;
    int32_t capacity;
};

extern "C" void hkArrayUtil_reserve(uint32_t* amount, void* source, Buffer* buffer, int32_t requiredCapacity, int32_t elementSize);

uint64_t* hkArrayBase_unsigned_int64_expandBy(Buffer* object, void* source, uint32_t count)
{
    int64_t index = object->count;
    int32_t capacity = object->capacity & 0x3fffffff;
    int32_t required = (int32_t)(index + count);
    if (capacity < required) {
        capacity += capacity;
        if (required < capacity) required = capacity;
        uint32_t newCount;
        hkArrayUtil_reserve(&newCount, source, object, required, 8);
    }
    uint64_t* data = object->data;
    object->count += (int32_t)count;
    return data + index;
}
}   // namespace ns_hkArrayBase_unsigned_int64_expandBy

// @f4 0x1415da4c0
namespace ns_hkArrayBase_unsigned_int_expandOne {
struct IntArray_1415da4c0
{
    int32_t* data;
    int32_t size;
    uint32_t flags;
};

void hkArrayUtil_reserveMore(void* lock, IntArray_1415da4c0* array, uint32_t elementSize);

int32_t* hkArrayBase_unsigned_int_expandOne(IntArray_1415da4c0* array, void* lock)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, array, 4);

    return array->data + array->size++;
}
}   // namespace ns_hkArrayBase_unsigned_int_expandOne

// @f4 0x1415da510
namespace ns_hkArrayBase_expandOne_hknpCompressedMeshShape {
struct IntArray_1415da4c0;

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
    uint64_t unk50;
    uint64_t unk58;
};

struct EntryArray
{
    Object* data;
    int32_t size;
    uint32_t capacityBits;
};
void hkArrayUtil_reserveMore(void*,IntArray_1415da4c0*,uint32_t);

Object* hkArrayBase_expandOne_hknpCompressedMeshShape(EntryArray* array, void* lock)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, (IntArray_1415da4c0*)array, 0x60);

    return array->data + array->size++;
}
}   // namespace ns_hkArrayBase_expandOne_hknpCompressedMeshShape

// @f4 0x1415da560
namespace ns_hkArrayBase_expandOne_hknpCompressedMeshShape_2 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Appends one uninitialized element and returns it.
    // src: PC_PDB_2019 0x1415da560
    T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        return m_data[m_size++];
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hknpCompressedMeshShapeTree;

namespace hkcdTreeQueriesStacks
{
    struct Dynamic;
}

template<typename STACKS, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    // A pair of tree slots visited together (0x60 bytes).
    template<typename TREE_A, typename TREE_B>
    struct SlotPair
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
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::SlotPair<hknpCompressedMeshShapeTree, hknpCompressedMeshShapeTree> MeshSlotPair;
template MeshSlotPair& hkArrayBase<MeshSlotPair>::_expandOne(hkMemoryAllocator& alloc);
}   // namespace ns_hkArrayBase_expandOne_hknpCompressedMeshShape_2

// @f4 0x1415da5b0
namespace ns_hkArrayBase_InternalEdgeSortingStruct_expandOne {
// src: PC_PDB_2019 0x1415da5b0
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

struct Unnamed
{
	char m_pad[8];
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& _expandOne(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x1415da5b0
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<Unnamed>;
}   // namespace ns_hkArrayBase_InternalEdgeSortingStruct_expandOne

// @f4 0x1415da600
namespace ns_hkArrayBase_hkcdSimdTree_Node_expandOne {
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
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
};

struct EntryArray
{
    Object* data;
    int32_t size;
    uint32_t flags;
};

extern "C" void hkArrayUtil_reserveMore(void* lock, EntryArray* array, uint32_t itemSize);

Object* hkArrayBase_hkcdSimdTree_Node_expandOne(EntryArray* array, void* lock)
{
    uint32_t flags = array->flags;
    void* lockArg = lock;
    EntryArray* arrayArg = array;

    if (array->size == (int32_t)(flags & 0x3fffffff))
        hkArrayUtil_reserveMore(lockArg, arrayArg, 0x70);

    int32_t index = array->size;
    Object* entry = array->data + index;
    ++array->size;
    return entry;
}
}   // namespace ns_hkArrayBase_hkcdSimdTree_Node_expandOne

// @f4 0x1415da650
namespace ns_hkArrayBase_expandOne_hknpCompressedMeshShape_3 {
struct Entry
{
    uint8_t data[0x30];
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacity;
};

void hkArrayUtil_reserveMore(void* source, Array* array, int entrySize);

Entry* hkArrayBase_expandOne_hknpCompressedMeshShape_2(Array* array, void* source)
{
    if (array->count == (array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(source, array, sizeof(Entry));
    return array->entries + array->count++;
}
}   // namespace ns_hkArrayBase_expandOne_hknpCompressedMeshShape_3

// @f4 0x1415da6a0
namespace ns_hkArrayBase_hkcdStaticMeshTreeBase_Primitive_expandOne {
struct IntArray_1415da4c0;

struct IntArray_1415da6a0
{
    int32_t* data;
    int32_t size;
    uint32_t flags;
};
void hkArrayUtil_reserveMore(void*,IntArray_1415da4c0*,uint32_t);

int32_t* hkArrayBase_hkcdStaticMeshTreeBase_Primitive_expandOne(IntArray_1415da6a0* array, void* lock)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, (IntArray_1415da4c0*)array, 4);

    return array->data + array->size++;
}
}   // namespace ns_hkArrayBase_hkcdStaticMeshTreeBase_Primitive_expandOne

// @f4 0x1415da6f0
namespace ns_hkArrayBase_expandOne_hknpCompressedMeshShape_4 {
// src: PC_PDB_2019 0x1415da6f0
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

struct Quad
{
	char m_pad[12];
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& _expandOne(hkMemoryAllocator& alloc);
};

template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<Quad>;
}   // namespace ns_hkArrayBase_expandOne_hknpCompressedMeshShape_4

// @f4 0x1415da740
namespace ns_hkArrayBase_expandOne_hknpCompressedMeshShape_5 {
struct Entry
{
    uint8_t data[0x30];
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacity;
};

void hkArrayUtil_reserveMore(void* source, Array* array, int entrySize);

Entry* hkArrayBase_expandOne_hknpCompressedMeshShape_3(Array* array, void* source)
{
    if (array->count == (array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(source, array, sizeof(Entry));
    return array->entries + array->count++;
}
}   // namespace ns_hkArrayBase_expandOne_hknpCompressedMeshShape_5

// @f4 0x1415da790
namespace ns_hkArrayBase_expandOne_hknpCompressedMeshShape_6 {
struct Entry
{
    uint8_t data[0x30];
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacity;
};

void hkArrayUtil_reserveMore(void* source, Array* array, int entrySize);

Entry* hkArrayBase_expandOne_hknpCompressedMeshShape_4(Array* array, void* source)
{
    if (array->count == (array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(source, array, sizeof(Entry));
    return array->entries + array->count++;
}
}   // namespace ns_hkArrayBase_expandOne_hknpCompressedMeshShape_6

// @f4 0x1415da7e0
namespace ns_hkArrayBase_hknpCompressedMeshShapeTreeDataRun_expandOne {
// addr: 0x1415da7e0
// src: FUN

struct hkArrayBase
{
    int32_t* data;
    int32_t size;
    uint32_t capacityAndFlags;
};

void hkArrayUtil_reserveMore(void* allocator, hkArrayBase* array, int32_t elementSize);

int32_t* hkArrayBase_hknpCompressedMeshShapeTreeDataRun_expandOne(hkArrayBase* array, void* allocator)
{
    if (array->size == (int32_t)(array->capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(allocator, array, 4);

    return array->data + array->size++;
}
}   // namespace ns_hkArrayBase_hknpCompressedMeshShapeTreeDataRun_expandOne

// @f4 0x1415da830
namespace ns_hkArrayBase_unsigned_int64_expandOne {
// src: PC_PDB_2019 0x1415da830
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};


template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& _expandOne(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x1415da830
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<unsigned __int64>;
}   // namespace ns_hkArrayBase_unsigned_int64_expandOne

// @f4 0x1415da880
namespace ns_hkArrayBase_unsigned_char_optimizeCapacity {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

typedef unsigned int hkBool32;
typedef unsigned int hkUint32;

inline hkUint32 hkNextPowerOf2(hkUint32 in)
{
    in -= 1;
    in |= in >> 16;
    in |= in >> 8;
    in |= in >> 4;
    in |= in >> 2;
    in |= in >> 1;
    return in + 1;
}

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
    static void _reduce(hkMemoryAllocator& alloc, void* array, int sizeElem, char* inplaceMem, int requestedCapacity);
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Shrinks the buffer to the size plus numFreeElemsLeft (rounded up to a power of two unless shrinkExact).
    // src: PC_PDB_2019 0x1415da880
    void _optimizeCapacity(hkMemoryAllocator& alloc, int numFreeElemsLeft, hkBool32 shrinkExact)
    {
        int totalSize;
        if (shrinkExact)
        {
            totalSize = numFreeElemsLeft + m_size;
        }
        else
        {
            totalSize = hkNextPowerOf2(numFreeElemsLeft + m_size);
        }
        if (totalSize < getCapacity())
        {
            hkArrayUtil::_reduce(alloc, this, sizeof(T), 0, totalSize);
        }
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};


template void hkArrayBase<unsigned char>::_optimizeCapacity(hkMemoryAllocator& alloc, int numFreeElemsLeft, hkBool32 shrinkExact);
}   // namespace ns_hkArrayBase_unsigned_char_optimizeCapacity

// @f4 0x1415da8f0
namespace ns_hkArrayBase_unsigned_short_optimizeCapacity {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

typedef unsigned int hkBool32;
typedef unsigned int hkUint32;

inline hkUint32 hkNextPowerOf2(hkUint32 in)
{
    in -= 1;
    in |= in >> 16;
    in |= in >> 8;
    in |= in >> 4;
    in |= in >> 2;
    in |= in >> 1;
    return in + 1;
}

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
    static void _reduce(hkMemoryAllocator& alloc, void* array, int sizeElem, char* inplaceMem, int requestedCapacity);
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Shrinks the buffer to the size plus numFreeElemsLeft (rounded up to a power of two unless shrinkExact).
    // src: PC_PDB_2019 0x1415da8f0
    void _optimizeCapacity(hkMemoryAllocator& alloc, int numFreeElemsLeft, hkBool32 shrinkExact)
    {
        int totalSize;
        if (shrinkExact)
        {
            totalSize = numFreeElemsLeft + m_size;
        }
        else
        {
            totalSize = hkNextPowerOf2(numFreeElemsLeft + m_size);
        }
        if (totalSize < getCapacity())
        {
            hkArrayUtil::_reduce(alloc, this, sizeof(T), 0, totalSize);
        }
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};


template void hkArrayBase<unsigned short>::_optimizeCapacity(hkMemoryAllocator& alloc, int numFreeElemsLeft, hkBool32 shrinkExact);
}   // namespace ns_hkArrayBase_unsigned_short_optimizeCapacity

// @f4 0x1415da960
namespace ns_hkArrayBase_unsigned_int_optimizeCapacity {
// hkArrayBase<unsigned int>::_optimizeCapacity  // src: PDB 1.10.155

// The engine's dynamic array header (Havok hkArrayBase): data, count, capacity with flags.
class hkMemoryAllocator;

struct hkArrayBase
{
    unsigned int* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkArrayUtil
{
public:
    static void _reduce(hkMemoryAllocator& allocator, void* array, int elementSize, char* data, int newCapacity);
};

static inline unsigned int hkNextPowerOfTwo(unsigned int value)
{
    --value;
    value |= value >> 16;
    value |= value >> 8;
    value |= value >> 4;
    value |= value >> 2;
    value |= value >> 1;
    return value + 1;
}

void hkArrayBase_unsigned_int_optimizeCapacity(hkArrayBase* self, hkMemoryAllocator& allocator, int spare, int useExactCapacity)
{
    int newCapacity;
    if ( useExactCapacity )
    {
        newCapacity = self->m_size + spare;
    }
    else
    {
        newCapacity = hkNextPowerOfTwo(self->m_size + spare);
    }

    if ( newCapacity < (self->m_capacityAndFlags & 0x3FFFFFFF) )
    {
        hkArrayUtil::_reduce(allocator, self, sizeof(unsigned int), 0, newCapacity);
    }
}
}   // namespace ns_hkArrayBase_unsigned_int_optimizeCapacity

// @f4 0x1415da9d0
namespace ns_hkArrayBase_hkcdStaticTree_Codec3Axis4_optimizeCapacity {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

typedef unsigned int hkBool32;
typedef unsigned int hkUint32;

inline hkUint32 hkNextPowerOf2(hkUint32 in)
{
    in -= 1;
    in |= in >> 16;
    in |= in >> 8;
    in |= in >> 4;
    in |= in >> 2;
    in |= in >> 1;
    return in + 1;
}

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
    static void _reduce(hkMemoryAllocator& alloc, void* array, int sizeElem, char* inplaceMem, int requestedCapacity);
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Shrinks the buffer to the size plus numFreeElemsLeft (rounded up to a power of two unless shrinkExact).
    // src: PC_PDB_2019 0x1415da9d0
    void _optimizeCapacity(hkMemoryAllocator& alloc, int numFreeElemsLeft, hkBool32 shrinkExact)
    {
        int totalSize;
        if (shrinkExact)
        {
            totalSize = numFreeElemsLeft + m_size;
        }
        else
        {
            totalSize = hkNextPowerOf2(numFreeElemsLeft + m_size);
        }
        if (totalSize < getCapacity())
        {
            hkArrayUtil::_reduce(alloc, this, sizeof(T), 0, totalSize);
        }
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkcdStaticTree {
struct Codec3Axis4
{
    uint32_t unk00;
};
}

template void hkArrayBase<hkcdStaticTree::Codec3Axis4>::_optimizeCapacity(hkMemoryAllocator& alloc, int numFreeElemsLeft, hkBool32 shrinkExact);
}   // namespace ns_hkArrayBase_hkcdStaticTree_Codec3Axis4_optimizeCapacity

// @f4 0x1415daa40
namespace ns_hkArrayBase_hkcdStaticTree_Codec3Axis5_optimizeCapacity {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

typedef unsigned int hkBool32;
typedef unsigned int hkUint32;

inline hkUint32 hkNextPowerOf2(hkUint32 in)
{
    in -= 1;
    in |= in >> 16;
    in |= in >> 8;
    in |= in >> 4;
    in |= in >> 2;
    in |= in >> 1;
    return in + 1;
}

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
    static void _reduce(hkMemoryAllocator& alloc, void* array, int sizeElem, char* inplaceMem, int requestedCapacity);
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Shrinks the buffer to the size plus numFreeElemsLeft (rounded up to a power of two unless shrinkExact).
    // src: PC_PDB_2019 0x1415daa40
    void _optimizeCapacity(hkMemoryAllocator& alloc, int numFreeElemsLeft, hkBool32 shrinkExact)
    {
        int totalSize;
        if (shrinkExact)
        {
            totalSize = numFreeElemsLeft + m_size;
        }
        else
        {
            totalSize = hkNextPowerOf2(numFreeElemsLeft + m_size);
        }
        if (totalSize < getCapacity())
        {
            hkArrayUtil::_reduce(alloc, this, sizeof(T), 0, totalSize);
        }
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkcdStaticTree {
struct Codec3Axis5
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t unk02;
    uint8_t unk03;
    uint8_t unk04;
};
}

template void hkArrayBase<hkcdStaticTree::Codec3Axis5>::_optimizeCapacity(hkMemoryAllocator& alloc, int numFreeElemsLeft, hkBool32 shrinkExact);
}   // namespace ns_hkArrayBase_hkcdStaticTree_Codec3Axis5_optimizeCapacity

// @f4 0x1415daab0
namespace ns_hkArrayBase_hkcdStaticMeshTreeBase_Primitive_optimizeCapacity {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

typedef unsigned int hkBool32;
typedef unsigned int hkUint32;

inline hkUint32 hkNextPowerOf2(hkUint32 in)
{
    in -= 1;
    in |= in >> 16;
    in |= in >> 8;
    in |= in >> 4;
    in |= in >> 2;
    in |= in >> 1;
    return in + 1;
}

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
    static void _reduce(hkMemoryAllocator& alloc, void* array, int sizeElem, char* inplaceMem, int requestedCapacity);
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Shrinks the buffer to the size plus numFreeElemsLeft (rounded up to a power of two unless shrinkExact).
    // src: PC_PDB_2019 0x1415daab0
    void _optimizeCapacity(hkMemoryAllocator& alloc, int numFreeElemsLeft, hkBool32 shrinkExact)
    {
        int totalSize;
        if (shrinkExact)
        {
            totalSize = numFreeElemsLeft + m_size;
        }
        else
        {
            totalSize = hkNextPowerOf2(numFreeElemsLeft + m_size);
        }
        if (totalSize < getCapacity())
        {
            hkArrayUtil::_reduce(alloc, this, sizeof(T), 0, totalSize);
        }
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkcdStaticMeshTreeBase {
struct Primitive
{
    uint32_t unk00;
};
}

template void hkArrayBase<hkcdStaticMeshTreeBase::Primitive>::_optimizeCapacity(hkMemoryAllocator& alloc, int numFreeElemsLeft, hkBool32 shrinkExact);
}   // namespace ns_hkArrayBase_hkcdStaticMeshTreeBase_Primitive_optimizeCapacity

// @f4 0x1415dab20
namespace ns_hkArrayBase_optimizeCapacity {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

typedef unsigned int hkBool32;
typedef unsigned int hkUint32;

inline hkUint32 hkNextPowerOf2(hkUint32 in)
{
    in -= 1;
    in |= in >> 16;
    in |= in >> 8;
    in |= in >> 4;
    in |= in >> 2;
    in |= in >> 1;
    return in + 1;
}

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
    static void _reduce(hkMemoryAllocator& alloc, void* array, int sizeElem, char* inplaceMem, int requestedCapacity);
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Shrinks the buffer to the size plus numFreeElemsLeft (rounded up to a power of two unless shrinkExact).
    // src: PC_PDB_2019 0x1415dab20
    void _optimizeCapacity(hkMemoryAllocator& alloc, int numFreeElemsLeft, hkBool32 shrinkExact)
    {
        int totalSize;
        if (shrinkExact)
        {
            totalSize = numFreeElemsLeft + m_size;
        }
        else
        {
            totalSize = hkNextPowerOf2(numFreeElemsLeft + m_size);
        }
        if (totalSize < getCapacity())
        {
            hkArrayUtil::_reduce(alloc, this, sizeof(T), 0, totalSize);
        }
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkcdStaticMeshTreeBase { namespace Connectivity {
struct SectionHeader
{
    uint64_t unk00;
};
} }

template void hkArrayBase<hkcdStaticMeshTreeBase::Connectivity::SectionHeader>::_optimizeCapacity(hkMemoryAllocator& alloc, int numFreeElemsLeft, hkBool32 shrinkExact);
}   // namespace ns_hkArrayBase_optimizeCapacity

// @f4 0x1415dab90
namespace ns_hkArrayBase_hknpCompressedMeshShapeTreeDataRun_optimizeCapacity {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

typedef unsigned int hkBool32;
typedef unsigned int hkUint32;

inline hkUint32 hkNextPowerOf2(hkUint32 in)
{
    in -= 1;
    in |= in >> 16;
    in |= in >> 8;
    in |= in >> 4;
    in |= in >> 2;
    in |= in >> 1;
    return in + 1;
}

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
    static void _reduce(hkMemoryAllocator& alloc, void* array, int sizeElem, char* inplaceMem, int requestedCapacity);
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Shrinks the buffer to the size plus numFreeElemsLeft (rounded up to a power of two unless shrinkExact).
    // src: PC_PDB_2019 0x1415dab90
    void _optimizeCapacity(hkMemoryAllocator& alloc, int numFreeElemsLeft, hkBool32 shrinkExact)
    {
        int totalSize;
        if (shrinkExact)
        {
            totalSize = numFreeElemsLeft + m_size;
        }
        else
        {
            totalSize = hkNextPowerOf2(numFreeElemsLeft + m_size);
        }
        if (totalSize < getCapacity())
        {
            hkArrayUtil::_reduce(alloc, this, sizeof(T), 0, totalSize);
        }
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hknpCompressedMeshShapeTreeDataRun
{
    uint32_t unk00;
};

template void hkArrayBase<hknpCompressedMeshShapeTreeDataRun>::_optimizeCapacity(hkMemoryAllocator& alloc, int numFreeElemsLeft, hkBool32 shrinkExact);
}   // namespace ns_hkArrayBase_hknpCompressedMeshShapeTreeDataRun_optimizeCapacity

// @f4 0x1415dac00
namespace ns_hkArrayBase_unsigned_int64_optimizeCapacity {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

typedef unsigned int hkBool32;
typedef unsigned int hkUint32;

inline hkUint32 hkNextPowerOf2(hkUint32 in)
{
    in -= 1;
    in |= in >> 16;
    in |= in >> 8;
    in |= in >> 4;
    in |= in >> 2;
    in |= in >> 1;
    return in + 1;
}

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
    static void _reduce(hkMemoryAllocator& alloc, void* array, int sizeElem, char* inplaceMem, int requestedCapacity);
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Shrinks the buffer to the size plus numFreeElemsLeft (rounded up to a power of two unless shrinkExact).
    // src: PC_PDB_2019 0x1415dac00
    void _optimizeCapacity(hkMemoryAllocator& alloc, int numFreeElemsLeft, hkBool32 shrinkExact)
    {
        int totalSize;
        if (shrinkExact)
        {
            totalSize = numFreeElemsLeft + m_size;
        }
        else
        {
            totalSize = hkNextPowerOf2(numFreeElemsLeft + m_size);
        }
        if (totalSize < getCapacity())
        {
            hkArrayUtil::_reduce(alloc, this, sizeof(T), 0, totalSize);
        }
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};


template void hkArrayBase<unsigned __int64>::_optimizeCapacity(hkMemoryAllocator& alloc, int numFreeElemsLeft, hkBool32 shrinkExact);
}   // namespace ns_hkArrayBase_unsigned_int64_optimizeCapacity

// @f4 0x1415dac70
namespace ns_hkArrayBase_pushBack_hknpCompressedMeshShape {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
};

struct Object3
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
};

void hkArrayUtil_reserveMore(void*, Object*, int);

void hkArrayBase_pushBack_hknpCompressedMeshShape(Object* apArg1, void* apArg2, Object2* apArg3)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(apArg2, apArg1, 0xc);
    }
    if (((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 12) != 0)
    {
        Object3* sub = (Object3*)((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 12);
        sub->m0 = apArg3->m0;
        sub->m4 = apArg3->m4;
        sub->m8 = apArg3->m8;
    }
    ++apArg1->m8;
}
}   // namespace ns_hkArrayBase_pushBack_hknpCompressedMeshShape

// @f4 0x1415dace0
namespace ns_hkArrayBase_pushBack_hknpCompressedMeshShape_2 {
struct IntArray_1415da4c0;
class Object_1415d79b0;

struct Object_1415dace0
{
    __m128 unk00;
    __m128 unk10;
    uint64_t unk20;
    uint64_t unk28;
};

struct EntryArray
{
    Object_1415dace0* data;
    int32_t size;
    uint32_t capacity;
};

extern Object_1415d79b0 hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,IntArray_1415da4c0*,uint32_t);

void hkArrayBase_pushBack_hknpCompressedMeshShape_2(EntryArray* array, void* lock, const Object_1415dace0* entry)
{
    if (array->size == (int32_t)(array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, (IntArray_1415da4c0*)array, 0x30);

    Object_1415dace0* slot = array->data + array->size;
    slot->unk00 = entry->unk00;
    slot->unk10 = entry->unk10;
    slot->unk20 = entry->unk20;
    slot->unk28 = entry->unk28;

    ++array->size;
}
}   // namespace ns_hkArrayBase_pushBack_hknpCompressedMeshShape_2

// @f4 0x1415dad50
namespace ns_hkArrayBase_pushBack_hknpCompressedMeshShape_3 {
struct IntArray_1415da4c0;

struct Object {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct EntryArray {
    Object* items;
    int32_t size;
    uint32_t sizeAndFlags;
};
void hkArrayUtil_reserveMore(void*,IntArray_1415da4c0*,uint32_t);

void hkArrayBase_pushBack_hknpCompressedMeshShape_3(EntryArray* array, void* lock, const Object* entry)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, (IntArray_1415da4c0*)array, 0x18);

    Object* slot = &array->items[array->size];
    if (slot != 0)
    {
        slot->unk00 = entry->unk00;
        slot->unk08 = entry->unk08;
        slot->unk10 = entry->unk10;
    }
    ++array->size;
}
}   // namespace ns_hkArrayBase_pushBack_hknpCompressedMeshShape_3

// @f4 0x1415dadc0
namespace ns_hkArrayBase_hkVector4f_pushBack {
struct Object;

struct Object
{
    void* m0;
    int m8;
    int mc;
};

void hkArrayUtil_reserveMore(void*, Object*, int);

void hkArrayBase_hkVector4f_pushBack(Object* apArg1, void* apArg2, __m128 aArg3)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(apArg2, apArg1, 0x10);
    }
    void* value2 = (uint8_t*)apArg1->m0 + ((__int64)apArg1->m8 * 16);
    _mm_store_ps((float*)value2, aArg3);
    apArg1->m8 = apArg1->m8 + 1;
}
}   // namespace ns_hkArrayBase_hkVector4f_pushBack

// @f4 0x1415dae10
namespace ns_hkArrayBase_unsigned_char_reserve {
// src: Havok 2014.1.0 SDK, Common/Base/Types/hkBaseTypes.h (hkResult), Common/Base/Container/Array/hkArray.h and
// hkArray.inl (hkArrayBase::_reserve, getCapacity), Common/Base/Container/Array/hkArrayUtil.h
// src: PC_PDB_2019 0x1415dae10 (hkArrayBase<unsigned char>::_reserve), 0x1414d7140 (hkArrayUtil::_reserve)
class hkMemoryAllocator;

enum hkResultEnum
{
    HK_SUCCESS = 0,
};

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) { m_enum = b; }

    hkResultEnum m_enum;
};

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& a, void* array, int reqElem, int sizeElem);
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    hkResult _reserve(hkMemoryAllocator& alloc, int n);

    uint8_t unknown000[0xc];
    int m_capacityAndFlags;
};

template <typename T>
hkResult hkArrayBase<T>::_reserve(hkMemoryAllocator& alloc, int n)
{
    const int capacity = getCapacity();
    if (capacity < n)
    {
        int cap2 = 2 * capacity;
        int newSize = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
    }

    return HK_SUCCESS;
}

template hkResult hkArrayBase<unsigned char>::_reserve(hkMemoryAllocator& alloc, int n);
}   // namespace ns_hkArrayBase_unsigned_char_reserve

// @f4 0x1415dae60
namespace ns_hkArrayBase_int_reserve {
struct HashSlot_1415daff0;
struct HashTable_1415daff0;

struct HashSlot_1415dae60
{
    uint32_t value;
};

struct HashTable_1415dae60
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_1415daff0*,void*,HashTable_1415daff0*,int,int);

HashSlot_1415dae60* hkArrayBase_int_reserve(HashTable_1415dae60* table, HashSlot_1415dae60* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_1415daff0*)slot, key, (HashTable_1415daff0*)table, capacity, 4);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_int_reserve

// @f4 0x1415daeb0
namespace ns_hkArrayBase_reserve_hknpCompressedMeshShape {
struct HashSlot_1415daff0;
struct HashTable_1415daff0;

struct HashSlot_1415daeb0
{
    uint32_t value;
};

struct HashTable_1415daeb0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_1415daff0*,void*,HashTable_1415daff0*,int,int);

HashSlot_1415daeb0* hkArrayBase_reserve_hknpCompressedMeshShape(HashTable_1415daeb0* table, HashSlot_1415daeb0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_1415daff0*)slot, key, (HashTable_1415daff0*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_reserve_hknpCompressedMeshShape

// @f4 0x1415daf00
namespace ns_hkArrayBase_reserve_hknpCompressedMeshShape_2 {
struct HashSlot_1415daff0;
struct HashTable_1415daff0;

struct HashSlot_1415daf00
{
    uint32_t value;
};

struct HashTable_1415daf00
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_1415daff0*,void*,HashTable_1415daff0*,int,int);

HashSlot_1415daf00* hkArrayBase_reserve_hknpCompressedMeshShape_2(HashTable_1415daf00* table, HashSlot_1415daf00* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_1415daff0*)slot, key, (HashTable_1415daff0*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_reserve_hknpCompressedMeshShape_2

// @f4 0x1415daf50
namespace ns_hkArrayBase_hkcdStaticTree_Codec3Axis4_reserve {
struct HashSlot_1415daff0;
struct HashTable_1415daff0;

struct HashSlot_1415daf50
{
    uint32_t value;
};

struct HashTable_1415daf50
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_1415daff0*,void*,HashTable_1415daff0*,int,int);

HashSlot_1415daf50* hkArrayBase_hkcdStaticTree_Codec3Axis4_reserve(HashTable_1415daf50* table, HashSlot_1415daf50* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_1415daff0*)slot, key, (HashTable_1415daff0*)table, capacity, 4);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkcdStaticTree_Codec3Axis4_reserve

// @f4 0x1415dafa0
namespace ns_hkArrayBase_hkcdStaticTree_Codec3Axis5_reserve {
struct HashSlot_1415daff0;
struct HashTable_1415daff0;

struct HashSlot_1415dafa0
{
    uint32_t value;
};

struct HashTable_1415dafa0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_1415daff0*,void*,HashTable_1415daff0*,int,int);

HashSlot_1415dafa0* hkArrayBase_hkcdStaticTree_Codec3Axis5_reserve(HashTable_1415dafa0* table, HashSlot_1415dafa0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_1415daff0*)slot, key, (HashTable_1415daff0*)table, capacity, 5);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkcdStaticTree_Codec3Axis5_reserve

// @f4 0x1415daff0
namespace ns_hkArrayBase_reserve_hknpCompressedMeshShape_3 {
struct HashSlot_1415daff0
{
    uint32_t value;
};

struct HashTable_1415daff0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot_1415daff0* slot, void* key, HashTable_1415daff0* table, int capacity, int mode);

HashSlot_1415daff0* hkArrayBase_reserve_hknpCompressedMeshShape_3(HashTable_1415daff0* table, HashSlot_1415daff0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 0xc);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_reserve_hknpCompressedMeshShape_3

// @f4 0x1415db040
namespace ns_hkArrayBase_InternalEdgeSortingStruct_reserve {
struct HashSlot_1415daff0;
struct HashTable_1415daff0;

struct HashSlot_1415db040
{
    uint32_t value;
};

struct HashTable_1415db040
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_1415daff0*,void*,HashTable_1415daff0*,int,int);

HashSlot_1415db040* hkArrayBase_InternalEdgeSortingStruct_reserve(HashTable_1415db040* table, HashSlot_1415db040* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_1415daff0*)slot, key, (HashTable_1415daff0*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_InternalEdgeSortingStruct_reserve

// @f4 0x1415db090
namespace ns_hkArrayBase_hkcdStaticMeshTreeBase_Links_reserve {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[12];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1415db090
template <>
hkResult hkArrayBase<Elem>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_hkcdStaticMeshTreeBase_Links_reserve

// @f4 0x1415db0e0
namespace ns_hkArrayBase_hkcdSimdTree_Node_reserve {
struct HashSlot_1415daff0;
struct HashTable_1415daff0;

struct HashSlot_1415db0e0
{
    uint32_t value;
};

struct HashTable_1415db0e0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_1415daff0*,void*,HashTable_1415daff0*,int,int);

HashSlot_1415db0e0* hkArrayBase_hkcdSimdTree_Node_reserve(HashTable_1415db0e0* table, HashSlot_1415db0e0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_1415daff0*)slot, key, (HashTable_1415daff0*)table, capacity, 0x70);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkcdSimdTree_Node_reserve

// @f4 0x1415db130
namespace ns_hkArrayBase_hkcdStaticMeshTreeBase_Primitive_reserve {
struct HashSlot_1415daff0;
struct HashTable_1415daff0;

struct HashSlot_1415db130
{
    uint32_t value;
};

struct HashTable_1415db130
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_1415daff0*,void*,HashTable_1415daff0*,int,int);

HashSlot_1415db130* hkArrayBase_hkcdStaticMeshTreeBase_Primitive_reserve(HashTable_1415db130* table, HashSlot_1415db130* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_1415daff0*)slot, key, (HashTable_1415daff0*)table, capacity, 4);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkcdStaticMeshTreeBase_Primitive_reserve

// @f4 0x1415db180
namespace ns_hkArrayBase_reserve_hknpCompressedMeshShape_4 {
struct HashSlot_1415daff0;
struct HashTable_1415daff0;
struct HashSlot_1415db090;
struct HashTable_1415db090;

struct HashSlot_1415db180
{
    uint32_t value;
};

struct HashTable_1415db180
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_1415daff0*,void*,HashTable_1415daff0*,int,int);

HashSlot_1415db180* hkArrayBase_reserve_hknpCompressedMeshShape_4(HashTable_1415db180* table, HashSlot_1415db180* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_1415daff0*)((HashSlot_1415db090*)slot), key, (HashTable_1415daff0*)((HashTable_1415db090*)table), capacity, 0xc);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_reserve_hknpCompressedMeshShape_4

// @f4 0x1415db1d0
namespace ns_hkArrayBase_hkcdStaticMeshTreeBase_Section_reserve {
struct HashSlot_1415daff0;
struct HashTable_1415daff0;

struct HashSlot_1415db1d0
{
    uint32_t value;
};

struct HashTable_1415db1d0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_1415daff0*,void*,HashTable_1415daff0*,int,int);

HashSlot_1415db1d0* hkArrayBase_hkcdStaticMeshTreeBase_Section_reserve(HashTable_1415db1d0* table, HashSlot_1415db1d0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_1415daff0*)slot, key, (HashTable_1415daff0*)table, capacity, 0x60);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkcdStaticMeshTreeBase_Section_reserve

// @f4 0x1415db220
namespace ns_hkArrayBase_hkcdStaticMeshTreeBase_Connectivity_SectionHeader_reserve {
struct HashSlot_1415daff0;
struct HashTable_1415daff0;

struct HashSlot_1415db220
{
    uint32_t value;
};

struct HashTable_1415db220
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_1415daff0*,void*,HashTable_1415daff0*,int,int);

HashSlot_1415db220* hkArrayBase_hkcdStaticMeshTreeBase_Connectivity_SectionHeader_reserve(HashTable_1415db220* table, HashSlot_1415db220* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_1415daff0*)slot, key, (HashTable_1415daff0*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkcdStaticMeshTreeBase_Connectivity_SectionHeader_reserve

// @f4 0x1415db270
namespace ns_hkArrayBase_hkGeometry_Triangle_reserve {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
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
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1415db270
template <>
hkResult hkArrayBase<Elem>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_hkGeometry_Triangle_reserve

// @f4 0x1415db2c0
namespace ns_hkArrayBase_hkPointerMap_int_int_hkContainerHeapAllocator_reserve {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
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
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1415db2c0
template <>
hkResult hkArrayBase<Elem>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_hkPointerMap_int_int_hkContainerHeapAllocator_reserve

// @f4 0x1415db340
namespace ns_hkArrayBase_unsigned_char_setSize_hkMemoryAllocator_int_u_char {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }

    // Allocates room for at least numInOut elements and returns how many fit.
    template <class T>
    T* _bufAlloc(int& numInOut)
    {
        int numBytes = numInOut * int(sizeof(T));
        T* p = static_cast<T*>(bufAlloc(numBytes));
        numInOut = numBytes / int(sizeof(T));
        return p;
    }
};

namespace hkTrait
{
template <bool B>
struct TraitBool
{
    enum
    {
        result = B
    };
};
}

struct hkResult
{
    enum hkResultEnum
    {
        HK_SUCCESS,
        HK_FAILURE
    };

    hkResult(hkResultEnum e) : m_enum(e) {}

    hkResultEnum m_enum;
};

struct hkArrayUtil
{
    // Destroys n elements, last first.
    template <class T>
    static __forceinline void destruct(T* ptr, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            ptr[i].~T();
    }

    // Copy-constructs n plain-data elements from one value.
    template <class T>
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    // Copies n plain-data elements.
    template <class T>
    static __forceinline void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }

    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>);

public:

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template <class T>
__forceinline void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(T)));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template <class T>
__forceinline void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n, const T& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(T)));
    }
    hkArrayUtil::destruct<T>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, n - m_size, fill);
    m_size = n;
}

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& t);
    void clearAndDeallocate();
    T* expandBy(int n);
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::pushBack(const T& t)
{
    this->_pushBack(Allocator::get(), t);
}

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    this->_clearAndDeallocate(Allocator::get());
}

template <class T, class Allocator>
__forceinline T* hkArray<T, Allocator>::expandBy(int n)
{
    const int oldSize = this->m_size;
    const int newSize = oldSize + n;
    const int cap = this->getCapacity();
    if (cap < newSize)
    {
        int cap2 = 2 * cap;
        hkArrayUtil::_reserve(Allocator::get(), this, (newSize < cap2) ? cap2 : newSize, int(sizeof(T)));
    }
    this->m_size += n;
    return this->m_data + oldSize;
}

// src: PC_PDB_2019 0x1415db340
template <>
void hkArrayBase<unsigned char>::_setSize(hkMemoryAllocator& alloc, int n, unsigned char const& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(unsigned char)));
    }
    hkArrayUtil::destruct<unsigned char>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<unsigned char>(m_data + m_size, n - m_size, fill);
    m_size = n;
}
}   // namespace ns_hkArrayBase_unsigned_char_setSize_hkMemoryAllocator_int_u_char

// @f4 0x1415db3d0
namespace ns_hkArrayBase_int_setSize_hkMemoryAllocator_int {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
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
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1415db3d0
template <>
void hkArrayBase<Elem>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArrayBase_int_setSize_hkMemoryAllocator_int

// @f4 0x1415db430
namespace ns_hkArrayBase_setSize_hknpCompressedMeshShape {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

enum hkResult
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

extern void hkArrayUtil_reserve(hkResult* result, hkMemoryAllocator& alloc, void* array, int capacity, int elementSize);

struct hkcdStaticMeshTreeDynamicTree;

struct hkArrayBaseDynamicTreePtr
{
    hkcdStaticMeshTreeDynamicTree** m_data;
    int m_size;
    int m_capacityAndFlags;

    void _setSize(hkMemoryAllocator& alloc, int n, hkcdStaticMeshTreeDynamicTree* const& fill);
};

// src: PC_PDB_2019 0x1415db430
void hkArrayBaseDynamicTreePtr::_setSize(hkMemoryAllocator& alloc, int n, hkcdStaticMeshTreeDynamicTree* const& fill)
{
    int capacity = m_capacityAndFlags & 0x3fffffff;
    if (capacity < n) {
        int doubled = capacity + capacity;
        hkResult result;
        hkArrayUtil_reserve(&result, alloc, this, n < doubled ? doubled : n, 8);
    }
    int added = n - m_size;
    hkcdStaticMeshTreeDynamicTree** dst = m_data + m_size;
    for (int i = 0; i < added; i++)
        dst[i] = fill;
    m_size = n;
}
}   // namespace ns_hkArrayBase_setSize_hknpCompressedMeshShape

// @f4 0x1415db4c0
namespace ns_hkArrayBase_setSize_hknpCompressedMeshShape_2 {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Resizes to n elements, filling new ones with a copy of fill.
    // src: PC_PDB_2019 0x1415db4c0
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill)
    {
        _reserve(alloc, n);
        const int numToAdd = n - m_size;
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, numToAdd, fill);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hknpCompressedMeshShapeInternals { namespace GeometryProvider {
struct PrimitiveCache;
} }

template void hkArrayBase<hknpCompressedMeshShapeInternals::GeometryProvider::PrimitiveCache*>::_setSize(hkMemoryAllocator& alloc, int n, hknpCompressedMeshShapeInternals::GeometryProvider::PrimitiveCache* const& fill);
}   // namespace ns_hkArrayBase_setSize_hknpCompressedMeshShape_2

// @f4 0x1415db550
namespace ns_hkArrayBase_hkcdStaticTree_Codec3Axis4_setSize {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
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
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1415db550
template <>
void hkArrayBase<Elem>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArrayBase_hkcdStaticTree_Codec3Axis4_setSize

// @f4 0x1415db5b0
namespace ns_hkArrayBase_hkcdStaticTree_Codec3Axis5_setSize {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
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
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1415db5b0
template <>
void hkArrayBase<Elem>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArrayBase_hkcdStaticTree_Codec3Axis5_setSize

// @f4 0x1415db6a0
namespace ns_hkArrayBase_hkcdSimdTree_Node_setSize {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[112];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1415db6a0
template <>
void hkArrayBase<Elem>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArrayBase_hkcdSimdTree_Node_setSize

// @f4 0x1415db700
namespace ns_hkArrayBase_hkcdStaticMeshTreeBase_Primitive_setSize {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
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
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1415db700
template <>
void hkArrayBase<Elem>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArrayBase_hkcdStaticMeshTreeBase_Primitive_setSize

// @f4 0x1415db760
namespace ns_hkArrayBase_setSize_hkMemoryAllocator_int_hknpCompressedMeshShape {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[12];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1415db760
template <>
void hkArrayBase<Elem>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArrayBase_setSize_hkMemoryAllocator_int_hknpCompressedMeshShape

// @f4 0x1415db7c0
namespace ns_hkArrayBase_hkcdStaticMeshTreeBase_Section_setSize {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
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

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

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

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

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

    // Resizes to n elements, destroying removed ones and default-constructing new ones.
    // src: PC_PDB_2019 0x1415db7c0
    void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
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
    hkArray()
    {
        this->m_data = 0;
        this->m_size = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};


class hkVector4f
{
public:
    void setNeg4(const hkVector4f& v)
    {
        __m128i mask = _mm_insert_epi16(_mm_setzero_si128(), 0x8000, 0x1);
        mask = _mm_shuffle_epi32(mask, 0x0);
        m_quad = _mm_xor_ps(_mm_castsi128_ps(mask), v.m_quad);
    }

    __m128 m_quad;
};

// The (HK_REAL_MAX x4) hkVector4f constant in the game's data.
extern const hkVector4f g_vectorfConstants_33_m128_f32_0;

class hkAabb
{
public:
    void setEmpty()
    {
        m_min.m_quad = g_vectorfConstants_33_m128_f32_0.m_quad;
        m_max.setNeg4(m_min);
    }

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
        Section()
        {
            m_domain.setEmpty();
        }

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

template void hkArrayBase<hkcdStaticMeshTreeBase::Section>::_setSize(hkMemoryAllocator& alloc, int n);
}   // namespace ns_hkArrayBase_hkcdStaticMeshTreeBase_Section_setSize

// @f4 0x1415db8f0
namespace ns_hkArrayBase_hkcdStaticMeshTreeBase_Connectivity_SectionHeader_setSize {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1415db8f0
template <>
void hkArrayBase<Elem>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArrayBase_hkcdStaticMeshTreeBase_Connectivity_SectionHeader_setSize

// @f4 0x1415dba30
namespace ns_hkArrayBase_hkVector4f_setSize_hkMemoryAllocator_int {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h,
// Common/Base/Types/hkBaseTypes.h
// src: PC_PDB_2019 0x1415dba30 (void hkArrayBase<class hkVector4f>::_setSize(class hkMemoryAllocator &,int)); 0x1414d7140 (hkArrayUtil::_reserve)

class hkVector4f
{
    uint8_t unknown000[0x10];
};

class hkMemoryAllocator;

enum hkResultEnum
{
    HK_SUCCESS = 0,
};

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) { m_enum = b; }

    hkResultEnum m_enum;
};

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& a, void* array, int reqElem, int sizeElem);
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    hkResult _reserve(hkMemoryAllocator& alloc, int n)
    {
    const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }

        return HK_SUCCESS;
    }
    void _setSize(hkMemoryAllocator& alloc, int n);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n)
{
    _reserve(alloc, n);
    m_size = n;
}

template void hkArrayBase<hkVector4f>::_setSize(hkMemoryAllocator& alloc, int n);
}   // namespace ns_hkArrayBase_hkVector4f_setSize_hkMemoryAllocator_int

// @f4 0x1415dba90
namespace ns_hkArrayBase_unsigned_int64_setSize_hkMemoryAllocator_int {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1415dba90
template <>
void hkArrayBase<Elem>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArrayBase_unsigned_int64_setSize_hkMemoryAllocator_int

// @f4 0x1415dd570
namespace ns_hkcdStaticMeshTree_CustomGeometryConverter_appendVerticesAsConvexHull {
extern "C" unsigned char hkGeometry_vftable[];
extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];
extern "C" __int64 hkgpConvexHull_BuildConfig_ctor(__int64);
extern "C" void hkgpConvexHull_ctor(__int64);
extern "C" void hkgpConvexHull_dtor(__int64);
extern "C" int hkgpConvexHull_build_hkVector4f_int_hkgpConvexHull_BuildConfig(__int64, __int64, int, __int64);
extern "C" void hkgpConvexHull_generateGeometry(__int64, int, __int64, int, unsigned char);
extern "C" void hkGeometry_appendGeometry(__int64, __int64, __int64, int);

void hkcdStaticMeshTree_CustomGeometryConverter_appendVerticesAsConvexHull(__int64 a0, int a1, int a2, __int64 a3)
{
    struct { __int64 q[14]; } lframe;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    unsigned int v1010;
    unsigned int v1011;
    __int64 v1025;
    __int64 v1030;
    __int64 v1039;
    unsigned int v1040;
    __int64 v1041;
    __int64 v1042;
    unsigned int v1047;
    __int64 v1056;
    __int64 v1057;
    __int64 v1058;
    __int64 v1059;
    unsigned int v1060;
    unsigned int v1061;
    __int64 v1075;
    __int64 v1076;
    unsigned int v1077;
    __int64 v1078;
    unsigned int v1092;
    __int64 v1093;
    __int64 v1094;
    unsigned int v1095;
    __int64 v1096;
    unsigned int v1097;
    unsigned int v1111;
    __int64 v1112;
    __int64 v1113;
    unsigned int v1114;
    __int64 v1115;
    unsigned int v1116;
    __int64 v1130;
    __int64 v1144;
    __int64 v1145;
    __int64 v1146;
    __int64 v1147;
    __int64 v1148;
    __int64 v_l8;
    __int64 v_w_rsp;
    v1007 = (__int64)((__int64)(a0));
    v1008 = (__int64)((__int64)&lframe + (__int64)24);
    v1009 = (__int64)((__int64)(a3));
    v1010 = (unsigned int)((unsigned int)(a2));
    v1011 = (unsigned int)((unsigned int)(a1));
    hkgpConvexHull_ctor((__int64)(v1008));
    v1025 = (__int64)((__int64)&lframe + (__int64)4);
    v1030 = (__int64)hkgpConvexHull_BuildConfig_ctor((__int64)(v1025));
    v1039 = (__int64)((__int64)&lframe + (__int64)24);
    v1040 = (unsigned int)(v1011);
    v1041 = (__int64)(v1030);
    v1042 = (__int64)(v1007);
    v1047 = (int)hkgpConvexHull_build_hkVector4f_int_hkgpConvexHull_BuildConfig((__int64)(v1039), (__int64)(v1042), (int)((int)(v1040)), (__int64)(v1041));
    if ((int)(v1047) >= (int)2) {
        v1056 = (unsigned int)((unsigned int)0);
        v1057 = (__int64)((__int64)hkGeometry_vftable);
        v1058 = (__int64)((__int64)&lframe + (__int64)64);
        v1059 = (__int64)((__int64)&lframe + (__int64)24);
        v1060 = (unsigned int)(v1010);
        v1061 = (unsigned int)((unsigned int)0);
        *(__int64*)((char*)((__int64)&lframe) + 64) = (__int64)(v1057);
        *(int*)((char*)((__int64)&lframe) + 72) = (int)((int)(-65535));
        *(__int64*)((char*)((__int64)&lframe) + 80) = (__int64)(v1056);
        *(int*)((char*)((__int64)&lframe) + 88) = (int)((unsigned int)(v1056));
        *(int*)((char*)((__int64)&lframe) + 92) = (int)((int)((-2147483647 - 1)));
        *(__int64*)((char*)((__int64)&lframe) + 96) = (__int64)(v1056);
        *(int*)((char*)((__int64)&lframe) + 104) = (int)((unsigned int)(v1056));
        *(int*)((char*)((__int64)&lframe) + 108) = (int)((int)((-2147483647 - 1)));
        hkgpConvexHull_generateGeometry((__int64)(v1059), (int)((int)(v1061)), (__int64)(v1058), (int)((int)(v1060)), (unsigned char)((unsigned char)1));
        v1075 = (__int64)((__int64)&lframe + (__int64)64);
        v1076 = (__int64)((__int64)&lframe);
        v1077 = (unsigned int)((unsigned int)0);
        v1078 = (__int64)(v1009);
        hkGeometry_appendGeometry((__int64)(v1078), (__int64)(v1076), (__int64)(v1075), (int)((int)(v1077)));
        v1092 = (unsigned int)(*(int*)((char*)((__int64)&lframe) + 108));
        *(int*)((char*)((__int64)&lframe) + 104) = (int)((unsigned int)(v1056));
        if ((int)(v1092) >= (int)0) {
            v1093 = (__int64)((__int64)(*(__int64*)hkContainerHeapAllocator_s_alloc));
            v1094 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 96));
            v1095 = (unsigned int)(v1092 & (unsigned int)1073741823);
            v1096 = (__int64)((__int64)hkContainerHeapAllocator_s_alloc);
            v1097 = v1095 * (unsigned int)16;
            ((void (*)(__int64, __int64, int))(*(__int64*)((char*)(v1093) + 32)))((__int64)(v1096), (__int64)(v1094), (int)((int)(v1097)));
        }
        v1111 = (unsigned int)(*(int*)((char*)((__int64)&lframe) + 92));
        *(__int64*)((char*)((__int64)&lframe) + 96) = (__int64)(v1056);
        *(int*)((char*)((__int64)&lframe) + 108) = (int)((int)((-2147483647 - 1)));
        *(int*)((char*)((__int64)&lframe) + 88) = (int)((unsigned int)(v1056));
        if ((int)(v1111) >= (int)0) {
            v1112 = (__int64)((__int64)(*(__int64*)hkContainerHeapAllocator_s_alloc));
            v1113 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 80));
            v1114 = (unsigned int)(v1111 & (unsigned int)1073741823);
            v1115 = (__int64)((__int64)hkContainerHeapAllocator_s_alloc);
            v1116 = v1114 * (unsigned int)16;
            ((void (*)(__int64, __int64, int))(*(__int64*)((char*)(v1112) + 32)))((__int64)(v1115), (__int64)(v1113), (int)((int)(v1116)));
        }
    }
    v1130 = (__int64)((__int64)&lframe + (__int64)24);
    hkgpConvexHull_dtor((__int64)(v1130));
    v1144 = (__int64)((__int64)&v_l8);
    v1145 = (__int64)(*(__int64*)((char*)(v1144) + 16));
    v1146 = (__int64)(*(__int64*)((char*)(v1144) + 24));
    v1147 = (__int64)(*(__int64*)((char*)(v1144) + 32));
    v1148 = (__int64)(*(__int64*)((char*)(v1144) + 40));
    v_w_rsp = (__int64)(v1144);
    return;
}
}   // namespace ns_hkcdStaticMeshTree_CustomGeometryConverter_appendVerticesAsConvexHull

// @f4 0x1415e0000
namespace ns_hknpCompressedMeshShapeInternals_KeyMask_commitChanges {
// src: PC_PDB_2019 0x1415e0000
struct hkContainerHeapAllocator
{
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

class hkcdStaticMeshTreeBase
{
public:
	bool commitFilterChanges(hkArray<unsigned int, hkContainerHeapAllocator>& arr) const;
};

struct Holder
{
	char m_pad0[8];
	char* m_p8;
	char m_pad10[0x10];
};

// src: PC_PDB_2019 0x1415e0000
bool Commit(Holder* pThis)
{
	hkcdStaticMeshTreeBase* pBase = (hkcdStaticMeshTreeBase*)(*(char**)(pThis->m_p8 + 0x60) + 0x10);
	return pBase->commitFilterChanges(*(hkArray<unsigned int, hkContainerHeapAllocator>*)((char*)pThis + 0x10));
}
}   // namespace ns_hknpCompressedMeshShapeInternals_KeyMask_commitChanges

// @f4 0x1415e0020
namespace ns_hkcdStaticMeshTree_HalfEdge_compare {
// src: PC_PDB_2019 0x1415e0020 (HalfEdge::compare)
struct HalfEdge_1415e0020 {
    int m_va;
    int m_vb;
    int m_e;
    int hkcdStaticMeshTree_HalfEdge_compare(const HalfEdge_1415e0020& other) const;
};

int HalfEdge_1415e0020::hkcdStaticMeshTree_HalfEdge_compare(const HalfEdge_1415e0020& other) const
{
    if (m_va < other.m_va) return -1;
    if (m_va > other.m_va) return 1;
    if (m_vb < other.m_vb) return -1;
    return m_vb > other.m_vb ? 1 : 0;
}
}   // namespace ns_hkcdStaticMeshTree_HalfEdge_compare

// @f4 0x1415e14a0
namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_countLeaves {
namespace hkcdDynamicTree
{
    typedef unsigned __int64 Index;

    struct __declspec(align(16)) Node
    {
        float m_aabbMin[4];   // 0x00
        float m_aabbMax[4];   // 0x10
        Index m_parent;       // 0x20
        Index m_children[2];  // 0x28

        bool isLeaf() const { return static_cast<unsigned int>(m_children[0]) == 0; }
    };

    struct DynamicStoragePtr
    {
        Node* m_nodes;         // 0x00
        int m_nodeCount;       // 0x08
        int m_nodeCapacity;    // 0x0c
        Index m_firstFree;     // 0x10

        const Node& getNode(Index index) const { return m_nodes[index]; }
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        unsigned int m_numLeaves;  // 0x18
        unsigned int m_path;       // 0x1c
        Index m_root;              // 0x20

        int countLeaves(Index node) const;

        // Next node of a depth-first walk under root after leaving the leaf at node.
        Index nextAfterLeaf(Index node, Index root) const
        {
            Index child = node;
            Index parent = this->getNode(node).m_parent;
            while (parent != root && this->getNode(parent).m_children[1] == child)
            {
                child = parent;
                parent = this->getNode(parent).m_parent;
            }
            Index next = parent ? this->getNode(parent).m_children[1] : child;
            if (parent == root && next == child)
                return 0;
            return next;
        }
    };

    // src: PC_PDB_2019 0x1415e14a0
    template <>
    int Tree<DynamicStoragePtr>::countLeaves(Index node) const
    {
        int numLeaves = 0;
        if (node != 0)
        {
            if (!getNode(node).isLeaf())
            {
            Index current = getNode(node).m_children[0];
            while (current)
            {
                const Node& currentNode = getNode(current);
                numLeaves += currentNode.isLeaf();
                current = !currentNode.isLeaf() ? currentNode.m_children[0] : nextAfterLeaf(current, node);
            }
            }
            else
            {
                return 1;
            }
        }
        return numLeaves;
    }
}
}   // namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_countLeaves

// @f4 0x1415e1570
namespace ns_hkBitFieldBase_deallocate {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

void hkBitFieldBase_deallocate(Object* apArg1)
{
    apArg1->m10 = 0;
    int value = (&apArg1->mc)[0];
    apArg1->m8 = 0;
    if (value >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m0, (value & 0x3fffffff) * 4);
        apArg1->m0 = 0;
        apArg1->mc = 0x80000000;
        return;
    }
    apArg1->m0 = 0;
    apArg1->mc = 0x80000000;
}
}   // namespace ns_hkBitFieldBase_deallocate

// @f4 0x1415e15e0
namespace ns_hkBitFieldStorage_deallocate {
class hkMemoryAllocator
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern void* hkContainerHeapAllocator_s_alloc[];

struct hkContainerHeapAllocator
{
};

template <class Element>
class hkArrayBase
{
public:
    void clearAndDeallocate()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
        {
            int cap = (m_capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(Element));
            reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->bufFree(m_data, cap);
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int>(0x80000000);
    }

protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
};

template <class Storage>
class hkBitFieldStorage
{
public:
    void deallocate();

    Storage m_words;
    int m_numBits;
};

// src: PC_PDB_2019 0x1415e15e0
template <>
void hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> >::deallocate()
{
    m_numBits = 0;
    m_words.clearAndDeallocate();
}
}   // namespace ns_hkBitFieldStorage_deallocate

// @f4 0x1415e75a0
namespace ns_hkcdStaticMeshTree_BuildGeometryProvider_getVertex {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
};


void hkcdStaticMeshTree_BuildGeometryProvider_getVertex(Object* apArg1)
{
    apArg1->m8->m0->vf3();
}
}   // namespace ns_hkcdStaticMeshTree_BuildGeometryProvider_getVertex

// @f4 0x1415e75b0
namespace ns_hknpCompressedMeshShapeInternals_GeometryProvider_getVertex {
struct Target
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void Call(); // slot 3
};

struct Object
{
    void hknpCompressedMeshShapeInternals_GeometryProvider_getVertex();

    Target* target; // 0x00
};

// Forwards to the target.
void Object::hknpCompressedMeshShapeInternals_GeometryProvider_getVertex()
{
    target->Call();
}
}   // namespace ns_hknpCompressedMeshShapeInternals_GeometryProvider_getVertex

// @f4 0x1415e75c0
namespace ns_hkcdStaticMeshTree_BuildGeometryProvider_getVertices {
class DispatchInterface_1f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t, uint64_t, uint64_t) = 0;
};
class DispatchInterface_56 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke(uint32_t, uint64_t, uint64_t) = 0;
};
class DispatchInterface_67 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke(uint32_t, uint64_t) = 0;
};
class DispatchInterface_78 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke(uint32_t, uint64_t) = 0;
};

uint64_t hkcdStaticMeshTree_BuildGeometryProvider_getVertices(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    struct LocalHelperState1 {
        uint32_t value1;
        uint32_t value2;
        uint32_t value3;
    };
    LocalHelperState1 localState1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2);
    reinterpret_cast<DispatchInterface_1f*>(value2)->Invoke(arg2, reinterpret_cast<uintptr_t>(&localState1), arg4);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const uint32_t value6 = localState1.value1;
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(value5 + (static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(value6))) * 4));
    const uint32_t value8 = localState1.value2;
    localState1.value1 = value7;
    const uint32_t value10 = *reinterpret_cast<const uint32_t*>(value5 + (static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(value8))) * 4));
    const uint32_t value11 = localState1.value3;
    localState1.value2 = value10;
    const uint32_t value13 = *reinterpret_cast<const uint32_t*>(value5 + (static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(value11))) * 4));
    localState1.value3 = value13;
    reinterpret_cast<DispatchInterface_56*>(arg1)->Invoke(value7, arg3, value5);
    const uint32_t value18 = localState1.value2;
    reinterpret_cast<DispatchInterface_67*>(arg1)->Invoke(value18, arg3 + 0x10);
    const uint32_t value21 = localState1.value3;
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface_78*>(arg1)->Invoke(value21, arg3 + 0x20);
    return callResult4;
}
}   // namespace ns_hkcdStaticMeshTree_BuildGeometryProvider_getVertices

// @f4 0x1415e7650
namespace ns_hkMapBase_hasKey_u_int64 {
int hkMapBase_findKey_u_int64(void* object, long long key);

struct Object {
    char unk00[0xc];
    int limit;  // 0c
};

// src: reasoned; writes whether hkMapBase_findKey_u_int64's value stays within the limit to *result and returns result. Name unknown.
bool* hkMapBase_hasKey_u_int64(Object* object, bool* result, long long key)
{
    *result = hkMapBase_findKey_u_int64(object, key) <= object->limit;
    return result;
}
}   // namespace ns_hkMapBase_hasKey_u_int64

// @f4 0x1415e7680
namespace ns_hkPointerMap_int_int_hkContainerHeapAllocator_hasKey {
int hkMapBase_findKey_u_int64(void* object, long long key);

struct Object {
    char unk00[0xc];
    int limit;  // 0c
};

// src: reasoned; writes whether hkMapBase_findKey_u_int64's value for the widened index stays within the limit to *result. Name unknown.
bool* hkPointerMap_int_int_hkContainerHeapAllocator_hasKey(Object* object, bool* result, int index)
{
    *result = hkMapBase_findKey_u_int64(object, index) <= object->limit;
    return result;
}
}   // namespace ns_hkPointerMap_int_int_hkContainerHeapAllocator_hasKey
