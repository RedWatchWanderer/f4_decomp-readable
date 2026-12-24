// Functions of Havok/common/base/memory/allocator/hkMemoryAllocator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x14174c980
namespace ns_hkMemoryAllocator_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkMemoryAllocator_vftable[];

void* hkMemoryAllocator_dtor(Object* apArg1)
{
    apArg1->m0 = hkMemoryAllocator_vftable;
    return hkMemoryAllocator_vftable;
}
}   // namespace ns_hkMemoryAllocator_dtor

// @f4 0x14174c9a0
namespace ns_hkMemoryAllocator_bufAlloc_hkMemoryAllocator {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1(int);
};

struct Object2
{
    int m0; // +0x0
};


void hkMemoryAllocator_bufAlloc_hkMemoryAllocator(Object* apArg1, Object2* apArg2)
{
    apArg1->vf1(apArg2->m0);
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_hkMemoryAllocator

// @f4 0x14174c9c0
namespace ns_hkMemoryAllocator_bufRealloc {
namespace hkMemUtil
{
    void memCpy(void* dst, const void* src, int nbytes);
}

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
    virtual void* bufRealloc(void* pold, int oldNumBytes, int& reqNumBytesInOut);
};

// src: PC_PDB_2019 0x14174c9c0
void* hkMemoryAllocator::bufRealloc(void* pold, int oldNumBytes, int& reqBytesInOut)
{
    void* pnew = bufAlloc(reqBytesInOut);
    if (pnew)
    {
        int n = oldNumBytes < reqBytesInOut ? oldNumBytes : reqBytesInOut;
        hkMemUtil::memCpy(pnew, pold, n);
    }
    bufFree(pold, oldNumBytes);
    return pnew;
}
}   // namespace ns_hkMemoryAllocator_bufRealloc

// @f4 0x14174ca40
namespace ns_hkMemoryAllocator_blockAllocBatch {
// src: PC_PDB_2019 0x14174ca40
// Allocates numPtrs blocks of blockSize bytes and stores them in ptrsOut.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockAllocBatch(void** ptrsOut, int numPtrs, int blockSize);
};

void hkMemoryAllocator::blockAllocBatch(void** ptrsOut, int numPtrs, int blockSize)
{
    for (int i = 0; i < numPtrs; ++i)
    {
        ptrsOut[i] = blockAlloc(blockSize);
    }
}
}   // namespace ns_hkMemoryAllocator_blockAllocBatch

// @f4 0x14174cab0
namespace ns_hkMemoryAllocator_blockFreeBatch {
struct Receiver
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10(void* item, int value) = 0;
};

void hkMemoryAllocator_blockFreeBatch(Receiver* receiver, void** items, uint32_t count, int value)
{
    if ((int)count <= 0)
        return;

    void** cursor = items;
    size_t remaining = count;

    do {
        void* item = *cursor;
        if (item != 0)
            receiver->unk10(item, value);
        cursor += 1;
        --remaining;
    } while (remaining != 0);
}
}   // namespace ns_hkMemoryAllocator_blockFreeBatch
