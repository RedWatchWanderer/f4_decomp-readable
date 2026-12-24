// Functions of Havok/physics/physics/classes/reflections/hknpConstraintCollisionFilterReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include <cstdint>
#include <emmintrin.h>
#include <xmmintrin.h>

// @f4 0x141e059f0
namespace ns_finishLoadedObjecthknpConstraintCollisionFilter {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hknpConstraintCollisionFilter_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthknpConstraintCollisionFilter(void* apThis)
{
	if (apThis)
		hknpConstraintCollisionFilter_ctor_hkFinishLoadedObjectFlag(apThis);
}
}   // namespace ns_finishLoadedObjecthknpConstraintCollisionFilter

// @f4 0x141e05a10
namespace ns_cleanupLoadedObjecthknpConstraintCollisionFilter {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpConstraintCollisionFilter(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpConstraintCollisionFilter

// @f4 0x141e05a20
namespace ns_getVtablehknpConstraintCollisionFilter {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x38];
};

void hknpConstraintCollisionFilter_ctor_hkFinishLoadedObjectFlag(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtablehknpConstraintCollisionFilter()
{
    Result result;
    hknpConstraintCollisionFilter_ctor_hkFinishLoadedObjectFlag(&result, 0);
    return result.value;
}
}   // namespace ns_getVtablehknpConstraintCollisionFilter
