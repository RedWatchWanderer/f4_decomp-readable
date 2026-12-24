// Functions of Havok/cloth/cloth/constraint/localrange/hclLocalRangeConstraintSetCpu in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <stddef.h>

// @f4 0x141f856c0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_executeLocalRangePN_hclLocalRangeConstraintSetCpu {
#define HK_DISABLE_MATH_CONSTRUCTORS

// The local range constraint keeps one cloth particle inside a sphere around a vertex of the
// reference buffer (mesh space vertex, placed in world space by the buffer's transform) and
// between two planes along that vertex's normal.

struct NoOffsetCalc;

class hclLocalRangeConstraintSet
{
public:
    struct LocalConstraint
    {
        hkUint16 m_particleIndex;       // 0x00
        hkUint16 m_referenceVertex;     // 0x02
        hkReal m_maximumDistance;       // 0x04
        hkReal m_maxNormalDistance;     // 0x08
        hkReal m_minNormalDistance;     // 0x0C
    };
};

namespace hclConstraintSet
{
    // The functor of this instantiation moves the previous position with the particle, so that the
    // velocity of the particle survives the constraint.
    class PreserveVelocityFunctor;
}

// The accessor names how the reference vertices are read (one aligned hkVector4f per vertex).
struct hclSimdVectorAccessor;

struct hclVectorBuffer
{
    const hkUint8* m_bufferStart;       // 0x00
    hkUint32 m_numElements;             // 0x08
    hkUint8 m_stride;                   // 0x0C
    hkUint32 m_flags;                   // 0x10
};

struct hclTriangleBuffer
{
    const void* m_bufferStart;          // 0x00
    hkUint32 m_numElements;             // 0x08
    hkUint8 m_stride;                   // 0x0C
    hkBool m_use16BitsIndices;          // 0x0D
};

class hclBuffer : public hkReferencedObject
{
public:
    hclVectorBuffer m_positions;        // 0x10
    hclTriangleBuffer m_triangles;      // 0x28
    hclVectorBuffer m_normals;          // 0x38
    hclVectorBuffer m_tangents;         // 0x50
    hclVectorBuffer m_biTangents;       // 0x68
    hkMatrix4f m_worldFromMesh;         // 0x80
    hkMatrix4f m_meshFromWorld;         // 0xC0
    hkUint32 m_currentShadowIndex;      // 0x100
};

template <typename taPositionAccessor, typename taNormalAccessor, typename taOffsetCalc, typename taApplyFunc>
void _executeLocalRangePN(hkVector4f* particlePositions, hkVector4f* particlePrevPositions,
                          const hclLocalRangeConstraintSet::LocalConstraint& localConstraint,
                          const hclBuffer& referenceBuffer, hkUint16 indexOffset,
                          const hkSimdFloat32& constraintStiffness);

// src: PC_PDB_2019 0x141f856c0
template <>
void _executeLocalRangePN<hclSimdVectorAccessor, hclSimdVectorAccessor, NoOffsetCalc, hclConstraintSet::PreserveVelocityFunctor>(
    hkVector4f* particlePositions, hkVector4f* particlePrevPositions,
    const hclLocalRangeConstraintSet::LocalConstraint& localConstraint,
    const hclBuffer& referenceBuffer, hkUint16 indexOffset,
    const hkSimdFloat32& constraintStiffness)
{
    (void)indexOffset;

    const hkUint16 refVertex = localConstraint.m_referenceVertex;

    // Byte offsets of the two vertices inside their buffers (64 bit products of the stride and the vertex).
    // Q14: the offsets are named here and the same product is written again at each load below; the
    // compiler reuses the product, and this spelling puts it in the first slot of the addressing mode.
    const hkUint8 posStride = referenceBuffer.m_positions.m_stride;
    const hkUlong posOffset = (hkUlong)posStride * (hkUlong)refVertex;
    const hkVector4f meshPosition = *reinterpret_cast<const hkVector4f*>(
        referenceBuffer.m_positions.m_bufferStart + (hkUlong)posStride * (hkUlong)refVertex);

    // Q14: statement order is what gives each value the game's register (the particle index and its
    // position are read before the reference position is transformed, the normal vertex, the three
    // distances and the velocity follow the transform): referenceBuffer in rbx, particlePositions in
    // rdi, particle index in rcx, both stride products in r10 and r9, the vertex in r11.
    const hkUint32 particleIndex = localConstraint.m_particleIndex;

    hkVector4f worldPosition;
    referenceBuffer.m_worldFromMesh.transformPosition(meshPosition, worldPosition);

    const hkUlong nrmOffset = (hkUlong)referenceBuffer.m_normals.m_stride * (hkUlong)refVertex;
    const hkVector4f meshNormal = *reinterpret_cast<const hkVector4f*>(
        referenceBuffer.m_normals.m_bufferStart
        + (hkUlong)referenceBuffer.m_normals.m_stride * (hkUlong)refVertex);

    hkSimdFloat32 maxDistance;
    maxDistance.load<1>(&localConstraint.m_maximumDistance);
    hkSimdFloat32 maxNormalDistance;
    maxNormalDistance.load<1>(&localConstraint.m_maxNormalDistance);
    // Q14: broadcast on the SIMD register directly: through load<1> the compiler drops the rdi home slot.
    hkSimdFloat32 minNormalDistance;
    minNormalDistance.m_real = _mm_set1_ps(localConstraint.m_minNormalDistance);

    const hkVector4f& position = particlePositions[particleIndex];
    hkVector4f velocity;
    velocity.setSub(position, particlePrevPositions[particleIndex]);

    // Direction from the reference position to the particle, epsilon so that it is never zero; its approximate
    // length and unit vector (12 bit reciprocal square root, zero when the squared length is not positive).
    hkVector4f direction;
    direction.setSub(position, worldPosition);
    direction.add(hkVector4f::getConstant<HK_QUADREAL_EPS>());
    const hkSimdFloat32 length = direction.fastNormalizeWithLength3();

    hkVector4f worldNormal;
    referenceBuffer.m_worldFromMesh.transformDirection(meshNormal, worldNormal);

    // Pull the particle back by the amount it is outside the sphere, scaled by the stiffness; never a push.
    hkSimdFloat32 penetration;
    penetration.setMin((maxDistance - length) * constraintStiffness, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    const hkSimdFloat32 alignment = direction.dot3(worldNormal);

    // Distance of the pulled particle along the normal: the direction is a unit vector, so its alignment
    // with the normal is scaled by the distance the particle ends up at.
    // Q14: the last terms are written on the SIMD registers directly; the SDK wrappers add temporaries that
    // move the copy of the direction made for the dot product.
    hkSimdFloat32 newLength;
    newLength.m_real = _mm_add_ps(penetration.m_real, length.m_real);
    const hkSimdFloat32 normalDistance = alignment * newLength;

    // Push the particle back between the two planes: toward the normal when it is below the minimum
    // distance, against it when it is above the maximum.
    const __m128 zero = hkSimdFloat32::getConstant<HK_QUADREAL_0>().m_real;
    hkVector4f maxCorrection;
    maxCorrection.m_quad = _mm_mul_ps(_mm_min_ps(_mm_sub_ps(maxNormalDistance.m_real, normalDistance.m_real), zero),
                                      worldNormal.m_quad);
    hkVector4f minCorrection;
    minCorrection.m_quad = _mm_mul_ps(_mm_min_ps(_mm_sub_ps(normalDistance.m_real, minNormalDistance.m_real), zero),
                                      worldNormal.m_quad);

    // The corrected position replaces the particle and, shifted by its velocity, its previous position.
    direction.mul(penetration);
    direction.add(position);
    direction.sub(minCorrection);
    direction.add(maxCorrection);
    particlePositions[particleIndex] = direction;
    direction.sub(velocity);
    particlePrevPositions[particleIndex] = direction;
}
}   // namespace ns_executeLocalRangePN_hclLocalRangeConstraintSetCpu
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f858d0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_executeLocalRangePNCylinder_hclLocalRangeConstraintSetCpu {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer
{
    void* m_bufferStart;
    unsigned int m_numElements;
    unsigned char m_stride;
    unsigned int m_flags;
};

struct hclTriangleBuffer
{
    void* uiUnknown00;
    unsigned int uiUnknown08;
    unsigned char uiUnknown0C;
};

class hclBuffer : public hkReferencedObject
{
public:
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals;
    hclVectorBuffer m_tangents;
    hclVectorBuffer m_biTangents;
    hkMatrix4f m_worldFromMesh;
};

class hclLocalRangeConstraintSet
{
public:
    struct LocalConstraint
    {
        hkUint16 uiUnknown00;
        hkUint16 uiUnknown02;
        hkFloat32 uiUnknown04;
        hkFloat32 uiUnknown08;
        hkFloat32 uiUnknown0C;
    };
};

struct hclSimdVectorAccessor;
struct NoOffsetCalc;

class hclConstraintSet
{
public:
    class PreserveVelocityFunctor;
};

template<class PositionAccessor, class NormalAccessor, class OffsetCalc, class Functor>
void _executeLocalRangePNCylinder(hkVector4f*, hkVector4f*,
                          const hclLocalRangeConstraintSet::LocalConstraint&, const hclBuffer&,
                          hkUint16, const hkSimdFloat32&);

// src: PC_PDB_2019 0x141f858d0
typedef hclLocalRangeConstraintSet::LocalConstraint LocalRangeRecord;
static_assert(offsetof(LocalRangeRecord, uiUnknown00)==0,"particle");
static_assert(offsetof(LocalRangeRecord, uiUnknown02)==2,"reference");
static_assert(offsetof(LocalRangeRecord, uiUnknown04)==4,"radius");
static_assert(offsetof(LocalRangeRecord, uiUnknown08)==8,"upper");
static_assert(offsetof(LocalRangeRecord, uiUnknown0C)==12,"lower");
static_assert(offsetof(hclBuffer,m_positions)==16,"positions");
static_assert(offsetof(hclBuffer,m_normals)==56,"normals");
static_assert(offsetof(hclVectorBuffer,m_stride)==12,"stride field");
static_assert(offsetof(hclBuffer,m_worldFromMesh)==128,"matrix");
static_assert(sizeof(hkVector4f)==16,"row size");
template<>
void _executeLocalRangePNCylinder<hclSimdVectorAccessor, hclSimdVectorAccessor, NoOffsetCalc, hclConstraintSet::PreserveVelocityFunctor>(
    hkVector4f* particlePositions, hkVector4f* particlePositionsPrev,
    const hclLocalRangeConstraintSet::LocalConstraint& localConstraint,
    const hclBuffer& referenceBuffer, hkUint16 indexOffset, const hkSimdFloat32& constraintStiffness)
{
    const hkUint16 referenceVertex = localConstraint.uiUnknown02;
    const hkUint8 posStride = referenceBuffer.m_positions.m_stride;
    const hkUint8 normalStride = referenceBuffer.m_normals.m_stride;
    const hkUint16 particleIndex = localConstraint.uiUnknown00;

    const hkVector4f referencePosition = *reinterpret_cast<const hkVector4f*>(
        static_cast<const char*>(referenceBuffer.m_positions.m_bufferStart) + hkUlong(posStride) * hkUlong(referenceVertex));
    const hkVector4f referenceNormal = *reinterpret_cast<const hkVector4f*>(
        static_cast<const char*>(referenceBuffer.m_normals.m_bufferStart) + hkUlong(normalStride) * hkUlong(referenceVertex));

    hkVector4f radius;
    radius.setAll(localConstraint.uiUnknown04);
    const hkVector4f col0 = referenceBuffer.m_worldFromMesh.getColumn<0>();
    const hkVector4f col1 = referenceBuffer.m_worldFromMesh.getColumn<1>();
    const hkVector4f col2 = referenceBuffer.m_worldFromMesh.getColumn<2>();

    hkVector4f center;
    center.setAddMul(referenceBuffer.m_worldFromMesh.getColumn<3>(),
                     col0, referencePosition.getComponent<0>());
    // Q14: Broadcast the limits between the first and remaining center terms.
    hkVector4f upperLimit;
    upperLimit.setAll(localConstraint.uiUnknown08);
    hkVector4f lowerLimit;
    lowerLimit.setAll(localConstraint.uiUnknown0C);
    center.addMul(col1, referencePosition.getComponent<1>());
    center.addMul(col2, referencePosition.getComponent<2>());

    const hkVector4f originalPosition = particlePositions[particleIndex];

    hkVector4f velocity;
    velocity.setSub(originalPosition, particlePositionsPrev[particleIndex]);
    hkVector4f axis;
    axis.setMul(col1, referenceNormal.getComponent<1>());
    axis.addMul(col0, referenceNormal.getComponent<0>());
    axis.addMul(col2, referenceNormal.getComponent<2>());

    hkVector4f fromCenter;
    fromCenter.setSub(originalPosition, center);
    const hkSimdFloat32 axialDistance = fromCenter.dot<3>(axis);

    hkVector4f closestPoint;
    closestPoint.m_quad = _mm_add_ps(center.m_quad, _mm_mul_ps(axialDistance.m_real, axis.m_quad));
    hkVector4f radialDirection;
    radialDirection.setSub(originalPosition, closestPoint);
    radialDirection.add(hkVector4f::getConstant<HK_QUADREAL_EPS>());
    const hkSimdFloat32 radialDistance = radialDirection.fastNormalizeWithLength3();

    const hkQuadFloat32& zero = g_vectorfConstants[HK_QUADREAL_0];
    hkVector4f upperCorrection;
    upperCorrection.setSub(upperLimit, axialDistance);
    upperCorrection.m_quad = _mm_min_ps(upperCorrection.m_quad, zero);
    upperCorrection.mul(axis);

    hkVector4f lowerCorrection;
    lowerCorrection.setAll(axialDistance);
    lowerCorrection.setSub(lowerCorrection, lowerLimit);
    lowerCorrection.m_quad = _mm_min_ps(lowerCorrection.m_quad, zero);
    lowerCorrection.mul(axis);

    radius.setSub(radius, radialDistance);
    radius.mul(constraintStiffness);
    radius.m_quad = _mm_min_ps(radius.m_quad, zero);
    radius.mul(radialDirection);
    radius.add(originalPosition);
    radius.sub(lowerCorrection);
    radius.add(upperCorrection);
    particlePositions[particleIndex] = radius;
    radius.sub(velocity);
    particlePositionsPrev[particleIndex] = radius;
}
}   // namespace ns_executeLocalRangePNCylinder_hclLocalRangeConstraintSetCpu
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f85ac0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_executeLocalRangePN_hclLocalRangeConstraintSetCpu_2 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// The local range constraint keeps one cloth particle inside a sphere around a vertex of the
// reference buffer (mesh space vertex, placed in world space by the buffer's transform) and
// between two planes along that vertex's normal.

struct NoOffsetCalc;

class hclLocalRangeConstraintSet
{
public:
    struct LocalConstraint
    {
        hkUint16 m_particleIndex;       // 0x00
        hkUint16 m_referenceVertex;     // 0x02
        hkReal m_maximumDistance;       // 0x04
        hkReal m_maxNormalDistance;     // 0x08
        hkReal m_minNormalDistance;     // 0x0C
    };
};

namespace hclConstraintSet
{
    // The functor of this instantiation adds nothing: the type is only the tag of the instantiation.
    class EmptyFunctor;
}

// The accessor names how the reference vertices are read (one aligned hkVector4f per vertex).
struct hclSimdVectorAccessor;

struct hclVectorBuffer
{
    const hkUint8* m_bufferStart;       // 0x00
    hkUint32 m_numElements;             // 0x08
    hkUint8 m_stride;                   // 0x0C
    hkUint32 m_flags;                   // 0x10
};

struct hclTriangleBuffer
{
    const void* m_bufferStart;          // 0x00
    hkUint32 m_numElements;             // 0x08
    hkUint8 m_stride;                   // 0x0C
    hkBool m_use16BitsIndices;          // 0x0D
};

class hclBuffer : public hkReferencedObject
{
public:
    hclVectorBuffer m_positions;        // 0x10
    hclTriangleBuffer m_triangles;      // 0x28
    hclVectorBuffer m_normals;          // 0x38
    hclVectorBuffer m_tangents;         // 0x50
    hclVectorBuffer m_biTangents;       // 0x68
    hkMatrix4f m_worldFromMesh;         // 0x80
    hkMatrix4f m_meshFromWorld;         // 0xC0
    hkUint32 m_currentShadowIndex;      // 0x100
};

template <typename taPositionAccessor, typename taNormalAccessor, typename taOffsetCalc, typename taApplyFunc>
void _executeLocalRangePN(hkVector4f* particlePositions, hkVector4f* particlePrevPositions,
                          const hclLocalRangeConstraintSet::LocalConstraint& localConstraint,
                          const hclBuffer& referenceBuffer, hkUint16 indexOffset,
                          const hkSimdFloat32& constraintStiffness);

// src: PC_PDB_2019 0x141f85ac0
template <>
void _executeLocalRangePN<hclSimdVectorAccessor, hclSimdVectorAccessor, NoOffsetCalc, hclConstraintSet::EmptyFunctor>(
    hkVector4f* particlePositions, hkVector4f* particlePrevPositions,
    const hclLocalRangeConstraintSet::LocalConstraint& localConstraint,
    const hclBuffer& referenceBuffer, hkUint16 indexOffset,
    const hkSimdFloat32& constraintStiffness)
{
    (void)particlePrevPositions;
    (void)indexOffset;

    // Q14: the three distances are broadcast after the two vertex loads, and the particle index and its
    // position are read before the position is transformed; this statement order is what gives each value
    // the game's register (positions pointer in r11, index in rcx, matrix columns 0 and 1 in xmm5 and xmm3).
    const hkUint16 refVertex = localConstraint.m_referenceVertex;
    const hkVector4f meshPosition = *reinterpret_cast<const hkVector4f*>(
        referenceBuffer.m_positions.m_bufferStart + (hkUlong)referenceBuffer.m_positions.m_stride * (hkUlong)refVertex);
    const hkVector4f meshNormal = *reinterpret_cast<const hkVector4f*>(
        referenceBuffer.m_normals.m_bufferStart + (hkUlong)referenceBuffer.m_normals.m_stride * (hkUlong)refVertex);
    hkSimdFloat32 maxDistance;
    maxDistance.load<1>(&localConstraint.m_maximumDistance);
    hkSimdFloat32 minNormalDistance;
    minNormalDistance.load<1>(&localConstraint.m_minNormalDistance);
    hkSimdFloat32 maxNormalDistance;
    maxNormalDistance.load<1>(&localConstraint.m_maxNormalDistance);

    const hkUint32 particleIndex = localConstraint.m_particleIndex;
    hkVector4f position = particlePositions[particleIndex];

    hkVector4f worldPosition;
    referenceBuffer.m_worldFromMesh.transformPosition(meshPosition, worldPosition);

    // Direction from the reference position to the particle, epsilon so that it is never zero; its approximate
    // length and unit vector (12 bit reciprocal square root, zero when the squared length is not positive).
    hkVector4f direction;
    direction.setSub(position, worldPosition);
    direction.add(hkVector4f::getConstant<HK_QUADREAL_EPS>());
    const hkSimdFloat32 length = direction.fastNormalizeWithLength3();

    hkVector4f worldNormal;
    referenceBuffer.m_worldFromMesh.transformDirection(meshNormal, worldNormal);

    // Pull the particle back by the amount it is outside the sphere, scaled by the stiffness; never a push.
    hkSimdFloat32 penetration;
    penetration.setMin((maxDistance - length) * constraintStiffness, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    const hkSimdFloat32 alignment = direction.dot3(worldNormal);
    position.addMul(direction, penetration);

    // Distance of the pulled particle along the normal: the direction is a unit vector, so its alignment
    // with the normal is scaled by the distance the particle ends up at.
    // Q14: the last terms are written on the SIMD registers directly; the SDK wrappers add temporaries that
    // move the copy of the direction made for the dot product.
    hkSimdFloat32 newLength;
    newLength.m_real = _mm_add_ps(penetration.m_real, length.m_real);
    const hkSimdFloat32 normalDistance = alignment * newLength;

    // Push the particle back between the two planes: toward the normal when it is below the minimum
    // distance, against it when it is above the maximum.
    const __m128 zero = hkSimdFloat32::getConstant<HK_QUADREAL_0>().m_real;
    hkVector4f maxCorrection;
    maxCorrection.m_quad = _mm_mul_ps(_mm_min_ps(_mm_sub_ps(maxNormalDistance.m_real, normalDistance.m_real), zero),
                                      worldNormal.m_quad);
    hkVector4f minCorrection;
    minCorrection.m_quad = _mm_mul_ps(_mm_min_ps(_mm_sub_ps(normalDistance.m_real, minNormalDistance.m_real), zero),
                                      worldNormal.m_quad);

    position.sub(minCorrection);
    position.add(maxCorrection);
    particlePositions[particleIndex] = position;
}
}   // namespace ns_executeLocalRangePN_hclLocalRangeConstraintSetCpu_2
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f85ca0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_executeLocalRangePNCylinder_hclLocalRangeConstraintSetCpu_2 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 0x141f85ca0
struct hclVectorBuffer {
    void* m_bufferStart;
    unsigned int m_numElements;
    unsigned char m_stride;
    unsigned int m_flags;
};

struct hclTriangleBuffer {
    const void* m_bufferStart;
    unsigned int m_numElements;
    unsigned char m_stride;
    hkBool m_use16BitsIndices;
};

class hclBuffer : public hkReferencedObject {
public:
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals;
    hclVectorBuffer m_tangents;
    hclVectorBuffer m_biTangents;
    hkMatrix4f m_worldFromMesh;
};

class hclLocalRangeConstraintSet {
public:
    struct LocalConstraint {
        unsigned short m_particleIndex;
        unsigned short m_referenceVertex;
        float m_maximumDistance;
        float m_maxNormalDistance;
        float m_minNormalDistance;
    };
};

struct hclSimdVectorAccessor;
struct NoOffsetCalc;
class hclConstraintSet {
public:
    class EmptyFunctor;
};

template<class PositionAccessor, class NormalAccessor, class OffsetCalc, class Functor>
void _executeLocalRangePNCylinder(hkVector4f*, hkVector4f*,
    const hclLocalRangeConstraintSet::LocalConstraint&, const hclBuffer&,
    unsigned short, const hkSimdFloat32&);

// src: PC_PDB_2019 0x141f85ca0
template<>
void _executeLocalRangePNCylinder<hclSimdVectorAccessor, hclSimdVectorAccessor,
    NoOffsetCalc, hclConstraintSet::EmptyFunctor>(hkVector4f* particlePositions,
    hkVector4f* particlePositionsPrev, const hclLocalRangeConstraintSet::LocalConstraint& localConstraint,
    const hclBuffer& referenceBuffer, unsigned short indexOffset, const hkSimdFloat32& constraintStiffness)
{
    const size_t vertex = localConstraint.m_referenceVertex;
    const hclVectorBuffer& positions = referenceBuffer.m_positions;
    const hclVectorBuffer& normals = referenceBuffer.m_normals;
    const hkVector4f position = *reinterpret_cast<const hkVector4f*>(
        static_cast<const char*>(positions.m_bufferStart) + vertex * positions.m_stride);
    const hkVector4f normal = *reinterpret_cast<const hkVector4f*>(
        static_cast<const char*>(normals.m_bufferStart) + vertex * normals.m_stride);

    hkVector4f radius;
    radius.setAll(localConstraint.m_maximumDistance);
    hkVector4f maximum;
    maximum.setAll(localConstraint.m_maxNormalDistance);
    hkVector4f minimum;
    minimum.setAll(localConstraint.m_minNormalDistance);
    hkVector4f center;
    referenceBuffer.m_worldFromMesh.transformPosition(position, center);
    hkVector4f particle = particlePositions[localConstraint.m_particleIndex];

    hkVector4f delta;
    delta.setSub(particle, center);
    hkVector4f axis;
    referenceBuffer.m_worldFromMesh.transformDirection(normal, axis);
    hkVector4f height;
    height.setDot<3>(delta, axis);
    hkVector4f closest;
    closest.setAddMul(center, height, axis);
    hkVector4f radial;
    radial.setSub(particle, closest);
    radial.add(hkVector4f::getConstant<HK_QUADREAL_EPS>());
    const hkSimdFloat32 length = radial.normalizeWithLength<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();

    hkVector4f distance;
    distance.setAll(length);
    hkVector4f radialCorrection;
    radialCorrection.setSub(radius, distance);
    radialCorrection.mul(constraintStiffness);
    radialCorrection.setMin(radialCorrection, hkVector4f::getConstant<HK_QUADREAL_0>());
    particle.addMul(radialCorrection, radial);
    hkVector4f minCorrection;
    minCorrection.setSub(height, minimum);
    minCorrection.setMin(minCorrection, hkVector4f::getConstant<HK_QUADREAL_0>());
    particle.subMul(minCorrection, axis);
    hkVector4f maxCorrection;
    maxCorrection.setSub(maximum, height);
    maxCorrection.setMin(maxCorrection, hkVector4f::getConstant<HK_QUADREAL_0>());
    particle.addMul(maxCorrection, axis);
    particlePositions[localConstraint.m_particleIndex] = particle;
}
}   // namespace ns_executeLocalRangePNCylinder_hclLocalRangeConstraintSetCpu_2
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f85e70
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_executeLocalRangePN_hclLocalRangeConstraintSetCpu_3 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct NoOffsetCalc;

class hclLocalRangeConstraintSet
{
public:
    struct LocalConstraint
    {
        hkUint16 m_particleIndex;       // 0x00
        hkUint16 m_referenceVertex;     // 0x02
        hkReal m_maximumDistance;       // 0x04
        hkReal m_maxNormalDistance;     // 0x08
        hkReal m_minNormalDistance;     // 0x0C
    };
};

namespace hclConstraintSet
{
    class PreserveVelocityFunctor;
}

struct hclSimdVectorAccessor;
struct hclFloatVectorAccessor;

struct hclVectorBuffer
{
    const hkUint8* m_bufferStart;       // 0x00
    hkUint32 m_numElements;             // 0x08
    hkUint8 m_stride;                   // 0x0C
    hkUint32 m_flags;                   // 0x10
};

struct hclTriangleBuffer
{
    const void* m_bufferStart;          // 0x00
    hkUint32 m_numElements;             // 0x08
    hkUint8 m_stride;                   // 0x0C
    hkBool m_use16BitsIndices;          // 0x0D
};

class hclBuffer : public hkReferencedObject
{
public:
    hclVectorBuffer m_positions;        // 0x10
    hclTriangleBuffer m_triangles;      // 0x28
    hclVectorBuffer m_normals;          // 0x38
    hclVectorBuffer m_tangents;         // 0x50
    hclVectorBuffer m_biTangents;       // 0x68
    hkMatrix4f m_worldFromMesh;         // 0x80
    hkMatrix4f m_meshFromWorld;         // 0xC0
    hkUint32 m_currentShadowIndex;      // 0x100
};

template <typename taPositionAccessor, typename taNormalAccessor, typename taOffsetCalc, typename taApplyFunc>
void _executeLocalRangePN(hkVector4f* particlePositions, hkVector4f* particlePrevPositions,
                          const hclLocalRangeConstraintSet::LocalConstraint& localConstraint,
                          const hclBuffer& referenceBuffer, hkUint16 indexOffset,
                          const hkSimdFloat32& constraintStiffness);

// src: PC_PDB_2019 0x141f85e70
template <>
void _executeLocalRangePN<hclSimdVectorAccessor, hclFloatVectorAccessor, NoOffsetCalc, hclConstraintSet::PreserveVelocityFunctor>(
    hkVector4f* particlePositions, hkVector4f* particlePrevPositions,
    const hclLocalRangeConstraintSet::LocalConstraint& localConstraint,
    const hclBuffer& referenceBuffer, hkUint16 indexOffset,
    const hkSimdFloat32& constraintStiffness)
{
    (void)indexOffset;

    const hkUint16 refVertex = localConstraint.m_referenceVertex;

    const hkUint8 posStride = referenceBuffer.m_positions.m_stride;
    // Q14: the stride product is named and written again at the load so it stays in the addressing mode.
    const hkUlong posOffset = (hkUlong)posStride * (hkUlong)refVertex;
    const hkVector4f meshPosition = *reinterpret_cast<const hkVector4f*>(
        referenceBuffer.m_positions.m_bufferStart + (hkUlong)posStride * (hkUlong)refVertex);

    const hkUint32 particleIndex = localConstraint.m_particleIndex;

    hkVector4f worldPosition;
    referenceBuffer.m_worldFromMesh.transformPosition(meshPosition, worldPosition);

    const int nrmOffset = int(referenceBuffer.m_normals.m_stride) * int(refVertex);
    hkVector4f meshNormal;
    // Q14: the normal vertex is read with an unaligned load, as its buffer stride allows.
    meshNormal.m_quad = _mm_loadu_ps(reinterpret_cast<const float*>(referenceBuffer.m_normals.m_bufferStart + nrmOffset));

    hkSimdFloat32 maxDistance;
    maxDistance.load<1>(&localConstraint.m_maximumDistance);
    hkSimdFloat32 maxNormalDistance;
    maxNormalDistance.load<1>(&localConstraint.m_maxNormalDistance);
    hkSimdFloat32 minNormalDistance;
    // Q14: broadcast on the SIMD register directly; load<1> would spill the particle pointer.
    minNormalDistance.m_real = _mm_set1_ps(localConstraint.m_minNormalDistance);

    const hkVector4f& position = particlePositions[particleIndex];
    hkVector4f velocity;
    velocity.setSub(position, particlePrevPositions[particleIndex]);

    hkVector4f direction;
    direction.setSub(position, worldPosition);
    direction.add(hkVector4f::getConstant<HK_QUADREAL_EPS>());
    const hkSimdFloat32 length = direction.fastNormalizeWithLength3();

    hkVector4f worldNormal;
    referenceBuffer.m_worldFromMesh.transformDirection(meshNormal, worldNormal);

    hkSimdFloat32 penetration;
    penetration.setMin((maxDistance - length) * constraintStiffness, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    const hkSimdFloat32 alignment = worldNormal.dot3(direction);

    hkSimdFloat32 newLength;
    // Q14: add on the SIMD registers directly; the SDK wrapper changes the temporaries around the dot product.
    newLength.m_real = _mm_add_ps(penetration.m_real, length.m_real);
    const hkSimdFloat32 normalDistance = alignment * newLength;

    const hkSimdFloat32 zeroSimd = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
    hkSimdFloat32 maxPush;
    maxPush.setSub(maxNormalDistance, normalDistance);
    maxPush.setMin(maxPush, zeroSimd);
    hkVector4f maxCorrection;
    maxCorrection.setMul(maxPush, worldNormal);
    hkSimdFloat32 minPush;
    minPush.setSub(normalDistance, minNormalDistance);
    minPush.setMin(minPush, zeroSimd);
    hkVector4f minCorrection;
    minCorrection.setMul(minPush, worldNormal);

    direction.mul(penetration);
    direction.add(position);
    direction.sub(minCorrection);
    direction.add(maxCorrection);
    particlePositions[particleIndex] = direction;
    direction.sub(velocity);
    particlePrevPositions[particleIndex] = direction;
}
}   // namespace ns_executeLocalRangePN_hclLocalRangeConstraintSetCpu_3
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f86280
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_executeLocalRangePN_hclLocalRangeConstraintSetCpu_4 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// The local range constraint keeps one cloth particle inside a sphere around a vertex of the
// reference buffer (mesh space vertex, placed in world space by the buffer's transform) and
// between two planes along that vertex's normal.

struct NoOffsetCalc;

class hclLocalRangeConstraintSet
{
public:
    struct LocalConstraint
    {
        hkUint16 m_particleIndex;       // 0x00
        hkUint16 m_referenceVertex;     // 0x02
        hkReal m_maximumDistance;       // 0x04
        hkReal m_maxNormalDistance;     // 0x08
        hkReal m_minNormalDistance;     // 0x0C
    };
};

namespace hclConstraintSet
{
    // The functor of this instantiation adds nothing: the type is only the tag of the instantiation.
    class EmptyFunctor;
}

// The accessors name how the reference vertices are read: the position as one aligned hkVector4f per
// vertex, the normal as four floats at a byte offset.
struct hclSimdVectorAccessor;
struct hclFloatVectorAccessor;

struct hclVectorBuffer
{
    const hkUint8* m_bufferStart;       // 0x00
    hkUint32 m_numElements;             // 0x08
    hkUint8 m_stride;                   // 0x0C
    hkUint32 m_flags;                   // 0x10
};

struct hclTriangleBuffer
{
    const void* m_bufferStart;          // 0x00
    hkUint32 m_numElements;             // 0x08
    hkUint8 m_stride;                   // 0x0C
    hkBool m_use16BitsIndices;          // 0x0D
};

class hclBuffer : public hkReferencedObject
{
public:
    hclVectorBuffer m_positions;        // 0x10
    hclTriangleBuffer m_triangles;      // 0x28
    hclVectorBuffer m_normals;          // 0x38
    hclVectorBuffer m_tangents;         // 0x50
    hclVectorBuffer m_biTangents;       // 0x68
    hkMatrix4f m_worldFromMesh;         // 0x80
    hkMatrix4f m_meshFromWorld;         // 0xC0
    hkUint32 m_currentShadowIndex;      // 0x100
};

template <typename taPositionAccessor, typename taNormalAccessor, typename taOffsetCalc, typename taApplyFunc>
void _executeLocalRangePN(hkVector4f* particlePositions, hkVector4f* particlePrevPositions,
                          const hclLocalRangeConstraintSet::LocalConstraint& localConstraint,
                          const hclBuffer& referenceBuffer, hkUint16 indexOffset,
                          const hkSimdFloat32& constraintStiffness);

// src: PC_PDB_2019 0x141f86280
template <>
void _executeLocalRangePN<hclSimdVectorAccessor, hclFloatVectorAccessor, NoOffsetCalc, hclConstraintSet::EmptyFunctor>(
    hkVector4f* particlePositions, hkVector4f* particlePrevPositions,
    const hclLocalRangeConstraintSet::LocalConstraint& localConstraint,
    const hclBuffer& referenceBuffer, hkUint16 indexOffset,
    const hkSimdFloat32& constraintStiffness)
{
    (void)particlePrevPositions;
    (void)indexOffset;

    // Q14: the three distances are broadcast after the two vertex loads, and the particle index and its
    // position are read before the position is transformed; this statement order is what gives each value
    // the game's register (positions pointer in r11, index in rcx, matrix columns 0 and 1 in xmm5 and xmm3).
    const hkUint16 refVertex = localConstraint.m_referenceVertex;
    const hkVector4f meshPosition = *reinterpret_cast<const hkVector4f*>(
        referenceBuffer.m_positions.m_bufferStart + (hkUlong)referenceBuffer.m_positions.m_stride * (hkUlong)refVertex);
    hkVector4f meshNormal;
    meshNormal.load<4, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<const hkFloat32*>(
        referenceBuffer.m_normals.m_bufferStart + (int)(referenceBuffer.m_normals.m_stride * refVertex)));
    hkSimdFloat32 maxDistance;
    maxDistance.load<1>(&localConstraint.m_maximumDistance);
    hkSimdFloat32 minNormalDistance;
    minNormalDistance.load<1>(&localConstraint.m_minNormalDistance);
    hkSimdFloat32 maxNormalDistance;
    maxNormalDistance.load<1>(&localConstraint.m_maxNormalDistance);

    const hkUint32 particleIndex = localConstraint.m_particleIndex;
    hkVector4f position = particlePositions[particleIndex];

    hkVector4f worldPosition;
    referenceBuffer.m_worldFromMesh.transformPosition(meshPosition, worldPosition);

    // Direction from the reference position to the particle, epsilon so that it is never zero; its approximate
    // length and unit vector (12 bit reciprocal square root, zero when the squared length is not positive).
    hkVector4f direction;
    direction.setSub(position, worldPosition);
    direction.add(hkVector4f::getConstant<HK_QUADREAL_EPS>());
    const hkSimdFloat32 length = direction.fastNormalizeWithLength3();

    hkVector4f worldNormal;
    referenceBuffer.m_worldFromMesh.transformDirection(meshNormal, worldNormal);

    // Pull the particle back by the amount it is outside the sphere, scaled by the stiffness; never a push.
    hkSimdFloat32 penetration;
    penetration.setMin((maxDistance - length) * constraintStiffness, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    const hkSimdFloat32 alignment = direction.dot3(worldNormal);
    position.addMul(direction, penetration);

    // Distance of the pulled particle along the normal: the direction is a unit vector, so its alignment
    // with the normal is scaled by the distance the particle ends up at.
    // Q14: the last terms are written on the SIMD registers directly; the SDK wrappers add temporaries that
    // move the copy of the direction made for the dot product.
    hkSimdFloat32 newLength;
    newLength.m_real = _mm_add_ps(penetration.m_real, length.m_real);
    const hkSimdFloat32 normalDistance = alignment * newLength;

    // Push the particle back between the two planes: toward the normal when it is below the minimum
    // distance, against it when it is above the maximum.
    const __m128 zero = hkSimdFloat32::getConstant<HK_QUADREAL_0>().m_real;
    hkVector4f maxCorrection;
    maxCorrection.m_quad = _mm_mul_ps(_mm_min_ps(_mm_sub_ps(maxNormalDistance.m_real, normalDistance.m_real), zero),
                                      worldNormal.m_quad);
    hkVector4f minCorrection;
    minCorrection.m_quad = _mm_mul_ps(_mm_min_ps(_mm_sub_ps(normalDistance.m_real, minNormalDistance.m_real), zero),
                                      worldNormal.m_quad);

    position.sub(minCorrection);
    position.add(maxCorrection);
    particlePositions[particleIndex] = position;
}
}   // namespace ns_executeLocalRangePN_hclLocalRangeConstraintSetCpu_4
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f86630
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_executeLocalRangePN_hclLocalRangeConstraintSetCpu_5 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// The local range constraint keeps one cloth particle inside a sphere around a vertex of the
// reference buffer (mesh space vertex, placed in world space by the buffer's transform) and
// between two planes along that vertex's normal.

// The accessors name how the reference vertices are read: the position as four floats at a byte
// offset, the normal as one aligned hkVector4f per vertex.
struct hclFloatVectorAccessor;
struct hclSimdVectorAccessor;
struct NoOffsetCalc;

class hclLocalRangeConstraintSet
{
public:
    struct LocalConstraint
    {
        hkUint16 m_particleIndex;       // 0x00
        hkUint16 m_referenceVertex;     // 0x02
        hkReal m_maximumDistance;       // 0x04
        hkReal m_maxNormalDistance;     // 0x08
        hkReal m_minNormalDistance;     // 0x0C
    };
};

class hclConstraintSet
{
public:
    // The functor of this instantiation keeps the particle's velocity: the previous position is
    // moved with the particle. The type is only the tag of the instantiation.
    class PreserveVelocityFunctor;
};

// Vertex buffer of the reference mesh: elements of fixed size starting at a byte offset.
struct hclVectorBuffer
{
    const hkUint8* m_bufferStart;      // 0x00
    hkUint32 m_numElements;            // 0x08
    hkUint8 m_stride;                  // 0x0C
    hkUint32 m_flags;                  // 0x10
};

struct hclTriangleBuffer
{
    const void* m_bufferStart;         // 0x00
    hkUint32 m_numElements;            // 0x08
    hkUint8 m_stride;                  // 0x0C
    hkBool m_use16BitsIndices;         // 0x0D
};

class hclBuffer : public hkReferencedObject
{
public:
    hclVectorBuffer m_positions;       // 0x10
    hclTriangleBuffer m_triangles;     // 0x28
    hclVectorBuffer m_normals;         // 0x38
    hclVectorBuffer m_tangents;        // 0x50
    hclVectorBuffer m_biTangents;      // 0x68
    hkMatrix4f m_worldFromMesh;        // 0x80
    hkMatrix4f m_meshFromWorld;        // 0xC0
    hkUint32 m_currentShadowIndex;     // 0x100
};

template <class PositionAccessor, class NormalAccessor, class OffsetCalc, class VelocityFunctor>
void _executeLocalRangePN(hkVector4f* particlePositions, hkVector4f* particlePrevPositions,
                          const hclLocalRangeConstraintSet::LocalConstraint& localConstraint,
                          const hclBuffer& referenceBuffer, hkUint16 indexOffset,
                          const hkSimdFloat32& constraintStiffness);

// src: PC_PDB_2019 0x141f86630
template <>
void _executeLocalRangePN<hclFloatVectorAccessor, hclSimdVectorAccessor, NoOffsetCalc,
                          hclConstraintSet::PreserveVelocityFunctor>(
    hkVector4f* particlePositions, hkVector4f* particlePrevPositions,
    const hclLocalRangeConstraintSet::LocalConstraint& localConstraint,
    const hclBuffer& referenceBuffer, hkUint16 indexOffset,
    const hkSimdFloat32& constraintStiffness)
{
    (void)indexOffset;

    // Q14: this statement order is what gives each value the game's register and schedule: the
    // reference vertex first, then the three distances in the order of the structure, and the
    // previous position's velocity read before the direction is formed.
    const int referenceVertex = localConstraint.m_referenceVertex;
    const hclVectorBuffer& positions = referenceBuffer.m_positions;
    const hclVectorBuffer& normals = referenceBuffer.m_normals;
    const hkMatrix4f& worldFromMesh = referenceBuffer.m_worldFromMesh;

    // Reference vertex in mesh space: four floats at a byte offset (16 bit vertex index times the stride).
    const hkFloat32* positionSource = hkAddByteOffsetConst(
        reinterpret_cast<const hkFloat32*>(positions.m_bufferStart),
        positions.m_stride * (hkUint16)referenceVertex);
    hkVector4f referencePosition;
    referencePosition.m_quad = _mm_loadu_ps(positionSource);

    hkSimdFloat32 maximumDistance;
    maximumDistance.setFromFloat(localConstraint.m_maximumDistance);
    hkVector4f maxNormalDistance;
    maxNormalDistance.setAll(localConstraint.m_maxNormalDistance);
    hkVector4f minNormalDistance;
    minNormalDistance.setAll(localConstraint.m_minNormalDistance);

    // Reference normal in mesh space: one aligned vector per vertex.
    const hkVector4f referenceNormal = *reinterpret_cast<const hkVector4f*>(
        normals.m_bufferStart + (hkUlong)normals.m_stride * (hkUlong)referenceVertex);

    // Reference vertex in world space.
    hkVector4f worldPosition;
    referenceBuffer.m_worldFromMesh.transformPosition(referencePosition, worldPosition);

    const hkUint16 particleIndex = localConstraint.m_particleIndex;
    const hkVector4f& position = particlePositions[particleIndex];

    // The particle's velocity of this step.
    // Q14: the 1-iteration loop around the velocity is shaped for the bytes: it forms a block
    // boundary before the direction, which keeps the matrix columns where the game has them
    // (column 0 folded into both products, column 1 in a register) and the particle's position,
    // direction and velocity in the game's registers.
    hkVector4f velocity;
    for (int i = 0; i < 1; ++i)
    {
        velocity.setSub(position, particlePrevPositions[particleIndex]);
    }

    // Direction from the reference position to the particle, epsilon so that it is never zero; its
    // approximate length and unit vector (12 bit reciprocal square root, zero when the squared
    // length is not positive).
    hkVector4f direction;
    direction.setSub(position, worldPosition);
    direction.add(hkVector4f::getConstant<HK_QUADREAL_EPS>());
    const hkSimdFloat32 distance = direction.fastNormalizeWithLength3();

    // Reference normal in world space.
    hkVector4f worldNormal;
    referenceBuffer.m_worldFromMesh.transformDirection(referenceNormal, worldNormal);

    // Pull the particle back by the amount it is outside the sphere, scaled by the stiffness; never a push.
    const hkVector4f& zero = hkVector4f::getZero();
    hkSimdFloat32 correction;
    correction.setSub(maximumDistance, distance);
    correction.mul(constraintStiffness);
    correction.setMin(correction, hkSimdFloat32::getConstant<HK_QUADREAL_0>());

    // Alignment of the direction with the normal.
    const hkSimdFloat32 alignment = direction.dot<3>(worldNormal);

    // Distance of the pulled particle along the normal: the direction is a unit vector, so its
    // alignment with the normal is scaled by the distance the particle ends up at.
    // Q14: written on the SIMD registers directly; the SDK wrappers add a temporary that moves the
    // copy of the direction made for the dot product.
    hkVector4f normalDistance;
    normalDistance.m_quad = _mm_add_ps(correction.m_real, distance.m_real);
    normalDistance.mul(alignment);

    // Push the particle back between the two planes: toward the normal when it is below the minimum
    // distance, against it when it is above the maximum.
    // Q14: the last terms are written on the SIMD registers directly (same reason as above).
    hkVector4f aboveMaximum;
    aboveMaximum.m_quad = _mm_mul_ps(_mm_min_ps(_mm_sub_ps(maxNormalDistance.m_quad, normalDistance.m_quad), zero.m_quad),
                                      worldNormal.m_quad);
    hkVector4f belowMinimum;
    belowMinimum.m_quad = _mm_mul_ps(_mm_min_ps(_mm_sub_ps(normalDistance.m_quad, minNormalDistance.m_quad), zero.m_quad),
                                     worldNormal.m_quad);

    // The corrected position, and the previous position moved along so that the velocity is kept.
    direction.mul(correction);
    direction.add(position);
    direction.sub(belowMinimum);
    direction.add(aboveMaximum);
    particlePositions[particleIndex] = direction;
    direction.sub(velocity);
    particlePrevPositions[particleIndex] = direction;
}
}   // namespace ns_executeLocalRangePN_hclLocalRangeConstraintSetCpu_5
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f86a20
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_executeLocalRangePN_hclLocalRangeConstraintSetCpu_6 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct NoOffsetCalc;

// src: Related local range constraint specialization and field usage.
class hclLocalRangeConstraintSet
{
public:
    struct LocalConstraint
    {
        hkUint16 m_particleIndex;
        hkUint16 m_referenceVertex;
        hkReal m_maximumDistance;
        hkReal m_maxNormalDistance;
        hkReal m_minNormalDistance;
    };
};

namespace hclConstraintSet
{
    class EmptyFunctor;
}

struct hclFloatVectorAccessor;
struct hclSimdVectorAccessor;

// src: Related local range constraint specialization and buffer field usage.
struct hclVectorBuffer
{
    const hkUint8* m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
    hkUint32 m_flags;
};

struct hclTriangleBuffer
{
    const void* m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
    hkBool m_use16BitsIndices;
};

class hclBuffer : public hkReferencedObject
{
public:
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals;
    hclVectorBuffer m_tangents;
    hclVectorBuffer m_biTangents;
    hkMatrix4f m_worldFromMesh;
    hkMatrix4f m_meshFromWorld;
    hkUint32 m_currentShadowIndex;
};

template <typename taPositionAccessor, typename taNormalAccessor, typename taOffsetCalc, typename taApplyFunc>
void _executeLocalRangePN(hkVector4f* particlePositions, hkVector4f* particlePrevPositions,
                          const hclLocalRangeConstraintSet::LocalConstraint& localConstraint,
                          const hclBuffer& referenceBuffer, hkUint16 indexOffset,
                          const hkSimdFloat32& constraintStiffness);

// src: PC_PDB_2019 0x141f86a20
template <>
void _executeLocalRangePN<hclFloatVectorAccessor, hclSimdVectorAccessor, NoOffsetCalc, hclConstraintSet::EmptyFunctor>(
    hkVector4f* particlePositions, hkVector4f* particlePrevPositions,
    const hclLocalRangeConstraintSet::LocalConstraint& localConstraint,
    const hclBuffer& referenceBuffer, hkUint16 indexOffset,
    const hkSimdFloat32& constraintStiffness)
{
    (void)particlePrevPositions;
    (void)indexOffset;

    const hkUint16 referenceVertex = localConstraint.m_referenceVertex;
    const hkUint8* normalBase = referenceBuffer.m_normals.m_bufferStart;
    const size_t normalOffset = referenceBuffer.m_normals.m_stride * static_cast<size_t>(referenceVertex);

    const hkUint32 positionOffset = static_cast<hkUint32>(referenceVertex) * referenceBuffer.m_positions.m_stride;
    const hkFloat32* meshPosition = reinterpret_cast<const hkFloat32*>(
        referenceBuffer.m_positions.m_bufferStart + static_cast<hkInt32>(positionOffset));
    hkVector4f n;
    n.m_quad = _mm_loadu_ps(meshPosition);

    hkSimdFloat32 minNormalDistance;
    minNormalDistance.load<1>(&localConstraint.m_minNormalDistance);
    hkSimdFloat32 maxDistance;
    maxDistance.load<1>(&localConstraint.m_maximumDistance);
    hkSimdFloat32 maxNormalDistance;
    maxNormalDistance.load<1>(&localConstraint.m_maxNormalDistance);

    hkVector4f m;
    m.m_quad = *reinterpret_cast<const hkQuadFloat32*>(normalBase + normalOffset);

    hkVector4f transformedPosition;
    referenceBuffer.m_worldFromMesh.transformPosition(n, transformedPosition);

    const hkUint32 particleIndex = localConstraint.m_particleIndex;
    // Q14: Copy the reference position after obtaining the particle index.
    const hkVector4f refPos = transformedPosition;

    hkVector4f delta;
    delta.setSub(particlePositions[particleIndex], refPos);
    delta.add(hkVector4f::getConstant<HK_QUADREAL_EPS>());
    const hkSimdFloat32 length = delta.fastNormalizeWithLength3();

    hkVector4f transformedNormal;
    referenceBuffer.m_worldFromMesh.transformDirection(m, transformedNormal);

    hkSimdFloat32 distanceError;
    distanceError.setMin((maxDistance - length) * constraintStiffness,
                         hkSimdFloat32::getConstant<HK_QUADREAL_0>());

    const hkSimdFloat32 dotLength = delta.dot3(transformedNormal);

    delta.setAddMul(particlePositions[particleIndex], delta, distanceError);

    // Q14: Compute the normal limits from the packed distance values directly.
    hkSimdFloat32 newLength;
    newLength.m_real = _mm_add_ps(distanceError.m_real, length.m_real);
    const hkSimdFloat32 dotTerm = dotLength * newLength;

    const __m128 zero = hkSimdFloat32::getConstant<HK_QUADREAL_0>().m_real;
    hkVector4f maxCorr;
    maxCorr.m_quad = _mm_mul_ps(_mm_min_ps(_mm_sub_ps(maxNormalDistance.m_real, dotTerm.m_real), zero),
                                transformedNormal.m_quad);
    hkVector4f minCorr;
    minCorr.m_quad = _mm_mul_ps(_mm_min_ps(_mm_sub_ps(dotTerm.m_real, minNormalDistance.m_real), zero),
                                transformedNormal.m_quad);

    delta.sub(minCorr);
    delta.add(maxCorr);
    particlePositions[particleIndex] = delta;
}
}   // namespace ns_executeLocalRangePN_hclLocalRangeConstraintSetCpu_6
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f86dd0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_executeLocalRangePN_hclLocalRangeConstraintSetCpu_7 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer
{
    void* m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
    hkUint32 m_flags;
};

struct hclTriangleBuffer
{
    void* m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
    hkBool m_use16BitsIndices;
};

class hclBuffer : public hkReferencedObject
{
public:
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals;
    hclVectorBuffer m_tangents;
    hclVectorBuffer m_biTangents;
    hkMatrix4f m_worldFromMesh;
    hkMatrix4f m_meshFromWorld;
    hkUint32 m_currentShadowIndex;
};

class hclLocalRangeConstraintSet
{
public:
    struct LocalConstraint
    {
        hkUint16 m_particleIndex;
        hkUint16 m_referenceVertex;
        hkReal m_maximumDistance;
        hkReal m_maxNormalDistance;
        hkReal m_minNormalDistance;
    };
};

struct hclFloatVectorAccessor;
struct NoOffsetCalc;

class hclConstraintSet
{
public:
    class PreserveVelocityFunctor;
};

template <class PositionAccessor, class NormalAccessor, class OffsetCalc, class Functor>
void _executeLocalRangePN(hkVector4f*, hkVector4f*,
    const hclLocalRangeConstraintSet::LocalConstraint&, const hclBuffer&, hkUint16,
    const hkSimdFloat32&);

// src: PC_PDB_2019 0x141f86dd0
template <>
void _executeLocalRangePN<hclFloatVectorAccessor, hclFloatVectorAccessor, NoOffsetCalc,
    hclConstraintSet::PreserveVelocityFunctor>(
    hkVector4f* particlePositions, hkVector4f* particlePrevPositions,
    const hclLocalRangeConstraintSet::LocalConstraint& localConstraint,
    const hclBuffer& referenceBuffer, hkUint16 indexOffset,
    const hkSimdFloat32& constraintStiffness)
{
    (void)indexOffset;
    const int referenceVertex = localConstraint.m_referenceVertex;
    const hclVectorBuffer& positions = referenceBuffer.m_positions;
    const hclVectorBuffer& normals = referenceBuffer.m_normals;
    const hkMatrix4f& worldFromMesh = referenceBuffer.m_worldFromMesh;
    const hkFloat32* positionSource = hkAddByteOffsetConst(
        static_cast<const hkFloat32*>(positions.m_bufferStart), positions.m_stride * referenceVertex);
    const hkFloat32* normalSource = hkAddByteOffsetConst(
        static_cast<const hkFloat32*>(normals.m_bufferStart), normals.m_stride * referenceVertex);

    hkVector4f referencePosition;
    referencePosition.m_quad = _mm_loadu_ps(positionSource);
    hkSimdFloat32 maximumDistance;
    maximumDistance.setFromFloat(localConstraint.m_maximumDistance);
    hkVector4f minNormalDistance;
    minNormalDistance.setAll(localConstraint.m_minNormalDistance);
    hkVector4f maxNormalDistance;
    maxNormalDistance.setAll(localConstraint.m_maxNormalDistance);
    hkVector4f referenceNormal;
    referenceNormal.m_quad = _mm_loadu_ps(normalSource);

    hkVector4f worldPosition;
    worldFromMesh.transformPosition(referencePosition, worldPosition);

    const hkUint16 particleIndex = localConstraint.m_particleIndex;
    const hkVector4f& position = particlePositions[particleIndex];

    // Q14: 1-iteration loop around velocity capture forms a pre-RA block boundary before direction
    // so col0 folds into the xmm6 hole and pos/dir/vel color into xmm9/xmm10/xmm11.
    hkVector4f velocity;
    for (int i = 0; i < 1; ++i)
    {
        velocity.setSub(position, particlePrevPositions[particleIndex]);
    }

    hkVector4f direction;
    direction.setSub(position, worldPosition);
    direction.add(hkVector4f::getConstant<HK_QUADREAL_EPS>());
    const hkSimdFloat32 distance = direction.fastNormalizeWithLength3();

    hkVector4f worldNormal;
    worldFromMesh.transformDirection(referenceNormal, worldNormal);

    const hkVector4f& zero = hkVector4f::getZero();
    hkSimdFloat32 correction;
    correction.setSub(maximumDistance, distance);
    correction.mul(constraintStiffness);
    correction.setMin(correction, hkSimdFloat32::getConstant<HK_QUADREAL_0>());

    const hkSimdFloat32 alignment = worldNormal.dot<3>(direction);
    // Q14: direct _mm_add_ps preserves movaps xmm0, xmm13; addps xmm0, xmm4 without a convert temporary.
    hkVector4f normalDistance;
    normalDistance.m_quad = _mm_add_ps(correction.m_real, distance.m_real);
    normalDistance.mul(alignment);

    hkVector4f aboveMaximum;
    aboveMaximum.setSub(maxNormalDistance, normalDistance);
    aboveMaximum.setMin(aboveMaximum, zero);
    aboveMaximum.mul(worldNormal);

    hkVector4f belowMinimum;
    belowMinimum.setSub(normalDistance, minNormalDistance);
    belowMinimum.setMin(belowMinimum, zero);
    belowMinimum.mul(worldNormal);

    direction.mul(correction);
    direction.add(position);
    direction.sub(belowMinimum);
    direction.add(aboveMaximum);
    particlePositions[particleIndex] = direction;
    direction.sub(velocity);
    particlePrevPositions[particleIndex] = direction;
}
}   // namespace ns_executeLocalRangePN_hclLocalRangeConstraintSetCpu_7
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f86fd0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_executeLocalRangePNCylinder_hclLocalRangeConstraintSetCpu_7 {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern hkVector4f g_vectorfConstants_2_m128_f32_0;
extern hkVector4f g_vectorfConstants_35_m128_f32_0;

struct LC_141f86fd0 {
    uint16_t index;
    uint16_t stride;
    float o0;
    float o1;
    float o2;
};

struct RB_141f86fd0 {
    uint8_t pad0[0x10];
    const uint8_t* t1;
    uint8_t pad18[4];
    uint8_t i1;
    uint8_t pad1d[0x1b];
    const uint8_t* t2;
    uint8_t pad40[4];
    uint8_t i2;
    uint8_t pad45[0x3b];
    hkMatrix4f mat;
};

// src: PC_PDB_2019 0x141f86fd0
void executeLocalRangePNCylinder_hclLocalRangeConstraintSetCpu_7(hkVector4f* positions, hkVector4f* previousPositions, const LC_141f86fd0* lc,
                   const RB_141f86fd0* rb, uint32_t indexOffset, const hkVector4f* stiffness)
{
    int stride = lc->stride;
    const float* s1 = (const float*)(rb->t1 + (int)rb->i1 * stride);
    const float* s2 = (const float*)(rb->t2 + (int)rb->i2 * stride);

    hkVector4f n;
    n.m_quad = _mm_loadu_ps(s1);
    hkVector4f o0;
    o0.setAll(lc->o0);
    hkVector4f o1;
    o1.setAll(lc->o1);
    hkVector4f o2;
    o2.setAll(lc->o2);
    hkVector4f m;
    m.m_quad = _mm_loadu_ps(s2);


    hkVector4f xn;
    xn.setAddMul(rb->mat.getColumn<3>(), rb->mat.getColumn<0>(), n.getComponent<0>());
    const hkMatrix4f* matPtr = &rb->mat;
    xn.addMul(matPtr->getColumn<1>(), n.getComponent<1>());
    xn.addMul(rb->mat.getColumn<2>(), n.getComponent<2>());

    unsigned idx = lc->index;
    hkVector4f pos;
    pos = positions[idx];
    hkVector4f vel;
    vel.setSub(pos, previousPositions[idx]);

    hkVector4f xm;
    xm.setMul(matPtr->getColumn<1>(), m.getComponent<1>());
    xm.addMul(rb->mat.getColumn<0>(), m.getComponent<0>());
    xm.addMul(rb->mat.getColumn<2>(), m.getComponent<2>());

    hkVector4f dir;
    dir.setSub(pos, xn);
    hkSimdFloat32 dot;
    dot = dir.dot<3>(xm);

    hkVector4f projected;
    projected.m_quad = _mm_add_ps(xn.m_quad, _mm_mul_ps(xm.m_quad, dot.m_real));
    hkVector4f delta;
    delta.setSub(pos, projected);
    delta.add(g_vectorfConstants_35_m128_f32_0);
    hkSimdFloat32 len;
    len = delta.fastNormalizeWithLength3();

    hkVector4f a1;
    a1.setSub(o1, dot);
    a1.setMin(a1, g_vectorfConstants_2_m128_f32_0);
    a1.mul(xm);

    hkVector4f a2;
    a2.setAll(dot);
    a2.setSub(a2, o2);
    a2.setMin(a2, g_vectorfConstants_2_m128_f32_0);
    a2.mul(xm);

    hkVector4f result;
    result.setSub(o0, len);
    result.mul(*stiffness);
    result.setMin(result, g_vectorfConstants_2_m128_f32_0);
    result.mul(delta);
    result.add(pos);
    result.sub(a2);
    result.add(a1);
    positions[idx] = result;
    result.sub(vel);
    previousPositions[idx] = result;
}
}   // namespace ns_executeLocalRangePNCylinder_hclLocalRangeConstraintSetCpu_7
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
