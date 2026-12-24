// Functions of bsshader/BSLightingShaderPropertyFloatController in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142b4fb60
namespace ns_init_BSLightingShaderPropertyFloatController_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSLightingShaderPropertyFloatController_ms_RTTI;
extern TypeInfo NiFloatInterpController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSLightingShaderPropertyFloatController type by name.  src: STRING "BSLightingShaderPropertyFloatController"
void init_BSLightingShaderPropertyFloatController_ms_RTTI()
{
    NiRTTI_ctor(&BSLightingShaderPropertyFloatController_ms_RTTI, "BSLightingShaderPropertyFloatController", &NiFloatInterpController_ms_RTTI);
}
}   // namespace ns_init_BSLightingShaderPropertyFloatController_ms_RTTI
