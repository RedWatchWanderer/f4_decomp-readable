// Functions of game/ai/movement/StaticAvoidNodeManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x140f4e4b0
namespace ns_Find_StaticAvoidNodeManager {
struct AvoidPoint {
    float x, y, z;
    unsigned nodeData;
    unsigned group;
};

struct AvoidPointList {
    AvoidPoint* data;
    unsigned capacity;
    unsigned allocationState;
    unsigned size;
};

int Find_StaticAvoidNodeManager(const AvoidPointList& points, const AvoidPoint& target, unsigned start, const float& distanceSquared) {
    int found = -1;
    unsigned size = points.size;
    for (unsigned i = start; i < size && found == -1; ++i) {
        const AvoidPoint& point = points.data[i];
        if (point.group == target.group) {
            float dx = target.x - point.x;
            float dy = target.y - point.y;
            float dz = target.z - point.z;
            if (dx * dx + dy * dy + dz * dz < distanceSquared)
                found = i;
        }
    }
    return found;
}
}   // namespace ns_Find_StaticAvoidNodeManager
