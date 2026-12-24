// Functions of Havok/geometry/internal/algorithms/gsk/hkcdGsk in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x14151c870
namespace ns_hkcdGsk_Cache_pack {
void hkcdGsk_Cache_pack(uint8_t *argument1,int argument2,uint8_t argument3,uint8_t argument4,int64_t argument5, int64_t argument6)
{
  argument1[argument2 - 2U & 3] = *(uint8_t *)(argument6 + 0x2c);
  *argument1 = *(uint8_t *)(argument5 + 0xc);
  argument1[1] = *(uint8_t *)(argument5 + 0x1c);
  argument1[2] = *(uint8_t *)(argument5 + 0x2c);
  argument1[argument2] = *(uint8_t *)(argument6 + 0xc);
  argument1[(int64_t)argument2 + 1] = *(uint8_t *)(argument6 + 0x1c);
  argument1[4] = ((((char)argument2 << 4) | argument4) << 2) | argument3;
  return;
}
}   // namespace ns_hkcdGsk_Cache_pack
