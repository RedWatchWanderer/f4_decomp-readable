// Functions of Havok/common/base/memory/allocator/malloc/hkMallocAllocator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSTArray.h"

// @f4 0x142bfcab0
namespace ns_atexit_s_defaultMallocAllocator {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char s_defaultMallocAllocator;
void hkMemoryAllocator_dtor(void *object);

void atexit_s_defaultMallocAllocator() { hkMemoryAllocator_dtor(&s_defaultMallocAllocator); }
}   // namespace ns_atexit_s_defaultMallocAllocator
