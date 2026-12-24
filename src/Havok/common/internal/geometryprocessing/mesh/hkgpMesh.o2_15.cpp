// Functions of Havok/common/internal/geometryprocessing/mesh/hkgpMesh in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x142ae3480
namespace ns_init_gIConvexOverlapImpl {
void atexit_gIConvexOverlapImpl();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object gIConvexOverlapImpl is statically initialised with the IConvexOverlapImpl vtable)
// Registers the exit-time destructor of that IConvexOverlapImpl object.
int RegisterExitDestructor_IConvexOverlapImpl()
{
    return atexit_atonexit(atexit_gIConvexOverlapImpl);
}
}   // namespace ns_init_gIConvexOverlapImpl
