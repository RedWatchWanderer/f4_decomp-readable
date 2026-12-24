// Functions of gamebryo/corelibs/niparticle/NiPSysPlanarCollider in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiMatrix3.h"
#include "NiRefObject.h"
#include <math.h>
#include "NiTransform.h"

// @f4 0x141c75840
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_NiPSysPlanarCollider_Resolve {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

class NiParticleInfo {
public:
    NiPoint3 m_kVelocity;
    float m_fAge, m_fLifeSpan, m_fLastUpdate;
    unsigned short m_usGeneration, m_usCode;
    short sSubTexFrame;
    unsigned short sSubTexFrameCount;
};

class NiPSysData {
public:
    char particlesData[0x90];
    NiParticleInfo* m_pkParticleInfo;
};

class NiPlane {
public:
    NiPoint3 m_kNormal;
    float m_fConstant;
};

class NiPSysSpawnModifier;
class NiPSysColliderManager;
class NiAVObject;

class NiPSysCollider : public NiRefObject {
public:
    virtual NiPSysCollider* Resolve(float fInitialTime, float& fCollisionTime, NiPSysData* pkData,
                                    unsigned short usCurParticle, const NiPoint3& arPosition);
    float m_fBounce;
    bool m_bSpawnOnCollide, m_bDieOnCollide;
    NiPSysSpawnModifier* m_pkSpawnModifier;
    NiPoint3 m_kCollisionPoint;
    float m_fCollisionTime;
    NiPSysColliderManager* m_pkManager;
    NiPSysCollider* m_spNext; // The next collider occupies one pointer slot before the plane data.
};

class NiPSysPlanarCollider : public NiPSysCollider {
public:
    virtual NiPSysCollider* Resolve(float fInitialTime, float& fCollisionTime, NiPSysData* pkData,
                                    unsigned short usCurParticle, const NiPoint3& arPosition);
    NiAVObject* m_pkColliderObj;
    float m_fWidth, m_fHeight;
    NiPoint3 m_kXAxis, m_kYAxis;
    float m_fHalfSqScaledWidth, m_fHalfSqScaledHeight;
    NiPlane m_kPlane;
    NiPoint3 m_kPosition;
    NiMatrix3 m_kRotation;
};

static unsigned S2_NiPSysPlanarCollider; // Initialization guard for the contact tolerance.
static float sfCollisionEpsilon_NiPSysPlanarCollider;   // sfCollisionEpsilon

static inline const float& Component(const NiPoint4& row, int index) {
    return row.m_pt[index];
}

static inline void RotateAxis(const NiPoint3& axis, NiPoint3& result, const NiMatrix3& rotation) {
    result.x = axis.x * Component(rotation.m_pEntry[0], 0)
             + axis.y * Component(rotation.m_pEntry[1], 0)
             + axis.z * Component(rotation.m_pEntry[2], 0);
    result.y = axis.x * Component(rotation.m_pEntry[0], 1)
             + axis.y * Component(rotation.m_pEntry[1], 1)
             + axis.z * Component(rotation.m_pEntry[2], 1);
    result.z = axis.x * Component(rotation.m_pEntry[0], 2)
             + axis.y * Component(rotation.m_pEntry[1], 2)
             + axis.z * Component(rotation.m_pEntry[2], 2);
}

static inline NiPoint3 RotatedAxis(const NiMatrix3& rotation, NiPoint3 axis) {
    NiPoint3 result;
    RotateAxis(axis, result, rotation);
    return result;
}

// src: PC_PDB_2019 0x141c75840
NiPSysCollider* NiPSysPlanarCollider::Resolve(float fInitialTime, float& fCollisionTime, NiPSysData* pkData,
                                              unsigned short usCurParticle, const NiPoint3& arPosition) {
    const NiPoint3& velocity = pkData->m_pkParticleInfo[usCurParticle].m_kVelocity;
    bool hit = false;
    float startDistance = m_kPlane.m_kNormal.Dot(arPosition) - m_kPlane.m_fConstant;
    if (startDistance < 0.001f && -startDistance < 0.001f) {
        NiPoint3 delta = arPosition - m_kPosition;
        NiPoint3 u;
        RotateAxis(m_kXAxis, u, m_kRotation);
        NiPoint3 v;
        RotateAxis(m_kYAxis, v, m_kRotation);
        const float projectionU = delta.Dot(u);
        u *= projectionU;
        const float projectionV = delta.Dot(v);
        v *= projectionV;
        if (u.Dot(u) < m_fHalfSqScaledWidth && v.Dot(v) < m_fHalfSqScaledHeight) {
            fCollisionTime = fInitialTime;
            m_fCollisionTime = fInitialTime;
            m_kCollisionPoint = arPosition;
            return this;
        }
    } else {
        float duration = fCollisionTime - fInitialTime;
        NiPoint3 travel = velocity * duration;
        float normalTravel = m_kPlane.m_kNormal.Dot(travel);
        float endDistance = startDistance + normalTravel;
        if (fabsf(endDistance) < 0.001f)
            endDistance = 0.0f;
        if (endDistance * startDistance < 0.0f) {
            float interval = -(duration * startDistance / normalTravel);
            NiPoint3 point = arPosition + velocity * interval;
            // Initialize the rounding tolerance on the first crossing.
            if (!(S2_NiPSysPlanarCollider & 1u)) {
                S2_NiPSysPlanarCollider |= 1u;
                sfCollisionEpsilon_NiPSysPlanarCollider = powf(2.0f, -21.0f);
            }
            if ((m_kPlane.m_kNormal.Dot(point) - m_kPlane.m_fConstant) * startDistance < 0.0f) {
                float largest = fabsf(point.x);
                if (fabsf(point.y) > largest) largest = fabsf(point.y);
                if (fabsf(point.z) > largest) largest = fabsf(point.z);
                NiPoint3 adjustment = m_kPlane.m_kNormal * (sfCollisionEpsilon_NiPSysPlanarCollider * largest);
                if (startDistance < 0.0f)
                    point -= adjustment;
                else
                    point += adjustment;
            }
            NiPoint3 delta = point - m_kPosition;
            NiPoint3 localXAxis;
            localXAxis.y = m_kXAxis.y;
            localXAxis.x = m_kXAxis.x;
            localXAxis.z = m_kXAxis.z;
            NiPoint3 u = RotatedAxis(m_kRotation, localXAxis);
            NiPoint3 v(m_kYAxis);
            v = RotatedAxis(m_kRotation, v);
            const float projectionU = delta.Dot(u);
            u *= projectionU;
            const float projectionV = delta.Dot(v);
            v *= projectionV;
            if (u.Dot(u) < m_fHalfSqScaledWidth && v.Dot(v) < m_fHalfSqScaledHeight) {
                fCollisionTime = fInitialTime + interval;
                m_fCollisionTime = fCollisionTime;
                m_kCollisionPoint = point;
                hit = true;
            }
        }
    }
    NiPSysCollider* next = NiPSysCollider::Resolve(fInitialTime, fCollisionTime, pkData, usCurParticle, arPosition);
    if (next) return next;
    return hit ? this : 0;
}
}   // namespace ns_NiPSysPlanarCollider_Resolve
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x141c76030
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_NiPSysPlanarCollider_Update {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

class NiColorA;
class NiAVObject;
class NiPSysSpawnModifier;
class NiPSysColliderManager;

class NiParticleInfo {
public:
    const NiPoint3& QVelocity() const { return m_kVelocity; }
    void SetVelocity(const NiPoint3& value) { m_kVelocity = value; }
    NiPoint3 m_kVelocity;
    float m_fAge, m_fLifeSpan, m_fLastUpdate;
    unsigned short m_usCode;
    unsigned char particleState[6];
};
class NiPSysData {
public:
    unsigned char particlesData[0x90];
    NiParticleInfo* m_pkParticleInfo;
};
class NiPSysCollider : public NiRefObject {
public:
    float m_fBounce;
    bool m_bSpawnOnCollide, m_bDieOnCollide;
    NiPSysSpawnModifier* m_pkSpawnModifier;
    NiPoint3 m_kCollisionPoint;
    float m_fCollisionTime;
    NiPSysColliderManager* m_pkManager;
    NiPSysCollider* m_spNext;

    virtual void Update(float, NiPSysData*, unsigned short, NiPoint3*, NiPoint3*, NiColorA*);
};
class NiPlane {
public:
    NiPoint3 m_kNormal;
    float m_fConstant;
};
class NiPSysPlanarCollider : public NiPSysCollider {
public:
    NiAVObject* m_pkColliderObj;
    float m_fWidth, m_fHeight;
    NiPoint3 m_kXAxis, m_kYAxis;
    float m_fHalfSqScaledWidth, m_fHalfSqScaledHeight;
    NiPlane m_kPlane;
    NiPoint3 m_kPosition;
    NiMatrix3 m_kRotation;
    NiTransform m_kLastColliderTransform, m_kLastPSysTransform;

    virtual void Update(float, NiPSysData*, unsigned short, NiPoint3*, NiPoint3*, NiColorA*);
};

// src: PC_PDB_2019 0x141c76030
void NiPSysPlanarCollider::Update(float fTime, NiPSysData* pkData, unsigned short usCurParticle,
                                  NiPoint3* apVerts, NiPoint3* apNormals, NiColorA* apColors)
{
    NiParticleInfo& particle = pkData->m_pkParticleInfo[usCurParticle];
    const NiPoint3& incoming = particle.QVelocity();
    NiPoint3 correction = m_kPlane.m_kNormal;
    float normalSpeed = incoming.Dot(correction);
    correction *= -normalSpeed;
    if (fTime == m_fCollisionTime && normalSpeed < 0.001f) {
        particle.SetVelocity(incoming + correction);
    } else {
        correction *= 2.0f;
        particle.SetVelocity(incoming + correction);
        particle.SetVelocity(particle.QVelocity() * m_fBounce);
    }
    NiPSysCollider::Update(fTime, pkData, usCurParticle, apVerts, apNormals, apColors);
}
}   // namespace ns_NiPSysPlanarCollider_Update
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
