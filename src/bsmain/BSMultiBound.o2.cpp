// Functions of bsmain/BSMultiBound in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142af45e0
namespace ns_init_BSMultiBound_ms_RTTI {
extern unsigned char NiObject_ms_RTTI;
extern unsigned char BSMultiBound_ms_RTTI;
extern void NiRTTI_ctor(void* registration, const char* name, void* type);
// src: executable string BSMultiBound identifies the registered type.
void RegisterBSMultiBoundType()
{
    NiRTTI_ctor(&BSMultiBound_ms_RTTI, "BSMultiBound", &NiObject_ms_RTTI);
}
}   // namespace ns_init_BSMultiBound_ms_RTTI
