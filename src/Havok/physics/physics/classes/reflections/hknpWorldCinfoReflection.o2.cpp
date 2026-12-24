// Functions of Havok/physics/physics/classes/reflections/hknpWorldCinfoReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142b13350
namespace ns_init_hknpWorldCinfoClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;
struct hkClassInterface;
struct WorldDefaults;

extern hkClass hknpWorldCinfoClass;
extern const hkClassEnum hknpWorldCinfoEnums;
extern const hkClassMember hknpWorldCinfoClass_Members;
extern const WorldDefaults hknpWorldCinfo_Default;

hkClass* hkClass_ctor(hkClass* type, const char* name, const hkClass* parent, int32_t objectSize,
    const hkClassInterface* interfaces, int32_t interfaceCount, const hkClassEnum* enums, int32_t enumCount,
    const hkClassMember* members, int32_t memberCount, const void* defaults,
    const hkCustomAttributes* attributes, uint32_t flags, int32_t version);

void init_hknpWorldCinfoClass()
{
    hkClass_ctor(&hknpWorldCinfoClass, "hknpWorldCinfo", 0, 0x100,
        0, 0, &hknpWorldCinfoEnums, 3, &hknpWorldCinfoClass_Members, 37, &hknpWorldCinfo_Default, 0, 0, 5);
}
}   // namespace ns_init_hknpWorldCinfoClass

// @f4 0x142b133d0
namespace ns_init_hknpWorldCinfoClass_Members {
extern uint64_t hknpWorldCinfoSimulationTypeEnum;
extern uint64_t hknpWorldCinfoClass_Members_10_m_enum;
extern uint64_t hknpWorldCinfoLeavingBroadPhaseBehaviorEnum;
extern uint64_t hknpWorldCinfoClass_Members_15_m_enum;

// src: REASONED; Copies two static values in order.
void init_hknpWorldCinfoClass_Members() {
    hknpWorldCinfoClass_Members_10_m_enum = hknpWorldCinfoSimulationTypeEnum;
    hknpWorldCinfoClass_Members_15_m_enum = hknpWorldCinfoLeavingBroadPhaseBehaviorEnum;
}
}   // namespace ns_init_hknpWorldCinfoClass_Members
