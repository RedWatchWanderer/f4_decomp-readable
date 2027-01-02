// Functions of bscore/BSRandom in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <random>
#include <string.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <windows.h>
#include <memory>

// @f4 0x141b12b10  bscore/BSRandom.cpp:44
namespace ns_BSRandom_Init {
// src: PC_PDB_2019 0x141b12b10

extern std::mt19937 Generator;
extern const float Float01Dist;
extern const float Float01Dist_Par_Max;
extern float Float0To1DistA[512];
extern bool bInitialized;

namespace BSRandom {
void Init(unsigned int aSeed);
}

void BSRandom::Init(unsigned int aSeed)
{
    if (!bInitialized) {
        Generator.seed(1);
        float fRange = Float01Dist_Par_Max - Float01Dist;
        for (float* pValue = Float0To1DistA; pValue != Float0To1DistA + 512; ++pValue)
            *pValue = static_cast<float>(Generator()) * 2.3283064e-10f * fRange + Float01Dist;
        bInitialized = true;
    }
    Generator.seed(aSeed ? aSeed : 1);
}
}   // namespace ns_BSRandom_Init

// @f4 0x141b12c80  bscore/BSRandom.cpp:64
namespace ns_BSRandom_UnsignedInt_uint {
extern char Generator;
extern float Float01Dist_Par_Max;
extern float Float01Dist;
extern uint32_t std_mersenne_twister_operator_call(char* generator);

uint32_t BSRandom_UnsignedInt_uint(uint32_t aMax)
{
    if (aMax <= 1)
        return 0;
    float f = ((Float01Dist_Par_Max - Float01Dist) * ((float)(uint64_t)std_mersenne_twister_operator_call(&Generator) * 2.3283064e-10f) + Float01Dist) * (float)(uint64_t)aMax;
    return (uint32_t)(int64_t)f;
}
}   // namespace ns_BSRandom_UnsignedInt_uint

// @f4 0x141b12cf0  bscore/BSRandom.cpp:75
namespace ns_BSRandom_UnsignedInt {
extern int MaxU32;
extern int MaxU32_Par_Max;
extern unsigned char Generator[];
void std_uniform_int_Eval(void*, void*, int, int);

void BSRandom_UnsignedInt()
{
    std_uniform_int_Eval(&MaxU32, Generator, MaxU32, MaxU32_Par_Max);
}
}   // namespace ns_BSRandom_UnsignedInt

// @f4 0x141b12d20  bscore/BSRandom.cpp:85
namespace ns_BSRandom_UnsignedInt_uint_2 {
extern char Generator;
extern float Float01Dist;
extern float Float01Dist_Par_Max;
uint32_t std_mersenne_twister_operator_call(void* generator);

int BSRandom_UnsignedInt_uint_2(unsigned int aMin, unsigned int aMax)
{
    if (aMax == 0)
        return 0;
    uint32_t range = aMax - aMin;
    float scale = (float)(std_mersenne_twister_operator_call(&Generator)) * 2.3283064e-10f * (Float01Dist_Par_Max - Float01Dist) + Float01Dist;
    return (int)(int64_t)(scale * (float)range) + aMin;
}
}   // namespace ns_BSRandom_UnsignedInt_uint_2

// @f4 0x141b12db0  bscore/BSRandom.cpp:102
namespace ns_BSRandom_Int {
extern unsigned char Generator[];
extern uint32_t MaxU32;
extern uint32_t MaxU32_Par_Max;

void std_uniform_int_Eval(void*, void*, uint32_t, uint32_t);

void BSRandom_Int()
{
    std_uniform_int_Eval(&MaxU32, Generator, MaxU32, MaxU32_Par_Max);
}
}   // namespace ns_BSRandom_Int

// @f4 0x141b12de0  bscore/BSRandom.cpp:112
namespace ns_BSRandom_Int_2 {
// src: reasoned name -- RNG-driven interpolation of an integer interval
extern "C" {
extern unsigned char Generator[];
extern float Float01Dist;
extern float Float01Dist_Par_Max;
extern float real_2f800000;
unsigned int std_mersenne_twister_operator_call(void* state);
}

int BSRandom_Int_2(int aMin, int aMax)
{
    int64_t r = std_mersenne_twister_operator_call(Generator);
    float f = (float)r * real_2f800000;
    f = f * (Float01Dist_Par_Max - Float01Dist) + Float01Dist;
    return aMin + (int)(f * (float)(aMax - aMin));
}
}   // namespace ns_BSRandom_Int_2

// @f4 0x141b12e50  bscore/BSRandom.cpp:128
namespace ns_BSRandom_Float {
extern uint8_t Generator[];
extern float real_2f800000;
extern float Float01Dist;
extern float Float01Dist_Par_Max;
uint64_t std_mersenne_twister_operator_call(uint64_t);

float BSRandom_Float(float aMin,float aMax)
{
  uint32_t value1 = (uint32_t)(std_mersenne_twister_operator_call((uint64_t)(Generator)));
  return ((Float01Dist_Par_Max - Float01Dist) * ((float)value1 * real_2f800000) + Float01Dist) *
         (aMax - aMin) + aMin;
}
}   // namespace ns_BSRandom_Float

// @f4 0x141b12ec0  bscore/BSRandom.cpp:137
namespace ns_BSRandom_Float0To1 {
struct RandomGenerator;
extern RandomGenerator Generator;
uint32_t std_mersenne_twister_operator_call(RandomGenerator* generator);
extern float Float01Dist;
extern float Float01Dist_Par_Max;

// A random float in the configured [min, max) range.
float BSRandom_Float0To1() {
    return static_cast<float>(std_mersenne_twister_operator_call(&Generator)) * 2.3283064e-10f * (Float01Dist_Par_Max - Float01Dist) + Float01Dist;
}
}   // namespace ns_BSRandom_Float0To1

// @f4 0x141b12f10  bscore/BSRandom.cpp:146
// src: reasoned name — indexed float table lookup, target index masked to 9 bits.
extern "C" {
    extern float Float0To1DistA[];
}

float BSRandom_Float0To1Seed(int aSeed)
{
    return Float0To1DistA[aSeed & 0x1ff];
}

// @f4 0x141b12f30  bscore/BSRandom.cpp:155
namespace ns_BSRandom_FloatNeg1To1 {
extern "C" uint32_t std_mersenne_twister_operator_call(void* self);
extern "C" char Generator;
extern "C" float FloatNeg1To1Dist_Par_Max;
extern "C" float FloatNeg1To1Dist;

extern "C" float BSRandom_FloatNeg1To1()
{
    uint32_t n = std_mersenne_twister_operator_call(&Generator);
    float a = FloatNeg1To1Dist_Par_Max;
    float b = FloatNeg1To1Dist;
    float x = static_cast<float>(n);
    x = x * 2.3283064e-10f;
    x *= (a - b);
    x += b;
    return x;
}
}   // namespace ns_BSRandom_FloatNeg1To1

// @f4 0x141b12f80  bscore/BSRandom.cpp:163
namespace ns_BSRandom_FloatTwoPi {
extern "C" uint32_t std_mersenne_twister_operator_call(void* self);
extern "C" char Generator;
extern "C" float Float2PIDist_Par_Max;
extern "C" float Float2PIDist;

extern "C" float BSRandom_FloatTwoPi()
{
    uint32_t n = std_mersenne_twister_operator_call(&Generator);
    float a = Float2PIDist_Par_Max;
    float b = Float2PIDist;
    float x = static_cast<float>(n);
    x = x * 2.3283064e-10f;
    x *= (a - b);
    x += b;
    return x;
}
}   // namespace ns_BSRandom_FloatTwoPi

// @f4 0x141b12fd0  bscore/BSRandom.cpp:171
namespace ns_BSRandom_FloatNegPiToPi {
extern "C" uint32_t std_mersenne_twister_operator_call(void* self);
extern "C" char Generator;
extern "C" float Float2PIDist_Par_Max;
extern "C" float Float2PIDist;

extern "C" float BSRandom_FloatNegPiToPi()
{
    uint32_t n = std_mersenne_twister_operator_call(&Generator);
    float a = Float2PIDist_Par_Max;
    float b = Float2PIDist;
    float x = static_cast<float>(n);
    x = x * 2.3283064e-10f;
    x *= (a - b);
    x += b;
    x -= 3.1415927f;
    return x;
}
}   // namespace ns_BSRandom_FloatNegPiToPi

// @f4 0x141b13030  VC/Random:3564
namespace ns_std_uniform_real_float_operator_call {

uint32_t std_mersenne_twister_operator_call(void* source);

// A float range.
struct std_uniform_real_float
{
    float std_uniform_real_float_operator_call(void* source) const;

    float _Par__Min; // 0x00
    float _Par__Max; // 0x04
};

// Interpolates across the range by the source's value scaled by real_2f800000.
float std_uniform_real_float::std_uniform_real_float_operator_call(void* _Eng) const
{
    float t = (float)std_mersenne_twister_operator_call(_Eng) * 2.3283064e-10f;
    return (_Par__Max - _Par__Min) * t + _Par__Min;
}
}   // namespace ns_std_uniform_real_float_operator_call

// @f4 0x141b13140  VC/Random:3598
namespace ns_std_uniform_real_Eval {
struct RandomSampler;
struct RandomState;

struct std_uniform_real_float_param_type {
    float _Min;
    float _Max;
};

uint32_t std_mersenne_twister_operator_call(RandomState* state);

float std_uniform_real_Eval(RandomSampler*, RandomState* _Eng, const std_uniform_real_float_param_type* _Par0)
{
    const uint32_t draw = std_mersenne_twister_operator_call(_Eng);
    const float fraction = static_cast<float>(draw) * (1.0f / 4294967296.0f);
    return (_Par0->_Max - _Par0->_Min) * fraction + _Par0->_Min;
}
}   // namespace ns_std_uniform_real_Eval

// @f4 0x141b13180  VC/Random:50
namespace ns_std_Nrand {
// The object the frame range is queried from.  src: reasoned name
struct Timeline;

// Total length of the animation in seconds.  src: reasoned name

extern "C" int std_mersenne_twister_operator_call(Timeline* self);

// Fraction of the animation remaining at the given moment.
float std_Nrand(Timeline* _Eng, uint32_t _Emin, float _Inc)
{
    int32_t total = std_mersenne_twister_operator_call(_Eng);
    uint32_t remaining = (uint32_t)total - _Emin;
    return (float)remaining / ((4.2949673e9f - (float)_Emin) + _Inc);
}
}   // namespace ns_std_Nrand

// @f4 0x141b13390  VC/Random:1375
template unsigned int std::mersenne_twister<unsigned int,32,624,397,31,2567483615,11,7,2636928640,15,4022730752,18>::operator()(void);

// @f4 0x141b13460  VC/xutility:3489
template unsigned int std::_Rng_from_urng<unsigned int,std::mersenne_twister_engine<unsigned int,32,624,397,31,2567483615,11,4294967295,7,2636928640,15,4022730752,18,1812433253> >::_Get_all_bits(void);

// @f4 0x141b134c0  VC/xutility:3504
// src: PC_PDB_2019 0x141b134c0
//
// The uniform-range adapter around a Mersenne twister engine: draw the next
// engine value and retry until it fits the mask.

struct RngFromUrng
{
    std::mt19937* _Ref;     // 0x00
    unsigned __int64 _Bits; // 0x08
    unsigned int _Bmask;    // 0x10
};

unsigned int std_Rng_from_urng_Get_bits(RngFromUrng* self)
{
    for (;;)
    {
        unsigned int _Val = (*self->_Ref)() - (std::mt19937::min)();
        if (_Val <= self->_Bmask)
            return _Val;
    }
}

// @f4 0x141b136e0  VC/Random:1597
// Always returns -1.
int32_t std_mersenne_twister_engine_max()
{
    return -1;
}

// @f4 0x141b136f0  VC/Random:1592
int std_mersenne_twister_engine_min()
{
    return 0;
}

// @f4 0x141b13700  VC/Random:1335
template void std::mersenne_twister<unsigned int,32,624,397,31,2567483615,11,7,2636928640,15,4022730752,18>::seed(unsigned long, unsigned int);

// @f4 0x141b13750  VC/Random:1558
template void std::mersenne_twister_engine<unsigned int,32,624,397,31,2567483615,11,4294967295,7,2636928640,15,4022730752,18,1812433253>::seed(unsigned long);

// @f4 0x142aecd40  bscore/BSRandom.cpp:32
namespace ns_init_Float2PIDist {
extern float TWOPI_BSRandom;
extern float Float2PIDist_Par_Max;

void init_Float2PIDist()
{
    Float2PIDist_Par_Max = TWOPI_BSRandom - 1e-05f;
}
}   // namespace ns_init_Float2PIDist

// @f4 0x142aecd60  bscore/BSRandom.cpp:27
extern uint32_t Generator;
extern uint32_t Generator_Ax_1[];
extern uint32_t Generator_Ax_624;

// src: PC_PDB_2019 0x142aecd60 (`anonymous namespace'::`dynamic initializer for 'Generator'')
void GeneratorDynamicInitializer()
{
    intptr_t value = 0x1571;
    uint32_t index = 1;
    uint32_t* current = Generator_Ax_1;
    uint32_t* end = &Generator_Ax_624;

    do
    {
        uint32_t shifted = (uint32_t)value >> 30;
        value = (intptr_t)((uint32_t)value ^ shifted);
        value = (intptr_t)((uint32_t)value * 0x6c078965 + index);
        ++index;
        *current++ = (uint32_t)value;
    } while ((intptr_t)current < (intptr_t)end);

    Generator = 0x270;
}
