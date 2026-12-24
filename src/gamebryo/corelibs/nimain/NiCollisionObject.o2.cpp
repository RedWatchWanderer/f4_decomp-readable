// Functions of gamebryo/corelibs/nimain/NiCollisionObject in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142b51400
namespace ns_init_NiCollisionObject_ms_RTTI {
struct NiRTTI;

extern NiRTTI NiObject_ms_RTTI;
extern NiRTTI NiCollisionObject_ms_RTTI;

void NiRTTI_ctor(NiRTTI* type, const char* name, const NiRTTI* parent);

void init_NiCollisionObject_ms_RTTI()
{
    NiRTTI_ctor(&NiCollisionObject_ms_RTTI, "NiCollisionObject", &NiObject_ms_RTTI);
}
}   // namespace ns_init_NiCollisionObject_ms_RTTI
