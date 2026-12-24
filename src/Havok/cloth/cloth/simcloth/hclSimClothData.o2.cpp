// Functions of Havok/cloth/cloth/simcloth/hclSimClothData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <atomic>
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141ec3030
namespace ns_hkArray_hclSimClothData_ParticleData_hkContainerHeapAllocator_setSize {
struct Elem
{
    char pad[0x10];
};

struct Array
{
    Elem* data;       // 0x00
    int size;                   // 0x08
    uint32_t capacityAndFlags;  // 0x0c

    void hkArray_hclSimClothData_ParticleData_hkContainerHeapAllocator_setSize(int newSize);
};

extern char hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(void* result, void* info, Array* self, int newCapacity, int elemSize);
void hclSimClothData_ParticleData_ctor(Elem* e);

void Array::hkArray_hclSimClothData_ParticleData_hkContainerHeapAllocator_setSize(int newSize)
{
    int capacity = capacityAndFlags & 0x3fffffff;
    if (capacity < newSize)
    {
        int grown = capacity * 2;
        int wanted = newSize;
        if (newSize < grown)
            wanted = grown;
        bool result;
        hkArrayUtil_reserve(&result, &hkContainerHeapAllocator_s_alloc, this, wanted, 0x10);
    }
    int count = newSize - size;
    Elem* e = &data[size];
    for (int i = 0; i < count; ++i)
    {
        if (e)
            hclSimClothData_ParticleData_ctor(e);
        ++e;
    }
    size = newSize;
}
}   // namespace ns_hkArray_hclSimClothData_ParticleData_hkContainerHeapAllocator_setSize
