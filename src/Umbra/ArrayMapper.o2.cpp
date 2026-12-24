// Functions of Umbra/ArrayMapper in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <stdint.h>
#include <intrin.h>

// @f4 0x142903830
namespace ns_Umbra_ArrayMapper_fetch {
// The import thunk that forwards to memcpy.
void* memcpy_2(void* destination, const void* source, size_t count);

namespace Umbra
{
// ArrayMapper // src: PDB 1.10.155
struct ArrayMapper
{
    char padding00[8];          // 0x00
    void* destination;          // 0x08
    void* source;               // 0x10
    char padding18[0x10];       // 0x18
    unsigned int elementSize;   // 0x28
    unsigned int itemsPerPage;  // 0x2c
    unsigned int currentIndex;  // 0x30
    unsigned int pageCount;     // 0x34

    void* fetch(int pageIndex); // src: PDB 1.10.155
};
} // namespace Umbra

// Copies one page of mapped elements into the destination buffer and records the page index.
// Umbra::ArrayMapper::fetch(int) // src: PDB 1.10.155
void* Umbra::ArrayMapper::fetch(int pageIndex)
{
    unsigned int bufferCapacity = (pageCount * elementSize + 15u) & 0xFFFFFFF0u;
    unsigned int pageBytes = itemsPerPage * elementSize;
    unsigned int sourceOffset = pageBytes * pageIndex;
    unsigned int capacityLimit = bufferCapacity;
    unsigned int pageEnd = sourceOffset + pageBytes;
    const unsigned int& copyLimit = (capacityLimit <= pageEnd) ? capacityLimit : pageEnd;
    unsigned int copyCount = copyLimit - sourceOffset;
    void* copiedData = memcpy_2(destination, static_cast<const char*>(source) + sourceOffset, copyCount);
    currentIndex = pageIndex;
    return copiedData;
}
}   // namespace ns_Umbra_ArrayMapper_fetch
