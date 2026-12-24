// Functions of Havok/physics/physics/dynamics/modifier/surfacevelocity/hknpSurfaceVelocityModifier in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14177fa30
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_computeSurfaceVelocity {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpSimulationThreadContext;
struct hknpSolverInfo;
class hknpMotion;

class hknpSurfaceVelocity : public hkReferencedObject
{
public:
    virtual void calcSurfaceVelocity(const hkVector4f&, const hkVector4f&,
        const hkTransformf&, hkVector4f*, hkVector4f*) const = 0;
};

class hknpMaterial
{
public:
    hkStringPtr name;
    hkUint32 isExclusive;
    hkUint32 flags;
    hkUint8 triggerType;
    hkUFloat8 triggerManifoldTolerance;
    hkHalf dynamicFriction;
    hkHalf staticFriction;
    hkHalf restitution;
    hkUint8 frictionCombinePolicy;
    hkUint8 restitutionCombinePolicy;
    hkHalf weldingTolerance;
    float maxContactImpulse;
    float fractionOfClippedImpulseToApply;
    hkUint8 massChangerCategory;
    hkHalf massChangerHeavyObjectFactor;
    hkHalf softContactForceFactor;
    hkHalf softContactDampFactor;
    hkUFloat8 softContactSeperationVelocity;
    hkRefPtr<hknpSurfaceVelocity> surfaceVelocity;
};

class hknpBody
{
public:
    hkTransformf transform;
};

struct hknpCdBodyBase
{
    const hknpBody* body;
    const void* uiUnknown08; // meaning unknown
    const hknpMotion* motion;
    const void* uiUnknown18; // meaning unknown
    const hknpMaterial* material;
};

struct hkcdManifold4
{
    int numPoints;
    hkVector4f normal;
    hkVector4f uiUnknown20; // meaning unknown
    hkVector4f distances;
    hkVector4f positions[4];
};

// src: PC_PDB_2019 0x14177fa30
void computeSurfaceVelocity(const hknpSimulationThreadContext& tl, const hknpSolverInfo& solverInfo,
    const hknpCdBodyBase& cdBodyA, const hknpCdBodyBase& cdBodyB, const hkcdManifold4& manifold,
    hkVector4f& linVel4, hkVector4f& angVel4)
{
    hkVector4f pivot = manifold.positions[0];
    for (int i = 1; !(manifold.numPoints <= i); ++ i)
    {
        pivot.add(manifold.positions[i]);
    }
    pivot.mul(hkVector4f::getConstant(hkVectorConstant(HK_QUADREAL_INV_0 + manifold.numPoints)));
    linVel4.setZero();
    angVel4.setZero();
    if (nullptr !=(cdBodyB.material->surfaceVelocity))
    {
        cdBodyB.material->surfaceVelocity->calcSurfaceVelocity(pivot, manifold.normal, cdBodyB.body->transform, & linVel4, & angVel4);
        linVel4.setNeg < 4 >(linVel4);
        angVel4.setNeg < 4 >(angVel4);
    }
    if (cdBodyA.material->surfaceVelocity)
    {
        hkVector4f l, a;
        cdBodyA.material->surfaceVelocity->calcSurfaceVelocity(pivot, manifold.normal, cdBodyA.body->transform, & l, & a);
        linVel4.add(l);
        hkVector4f tv = angVel4;
        angVel4 = a;
        angVel4.add(tv);
    }
}
}   // namespace ns_computeSurfaceVelocity
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
