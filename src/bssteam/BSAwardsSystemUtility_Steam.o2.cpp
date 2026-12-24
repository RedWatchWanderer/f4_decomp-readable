// Functions of bssteam/BSAwardsSystemUtility_Steam in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x142bfbe70
namespace ns_atexit_BSAwardsSystemUtility_QInstance_stawardsSystemUtility {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char stawardsSystemUtility;
void BSAwardsSystemUtility_dtor(void *object);

void atexit_BSAwardsSystemUtility_QInstance_stawardsSystemUtility() { BSAwardsSystemUtility_dtor(&stawardsSystemUtility); }
}   // namespace ns_atexit_BSAwardsSystemUtility_QInstance_stawardsSystemUtility
