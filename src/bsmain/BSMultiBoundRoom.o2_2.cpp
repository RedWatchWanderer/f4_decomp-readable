// Functions of bsmain/BSMultiBoundRoom in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142af4600
namespace ns_init_BSMultiBoundRoom_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSMultiBoundRoom_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSMultiBoundRoom type by name.  src: STRING "BSMultiBoundRoom"
void init_BSMultiBoundRoom_ms_RTTI()
{
    NiRTTI_ctor(&BSMultiBoundRoom_ms_RTTI, "BSMultiBoundRoom", &NiObject_ms_RTTI);
}
}   // namespace ns_init_BSMultiBoundRoom_ms_RTTI
