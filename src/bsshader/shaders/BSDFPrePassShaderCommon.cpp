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
struct ShaderMacro
{
    const char* Name;        // 0x00
    const char* Definition;  // 0x08
};

extern char buffer_BSDFPrePassShaderCommon[20];         // text of the batch instance limit
extern const char* maxInstances_BSDFPrePassShaderCommon;      // points at that text once it is built
extern uint32_t S4_BSDFPrePassShaderCommon;         // bit 0: the text has been built
extern bool BSShaderManager_St_bDeferredRGBEmit;             // emissive output goes to its own render target

int snprintf_s_20(char* buffer, size_t bufferSize, const char* format, ...);

// Fills the define list for a lighting shader technique from its flag bits and returns the list.
ShaderMacro* BSDFPrePassShaderMacros_Get(uint32_t technique, ShaderMacro* defines)
{
    uint32_t count = 0;

    if (technique & 0x1)
    {
        count = 1;
        defines[0].Name = "VC";
        defines[0].Definition = "";
    }
    if (technique & 0x2)
    {
        defines[count].Name = "TEXTURE";
        defines[count].Definition = "";
        ++count;
    }
    if (technique & 0x4)
    {
        defines[count].Name = "SKINNED";
        defines[count].Definition = "";
        ++count;
    }
    if (technique & 0x8)
    {
        defines[count].Name = "NORMALS";
        defines[count].Definition = "";
        ++count;
    }
    if (technique & 0x10)
    {
        defines[count].Name = "BINORMAL_TANGENT";
        defines[count].Definition = "";
        ++count;
    }
    if (technique & 0x20)
    {
        defines[count].Name = "LANDSCAPE";
        defines[count].Definition = "";
        ++count;
    }
    if (technique & 0x40)
    {
        defines[count].Name = "EYE";
        defines[count].Definition = "";
        ++count;
    }
    if (technique & 0x80)
    {
        defines[count].Name = "GRASS";
        defines[count].Definition = "";
        ++count;
        defines[count].Name = "MAX_ACTOR_VEGETATION_COLLISION";
        defines[count].Definition = "4";
        ++count;
    }
    if (technique & 0x100)
    {
        defines[count].Name = "ALPHA_TEST";
        defines[count].Definition = "";
        ++count;
    }
    if (technique & 0x200)
    {
        defines[count].Name = "LOD_LANDSCAPE";
        defines[count].Definition = "";
        ++count;
    }
    if (technique & 0x400)
    {
        if (technique & 0x800000)
        {
            defines[count].Definition = "";
            defines[count].Name = "SPLINE";
            ++count;
        }
        else
        {
            defines[count].Definition = "";
            defines[count].Name = "TREE_ANIM";
            ++count;
        }
    }
    if (technique & 0x1000)
    {
        defines[count].Name = "CHARACTER_LIGHT_MASK";
        defines[count].Definition = "";
        ++count;
    }
    if (technique & 0x2000)
    {
        defines[count].Name = "MODELSPACENORMALS";
        defines[count].Definition = "";
        ++count;
    }
    if (technique & 0x4000)
    {
        defines[count].Name = "GLOWMAP";
        defines[count].Definition = "";
        ++count;
    }
    if (technique & 0x8000)
    {
        defines[count].Name = "BLEND";
        defines[count].Definition = "";
        ++count;
    }
    if (technique & 0x800)
    {
        if (technique & 0x10000)
        {
            defines[count].Definition = "";
            defines[count].Name = "SKEW_SPECULAR_ALPHA";
            ++count;
        }
        else
        {
            defines[count].Definition = "";
            defines[count].Name = "LOD_OBJECT_INSTANCED";
            ++count;
        }
    }
    if ((technique & 0x10000) && !(technique & 0x800))
    {
        defines[count].Name = "MENU_SCREEN";
        defines[count].Definition = "";
        ++count;
    }
    if ((technique & 0x800000) && !(technique & 0x400))
    {
        defines[count].Name = "PIPBOY_SCREEN";
        defines[count].Definition = "";
        ++count;
    }
    if (technique & 0x40000)
    {
        defines[count].Name = "SKIN_TINT";
        defines[count].Definition = "";
        ++count;
    }
    if (technique & 0x80000)
    {
        defines[count].Name = "TESSELLATE_DISP_HEIGHT";
        defines[count].Definition = "";
        ++count;
    }
    if (technique & 0x100000)
    {
        defines[count].Name = "TESSELLATE_DISP_NORMALS";
        defines[count].Definition = "";
        ++count;
    }
    if (technique & 0x200000)
    {
        defines[count].Name = "DISMEMBERMENT";
        defines[count].Definition = "";
        ++count;
    }
    if (technique & 0x400000)
    {
        defines[count].Name = "DISMEMBERMENT_MEATCUFF";
        defines[count].Definition = "";
        ++count;
    }
    if (technique & 0x1000000)
    {
        defines[count].Name = "ADDITIONAL_ALPHA_MASK";
        defines[count].Definition = "";
        ++count;
    }
    if (technique & 0x2000000)
    {
        defines[count].Name = "LAND_LOD_BLEND";
        defines[count].Definition = "";
        ++count;
    }
    if (technique & 0x8000000)
    {
        if (technique & 0x10000000)
        {
            defines[count].Name = "MERGE_INSTANCED";
            defines[count].Definition = "";
            ++count;
        }
        else
        {
            defines[count].Name = "INSTANCED";
            defines[count].Definition = "";
            ++count;
            if (!(S4_BSDFPrePassShaderCommon & 1))
            {
                S4_BSDFPrePassShaderCommon |= 1;
                snprintf_s_20(buffer_BSDFPrePassShaderCommon, sizeof(buffer_BSDFPrePassShaderCommon), "%u", 455);
                maxInstances_BSDFPrePassShaderCommon = buffer_BSDFPrePassShaderCommon;
            }
            defines[count].Definition = maxInstances_BSDFPrePassShaderCommon;
            defines[count].Name = "WIN32_MAX_BATCH_INSTANCES";
            ++count;
        }
    }
    else if (technique & 0x10000000)
    {
        defines[count].Definition = "";
        defines[count].Name = "COMBINED";
        ++count;
    }
    if (technique & 0x4000000)
    {
        defines[count].Name = "GRADIENT_REMAP";
        defines[count].Definition = "";
        ++count;
    }
    if (technique & 0x20000000)
    {
        defines[count].Name = "CLIP_VOLUME";
        defines[count].Definition = "";
        ++count;
    }
    if (technique & 0x40000000)
    {
        defines[count].Name = "BONE_TINTING";
        defines[count].Definition = "";
        ++count;
    }
    if (technique & 0x80000000)
    {
        defines[count].Name = "FACE";
        defines[count].Definition = "";
        ++count;
    }
    if (technique & 0x20000)
    {
        defines[count].Name = "HAIR";
        defines[count].Definition = "";
        ++count;
    }
    if (BSShaderManager_St_bDeferredRGBEmit)
    {
        defines[count].Name = "RGBEMIT";
        defines[count].Definition = "";
        ++count;
    }
    defines[count].Name = "MOTION_VECTORS";
    defines[count].Definition = "";
    const uint32_t end = count + 1;
    defines[end].Name = NULL;
    defines[end].Definition = NULL;
    return defines;
}
}   // namespace ns_BSDFPrePassShaderMacros_Get

// @f4 0x1428de4c0
uint32_t BSDFPrePassShaderMacros_GetVertexShaderID(uint32_t flags)
{
    flags &= 0xffff2fff;
    if ((flags & 0x10000) && (flags & 0x800))
        flags &= 0xfffef7ff;
    return flags;
}

// @f4 0x1428de4f0
uint32_t BSDFPrePassShaderMacros_GetHullShaderID(uint32_t flags)
{
    if ((flags & 0x10000) && (flags & 0x800))
        flags &= 0xfffef7ff;
    if ((flags & 0x80000) || (flags & 0x100000))
        return flags;
    return 0;
}

// @f4 0x1428de520
uint32_t BSDFPrePassShaderMacros_GetDomainShaderID(uint32_t flags)
{
    if ((flags & 0x10000) && (flags & 0x800))
        flags &= 0xfffef7ff;
    if ((flags & 0x80000) || (flags & 0x100000))
        return flags;
    return 0;
}

// @f4 0x1428de550
uint32_t BSDFPrePassShaderMacros_GetPixelShaderID(uint32_t value)
{
    return value & 0xffffefe7;
}

// @f4 0x1428de560
// Reports a zero result for a lookup that found nothing.
int BSDFPrePassShaderMacros_GetShaderVersion(int handle)
{
    (void)handle;
    return 0;
}

// @f4 0x1428de570
extern unsigned char buffer_BSDFPrePassShaderCommon[];
void snprintf_s_20(void*, int, const char*, int);

void* BSDFPrePassShaderCommon_lambda_6a812fae_operator_call()
{
    snprintf_s_20(buffer_BSDFPrePassShaderCommon, 0x14, "%u", 0x1c7);
    return buffer_BSDFPrePassShaderCommon;
}

// @f4 0x1428de5b0
extern unsigned char buffer_BSDFPrePassShaderCommon[];
void snprintf_s_20(void*, int, const char*, int);

void* BSDFPrePassShaderCommon_lambda_6a812fae_helper_func_cdecl()
{
    snprintf_s_20(buffer_BSDFPrePassShaderCommon, 0x14, "%u", 0x1c7);
    return buffer_BSDFPrePassShaderCommon;
}

// @f4 0x1428de600
// Formats into a 20-character buffer.
int snprintf_s_20(char* buffer, size_t count, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    return _vsnprintf_s(buffer, 0x14, count, format, args);
}
