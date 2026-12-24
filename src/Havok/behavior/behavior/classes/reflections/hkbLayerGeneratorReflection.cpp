// Functions of Havok/behavior/behavior/classes/reflections/hkbLayerGeneratorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "havok_base.h"
#include <windows.h>
#include <intrin.h>
#include <cstdint>

// @f4 0x141de4d50
namespace ns_finishLoadedObjecthkbLayerGeneratorLayerInternalState {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkbLayerGeneratorLayerInternalState() {
}
}   // namespace ns_finishLoadedObjecthkbLayerGeneratorLayerInternalState

// @f4 0x141de4d60
namespace ns_cleanupLoadedObjecthkbLayerGeneratorLayerInternalState {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkbLayerGeneratorLayerInternalState() {
}
}   // namespace ns_cleanupLoadedObjecthkbLayerGeneratorLayerInternalState

// @f4 0x141de4d70
namespace ns_finishLoadedObjecthkbLayerGenerator {
void hkbLayerGenerator_ctor_hkFinishLoadedObjectFlag(void* object);

void finishLoadedObjecthkbLayerGenerator(void* object)
{
    if (object != 0)
        hkbLayerGenerator_ctor_hkFinishLoadedObjectFlag(object);
}
}   // namespace ns_finishLoadedObjecthkbLayerGenerator

// @f4 0x141de4d90
namespace ns_cleanupLoadedObjecthkbLayerGenerator {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbLayerGenerator(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbLayerGenerator

// @f4 0x141de4da0
namespace ns_getVtablehkbLayerGenerator {
void hkbLayerGenerator_ctor_hkFinishLoadedObjectFlag(void* pObject, int flag);

void* getVtablehkbLayerGenerator()
{
    char object[0xc0];
    hkbLayerGenerator_ctor_hkFinishLoadedObjectFlag(object, 0);
    return *(void**)object;
}
}   // namespace ns_getVtablehkbLayerGenerator
