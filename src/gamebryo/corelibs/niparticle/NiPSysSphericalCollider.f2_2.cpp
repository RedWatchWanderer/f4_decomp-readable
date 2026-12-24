// Functions of gamebryo/corelibs/niparticle/NiPSysSphericalCollider in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include <xmmintrin.h>

// @f4 0x141c79d00
namespace ns_NiPSysSphericalCollider_IsEqual {
// NiPSysSphericalCollider::IsEqual (vtable slot 31): equal when the base
// collider data matches, both collider objects are equal (or both missing)
// and the radius is the same.
struct NiPSysSphericalCollider
{
	char pad00[0x40];
	NiObject* colliderObj;  // +0x40
	float radius;           // +0x48
};

bool NiPSysCollider_IsEqual(NiPSysSphericalCollider* self, NiPSysSphericalCollider* other);

bool NiPSysSphericalCollider_IsEqual(NiPSysSphericalCollider* self, NiPSysSphericalCollider* other)
{
	if (!NiPSysCollider_IsEqual(self, other))
		return false;
	if (self->colliderObj && !other->colliderObj || !self->colliderObj && other->colliderObj)
		return false;
	if (self->colliderObj && other->colliderObj && !self->colliderObj->IsEqual(other->colliderObj))
		return false;
	if (self->radius != other->radius)
		return false;
	return true;
}
}   // namespace ns_NiPSysSphericalCollider_IsEqual
