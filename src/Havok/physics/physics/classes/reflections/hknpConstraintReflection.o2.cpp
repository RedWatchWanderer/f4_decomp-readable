// Functions of Havok/physics/physics/classes/reflections/hknpConstraintReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142ae9210
namespace ns_init_hknpConstraintClass {
extern unsigned char hknpConstraintEnums[];
extern unsigned char hknpConstraintClass_Members[];
extern unsigned char hknpConstraintClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpConstraintClass()
{
    hkClass_ctor(hknpConstraintClass, "hknpConstraint", 0, 56, 0, 0, hknpConstraintEnums, 1, hknpConstraintClass_Members, 15, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpConstraintClass

// @f4 0x142ae9280
namespace ns_init_hknpConstraintClass_Members {
extern uint64_t hknpConstraintFlagsEnumEnum;
extern uint64_t hknpConstraintClass_Members_5_m_enum;
extern uint64_t hkpConstraintDataConstraintTypeEnum;
extern uint64_t hknpConstraintClass_Members_6_m_enum;

// src: REASONED; Copies two static values in order.
void init_hknpConstraintClass_Members() {
    hknpConstraintClass_Members_5_m_enum = hknpConstraintFlagsEnumEnum;
    hknpConstraintClass_Members_6_m_enum = hkpConstraintDataConstraintTypeEnum;
}
}   // namespace ns_init_hknpConstraintClass_Members
