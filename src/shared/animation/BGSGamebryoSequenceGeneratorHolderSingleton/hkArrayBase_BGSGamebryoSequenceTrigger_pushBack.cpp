#include "f4_common.h"

void hkArrayUtil_reserveMore(void* allocator, void* array, int elemSize);

struct PlacementTag_14080bcb0;
inline void* operator new(size_t, PlacementTag_14080bcb0* p) { return p; }
inline void operator delete(void*, PlacementTag_14080bcb0*) {}

struct Elem_BGSGamebryoSequenceTrigger_ctor_BGSGamebryoSequenceTrigger
{
    char data[24];
    Elem_BGSGamebryoSequenceTrigger_ctor_BGSGamebryoSequenceTrigger(const Elem_BGSGamebryoSequenceTrigger_ctor_BGSGamebryoSequenceTrigger* src);
};

struct Array_14080bcb0
{
    Elem_BGSGamebryoSequenceTrigger_ctor_BGSGamebryoSequenceTrigger* data;       // 0x00
    int size;                   // 0x08
    uint32_t capacityAndFlags;  // 0x0c

    void hkArrayBase_BGSGamebryoSequenceTrigger_pushBack(void* allocator, const Elem_BGSGamebryoSequenceTrigger_ctor_BGSGamebryoSequenceTrigger* value);
};


void Array_14080bcb0::hkArrayBase_BGSGamebryoSequenceTrigger_pushBack(void* allocator, const Elem_BGSGamebryoSequenceTrigger_ctor_BGSGamebryoSequenceTrigger* value)
{
    if (size == (int)(capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(allocator, this, 24);
    new ((PlacementTag_14080bcb0*)&data[size]) Elem_BGSGamebryoSequenceTrigger_ctor_BGSGamebryoSequenceTrigger(value);
    ++size;
}
