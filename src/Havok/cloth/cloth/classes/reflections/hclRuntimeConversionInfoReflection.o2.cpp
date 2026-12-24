// Functions of Havok/cloth/cloth/classes/reflections/hclRuntimeConversionInfoReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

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
