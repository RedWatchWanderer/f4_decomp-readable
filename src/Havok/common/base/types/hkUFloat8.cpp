// Functions of Havok/common/base/types/hkUFloat8 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x14174cb30
namespace ns_hkUFloat8_getEncodedFloat {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

extern const uint16_t encodedFloats[];

uint16_t hkUFloat8_getEncodedFloat(uint8_t index)
{
    return encodedFloats[index];
}
}   // namespace ns_hkUFloat8_getEncodedFloat
