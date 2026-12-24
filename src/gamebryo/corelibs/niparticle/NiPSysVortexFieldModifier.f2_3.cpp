// Functions of gamebryo/corelibs/niparticle/NiPSysVortexFieldModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiAVObject.h"
#include "NiTransform.h"
#include <DirectXMath.h>
#include <math.h>

// @f4 0x141c7bce0
namespace ns_NiPSysVortexFieldModifier_IsEqual {
// NiPSysVortexFieldModifier::IsEqual (vtable slot 31): equal when the base class data matches and
// the NiPSysVortexFieldModifier fields are the same.

struct NiPSysVortexFieldModifier
{
	char pad00[0x50];
	float field50;  // +0x50
	float field54;  // +0x54
	float field58;  // +0x58
};

bool NiPSysFieldModifier_IsEqual(NiPSysVortexFieldModifier* self, NiPSysVortexFieldModifier* other);

bool NiPSysVortexFieldModifier_IsEqual(NiPSysVortexFieldModifier* self, NiPSysVortexFieldModifier* other)
{
	return NiPSysFieldModifier_IsEqual(self, other) && other->field50 == self->field50 && other->field54 == self->field54 && other->field58 == self->field58;
}
}   // namespace ns_NiPSysVortexFieldModifier_IsEqual
