#include "f4_common.h"

void hkArrayUtil_reserveMore(void* allocator, void* array, int elemSize);

struct PlacementTag;
inline void* operator new(size_t, PlacementTag* p) { return p; }
inline void operator delete(void*, PlacementTag*) {}

struct Elem_BGSGamebryoSequenceTrigger_ctor_BGSGamebryoSequenceGenerator_2
{
    char data[24];
    Elem_BGSGamebryoSequenceTrigger_ctor_BGSGamebryoSequenceGenerator_2(const Elem_BGSGamebryoSequenceTrigger_ctor_BGSGamebryoSequenceGenerator_2* src);
};

struct LocalArray
{
    Elem_BGSGamebryoSequenceTrigger_ctor_BGSGamebryoSequenceGenerator_2* data;       // 0x00
    int size;                   // 0x08
    uint32_t capacityAndFlags;  // 0x0c

    void hkArrayBase_BGSGamebryoSequenceTrigger_pushBack(void* allocator, const Elem_BGSGamebryoSequenceTrigger_ctor_BGSGamebryoSequenceGenerator_2* value);
};


void LocalArray::hkArrayBase_BGSGamebryoSequenceTrigger_pushBack(void* allocator, const Elem_BGSGamebryoSequenceTrigger_ctor_BGSGamebryoSequenceGenerator_2* value)
{
    if (size == (int)(capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(allocator, this, 24);
    new ((PlacementTag*)&data[size]) Elem_BGSGamebryoSequenceTrigger_ctor_BGSGamebryoSequenceGenerator_2(value);
    ++size;
}
