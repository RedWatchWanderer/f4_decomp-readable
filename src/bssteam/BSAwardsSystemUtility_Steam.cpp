// Functions of bssteam/BSAwardsSystemUtility_Steam in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <new>

// @f4 0x141481640
namespace ns_BSAwardsSystemUtility_QInstance {
extern int S1_BSAwardsSystemUtility_Steam;
extern unsigned char stawardsSystemUtility[];
void BSSteamAwardsSystemUtility_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BSAwardsSystemUtility_QInstance_stawardsSystemUtility();

void* BSAwardsSystemUtility_QInstance()
{
    if ((S1_BSAwardsSystemUtility_Steam & 1) == 0)
    {
        S1_BSAwardsSystemUtility_Steam = S1_BSAwardsSystemUtility_Steam | 1;
        BSSteamAwardsSystemUtility_ctor(stawardsSystemUtility);
        atexit_atonexit(atexit_BSAwardsSystemUtility_QInstance_stawardsSystemUtility);
    }
    return stawardsSystemUtility;
}
}   // namespace ns_BSAwardsSystemUtility_QInstance
