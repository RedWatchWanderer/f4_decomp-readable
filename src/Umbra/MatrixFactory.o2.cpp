// Functions of Umbra/MatrixFactory in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <xmmintrin.h>

// @f4 0x1428fb040
namespace ns_Umbra_MatrixFactory_rotate {
struct Vector {
    float x, y, z;
    Vector(float x, float y, float z) : x(x), y(y), z(z) {}
};

struct Matrix4 {
    float m[4][4];
    void setAxis(unsigned column, const Vector& axis) {
        m[0][column] = axis.x;
        m[1][column] = axis.y;
        m[2][column] = axis.z;
    }

    Matrix4() {
        m[0][0] = 1.0f;
        m[0][1] = 0.0f;
        m[0][2] = 0.0f;
        m[0][3] = 0.0f;
        m[1][0] = 0.0f;
        m[1][1] = 1.0f;
        m[1][2] = 0.0f;
        m[1][3] = 0.0f;
        m[2][0] = 0.0f;
        m[2][1] = 0.0f;
        m[2][2] = 1.0f;
        m[2][3] = 0.0f;
        m[3][0] = 0.0f;
        m[3][1] = 0.0f;
        m[3][2] = 0.0f;
        m[3][3] = 1.0f;
    }
};

Matrix4 Umbra_MatrixFactory_rotate(float angle, float x, float y, float z) {
    Matrix4 result;
    if (angle == 0.0f || (x == 0.0f && y == 0.0f && z == 0.0f))
        return result;
    Vector axis(x, y, z);
    double squaredLength = x * x + y * y + z * z;
    if (squaredLength != 0.0) {
        double inverse = 1.0 / sqrt(squaredLength);
        axis.x = static_cast<float>(x * inverse);
        axis.y = static_cast<float>(y * inverse);
        axis.z = static_cast<float>(z * inverse);
    }
    float xy = axis.x * axis.y;
    float xz = axis.x * axis.z;
    float yz = axis.y * axis.z;
    const float c = cosf(angle);
    const float s = sinf(angle);
    const float t = 1.0f - c;
    float xx = axis.x * axis.x;
    float yy = axis.y * axis.y;
    float zz = axis.z * axis.z;
    result.setAxis(0, Vector(xx * t + c, t * xy + s * axis.z, t * xz - s * axis.y));
    result.setAxis(1, Vector(t * xy - s * axis.z, yy * t + c, t * yz + s * axis.x));
    result.setAxis(2, Vector(t * xz + s * axis.y, t * yz - s * axis.x, zz * t + c));
    result.m[0][3] = 0.0f;
    result.m[1][3] = 0.0f;
    result.m[2][3] = 0.0f;
    result.m[3][3] = 1.0f;
    return result;
}
}   // namespace ns_Umbra_MatrixFactory_rotate

// @f4 0x1428fb2d0
namespace ns_Umbra_MatrixFactory_rotateX {
namespace Umbra
{
class Matrix4x3
{
 public:
    Matrix4x3(float m00, float m01, float m02, float m03, float m10, float m11, float m12, float m13, float m20,
              float m21, float m22, float m23)
    {
        m[0][0] = m00;
        m[1][0] = m10;
        m[2][0] = m20;
        m[0][1] = m01;
        m[1][1] = m11;
        m[2][1] = m21;
        m[0][3] = m03;
        m[1][3] = m13;
        m[2][3] = m23;
        m[0][2] = m02;
        m[1][2] = m12;
        m[2][2] = m22;
    }

    float m[3][4];
};

class MatrixFactory
{
 public:
    static Matrix4x3 rotateX(float angle);
};

// src: PDB 1.10.155 0x1428fb2d0 (Umbra::MatrixFactory::rotateX)
Matrix4x3 MatrixFactory::rotateX(float angle)
{
    float s = sinf(angle);
    float c = cosf(angle);
    return Matrix4x3(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, c, s, 0.0f, 0.0f, -s, c, 0.0f);
}
}
}   // namespace ns_Umbra_MatrixFactory_rotateX

// @f4 0x1428fb350
namespace ns_Umbra_MatrixFactory_rotateY {
// Umbra_MatrixFactory_rotateY: sets this 3x3 matrix (rows padded to four floats) to a rotation of a_angle
// radians about the Y axis. Returns the matrix.

struct PaddedMatrix3
{
    PaddedMatrix3* Umbra_MatrixFactory_rotateY(float a_angle);

    float m[3][4];
};

PaddedMatrix3* PaddedMatrix3::Umbra_MatrixFactory_rotateY(float a_angle)
{
    float s = sinf(a_angle);
    float c = cosf(a_angle);
    m[2][0] = s;
    m[0][3] = 0.0f;
    m[1][0] = 0.0f;
    m[2][3] = 0.0f;
    m[0][1] = 0.0f;
    m[2][1] = 0.0f;
    m[0][0] = c;
    m[2][2] = c;
    m[0][2] = -s;
    m[1][2] = 0.0f;
    m[1][3] = 0.0f;
    m[1][1] = 1.0f;
    return this;
}
}   // namespace ns_Umbra_MatrixFactory_rotateY

// @f4 0x1428fb3c0
namespace ns_Umbra_MatrixFactory_rotateZ {
struct Rotation
{
    float m[12];
};

Rotation* Umbra_MatrixFactory_rotateZ(Rotation* r, float angle)
{
    float s = sinf(angle);
    float c = cosf(angle);
    r->m[4] = -s;
    r->m[1] = s;
    r->m[2] = r->m[3] = 0.0f;
    r->m[7] = r->m[8] = 0.0f;
    r->m[0] = c;
    r->m[5] = c;
    r->m[9] = 0.0f;
    r->m[6] = 0.0f;
    r->m[10] = 1.0f;
    r->m[11] = 0.0f;
    return r;
}
}   // namespace ns_Umbra_MatrixFactory_rotateZ
