// Functions of Havok/physics/internal/collide/shape/composite/compound/static/hknpStaticCompoundShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <xmmintrin.h>

// @f4 0x141578160
namespace ns_hkcdStaticTree_Codec3Axis_unpack_hknpStaticCompoundShape {
namespace hkcdStaticTree
{
struct Codec3Axis
{
	hkUint8 m_xyz[3];

	static void unpack(const hkAabb& parent, const Codec3Axis& childA, const Codec3Axis& childB, hkAabb& aabbOutA,
	                   hkAabb& aabbOutB);
};
}

// src: PC_PDB_2019 0x141578160
void hkcdStaticTree::Codec3Axis::unpack(const hkAabb& parent, const Codec3Axis& childA, const Codec3Axis& childB,
                                        hkAabb& aabbOutA, hkAabb& aabbOutB)
{
	hkVector4f extent;
	extent.setSub(parent.m_max, parent.m_min);
	{
		hkVector4f scale;
		scale.m_quad = _mm_set1_ps(1.0f / 226.0f);
		extent.mul(scale);
	}

	hkIntVector bitsA;
	bitsA.load<1, HK_IO_BYTE_ALIGNED>(reinterpret_cast<const hkUint32*>(childA.m_xyz));
	bitsA.setSplit8To32(bitsA);

	hkIntVector bitsB;
	bitsB.load<1, HK_IO_BYTE_ALIGNED>(reinterpret_cast<const hkUint32*>(childB.m_xyz));
	bitsB.setSplit8To32(bitsB);

	hkIntVector mask;
	mask.m_quad = _mm_set_epi32(0, 0x0f, 0x0f, 0x0f);

	hkIntVector iminA_i;
	iminA_i.setShiftRight32<4>(bitsA);
	hkIntVector imaxA_i;
	imaxA_i.setAnd(bitsA, mask);

	hkVector4f iminA;
	iminA_i.convertS32ToF32(iminA);
	hkVector4f imaxA;
	imaxA_i.convertS32ToF32(imaxA);
	iminA.mul(iminA);
	imaxA.mul(imaxA);

	hkIntVector iminB_i;
	iminB_i.setShiftRight32<4>(bitsB);
	hkIntVector imaxB_i;
	imaxB_i.setAnd(bitsB, mask);

	hkVector4f iminB;
	iminB_i.convertS32ToF32(iminB);
	hkVector4f imaxB;
	imaxB_i.convertS32ToF32(imaxB);
	iminB.mul(iminB);
	imaxB.mul(imaxB);

	aabbOutA.m_min.setAddMul(parent.m_min, iminA, extent);
	aabbOutA.m_max.setSubMul(parent.m_max, imaxA, extent);
	aabbOutB.m_min.setAddMul(parent.m_min, iminB, extent);
	aabbOutB.m_max.setSubMul(parent.m_max, imaxB, extent);
}
}   // namespace ns_hkcdStaticTree_Codec3Axis_unpack_hknpStaticCompoundShape
