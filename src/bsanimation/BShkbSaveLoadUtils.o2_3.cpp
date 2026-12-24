// Functions of bsanimation/BShkbSaveLoadUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x142ae13b0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BShkbSaveLoadUtils {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BShkbSaveLoadUtils();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BShkbSaveLoadUtils()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BShkbSaveLoadUtils);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BShkbSaveLoadUtils

// @f4 0x142ae13c0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BShkbSaveLoadUtils {
extern unsigned char EmptyIdentifierSC_BShkbSaveLoadUtils[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BShkbSaveLoadUtils()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_BShkbSaveLoadUtils, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BShkbSaveLoadUtils
