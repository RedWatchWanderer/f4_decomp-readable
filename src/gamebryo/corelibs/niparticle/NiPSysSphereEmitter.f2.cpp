// Functions of gamebryo/corelibs/niparticle/NiPSysSphereEmitter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include <xmmintrin.h>
#include <cmath>
#include <math.h>

// @f4 0x141c795e0  gamebryo/corelibs/niparticle/NiPSysSphereEmitter.cpp:118
extern "C" bool NiPSysVolumeEmitter_IsEqual(void* a, void* b);

struct Obj {
    uint8_t unk00[0x78];
    float value78;
};

extern "C" bool NiPSysSphereEmitter_IsEqual(Obj* self, Obj* pkObject)
{
    if (!NiPSysVolumeEmitter_IsEqual(self, pkObject)) {
        return false;
    }
    if (self->value78 != pkObject->value78) {
        return false;
    }
    return true;
}

// @f4 0x141c79810  gamebryo/corelibs/niparticle/NiPSysSphereEmitter.cpp:43
struct NiPoint3 {
    float x, y, z;

    NiPoint3() {}
    NiPoint3(const NiPoint3 &other) {
        x = other.x;
        y = other.y;
        z = other.z;
    }
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}

    NiPoint3 &operator=(const NiPoint3 &p) {
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }
};

struct __declspec(align(16)) PackedPoint {
    __m128 packed;

    PackedPoint() {}
    PackedPoint(const NiPoint3 &p) {
        packed.m128_f32[0] = p.x;
        packed.m128_f32[1] = p.y;
        packed.m128_f32[2] = p.z;
    }
    operator NiPoint3() const {
        return NiPoint3(packed.m128_f32[0], packed.m128_f32[1], packed.m128_f32[2]);
    }

    PackedPoint operator*(float scale) const {
        PackedPoint result;
        result.packed = _mm_mul_ps(packed, _mm_set1_ps(scale));
        return result;
    }

    PackedPoint &operator+=(PackedPoint rhs) {
        packed = _mm_add_ps(packed, rhs.packed);
        return *this;
    }

    PackedPoint operator+(PackedPoint rhs) const {
        PackedPoint sum = *this;
        sum += rhs;
        return sum;
    }
};

struct NiMatrix3 {
    float m_pEntry[3][4];
    NiPoint3 rotate(const NiPoint3 &point) const {
        const float y = point.y;
        const float x = point.x;
        const float z = point.z;
        const float axisYToY = m_pEntry[1][1] * y;
        const float axisYToZ = m_pEntry[1][2] * y;
        return NiPoint3(m_pEntry[0][0] * x + m_pEntry[1][0] * y + m_pEntry[2][0] * z,
                      m_pEntry[0][1] * x + axisYToY + m_pEntry[2][1] * z,
                      m_pEntry[0][2] * x + axisYToZ + m_pEntry[2][2] * z);
    }
};

struct NiTransform {
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;

    NiPoint3 apply(NiPoint3 point) const {
        PackedPoint offset(m_Translate);
        PackedPoint transformed;
        transformed.packed.m128_f32[0] = m_Rotate.m_pEntry[0][0] * point.x +
                                         m_Rotate.m_pEntry[1][0] * point.y +
                                         m_Rotate.m_pEntry[2][0] * point.z;
        transformed.packed.m128_f32[1] = m_Rotate.m_pEntry[0][1] * point.x +
                                         m_Rotate.m_pEntry[1][1] * point.y +
                                         m_Rotate.m_pEntry[2][1] * point.z;
        transformed.packed.m128_f32[2] = m_Rotate.m_pEntry[0][2] * point.x +
                                         m_Rotate.m_pEntry[1][2] * point.y +
                                         m_Rotate.m_pEntry[2][2] * point.z;
        return offset + transformed * m_fScale;
    }
};

struct NiPSysSphereEmitter {
    unsigned char volumeEmitterState[0x78];
    float radius;
};

extern float BSRandom_Float0To1();
extern float NI_TWO_PI_NiPSysSphereEmitter;
extern const float real_44000000;
extern float s_fSinTableA[512], s_fCosTableA[512];

inline void sinCos(float angle, float &sine, float &cosine) {
    const int index = int((real_44000000 / NI_TWO_PI_NiPSysSphereEmitter) * angle) & 511;
    sine = s_fSinTableA[index];
    cosine = s_fCosTableA[index];
}

void NiPSysSphereEmitter_ComputeVolumeInitialPositionAndVelocity(const NiPSysSphereEmitter &emitter, const NiTransform &kEmitterToPSys, NiPoint3 &kPosition,
                   NiPoint3 &kVelocity) {
    const float fRadius = BSRandom_Float0To1() * emitter.radius;
    const float azimuthSample = BSRandom_Float0To1();
    const float azimuth = NI_TWO_PI_NiPSysSphereEmitter * azimuthSample;
    const float polarSample = BSRandom_Float0To1();
    const float polar = NI_TWO_PI_NiPSysSphereEmitter * polarSample;
    float fSinPhi, azimuthCos;
    sinCos(azimuth, fSinPhi, azimuthCos);
    float fSinTheta, fCosTheta;
    sinCos(polar, fSinTheta, fCosTheta);
    kPosition.x = fRadius * fSinTheta * azimuthCos;
    kPosition.y = fRadius * fSinTheta * fSinPhi;
    kPosition.z = fCosTheta * fRadius;
    kPosition = kEmitterToPSys.apply(kPosition);
    kVelocity = kEmitterToPSys.m_Rotate.rotate(kVelocity);
}

// @f4 0x142af3d50  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiPSysSphereEmitter;

void init_ISQRT_ADDITIVE_CONSTANT_NiPSysSphereEmitter()
{
    float val1 = 0.959066f;
    float val2 = 1.000311f;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiPSysSphereEmitter = result;
}

// @f4 0x142af3d70  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float ISQRT_FACTOR_NiPSysSphereEmitter;

void init_ISQRT_FACTOR_NiPSysSphereEmitter()
{
    float val1 = 0.959066f;
    float val2 = -0.5f;
    float val3 = 1.000311f;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiPSysSphereEmitter = result;
}
