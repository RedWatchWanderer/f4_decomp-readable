// Functions of Umbra/Vector4 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <xmmintrin.h>
#include <float.h>
#include <new>
#include <stdint.h>
#include <emmintrin.h>
#include <math.h>
#include <windows.h>
#include "shared/TwoPointers.h"

// @f4 0x1428a8850
// Same code as 0x140185cb0 (matched). Original name unknown.

TwoPointers* Umbra_Vector4_ctor(TwoPointers* ptr)
{
    ptr->first = nullptr;
    ptr->second = nullptr;
    return ptr;
}

// @f4 0x1428fbd60
struct Vector4
{
    float x;
    float y;
    float z;
    float w;

    Vector4& Umbra_Vector4_operator_mul_assign(float factor);
};

Vector4& Vector4::Umbra_Vector4_operator_mul_assign(float factor)
{
    x *= factor;
    y *= factor;
    z *= factor;
    w *= factor;
    return *this;
}

// @f4 0x14291b160
struct Object;

struct Object
{
	float v_0;
	float v_1;
	float v_2;
	float v_3;
};

extern "C" float __cdecl sqrtf(float);

Object* Umbra_Vector4_normalize(Object* apThis, double afArg1)
{
	float r0 = sqrtf((((apThis->v_0 * apThis->v_0) + (apThis->v_1 * apThis->v_1)) + (apThis->v_2 * apThis->v_2)) + (apThis->v_3 * apThis->v_3));
	if (r0 != 0.0f)
	{
	float v0 = (float)(afArg1 / (double)(r0)) * apThis->v_1;
	apThis->v_0 = (float)(afArg1 / (double)(r0)) * apThis->v_0;
	apThis->v_1 = v0;
	float v1 = (float)(afArg1 / (double)(r0)) * apThis->v_3;
	apThis->v_2 = (float)(afArg1 / (double)(r0)) * apThis->v_2;
	apThis->v_3 = v1;
	}
	return apThis;
}
