// Functions of Havok/cloth/cloth/utilities/constraintstiffness/hclConstraintStiffnessModelUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141dd9c90
namespace ns_hclConstraintStiffnessModelUtil_setStiffnessModel_hclSimClothInstance {
struct hclSimClothInstance {
    uint8_t unk000[0x1cc];
    int m_constraintStiffnessModelType;
    float m_slowMotionFactor;
    float m_worldSteppingFactor;
};

void hclConstraintStiffnessModelUtil_setStiffnessModel_hclSimClothInstance(hclSimClothInstance* params, int mode, float valueA, float valueB)
{
    params->m_constraintStiffnessModelType = mode;
    if (mode == 1) {
        params->m_slowMotionFactor = 1.0f;
        params->m_worldSteppingFactor = 1.0f;
    } else {
        params->m_slowMotionFactor = valueA;
        params->m_worldSteppingFactor = valueB;
    }
}
}   // namespace ns_hclConstraintStiffnessModelUtil_setStiffnessModel_hclSimClothInstance

// @f4 0x141dd9cd0
namespace ns_hclConstraintStiffnessModelUtil_setStiffnessModel_hclClothInstance {
struct EffectParams;

void hclConstraintStiffnessModelUtil_setStiffnessModel_hclSimClothInstance(EffectParams* params, int a, float b, float c);

struct hclClothInstance
{
    char pad00[0x20];
    EffectParams** m_simClothInstances_m_data;     // 0x20
    int m_simClothInstances_m_size;                          // 0x28

    void hclConstraintStiffnessModelUtil_setStiffnessModel_hclClothInstance(int a, float b, float c);
};

void hclClothInstance::hclConstraintStiffnessModelUtil_setStiffnessModel_hclClothInstance(int a, float b, float c)
{
    for (int i = 0; i < m_simClothInstances_m_size; ++i)
        hclConstraintStiffnessModelUtil_setStiffnessModel_hclSimClothInstance(m_simClothInstances_m_data[i], a, b, c);
}
}   // namespace ns_hclConstraintStiffnessModelUtil_setStiffnessModel_hclClothInstance
