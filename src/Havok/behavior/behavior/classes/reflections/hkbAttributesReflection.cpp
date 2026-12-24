// Functions of Havok/behavior/behavior/classes/reflections/hkbAttributesReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142ae59d0
namespace ns_init_hkbRoleAttributeClass {
extern unsigned char hkbRoleAttributeEnums[];
extern unsigned char hkbRoleAttributeClass_Members[];
extern unsigned char hkbRoleAttributeClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbRoleAttributeClass()
{
    hkClass_ctor(hkbRoleAttributeClass, "hkbRoleAttribute", 0, 4, 0, 0, hkbRoleAttributeEnums, 2, hkbRoleAttributeClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbRoleAttributeClass

// @f4 0x142ae5a40
namespace ns_init_hkbRoleAttributeClass_Members {
extern uint64_t hkbRoleAttributeRoleEnum;
extern uint64_t hkbRoleAttributeClass_Members_0_m_enum;
extern uint64_t hkbRoleAttributeRoleFlagsEnum;
extern uint64_t hkbRoleAttributeClass_Members_1_m_enum;

// src: REASONED; Copies two static values in order.
void init_hkbRoleAttributeClass_Members() {
    hkbRoleAttributeClass_Members_0_m_enum = hkbRoleAttributeRoleEnum;
    hkbRoleAttributeClass_Members_1_m_enum = hkbRoleAttributeRoleFlagsEnum;
}
}   // namespace ns_init_hkbRoleAttributeClass_Members
