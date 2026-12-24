// Functions of Havok/behavior/behavior/classes/reflections/hkbExtractRagdollPoseModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>
#include <cstdint>
#include "hkPlanarPrelude.h"

// @f4 0x141de3520
namespace ns_finishLoadedObjecthkbExtractRagdollPoseModifier {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbExtractRagdollPoseModifier_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkbExtractRagdollPoseModifier(void* apThis)
{
	if (apThis)
		hkbExtractRagdollPoseModifier_ctor_hkFinishLoadedObjectFlag(apThis);
}
}   // namespace ns_finishLoadedObjecthkbExtractRagdollPoseModifier

// @f4 0x141de3540
namespace ns_cleanupLoadedObjecthkbExtractRagdollPoseModifier {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbExtractRagdollPoseModifier(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbExtractRagdollPoseModifier

// @f4 0x141de3550
namespace ns_getVtablehkbExtractRagdollPoseModifier {
// src: REASONED 0x141de3550

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag(bool finishing) : m_finishing(finishing) {}

    bool m_finishing;
};

class hkbExtractRagdollPoseModifier
{
public:
    hkbExtractRagdollPoseModifier(hkFinishLoadedObjectFlag flag);

    void* m_name;
    unsigned char m_reserved[88];
};

void* getDefaulthkbExtractRagdollPoseModifierName()
{
    hkbExtractRagdollPoseModifier data(hkFinishLoadedObjectFlag(false));
    return data.m_name;
}
}   // namespace ns_getVtablehkbExtractRagdollPoseModifier
