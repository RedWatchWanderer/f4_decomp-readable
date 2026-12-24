// Functions of Havok/common/base/algorithm/pseudorandom/hkPseudoRandomGenerator in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141891cf0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkPseudoRandomGenerator_getRandomRotation_hkRotationf {
// hkMath::hkSse_floatThree and hkMath::hkSse_floatHalf are not bound in the shared map yet. Their 16-byte constants
// (3.0f x4 and 0.5f x4) sit at 0x142db9ea0 and 0x142db9eb0, right after hkMath::hkSse_floatTwo (0x142db9e90),
// so the prelude's declarations are named by placeholder here.
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkPseudoRandomGenerator
{
public:
	hkFloat32 getRandReal01();

	// Q14: __forceinline is the SDK's own HK_FORCE_INLINE on these hkPseudoRandomGenerator.h inlines.
	__forceinline hkFloat32 getRandReal11()
	{
		return getRandReal01() * 2.0f - 1.0f;
	}

	__forceinline void getRandomVector11(hkVector4f& vecOut)
	{
		vecOut(0) = getRandReal11();
		vecOut(1) = getRandReal11();
		vecOut(2) = getRandReal11();
		vecOut(3) = getRandReal11();
	}

	__forceinline void getRandomRotation(hkQuaternionf& rotOut)
	{
		hkVector4f v;
		getRandomVector11(v);
		v.normalize<4>();
		rotOut.m_vec = v;
	}

	void getRandomRotation(hkRotationf& rotOut);

protected:
	hkUint32 m_seed;
	hkUint32 m_current;
};

// src: PC_PDB_2019 0x141891cf0
// Q14: the two sibling blocks reproduce the game's stack-slot sharing between v and q (the original inlines
// getRandomRotation(hkQuaternionf&) here, and q lands in v's slot at [rsp+0x20]); with q declared at function
// scope MSVC 2012 gives q its own slot (frame 0x60 instead of 0x50).
void hkPseudoRandomGenerator::getRandomRotation(hkRotationf& rotOut)
{
	hkVector4f n;
	{
		hkVector4f v;
		getRandomVector11(v);
		v.normalize<4>();
		n = v;
	}
	{
		hkQuaternionf q;
		q.m_vec = n;
		rotOut.set(q);
	}
}
}   // namespace ns_hkPseudoRandomGenerator_getRandomRotation_hkRotationf
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
