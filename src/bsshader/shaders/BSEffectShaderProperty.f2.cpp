// Functions of bsshader/shaders/BSEffectShaderProperty in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1427cc150
namespace ns_BSEffectShaderProperty_SetMaterialAlpha {
struct BSEffectShaderProperty_SetMaterialAlpha_Data
{
    uint8_t unk00[0x54];
    float   value; // 0x54
};

// Reasoned: sets the data's value (at 0x58 -> 0x54), never below 0.
struct BSEffectShaderProperty_SetMaterialAlpha_Owner
{
    void BSEffectShaderProperty_SetMaterialAlpha(float value);

    uint8_t             unk00[0x58];
    BSEffectShaderProperty_SetMaterialAlpha_Data* data; // 0x58
};

void BSEffectShaderProperty_SetMaterialAlpha_Owner::BSEffectShaderProperty_SetMaterialAlpha(float value)
{
    data->value = value < 0.0f ? 0.0f : value;
}
}   // namespace ns_BSEffectShaderProperty_SetMaterialAlpha
