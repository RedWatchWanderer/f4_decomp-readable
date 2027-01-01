// Functions of bsshader/shaders/BSWaterShaderMaterial in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include "types/BSShaderMaterial.h"

// @f4 0x14288a650  bsshader/shaders/BSWaterShaderMaterial.cpp:149

struct WaterParameterVector {
    float r, g, b, a;
};

class BSWaterShaderMaterial : public BSShaderMaterial {
public:
    class NiTexture* textures[4];
    WaterParameterVector kShallowColor;
    WaterParameterVector kDeepColor;
    WaterParameterVector kReflectionColor;
    WaterParameterVector kUnderwaterFogColor;
    WaterParameterVector kLightSiltColor;
    WaterParameterVector kDarkSiltColor;
    WaterParameterVector kVarAmounts;
    WaterParameterVector kWaterParams;
    WaterParameterVector kWaterParams2;
    WaterParameterVector kWaterParams3;
    WaterParameterVector kWaterParams4;
    WaterParameterVector motion[2];
    WaterParameterVector kNormalsScale;
    WaterParameterVector kNormalsAmplitude;
    WaterParameterVector kReflectPlane;
    unsigned int options[2];
    unsigned char materialFlags[2];
    bool bUseSSR;
    bool DoIsCopy(const BSShaderMaterial* other);
};

// src: RTTI and the DoIsCopy virtual slot of BSShaderMaterial.
bool BSWaterShaderMaterial::DoIsCopy(const BSShaderMaterial* apMaterial)
{
    const BSWaterShaderMaterial* water = static_cast<const BSWaterShaderMaterial*>(apMaterial);
    const float tolerance = 0.001f;
    return fabsf(kShallowColor.r - water->kShallowColor.r) < tolerance &&
           fabsf(kShallowColor.g - water->kShallowColor.g) < tolerance &&
           fabsf(kShallowColor.b - water->kShallowColor.b) < tolerance &&
           fabsf(kShallowColor.a - water->kShallowColor.a) < tolerance &&
           fabsf(kDeepColor.r - water->kDeepColor.r) < tolerance &&
           fabsf(kDeepColor.g - water->kDeepColor.g) < tolerance &&
           fabsf(kDeepColor.b - water->kDeepColor.b) < tolerance &&
           fabsf(kDeepColor.a - water->kDeepColor.a) < tolerance &&
           fabsf(kVarAmounts.r - water->kVarAmounts.r) < tolerance &&
           fabsf(kVarAmounts.g - water->kVarAmounts.g) < tolerance &&
           fabsf(kVarAmounts.b - water->kVarAmounts.b) < tolerance &&
           fabsf(kVarAmounts.a - water->kVarAmounts.a) < tolerance &&
           fabsf(kWaterParams.r - water->kWaterParams.r) < tolerance &&
           fabsf(kWaterParams.g - water->kWaterParams.g) < tolerance &&
           fabsf(kWaterParams.b - water->kWaterParams.b) < tolerance &&
           fabsf(kWaterParams.a - water->kWaterParams.a) < tolerance &&
           fabsf(kWaterParams2.r - water->kWaterParams2.r) < tolerance &&
           fabsf(kWaterParams2.g - water->kWaterParams2.g) < tolerance &&
           fabsf(kWaterParams2.b - water->kWaterParams2.b) < tolerance &&
           fabsf(kWaterParams2.a - water->kWaterParams2.a) < tolerance &&
           fabsf(kWaterParams3.r - water->kWaterParams3.r) < tolerance &&
           fabsf(kWaterParams3.g - water->kWaterParams3.g) < tolerance &&
           fabsf(kWaterParams3.b - water->kWaterParams3.b) < tolerance &&
           fabsf(kWaterParams3.a - water->kWaterParams3.a) < tolerance &&
           fabsf(kWaterParams4.r - water->kWaterParams4.r) < tolerance &&
           fabsf(kWaterParams4.g - water->kWaterParams4.g) < tolerance &&
           fabsf(kWaterParams4.b - water->kWaterParams4.b) < tolerance &&
           fabsf(kWaterParams4.a - water->kWaterParams4.a) < tolerance &&
           fabsf(kNormalsScale.r - water->kNormalsScale.r) < tolerance &&
           fabsf(kNormalsScale.g - water->kNormalsScale.g) < tolerance &&
           fabsf(kNormalsScale.b - water->kNormalsScale.b) < tolerance &&
           fabsf(kNormalsScale.a - water->kNormalsScale.a) < tolerance &&
           fabsf(kNormalsAmplitude.r - water->kNormalsAmplitude.r) < tolerance &&
           fabsf(kNormalsAmplitude.g - water->kNormalsAmplitude.g) < tolerance &&
           fabsf(kNormalsAmplitude.b - water->kNormalsAmplitude.b) < tolerance &&
           fabsf(kNormalsAmplitude.a - water->kNormalsAmplitude.a) < tolerance &&
           options[0] == water->options[0] &&
           options[1] == water->options[1] &&
           bUseSSR == water->bUseSSR;
}
