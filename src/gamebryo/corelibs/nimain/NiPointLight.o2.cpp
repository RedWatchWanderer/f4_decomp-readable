// Functions of gamebryo/corelibs/nimain/NiPointLight in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x142aeee20
namespace ns_init_NiPointLight_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPointLight_ms_RTTI;
extern TypeInfo NiLight_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPointLight type by name.  src: STRING "NiPointLight"
void init_NiPointLight_ms_RTTI()
{
    NiRTTI_ctor(&NiPointLight_ms_RTTI, "NiPointLight", &NiLight_ms_RTTI);
}
}   // namespace ns_init_NiPointLight_ms_RTTI
