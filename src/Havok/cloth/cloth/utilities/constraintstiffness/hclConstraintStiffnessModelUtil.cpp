// Functions of Havok/cloth/cloth/utilities/constraintstiffness/hclConstraintStiffnessModelUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "types/hclSimClothInstance.h"
#include "types/hclConstraintStiffnessModelUtil.h"

// @f4 0x141dd9c90  Havok/cloth/cloth/utilities/constraintstiffness/hclConstraintStiffnessModelUtil.cpp:58


void hclConstraintStiffnessModelUtil::setStiffnessModel(hclSimClothInstance* simClothInstance, int stiffnessModel, float slowMotionFactor, float worldSteppingFactor)
{
    simClothInstance->m_constraintStiffnessModelType = stiffnessModel;
    if (stiffnessModel == 1) {
        simClothInstance->m_slowMotionFactor = 1.0f;
        simClothInstance->m_worldSteppingFactor = 1.0f;
    } else {
        simClothInstance->m_slowMotionFactor = slowMotionFactor;
        simClothInstance->m_worldSteppingFactor = worldSteppingFactor;
    }
}


// @f4 0x141dd9cd0  Havok/cloth/cloth/utilities/constraintstiffness/hclConstraintStiffnessModelUtil.cpp:79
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

void hclClothInstance::hclConstraintStiffnessModelUtil_setStiffnessModel_hclClothInstance(int stiffnessModel, float slowMotionFactor, float worldSteppingFactor)
{
    for (int i = 0; i < m_simClothInstances_m_size; ++i)
        hclConstraintStiffnessModelUtil_setStiffnessModel_hclSimClothInstance(m_simClothInstances_m_data[i], stiffnessModel, slowMotionFactor, worldSteppingFactor);
}
}   // namespace ns_hclConstraintStiffnessModelUtil_setStiffnessModel_hclClothInstance
