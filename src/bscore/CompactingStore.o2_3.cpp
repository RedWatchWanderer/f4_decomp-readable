// Functions of bscore/CompactingStore in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <string.h>
#include <windows.h>

// @f4 0x142aece10
namespace ns_init_CompactingStore_NoopMoveCallback_instance {
void atexit_CompactingStore_NoopMoveCallback_instance();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object CompactingStore_NoopMoveCallback_instance is statically initialised with the CompactingStore::NoopMoveCallback vtable)
// Registers the exit-time destructor of that CompactingStore::NoopMoveCallback object.
int RegisterExitDestructor_CompactingStore_NoopMoveCallback()
{
    return atexit_atonexit(atexit_CompactingStore_NoopMoveCallback_instance);
}
}   // namespace ns_init_CompactingStore_NoopMoveCallback_instance

// @f4 0x142aece20
namespace ns_init_CompactingStore_NullAccessor {
void atexit_CompactingStore_NullAccessor();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_CompactingStore_NullAccessor);
}
}   // namespace ns_init_CompactingStore_NullAccessor
