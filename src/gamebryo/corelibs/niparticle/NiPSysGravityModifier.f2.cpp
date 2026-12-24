// Functions of gamebryo/corelibs/niparticle/NiPSysGravityModifier in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiObject.h"
#include "NiTransform.h"
#include <xmmintrin.h>
#include <math.h>
#include "NiRefObject.h"
#include "NiPointer.h"
#include "BSFixedString.h"
#include <cmath>

// @f4 0x141c5f270
namespace ns_NiPSysGravityModifier_IsEqual {
// NiPSysGravityModifier::IsEqual (vtable slot 31): equal when the base class data matches and
// the gravity object, axis, decay, strength, force type, turbulence and world-aligned flag are the same.

struct NiPSysGravityModifier
{
	char pad00[0x30];
	NiObject* field30;  // +0x30
	float field38;  // +0x38
	float field3C;  // +0x3C
	float field40;  // +0x40
	float field44;  // +0x44
	float field48;  // +0x48
	uint32_t field4C;  // +0x4C
	float field50;  // +0x50
	float field54;  // +0x54
	bool field58;  // +0x58
};

bool NiPSysModifier_IsEqual(NiPSysGravityModifier* self, NiPSysGravityModifier* other);

bool NiPSysGravityModifier_IsEqual(NiPSysGravityModifier* self, NiPSysGravityModifier* other)
{
	if (!(NiPSysModifier_IsEqual(self, other) && !(self->field30 && !other->field30 || !self->field30 && other->field30) && (!self->field30 || !other->field30 || self->field30->IsEqual(other->field30))
		&& other->field38 == self->field38
		&& other->field3C == self->field3C
		&& other->field40 == self->field40
		&& other->field44 == self->field44
		&& other->field48 == self->field48
		&& other->field4C == self->field4C
		&& other->field50 == self->field50
		&& other->field54 == self->field54))
		return false;
	if (other->field58 != self->field58)
		return false;
	return true;
}
}   // namespace ns_NiPSysGravityModifier_IsEqual

// @f4 0x141c5f490
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_NiPSysGravityModifier_Update {
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

namespace DirectX {
struct __declspec(align(16)) XMVECTORF32 {
    union {
        float f[4];
        __m128 v;
    };
    operator __m128() const { return v; }
};
struct __declspec(align(16)) XMVECTORI32 {
    union {
        int i[4];
        __m128 v;
    };
    operator __m128() const { return v; }
};
extern const XMVECTORF32 g_XMIdentityR3;
extern const XMVECTORF32 g_XMOne;
extern const XMVECTORI32 g_XMMask3;
extern const XMVECTORI32 g_XMMaskW;
} // namespace DirectX

namespace BSRandom {
float Float(float aMin, float aMax);
// Q14: symmetric is our inline helper for the twelve signed draws.
inline float symmetric() {
    return Float(-1.0f, 1.0f);
}
} // namespace BSRandom

// Q14: PackedVector, PackedRotation, Row, AffineMatrix, FieldTransform and their members are our
// names for the packed transform operations seen in 0x141c691b0. Keep rows in registers and
// use packed values for the transpose, row products and rotated translation.
struct __declspec(align(16)) PackedVector {
    float cells[4];
    PackedVector(__m128 v) { _mm_store_ps(cells, v); }
    operator __m128() const { return _mm_load_ps(cells); }
};

struct PackedRotation {
    struct Row {
        __m128 vector;
        Row &operator=(__m128 v) {
            vector = v;
            return *this;
        }
    };
    __declspec(align(16)) Row row[3];

    PackedRotation transpose() const {
        const PackedVector rowX = row[0].vector;
        const PackedVector rowY = row[1].vector;
        const PackedVector rowZ = row[2].vector;
        const __m128 fourth = DirectX::g_XMIdentityR3;
        PackedVector ab = _mm_shuffle_ps(rowX, rowY, 0x44);
        PackedVector abHigh = _mm_shuffle_ps(rowX, rowY, 0xee);
        PackedVector cd = _mm_shuffle_ps(rowZ, fourth, 0x44);
        PackedVector cdHigh = _mm_shuffle_ps(rowZ, fourth, 0xee);
        PackedRotation result;
        result.row[0] = _mm_shuffle_ps(ab, cd, 0x88);
        result.row[1] = _mm_shuffle_ps(ab, cd, 0xdd);
        result.row[2] = _mm_shuffle_ps(abHigh, cdHigh, 0x88);
        return result;
    }

    __m128 rotateDirection(__m128 v) const {
        __m128 x = _mm_mul_ps(_mm_shuffle_ps(v, v, 0), row[0].vector);
        __m128 y = _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), row[1].vector);
        __m128 z = _mm_mul_ps(_mm_shuffle_ps(v, v, 0xaa), row[2].vector);
        return _mm_add_ps(_mm_add_ps(y, x), z);
    }

    PackedVector rotateRow(__m128 v) const {
        PackedVector x = _mm_mul_ps(_mm_shuffle_ps(v, v, 0), row[0].vector);
        __m128 xy = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), row[1].vector), x);
        return _mm_add_ps(xy, _mm_mul_ps(_mm_shuffle_ps(v, v, 0xaa), row[2].vector));
    }
};

struct AffineMatrix {
    PackedRotation rotation;
    __m128 origin;
    // Q14: Read the left operand through vector() and the right operand directly.
    __m128 vector() const { return origin; }
    AffineMatrix inverse() const {
        AffineMatrix result;
        result.rotation = rotation.transpose();
        __m128 negative = _mm_sub_ps(_mm_setzero_ps(), vector());
        __m128 reciprocal = _mm_div_ps(DirectX::g_XMOne, _mm_shuffle_ps(vector(), vector(), 0xff));
        __m128 offset = result.rotation.rotateDirection(negative);
        offset = _mm_mul_ps(offset, reciprocal);
        offset = _mm_shuffle_ps(offset, offset, 0x27);
        offset = _mm_move_ss(offset, reciprocal);
        result.origin = _mm_shuffle_ps(offset, offset, 0x27);
        return result;
    }

    AffineMatrix operator*(const AffineMatrix &rhs) const {
        AffineMatrix result;
        result.rotation.row[0] = rotation.rotateRow(rhs.rotation.row[0].vector);
        result.rotation.row[1] = rotation.rotateRow(rhs.rotation.row[1].vector);
        result.rotation.row[2] = rotation.rotateRow(rhs.rotation.row[2].vector);
        // Q14: Add Y to X before Z, keeping the three products and the partial sum in registers.
        __m128 y = _mm_mul_ps(_mm_shuffle_ps(rhs.origin, rhs.origin, 0x55), rotation.row[1].vector);
        __m128 x = _mm_mul_ps(_mm_shuffle_ps(rhs.origin, rhs.origin, 0), rotation.row[0].vector);
        __m128 z = _mm_mul_ps(_mm_shuffle_ps(rhs.origin, rhs.origin, 0xaa), rotation.row[2].vector);
        __m128 xy = _mm_add_ps(y, x);
        PackedVector rotated = _mm_add_ps(xy, z);
        __m128 factor = _mm_shuffle_ps(vector(), vector(), 0xff);
        __m128 translation = _mm_and_ps(vector(), DirectX::g_XMMask3);
        __m128 w = _mm_and_ps(rhs.origin, DirectX::g_XMMaskW);
        __m128 xyz = _mm_and_ps(rotated, DirectX::g_XMMask3);
        __m128 composed = _mm_or_ps(w, xyz);
        result.origin = _mm_add_ps(_mm_mul_ps(composed, factor), translation);
        return result;
    }
};

// Q14: Use the shared matrix for axis multiplication and copy the packed rotation as one value.
// The fourth lane of the translation holds the scale. Read all four lanes through vector().
struct FieldTransform {
    union {
        PackedRotation rotation;
        NiMatrix3 matrix;
    };
    union {
        float packed[4];
        struct {
            NiPoint3 translation;
            float scale;
        };
    };

    __m128 vector() const { return _mm_load_ps(packed); }
    FieldTransform() : scale(1.0f) {}

    FieldTransform(const NiTransform &src) {
        rotation.row[0] = _mm_load_ps(src.m_Rotate.m_pEntry[0].m_pt);
        rotation.row[1] = _mm_load_ps(src.m_Rotate.m_pEntry[1].m_pt);
        rotation.row[2] = _mm_load_ps(src.m_Rotate.m_pEntry[2].m_pt);
        _mm_store_ps(packed, _mm_load_ps(&src.m_Translate.x));
    }
    FieldTransform &operator=(const FieldTransform &src) {
        rotation = src.rotation;
        _mm_store_ps(packed, src.vector());
        return *this;
    }

    const AffineMatrix &load() const {
        static_assert(sizeof(FieldTransform) == sizeof(AffineMatrix), "Incompatible transform size");
        return *reinterpret_cast<const AffineMatrix *>(this);
    }
    void store(const AffineMatrix &value) {
        rotation = value.rotation;
        _mm_store_ps(packed, value.origin);
    }
    FieldTransform inverse() const {
        FieldTransform result;
        result.store(load().inverse());
        return result;
    }
    FieldTransform operator*(const FieldTransform &rhs) const {
        FieldTransform result;
        result.store(load() * rhs.load());
        return result;
    }
};

class NiBound {
public:
    NiPoint3 m_kCenter;
    union {
        float m_fRadius;
        int m_iRadiusAsInt;
    };
};
class NiColorA {
public:
    float r, g, b, a;
};
template <class T, class Owner> class NiTFlags {
public:
    T Flags;
};
class NiTimeController;
class NiExtraDataContainer;
class NiObjectNET : public NiObject {
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer *pExtra;
};
class NiNode;
class NiCollisionObject;
class __declspec(align(16)) NiAVObject : public NiObjectNET {
public:
    NiNode *m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;
    unsigned __int64 uiUserData;
    float fFadeAmount;
    unsigned char eMultType, cMeshLODFadingLevel, ucCurrentMeshLODLevel, ucPreviousMeshLODLevel;
};
class NiParticleSystem : public NiAVObject {};
class NiPSysModifier : public NiObject {
public:
    BSFixedString m_kName;
    unsigned int m_uiOrder;
    NiParticleSystem *m_pkTarget;
    bool m_bActive;
};
class NiQuaternion;
class NiParticlesData : public NiObject {
public:
    bool m_bIsOldRotatingParticlesObject;
    unsigned short m_usVertices;
    unsigned short m_usActive;
    __declspec(align(16)) NiBound m_kBound;
    NiQuaternion *m_pkRotations;
    NiPoint3 *pPositions;
    NiColorA *pColors;
    float *m_pfRadii;
    float *m_pfSizes;
    float *m_pfRotationAngles;
    NiPoint3 *m_pkRotationAxes;
    NiColorA *m_pkSubTextureOffsets;
    unsigned char *m_pucTextureIndices;
    unsigned int m_uiSubTextureOffsetCount;
    float fAspectRatio, fSpeedToAspectAspect2, fSpeedToAspectSpeed1, fSpeedToAspectSpeed2;
    unsigned short usFlags;
};
class NiParticleInfo {
public:
    NiPoint3 m_kVelocity;
    float m_fAge, m_fLifeSpan, m_fLastUpdate;
    unsigned short m_usGeneration, m_usCode;
    short sSubTexFrame;
    unsigned short sSubTexFrameCount;

    // Q14: elapsed is our name for the clamp shared by all eight loops.
    float elapsed(float time) const {
        float delta = time - m_fLastUpdate;
        return delta < 0.0f ? 0.0f : delta;
    }
};
class NiPSysData : public NiParticlesData {
public:
    NiParticleInfo *m_pkParticleInfo;
    float *m_pfRotationSpeeds;
    unsigned short m_usNumAddedParticles, m_usAddedParticlesBase;
};

class NiPSysGravityModifier : public NiPSysModifier {
public:
    // The enumerator names are ours.
    enum ForceType {
        FORCE_PLANAR,
        FORCE_SPHERICAL
    };

    virtual bool Update(float fTime, NiPSysData *pkData, NiPoint3 *apVerts, NiPoint3 *__formal,
                        NiColorA *kInvPSys);

    NiAVObject *m_pkGravityObj;
    NiPoint3 m_kGravityAxis;
    float m_fDecay;
    float m_fStrength;
    ForceType m_eType;
    float m_fTurbulence;
    float m_fScale;
    bool m_bWorldAligned;
};

static_assert(sizeof(NiObjectNET) == 40 && sizeof(NiAVObject) == 288, "PDB scene layouts");
static_assert(sizeof(NiParticlesData) == 144 && sizeof(NiPSysData) == 176 && sizeof(NiParticleInfo) == 32,
              "PDB particle layouts");
static_assert(sizeof(NiPSysModifier) == 48 && sizeof(NiPSysGravityModifier) == 96, "PDB modifier layout");

// Q14: NormalizeDirection is ours. Name the X square and clear X, Y and Z in order.
static inline void NormalizeDirection(NiPoint3 &dir) {
    const float xSquared = dir.x * dir.x;
    const float length = sqrtf(xSquared + dir.y * dir.y + dir.z * dir.z);
    if (length > 1e-06f)
        dir *= 1.0f / length;
    else {
        dir.x = 0.0f;
        dir.y = 0.0f;
        dir.z = 0.0f;
    }
}

// The PDB names kPSys, kGravityToPSys, kGravity and kDir. Other locals and kInvPSysParam are ours.
// Q14: kDiff is our name; the symbols list no such local, but two loops pass its address to UnitizeGetLength.
// src: PC_PDB_2019 0x141c5f490
bool NiPSysGravityModifier::Update(float fTime, NiPSysData *pkData, NiPoint3 *apVerts, NiPoint3 *__formal,
                                   NiColorA *kInvPSysParam) {
    unsigned short usNumParticles = pkData->m_usActive;
    // Q14: A positive guard and one return let both exits share the register restores.
    if (usNumParticles && m_pkGravityObj) {
        // Q14: Declare the inverse and product first to keep three scale stores before the copies.
        FieldTransform kInvPSys;
        FieldTransform kGravityToPSys;
        FieldTransform kGravity = m_pkGravityObj->m_kWorld;
        FieldTransform kPSys = m_pkTarget->m_kWorld;
        kInvPSys = kPSys.inverse();
        kGravityToPSys = kInvPSys * kGravity;

        // Q14: Share the translation by reference across the loops that need a distance.
        const NiPoint3 &gravity = kGravityToPSys.translation;
        NiPoint3 kDir;
        if (m_bWorldAligned)
            kDir = m_pkGravityObj->m_kLocal.m_Rotate * m_kGravityAxis;
        else
            kDir = kGravityToPSys.matrix * m_kGravityAxis;
        NormalizeDirection(kDir);

        float fStrength = m_fStrength * 1.6f;

        // Q14: Keep separate loops, advance the pointers together and read pkInfo before fTurb.
        // Q14: Use explicit velocity sums for all planar cases and the two spherical decay cases
        // to store X before Z. The other spherical cases accumulate in place.
        switch (m_eType) {
            case FORCE_PLANAR: {
                // Q14: Share one time step variable across the two planar loops without decay.
                float fPlanarDelta;
                if (m_fDecay == 0.0f && m_fTurbulence == 0.0f) {
                    NiParticleInfo *pkInfo = pkData->m_pkParticleInfo;
                    for (unsigned short i = 0; i < usNumParticles; i++, pkInfo++) {
                        fPlanarDelta = pkInfo->elapsed(fTime);
                        pkInfo->m_kVelocity = kDir * (fPlanarDelta * fStrength) + pkInfo->m_kVelocity;
                    }
                } else if (m_fDecay == 0.0f && m_fTurbulence != 0.0f) {
                    NiParticleInfo *pkInfo = pkData->m_pkParticleInfo;
                    float fTurb = m_fTurbulence * m_fScale * 500.0f;
                    for (unsigned short i = 0; i < usNumParticles; i++, pkInfo++) {
                        NiPoint3 kTurb;
                        kTurb.x = BSRandom::symmetric() * fTurb;
                        kTurb.y = BSRandom::symmetric() * fTurb;
                        kTurb.z = BSRandom::symmetric() * fTurb;
                        NiPoint3 kAccel = kDir * fStrength + kTurb;
                        fPlanarDelta = pkInfo->elapsed(fTime);
                        pkInfo->m_kVelocity = kAccel * fPlanarDelta + pkInfo->m_kVelocity;
                    }
                } else if (m_fDecay != 0.0f && m_fTurbulence == 0.0f) {
                    NiParticleInfo *pkInfo = pkData->m_pkParticleInfo;
                    NiPoint3 *pkVert = apVerts;
                    for (unsigned short i = 0; i < usNumParticles; i++, pkInfo++, pkVert++) {
                        NiPoint3 kDiff = gravity - *pkVert;
                        float fDist = kDir.Dot(kDiff);
                        // Q14: Spell out both signs so the branches merge at one exponential call.
                        float fDecay;
                        if (fDist < 0.0f)
                            fDecay = expf(m_fDecay * fDist);
                        else
                            fDecay = expf(-m_fDecay * fDist);
                        float fDelta = pkInfo->elapsed(fTime);
                        pkInfo->m_kVelocity = kDir * (fDecay * fStrength * fDelta) + pkInfo->m_kVelocity;
                    }
                } else if (m_fDecay != 0.0f && m_fTurbulence != 0.0f) {
                    NiParticleInfo *pkInfo = pkData->m_pkParticleInfo;
                    float fTurb = m_fTurbulence * m_fScale * 500.0f;
                    NiPoint3 *pkVert = apVerts;
                    for (unsigned short i = 0; i < usNumParticles; i++, pkInfo++, pkVert++) {
                        NiPoint3 kTurb;
                        kTurb.x = BSRandom::symmetric() * fTurb;
                        kTurb.y = BSRandom::symmetric() * fTurb;
                        kTurb.z = BSRandom::symmetric() * fTurb;
                        NiPoint3 kDiff = gravity - *pkVert;
                        float fDist = kDir.Dot(kDiff);
                        // Q14: Spell out both signs so the branches merge at one exponential call.
                        float fDecay;
                        if (fDist < 0.0f)
                            fDecay = expf(m_fDecay * fDist);
                        else
                            fDecay = expf(-m_fDecay * fDist);
                        NiPoint3 kAccel = kDir * (fDecay * fStrength);
                        float fDelta = pkInfo->elapsed(fTime);
                        kAccel += kTurb;
                        kAccel *= fDelta;
                        pkInfo->m_kVelocity = kAccel + pkInfo->m_kVelocity;
                    }
                }
                break;
            }
            case FORCE_SPHERICAL: {
                if (m_fDecay == 0.0f && m_fTurbulence == 0.0f) {
                    NiParticleInfo *pkInfo = pkData->m_pkParticleInfo;
                    NiPoint3 *pkVert = apVerts;
                    for (unsigned short i = 0; i < usNumParticles; i++, pkInfo++, pkVert++) {
                        NiPoint3 kDiff = gravity - *pkVert;
                        kDiff.Unitize();
                        float fDelta = pkInfo->elapsed(fTime);
                        kDiff *= fDelta * fStrength;
                        pkInfo->m_kVelocity += kDiff;
                    }
                } else if (m_fDecay == 0.0f && m_fTurbulence != 0.0f) {
                    NiParticleInfo *pkInfo = pkData->m_pkParticleInfo;
                    float fTurb = m_fTurbulence * m_fScale * 500.0f;
                    NiPoint3 *pkVert = apVerts;
                    for (unsigned short i = 0; i < usNumParticles; i++, pkInfo++, pkVert++) {
                        NiPoint3 kDiff = gravity - *pkVert;
                        kDiff.Unitize();
                        NiPoint3 kTurb;
                        kTurb.x = BSRandom::symmetric() * fTurb;
                        kTurb.y = BSRandom::symmetric() * fTurb;
                        kTurb.z = BSRandom::symmetric() * fTurb;
                        float fDelta = pkInfo->elapsed(fTime);
                        kDiff *= fStrength;
                        kDiff += kTurb;
                        kDiff *= fDelta;
                        pkInfo->m_kVelocity += kDiff;
                    }
                } else if (m_fDecay != 0.0f && m_fTurbulence == 0.0f) {
                    NiParticleInfo *pkInfo = pkData->m_pkParticleInfo;
                    NiPoint3 *pkVert = apVerts;
                    for (unsigned short i = 0; i < usNumParticles; i++, pkInfo++, pkVert++) {
                        NiPoint3 kDiff = gravity - *pkVert;
                        float fDist = kDiff.UnitizeGetLength();
                        float fDecay = expf(-m_fDecay * fDist);
                        float fDelta = pkInfo->elapsed(fTime);
                        kDiff *= fDecay * fStrength * fDelta;
                        pkInfo->m_kVelocity = kDiff + pkInfo->m_kVelocity;
                    }
                } else if (m_fDecay != 0.0f && m_fTurbulence != 0.0f) {
                    NiParticleInfo *pkInfo = pkData->m_pkParticleInfo;
                    float fTurb = m_fTurbulence * m_fScale * 500.0f;
                    NiPoint3 *pkVert = apVerts;
                    for (unsigned short i = 0; i < usNumParticles; i++, pkInfo++, pkVert++) {
                        NiPoint3 kTurb;
                        kTurb.x = BSRandom::symmetric() * fTurb;
                        kTurb.y = BSRandom::symmetric() * fTurb;
                        kTurb.z = BSRandom::symmetric() * fTurb;
                        NiPoint3 kDiff = gravity - *pkVert;
                        float fDist = kDiff.UnitizeGetLength();
                        float fDecay = expf(-m_fDecay * fDist);
                        // In this case distance sets the falloff, but the force follows the gravity axis.
                        NiPoint3 kForce = kDir * (fDecay * fStrength);
                        float fDelta = pkInfo->elapsed(fTime);
                        kTurb += kForce;
                        kTurb *= fDelta;
                        pkInfo->m_kVelocity = kTurb + pkInfo->m_kVelocity;
                    }
                }
                break;
            }
        }
    }
    return true;
}
}   // namespace ns_NiPSysGravityModifier_Update
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x142af2570
namespace ns_init_ISQRT_ADDITIVE_CONSTANT_NiPSysGravityModifier {
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiPSysGravityModifier;

void init_ISQRT_ADDITIVE_CONSTANT_NiPSysGravityModifier()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiPSysGravityModifier = result;
}
}   // namespace ns_init_ISQRT_ADDITIVE_CONSTANT_NiPSysGravityModifier

// @f4 0x142af2590
namespace ns_init_ISQRT_FACTOR_NiPSysGravityModifier {
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiPSysGravityModifier;

void init_ISQRT_FACTOR_NiPSysGravityModifier()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiPSysGravityModifier = result;
}
}   // namespace ns_init_ISQRT_FACTOR_NiPSysGravityModifier
