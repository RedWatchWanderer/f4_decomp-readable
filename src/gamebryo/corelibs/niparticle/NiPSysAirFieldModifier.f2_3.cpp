// Functions of gamebryo/corelibs/niparticle/NiPSysAirFieldModifier in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiAVObject.h"
#include "NiTransform.h"
#include <xmmintrin.h>
#include <math.h>
#include <float.h>

// @f4 0x141c687d0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_NiPSysAirFieldModifier_Update {
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

extern __declspec(align(16)) const float DirectX_g_XMIdentityR3[4];
extern const __m128 DirectX_g_XMOne;
extern const __m128 DirectX_g_XMMask3;
extern const __m128 DirectX_g_XMMaskW;

struct __declspec(align(16)) PackedVector {
    float cells[4];
    PackedVector(__m128 v) { _mm_store_ps(cells, v); }
    operator __m128() const { return _mm_load_ps(cells); }
    PackedVector &operator+=(PackedVector rhs) {
        _mm_store_ps(cells, _mm_add_ps(*this, rhs));
        return *this;
    }
};

struct RotationRows {
    struct Row {
        float cells[4];
        operator __m128() const { return _mm_load_ps(cells); }
        Row &operator=(__m128 v) {
            _mm_store_ps(cells, v);
            return *this;
        }
    };
    __declspec(align(16)) Row row[3];

    NiPoint3 transformDirection(const NiPoint3 &axis) const {
        return NiPoint3(row[0].cells[0] * axis.x + row[1].cells[0] * axis.y + row[2].cells[0] * axis.z,
                        row[0].cells[1] * axis.x + row[1].cells[1] * axis.y + row[2].cells[1] * axis.z,
                        row[0].cells[2] * axis.x + row[1].cells[2] * axis.y + row[2].cells[2] * axis.z);
    }

    RotationRows transpose() const {
        PackedVector first = static_cast<__m128>(row[0]);
        PackedVector second = static_cast<__m128>(row[1]);
        PackedVector third = static_cast<__m128>(row[2]);
        const __m128 fourth = _mm_load_ps(DirectX_g_XMIdentityR3);
        PackedVector lowXY = _mm_shuffle_ps(first, second, 0x44);
        PackedVector highXY = _mm_shuffle_ps(first, second, 0xee);
        PackedVector lowZW = _mm_shuffle_ps(third, fourth, 0x44);
        PackedVector highZW = _mm_shuffle_ps(third, fourth, 0xee);
        RotationRows result;
        result.row[0] = _mm_shuffle_ps(lowXY, lowZW, 0x88);
        result.row[1] = _mm_shuffle_ps(lowXY, lowZW, 0xdd);
        result.row[2] = _mm_shuffle_ps(highXY, highZW, 0x88);
        return result;
    }

    PackedVector rotate(__m128 v) const {
        RotationRows weighted;
        weighted.row[1] = _mm_mul_ps(row[1], _mm_shuffle_ps(v, v, 0x55));
        weighted.row[0] = _mm_mul_ps(row[0], _mm_shuffle_ps(v, v, 0));
        weighted.row[2] = _mm_mul_ps(row[2], _mm_shuffle_ps(v, v, 0xaa));
        return _mm_add_ps(
            _mm_add_ps(static_cast<__m128>(weighted.row[0]), static_cast<__m128>(weighted.row[1])),
            static_cast<__m128>(weighted.row[2]));
    }
};

struct AffineMatrix {
    RotationRows rotation;
    __m128 origin;
    __m128 vector() const { return origin; }
    void setVector(__m128 v) { origin = v; }
};

// The inverse and product operate on four aligned vectors from the world transform.
struct PackedTransform {
    RotationRows rotation;
    // Translation and scale share one aligned vector.
    NiPoint3 translation;
    float scale;

    __m128 vector() const { return _mm_load_ps(&translation.x); }
    void setVector(__m128 v) { _mm_store_ps(&translation.x, v); }

    PackedTransform() : scale(1.0f) {}

    explicit PackedTransform(const NiTransform &src) : scale(1.0f) {
        rotation.row[0] = _mm_load_ps(src.m_Rotate.m_pEntry[0].m_pt);
        rotation.row[1] = _mm_load_ps(src.m_Rotate.m_pEntry[1].m_pt);
        rotation.row[2] = _mm_load_ps(src.m_Rotate.m_pEntry[2].m_pt);
        PackedVector position = _mm_load_ps(&src.m_Translate.x);
        setVector(position);
    }
    void store(const AffineMatrix &value) {
        rotation = value.rotation;
        setVector(value.vector());
    }
    void Invert(PackedTransform &result) const {
        result.rotation = rotation.transpose();
        __m128 negative = _mm_sub_ps(_mm_setzero_ps(), vector());
        __m128 reciprocal = _mm_div_ps(DirectX_g_XMOne, _mm_shuffle_ps(vector(), vector(), 0xff));
        __m128 offset = result.rotation.rotate(negative);
        offset = _mm_mul_ps(offset, reciprocal);
        offset = _mm_shuffle_ps(offset, offset, 0x27);
        offset = _mm_move_ss(offset, reciprocal);
        result.setVector(_mm_shuffle_ps(offset, offset, 0x27));
    }
    AffineMatrix compose(const PackedTransform &rhs) const {
        AffineMatrix result;
        result.rotation.row[0] = rotation.rotate(static_cast<__m128>(rhs.rotation.row[0]));
        result.rotation.row[1] = rotation.rotate(static_cast<__m128>(rhs.rotation.row[1]));
        result.rotation.row[2] = rotation.rotate(static_cast<__m128>(rhs.rotation.row[2]));
        PackedVector y = _mm_mul_ps(_mm_shuffle_ps(rhs.vector(), rhs.vector(), 0x55),
                                    static_cast<__m128>(rotation.row[1]));
        PackedVector z = _mm_mul_ps(_mm_shuffle_ps(rhs.vector(), rhs.vector(), 0xaa),
                                    static_cast<__m128>(rotation.row[2]));
        PackedVector x = _mm_mul_ps(_mm_shuffle_ps(rhs.vector(), rhs.vector(), 0),
                                    static_cast<__m128>(rotation.row[0]));
        x += y;
        __m128 rotated = _mm_add_ps(x, z);
        __m128 factor = _mm_shuffle_ps(vector(), vector(), 0xff);
        __m128 offset = _mm_and_ps(vector(), DirectX_g_XMMask3);
        __m128 w = _mm_and_ps(rhs.vector(), DirectX_g_XMMaskW);
        __m128 xyz = _mm_and_ps(rotated, DirectX_g_XMMask3);
        __m128 composed = _mm_or_ps(w, xyz);
        result.setVector(_mm_add_ps(_mm_mul_ps(composed, factor), offset));
        return result;
    }
    PackedTransform operator*(const PackedTransform &rhs) const {
        PackedTransform result;
        result.store(compose(rhs));
        return result;
    }
};

class NiParticleSystem : public NiAVObject {};

class NiPSysModifier {
public:
    virtual ~NiPSysModifier();
    unsigned char modifierState[0x18];
    NiParticleSystem *m_pkTarget;
    unsigned char modifierFlags[8];
};

class NiPSysFieldModifier : public NiPSysModifier {
public:
    NiAVObject *m_spFieldObj;
    float m_fMagnitude;
    float m_fAttenuation;
    bool m_bUseMaxDistance;
    float m_fMaxDistance;
    float m_fMaxDistanceSqr;
};

class NiParticleInfo {
public:
    NiPoint3 m_kVelocity;
    float m_fAge;
    float m_fLifeSpan;
    float m_fLastUpdate;
    unsigned char particleState[8];
};

class NiPSysData {
public:
    unsigned char geometryState[0x14];
    unsigned short m_usActiveCount;
    unsigned char particleState[0x7a];
    NiParticleInfo *m_pkParticleInfo;
};

extern const NiPoint3 NiPSysAirFieldModifier_m_ckUninitializePosition;
// Half a turn spans 256 entries in the sine table.
extern const float NI_HALF_PI_NiPSysAirFieldModifier;
extern const float NI_TWO_PI_NiPSysAirFieldModifier;
// The index wraps after one turn.
extern const float s_fCosTableA_2[512];

class NiColorA;

class NiPSysAirFieldModifier : public NiPSysFieldModifier {
public:
    virtual bool Update(float fTime, NiPSysData *pkData, NiPoint3 *apVerts, NiPoint3 *apNormals, NiColorA *apColors);

protected:
    void UpdateNoAttenuationNoInheritNoSpread(float fTime, NiPSysData *pkData, const NiPoint3 *apVerts);
    void UpdateNoAttenuationNoInheritNoSpreadNoMaxDistance(float fTime, NiPSysData *pkData);

    NiPoint3 m_kLastFieldPosition;
    float m_fLastUpdateTime;
    NiPoint3 m_kDirection;
    NiPoint3 m_kUnitDirection;
    float m_fAirFriction;
    float m_fInheritVelocity;
    bool m_bInheritRotation;
    bool m_bComponentOnly;
    bool m_bEnableSpread;
    float m_fSpread;
};

// src: PC_PDB_2019 0x141c687d0
bool NiPSysAirFieldModifier::Update(float fTime, NiPSysData *pkData, NiPoint3 *apVerts, NiPoint3 *, NiColorA *) {
    if (pkData->m_usActiveCount == 0 || !m_spFieldObj)
        return true;
    if (m_fAttenuation == 0.0f && m_fInheritVelocity == 0.0f && !m_bEnableSpread) {
        if (m_bUseMaxDistance)
            UpdateNoAttenuationNoInheritNoSpread(fTime, pkData, apVerts);
        else
            UpdateNoAttenuationNoInheritNoSpreadNoMaxDistance(fTime, pkData);
        return true;
    }

    PackedTransform kAir(m_spFieldObj->m_kWorld);
    PackedTransform kPSys(m_pkTarget->m_kWorld);
    PackedTransform kInvPSys;
    kPSys.Invert(kInvPSys);
    PackedTransform kAirToPSys = kInvPSys * kAir;

    NiPoint3 kDirection;
    if (m_bInheritRotation)
        kDirection = kAirToPSys.rotation.transformDirection(m_kUnitDirection);
    else
        kDirection = m_kUnitDirection;

    NiPoint3 kFieldVelocity = NiPoint3::ZERO;
    if (m_kLastFieldPosition != NiPSysAirFieldModifier_m_ckUninitializePosition) {
        if (m_fLastUpdateTime != FLT_MAX && m_fLastUpdateTime != fTime) {
            kFieldVelocity = kAirToPSys.translation - m_kLastFieldPosition;
            kFieldVelocity *= m_fInheritVelocity / (fTime - m_fLastUpdateTime);
        }
    }
    m_kLastFieldPosition = kAirToPSys.translation;
    m_fLastUpdateTime = fTime;

    NiPoint3 kAirVelocity = kFieldVelocity + kDirection * m_fMagnitude;
    float fSqrSpeed = kAirVelocity.Dot(kAirVelocity);
    if (fSqrSpeed == 0.0f)
        return true;

    NiPoint3 kAirDirection = kAirVelocity;
    float fAirSpeed = kAirDirection.UnitizeGetLength();

    float fCosSpread = 0.0f;
    if (m_bEnableSpread)
        fCosSpread = s_fCosTableA_2[(int)(NI_HALF_PI_NiPSysAirFieldModifier * m_fSpread * (512.0f / NI_TWO_PI_NiPSysAirFieldModifier)) & 0x1ff];

    for (unsigned short i = 0; i < pkData->m_usActiveCount; i++) {
        NiParticleInfo &kParticle = pkData->m_pkParticleInfo[i];
        float fDelta = fTime - kParticle.m_fLastUpdate;
        if (fDelta < 0.0f)
            fDelta = 0.0f;
        if (fDelta != 0.0f) {
            NiPoint3 kPoint = apVerts[i];
            NiPoint3 kVec = kPoint - kAirToPSys.translation;
            float fSqrDist = kVec.Dot(kVec);
            if (m_bUseMaxDistance && fSqrDist > m_fMaxDistanceSqr)
                continue;
            NiPoint3 kDir = kAirVelocity;
            if (m_bEnableSpread) {
                NiPoint3 kUnit = kVec;
                kUnit.Unitize();
                float fDot = kUnit.Dot(kAirDirection);
                if (fDot < fCosSpread)
                    continue;
                kDir = kUnit * fAirSpeed;
            }
            NiPoint3 kVelocity = kParticle.m_kVelocity;
            float fAlong = kDir.Dot(kVelocity - kDir);
            if (fAlong < 0.0f) {
                float fScale = fDelta;
                if (m_bUseMaxDistance && m_fAttenuation != 0.0f)
                    fScale *= powf(1.0f - sqrtf(fSqrDist) / m_fMaxDistance, m_fAttenuation);
                fScale *= m_fAirFriction;
                kVelocity += kDir * fScale;
                kParticle.m_kVelocity = kVelocity;
            }
        }
    }
    return true;
}
}   // namespace ns_NiPSysAirFieldModifier_Update
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
