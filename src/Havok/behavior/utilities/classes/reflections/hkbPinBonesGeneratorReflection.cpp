// Functions of Havok/behavior/utilities/classes/reflections/hkbPinBonesGeneratorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <windows.h>
#include <new>

// @f4 0x141deea40
namespace ns_finishLoadedObjecthkbPinBonesGenerator {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbPinBonesGenerator_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkbPinBonesGenerator_hkbPinBonesGeneratorReflection(void* apThis)
{
	if (apThis)
		hkbPinBonesGenerator_ctor_hkFinishLoadedObjectFlag(apThis);
}
}   // namespace ns_finishLoadedObjecthkbPinBonesGenerator

// @f4 0x141deea60
namespace ns_cleanupLoadedObjecthkbPinBonesGenerator {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbPinBonesGenerator_hkbPinBonesGeneratorReflection(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbPinBonesGenerator

// @f4 0x141deea70
namespace ns_getVtablehkbPinBonesGenerator {
class hkFinishLoadedObjectFlag {
public:
    int m_finishing;
    hkFinishLoadedObjectFlag() : m_finishing(0) {}
};

class hkbPinBonesGenerator {
public:
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    hkbPinBonesGenerator(hkFinishLoadedObjectFlag flag) throw();
    char pad[0xB0];
};

// src: PC_PDB_2019 0x141deea70
const void* getVtablehkbPinBonesGenerator() {
    union {
        void* ptr;
        char buf[sizeof(hkbPinBonesGenerator)];
    } u;
    new (u.buf) hkbPinBonesGenerator(hkFinishLoadedObjectFlag());
    return u.ptr;
}
}   // namespace ns_getVtablehkbPinBonesGenerator
