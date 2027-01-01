// Functions of Umbra/Vector4i in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <xmmintrin.h>

// @f4 0x1428fbc60
struct Object;

struct Object
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
};

Object* Umbra_Vector4i_ctor(Object* apThis, unsigned int auiArg1, unsigned int auiArg2, unsigned int auiArg3, unsigned int auiArg4)
{
	apThis->u0 = auiArg1;
	apThis->u4 = auiArg2;
	apThis->uc = auiArg4;
	apThis->u8 = auiArg3;
	return apThis;
}
