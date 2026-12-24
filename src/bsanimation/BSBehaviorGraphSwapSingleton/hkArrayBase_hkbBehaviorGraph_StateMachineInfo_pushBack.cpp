#include "f4_common.h"

struct Elem_1416fc2d0 {
    uint64_t q[6];
};

inline void* operator new(size_t, void* p) throw() { return p; }

struct hkArray_1416fc2d0 {
    Elem_1416fc2d0* data;
    int size;
    int capacityAndFlags;

    void hkArrayBase_hkbBehaviorGraph_StateMachineInfo_pushBack(void* allocator, const Elem_1416fc2d0* value);
};

void hkArrayUtil_reserveMore(void* allocator, void* array, int elemSize);

void hkArray_1416fc2d0::hkArrayBase_hkbBehaviorGraph_StateMachineInfo_pushBack(void* allocator, const Elem_1416fc2d0* value) {
    if (size == (capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(allocator, this, 0x30);
    new (&data[size]) Elem_1416fc2d0(*value);
    ++size;
}
