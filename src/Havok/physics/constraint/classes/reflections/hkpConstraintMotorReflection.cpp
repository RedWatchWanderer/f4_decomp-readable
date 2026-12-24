// Functions of Havok/physics/constraint/classes/reflections/hkpConstraintMotorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142b11770
namespace ns_init_hkpConstraintMotorClass {
extern unsigned char hkpConstraintMotorEnums[];
extern unsigned char hkpConstraintMotorClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkpConstraintMotorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpConstraintMotorClass()
{
    hkClass_ctor(hkpConstraintMotorClass, "hkpConstraintMotor", hkReferencedObjectClass_2, 24, 0, 0, hkpConstraintMotorEnums, 1, hkpConstraintMotorClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkpConstraintMotorClass

// @f4 0x142b117e0
namespace ns_init_hkpConstraintMotorClass_Members {
extern uint64_t hkpConstraintMotorMotorTypeEnum;
extern uint64_t hkpConstraintMotorClass_Members_0_m_enum;

void init_hkpConstraintMotorClass_Members()
{
    hkpConstraintMotorClass_Members_0_m_enum = hkpConstraintMotorMotorTypeEnum;
}
}   // namespace ns_init_hkpConstraintMotorClass_Members
