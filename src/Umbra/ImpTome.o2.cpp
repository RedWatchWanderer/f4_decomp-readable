// Functions of Umbra/ImpTome in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <xmmintrin.h>
#include <stdint.h>

// @f4 0x1429049f0
namespace ns_Umbra_ImpTome_getTileBase {
// Returns the pointer it is given (identity).
void* Umbra_ImpTome_getTileBase(void* object)
{
    return object;
}
}   // namespace ns_Umbra_ImpTome_getTileBase

// @f4 0x142904a00
namespace ns_Umbra_ImpTome_getTilePaths {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x90];
	unsigned int u90;
	unsigned int u94;
	unsigned int u98;
};

struct Arg1
{
	Object* p0;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
};

Arg1* Umbra_ImpTome_getTilePaths(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->u98;
	apArg1->p0 = apThis;
	apArg1->uc = 4;
	apArg1->u8 = v0;
	apArg1->u10 = (int)((apThis->u94 * apThis->u90) + 0x1f) >> 5;
	return apArg1;
}
}   // namespace ns_Umbra_ImpTome_getTilePaths
