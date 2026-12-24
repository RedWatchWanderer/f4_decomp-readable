// Functions of bsshader/shaders/BSSkyShaderCommon in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdio.h>
#include <stdarg.h>
#include <stdint.h>

// @f4 0x1428def90
namespace ns_BSSkyShaderMacros_GetVertexShaderID {
// Returns the index it was given unchanged.
int BSSkyShaderMacros_GetVertexShaderID(int index)
{
    return index;
}
}   // namespace ns_BSSkyShaderMacros_GetVertexShaderID

// @f4 0x1428defa0
namespace ns_BSSkyShaderMacros_GetPixelShaderID {
// Returns the identifier it was given unchanged.
int BSSkyShaderMacros_GetPixelShaderID(int id)
{
    return id;
}
}   // namespace ns_BSSkyShaderMacros_GetPixelShaderID

// @f4 0x1428defb0
namespace ns_BSSkyShaderMacros_GetShaderVersion {
int BSSkyShaderMacros_GetShaderVersion(void* self) { return 15; }
}   // namespace ns_BSSkyShaderMacros_GetShaderVersion
