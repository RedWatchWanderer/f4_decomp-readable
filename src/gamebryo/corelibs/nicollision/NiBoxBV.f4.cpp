// Functions of gamebryo/corelibs/nicollision/NiBoxBV in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141be5410
namespace ns_NiBoxBV_BoxSphereFindIntersect {
class NiPoint3 {
public:
    float x, y, z;

    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }

    NiPoint3& operator=(const NiPoint3& point) {
        x = point.x;
        y = point.y;
        z = point.z;
        return *this;
    }
};

class NiBoundingVolume {
public:
    virtual ~NiBoundingVolume();
};

class NiBoxBV : public NiBoundingVolume {
public:
    static bool BoxSphereFindIntersect(float time, const NiBoundingVolume& volume0, const NiPoint3& velocity0,
        const NiBoundingVolume& volume1, const NiPoint3& velocity1, float& contactTime, NiPoint3& contactPoint,
        bool findNormals, NiPoint3& normal0, NiPoint3& normal1);
};

class NiSphereBV : public NiBoundingVolume {};

class NiIntersector {
public:
    enum IntersectionType { kUnset, kDisjoint, kContact, kOverlap };

    virtual ~NiIntersector();
    virtual void Test(const NiPoint3& velocity0, const NiPoint3& velocity1);
    virtual void Find(const NiPoint3& velocity0, const NiPoint3& velocity1);
    IntersectionType GetIntersectionType() const;
    float GetContactTime() const;
    const NiPoint3& GetContactPoint() const; // Contact point.
    const NiPoint3& GetContactNormal() const; // Contact normal.

protected:
    virtual float Pseudodistance(const NiPoint3& velocity0, const NiPoint3& velocity1, float time) const;
    virtual void ComputeContactInformation(const NiPoint3& velocity0, const NiPoint3& velocity1);

private:
    float maxTime, timeStep, inverseTimeStep, distanceThreshold;
    int maxIterations;
    IntersectionType intersectionType;
    float contactTime;
    NiPoint3 contactPoint, contactNormal;
};

class NiBoxSphereIntersector : public NiIntersector {
public:
    NiBoxSphereIntersector(const NiBoxBV& box, const NiSphereBV& sphere, float time, float timeStep,
        float distanceThreshold, int maxIterations);

protected:
    float Pseudodistance(const NiPoint3& velocity0, const NiPoint3& velocity1, float time) const override;
    void ComputeContactInformation(const NiPoint3& velocity0, const NiPoint3& velocity1) override;

private:
    const NiBoxBV& box;
    const NiSphereBV& sphere;
    float inverseRadiusSquared;
    NiPoint3 closestPoint;
};

static_assert(sizeof(NiIntersector) == 0x40, "NiIntersector layout");
static_assert(sizeof(NiBoxSphereIntersector) == 0x60, "NiBoxSphereIntersector layout");

// src: PC_PDB_2019 0x141be5410
bool NiBoxBV::BoxSphereFindIntersect(float time, const NiBoundingVolume& volume0, const NiPoint3& velocity0,
    const NiBoundingVolume& volume1, const NiPoint3& velocity1, float& contactTime, NiPoint3& contactPoint,
    bool findNormals, NiPoint3& normal0, NiPoint3& normal1) {
    NiBoxSphereIntersector intersector(static_cast<const NiBoxBV&>(volume0), static_cast<const NiSphereBV&>(volume1),
        time, 0.001f, 0.0001f, 32);
    intersector.Find(velocity0, velocity1);
    contactTime = intersector.GetContactTime();
    if (intersector.GetIntersectionType() == NiIntersector::kOverlap ||
        intersector.GetIntersectionType() == NiIntersector::kContact) {
        contactPoint = intersector.GetContactPoint();
        if (findNormals) {
            normal0 = intersector.GetContactNormal();
            normal1 = -normal0;
        }
        return true;
    }
    return false;
}
}   // namespace ns_NiBoxBV_BoxSphereFindIntersect

// @f4 0x141be8980
namespace ns_NiBoxBV_BoxCapsuleFindIntersect {
class NiPoint3 {
public:
    float x, y, z;

    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }

    NiPoint3& operator=(const NiPoint3& point) {
        x = point.x;
        y = point.y;
        z = point.z;
        return *this;
    }
};

class NiBoundingVolume {
public:
    virtual ~NiBoundingVolume();
};

class NiBoxBV : public NiBoundingVolume {
public:
    static bool BoxCapsuleFindIntersect(float time, const NiBoundingVolume& volume0, const NiPoint3& velocity0,
        const NiBoundingVolume& volume1, const NiPoint3& velocity1, float& contactTime, NiPoint3& contactPoint,
        bool findNormals, NiPoint3& normal0, NiPoint3& normal1);
};

class NiCapsuleBV : public NiBoundingVolume {};

class NiIntersector {
public:
    enum IntersectionType { kUnset, kDisjoint, kContact, kOverlap };

    virtual ~NiIntersector();
    virtual void Test(const NiPoint3& velocity0, const NiPoint3& velocity1);
    virtual void Find(const NiPoint3& velocity0, const NiPoint3& velocity1);
    IntersectionType GetIntersectionType() const;
    float GetContactTime() const;
    const NiPoint3& GetContactPoint() const; // Contact point.
    const NiPoint3& GetContactNormal() const; // Contact normal.

protected:
    virtual float Pseudodistance(const NiPoint3& velocity0, const NiPoint3& velocity1, float time) const;
    virtual void ComputeContactInformation(const NiPoint3& velocity0, const NiPoint3& velocity1);

private:
    float maxTime, timeStep, inverseTimeStep, distanceThreshold;
    int maxIterations;
    IntersectionType intersectionType;
    float contactTime;
    NiPoint3 contactPoint, contactNormal;
};

class NiBoxCapsuleIntersector : public NiIntersector {
public:
    NiBoxCapsuleIntersector(const NiBoxBV& box, const NiCapsuleBV& capsule, float time, float timeStep,
        float distanceThreshold, int maxIterations);

private:
    float Pseudodistance(const NiPoint3& velocity0, const NiPoint3& velocity1, float time) const override;
    void ComputeContactInformation(const NiPoint3& velocity0, const NiPoint3& velocity1) override;
    const NiBoxBV& box;
    const NiCapsuleBV& capsule;
    float inverseRadiusSquared;
    NiPoint3 closestPoint;
};

static_assert(sizeof(NiIntersector) == 0x40, "NiIntersector layout");
static_assert(sizeof(NiBoxCapsuleIntersector) == 0x60, "NiBoxCapsuleIntersector layout");

// src: PC_PDB_2019 0x141be8980
bool NiBoxBV::BoxCapsuleFindIntersect(float time, const NiBoundingVolume& volume0, const NiPoint3& velocity0,
    const NiBoundingVolume& volume1, const NiPoint3& velocity1, float& contactTime, NiPoint3& contactPoint,
    bool findNormals, NiPoint3& normal0, NiPoint3& normal1) {
    NiBoxCapsuleIntersector intersector(static_cast<const NiBoxBV&>(volume0), static_cast<const NiCapsuleBV&>(volume1),
        time, 0.001f, 0.0001f, 32);
    intersector.Find(velocity0, velocity1);
    contactTime = intersector.GetContactTime();
    if (intersector.GetIntersectionType() == NiIntersector::kOverlap ||
        intersector.GetIntersectionType() == NiIntersector::kContact) {
        contactPoint = intersector.GetContactPoint();
        if (findNormals) {
            normal0 = intersector.GetContactNormal();
            normal1 = -normal0;
        }
        return true;
    }
    return false;
}
}   // namespace ns_NiBoxBV_BoxCapsuleFindIntersect
