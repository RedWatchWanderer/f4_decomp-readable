// Functions of Havok/common/base/memory/allocator/lifo/hkLifoAllocator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include <intrin.h>
#include <cstdint>

// @f4 0x141506b70
namespace ns_hkLifoAllocator_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
};

extern unsigned char hkLifoAllocator_vftable[];

Object* hkLifoAllocator_ctor(Object* apArg1, int apArg2)
{
    apArg1->m8 = 0;
    apArg1->m10 = apArg2;
    apArg1->m0 = hkLifoAllocator_vftable;
    return apArg1;
}
}   // namespace ns_hkLifoAllocator_ctor

// @f4 0x141506b90
namespace ns_hkLifoAllocator_init {
struct Allocator
{
    virtual void* unk00();
    virtual void* unk08(uint32_t size);
};

struct Range
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
};

struct Object
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
};

struct Result
{
    uint64_t unk00;
    Object* buffer;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    Allocator* allocator;
};

void hkLifoAllocator_init(Result* result, uint64_t a, uint64_t b, Allocator* allocator)
{
    Object* buffer = (Object*)allocator->unk08(0x28);

    if (buffer != 0)
    {
        buffer->unk00 = 0;
        buffer->unk08 = 0;
        buffer->unk0c = 0x80000000;
        buffer->unk10 = 0;
        buffer->unk18 = 0;
        buffer->unk1c = 0x80000000;
        buffer->unk20 = 0;
    }
    else
    {
        buffer = 0;
    }

    result->unk38 = a;
    result->unk40 = b;
    result->buffer = buffer;
    result->unk18 = 0;
    result->unk20 = 0;
    result->unk28 = 0;
    result->unk30 = 0;
    result->allocator = allocator;
}
}   // namespace ns_hkLifoAllocator_init

// @f4 0x141506c30
namespace ns_hkLifoAllocator_quit {
// src: PC_PDB_2019 0x141506c30

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    inline void clearAndDeallocate(hkMemoryAllocator& a) {
        int cap = m_capacityAndFlags;
        m_size = 0;
        if (cap >= 0) {
            a.bufFree(m_data, (cap & 0x3fffffff) * (int)sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
};

struct Slab {
    void* m_a;
    void* m_b;
    void* m_c;
};

struct Implementation {
    hkArrayBase<Slab> m_slabs;
    hkArrayBase<void*> m_active;
    void* m_unk20;
};

class hkLifoAllocator {
public:
    void quit(hkMemoryAllocator* const allocators[3]);

    void* m_unk00;
    Implementation* m_impl;
    int m_slabSize;
    int m_pad14;
    void* m_cur;
    void* m_end;
    void* m_firstNonCachedSlab;
    void* m_cachedEmptySlab;
    hkMemoryAllocator* m_slabAllocator;
    hkMemoryAllocator* m_largeAllocator;
    hkMemoryAllocator* m_internalAllocator;
};

void hkLifoAllocator::quit(hkMemoryAllocator* const allocators[3]) {
    if (m_cur) {
        m_internalAllocator->blockFree(*m_impl->m_active.m_data, m_slabSize);
    }
    if (m_cachedEmptySlab) {
        m_internalAllocator->blockFree(m_cachedEmptySlab, m_slabSize);
    }
    Implementation* impl = m_impl;
    impl->m_active.clearAndDeallocate(*m_internalAllocator);
    impl = m_impl;
    impl->m_slabs.clearAndDeallocate(*m_internalAllocator);
    m_internalAllocator->blockFree(m_impl, sizeof(Implementation));
    m_impl = 0;
    if (allocators) {
        hkMemoryAllocator** out = const_cast<hkMemoryAllocator**>(allocators);
        out[0] = m_slabAllocator;
        out[1] = m_largeAllocator;
        out[2] = m_internalAllocator;
    }
}
}   // namespace ns_hkLifoAllocator_quit

// @f4 0x141506d40
namespace ns_hkLifoAllocator_blockAlloc {
class hkLifoAllocator
{
public:
    virtual void* blockAlloc(int numBytesIn);

protected:
    void* allocateFromNewSlab(int numBytes);

    void* m_impl;
    const int m_slabSize;
    void* m_cur;
    void* m_end;
};

// src: PC_PDB_2019 0x141506d40
void* hkLifoAllocator::blockAlloc(int numBytesIn)
{
    char* cur = (char*)m_cur;
    int aligned = (numBytesIn + 15) & ~15;
    char* newCur = cur + aligned;
    if (aligned > m_slabSize || newCur > (char*)m_end)
        return allocateFromNewSlab(aligned);
    m_cur = newCur;
    return cur;
}
}   // namespace ns_hkLifoAllocator_blockAlloc

// @f4 0x141506d80
namespace ns_hkLifoAllocator_blockFree {
struct Object
{
    uint8_t unk00[0x10];
    int32_t size;
    uint8_t unk14[0x18 - 0x14];
    void* end;
    uint8_t unk20[0x28 - 0x20];
    void* unk28;
};

void hkLifoAllocator_slowBlockFree(Object* allocator, void* ptr, uint32_t size);

void hkLifoAllocator_blockFree(Object* allocator, void* ptr, uint32_t size)
{
    int32_t alignedSize = (int32_t)((size + 0xF) & 0xFFFFFFF0);

    if ((int32_t)size <= allocator->size)
    {
        if ((char*)ptr + alignedSize == (char*)allocator->end && allocator->unk28 != ptr)
        {
            allocator->end = ptr;
            return;
        }
    }

    hkLifoAllocator_slowBlockFree(allocator, ptr, (uint32_t)alignedSize);
}
}   // namespace ns_hkLifoAllocator_blockFree

// @f4 0x141506dc0
namespace ns_hkLifoAllocator_bufAlloc {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* v1();
    virtual void* v2();
    virtual void* bufAlloc(int& reqNumBytesInOut);
};

class hkLifoAllocator : public hkMemoryAllocator
{
public:
    virtual void* bufAlloc(int& reqNumBytesInOut);
    inline void* blockAlloc(int numBytes)
    {
        int rounded = (numBytes + 15) & ~15;
        char* p = (char*)m_cur;
        char* next = p + rounded;
        if (rounded <= m_slabSize && next <= (char*)m_end)
        {
            m_cur = next;
            return p;
        }
        return allocateFromNewSlab(rounded);
    }
protected:
    void* allocateFromNewSlab(int numBytes);
    void* m_impl;
    const int m_slabSize;
    void* m_cur;
    void* m_end;
};

// src: PC_PDB_2019 0x141506dc0
void* hkLifoAllocator::bufAlloc(int& reqNumBytesInOut)
{
    int numBytes = (reqNumBytesInOut + 15) & ~15;
    reqNumBytesInOut = numBytes;
    return blockAlloc(numBytes);
}
}   // namespace ns_hkLifoAllocator_bufAlloc

// @f4 0x141506e00
namespace ns_hkLifoAllocator_bufFree {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter TLS slot
class hkLifoAllocator {
public:
    virtual ~hkLifoAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
    void fastBlockFree(void* p, int numBytesIn) {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (static_cast<char*>(p) + numBytes == m_cur) && (m_firstNonLifoEnd != p))
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }
protected:
    void slowBlockFree(void* p, int numBytes);
public:
    void* m_impl;              // 08
    int m_slabSize;            // 10
    void* m_cur;               // 18
    void* m_end;               // 20
    void* m_firstNonLifoEnd;   // 28
};
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkLifoAllocator& stack() { return m_stack; }
    hkLifoAllocator m_stack;
};

// src: PC_PDB_2019 0x141506e00
void hkLifoAllocator::bufFree(void* p, int numBytes) {
    fastBlockFree(p, numBytes);
}
}   // namespace ns_hkLifoAllocator_bufFree

// @f4 0x141506e40
namespace ns_hkLifoAllocator_bufRealloc {
class Allocator {
public:
    virtual void unk00();
    virtual void* unk08(uint32_t size);
    virtual void unk10(void* base, uint32_t size);

    uint64_t field08;
    uint64_t field10;
    uint64_t committed;
    uint64_t capacity;
};

void hkMemUtil_memCpy_void_void_int(void* destination, const void* source, uint32_t size);

void* hkLifoAllocator_bufRealloc(Allocator* allocator, void* base, uint32_t offset, uint32_t* used)
{
    uint32_t alignedOffset = (offset + 0xf) & 0xfffffff0;
    uint32_t alignedUsed = (*used + 0xf) & 0xfffffff0;

    *used = alignedUsed;

    int64_t offsetEnd = (int64_t)(int)alignedOffset + (int64_t)base;
    if ((uint64_t)offsetEnd == allocator->committed &&
        (uint64_t)((int64_t)(int)alignedUsed + (int64_t)base) <= allocator->capacity)
    {
        allocator->committed = (uint64_t)((int64_t)(int)alignedUsed + (int64_t)base);
        return base;
    }

    void* block = allocator->unk08(alignedUsed);
    uint32_t copySize = *used;
    if ((int)alignedOffset < (int)copySize)
        copySize = alignedOffset;
    hkMemUtil_memCpy_void_void_int(block, base, copySize);
    allocator->unk10(base, alignedOffset);
    return block;
}
}   // namespace ns_hkLifoAllocator_bufRealloc

// @f4 0x141506f20
namespace ns_hkLifoAllocator_allocateFromNewSlab {
struct Checkpoint_506f20 {
    void* m_cur;
    void* m_next;
    int m_idx;
    int m_pad;
};

struct Impl_506f20 {
    hkArrayBase<Checkpoint_506f20> m_checkpoints;
    hkArrayBase<void*> m_activePointers;
    int m_numExternalAllocations;
};

struct Lifo {
    void* m_vtable;
    Impl_506f20* m_impl;
    int m_slabSize;
    int m_pad14;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;
    void* m_cachedEmptySlab;
    hkMemoryAllocator* m_slabAllocator;
    hkMemoryAllocator* m_largeAllocator;
    hkMemoryAllocator* m_internalAllocator;

    void* hkLifoAllocator_allocateFromNewSlab(int nbytes);
};

void* Lifo::hkLifoAllocator_allocateFromNewSlab(int nbytes) {
    if (nbytes > m_slabSize) {
        m_impl->m_numExternalAllocations++;
        return m_largeAllocator->blockAlloc(nbytes);
    }
    void* slab;
    if (m_cachedEmptySlab) {
        slab = m_cachedEmptySlab;
        m_cachedEmptySlab = 0;
    } else {
        if (m_impl->m_activePointers.getSize() < 2) {
            slab = m_internalAllocator->blockAlloc(m_slabSize);
        } else {
            m_impl->m_numExternalAllocations++;
            slab = m_slabAllocator->blockAlloc(m_slabSize);
        }
    }
    if (m_impl->m_activePointers.getSize() != 0) {
        Checkpoint_506f20& cp = m_impl->m_checkpoints._expandOne(*m_internalAllocator);
        cp.m_next = slab;
        cp.m_cur = m_cur;
        cp.m_idx = m_impl->m_activePointers.getSize() - 1;
        m_firstNonLifoEnd = slab;
    }
    m_end = (char*)slab + m_slabSize;
    m_cur = (char*)slab + nbytes;
    m_impl->m_activePointers._pushBack(*m_internalAllocator, slab);
    return slab;
}
}   // namespace ns_hkLifoAllocator_allocateFromNewSlab
