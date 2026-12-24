// Functions of bsshader/shaders/BSWaterShaderCommon in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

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
extern uint8_t string_3479[];
extern uint8_t string_3480[];
extern uint8_t string_3497[];
extern uint8_t string_3513[];
extern uint8_t string_3547[];
extern uint8_t string_3562[];
extern uint8_t string_3579[];
extern uint8_t string_3594[];
extern uint8_t string_3595[];
extern uint8_t string_3596[];
extern uint8_t string_3597[];
extern uint8_t string_3598[];
extern uint8_t string_3599[];
extern uint8_t string_3600[];
extern uint8_t string_3601[];
extern uint8_t string_3602[];
extern uint8_t string_3603[];
extern uint8_t string_3604[];
extern uint8_t string_3605[];
extern uint8_t string_3606[];
extern uint8_t string_3607[];
extern uint8_t string_3608[];
extern uint8_t string_3609[];
extern uint8_t string_3610[];
extern uint8_t string_3611[];
extern uint8_t string_3612[];
extern uint8_t string_3613[];

uint8_t * BSWaterShaderPixelConstants_GetString(uint32_t argument1)

{
  switch(argument1) {
  case 0:
    return string_3513;
  case 1:
    return string_3594;
  case 2:
    return string_3595;
  case 3:
    return string_3596;
  case 4:
    return string_3597;
  case 5:
    return string_3598;
  case 6:
    return string_3599;
  case 7:
    return string_3600;
  case 8:
    return string_3601;
  case 9:
    return string_3579;
  case 10:
    return string_3602;
  case 0xb:
    return string_3603;
  case 0xc:
    return string_3604;
  case 0xd:
    return string_3605;
  case 0xe:
    return string_3562;
  case 0xf:
    return string_3606;
  case 0x10:
    return string_3607;
  case 0x11:
    return string_3547;
  case 0x12:
    return string_3608;
  case 0x13:
    return string_3609;
  case 0x14:
    return string_3610;
  case 0x15:
    return string_3611;
  case 0x16:
    return string_3612;
  case 0x17:
    return string_3497;
  case 0x18:
    return string_3479;
  case 0x19:
    return string_3480;
  default:
    return string_3613;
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
extern "C" char string_3614[];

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
    default: return (char const*)string_3614;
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
