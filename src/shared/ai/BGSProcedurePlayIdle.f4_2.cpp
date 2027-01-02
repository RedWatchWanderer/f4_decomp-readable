// Functions of shared/ai/BGSProcedurePlayIdle in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "shared/IProcedure.h"
#include "BSTCreateFactory.h"

// @f4 0x140014630  bssystem/bstcreatefactory.h:111
class BGSProcedurePlayIdle;
template void BSTDerivedCreator<BGSProcedurePlayIdle, IProcedure>::Destroy(const IProcedure*) const;
