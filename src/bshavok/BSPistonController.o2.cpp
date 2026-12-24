// Functions of bshavok/BSPistonController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x142af9270
namespace ns_init_BSPistonController_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSPistonController_ms_RTTI;
extern TypeInfo NiCollisionObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSPistonController type by name.  src: STRING "BSPistonController"
void init_BSPistonController_ms_RTTI()
{
    NiRTTI_ctor(&BSPistonController_ms_RTTI, "BSPistonController", &NiCollisionObject_ms_RTTI);
}
}   // namespace ns_init_BSPistonController_ms_RTTI
