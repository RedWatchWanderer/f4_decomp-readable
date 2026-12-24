// Functions of bnet/Entitlements/Mapping in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <utility>
#include <vector>

// @f4 0x1426cf2b0
namespace ns_bnet_Entitlements_Mapping_ctor_bnet_Entitlements_Mapping {
struct Object {
    char pad00[0x728];
    void* extra;  // 728
};
void bnet_EntitlementsType_BaseMapping_ctor_bnet_EntitlementsType_BaseMapping(Object* object, Object* other);

// Copies through bnet_EntitlementsType_BaseMapping_ctor_bnet_EntitlementsType_BaseMapping, then the pointer at +0x728.
Object* bnet_Entitlements_Mapping_ctor_bnet_Entitlements_Mapping(Object* object, Object* other)
{
    bnet_EntitlementsType_BaseMapping_ctor_bnet_EntitlementsType_BaseMapping(object, other);
    object->extra = other->extra;
    return object;
}
}   // namespace ns_bnet_Entitlements_Mapping_ctor_bnet_Entitlements_Mapping

// @f4 0x1426cf2f0
namespace ns_bnet_Entitlements_Mapping_ctor_void {
void bnet_EntitlementsType_BaseMapping_ctor_void(void* apThis);

void* bnet_Entitlements_Mapping_ctor_void(void* apThis)
{
	bnet_EntitlementsType_BaseMapping_ctor_void(apThis);
	return apThis;
}
}   // namespace ns_bnet_Entitlements_Mapping_ctor_void
