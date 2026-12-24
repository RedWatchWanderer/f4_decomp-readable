// Functions of bsshader/BSShaderMaterial in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x142b4be20
namespace ns_init_BSShaderMaterialExtraData_TagS {
class BSFixedString;

extern BSFixedString BSShaderMaterialExtraData_TagS;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_BSShaderMaterialExtraData_TagS();

// src: The initializer's string literal supplies the name.
void InitializeSMEDFixedString()
{
    BSFixedString_ctor_char(&BSShaderMaterialExtraData_TagS, "SMED");
    atexit_atonexit(atexit_BSShaderMaterialExtraData_TagS);
}
}   // namespace ns_init_BSShaderMaterialExtraData_TagS

// @f4 0x142b4be50
namespace ns_init_BSShaderMaterialExtraData_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSShaderMaterialExtraData_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSShaderMaterialExtraData type by name.  src: STRING "BSShaderMaterialExtraData"
void init_BSShaderMaterialExtraData_ms_RTTI()
{
    NiRTTI_ctor(&BSShaderMaterialExtraData_ms_RTTI, "BSShaderMaterialExtraData", &NiExtraData_ms_RTTI);
}
}   // namespace ns_init_BSShaderMaterialExtraData_ms_RTTI

// @f4 0x142c094b0
namespace ns_atexit_BSShaderMaterialExtraData_TagS {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSShaderMaterialExtraData_TagS;
void BSFixedString_dtor(void *object);

void atexit_BSShaderMaterialExtraData_TagS() { BSFixedString_dtor(&BSShaderMaterialExtraData_TagS); }
}   // namespace ns_atexit_BSShaderMaterialExtraData_TagS
