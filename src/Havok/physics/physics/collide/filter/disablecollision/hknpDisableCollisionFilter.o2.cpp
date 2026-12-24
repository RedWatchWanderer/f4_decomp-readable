// Functions of Havok/physics/physics/collide/filter/disablecollision/hknpDisableCollisionFilter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x142b14e50
namespace ns_init_hknpDisableCollisionFilter_g_instance {
struct GlobalObject;
extern GlobalObject hknpDisableCollisionFilter_g_instance;
void hknpDisableCollisionFilter_ctor_void(GlobalObject* object);
void atexit_hknpDisableCollisionFilter_g_instance();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_hknpDisableCollisionFilter_g_instance()
{
    hknpDisableCollisionFilter_ctor_void(&hknpDisableCollisionFilter_g_instance);
    return atexit_atonexit(atexit_hknpDisableCollisionFilter_g_instance);
}
}   // namespace ns_init_hknpDisableCollisionFilter_g_instance
