// Functions of bspathfinding/BSPathingSpline in the original source (src: PDB 1.10.155).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <cfloat>

// @f4 0x1424d62b0
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_BSPathingSpline_FindTangentOnSpline {
#define NIPOINT3OPS_SPECIAL_MEMBERS

// src: PC_PDB_2019 (layout)
class BSPathingSpline
{
public:
    NiPoint3 c3;
    NiPoint3 c2;
    NiPoint3 c1;
    NiPoint3 c0;
    NiPoint3 SplineDelta;
    float fOneOverDeltaSqrXYLength;

    void FindTangentOnSpline(float afParameter, NiPoint3& arReturnTangent) const;
};

// src: PC_PDB_2019 0x1424d62b0
void BSPathingSpline::FindTangentOnSpline(float afParameter, NiPoint3& arReturnTangent) const
{
    arReturnTangent = (c3 * (afParameter * 3.0f) + c2 * 2.0f) * afParameter + c1;
    if (fOneOverDeltaSqrXYLength != FLT_MAX) {
        NiPoint3 tangent = arReturnTangent;
        arReturnTangent.z = (tangent.y * SplineDelta.y + tangent.x * SplineDelta.x) * SplineDelta.z * fOneOverDeltaSqrXYLength;
    }
}
}   // namespace ns_BSPathingSpline_FindTangentOnSpline
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
