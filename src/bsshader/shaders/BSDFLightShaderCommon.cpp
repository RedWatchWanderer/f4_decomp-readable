// Functions of bsshader/shaders/BSDFLightShaderCommon in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1428db980
namespace ns_BSDFLightShaderCommonFeatures_ConvertFilterSettingToFeature {
// 0 for 0, otherwise the bit 1 << (value + 18).
uint32_t BSDFLightShaderCommonFeatures_ConvertFilterSettingToFeature(uint32_t value)
{
    if (!value) {
        return 0;
    }
    return 1 << (value + 18);
}
}   // namespace ns_BSDFLightShaderCommonFeatures_ConvertFilterSettingToFeature

// @f4 0x1428db9a0
namespace ns_BSDFLightShaderVertexConstants_GetString {
// BSDFLightShaderVertexConstants_GetString: returns the name of a shader constant by its index; an index without a name gets the text asking
// for the constant to be added.

const char* BSDFLightShaderVertexConstants_GetString(uint32_t index)
{
    switch (index)
    {
    case 0:
        return "WorldViewProj";
    default:
        return "Add-your-constant-to-BSDFLightShaderVertexConstants::GetString()";
    }
}
}   // namespace ns_BSDFLightShaderVertexConstants_GetString

// @f4 0x1428db9c0
namespace ns_BSDFLightShaderVertexConstants_GetSize {
// 4 for zero, 0 otherwise.
uint32_t BSDFLightShaderVertexConstants_GetSize(int32_t value)
{
    return value ? 0 : 4;
}
}   // namespace ns_BSDFLightShaderVertexConstants_GetSize

// @f4 0x1428db9e0
namespace ns_BSDFLightShaderPixelConstants_GetString {
namespace BSDFLightShaderPixelConstants {
    const char* GetString(uint32_t index);
}

// Returns the shader constant name for a BSDF light pixel shader constant index.
// src: PC_PDB_2019 0x1428db9e0
const char* BSDFLightShaderPixelConstants::GetString(uint32_t index)
{
    switch (index) {
    case 1:
        return "LightVector";
    case 2:
        return "LightColor";
    case 3:
        return "LightAttenuation";
    case 4:
        return "ProjectedLightVector";
    case 5:
        return "SpotData";
    case 6:
        return "DirectionalAmbient";
    case 7:
        return "SplitDistances";
    case 8:
        return "FadeDistances";
    case 9:
        return "ShadowMapProj";
    case 10:
        return "ShadowSampleParam";
    case 11:
        return "ShadowWorldScale";
    case 12:
        return "ShadowFadeParam";
    case 13:
        return "ShadowLightParam";
    case 0:
        return "VPOSOffset";
    case 14:
        return "CharacterLightParams";
    case 15:
        return "DynamicResolutionParam";
    case 16:
        return "WorldRainLevel";
    default:
        return "Add-your-constant-to-BSDFLightShaderPixelConstants::GetString()";
    }
}
}   // namespace ns_BSDFLightShaderPixelConstants_GetString

// @f4 0x1428dbae0
namespace ns_BSDFLightShaderPixelConstants_GetSize {
// Maps a type code (with its flag byte) to a category: 9 depends on flag bit 1
uint32_t BSDFLightShaderPixelConstants_GetSize(uint32_t auiType, uint8_t aucFlags) {
    if (auiType == 9)
        return (aucFlags & 2) | 4;
    switch (auiType) {
    case 0: case 1: case 2: case 3: case 4: case 5:
    case 7: case 8: case 10:
    case 12: case 13: case 14: case 15: case 16:
        return 1;
    case 6:
        return 4;
    case 9:
        return 6;
    case 11:
        return 2;
    default:
        return 0;
    }
}
}   // namespace ns_BSDFLightShaderPixelConstants_GetSize

// @f4 0x1428dbb70
namespace ns_BSDFLightShaderSamplers_GetString {
extern unsigned char str_DiffuseAlbedoSpecPowSampler[];
extern unsigned char str_NormalSampler[];
extern unsigned char str_AmbientMatIDSampler[];
extern unsigned char str_DepthSampler[];
extern unsigned char str_ShadowMapSampler[];
extern unsigned char str_ShadowMapCompSampler[];
extern unsigned char str_AOSampler[];
extern unsigned char str_GoboSampler[];
extern unsigned char str_HDRLuminance[];
extern unsigned char str_Add_your_constant_to_BSDFLightShaderSamp[];

#if defined(__clang__) && defined(_WIN32)
// The result is a pointer. Visual C++ leaves all of it in rax; Clang cuts it to the declared type.
typedef unsigned __int64 Result;
Result BSDFLightShaderSamplers_GetString(uint64_t arg1)
    __asm__("?BSDFLightShaderSamplers_GetString@ns_BSDFLightShaderSamplers_GetString@@YAI_K@Z");
#else
typedef unsigned int Result;
#endif
Result BSDFLightShaderSamplers_GetString(uint64_t auiIndex)
{
    switch (static_cast<uint32_t>(auiIndex)) {
    case 0: {
        return static_cast<Result>(reinterpret_cast<uintptr_t>(str_DiffuseAlbedoSpecPowSampler));
    }
    case 1: {
        return static_cast<Result>(reinterpret_cast<uintptr_t>(str_NormalSampler));
    }
    case 2: {
        return static_cast<Result>(reinterpret_cast<uintptr_t>(str_AmbientMatIDSampler));
    }
    case 3: {
        return static_cast<Result>(reinterpret_cast<uintptr_t>(str_DepthSampler));
    }
    case 4: {
        return static_cast<Result>(reinterpret_cast<uintptr_t>(str_ShadowMapSampler));
    }
    case 5: {
        return static_cast<Result>(reinterpret_cast<uintptr_t>(str_ShadowMapCompSampler));
    }
    case 6: {
        return static_cast<Result>(reinterpret_cast<uintptr_t>(str_AOSampler));
    }
    case 7: {
        return static_cast<Result>(reinterpret_cast<uintptr_t>(str_GoboSampler));
    }
    case 8: {
        return static_cast<Result>(reinterpret_cast<uintptr_t>(str_HDRLuminance));
    }
    default: {
        return static_cast<Result>(reinterpret_cast<uintptr_t>(str_Add_your_constant_to_BSDFLightShaderSamp));
    }
    }
}
}   // namespace ns_BSDFLightShaderSamplers_GetString

// @f4 0x1428dbc10
namespace ns_BSDFLightShaderMacros_Get {
// One keyword pair the light-keyword builder appends: a shader keyword and its
// value (the value is empty for boolean flags).  src: reasoned name from the
// keyword strings the builder emits.
struct LightKeyword {
    const char* keyword;
    const char* value;
};

extern unsigned char BSShaderManager_St_bDeferredRGBSpec;  // rgb specular keyword enabled

// Appends one keyword pair to the caller's list.  src: reasoned name.
inline void AddKeyword(LightKeyword* out, unsigned int& count, const char* keyword, const char* value)
{
    LightKeyword& slot = out[count++];
    slot.keyword = keyword;
    slot.value = value;
}

// Fills the caller's list with the shader keywords selected by a light's flag
// word and returns it.  src: reasoned name from the keyword strings it writes
// and the caller-supplied list it returns.
LightKeyword* BuildLightKeywordList(unsigned int flags, LightKeyword* out)
{
    unsigned int count = 0;

    if (flags & 0x00000001) {
        AddKeyword(out, count, "DIRECTIONAL", "");
    }
    if (flags & 0x00000002) {
        AddKeyword(out, count, "DIRECTIONAL", "");
        AddKeyword(out, count, "SHADOW", "");
    }
    if (flags & 0x00000004) {
        AddKeyword(out, count, "POINTOMNI", "");
    }
    if (flags & 0x00000008) {
        AddKeyword(out, count, "POINTOMNI", "");
        AddKeyword(out, count, "SHADOW", "");
    }
    if (flags & 0x00002000) {
        AddKeyword(out, count, "POINTOMNI", "");
        AddKeyword(out, count, "HALFOMNI", "");
    }
    if (flags & 0x00000010) {
        AddKeyword(out, count, "POINTOMNI", "");
        AddKeyword(out, count, "SHADOW", "");
        AddKeyword(out, count, "HALFOMNI", "");
    }
    if (flags & 0x00000020) {
        AddKeyword(out, count, "POINTSPOT", "");
        AddKeyword(out, count, "SHADOW", "");
    }
    if (flags & 0x00000140) {
        AddKeyword(out, count, "OVERDRAW", "");
    }
    if (flags & 0x00000800) {
        AddKeyword(out, count, "ATTENUATION_ONLY", "");
    } else if (flags & 0x00000200) {
        AddKeyword(out, count, "SPECULAR", "");
    }
    if (flags & 0x00000400) {
        AddKeyword(out, count, "SPOT", "");
    }
    if (flags & 0x00001000) {
        AddKeyword(out, count, "GOBOPROJECTION", "");
    }
    if (flags & 0x00004000) {
        AddKeyword(out, count, "IGNOREROUGHNESS", "");
    }
    if (flags & 0x00008000) {
        AddKeyword(out, count, "IGNORERIM", "");
    }
    if (flags & 0x00020000) {
        AddKeyword(out, count, "AMBIENT", "");
    }
    if (flags & 0x00040000) {
        AddKeyword(out, count, "SHADOW_ONLY", "");
    }
    if (flags & 0x01000000) {
        AddKeyword(out, count, "BLENDSPLIT", "");
    }
    if (flags & 0x00080000) {
        AddKeyword(out, count, "FILTER_PCF1", "");
    } else if (flags & 0x00100000) {
        AddKeyword(out, count, "FILTER_PCF9", "");
    } else if (flags & 0x00200000) {
        AddKeyword(out, count, "FILTER_POISSON", "");
    } else if (flags & 0x00400000) {
        AddKeyword(out, count, "FILTER_PCSS", "");
    } else if (flags & 0x00800000) {
        AddKeyword(out, count, "FILTER_PCSSPOISSON", "");
    }
    if (flags & 0x04000000) {
        AddKeyword(out, count, "CHARACTER_LIGHT", "");
    }
    if (BSShaderManager_St_bDeferredRGBSpec) {
        AddKeyword(out, count, "RGBSPEC", "");
    }

    if (flags & 0x00010000) {
        AddKeyword(out, count, "DIRSPLITS", "1");
    } else {
        AddKeyword(out, count, "DIRSPLITS", (flags & 0x08000000) ? "3" : "2");
    }

    out[count].keyword = 0;
    out[count].value = 0;
    return out;
}
}   // namespace ns_BSDFLightShaderMacros_Get

// @f4 0x1428dbfb0
namespace ns_BSDFLightShaderMacros_GetVertexShaderID {
int BSDFLightShaderMacros_GetVertexShaderID()
{
    return 0;
}
}   // namespace ns_BSDFLightShaderMacros_GetVertexShaderID

// @f4 0x1428dbfc0
namespace ns_BSDFLightShaderMacros_GetPixelShaderID {
// name: caller BSDFLightShader::SetupTechnique

// src: reasoned name (clears the bits of a form's change flags that are not allowed to persist)
uint32_t BSDFLightShader_SanitizeTechniqueFlags(uint32_t flags)
{
    if (flags & 0x140)
        flags &= 0xf801257f;
    if (!(flags & 0x4003a))
        flags &= 0xfc07ff7f;
    return flags;
}
}   // namespace ns_BSDFLightShaderMacros_GetPixelShaderID

// @f4 0x1428dbff0
namespace ns_BSDFLightShaderMacros_GetShaderVersion {
// Reports a zero result; the caller only reads the returned status.
int BSDFLightShaderMacros_GetShaderVersion(int status)
{
    (void)status;
    return 0;
}
}   // namespace ns_BSDFLightShaderMacros_GetShaderVersion
