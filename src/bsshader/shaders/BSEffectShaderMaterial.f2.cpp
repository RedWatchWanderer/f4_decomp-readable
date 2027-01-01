// Functions of bsshader/shaders/BSEffectShaderMaterial in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>

// @f4 0x142885060  bsshader/shaders/BSEffectShaderMaterial.cpp:138
// BSEffectShaderMaterial::DoIsCopy  // src: PDB 1.10.155
// Layout of the fields this comparison touches; the game type is defined in the
// shared headers' source tree, only the needed fields are reproduced here.
struct BSEffectShaderMaterial {
    char base[0x38];
    float kFalloffData_r;
    float kFalloffData_g;
    float kFalloffData_b;
    float kFalloffData_a;
    float kBaseColor_r;
    float kBaseColor_g;
    float kBaseColor_b;
    float kBaseColor_a;
    char textures[0x28];
    float fSoftFalloffDepth;
    float fBaseColorScale;
    const char* strTextureFilename;
    const char* strGrayscaleTextureFilename;
    const char* strEnvmapFilename;
    const char* strEnvmapMaskFilename;
    const char* strNormalFilename;
    float fEnvmapScale;
    unsigned char ucTextureClampMode;
    unsigned char ucLightingInfluence;
    unsigned char ucEnvmapMinLOD;
};

bool BSEffectShaderMaterial_DoIsCopy(const BSEffectShaderMaterial* a, const BSEffectShaderMaterial* apMaterial)
{
    return fabsf(a->kFalloffData_r - apMaterial->kFalloffData_r) < 0.001f
        && fabsf(a->kFalloffData_g - apMaterial->kFalloffData_g) < 0.001f
        && fabsf(a->kFalloffData_b - apMaterial->kFalloffData_b) < 0.001f
        && fabsf(a->kFalloffData_a - apMaterial->kFalloffData_a) < 0.001f
        && fabsf(a->fSoftFalloffDepth - apMaterial->fSoftFalloffDepth) <= 0.001f
        && fabsf(a->kBaseColor_r - apMaterial->kBaseColor_r) < 0.001f
        && fabsf(a->kBaseColor_g - apMaterial->kBaseColor_g) < 0.001f
        && fabsf(a->kBaseColor_b - apMaterial->kBaseColor_b) < 0.001f
        && fabsf(a->kBaseColor_a - apMaterial->kBaseColor_a) < 0.001f
        && fabsf(a->fBaseColorScale - apMaterial->fBaseColorScale) <= 0.001f
        && a->ucTextureClampMode == apMaterial->ucTextureClampMode
        && a->ucLightingInfluence == apMaterial->ucLightingInfluence
        && a->ucEnvmapMinLOD == apMaterial->ucEnvmapMinLOD
        && fabsf(a->fEnvmapScale - apMaterial->fEnvmapScale) <= 0.001f
        && a->strTextureFilename == apMaterial->strTextureFilename
        && a->strGrayscaleTextureFilename == apMaterial->strGrayscaleTextureFilename
        && a->strEnvmapFilename == apMaterial->strEnvmapFilename
        && a->strNormalFilename == apMaterial->strNormalFilename
        && a->strEnvmapMaskFilename == apMaterial->strEnvmapMaskFilename;
}
