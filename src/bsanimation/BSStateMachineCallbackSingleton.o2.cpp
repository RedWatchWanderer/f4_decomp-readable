// Functions of bsanimation/BSStateMachineCallbackSingleton in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x142ae11e0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BSStateMachineCallbackSingleton {
extern unsigned char EmptyIdentifierSC_BSStateMachineCallbackSingleton[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BSStateMachineCallbackSingleton()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_BSStateMachineCallbackSingleton, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BSStateMachineCallbackSingleton
