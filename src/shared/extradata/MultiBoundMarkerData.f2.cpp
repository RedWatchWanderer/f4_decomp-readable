// Functions of shared/extradata/MultiBoundMarkerData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x1400dee20  shared/extradata/MultiBoundMarkerData.cpp:91
struct MultiBoundMarkerData
{
    float HalfExtents_x;
    float HalfExtents_y;
    float HalfExtents_z;
};

extern "C" bool MultiBoundMarkerData_Compare(MultiBoundMarkerData* self, MultiBoundMarkerData* apCompare)
{
    if (apCompare != nullptr &&
        self->HalfExtents_x == apCompare->HalfExtents_x &&
        self->HalfExtents_y == apCompare->HalfExtents_y &&
        self->HalfExtents_z == apCompare->HalfExtents_z)
    {
        return false;
    }

    return true;
}

// @f4 0x1400dee70  shared/extradata/MultiBoundMarkerData.cpp:112
namespace ns_Vector_IsUnset {
struct MultiBoundMarkerData { NiPoint3 HalfExtents; };   // the members used here

// The "not set" sentinel component, 100.0f.
// src: reasoned name
extern "C" const float MultiBoundMarkerData_DefHalfExtents;
extern "C" const float MultiBoundMarkerData_DefHalfExtents_y;
extern "C" const float MultiBoundMarkerData_DefHalfExtents_z;

// Tells whether the vector still holds the sentinel value.
// src: reasoned name
bool Vector_IsUnset(const MultiBoundMarkerData* value)
{
    return value->HalfExtents.x == MultiBoundMarkerData_DefHalfExtents &&
           value->HalfExtents.y == MultiBoundMarkerData_DefHalfExtents_y &&
           value->HalfExtents.z == MultiBoundMarkerData_DefHalfExtents_z;
}
}   // namespace ns_Vector_IsUnset
