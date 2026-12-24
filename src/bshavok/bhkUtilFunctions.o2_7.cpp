// Functions of bshavok/bhkUtilFunctions in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include <stdlib.h>
#include <windows.h>
#include "BSTArray.h"
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x142af7aa0
namespace ns_init_bhkUtilFunctions_RagdollSkeletonData_sBonePrefixSC {
class BSFixedString;

extern BSFixedString bhkUtilFunctions_RagdollSkeletonData_sBonePrefixSC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_bhkUtilFunctions_RagdollSkeletonData_sBonePrefixSC();

// src: The initializer's string literal supplies the name.
void InitializeNPCFixedString()
{
    BSFixedString_ctor_char(&bhkUtilFunctions_RagdollSkeletonData_sBonePrefixSC, "NPC");
    atexit_atonexit(atexit_bhkUtilFunctions_RagdollSkeletonData_sBonePrefixSC);
}
}   // namespace ns_init_bhkUtilFunctions_RagdollSkeletonData_sBonePrefixSC

// @f4 0x142af7ad0
namespace ns_init_bhkConvert_fBS2HkScaleSC_bhkUtilFunctions {
extern float fHk2BSScaleSC_bhkUtilFunctions;
extern float fBS2HkScaleSC_bhkUtilFunctions;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_bhkUtilFunctions()
{
    fBS2HkScaleSC_bhkUtilFunctions = 1.0f / fHk2BSScaleSC_bhkUtilFunctions;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_bhkUtilFunctions

// @f4 0x142af7af0
namespace ns_init_bhkConvert_vBS2HkScaleSC_bhkUtilFunctions {
extern float fBS2HkScaleSC_bhkUtilFunctions;
extern float vBS2HkScaleSC_bhkUtilFunctions;
extern float vBS2HkScaleSC_m128_f32_1_bhkUtilFunctions;
extern float vBS2HkScaleSC_m128_f32_2_bhkUtilFunctions;

void init_bhkConvert_vBS2HkScaleSC_bhkUtilFunctions()
{
    const float initialValue = fBS2HkScaleSC_bhkUtilFunctions;
    vBS2HkScaleSC_bhkUtilFunctions = initialValue;
    vBS2HkScaleSC_m128_f32_1_bhkUtilFunctions = initialValue;
    vBS2HkScaleSC_m128_f32_2_bhkUtilFunctions = initialValue;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_bhkUtilFunctions
