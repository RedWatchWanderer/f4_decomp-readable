// Functions of bsshader/shaders/BSDistantTreeShaderCommon in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1428df9d0
namespace ns_BSDistantTreeShaderTechniques_GetString {
extern const char str_Add_your_constant_to_BSDistantTreeShader[];

// The name of slot index (0 "DistantTreeBlock", 1 "Depth").
const char* BSDistantTreeShaderTechniques_GetString(uint32_t index)
{
    switch (index) {
    case 0:
        return "DistantTreeBlock";
    case 1:
        return "Depth";
    }
    return str_Add_your_constant_to_BSDistantTreeShader;
}
}   // namespace ns_BSDistantTreeShaderTechniques_GetString

// @f4 0x1428dfa00
namespace ns_BSDistantTreeShaderVertexConstants_GetString {
extern const char str_Add_your_constant_to_BSDistantTreeShader_2[];

const char* BSDistantTreeShaderVertexConstants_GetString(uint32_t index)
{
    switch (index)
    {
    case 0: return "InstanceData";
    case 1: return "WorldViewProj";
    case 2: return "FogParam";
    case 3: return "FogNearColor";
    case 4: return "FogFarColor";
    case 5: return "DiffuseDir";
    case 6: return "IndexScale";
    }
    return str_Add_your_constant_to_BSDistantTreeShader_2;
}
}   // namespace ns_BSDistantTreeShaderVertexConstants_GetString

// @f4 0x1428dfa80
namespace ns_BSDistantTreeShaderVertexConstants_GetSize {
// src: reasoned name (maps a small type code to its value; unknown codes give 0)
int BSDistantTreeShaderVertexConstants_GetSize(uint32_t type)
{
    switch (type) {
    case 1:
        return 4;
    case 2:
        return 1;
    case 3:
        return 1;
    case 4:
        return 1;
    case 5:
        return 1;
    case 0:
        return 0x96;
    }
    return 0;
}
}   // namespace ns_BSDistantTreeShaderVertexConstants_GetSize

// @f4 0x1428dfad0
namespace ns_BSDistantTreeShaderPixelConstants_GetString {
extern const char str_Add_your_constant_to_BSDistantTreeShader_3[];

// The name of constant index (0 "DiffuseColor", 1 "AmbientColor").
const char* BSDistantTreeShaderPixelConstants_GetString(uint32_t index)
{
    switch (index) {
    case 0:
        return "DiffuseColor";
    case 1:
        return "AmbientColor";
    }
    return str_Add_your_constant_to_BSDistantTreeShader_3;
}
}   // namespace ns_BSDistantTreeShaderPixelConstants_GetString

// @f4 0x1428dfb00
namespace ns_BSDistantTreeShaderPixelConstants_GetSize {
// 1 for the values 0 and 1, 0 otherwise.
uint32_t BSDistantTreeShaderPixelConstants_GetSize(uint32_t value)
{
    switch (value) {
    case 0:
        return 1;
    case 1:
        return 1;
    }
    return 0;
}
}   // namespace ns_BSDistantTreeShaderPixelConstants_GetSize

// @f4 0x1428dfb20
namespace ns_BSDistantTreeShaderSamplers_GetString {
// src: an error string in the executable names BSDistantTreeShaderSamplers::GetString().
class BSDistantTreeShaderSamplers
{
public:
    static const char* GetString(uint32_t index);
};

const char* BSDistantTreeShaderSamplers::GetString(uint32_t index)
{
    switch (index)
    {
    case 0:
        return "Diffuse";
    default:
        return "Add-your-constant-to-BSDistantTreeShaderSamplers::GetString()";
    }
}
}   // namespace ns_BSDistantTreeShaderSamplers_GetString

// @f4 0x1428dfb40
namespace ns_BSDistantTreeShaderMacros_Get {
struct ShaderMacro
{
    const char* name;
    const char* value;
};

ShaderMacro* BSDistantTreeShaderMacros_Get(uint32_t mode, ShaderMacro* macros)
{
    uint32_t count = 0;
    if (mode == 1)
    {
        count = mode;
        macros[0].name = "RENDER_DEPTH";
        macros[0].value = "";
    }
    macros[count].name = 0;
    macros[count].value = 0;
    return macros;
}
}   // namespace ns_BSDistantTreeShaderMacros_Get

// @f4 0x1428dfb80
namespace ns_BSDistantTreeShaderMacros_GetVertexShaderID {
// Returns the value it was given unchanged.
int BSDistantTreeShaderMacros_GetVertexShaderID(int value)
{
    return value;
}
}   // namespace ns_BSDistantTreeShaderMacros_GetVertexShaderID

// @f4 0x1428dfb90
namespace ns_BSDistantTreeShaderMacros_GetPixelShaderID {
// Returns the value it was given unchanged.
int BSDistantTreeShaderMacros_GetPixelShaderID(int value)
{
    return value;
}
}   // namespace ns_BSDistantTreeShaderMacros_GetPixelShaderID

// @f4 0x1428dfba0
namespace ns_BSDistantTreeShaderMacros_GetShaderVersion {
int BSDistantTreeShaderMacros_GetShaderVersion(void* self) { return 7; }
}   // namespace ns_BSDistantTreeShaderMacros_GetShaderVersion
