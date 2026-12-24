#include "f4_common.h"

struct Elem_140635320 {
    uint64_t q[2];
};

inline void* operator new(size_t, void* p) throw() { return p; }

struct hkArray_140635320 {
    Elem_140635320* data;
    int size;
    int capacityAndFlags;

    void hkArrayBase_HavokError_hkFileLine_pushBack(void* allocator, const Elem_140635320* value);
};

void hkArrayUtil_reserveMore(void* allocator, void* array, int elemSize);

void hkArray_140635320::hkArrayBase_HavokError_hkFileLine_pushBack(void* allocator, const Elem_140635320* value) {
    if (size == (capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(allocator, this, 0x10);
    new (&data[size]) Elem_140635320(*value);
    ++size;
}
