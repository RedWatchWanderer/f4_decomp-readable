// Functions of gamebryo/corelibs/nimain/NiIntegersExtraData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x142aef5f0
namespace ns_init_NiIntegersExtraData_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiIntegersExtraData_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiIntegersExtraData type by name.  src: STRING "NiIntegersExtraData"
void init_NiIntegersExtraData_ms_RTTI()
{
    NiRTTI_ctor(&NiIntegersExtraData_ms_RTTI, "NiIntegersExtraData", &NiExtraData_ms_RTTI);
}
}   // namespace ns_init_NiIntegersExtraData_ms_RTTI
