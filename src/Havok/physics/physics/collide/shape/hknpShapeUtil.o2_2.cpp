// Functions of Havok/physics/physics/collide/shape/hknpShapeUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>

// @f4 0x1417ba080
namespace ns_hknpShapeUtil_buildSphereMassProperties {
// src: PC_PDB_2019 0x1417ba080
struct hkResult
{
    int m_enum;
    hkResult(int e) : m_enum(e) {}
};

class hkVector4f
{
public:
    __m128 m_quad;
    void setAll(float a) { m_quad = _mm_set1_ps(a); }
    void setXYZ_0(const hkVector4f& v) { m_quad = _mm_castsi128_ps(_mm_srli_si128(_mm_slli_si128(_mm_castps_si128(v.m_quad), 4), 4)); }
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }
};

class hkQuaternionf { public: hkVector4f m_vec; void operator=(const hkQuaternionf& q) { m_vec = q.m_vec; } };

extern hkQuaternionf g_vectorfConstants_32_m128_f32_0; // identity quaternion

struct hkDiagonalizedMassProperties
{
    float m_volume;
    float m_mass;
    float pad[2];
    hkVector4f m_centerOfMass;
    hkVector4f m_inertiaTensor;
    hkQuaternionf m_majorAxisSpace;
};

class hknpShape
{
public:
    struct MassConfig
    {
        int m_quality;
        float m_inertiaFactor;
        float m_massOrNegativeDensity;
    };
};

class hknpShapeUtil
{
public:
    static hkResult buildSphereMassProperties(const hknpShape::MassConfig& massConfig, const hkVector4f& center, float radius, hkDiagonalizedMassProperties& massPropertiesOut);
};

hkResult hknpShapeUtil::buildSphereMassProperties(const hknpShape::MassConfig& massConfig, const hkVector4f& center, float radius, hkDiagonalizedMassProperties& massPropertiesOut)
{
    if (radius > 0.0f)
    {
        float volume = radius * 4.18879032f * radius * radius;
        massPropertiesOut.m_volume = volume;
        float mass = massConfig.m_massOrNegativeDensity;
        if (!(mass >= 0.0f))
            mass = -(mass * volume);
        massPropertiesOut.m_mass = mass;
        float inertia = radius * radius * 0.4f * mass * massConfig.m_inertiaFactor;
        massPropertiesOut.m_inertiaTensor.setAll(inertia);
        massPropertiesOut.m_centerOfMass.setXYZ_0(center);
        massPropertiesOut.m_majorAxisSpace = g_vectorfConstants_32_m128_f32_0;
        return hkResult(0);
    }
    return hkResult(1);
}
}   // namespace ns_hknpShapeUtil_buildSphereMassProperties

// @f4 0x1417badf0
namespace ns_hknpShapeUtil_buildShapeDisplayGeometries {
void buildShapeDisplayGeometriesRecursive(void* a, void* b, void* c, void* d, uint8_t flag, void* extra);

void hknpShapeUtil_buildShapeDisplayGeometries(void* a, void* b, void* c, void* d, void* extra)
{
    buildShapeDisplayGeometriesRecursive(a, b, c, d, 0, extra);
}
}   // namespace ns_hknpShapeUtil_buildShapeDisplayGeometries

// @f4 0x1417bd0f0
namespace ns_hknpClosestPointFuncs_compoundVsCompound_hknpShapeUtil {
struct DispatchField
{
    uint8_t unknown000[0x12];
    uint8_t unknown012;
};

struct DispatchSource
{
    uint8_t unknown000[0x20];
    DispatchField* unknown020;
};

void hknpClosestPointFuncs_getClosestPointsFlipped_hknpShapeUtil(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data);
void hknpClosestPointFuncs_compoundVsShape_hknpShapeUtil(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data);

void hknpClosestPointFuncs_compoundVsCompound_hknpShapeUtil(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data)
{
    if (source->unknown020->unknown012 > context->unknown012)
        hknpClosestPointFuncs_getClosestPointsFlipped_hknpShapeUtil(object, source, count, context, value, index, flags, mode, data);
    else
        hknpClosestPointFuncs_compoundVsShape_hknpShapeUtil(object, source, count, context, value, index, flags, mode, data);
}
}   // namespace ns_hknpClosestPointFuncs_compoundVsCompound_hknpShapeUtil
