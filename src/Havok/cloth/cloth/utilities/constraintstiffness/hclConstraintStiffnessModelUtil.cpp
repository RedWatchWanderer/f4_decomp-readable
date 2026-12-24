// Functions of Havok/cloth/cloth/utilities/constraintstiffness/hclConstraintStiffnessModelUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141dd9c90
namespace ns_hclConstraintStiffnessModelUtil_setStiffnessModel_hclConstraintStiffnessModelUtil {
struct EffectParams {
    uint8_t unk000[0x1cc];
    int mode;
    float valueA;
    float valueB;
};

void hclConstraintStiffnessModelUtil_setStiffnessModel_hclConstraintStiffnessModelUtil(EffectParams* params, int mode, float valueA, float valueB)
{
    params->mode = mode;
    if (mode == 1) {
        params->valueA = 1.0f;
        params->valueB = 1.0f;
    } else {
        params->valueA = valueA;
        params->valueB = valueB;
    }
}
}   // namespace ns_hclConstraintStiffnessModelUtil_setStiffnessModel_hclConstraintStiffnessModelUtil

// @f4 0x141dd9cd0
namespace ns_hclConstraintStiffnessModelUtil_setStiffnessModel_hclConstraintStiffnessModelUtil_2 {
struct EffectParams;

void hclConstraintStiffnessModelUtil_setStiffnessModel_hclConstraintStiffnessModelUtil(EffectParams* params, int a, float b, float c);

struct Group
{
    char pad00[0x20];
    EffectParams** items;     // 0x20
    int count;                          // 0x28

    void hclConstraintStiffnessModelUtil_setStiffnessModel_hclConstraintStiffnessModelUtil_2(int a, float b, float c);
};

void Group::hclConstraintStiffnessModelUtil_setStiffnessModel_hclConstraintStiffnessModelUtil_2(int a, float b, float c)
{
    for (int i = 0; i < count; ++i)
        hclConstraintStiffnessModelUtil_setStiffnessModel_hclConstraintStiffnessModelUtil(items[i], a, b, c);
}
}   // namespace ns_hclConstraintStiffnessModelUtil_setStiffnessModel_hclConstraintStiffnessModelUtil_2
