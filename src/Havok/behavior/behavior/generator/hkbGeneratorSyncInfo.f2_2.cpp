// Functions of Havok/behavior/behavior/generator/hkbGeneratorSyncInfo in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1418bc230
namespace ns_hkbGeneratorSyncInfo_computeActiveIntervalFraction {
float hkbGeneratorSyncInfo_computeActiveIntervalFraction(uint64_t argument1,float argument2,float argument3,float argument4)
{
  float value1;

  value1 = 0.0;
  if (0.0 < argument3 - argument4) {
    value1 = (argument2 - argument4) / (argument3 - argument4);
  }
  return value1;
}
}   // namespace ns_hkbGeneratorSyncInfo_computeActiveIntervalFraction
