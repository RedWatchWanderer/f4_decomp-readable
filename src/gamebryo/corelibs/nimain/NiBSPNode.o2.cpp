// Functions of gamebryo/corelibs/nimain/NiBSPNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x142aefe70
namespace ns_init_NiBSPNode_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBSPNode_ms_RTTI;
extern TypeInfo NiNode_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBSPNode type by name.  src: STRING "NiBSPNode"
void init_NiBSPNode_ms_RTTI()
{
    NiRTTI_ctor(&NiBSPNode_ms_RTTI, "NiBSPNode", &NiNode_ms_RTTI);
}
}   // namespace ns_init_NiBSPNode_ms_RTTI
