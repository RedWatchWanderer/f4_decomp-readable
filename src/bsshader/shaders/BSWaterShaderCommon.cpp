// Functions of bsshader/shaders/BSWaterShaderCommon in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include "MemoryManager.h"
#include <stdlib.h>

// @f4 0x1428dfbb0
namespace ns_BSWaterShaderVertexConstants_GetString {
// Returns the name of a water shader vertex constant by index.  src: a string in the executable (the default case
// names the function)

namespace BSWaterShaderVertexConstants
{
	const char* GetString(uint32_t a_index)
	{
		switch (a_index) {
		case 0:
			return "WorldViewProj";
		case 1:
			return "World";
		case 2:
			return "QPosAdjust";
		case 3:
			return "ObjectUV";
		case 4:
			return "NormalsScroll0";
		case 5:
			return "NormalsScroll1";
		case 6:
			return "NormalsScale";
		case 7:
			return "ClipVolume";
		default:
			return "Add-your-constant-to-BSWaterShaderVertexConstants::GetString()";
		}
	}
}
}   // namespace ns_BSWaterShaderVertexConstants_GetString

// @f4 0x1428dfc40
namespace ns_BSWaterShaderVertexConstants_GetPerGeometryRegisterCount {
int BSWaterShaderVertexConstants_GetPerGeometryRegisterCount(unsigned int code)
{
    switch (code)
    {
    case 0:
        return 4;
    case 1:
        return 3;
    case 2:
        return 1;
    case 3:
        return 1;
    case 4:
        return 1;
    case 5:
        return 1;
    case 6:
        return 1;
    case 7:
        return 1;
    default:
        return 0;
    }
}
}   // namespace ns_BSWaterShaderVertexConstants_GetPerGeometryRegisterCount

// @f4 0x1428dfca0
namespace ns_BSWaterShaderPixelConstants_GetString {
extern uint8_t str_SSLRParams0[];
extern uint8_t str_SSLRParams1[];
extern uint8_t str_VPOSOffset[];
extern uint8_t str_TextureProj[];
extern uint8_t str_LightColor[];
extern uint8_t str_SunColor[];
extern uint8_t str_PosAdjust[];
extern uint8_t str_ShallowColor[];
extern uint8_t str_DeepColor[];
extern uint8_t str_WorldSpaceDeepColor[];
extern uint8_t str_HorizonSkyColor[];
extern uint8_t str_LowerSkyColor[];
extern uint8_t str_UpperSkyColor[];
extern uint8_t str_LightSiltColor[];
extern uint8_t str_DarkSiltColor[];
extern uint8_t str_ReflectPlane[];
extern uint8_t str_ProjData[];
extern uint8_t str_VarAmounts[];
extern uint8_t str_SunDir[];
extern uint8_t str_NumLights[];
extern uint8_t str_LightPos[];
extern uint8_t str_WaterParams[];
extern uint8_t str_WaterParams2[];
extern uint8_t str_WaterParams3[];
extern uint8_t str_WaterParams4[];
extern uint8_t str_NormalsAmplitude[];
extern uint8_t str_Add_your_constant_to_BSWaterShaderPixelC[];

uint8_t * BSWaterShaderPixelConstants_GetString(uint32_t argument1)

{
  switch(argument1) {
  case 0:
    return str_TextureProj;
  case 1:
    return str_ShallowColor;
  case 2:
    return str_DeepColor;
  case 3:
    return str_WorldSpaceDeepColor;
  case 4:
    return str_HorizonSkyColor;
  case 5:
    return str_LowerSkyColor;
  case 6:
    return str_UpperSkyColor;
  case 7:
    return str_LightSiltColor;
  case 8:
    return str_DarkSiltColor;
  case 9:
    return str_PosAdjust;
  case 10:
    return str_ReflectPlane;
  case 0xb:
    return str_ProjData;
  case 0xc:
    return str_VarAmounts;
  case 0xd:
    return str_SunDir;
  case 0xe:
    return str_SunColor;
  case 0xf:
    return str_NumLights;
  case 0x10:
    return str_LightPos;
  case 0x11:
    return str_LightColor;
  case 0x12:
    return str_WaterParams;
  case 0x13:
    return str_WaterParams2;
  case 0x14:
    return str_WaterParams3;
  case 0x15:
    return str_WaterParams4;
  case 0x16:
    return str_NormalsAmplitude;
  case 0x17:
    return str_VPOSOffset;
  case 0x18:
    return str_SSLRParams0;
  case 0x19:
    return str_SSLRParams1;
  default:
    return str_Add_your_constant_to_BSWaterShaderPixelC;
  }
}
}   // namespace ns_BSWaterShaderPixelConstants_GetString

// @f4 0x1428dfe10
namespace ns_BSWaterShaderPixelConstants_GetSize {
// BSWaterShaderPixelConstants_GetSize (src: reasoned from jump-table dispatch in the executable).
// Returns a small category code for an unsigned selector.
int BSWaterShaderPixelConstants_GetSize(unsigned int x)
{
    switch (x)
    {
    case 0:  return 4;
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
    case 16: return 8;
    case 17: return 8;
    case 18: return 1;
    case 19: return 1;
    case 20: return 1;
    case 21: return 1;
    case 22: return 1;
    case 23: return 1;
    case 24: return 1;
    case 25: return 1;
    default: return 0;
    }
}
}   // namespace ns_BSWaterShaderPixelConstants_GetSize

// @f4 0x1428dfeb0
namespace ns_BSWaterShaderSamplers_GetString {
extern "C" char str_Add_your_constant_to_BSWaterShaderSample[];

// BSWaterShaderSamplers_GetString (src: reasoned from the sampler-name jump table in the executable).
char const* BSWaterShaderSamplers_GetString(unsigned int x)
{
    switch (x)
    {
    case 0:  return "ReflectionSampler";
    case 1:  return "RefractionSampler";
    case 2:  return "DisplacementSampler";
    case 3:  return "CubeMapSampler";
    case 4:  return "Normals01Sampler";
    case 5:  return "Normals02Sampler";
    case 6:  return "Normals03Sampler";
    case 7:  return "DepthSampler";
    case 8:  return "HalfResDepthSampler";
    case 9:  return "SSRSampler";
    case 10: return "SSRBlendSampler";
    case 11: return "MaterialIdSampler";
    default: return (char const*)str_Add_your_constant_to_BSWaterShaderSample;
    }
}
}   // namespace ns_BSWaterShaderSamplers_GetString

// @f4 0x1428dff70
namespace ns_BSWaterShaderMacros_Get {
struct ShaderMacro {
    const char* name;
    const char* definition;
};

extern const char* pnumSpecularLights[];

ShaderMacro* BSWaterShaderMacros_Get(unsigned flags, ShaderMacro* macros)
{
    unsigned count = 0;
    {
        ShaderMacro& macro = macros[count++];
        macro.name = "WATER";
        macro.definition = "";
    }
    if (flags & 0x1) {
        ShaderMacro& macro = macros[count++];
        macro.name = "VC";
        macro.definition = "";
    }
    if (flags & 0x2) {
        ShaderMacro& macro = macros[count++];
        macro.name = "NORMAL_TEXCOORD";
        macro.definition = "";
    }
    if (flags & 0x4) {
        ShaderMacro& macro = macros[count++];
        macro.name = "REFLECTIONS";
        macro.definition = "";
    }
    if (flags & 0x8) {
        ShaderMacro& macro = macros[count++];
        macro.name = "REFRACTIONS";
        macro.definition = "";
    }
    if (flags & 0x10) {
        ShaderMacro& macro = macros[count++];
        macro.name = "DEPTH";
        macro.definition = "";
    }
    if (flags & 0x40) {
        ShaderMacro& macro = macros[count++];
        macro.name = "WADING";
        macro.definition = "";
    }
    if (flags & 0x20) {
        ShaderMacro& macro = macros[count++];
        macro.name = "INTERIOR";
        macro.definition = "";
    }
    if (flags & 0x80) {
        ShaderMacro& macro = macros[count++];
        macro.name = "VERTEX_ALPHA_DEPTH";
        macro.definition = "";
    }
    if (flags & 0x100) {
        ShaderMacro& macro = macros[count++];
        macro.name = "CUBEMAP";
        macro.definition = "";
    }
    if (flags & 0x200) {
        ShaderMacro& macro = macros[count++];
        macro.name = "SSLR";
        macro.definition = "";
    }
    if (flags & 0x400) {
        ShaderMacro& macro = macros[count++];
        macro.name = "CLIP_VOLUME";
        macro.definition = "";
    }
    if (flags & 0x1000) {
        ShaderMacro& macro = macros[count++];
        macro.name = "UNDERWATER";
        macro.definition = "";
    }

    unsigned technique = (flags >> 13) & 15;
    switch (technique) {
    case 8: {
        ShaderMacro& macro = macros[count++];
        macro.name = "LOD";
        macro.definition = "";
        break;
    }
    case 9: {
        ShaderMacro& macro = macros[count++];
        macro.name = "STENCIL";
        macro.definition = "";
        break;
    }
    case 10: {
        ShaderMacro& macro = macros[count++];
        macro.name = "STENCIL_DISPLACEMENT";
        macro.definition = "";
        break;
    }
    case 11: {
        ShaderMacro& macro = macros[count++];
        macro.name = "SIMPLE";
        macro.definition = "";
        break;
    }
    case 12: {
        ShaderMacro& macro = macros[count++];
        macro.name = "FOG";
        macro.definition = "";
        break;
    }
    }

    unsigned lightCount = technique < 8 ? technique : 0;
    if (lightCount) {
        ShaderMacro& specular = macros[count++];
        ShaderMacro& lights = macros[count++];
        specular.name = "SPECULAR";
        specular.definition = "";
        const char* lightCountText = pnumSpecularLights[lightCount];
        lights.name = "NUM_SPECULAR_LIGHTS";
        lights.definition = lightCountText;
    }
    macros[count].name = 0;
    macros[count].definition = 0;
    return macros;
}
}   // namespace ns_BSWaterShaderMacros_Get

// @f4 0x1428e01c0
namespace ns_BSWaterShaderMacros_GetVertexShaderID {
// Returns argument 1 unchanged.
int BSWaterShaderMacros_GetVertexShaderID(int value) { return value; }
}   // namespace ns_BSWaterShaderMacros_GetVertexShaderID

// @f4 0x1428e01d0
namespace ns_BSWaterShaderMacros_GetPixelShaderID {
// Keeps only the 4-bit field at bit 13 when it is 9 or 10; other values pass unchanged.
uint32_t BSWaterShaderMacros_GetPixelShaderID(uint32_t flags)
{
    uint32_t field = (flags >> 13) & 0xF;
    if (field - 9 <= 1) {
        return field << 13;
    }
    return flags;
}
}   // namespace ns_BSWaterShaderMacros_GetPixelShaderID

// @f4 0x1428e01f0
namespace ns_BSWaterShaderMacros_GetShaderVersion {
int BSWaterShaderMacros_GetShaderVersion(void* self) { return 26; }
}   // namespace ns_BSWaterShaderMacros_GetShaderVersion
