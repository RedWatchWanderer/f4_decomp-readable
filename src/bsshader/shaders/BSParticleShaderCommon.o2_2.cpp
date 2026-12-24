// Functions of bsshader/shaders/BSParticleShaderCommon in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdlib.h>
#include <intrin.h>
#include <math.h>

// @f4 0x14291da00
namespace f4m_14291da00 {
// src: REASONED rotates the 32-bit value left by the requested count.
uint32_t RotateDwordLeft(uint32_t value, int count) {
    return _rotl(value, count);
}
}   // namespace f4m_14291da00

// @f4 0x14291dab0
namespace ns_FloatToBits {
// Returns the bits of a float as an integer.
uint32_t FloatToBits_2(float value)
{
    return *reinterpret_cast<uint32_t*>(&value);
}
}   // namespace ns_FloatToBits

// @f4 0x14291dac0
namespace ns_getClipMask {
// Umbra float vector and axis-aligned box.
struct UmbraVec3
{
    float x, y, z;
};

struct UmbraAABB
{
    UmbraVec3 mn, mx;
};

inline int SignBit(const float& value, int mask)
{
    return (*reinterpret_cast<const int*>(&value) >> 31) & mask;
}

// src: reasoned name (sets one bit for each box plane the point lies outside of)
int UmbraAABB_ComputeOutcode(const UmbraAABB& box, const UmbraVec3& p)
{
    float maxX = box.mx.x - p.x;
    float maxY = box.mx.y - p.y;
    float maxZ = box.mx.z - p.z;
    float minX = p.x - box.mn.x;
    float minY = p.y - box.mn.y;
    float minZ = p.z - box.mn.z;
    return SignBit(maxX, 1) | SignBit(maxY, 2) | SignBit(maxZ, 4) | SignBit(minX, 8) | SignBit(minY, 0x10) |
           SignBit(minZ, 0x20);
}
}   // namespace ns_getClipMask
