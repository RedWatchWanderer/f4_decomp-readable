// Functions of shared/ai/BGSProcedureHeadtrack in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "shared/IProcedure.h"
#include "BSTCreateFactory.h"

// @f4 0x140011910  bssystem/bstcreatefactory.h:111
class BGSProcedureHeadtrack;
template void BSTDerivedCreator<BGSProcedureHeadtrack, IProcedure>::Destroy(const IProcedure*) const;
