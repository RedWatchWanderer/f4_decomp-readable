// Functions of Havok/behavior/behavior/classes/reflections/hkbComputeRotationToTargetModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x141de1540
namespace ns_getVtablehkbComputeRotationToTargetModifier {
class hkFinishLoadedObjectFlag
{
public:
	hkFinishLoadedObjectFlag() : m_finishing(0) {}
	int m_finishing;
};

class hkbComputeRotationToTargetModifier
{
public:
	hkbComputeRotationToTargetModifier(hkFinishLoadedObjectFlag flag);
	char pad[0xd0];
};

// src: PC_PDB_2019 0x141de1540
void* getVtablehkbComputeRotationToTargetModifier()
{
	union { void* ptr; char buf[sizeof(hkbComputeRotationToTargetModifier)]; } u;
	hkFinishLoadedObjectFlag f;
	new (u.buf) hkbComputeRotationToTargetModifier(f);
	return u.ptr;
}
}   // namespace ns_getVtablehkbComputeRotationToTargetModifier
