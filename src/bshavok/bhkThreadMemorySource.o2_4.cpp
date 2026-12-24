// Functions of bshavok/bhkThreadMemorySource in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x142b14dd0
namespace ns_init_AllocNameC_bhkThreadMemorySource {
class BSFixedString;

extern BSFixedString AllocNameC_bhkThreadMemorySource;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_AllocNameC_bhkThreadMemorySource();
extern int atexit_atonexit(void (*cleanup)());

void init_AllocNameC()
{
    BSFixedString_ctor_char(&AllocNameC_bhkThreadMemorySource, "bhkThreadMemorySource");
    atexit_atonexit(atexit_AllocNameC_bhkThreadMemorySource);
}
}   // namespace ns_init_AllocNameC_bhkThreadMemorySource
