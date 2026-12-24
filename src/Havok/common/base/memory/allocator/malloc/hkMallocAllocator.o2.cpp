// Functions of Havok/common/base/memory/allocator/malloc/hkMallocAllocator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x142ae1ea0
namespace ns_init_s_defaultMallocAllocator {
void atexit_s_defaultMallocAllocator();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_s_defaultMallocAllocator()
{
    atexit_atonexit(atexit_s_defaultMallocAllocator);
}
}   // namespace ns_init_s_defaultMallocAllocator
