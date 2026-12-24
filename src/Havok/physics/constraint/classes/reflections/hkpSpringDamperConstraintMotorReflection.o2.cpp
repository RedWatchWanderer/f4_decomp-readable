// Functions of Havok/physics/constraint/classes/reflections/hkpSpringDamperConstraintMotorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142afbc70
namespace ns_init_hkpSpringDamperConstraintMotorClass {
extern unsigned char hkpSpringDamperConstraintMotorClass_Members[];
extern unsigned char hkpLimitedForceConstraintMotorClass[];
extern unsigned char hkpSpringDamperConstraintMotorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpSpringDamperConstraintMotorClass()
{
    hkClass_ctor(hkpSpringDamperConstraintMotorClass, "hkpSpringDamperConstraintMotor", hkpLimitedForceConstraintMotorClass, 40, 0, 0, 0, 0, hkpSpringDamperConstraintMotorClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hkpSpringDamperConstraintMotorClass

// @f4 0x142afbce0
namespace ns_init_hkpSpringDamperConstraintMotorTypeInfo {
extern uint64_t hkpSpringDamperConstraintMotorTypeInfo_m_size;
extern const char* hkpSpringDamperConstraintMotorTypeInfo;
extern void* hkpSpringDamperConstraintMotorTypeInfo_m_vtable;
extern const char* hkpSpringDamperConstraintMotorTypeInfo_m_scopedName;
extern void (*hkpSpringDamperConstraintMotorTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkpSpringDamperConstraintMotorTypeInfo_m_cleanupLoadedObjectFunction)();

void* getVtablehkpSpringDamperConstraintMotor();
void finishLoadedObjecthkpSpringDamperConstraintMotor();
void cleanupLoadedObjecthkpSpringDamperConstraintMotor();

// Fills a global class descriptor record.
void init_hkpSpringDamperConstraintMotorTypeInfo()
{
    void* parent = getVtablehkpSpringDamperConstraintMotor();
    hkpSpringDamperConstraintMotorTypeInfo_m_size = 0x28;
    hkpSpringDamperConstraintMotorTypeInfo = "hkpSpringDamperConstraintMotor";
    hkpSpringDamperConstraintMotorTypeInfo_m_scopedName = "!hkpSpringDamperConstraintMotor";
    hkpSpringDamperConstraintMotorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkpSpringDamperConstraintMotor;
    hkpSpringDamperConstraintMotorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkpSpringDamperConstraintMotor;
    hkpSpringDamperConstraintMotorTypeInfo_m_vtable = parent;
}
}   // namespace ns_init_hkpSpringDamperConstraintMotorTypeInfo
