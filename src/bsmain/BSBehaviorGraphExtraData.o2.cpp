// Functions of bsmain/BSBehaviorGraphExtraData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x142af4c10
namespace ns_init_BSBehaviorGraphExtraData_TagS {
class BSFixedString;

extern BSFixedString BSBehaviorGraphExtraData_TagS;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_BSBehaviorGraphExtraData_TagS();

// src: The initializer's string literal supplies the name.
void InitializeBGEDFixedString()
{
    BSFixedString_ctor_char(&BSBehaviorGraphExtraData_TagS, "BGED");
    atexit_atonexit(atexit_BSBehaviorGraphExtraData_TagS);
}
}   // namespace ns_init_BSBehaviorGraphExtraData_TagS

// @f4 0x142af4c40
namespace ns_init_BSBehaviorGraphExtraData_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSBehaviorGraphExtraData_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSBehaviorGraphExtraData type by name.  src: STRING "BSBehaviorGraphExtraData"
void init_BSBehaviorGraphExtraData_ms_RTTI()
{
    NiRTTI_ctor(&BSBehaviorGraphExtraData_ms_RTTI, "BSBehaviorGraphExtraData", &NiExtraData_ms_RTTI);
}
}   // namespace ns_init_BSBehaviorGraphExtraData_ms_RTTI

// @f4 0x142bfe6a0
namespace ns_atexit_BSBehaviorGraphExtraData_TagS {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSBehaviorGraphExtraData_TagS;
void BSFixedString_dtor(void *object);

void atexit_BSBehaviorGraphExtraData_TagS() { BSFixedString_dtor(&BSBehaviorGraphExtraData_TagS); }
}   // namespace ns_atexit_BSBehaviorGraphExtraData_TagS
