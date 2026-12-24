// Functions of bsshader/shaders/BSEffectShaderCommon in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1428df120
namespace ns_BSEffectShaderVertexConstants_GetString {
extern uint8_t string_749[];
extern uint8_t string_3495[];
extern uint8_t string_3510[];
extern uint8_t string_3511[];
extern uint8_t string_3512[];
extern uint8_t string_3559[];
extern uint8_t string_3560[];
extern uint8_t string_3561[];
extern uint8_t string_3575[];
extern uint8_t string_3576[];
extern uint8_t string_3577[];
extern uint8_t string_3578[];
extern uint8_t string_3579[];
extern uint8_t string_3580[];
extern uint8_t string_3581[];
extern uint8_t string_3582[];
extern uint8_t string_3583[];
extern uint8_t string_3584[];
extern uint8_t string_3585[];
extern uint8_t string_3586[];
extern uint8_t string_3587[];
extern uint8_t string_3588[];
extern uint8_t string_3589[];

uint8_t * BSEffectShaderVertexConstants_GetString(uint32_t argument1)

{
  switch(argument1) {
  case 0:
    return string_3495;
  case 1:
    return string_749;
  case 2:
    return string_3510;
  case 3:
    return string_3561;
  case 4:
    return string_3511;
  case 5:
    return string_3575;
  case 6:
    return string_3576;
  case 7:
    return string_3512;
  case 8:
    return string_3577;
  case 9:
    return string_3578;
  case 10:
    return string_3579;
  case 0xb:
    return string_3580;
  case 0xc:
    return string_3581;
  case 0xd:
    return string_3582;
  case 0xe:
    return string_3583;
  case 0xf:
    return string_3584;
  case 0x10:
    return string_3585;
  case 0x11:
    return string_3586;
  case 0x12:
    return string_3587;
  case 0x13:
    return string_3559;
  case 0x14:
    return string_3560;
  case 0x15:
    return string_3588;
  default:
    return string_3589;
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
extern const char string_3590[];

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
    default: return string_3590;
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
