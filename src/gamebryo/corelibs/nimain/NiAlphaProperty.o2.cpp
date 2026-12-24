// Functions of gamebryo/corelibs/nimain/NiAlphaProperty in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x142aeefc0
namespace ns_init_NiAlphaProperty_ms_RTTI {
// Run-time type information of a Gamebryo class: its name and the information of its base class.
struct NiRTTI;

NiRTTI* NiRTTI_ctor(NiRTTI* rtti, const char* name, const NiRTTI* baseRTTI);

// NiAlphaProperty's type information (the object NiAlphaProperty::GetRTTI returns), and its base class's.
extern NiRTTI NiAlphaProperty_ms_RTTI;
extern NiRTTI NiProperty_ms_RTTI;

// Static initializer of the NiAlphaProperty type information.
void init_NiAlphaProperty_ms_RTTI()
{
    NiRTTI_ctor(&NiAlphaProperty_ms_RTTI, "NiAlphaProperty", &NiProperty_ms_RTTI);
}
}   // namespace ns_init_NiAlphaProperty_ms_RTTI

// @f4 0x142aeefe0
namespace ns_init_NiAlphaProperty_ms_spDefault {
void atexit_NiAlphaProperty_ms_spDefault();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_NiAlphaProperty_ms_spDefault()
{
    atexit_atonexit(atexit_NiAlphaProperty_ms_spDefault);
}
}   // namespace ns_init_NiAlphaProperty_ms_spDefault
