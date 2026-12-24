// Functions of Havok/behavior/utilities/classes/reflections/hkbRadialSelectorGeneratorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <windows.h>

// @f4 0x141def410
namespace ns_cleanupLoadedObjecthkbRadialSelectorGeneratorGeneratorInfo {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkbRadialSelectorGeneratorGeneratorInfo() {
}
}   // namespace ns_cleanupLoadedObjecthkbRadialSelectorGeneratorGeneratorInfo

// @f4 0x141def420
namespace ns_cleanupLoadedObjecthkbRadialSelectorGeneratorGeneratorPair {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkbRadialSelectorGeneratorGeneratorPair() {
}
}   // namespace ns_cleanupLoadedObjecthkbRadialSelectorGeneratorGeneratorPair

// @f4 0x141def430
namespace ns_finishLoadedObjecthkbRadialSelectorGenerator {
void hkbRadialSelectorGenerator_ctor_hkFinishLoadedObjectFlag(void* object);

void finishLoadedObjecthkbRadialSelectorGenerator(void* object)
{
    if (object != 0)
        hkbRadialSelectorGenerator_ctor_hkFinishLoadedObjectFlag(object);
}
}   // namespace ns_finishLoadedObjecthkbRadialSelectorGenerator

// @f4 0x141def450
namespace ns_cleanupLoadedObjecthkbRadialSelectorGenerator {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbRadialSelectorGenerator(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbRadialSelectorGenerator

// @f4 0x141def460
namespace ns_getVtablehkbRadialSelectorGenerator {
// src: REASONED 0x141def460
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hkbRadialSelectorGenerator
{
public:
	hkbRadialSelectorGenerator(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0xb8];
};

void* getVtablehkbRadialSelectorGenerator()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hkbRadialSelectorGenerator obj(flag);
	return *(void**)(&obj);
}
}   // namespace ns_getVtablehkbRadialSelectorGenerator
