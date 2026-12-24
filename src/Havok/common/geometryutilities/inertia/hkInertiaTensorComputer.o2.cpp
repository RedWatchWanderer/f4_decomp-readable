// Functions of Havok/common/geometryutilities/inertia/hkInertiaTensorComputer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <cstdint>
#include <new>

// @f4 0x141765020
namespace ns_hkMath_quadAsin_hkInertiaTensorComputer {
// Four-lane float type of the engine's math library.
typedef __m128 hkQuadReal;

// The approximation's polynomial and the point where it switches to its large-argument
// form. They live in the read-only data of the image.
extern const hkQuadReal linearLimit_hkInertiaTensorComputer;
extern const hkQuadReal coeff4_hkInertiaTensorComputer;
extern const hkQuadReal coeff3_hkInertiaTensorComputer;
extern const hkQuadReal coeff2_hkInertiaTensorComputer;
extern const hkQuadReal coeff1_hkInertiaTensorComputer;
extern const hkQuadReal coeff0_hkInertiaTensorComputer;

// True lanes select the first value, false lanes the second.
static inline hkQuadReal hkQuadSelect(const hkQuadReal& mask, const hkQuadReal& whenSet, const hkQuadReal& whenClear)
{
    return _mm_or_ps(_mm_and_ps(mask, whenSet), _mm_andnot_ps(mask, whenClear));
}

// True lanes where a is below b.
static inline hkQuadReal hkQuadLess(const hkQuadReal& a, const hkQuadReal& b)
{
    return _mm_cmplt_ps(a, b);
}

// src: PC_PDB_2019 0x141765020
namespace hkMath {

hkQuadReal quadAsin(const hkQuadReal& xx)
{
    hkQuadReal signBits = _mm_and_ps(xx, _mm_set1_ps(-0.0f));
    hkQuadReal magnitude = _mm_andnot_ps(_mm_set1_ps(-0.0f), xx);

    hkQuadReal clamped = _mm_min_ps(_mm_set1_ps(1.0f), magnitude);
    hkQuadReal isSmall = hkQuadLess(clamped, linearLimit_hkInertiaTensorComputer);
    hkQuadReal gap = _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(1.0f), clamped), _mm_set1_ps(0.5f));
    hkQuadReal root = _mm_sqrt_ps(gap);
    hkQuadReal isLarge = hkQuadLess(_mm_set1_ps(0.5f), clamped);

    hkQuadReal scale = hkQuadSelect(isLarge, root, clamped);
    hkQuadReal argument = hkQuadSelect(isLarge, gap, _mm_mul_ps(clamped, clamped));

    hkQuadReal series = _mm_mul_ps(coeff4_hkInertiaTensorComputer, argument);
    series = _mm_add_ps(series, coeff3_hkInertiaTensorComputer);
    series = _mm_mul_ps(series, argument);
    series = _mm_add_ps(series, coeff2_hkInertiaTensorComputer);
    series = _mm_mul_ps(series, argument);
    series = _mm_add_ps(series, coeff1_hkInertiaTensorComputer);
    series = _mm_mul_ps(series, argument);
    series = _mm_add_ps(series, coeff0_hkInertiaTensorComputer);

    hkQuadReal correction = _mm_add_ps(_mm_mul_ps(_mm_mul_ps(series, argument), scale), scale);
    hkQuadReal result = hkQuadSelect(isLarge, _mm_sub_ps(_mm_set1_ps(1.5707964f), _mm_add_ps(correction, correction)), correction);
    result = hkQuadSelect(isSmall, clamped, result);

    return _mm_xor_ps(result, signBits);
}
}
}   // namespace ns_hkMath_quadAsin_hkInertiaTensorComputer

// @f4 0x141765120
namespace ns_hkMath_quadAcos_hkInertiaTensorComputer {
extern "C" const __m128 hkMath_hkSse_signMask;
extern "C" const __m128 hkMath_hkSse_piOver2;
extern "C" const __m128 hkMath_hkSse_floatOne;
extern "C" const __m128 hkMath_hkSse_floatHalf;
extern "C" const __m128 linearLimit_hkInertiaTensorComputer;
extern "C" const __m128 coeff4_hkInertiaTensorComputer;
extern "C" const __m128 coeff3_hkInertiaTensorComputer;
extern "C" const __m128 coeff2_hkInertiaTensorComputer;
extern "C" const __m128 coeff1_hkInertiaTensorComputer;
extern "C" const __m128 coeff0_hkInertiaTensorComputer;

namespace hkMath {

// src: PC_PDB_2019 0x141765120
__m128 quadAcos(__m128 xx) {
    __m128 absx = _mm_andnot_ps(hkMath_hkSse_signMask, xx);
    __m128 sign = _mm_and_ps(xx, hkMath_hkSse_signMask);
    __m128 one = hkMath_hkSse_floatOne;
    absx = _mm_min_ps(one, absx);

    __m128 smallMask = _mm_cmplt_ps(absx, linearLimit_hkInertiaTensorComputer);
    __m128 half = hkMath_hkSse_floatHalf;
    __m128 t = _mm_mul_ps(_mm_sub_ps(one, absx), half);
    __m128 largeMask = _mm_cmplt_ps(half, absx);
    __m128 s = _mm_sqrt_ps(t);

    __m128 u = _mm_or_ps(_mm_and_ps(s, largeMask), _mm_andnot_ps(largeMask, absx));
    __m128 z = _mm_or_ps(_mm_andnot_ps(largeMask, _mm_mul_ps(absx, absx)), _mm_and_ps(largeMask, t));

    __m128 p = _mm_mul_ps(z, coeff4_hkInertiaTensorComputer);
    p = _mm_add_ps(p, coeff3_hkInertiaTensorComputer);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, coeff2_hkInertiaTensorComputer);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, coeff1_hkInertiaTensorComputer);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, coeff0_hkInertiaTensorComputer);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(_mm_mul_ps(p, u), u);

    __m128 halfPi = hkMath_hkSse_piOver2;
    __m128 resLarge = _mm_sub_ps(halfPi, _mm_add_ps(p, p));
    __m128 asinAbs = _mm_or_ps(_mm_and_ps(resLarge, largeMask), _mm_andnot_ps(largeMask, p));
    asinAbs = _mm_or_ps(_mm_andnot_ps(smallMask, asinAbs), _mm_and_ps(smallMask, absx));
    __m128 asinVal = _mm_xor_ps(asinAbs, sign);
    return _mm_sub_ps(halfPi, asinVal);
}

}  // namespace hkMath
}   // namespace ns_hkMath_quadAcos_hkInertiaTensorComputer

// @f4 0x141765240
namespace ns_hkMassProperties_scaleToDensity {
// src: PC_PDB_2019 0x141765240

class hkSimdFloat32
{
public:
	__m128 m_real;

	hkSimdFloat32() {}
	hkSimdFloat32(hkSimdFloat32 const& o) : m_real(o.m_real) {}
	hkSimdFloat32(float x) { m_real = _mm_shuffle_ps(_mm_set_ss(x), _mm_set_ss(x), 0); }

	void setMul(hkSimdFloat32 const& r, hkSimdFloat32 const& v) { m_real = _mm_mul_ps(r.m_real, v.m_real); }
};

class hkVector4f
{
public:
	__m128 m_quad;
};

class hkMatrix3f
{
public:
	hkVector4f m_col0;
	hkVector4f m_col1;
	hkVector4f m_col2;
};

class hkMassProperties
{
public:
	void scaleToDensity(hkSimdFloat32 const& density);
	void scaleToMass(hkSimdFloat32 const& mass);

	float m_volume;
	float m_mass;
	uint32_t m_unkC;
	hkVector4f m_centerOfMass;
	hkMatrix3f m_inertiaTensor;
};

void hkMassProperties::scaleToDensity(hkSimdFloat32 const& density)
{
	hkSimdFloat32 newMass;
	newMass.setMul(m_volume, density);
	scaleToMass(newMass);
}
}   // namespace ns_hkMassProperties_scaleToDensity

// @f4 0x141765270
namespace ns_hkMassProperties_scaleToMass {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkSimdFloat32
{
public:
    __m128 value;
};

class hkMatrix3f
{
public:
    void mul(const hkSimdFloat32& scale);
};

class hkMassProperties
{
public:
    uint8_t unknown000[4];
    float mass;
    uint8_t unknown008[0x18];
    hkMatrix3f inertia;
};

void hkMassProperties_scaleToMass(hkMassProperties* object, const hkSimdFloat32& scale)
{
    __m128 mass = _mm_load_ss(&object->mass);
    __m128 normalized = _mm_div_ps(scale.value, _mm_shuffle_ps(mass, mass, 0));
    object->mass = _mm_cvtss_f32(scale.value);
    hkSimdFloat32 factor;
    factor.value = normalized;
    object->inertia.mul(factor);
}
}   // namespace ns_hkMassProperties_scaleToMass

// @f4 0x1417652b0
namespace ns_hkInertiaTensorComputer_computeSphereVolumeMassProperties {
struct hkMassProperties
{
    float m_volume;
    float m_mass;
    hkVector4f m_centerOfMass;
    hkMatrix3f m_inertiaTensor;
};

class hkInertiaTensorComputer
{
public:
    static hkResult computeSphereVolumeMassProperties(float radius, float mass, hkMassProperties& result);
};

// src: PC_PDB_2019 0x1417652b0
hkResult hkInertiaTensorComputer::computeSphereVolumeMassProperties(float radius, float mass, hkMassProperties& result)
{
    const hkSimdFloat32 massSimd(mass);
    if (massSimd.isLessEqualZero())
    {
        return HK_FAILURE;
    }
    const hkSimdFloat32 radiusSimd(radius);
    if (radiusSimd.isLessEqualZero())
    {
        return HK_FAILURE;
    }
    const hkSimdFloat32 inertia = radiusSimd * massSimd * radiusSimd * hkSimdFloat32::fromFloat(0.4f);
    hkVector4f diagonal;
    diagonal.setAll(inertia);
    hkVector4f column0;
    column0.setMul(diagonal, hkVector4f::getConstant<HK_QUADREAL_1000>());
    hkVector4f column1;
    column1.setMul(diagonal, hkVector4f::getConstant<HK_QUADREAL_0100>());
    hkVector4f column2;
    column2.setMul(diagonal, hkVector4f::getConstant<HK_QUADREAL_0010>());
    result.m_inertiaTensor.setCols(column0, column1, column2);
    result.m_centerOfMass.setZero();
    const hkSimdFloat32 volume = radiusSimd * hkSimdFloat32::getConstant<HK_QUADREAL_FOUR_PI_THIRD>() * radiusSimd * radiusSimd;
    volume.store<1>(&result.m_volume);
    result.m_mass = mass;
    return HK_SUCCESS;
}

}   // namespace ns_hkInertiaTensorComputer_computeSphereVolumeMassProperties

// @f4 0x141765380
namespace ns_hkInertiaTensorComputer_computeBoxVolumeMassProperties {
// src: PC_PDB_2019 0x141765380 (Havok/Common/GeometryUtilities/Inertia/hkInertiaTensorComputer.cpp)
// Mass properties of a solid box: the diagonalized inertia goes on the diagonal of the result's inertia tensor.

// src: PC_PDB_2019 (hkVector4f)
class hkVector4f
{
public:
    void setZero() { m_quad = _mm_setzero_ps(); }

    __m128 m_quad;
};

// src: Havok (g_vectorfConstants[HK_QUADREAL_1000 .. HK_QUADREAL_0010])
extern const hkVector4f g_vectorfConstants_29_m128_f32_0;
extern const hkVector4f g_vectorfConstants_30_m128_f32_0;
extern const hkVector4f g_vectorfConstants_31_m128_f32_0;

// src: PC_PDB_2019 (hkMatrix3f)
class hkMatrix3f
{
public:
    void setDiagonal(const hkVector4f& d)
    {
        __m128 c0 = _mm_mul_ps(g_vectorfConstants_29_m128_f32_0.m_quad, d.m_quad);
        __m128 c1 = _mm_mul_ps(g_vectorfConstants_30_m128_f32_0.m_quad, d.m_quad);
        __m128 c2 = _mm_mul_ps(g_vectorfConstants_31_m128_f32_0.m_quad, d.m_quad);
        m_col0.m_quad = c0;
        m_col1.m_quad = c1;
        m_col2.m_quad = c2;
    }

    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

// src: PC_PDB_2019 (hkMassProperties)
struct hkMassProperties
{
    float m_volume;                 // 00
    float m_mass;                   // 04
    hkVector4f m_centerOfMass;      // 10
    hkMatrix3f m_inertiaTensor;     // 20
};

// src: PC_PDB_2019 (hkResultEnum / hkResult)
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

// src: PC_PDB_2019 (hkInertiaTensorComputer)
class hkInertiaTensorComputer
{
public:
    static hkResult computeBoxVolumeMassProperties(const hkVector4f& halfExtents, float mass, hkMassProperties& result);
    static hkResult computeBoxVolumeMassPropertiesDiagonalized(const hkVector4f& halfExtents, float mass,
                                                               hkVector4f& inertiaDiagonal, float& volume);
};

hkResult hkInertiaTensorComputer::computeBoxVolumeMassProperties(const hkVector4f& halfExtents, float mass,
                                                                 hkMassProperties& result)
{
    result.m_mass = mass;
    result.m_centerOfMass.setZero();
    hkVector4f diagInertia;
    diagInertia.setZero();
    hkResult res = computeBoxVolumeMassPropertiesDiagonalized(halfExtents, mass, diagInertia, result.m_volume);
    result.m_inertiaTensor.setDiagonal(diagInertia);
    return res;
}
}   // namespace ns_hkInertiaTensorComputer_computeBoxVolumeMassProperties

// @f4 0x141765400
namespace ns_hkInertiaTensorComputer_computeBoxVolumeMassPropertiesDiagonalized {
extern "C" {
    extern __m128 g_vectorfConstants_3_m128_f32_0;
    extern __m128 g_vectorfConstants_10_m128_f32_0;
    extern __m128 g_vectorfConstants_19_m128_f32_0;
}

int* hkInertiaTensorComputer_computeBoxVolumeMassPropertiesDiagonalized(int* status, const __m128* v, float scale, __m128* out, float* scalarOut)
{
    __m128 scaleVec = _mm_set1_ps(scale);
    __m128 zero = _mm_setzero_ps();
    if (!_mm_ucomigt_ss(scaleVec, zero))
    {
        *status = 1;
        return status;
    }

    __m128 source = *v;
    float* result = scalarOut;
    *status = 0;

    __m128 squared = source;
    squared = _mm_mul_ps(squared, squared);
    __m128 horizontal = squared;
    horizontal = _mm_shuffle_ps(horizontal, squared, 0x5a);
    squared = _mm_shuffle_ps(squared, squared, 0x41);
    horizontal = _mm_add_ps(horizontal, squared);

    __m128 factor = g_vectorfConstants_19_m128_f32_0;
    factor = _mm_mul_ps(factor, scaleVec);
    horizontal = _mm_mul_ps(horizontal, factor);
    *out = horizontal;

    __m128 mixed = horizontal;
    mixed = _mm_unpackhi_ps(mixed, g_vectorfConstants_3_m128_f32_0);
    horizontal = _mm_shuffle_ps(horizontal, mixed, 0xc4);
    *out = horizontal;

    __m128 tail = *v;
    __m128 lane1 = tail;
    __m128 lane0 = tail;
    lane1 = _mm_shuffle_ps(lane1, tail, 0x55);
    lane0 = _mm_shuffle_ps(lane0, tail, 0);
    tail = _mm_shuffle_ps(tail, tail, 0xaa);
    lane1 = _mm_mul_ps(lane1, lane0);
    lane1 = _mm_mul_ps(lane1, tail);
    lane1 = _mm_mul_ps(lane1, g_vectorfConstants_10_m128_f32_0);
    *result = _mm_cvtss_f32(lane1);

    return status;
}
}   // namespace ns_hkInertiaTensorComputer_computeBoxVolumeMassPropertiesDiagonalized

// @f4 0x141766040
namespace ns_hkInertiaTensorComputer_computeBoxSurfaceMassProperties {
class hkVector4f
{
public:
    __m128 m_quad;
};

class hkSimdFloat32
{
public:
    __m128 m_quad;
};

struct hkMatrix3f
{
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;

    void sub(const hkMatrix3f& other);
    void mul(const hkSimdFloat32& scale);
};

struct hkMassProperties
{
    float m_volume;
    float m_mass;
    hkVector4f m_centerOfMass;
    hkMatrix3f m_inertiaTensor;
};

enum hkResultEnum
{
    HK_FAILURE = 1,
    HK_SUCCESS = 0
};

struct hkResult
{
    hkResultEnum m_enum;
    hkResult(hkResultEnum e) : m_enum(e) {}
};

extern "C" {
extern const __m128 g_vectorfConstants_10_m128_f32_0;
void hkMatrix3f_sub(hkMatrix3f* dst, const hkMatrix3f* src);
}

class hkInertiaTensorComputer
{
public:
    static hkResult computeBoxVolumeMassProperties(const hkVector4f& halfExtents, float mass, hkMassProperties& result);
    static hkResult computeBoxSurfaceMassProperties(const hkVector4f& halfExtents, float mass, float surfaceThickness, hkMassProperties& result);
};

// src: PC_PDB_2019 0x141766040
hkResult hkInertiaTensorComputer::computeBoxSurfaceMassProperties(
    const hkVector4f& halfExtents, float mass, float surfaceThickness, hkMassProperties& result)
{
    const __m128 zero = _mm_setzero_ps();
    __m128 massSimd = _mm_set1_ps(mass);
    if (!_mm_ucomigt_ss(massSimd, zero))
        return hkResult(HK_FAILURE);

    const __m128 thicknessSimd = _mm_set1_ps(surfaceThickness);
    const __m128 he = halfExtents.m_quad;
    if ((_mm_movemask_ps(_mm_cmplt_ps(thicknessSimd, he)) & 7) != 7)
        return hkResult(HK_FAILURE);
    if (_mm_movemask_ps(_mm_cmple_ps(thicknessSimd, zero)) != 0)
        return hkResult(HK_FAILURE);

    hkMassProperties resultSmall;
    hkMassProperties resultBig;
    hkVector4f halfExtentsSmall;

    resultSmall.m_volume = 0.0f;
    resultSmall.m_mass = 0.0f;
    resultSmall.m_centerOfMass.m_quad = zero;
    resultSmall.m_inertiaTensor.m_col0.m_quad = zero;
    resultSmall.m_inertiaTensor.m_col1.m_quad = zero;
    resultSmall.m_inertiaTensor.m_col2.m_quad = zero;

    resultBig.m_volume = 0.0f;
    resultBig.m_mass = 0.0f;
    resultBig.m_centerOfMass.m_quad = zero;
    resultBig.m_inertiaTensor.m_col0.m_quad = zero;
    resultBig.m_inertiaTensor.m_col1.m_quad = zero;
    resultBig.m_inertiaTensor.m_col2.m_quad = zero;

    const __m128 heX = _mm_shuffle_ps(he, he, 0);
    const __m128 heY = _mm_shuffle_ps(he, he, 0x55);
    const __m128 heZ = _mm_shuffle_ps(he, he, 0xaa);
    halfExtentsSmall.m_quad = _mm_sub_ps(he, thicknessSimd);

    const __m128 smallX = _mm_shuffle_ps(halfExtentsSmall.m_quad, halfExtentsSmall.m_quad, 0);
    const __m128 smallY = _mm_shuffle_ps(halfExtentsSmall.m_quad, halfExtentsSmall.m_quad, 0x55);
    const __m128 smallZ = _mm_shuffle_ps(halfExtentsSmall.m_quad, halfExtentsSmall.m_quad, 0xaa);

    const __m128 bigVolume = _mm_mul_ps(_mm_mul_ps(_mm_mul_ps(heX, heY), heZ), g_vectorfConstants_10_m128_f32_0);
    const __m128 smallVolume = _mm_mul_ps(_mm_mul_ps(_mm_mul_ps(smallX, smallY), smallZ), g_vectorfConstants_10_m128_f32_0);

    if (computeBoxVolumeMassProperties(halfExtents, _mm_cvtss_f32(bigVolume), resultSmall).m_enum == HK_FAILURE)
        return hkResult(HK_FAILURE);

    if (computeBoxVolumeMassProperties(halfExtentsSmall, _mm_cvtss_f32(smallVolume), resultBig).m_enum == HK_FAILURE)
        return hkResult(HK_FAILURE);

    _mm_store_ps(reinterpret_cast<float*>(&result.m_centerOfMass), zero);
    result.m_inertiaTensor.m_col0.m_quad = resultSmall.m_inertiaTensor.m_col0.m_quad;
    result.m_inertiaTensor.m_col1.m_quad = resultSmall.m_inertiaTensor.m_col1.m_quad;
    result.m_inertiaTensor.m_col2.m_quad = resultSmall.m_inertiaTensor.m_col2.m_quad;
    hkMatrix3f_sub(&result.m_inertiaTensor, &resultBig.m_inertiaTensor);

    result.m_mass = resultSmall.m_mass - resultBig.m_mass;
    result.m_volume = resultSmall.m_volume - resultBig.m_volume;

    const __m128 massDelta = _mm_sub_ps(bigVolume, smallVolume);
    massSimd = _mm_div_ps(massSimd, massDelta);
    const __m128 storedMass = _mm_load_ss(&result.m_mass);
    const __m128 scaledMass = _mm_mul_ps(_mm_shuffle_ps(storedMass, storedMass, 0), massSimd);
    result.m_inertiaTensor.mul(reinterpret_cast<const hkSimdFloat32&>(massSimd));
    result.m_mass = _mm_cvtss_f32(scaledMass);

    return hkResult(HK_SUCCESS);
}
}   // namespace ns_hkInertiaTensorComputer_computeBoxSurfaceMassProperties

// @f4 0x141766d80
namespace ns_hkInertiaTensorComputer_computeConvexHullMassProperties {
extern void* hkInertiaTensorComputer_s_computeConvexHullMassPropertiesFunction;

uint32_t __stdcall hkInertiaTensorComputer_computeApproximateConvexHullMassProperties();

struct OutputSlot {
    uint32_t value;
};

OutputSlot* hkInertiaTensorComputer_computeConvexHullMassProperties(OutputSlot* output)
{
    void* local[2];
    void* (*getter)(void*) = (void* (*)(void*))hkInertiaTensorComputer_s_computeConvexHullMassPropertiesFunction;
    if (getter != 0) {
        uint32_t result = *(uint32_t*)getter(&local[0]);
        output->value = result;
    } else {
        hkInertiaTensorComputer_computeApproximateConvexHullMassProperties();
    }
    return output;
}
}   // namespace ns_hkInertiaTensorComputer_computeConvexHullMassProperties

// @f4 0x141766dc0
namespace ns_hkInertiaTensorComputer_computeApproximateConvexHullMassProperties {
struct hkStridedVertices
{
    const float* m_vertices;
    int m_numVertices;
    int m_striding;
};

struct hkMassProperties
{
    float m_volume;
    float m_mass;
    float m_padding[2];
    hkVector4f m_centerOfMass;
    hkVector4f m_inertiaTensor[3];
};

struct InternalInertiaTensorComputer
{
    static void compGeometryAabb(const float* vertices, int numVertices, int striding,
                                 hkVector4f& aabbCenter, hkVector4f& aabbExtents);
};

struct hkInertiaTensorComputer
{
    static hkResult computeBoxVolumeMassProperties(const hkVector4f& halfExtents, float density,
                                                   hkMassProperties& result);
    static hkResult computeApproximateConvexHullMassProperties(const hkStridedVertices& vertices,
                                                               float radius, hkMassProperties& result);
};

extern __declspec(align(16)) const float g_vectorfConstants_18_m128_f32_0[4];
extern const float real_3f800000;

// src: PC_PDB_2019 0x141766dc0
hkResult hkInertiaTensorComputer::computeApproximateConvexHullMassProperties(
    const hkStridedVertices& vertices, float radius, hkMassProperties& result)
{
    hkVector4f aabbCenter;
    hkVector4f paddedHalfExtents;

    InternalInertiaTensorComputer::compGeometryAabb(vertices.m_vertices, vertices.m_numVertices,
                                                    vertices.m_striding, aabbCenter,
                                                    paddedHalfExtents);

    __m128 scale = _mm_load_ps(g_vectorfConstants_18_m128_f32_0);
    __m128 offset = _mm_set1_ps(radius);
    paddedHalfExtents.m_quad = _mm_add_ps(_mm_mul_ps(scale, paddedHalfExtents.m_quad), offset);

    hkResult status = hkInertiaTensorComputer::computeBoxVolumeMassProperties(
        paddedHalfExtents, real_3f800000, result);
    result.m_mass = 1.0f;
    result.m_centerOfMass = aabbCenter;
    return status;
}
}   // namespace ns_hkInertiaTensorComputer_computeApproximateConvexHullMassProperties

// @f4 0x141766e60
namespace ns_hkInertiaTensorComputer_computeVertexHullVolumeMassProperties {
struct hkResult
{
    int m_value;
};

struct hkSimdFloat32
{
    __m128 m_value;
};

class hkMassProperties
{
};

struct hkStridedVertices
{
    char m_padding[8];
    const float* m_vertices;
    int m_count;
    int m_stride;
};

extern "C" void hkInertiaTensorComputer_computeConvexHullMassProperties(hkResult* result, const float** vertices, float scale, hkMassProperties* mass);
extern "C" void hkMassProperties_scaleToMass(hkMassProperties* mass, const hkSimdFloat32& density);

struct Frame
{
    hkResult local;
    char m_padding1[4];
    const float* vertices;
    int count;
    int stride;
    char m_padding2[8];
    hkSimdFloat32 packed;
};

// src: PC_PDB_2019 0x141766e60
hkResult& hkInertiaTensorComputer_computeVertexHullVolumeMassProperties(hkResult& result, const float* vertices, int stride, int count, float density, hkMassProperties& mass)
{
    Frame frame;
    frame.packed.m_value = _mm_shuffle_ps(_mm_load_ss(&density), _mm_load_ss(&density), 0);
    __m128 zero = _mm_setzero_ps();
    if (!_mm_ucomigt_ss(frame.packed.m_value, zero))
    {
        result.m_value = 1;
        return result;
    }
    if (count < 1)
    {
        result.m_value = 1;
        return result;
    }
    frame.vertices = vertices;
    frame.count = count;
    frame.stride = stride;
    hkInertiaTensorComputer_computeConvexHullMassProperties(&frame.local, &frame.vertices, 0.0f, &mass);
    hkMassProperties_scaleToMass(&mass, frame.packed);
    result.m_value = frame.local.m_value;
    return result;
}
}   // namespace ns_hkInertiaTensorComputer_computeVertexHullVolumeMassProperties

// @f4 0x141769020
namespace ns_hkInplaceArray_hkMassElement_1_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141769020)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[18];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkInplaceArray_hkMassElement_1_hkContainerHeapAllocator_dtor

// @f4 0x141769080
namespace ns_hkInplaceArray_hkMassElement_3_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141769080)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[18];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkInplaceArray_hkMassElement_3_hkContainerHeapAllocator_dtor

// @f4 0x141769120
namespace ns_hkArrayBase_hkSimdFloat32_clearAndDeallocate {
class hkMemoryAllocator
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void bufFree(void* p, int numBytes);  // 20
};

class hkSimdFloat32
{
public:
	uint8_t raw[16];
};

template <class T> class hkArrayBase
{
public:
	enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
	int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
	void _clearAndDeallocate(hkMemoryAllocator& alloc);

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141769120
template <>
void hkArrayBase<hkSimdFloat32>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	m_size = 0;
	if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
		alloc.bufFree(m_data, getCapacity() * sizeof(hkSimdFloat32));
	m_data = 0;
	m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArrayBase_hkSimdFloat32_clearAndDeallocate

// @f4 0x141769180
namespace ns_hkArrayBase_hkMassElement_pushBack {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    // Copy-constructs n elements (the non-POD path).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T(tcopy);
        }
    }
};

class hkVector4f
{
public:
    __m128 m_quad;
};

class hkMatrix3f
{
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkRotationf : public hkMatrix3f
{
};

class hkTransformf
{
public:
    hkRotationf m_rotation;
    hkVector4f  m_translation;
};

struct hkMassProperties
{
    float      m_volume;
    float      m_mass;
    hkVector4f m_centerOfMass;
    hkMatrix3f m_inertiaTensor;
};

struct hkMassElement
{
    hkMassProperties m_properties;
    hkTransformf     m_transform;
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141769180
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkMassElement>::_pushBack(hkMemoryAllocator& alloc, const hkMassElement& t);
}   // namespace ns_hkArrayBase_hkMassElement_pushBack

// @f4 0x141769220
namespace ns_hkArrayBase_hkSimdFloat32_reserve {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
class hkSimdFloat32 { public: __m128 m_real; };

// src: PC_PDB_2019 0x141769220
template <>
hkResult hkArrayBase<hkSimdFloat32>::_reserve(hkMemoryAllocator& alloc, int n) {
    const int cap = getCapacity();
    if (cap < n) {
        int cc = (n < 2 * cap) ? 2 * cap : n;
        return hkArrayUtil::_reserve(alloc, this, cc, sizeof(hkSimdFloat32));
    }
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_hkSimdFloat32_reserve

// @f4 0x1417692e0
namespace ns_hkArrayBase_hkGeometry_Triangle_setSize {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1417692e0
template <>
void hkArrayBase<Elem>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArrayBase_hkGeometry_Triangle_setSize

// @f4 0x141769340
namespace ns_hkArrayBase_hkSimdFloat32_setSize {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141769340
template <>
void hkArrayBase<Elem>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArrayBase_hkSimdFloat32_setSize

// @f4 0x141769490
namespace ns_hkArray_hkSimdFloat32_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x141769490)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkSimdFloat32_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141769560
namespace ns_hkArray_hkMassElement_hkContainerHeapAllocator_pushBack {
struct Object;

struct Object
{
    void* m0;
    int m8;
    int mc;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserveMore(void*, Object*, int);

void hkArray_hkMassElement_hkContainerHeapAllocator_pushBack(Object* apArg1, void* apArg2)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, apArg1, 0x90);
    }

    __int64 index = (__int64)apArg1->m8 * 144;
    void* target = (uint8_t*)apArg1->m0 + index;

    if (target != 0)
    {
        const __m128* src = (const __m128*)apArg2;
        _mm_store_ps((float*)target, src[0]);
        _mm_store_ps((float*)((uint8_t*)target + 0x10), src[1]);
        _mm_store_ps((float*)((uint8_t*)target + 0x20), src[2]);
        _mm_store_ps((float*)((uint8_t*)target + 0x30), src[3]);
        _mm_store_ps((float*)((uint8_t*)target + 0x40), src[4]);
        _mm_store_ps((float*)((uint8_t*)target + 0x50), src[5]);
        _mm_store_ps((float*)((uint8_t*)target + 0x60), src[6]);
        _mm_store_ps((float*)((uint8_t*)target + 0x70), src[7]);
        _mm_store_ps((float*)((uint8_t*)target + 0x80), src[8]);
    }

    ++apArg1->m8;
}
}   // namespace ns_hkArray_hkMassElement_hkContainerHeapAllocator_pushBack

// @f4 0x141769610
namespace ns_hkArray_hkGeometry_Triangle_hkContainerHeapAllocator_setSize {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_141769610 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141769610
template <>
void hkArray<Elem, Alloc_141769610>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141769610::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArray_hkGeometry_Triangle_hkContainerHeapAllocator_setSize

// @f4 0x141769670
namespace ns_hkArray_hkSimdFloat32_hkContainerHeapAllocator_setSize {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_141769670 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141769670
template <>
void hkArray<Elem, Alloc_141769670>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141769670::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArray_hkSimdFloat32_hkContainerHeapAllocator_setSize
