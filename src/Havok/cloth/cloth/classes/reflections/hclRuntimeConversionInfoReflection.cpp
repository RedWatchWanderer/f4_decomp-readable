// Functions of Havok/cloth/cloth/classes/reflections/hclRuntimeConversionInfoReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>

// @f4 0x141e0a160
extern unsigned char hclRuntimeConversionInfoClass[];

void* hclRuntimeConversionInfo_staticClass()
{
    return hclRuntimeConversionInfoClass;
}

// @f4 0x141e0a170
extern unsigned char hclRuntimeConversionInfoSlotConversionClass[];

void* hclRuntimeConversionInfo_SlotConversion_staticClass()
{
    return hclRuntimeConversionInfoSlotConversionClass;
}

// @f4 0x141e0a180
extern unsigned char hclRuntimeConversionInfoElementConversionClass[];

void* hclRuntimeConversionInfo_ElementConversion_staticClass()
{
    return hclRuntimeConversionInfoElementConversionClass;
}

// @f4 0x141e0a190
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthclRuntimeConversionInfoSlotConversion() {
}

// @f4 0x141e0a1a0
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthclRuntimeConversionInfoElementConversion() {
}

// @f4 0x141e0a1b0
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthclRuntimeConversionInfo() {
}

// @f4 0x142b13010
extern unsigned char hclRuntimeConversionInfoEnums[];
extern unsigned char hclRuntimeConversionInfoClass_Members[];
extern unsigned char hclRuntimeConversionInfoClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclRuntimeConversionInfoClass()
{
    hkClass_ctor(hclRuntimeConversionInfoClass, "hclRuntimeConversionInfo", 0, 42, 0, 0, hclRuntimeConversionInfoEnums, 1, hclRuntimeConversionInfoClass_Members, 4, 0, 0, 0, 0);
}

// @f4 0x142b13080
extern unsigned char hclRuntimeConversionInfo_ElementConversionClass_Members[];
extern unsigned char hclRuntimeConversionInfoElementConversionClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclRuntimeConversionInfoElementConversionClass()
{
    hkClass_ctor(hclRuntimeConversionInfoElementConversionClass, "hclRuntimeConversionInfoElementConversion", 0, 3, 0, 0, 0, 0, hclRuntimeConversionInfo_ElementConversionClass_Members, 3, 0, 0, 0, 0);
}

// @f4 0x142b130e0
extern unsigned char hclRuntimeConversionInfo_SlotConversionClass_Members[];
extern unsigned char hclRuntimeConversionInfoSlotConversionClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclRuntimeConversionInfoSlotConversionClass()
{
    hkClass_ctor(hclRuntimeConversionInfoSlotConversionClass, "hclRuntimeConversionInfoSlotConversion", 0, 7, 0, 0, 0, 0, hclRuntimeConversionInfo_SlotConversionClass_Members, 4, 0, 0, 0, 0);
}

// @f4 0x142b13140
extern uint64_t hclRuntimeConversionInfoVectorConversionEnum;
extern uint64_t hclRuntimeConversionInfo_ElementConversionClass_Members_2_m_enum;

void init_hclRuntimeConversionInfo_ElementConversionClass_Members()
{
    hclRuntimeConversionInfo_ElementConversionClass_Members_2_m_enum = hclRuntimeConversionInfoVectorConversionEnum;
}
