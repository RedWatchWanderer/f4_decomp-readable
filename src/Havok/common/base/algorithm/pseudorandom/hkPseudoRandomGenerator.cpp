// Functions of Havok/common/base/algorithm/pseudorandom/hkPseudoRandomGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <intrin.h>
#include <string.h>

// @f4 0x141891cc0
namespace ns_hkPseudoRandomGenerator_getRandReal01 {
extern float real_2f800000;

float hkPseudoRandomGenerator_getRandReal01(int64_t argument1)
{
  uint32_t value1;

  value1 = *(int *)(argument1 + 4) * 0x19660d + 0x3c6ef35f;
  *(uint32_t *)(argument1 + 4) = value1;
  return (float)value1 * real_2f800000;
}
}   // namespace ns_hkPseudoRandomGenerator_getRandReal01

// @f4 0x141891df0
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkPseudoRandomGenerator_getRandomRotation_hkQuaternionf {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

class hkPseudoRandomGenerator {
public:
	float getRandReal01();
	void getRandomRotation(hkQuaternionf& rotOut);

	unsigned int m_seed;
	unsigned int m_current;
};

// src: PC_PDB_2019 0x141891df0
void hkPseudoRandomGenerator::getRandomRotation(hkQuaternionf& rotOut)
{
	hkVector4f v;
	v(0) = getRandReal01() * 2.0f - 1.0f;
	v(1) = getRandReal01() * 2.0f - 1.0f;
	v(2) = getRandReal01() * 2.0f - 1.0f;
	v(3) = getRandReal01() * 2.0f - 1.0f;
	v.normalize<4, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
	rotOut.m_vec = v;
}
}   // namespace ns_hkPseudoRandomGenerator_getRandomRotation_hkQuaternionf
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141891ee0
namespace ns_hkPseudoRandomGenerator_getRandomVector11 {
class hkPseudoRandomGenerator;

class hkVector4f;

class hkVector4f
{
public:
    float unknown000;
    float unknown004;
    float unknown008;
    float unknown00c;
};

class hkPseudoRandomGenerator
{
public:
    // src: PC_PDB_2019 0x141891cc0
    float getRandReal01();
    // src: PC_PDB_2019 0x141891ee0
    void getRandomVector11(hkVector4f&);
};

// src: PC_PDB_2019 0x141891ee0 (function name)
// src: PDB 1.10.155 (parameter names)
void hkPseudoRandomGenerator::getRandomVector11(hkVector4f& out)
{
    float amount;

    amount = getRandReal01();
    out.unknown000 = amount * 2.0f - 1.0f;
    amount = getRandReal01();
    out.unknown004 = amount * 2.0f - 1.0f;
    amount = getRandReal01();
    out.unknown008 = amount * 2.0f - 1.0f;
    amount = getRandReal01();
    out.unknown00c = amount * 2.0f - 1.0f;
}
}   // namespace ns_hkPseudoRandomGenerator_getRandomVector11

// @f4 0x141891f80
namespace ns_hkPseudoRandomGenerator_getRandomVectorRange_float_hkVector4f {
class hkPseudoRandomGenerator;

class hkVector4f;

class hkVector4f
{
public:
    float unknown000;
    float unknown004;
    float unknown008;
    float unknown00c;
};

class hkPseudoRandomGenerator
{
public:
    // src: PC_PDB_2019 0x141891cc0
    float getRandReal01();
    // src: PC_PDB_2019 0x141891f80
    void getRandomVectorRange(float, hkVector4f&);
};

// src: PC_PDB_2019 0x141891f80 (function name)
// src: PDB 1.10.155 (parameter names)
void hkPseudoRandomGenerator::getRandomVectorRange(float value, hkVector4f& out)
{
    float scale;

    scale = getRandReal01();
    out.unknown000 = (scale * 2.0f - 1.0f) * value;
    scale = getRandReal01();
    out.unknown004 = (scale * 2.0f - 1.0f) * value;
    scale = getRandReal01();
    out.unknown008 = (scale * 2.0f - 1.0f) * value;
    scale = getRandReal01();
    out.unknown00c = (scale * 2.0f - 1.0f) * value;
}
}   // namespace ns_hkPseudoRandomGenerator_getRandomVectorRange_float_hkVector4f
