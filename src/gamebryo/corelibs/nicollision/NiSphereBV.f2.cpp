// Functions of gamebryo/corelibs/nicollision/NiSphereBV in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>

// @f4 0x141bf0e20
namespace ns_NiSphereBV_SphereTriTestIntersect {
// src: PC_PDB_2019 0x141bf0e20 (function name)
// src: PDB 1.10.155 (class, member, method, parameter and local names, layouts)
class NiStream;
class NiTransform;

// src: PDB 1.10.155 (members, constructors, assignment and the operators used here, with their parameters)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    bool operator==(const NiPoint3& pt) const { return x == pt.x && y == pt.y && z == pt.z; }
    bool operator!=(const NiPoint3& pt) const { return !(*this == pt); }

    NiPoint3 operator-(const NiPoint3& pt) const { return NiPoint3(x - pt.x, y - pt.y, z - pt.z); }

    friend NiPoint3 operator*(float fScalar, const NiPoint3& pt)
    {
        return NiPoint3(fScalar * pt.x, fScalar * pt.y, fScalar * pt.z);
    }

    float x;
    float y;
    float z;
};

// NiPoint3::ZERO (src: PDB 1.10.155), a static member the shared map does not name
extern const NiPoint3 NiPoint3_ZERO_2;

// src: PDB 1.10.155 (members)
class NiSegment
{
public:
    NiPoint3 m_kOrigin;
    NiPoint3 m_kDirection;
};

// src: PDB 1.10.155 (members)
class NiSphere
{
public:
    NiPoint3 m_kCenter;
    float m_fRadius;
};

// src: PDB 1.10.155 (members)
class NiTrigon
{
public:
    NiPoint3 m_kOrigin;
    NiPoint3 m_kEdge0;
    NiPoint3 m_kEdge1;
};

// src: PDB 1.10.155 (the two Compute overloads used here and their parameters)
class NiSqrDistance
{
public:
    static float Compute(const NiSegment& kSeg, const NiTrigon& kTri, float& fSegParm, float& fTriParm0,
                         float& fTriParm1);
    static float Compute(const NiPoint3& kPnt, const NiTrigon& kTri, float& fTriParam0, float& fTriParam1);
};

// src: PDB 1.10.155 (virtual slots 0 to 9 and their names)
class NiBoundingVolume
{
public:
    virtual void LoadBinary(NiStream&);
    virtual void SaveBinary(NiStream&);
    virtual ~NiBoundingVolume();
    virtual int Type() const;
    virtual unsigned WhichObjectIntersect() const;
    virtual void UpdateWorldData(const NiBoundingVolume&, const NiTransform&) = 0;
    virtual NiBoundingVolume* Create() const = 0;
    virtual NiBoundingVolume* Clone() const = 0;
    virtual void Copy(const NiBoundingVolume&) = 0;
    virtual bool operator==(const NiBoundingVolume&) const = 0;
};

// src: PDB 1.10.155 (base, member, GetSphere, GetCenter, SphereTriTestIntersect and its parameters)
class NiSphereBV : public NiBoundingVolume
{
public:
    const NiSphere& GetSphere() const { return m_kSphere; }
    const NiPoint3& GetCenter() const { return m_kSphere.m_kCenter; }

    static bool SphereTriTestIntersect(float fTime, const NiBoundingVolume& kABV0, const NiPoint3& kV0,
                                       const NiPoint3& kVert0, const NiPoint3& kVert1, const NiPoint3& kVert2,
                                       const NiPoint3& kV1);

private:
    NiSphere m_kSphere;
};

// Whether the sphere kABV0, moving at kV0, meets the triangle kVert0 kVert1 kVert2, moving at kV1, within fTime. In
// the triangle's frame the sphere's centre sweeps a segment (or stays put when they do not move apart); the sphere
// meets the triangle when that segment or point comes within its radius of it.
bool NiSphereBV::SphereTriTestIntersect(float fTime, const NiBoundingVolume& kABV0, const NiPoint3& kV0,
                                        const NiPoint3& kVert0, const NiPoint3& kVert1, const NiPoint3& kVert2,
                                        const NiPoint3& kV1)
{
    const NiSphereBV& sphere = static_cast<const NiSphereBV&>(kABV0);

    float fT0;
    float fT1;
    float squaredDistance;
    NiTrigon kTri;
    kTri.m_kOrigin = kVert0;
    kTri.m_kEdge0 = kVert1 - kVert0;
    kTri.m_kEdge1 = kVert2 - kVert0;

    NiPoint3 relativeVelocity = kV0 - kV1;

    if (relativeVelocity != NiPoint3_ZERO_2)
    {
        float fS0;
        NiSegment kSeg;
        kSeg.m_kOrigin = sphere.GetCenter();
        kSeg.m_kDirection = fTime * relativeVelocity;

        squaredDistance = NiSqrDistance::Compute(kSeg, kTri, fS0, fT0, fT1);
    }
    else
    {
        squaredDistance = NiSqrDistance::Compute(sphere.GetCenter(), kTri, fT0, fT1);
    }

    return squaredDistance <= sphere.GetSphere().m_fRadius * sphere.GetSphere().m_fRadius;
}
}   // namespace ns_NiSphereBV_SphereTriTestIntersect

// @f4 0x141bf0fb0
namespace ns_NiSphereBV_SphereSphereFindIntersect {
// Sweeps two moving bounding spheres against each other over a time step: finds the first time of contact,
// the contact point and, on request, the unit contact normals.

struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float initialX, float initialY, float initialZ) : x(initialX), y(initialY), z(initialZ) {}
    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    NiPoint3 operator+(const NiPoint3& other) const { return NiPoint3(x + other.x, y + other.y, z + other.z); }
    NiPoint3 operator-(const NiPoint3& other) const { return NiPoint3(x - other.x, y - other.y, z - other.z); }
    NiPoint3 operator*(float scale) const { return NiPoint3(x * scale, y * scale, z * scale); }
    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
    float operator*(const NiPoint3& other) const { return x * other.x + y * other.y + z * other.z; }
    float SqrLength() const { return x * x + y * y + z * z; }
    float Unitize();
};

struct NiBoundingVolume {
    virtual ~NiBoundingVolume() {}
};

struct NiSphere {
    NiPoint3 center;
    float radius;
};

struct NiSphereBV : public NiBoundingVolume {
    NiSphere sphere;

    const NiPoint3& GetCenter() const { return sphere.center; }
    float GetRadius() const { return sphere.radius; }
};

extern NiPoint3 NiPoint3_UNIT_X;
extern float NiPoint3_Unitize(NiPoint3*);

inline float NiPoint3::Unitize()
{
    return NiPoint3_Unitize(this);
}

bool NiSphereBV_SphereSphereFindIntersect(float maxTime, const NiBoundingVolume& volumeA, const NiPoint3& velocityA,
    const NiBoundingVolume& volumeB, const NiPoint3& velocityB, float& contactTime, NiPoint3& contactPoint,
    bool computeNormals, NiPoint3& normalA, NiPoint3& normalB)
{
    const NiSphereBV& sphereA = static_cast<const NiSphereBV&>(volumeA);
    const NiSphereBV& sphereB = static_cast<const NiSphereBV&>(volumeB);

    NiPoint3 relativeVelocity = velocityB - velocityA;
    NiPoint3 offset = sphereB.GetCenter() - sphereA.GetCenter();
    float speedSquared = relativeVelocity.SqrLength();
    float distanceSquared = offset.SqrLength();
    float radiusSum = sphereA.GetRadius() + sphereB.GetRadius();
    float radiusSumSquared = radiusSum * radiusSum;

    if (speedSquared > 0.0f) {
        float approach = offset * relativeVelocity;
        if (!(approach > 0.0f)) {
            float travel = speedSquared * maxTime;
            if (-travel > approach && (approach * 2.0f + travel) * maxTime + distanceSquared > radiusSumSquared + 1e-5f)
                return false;

            float gap = distanceSquared - radiusSumSquared;
            float discriminant = approach * approach - gap * speedSquared;
            if (discriminant >= 0.0f) {
                if (!(gap > 0.0f)) {
                    contactTime = 0.0f;
                    contactPoint = (sphereA.GetCenter() + sphereB.GetCenter()) * 0.5f;
                    if (computeNormals) {
                        if (distanceSquared > 1.1920929e-07f) {
                            normalA = offset;
                            normalA.Unitize();
                        } else {
                            normalA = NiPoint3_UNIT_X;
                        }
                        normalB = -normalA;
                    }
                    return true;
                }

                float time = -((sqrtf(discriminant) + approach) / speedSquared);
                contactTime = time;
                if (!(time >= 0.0f))
                    contactTime = 0.0f;
                else if (time > maxTime)
                    contactTime = maxTime;

                NiPoint3 separation = offset + relativeVelocity * contactTime;
                contactPoint = sphereA.GetCenter() + velocityA * contactTime + separation * (sphereA.GetRadius() / radiusSum);
                if (computeNormals) {
                    normalA = separation;
                    normalA.Unitize();
                    normalB = -normalA;
                }
                return true;
            }
            return false;
        }
    }

    if (distanceSquared <= radiusSumSquared) {
        contactTime = 0.0f;
        if (velocityB.SqrLength() > velocityA.SqrLength()) {
            normalA = sphereB.GetCenter() - sphereA.GetCenter();
            normalA.Unitize();
            contactPoint = sphereA.GetCenter() + normalA * sphereA.GetRadius();
            normalB = -normalA;
        } else {
            normalB = sphereA.GetCenter() - sphereB.GetCenter();
            normalB.Unitize();
            contactPoint = sphereB.GetCenter() + normalB * sphereB.GetRadius();
            normalA = -normalB;
        }
        return true;
    }
    return false;
}
}   // namespace ns_NiSphereBV_SphereSphereFindIntersect
