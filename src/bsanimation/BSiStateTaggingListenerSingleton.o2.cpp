// Functions of bsanimation/BSiStateTaggingListenerSingleton in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <locale.h>
#include <windows.h>

// @f4 0x142ae0ff0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSiStateTaggingListenerSingleton {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSiStateTaggingListenerSingleton();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSiStateTaggingListenerSingleton()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSiStateTaggingListenerSingleton);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSiStateTaggingListenerSingleton
