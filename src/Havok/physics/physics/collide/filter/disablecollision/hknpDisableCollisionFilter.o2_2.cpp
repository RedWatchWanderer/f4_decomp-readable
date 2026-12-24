// Functions of Havok/physics/physics/collide/filter/disablecollision/hknpDisableCollisionFilter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x142c00ab0
namespace ns_atexit_hknpDisableCollisionFilter_g_instance {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char hkBaseObject_vftable;
extern void* hknpDisableCollisionFilter_g_instance;

void atexit_hknpDisableCollisionFilter_g_instance()
{
    hknpDisableCollisionFilter_g_instance = &hkBaseObject_vftable;
}
}   // namespace ns_atexit_hknpDisableCollisionFilter_g_instance
