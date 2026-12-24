// Functions of Havok/behavior/behavior/classes/reflections/hkbBehaviorGraphReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"

// @f4 0x1418ba960
namespace ns_finishLoadedObjecthkbBehaviorGraph {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbBehaviorGraph_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkbBehaviorGraph(void* apThis)
{
	if (apThis)
		hkbBehaviorGraph_ctor_hkFinishLoadedObjectFlag(apThis);
}
}   // namespace ns_finishLoadedObjecthkbBehaviorGraph

// @f4 0x1418ba980
namespace ns_cleanupLoadedObjecthkbBehaviorGraph {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbBehaviorGraph(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbBehaviorGraph

// @f4 0x1418ba990
namespace ns_getVtablehkbBehaviorGraph {
void hkbBehaviorGraph_ctor_hkFinishLoadedObjectFlag(void* pObject, int flag);

void* getVtablehkbBehaviorGraph()
{
    char object[0x1b0];
    hkbBehaviorGraph_ctor_hkFinishLoadedObjectFlag(object, 0);
    return *(void**)object;
}
}   // namespace ns_getVtablehkbBehaviorGraph
