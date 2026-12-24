// Functions of Havok/common/geometryutilities/classes/reflections/hkInertiaTensorComputerReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141df1040
namespace ns_finishLoadedObjecthkMassProperties {
// Does nothing (an empty override or callback).
void finishLoadedObjecthkMassProperties()
{
}
}   // namespace ns_finishLoadedObjecthkMassProperties

// @f4 0x141df1050
namespace ns_cleanupLoadedObjecthkMassProperties {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkMassProperties()
{
}
}   // namespace ns_cleanupLoadedObjecthkMassProperties

// @f4 0x141df1060
namespace ns_hkMassProperties_ctor {
// Returns its argument unchanged.
void* hkMassProperties_ctor(void* object)
{
    return object;
}
}   // namespace ns_hkMassProperties_ctor

// @f4 0x141df1070
namespace ns_hkMassProperties_operator_new {
// Returns its second argument unchanged.
void* hkMassProperties_operator_new(void* object, void* value)
{
    return value;
}
}   // namespace ns_hkMassProperties_operator_new

// @f4 0x142b06b80
namespace ns_init_hkMassPropertiesClass {
extern unsigned char hkMassPropertiesClass_Members[];
extern unsigned char hkMassPropertiesClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkMassPropertiesClass()
{
    hkClass_ctor(hkMassPropertiesClass, "hkMassProperties", 0, 80, 0, 0, 0, 0, hkMassPropertiesClass_Members, 4, 0, 0, 0, 1);
}
}   // namespace ns_init_hkMassPropertiesClass
