// Functions of Umbra/Matrix4x3 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <xmmintrin.h>

// @f4 0x1428fb710
namespace ns_Umbra_Matrix4x3_transform {
// Umbra math types.  // src: PDB 1.10.155
namespace Umbra {
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Vector4 {
    float x;
    float y;
    float z;
    float w;
};

struct Matrix4x3 {
    Vector4 m[3];

    // Umbra::Matrix4x3::transform  // src: PDB 1.10.155
    Vector3 transform(const Vector3& v) const;
};

// Transforms a point by the affine 4x3 matrix.  // src: PDB 1.10.155
Vector3 Matrix4x3::transform(const Vector3& v) const
{
    Vector3 res;
    res.x = v.x * m[0].x + v.y * m[0].y + v.z * m[0].z + m[0].w;
    res.y = v.x * m[1].x + v.y * m[1].y + v.z * m[1].z + m[1].w;
    res.z = v.x * m[2].x + v.y * m[2].y + v.z * m[2].z + m[2].w;
    return res;
}
} // namespace Umbra
}   // namespace ns_Umbra_Matrix4x3_transform
