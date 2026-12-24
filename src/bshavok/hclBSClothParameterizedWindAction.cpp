// Functions of bshavok/hclBSClothParameterizedWindAction in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <math.h>

// @f4 0x141dd6e70
namespace ns_hclBSClothParameterizedWindAction_ctor {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x48];
	void (*pfn50)();
	unsigned char u58;
};

extern void* hclBSClothParameterizedWindAction_vftable[];
void goodNoiseFunction_float();
void hclSimpleWindAction_ctor_hkVector4f();

Object* hclBSClothParameterizedWindAction_ctor(Object* apThis)
{
	hclSimpleWindAction_ctor_hkVector4f();
	apThis->pVtable = hclBSClothParameterizedWindAction_vftable;
	apThis->u58 = 0;
	apThis->pfn50 = goodNoiseFunction_float;
	return apThis;
}
}   // namespace ns_hclBSClothParameterizedWindAction_ctor

// @f4 0x141dd6eb0
namespace ns_hclBSClothParameterizedWindAction_step {
struct hclBSClothParameterizedWindAction_141dd6eb0;

void hclBSClothParameterizedWindAction_updateAirVelocity(hclBSClothParameterizedWindAction_141dd6eb0* action, float time);

// src: RTTI (slot 7 of hclBSClothParameterizedWindAction's vtable); the function's name is not known. Advances the
// action's time (+0x40) by the step; while it is active (+0x58) continues in hclBSClothParameterizedWindAction_updateAirVelocity with the new time.
void hclBSClothParameterizedWindAction_step(hclBSClothParameterizedWindAction_141dd6eb0* action, float step)
{
    char* bytes = reinterpret_cast<char*>(action);
    bool active = bytes[0x58] != 0;
    float time = *reinterpret_cast<float*>(bytes + 0x40) + step;
    *reinterpret_cast<float*>(bytes + 0x40) = time;
    if (active) {
        hclBSClothParameterizedWindAction_updateAirVelocity(action, time);
    }
}
}   // namespace ns_hclBSClothParameterizedWindAction_step

// @f4 0x141dd6ed0
namespace ns_hclBSClothParameterizedWindAction_updateAirVelocity {
extern "C" float real_3f800000;
extern "C" float real_3f000000;

struct hclBSClothParameterizedWindAction {
    char pad0[0x10];
    float vec[4];
    float f20, f24;
    float f28;
    char pad2[4];
    float out[4];
    float f40;
    char pad1[0xc];
    float (*cb)(float);

protected:
    void _updateAirVelocity();
};

// src: PC_PDB_2019 0x141dd6ed0
void hclBSClothParameterizedWindAction::_updateAirVelocity() {
    float b = f20;
    float r = (real_3f800000 + cb(f40 * f28)) * real_3f000000 * (f24 - b) + b;
    _mm_store_ps(out, _mm_mul_ps(_mm_load_ps(vec), _mm_set1_ps(r)));
}
}   // namespace ns_hclBSClothParameterizedWindAction_updateAirVelocity

// @f4 0x141dd6f60
namespace ns_goodNoiseFunction {
extern float real_40490fdb;
extern float real_40400000;
extern float real_40000000;

float goodNoiseFunction(float angle)
{
    float input = angle;
    float thirdHarmonic = sinf(sinf(input) * real_40490fdb) * real_40400000;
    float fundamental = cosf(cosf(input) * real_40490fdb) * real_40000000;
    return thirdHarmonic - fundamental;
}
}   // namespace ns_goodNoiseFunction

// @f4 0x141dd6fd0
namespace ns_fastNoiseFunction {
extern "C" float sinf(float value);
extern "C" float cosf(float value);

float fastNoiseFunction(float x)
{
    return sinf(x * 3.14159274f) * 3.0f
         - cosf(cosf(x) * 3.14159274f) * 2.0f
         + 1.0f;
}
}   // namespace ns_fastNoiseFunction
