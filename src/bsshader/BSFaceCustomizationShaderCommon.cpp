// Functions of bsshader/BSFaceCustomizationShaderCommon in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdio.h>
#include <stdarg.h>
#include <stdint.h>

// @f4 0x1428defc0
namespace ns_BSFaceCustomizationShaderVertexConstants_GetString {
extern const char string_3573[];

// The name of constant index (0 "World", 1 "QuadTransform").
const char* BSFaceCustomizationShaderVertexConstants_GetString(uint32_t index)
{
    switch (index) {
    case 0:
        return "World";
    case 1:
        return "QuadTransform";
    }
    return string_3573;
}
}   // namespace ns_BSFaceCustomizationShaderVertexConstants_GetString

// @f4 0x1428deff0
namespace ns_BSFaceCustomizationShaderVertexConstants_GetSize {
// 4 for 0, 1 for 1, 0 otherwise.
uint32_t BSFaceCustomizationShaderVertexConstants_GetSize(uint32_t value)
{
    switch (value) {
    case 0:
        return 4;
    case 1:
        return 1;
    }
    return 0;
}
}   // namespace ns_BSFaceCustomizationShaderVertexConstants_GetSize

// @f4 0x1428df010
namespace ns_BSFaceCustomizationShaderPixelConstants_GetString {
extern const char string_3548[];

const char* BSFaceCustomizationShaderPixelConstants_GetString(uint32_t index)
{
    switch (index) {
    case 0:
        return "Params";
    case 1:
        return "TextureFlags";
    case 2:
        return "TintColors";
    case 3:
        return "BlendMult";
    case 4:
        return "MapIndex";
    default:
        return string_3548;
    }
}
}   // namespace ns_BSFaceCustomizationShaderPixelConstants_GetString

// @f4 0x1428df060
namespace ns_BSFaceCustomizationShaderPixelConstants_GetSize {
int BSFaceCustomizationShaderPixelConstants_GetSize(int type)
{
    switch (type) {
    case 0:
        return 1;
    case 1:
        return 0;
    case 2:
        return 0;
    case 3:
        return 0;
    case 4:
        return 0;
    default:
        return 0;
    }
}
}   // namespace ns_BSFaceCustomizationShaderPixelConstants_GetSize

// @f4 0x1428df080
namespace ns_BSFaceCustomizationShaderSamplers_GetString {
extern const char string_3574[];

const char* BSFaceCustomizationShaderSamplers_GetString(uint32_t index)
{
    switch (index)
    {
    case 0:
        return "MaskSampler";
    case 1:
        return "DiffuseSampler";
    case 2:
        return "NormalSampler";
    case 3:
        return "SmoothSpecMaskSampler";
    case 4:
        return "ColorLookupSampler";
    default:
        return string_3574;
    }
}
}   // namespace ns_BSFaceCustomizationShaderSamplers_GetString

// @f4 0x1428df0d0
namespace ns_BSFaceCustomizationShaderMacros_Get {
struct Obj {
    char m_pad[1];
};
void* BSFaceCustomizationShaderMacros_Get(Obj* self, void** dst) { dst[0] = 0; dst[1] = 0; return dst; }
}   // namespace ns_BSFaceCustomizationShaderMacros_Get

// @f4 0x1428df0f0
namespace ns_BSFaceCustomizationShaderMacros_GetVertexShaderID {
// Returns the value it was given unchanged.
int BSFaceCustomizationShaderMacros_GetVertexShaderID(int value)
{
    return value;
}
}   // namespace ns_BSFaceCustomizationShaderMacros_GetVertexShaderID

// @f4 0x1428df100
namespace ns_BSFaceCustomizationShaderMacros_GetPixelShaderID {
// Returns the value it was given unchanged.
int BSFaceCustomizationShaderMacros_GetPixelShaderID(int value)
{
    return value;
}
}   // namespace ns_BSFaceCustomizationShaderMacros_GetPixelShaderID

// @f4 0x1428df110
namespace ns_BSFaceCustomizationShaderMacros_GetShaderVersion {
// Reports that no element was found.
int BSFaceCustomizationShaderMacros_GetShaderVersion(int value)
{
    (void)value;
    return 0;
}
}   // namespace ns_BSFaceCustomizationShaderMacros_GetShaderVersion
