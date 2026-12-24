// Functions of bsshader/shaders/BSWaterShaderMaterial in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <d3d11.h>
#include <DirectXMath.h>
#include "NiPoint3A.h"

// @f4 0x142889dc0
namespace ns_BSWaterShaderMaterial_ctor {
// BSWaterShaderMaterial constructor (real name from the 1.10.155 program database).
// src: PDB 1.10.155

extern "C" {
extern const unsigned char BSWaterShaderMaterial_vftable[];
void BSShaderMaterial_ctor(void* self);
void NiPlane_ctor_void(void* plane);
}

struct VftableWriter
{
    const unsigned char** slot;
    explicit VftableWriter(const unsigned char** s) : slot(s) { *slot = BSWaterShaderMaterial_vftable; }
};

struct NiColorA
{
    float r;
    float g;
    float b;
    float a;
};

struct NiPlane
{
    float nx;
    float ny;
    float nz;
    float constant;
};

struct NiPointer
{
    void* m_pObject;
};

struct BSWaterShaderMaterial
{
    const unsigned char* vftable;   // 0x00
    unsigned char pad0[0x30];       // 0x08 .. 0x37
    NiPointer spStaticReflectionMap; // 0x38
    NiPointer spNormalMap01;         // 0x40
    NiPointer spNormalMap02;         // 0x48
    NiPointer spNormalMap03;         // 0x50
    NiColorA kShallowColor;          // 0x58
    NiColorA kDeepColor;             // 0x68
    NiColorA kReflectionColor;       // 0x78
    NiColorA kUnderwaterFogColor;    // 0x88
    NiColorA kLightSiltColor;        // 0x98
    NiColorA kDarkSiltColor;         // 0xa8
    NiColorA kVarAmounts;            // 0xb8
    NiColorA kWaterParams;           // 0xc8
    NiColorA kWaterParams2;          // 0xd8
    NiColorA kWaterParams3;          // 0xe8
    NiColorA kWaterParams4;          // 0xf8
    NiColorA kNormalsScroll1;        // 0x108
    NiColorA kNormalsScroll2;        // 0x118
    NiColorA kNormalsScale;          // 0x128
    NiColorA kNormalsAmplitude;      // 0x138
    NiPlane kReflectPlane;           // 0x148
    int uwTexOffsetX;                // 0x158
    int uwTexOffsetY;                // 0x15c
    bool bUpdateConstants;           // 0x160
    bool bUseDefaultReflectionTexture; // 0x161
    bool bUseSSR;                    // 0x162
};

BSWaterShaderMaterial* BSWaterShaderMaterial_ctor(BSWaterShaderMaterial* self)
{
    BSShaderMaterial_ctor(self);
    NiPlane* plane = &self->kReflectPlane;
    VftableWriter writer(&self->vftable);
    (void)writer;

    self->kShallowColor.r = 0.0f; self->kShallowColor.g = 0.0f; self->kShallowColor.b = 0.0f; self->kShallowColor.a = 0.0f;
    self->kDeepColor.r = 0.0f; self->kDeepColor.g = 0.0f; self->kDeepColor.b = 0.0f; self->kDeepColor.a = 0.0f;
    self->kReflectionColor.r = 0.0f; self->kReflectionColor.g = 0.0f; self->kReflectionColor.b = 0.0f; self->kReflectionColor.a = 0.0f;
    self->kUnderwaterFogColor.r = 0.0f; self->kUnderwaterFogColor.g = 0.0f; self->kUnderwaterFogColor.b = 0.0f; self->kUnderwaterFogColor.a = 0.0f;
    self->kLightSiltColor.r = 0.0f; self->kLightSiltColor.g = 0.0f; self->kLightSiltColor.b = 0.0f; self->kLightSiltColor.a = 0.0f;
    self->kDarkSiltColor.r = 0.0f; self->kDarkSiltColor.g = 0.0f; self->kDarkSiltColor.b = 0.0f; self->kDarkSiltColor.a = 0.0f;
    self->kVarAmounts.r = 0.0f; self->kVarAmounts.g = 0.0f; self->kVarAmounts.b = 0.0f; self->kVarAmounts.a = 0.0f;
    self->kWaterParams.r = 0.0f; self->kWaterParams.g = 0.0f; self->kWaterParams.b = 0.0f; self->kWaterParams.a = 0.0f;
    self->kWaterParams2.r = 0.0f; self->kWaterParams2.g = 0.0f; self->kWaterParams2.b = 0.0f; self->kWaterParams2.a = 0.0f;
    self->kWaterParams3.r = 0.0f; self->kWaterParams3.g = 0.0f; self->kWaterParams3.b = 0.0f; self->kWaterParams3.a = 0.0f;
    self->kWaterParams4.r = 0.0f; self->kWaterParams4.g = 0.0f; self->kWaterParams4.b = 0.0f; self->kWaterParams4.a = 0.0f;
    self->kNormalsScroll1.r = 0.0f; self->kNormalsScroll1.g = 0.0f; self->kNormalsScroll1.b = 0.0f; self->kNormalsScroll1.a = 0.0f;
    self->kNormalsScroll2.r = 0.0f; self->kNormalsScroll2.g = 0.0f; self->kNormalsScroll2.b = 0.0f; self->kNormalsScroll2.a = 0.0f;
    self->spStaticReflectionMap.m_pObject = nullptr;
    self->spNormalMap01.m_pObject = nullptr;
    self->kNormalsScale.r = 0.0f; self->kNormalsScale.g = 0.0f; self->kNormalsScale.b = 0.0f; self->kNormalsScale.a = 0.0f;
    self->spNormalMap02.m_pObject = nullptr;
    self->kNormalsAmplitude.r = 0.0f; self->kNormalsAmplitude.g = 0.0f; self->kNormalsAmplitude.b = 0.0f; self->kNormalsAmplitude.a = 0.0f;
    self->spNormalMap03.m_pObject = nullptr;

    NiPlane_ctor_void(plane);

    self->uwTexOffsetX = 0;
    self->uwTexOffsetY = 0;
    self->bUseDefaultReflectionTexture = false;
    self->bUseSSR = true;
    return self;
}
}   // namespace ns_BSWaterShaderMaterial_ctor

// @f4 0x142889ff0
namespace ns_BSWaterShaderMaterial_CopyMembers {
struct NiTexture {
    virtual ~NiTexture();
    virtual void DeleteThis();
    long references;

    void IncRefCount() { _InterlockedIncrement(&references); }
    void DecRefCount()
    {
        unsigned newRefCount = _InterlockedDecrement(&references);
        if (newRefCount == 0)
            DeleteThis();
    }
};
struct TexturePointer {
    NiTexture* texture;
    TexturePointer& operator=(const TexturePointer& other) {
        NiTexture* previous = texture;
        NiTexture* replacement = other.texture;
        if (previous != replacement) {
            if (replacement)
                replacement->IncRefCount();
            texture = replacement;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }
};
struct WaterColor {
    float r, g, b, a;
    WaterColor& operator=(const WaterColor& other) {
        r = other.r;
        g = other.g;
        b = other.b;
        a = other.a;
        return *this;
    }
};
struct BSShaderMaterial {
    unsigned char baseState[0x38];
};
extern void BSShaderMaterial_CopyMembers(BSShaderMaterial*, const BSShaderMaterial*);
struct BSWaterShaderMaterial : BSShaderMaterial {
    TexturePointer textures[4];
    WaterColor shallow, deep, reflection, alternateShallow, refraction, specular;
    WaterColor surface, waveParameters[4], textureParameters[3], depthParameters, extraParameters;
    float parameters[2];
    unsigned char options[3];

    void CopyMembers(const BSShaderMaterial* other);
};

// src: RTTI BSWaterShaderMaterial and BSShaderMaterial virtual slot 2
void BSWaterShaderMaterial::CopyMembers(const BSShaderMaterial* other) {
    BSShaderMaterial_CopyMembers(this, other);
    const BSWaterShaderMaterial* water = static_cast<const BSWaterShaderMaterial*>(other);
    shallow = water->shallow;
    deep = water->deep;
    reflection = water->reflection;
    alternateShallow = water->alternateShallow;
    refraction = water->refraction;
    specular = water->specular;
    surface = water->surface;
    waveParameters[0] = water->waveParameters[0];
    waveParameters[1] = water->waveParameters[1];
    waveParameters[2] = water->waveParameters[2];
    waveParameters[3] = water->waveParameters[3];
    textureParameters[0] = water->textureParameters[0];
    textureParameters[1] = water->textureParameters[1];
    textureParameters[2] = water->textureParameters[2];
    depthParameters = water->depthParameters;
    extraParameters = water->extraParameters;
    parameters[0] = water->parameters[0];
    parameters[1] = water->parameters[1];
    options[0] = water->options[0];
    options[1] = water->options[1];
    textures[0] = water->textures[0];
    textures[1] = water->textures[1];
    textures[2] = water->textures[2];
    textures[3] = water->textures[3];
    options[2] = water->options[2];
}
}   // namespace ns_BSWaterShaderMaterial_CopyMembers
