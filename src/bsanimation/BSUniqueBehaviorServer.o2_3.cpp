// Functions of bsanimation/BSUniqueBehaviorServer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x142ae1270
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSUniqueBehaviorServer {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSUniqueBehaviorServer();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSUniqueBehaviorServer()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSUniqueBehaviorServer);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSUniqueBehaviorServer

// @f4 0x142ae1280
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BSUniqueBehaviorServer {
extern unsigned char EmptyIdentifierSC_BSUniqueBehaviorServer[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BSUniqueBehaviorServer()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_BSUniqueBehaviorServer, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BSUniqueBehaviorServer
