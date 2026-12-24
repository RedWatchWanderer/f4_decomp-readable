#include "f4_common.h"

struct Elem {
    uint64_t q[2];
};

inline void* operator new(size_t, void* p) throw() { return p; }

struct LocalHkArray {
    Elem* data;
    int size;
    int capacityAndFlags;

    void hkArrayBase_HavokError_hkFileLine_pushBack(void* allocator, const Elem* value);
};

void hkArrayUtil_reserveMore(void* allocator, void* array, int elemSize);

void LocalHkArray::hkArrayBase_HavokError_hkFileLine_pushBack(void* allocator, const Elem* value) {
    if (size == (capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(allocator, this, 0x10);
    new (&data[size]) Elem(*value);
    ++size;
}
