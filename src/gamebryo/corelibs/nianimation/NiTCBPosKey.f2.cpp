// Functions of gamebryo/corelibs/nianimation/NiTCBPosKey in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>

// @f4 0x141c53550
namespace ns_NiTCBPosKey_ComputeMaxCurvature {
struct CurvePoint {
    float x, y, z;
    CurvePoint() {}
    CurvePoint &operator=(const CurvePoint &r) {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
    CurvePoint(float a, float b, float c) : x(a), y(b), z(c) {}
    CurvePoint operator*(float s) const { return CurvePoint(x * s, y * s, z * s); }
    CurvePoint operator+(const CurvePoint &r) const {
        return CurvePoint(x + r.x, y + r.y, z + r.z);
    }
    CurvePoint cross(const CurvePoint &r) const {
        return CurvePoint(y * r.z - z * r.y, z * r.x - x * r.z, x * r.y - y * r.x);
    }
    float squaredLength() const { return x * x + y * y + z * z; }
};

struct CubicPositionKey {
    float time;
    CurvePoint position;
    float tension, continuity, bias;
    CurvePoint incoming, outgoing, quadratic, cubic;
};

extern int NiPosKey_ms_iSampleSize;
extern float NiPosKey_ms_fSampleDelta;

float NiTCBPosKey_ComputeMaxCurvature(const CubicPositionKey *keys, unsigned count) {
    float maximum = 0.0f;
    for (unsigned i = 0; i < count - 1; ++i) {
        const CubicPositionKey &key = keys[i];
        CurvePoint velocity, acceleration, normal;
        for (int sample = 0; sample <= NiPosKey_ms_iSampleSize; ++sample) {
            float t = sample * NiPosKey_ms_fSampleDelta;
            velocity = key.outgoing + (key.quadratic * 2.0f + key.cubic * (3.0f * t)) * t;
            acceleration = key.quadratic * 2.0f + key.cubic * (6.0f * t);
            normal = velocity.cross(acceleration);
            float speedSquared = velocity.squaredLength();
            float value = sqrtf(normal.squaredLength()) / speedSquared;
            if (value > maximum)
                maximum = value;
        }
    }
    return maximum;
}
}   // namespace ns_NiTCBPosKey_ComputeMaxCurvature

// @f4 0x141c53920
namespace ns_NiTCBPosKey_Equal {
class Data;
bool NiPosKey_Equal(const Data* a, const Data* b) throw();

class Data
{
public:
    bool NiTCBPosKey_Equal(const Data* other) const;

    char pad00[0x10];
    float v[15];        // 0x10
};

bool Data::NiTCBPosKey_Equal(const Data* other) const
{
    if (!NiPosKey_Equal(this, other))
        return false;
    return v[0] == other->v[0] &&
        v[1] == other->v[1] &&
        v[2] == other->v[2] &&
        v[3] == other->v[3] &&
        v[4] == other->v[4] &&
        v[5] == other->v[5] &&
        v[6] == other->v[6] &&
        v[7] == other->v[7] &&
        v[8] == other->v[8] &&
        v[9] == other->v[9] &&
        v[10] == other->v[10] &&
        v[11] == other->v[11] &&
        v[12] == other->v[12] &&
        v[13] == other->v[13] &&
        v[14] == other->v[14];
}
}   // namespace ns_NiTCBPosKey_Equal
