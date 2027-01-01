// Functions of bsshader/BSShaderData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint2.h"
#include "shared/NiColor.h"

// @f4 0x1427be6f0  bsshader/BSShaderData.cpp:627
// src: PC_PDB_2019 BSShaderData::SetupDataLightingShader (bsshaderdata.cpp:627)
namespace ns_BSShaderData_SetupDataLightingShader {
// src: BSShaderData::ApplyMaterialData calls this method by name in ns_BSShaderData_ApplyMaterialData.
// Applies a material description to a lighting shader property: builds the matching
// lighting material type on the stack, hands it to the property, then copies the
// shared material settings (alpha, colours, texture offsets and scales).




void BSLightingShaderMaterialBase_dtor(void* material);

struct BSLightingShaderMaterialRoot_BSLightingShaderMaterialBase_dtor
{
    virtual ~BSLightingShaderMaterialRoot_BSLightingShaderMaterialBase_dtor() throw();
};

struct BSLightingShaderMaterialBase_ctor_ : BSLightingShaderMaterialRoot_BSLightingShaderMaterialBase_dtor
{
    BSLightingShaderMaterialBase_ctor_() throw();
};

struct BSLightingShaderMaterial : BSLightingShaderMaterialBase_ctor_
{
    BSLightingShaderMaterial() {}
    uint8_t data[0xb8];
};

struct BSLightingShaderMaterialTint_BSLightingShaderMaterialHairTint_ctor : BSLightingShaderMaterialRoot_BSLightingShaderMaterialBase_dtor
{
    BSLightingShaderMaterialTint_BSLightingShaderMaterialHairTint_ctor() throw();
    uint8_t pad008[0xb8];
    NiColor tint;            // c0
    uint8_t pad0cc[0x04];
};

struct MaterialStorage
{
    void* vtable;
    uint8_t pad008[0xb8];
    NiColor color;           // c0
    float colorAlpha;        // cc
    float scale;             // d0
    uint8_t pad0d4[0x04];
    float layer[4];          // d8
    float parameter;         // e8
    uint8_t pad0ec[0x04];
};

struct LightingMaterialData
{
    uint8_t pad00[0x0c];
    NiPoint2 kTexCoordOffset[2];   // 0c
    NiPoint2 kTexCoordScale[2];    // 1c
    uint8_t pad2c[0x0c];
    NiColor specularColor;        // 38
    uint8_t pad44[0x40];
    float alpha;                  // 84
    uint32_t value88;             // 88
    uint32_t value8c;             // 8c
    uint32_t value90;             // 90
    float optional[6];            // 94
    float fade;                   // ac
    uint32_t valueb0;             // b0
    uint32_t valueb4;             // b4
    uint32_t valueb8;             // b8
    uint8_t padbc[0x19];
    uint8_t flagd5;               // d5
};

struct MaterialListener
{
    void** vtable;
};

struct ListenerArray : BSTArrayHeapAllocator, BSTArrayBase
{
    MaterialListener* Get(uint32_t index) { return static_cast<MaterialListener**>(data)[index]; }
};

struct BSLightingShaderProperty
{
    void** vtable;
    uint8_t pad08[0x24];
    uint32_t iLastRenderPassState;                 // 2c
    uint64_t ulFlags;                   // 30
    uint8_t pad38[0x20];
    LightingMaterialData* pMaterial;   // 58
    uint8_t pad60[0x58];
    NiColor* pEmitColor;               // b8
    uint8_t rootName[0x08];             // c0
    uint32_t fEmitColorScale;                 // c8

    void SetFloat50(float value)
    {
        typedef void (*Method)(BSLightingShaderProperty*, float);
        reinterpret_cast<Method*>(vtable)[50](this, value);
    }
};

static inline void NotifyListener(MaterialListener* listener, BSLightingShaderProperty* property)
{
    typedef void (*Method)(MaterialListener*, BSLightingShaderProperty*);
    reinterpret_cast<Method*>(listener->vtable)[43](listener, property);
}

struct BSShaderData
{
    uint8_t pad000[0x0c];
    NiColor SpecularColor;      // 0c
    uint32_t fSpecularMult;           // 18
    NiColor EmittanceColor;          // 1c
    uint8_t pad28[0x0c];
    uint32_t fSmoothness;           // 34
    uint32_t fFresnelPower_ShaderDataEntry;           // 38
    float optional[6];          // 3c
    uint8_t bWetnessControl_ScreenSpaceReflections;             // 54
    uint8_t pad55[0x03];
    uint8_t rootMaterialPath[0x08];         // 58
    float fAlpha;              // 60
    uint32_t fEmittanceMult;           // 64
    uint32_t fLookupScale;           // 68
    uint8_t pad6c[0x3c];
    uint8_t bSubSurfaceLighting;            // a8
    uint8_t pada9[0x03];
    float fSubSurfaceRolloff;                 // ac
    uint32_t fRimPower;           // b0
    uint32_t fBackLightPower;           // b4
    uint8_t padb8[0x04];
    float fRefractionPower;                // bc
    uint8_t padc0[0x08];
    ListenerArray pLightingFloatControllerA;   // c8
    ListenerArray pLightingUShortControllerA;   // e0
    ListenerArray pLightingColorControllerA;   // f8
    uint8_t pad110[0x44];
    float layer[4];             // 154
    uint8_t pad164[0x1c];
    float fEnvironmentMappingMaskScale;            // 180
    uint8_t pad184[0x28];
    NiPoint2 UVoffset;    // 1ac
    NiPoint2 UVScale;     // 1b4
    uint8_t pad1bc[0x04];
    NiColor HairTintColor;          // 1c0

    void SetupDataLightingShader(BSLightingShaderProperty* property);
};

extern float NiColor_BLACK;
extern float NiColor_BLACK_g;
extern float NiColor_BLACK_b;
extern float NiPoint2_ZERO;
extern float NiPoint2_ZERO_y;

void BSFixedString_operator_assign(void* destination, const void* source);
void BSShaderProperty_SetMaterial(BSLightingShaderProperty* property, void* material, bool copy) throw();
void BSLightingShaderMaterialEye_ctor(MaterialStorage* material);
void BSLightingShaderMaterialEye_dtor(MaterialStorage* material);
void BSLightingShaderMaterialEnvmap_ctor(MaterialStorage* material);
void BSLightingShaderMaterialEnvmap_dtor(MaterialStorage* material);
void BSLightingShaderMaterialGlowmap_ctor(MaterialStorage* material);
void BSLightingShaderMaterialGlowmap_dtor(MaterialStorage* material);
void BSLightingShaderMaterialFace_ctor(MaterialStorage* material);
void BSLightingShaderMaterialFace_dtor(MaterialStorage* material);
void BSLightingShaderMaterialSkinTint_ctor(MaterialStorage* material);
void BSLightingShaderMaterialSkinTint_dtor(MaterialStorage* material);
void BSLightingShaderMaterialMultiLayerParallax_ctor(MaterialStorage* material);
void BSLightingShaderMaterialMultiLayerParallax_dtor(MaterialStorage* material);

void BSShaderData::SetupDataLightingShader(BSLightingShaderProperty* apLightingShaderProp)
{
    BSFixedString_operator_assign(apLightingShaderProp->rootName, rootMaterialPath);
    float fadeValue = 0.0f;
    uint64_t f = apLightingShaderProp->ulFlags;
    if ((f & 0x20000) > 0)
    {
        MaterialStorage mat;
        BSLightingShaderMaterialEye_ctor(&mat);
        mat.parameter = fEnvironmentMappingMaskScale;
        BSShaderProperty_SetMaterial(apLightingShaderProp, &mat, true);
        BSLightingShaderMaterialEye_dtor(&mat);
    }
    else if ((f & 0x80) > 0)
    {
        MaterialStorage mat;
        BSLightingShaderMaterialEnvmap_ctor(&mat);
        mat.scale = fEnvironmentMappingMaskScale;
        BSShaderProperty_SetMaterial(apLightingShaderProp, &mat, true);
        BSLightingShaderMaterialEnvmap_dtor(&mat);
    }
    else if ((f & 0x4000000000) > 0)
    {
        MaterialStorage mat;
        BSLightingShaderMaterialGlowmap_ctor(&mat);
        BSShaderProperty_SetMaterial(apLightingShaderProp, &mat, true);
        BSLightingShaderMaterialGlowmap_dtor(&mat);
    }
    else if ((f & 0x400) > 0)
    {
        MaterialStorage mat;
        BSLightingShaderMaterialFace_ctor(&mat);
        BSShaderProperty_SetMaterial(apLightingShaderProp, &mat, true);
        BSLightingShaderMaterialFace_dtor(&mat);
    }
    else if ((f & 0x200000) > 0)
    {
        MaterialStorage mat;
        BSLightingShaderMaterialSkinTint_ctor(&mat);
        mat.colorAlpha = 0.0f;
        mat.color.r = NiColor_BLACK;
        mat.color.g = NiColor_BLACK_g;
        mat.color.b = NiColor_BLACK_b;
        BSShaderProperty_SetMaterial(apLightingShaderProp, &mat, true);
        BSLightingShaderMaterialSkinTint_dtor(&mat);
    }
    else if ((f & 0x40000) > 0)
    {
        BSLightingShaderMaterialTint_BSLightingShaderMaterialHairTint_ctor mat;
        mat.tint = HairTintColor;
        BSShaderProperty_SetMaterial(apLightingShaderProp, &mat, true);
    }
    else if ((f & 0x100000000000000) > 0)
    {
        MaterialStorage mat;
        BSLightingShaderMaterialMultiLayerParallax_ctor(&mat);
        mat.layer[0] = layer[0];
        mat.layer[1] = layer[1];
        mat.layer[2] = layer[2];
        mat.layer[3] = layer[3];
        mat.parameter = fEnvironmentMappingMaskScale;
        BSShaderProperty_SetMaterial(apLightingShaderProp, &mat, true);
        BSLightingShaderMaterialMultiLayerParallax_dtor(&mat);
    }
    else
    {
        BSLightingShaderMaterial mat;
        BSShaderProperty_SetMaterial(apLightingShaderProp, &mat, true);
    }

    float a = fRefractionPower;
    if (!(a >= 0.0f))
        a = 0.0f;
    else if (!(a < 1.0f))
        a = 1.0f;
    apLightingShaderProp->pMaterial->alpha = a;

    for (uint32_t i = 0; i < pLightingFloatControllerA.size; ++i)
        NotifyListener(pLightingFloatControllerA.Get(i), apLightingShaderProp);
    for (uint32_t i = 0; i < pLightingUShortControllerA.size; ++i)
        NotifyListener(pLightingUShortControllerA.Get(i), apLightingShaderProp);
    for (uint32_t i = 0; i < pLightingColorControllerA.size; ++i)
        NotifyListener(pLightingColorControllerA.Get(i), apLightingShaderProp);

    if (bSubSurfaceLighting)
        fadeValue = fSubSurfaceRolloff;
    apLightingShaderProp->pMaterial->fade = fadeValue;
    apLightingShaderProp->pMaterial->valueb0 = fRimPower;
    apLightingShaderProp->pMaterial->valueb4 = fBackLightPower;
    *apLightingShaderProp->pEmitColor = EmittanceColor;
    apLightingShaderProp->fEmitColorScale = fEmittanceMult;
    apLightingShaderProp->pMaterial->value88 = fSmoothness;
    apLightingShaderProp->pMaterial->value90 = fFresnelPower_ShaderDataEntry;
    if (optional[0] != -1.0f)
        apLightingShaderProp->pMaterial->optional[0] = optional[0];
    if (optional[1] != -1.0f)
        apLightingShaderProp->pMaterial->optional[1] = optional[1];
    if (optional[2] != -1.0f)
        apLightingShaderProp->pMaterial->optional[2] = optional[2];
    if (optional[3] != -1.0f)
        apLightingShaderProp->pMaterial->optional[3] = optional[3];
    if (optional[4] != -1.0f)
        apLightingShaderProp->pMaterial->optional[4] = optional[4];
    if (optional[5] != -1.0f)
        apLightingShaderProp->pMaterial->optional[5] = optional[5];
    if (bWetnessControl_ScreenSpaceReflections == 1)
        apLightingShaderProp->pMaterial->flagd5 = 1;
    apLightingShaderProp->pMaterial->specularColor = SpecularColor;
    apLightingShaderProp->pMaterial->value8c = fSpecularMult;
    apLightingShaderProp->SetFloat50(fAlpha);

    LightingMaterialData* m = apLightingShaderProp->pMaterial;
    if (NiPoint2_ZERO == m->kTexCoordOffset[0].x && NiPoint2_ZERO_y == m->kTexCoordOffset[0].y
        && NiPoint2_ZERO == m->kTexCoordOffset[1].x && NiPoint2_ZERO_y == m->kTexCoordOffset[1].y
        && !(NiPoint2_ZERO == UVoffset.x && NiPoint2_ZERO_y == UVoffset.y))
        apLightingShaderProp->iLastRenderPassState = 0x7fffffff;
    apLightingShaderProp->pMaterial->kTexCoordOffset[0] = UVoffset;
    apLightingShaderProp->pMaterial->kTexCoordOffset[1] = UVoffset;
    apLightingShaderProp->pMaterial->kTexCoordScale[0] = UVScale;
    apLightingShaderProp->pMaterial->kTexCoordScale[1] = UVScale;
    apLightingShaderProp->pMaterial->valueb8 = fLookupScale;
}
}   // namespace ns_BSShaderData_SetupDataLightingShader

// @f4 0x1427bec20  bsshader/BSShaderData.cpp:488
namespace ns_BSShaderData_SetupEffectShaderProperty {
struct MaterialString {
  const void *pData;
};
extern MaterialString *BSFixedString_ctor_char(MaterialString *, const char *);
extern void BSFixedString_operator_assign(MaterialString *, const MaterialString *);
extern void BSFixedString_dtor(MaterialString *);
struct NiPoint2 {
  float x, y;
  bool operator==(const NiPoint2 &p) const { return x == p.x && y == p.y; }
  bool operator!=(const NiPoint2 &p) const { return !(*this == p); }
};
struct NiColorA {
  float r, g, b, a;
  NiColorA() {}
  NiColorA(float red, float green, float blue, float alpha)
      : r(red), g(green), b(blue), a(alpha) {}
};
struct EffectMaterial {
  char shaderHeader[12];
  NiPoint2 offset[2], scale[2];
  char materialFlags[12];
  NiColorA falloff, baseColor;
  char textureControls[0x28];
  float lightingInfluence, colorScale;
  MaterialString diffuse, grayscale, environment, environmentMask, normal;
  float environmentScale;
  unsigned char clampMode, alphaReference, alphaMode;
};
struct BSEffectShaderProperty {
  char propertyHeader[0x2c];
  unsigned int iLastRenderPassState;
  char controllers[0x28];
  EffectMaterial *pMaterial;
};
struct BSShaderTextureSet;
struct EffectTextureSetMethods {
  void (*propertyMethods[41])();
  const char *(*GetTextureFilename)(BSShaderTextureSet *, unsigned);
};
struct BSShaderTextureSet {
  EffectTextureSetMethods *methods;
};
struct EffectModifier;
struct EffectModifierMethods {
  void (*propertyMethods[43])();
  void (*SetTarget)(EffectModifier *, BSEffectShaderProperty *);
};
struct EffectModifier {
  EffectModifierMethods *methods;
};
struct EffectModifiers : BSTArrayHeapAllocator, BSTArrayBase {
  EffectModifier *operator[](unsigned int i) const {
    return static_cast<EffectModifier **>(data)[i];
  }
};
extern NiPoint2 NiPoint2_ZERO;
struct BSShaderData {
  char header[0x1c];
  float EmittanceColor_r, EmittanceColor_g, EmittanceColor_b, fEmittanceColorScale, fLightingInfluence;
  unsigned char ucEnvmapMinLOD;
  char blendSettings[0x2f];
  float fAlpha;
  char reflectionControls[0x57];
  bool bRefraction;
  float fRefractionPower;
  char effectSettings[0x50];
  EffectModifiers pEffectFloatControllerA, pEffectColorControllerA;
  char shaderSettings[0x40];
  float fEnvironmentMappingMaskScale;
  char falloffControls[0x10];
  NiColorA FalloffData;
  float falloffPower, fSoftDepth;
  NiPoint2 UVoffset, UVScale;
  char textureControls[0x14];
  BSShaderTextureSet *spTextureSet;
  unsigned char clampMode;
    void SetupEffectShaderProperty(BSEffectShaderProperty *property);
};
void BSShaderData::SetupEffectShaderProperty(BSEffectShaderProperty *pShaderProp) {
  if (spTextureSet) {
    {
      MaterialString path;
      const MaterialString *text = BSFixedString_ctor_char(
          &path,
          spTextureSet->methods->GetTextureFilename(spTextureSet, 0));
      BSFixedString_operator_assign(&pShaderProp->pMaterial->diffuse, text);
      BSFixedString_dtor(&path);
    }
    {
      MaterialString path;
      const MaterialString *text = BSFixedString_ctor_char(
          &path,
          spTextureSet->methods->GetTextureFilename(spTextureSet, 1));
      BSFixedString_operator_assign(&pShaderProp->pMaterial->grayscale, text);
      BSFixedString_dtor(&path);
    }
    {
      MaterialString path;
      const MaterialString *text = BSFixedString_ctor_char(
          &path,
          spTextureSet->methods->GetTextureFilename(spTextureSet, 2));
      BSFixedString_operator_assign(&pShaderProp->pMaterial->environment, text);
      BSFixedString_dtor(&path);
    }
    {
      MaterialString path;
      const MaterialString *text = BSFixedString_ctor_char(
          &path,
          spTextureSet->methods->GetTextureFilename(spTextureSet, 3));
      BSFixedString_operator_assign(&pShaderProp->pMaterial->normal, text);
      BSFixedString_dtor(&path);
    }
    {
      MaterialString path;
      const MaterialString *text = BSFixedString_ctor_char(
          &path,
          spTextureSet->methods->GetTextureFilename(spTextureSet, 4));
      BSFixedString_operator_assign(&pShaderProp->pMaterial->environmentMask, text);
      BSFixedString_dtor(&path);
    }
    pShaderProp->pMaterial->clampMode = clampMode;
  }
  pShaderProp->pMaterial->falloff = FalloffData;
  pShaderProp->pMaterial->baseColor = NiColorA(EmittanceColor_r, EmittanceColor_g,
                                              EmittanceColor_b, fAlpha);
  pShaderProp->pMaterial->colorScale = fEmittanceColorScale;
  pShaderProp->pMaterial->alphaReference =
      static_cast<unsigned char>(fLightingInfluence * 255.0f);
  pShaderProp->pMaterial->alphaMode = ucEnvmapMinLOD;
  pShaderProp->pMaterial->lightingInfluence = fSoftDepth;
  pShaderProp->pMaterial->environmentScale = bRefraction
                                             ? fRefractionPower
                                             : fEnvironmentMappingMaskScale;
  for (unsigned int i = 0; i < pEffectFloatControllerA.size; ++i) {
    EffectModifier *modifier = pEffectFloatControllerA[i];
    modifier->methods->SetTarget(modifier, pShaderProp);
  }
  for (unsigned int i = 0; i < pEffectColorControllerA.size; ++i) {
    EffectModifier *modifier = pEffectColorControllerA[i];
    modifier->methods->SetTarget(modifier, pShaderProp);
  }
  EffectMaterial *material = pShaderProp->pMaterial;
  const NiPoint2 &offset = this->UVoffset;
  if (material->offset[0] == NiPoint2_ZERO &&
      material->offset[1] == NiPoint2_ZERO && offset != NiPoint2_ZERO)
    pShaderProp->iLastRenderPassState = 0x7fffffff;
  pShaderProp->pMaterial->offset[0] = offset;
  pShaderProp->pMaterial->offset[1] = offset;
  pShaderProp->pMaterial->scale[0] = UVScale;
  pShaderProp->pMaterial->scale[1] = UVScale;
}
}   // namespace ns_BSShaderData_SetupEffectShaderProperty

// @f4 0x1427c4750  bsshader/BSShaderData.cpp:2597
namespace ns_BSShaderData_ApplyWetnessMaterialData {
struct BSShaderData;
struct BSLightingShaderProperty;
struct Type2_58;

struct BSShaderData
{
	char pad00[0x3c];
	float fWetnessControl_SpecScale_ShaderDataEntry;
	float fWetnessControl_SpecPowerScale_ShaderDataEntry;
	float fWetnessControl_SpecMin_ShaderDataEntry;
	float fWetnessControl_EnvMapScale_ShaderDataEntry;
	float fWetnessControl_FresnelPower_ShaderDataEntry;
	float fWetnessControl_Metalness_ShaderDataEntry;
	unsigned char bWetnessControl_ScreenSpaceReflections;
    void ApplyWetnessMaterialData(BSLightingShaderProperty* apArg1);
};

struct BSLightingShaderProperty
{
	char pad00[0x58];
	Type2_58* pMaterial;
};

struct Type2_58
{
	char pad00[0x94];
	float f94;
	float f98;
	float f9c;
	float fa0;
	float fa4;
	float fa8;
	char padac[0x29];
	unsigned char ud5;
};

void BSShaderData::ApplyWetnessMaterialData(BSLightingShaderProperty* apLightingShaderProp)
{
	float f3c2 = fWetnessControl_SpecScale_ShaderDataEntry;
	if (f3c2 != -1.0f)
	{
	apLightingShaderProp->pMaterial->f94 = f3c2;
	}
	float f402 = fWetnessControl_SpecPowerScale_ShaderDataEntry;
	if (f402 != -1.0f)
	{
	apLightingShaderProp->pMaterial->f98 = f402;
	}
	float f442 = fWetnessControl_SpecMin_ShaderDataEntry;
	if (f442 != -1.0f)
	{
	apLightingShaderProp->pMaterial->f9c = f442;
	}
	float f482 = fWetnessControl_EnvMapScale_ShaderDataEntry;
	if (f482 != -1.0f)
	{
	apLightingShaderProp->pMaterial->fa0 = f482;
	}
	float f4c2 = fWetnessControl_FresnelPower_ShaderDataEntry;
	if (f4c2 != -1.0f)
	{
	apLightingShaderProp->pMaterial->fa4 = f4c2;
	}
	float f502 = fWetnessControl_Metalness_ShaderDataEntry;
	if (f502 != -1.0f)
	{
	apLightingShaderProp->pMaterial->fa8 = f502;
	}
	if (bWetnessControl_ScreenSpaceReflections == 1)
	{
	Type2_58* p582 = apLightingShaderProp->pMaterial;
	apLightingShaderProp->pMaterial->ud5 = 1;
	}
}
}   // namespace ns_BSShaderData_ApplyWetnessMaterialData

// @f4 0x1427ca160  bsshader/shaders/BSLightingShaderProperty.h:536
// The material of a shader property (only the value set here).
struct ShaderMaterial
{
    char cData00[0x84];
    float fValue84;   // 0x84
};

// A shader property with its material at 0x58.
struct BSLightingShaderProperty
{
    char cData00[0x58];
    ShaderMaterial* pMaterial;   // 0x58
};

// The smaller and the larger of two values.
inline float Min(float a, float b) { return a < b ? a : b; }
inline float Max(float a, float b) { return a < b ? b : a; }

// Sets the material's value at 0x84, clamped to [0, 1].
void BSLightingShaderProperty_SetRefractionPower(BSLightingShaderProperty* apProperty, float afRefractionPower)
{
    apProperty->pMaterial->fValue84 = Min(Max(afRefractionPower, 0.0f), 1.0f);
}

// @f4 0x1427ca270  bsshader/shaders/BSLightingShaderProperty.h:469
namespace ns_BSLightingShaderProperty_SetWetnessControl_EnvMapScale {
// The value that means "leave the sink alone".  src: reasoned name

// The object the new value is written into.  src: reasoned name
struct FloatSink {
    char pad00[0xa0];
    float value;      // +0xa0
};

// The object that owns a value sink.  src: PDB 1.10.155 (name)
struct BSLightingShaderProperty {
    char pad00[0x58];
    FloatSink* pMaterial;  // +0x58
    void SetWetnessControl_EnvMapScale(float value);
};

// Stores the value in the sink unless it still holds the ignored value.
// src: PDB 1.10.155 (name)
void BSLightingShaderProperty::SetWetnessControl_EnvMapScale(float afWetnessControl_EnvMapScale)
{
    if (afWetnessControl_EnvMapScale == -1.0f)
        return;
    pMaterial->value = afWetnessControl_EnvMapScale;
}
}   // namespace ns_BSLightingShaderProperty_SetWetnessControl_EnvMapScale

// @f4 0x1427ca290  bsshader/shaders/BSLightingShaderProperty.h:478
namespace ns_BSLightingShaderProperty_SetWetnessControl_FresnelPower {
struct Target {
    char pad00[0xa4];
    float value;  // A4
};
struct BSLightingShaderProperty {
    char pad00[0x58];
    Target* pMaterial;  // 58
    void SetWetnessControl_FresnelPower(float value);
};

// Stores the value at +0xa4 of the target unless it is the sentinel at 0x142c4b1f0.
void BSLightingShaderProperty::SetWetnessControl_FresnelPower(float afWetnessControl_FresnelPower)
{
    if (afWetnessControl_FresnelPower != -1.0f) {
        pMaterial->value = afWetnessControl_FresnelPower;
    }
}
}   // namespace ns_BSLightingShaderProperty_SetWetnessControl_FresnelPower

// @f4 0x1427ca2b0  bsshader/shaders/BSLightingShaderProperty.h:487
namespace ns_BSLightingShaderProperty_SetWetnessControl_Metalness {
struct Inner {
    char pad[0xa8];
    float value;
};

struct BSLightingShaderProperty {
    char pad[0x58];
    Inner* pMaterial;
    void SetWetnessControl_Metalness(float v);
};


void BSLightingShaderProperty::SetWetnessControl_Metalness(float afWetnessControl_Metalness)
{
    if (afWetnessControl_Metalness != -1.0f)
        pMaterial->value = afWetnessControl_Metalness;
}
}   // namespace ns_BSLightingShaderProperty_SetWetnessControl_Metalness

// @f4 0x1427ca2f0  bsshader/shaders/BSLightingShaderProperty.h:460
namespace ns_BSLightingShaderProperty_SetWetnessControl_SpecMin {
struct Target {
    char pad00[0x9c];
    float value;  // 9C
};
struct BSLightingShaderProperty {
    char pad00[0x58];
    Target* pMaterial;  // 58
    void SetWetnessControl_SpecMin(float value);
};

// Stores the value at +0x9c of the target unless it is the sentinel at 0x142c4b1f0.
void BSLightingShaderProperty::SetWetnessControl_SpecMin(float afWetnessControl_SpecMin)
{
    if (afWetnessControl_SpecMin != -1.0f) {
        pMaterial->value = afWetnessControl_SpecMin;
    }
}
}   // namespace ns_BSLightingShaderProperty_SetWetnessControl_SpecMin

// @f4 0x1427ca310  bsshader/shaders/BSLightingShaderProperty.h:451
namespace ns_BSLightingShaderProperty_SetWetnessControl_SpecPowerScale {
struct Target {
    char pad00[0x98];
    float value;  // 98
};
struct BSLightingShaderProperty {
    char pad00[0x58];
    Target* pMaterial;  // 58
    void SetWetnessControl_SpecPowerScale(float value);
};

// Stores the value at +0x98 of the target unless it is the sentinel at 0x142c4b1f0.
void BSLightingShaderProperty::SetWetnessControl_SpecPowerScale(float afWetnessControl_SpecPowerScale)
{
    if (afWetnessControl_SpecPowerScale != -1.0f) {
        pMaterial->value = afWetnessControl_SpecPowerScale;
    }
}
}   // namespace ns_BSLightingShaderProperty_SetWetnessControl_SpecPowerScale

// @f4 0x1427ca330  bsshader/shaders/BSLightingShaderProperty.h:442
namespace ns_BSLightingShaderProperty_SetWetnessControl_SpecScale {
struct Target {
    char pad00[0x94];
    float value;  // 94
};
struct BSLightingShaderProperty {
    char pad00[0x58];
    Target* pMaterial;  // 58
    void SetWetnessControl_SpecScale(float value);
};

// Stores the value at +0x94 of the target unless it is the sentinel at 0x142c4b1f0.
void BSLightingShaderProperty::SetWetnessControl_SpecScale(float afWetnessControl_SpecScale)
{
    if (afWetnessControl_SpecScale != -1.0f) {
        pMaterial->value = afWetnessControl_SpecScale;
    }
}
}   // namespace ns_BSLightingShaderProperty_SetWetnessControl_SpecScale
