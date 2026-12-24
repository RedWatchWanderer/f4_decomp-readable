// Functions of bsanimation/BSBehaviorGraphSwapUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <locale.h>
#include <windows.h>

// @f4 0x142ae0fd0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSBehaviorGraphSwapUtils {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSBehaviorGraphSwapUtils();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSBehaviorGraphSwapUtils()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSBehaviorGraphSwapUtils);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSBehaviorGraphSwapUtils

// @f4 0x142ae0fe0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BSBehaviorGraphSwapUtils {
extern unsigned char EmptyIdentifierSC_BSBehaviorGraphSwapUtils[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BSBehaviorGraphSwapUtils()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_BSBehaviorGraphSwapUtils, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BSBehaviorGraphSwapUtils
