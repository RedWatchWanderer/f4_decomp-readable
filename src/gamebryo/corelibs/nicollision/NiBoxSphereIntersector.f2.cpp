// Functions of gamebryo/corelibs/nicollision/NiBoxSphereIntersector in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include "NiPoint3.h"
#include "shared/NiBoundingVolume.h"

// @f4 0x141bfc1c0  gamebryo/corelibs/nicollision/NiBoxSphereIntersector.cpp:55
namespace ns_NiBoxSphereIntersector_ComputeContactInformation {
struct NiPoint3 {
    float x, y, z;

    NiPoint3(float px, float py, float pz) : x(px), y(py), z(pz) {}
    NiPoint3(const NiPoint3& rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}

    NiPoint3& operator=(const NiPoint3& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }

    NiPoint3& operator+=(const NiPoint3& rhs) {
        x += rhs.x;
        y += rhs.y;
        z += rhs.z;
        return *this;
    }

    NiPoint3& operator-=(const NiPoint3& rhs) {
        x -= rhs.x;
        y -= rhs.y;
        z -= rhs.z;
        return *this;
    }

    NiPoint3& operator*=(float scale) {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }

    NiPoint3 operator*(float scale) const {
        return NiPoint3(x * scale, y * scale, z * scale);
    }

    float SquaredLength() const {
        return x * x + y * y + z * z;
    }

    void Unitize() {
        float length = sqrtf(SquaredLength());
        if (length > 1.0e-6f) {
            float inv = 1.0f / length;
            x *= inv;
            y *= inv;
            z *= inv;
        } else {
            x = 0.0f;
            y = 0.0f;
            z = 0.0f;
        }
    }
};


struct NiBoxBV : NiBoundingVolume {
    NiPoint3 m_kBox_m_kCenter;
    NiPoint3 m_kBox_m_akAxis[3];
    float m_kBox_m_afExtent[3];
};

struct NiSphereBV : NiBoundingVolume {
    NiPoint3 m_kSphere_m_kCenter;
    float m_kSphere_m_fRadius;
};

struct NiIntersector {
    virtual ~NiIntersector();
    float maxTime;
    float timeStep;
    float inverseTimeStep;
    float tolerance;
    unsigned maxIterations;
    int intersectionType;
    float contactTime;
    NiPoint3 contactPoint;
    NiPoint3 contactNormal;
};

struct NiBoxSphereIntersector : NiIntersector {
    const NiBoxBV* m_kBox;
    const NiSphereBV* m_kSphere;
    float m_fInvRadiusSqr;
    float m_afParameter[3];

    void ComputeContactInformation(const NiPoint3& boxVelocity, const NiPoint3& sphereVelocity);
};

void NiPoint3_Unitize(NiPoint3* normal);

// src: RTTI class and contact point and normal outputs
void NiBoxSphereIntersector::ComputeContactInformation(const NiPoint3& kV0, const NiPoint3& kV1) {
    if (intersectionType == 2) {
        contactPoint = kV0;
        contactPoint *= contactTime;
        contactPoint += m_kBox->m_kBox_m_kCenter;
        for (int i = 0; i < 3; ++i) {
            NiPoint3 scratch = m_kBox->m_kBox_m_akAxis[i];
            scratch *= m_afParameter[i];
            contactPoint += scratch;
        }
        for (int i = 0; i < 3; ++i) {
            contactPoint += m_kBox->m_kBox_m_akAxis[i] * m_afParameter[i];
        }
        contactNormal = kV1;
        contactNormal *= contactTime;
        contactNormal += m_kSphere->m_kSphere_m_kCenter;
        contactNormal -= contactPoint;
        contactNormal.Unitize();
    } else {
        float fDeltaVSqr = kV1.SquaredLength() - kV0.SquaredLength();
        if (fDeltaVSqr < -1.0e-5f) {
            NiPoint3 direction = kV0;
            direction.Unitize();
            direction *= -2.0f * m_kSphere->m_kSphere_m_fRadius;
            direction += m_kBox->m_kBox_m_kCenter;
            direction -= m_kSphere->m_kSphere_m_kCenter;
            direction.Unitize();
            contactPoint = direction;
            contactPoint *= m_kSphere->m_kSphere_m_fRadius;
            contactPoint += m_kSphere->m_kSphere_m_kCenter;
            contactNormal = direction * -1.0f;
        } else {
            if (fDeltaVSqr > 1.0e-5f) {
                contactPoint = m_kBox->m_kBox_m_kCenter;
                for (int i = 0; i < 3; ++i) {
                    NiPoint3 scratch = m_kBox->m_kBox_m_akAxis[i];
                    scratch *= m_afParameter[i];
                    contactPoint += scratch;
                }
                contactPoint = m_kBox->m_kBox_m_kCenter;
                for (int i = 0; i < 3; ++i) {
                    contactPoint += m_kBox->m_kBox_m_akAxis[i] * m_afParameter[i];
                }
            } else {
                contactPoint = m_kSphere->m_kSphere_m_kCenter;
                contactPoint += m_kBox->m_kBox_m_kCenter;
                contactPoint *= 0.5f;
            }
            contactNormal = m_kSphere->m_kSphere_m_kCenter;
            contactNormal -= contactPoint;
            NiPoint3_Unitize(&contactNormal);
        }
    }
}
}   // namespace ns_NiBoxSphereIntersector_ComputeContactInformation
