// Functions of shared/ai/BGSProcedureSay in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "shared/IProcedure.h"
#include "BSTCreateFactory.h"

// @f4 0x1406feb10  bssystem/bstcreatefactory.h:111
class BGSProcedureSay;
template void BSTDerivedCreator<BGSProcedureSay, IProcedure>::Destroy(const IProcedure*) const;
