// Functions of Havok/cloth/cloth/classes/reflections/hclRuntimeConversionInfoReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>

// @f4 0x141e0a160
namespace ns_hclRuntimeConversionInfo_staticClass {
extern unsigned char hclRuntimeConversionInfoClass[];

void* hclRuntimeConversionInfo_staticClass()
{
    return hclRuntimeConversionInfoClass;
}
}   // namespace ns_hclRuntimeConversionInfo_staticClass

// @f4 0x141e0a170
namespace ns_hclRuntimeConversionInfo_SlotConversion_staticClass {
extern unsigned char hclRuntimeConversionInfoSlotConversionClass[];

void* hclRuntimeConversionInfo_SlotConversion_staticClass()
{
    return hclRuntimeConversionInfoSlotConversionClass;
}
}   // namespace ns_hclRuntimeConversionInfo_SlotConversion_staticClass

// @f4 0x141e0a180
namespace ns_hclRuntimeConversionInfo_ElementConversion_staticClass {
extern unsigned char hclRuntimeConversionInfoElementConversionClass[];

void* hclRuntimeConversionInfo_ElementConversion_staticClass()
{
    return hclRuntimeConversionInfoElementConversionClass;
}
}   // namespace ns_hclRuntimeConversionInfo_ElementConversion_staticClass

// @f4 0x141e0a190
namespace ns_cleanupLoadedObjecthclRuntimeConversionInfoSlotConversion {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthclRuntimeConversionInfoSlotConversion() {
}
}   // namespace ns_cleanupLoadedObjecthclRuntimeConversionInfoSlotConversion

// @f4 0x141e0a1a0
namespace ns_cleanupLoadedObjecthclRuntimeConversionInfoElementConversion {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthclRuntimeConversionInfoElementConversion() {
}
}   // namespace ns_cleanupLoadedObjecthclRuntimeConversionInfoElementConversion

// @f4 0x141e0a1b0
namespace ns_cleanupLoadedObjecthclRuntimeConversionInfo {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthclRuntimeConversionInfo() {
}
}   // namespace ns_cleanupLoadedObjecthclRuntimeConversionInfo

// @f4 0x142b13010
namespace ns_init_hclRuntimeConversionInfoClass {
extern unsigned char hclRuntimeConversionInfoEnums[];
extern unsigned char hclRuntimeConversionInfoClass_Members[];
extern unsigned char hclRuntimeConversionInfoClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclRuntimeConversionInfoClass()
{
    hkClass_ctor(hclRuntimeConversionInfoClass, "hclRuntimeConversionInfo", 0, 42, 0, 0, hclRuntimeConversionInfoEnums, 1, hclRuntimeConversionInfoClass_Members, 4, 0, 0, 0, 0);
}
}   // namespace ns_init_hclRuntimeConversionInfoClass

// @f4 0x142b13080
namespace ns_init_hclRuntimeConversionInfoElementConversionClass {
extern unsigned char hclRuntimeConversionInfo_ElementConversionClass_Members[];
extern unsigned char hclRuntimeConversionInfoElementConversionClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclRuntimeConversionInfoElementConversionClass()
{
    hkClass_ctor(hclRuntimeConversionInfoElementConversionClass, "hclRuntimeConversionInfoElementConversion", 0, 3, 0, 0, 0, 0, hclRuntimeConversionInfo_ElementConversionClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hclRuntimeConversionInfoElementConversionClass

// @f4 0x142b130e0
namespace ns_init_hclRuntimeConversionInfoSlotConversionClass {
extern unsigned char hclRuntimeConversionInfo_SlotConversionClass_Members[];
extern unsigned char hclRuntimeConversionInfoSlotConversionClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclRuntimeConversionInfoSlotConversionClass()
{
    hkClass_ctor(hclRuntimeConversionInfoSlotConversionClass, "hclRuntimeConversionInfoSlotConversion", 0, 7, 0, 0, 0, 0, hclRuntimeConversionInfo_SlotConversionClass_Members, 4, 0, 0, 0, 0);
}
}   // namespace ns_init_hclRuntimeConversionInfoSlotConversionClass

// @f4 0x142b13140
namespace ns_init_hclRuntimeConversionInfo_ElementConversionClass_Members {
extern uint64_t hclRuntimeConversionInfoVectorConversionEnum;
extern uint64_t hclRuntimeConversionInfo_ElementConversionClass_Members_2_m_enum;

void init_hclRuntimeConversionInfo_ElementConversionClass_Members()
{
    hclRuntimeConversionInfo_ElementConversionClass_Members_2_m_enum = hclRuntimeConversionInfoVectorConversionEnum;
}
}   // namespace ns_init_hclRuntimeConversionInfo_ElementConversionClass_Members
