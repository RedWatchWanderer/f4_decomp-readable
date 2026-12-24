// Functions of Havok/physics/physics/classes/reflections/hknpBroadPhaseConfigReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <type_traits>
#include <emmintrin.h>
#include <xmmintrin.h>

// @f4 0x141dfffc0
namespace ns_cleanupLoadedObjecthknpBroadPhaseConfigLayer {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthknpBroadPhaseConfigLayer()
{
}
}   // namespace ns_cleanupLoadedObjecthknpBroadPhaseConfigLayer

// @f4 0x141dfffd0
namespace ns_finishLoadedObjecthknpDefaultBroadPhaseConfig {
void hknpDefaultBroadPhaseConfig_ctor_hkFinishLoadedObjectFlag(void* object);

// Hands the object to hknpDefaultBroadPhaseConfig_ctor_hkFinishLoadedObjectFlag unless it is null.
void finishLoadedObjecthknpDefaultBroadPhaseConfig(void* object)
{
    if (object) {
        hknpDefaultBroadPhaseConfig_ctor_hkFinishLoadedObjectFlag(object);
    }
}
}   // namespace ns_finishLoadedObjecthknpDefaultBroadPhaseConfig

// @f4 0x141dffff0
namespace ns_cleanupLoadedObjecthknpDefaultBroadPhaseConfig {
struct Object
{
    virtual void Call(uint32_t flags); // slot 0

    void cleanupLoadedObjecthknpDefaultBroadPhaseConfig();
};

// Calls virtual function 0 with 0.
void Object::cleanupLoadedObjecthknpDefaultBroadPhaseConfig()
{
    Call(0);
}
}   // namespace ns_cleanupLoadedObjecthknpDefaultBroadPhaseConfig
