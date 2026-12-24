// Functions of Umbra/BlockRasterBuffer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x142911c20
namespace ns_Umbra_BlockRasterBuffer_boundsToBlockRect {
struct TileRect {
    int minX;
    int minY;
    int maxX;
    int maxY;
};

// Umbra_BlockRasterBuffer_boundsToBlockRect: 44 bytes. Shifts the minimum edges right by 3 (x) and 2 (y), and the maximum edges up to a multiple of 8 (x) or 4 (y) before shifting.
TileRect Umbra_BlockRasterBuffer_boundsToBlockRect(TileRect source)
{
    TileRect result;
    result.minX = source.minX >> 3;
    result.minY = source.minY >> 2;
    result.maxX = (source.maxX + 7) >> 3;
    result.maxY = (source.maxY + 3) >> 2;
    return result;
}
}   // namespace ns_Umbra_BlockRasterBuffer_boundsToBlockRect
