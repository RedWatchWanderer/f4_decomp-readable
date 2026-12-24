// Functions of bsshader/shaders/BSEffectShaderMaterial in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>

// @f4 0x142885060
namespace ns_BSEffectShaderMaterial_DoIsCopy {
// BSEffectShaderMaterial::DoIsCopy  // src: PDB 1.10.155
// Layout of the fields this comparison touches; the game type is defined in the
// shared headers' source tree, only the needed fields are reproduced here.
struct BSEffectShaderMaterial {
    char base[0x38];
    float kFalloffDataR;
    float kFalloffDataG;
    float kFalloffDataB;
    float kFalloffDataA;
    float kBaseColorR;
    float kBaseColorG;
    float kBaseColorB;
    float kBaseColorA;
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

bool BSEffectShaderMaterial_DoIsCopy(const BSEffectShaderMaterial* a, const BSEffectShaderMaterial* b)
{
    return fabsf(a->kFalloffDataR - b->kFalloffDataR) < 0.001f
        && fabsf(a->kFalloffDataG - b->kFalloffDataG) < 0.001f
        && fabsf(a->kFalloffDataB - b->kFalloffDataB) < 0.001f
        && fabsf(a->kFalloffDataA - b->kFalloffDataA) < 0.001f
        && fabsf(a->fSoftFalloffDepth - b->fSoftFalloffDepth) <= 0.001f
        && fabsf(a->kBaseColorR - b->kBaseColorR) < 0.001f
        && fabsf(a->kBaseColorG - b->kBaseColorG) < 0.001f
        && fabsf(a->kBaseColorB - b->kBaseColorB) < 0.001f
        && fabsf(a->kBaseColorA - b->kBaseColorA) < 0.001f
        && fabsf(a->fBaseColorScale - b->fBaseColorScale) <= 0.001f
        && a->ucTextureClampMode == b->ucTextureClampMode
        && a->ucLightingInfluence == b->ucLightingInfluence
        && a->ucEnvmapMinLOD == b->ucEnvmapMinLOD
        && fabsf(a->fEnvmapScale - b->fEnvmapScale) <= 0.001f
        && a->strTextureFilename == b->strTextureFilename
        && a->strGrayscaleTextureFilename == b->strGrayscaleTextureFilename
        && a->strEnvmapFilename == b->strEnvmapFilename
        && a->strNormalFilename == b->strNormalFilename
        && a->strEnvmapMaskFilename == b->strEnvmapMaskFilename;
}
}   // namespace ns_BSEffectShaderMaterial_DoIsCopy
