// Functions of bspathfinding/BSPathingNodeGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>

// @f4 0x142557be0
namespace ns_GroundPathRayValidator_ValidateCastResult {
struct GroundPathRayValidator;

extern const float real_43340000;  // the height tolerance

// src: RTTI (slot 2 of GroundPathRayValidator's vtable); the function's name is not known. Accepts the step when the
// height of the end point (+0x20) differs from the start point's (+0xC) by less than the tolerance real_43340000.
bool GroundPathRayValidator_ValidateCastResult(GroundPathRayValidator* object, const char* start, const char* end)
{
    return !(fabsf(*reinterpret_cast<const float*>(end + 0x20) - *reinterpret_cast<const float*>(start + 0xC)) >= real_43340000);
}
}   // namespace ns_GroundPathRayValidator_ValidateCastResult

// @f4 0x142557f50
namespace ns_PathSmootherAddNodeForWaterPath_operator_call {
struct Position { float x, y, z; };

struct Element
{
    Element(const Element& o)
        : target(o.target), id(o.id), count(o.count)
    {
        pos.x = o.pos.x;
        pos.y = o.pos.y;
        pos.z = o.pos.z;
    }

    void* target;               // 0x00
    uint16_t id;                // 0x08
    uint16_t pad0a;
    uint32_t pad0c;
    uint32_t count;             // 0x10
    uint32_t pad14;
    Position pos;     // 0x18
};

bool BSNavmeshMath_SnapPointToPlane(const Position* pos, void* a, void* b, float* out);
bool BSNavmesh_ComputeTriangleZForLocation(void* target, uint16_t id, const Position* pos, float* out);
void BSTArray_BSFastNavmeshEdgeLocation_BSScrapArrayAllocator_Add(void* self, const Element* element);

class Owner
{
public:
    char pad[0x40];
    void* first;    // 0x40
    void* second;   // 0x48
    bool PathSmootherAddNodeForWaterPath_operator_call(const Element* request);
};

bool Owner::PathSmootherAddNodeForWaterPath_operator_call(const Element* request)
{
    Element element(*request);
    float lowZ = element.pos.z;
    float highZ = element.pos.z;
    if (BSNavmeshMath_SnapPointToPlane(&element.pos, first, second, &lowZ)
        && BSNavmesh_ComputeTriangleZForLocation(request->target, request->id, &request->pos, &highZ)
        && lowZ < highZ)
        BSTArray_BSFastNavmeshEdgeLocation_BSScrapArrayAllocator_Add(this, &element);
    return true;
}
}   // namespace ns_PathSmootherAddNodeForWaterPath_operator_call
