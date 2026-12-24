// Functions of gamebryo/corelibs/nimain/NiFogProperty in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x142aeff40
namespace ns_init_NiFogProperty_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiFogProperty_ms_RTTI;
extern TypeInfo NiProperty_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiFogProperty type by name.  src: STRING "NiFogProperty"
void init_NiFogProperty_ms_RTTI()
{
    NiRTTI_ctor(&NiFogProperty_ms_RTTI, "NiFogProperty", &NiProperty_ms_RTTI);
}
}   // namespace ns_init_NiFogProperty_ms_RTTI

// @f4 0x142aeff60
namespace ns_init_NiFogProperty_ms_spDefault {
void atexit_NiFogProperty_ms_spDefault();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_NiFogProperty_ms_spDefault()
{
    atexit_atonexit(atexit_NiFogProperty_ms_spDefault);
}
}   // namespace ns_init_NiFogProperty_ms_spDefault
