// Functions of gamebryo/corelibs/nimain/BSGeometrySegmentData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x142aeea80
namespace ns_init_BSGeometrySegmentFlagData_SegmentBoneDefaultC {
class BSFixedString;

extern BSFixedString BSGeometrySegmentFlagData_SegmentBoneDefaultC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_BSGeometrySegmentFlagData_SegmentBoneDefaultC();

// src: The initializer's string literal supplies the name.
void InitializeGenericFixedString()
{
    BSFixedString_ctor_char(&BSGeometrySegmentFlagData_SegmentBoneDefaultC, "Generic");
    atexit_atonexit(atexit_BSGeometrySegmentFlagData_SegmentBoneDefaultC);
}
}   // namespace ns_init_BSGeometrySegmentFlagData_SegmentBoneDefaultC

// @f4 0x142aeeab0
namespace ns_init_BSGeometrySegmentFlagData_SegmentBoneDisabledC {
class BSFixedString;

extern BSFixedString BSGeometrySegmentFlagData_SegmentBoneDisabledC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSGeometrySegmentFlagData_SegmentBoneDisabledC();
extern int atexit_atonexit(void (*cleanup)());

void init_BSGeometrySegmentFlagData_SegmentBoneDisabledC()
{
    BSFixedString_ctor_char(&BSGeometrySegmentFlagData_SegmentBoneDisabledC, "Disabled");
    atexit_atonexit(atexit_BSGeometrySegmentFlagData_SegmentBoneDisabledC);
}
}   // namespace ns_init_BSGeometrySegmentFlagData_SegmentBoneDisabledC

// @f4 0x142aeeae0
namespace ns_init_BSGeometrySegmentData_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSGeometrySegmentData_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSGeometrySegmentData type by name.  src: STRING "BSGeometrySegmentData"
void init_BSGeometrySegmentData_ms_RTTI()
{
    NiRTTI_ctor(&BSGeometrySegmentData_ms_RTTI, "BSGeometrySegmentData", &NiObject_ms_RTTI);
}
}   // namespace ns_init_BSGeometrySegmentData_ms_RTTI
