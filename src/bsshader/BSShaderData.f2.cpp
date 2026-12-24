// Functions of bsshader/BSShaderData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1427be6f0
namespace ns_BSShaderData_SetupDataLightingShader {
// src: BSShaderData::ApplyMaterialData calls this method by name in ns_BSShaderData_ApplyMaterialData.
// Applies a material description to a lighting shader property: builds the matching
// lighting material type on the stack, hands it to the property, then copies the
// shared material settings (alpha, colours, texture offsets and scales).

struct NiPoint2
{
    float x;
    float y;
};

struct NiColor
{
    float r;
    float g;
    float b;
};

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
    NiPoint2 texCoordOffset[2];   // 0c
    NiPoint2 texCoordScale[2];    // 1c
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

struct BSLightingShaderPropertyM
{
    void** vtable;
    uint8_t pad08[0x24];
    uint32_t lastKey;                 // 2c
    uint64_t flags;                   // 30
    uint8_t pad38[0x20];
    LightingMaterialData* material;   // 58
    uint8_t pad60[0x58];
    NiColor* emitColor;               // b8
    uint8_t namec0[0x08];             // c0
    uint32_t valuec8;                 // c8

    void SetFloat50(float value)
    {
        typedef void (*Method)(BSLightingShaderPropertyM*, float);
        reinterpret_cast<Method*>(vtable)[50](this, value);
    }
};

static inline void NotifyListener(MaterialListener* listener, BSLightingShaderPropertyM* property)
{
    typedef void (*Method)(MaterialListener*, BSLightingShaderPropertyM*);
    reinterpret_cast<Method*>(listener->vtable)[43](listener, property);
}

struct MaterialDescription
{
    uint8_t pad000[0x0c];
    NiColor specularColor;      // 0c
    uint32_t value18;           // 18
    NiColor emitColor;          // 1c
    uint8_t pad28[0x0c];
    uint32_t value34;           // 34
    uint32_t value38;           // 38
    float optional[6];          // 3c
    uint8_t flag54;             // 54
    uint8_t pad55[0x03];
    uint8_t name[0x08];         // 58
    float value60;              // 60
    uint32_t value64;           // 64
    uint32_t value68;           // 68
    uint8_t pad6c[0x3c];
    uint8_t hasFade;            // a8
    uint8_t pada9[0x03];
    float fade;                 // ac
    uint32_t valueb0;           // b0
    uint32_t valueb4;           // b4
    uint8_t padb8[0x04];
    float alpha;                // bc
    uint8_t padc0[0x08];
    ListenerArray listenersA;   // c8
    ListenerArray listenersB;   // e0
    ListenerArray listenersC;   // f8
    uint8_t pad110[0x44];
    float layer[4];             // 154
    uint8_t pad164[0x1c];
    float parameter;            // 180
    uint8_t pad184[0x28];
    NiPoint2 texCoordOffset;    // 1ac
    NiPoint2 texCoordScale;     // 1b4
    uint8_t pad1bc[0x04];
    NiColor tintColor;          // 1c0

    void SetupDataLightingShader(BSLightingShaderPropertyM* property);
};

extern float NiColor_BLACK;
extern float NiColor_BLACK_g;
extern float NiColor_BLACK_b;
extern float NiPoint2_ZERO;
extern float NiPoint2_ZERO_y;

void BSFixedString_operator_assign_BSFixedString(void* destination, const void* source);
void BSShaderProperty_SetMaterial(BSLightingShaderPropertyM* property, void* material, bool copy) throw();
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

void MaterialDescription::SetupDataLightingShader(BSLightingShaderPropertyM* property)
{
    BSFixedString_operator_assign_BSFixedString(property->namec0, name);
    float fadeValue = 0.0f;
    uint64_t f = property->flags;
    if ((f & 0x20000) > 0)
    {
        MaterialStorage material;
        BSLightingShaderMaterialEye_ctor(&material);
        material.parameter = parameter;
        BSShaderProperty_SetMaterial(property, &material, true);
        BSLightingShaderMaterialEye_dtor(&material);
    }
    else if ((f & 0x80) > 0)
    {
        MaterialStorage material;
        BSLightingShaderMaterialEnvmap_ctor(&material);
        material.scale = parameter;
        BSShaderProperty_SetMaterial(property, &material, true);
        BSLightingShaderMaterialEnvmap_dtor(&material);
    }
    else if ((f & 0x4000000000) > 0)
    {
        MaterialStorage material;
        BSLightingShaderMaterialGlowmap_ctor(&material);
        BSShaderProperty_SetMaterial(property, &material, true);
        BSLightingShaderMaterialGlowmap_dtor(&material);
    }
    else if ((f & 0x400) > 0)
    {
        MaterialStorage material;
        BSLightingShaderMaterialFace_ctor(&material);
        BSShaderProperty_SetMaterial(property, &material, true);
        BSLightingShaderMaterialFace_dtor(&material);
    }
    else if ((f & 0x200000) > 0)
    {
        MaterialStorage material;
        BSLightingShaderMaterialSkinTint_ctor(&material);
        material.colorAlpha = 0.0f;
        material.color.r = NiColor_BLACK;
        material.color.g = NiColor_BLACK_g;
        material.color.b = NiColor_BLACK_b;
        BSShaderProperty_SetMaterial(property, &material, true);
        BSLightingShaderMaterialSkinTint_dtor(&material);
    }
    else if ((f & 0x40000) > 0)
    {
        BSLightingShaderMaterialTint_BSLightingShaderMaterialHairTint_ctor material;
        material.tint = tintColor;
        BSShaderProperty_SetMaterial(property, &material, true);
    }
    else if ((f & 0x100000000000000) > 0)
    {
        MaterialStorage material;
        BSLightingShaderMaterialMultiLayerParallax_ctor(&material);
        material.layer[0] = layer[0];
        material.layer[1] = layer[1];
        material.layer[2] = layer[2];
        material.layer[3] = layer[3];
        material.parameter = parameter;
        BSShaderProperty_SetMaterial(property, &material, true);
        BSLightingShaderMaterialMultiLayerParallax_dtor(&material);
    }
    else
    {
        BSLightingShaderMaterial material;
        BSShaderProperty_SetMaterial(property, &material, true);
    }

    float a = alpha;
    if (!(a >= 0.0f))
        a = 0.0f;
    else if (!(a < 1.0f))
        a = 1.0f;
    property->material->alpha = a;

    for (uint32_t i = 0; i < listenersA.size; ++i)
        NotifyListener(listenersA.Get(i), property);
    for (uint32_t i = 0; i < listenersB.size; ++i)
        NotifyListener(listenersB.Get(i), property);
    for (uint32_t i = 0; i < listenersC.size; ++i)
        NotifyListener(listenersC.Get(i), property);

    if (hasFade)
        fadeValue = fade;
    property->material->fade = fadeValue;
    property->material->valueb0 = valueb0;
    property->material->valueb4 = valueb4;
    *property->emitColor = emitColor;
    property->valuec8 = value64;
    property->material->value88 = value34;
    property->material->value90 = value38;
    if (optional[0] != -1.0f)
        property->material->optional[0] = optional[0];
    if (optional[1] != -1.0f)
        property->material->optional[1] = optional[1];
    if (optional[2] != -1.0f)
        property->material->optional[2] = optional[2];
    if (optional[3] != -1.0f)
        property->material->optional[3] = optional[3];
    if (optional[4] != -1.0f)
        property->material->optional[4] = optional[4];
    if (optional[5] != -1.0f)
        property->material->optional[5] = optional[5];
    if (flag54 == 1)
        property->material->flagd5 = 1;
    property->material->specularColor = specularColor;
    property->material->value8c = value18;
    property->SetFloat50(value60);

    LightingMaterialData* m = property->material;
    if (NiPoint2_ZERO == m->texCoordOffset[0].x && NiPoint2_ZERO_y == m->texCoordOffset[0].y
        && NiPoint2_ZERO == m->texCoordOffset[1].x && NiPoint2_ZERO_y == m->texCoordOffset[1].y
        && !(NiPoint2_ZERO == texCoordOffset.x && NiPoint2_ZERO_y == texCoordOffset.y))
        property->lastKey = 0x7fffffff;
    property->material->texCoordOffset[0] = texCoordOffset;
    property->material->texCoordOffset[1] = texCoordOffset;
    property->material->texCoordScale[0] = texCoordScale;
    property->material->texCoordScale[1] = texCoordScale;
    property->material->valueb8 = value68;
}
}   // namespace ns_BSShaderData_SetupDataLightingShader

// @f4 0x1427bec20
namespace ns_BSShaderData_SetupEffectShaderProperty {
struct MaterialString {
  const void *entry;
};
extern MaterialString *BSFixedString_ctor_char(MaterialString *, const char *);
extern void BSFixedString_operator_assign_BSFixedString(MaterialString *, const MaterialString *);
extern void BSFixedString_dtor(MaterialString *);
struct UVPoint {
  float u, v;
  bool operator==(const UVPoint &p) const { return u == p.u && v == p.v; }
  bool operator!=(const UVPoint &p) const { return !(*this == p); }
};
struct ShaderColor {
  float r, g, b, a;
  ShaderColor() {}
  ShaderColor(float red, float green, float blue, float alpha)
      : r(red), g(green), b(blue), a(alpha) {}
};
struct EffectMaterial {
  char shaderHeader[12];
  UVPoint offset[2], scale[2];
  char materialFlags[12];
  ShaderColor falloff, baseColor;
  char textureControls[0x28];
  float lightingInfluence, colorScale;
  MaterialString diffuse, grayscale, environment, environmentMask, normal;
  float environmentScale;
  unsigned char clampMode, alphaReference, alphaMode;
};
struct EffectProperty {
  char propertyHeader[0x2c];
  unsigned int lastRenderPass;
  char controllers[0x28];
  EffectMaterial *material;
};
struct EffectTextureSet;
struct EffectTextureSetMethods {
  void (*propertyMethods[41])();
  const char *(*texturePath)(EffectTextureSet *, unsigned);
};
struct EffectTextureSet {
  EffectTextureSetMethods *methods;
};
struct EffectModifier;
struct EffectModifierMethods {
  void (*propertyMethods[43])();
  void (*apply)(EffectModifier *, EffectProperty *);
};
struct EffectModifier {
  EffectModifierMethods *methods;
};
struct EffectModifiers : BSTArrayHeapAllocator, BSTArrayBase {
  EffectModifier *operator[](unsigned int i) const {
    return static_cast<EffectModifier **>(data)[i];
  }
};
extern UVPoint NiPoint2_ZERO;
struct EffectMaterialSettings {
  char header[0x1c];
  float red, green, blue, colorScale, alphaReference;
  unsigned char alphaMode;
  char blendSettings[0x2f];
  float alpha;
  char reflectionControls[0x57];
  bool overrideEnvironmentScale;
  float overrideScale;
  char effectSettings[0x50];
  EffectModifiers materialModifiers, propertyModifiers;
  char shaderSettings[0x40];
  float environmentScale;
  char falloffControls[0x10];
  ShaderColor falloff;
  float falloffPower, lightingInfluence;
  UVPoint offset, scale;
  char textureControls[0x14];
  EffectTextureSet *textures;
  unsigned char clampMode;
};
void BSShaderData_SetupEffectShaderProperty(EffectMaterialSettings *settings, EffectProperty *property) {
  if (settings->textures) {
    {
      MaterialString path;
      const MaterialString *text = BSFixedString_ctor_char(
          &path,
          settings->textures->methods->texturePath(settings->textures, 0));
      BSFixedString_operator_assign_BSFixedString(&property->material->diffuse, text);
      BSFixedString_dtor(&path);
    }
    {
      MaterialString path;
      const MaterialString *text = BSFixedString_ctor_char(
          &path,
          settings->textures->methods->texturePath(settings->textures, 1));
      BSFixedString_operator_assign_BSFixedString(&property->material->grayscale, text);
      BSFixedString_dtor(&path);
    }
    {
      MaterialString path;
      const MaterialString *text = BSFixedString_ctor_char(
          &path,
          settings->textures->methods->texturePath(settings->textures, 2));
      BSFixedString_operator_assign_BSFixedString(&property->material->environment, text);
      BSFixedString_dtor(&path);
    }
    {
      MaterialString path;
      const MaterialString *text = BSFixedString_ctor_char(
          &path,
          settings->textures->methods->texturePath(settings->textures, 3));
      BSFixedString_operator_assign_BSFixedString(&property->material->normal, text);
      BSFixedString_dtor(&path);
    }
    {
      MaterialString path;
      const MaterialString *text = BSFixedString_ctor_char(
          &path,
          settings->textures->methods->texturePath(settings->textures, 4));
      BSFixedString_operator_assign_BSFixedString(&property->material->environmentMask, text);
      BSFixedString_dtor(&path);
    }
    property->material->clampMode = settings->clampMode;
  }
  property->material->falloff = settings->falloff;
  property->material->baseColor = ShaderColor(settings->red, settings->green,
                                              settings->blue, settings->alpha);
  property->material->colorScale = settings->colorScale;
  property->material->alphaReference =
      static_cast<unsigned char>(settings->alphaReference * 255.0f);
  property->material->alphaMode = settings->alphaMode;
  property->material->lightingInfluence = settings->lightingInfluence;
  property->material->environmentScale = settings->overrideEnvironmentScale
                                             ? settings->overrideScale
                                             : settings->environmentScale;
  for (unsigned int i = 0; i < settings->materialModifiers.size; ++i) {
    EffectModifier *modifier = settings->materialModifiers[i];
    modifier->methods->apply(modifier, property);
  }
  for (unsigned int i = 0; i < settings->propertyModifiers.size; ++i) {
    EffectModifier *modifier = settings->propertyModifiers[i];
    modifier->methods->apply(modifier, property);
  }
  EffectMaterial *material = property->material;
  const UVPoint &offset = settings->offset;
  if (material->offset[0] == NiPoint2_ZERO &&
      material->offset[1] == NiPoint2_ZERO && offset != NiPoint2_ZERO)
    property->lastRenderPass = 0x7fffffff;
  property->material->offset[0] = offset;
  property->material->offset[1] = offset;
  property->material->scale[0] = settings->scale;
  property->material->scale[1] = settings->scale;
}
}   // namespace ns_BSShaderData_SetupEffectShaderProperty

// @f4 0x1427c4750
namespace ns_BSShaderData_ApplyWetnessMaterialData {
struct Object;
struct Arg1;
struct Type2_58;

struct Object
{
	char pad00[0x3c];
	float f3c;
	float f40;
	float f44;
	float f48;
	float f4c;
	float f50;
	unsigned char u54;
};

struct Arg1
{
	char pad00[0x58];
	Type2_58* p58;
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

void BSShaderData_ApplyWetnessMaterialData(Object* apThis, Arg1* apArg1)
{
	float v0 = apThis->f3c;
	if (v0 != -1.0f)
	{
	apArg1->p58->f94 = v0;
	}
	float v1 = apThis->f40;
	if (v1 != -1.0f)
	{
	apArg1->p58->f98 = v1;
	}
	float v2 = apThis->f44;
	if (v2 != -1.0f)
	{
	apArg1->p58->f9c = v2;
	}
	float v3 = apThis->f48;
	if (v3 != -1.0f)
	{
	apArg1->p58->fa0 = v3;
	}
	float v4 = apThis->f4c;
	if (v4 != -1.0f)
	{
	apArg1->p58->fa4 = v4;
	}
	float v5 = apThis->f50;
	if (v5 != -1.0f)
	{
	apArg1->p58->fa8 = v5;
	}
	if (apThis->u54 == 1)
	{
	Type2_58* v6 = (Type2_58*)apArg1->p58;
	apArg1->p58->ud5 = 1;
	}
}
}   // namespace ns_BSShaderData_ApplyWetnessMaterialData

// @f4 0x1427ca160
namespace ns_BSLightingShaderProperty_SetRefractionPower {
// The material of a shader property (only the value set here).
struct ShaderMaterial
{
    char cData00[0x84];
    float fValue84;   // 0x84
};

// A shader property with its material at 0x58.
struct ShaderProperty
{
    char cData00[0x58];
    ShaderMaterial* pMaterial;   // 0x58
};

// The smaller and the larger of two values.
inline float Min(float a, float b) { return a < b ? a : b; }
inline float Max(float a, float b) { return a < b ? b : a; }

// Sets the material's value at 0x84, clamped to [0, 1].
void BSLightingShaderProperty_SetRefractionPower(ShaderProperty* apProperty, float afValue)
{
    apProperty->pMaterial->fValue84 = Min(Max(afValue, 0.0f), 1.0f);
}
}   // namespace ns_BSLightingShaderProperty_SetRefractionPower

// @f4 0x1427ca270
namespace ns_BSLightingShaderProperty_SetWetnessControl_EnvMapScale {
// The value that means "leave the sink alone".  src: reasoned name
extern "C" float real_bf800000;

// The object the new value is written into.  src: reasoned name
struct FloatSink {
    char pad00[0xa0];
    float value;      // +0xa0
};

// The object that owns a value sink.  src: reasoned name
struct SinkOwner {
    char pad00[0x58];
    FloatSink* sink;  // +0x58
};

// Stores the value in the sink unless it still holds the ignored value.
// src: reasoned name
void BSLightingShaderProperty_SetWetnessControl_EnvMapScale(SinkOwner* self, float value)
{
    if (value == real_bf800000)
        return;
    self->sink->value = value;
}
}   // namespace ns_BSLightingShaderProperty_SetWetnessControl_EnvMapScale

// @f4 0x1427ca290
namespace ns_BSLightingShaderProperty_SetWetnessControl_FresnelPower {
extern float real_bf800000;
struct Target {
    char pad00[0xa4];
    float value;  // A4
};
struct Object {
    char pad00[0x58];
    Target* target;  // 58
};

// Stores the value at +0xa4 of the target unless it is the sentinel at 0x142c4b1f0.
void BSLightingShaderProperty_SetWetnessControl_FresnelPower(Object* object, float value)
{
    if (value != real_bf800000) {
        object->target->value = value;
    }
}
}   // namespace ns_BSLightingShaderProperty_SetWetnessControl_FresnelPower

// @f4 0x1427ca2b0
namespace ns_BSLightingShaderProperty_SetWetnessControl_Metalness {
struct Inner {
    char pad[0xa8];
    float value;
};

struct Outer {
    char pad[0x58];
    Inner* inner;
};

extern float real_bf800000;

void BSLightingShaderProperty_SetWetnessControl_Metalness(Outer* self, float v)
{
    if (v != real_bf800000)
        self->inner->value = v;
}
}   // namespace ns_BSLightingShaderProperty_SetWetnessControl_Metalness

// @f4 0x1427ca2f0
namespace ns_BSLightingShaderProperty_SetWetnessControl_SpecMin {
extern float real_bf800000;
struct Target {
    char pad00[0x9c];
    float value;  // 9C
};
struct Object {
    char pad00[0x58];
    Target* target;  // 58
};

// Stores the value at +0x9c of the target unless it is the sentinel at 0x142c4b1f0.
void BSLightingShaderProperty_SetWetnessControl_SpecMin(Object* object, float value)
{
    if (value != real_bf800000) {
        object->target->value = value;
    }
}
}   // namespace ns_BSLightingShaderProperty_SetWetnessControl_SpecMin

// @f4 0x1427ca310
namespace ns_BSLightingShaderProperty_SetWetnessControl_SpecPowerScale {
extern float real_bf800000;
struct Target {
    char pad00[0x98];
    float value;  // 98
};
struct Object {
    char pad00[0x58];
    Target* target;  // 58
};

// Stores the value at +0x98 of the target unless it is the sentinel at 0x142c4b1f0.
void BSLightingShaderProperty_SetWetnessControl_SpecPowerScale(Object* object, float value)
{
    if (value != real_bf800000) {
        object->target->value = value;
    }
}
}   // namespace ns_BSLightingShaderProperty_SetWetnessControl_SpecPowerScale

// @f4 0x1427ca330
namespace ns_BSLightingShaderProperty_SetWetnessControl_SpecScale {
extern float real_bf800000;
struct Target {
    char pad00[0x94];
    float value;  // 94
};
struct Object {
    char pad00[0x58];
    Target* target;  // 58
};

// Stores the value at +0x94 of the target unless it is the sentinel at 0x142c4b1f0.
void BSLightingShaderProperty_SetWetnessControl_SpecScale(Object* object, float value)
{
    if (value != real_bf800000) {
        object->target->value = value;
    }
}
}   // namespace ns_BSLightingShaderProperty_SetWetnessControl_SpecScale
