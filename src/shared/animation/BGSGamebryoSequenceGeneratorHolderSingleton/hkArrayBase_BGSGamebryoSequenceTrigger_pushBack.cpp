#include "f4_common.h"

void hkArrayUtil_reserveMore(void* allocator, void* array, int elemSize);

struct PlacementTag;
inline void* operator new(size_t, PlacementTag* p) { return p; }
inline void operator delete(void*, PlacementTag*) {}

struct BGSGamebryoSequenceTrigger
{
    char data[24];
    BGSGamebryoSequenceTrigger(const BGSGamebryoSequenceTrigger* src);
};

struct LocalArray
{
    BGSGamebryoSequenceTrigger* m_data;       // 0x00
    int m_size;                   // 0x08
    uint32_t m_capacityAndFlags;  // 0x0c

    void hkArrayBase_BGSGamebryoSequenceTrigger_pushBack(void* allocator, const BGSGamebryoSequenceTrigger* value);
};


void LocalArray::hkArrayBase_BGSGamebryoSequenceTrigger_pushBack(void* alloc, const BGSGamebryoSequenceTrigger* t)
{
    if (m_size == (int)(m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, this, 24);
    new ((PlacementTag*)&m_data[m_size]) BGSGamebryoSequenceTrigger(t);
    ++m_size;
}
