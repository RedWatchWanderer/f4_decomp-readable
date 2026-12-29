// Functions of bsshader/shaders/BSLightingShaderMaterial in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <float.h>
#include <math.h>

// @f4 0x142826a20
namespace ns_BSLightingShaderMaterialBase_LoadBinary {
struct BinaryInput {
    struct Methods {
        void* unknown[5];
        size_t (*read)(BinaryInput*, void*, size_t);
    };

    const Methods* methods;
    size_t position;

    template<class T>
    void Read(T& value) {
        position += methods->read(this, &value, sizeof(value));
    }
};

struct NiStream {
    uint8_t unknown00[8];
    uint32_t version;
    uint8_t unknown0C[0x38c];
    BinaryInput* input;
};

void NiColor_LoadBinary(float components[3], NiStream& stream);

struct BSLightingShaderMaterial {
    uint8_t unknown00[0x38];
    float specularColor[3];
    uint8_t unknown44[0x2c];
    uint32_t textureClampMode;
    uint8_t unknown74[0xc];
    float materialAlpha;
    float refractionPower;
    float smoothness;
    float specularColorScale;
    float fresnelPower;
    float wetSpecularScale;
    float wetSpecularPowerScale;
    float wetSpecularMinimum;
    float wetEnvironmentMapScale;
    float wetFresnelPower;
    float wetMetalness;
    float subSurfaceLightRolloff;
    float rimLightPower;
    float backLightPower;
    float lookupScale;

    void LoadBinary(NiStream* stream);
};

// src: BSLightingShaderMaterial RTTI for the owner, CommonLibF4 BSShaderMaterial.h for the method and material field order.
void BSLightingShaderMaterial::LoadBinary(NiStream* stream) {
    stream->input->Read(textureClampMode);
    stream->input->Read(materialAlpha);
    stream->input->Read(refractionPower);
    stream->input->Read(smoothness);
    NiColor_LoadBinary(specularColor, *stream);
    stream->input->Read(specularColorScale);
    stream->input->Read(subSurfaceLightRolloff);
    stream->input->Read(rimLightPower);
    if (rimLightPower == FLT_MAX)
        stream->input->Read(backLightPower);
    if (stream->version >= 122)
        stream->input->Read(lookupScale);
    if (stream->version >= 124) {
        stream->input->Read(fresnelPower);
        stream->input->Read(wetSpecularScale);
        stream->input->Read(wetSpecularPowerScale);
        stream->input->Read(wetSpecularMinimum);
        stream->input->Read(wetEnvironmentMapScale);
        stream->input->Read(wetFresnelPower);
        stream->input->Read(wetMetalness);
    }
}


}   // namespace ns_BSLightingShaderMaterialBase_LoadBinary

// @f4 0x142827000
namespace ns_BSLightingShaderMaterialBase_IsBaseCopy {
struct BSTextureSet;
struct MaterialColor {
  float red, green, blue;
};
class NiTexture;
struct BSLightingShaderMaterialBase {
  virtual ~BSLightingShaderMaterialBase();
  unsigned int refCount;
  float textureOffset[2][2], textureScale[2][2];
  int materialIndex;
  unsigned int hashKey, uniqueCode;
  MaterialColor specular;
  NiTexture* diffuseTexture;
  NiTexture* normalTexture;
  NiTexture* rimTexture;
  NiTexture* smoothnessTexture;
  NiTexture* lookupTexture;
  unsigned int clampMode;
  BSTextureSet *textureSet;
  float alpha, refraction, smoothness, specularScale, fresnel, wetSpecular,
      wetSpecularPower, wetSpecularMinimum, wetEnvironment, wetFresnel,
      wetMetalness, subsurface, rimLight, backLight, lookupScale;
};
extern bool BSTextureSet_CompareTextureNames(const BSTextureSet *, const BSTextureSet *,
                          unsigned int);

// src: lighting material layout and the two texture-name comparisons
bool BSLightingShaderMaterialBase_IsBaseCopy(const BSLightingShaderMaterialBase &a,
                   const BSLightingShaderMaterialBase &b) {
  BSTextureSet *right = b.textureSet;
  BSTextureSet *left = a.textureSet;
  bool hasLeft = left != 0;
  bool hasRight = right != 0;
  if (hasLeft != hasRight || a.clampMode != b.clampMode)
    return false;
  if (fabsf(a.alpha - b.alpha) > 0.001f)
    return false;
  if (fabsf(a.smoothness - b.smoothness) > 0.001f)
    return false;
  if (fabsf(a.fresnel - b.fresnel) > 0.001f)
    return false;
  if (fabsf(a.wetSpecular - b.wetSpecular) > 0.001f)
    return false;
  if (fabsf(a.wetSpecularPower - b.wetSpecularPower) > 0.001f)
    return false;
  if (fabsf(a.wetSpecularMinimum - b.wetSpecularMinimum) > 0.001f)
    return false;
  if (fabsf(a.wetEnvironment - b.wetEnvironment) > 0.001f)
    return false;
  if (fabsf(a.wetFresnel - b.wetFresnel) > 0.001f)
    return false;
  if (fabsf(a.wetMetalness - b.wetMetalness) > 0.001f)
    return false;
  if (fabsf(a.specular.red - b.specular.red) >= 0.001f)
    return false;
  if (fabsf(a.specular.green - b.specular.green) >= 0.001f)
    return false;
  if (fabsf(a.specular.blue - b.specular.blue) >= 0.001f)
    return false;
  if (fabsf(a.specularScale - b.specularScale) > 0.001f)
    return false;
  if (fabsf(a.refraction - b.refraction) > 0.001f)
    return false;
  if (fabsf(a.subsurface - b.subsurface) > 0.001f)
    return false;
  if (fabsf(a.rimLight - b.rimLight) > 0.001f)
    return false;
  if (fabsf(a.backLight - b.backLight) > 0.001f)
    return false;
  if (fabsf(a.lookupScale - b.lookupScale) > 0.001f)
    return false;
  if (left) {
    if (!BSTextureSet_CompareTextureNames(left, right, 0))
      return false;
    if (!BSTextureSet_CompareTextureNames(a.textureSet, b.textureSet, 1))
      return false;
  }
  return true;
}
}   // namespace ns_BSLightingShaderMaterialBase_IsBaseCopy
