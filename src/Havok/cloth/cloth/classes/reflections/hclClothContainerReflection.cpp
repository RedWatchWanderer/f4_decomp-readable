// Functions of Havok/cloth/cloth/classes/reflections/hclClothContainerReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <stdint.h>

// @f4 0x141df8e50
namespace ns_finishLoadedObjecthclClothContainer {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hclClothContainer_ctor(void* apThis);

void finishLoadedObjecthclClothContainer(void* apThis)
{
	if (apThis)
		hclClothContainer_ctor(apThis);
}
}   // namespace ns_finishLoadedObjecthclClothContainer

// @f4 0x141df8e70
namespace ns_cleanupLoadedObjecthclClothContainer {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclClothContainer(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthclClothContainer

// @f4 0x141df8e80
namespace ns_getVtablehclClothContainer {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x28];
};

void hclClothContainer_ctor(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtablehclClothContainer()
{
    Result result;
    hclClothContainer_ctor(&result, 0);
    return result.value;
}
}   // namespace ns_getVtablehclClothContainer
