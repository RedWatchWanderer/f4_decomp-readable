// Functions of game/ai/combat/CombatPathUtilities in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1411fd110
namespace ns_CombatUtilities_CheckDistanceCloser_NiPoint3_NiPoint3_NiPoint3 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3 operator-(const NiPoint3& rhs) const {
    NiPoint3 r;
    r.x = x - rhs.x;
    r.y = y - rhs.y;
    r.z = z - rhs.z;
    return r;
  }
  float SquaredLength() const { return x*x + y*y + z*z; }
};

bool CombatUtilities_CheckDistanceCloser_NiPoint3_NiPoint3_NiPoint3(NiPoint3 *argument1,NiPoint3 *argument2,NiPoint3 *argument3)
{
  return (*argument1 - *argument3).SquaredLength() <
         (*argument2 - *argument3).SquaredLength();
}
}   // namespace ns_CombatUtilities_CheckDistanceCloser_NiPoint3_NiPoint3_NiPoint3
