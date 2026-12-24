// Functions of bsshader/shaders/BSSkyShaderProperty in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x142b4df00
namespace ns_init_BSSkyShaderProperty_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSSkyShaderProperty_ms_RTTI;
extern TypeInfo BSShaderProperty_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSSkyShaderProperty type by name.  src: STRING "BSSkyShaderProperty"
void init_BSSkyShaderProperty_ms_RTTI()
{
    NiRTTI_ctor(&BSSkyShaderProperty_ms_RTTI, "BSSkyShaderProperty", &BSShaderProperty_ms_RTTI);
}
}   // namespace ns_init_BSSkyShaderProperty_ms_RTTI
