// Functions of Umbra/Vector4 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <windows.h>

// @f4 0x14291b160
namespace ns_Umbra_Vector4_normalize {
struct Object;

struct Object
{
	float f0;
	float f4;
	float f8;
	float fc;
};

extern "C" float __cdecl sqrtf(float);

Object* Umbra_Vector4_normalize(Object* apThis, double afArg1)
{
	float r0 = sqrtf((((apThis->f0 * apThis->f0) + (apThis->f4 * apThis->f4)) + (apThis->f8 * apThis->f8)) + (apThis->fc * apThis->fc));
	if (r0 != 0.0f)
	{
	float v0 = (float)(afArg1 / (double)(r0)) * apThis->f4;
	apThis->f0 = (float)(afArg1 / (double)(r0)) * apThis->f0;
	apThis->f4 = v0;
	float v1 = (float)(afArg1 / (double)(r0)) * apThis->fc;
	apThis->f8 = (float)(afArg1 / (double)(r0)) * apThis->f8;
	apThis->fc = v1;
	}
	return apThis;
}
}   // namespace ns_Umbra_Vector4_normalize
