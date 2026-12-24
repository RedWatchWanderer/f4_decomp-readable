// Functions of Umbra/MatrixFactory in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <math.h>

// @f4 0x1428f8ea0
namespace ns_Umbra_MatrixFactory_frustum_float_float_float {
extern float real_3f800000;
void Umbra_MatrixFactory_frustum_float_float_float_float(void* result, float a, float b, float c, float d);

// Builds the result through Umbra_MatrixFactory_frustum_float_float_float_float with 1 as the third value.
void* Umbra_MatrixFactory_frustum_float_float_float(void* result, float a, float b, float d)
{
    Umbra_MatrixFactory_frustum_float_float_float_float(result, a, real_3f800000, b, d);
    return result;
}
}   // namespace ns_Umbra_MatrixFactory_frustum_float_float_float

// @f4 0x1428f8ed0
namespace ns_Umbra_MatrixFactory_frustum_float_float_float_float {
// A 4x4 matrix.  src: reasoned
struct Matrix4 {
    float entry[4][4];
};

// Builds a perspective projection from a vertical field of view in degrees.  src: reasoned
Matrix4* Umbra_MatrixFactory_frustum_float_float_float_float(Matrix4* matrix, float fieldOfView, float aspect, float nearDistance, float farDistance)
{
    float angle = fieldOfView * 3.14159265f / 360.0f;
    float depth = 1.0f / (farDistance - nearDistance);
    matrix->entry[0][1] = 0.0f;
    matrix->entry[0][2] = 0.0f;
    matrix->entry[0][3] = 0.0f;
    matrix->entry[1][0] = 0.0f;
    matrix->entry[1][2] = 0.0f;
    matrix->entry[1][3] = 0.0f;
    matrix->entry[2][0] = 0.0f;
    matrix->entry[2][1] = 0.0f;
    matrix->entry[3][0] = 0.0f;
    matrix->entry[3][1] = 0.0f;
    float scale = 1.0f / tanf(angle);
    matrix->entry[0][0] = scale;
    matrix->entry[2][2] = (nearDistance + farDistance) * -1.0f * depth;
    matrix->entry[1][1] = scale / aspect;
    matrix->entry[2][3] = nearDistance * farDistance * -2.0f * depth;
    matrix->entry[3][2] = -1.0f;
    matrix->entry[3][3] = 0.0f;
    return matrix;
}
}   // namespace ns_Umbra_MatrixFactory_frustum_float_float_float_float

// @f4 0x1428f8fd0
namespace ns_Umbra_MatrixFactory_frustum_float_float_float_float_float_float {
namespace Umbra
{

class Vector4
{
public:
    float x;
    float y;
    float z;
    float w;

    Vector4(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
};

class Matrix4x4
{
public:
    float m[4][4];

    void setColumn(int c, const Vector4& v)
    {
        m[0][c] = v.x;
        m[1][c] = v.y;
        m[2][c] = v.z;
        m[3][c] = v.w;
    }
};

class MatrixFactory
{
public:
    static Matrix4x4 frustum(float left, float right, float bottom, float top, float nearPlane, float farPlane);
};

// Perspective projection frustum matrix (OpenGL clip space [-1, 1]).
// src: reasoned from adjacent Umbra::MatrixFactory::frustumInf (0x1428f90c0) and Umbra::MatrixFactory::frustumLH (0x1428f9170)
Matrix4x4 MatrixFactory::frustum(float left, float right, float bottom, float top, float nearPlane, float farPlane)
{
    Matrix4x4 mat;
    mat.setColumn(0, Vector4(2.0f * nearPlane / (right - left), 0.0f, 0.0f, 0.0f));
    mat.setColumn(1, Vector4(0.0f, 2.0f * nearPlane / (top - bottom), 0.0f, 0.0f));
    mat.setColumn(2, Vector4((left + right) / (right - left), (bottom + top) / (top - bottom), -(nearPlane + farPlane) / (farPlane - nearPlane), -1.0f));
    mat.setColumn(3, Vector4(0.0f, 0.0f, -(2.0f * farPlane * nearPlane) / (farPlane - nearPlane), 0.0f));
    return mat;
}

} // namespace Umbra
}   // namespace ns_Umbra_MatrixFactory_frustum_float_float_float_float_float_float

// @f4 0x1428f90c0
namespace ns_Umbra_MatrixFactory_frustumInf {
namespace Umbra
{
class Matrix4x4
{
 public:
    Matrix4x4()
    {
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

    float m[4][4];
};

class MatrixFactory
{
 public:
    static Matrix4x4 frustumInf(float fovY, float zNear, float epsilon);
};

// src: PDB 1.10.155 0x1428f90c0 (Umbra::MatrixFactory::frustumInf)
Matrix4x4 MatrixFactory::frustumInf(float fovY, float zNear, float epsilon)
{
    Matrix4x4 r;
    float f = 1.0f / tanf(fovY * 3.1415927f / 360.0f);
    r.m[0][0] = f;
    r.m[1][1] = f;
    r.m[2][2] = epsilon - 1.0f;
    r.m[2][3] = (epsilon - 2.0f) * zNear;
    r.m[3][2] = -1.0f;
    r.m[3][3] = 0.0f;
    return r;
}
}
}   // namespace ns_Umbra_MatrixFactory_frustumInf

// @f4 0x1428f9170
namespace ns_Umbra_MatrixFactory_frustumLH {
namespace Umbra
{
class Matrix4x4
{
 public:
    Matrix4x4(float m00, float m01, float m02, float m03, float m10, float m11, float m12, float m13, float m20,
              float m21, float m22, float m23, float m30, float m31, float m32, float m33)
    {
        m[0][0] = m00;
        m[1][0] = m10;
        m[2][0] = m20;
        m[3][0] = m30;
        m[0][1] = m01;
        m[1][1] = m11;
        m[2][1] = m21;
        m[3][1] = m31;
        m[0][2] = m02;
        m[1][2] = m12;
        m[2][2] = m22;
        m[3][2] = m32;
        m[0][3] = m03;
        m[1][3] = m13;
        m[2][3] = m23;
        m[3][3] = m33;
    }

    float m[4][4];
};

class MatrixFactory
{
 public:
    static Matrix4x4 frustumLH(float left, float right, float bottom, float top, float zNear, float zFar);
};

// src: PDB 1.10.155 0x1428f9170 (Umbra::MatrixFactory::frustumLH)
Matrix4x4 MatrixFactory::frustumLH(float left, float right, float bottom, float top, float zNear, float zFar)
{
    return Matrix4x4(2.0f * zNear / (right - left), 0.0f, (left + right) / (right - left), 0.0f,
                     0.0f, 2.0f * zNear / (top - bottom), (bottom + top) / (top - bottom), 0.0f,
                     0.0f, 0.0f, zFar / (zNear - zFar), zNear * zFar / (zNear - zFar),
                     0.0f, 0.0f, -1.0f, 0.0f);
}
}
}   // namespace ns_Umbra_MatrixFactory_frustumLH

// @f4 0x1428faca0
namespace ns_Umbra_MatrixFactory_ortho {
namespace Umbra
{
    class Vector4
    {
    public:
        float x;
        float y;
        float z;
        float w;

        Vector4(float inX, float inY, float inZ, float inW)
            : x(inX), y(inY), z(inZ), w(inW)
        {
        }
    };

    class Matrix4x4
    {
    public:
        float m[4][4];

        void setColumn(int col, const Vector4& v)
        {
            m[0][col] = v.x;
            m[1][col] = v.y;
            m[2][col] = v.z;
            m[3][col] = v.w;
        }
    };

    class MatrixFactory
    {
    public:
        static Matrix4x4 ortho(float left, float right, float bottom, float top, float zNear, float zFar);
    };

    // src: reasoned name (Umbra::MatrixFactory sibling of frustumLH at 0x1428f9170 and rotateX at 0x1428fb2d0)
    Matrix4x4 MatrixFactory::ortho(float left, float right, float bottom, float top, float zNear, float zFar)
    {
        Matrix4x4 result;
        result.setColumn(0, Vector4(2.0f / (right - left), 0.0f, 0.0f, 0.0f));
        result.setColumn(1, Vector4(0.0f, 2.0f / (top - bottom), 0.0f, 0.0f));
        result.setColumn(2, Vector4(0.0f, 0.0f, -2.0f / (zFar - zNear), 0.0f));
        result.setColumn(3, Vector4(-(left + right) / (right - left), -(bottom + top) / (top - bottom), -(zNear + zFar) / (zFar - zNear), -1.0f));
        return result;
    }
}
}   // namespace ns_Umbra_MatrixFactory_ortho

// @f4 0x1428fada0
namespace ns_Umbra_MatrixFactory_orthonormalBasis {
struct Point3 {
  float x, y, z;
  Point3() {}
  Point3(float px, float py, float pz) : x(px), y(py), z(pz) {}
  float squaredLength() const { return x * x + y * y + z * z; }
  Point3 normalized() const {
    float inverse = 1.0f / sqrtf(squaredLength());
    return Point3(x * inverse, y * inverse, z * inverse);
  }
  Point3 cross(const Point3 &rhs) const {
    return Point3(y * rhs.z - z * rhs.y, z * rhs.x - x * rhs.z,
                  x * rhs.y - y * rhs.x);
  }
};
struct Matrix4 {
  float elements[4][4];
};

Matrix4 Umbra_MatrixFactory_orthonormalBasis(const Point3 &direction) {
  Point3 forward = direction.normalized();
  float ax = fabsf(forward.x), ay = fabsf(forward.y), az = fabsf(forward.z);
  Point3 up;
  if (ax <= ay && ax <= az)
    up = Point3(0.0f, -forward.z, forward.y);
  else if (ay <= ax && ay <= az)
    up = Point3(-forward.z, 0.0f, forward.x);
  else
    up = Point3(-forward.y, forward.x, 0.0f);
  double square = up.y * up.y + up.x * up.x + up.z * up.z;
  if (square != 0.0) {
    double inverse = 1.0 / sqrt(square);
    up.x = static_cast<float>(up.x * inverse);
    up.y = static_cast<float>(up.y * inverse);
    up.z = static_cast<float>(up.z * inverse);
  }
  Point3 right = forward.cross(up).normalized();
  Matrix4 frame;
  frame.elements[0][0] = right.x;
  frame.elements[1][0] = right.y;
  frame.elements[2][0] = right.z;
  frame.elements[3][0] = 0.0f;
  frame.elements[0][1] = up.x;
  frame.elements[1][1] = up.y;
  frame.elements[2][1] = up.z;
  frame.elements[3][1] = 0.0f;
  frame.elements[0][2] = forward.x;
  frame.elements[1][2] = forward.y;
  frame.elements[2][2] = forward.z;
  frame.elements[3][2] = 0.0f;
  frame.elements[0][3] = 0.0f;
  frame.elements[1][3] = 0.0f;
  frame.elements[2][3] = 0.0f;
  frame.elements[3][3] = 1.0f;
  return frame;
}
}   // namespace ns_Umbra_MatrixFactory_orthonormalBasis
