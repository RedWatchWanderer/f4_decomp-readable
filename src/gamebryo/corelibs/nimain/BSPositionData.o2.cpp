// Functions of gamebryo/corelibs/nimain/BSPositionData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x142aeef00
namespace ns_init_BSPositionData_TagS {
class BSFixedString;

extern BSFixedString BSPositionData_TagS;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_BSPositionData_TagS();

// src: The initializer's string literal supplies the name.
void InitializeBSPosDataFixedString()
{
    BSFixedString_ctor_char(&BSPositionData_TagS, "BSPosData");
    atexit_atonexit(atexit_BSPositionData_TagS);
}
}   // namespace ns_init_BSPositionData_TagS

// @f4 0x142aeef30
namespace ns_init_BSPositionData_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSPositionData_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSPositionData type by name.  src: STRING "BSPositionData"
void init_BSPositionData_ms_RTTI()
{
    NiRTTI_ctor(&BSPositionData_ms_RTTI, "BSPositionData", &NiExtraData_ms_RTTI);
}
}   // namespace ns_init_BSPositionData_ms_RTTI
