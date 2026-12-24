// Functions of gamebryo/corelibs/nimain/NiQuaternion in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <math.h>
#include "NiPoint3.h"

// @f4 0x141ba8a70
namespace ns_NiQuaternion_ctor_float_float_float_float {
struct Type { float x,y,z,w; Type(float a,float b,float c,float d); }; Type::Type(float a,float b,float c,float d):x(a),y(b),z(c),w(d){}
}   // namespace ns_NiQuaternion_ctor_float_float_float_float

// @f4 0x141ba8aa0
namespace ns_NiQuaternion_ctor_float_NiPoint3 {
class NiQuaternion
{
public:
    NiQuaternion(float fAngle, const NiPoint3& axis);

    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

// src: PC_PDB_2019 0x141ba8aa0
NiQuaternion::NiQuaternion(float fAngle, const NiPoint3& axis)
{
    float halfAngle = fAngle * 0.5f;
    float s = sinf(halfAngle);
    m_fW = cosf(halfAngle);
    m_fX = s * axis.x;
    m_fY = s * axis.y;
    m_fZ = s * axis.z;
}
}   // namespace ns_NiQuaternion_ctor_float_NiPoint3

// @f4 0x141ba8b20
namespace ns_NiQuaternion_operator_add {
struct Vector4
{
    float x;
    float y;
    float z;
    float w;

    Vector4 NiQuaternion_operator_add(const Vector4& right) const;
};

Vector4 Vector4::NiQuaternion_operator_add(const Vector4& right) const
{
    Vector4 sum = {
        right.x + x,
        right.y + y,
        right.z + z,
        right.w + w
    };
    return sum;
}
}   // namespace ns_NiQuaternion_operator_add

// @f4 0x141ba8b70
namespace ns_NiQuaternion_operator_sub_NiQuaternion {
struct Float4 { float x, y, z, w; Float4(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {} Float4 operator-(const Float4& o) const; };
Float4 Float4::operator-(const Float4& o) const { return Float4(x - o.x, y - o.y, z - o.z, w - o.w); }
}   // namespace ns_NiQuaternion_operator_sub_NiQuaternion

// @f4 0x141ba8bc0
namespace ns_NiQuaternion_operator_sub_void {
class NiQuaternion
{
public:
    NiQuaternion() {}
    NiQuaternion(float w, float x, float y, float z) : w(w), x(x), y(y), z(z) {}

    NiQuaternion NiQuaternion_operator_sub() const;

    float w;  // 00
    float x;  // 04
    float y;  // 08
    float z;  // 0C
};

// Returns the quaternion with every component negated.
NiQuaternion NiQuaternion::NiQuaternion_operator_sub() const
{
    return NiQuaternion(-w, -x, -y, -z);
}
}   // namespace ns_NiQuaternion_operator_sub_void

// @f4 0x141ba8dd0
namespace ns_NiQuaternion_FromAngleAxis {
struct Quaternion {
    float w;
    float x;
    float y;
    float z;
};

struct Axis {
    float x;
    float y;
    float z;
};

void NiQuaternion_FromAngleAxis(Quaternion* out, float angle, const Axis* axis)
{
    float half = angle * 0.5f;
    float sinHalf = sinf(half);
    float cosHalf = cosf(half);
    out->w = cosHalf;
    out->x = sinHalf * axis->x;
    out->y = sinHalf * axis->y;
    out->z = sinHalf * axis->z;
}
}   // namespace ns_NiQuaternion_FromAngleAxis

// @f4 0x141ba8e50
namespace ns_NiQuaternion_UnitInverse {
struct Quaternion { float w,x,y,z; };
// Preserves the scalar component and negates the vector part.
Quaternion NiQuaternion_UnitInverse(const Quaternion& value) {
 Quaternion result; result.w=value.w; result.x=-value.x; result.y=-value.y; result.z=-value.z; return result;
}
}   // namespace ns_NiQuaternion_UnitInverse
