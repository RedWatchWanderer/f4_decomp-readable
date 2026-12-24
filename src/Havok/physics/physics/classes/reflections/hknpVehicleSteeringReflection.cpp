// Functions of Havok/physics/physics/classes/reflections/hknpVehicleSteeringReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142b0ea80
namespace ns_init_hknpVehicleSteeringClass {
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hknpVehicleSteeringClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hknpVehicleSteeringClass()
{
    hkClass_ctor(hknpVehicleSteeringClass, "hknpVehicleSteering", hkReferencedObjectClass_2, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpVehicleSteeringClass
