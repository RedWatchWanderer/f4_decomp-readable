// Functions of bsshader/shaders/BSDFPrePassShaderCommon in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <stdint.h>
#include <stdio.h>
#include <stdarg.h>

// @f4 0x1428ddfd0
namespace ns_BSDFPrePassShaderMacros_Get {
// One preprocessor define handed to the shader compiler: a name and its value, the list ending with an
// all-null entry.
struct ShaderDefine
{
    const char* name;        // 0x00
    const char* definition;  // 0x08
};

extern char buffer_BSDFPrePassShaderCommon[20];         // text of the batch instance limit
extern const char* maxInstances_BSDFPrePassShaderCommon;      // points at that text once it is built
extern uint32_t S4_BSDFPrePassShaderCommon;         // bit 0: the text has been built
extern bool BSShaderManager_St_bDeferredRGBEmit;             // emissive output goes to its own render target

int snprintf_s_20(char* buffer, size_t bufferSize, const char* format, ...);

// Fills the define list for a lighting shader technique from its flag bits and returns the list.
ShaderDefine* BSDFPrePassShaderMacros_Get(uint32_t technique, ShaderDefine* defines)
{
    uint32_t count = 0;

    if (technique & 0x1)
    {
        count = 1;
        defines[0].name = "VC";
        defines[0].definition = "";
    }
    if (technique & 0x2)
    {
        defines[count].name = "TEXTURE";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x4)
    {
        defines[count].name = "SKINNED";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x8)
    {
        defines[count].name = "NORMALS";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x10)
    {
        defines[count].name = "BINORMAL_TANGENT";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x20)
    {
        defines[count].name = "LANDSCAPE";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x40)
    {
        defines[count].name = "EYE";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x80)
    {
        defines[count].name = "GRASS";
        defines[count].definition = "";
        ++count;
        defines[count].name = "MAX_ACTOR_VEGETATION_COLLISION";
        defines[count].definition = "4";
        ++count;
    }
    if (technique & 0x100)
    {
        defines[count].name = "ALPHA_TEST";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x200)
    {
        defines[count].name = "LOD_LANDSCAPE";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x400)
    {
        if (technique & 0x800000)
        {
            defines[count].definition = "";
            defines[count].name = "SPLINE";
            ++count;
        }
        else
        {
            defines[count].definition = "";
            defines[count].name = "TREE_ANIM";
            ++count;
        }
    }
    if (technique & 0x1000)
    {
        defines[count].name = "CHARACTER_LIGHT_MASK";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x2000)
    {
        defines[count].name = "MODELSPACENORMALS";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x4000)
    {
        defines[count].name = "GLOWMAP";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x8000)
    {
        defines[count].name = "BLEND";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x800)
    {
        if (technique & 0x10000)
        {
            defines[count].definition = "";
            defines[count].name = "SKEW_SPECULAR_ALPHA";
            ++count;
        }
        else
        {
            defines[count].definition = "";
            defines[count].name = "LOD_OBJECT_INSTANCED";
            ++count;
        }
    }
    if ((technique & 0x10000) && !(technique & 0x800))
    {
        defines[count].name = "MENU_SCREEN";
        defines[count].definition = "";
        ++count;
    }
    if ((technique & 0x800000) && !(technique & 0x400))
    {
        defines[count].name = "PIPBOY_SCREEN";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x40000)
    {
        defines[count].name = "SKIN_TINT";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x80000)
    {
        defines[count].name = "TESSELLATE_DISP_HEIGHT";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x100000)
    {
        defines[count].name = "TESSELLATE_DISP_NORMALS";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x200000)
    {
        defines[count].name = "DISMEMBERMENT";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x400000)
    {
        defines[count].name = "DISMEMBERMENT_MEATCUFF";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x1000000)
    {
        defines[count].name = "ADDITIONAL_ALPHA_MASK";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x2000000)
    {
        defines[count].name = "LAND_LOD_BLEND";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x8000000)
    {
        if (technique & 0x10000000)
        {
            defines[count].name = "MERGE_INSTANCED";
            defines[count].definition = "";
            ++count;
        }
        else
        {
            defines[count].name = "INSTANCED";
            defines[count].definition = "";
            ++count;
            if (!(S4_BSDFPrePassShaderCommon & 1))
            {
                S4_BSDFPrePassShaderCommon |= 1;
                snprintf_s_20(buffer_BSDFPrePassShaderCommon, sizeof(buffer_BSDFPrePassShaderCommon), "%u", 455);
                maxInstances_BSDFPrePassShaderCommon = buffer_BSDFPrePassShaderCommon;
            }
            defines[count].definition = maxInstances_BSDFPrePassShaderCommon;
            defines[count].name = "WIN32_MAX_BATCH_INSTANCES";
            ++count;
        }
    }
    else if (technique & 0x10000000)
    {
        defines[count].definition = "";
        defines[count].name = "COMBINED";
        ++count;
    }
    if (technique & 0x4000000)
    {
        defines[count].name = "GRADIENT_REMAP";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x20000000)
    {
        defines[count].name = "CLIP_VOLUME";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x40000000)
    {
        defines[count].name = "BONE_TINTING";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x80000000)
    {
        defines[count].name = "FACE";
        defines[count].definition = "";
        ++count;
    }
    if (technique & 0x20000)
    {
        defines[count].name = "HAIR";
        defines[count].definition = "";
        ++count;
    }
    if (BSShaderManager_St_bDeferredRGBEmit)
    {
        defines[count].name = "RGBEMIT";
        defines[count].definition = "";
        ++count;
    }
    defines[count].name = "MOTION_VECTORS";
    defines[count].definition = "";
    const uint32_t end = count + 1;
    defines[end].name = NULL;
    defines[end].definition = NULL;
    return defines;
}
}   // namespace ns_BSDFPrePassShaderMacros_Get

// @f4 0x1428de4c0
namespace ns_BSDFPrePassShaderMacros_GetVertexShaderID {
uint32_t BSDFPrePassShaderMacros_GetVertexShaderID(uint32_t flags)
{
    flags &= 0xffff2fff;
    if ((flags & 0x10000) && (flags & 0x800))
        flags &= 0xfffef7ff;
    return flags;
}
}   // namespace ns_BSDFPrePassShaderMacros_GetVertexShaderID

// @f4 0x1428de4f0
namespace ns_BSDFPrePassShaderMacros_GetHullShaderID {
uint32_t BSDFPrePassShaderMacros_GetHullShaderID(uint32_t flags)
{
    if ((flags & 0x10000) && (flags & 0x800))
        flags &= 0xfffef7ff;
    if ((flags & 0x80000) || (flags & 0x100000))
        return flags;
    return 0;
}
}   // namespace ns_BSDFPrePassShaderMacros_GetHullShaderID

// @f4 0x1428de520
namespace ns_BSDFPrePassShaderMacros_GetDomainShaderID {
uint32_t BSDFPrePassShaderMacros_GetDomainShaderID(uint32_t flags)
{
    if ((flags & 0x10000) && (flags & 0x800))
        flags &= 0xfffef7ff;
    if ((flags & 0x80000) || (flags & 0x100000))
        return flags;
    return 0;
}
}   // namespace ns_BSDFPrePassShaderMacros_GetDomainShaderID

// @f4 0x1428de550
namespace ns_BSDFPrePassShaderMacros_GetPixelShaderID {
uint32_t BSDFPrePassShaderMacros_GetPixelShaderID(uint32_t value)
{
    return value & 0xffffefe7;
}
}   // namespace ns_BSDFPrePassShaderMacros_GetPixelShaderID

// @f4 0x1428de560
namespace ns_BSDFPrePassShaderMacros_GetShaderVersion {
// Reports a zero result for a lookup that found nothing.
int BSDFPrePassShaderMacros_GetShaderVersion(int handle)
{
    (void)handle;
    return 0;
}
}   // namespace ns_BSDFPrePassShaderMacros_GetShaderVersion

// @f4 0x1428de570
namespace ns_BSDFPrePassShaderCommon_lambda_6a812fae_operator_call {
extern unsigned char buffer_BSDFPrePassShaderCommon[];
void snprintf_s_20(void*, int, const char*, int);

void* BSDFPrePassShaderCommon_lambda_6a812fae_operator_call()
{
    snprintf_s_20(buffer_BSDFPrePassShaderCommon, 0x14, "%u", 0x1c7);
    return buffer_BSDFPrePassShaderCommon;
}
}   // namespace ns_BSDFPrePassShaderCommon_lambda_6a812fae_operator_call

// @f4 0x1428de5b0
namespace ns_BSDFPrePassShaderCommon_lambda_6a812fae_helper_func_cdecl {
extern unsigned char buffer_BSDFPrePassShaderCommon[];
void snprintf_s_20(void*, int, const char*, int);

void* BSDFPrePassShaderCommon_lambda_6a812fae_helper_func_cdecl()
{
    snprintf_s_20(buffer_BSDFPrePassShaderCommon, 0x14, "%u", 0x1c7);
    return buffer_BSDFPrePassShaderCommon;
}
}   // namespace ns_BSDFPrePassShaderCommon_lambda_6a812fae_helper_func_cdecl

// @f4 0x1428de600
namespace ns_snprintf_s_20 {
// Formats into a 20-character buffer.
int snprintf_s_20(char* buffer, size_t count, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    return _vsnprintf_s(buffer, 0x14, count, format, args);
}
}   // namespace ns_snprintf_s_20
