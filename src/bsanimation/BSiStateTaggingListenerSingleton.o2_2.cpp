// Functions of bsanimation/BSiStateTaggingListenerSingleton in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x142ae1000
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BSiStateTaggingListenerSingleton {
extern unsigned char EmptyIdentifierSC_BSiStateTaggingListenerSingleton[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BSiStateTaggingListenerSingleton()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_BSiStateTaggingListenerSingleton, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BSiStateTaggingListenerSingleton
