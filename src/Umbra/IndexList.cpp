// Functions of Umbra/IndexList in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <math.h>
#include <string.h>
#include <atomic>
#include <emmintrin.h>
#include <algorithm>

// @f4 0x1428a7b40
namespace ns_Umbra_IndexList_ctor_int_int_int {
struct Record {
    void* pointer;
    uint32_t a;
    uint32_t b;
};

// Constructs a record in the storage (aligned to 8 bytes) when there is storage.
char* Umbra_IndexList_ctor_int_int_int(char* storage, void* pointer, uint32_t a, uint32_t b)
{
    if (storage) {
        Record* record = reinterpret_cast<Record*>((reinterpret_cast<uintptr_t>(storage) + 7) & ~static_cast<uintptr_t>(7));
        if (record) {
            record->pointer = pointer;
            record->a = a;
            record->b = b;
        }
    }
    return storage;
}
}   // namespace ns_Umbra_IndexList_ctor_int_int_int

// @f4 0x1428a7b60
namespace ns_Umbra_IndexList_ctor_void {
struct Record {
    void* first;
    void* second;
};

// Constructs an empty record in the storage (aligned to 8 bytes) when there is storage.
char* Umbra_IndexList_ctor_void(char* storage)
{
    if (storage) {
        Record* record = reinterpret_cast<Record*>((reinterpret_cast<uintptr_t>(storage) + 7) & ~static_cast<uintptr_t>(7));
        if (record) {
            record->first = 0;
            record->second = 0;
        }
    }
    return storage;
}
}   // namespace ns_Umbra_IndexList_ctor_void

// @f4 0x1428aeb10
namespace ns_Umbra_IndexList_getPtr {
// Reads the 8-byte value at the pointer rounded up to 8 bytes.
void* Umbra_IndexList_getPtr(char* pointer)
{
    void** slot = !pointer ? 0 : reinterpret_cast<void**>((reinterpret_cast<uintptr_t>(pointer) + 7) & ~static_cast<uintptr_t>(7));
    return *slot;
}
}   // namespace ns_Umbra_IndexList_getPtr

// @f4 0x1428aed00
namespace ns_Umbra_IndexList_getSize {
struct Node {
    uint64_t unk00;
    int32_t value;
    uint32_t next;
};

uint64_t Umbra_IndexList_getSize(Node* __restrict node)
{
    int32_t* nextPtr;
    int32_t value;
    int32_t* valuePtr;
    Node* q = !node ? node : (Node*)(((uintptr_t)node + 7) & ~(uintptr_t)7);
    valuePtr = &q->value;
    value = *valuePtr;
    nextPtr = (int32_t*)((((uint8_t*)q)) + 0xc);
    if (*nextPtr <= value) {
        valuePtr = nextPtr;
    }
    return (uint32_t)(*valuePtr);
}
}   // namespace ns_Umbra_IndexList_getSize
