// Functions of bsshader/shaders/BSEffectShaderCommon in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1428df120
namespace ns_BSEffectShaderVertexConstants_GetString {
extern uint8_t str_World[];
extern uint8_t str_WorldViewProj[];
extern uint8_t str_Bones[];
extern uint8_t str_EyePosition[];
extern uint8_t str_TexcoordOffset[];
extern uint8_t str_VertexAttribOffsets1[];
extern uint8_t str_VertexAttribOffsets2[];
extern uint8_t str_PreviousBones[];
extern uint8_t str_FalloffData[];
extern uint8_t str_SoftMaterialVSParams[];
extern uint8_t str_TexcoordOffsetMembrane[];
extern uint8_t str_SubTexOffset[];
extern uint8_t str_PosAdjust[];
extern uint8_t str_MatProj[];
extern uint8_t str_ScaleAdjust[];
extern uint8_t str_EnvcubeParticleOffset_RotationOffset[];
extern uint8_t str_EnvcubeCameraOffset_Alpha[];
extern uint8_t str_EnvcubeSize[];
extern uint8_t str_EnvcubeVelocity[];
extern uint8_t str_EyeCenterLeft[];
extern uint8_t str_EyeCenterRight[];
extern uint8_t str_OcclusionWorldViewProj[];
extern uint8_t str_Add_your_constant_to_BSXShaderVertexCons[];

uint8_t * BSEffectShaderVertexConstants_GetString(uint32_t argument1)

{
  switch(argument1) {
  case 0:
    return str_WorldViewProj;
  case 1:
    return str_World;
  case 2:
    return str_Bones;
  case 3:
    return str_PreviousBones;
  case 4:
    return str_EyePosition;
  case 5:
    return str_FalloffData;
  case 6:
    return str_SoftMaterialVSParams;
  case 7:
    return str_TexcoordOffset;
  case 8:
    return str_TexcoordOffsetMembrane;
  case 9:
    return str_SubTexOffset;
  case 10:
    return str_PosAdjust;
  case 0xb:
    return str_MatProj;
  case 0xc:
    return str_ScaleAdjust;
  case 0xd:
    return str_EnvcubeParticleOffset_RotationOffset;
  case 0xe:
    return str_EnvcubeCameraOffset_Alpha;
  case 0xf:
    return str_EnvcubeSize;
  case 0x10:
    return str_EnvcubeVelocity;
  case 0x11:
    return str_EyeCenterLeft;
  case 0x12:
    return str_EyeCenterRight;
  case 0x13:
    return str_VertexAttribOffsets1;
  case 0x14:
    return str_VertexAttribOffsets2;
  case 0x15:
    return str_OcclusionWorldViewProj;
  default:
    return str_Add_your_constant_to_BSXShaderVertexCons;
  }
}
}   // namespace ns_BSEffectShaderVertexConstants_GetString

// @f4 0x1428df260
namespace ns_BSEffectShaderVertexConstants_GetPerGeometryRegisterCount {
int BSEffectShaderVertexConstants_GetPerGeometryRegisterCount(uint32_t type) {
    switch (type) {
    case 0: return 4;
    case 21: return 4;
    case 4: return 1;
    case 10: return 1;
    case 12: case 13: case 14: case 15: case 16: case 17: case 18: case 19: case 20: return 1;
    case 1: return 3;
    case 11: return 3;
    default: return 0;
    }
}
}   // namespace ns_BSEffectShaderVertexConstants_GetPerGeometryRegisterCount

// @f4 0x1428df2f0
namespace ns_BSEffectShaderPixelConstants_GetString {
// src: PC_PDB_2019 0x1428df2f0
namespace BSEffectShaderPixelConstants
{
const char* GetString(unsigned int auiIndex)
{
    switch (auiIndex)
    {
    case 18:
        return "BaseColor";
    case 19:
        return "BaseColorScale";
    case 0:
        return "PropertyColor";
    case 1:
        return "AlphaTestRef";
    case 2:
        return "MembraneRimColor";
    case 3:
        return "MembraneVars";
    case 4:
        return "PLightPositionX";
    case 5:
        return "PLightPositionY";
    case 6:
        return "PLightPositionZ";
    case 7:
        return "PSpotDirX";
    case 8:
        return "PSpotDirY";
    case 9:
        return "PSpotDirZ";
    case 10:
        return "PSpotPower";
    case 11:
        return "PSpotAngle";
    case 12:
        return "PLightingRadiusInverseSquared";
    case 13:
        return "PLightColorR";
    case 14:
        return "PLightColorG";
    case 15:
        return "PLightColorB";
    case 16:
        return "DLightColor";
    case 17:
        return "CameraData";
    case 20:
        return "LightingInfluence";
    case 21:
        return "EnvmapScale";
    case 22:
        return "PipboyParams";
    case 23:
        return "UIMaskRectParams";
    case 24:
        return "UIMaskRects";
    case 25:
        return "UIMaskRectColors";
    case 26:
        return "OcclusionMapSize";
    default:
        return "Add-your-constant-to-BSXShaderPixelConstants::GetString()";
    }
}
}
}   // namespace ns_BSEffectShaderPixelConstants_GetString

// @f4 0x1428df470
namespace ns_BSEffectShaderPixelConstants_GetSize {
uint32_t BSEffectShaderPixelConstants_GetSize(uint32_t index)
{
    switch (index)
    {
    case 0:  return 1;
    case 1:  return 1;
    case 2:  return 1;
    case 3:  return 1;
    case 4:  return 1;
    case 5:  return 1;
    case 6:  return 1;
    case 7:  return 1;
    case 8:  return 1;
    case 9:  return 1;
    case 10: return 1;
    case 11: return 1;
    case 12: return 1;
    case 13: return 1;
    case 14: return 1;
    case 15: return 1;
    case 16: return 1;
    case 22: return 1;
    case 23: return 1;
    case 24: return 0x10;
    case 25: return 0x10;
    case 26: return 0;
    default: return 0;
    }
}
}   // namespace ns_BSEffectShaderPixelConstants_GetSize

// @f4 0x1428df510
namespace ns_BSEffectShaderSamplers_GetString {
extern const char str_Add_your_constant_to_BSXShaderSamplers_G[];

const char* BSEffectShaderSamplers_GetString(uint32_t index)
{
    switch (index)
    {
    case 0: return "BaseSampler";
    case 1: return "NormalSampler";
    case 2: return "NoiseSampler";
    case 3: return "DepthSampler";
    case 4: return "GrayscaleSampler";
    case 5: return "EnvmapSampler";
    case 6: return "PipboyScreenSampler";
    case 7: return "EnvmapMaskSampler";
    case 8: return "OcclusionSampler";
    default: return str_Add_your_constant_to_BSXShaderSamplers_G;
    }
}
}   // namespace ns_BSEffectShaderSamplers_GetString

// @f4 0x1428df5b0
namespace ns_BSEffectShaderMacros_Get {
struct ShaderMacro {
    const char* name;
    const char* definition;
};

ShaderMacro* BSEffectShaderMacros_Get(unsigned flags, ShaderMacro* macros)
{
    unsigned count = 0;
    if (flags & 0x1) {
        ShaderMacro& macro = macros[count++];
        macro.name = "VC";
        macro.definition = "";
    }
    if (flags & 0x2) {
        ShaderMacro& macro = macros[count++];
        macro.name = "SKINNED";
        macro.definition = "";
    }
    if (flags & 0x4) {
        ShaderMacro& macro = macros[count++];
        macro.name = "TEXTURE";
        macro.definition = "";
    }
    if (flags & 0x8) {
        ShaderMacro& macro = macros[count++];
        macro.name = "INDEXED_TEXTURE";
        macro.definition = "";
    }
    if (flags & 0x10) {
        ShaderMacro& macro = macros[count++];
        macro.name = "FALLOFF";
        macro.definition = "";
    }
    if (flags & 0x200000) {
        ShaderMacro& macro = macros[count++];
        macro.name = "RGB_FALLOFF";
        macro.definition = "";
    }
    if (flags & 0x20) {
        ShaderMacro& macro = macros[count++];
        macro.name = "ADDBLEND";
        macro.definition = "";
    }
    if (flags & 0x40) {
        ShaderMacro& macro = macros[count++];
        macro.name = "MULTBLEND";
        macro.definition = "";
    }
    if (flags & 0x80) {
        ShaderMacro& macro = macros[count++];
        macro.name = "PARTICLES";
        macro.definition = "";
    }
    if (flags & 0x100) {
        ShaderMacro& macro = macros[count++];
        macro.name = "STRIP_PARTICLES";
        macro.definition = "";
    }
    if (flags & 0x200) {
        ShaderMacro& macro = macros[count++];
        macro.name = "MEMBRANE";
        macro.definition = "";
    }
    if (flags & 0x400) {
        ShaderMacro& macro = macros[count++];
        macro.name = "LIGHTING";
        macro.definition = "";
    }
    if (flags & 0x800) {
        ShaderMacro& macro = macros[count++];
        macro.name = "PROJECTED_UV";
        macro.definition = "";
    }
    if (flags & 0x1000) {
        ShaderMacro& macro = macros[count++];
        macro.name = "SOFT";
        macro.definition = "";
    }
    if (flags & 0x2000) {
        ShaderMacro& macro = macros[count++];
        macro.name = "GRAYSCALE_TO_COLOR";
        macro.definition = "";
    }
    if (flags & 0x4000) {
        ShaderMacro& macro = macros[count++];
        macro.name = "GRAYSCALE_TO_ALPHA";
        macro.definition = "";
    }
    if (flags & 0x8000) {
        ShaderMacro& macro = macros[count++];
        macro.name = "IGNORE_TEX_ALPHA";
        macro.definition = "";
    }
    if (flags & 0x10000) {
        ShaderMacro& macro = macros[count++];
        macro.name = "MULTBLEND_DECAL";
        macro.definition = "";
    }
    if (flags & 0x20000) {
        ShaderMacro& macro = macros[count++];
        macro.name = "ALPHA_TEST";
        macro.definition = "";
    }
    if (flags & 0x40000) {
        ShaderMacro& macro = macros[count++];
        macro.name = "SKY_OBJECT";
        macro.definition = "";
    }
    if (flags & 0x80000) {
        ShaderMacro& macro = macros[count++];
        macro.name = "ENVMAP";
        macro.definition = "";
    }
    if (flags & 0x100000) {
        ShaderMacro& macro = macros[count++];
        macro.name = "PIPBOY_SCREEN";
        macro.definition = "";
    }
    if (flags & 0x400000) {
        ShaderMacro& macro = macros[count++];
        macro.name = "PARTICLE_DISTORTION";
        macro.definition = "";
    }
    if (flags & 0x800000) {
        ShaderMacro& macro = macros[count++];
        macro.name = "NORMALS";
        macro.definition = "";
    }
    if (flags & 0x1000000) {
        ShaderMacro& macro = macros[count++];
        macro.name = "ENVCUBE_RAIN";
        macro.definition = "";
    }
    if (flags & 0x2000000) {
        ShaderMacro& macro = macros[count++];
        macro.name = "ENVCUBE_SNOW";
        macro.definition = "";
    }
    if (flags & 0x4000000) {
        ShaderMacro& macro = macros[count++];
        macro.name = "EYE";
        macro.definition = "";
    }
    if (flags & 0x8000000) {
        ShaderMacro& macro = macros[count++];
        macro.name = "UI_MASK_RECTS";
        macro.definition = "";
    }
    if (flags & 0x10000000) {
        ShaderMacro& macro = macros[count++];
        macro.name = "DECAL";
        macro.definition = "";
    }
    if (flags & 0x20000000) {
        ShaderMacro& macro = macros[count++];
        macro.name = "MERGE_INSTANCED";
        macro.definition = "";
    }
    if (flags & 0x40000000) {
        ShaderMacro& macro = macros[count++];
        macro.name = "PREMULTIPLY_ALPHA";
        macro.definition = "";
    }
    macros[count].name = 0;
    macros[count].definition = 0;
    return macros;
}
}   // namespace ns_BSEffectShaderMacros_Get

// @f4 0x1428df990
namespace ns_BSEffectShaderMacros_GetVertexShaderID {
uint32_t BSEffectShaderMacros_GetVertexShaderID(uint32_t value)
{
    return value & 0xb7ff1fff;
}
}   // namespace ns_BSEffectShaderMacros_GetVertexShaderID

// @f4 0x1428df9a0
namespace ns_BSEffectShaderMacros_GetPixelShaderID {
uint32_t BSEffectShaderMacros_GetPixelShaderID(uint32_t flags)
{
    if ((flags & 0x200) == 0)
        flags &= 0xfffffffd;
    return flags & 0xdffbffff;
}
}   // namespace ns_BSEffectShaderMacros_GetPixelShaderID

// @f4 0x1428df9c0
namespace ns_BSEffectShaderMacros_GetShaderVersion {
int BSEffectShaderMacros_GetShaderVersion(void* self) { return 27; }
}   // namespace ns_BSEffectShaderMacros_GetShaderVersion
