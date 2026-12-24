// Functions of Havok/physics/physics/classes/reflections/hknpVehicleSuspensionReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141e02140
namespace ns_cleanupLoadedObjecthknpVehicleSuspensionSuspensionWheelParameters {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthknpVehicleSuspensionSuspensionWheelParameters()
{
}
}   // namespace ns_cleanupLoadedObjecthknpVehicleSuspensionSuspensionWheelParameters

// @f4 0x142b0eae0
namespace ns_init_hknpVehicleSuspensionClass {
extern unsigned char hknpVehicleSuspensionClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hknpVehicleSuspensionClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpVehicleSuspensionClass()
{
    hkClass_ctor(hknpVehicleSuspensionClass, "hknpVehicleSuspension", hkReferencedObjectClass_2, 32, 0, 0, 0, 0, hknpVehicleSuspensionClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpVehicleSuspensionClass

// @f4 0x142b0eb50
namespace ns_init_hknpVehicleSuspensionSuspensionWheelParametersClass {
extern unsigned char hknpVehicleSuspension_SuspensionWheelParametersClass_Members[];
extern unsigned char hknpVehicleSuspensionSuspensionWheelParametersClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpVehicleSuspensionSuspensionWheelParametersClass()
{
    hkClass_ctor(hknpVehicleSuspensionSuspensionWheelParametersClass, "hknpVehicleSuspensionSuspensionWheelParameters", 0, 48, 0, 0, 0, 0, hknpVehicleSuspension_SuspensionWheelParametersClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpVehicleSuspensionSuspensionWheelParametersClass
