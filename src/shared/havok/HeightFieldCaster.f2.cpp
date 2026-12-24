// Functions of shared/havok/HeightFieldCaster in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1400678c0
namespace ns_WorldToCellCoord {
extern float real_3f800000;

int WorldToCellCoord_float(float argument1)
{
  float value1;

  value1 = (float)(int)argument1;
  if (argument1 - value1 < 0.0) {
    value1 = value1 - real_3f800000;
  }
  return (int)value1 >> 0xc;
}
}   // namespace ns_WorldToCellCoord
