// Functions of bsshader/shaders/BSLightingShaderMaterial in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <float.h>
#include <math.h>
#include "types/BSShaderProperty.h"

// @f4 0x142826a20  bsshader/shaders/BSLightingShaderMaterial.cpp:909
struct NiBinaryStream {
    struct Methods {
        void* unknown[5];
        size_t (*read)(NiBinaryStream*, void*, size_t);
    };

    const Methods* methods;
    size_t m_uiAbsoluteCurrentPos;

    template<class T>
    void Read(T& value) {
        m_uiAbsoluteCurrentPos += methods->read(this, &value, sizeof(value));
    }
};

struct NiStream {
    uint8_t unknown00[8];
    uint32_t m_BSStreamHeader_uiVersion;
    uint8_t unknown0C[0x38c];
    NiBinaryStream* m_pkIstr;
};

void NiColor_LoadBinary(float components[3], NiStream& stream);

struct BSLightingShaderMaterial {
    uint8_t unknown00[0x38];
    float kSpecularColor[3];
    uint8_t unknown44[0x2c];
    uint32_t eTextureClampMode;
    uint8_t unknown74[0xc];
    float fMaterialAlpha;
    float fRefractionPower;
    float fSmoothness;
    float fSpecularColorScale;
    float fFresnelPower;
    float fWetnessControl_SpecScale;
    float fWetnessControl_SpecPowerScale;
    float fWetnessControl_SpecMin;
    float fWetnessControl_EnvMapScale;
    float fWetnessControl_FresnelPower;
    float fWetnessControl_Metalness;
    float fSubSurfaceLightRolloff;
    float fRimLightPower;
    float fBackLightPower;
    float fLookupScale;

    void LoadBinary(NiStream* stream);
};

// src: BSLightingShaderMaterial RTTI for the owner, CommonLibF4 BSShaderMaterial.h for the method and material field order.
void BSLightingShaderMaterial::LoadBinary(NiStream* kStream) {
    kStream->m_pkIstr->Read(eTextureClampMode);
    kStream->m_pkIstr->Read(fMaterialAlpha);
    kStream->m_pkIstr->Read(fRefractionPower);
    kStream->m_pkIstr->Read(fSmoothness);
    NiColor_LoadBinary(kSpecularColor, *kStream);
    kStream->m_pkIstr->Read(fSpecularColorScale);
    kStream->m_pkIstr->Read(fSubSurfaceLightRolloff);
    kStream->m_pkIstr->Read(fRimLightPower);
    if (fRimLightPower == FLT_MAX)
        kStream->m_pkIstr->Read(fBackLightPower);
    if (kStream->m_BSStreamHeader_uiVersion >= 122)
        kStream->m_pkIstr->Read(fLookupScale);
    if (kStream->m_BSStreamHeader_uiVersion >= 124) {
        kStream->m_pkIstr->Read(fFresnelPower);
        kStream->m_pkIstr->Read(fWetnessControl_SpecScale);
        kStream->m_pkIstr->Read(fWetnessControl_SpecPowerScale);
        kStream->m_pkIstr->Read(fWetnessControl_SpecMin);
        kStream->m_pkIstr->Read(fWetnessControl_EnvMapScale);
        kStream->m_pkIstr->Read(fWetnessControl_FresnelPower);
        kStream->m_pkIstr->Read(fWetnessControl_Metalness);
    }
}



// @f4 0x142827000  bsshader/shaders/BSLightingShaderMaterial.cpp:245
struct BSTextureSet;
struct NiColor {
  float red, green, blue;
};
class NiTexture;
struct BSLightingShaderMaterialBase {
  virtual ~BSLightingShaderMaterialBase();
  unsigned int refCount;
  float textureOffset[2][2], textureScale[2][2];
  int materialIndex;
  unsigned int hashKey, uniqueCode;
  NiColor specular;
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
                   const BSLightingShaderMaterialBase &apMaterial) {
  BSTextureSet *right = apMaterial.textureSet;
  BSTextureSet *left = a.textureSet;
  bool hasLeft = left != 0;
  bool hasRight = right != 0;
  if (hasLeft != hasRight || a.clampMode != apMaterial.clampMode)
    return false;
  if (fabsf(a.alpha - apMaterial.alpha) > 0.001f)
    return false;
  if (fabsf(a.smoothness - apMaterial.smoothness) > 0.001f)
    return false;
  if (fabsf(a.fresnel - apMaterial.fresnel) > 0.001f)
    return false;
  if (fabsf(a.wetSpecular - apMaterial.wetSpecular) > 0.001f)
    return false;
  if (fabsf(a.wetSpecularPower - apMaterial.wetSpecularPower) > 0.001f)
    return false;
  if (fabsf(a.wetSpecularMinimum - apMaterial.wetSpecularMinimum) > 0.001f)
    return false;
  if (fabsf(a.wetEnvironment - apMaterial.wetEnvironment) > 0.001f)
    return false;
  if (fabsf(a.wetFresnel - apMaterial.wetFresnel) > 0.001f)
    return false;
  if (fabsf(a.wetMetalness - apMaterial.wetMetalness) > 0.001f)
    return false;
  if (fabsf(a.specular.red - apMaterial.specular.red) >= 0.001f)
    return false;
  if (fabsf(a.specular.green - apMaterial.specular.green) >= 0.001f)
    return false;
  if (fabsf(a.specular.blue - apMaterial.specular.blue) >= 0.001f)
    return false;
  if (fabsf(a.specularScale - apMaterial.specularScale) > 0.001f)
    return false;
  if (fabsf(a.refraction - apMaterial.refraction) > 0.001f)
    return false;
  if (fabsf(a.subsurface - apMaterial.subsurface) > 0.001f)
    return false;
  if (fabsf(a.rimLight - apMaterial.rimLight) > 0.001f)
    return false;
  if (fabsf(a.backLight - apMaterial.backLight) > 0.001f)
    return false;
  if (fabsf(a.lookupScale - apMaterial.lookupScale) > 0.001f)
    return false;
  if (left) {
    if (!BSTextureSet_CompareTextureNames(left, right, BSShaderProperty::TEXTYPE_DIFFUSE))
      return false;
    if (!BSTextureSet_CompareTextureNames(a.textureSet, apMaterial.textureSet, BSShaderProperty::TEXTYPE_NORMAL))
      return false;
  }
  return true;
}
