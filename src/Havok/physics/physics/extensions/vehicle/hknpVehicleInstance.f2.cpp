// Functions of Havok/physics/physics/extensions/vehicle/hknpVehicleInstance in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x141f9a980
namespace ns_hknpVehicleInstance_getExtraTorqueFactor {
// void hknpVehicleInstance::getExtraTorqueFactor(float deltaTime, hkpVelocityAccumulator& accumulatorForChassis) const
// src: PC_PDB_2019 0x141f9a980
struct hknpVehicleData
{
    char pad[0x30];
    __m128 m_vector30;
    char pad2[0x6c - 0x40];
    float m_extraTorqueFactor;
    char pad3[0x190 - 0x70];
    __m128 m_vector190;
};

struct hkpVelocityAccumulator_141f9a980
{
    char pad[0x20];
    __m128 m_angularVel;
};

struct hknpVehicleInstance_141f9a980
{
    char pad[0x28];
    hknpVehicleData* m_data;
    char pad2[0x104 - 0x30];
    float m_mainSteeringAngleAssumingNoReduction;
    void hknpVehicleInstance_getExtraTorqueFactor(float deltaTime, hkpVelocityAccumulator_141f9a980& accumulatorForChassis) const;
};

void hknpVehicleInstance_141f9a980::hknpVehicleInstance_getExtraTorqueFactor(float deltaTime, hkpVelocityAccumulator_141f9a980& accumulatorForChassis) const
{
    const hknpVehicleData* data = m_data;
    if (data->m_extraTorqueFactor != 0.0f)
    {
        float f = data->m_extraTorqueFactor * m_mainSteeringAngleAssumingNoReduction * deltaTime;
        __m128 s = _mm_load_ss(&f);
        s = _mm_shuffle_ps(s, s, 0);
        __m128 v = _mm_mul_ps(_mm_mul_ps(s, data->m_vector30), data->m_vector190);
        accumulatorForChassis.m_angularVel = _mm_add_ps(v, accumulatorForChassis.m_angularVel);
    }
}
}   // namespace ns_hknpVehicleInstance_getExtraTorqueFactor
