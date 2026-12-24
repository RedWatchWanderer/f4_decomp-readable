// Functions of Umbra/BufferAllocator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <algorithm>
#include <string.h>

// @f4 0x142924c50
namespace ns_Umbra_BufferAllocator_release {
// Umbra fixed-size slot pool: a bit per 32-byte slot marks it used; slotsEnd is one past the last used slot.
struct __declspec(align(16)) UmbraPoolSlot
{
    uint8_t data[32];
};

struct UmbraSlotPool
{
    uint32_t usedBits[33];  // 0x00
    int slotsEnd;                // 0x84
    UmbraPoolSlot slots[1];      // 0x90

    void freeSlots(UmbraPoolSlot* first, int count);
};

static __forceinline void clearBitRange(uint32_t* bits, int start, int end)
{
    uint32_t* word = bits + (start >> 5);
    int shift = start & 31;
    int left = end - start;
    uint32_t mask = ~((1u << shift) - 1);
    if (mask != 0xFFFFFFFF && ((end ^ start) & ~31) != 0)
    {
        *word++ &= ~mask;
        left += shift - 32;
        mask = 0xFFFFFFFF;
    }
    while (left >= 32)
    {
        *word++ = 0;
        left -= 32;
    }
    if (left != 0)
        *word &= ~(((1u << (end & 31)) - 1) & mask);
}

// src: reasoned name (Umbra slot pool release; clears the used bits of count slots starting at first)
void UmbraSlotPool::freeSlots(UmbraPoolSlot* first, int count)
{
    int index = (int)((char*)first - (char*)slots) >> 5;
    if (index >= slotsEnd)
        return;
    int end = index + count;
    clearBitRange(usedBits, index, end);
    if (end == slotsEnd)
        slotsEnd = index;
}
}   // namespace ns_Umbra_BufferAllocator_release

// @f4 0x142924d30
namespace ns_Umbra_BufferAllocator_releaseBuffer {
struct UmbraPoolSlot;

// src: PC_PDB_2019 0x142924d30
struct UmbraAreaRef
{
    uint8_t m_x0;
    uint8_t m_y0;
    uint8_t m_x1;
    uint8_t m_y1;
    uint32_t m_unknown04;
    UmbraPoolSlot* m_pSlot;
};

class UmbraSlotPool
{
public:
    void freeSlots(UmbraPoolSlot* apSlot, int aiCount);

    void Umbra_BufferAllocator_releaseBuffer(const UmbraAreaRef& aArea);

private:
    char m_unknown000[0x8090];
    UmbraPoolSlot* m_pUnusedSlotHead;
};

void UmbraSlotPool::Umbra_BufferAllocator_releaseBuffer(const UmbraAreaRef& aArea)
{
    UmbraPoolSlot* pSlot = aArea.m_pSlot;
    if (!pSlot || pSlot == m_pUnusedSlotHead)
        return;
    int b[4];
    b[0] = aArea.m_x0;
    b[1] = aArea.m_y0;
    b[2] = aArea.m_x1;
    b[3] = aArea.m_y1;
    const int slots = (b[2] - b[0]) * (b[3] - b[1]);
    freeSlots(pSlot, (int)(((unsigned __int64)((__int64)slots * 4) + 0x1f) >> 5));
}
}   // namespace ns_Umbra_BufferAllocator_releaseBuffer
