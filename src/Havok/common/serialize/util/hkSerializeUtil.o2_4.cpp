// Functions of Havok/common/serialize/util/hkSerializeUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141502d70
namespace ns_hkAllocateStack_char_hkSerializeUtil {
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

typedef uint8_t Elem;

Elem* hkAllocateStack_char_hkSerializeUtil(int numElems) {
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
}   // namespace ns_hkAllocateStack_char_hkSerializeUtil

// @f4 0x141502dc0
namespace ns_hkDeallocateStack_char_hkSerializeUtil {
// src: Havok (hkDeallocateStack): returns a block to the thread's LIFO allocator; frees in place when it is the
// last block of the current slab, otherwise hands it to hkLifoAllocator::slowBlockFree (slowBlockFree).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot of the thread's router)

// src: Havok (hkLifoAllocator)
class hkLifoAllocator
{
public:
    void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (char*)p + numBytes == m_cur && m_firstNonLifoEnd != p)
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }

    void slowBlockFree(void* p, int numBytes);   // hkLifoAllocator::slowBlockFree

    void* m_vtable;              // 00
    void* m_impl;                // 08
    int m_slabSize;              // 10
    void* m_cur;                 // 18
    void* m_end;                 // 20
    void* m_firstNonLifoEnd;     // 28
};

// src: Havok (hkMemoryRouter, one per thread, found through a TLS slot; its LIFO stack comes first)
class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkLifoAllocator& stack() { return m_stack; }

    hkLifoAllocator m_stack;   // 00
};

void hkDeallocateStack141502dc0(void* p, int numBytes)
{
    int alignedBytes = (numBytes + 127) & ~127;
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, alignedBytes);
}
}   // namespace ns_hkDeallocateStack_char_hkSerializeUtil

// @f4 0x141502f00
namespace ns_hkLocalBuffer_char_ctor_hkSerializeUtil {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void slowBlockFree(void* block, int numBytes);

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

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

inline hkLifoAllocator& hkStackAllocator()
{
    return *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
T* hkAllocateStack(int numElements, const char* what);

template <class T>
inline T* hkAllocateStackInline(int numElements)
{
    hkLifoAllocator& allocator = hkStackAllocator();
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// Frees numElements Ts taken from the thread's Havok stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
inline void hkDeallocateStackInline(T* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    hkStackAllocator().blockFree(elements, numBytes);
}

// A block of Ts on the thread's Havok stack for the lifetime of the object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalBuffer {
public:
    hkLocalBuffer(int numElements, const char* what);
    ~hkLocalBuffer();

    T* m_p;
    int m_size;
};

template <>
hkLocalBuffer<char>::hkLocalBuffer(int numElements, const char* what)
{
    m_p = hkAllocateStackInline<char>(numElements);
    m_size = numElements;
}
}   // namespace ns_hkLocalBuffer_char_ctor_hkSerializeUtil

// @f4 0x141502fa0
namespace ns_hkStringMap_hkTypeInfo_hkContainerHeapAllocator_ctor {
// src: reasoned; an empty tag type passed by value
struct Tag {
    bool value;
};

void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(void* object, Tag tag);

// src: reasoned; hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor with an empty tag argument, returning the object. Name unknown.
void* hkStringMap_hkTypeInfo_hkContainerHeapAllocator_ctor(void* object)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(object, Tag());
    return object;
}
}   // namespace ns_hkStringMap_hkTypeInfo_hkContainerHeapAllocator_ctor

// @f4 0x141502fe0
namespace ns_hkSerializeUtil_FormatDetails_ctor {
void hkStringPtr_ctor_void(void* self) throw();

struct Object
{
    char pad00[8];
    char member[0x10];          // 0x08
    void* data;                 // 0x18
    int size;                   // 0x20
    uint32_t capacityAndFlags;  // 0x24
};

Object* hkSerializeUtil_FormatDetails_ctor(Object* self)
{
    hkStringPtr_ctor_void(&self->member);
    self->data = 0;
    self->size = 0;
    self->capacityAndFlags = 0x80000000;
    return self;
}
}   // namespace ns_hkSerializeUtil_FormatDetails_ctor
