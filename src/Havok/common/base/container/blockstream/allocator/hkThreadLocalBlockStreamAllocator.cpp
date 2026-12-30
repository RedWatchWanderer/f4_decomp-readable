// Functions of Havok/common/base/container/blockstream/allocator/hkThreadLocalBlockStreamAllocator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include "hkPlanarPrelude.h"
#include <new>
#include <intrin.h>
#include <xmmintrin.h>
#include "shared/hkBlockStreamBase.h"

// @f4 0x141764db0
namespace ns_hkThreadLocalBlockStreamAllocator_blockAlloc {
struct hkBlockStreamAllocator
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* objects, uint32_t count);
};

struct hkThreadLocalBlockStreamAllocator
{
    void* unk00;
    hkBlockStreamAllocator* allocator;
    int32_t count;
    void* objects[6];
};

void* hkThreadLocalBlockStreamAllocator_blockAlloc(hkThreadLocalBlockStreamAllocator* pool)
{
    int32_t count = pool->count;
    if (count > 0)
    {
        --count;
        pool->count = count;
        return pool->objects[count];
    }
    pool->allocator->unk20(pool->objects, 6);
    pool->count = 5;
    return pool->objects[5];
}
}   // namespace ns_hkThreadLocalBlockStreamAllocator_blockAlloc

// @f4 0x141764e00
struct CallbackOwner {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28(void* items, uint32_t count);
};

struct ItemBatch {
    uint64_t unk00;
    CallbackOwner* owner;
    int32_t count;
    uint32_t unk14;
    void* items[8];
};

void hkThreadLocalBlockStreamAllocator_blockFree(ItemBatch* batch, void* value)
{
    batch->items[batch->count++] = value;
    int32_t count = batch->count;
    if (count < 8)
        return;
    CallbackOwner* owner = batch->owner;
    int32_t remaining = count - 6;
    owner->unk28(&batch->items[remaining], 6);
    batch->count = remaining;
}

// @f4 0x141764e60

class hkBlockStreamAllocator
{
public:
    virtual void dummy00();
    virtual void dummy08();
    virtual void dummy10();
    virtual void dummy18();
    virtual void dummy20();
    virtual void blockFreeBatch(hkBlockStreamBase::Block** blocks, int nblocks);
};

// src: PC_PDB_2019 0x141764e60
class hkThreadLocalBlockStreamAllocator
{
public:
    void blockFreeBatch(hkBlockStreamBase::Block** blocks, int nblocks);

    int m_threadId;
    hkBlockStreamAllocator* m_blockStreamAllocator;
    int m_numFreeBlocks;
    hkBlockStreamBase::Block* m_freeBlocks[64];
};

void hkThreadLocalBlockStreamAllocator::blockFreeBatch(hkBlockStreamBase::Block** blocks, int nblocks)
{
    if (nblocks >= 6)
    {
        m_blockStreamAllocator->blockFreeBatch(blocks, nblocks);
        return;
    }
    int numFree = m_numFreeBlocks;
    if (numFree + nblocks >= 8)
    {
        int n = numFree > 6 ? 6 : numFree;
        numFree -= n;
        m_blockStreamAllocator->blockFreeBatch(&m_freeBlocks[numFree], n);
        m_numFreeBlocks = numFree;
    }
    for (int i = 0; i < nblocks; i++)
        m_freeBlocks[m_numFreeBlocks + i] = blocks[i];
    m_numFreeBlocks += nblocks;
}

// @f4 0x141764f30
namespace ns_hkThreadLocalBlockStreamAllocator_clear {
struct hkThreadLocalBlockStreamAllocator;
struct hkBlockStreamAllocator;

struct hkThreadLocalBlockStreamAllocator
{
    uint8_t pad0[0x8];
    hkBlockStreamAllocator* m_blockStreamAllocator; // +0x8
    int m_numFreeBlocks; // +0x10
    uint8_t pad14[0x4];
    unsigned char m18; // +0x18
};

struct hkBlockStreamAllocator
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5(void*, int);
};


void hkThreadLocalBlockStreamAllocator_clear(hkThreadLocalBlockStreamAllocator* apArg1)
{
    if (apArg1->m_numFreeBlocks != 0)
    {
        apArg1->m_blockStreamAllocator->vf5(&apArg1->m18, apArg1->m_numFreeBlocks);
        apArg1->m_numFreeBlocks = 0;
    }
}
}   // namespace ns_hkThreadLocalBlockStreamAllocator_clear
