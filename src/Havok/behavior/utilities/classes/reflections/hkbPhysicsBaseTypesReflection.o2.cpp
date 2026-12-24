// Functions of Havok/behavior/utilities/classes/reflections/hkbPhysicsBaseTypesReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142ae53c0
namespace ns_init_hkbCharacterControllerSetupClass {
extern unsigned char hkbCharacterControllerSetupClass_Members[];
extern unsigned char hkbCharacterControllerSetupClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbCharacterControllerSetupClass()
{
    hkClass_ctor(hkbCharacterControllerSetupClass, "hkbCharacterControllerSetup", 0, 40, 0, 0, 0, 0, hkbCharacterControllerSetupClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbCharacterControllerSetupClass

// @f4 0x142ae5420
namespace ns_init_hkbConstraintSetupClass {
extern unsigned char hkbConstraintSetupEnums[];
extern unsigned char hkbConstraintSetupClass_Members[];
extern unsigned char hkbConstraintSetupClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbConstraintSetupClass()
{
    hkClass_ctor(hkbConstraintSetupClass, "hkbConstraintSetup", 0, 1, 0, 0, hkbConstraintSetupEnums, 1, hkbConstraintSetupClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbConstraintSetupClass

// @f4 0x142ae5490
namespace ns_init_hkbConstraintSetupClass_Members {
extern uint64_t hkbConstraintSetupTypeEnum;
extern uint64_t hkbConstraintSetupClass_Members_0_m_enum;

void init_hkbConstraintSetupClass_Members()
{
    hkbConstraintSetupClass_Members_0_m_enum = hkbConstraintSetupTypeEnum;
}
}   // namespace ns_init_hkbConstraintSetupClass_Members

// @f4 0x142ae54a0
namespace ns_init_hkbRagdollControllerSetupClass {
extern unsigned char hkbRagdollControllerSetupEnums[];
extern unsigned char hkbRagdollControllerSetupClass_Members[];
extern unsigned char hkbRagdollControllerSetupClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbRagdollControllerSetupClass()
{
    hkClass_ctor(hkbRagdollControllerSetupClass, "hkbRagdollControllerSetup", 0, 1, 0, 0, hkbRagdollControllerSetupEnums, 1, hkbRagdollControllerSetupClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbRagdollControllerSetupClass

// @f4 0x142ae5510
namespace ns_init_hkbRagdollControllerSetupClass_Members {
extern uint64_t hkbRagdollControllerSetupTypeEnum;
extern uint64_t hkbRagdollControllerSetupClass_Members_0_m_enum;

void init_hkbRagdollControllerSetupClass_Members()
{
    hkbRagdollControllerSetupClass_Members_0_m_enum = hkbRagdollControllerSetupTypeEnum;
}
}   // namespace ns_init_hkbRagdollControllerSetupClass_Members

// @f4 0x142ae5520
namespace ns_init_hkbRigidBodySetupClass {
extern unsigned char hkbRigidBodySetupEnums[];
extern unsigned char hkbRigidBodySetup_Default[];
extern unsigned char hkbRigidBodySetupClass_Members[];
extern unsigned char hkbRigidBodySetupClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, int);

void init_hkbRigidBodySetupClass()
{
    hkClass_ctor(hkbRigidBodySetupClass, "hkbRigidBodySetup", 0, 32, 0, 0, hkbRigidBodySetupEnums, 1, hkbRigidBodySetupClass_Members, 3, hkbRigidBodySetup_Default, 0, 0, 0);
}
}   // namespace ns_init_hkbRigidBodySetupClass

// @f4 0x142ae5590
namespace ns_init_hkbRigidBodySetupClass_Members {
extern uint64_t hkbRigidBodySetupTypeEnum;
extern uint64_t hkbRigidBodySetupClass_Members_1_m_enum;

void init_hkbRigidBodySetupClass_Members()
{
    hkbRigidBodySetupClass_Members_1_m_enum = hkbRigidBodySetupTypeEnum;
}
}   // namespace ns_init_hkbRigidBodySetupClass_Members

// @f4 0x142ae55a0
namespace ns_init_hkbShapeSetupClass {
extern unsigned char hkbShapeSetupEnums[];
extern unsigned char hkbShapeSetup_Default[];
extern unsigned char hkbShapeSetupClass_Members[];
extern unsigned char hkbShapeSetupClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, int);

void init_hkbShapeSetupClass()
{
    hkClass_ctor(hkbShapeSetupClass, "hkbShapeSetup", 0, 24, 0, 0, hkbShapeSetupEnums, 1, hkbShapeSetupClass_Members, 4, hkbShapeSetup_Default, 0, 0, 0);
}
}   // namespace ns_init_hkbShapeSetupClass

// @f4 0x142ae5610
namespace ns_init_hkbShapeSetupClass_Members {
extern uint64_t hkbShapeSetupTypeEnum;
extern uint64_t hkbShapeSetupClass_Members_3_m_enum;

void init_hkbShapeSetupClass_Members()
{
    hkbShapeSetupClass_Members_3_m_enum = hkbShapeSetupTypeEnum;
}
}   // namespace ns_init_hkbShapeSetupClass_Members
