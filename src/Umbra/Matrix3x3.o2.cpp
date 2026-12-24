// Functions of Umbra/Matrix3x3 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <xmmintrin.h>

// @f4 0x1428fb680
namespace ns_Umbra_Matrix3x3_transform {
struct Vector3
{
    float x, y, z;

    Vector3(float xValue, float yValue, float zValue)
        : x(xValue), y(yValue), z(zValue) {}
};

struct Matrix3
{
    Vector3 row0, row1, row2;
    Vector3 Umbra_Matrix3x3_transform(const Vector3& v) const;
};

Vector3 Matrix3::Umbra_Matrix3x3_transform(const Vector3& v) const
{
    return Vector3(
        row0.x * v.x + row0.y * v.y + row0.z * v.z,
        row1.x * v.x + row1.y * v.y + row1.z * v.z,
        row2.x * v.x + row2.y * v.y + row2.z * v.z);
}
}   // namespace ns_Umbra_Matrix3x3_transform
