// Functions of Havok/common/base/container/blockstream/allocator/hkThreadLocalBlockStreamAllocator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include "hkPlanarPrelude.h"
#include <new>
#include <intrin.h>
#include <xmmintrin.h>
#include "shared/hkBlockStreamBase.h"

// @f4 0x141764db0  Havok/common/base/container/blockstream/allocator/hkThreadLocalBlockStreamAllocator.cpp:16
namespace ns_hkThreadLocalBlockStreamAllocator_blockAlloc {
struct hkBlockStreamAllocator
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void blockAllocBatch(void* objects, uint32_t count);
};

struct hkThreadLocalBlockStreamAllocator
{
    void* unk00;
    hkBlockStreamAllocator* m_blockStreamAllocator;
    int32_t m_numFreeBlocks;
    void* objects[6];
    void* blockAlloc();
};

void* hkThreadLocalBlockStreamAllocator::blockAlloc()
{
    int32_t count = this->m_numFreeBlocks;
    if (count > 0)
    {
        --count;
        this->m_numFreeBlocks = count;
        return objects[count];
    }
    m_blockStreamAllocator->blockAllocBatch(objects, 6);
    this->m_numFreeBlocks = 5;
    return objects[5];
}
}   // namespace ns_hkThreadLocalBlockStreamAllocator_blockAlloc

// @f4 0x141764e00  Havok/common/base/container/blockstream/allocator/hkThreadLocalBlockStreamAllocator.cpp:41
struct CallbackOwner {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void blockFreeBatch(void* items, uint32_t count);
};

struct ItemBatch {
    uint64_t unk00;
    CallbackOwner* m_blockStreamAllocator;
    int32_t m_numFreeBlocks;
    uint32_t unk14;
    void* m_freeBlocks[8];
};

void hkThreadLocalBlockStreamAllocator_blockFree(ItemBatch* batch, void* blockPpu)
{
    batch->m_freeBlocks[batch->m_numFreeBlocks++] = blockPpu;
    int32_t count = batch->m_numFreeBlocks;
    if (count < 8)
        return;
    CallbackOwner* owner = batch->m_blockStreamAllocator;
    int32_t remaining = count - 6;
    owner->blockFreeBatch(&batch->m_freeBlocks[remaining], 6);
    batch->m_numFreeBlocks = remaining;
}

// @f4 0x141764e60  Havok/common/base/container/blockstream/allocator/hkThreadLocalBlockStreamAllocator.cpp:101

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

// @f4 0x141764f30  Havok/common/base/container/blockstream/allocator/hkThreadLocalBlockStreamAllocator.cpp:65
namespace ns_hkThreadLocalBlockStreamAllocator_clear {
struct hkThreadLocalBlockStreamAllocator;
struct hkBlockStreamAllocator;

struct hkThreadLocalBlockStreamAllocator
{
    uint8_t pad0[0x8];
    hkBlockStreamAllocator* m_blockStreamAllocator; // +0x8
    int m_numFreeBlocks; // +0x10
    uint8_t pad14[0x4];
    unsigned char m_freeBlocks[0x40]; // +0x18
    void clear();
};

struct hkBlockStreamAllocator
{
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void blockAllocBatch();
    virtual void blockFreeBatch(void*, int);
};


void hkThreadLocalBlockStreamAllocator::clear()
{
    if (m_numFreeBlocks != 0)
    {
        m_blockStreamAllocator->blockFreeBatch(m_freeBlocks, m_numFreeBlocks);
        m_numFreeBlocks = 0;
    }
}
}   // namespace ns_hkThreadLocalBlockStreamAllocator_clear
