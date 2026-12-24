// Functions of gamebryo/corelibs/nimain/NiAVObjectPalette in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "MemoryManager.h"
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x141bc9a70
namespace ns_NiAVObjectPalette_CopyMembers {
void NiObject_CopyMembers();

void NiAVObjectPalette_CopyMembers(void)
{
    NiObject_CopyMembers();
    return;
}
}   // namespace ns_NiAVObjectPalette_CopyMembers

// @f4 0x141bc9a80
namespace ns_NiAVObjectPalette_LoadBinary {
void NiObject_LoadBinary();

void NiAVObjectPalette_LoadBinary(void)
{
    NiObject_LoadBinary();
    return;
}
}   // namespace ns_NiAVObjectPalette_LoadBinary

// @f4 0x141bc9a90
namespace ns_NiAVObjectPalette_LinkObject {
void NiObject_LinkObject();

void NiAVObjectPalette_LinkObject(void)
{
    NiObject_LinkObject();
    return;
}
}   // namespace ns_NiAVObjectPalette_LinkObject

// @f4 0x141bc9aa0
namespace ns_NiAVObjectPalette_RegisterStreamables {
char NiObject_RegisterStreamables();

bool NiAVObjectPalette_RegisterStreamables()
{
    return NiObject_RegisterStreamables() != 0;
}
}   // namespace ns_NiAVObjectPalette_RegisterStreamables

// @f4 0x141bc9ac0
namespace ns_NiAVObjectPalette_SaveBinary {
void NiObject_SaveBinary();

void NiAVObjectPalette_SaveBinary(void)
{
    NiObject_SaveBinary();
    return;
}
}   // namespace ns_NiAVObjectPalette_SaveBinary

// @f4 0x141bc9ad0
namespace ns_NiAVObjectPalette_IsEqual {
unsigned char NiObject_IsEqual();

bool NiAVObjectPalette_IsEqual()
{
    unsigned char result = NiObject_IsEqual();
    return result != 0;
}
}   // namespace ns_NiAVObjectPalette_IsEqual

// @f4 0x142aefad0
namespace ns_init_NiAVObjectPalette_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiAVObjectPalette_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiAVObjectPalette type by name.  src: STRING "NiAVObjectPalette"
void init_NiAVObjectPalette_ms_RTTI()
{
    NiRTTI_ctor(&NiAVObjectPalette_ms_RTTI, "NiAVObjectPalette", &NiObject_ms_RTTI);
}
}   // namespace ns_init_NiAVObjectPalette_ms_RTTI
