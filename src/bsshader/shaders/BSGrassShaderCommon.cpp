// Functions of bsshader/shaders/BSGrassShaderCommon in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x142825230
namespace ns_GrassParam_ctor {
struct Object {
    void* a;         // 00
    void* b;         // 08
    void* c;         // 10
    uint32_t d;      // 18
    float scale;     // 1C
    uint32_t e;      // 20
};

// Initializes to zero with a scale of 1.
Object* GrassParam_ctor(Object* object)
{
    *reinterpret_cast<uint64_t*>(&object->scale) = 0x3F800000;
    object->b = 0;
    object->c = 0;
    object->a = 0;
    object->d = 0;
    return object;
}
}   // namespace ns_GrassParam_ctor

// @f4 0x142825260
namespace ns_BSGrassShaderMacros_Get {
struct ShaderDefine {
    const char* name;
    const char* definition;
};
ShaderDefine* BSGrassShaderMacros_Get(unsigned technique, ShaderDefine* defines)
{
    unsigned count = 0;
    switch (technique) {
    case 0:
        defines[count].name = "VERTLIT";
        defines[count++].definition = "";
        break;
    case 2:
        defines[count].name = "SLOPE";
        defines[count++].definition = "";
        break;
    case 3:
        defines[count].name = "VERTLIT";
        defines[count++].definition = "";
        defines[count].name = "SLOPE";
        defines[count++].definition = "";
        break;
    case 4:
        defines[count].name = "VERTLIT";
        defines[count++].definition = "";
        defines[count].name = "SLOPE";
        defines[count++].definition = "";
        defines[count].name = "BILLBOARD";
        defines[count++].definition = "";
        break;
    case 5:
        defines[count].name = "BILLBOARD";
        defines[count++].definition = "";
        break;
    case 6:
        defines[count].name = "SLOPE";
        defines[count++].definition = "";
        defines[count].name = "BILLBOARD";
        defines[count++].definition = "";
        break;
    case 7:
        defines[count].name = "VERTLIT";
        defines[count++].definition = "";
        defines[count].name = "SLOPE";
        defines[count++].definition = "";
        defines[count].name = "BILLBOARD";
        defines[count++].definition = "";
    case 8:
        defines[count].name = "RENDER_DEPTH";
        defines[count++].definition = "";
        break;
    }
    defines[count].name = 0;
    defines[count].definition = 0;
    return defines;
}
}   // namespace ns_BSGrassShaderMacros_Get

// @f4 0x142825470
namespace ns_BSGrassShaderMacros_GetVertexShaderID {
int BSGrassShaderMacros_GetVertexShaderID(int value)
{
    return value;
}
}   // namespace ns_BSGrassShaderMacros_GetVertexShaderID

// @f4 0x142825480
namespace ns_BSGrassShaderMacros_GetPixelShaderID {
int BSGrassShaderMacros_GetPixelShaderID(int value)
{
    return value;
}
}   // namespace ns_BSGrassShaderMacros_GetPixelShaderID

// @f4 0x142825490
namespace ns_BSGrassShaderMacros_GetShaderVersion {
int BSGrassShaderMacros_GetShaderVersion(void* self) { return 9; }
}   // namespace ns_BSGrassShaderMacros_GetShaderVersion
