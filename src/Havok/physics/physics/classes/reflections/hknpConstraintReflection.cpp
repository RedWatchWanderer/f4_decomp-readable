// Functions of Havok/physics/physics/classes/reflections/hknpConstraintReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141a89540
namespace ns_hknpConstraint_staticClass {
extern unsigned char hknpConstraintClass[];

void* hknpConstraint_staticClass()
{
    return hknpConstraintClass;
}
}   // namespace ns_hknpConstraint_staticClass

// @f4 0x141a89550
namespace ns_cleanupLoadedObjecthknpConstraint {
// The reflection cleanup callback frees a loaded hknpConstraint object.
// The scalar deleting destructor is reached as a tail call with flag 0
// (deallocate only), matching the original's last-millisecond jump.

extern "C" void* hknpConstraint_scalar_deleting_dtor(void* p, unsigned int flags);

// src: PC_PDB_2019 0x141a89550
void* cleanupLoadedObjecthknpConstraint(void* p)
{
    return hknpConstraint_scalar_deleting_dtor(p, 0);
}
}   // namespace ns_cleanupLoadedObjecthknpConstraint
