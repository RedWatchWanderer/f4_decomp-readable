// Functions of gamebryo/corelibs/niparticle/BSStripPSysData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include "NiPoint3.h"
#include <cmath>

// @f4 0x141c7d4b0
namespace ns_BSStripPSysData_IsEqual {
// src: RTTI (.?AVBSStripPSysData@@); compared fields from this function
class BSStripPSysData {
public:
    virtual ~BSStripPSysData();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    float startCapSize;      // B8
    float endCapSize;        // BC
    uint32_t unkC0;
    uint16_t maxPointCount;  // C4
    bool doZPrepass;         // C6
};

bool NiPSysData_IsEqual(BSStripPSysData* data, BSStripPSysData* other);  // NiPSysData::IsEqual

// src: modding community (NiObject::IsEqual, slot 31, overridden by BSStripPSysData) and RTTI. Equal when the particle
// data base is equal and the strip settings match.
bool IsEqual(BSStripPSysData* data, BSStripPSysData* other)
{
    if (!NiPSysData_IsEqual(data, other)) {
        return false;
    }
    if (other->maxPointCount != data->maxPointCount || other->startCapSize != data->startCapSize ||
        other->endCapSize != data->endCapSize || other->doZPrepass != data->doZPrepass) {
        return false;
    }
    return true;
}
}   // namespace ns_BSStripPSysData_IsEqual

// @f4 0x141c7e120
namespace ns_PackParticleStripUtil_GetVerts {
struct NiPoint3 {
    float x, y, z;

    NiPoint3() {}
    NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
    NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3 &operator=(const NiPoint3 &p) {
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }
    NiPoint3 &operator+=(const NiPoint3 &p) {
        x += p.x;
        y += p.y;
        z += p.z;
        return *this;
    }
    NiPoint3 &operator-=(const NiPoint3 &p) {
        x -= p.x;
        y -= p.y;
        z -= p.z;
        return *this;
    }
    NiPoint3 operator-(const NiPoint3 &p) const { return NiPoint3(x - p.x, y - p.y, z - p.z); }
    NiPoint3 operator*(float s) const { return NiPoint3(x * s, y * s, z * s); }
    float dot(const NiPoint3 &p) const { return x * p.x + y * p.y + z * p.z; }
    NiPoint3 cross(const NiPoint3 &p) const {
        return NiPoint3(y * p.z - z * p.y, z * p.x - x * p.z, x * p.y - y * p.x);
    }
    void unitize() {
        float square = y * y;
        square += x * x;
        square += z * z;
        float length = sqrtf(square);
        if (length > 1e-6f) {
            float scale = 1.0f / length;
            x *= scale;
            y *= scale;
            z *= scale;
        } else {
            x = 0.0f;
            y = 0.0f;
            z = 0.0f;
        }
    }
};

struct __declspec(align(16)) NiMatrix3 {
    float entry[3][4];
    NiPoint3 rotate(const NiPoint3 &p) const {
        return NiPoint3(entry[0][0] * p.x + entry[1][0] * p.y + entry[2][0] * p.z,
                        entry[0][1] * p.x + entry[1][1] * p.y + entry[2][1] * p.z,
                        entry[0][2] * p.x + entry[1][2] * p.y + entry[2][2] * p.z);
    }
};

extern float NiPoint3_Unitize(NiPoint3 *);
extern void NiMatrix3_MakeRotation_float_float_float_float(NiMatrix3 *, float angle, float x, float y, float z);

struct SectionFrame {
    const NiPoint3 *direction, *firstAxis, *secondAxis;
};

bool PackParticleStripUtil_GetVerts_NiPoint3_NiPoint3_NiPoint3_float_NiPoint3_NiPoint3_NiPoint3(const SectionFrame *frame, const NiPoint3 &center, const NiPoint3 *next,
                   float width, NiPoint3 *points, NiPoint3 *axes, NiPoint3 &direction) {
    NiPoint3 first, second;
    if (!frame->direction && !next)
        return false;
    // At the last point, carry the previous frame forward.
    if (!next) {
        direction = *frame->direction;
        NiPoint3 axis = direction.cross(*frame->direction);
        axis.unitize();
        float cosine = direction.dot(*frame->direction);
        float angle = cosine > -1.0f ? (cosine < 1.0f ? acosf(cosine) : 0.0f) : 3.14159265f;
        NiMatrix3 rotation;
        NiMatrix3_MakeRotation_float_float_float_float(&rotation, angle, axis.x, axis.y, axis.z);
        first = rotation.rotate(*frame->firstAxis);
        second = rotation.rotate(*frame->secondAxis);
    } else if (!frame->direction) {
        direction = *next;
        direction -= center;
        // Build the initial frame from the outgoing segment.
        NiPoint3 seed(0.0f, 0.1f, 1.0f);
        seed.unitize();
        second = seed.cross(direction);
        second.unitize();
        first = second.cross(direction);
        first.unitize();
    } else {
        // At an interior point, bisect the incoming and outgoing directions.
        NiPoint3 delta = *next - center;
        delta.unitize();
        direction = delta;
        direction += *frame->direction;
        NiPoint3_Unitize(&direction);
        NiPoint3 axis = direction.cross(*frame->direction);
        axis.unitize();
        float cosine = direction.dot(*frame->direction);
        float angle = cosine > -1.0f ? (cosine < 1.0f ? acosf(cosine) : 0.0f) : 3.14159265f;
        NiMatrix3 rotation;
        NiMatrix3_MakeRotation_float_float_float_float(&rotation, angle, axis.x, axis.y, axis.z);
        first = rotation.rotate(*frame->firstAxis);
        second = rotation.rotate(*frame->secondAxis);
    }
    NiPoint3_Unitize(&direction);
    NiPoint3 side = second * (0.5f * width);
    points[0] = center;
    points[0] += side;
    points[1] = center;
    points[1] -= side;
    side = first * (0.5f * width);
    points[2] = center;
    points[2] += side;
    points[3] = center;
    points[3] -= side;
    axes[0] = first;
    axes[1] = second;
    return true;
}
}   // namespace ns_PackParticleStripUtil_GetVerts

// @f4 0x142af3f10
namespace ns_init_ISQRT_ADDITIVE_CONSTANT_BSStripPSysData {
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_BSStripPSysData;

void init_ISQRT_ADDITIVE_CONSTANT_BSStripPSysData()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_BSStripPSysData = result;
}
}   // namespace ns_init_ISQRT_ADDITIVE_CONSTANT_BSStripPSysData

// @f4 0x142af3f30
namespace ns_init_ISQRT_FACTOR_BSStripPSysData {
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_BSStripPSysData;

void init_ISQRT_FACTOR_BSStripPSysData()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_BSStripPSysData = result;
}
}   // namespace ns_init_ISQRT_FACTOR_BSStripPSysData
