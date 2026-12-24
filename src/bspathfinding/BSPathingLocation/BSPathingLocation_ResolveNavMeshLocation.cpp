#include "f4_common.h"

struct hkbCharacter;
struct hkbBehaviorGraph;
struct hkbNode;
struct BindingSet {
    uint8_t unk00[0x40];
    hkbBehaviorGraph* graph;
};
struct hkbVariableBindingSet;
bool BSNavmesh_IsWaterTriangle(hkbVariableBindingSet* set, uint16_t index);
bool BSNavmesh_ComputeTriangleZForLocation(hkbBehaviorGraph* graph, uint16_t index, struct hkbGeneratorRef* ref, void* value);
void BSNavmeshInfo_GetNavMesh_BSNavmesh(BindingSet* bindings, hkbVariableBindingSet** out);

struct hkbGeneratorRef {
    bool BSPathingLocation_ResolveNavMeshInfo_FindTriangleForLocationFilter();
    bool BSPathingLocation_ResolveNavMeshLocation_FindTriangleForLocationFilter(void* unused);

    uint64_t unk00;
    uint64_t value;
    BindingSet* bindings;
    uint64_t unk18;
    uint64_t unk20;
    uint16_t index;

    hkbBehaviorGraph* GetGraph() const { return bindings->graph; }
};

// True when the reference's variable can be bound.
bool hkbGeneratorRef::BSPathingLocation_ResolveNavMeshLocation_FindTriangleForLocationFilter(void* unused) {
    if (!BSPathingLocation_ResolveNavMeshInfo_FindTriangleForLocationFilter()) {
        return false;
    }
    if (!bindings || !bindings->graph) {
        return false;
    }
    if (index == 0xffff) {
        return false;
    }
    hkbVariableBindingSet* set;
    BSNavmeshInfo_GetNavMesh_BSNavmesh(bindings, &set);
    if ((set && BSNavmesh_IsWaterTriangle(set, index)) || BSNavmesh_ComputeTriangleZForLocation(GetGraph(), index, this, &value)) {
        return true;
    }
    return false;
}
