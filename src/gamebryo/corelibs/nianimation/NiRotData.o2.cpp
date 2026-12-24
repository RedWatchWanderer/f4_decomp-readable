// Functions of gamebryo/corelibs/nianimation/NiRotData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142af1c40
namespace ns_init_NiRotData_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiRotData_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiRotData type by name.  src: STRING "NiRotData"
void init_NiRotData_ms_RTTI()
{
    NiRTTI_ctor(&NiRotData_ms_RTTI, "NiRotData", &NiObject_ms_RTTI);
}
}   // namespace ns_init_NiRotData_ms_RTTI
