// Functions of bscompanion/BSCompanionAutodiscover in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <string.h>
#include <windows.h>

// @f4 0x142aec770
namespace ns_init_BSCompanionAutodiscover_IS_BUSY_KEY {
class BSFixedString;

extern BSFixedString BSCompanionAutodiscover_IS_BUSY_KEY;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_BSCompanionAutodiscover_IS_BUSY_KEY();

// src: The initializer's string literal supplies the name.
void InitializeIsBusyFixedString()
{
    BSFixedString_ctor_char(&BSCompanionAutodiscover_IS_BUSY_KEY, "IsBusy");
    atexit_atonexit(atexit_BSCompanionAutodiscover_IS_BUSY_KEY);
}
}   // namespace ns_init_BSCompanionAutodiscover_IS_BUSY_KEY

// @f4 0x142aec7a0
namespace ns_init_BSCompanionAutodiscover_MACHINE_TYPE_KEY {
class BSFixedString;

extern BSFixedString BSCompanionAutodiscover_MACHINE_TYPE_KEY;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_BSCompanionAutodiscover_MACHINE_TYPE_KEY();

// src: The initializer's string literal supplies the name.
void InitializeMachineTypeFixedString()
{
    BSFixedString_ctor_char(&BSCompanionAutodiscover_MACHINE_TYPE_KEY, "MachineType");
    atexit_atonexit(atexit_BSCompanionAutodiscover_MACHINE_TYPE_KEY);
}
}   // namespace ns_init_BSCompanionAutodiscover_MACHINE_TYPE_KEY
