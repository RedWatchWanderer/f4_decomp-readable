// Functions of bsmain/BSPSysArrayEmitter in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141cc2070
namespace ns_BSPSysArrayEmitter_GetPointFromObject {
struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NiPoint3& operator=(const NiPoint3& v) {
        x = v.x; y = v.y; z = v.z;
        return *this;
    }
    NiPoint3& operator*=(float k) {
        x *= k; y *= k; z *= k;
        return *this;
    }
    NiPoint3 operator-(const NiPoint3& v) const { return NiPoint3(x - v.x, y - v.y, z - v.z); }
    NiPoint3 operator+(const NiPoint3& v) const { return NiPoint3(x + v.x, y + v.y, z + v.z); }
    NiPoint3 operator*(float k) const { return NiPoint3(x * k, y * k, z * k); }
};
struct NiMatrix3 {
    float row[3][4];
    NiPoint3 rotate(const NiPoint3& v) const {
        return NiPoint3(v.x * row[0][0] + v.y * row[1][0] + v.z * row[2][0],
                        v.x * row[0][1] + v.y * row[1][1] + v.z * row[2][1],
                        v.x * row[0][2] + v.y * row[1][2] + v.z * row[2][2]);
    }
};
struct NiTransform {
    NiMatrix3 rotation;
    NiPoint3 translation;
    float scale;
};
struct NiAVObject {
    char objectNet[0x28];
    NiAVObject* parent;
    NiTransform local, world;
};
struct BSPSysArrayEmitter {
    char modifier[0x20];
    NiAVObject* target;
    char emitterSettings[0x50];
    unsigned mode;
};
extern float BSRandom_Float0To1();
extern const NiPoint3 NiPoint3_ZERO_2;

// src: RTTI identifies BSPSysArrayEmitter on the calling path.
void BSPSysArrayEmitter_GetPointFromObject(const BSPSysArrayEmitter& emitter, const NiAVObject* object,
                             NiPoint3& position, NiPoint3& direction)
{
    if (object) {
        const NiAVObject* parent = object->parent;
        if (emitter.mode != 1 && parent) {
            position = object->world.translation - parent->world.translation;
            position = position * BSRandom_Float0To1() + parent->world.translation;
            if (emitter.target) {
                float scale = emitter.target->world.scale;
                if (scale != 1.0f && scale != 0.0f)
                    position *= 1.0f / scale;
            }
        } else {
            position = object->world.translation;
            if (emitter.mode == 1)
                direction = object->world.rotation.rotate(direction);
        }
    } else {
        position = NiPoint3_ZERO_2;
    }
}
}   // namespace ns_BSPSysArrayEmitter_GetPointFromObject
