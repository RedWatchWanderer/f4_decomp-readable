// Functions of bsmain/BSTextureArray in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <float.h>

// @f4 0x141ce5c60
namespace ns_BSTextureArray_Texture_SetLODLevel {
// Reasoned: sets a value (stored as float) and marks the set dirty (0x58) when it changes.
struct BSTextureArray_Texture_SetLODLevel_Values
{
    void BSTextureArray_Texture_SetLODLevel(uint32_t index, uint32_t value);

    uint8_t unk00[0x48];
    float*  values; // 0x48
    uint8_t unk50[8];
    bool    dirty;  // 0x58
};

void BSTextureArray_Texture_SetLODLevel_Values::BSTextureArray_Texture_SetLODLevel(uint32_t index, uint32_t value)
{
    float f = (float)value;
    if (f != values[index])
    {
        values[index] = f;
        dirty = true;
    }
}
}   // namespace ns_BSTextureArray_Texture_SetLODLevel
