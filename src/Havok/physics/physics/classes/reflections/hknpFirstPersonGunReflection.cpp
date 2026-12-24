// Functions of Havok/physics/physics/classes/reflections/hknpFirstPersonGunReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141e02e10
namespace ns_finishLoadedObjecthknpFirstPersonGun {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hknpFirstPersonGun_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthknpFirstPersonGun(void* apThis)
{
	if (apThis)
		hknpFirstPersonGun_ctor_hkFinishLoadedObjectFlag(apThis);
}
}   // namespace ns_finishLoadedObjecthknpFirstPersonGun

// @f4 0x141e02e30
namespace ns_cleanupLoadedObjecthknpFirstPersonGun {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpFirstPersonGun(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpFirstPersonGun

// @f4 0x141e02e40
namespace ns_getVtablehknpFirstPersonGun {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x38];
};

void hknpFirstPersonGun_ctor_hkFinishLoadedObjectFlag(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtablehknpFirstPersonGun()
{
    Result result;
    hknpFirstPersonGun_ctor_hkFinishLoadedObjectFlag(&result, 0);
    return result.value;
}
}   // namespace ns_getVtablehknpFirstPersonGun
