// Functions of bsshader/shaders/BSDFCompositeShaderCommon in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdio.h>
#include <stdarg.h>
#include <stdint.h>

// @f4 0x1428de770
// src: PC_PDB_2019 0x1428de770 (BSDFCompositeShaderPixelConstants::GetSize)
//
// A namespace-scope function (the mangled name is
// ?GetSize@BSDFCompositeShaderPixelConstants@@YAIII@Z — namespace, not class).
// The cases are written as separate `return 1;` statements: that is what keeps
// cl's dense-switch jump table (13 identical entries into one block), while a
// grouped `case 0: … case 12:` falls to a `cmp/setbe` range test.
namespace BSDFCompositeShaderPixelConstants {

unsigned int GetSize(unsigned int auiIndex, unsigned int auiTechnique)
{
    switch (auiIndex)
    {
    case 0: return 1;
    case 1: return 1;
    case 2: return 1;
    case 3: return 1;
    case 4: return 1;
    case 5: return 1;
    case 6: return 1;
    case 7: return 1;
    case 8: return 1;
    case 9: return 1;
    case 10: return 1;
    case 11: return 1;
    case 12: return 1;
    default: return 0;
    }
}

}

// @f4 0x1428de7d0
extern uint8_t str_DepthSampler[];
extern uint8_t str_NormalSampler[];
extern uint8_t str_BaseSampler[];
extern uint8_t str_DiffuseAlbedoSpecPowSampler[];
extern uint8_t str_AmbientMatIDSampler[];
extern uint8_t str_Add_your_constant_to_BSDFLightShaderSamp[];
extern uint8_t str_SSREnvSampler[];
extern uint8_t str_EmitSampler[];
extern uint8_t str_LightSampler[];
extern uint8_t str_SpecSampler[];
extern uint8_t str_EnvmapSampler[];
extern uint8_t str_MainCopySampler[];
extern uint8_t str_DecalNormalSampler[];
extern uint8_t str_DecalSpecSampler[];
extern uint8_t str_SSRSampler[];
extern uint8_t str_SSRBlendSampler[];

uint8_t * BSDFCompositeShaderSamplers_GetString(uint32_t auiIndex)

{
  switch(auiIndex) {
  case 0:
    return str_DiffuseAlbedoSpecPowSampler;
  case 1:
    return str_NormalSampler;
  case 2:
    return str_SSREnvSampler;
  case 3:
    return str_AmbientMatIDSampler;
  case 4:
    return str_EmitSampler;
  case 5:
    return str_LightSampler;
  case 6:
    return str_SpecSampler;
  case 7:
    return str_DepthSampler;
  case 8:
    return str_EnvmapSampler;
  case 9:
    return str_BaseSampler;
  case 10:
    return str_MainCopySampler;
  case 0xb:
    return str_DecalNormalSampler;
  case 0xc:
    return str_DecalSpecSampler;
  case 0xd:
    return str_SSRSampler;
  case 0xe:
    return str_SSRBlendSampler;
  default:
    return str_Add_your_constant_to_BSDFLightShaderSamp;
  }
}

// @f4 0x1428de8c0
// One preprocessor define handed to the shader compiler: a name and its value, the list ending with an
// all-null entry.
struct ShaderMacro
{
    const char* Name;        // 0x00
    const char* Definition;  // 0x08
};

extern bool BSShaderManager_St_bDeferredRGBEmit;   // emissive output goes to its own render target
extern bool BSShaderManager_St_bDeferredRGBSpec;   // specular output goes to its own render target

// Fills the define list for a deferred lighting shader technique from its flag bits and the output settings, and returns the list.
ShaderMacro* BSDFCompositeShaderMacros_Get(uint32_t technique, ShaderMacro* defines)
{
    uint32_t count = 0;

    if (technique & 0x1)
    {
        count = 1;
        defines[0].Name = "TEXTURE";
        defines[0].Definition = "";
    }
    if (technique & 0x8)
    {
        defines[count].Name = "BASE";
        defines[count].Definition = "";
        ++count;
    }
    if (technique & 0x10)
    {
        defines[count].Name = "GEOMETRY";
        defines[count].Definition = "";
        ++count;
    }
    if (technique & 0x20)
    {
        defines[count].Name = "ENVMAP";
        defines[count].Definition = "";
        ++count;
    }
    if (technique & 0x40)
    {
        defines[count].Name = "FOG";
        defines[count].Definition = "";
        ++count;
    }
    if (technique & 0x800)
    {
        defines[count].Name = "SSLR";
        defines[count].Definition = "";
        ++count;
    }
    if (technique & 0x80)
    {
        defines[count].Name = "SSSSS_FIRST_PASS";
        defines[count].Definition = "";
        ++count;
    }
    if (technique & 0x100)
    {
        defines[count].Name = "SSSSS_SECOND_PASS";
        defines[count].Definition = "";
        ++count;
    }
    if (technique & 0x10000)
    {
        defines[count].Name = "TILED_LIGHTS";
        defines[count].Definition = "";
        ++count;
    }
    if (technique & 0x1000)
    {
        defines[count].Name = "DECAL";
        defines[count].Definition = "";
        ++count;
    }
    if (technique & 0x2000)
    {
        defines[count].Name = "DECALPROJ_NORMAL";
        defines[count].Definition = "";
        ++count;
    }
    if (technique & 0x4000)
    {
        defines[count].Name = "DEBUG_SIMPLELIGHTING";
        defines[count].Definition = "";
        ++count;
    }
    if (technique & 0x20000)
    {
        defines[count].Name = "WETNESS";
        defines[count].Definition = "";
        ++count;
    }
    if (technique & 0x40000)
    {
        defines[count].Name = "PARALLAX_OCCLUSION_MAPPING";
        defines[count].Definition = "";
        ++count;
    }
    if (technique & 0x80000)
    {
        defines[count].Name = "PARALLAX_OCCLUSION_MAPPING_SHADOWS";
        defines[count].Definition = "";
        ++count;
    }
    if (technique & 0x100000)
    {
        defines[count].Name = "WRITE_ALPHA_MASK";
        defines[count].Definition = "";
        ++count;
    }
    if (technique & 0x8000)
    {
        defines[count].Name = "UNDERWATER";
        defines[count].Definition = "";
        ++count;
    }
    if (technique & 0x200)
    {
        defines[count].Name = "APPLY_AO";
        defines[count].Definition = "";
        ++count;
    }
    if (BSShaderManager_St_bDeferredRGBEmit)
    {
        defines[count].Name = "RGBEMIT";
        defines[count].Definition = "";
        ++count;
    }
    if (BSShaderManager_St_bDeferredRGBSpec)
    {
        defines[count].Name = "RGBSPEC";
        defines[count].Definition = "";
        ++count;
    }
    defines[count].Name = NULL;
    defines[count].Definition = NULL;
    return defines;
}

// @f4 0x1428deb50
uint32_t BSDFCompositeShaderMacros_GetVertexShaderID(uint32_t value)
{
    return value & 0xffe07011;
}

// @f4 0x1428deb60
bool DrawWorld_QTiledLighting(uint32_t flags);

uint32_t BSDFCompositeShaderMacros_GetPixelShaderID(uint32_t flags)
{
    uint32_t result = flags & 0xfffffbe9;
    if (DrawWorld_QTiledLighting(flags))
        result |= 0x10000;
    else
        result &= ~0x10000;
    return result;
}
