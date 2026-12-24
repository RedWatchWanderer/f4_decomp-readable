// Functions of Havok/physics/physics/classes/reflections/hknpDecoratorShapeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include <cstdint>
#include <emmintrin.h>
#include <xmmintrin.h>

// @f4 0x141e05a60
namespace ns_finishLoadedObjecthknpDecoratorShape {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hknpDecoratorShape_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthknpDecoratorShape(void* apThis)
{
	if (apThis)
		hknpDecoratorShape_ctor_hkFinishLoadedObjectFlag(apThis);
}
}   // namespace ns_finishLoadedObjecthknpDecoratorShape

// @f4 0x141e05a80
namespace ns_cleanupLoadedObjecthknpDecoratorShape {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpDecoratorShape(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpDecoratorShape

// @f4 0x141e05a90
namespace ns_getVtablehknpDecoratorShape {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x38];
};

void hknpDecoratorShape_ctor_hkFinishLoadedObjectFlag(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtablehknpDecoratorShape()
{
    Result result;
    hknpDecoratorShape_ctor_hkFinishLoadedObjectFlag(&result, 0);
    return result.value;
}
}   // namespace ns_getVtablehknpDecoratorShape
