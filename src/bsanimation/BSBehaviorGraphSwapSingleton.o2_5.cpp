// Functions of bsanimation/BSBehaviorGraphSwapSingleton in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <locale.h>
#include <windows.h>

// @f4 0x142ae0fc0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BSBehaviorGraphSwapSingleton {
extern unsigned char EmptyIdentifierSC_BSBehaviorGraphSwapSingleton[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BSBehaviorGraphSwapSingleton()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_BSBehaviorGraphSwapSingleton, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BSBehaviorGraphSwapSingleton
