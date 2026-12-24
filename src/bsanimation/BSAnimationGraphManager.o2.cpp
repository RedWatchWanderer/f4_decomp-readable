// Functions of bsanimation/BSAnimationGraphManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <windows.h>

// @f4 0x142adfef0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationGraphManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationGraphManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationGraphManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationGraphManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationGraphManager

// @f4 0x142adff00
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BSAnimationGraphManager {
extern char EmptyIdentifierSC_BSAnimationGraphManager;
void SubgraphIdentifier_ctor_u_int64(void *object, int value);

void init_SubgraphDataUtils_EmptyIdentifierSC_BSAnimationGraphManager() { SubgraphIdentifier_ctor_u_int64(&EmptyIdentifierSC_BSAnimationGraphManager, 0); }
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BSAnimationGraphManager
