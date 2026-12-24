// Functions of bsanimation/BSSubBehaviorUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <windows.h>

// @f4 0x142adfc10
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BSSubBehaviorUtils {
extern unsigned char EmptyIdentifierSC_BSSubBehaviorUtils[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BSSubBehaviorUtils()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_BSSubBehaviorUtils, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BSSubBehaviorUtils
