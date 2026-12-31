// Functions of bsshader/shaders/BSDFCompositeShaderCommon in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdio.h>
#include <stdarg.h>
#include <stdint.h>

// @f4 0x1428de770  bsshader/shaders/BSDFCompositeShaderCommon.cpp:91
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

// @f4 0x1428de7d0  bsshader/shaders/BSDFCompositeShaderCommon.cpp:122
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

// @f4 0x1428de8c0  bsshader/shaders/BSDFCompositeShaderCommon.cpp:153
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
ShaderMacro* BSDFCompositeShaderMacros_Get(uint32_t auiTechniqueID, ShaderMacro* apMacros)
{
    uint32_t uicurrentMacro = 0;

    if (auiTechniqueID & 0x1)
    {
        uicurrentMacro = 1;
        apMacros[0].Name = "TEXTURE";
        apMacros[0].Definition = "";
    }
    if (auiTechniqueID & 0x8)
    {
        apMacros[uicurrentMacro].Name = "BASE";
        apMacros[uicurrentMacro].Definition = "";
        ++uicurrentMacro;
    }
    if (auiTechniqueID & 0x10)
    {
        apMacros[uicurrentMacro].Name = "GEOMETRY";
        apMacros[uicurrentMacro].Definition = "";
        ++uicurrentMacro;
    }
    if (auiTechniqueID & 0x20)
    {
        apMacros[uicurrentMacro].Name = "ENVMAP";
        apMacros[uicurrentMacro].Definition = "";
        ++uicurrentMacro;
    }
    if (auiTechniqueID & 0x40)
    {
        apMacros[uicurrentMacro].Name = "FOG";
        apMacros[uicurrentMacro].Definition = "";
        ++uicurrentMacro;
    }
    if (auiTechniqueID & 0x800)
    {
        apMacros[uicurrentMacro].Name = "SSLR";
        apMacros[uicurrentMacro].Definition = "";
        ++uicurrentMacro;
    }
    if (auiTechniqueID & 0x80)
    {
        apMacros[uicurrentMacro].Name = "SSSSS_FIRST_PASS";
        apMacros[uicurrentMacro].Definition = "";
        ++uicurrentMacro;
    }
    if (auiTechniqueID & 0x100)
    {
        apMacros[uicurrentMacro].Name = "SSSSS_SECOND_PASS";
        apMacros[uicurrentMacro].Definition = "";
        ++uicurrentMacro;
    }
    if (auiTechniqueID & 0x10000)
    {
        apMacros[uicurrentMacro].Name = "TILED_LIGHTS";
        apMacros[uicurrentMacro].Definition = "";
        ++uicurrentMacro;
    }
    if (auiTechniqueID & 0x1000)
    {
        apMacros[uicurrentMacro].Name = "DECAL";
        apMacros[uicurrentMacro].Definition = "";
        ++uicurrentMacro;
    }
    if (auiTechniqueID & 0x2000)
    {
        apMacros[uicurrentMacro].Name = "DECALPROJ_NORMAL";
        apMacros[uicurrentMacro].Definition = "";
        ++uicurrentMacro;
    }
    if (auiTechniqueID & 0x4000)
    {
        apMacros[uicurrentMacro].Name = "DEBUG_SIMPLELIGHTING";
        apMacros[uicurrentMacro].Definition = "";
        ++uicurrentMacro;
    }
    if (auiTechniqueID & 0x20000)
    {
        apMacros[uicurrentMacro].Name = "WETNESS";
        apMacros[uicurrentMacro].Definition = "";
        ++uicurrentMacro;
    }
    if (auiTechniqueID & 0x40000)
    {
        apMacros[uicurrentMacro].Name = "PARALLAX_OCCLUSION_MAPPING";
        apMacros[uicurrentMacro].Definition = "";
        ++uicurrentMacro;
    }
    if (auiTechniqueID & 0x80000)
    {
        apMacros[uicurrentMacro].Name = "PARALLAX_OCCLUSION_MAPPING_SHADOWS";
        apMacros[uicurrentMacro].Definition = "";
        ++uicurrentMacro;
    }
    if (auiTechniqueID & 0x100000)
    {
        apMacros[uicurrentMacro].Name = "WRITE_ALPHA_MASK";
        apMacros[uicurrentMacro].Definition = "";
        ++uicurrentMacro;
    }
    if (auiTechniqueID & 0x8000)
    {
        apMacros[uicurrentMacro].Name = "UNDERWATER";
        apMacros[uicurrentMacro].Definition = "";
        ++uicurrentMacro;
    }
    if (auiTechniqueID & 0x200)
    {
        apMacros[uicurrentMacro].Name = "APPLY_AO";
        apMacros[uicurrentMacro].Definition = "";
        ++uicurrentMacro;
    }
    if (BSShaderManager_St_bDeferredRGBEmit)
    {
        apMacros[uicurrentMacro].Name = "RGBEMIT";
        apMacros[uicurrentMacro].Definition = "";
        ++uicurrentMacro;
    }
    if (BSShaderManager_St_bDeferredRGBSpec)
    {
        apMacros[uicurrentMacro].Name = "RGBSPEC";
        apMacros[uicurrentMacro].Definition = "";
        ++uicurrentMacro;
    }
    apMacros[uicurrentMacro].Name = NULL;
    apMacros[uicurrentMacro].Definition = NULL;
    return apMacros;
}

// @f4 0x1428deb50  bsshader/shaders/BSDFCompositeShaderCommon.cpp:220
uint32_t BSDFCompositeShaderMacros_GetVertexShaderID(uint32_t auiID)
{
    return auiID & 0xffe07011;
}

// @f4 0x1428deb60  bsshader/shaders/BSDFCompositeShaderCommon.cpp:247
bool DrawWorld_QTiledLighting(uint32_t flags);

uint32_t BSDFCompositeShaderMacros_GetPixelShaderID(uint32_t auiID)
{
    uint32_t result = auiID & 0xfffffbe9;
    if (DrawWorld_QTiledLighting(auiID))
        result |= 0x10000;
    else
        result &= ~0x10000;
    return result;
}
