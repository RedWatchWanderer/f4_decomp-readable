// Functions of gamebryo/corelibs/nimain/NiAVObject in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x142aeec20
namespace ns_init_NiAVObject_NullBoundS {
extern float NiPoint3_ZERO_2;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern float NiAVObject_NullBoundS;
extern float NiAVObject_NullBoundS_m_kCenter_y;
extern float NiAVObject_NullBoundS_m_kCenter_z;

void init_NiAVObject_NullBoundS()
{
    NiAVObject_NullBoundS = NiPoint3_ZERO_2;
    NiAVObject_NullBoundS_m_kCenter_y = NiPoint3_ZERO_y;
    NiAVObject_NullBoundS_m_kCenter_z = NiPoint3_ZERO_z;
}
}   // namespace ns_init_NiAVObject_NullBoundS

// @f4 0x142aeec60
namespace ns_init_NiAVObject_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiAVObject_ms_RTTI;
extern TypeInfo NiObjectNET_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiAVObject type by name.  src: STRING "NiAVObject"
void init_NiAVObject_ms_RTTI()
{
    NiRTTI_ctor(&NiAVObject_ms_RTTI, "NiAVObject", &NiObjectNET_ms_RTTI);
}
}   // namespace ns_init_NiAVObject_ms_RTTI
