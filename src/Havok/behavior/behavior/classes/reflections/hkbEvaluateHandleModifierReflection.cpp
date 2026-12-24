// Functions of Havok/behavior/behavior/classes/reflections/hkbEvaluateHandleModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x141de2670
namespace ns_finishLoadedObjecthkbEvaluateHandleModifier {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbEvaluateHandleModifier_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkbEvaluateHandleModifier(void* apThis)
{
	if (apThis)
		hkbEvaluateHandleModifier_ctor_hkFinishLoadedObjectFlag(apThis);
}
}   // namespace ns_finishLoadedObjecthkbEvaluateHandleModifier

// @f4 0x141de2690
namespace ns_cleanupLoadedObjecthkbEvaluateHandleModifier {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbEvaluateHandleModifier(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbEvaluateHandleModifier

// @f4 0x141de26a0
namespace ns_getVtablehkbEvaluateHandleModifier {
void hkbEvaluateHandleModifier_ctor_hkFinishLoadedObjectFlag(void* buffer, uint32_t flags);

void* getVtablehkbEvaluateHandleModifier()
{
    uint8_t buffer[0xF0];
    hkbEvaluateHandleModifier_ctor_hkFinishLoadedObjectFlag(buffer, 0);
    return *(void**)buffer;
}
}   // namespace ns_getVtablehkbEvaluateHandleModifier
