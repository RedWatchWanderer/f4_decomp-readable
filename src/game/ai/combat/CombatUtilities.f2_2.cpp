// Functions of game/ai/combat/CombatUtilities in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <xmmintrin.h>
#include "NiPoint3.h"
#include <emmintrin.h>

// @f4 0x1410aebd0
namespace ns_CombatUtilities_GetAngleToTarget {
struct Actor;
struct CombatController;

// The Actor vtable, of which only the heading accessor is used: it sits at 0x638. // src: reasoned
struct ActorVtbl
{
    char pad000[0x638];
    float (*GetHeading)(Actor* apSelf);
};

// Only the part of Actor this function reads. // src: PDB 1.10.155
struct Actor
{
    ActorVtbl* vtbl;                        // 0x000
    char pad008[0xc8];                      // 0x008
    __m128 location;                        // 0x0d0  position in the world, the first REFR_DATA field
    char pad0e0[0x248];                     // 0x0e0
    CombatController* pCombatController;    // 0x328
};

extern const float real_3f800000;   // 1.0f
extern const float real_40490fdb;   // pi
extern const float real_c0490fdb;   // -pi
extern const float real_358637bd;   // 1.0e-6f
extern float TWOPI_CombatUtilities;         // two pi

struct CombatUtilities
{
    static float GetAngleToTarget(Actor* apAttacker, Actor* apTarget, float& afDeltaX);
};

// Angle from the attacker's heading to the target's position, wrapped into -pi..pi. // src: PC_PDB_2019 0x1410aebd0
float CombatUtilities::GetAngleToTarget(Actor* apAttacker, Actor* apTarget, float& afDeltaX)
{
    afDeltaX = 0.0f;
    if (apAttacker == nullptr || apTarget == nullptr || apAttacker->pCombatController == nullptr)
        return 0.0f;

    // The heading of the line of sight, with the position read as the 16-byte value it is stored as.
    __m128 vDelta = _mm_sub_ps(apTarget->location, apAttacker->location);
    float dx = vDelta.m128_f32[0];
    float dy = vDelta.m128_f32[1];
    float dz = vDelta.m128_f32[2];
    float dy2 = dy * dy;
    float dz2 = dz * dz;
    float dx2 = dx * dx;
    float fLength = sqrtf(dy2 + dx2 + dz2);

    NiPoint3 movedir;
    if (fLength > real_358637bd)
    {
        float fInvLength = real_3f800000 / fLength;
        movedir.x = dx * fInvLength;
        movedir.y = dy * fInvLength;
        movedir.z = dz * fInvLength;
    }
    else
    {
        movedir.x = 0.0f;
        movedir.y = 0.0f;
        movedir.z = 0.0f;
    }

    float fAngleDelta = movedir.GetUnclampedZAngleFromVector() - apAttacker->vtbl->GetHeading(apAttacker);
    if (fAngleDelta == 0.0f)
        return fAngleDelta;
    if (fAngleDelta < 0.0f)
    {
        if (fAngleDelta <= real_c0490fdb)
            fAngleDelta += TWOPI_CombatUtilities;
    }
    else if (fAngleDelta > real_40490fdb)
    {
        fAngleDelta = TWOPI_CombatUtilities - fAngleDelta;
    }
    return fAngleDelta;
}
}   // namespace ns_CombatUtilities_GetAngleToTarget

// @f4 0x1410b02e0
namespace ns_CombatUtilities_CalculateClosestProjectileLocation {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3& operator=(const NiPoint3& p) {
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }
    NiPoint3 operator-(const NiPoint3& v) const { return NiPoint3(x - v.x, y - v.y, z - v.z); }
    NiPoint3 operator*(float s) const { return NiPoint3(x * s, y * s, z * s); }
    NiPoint3& operator*=(float s) {
        x *= s;
        y *= s;
        z *= s;
        return *this;
    }
    float SqrLength() const { return x * x + y * y + z * z; }
};
extern const NiPoint3 NiPoint3_ZERO_2;

class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& p) : NiPoint3(p) {}
    NiPoint3A operator+(const NiPoint3A& o) const {
        NiPoint3A r;
        _mm_store_ps(&r.x, _mm_add_ps(_mm_load_ps(&x), _mm_load_ps(&o.x)));
        return r;
    }
};

namespace CombatMathUtilities {
class LineSegment {
public:
    NiPoint3 start, direction;
    float lengthSquared;
    LineSegment(const NiPoint3& from, const NiPoint3& to)
        : start(from), direction(to - from), lengthSquared(direction.SqrLength()) {}
};
void CalculateClosestPoint(const LineSegment& arSegment, const NiPoint3& arPoint, NiPoint3& arClosestPoint);
}

class BSUtilities {
public:
    static void RotateVector(NiPoint3& arVector, float afAngle, unsigned auiAxis);
};

class BGSProjectile {
public:
    char pad[0xc0];
    unsigned flags;
};

class Projectile {
public:
    virtual ~Projectile();
    BGSProjectile* GetProjectileBase() const;
    char pad08[0xc0 - 8];
    NiPoint3 angle;
    char padcc[4];
    NiPoint3A location;
    char pade0[0x18c - 0xe0];
    NiPoint3 velocity;
    char pad198[0x220 - 0x198];
    float fRange;
    float fLifetime;
};

class CombatUtilities {
public:
    static void CalculateClosestProjectileLocation(const Projectile& arProjectile, const NiPoint3& arLocation, float afTime, NiPoint3& arProjectileLocation);
};

static inline void RotateByAngles(NiPoint3& arVector, NiPoint3 aAngle) {
    arVector = NiPoint3(0.0f, 1.0f, 0.0f);
    BSUtilities::RotateVector(arVector, -aAngle.x, 0);
    BSUtilities::RotateVector(arVector, -aAngle.z, 2);
}

// src: PC_PDB_2019 0x1410b02e0
void CombatUtilities::CalculateClosestProjectileLocation(const Projectile& arProjectile, const NiPoint3& arLocation, float afTime, NiPoint3& arProjectileLocation) {
    NiPoint3 projectileVector = NiPoint3_ZERO_2;
    unsigned type = arProjectile.GetProjectileBase()->flags & 0x7f0000;
    if (type != 0x40000 && type != 0x80000) {
        float fTime = arProjectile.fLifetime < afTime ? arProjectile.fLifetime : afTime;
        projectileVector = arProjectile.velocity * -fTime;
    } else {
        RotateByAngles(projectileVector, arProjectile.angle);
        projectileVector *= arProjectile.fRange;
    }
    CombatMathUtilities::CalculateClosestPoint(CombatMathUtilities::LineSegment(arProjectile.location, arProjectile.location + projectileVector), arLocation, arProjectileLocation);
}
}   // namespace ns_CombatUtilities_CalculateClosestProjectileLocation

// @f4 0x1410b0800
namespace ns_CombatUtilities_IsTargetWithinFiringArc {
class Actor {
public:
    float GetAimHeading() const;
    float GetAimLooking() const;
};

class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
};

extern const float TWOPI_CombatUtilities, real_c0490fdb, real_40490fdb;
extern float DEG_360_CombatUtilities;

class CombatUtilities {
public:
    static NiPoint3 GetAngleToProjectedPoint(NiPoint3 aStartLocation, NiPoint3 aProjectedPoint);
    static bool IsTargetWithinFiringArc(Actor* apAttacker, const NiPoint3& arReleaseLocation, const NiPoint3& arTargetLocation, float afArcAngle, float afLookingAngle);
};

static __forceinline float NormalizeAngle(float afAngle) {
    float value = fmodf(afAngle, DEG_360_CombatUtilities);
    if (value < 0.0f) {
        value += DEG_360_CombatUtilities;
    }
    return value;
}

static __forceinline float AngleDifference(float afDifference) {
    if (afDifference != 0.0f) {
        if (afDifference < 0.0f) {
            if (afDifference > real_c0490fdb) {
                afDifference = -afDifference;
            } else {
                afDifference += TWOPI_CombatUtilities;
            }
        } else if (afDifference > real_40490fdb) {
            afDifference = TWOPI_CombatUtilities - afDifference;
        }
    }
    return fabsf(afDifference);
}

// src: PC_PDB_2019 0x1410b0800
bool CombatUtilities::IsTargetWithinFiringArc(Actor* apAttacker, const NiPoint3& arReleaseLocation, const NiPoint3& arTargetLocation, float afArcAngle, float afLookingAngle) {
    NiPoint3 rot = GetAngleToProjectedPoint(arReleaseLocation, arTargetLocation);
    if (afArcAngle < TWOPI_CombatUtilities) {
        float heading = apAttacker->GetAimHeading();
        if (AngleDifference(NormalizeAngle(rot.z) - heading) > afArcAngle * 0.5f) {
            return false;
        }
    }
    if (afLookingAngle < TWOPI_CombatUtilities) {
        float looking = apAttacker->GetAimLooking();
        if (AngleDifference(NormalizeAngle(rot.x) - looking) > afLookingAngle * 0.5f) {
            return false;
        }
    }
    return true;
}
}   // namespace ns_CombatUtilities_IsTargetWithinFiringArc

// @f4 0x1410b2450
namespace ns_CombatUtilities_CalculateAnticipatedLocationSimple {
extern __m128 DirectX_g_XMInfinity;
extern __m128 DirectX_g_XMMask3;
extern const __m128 DirectX_g_XMOne;

struct PackedFloat4 {
  __m128 value;
  PackedFloat4(__m128 v) { _mm_store_ps(value.m128_f32, v); }
  operator __m128() const { return value; }
};

template <int order> static __m128 permute(PackedFloat4 v) {
  return _mm_shuffle_ps(v, v, order);
}

struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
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
};
struct __declspec(align(16)) NiPoint3A : NiPoint3 {
  NiPoint3A() {}
  NiPoint3A &operator=(const NiPoint3A &p) {
    put(p.get());
    return *this;
  }
  NiPoint3A(const NiPoint3 &p) : NiPoint3(p) {}
  NiPoint3A(__m128 p) { put(p); }
  NiPoint3 point() const { return *this; }
  __m128 get() const { return _mm_load_ps(&x); }
  void put(__m128 v) { _mm_store_ps(&x, v); }
  float squaredLength() const {
    PackedFloat4 squares = _mm_mul_ps(get(), get());
    PackedFloat4 yz = permute<0x99>(squares);
    PackedFloat4 sum = _mm_add_ss(squares, yz);
    sum = _mm_add_ss(sum, permute<0x55>(yz));
    return _mm_cvtss_f32(sum);
  }
  NiPoint3A operator*(float f) const {
    return _mm_mul_ps(get(), _mm_set1_ps(f));
  }
  NiPoint3A operator/(float f) const {
    return _mm_mul_ps(get(), _mm_div_ps(DirectX_g_XMOne, _mm_set1_ps(f)));
  }
  NiPoint3A operator-(const NiPoint3A &p) const {
    return _mm_sub_ps(get(), p.get());
  }
  NiPoint3A &normalize() {
    __m128 direction = get();
    PackedFloat4 squares = _mm_mul_ps(direction, direction);
    PackedFloat4 yz = permute<0x99>(squares);
    PackedFloat4 sum = _mm_add_ss(squares, yz);
    sum = _mm_add_ss(sum, permute<0x55>(yz));
    __m128 length = _mm_sqrt_ps(permute<0>(sum));
    __m128 unit = _mm_div_ps(direction, length);
    __m128 nonzero = _mm_cmpneq_ps(length, _mm_setzero_ps());
    __m128 finite = _mm_cmpneq_ps(length, DirectX_g_XMInfinity);
    unit = _mm_and_ps(unit, nonzero);
    put(_mm_and_ps(unit, finite));
    return *this;
  }
  NiPoint3A crossFrom(const NiPoint3A &other) const {
    PackedFloat4 azxy = permute<0xd2>(get());
    PackedFloat4 byzx = permute<0xc9>(other.get());
    __m128 ayzx = permute<0xd2>(azxy);
    __m128 bzxy = permute<0xc9>(byzx);
    __m128 positive = _mm_mul_ps(azxy, byzx);
    __m128 negative = _mm_mul_ps(ayzx, bzxy);
    NiPoint3A result;
    result.put(_mm_and_ps(_mm_sub_ps(positive, negative), DirectX_g_XMMask3));
    return result;
  }
};

extern const NiPoint3 NiPoint3_ZERO_2, NiPoint3_UNIT_Z;
extern float fCombatAnticipatedLocationMinTime_uValue_str, fSmallAngleS_CombatUtilities, fMinMoveSpeedSqrS_CombatUtilities, fCombatAnticipatedLocationCheckDistance_uValue_str;
struct ActorProcess {
  float AIProcess_GetHeadingRotationSpeed() const;
};
struct TESObjectREFR;
struct ReferenceMethods {
  void *preceding[172];
  void (*GetLinearVelocity)(const TESObjectREFR *, NiPoint3 &);
};
struct TESObjectREFR {
  const ReferenceMethods *methods;
  char formData[0x1a - 8];
  unsigned char formType;
  char refData[0xd0 - 0x1b];
  NiPoint3 position;
};
struct Actor : TESObjectREFR {
  char actorData[0x300 - sizeof(TESObjectREFR)];
  ActorProcess *process;
};
void BSUtilities_RotateVector_NiPoint3_float_NiPoint3_u_int(const NiPoint3 &, float, NiPoint3 &, int);
bool CombatUtilities_CheckStraightPathNavmeshFast(const TESObjectREFR *, const NiPoint3 &, NiPoint3 &, float);
void CombatUtilities_CalculateAnticipatedLocationSimple(const TESObjectREFR *ref, float time, NiPoint3 &predicted) {
  predicted = ref->position;
  if (time > fCombatAnticipatedLocationMinTime_uValue_str) {
    NiPoint3A displacement(NiPoint3_ZERO_2);
    NiPoint3A velocity;
    ref->methods->GetLinearVelocity(ref, velocity);
    const Actor *actor =
        ref->formType == 0x41 ? static_cast<const Actor *>(ref) : 0;
    float turnRate =
        actor && actor->process ? -actor->process->AIProcess_GetHeadingRotationSpeed() : 0.0f;
    float speedSquared = velocity.squaredLength();
    if (fabsf(turnRate) >= fSmallAngleS_CombatUtilities && speedSquared >= fMinMoveSpeedSqrS_CombatUtilities) {
      NiPoint3A normal = NiPoint3A(NiPoint3_UNIT_Z).crossFrom(velocity);
      normal.normalize();
      NiPoint3 radial = ((normal * sqrtf(speedSquared)) / turnRate).point();
      BSUtilities_RotateVector_NiPoint3_float_NiPoint3_u_int(radial, turnRate * time, displacement, 2);
      displacement = displacement - NiPoint3A(radial);
    } else {
      displacement = velocity * time;
    }
    predicted += displacement.point();
    if (displacement.squaredLength() > fCombatAnticipatedLocationCheckDistance_uValue_str * fCombatAnticipatedLocationCheckDistance_uValue_str &&
        !CombatUtilities_CheckStraightPathNavmeshFast(ref, ref->position, predicted, 0.0f))
      predicted = ref->position;
  }
}
}   // namespace ns_CombatUtilities_CalculateAnticipatedLocationSimple

// @f4 0x1410b2710
namespace ns_CombatUtilities_CalculateAnticipatedLocation {
extern "C" bool CalculateAnticipatedPathLocation_CombatUtilities(void* self, float a);
extern "C" void CombatUtilities_CalculateAnticipatedLocationSimple(void* self, float a, void* out);
extern "C" float fCombatAnticipatedLocationMinTime_uValue_str;

struct Cls {
    uint8_t unk00[0xd0];
    float unk_d0;
    float unk_d4;
    float unk_d8;
};

extern "C" void CombatUtilities_CalculateAnticipatedLocation(Cls* self, float a, float* out)
{
    if (a < fCombatAnticipatedLocationMinTime_uValue_str) {
        out[0] = self->unk_d0;
        out[1] = self->unk_d4;
        out[2] = self->unk_d8;
        return;
    }
    void* rcx = nullptr;
    if (*reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(self) + 0x1a) == 0x41) {
        rcx = self;
    }
    if (!CalculateAnticipatedPathLocation_CombatUtilities(rcx, a)) {
        CombatUtilities_CalculateAnticipatedLocationSimple(self, a, out);
    }
}
}   // namespace ns_CombatUtilities_CalculateAnticipatedLocation

// @f4 0x1410b27a0
namespace ns_CombatUtilities_CalculateAnticipatedLocationAndHeading {
// src: PC_PDB_2019 0x1410b27a0

extern float fCombatAnticipatedLocationMinTime_uValue_str;
extern float real_3f800000;
extern float real_bf800000;
extern float real_c0490fdb;
extern float real_40490fdb;
extern float TWOPI_CombatUtilities;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3 operator-(const NiPoint3& rhs) const {
        NiPoint3 out;
        out.x = x - rhs.x;
        out.y = y - rhs.y;
        out.z = z - rhs.z;
        return out;
    }
    float GetZAngleFromVector() const;
};

__declspec(align(16)) class NiPoint3A : public NiPoint3 {
public:
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; }
    NiPoint3A operator-(const NiPoint3A& rhs) const {
        NiPoint3A res;
        _mm_store_ps(&res.x, _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&rhs.x)));
        return res;
    }
    float pad;
};

class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual void Unk_3A();
    virtual void Unk_3B();
    virtual void Unk_3C();
    virtual void Unk_3D();
    virtual void Unk_3E();
    virtual void Unk_3F();
    virtual void Unk_40();
    virtual void Unk_41();
    virtual void Unk_42();
    virtual void Unk_43();
    virtual void Unk_44();
    virtual void Unk_45();
    virtual void Unk_46();
    virtual void Unk_47();
    virtual void Unk_48();
    virtual void Unk_49();
    virtual void Unk_4A();
    virtual void Unk_4B();
    virtual void Unk_4C();
    virtual void Unk_4D();
    virtual void Unk_4E();
    virtual void Unk_4F();
    virtual void Unk_50();
    virtual void Unk_51();
    virtual void Unk_52();
    virtual void Unk_53();
    virtual void Unk_54();
    virtual void Unk_55();
    virtual void Unk_56();
    virtual void Unk_57();
    virtual void Unk_58();
    virtual void Unk_59();
    virtual void Unk_5A();
    virtual void Unk_5B();
    virtual void Unk_5C();
    virtual void Unk_5D();
    virtual void Unk_5E();
    virtual void Unk_5F();
    virtual void Unk_60();
    virtual void Unk_61();
    virtual void Unk_62();
    virtual void Unk_63();
    virtual void Unk_64();
    virtual void Unk_65();
    virtual void Unk_66();
    virtual void Unk_67();
    virtual void Unk_68();
    virtual void Unk_69();
    virtual void Unk_6A();
    virtual void Unk_6B();
    virtual void Unk_6C();
    virtual void Unk_6D();
    virtual void Unk_6E();
    virtual void Unk_6F();
    virtual void Unk_70();
    virtual void Unk_71();
    virtual void Unk_72();
    virtual void Unk_73();
    virtual void Unk_74();
    virtual void Unk_75();
    virtual void Unk_76();
    virtual void Unk_77();
    virtual void Unk_78();
    virtual void Unk_79();
    virtual void Unk_7A();
    virtual void Unk_7B();
    virtual void Unk_7C();
    virtual void Unk_7D();
    virtual void Unk_7E();
    virtual void Unk_7F();
    virtual void Unk_80();
    virtual void Unk_81();
    virtual void Unk_82();
    virtual void Unk_83();
    virtual void Unk_84();
    virtual void Unk_85();
    virtual void Unk_86();
    virtual void Unk_87();
    virtual void Unk_88();
    virtual void Unk_89();
    virtual void Unk_8A();
    virtual void Unk_8B();
    virtual void Unk_8C();
    virtual void Unk_8D();
    virtual void Unk_8E();
    virtual void Unk_8F();
    virtual void Unk_90();
    virtual void Unk_91();
    virtual void Unk_92();
    virtual void Unk_93();
    virtual void Unk_94();
    virtual void Unk_95();
    virtual void Unk_96();
    virtual void Unk_97();
    virtual void Unk_98();
    virtual void Unk_99();
    virtual void Unk_9A();
    virtual void Unk_9B();
    virtual void Unk_9C();
    virtual void Unk_9D();
    virtual void Unk_9E();
    virtual void Unk_9F();
    virtual void Unk_A0();
    virtual void Unk_A1();
    virtual void Unk_A2();
    virtual void Unk_A3();
    virtual void Unk_A4();
    virtual void Unk_A5();
    virtual void Unk_A6();
    virtual void Unk_A7();
    virtual void Unk_A8();
    virtual void Unk_A9();
    virtual void Unk_AA();
    virtual void Unk_AB();
    virtual void Unk_AC();
    virtual void Unk_AD();
    virtual void Unk_AE();
    virtual void Unk_AF();
    virtual void Unk_B0();
    virtual void Unk_B1();
    virtual void Unk_B2();
    virtual void Unk_B3();
    virtual void Unk_B4();
    virtual void Unk_B5();
    virtual void Unk_B6();
    virtual void Unk_B7();
    virtual void Unk_B8();
    virtual void Unk_B9();
    virtual void Unk_BA();
    virtual void Unk_BB();
    virtual void Unk_BC();
    virtual void Unk_BD();
    virtual void Unk_BE();
    virtual void Unk_BF();
    virtual void Unk_C0();
    virtual void Unk_C1();
    virtual void Unk_C2();
    virtual void Unk_C3();
    virtual void Unk_C4();
    virtual void Unk_C5();
    virtual float Unk_C7();

    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    NiPoint3 location; // +0xd0
};

class Actor : public TESObjectREFR {
public:
    bool GetLookAtTarget(NiPoint3& arTarget) const;
    bool CanLookAtTarget() const;
    float GetTurningSpeed() const;
};

bool CalculateAnticipatedPathLocationAndDirection_CombatUtilities(Actor* apActor, float afTime, NiPoint3& arLocation, NiPoint3* apOut);

class CombatUtilities {
public:
    static void CalculateAnticipatedLocation(TESObjectREFR* apRef, float afTime, NiPoint3& arLocation);
    static void CalculateAnticipatedLocationSimple(TESObjectREFR* apRef, float afTime, NiPoint3& arLocation);
    static float CalculateAnticipatedLocationAndHeading(Actor* apActor, float afTime, NiPoint3& arLocation);
};

// src: PC_PDB_2019 0x1410b27a0
float CombatUtilities::CalculateAnticipatedLocationAndHeading(Actor* apActor, float afTime, NiPoint3& arLocation)
{
    if (afTime < fCombatAnticipatedLocationMinTime_uValue_str) {
        arLocation = apActor->location;
        return apActor->Unk_C7();
    }

    NiPoint3A lookAtTarget;
    if (apActor->GetLookAtTarget(lookAtTarget) && apActor->CanLookAtTarget()) {
        CalculateAnticipatedLocation(apActor, afTime, arLocation);
        NiPoint3A direction = lookAtTarget - arLocation;
        float heading = apActor->Unk_C7();
        float target;
        if (direction.x == 0.0f && direction.y == 0.0f) {
            target = heading;
        } else {
            target = direction.GetZAngleFromVector();
        }
        float diff = target - heading;
        float sign = 0.0f;
        if (diff != 0.0f) {
            sign = real_3f800000;
            if (diff < 0.0f) {
                if (diff > real_c0490fdb) {
                    diff = -diff;
                    sign = real_bf800000;
                } else {
                    diff += TWOPI_CombatUtilities;
                }
            } else if (diff > real_40490fdb) {
                diff = TWOPI_CombatUtilities - diff;
                sign = real_bf800000;
            }
        }
        float absDiff = diff < 0.0f ? -diff : diff;
        float maxTurn = apActor->GetTurningSpeed() * afTime;
        if (absDiff >= maxTurn) {
            absDiff = maxTurn;
        }
        return absDiff * sign + heading;
    }

    {
    NiPoint3 lookatVec;
    if (CalculateAnticipatedPathLocationAndDirection_CombatUtilities(apActor, afTime, arLocation, &lookatVec)) {
        if (lookatVec.x != 0.0f || lookatVec.y != 0.0f) {
            return lookatVec.GetZAngleFromVector();
        }
    } else {
        CalculateAnticipatedLocationSimple(apActor, afTime, arLocation);
    }
    }
    return apActor->Unk_C7();
}
}   // namespace ns_CombatUtilities_CalculateAnticipatedLocationAndHeading

// @f4 0x1410b29c0
namespace ns_CombatUtilities_CalculateAnticipatedLocationAndAim {
class NiPoint2 { public: float x,y; };
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
  void Set(const NiPoint3 &p) {x=p.x;y=p.y;z=p.z;}
};
struct ActorState {
  void **methods;
  float EyeHeight() { typedef float (*GetHeight)(ActorState *); return reinterpret_cast<GetHeight>(methods[16])(this); }
};
struct TESRace {char raceForm[0x1a0]; unsigned flags;bool HasFlag(unsigned bit) {return ((flags>>bit)&1)!=0;} };
class TESObjectREFR {
public:
  void **methods; char refState[0xd0-8]; NiPoint3 location;
};
class Actor : public TESObjectREFR {
public:
  char actorBases[0x128-0xe0]; ActorState state;
  char actorData[0x418-0x130]; TESRace *pRace;
  float Heading() {typedef float (*GetHeading)(Actor*);return reinterpret_cast<GetHeading>(methods[199])(this);}
};
extern NiPoint3 NiPoint3_ZERO_2;
extern NiPoint2 NiPoint2_ZERO;
extern float fCombatAnticipatedLocationMinTime_uValue_str,real_c0490fdb,real_40490fdb,TWOPI_CombatUtilities;
extern class NiPoint3 & Actor_GetActorRotation(Actor const *self, class NiPoint3 & arRotation);
extern bool Actor_GetCurrentAimAngles(Actor const *self, float & arfHeading, float & arfLooking);
extern bool Actor_GetLookAtTarget(Actor const *self, class NiPoint3 & arPoint);
extern bool Actor_CanLookAtTarget(Actor const *self);
extern void CombatUtilities_CalculateAnticipatedLocation(class TESObjectREFR * apRef, float afTime, class NiPoint3 & arLocation);
extern void CombatUtilities_GetAimAnglesFromVector_NiPoint3_float_float(class NiPoint3 const & arVector, float & arfHorizontalAngle, float & arfVerticalAngle);
extern void CombatUtilities_CalculateAnticipatedLocationSimple(class TESObjectREFR * apRef, float afTime, class NiPoint3 & arLocation);
extern bool Actor_GetMaximumAimAngles(Actor const *self, float & arfHeadingMaxLeft, float & arfHeadingMaxRight, float & arfLookingMaxDown, float & arfLookingMaxUp);
extern float NiPoint3_GetZAngleFromVector(NiPoint3 const *self);
extern bool Actor_IsPathing(Actor const *self);
extern float Actor_GetTurningSpeed(Actor const *self);
extern void ActorUtils_ApplyActorRotationInverse(class NiPoint3 const & arActorRotation, class NiPoint3 & arVector);
extern bool CalculateAnticipatedPathLocationAndDirection_CombatUtilities(Actor *,float,NiPoint3 &,NiPoint3 &);
class CombatUtilities {
public:
  static void CalculateAnticipatedLocationAndAim(Actor *,float,NiPoint3 &,NiPoint3 &,NiPoint2 &);
};
// src: PC_PDB_2019 0x1410b29c0
void CombatUtilities::CalculateAnticipatedLocationAndAim(Actor *apActor,float afTime,NiPoint3 &arLocation,NiPoint3 &arRotation,NiPoint2 &arAimAngles) {
  arRotation.x=NiPoint3_ZERO_2.x;arRotation.y=NiPoint3_ZERO_2.y;arRotation.z=NiPoint3_ZERO_2.z;
  arAimAngles=NiPoint2_ZERO;
  if(afTime<fCombatAnticipatedLocationMinTime_uValue_str) {
    arLocation.x=apActor->location.x;arLocation.y=apActor->location.y;arLocation.z=apActor->location.z;
    Actor_GetActorRotation(apActor,arRotation);
    Actor_GetCurrentAimAngles(apActor,arAimAngles.x,arAimAngles.y);
    return;
  }
  NiPoint3A lookAtTarget;
  bool hasTarget=Actor_GetLookAtTarget(apActor,lookAtTarget);
  bool canLook=hasTarget && Actor_CanLookAtTarget(apActor);
  if(canLook) CombatUtilities_CalculateAnticipatedLocation(apActor,afTime,arLocation);
  else {
    NiPoint3 direction;
    if(CalculateAnticipatedPathLocationAndDirection_CombatUtilities(apActor,afTime,arLocation,direction)) {
      float fignore;
      CombatUtilities_GetAimAnglesFromVector_NiPoint3_float_float(direction,arRotation.z,apActor->pRace->HasFlag(3)?arRotation.x:fignore);
    } else {
      CombatUtilities_CalculateAnticipatedLocationSimple(apActor,afTime,arLocation);Actor_GetActorRotation(apActor,arRotation);
    }
  }
  if(!hasTarget) return;
  NiPoint3A lookAtVec;
  lookAtVec.Set(arLocation);
  _mm_store_ps(&lookAtVec.x,_mm_sub_ps(_mm_load_ps(&lookAtTarget.x),_mm_load_ps(&lookAtVec.x)));
  lookAtVec.z-=apActor->state.EyeHeight();
  NiPoint2 maxAimHeadingAngles,maxAimLookingAngles;
  bool canAim=Actor_GetMaximumAimAngles(apActor,maxAimHeadingAngles.x,maxAimHeadingAngles.y,maxAimLookingAngles.x,maxAimLookingAngles.y);
  if(canLook) {
    float heading=apActor->Heading();
    float target=(lookAtVec.x!=0 || lookAtVec.y!=0)?NiPoint3_GetZAngleFromVector(&lookAtVec):heading;
    float delta=target-heading,sign=0;
    if(delta!=0) {
      sign=1;
      if(delta<0) {
        if(delta>real_c0490fdb) {delta=-delta;sign=-1;}
        else delta+=TWOPI_CombatUtilities;
      } else if(delta>real_40490fdb) {delta=TWOPI_CombatUtilities-delta;sign=-1;}
    }
    delta=fabsf(delta);
    if(!Actor_IsPathing(apActor) && delta <= (sign<0?maxAimHeadingAngles.x:maxAimHeadingAngles.y))
      Actor_GetActorRotation(apActor,arRotation);
    else {
      float maxTurn=Actor_GetTurningSpeed(apActor)*afTime;
      arRotation.z=heading+sign*(delta<maxTurn?delta:maxTurn);
    }
  }
  if(canAim) {
    NiPoint3 direction;
    direction.x=lookAtVec.x;direction.y=lookAtVec.y;direction.z=lookAtVec.z;
    ActorUtils_ApplyActorRotationInverse(arRotation,direction);
    CombatUtilities_GetAimAnglesFromVector_NiPoint3_float_float(direction,arAimAngles.x,arAimAngles.y);
    {float low=-maxAimHeadingAngles.x, high=maxAimHeadingAngles.y;float &value=arAimAngles.x;if(value>high) value=high;else if(value<low) value=low;}
    {float low=-maxAimLookingAngles.x, high=maxAimLookingAngles.y;float &value=arAimAngles.y;if(value>high) value=high;else if(value<low) value=low;}
  }
}
}   // namespace ns_CombatUtilities_CalculateAnticipatedLocationAndAim
