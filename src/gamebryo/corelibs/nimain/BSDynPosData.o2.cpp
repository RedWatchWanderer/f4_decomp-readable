// Functions of gamebryo/corelibs/nimain/BSDynPosData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x142aefa10
namespace ns_init_BSDynPosData_TagS {
class BSFixedString;

extern BSFixedString BSDynPosData_TagS;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_BSDynPosData_TagS();

// src: The initializer's string literal supplies the name.
void InitializeDynPosDataFixedString()
{
    BSFixedString_ctor_char(&BSDynPosData_TagS, "DynPosData");
    atexit_atonexit(atexit_BSDynPosData_TagS);
}
}   // namespace ns_init_BSDynPosData_TagS

// @f4 0x142aefa40
namespace ns_init_BSDynPosData_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSDynPosData_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSDynPosData type by name.  src: STRING "BSDynPosData"
void init_BSDynPosData_ms_RTTI()
{
    NiRTTI_ctor(&BSDynPosData_ms_RTTI, "BSDynPosData", &NiExtraData_ms_RTTI);
}
}   // namespace ns_init_BSDynPosData_ms_RTTI
