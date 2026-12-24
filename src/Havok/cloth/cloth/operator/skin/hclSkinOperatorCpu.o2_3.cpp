// Functions of Havok/cloth/cloth/operator/skin/hclSkinOperatorCpu in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141e4f230
namespace ns_hkAllocateStack_hclDualQuaternion {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkLifoAllocator_allocateFromNewSlab(void* stack, int bytes);

struct hkLifoAllocator {
    uint64_t unk00[2];
    int32_t m_maxAllocSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkMemoryRouter {
    hkLifoAllocator m_stack;
};

struct Elem { uint64_t d[4]; };

Elem* hkAllocateStack_hclDualQuaternion(int numElems) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int bytes = ((numElems * (int)sizeof(Elem)) + 0x7f) & ~0x7f;
    uint8_t* cur = r->m_stack.m_cur;
    uint8_t* next = cur + bytes;
    if (bytes <= r->m_stack.m_maxAllocSize && next <= r->m_stack.m_end) {
        r->m_stack.m_cur = next;
        return (Elem*)cur;
    }
    return (Elem*)hkLifoAllocator_allocateFromNewSlab(&r->m_stack, bytes);
}
}   // namespace ns_hkAllocateStack_hclDualQuaternion

// @f4 0x141e4f280
namespace ns_hkDeallocateStack_hclDualQuaternion {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;   // memory router TLS slot

struct Stack
{
    char pad00[0x10];
    int limit;                  // 0x10
    int pad14;
    char* top;                  // 0x18
    char pad20[0x08];
    char* base;                 // 0x28
};

void hkLifoAllocator_slowBlockFree(Stack* stack, void* block, int size);

void hkDeallocateStack_hclDualQuaternion(char* block, int count)
{
    int size = (count * 32 + 0x7f) & 0xffffff80;
    Stack* stack = (Stack*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int aligned = (size + 0xf) & 0xfffffff0;
    if (size <= stack->limit && block + aligned == stack->top && stack->base != block)
    {
        stack->top = block;
        return;
    }
    hkLifoAllocator_slowBlockFree(stack, block, aligned);
}
}   // namespace ns_hkDeallocateStack_hclDualQuaternion

// @f4 0x141e5ed30
namespace ns_hkLocalArray_hclDualQuaternion_ctor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* allocateFromNewSlab(int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return allocateFromNewSlab(numBytes);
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
struct hclDualQuaternion {
    uint8_t data[0x20];  // src: reasoned (the size the code uses)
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
hkLocalArray<hclDualQuaternion>::hkLocalArray(int capacity)
{
    m_initialCapacity = capacity;
    m_data = capacity ? hkAllocateStack<hclDualQuaternion>(capacity) : 0;
    m_localMemory = m_data;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkLocalArray_hclDualQuaternion_ctor

// @f4 0x141e5edb0
namespace ns_hkLocalArray_hkMatrix4f_ctor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* allocateFromNewSlab(int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return allocateFromNewSlab(numBytes);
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
struct hkMatrix4f {
    uint8_t data[0x40];  // src: reasoned (the size the code uses)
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
hkLocalArray<hkMatrix4f>::hkLocalArray(int capacity)
{
    m_initialCapacity = capacity;
    m_data = capacity ? hkAllocateStack<hkMatrix4f>(capacity) : 0;
    m_localMemory = m_data;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkLocalArray_hkMatrix4f_ctor

// @f4 0x141e5ee30
namespace ns_hclSkinningParameters_ctor {
struct Member20
{
	char data[0x110];
};

struct Member130
{
	char data[0x8];
};

struct Object
{
	char pad00[0x20];
	Member20 k20;
	Member130 k130;
};
void hclBuffer_ctor(void* apThis);

Object* hclSkinningParameters_ctor(Object* apThis)
{
	hclBuffer_ctor(&apThis->k20);
	hclBuffer_ctor(&apThis->k130);
	return apThis;
}
}   // namespace ns_hclSkinningParameters_ctor

// @f4 0x141e5ee60
namespace ns_hkArray_hclDualQuaternion_hkContainerHeapAllocator_dtor {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hclDualQuaternion_hkContainerHeapAllocator_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hclDualQuaternion_hkContainerHeapAllocator_dtor

// @f4 0x141e5ef90
namespace ns_hkLocalArray_hkMatrix4f_dtor {
extern "C" __declspec(dllimport) void* TlsGetValue(uint32_t index);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

// The per-thread scrap heap: the small-block threshold, the bump pointer and
// the block that must not be collapsed.  src: reasoned name (ScrapHeap vtable)
struct ScrapHeap
{
    uint8_t m_auGap00[8];      // 0x00
    void* m_pOwner;            // 0x08
    int32_t m_iThreshold;      // 0x10
    uint8_t m_auGap14[4];      // 0x14
    void* m_pBump;             // 0x18
    uint8_t m_auGap20[8];      // 0x20
    void* m_pKeepBlock;        // 0x28
};

// The heap allocator the large blocks come from.  src: reasoned name
struct MainAllocator
{
    virtual void Unused00();
    virtual void Unused08();
    virtual void Unused10();
    virtual void Unused18();
    virtual void Free(void* block, uint32_t size);  // 0x20
};

extern "C" uint8_t hkContainerHeapAllocator_s_alloc[];
extern "C" void hkLifoAllocator_slowBlockFree(ScrapHeap* heap, void* block, uint32_t size);

// A two-buffer block: a scrap-heap array and, when it outgrows the heap, a
// large array from the main allocator.  src: reasoned name
struct ScrapBuffer
{
    void* m_pLarge;        // 0x00
    uint32_t m_uiSize;     // 0x08
    uint32_t m_uiCapacity; // 0x0c (bit 31: no large array)
    void* m_pScrap;        // 0x10
    uint32_t m_uiCount;    // 0x18
};

// src: reasoned name — returns both arrays and resets the block to empty.
void ScrapBuffer_Release(ScrapBuffer* self)
{
    void* pScrap = self->m_pScrap;
    if (pScrap == self->m_pLarge)
        self->m_uiSize = 0;

    int32_t size = (self->m_uiCount * 64 + 0x7f) & ~0x7f;

    ScrapHeap* heap = (ScrapHeap*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t aligned = (size + 0xf) & ~0xf;
    if (size > heap->m_iThreshold
        || (char*)pScrap + aligned != (char*)heap->m_pBump
        || heap->m_pKeepBlock == pScrap)
    {
        hkLifoAllocator_slowBlockFree(heap, pScrap, aligned);
    }
    else
    {
        heap->m_pBump = pScrap;
    }

    self->m_uiSize = 0;

    if ((int32_t)self->m_uiCapacity >= 0)
        ((MainAllocator*)hkContainerHeapAllocator_s_alloc)->Free(self->m_pLarge, (uint32_t)((uint64_t)(self->m_uiCapacity & 0x3fffffff) * 64));

    self->m_pLarge = 0;
    self->m_uiCapacity = 0x80000000;
}
}   // namespace ns_hkLocalArray_hkMatrix4f_dtor
