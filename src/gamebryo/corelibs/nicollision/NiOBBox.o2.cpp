// Functions of gamebryo/corelibs/nicollision/NiOBBox in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x141c07eb0
namespace ns_NiOBBox_Transform {
struct BoxVector
{
    float x, y, z;

    BoxVector() {}
    BoxVector(const BoxVector& other)
    {
        y = other.y;
        x = other.x;
        z = other.z;
    }
    BoxVector(float x, float y, float z) : x(x), y(y), z(z) {}

    BoxVector& operator=(const BoxVector& p)
    {
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }
};

struct __declspec(align(16)) PackedBoxVector {
    // The world-space center uses the three spatial lanes.
    union {
        float coordinates[3];
        __m128 packed;
    };

    PackedBoxVector operator*(float scale) const {
        PackedBoxVector result;
        result.packed = _mm_mul_ps(_mm_load_ps(packed.m128_f32), _mm_set1_ps(scale));
        return result;
    }

    PackedBoxVector& operator+=(PackedBoxVector rhs) {
        packed = _mm_add_ps(packed, rhs.packed);
        return *this;
    }

    PackedBoxVector operator+(PackedBoxVector rhs) const {
        PackedBoxVector sum = *this;
        sum += rhs;
        return sum;
    }
};

struct BoxRotation
{
    float entry[3][4];
    BoxVector rotate(const BoxVector& point) const
    {
        const float xFromX = entry[0][0] * point.x;
        return BoxVector(xFromX + entry[1][0] * point.y + entry[2][0] * point.z,
                         entry[0][1] * point.x + entry[1][1] * point.y + entry[2][1] * point.z,
                         entry[0][2] * point.x + entry[1][2] * point.y + entry[2][2] * point.z);
    }
};

struct BoxTransform
{
    BoxRotation rotation;
    BoxVector translation;
    float scale;
};

struct BoxFrame
{
    BoxVector center;
    BoxVector axis[3];
    float extent[3];
};

struct OrientedBoxFrames
{
    BoxFrame model, world;
};

void NiOBBox_Transform(OrientedBoxFrames& box, const BoxTransform& transform)
{
    PackedBoxVector offset;
    offset.coordinates[0] = transform.translation.x;
    offset.coordinates[1] = transform.translation.y;
    offset.coordinates[2] = transform.translation.z;
    PackedBoxVector rotated;
    const BoxVector point = box.model.center;
    rotated.coordinates[0] =
        transform.rotation.entry[0][0] * point.x + transform.rotation.entry[1][0] * point.y +
        transform.rotation.entry[2][0] * point.z;
    rotated.coordinates[1] =
        transform.rotation.entry[0][1] * point.x + transform.rotation.entry[1][1] * point.y +
        transform.rotation.entry[2][1] * point.z;
    rotated.coordinates[2] =
        transform.rotation.entry[0][2] * point.x + transform.rotation.entry[1][2] * point.y +
        transform.rotation.entry[2][2] * point.z;
    PackedBoxVector result = offset + rotated * transform.scale;
    __m128 center = result.packed;
    box.world.center = BoxVector(center.m128_f32[0], center.m128_f32[1], center.m128_f32[2]);
    box.world.axis[0] = transform.rotation.rotate(box.model.axis[0]);
    box.world.axis[1] = transform.rotation.rotate(box.model.axis[1]);
    box.world.axis[2] = transform.rotation.rotate(box.model.axis[2]);
    for (int axis = 0; axis < 3; ++axis)
        box.world.extent[axis] = box.model.extent[axis] * transform.scale;
}
}   // namespace ns_NiOBBox_Transform
