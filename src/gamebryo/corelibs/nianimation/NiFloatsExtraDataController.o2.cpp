// Functions of gamebryo/corelibs/nianimation/NiFloatsExtraDataController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142af17d0
namespace ns_init_NiFloatsExtraDataController_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiFloatsExtraDataController_ms_RTTI;
extern TypeInfo NiExtraDataController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiFloatsExtraDataController type by name.  src: STRING "NiFloatsExtraDataController"
void init_NiFloatsExtraDataController_ms_RTTI()
{
    NiRTTI_ctor(&NiFloatsExtraDataController_ms_RTTI, "NiFloatsExtraDataController", &NiExtraDataController_ms_RTTI);
}
}   // namespace ns_init_NiFloatsExtraDataController_ms_RTTI
