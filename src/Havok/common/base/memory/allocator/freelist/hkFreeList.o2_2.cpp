// Functions of Havok/common/base/memory/allocator/freelist/hkFreeList in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1419e8d00
namespace ns_hkFreeList_ctor {
class hkMemoryAllocator;

class hkFreeList
{
public:
    hkFreeList(unsigned __int64 elementSize, unsigned __int64 align, unsigned __int64 blockSize, hkMemoryAllocator* elementAllocator, hkMemoryAllocator* blockAllocator);
protected:
    void _init(unsigned __int64 elementSize, unsigned __int64 align, unsigned __int64 blockSize, hkMemoryAllocator* elementAllocator, hkMemoryAllocator* blockAllocator);
};

// src: PC_PDB_2019 0x1419e8d00
hkFreeList::hkFreeList(unsigned __int64 elementSize, unsigned __int64 align, unsigned __int64 blockSize, hkMemoryAllocator* elementAllocator, hkMemoryAllocator* blockAllocator)
{
    _init(elementSize, align, blockSize, elementAllocator, blockAllocator);
}
}   // namespace ns_hkFreeList_ctor

// @f4 0x1419e8d80
namespace ns_hkFreeList_init_hkFreeList {
class hkFreeList;
class hkMemoryAllocator;

class hkFreeList
{
public:
    // src: PC_PDB_2019 0x1419e8dd0
    void freeAllMemory();
    // src: PC_PDB_2019 0x1419e8d80
    void init(unsigned __int64, unsigned __int64, unsigned __int64, hkMemoryAllocator*, hkMemoryAllocator*);
protected:
    // src: PC_PDB_2019 0x1419e9870
    void _init(unsigned __int64, unsigned __int64, unsigned __int64, hkMemoryAllocator*, hkMemoryAllocator*);
};

// src: PC_PDB_2019 0x1419e8d80 (function name)
// src: PDB 1.10.155 (parameter names)
void hkFreeList::init(unsigned __int64 elementSize, unsigned __int64 align, unsigned __int64 blockSize, hkMemoryAllocator* elementAllocator, hkMemoryAllocator* blockAllocator)
{
    freeAllMemory();
    _init(elementSize, align, blockSize, elementAllocator, blockAllocator);
}
}   // namespace ns_hkFreeList_init_hkFreeList

// @f4 0x1419e8dd0
namespace ns_hkFreeList_freeAllMemory {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    void* m28; // +0x28
    uint8_t pad30[0x10];
    void* m40; // +0x40
    void* m48; // +0x48
    uint8_t pad50[0x10];
    void* m60; // +0x60
    void* m68; // +0x68
};

void hkFreeList_freeBlocks(Object*, void*);

void hkFreeList_freeAllMemory(Object* apArg1)
{
    hkFreeList_freeBlocks(apArg1, apArg1->m18);
    void* value = apArg1->m20;
    apArg1->m18 = 0;
    hkFreeList_freeBlocks(apArg1, value);
    apArg1->m20 = 0;
    apArg1->m0 = 0;
    apArg1->m28 = 0;
    apArg1->m68 = 0;
    apArg1->m60 = 0;
    apArg1->m40 = 0;
    apArg1->m48 = 0;
    apArg1->m10 = 0;
}
}   // namespace ns_hkFreeList_freeAllMemory

// @f4 0x1419e8e30
namespace ns_hkFreeList_freeAll {
void hkFreeList_freeAll(uint64_t *argument1)
{
  int64_t *value1;
  int64_t value2;
  uint64_t value3;

  argument1[0xd] = argument1[0xc];
  value1 = (int64_t *)argument1[3];
  if (value1 != (int64_t *)0x0) {
    *argument1 = 0;
    value2 = *value1;
    while (value2 != 0) {
      value1 = (int64_t *)*value1;
      value2 = *value1;
    }
    *value1 = argument1[4];
    value3 = argument1[3];
    argument1[3] = 0;
    argument1[8] = 0;
    argument1[9] = 0;
    argument1[2] = 0;
    argument1[4] = value3;
  }
  return;
}
}   // namespace ns_hkFreeList_freeAll

// @f4 0x1419e8e80
namespace ns_hkFreeList_getMemoryStatistics {
struct Source {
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

struct Result {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

uint64_t hkFreeList_calculateBlockAllocatedSize(Source* source, uint64_t value);

void hkFreeList_getMemoryStatistics(Source* source, Result* result)
{
    result->unk00 = hkFreeList_calculateBlockAllocatedSize(source, source->unk20) + hkFreeList_calculateBlockAllocatedSize(source, source->unk18);
    uint64_t offset = source->unk68;
    uint64_t scale = source->unk08;
    uint64_t span = source->unk60;
    uint64_t product = scale * offset;
    result->unk18 = product;
    uint64_t remaining = span - offset;
    uint64_t scaledRemaining = remaining * source->unk08;
    result->unk08 = scaledRemaining;
    uint64_t finalScale = source->unk08;
    result->unk20 = product;
    result->unk28 = finalScale;
}
}   // namespace ns_hkFreeList_getMemoryStatistics

// @f4 0x1419e8f00
namespace ns_hkFreeList_findGarbage {
class hkFreeList
{
public:
    struct Element
    {
        Element* m_next;
    };

    struct Block
    {
        Block* m_next;
        hkUint8* m_elementsAlloc;
        hkUint8* m_elements;
        hk_size_t m_numElements;
    };

    int findGarbage();

protected:
    void _moveTopToFree();

    Element* m_free;
    hk_size_t m_elementSize;
    Block* m_lastIncrementalBlock;
    Block* m_activeBlocks;
    Block* m_freeBlocks;
    hk_size_t m_blockSize;
    hk_size_t m_align;
    hk_size_t m_numBlockElements;
    hkUint8* m_top;
    hkUint8* m_blockEnd;
    hkMemoryAllocator* m_elementAllocator;
    hkMemoryAllocator* m_blockAllocator;
    hk_size_t m_totalNumElements;
    hk_size_t m_numFreeElements;
};

// hkAlgorithm::sortList<hkFreeList::Element>
hkFreeList::Element* hkAlgorithm_sortList_hkFreeList_Element(hkFreeList::Element* head);

hkFreeList::Block* _sortByAllocationAddress(hkFreeList::Block* blocks);

// src: PC_PDB_2019 0x1419e8f00
int hkFreeList::findGarbage()
{
    if (!m_activeBlocks)
    {
        return 0;
    }

    // Sort the blocks and the free elements by address, so they can be walked together
    m_activeBlocks = _sortByAllocationAddress(m_activeBlocks);
    _moveTopToFree();
    m_free = hkAlgorithm_sortList_hkFreeList_Element(m_free);

    // Dummy list heads, so the first block and element unlink like the rest
    Block activeBlocksHead;
    activeBlocksHead.m_next = m_activeBlocks;
    Element freeElementsHead;
    freeElementsHead.m_next = m_free;

    Block* prevBlock = &activeBlocksHead;
    Element* prevElement = &freeElementsHead;

    int numFreeBlocks = 0;
    Element* cur = freeElementsHead.m_next;
    Block* block = activeBlocksHead.m_next;
    while (block)
    {
        hkUint8* start = block->m_elements;
        hkUint8* end = start + block->m_numElements * m_elementSize;

        // Count how many consecutive free elements start the block
        while (start == (hkUint8*)cur && start < end)
        {
            cur = cur->m_next;
            start += m_elementSize;
        }

        if (start == end)
        {
            // Every element is free: move the block to the free block list, and drop its elements
            prevBlock->m_next = block->m_next;
            numFreeBlocks++;
            block->m_next = m_freeBlocks;
            m_freeBlocks = block;
            block = prevBlock->m_next;
            prevElement->m_next = cur;
        }
        else
        {
            // Skip the free elements that are in this block
            while (cur && (hkUint8*)cur < end)
            {
                cur = cur->m_next;
            }
            while (prevElement->m_next != cur)
            {
                prevElement = prevElement->m_next;
            }
            prevBlock = block;
            block = block->m_next;
        }
    }

    m_free = freeElementsHead.m_next;
    m_activeBlocks = activeBlocksHead.m_next;
    m_lastIncrementalBlock = nullptr;
    return numFreeBlocks;
}
}   // namespace ns_hkFreeList_findGarbage
