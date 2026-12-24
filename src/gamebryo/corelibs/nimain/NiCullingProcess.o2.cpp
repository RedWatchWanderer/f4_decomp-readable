// Functions of gamebryo/corelibs/nimain/NiCullingProcess in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x142aef610
namespace ns_init_NiCullingProcess_ms_RTTI {
extern unsigned char NiCullingProcess_ms_RTTI;
extern void NiRTTI_ctor(void* type, const char* name, void* parent);

// src: STRING "NiCullingProcess".
void RegisterNiCullingProcessType()
{
    NiRTTI_ctor(&NiCullingProcess_ms_RTTI, "NiCullingProcess", 0);
}
}   // namespace ns_init_NiCullingProcess_ms_RTTI
