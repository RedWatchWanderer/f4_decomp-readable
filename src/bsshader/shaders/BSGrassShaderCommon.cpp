// Functions of bsshader/shaders/BSGrassShaderCommon in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x142825230
struct GrassParam {
    void* pcGeomFilename;         // 00
    void* b;         // 08
    void* c;         // 10
    uint32_t fWaveOffsetRange;      // 18
    float fWavePeriod;     // 1C
    uint32_t e;      // 20
};

// Initializes to zero with a scale of 1.
GrassParam* GrassParam_ctor(GrassParam* object)
{
    *reinterpret_cast<uint64_t*>(&object->fWavePeriod) = 0x3F800000;
    object->b = 0;
    object->c = 0;
    object->pcGeomFilename = 0;
    object->fWaveOffsetRange = 0;
    return object;
}

// @f4 0x142825260
struct ShaderMacro {
    const char* Name;
    const char* Definition;
};
ShaderMacro* BSGrassShaderMacros_Get(unsigned technique, ShaderMacro* defines)
{
    unsigned count = 0;
    switch (technique) {
    case 0:
        defines[count].Name = "VERTLIT";
        defines[count++].Definition = "";
        break;
    case 2:
        defines[count].Name = "SLOPE";
        defines[count++].Definition = "";
        break;
    case 3:
        defines[count].Name = "VERTLIT";
        defines[count++].Definition = "";
        defines[count].Name = "SLOPE";
        defines[count++].Definition = "";
        break;
    case 4:
        defines[count].Name = "VERTLIT";
        defines[count++].Definition = "";
        defines[count].Name = "SLOPE";
        defines[count++].Definition = "";
        defines[count].Name = "BILLBOARD";
        defines[count++].Definition = "";
        break;
    case 5:
        defines[count].Name = "BILLBOARD";
        defines[count++].Definition = "";
        break;
    case 6:
        defines[count].Name = "SLOPE";
        defines[count++].Definition = "";
        defines[count].Name = "BILLBOARD";
        defines[count++].Definition = "";
        break;
    case 7:
        defines[count].Name = "VERTLIT";
        defines[count++].Definition = "";
        defines[count].Name = "SLOPE";
        defines[count++].Definition = "";
        defines[count].Name = "BILLBOARD";
        defines[count++].Definition = "";
    case 8:
        defines[count].Name = "RENDER_DEPTH";
        defines[count++].Definition = "";
        break;
    }
    defines[count].Name = 0;
    defines[count].Definition = 0;
    return defines;
}

// @f4 0x142825470
int BSGrassShaderMacros_GetVertexShaderID(unsigned int value)
{
    return value;
}

// @f4 0x142825480
int BSGrassShaderMacros_GetPixelShaderID(unsigned int value)
{
    return value;
}

// @f4 0x142825490
int BSGrassShaderMacros_GetShaderVersion(void* self) { return 9; }
