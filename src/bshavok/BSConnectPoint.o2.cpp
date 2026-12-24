// Functions of bshavok/BSConnectPoint in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include <stdlib.h>
#include <windows.h>
#include "BSTArray.h"
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x142af7300
namespace ns_init_BSConnectPoint_ChildOrigin_TagS {
class BSFixedString;

extern BSFixedString BSConnectPoint_ChildOrigin_TagS;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_BSConnectPoint_ChildOrigin_TagS();

// src: The initializer's string literal supplies the name.
void InitializeChildOriginFixedString()
{
    BSFixedString_ctor_char(&BSConnectPoint_ChildOrigin_TagS, "ChildOrigin");
    atexit_atonexit(atexit_BSConnectPoint_ChildOrigin_TagS);
}
}   // namespace ns_init_BSConnectPoint_ChildOrigin_TagS

// @f4 0x142af7330
namespace ns_init_BSConnectPoint_Children_TagS {
class BSFixedString;

extern BSFixedString BSConnectPoint_Children_TagS;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_BSConnectPoint_Children_TagS();

// src: The initializer's string literal supplies the name.
void InitializeCPTFixedString()
{
    BSFixedString_ctor_char(&BSConnectPoint_Children_TagS, "CPT");
    atexit_atonexit(atexit_BSConnectPoint_Children_TagS);
}
}   // namespace ns_init_BSConnectPoint_Children_TagS

// @f4 0x142af7360
namespace ns_init_BSConnectPoint_Parents_TagS {
class BSFixedString;

extern BSFixedString BSConnectPoint_Parents_TagS;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_BSConnectPoint_Parents_TagS();

// src: The initializer's string literal supplies the name.
void InitializeCPAFixedString()
{
    BSFixedString_ctor_char(&BSConnectPoint_Parents_TagS, "CPA");
    atexit_atonexit(atexit_BSConnectPoint_Parents_TagS);
}
}   // namespace ns_init_BSConnectPoint_Parents_TagS

// @f4 0x142af7390
namespace ns_init_BSConnectPoint_ChildOrigin_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSConnectPoint_ChildOrigin_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSConnectPoint::ChildOrigin type by name.  src: STRING "BSConnectPoint::ChildOrigin"
void init_BSConnectPoint_ChildOrigin_ms_RTTI()
{
    NiRTTI_ctor(&BSConnectPoint_ChildOrigin_ms_RTTI, "BSConnectPoint::ChildOrigin", &NiExtraData_ms_RTTI);
}
}   // namespace ns_init_BSConnectPoint_ChildOrigin_ms_RTTI

// @f4 0x142af73b0
namespace ns_init_BSConnectPoint_Children_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSConnectPoint_Children_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSConnectPoint::Children type by name.  src: STRING "BSConnectPoint::Children"
void init_BSConnectPoint_Children_ms_RTTI()
{
    NiRTTI_ctor(&BSConnectPoint_Children_ms_RTTI, "BSConnectPoint::Children", &NiExtraData_ms_RTTI);
}
}   // namespace ns_init_BSConnectPoint_Children_ms_RTTI

// @f4 0x142af73d0
namespace ns_init_BSConnectPoint_Parents_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSConnectPoint_Parents_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSConnectPoint::Parents type by name.  src: STRING "BSConnectPoint::Parents"
void init_BSConnectPoint_Parents_ms_RTTI()
{
    NiRTTI_ctor(&BSConnectPoint_Parents_ms_RTTI, "BSConnectPoint::Parents", &NiExtraData_ms_RTTI);
}
}   // namespace ns_init_BSConnectPoint_Parents_ms_RTTI
