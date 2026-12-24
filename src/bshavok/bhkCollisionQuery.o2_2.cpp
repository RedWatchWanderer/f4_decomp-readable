// Functions of bshavok/bhkCollisionQuery in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <limits.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include "havok_base.h"
#include <intrin.h>

// @f4 0x141dc0120
namespace ns_hkLocalArray_hknpShape_ctor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Per-thread scrap heap cursor; only the fields the fast path reads are named.
struct ScrapHeapCursor {
    uint8_t reserved[0x10];
    int32_t limit;
    uint8_t* cursor;
    uint8_t* end;
};

// Array header written by this function: data pointer, element count, owner flag and capacity.
struct ScrapArrayHeader {
    void* data;
    uint32_t size;
    int32_t flags;
    void* block;
    int32_t capacity;
};

extern unsigned long hkMemoryRouter_s_memoryRouter;
void* hkLifoAllocator_allocateFromNewSlab(ScrapHeapCursor* heap, int32_t bytes);

ScrapArrayHeader* hkLocalArray_hknpShape_ctor(ScrapArrayHeader* self, int32_t capacity)
{
    uint8_t* block = nullptr;
    self->flags = 0x80000000;
    self->capacity = capacity;
    self->data = block;
    self->size = 0;

    if (capacity != 0) {
        ScrapHeapCursor* heap = static_cast<ScrapHeapCursor*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t bytes = (capacity * 8 + 0x7f) & -0x80;
        uint8_t* cursor = heap->cursor;
        uint8_t* next = cursor + bytes;
        if (bytes > heap->limit || next > heap->end) {
            block = static_cast<uint8_t*>(hkLifoAllocator_allocateFromNewSlab(heap, bytes));
        } else {
            heap->cursor = next;
            block = cursor;
        }
    }

    self->data = block;
    self->block = block;
    self->flags = capacity | static_cast<int32_t>(0x80000000u);
    return self;
}
}   // namespace ns_hkLocalArray_hknpShape_ctor

// @f4 0x141dc01b0
namespace ns_hkLocalArray_hknpClosestPointsQuery_ctor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
inline T* hkAllocateStack(int numElements)
{
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// class key unknown (no RTTI)
struct hknpClosestPointsQuery {
    uint8_t data[0x38];  // src: reasoned (the size the code uses)
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArray {
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    hkLocalArray(int capacity);

    T* m_localMemory;
    int m_initialCapacity;
};

// Reserves room for capacity items on the thread's Havok stack.  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<hknpClosestPointsQuery>::hkLocalArray(int capacity)
{
    m_initialCapacity = capacity;
    m_data = capacity ? hkAllocateStack<hknpClosestPointsQuery>(capacity) : 0;
    m_localMemory = m_data;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkLocalArray_hknpClosestPointsQuery_ctor

// @f4 0x141dc0230
namespace ns_hkLocalArray_hknpRayCastQuery_ctor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
inline T* hkAllocateStack(int numElements)
{
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// class key unknown (no RTTI)
struct hknpRayCastQuery {
    uint8_t data[0x60];  // src: reasoned (the size the code uses)
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArray {
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    hkLocalArray(int capacity);

    T* m_localMemory;
    int m_initialCapacity;
};

// Reserves room for capacity items on the thread's Havok stack.  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<hknpRayCastQuery>::hkLocalArray(int capacity)
{
    m_initialCapacity = capacity;
    m_data = capacity ? hkAllocateStack<hknpRayCastQuery>(capacity) : 0;
    m_localMemory = m_data;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkLocalArray_hknpRayCastQuery_ctor

// @f4 0x141dc02b0
namespace ns_hkLocalArray_hknpShapeCastQuery_ctor {
// hkLocalArray<hknpShapeCastQuery>::hkLocalArray(int capacity)  // src: PC_PDB_2019 0x141dc02b0

extern "C" unsigned hkMemoryRouter_s_memoryRouter;  // hkMemoryRouter TLS slot index  // src: PDB 1.10.155
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct hkLifoAllocator
{
    char pad0[0x10];
    int m_slabSize;    // 0x10  // src: PDB 1.10.155
    char pad14[4];
    void* m_cur;       // 0x18  // src: PDB 1.10.155
    void* m_end;       // 0x20  // src: PDB 1.10.155
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);  // allocateFromNewSlab  // src: PDB 1.10.155
};

static void* allocateStack(int capacity)
{
    hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int numBytes = (capacity * 128 + 127) & 0xFFFFFF80;
    void* cur = allocator->m_cur;
    void* next = (char*)cur + numBytes;
    if (numBytes > allocator->m_slabSize || next > allocator->m_end)
        return allocator->hkLifoAllocator_allocateFromNewSlab(numBytes);
    allocator->m_cur = next;
    return cur;
}

struct hkLocalArrayShapeCastQuery
{
    void* m_data;            // 0x0
    int m_size;              // 0x8
    int m_capacityAndFlags;  // 0xc
    void* m_localMemory;     // 0x10
    int m_initialCapacity;   // 0x18
};

hkLocalArrayShapeCastQuery* hkLocalArray_hknpShapeCastQuery_ctor(hkLocalArrayShapeCastQuery* self, int capacity)
{
    self->m_capacityAndFlags = 0x80000000;
    self->m_initialCapacity = capacity;
    self->m_data = nullptr;
    self->m_size = 0;

    void* data = capacity ? allocateStack(capacity) : nullptr;
    self->m_data = data;
    self->m_localMemory = data;
    self->m_capacityAndFlags = capacity | 0x80000000;
    return self;
}
}   // namespace ns_hkLocalArray_hknpShapeCastQuery_ctor

// @f4 0x141dc0330
namespace ns_hkLocalArray_hkRotationf_ctor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
inline T* hkAllocateStack(int numElements)
{
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// class key unknown (no RTTI)
struct hkRotationf {
    uint8_t data[0x30];  // src: reasoned (the size the code uses)
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArray {
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    hkLocalArray(int capacity);

    T* m_localMemory;
    int m_initialCapacity;
};

// Reserves room for capacity items on the thread's Havok stack.  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<hkRotationf>::hkLocalArray(int capacity)
{
    m_initialCapacity = capacity;
    m_data = capacity ? hkAllocateStack<hkRotationf>(capacity) : 0;
    m_localMemory = m_data;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkLocalArray_hkRotationf_ctor

// @f4 0x141dc03b0
namespace ns_hkLocalArray_hkTransformf_ctor {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct ScratchArena
{
    uint64_t backingState[2];
    int32_t maxBumpSize;
    char* cursor;
    char* limit;
};

char* hkLifoAllocator_allocateFromNewSlab(ScratchArena* arena, int32_t bytes);

inline char* AllocateScratch(ScratchArena* arena, int32_t bytes)
{
    char* current = arena->cursor;
    char* next = current + bytes;
    if (bytes > arena->maxBumpSize || next > arena->limit)
    {
        return hkLifoAllocator_allocateFromNewSlab(arena, bytes);
    }
    arena->cursor = next;
    return current;
}

struct ScratchArray
{
    char* data;
    int32_t size;
    int32_t capacityAndFlags;
    char* initialStorage;
    int32_t initialCapacity;
};

ScratchArray* hkLocalArray_hkTransformf_ctor(ScratchArray* array, int32_t capacity)
{
    array->data = 0;
    array->size = 0;
    array->capacityAndFlags = INT_MIN;
    array->initialCapacity = capacity;

    char* storage = 0;
    if (capacity)
    {
        ScratchArena* arena = static_cast<ScratchArena*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        storage = AllocateScratch(arena, (capacity * 64 + 127) & -128);
    }
    array->data = storage;
    array->initialStorage = storage;
    array->capacityAndFlags = capacity | INT_MIN;
    return array;
}
}   // namespace ns_hkLocalArray_hkTransformf_ctor

// @f4 0x141dc0430
namespace ns_hkLocalArray_hknpBSCustomCollisionFilter_ctor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
inline T* hkAllocateStack(int numElements)
{
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// src: RTTI (class key)
class hknpBSCustomCollisionFilter {
    uint8_t data[0x28];  // src: reasoned (the size the code uses)
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArray {
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    hkLocalArray(int capacity);

    T* m_localMemory;
    int m_initialCapacity;
};

// Reserves room for capacity items on the thread's Havok stack.  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<hknpBSCustomCollisionFilter>::hkLocalArray(int capacity)
{
    m_initialCapacity = capacity;
    m_data = capacity ? hkAllocateStack<hknpBSCustomCollisionFilter>(capacity) : 0;
    m_localMemory = m_data;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkLocalArray_hknpBSCustomCollisionFilter_ctor

// @f4 0x141dc0570
namespace ns_hkArray_hknpShape_hkContainerHeapAllocator_dtor {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hknpShape_hkContainerHeapAllocator_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hknpShape_hkContainerHeapAllocator_dtor

// @f4 0x141dc05d0
namespace ns_hkArray_hknpClosestPointsQuery_hkContainerHeapAllocator_dtor {
struct _141dc05d0_Alloc {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void Free(void* p, int32_t bytes) = 0;
};

extern "C" uint8_t hkContainerHeapAllocator_s_alloc[];

struct _141dc05d0_Array {
    void* data;
    int32_t size;
    int32_t capAndFlags;

    // Resets element count to zero and deallocates owned array storage.
    // src: reasoned name
    void ClearAndDeallocate();
};

void _141dc05d0_Array::ClearAndDeallocate() {
    int32_t cap = capAndFlags;
    size = 0;
    if (cap >= 0) {
        ((_141dc05d0_Alloc*)hkContainerHeapAllocator_s_alloc)->Free(data, (cap & 0x3fffffff) * 0x38);
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    } else {
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    }
}
}   // namespace ns_hkArray_hknpClosestPointsQuery_hkContainerHeapAllocator_dtor

// @f4 0x141dc0630
namespace ns_hkArray_hknpRayCastQuery_hkContainerHeapAllocator_dtor {
struct SolverBlock
{
    float coefficients[24];
};

struct HeapAllocator
{
    virtual ~HeapAllocator();
    virtual void* BlockAllocate(int32_t bytes);
    virtual void BlockFree(void* memory, int32_t bytes);
    virtual void* BufferAllocate(int32_t& bytes);
    virtual void BufferFree(void* memory, int32_t bytes);
};

extern HeapAllocator hkContainerHeapAllocator_s_alloc;

struct SolverArray
{
    SolverBlock* entries;
    int32_t count;
    int32_t capacityAndFlags;

    void hkArray_hknpRayCastQuery_hkContainerHeapAllocator_dtor();
};

void SolverArray::hkArray_hknpRayCastQuery_hkContainerHeapAllocator_dtor()
{
    const int32_t capacity = capacityAndFlags;
    count = 0;
    if (capacity >= 0)
    {
        HeapAllocator* heap = &hkContainerHeapAllocator_s_alloc;
        heap->BufferFree(entries, (capacity & 0x3fffffff) * sizeof(SolverBlock));
    }
    entries = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hknpRayCastQuery_hkContainerHeapAllocator_dtor

// @f4 0x141dc0690
namespace ns_hkArray_hknpShapeCastQuery_hkContainerHeapAllocator_dtor {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_hknpShapeCastQuery_hkContainerHeapAllocator_dtor(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 128);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_hknpShapeCastQuery_hkContainerHeapAllocator_dtor

// @f4 0x141dc06f0
namespace ns_hkArray_hkRotationf_hkContainerHeapAllocator_dtor {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_hkRotationf_hkContainerHeapAllocator_dtor(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 48);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_hkRotationf_hkContainerHeapAllocator_dtor

// @f4 0x141dc0750
namespace ns_hkArray_hknpBSCustomCollisionFilter_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x141dc0750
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

struct Elem
{
	virtual ~Elem();

	char m_pad[32];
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

// src: PC_PDB_2019 0x141dc0750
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
template hkArray<Elem, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_hknpBSCustomCollisionFilter_hkContainerHeapAllocator_dtor

// @f4 0x141dc0850
namespace ns_hkLocalArray_hknpShape_dtor {
struct ScratchSlab;

struct ThreadScratchAllocator
{
    void** dispatch;
    ScratchSlab* activeSlab;
    int32_t smallAllocationLimit;
    char* cursor;
    char* slabLimit;
    char* slabStart;
};

struct HeapAllocator
{
    virtual ~HeapAllocator();
    virtual void* BlockAllocate(int32_t bytes);
    virtual void BlockFree(void* memory, int32_t bytes);
    virtual void* BufferAllocate(int32_t& bytes);
    virtual void BufferFree(void* memory, int32_t bytes);
};

extern unsigned long hkMemoryRouter_s_memoryRouter;
extern HeapAllocator hkContainerHeapAllocator_s_alloc;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
void hkLifoAllocator_slowBlockFree(ThreadScratchAllocator* allocator, char* memory, int32_t bytes);

struct ScratchArray
{
    uint64_t* blocks;
    int32_t count;
    int32_t capacityAndFlags;
    uint64_t* scratchBlocks;
    int32_t scratchCount;

    void hkLocalArray_hknpShape_dtor();
};

void ScratchArray::hkLocalArray_hknpShape_dtor()
{
    uint64_t* scratch = scratchBlocks;
    if (scratch == blocks)
        count = 0;

    const int32_t bytes = (scratchCount * static_cast<int32_t>(sizeof(uint64_t)) + 127) & ~127;
    ThreadScratchAllocator* allocator = static_cast<ThreadScratchAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    const int32_t alignedBytes = (bytes + 15) & ~15;
    char* memory = reinterpret_cast<char*>(scratch);
    if (bytes <= allocator->smallAllocationLimit && memory + alignedBytes == allocator->cursor && allocator->slabStart != memory)
        allocator->cursor = memory;
    else
        hkLifoAllocator_slowBlockFree(allocator, memory, alignedBytes);

    const int32_t capacity = capacityAndFlags;
    count = 0;
    if (capacity >= 0)
    {
        HeapAllocator* heap = &hkContainerHeapAllocator_s_alloc;
        heap->BufferFree(blocks, (capacity & 0x3fffffff) * sizeof(uint64_t));
    }
    blocks = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkLocalArray_hknpShape_dtor

// @f4 0x141dc0cd0
namespace ns_hkLocalArray_hknpBSCustomCollisionFilter_dtor {
struct hknpBSCustomCollisionFilter
{
    virtual ~hknpBSCustomCollisionFilter();
    unsigned char m_payload[32];
};

template <typename T>
class hkLocalArray
{
public:
    ~hkLocalArray(); // src: PC_PDB_2019 0x141dc0cd0

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T* m_localMemory;
    int m_initialCapacity;
};

extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;
extern "C" void* (*imp_TlsGetValue)(unsigned int index);
extern "C" void hkLifoAllocator_slowBlockFree(hkLifoAllocator* lifo, void* block, int size);

struct LifoAccessor : hkLifoAllocator
{
    int slabSize() const { return m_slabSize; }
    void* cur() const { return m_cur; }
    void* firstNonLifoEnd() const { return m_firstNonLifoEnd; }
    void setCur(void* block) { m_cur = block; }
};

template <>
hkLocalArray<hknpBSCustomCollisionFilter>::~hkLocalArray()
{
    hknpBSCustomCollisionFilter* data = m_data;
    if (m_localMemory == data)
    {
        for (int i = m_size - 1; i >= 0; --i)
            data[i].~hknpBSCustomCollisionFilter();
        m_size = 0;
    }

    int initial = m_initialCapacity;
    char* local = (char*)m_localMemory;
    initial = initial + initial * 4;
    int bytes = initial * 8 + 127;
    bytes &= 0xffffff80;
    hkLifoAllocator* lifo = (hkLifoAllocator*)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int aligned = (bytes + 15) & 0xfffffff0;
    LifoAccessor* stack = static_cast<LifoAccessor*>(lifo);
    if (bytes > stack->slabSize() || local + aligned != stack->cur() || stack->firstNonLifoEnd() == local)
        hkLifoAllocator_slowBlockFree(lifo, local, aligned);
    else
        stack->setCur(local);

    data = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        data[i].~hknpBSCustomCollisionFilter();

    int capacity = m_capacityAndFlags;
    m_size = 0;
    if (capacity >= 0)
    {
        hkMemoryAllocator* heap = (hkMemoryAllocator*)&hkContainerHeapAllocator_s_alloc;
        heap->bufFree(m_data, 40 * (capacity & 0x3fffffff));
    }
    m_data = nullptr;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkLocalArray_hknpBSCustomCollisionFilter_dtor

// @f4 0x141dc0e00
namespace ns_hknpFixedClosestHitCollector_dtor {
class Allocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;
extern const void* const hkBaseObject_vftable[];

struct EntryBuffer {
    uint8_t unk00[32];
};

struct BufferEntry {
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    EntryBuffer* entries;
    uint32_t unk28;
    int32_t count;
};

void hknpFixedClosestHitCollector_dtor(BufferEntry* object)
{
    object->unk28 = 0;
    if (object->count >= 0)
    {
        uint32_t entryCount = static_cast<uint32_t>(object->count) & 0x3fffffffu;
        uint32_t bytes = entryCount * 96;
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(object->entries, bytes);
    }
    object->entries = 0;
    object->count = static_cast<int32_t>(0x80000000u);
    object->vtable = hkBaseObject_vftable;
}
}   // namespace ns_hknpFixedClosestHitCollector_dtor

// @f4 0x141dc0e60
namespace ns_hknpFixedClosestHitCollector_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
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
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpFixedClosestHitCollector_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x40);
    }
}
}   // namespace ns_hknpFixedClosestHitCollector_operator_delete

// @f4 0x141dc0ea0
namespace ns_bhkCollisionQueryRequest_operator_assign {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
struct Object;
struct Object2;

struct Object
{
    __m128 m0; // +0x0
    __m128 m10; // +0x10
    __m128 m20; // +0x20
    void* m30; // +0x30
    void* m38; // +0x38
    int m40; // +0x40
    int m44; // +0x44
    int m48; // +0x48
};

struct Object2
{
    __m128 m0; // +0x0
    __m128 m10; // +0x10
    __m128 m20; // +0x20
    void* m30; // +0x30
    void* m38; // +0x38
    int m40; // +0x40
    int m44; // +0x44
    int m48; // +0x48
};

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

// bhkCollisionQueryRequest::operator= in the 2019 PC symbols; placeholder name kept (unspellable name (lambda/anonymous/operator): bhkCollisionQueryRequest::operator=)
void* bhkCollisionQueryRequest_operator_assign(Object2* apArg1, Object* apArg2)
{
    apArg1->m0 = apArg2->m0;
    apArg1->m10 = apArg2->m10;
    apArg1->m20 = apArg2->m20;
    apArg1->m30 = apArg2->m30;
    if (apArg2->m38 != 0)
    {
        HkAddReference(apArg2->m38);
    }
    if (apArg1->m38 != 0)
    {
        HkRemoveReference(apArg1->m38);
    }
    apArg1->m38 = apArg2->m38;
    apArg1->m40 = apArg2->m40;
    apArg1->m44 = apArg2->m44;
    apArg1->m48 = apArg2->m48;
    return apArg1;
}
}   // namespace ns_bhkCollisionQueryRequest_operator_assign
