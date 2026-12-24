// Functions of bsshader/shaders/BSWaterShaderCommon in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include "MemoryManager.h"
#include <stdlib.h>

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
