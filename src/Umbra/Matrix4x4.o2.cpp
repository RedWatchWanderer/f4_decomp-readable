// Functions of Umbra/Matrix4x4 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <cstdint>
#include <math.h>

// @f4 0x1428a90d0
namespace ns_Umbra_Matrix4x4_operator_assign {
namespace Umbra
{
class Matrix4x4
{
 public:
    Matrix4x4& operator=(const Matrix4x4& o);

    float m[4][4];
};

// src: PDB 1.10.155 0x1428a90d0 (Umbra::Matrix4x4::operator=)
Matrix4x4& Matrix4x4::operator=(const Matrix4x4& o)
{
    float* d = &m[0][0];
    const float* s = &o.m[0][0];
    for (int i = 0; i < 16; i++)
        d[i] = s[i];
    return *this;
}
}
}   // namespace ns_Umbra_Matrix4x4_operator_assign

// @f4 0x1428fb7b0
namespace ns_Umbra_Matrix4x4_transform {
struct Vector4
{
	Vector4() {}
	Vector4(float afX, float afY, float afZ, float afW) : x(afX), y(afY), z(afZ), w(afW) {}

	float x;
	float y;
	float z;
	float w;
};

struct Matrix4x4
{
	Vector4 transform(const Vector4& arVector) const;

	float m[4][4];
};

// Transforms a 4-component vector by the matrix rows.
Vector4 Matrix4x4::transform(const Vector4& arVector) const
{
	return Vector4(m[0][0] * arVector.x + m[0][1] * arVector.y + m[0][2] * arVector.z + m[0][3] * arVector.w,
		m[1][0] * arVector.x + m[1][1] * arVector.y + m[1][2] * arVector.z + m[1][3] * arVector.w,
		m[2][0] * arVector.x + m[2][1] * arVector.y + m[2][2] * arVector.z + m[2][3] * arVector.w,
		m[3][0] * arVector.x + m[3][1] * arVector.y + m[3][2] * arVector.z + m[3][3] * arVector.w);
}
}   // namespace ns_Umbra_Matrix4x4_transform

// @f4 0x1428fbb50
namespace ns_Umbra_Matrix4x4_transpose {
// src: reasoned name (Umbra visibility library): transposes a row-major 4x4 float matrix in place.
void UmbraMatrix4x4Transpose(float (*rows)[4])
{
    float t;
    t = rows[0][1]; rows[0][1] = rows[1][0]; rows[1][0] = t;
    t = rows[0][2]; rows[0][2] = rows[2][0]; rows[2][0] = t;
    t = rows[0][3]; rows[0][3] = rows[3][0]; rows[3][0] = t;
    t = rows[1][2]; rows[1][2] = rows[2][1]; rows[2][1] = t;
    t = rows[1][3]; rows[1][3] = rows[3][1]; rows[3][1] = t;
    t = rows[2][3]; rows[2][3] = rows[3][2]; rows[3][2] = t;
}
}   // namespace ns_Umbra_Matrix4x4_transpose
