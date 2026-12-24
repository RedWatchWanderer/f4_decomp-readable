// Functions of gamebryo/corelibs/nimain/NiGeometryData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x142aef0b0
namespace ns_init_NiGeometryData_ms_RTTI {
struct TypeInfo;

extern TypeInfo NiObject_ms_RTTI;
extern TypeInfo NiGeometryData_ms_RTTI;

void NiRTTI_ctor(TypeInfo* type, const char* name, const TypeInfo* parent);

void init_NiGeometryData_ms_RTTI()
{
    NiRTTI_ctor(&NiGeometryData_ms_RTTI, "NiGeometryData", &NiObject_ms_RTTI);
}
}   // namespace ns_init_NiGeometryData_ms_RTTI
