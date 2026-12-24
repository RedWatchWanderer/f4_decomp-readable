// Functions of bsmain/BSMultiBoundAABB in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142af4620
namespace ns_init_BSMultiBoundAABB_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSMultiBoundAABB_ms_RTTI;
extern TypeInfo BSMultiBoundShape_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSMultiBoundAABB type by name.  src: STRING "BSMultiBoundAABB"
void init_BSMultiBoundAABB_ms_RTTI()
{
    NiRTTI_ctor(&BSMultiBoundAABB_ms_RTTI, "BSMultiBoundAABB", &BSMultiBoundShape_ms_RTTI);
}
}   // namespace ns_init_BSMultiBoundAABB_ms_RTTI
