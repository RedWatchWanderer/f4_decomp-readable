// Functions of Havok/behavior/behavior/classes/reflections/hkbBlenderGeneratorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <cstdint>
#include "havok_base.h"

// @f4 0x1419bda70
namespace ns_finishLoadedObjecthkbBlenderGeneratorChildInternalState {
void finishLoadedObjecthkbBlenderGeneratorChildInternalState()
{
}
}   // namespace ns_finishLoadedObjecthkbBlenderGeneratorChildInternalState

// @f4 0x1419bda80
namespace ns_cleanupLoadedObjecthkbBlenderGeneratorChildInternalState {
void cleanupLoadedObjecthkbBlenderGeneratorChildInternalState()
{
}
}   // namespace ns_cleanupLoadedObjecthkbBlenderGeneratorChildInternalState

// @f4 0x1419bda90
namespace ns_finishLoadedObjecthkbBlenderGenerator {
void hkbBlenderGenerator_ctor_hkFinishLoadedObjectFlag(void* object);

void finishLoadedObjecthkbBlenderGenerator(void* object)
{
    if (object != 0)
        hkbBlenderGenerator_ctor_hkFinishLoadedObjectFlag(object);
}
}   // namespace ns_finishLoadedObjecthkbBlenderGenerator

// @f4 0x1419bdab0
namespace ns_cleanupLoadedObjecthkbBlenderGenerator {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbBlenderGenerator(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbBlenderGenerator

// @f4 0x1419bdac0
namespace ns_getVtablehkbBlenderGenerator {
// src: PC_PDB_2019 0x1419bdac0

class hkFinishLoadedObjectFlag
{
public:
    int m_i;
};

class hkbBlenderGenerator
{
public:
    hkbBlenderGenerator(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0xE0];
};

void* getVtablehkbBlenderGenerator()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbBlenderGenerator shape(flag);
    return *(void**)&shape;
}
}   // namespace ns_getVtablehkbBlenderGenerator
