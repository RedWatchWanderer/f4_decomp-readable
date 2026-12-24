// Functions of shared/extradata/MultiBoundMarkerData in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1400dee20
namespace ns_MultiBoundMarkerData_Compare {
struct FloatCompareStruct
{
    float field_00;
    float field_04;
    float field_08;
};

extern "C" bool MultiBoundMarkerData_Compare(const FloatCompareStruct* self, const FloatCompareStruct* other)
{
    if (other != nullptr &&
        self->field_00 == other->field_00 &&
        self->field_04 == other->field_04 &&
        self->field_08 == other->field_08)
    {
        return false;
    }

    return true;
}
}   // namespace ns_MultiBoundMarkerData_Compare

// @f4 0x1400dee70
namespace ns_MultiBoundMarkerData_IsDefault {
// The "not set" sentinel component, 100.0f.
// src: reasoned name
extern "C" const float MultiBoundMarkerData_DefHalfExtents;
extern "C" const float MultiBoundMarkerData_DefHalfExtents_y;
extern "C" const float MultiBoundMarkerData_DefHalfExtents_z;

// Tells whether the vector still holds the sentinel value.
// src: reasoned name
bool Vector_IsUnset(const float* value)
{
    return value[0] == MultiBoundMarkerData_DefHalfExtents &&
           value[1] == MultiBoundMarkerData_DefHalfExtents_y &&
           value[2] == MultiBoundMarkerData_DefHalfExtents_z;
}
}   // namespace ns_MultiBoundMarkerData_IsDefault
