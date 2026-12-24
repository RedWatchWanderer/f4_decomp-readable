// Functions of Havok/common/base/container/commandstream/hkCommandStream in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x142ae1a40
namespace ns_init_g_errorDispatcher {
void atexit_g_errorDispatcher();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object g_errorDispatcher is statically initialised with the ErrorCommandDispatcher vtable)
// Registers the exit-time destructor of that ErrorCommandDispatcher object.
int RegisterExitDestructor_ErrorCommandDispatcher()
{
    return atexit_atonexit(atexit_g_errorDispatcher);
}
}   // namespace ns_init_g_errorDispatcher
