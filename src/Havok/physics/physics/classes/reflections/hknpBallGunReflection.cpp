// Functions of Havok/physics/physics/classes/reflections/hknpBallGunReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141e02ab0
namespace ns_finishLoadedObjecthknpBallGun {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hknpBallGun_ctor(void* apThis);

void finishLoadedObjecthknpBallGun(void* apThis)
{
	if (apThis)
		hknpBallGun_ctor(apThis);
}
}   // namespace ns_finishLoadedObjecthknpBallGun

// @f4 0x141e02ad0
namespace ns_cleanupLoadedObjecthknpBallGun {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpBallGun(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpBallGun

// @f4 0x141e02ae0
namespace ns_getVtablehknpBallGun {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x88];
};

void hknpBallGun_ctor(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtablehknpBallGun()
{
    Result result;
    hknpBallGun_ctor(&result, 0);
    return result.value;
}
}   // namespace ns_getVtablehknpBallGun
