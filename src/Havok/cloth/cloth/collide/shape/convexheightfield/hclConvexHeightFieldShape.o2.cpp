// Functions of Havok/cloth/cloth/collide/shape/convexheightfield/hclConvexHeightFieldShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x141f840b0
namespace ns_hclConvexHeightFieldShape_BoundingVolume_ctor {
struct Transform
{
	__m128 m_row00;
	__m128 m_row10;
	__m128 m_row20;
	__m128 m_translation;

	void hkTransformf_setMulMulInverse(const void* a_source, const void* a_frame);
};

struct FadeSource
{
	__m128 m_quad00;
	__m128 m_quad10;
	__m128 m_quad20;
	__m128 m_quad30;
	__m128 m_quad40;
	__m128 m_quad50;
	__m128 m_frame60;
	__m128 m_quad70;
	__m128 m_quad80;
	__m128 m_quad90;
	float m_unkA0;
	float m_unkA4;
	float m_unkA8;
	float m_range;
};

struct PositionAndRadius
{
	__m128 m_position;
	__m128 m_radiusSquared;
};

PositionAndRadius& hclConvexHeightFieldShape_BoundingVolume_ctor(PositionAndRadius& a_result, FadeSource* a_source, const __m128& a_radius, const void* a_input)
{
	Transform transform;
	transform.hkTransformf_setMulMulInverse(a_input, &a_source->m_frame60);
	a_result.m_position = transform.m_translation;
	float radius = _mm_cvtss_f32(a_radius) + 255.0f / a_source->m_range;
	a_result.m_radiusSquared = _mm_set1_ps(radius * radius);
	return a_result;
}
}   // namespace ns_hclConvexHeightFieldShape_BoundingVolume_ctor

// @f4 0x141f84710
namespace ns_hclConvexHeightFieldShape_resolve {
extern const unsigned char hkVector4Comparison_maskToLastIndex_2[16];  // src: reasoned name, last set component
extern const __m128 xmm_3f0000003f0000003f0000003f000000;  // src: reasoned name, half scale
extern const __m128 magicQuad_hclConvexHeightFieldShape;  // src: PC_PDB_2019, magicQuad

// src: RTTI, shape base class
class hclShape : public hkReferencedObject
{
protected:
    unsigned int m_type;  // src: reasoned name, shape discriminator
};

// src: PC_PDB_2019 0x141f84710
class hclConvexHeightFieldShape : public hclShape
{
protected:
    void _resolve(const hkVector4f& mapSpaceDir, unsigned int& faceIndex,
                  unsigned int& x, unsigned int& y, float& fx, float& fy) const;

    unsigned short m_res;
    unsigned short m_resIncBorder;
    hkVector4f m_floatCorrectionOffset;
    hkArray<unsigned char, hkContainerHeapAllocator> m_heights;
    int m_faces[6];
    hkTransformf m_localToMapTransform;
    hkVector4f m_localToMapScale;
};

// src: PC_PDB_2019 0x141f84710
void hclConvexHeightFieldShape::_resolve(
    const hkVector4f& mapSpaceDir, unsigned int& faceIndex,
    unsigned int& x, unsigned int& y, float& fx, float& fy) const
{
    const int table[6] = {0, 2, 4, 1, 3, 5};
    hkVector4f absDir;
    absDir.setAbs(mapSpaceDir);
    // Q14: Keep the two maximum reductions and the comparison mask explicit.
    hkVector4f absY;
    absY.setBroadcast<1>(absDir);
    hkVector4f absX;
    absX.setBroadcast<0>(absDir);
    hkVector4f maxXY;
    maxXY.setMax(absY, absX);
    hkVector4f absZ;
    absZ.setBroadcast<2>(absDir);
    hkVector4f maxAbs;
    maxAbs.setMax(absZ, maxXY);
    hkVector4fComparison isMax = absDir.greaterEqual(maxAbs);
    const hkVector4fComparison xyzMask =
        hkVector4fComparison::convert(_mm_castsi128_ps(_mm_setr_epi32(-1, -1, -1, 0)));
    isMax.setAnd(isMax, xyzMask);
    const unsigned int axis = hkVector4Comparison_maskToLastIndex_2[isMax.getMask()];

    const __m128 zero = _mm_setzero_ps();
    if (mapSpaceDir.m_quad.m128_f32[axis] < _mm_cvtss_f32(zero))
        faceIndex = (table + 3)[axis];
    else
        faceIndex = table[axis];

    hkVector4f direction = mapSpaceDir;
    const float component = mapSpaceDir.m_quad.m128_f32[axis];
    const __m128 magnitude = hkMath::quadFabs(_mm_load_ss(&component));
    if (_mm_ucomineq_ss(magnitude, zero))
        direction.m_quad = _mm_mul_ps(direction.m_quad, _mm_set1_ps(1.0f / _mm_cvtss_f32(magnitude)));

    // Convert the projected direction to heightfield coordinates.
    hkVector4f position;
    // Q14: Initialize the offset vector before adding the projected direction.
    position.set(1.0f, 1.0f, 1.0f, 0.0f);
    position.add(direction);
    position.m_quad = _mm_mul_ps(position.m_quad, xmm_3f0000003f0000003f0000003f000000);
    position.mul(m_localToMapScale);

    // The bias places the cell coordinates in the mantissas.
    // Q14: Keep the bias and position operand order.
    const __m128i biased = _mm_castps_si128(_mm_add_ps(magicQuad_hclConvexHeightFieldShape, position.m_quad));
    const unsigned int cellX = static_cast<unsigned short>(biased.m128i_u32[0] >> 6);
    const unsigned int cellY = static_cast<unsigned short>(biased.m128i_u32[1] >> 6);
    const unsigned int cellZ = static_cast<unsigned short>(biased.m128i_u32[2] >> 6);
    hkVector4f cells;
    cells.set(static_cast<float>(cellX), static_cast<float>(cellY), static_cast<float>(cellZ), _mm_cvtss_f32(zero));

    hkVector4f remains;
    remains.setSub(position, cells);

    switch (axis)
    {
    case 0:
        x = cellZ;
        y = cellY;
        fx = remains(2);
        fy = remains(1);
        break;
    case 1:
        x = cellX;
        y = cellZ;
        fx = remains(0);
        fy = remains(2);
        break;
    case 2:
        x = cellX;
        y = cellY;
        fx = remains(0);
        fy = remains(1);
        break;
    }
}
}   // namespace ns_hclConvexHeightFieldShape_resolve
