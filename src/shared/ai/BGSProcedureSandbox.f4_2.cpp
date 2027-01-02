// Functions of shared/ai/BGSProcedureSandbox in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "shared/IProcedure.h"
#include "BSTCreateFactory.h"

// @f4 0x1406fcfa0  bssystem/bstcreatefactory.h:111
class BGSProcedureSandbox;
template void BSTDerivedCreator<BGSProcedureSandbox, IProcedure>::Destroy(const IProcedure*) const;
