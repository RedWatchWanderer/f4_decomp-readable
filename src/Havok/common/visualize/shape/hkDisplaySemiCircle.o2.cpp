// Functions of Havok/common/visualize/shape/hkDisplaySemiCircle in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141aa9fa0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkDisplaySemiCircle_ctor_hkVector4f_hkVector4f_hkVector4f_float_float_float_int {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern const hkVector4f g_vectorfConstants_29_m128_f32_0;
extern const hkVector4f g_vectorfConstants_30_m128_f32_0;
extern const hkVector4f g_vectorfConstants_31_m128_f32_0;

class hkDisplayGeometry : public hkReferencedObject
{
public:
    hkDisplayGeometry() : m_geometry(0), m_type(5)
    {
        m_transform.getColumn(0) = g_vectorfConstants_29_m128_f32_0;
        m_transform.getColumn(1) = g_vectorfConstants_30_m128_f32_0;
        m_transform.getColumn(2) = g_vectorfConstants_31_m128_f32_0;
        m_transform.getTranslation().setZero();
    }
    virtual ~hkDisplayGeometry();

    void* m_geometry;
    hkTransformf m_transform;
    int m_type;
};

class hkDisplaySemiCircle : public hkDisplayGeometry
{
public:
    hkDisplaySemiCircle(const hkVector4f& center, const hkVector4f& normal, const hkVector4f& startPerp,
                        float thetaMin, float thetaMax, float radius, int numSegments);
    virtual ~hkDisplaySemiCircle();

    hkVector4f m_normal;
    hkVector4f m_perp;
    hkVector4f m_center;
    float m_thetaMin;
    float m_thetaMax;
    float m_radius;
    int m_numSegments;
};

// src: PC_PDB_2019 0x141aa9fa0
hkDisplaySemiCircle::hkDisplaySemiCircle(const hkVector4f& center, const hkVector4f& normal,
                                         const hkVector4f& startPerp, float thetaMin, float thetaMax,
                                         float radius, int numSegments)
    : m_normal(normal), m_perp(startPerp), m_center(center), m_thetaMin(thetaMin), m_thetaMax(thetaMax),
      m_radius(radius), m_numSegments(numSegments)
{
}
}   // namespace ns_hkDisplaySemiCircle_ctor_hkVector4f_hkVector4f_hkVector4f_float_float_float_int
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
