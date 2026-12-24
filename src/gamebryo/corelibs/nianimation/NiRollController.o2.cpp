// Functions of gamebryo/corelibs/nianimation/NiRollController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142af1bd0
namespace ns_init_NiRollController_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiRollController_ms_RTTI;
extern TypeInfo NiFloatController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiRollController type by name.  src: STRING "NiRollController"
void init_NiRollController_ms_RTTI()
{
    NiRTTI_ctor(&NiRollController_ms_RTTI, "NiRollController", &NiFloatController_ms_RTTI);
}
}   // namespace ns_init_NiRollController_ms_RTTI
