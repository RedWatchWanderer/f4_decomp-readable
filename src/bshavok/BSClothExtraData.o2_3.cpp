// Functions of bshavok/BSClothExtraData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include <stdlib.h>
#include <windows.h>
#include "BSTArray.h"
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x142af7ed0
namespace ns_init_BSClothExtraData_ExtraDataStr {
class BSFixedString;

extern BSFixedString BSClothExtraData_ExtraDataStr;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_BSClothExtraData_ExtraDataStr();

// src: The initializer's string literal supplies the name.
void InitializeCEDFixedString()
{
    BSFixedString_ctor_char(&BSClothExtraData_ExtraDataStr, "CED");
    atexit_atonexit(atexit_BSClothExtraData_ExtraDataStr);
}
}   // namespace ns_init_BSClothExtraData_ExtraDataStr

// @f4 0x142af7f00
namespace ns_init_BSClothExtraData_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSClothExtraData_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSClothExtraData type by name.  src: STRING "BSClothExtraData"
void init_BSClothExtraData_ms_RTTI()
{
    NiRTTI_ctor(&BSClothExtraData_ms_RTTI, "BSClothExtraData", &NiExtraData_ms_RTTI);
}
}   // namespace ns_init_BSClothExtraData_ms_RTTI

// @f4 0x142af7f20
namespace ns_init_bhkConvert_fBS2HkScaleSC_BSClothExtraData {
extern float fHk2BSScaleSC_BSClothExtraData;
extern float fBS2HkScaleSC_BSClothExtraData;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BSClothExtraData()
{
    fBS2HkScaleSC_BSClothExtraData = 1.0f / fHk2BSScaleSC_BSClothExtraData;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BSClothExtraData

// @f4 0x142af7f40
namespace ns_init_bhkConvert_vBS2HkScaleSC_BSClothExtraData {
extern float fBS2HkScaleSC_BSClothExtraData;
extern float vBS2HkScaleSC_BSClothExtraData;
extern float vBS2HkScaleSC_m128_f32_1_BSClothExtraData;
extern float vBS2HkScaleSC_m128_f32_2_BSClothExtraData;

void init_bhkConvert_vBS2HkScaleSC_BSClothExtraData()
{
	vBS2HkScaleSC_BSClothExtraData = fBS2HkScaleSC_BSClothExtraData;
	vBS2HkScaleSC_m128_f32_1_BSClothExtraData = fBS2HkScaleSC_BSClothExtraData;
	vBS2HkScaleSC_m128_f32_2_BSClothExtraData = fBS2HkScaleSC_BSClothExtraData;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BSClothExtraData
