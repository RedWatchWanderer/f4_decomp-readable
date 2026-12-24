// Functions of Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x1416b2a20
namespace ns_hknpStreamContactJacobianUtil_getJacModHdr {
extern int StreamContactSolver_sizeoOfJacFriction_frictionDataSize[];

void *hknpStreamContactJacobianUtil_getJacModHdr(void *object) {
  const char *bytes = static_cast<const char *>(object);
  uint8_t third = bytes[3];
  uint8_t second = bytes[2];
  int offset = StreamContactSolver_sizeoOfJacFriction_frictionDataSize[third] + ((second + 2) << 5);
  return static_cast<char *>(object) + offset;
}
}   // namespace ns_hknpStreamContactJacobianUtil_getJacModHdr

// @f4 0x1416b2a50
namespace ns_hknpStreamContactJacobianUtil_getJacModSurfaceVel {
// Stand-in (Q5 flagged until include/ has the class).
struct Cls {
    uint32_t f00;       // +0x00
    uint8_t f04;        // +0x04

    Cls* hknpStreamContactJacobianUtil_getJacModSurfaceVel();
};

Cls* Cls::hknpStreamContactJacobianUtil_getJacModSurfaceVel()
{
    return (Cls*)((char*)this + (f04 ? 0x10 : 0));
}
}   // namespace ns_hknpStreamContactJacobianUtil_getJacModSurfaceVel

// @f4 0x1416b2a70
namespace ns_hknpStreamContactJacobianUtil_getJacModInertiaFactor {
// Reasoned: the address of a part chosen by two flags in the byte at 0x04 (16 bytes each).
struct hknpStreamContactJacobianUtil_getJacModInertiaFactor_Object
{
    void* hknpStreamContactJacobianUtil_getJacModInertiaFactor();

    uint32_t unk00;
    uint8_t  flags; // 0x04
};

void* hknpStreamContactJacobianUtil_getJacModInertiaFactor_Object::hknpStreamContactJacobianUtil_getJacModInertiaFactor()
{
    uint8_t f = flags;
    int32_t offset = (f ? 0x10 : 0) + (int32_t)(((uint64_t)f << 3) & 0x10);
    return (char*)this + offset;
}
}   // namespace ns_hknpStreamContactJacobianUtil_getJacModInertiaFactor

// @f4 0x1416b2aa0
namespace ns_hknpStreamContactJacobianUtil_getJacModMfoldData {
namespace hknpStreamContactSolverTypes {
struct __declspec(align(16)) JacModHdr {
    hkUint32 m_enabledModifiers;
    unsigned char m_modifierFlags;
};
static_assert(sizeof(JacModHdr) == 16, "Jacobian modifier header stride");

struct JacModMfoldData;
}

class hknpStreamContactJacobianUtil {
public:
    static hknpStreamContactSolverTypes::JacModMfoldData* getJacModMfoldData(
        const hknpStreamContactSolverTypes::JacModHdr* header);
};

// src: PC_PDB_2019 0x1416b2aa0
hknpStreamContactSolverTypes::JacModMfoldData* hknpStreamContactJacobianUtil::getJacModMfoldData(
    const hknpStreamContactSolverTypes::JacModHdr* header)
{
    const unsigned char flags = header->m_modifierFlags;
    const hk_size_t blockSize = sizeof(hknpStreamContactSolverTypes::JacModHdr);
    const int headerBytes = flags ? static_cast<int>(blockSize) : 0;
    const int surfaceVelocityBytes = static_cast<int>(hkUlong(flags) << 3) & static_cast<int>(blockSize);
    const int otherModifierBytes = static_cast<int>(hkUlong(flags) << 4) & static_cast<int>(blockSize);
    const int offset = surfaceVelocityBytes + otherModifierBytes + headerBytes;
    return reinterpret_cast<hknpStreamContactSolverTypes::JacModMfoldData*>(
        reinterpret_cast<unsigned char*>(const_cast<hknpStreamContactSolverTypes::JacModHdr*>(header)) + offset);
}
}   // namespace ns_hknpStreamContactJacobianUtil_getJacModMfoldData

// @f4 0x1416b2ae0
namespace ns_hknpStreamContactJacobianUtil_getProjVelDiff {
struct hknpBodyId {
    unsigned int m_value;
};

struct hknpManifoldCollisionCache;

struct hkPackedUnitVector3 {
    unsigned short m_values[3];
};

struct hknpMotionPropertiesId {
    unsigned short m_value;
};

struct hknpSolverIdDiscriminant {};

class hknpMotion { public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    hknpBodyId m_firstAttachedBodyId;
    hkHandle<unsigned int, 2147483647u, hknpSolverIdDiscriminant> m_solverId;
    hkHalf m_linearVelocityCage[3];
    hkHalf m_integrationFactor;
    hknpMotionPropertiesId m_motionPropertiesId;
    hkHalf m_maxLinearAccelerationDistancePerStep;
    hkHalf m_maxRotationToPreventTunneling;
    unsigned char m_cellIndex;
    unsigned char m_spaceSplitterWeight;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;
};

struct hknpStreamContactJacobian {
    unsigned char m_type;
    unsigned char m_flags;
    unsigned char m_numPoints;
    unsigned char m_frictionType;
    unsigned char m_modTypes;
    unsigned char m_manifoldType;
    unsigned char m_clipImpulseFraction;
    unsigned char m_padding0;
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    unsigned int m_solverVelIdA;
    unsigned int m_solverVelIdB;
    float m_clipMaxImpulse;
    unsigned int m_padding1;
    hkVector4f m_normal;
    hkPackedUnitVector3 m_contactPlaneNormal;
    unsigned short m_padding2;
    hknpManifoldCollisionCache* m_manifoldCache;
};

struct hknpStreamContactJacobianUtil {
    // src: PC_PDB_2019 0x1416b2ae0
    static void getProjVelDiff(const hknpStreamContactJacobian* jh, int numPoints, const hknpMotion& motionA, const hknpMotion& motionB, hkSimdFloat32* dv);
};

// src: PC_PDB_2019 0x1416b2ae0
void hknpStreamContactJacobianUtil::getProjVelDiff(const hknpStreamContactJacobian* jh, int numPoints, const hknpMotion& motionA, const hknpMotion& motionB, hkSimdFloat32* dv)
{
    const hkVector4f* __restrict ja;
    ja = (const hkVector4f*)((const char*)jh + 0x40);
    for (int i = 0; numPoints > i; ++i) {
        hkVector4f v=(&motionA.m_linearVelocity)[0];
        hkVector4f d=ja[1];
        hkVector4f a=(&motionA.m_angularVelocity)[0];
        v.sub((&motionB.m_linearVelocity)[0]);
        d.mul((&motionB.m_angularVelocity)[0]);
        a.mul(ja[0]);
        v.mul(jh->m_normal);
        d.add(a);
        d.add(v);
        dv[i]=d.horizontalAdd<3>();
        ja += 2;
    }
}
}   // namespace ns_hknpStreamContactJacobianUtil_getProjVelDiff

// @f4 0x1416b2b50
namespace ns_hknpStreamContactJacobianUtil_getPointEffMass {
// src: reasoned; the address of the +0xc part of 32-byte record i + 2. Name unknown.
void* hknpStreamContactJacobianUtil_getPointEffMass(char* object, int index)
{
    return object + 0xc + ((index + 2) << 5);
}
}   // namespace ns_hknpStreamContactJacobianUtil_getPointEffMass

// @f4 0x1416b2b70
namespace ns_hknpStreamContactJacobianUtil_getPointEffMassStride {
// src: reasoned - constant getter
int hknpStreamContactJacobianUtil_getPointEffMassStride()
{
    return 0x20;
}
}   // namespace ns_hknpStreamContactJacobianUtil_getPointEffMassStride

// @f4 0x1416b2b80
namespace ns_hknpStreamContactJacobianUtil_getPointRhs {
// src: reasoned; the address of the +0x1c part of 32-byte record i + 2. Name unknown.
void* hknpStreamContactJacobianUtil_getPointRhs(char* object, int index)
{
    return object + 0x1c + ((index + 2) << 5);
}
}   // namespace ns_hknpStreamContactJacobianUtil_getPointRhs

// @f4 0x1416b2ba0
namespace ns_hknpStreamContactJacobianUtil_scaleFriction {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x2];
    unsigned char m2; // +0x2
    unsigned char m3; // +0x3
};

struct Object2
{
    uint8_t pad0[0xc];
    float mc; // +0xc
    uint8_t pad10[0xc];
    float m1c; // +0x1c
    uint8_t pad20[0x1c];
    float m3c; // +0x3c
    uint8_t pad40[0xc];
    float m4c; // +0x4c
    uint8_t pad50[0x1c];
    float m6c; // +0x6c
    uint8_t pad70[0xc];
    float m7c; // +0x7c
};


void hknpStreamContactJacobianUtil_scaleFriction(Object* apArg1, float apArg2, float apArg3)
{
    if (3 <= apArg1->m3)
    {
        Object2* sub = (Object2*)((uint8_t*)apArg1 + ((__int64)((apArg1->m2 + 2) << 5)));
        float value4 = sub->m4c * apArg2;
        sub->m1c = apArg2 * sub->m1c;
        sub->m4c = value4;
        (&sub->m6c)[0] = (apArg2 * sub->m6c);
        {
            float value6 = apArg3 * (&sub->m3c)[0];
            sub->mc = sub->mc * apArg3;
            (&sub->m3c)[0] = value6;
            sub->m7c = apArg3 * (&sub->m7c)[0];
        }
    }
}
}   // namespace ns_hknpStreamContactJacobianUtil_scaleFriction

// @f4 0x1416b2c10
namespace ns_hknpStreamContactJacobianUtil_disableContact {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
    uint8_t unk05;
};

void hknpStreamContactJacobianUtil_disableContact(UnkObject* self) {
    self->unk05 = 3;
}
}   // namespace ns_hknpStreamContactJacobianUtil_disableContact

// @f4 0x1416b2c20
namespace ns_hknpStreamContactJacobianUtil_setMaxImpulse {
// src: reasoned layout from this setter
struct State {
    unsigned char bit0 : 1;   // 00
    unsigned char bit1 : 1;
    unsigned char bit2 : 1;
    unsigned char dirty : 1;
    unsigned char unk01[5];
    unsigned char marker;     // 06
    unsigned char unk07[0x11];
    float value;              // 18
};

// src: reasoned; stores the value, clears bit 3 and sets the marker byte to 0xff. Name unknown.
void hknpStreamContactJacobianUtil_setMaxImpulse(State* state, float value)
{
    state->dirty = 0;
    state->value = value;
    state->marker = 0xff;
}
}   // namespace ns_hknpStreamContactJacobianUtil_setMaxImpulse

// @f4 0x1416b2c40
namespace ns_hknpStreamContactJacobianUtil_scaleEffectiveMass {
struct hkVector4f
{
    float& operator()(int i) { return m_quad.m128_f32[i]; }
    __m128 m_quad;
};

struct hknpStreamContactJacobian
{
    struct JacAng
    {
        hkVector4f m_angular[2];    // effective mass in m_angular[0](3)
    };

    uint8_t m_type;
    uint8_t m_flags;
    uint8_t m_numPoints;
    char pad03[0x3d];
    JacAng m_jacAng[1];             // 0x40
};

struct hknpStreamContactJacobianUtil
{
    static void scaleEffectiveMass(hknpStreamContactJacobian* jh, float factor);
};

// src: PC_PDB_2019 0x1416b2c40
void hknpStreamContactJacobianUtil::scaleEffectiveMass(hknpStreamContactJacobian* jh, float factor)
{
    hknpStreamContactJacobian::JacAng* ja = jh->m_jacAng;
    const int numPoints = jh->m_numPoints;
    for (int i = 0; i < numPoints; i++)
    {
        ja->m_angular[0](3) *= factor;
        ja++;
    }
}
}   // namespace ns_hknpStreamContactJacobianUtil_scaleEffectiveMass

// @f4 0x1416b2ce0
namespace ns_hknpStreamContactJacobianUtil_scalePenetrations {
struct Slot
{
    char pad00[0x1c];
    float timer;            // 0x1c
};

struct Owner
{
    char pad00[2];
    uint8_t count;          // 0x02
    char pad03[0x40 - 3];
    Slot slots[1];   // 0x40

    void hknpStreamContactJacobianUtil_scalePenetrations(float scale);
};

void Owner::hknpStreamContactJacobianUtil_scalePenetrations(float scale)
{
    Slot* slot = slots;
    int n = count;
    for (int i = 0; i < n; ++i, ++slot)
    {
        if (slot->timer > 0.0f)
            slot->timer *= scale;
    }
}
}   // namespace ns_hknpStreamContactJacobianUtil_scalePenetrations
