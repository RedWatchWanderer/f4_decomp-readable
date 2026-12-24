// Functions of Havok/physics/internal/dynamics/solver/integrator/hknpSolverIntegrator in the original source (src: PDB 1.10.155).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hknpSolverInfo.h"

// @f4 0x1419996e0
namespace ns_hknpSolverIntegrator_subIntegrate {
void hknpSolverIntegrator_subIntegrateBatch();

void hknpSolverIntegrator_subIntegrate(void)
{
    hknpSolverIntegrator_subIntegrateBatch();
    return;
}
}   // namespace ns_hknpSolverIntegrator_subIntegrate

// @f4 0x1419996f0
namespace ns_hknpSolverIntegrator_subIntegrateBatch {
class hknpSimulationThreadContext;
class hknpModifier;
struct hknpMotionIdBaseDiscriminant;
struct hknpMotionPropertiesIdBaseDiscriminant;
struct hknpAabbQuery;
struct hknpCdBody;
struct hknpCdBodyBase;
struct hknpCollisionCache;
class hknpContactJacobian;
struct hknpManifold;
struct hknpManifoldCollisionCache;
class hknpModifierSharedData;
struct hknpShapeQueryInfo;
struct hknpStreamContactJacobian;
class hkpSolverResults;
class hknpWeldingModifier;
class hknpConstraintSolver;
class hknpCollisionDetector;
class hknpCollisionFilter;
namespace hknpCollisionCacheDestructReason
{
    enum Enum;
}

// src: PDB 1.10.155 (base, the preset enumerators, the size, 0x4)
struct hknpMotionId : public hkHandle<unsigned int, 2147483647, hknpMotionIdBaseDiscriminant>
{
    enum Preset
    {
        INVALID = 0x7fffffff,
        PRESET_STATIC = 0,
        NUM_PRESETS = 1
    };
};

// src: PDB 1.10.155 (base, the preset enumerators, the size, 0x2)
struct hknpMotionPropertiesId : public hkHandle<unsigned short, 65535, hknpMotionPropertiesIdBaseDiscriminant>
{
    enum Preset
    {
        INVALID = 0xffff,
        PRESET_STATIC = 0,
        PRESET_DYNAMIC = 1,
        PRESET_KEYFRAMED = 2,
        PRESET_FROZEN = 3,
        PRESET_DEBRIS = 4,
        NUM_PRESETS = 5
    };
};

// src: PDB 1.10.155 (the members used, at their offsets, the size, 0x30, gaps named by their offset)
struct hknpSolverStep
{
    hkPadSpu<int> m_currentStep;
    unsigned char unknown004[0xc];
    hkSimdFloat32 m_intregratePositionFactor;
    hkPadSpu<int> m_flags;
    unsigned char unknown024[0xc];
};

// src: PDB 1.10.155 (base, the constructors, operator int, the size, 0x4)
struct hknpCollisionFlags : public hkFlags<void, int>
{
    hknpCollisionFlags(const int& other) : hkFlags<void, int>(other) {}
    hknpCollisionFlags() {}
    operator int() const { return get(); }
};

// src: PDB 1.10.155 (the enumerators and members at their offsets, the size, 0x40)
class hknpMotionProperties
{
public:
    enum FlagsEnum
    {
        NEVER_REBUILD_MASS_PROPERTIES = 0x2,
        ENABLE_GRAVITY_MODIFICATION = 0x20000000,
        ENABLE_TIME_FACTOR = 0x40000000,
        FLAGS_MASK = 0xE0000000,
        AUTO_FLAGS_MASK = 0x3F00000
    };

    unsigned int m_isExclusive;                  // 0x00
    hkFlags<FlagsEnum, unsigned int> m_flags;    // 0x04
    float m_gravityFactor;                       // 0x08
    float m_timeFactor;                          // 0x0c
    float m_maxLinearSpeed;                      // 0x10
    float m_maxAngularSpeed;                     // 0x14
    float m_linearDamping;                       // 0x18
    float m_angularDamping;                      // 0x1c
    float m_solverStabilizationSpeedThreshold;  // 0x20
    float m_solverStabilizationSpeedReduction;  // 0x24
    float m_maxDistSqrd;                               // 0x28
    float m_maxRotSqrd;                                // 0x2c
    float m_invBlockSize;                              // 0x30
    short m_pathingUpperThreshold;                     // 0x34
    short m_pathingLowerThreshold;                     // 0x36
    unsigned char m_numDeactivationFrequencyPasses;    // 0x38
    unsigned char m_deactivationVelocityScaleSquare;   // 0x39
    unsigned char m_minimumPathingVelocityScaleSquare; // 0x3a
    unsigned char m_spikingVelocityScaleThresholdSquared;    // 0x3b
    unsigned char m_minimumSpikingVelocityScaleSquared;      // 0x3c
    unsigned char unknown03d[3];                       // 0x3d
};

// src: PDB 1.10.155 (members at their offsets, the size, 0x20)
class hknpSolverVelocity
{
public:
    float m_linearVelocity[3];    // 0x00
    float m_angularVelocity[3];   // 0x0c
    hkHalf m_invInertiaTensor[3]; // 0x18
    hkHalf m_invMassIntertia;     // 0x1e

    void getLinearVelocity(hkVector4f& velOut) const
    {
        velOut = *linearVelocity();
    }

    void getAngularVelocity(hkVector4f& velOut) const
    {
        velOut.load4(m_angularVelocity);
        velOut.zeroComponent<3>();
    }

    void setVelocity(const hkVector4f& linVel, const hkVector4f& angVel)
    {
        hkVector4f angPerm;
        angPerm.setPermutation<hkVectorPermutation::YZXX>(angVel);
        hkVector4f widenedLinVel;
        widenedLinVel.setXYZ_W(linVel, angPerm);
        widenedLinVel.store4a(m_linearVelocity);
        angPerm.store<2>(m_angularVelocity + 1);
    }

    hkVector4f* linearVelocity()
    {
        return reinterpret_cast<hkVector4f*>(m_linearVelocity);
    }

    const hkVector4f* linearVelocity() const
    {
        return reinterpret_cast<const hkVector4f*>(m_linearVelocity);
    }
};

// src: PDB 1.10.155 (members at their offsets, the size, 0x20)
class hknpSolverSumVelocity
{
public:
    float m_linearVelocity[3];        // 0x00
    float m_angularVelocity[3];       // 0x0c
    hknpMotionId m_originalMotionId;   // 0x18
    hknpMotionPropertiesId m_motionPropertiesId; // 0x1c
    hkHalf m_angularSpeedLimit;        // 0x1e

    void getLinearVelocity(hkVector4f& velOut) const
    {
        velOut = *linearVelocity();
    }

    void getAngularVelocity(hkVector4f& velOut) const
    {
        velOut.load4(m_angularVelocity);
        velOut.zeroComponent<3>();
    }

    hkVector4f* linearVelocity()
    {
        return reinterpret_cast<hkVector4f*>(m_linearVelocity);
    }

    const hkVector4f* linearVelocity() const
    {
        return reinterpret_cast<const hkVector4f*>(m_linearVelocity);
    }

    const hknpMotionId& getOriginalMotionId() const
    {
        return m_originalMotionId;
    }

    const hknpMotionPropertiesId& getMotionPropertiesId() const
    {
        return m_motionPropertiesId;
    }


    void setAngularVelocity(const hkVector4f& v)
    {
        v.store3(m_angularVelocity);
    }

    void setVelocity(const hkVector4f& linVel, const hkVector4f& angVel)
    {
        *linearVelocity() = linVel;
        setAngularVelocity(angVel);
    }
};

// src: PDB 1.10.155 (virtual slots 1 to 13, parameter names, the size, 0x8)
class hknpModifier
{
public:
    enum FunctionType
    {
        FUNCTION_MANIFOLD_CREATED_OR_DESTROYED = 0,
        FUNCTION_MANIFOLD_PROCESS = 1,
        FUNCTION_POST_CONTACT_JACOBIAN_SETUP = 2,
        FUNCTION_POST_CONTACT_JACOBIAN_REUSED = 3,
        FUNCTION_POST_CONTACT_SOLVE = 4,
        FUNCTION_POST_CONTACT_IMPULSE_CLIPPED = 5,
        FUNCTION_POST_CONSTRAINT_EXPORT = 6,
        FUNCTION_POST_COMPOSITE_QUERY_AABB = 7,
        FUNCTION_MODIFY_MOTION_GRAVITY = 8,
        FUNCTION_CACHE_DEACTIVATED_OR_REACTIVATED = 9,
        FUNCTION_MAX = 10
    };

    struct ConstraintSolverCallbackInput;
    struct ContactSolverCallbackInput;
    struct ManifoldCreatedCallbackInput;

    virtual ~hknpModifier();
    virtual int getEnabledFunctions() = 0;
    virtual void manifoldCreatedCallback(const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData, const hknpCdBody& cdBodyA, const hknpCdBody& cdBodyB, hknpModifier::ManifoldCreatedCallbackInput* input);
    virtual void manifoldProcessCallback(const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData, const hknpCdBody& cdBodyA, const hknpCdBody& cdBodyB, hknpManifold* manifold);
    virtual void manifoldDestroyedCallback(const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData, const hknpCdBodyBase& cdBodyA, const hknpCdBodyBase& cdBodyB, hknpManifoldCollisionCache* cache, hknpCollisionCacheDestructReason::Enum reason);
    virtual void postContactJacobianSetup(const hknpSimulationThreadContext& tl, const hknpSolverInfo& solverInfo, const hknpCdBodyBase& cdBodyA, const hknpCdBodyBase& cdBodyB, const hknpManifoldCollisionCache* cache, const hknpManifold* manifold, hknpContactJacobian* jacobian, int mxJacIdx);
    virtual void postContactJacobianReused(const hknpSimulationThreadContext& tl, const hknpSolverInfo& solverInfo, const hknpCdBodyBase& cdBodyA, const hknpCdBodyBase& cdBodyB, hknpManifoldCollisionCache* cache, hknpStreamContactJacobian* jac);
    virtual void postContactSolve(const hknpSimulationThreadContext& tl, const hknpModifier::ContactSolverCallbackInput& input, const hkVector4f& contactImpulses, float frictionFactor);
    virtual void postContactImpulseClipped(const hknpSimulationThreadContext& tl, const hknpModifier::ContactSolverCallbackInput& input, const float& sumContactImpulseUnclipped, const float& sumContactImpulseClipped);
    virtual void postConstraintExport(const hknpSimulationThreadContext& tl, const hknpModifier::ConstraintSolverCallbackInput& input, hkpSolverResults* solverResults);
    virtual int postCompositeQueryAabb(const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData, const hknpAabbQuery& aabbQuery, const hknpShapeQueryInfo& queryShapeInfo, const hknpShapeQueryInfo& targetShapeInfo, unsigned int* keys, int numKeys, int maxNumKeys);
    virtual void modifyMotionGravity(const hknpSimulationThreadContext& tl, const hknpMotionId motionId, hkVector4f& gravity);
    virtual void cacheDeactivatedCallback(const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData, const hknpCdBodyBase& cdBodyA, const hknpCdBodyBase& cdBodyB, hknpCollisionCache* cdCache);
    virtual void cacheReactivatedCallback(const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData, const hknpCdBodyBase& cdBodyA, const hknpCdBodyBase& cdBodyB, hknpCollisionCache* cdCache);
};

// src: PDB 1.10.155 (nested members at their offsets, parameter names, the size, 0x618)
class hknpModifierManager
{
public:
    struct ModifierEntry
    {
        hknpCollisionFlags m_enablingFlags; // 0x00
        hknpModifier* m_modifier;           // 0x08
    };

    struct ModifierEntries
    {
        int m_allEnablingFlags; // 0x00
        int m_numModifiers;     // 0x04
        ModifierEntry m_entries[8]; // 0x08
    };

    ModifierEntries m_modifiersPerFunction[10]; // 0x00
    hknpWeldingModifier* m_neighborWeldingModifier; // 0x550
    hknpWeldingModifier* m_motionWeldingModifier;   // 0x558
    hknpWeldingModifier* m_triangleWeldingModifier; // 0x560
    hknpConstraintSolver* m_constraintSolvers[8];   // 0x568
    hknpCollisionDetector* m_collisionDetectors[8]; // 0x5a8
    hkRefPtr<hknpCollisionFilter> m_collisionFilter; // 0x5e8
    hknpCollisionFlags m_globalBodyFlags;           // 0x5f0
    unsigned char m_globalBodyFlagCounts[32];       // 0x5f4

    unsigned int isFunctionRegistered(hknpModifier::FunctionType functionType, hknpCollisionFlags filter) const
    {
        return m_modifiersPerFunction[functionType].m_allEnablingFlags & filter.get();
    }
};

// src: PDB 1.10.155 (the members used, at their offsets, the size, 0x3e0, gaps named by their offset)
class hknpSimulationThreadContext
{
public:
    unsigned char unknown000[0x30];                    // 0x000
    hkPadSpu<hknpModifierManager*> m_modifierManager;  // 0x030
    unsigned char unknown038[0x3e0 - 0x38];            // 0x038
};

// src: PDB 1.10.155 (class name and its one static method, with the restrict qualifiers its decorated name encodes)
class hknpSolverIntegrator
{
public:
    // ?subIntegrateBatch@hknpSolverIntegrator@@SAXPEBVhknpSimulationThreadContext@@AEBUhknpSolverStep@@PEIAVhknpSolverVelocity@@PEIAVhknpSolverSumVelocity@@HAEBUhknpSolverInfo@@PEIBVhknpMotionProperties@@@Z
    static void subIntegrateBatch(hknpSimulationThreadContext const* tl, hknpSolverStep const& solverStep,
                                  hknpSolverVelocity* __restrict solverVels, hknpSolverSumVelocity* __restrict sumVels, int numSolverVel,
                                  hknpSolverInfo const& solverInfo, hknpMotionProperties const* __restrict motionProperties);
};

// The helper's name is ours; its body is the one at the game's own copy of it
// @f4-second-body 0x14199bb20
static inline void hknpSolverIntegrator_stabilize(const hknpSolverInfo& solverInfo, const hknpMotionProperties* motionProperties,
    const hkSimdFloat32& velLenSqrd, hkVector4f& velInOut)
{
    hkSimdFloat32 invVelLen = velLenSqrd.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
    hkSimdFloat32 velLen = invVelLen * velLenSqrd;
    hkSimdFloat32 velocityThreshold;
    velocityThreshold.load<1>(&motionProperties->m_solverStabilizationSpeedThreshold);
    hkSimdFloat32 velocityReduction;
    velocityReduction.load<1>(&motionProperties->m_solverStabilizationSpeedReduction);
    velocityReduction = velocityReduction * solverInfo.m_subStepDeltaTime;
    hkSimdFloat32 velProjected;
    velProjected.setMin(velocityReduction, velLen);
    hkVector4f velDir;
    velDir.setMul(velInOut, invVelLen);
    hkVector4f dampledLinVel;
    dampledLinVel.setMul(velDir, velLen - velProjected);
    velInOut.setSelect(velLen.greater(velocityThreshold), velInOut, dampledLinVel);
}

// src: PC_PDB_2019 0x1419996f0
void hknpSolverIntegrator::subIntegrateBatch(hknpSimulationThreadContext const* tl, hknpSolverStep const& solverStep,
                                             hknpSolverVelocity* __restrict solverVels, hknpSolverSumVelocity* __restrict sumVels,
                                             int numSolverVel, hknpSolverInfo const& solverInfo,
                                             hknpMotionProperties const* __restrict motionProperties)
{
    for (int batchIndex = 0; batchIndex < numSolverVel; ++batchIndex)
    {
        hkVector4f linVel;
        solverVels->getLinearVelocity(linVel);
        hkVector4f angVel;
        solverVels->getAngularVelocity(angVel);
        hkVector4f sumLinVel;
        sumVels->getLinearVelocity(sumLinVel);
        hkVector4f sumAngVel;
        sumVels->getAngularVelocity(sumAngVel);

        linVel.sub(sumLinVel);
        angVel.sub(sumAngVel);

        const hknpMotionProperties* mp = &motionProperties[sumVels->getMotionPropertiesId().m_value];
        hkSimdFloat32 linVelSqrd = linVel.lengthSquared<3>();

        hknpSolverIntegrator_stabilize(solverInfo, mp, linVelSqrd, linVel);

        hkSimdFloat32 maxLinearVel;
        maxLinearVel.load<1>(&mp->m_maxLinearSpeed);
        if (!linVelSqrd.isLessEqual(maxLinearVel * maxLinearVel))
        {
            linVel.zeroIfTrue(linVel.notEqual(linVel));
            linVel.setClampedToMaxLength(linVel, maxLinearVel);
        }

        hkSimdFloat32 maxAngularVel;
        maxAngularVel.load<1>(&mp->m_maxAngularSpeed);
        hkSimdFloat32 angSpeedLimit;
        angSpeedLimit.setFromHalf(sumVels->m_angularSpeedLimit);
        maxAngularVel.setMin(maxAngularVel, angSpeedLimit);
        if (!angVel.lengthSquared<3>().isLessEqual(maxAngularVel * maxAngularVel))
        {
            angVel.zeroIfTrue(angVel.notEqual(angVel));
            angVel.setClampedToMaxLength(angVel, maxAngularVel);
        }

        sumLinVel.addMul(linVel, solverInfo.m_integrateVelocityFactor);
        sumAngVel.addMul(angVel, solverInfo.m_integrateVelocityFactor);
        sumVels->setVelocity(sumLinVel, sumAngVel);

        hkSimdFloat32 gravityFactor;
        gravityFactor.load<1>(&mp->m_gravityFactor);
        hkVector4f gravity;
        gravity.setMul(gravityFactor, solverInfo.m_globalAccelerationPerSubStep);

        if (tl && tl->m_modifierManager->isFunctionRegistered(hknpModifier::FUNCTION_MODIFY_MOTION_GRAVITY, mp->m_flags.get()))
        {
            hknpModifierManager* gravityManager = tl->m_modifierManager;
            int uniqueIterator = 0;
            do
            {
                if (gravityManager->m_modifiersPerFunction[hknpModifier::FUNCTION_MODIFY_MOTION_GRAVITY].m_entries[uniqueIterator].m_enablingFlags.get() & mp->m_flags.get())
                {
                    hknpModifier* modifier = gravityManager->m_modifiersPerFunction[hknpModifier::FUNCTION_MODIFY_MOTION_GRAVITY].m_entries[uniqueIterator].m_modifier;
                    modifier->modifyMotionGravity(*tl, sumVels->getOriginalMotionId(), gravity);
                }
            } while (++uniqueIterator < gravityManager->m_modifiersPerFunction[hknpModifier::FUNCTION_MODIFY_MOTION_GRAVITY].m_numModifiers);
        }

        sumLinVel.add(linVel);
        angVel.add(sumAngVel);
        sumLinVel.add(gravity);
        solverVels->setVelocity(sumLinVel, angVel);

        ++solverVels;
        ++sumVels;
    }
}
}   // namespace ns_hknpSolverIntegrator_subIntegrateBatch

// @f4 0x141999ae0
namespace ns_hknpSolverIntegrator_subIntegrateLastStep {
void hknpSolverIntegrator_subIntegrateLastStepBatch(void* a, void* b, void* c, void* d, void* e, void* f, void* g, void* h,
                   void* i, void* j, void* k, int32_t l, int32_t m);

// Forwards all its arguments.  src: reasoned name
void hknpSolverIntegrator_subIntegrateLastStep(void* a, void* b, void* c, void* d, void* e, void* f, void* g, void* h,
                   void* i, void* j, void* k, int32_t l, int32_t m)
{
    hknpSolverIntegrator_subIntegrateLastStepBatch(a, b, c, d, e, f, g, h, i, j, k, l, m);
}
}   // namespace ns_hknpSolverIntegrator_subIntegrateLastStep

// @f4 0x14199ca10
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hknpInternalMotionUtilFunctions_calcMxAngDeltaU8_1_hknpSolverIntegrator {
// hkMath::hkSse_floatThree and hkMath::hkSse_floatHalf are not bound in the shared map yet. Their 16-byte constants
// (3.0f x4 and 0.5f x4) sit at 0x142db9ea0 and 0x142db9eb0, so the prelude's declarations are named by placeholder.
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define HK_DISABLE_MATH_CONSTRUCTORS

// hknpMotionUtil's static constants, as emitted in this unit (hknpSolverIntegrator.obj): piTo512 (512/pi), nearlyOne (0.999), max255 (255).
extern const hkVector4f hknpMotionUtil_piTo512_hknpSolverIntegrator;	// hknpMotionUtil_piTo512
extern const hkVector4f hknpMotionUtil_nearlyOne_hknpSolverIntegrator;	// hknpMotionUtil_nearlyOne
extern const hkVector4f hknpMotionUtil_max255_hknpSolverIntegrator;	// hknpMotionUtil_max255

struct hknpSolverInfo;

class hknpBody
{
public:
	hkUint8 m_pad00[0x7c];
	hkHalf m_radiusOfComPositionChange;
};

namespace hknpInternalMotionUtilFunctions
{
	// src: PC_PDB_2019 0x14199ca10
	// The radius is a packed hkVector4 (radius, 0, 0, 0); it multiplies angVel as a hkSimdReal operand.
	void calcMxAngDeltaU8(const hknpSolverInfo& solverInfo, const hkMxVector<1>& deltaAngle, const hknpBody** bodies, hkIntVector* angDeltaU8Out, hkVector4f* deltaDistOut)
	{
		hkVector4f radius; radius.load<1>(&bodies[0]->m_radiusOfComPositionChange);
		hkMxReal<1> angVelSqrd; angVelSqrd.setDot<3>(deltaAngle, deltaAngle);
		hkVector4f angVelSqrdMx; angVelSqrdMx.setZero(); angVelSqrd.storePacked(angVelSqrdMx);
		angVelSqrdMx.add(hkVector4f::getConstant<HK_QUADREAL_EPS_SQRD>());
		hkVector4f angVelInv; angVelInv.setSqrtInverse(angVelSqrdMx);
		hkVector4f angVel; angVel.setMul(angVelInv, angVelSqrdMx);

		deltaDistOut->setMul(angVel, hkSimdFloat32::convert(radius.m_quad));

		angVel.mul(hknpMotionUtil_piTo512_hknpSolverIntegrator);
		angVel.add(hknpMotionUtil_nearlyOne_hknpSolverIntegrator);
		angVel.setMin(angVel, hknpMotionUtil_max255_hknpSolverIntegrator);
		angDeltaU8Out->setConvertF32toU32(angVel);
	}
}
}   // namespace ns_hknpInternalMotionUtilFunctions_calcMxAngDeltaU8_1_hknpSolverIntegrator
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14199caf0
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_SIMDFLOAT32_MEMBER_COMPARISONS")
namespace ns_hknpSolverIntegrator_fixupNansAndClipVelocities_4 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_SIMDFLOAT32_MEMBER_COMPARISONS

// Motion limits of one body (hknpMotionProperties, 0x40 bytes).
struct hknpMotionProperties
{
    unsigned int m_isExclusive;       // 0x00
    unsigned int m_flags;             // 0x04
    float m_gravityFactor;            // 0x08
    float m_timeFactor;               // 0x0c
    float m_maxLinearSpeed;           // 0x10
    float m_maxAngularSpeed;          // 0x14
    float m_linearDamping;            // 0x18
    float m_angularDamping;           // 0x1c
    float m_solverStabilizationSpeedThreshold;   // 0x20
    float m_solverStabilizationSpeedReduction;   // 0x24
    float m_maxDistSqrd;              // 0x28
    float m_maxRotSqrd;               // 0x2c
    float m_invBlockSize;             // 0x30
    short m_pathingUpperThreshold;    // 0x34
    short m_pathingLowerThreshold;    // 0x36
    unsigned char m_numDeactivationFrequencyPasses;        // 0x38
    unsigned char m_deactivationVelocityScaleSquare;       // 0x39
    unsigned char m_minimumPathingVelocityScaleSquare;     // 0x3a
    unsigned char m_spikingVelocityScaleThresholdSquared;  // 0x3b
    unsigned char m_minimumSpikingVelocityScaleSquared;    // 0x3c
    unsigned char padding[3];
};

class hknpSolverIntegrator
{
public:
    template <int N>
    static void _fixupNansAndClipVelocities(const hknpSolverInfo& solverInfo, const hknpMotionProperties* const* motionProperties, hkMxVector<N>& linVel, hkMxVector<N>& angVel);
};

// src: PC_PDB_2019 0x14199caf0
template <int N>
void hknpSolverIntegrator::_fixupNansAndClipVelocities(const hknpSolverInfo& solverInfo, const hknpMotionProperties* const* motionProperties, hkMxVector<N>& linVel, hkMxVector<N>& angVel)
{
    (void)solverInfo;

    hkMxRealf<4> maxLinSpeed;
    hkMxRealf<4> maxAngSpeed;
    hkMxRealf<4> angFactor;
    hkMxRealf<4> linFactor;
    hkMxRealf<4> angSpeedSqrd;
    hkMxRealf<4> linSpeedSqrd;

    // Replace any NaN component of either velocity with zero.
    hkMxVectorf<4> zero;
    hkMxMaskf<4> angIsNaN;
    hkMxMaskf<4> linIsNaN;
    angVel.notEqual(angVel, angIsNaN);
    linVel.notEqual(linVel, linIsNaN);
    zero.setZero();
    linVel.setSelect(linIsNaN, zero, linVel);
    angVel.setSelect(angIsNaN, zero, angVel);

    // Gather each body's linear and angular speed limits.
    maxLinSpeed.gatherWithOffset<16>((const void**)motionProperties);
    maxAngSpeed.gatherWithOffset<20>((const void**)motionProperties);

    // Inverse speed of each velocity, zero when the velocity is at rest.
    linVel.lengthSquared<3>(linSpeedSqrd);
    linFactor.setSqrtInverse<HK_ACC_MID, HK_SQRT_SET_ZERO>(linSpeedSqrd);
    angVel.lengthSquared<3>(angSpeedSqrd);
    angFactor.setSqrtInverse<HK_ACC_MID, HK_SQRT_SET_ZERO>(angSpeedSqrd);

    // Scale each velocity down so its speed does not exceed its limit.
    linFactor.mul(maxLinSpeed);
    angFactor.mul(maxAngSpeed);
    hkMxRealf<4> one;
    one.setConstant<HK_QUADREAL_1>();
    linFactor.setMin(linFactor, one);
    angFactor.setMin(angFactor, one);
    linVel.mul(linFactor);
    angVel.mul(angFactor);
}

template void hknpSolverIntegrator::_fixupNansAndClipVelocities<4>(const hknpSolverInfo&, const hknpMotionProperties* const*, hkMxVector<4>&, hkMxVector<4>&);
}   // namespace ns_hknpSolverIntegrator_fixupNansAndClipVelocities_4
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_SIMDFLOAT32_MEMBER_COMPARISONS")

// @f4 0x14199cfc0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_hknpInternalMotionUtil_integrateMotionTransform_4 {
// src: f4decomp_symbols.json 0x14199cfc0 (hknpInternalMotionUtil::_integrateMotionTransform<4>)

extern "C" __declspec(align(16)) const int32_t hkVector4fComparison_maskToComparison_hclCapsuleShapeReflection[16 * 4];
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hclCapsuleShapeReflection
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hknpMotion
{
    hkVector4f m_centerOfMass;
    hkQuaternionf m_orientation;
};

struct hknpInternalMotionUtil
{
    template <int N>
    static void _integrateMotionTransform(
        hkMxVector<N>& linearVelocities,
        hkMxVector<N>& angularVelocities,
        const hkSimdFloat32& deltaTime,
        hkMxVector<N>& positionsOut,
        hknpMotion* __restrict* motions);
};

template <int N>
void hknpInternalMotionUtil::_integrateMotionTransform(
    hkMxVector<N>& linearVelocities,
    hkMxVector<N>& angularVelocities,
    const hkSimdFloat32& deltaTime,
    hkMxVector<N>& positionsOut,
    hknpMotion* __restrict* motions)
{
    hkSimdFloat32 halfDt = deltaTime * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
    hkMxSingle<N> halfDtSingle;
    halfDtSingle.setSimdReal(halfDt);

    hkMxQuaternion<N> deltaQ;
    deltaQ.setMul(angularVelocities, halfDtSingle);

    hkMxSingle<N> one;
    one.setConstant<HK_QUADREAL_1>();
    deltaQ.setW(one);

    const hkUint32 oriOffset = offsetof(hknpMotion, m_orientation);
    const hkUint32 comOffset = offsetof(hknpMotion, m_centerOfMass);

    hkMxQuaternion<N> orientations;
    orientations.gatherWithOffset<oriOffset>((const void**)motions);

    orientations.setMulQ(orientations, deltaQ);
    orientations.normalize<4, HK_ACC_FULL, HK_SQRT_IGNORE>();

    positionsOut.gatherWithOffset<comOffset>((const void**)motions);

    hkMxSingle<N> dtSingle;
    dtSingle.setSimdReal(deltaTime);
    positionsOut.addMul(linearVelocities, dtSingle);

    orientations.scatterWithOffset<oriOffset>((void**)motions);
    positionsOut.scatterWithOffset<comOffset>((void**)motions);
}

template void hknpInternalMotionUtil::_integrateMotionTransform<4>(
    hkMxVector<4>& linearVelocities,
    hkMxVector<4>& angularVelocities,
    const hkSimdFloat32& deltaTime,
    hkMxVector<4>& positionsOut,
    hknpMotion* __restrict* motions);
}   // namespace ns_hknpInternalMotionUtil_integrateMotionTransform_4
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x14199f330
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hknpSolverIntegrator_stabilize_4 {
// src: rebuilt from the listing and PDB layouts (PDB facts via Geiger-1 hklayout); body written against the Havok 2014 SDK hkMx API (Common/Base/Math/Vector/Mx/hkMxRealf.h: setDot, setSqrtInverse, gatherWithOffset, setBroadcast, setMin, setConstant, less; hkMxVector setSelect/mul); no SDK code copied
// target: ??$_stabilize@$03@hknpSolverIntegrator@@SAXAEBUhknpSolverInfo@@QEAPEIBVhknpMotionProperties@@AEAV?$hkMxVector@$03@@@Z
// unit:   -Zi -W4 -WX -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Internal/hknpInternal.h -Gd -TP
// source: Havok/Physics/Internal/Dynamics/Solver/Integrator/hknpSolverIntegrator.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
class hknpMotionProperties;
struct hknpSolverInfo;
class hknpSolverIntegrator;
class hknpSolverIntegrator
{
public:
	template<int V0> static void _stabilize(hknpSolverInfo const & solverInfo, hknpMotionProperties const * __restrict * const motionProperties, hkMxVector<4> & velInOut);
};
struct hknpSolverInfo
{
	float m_tau;
	float m_frictionTau;
	hkSimdFloat32 m_damping;
	hkSimdFloat32 m_deltaTime;
	hkSimdFloat32 m_invDeltaTime;
	hkSimdFloat32 m_subStepDeltaTime;
	hkSimdFloat32 m_subStepInvDeltaTime;
	hkSimdFloat32 m_distanceToLinearTim;
	hkSimdFloat32 m_linearTimToDistance;
	hkSimdFloat32 m_collisionTolerance;
	hkSimdFloat32 m_unitScale;
	hkSimdFloat32 m_collisionAccuracy;
	float m_maxApproachSpeedForHighQualitySolver;
	int m_numSteps;
	float m_invNumSteps;
	int m_numMicroSteps;
	float m_invNumMicroSteps;
	float m_nominalGravityLength;
	float m_expectedDeltaTime;
	unsigned int m_stepSolveCount;
	hkVector4f m_globalAccelerationPerSubStep;
	hkVector4f m_globalAccelerationPerStep;
	hkVector4f m_integrateVelocityFactor;
	hkVector4f m_invIntegrateVelocityFactor;
	hkSimdFloat32 m_rhsFactor;
	hkSimdFloat32 m_frictionRhsFactor;
	float m_dampDivTau;
	float m_tauDivDamp;
	float m_dampDivFrictionTau;
	float m_frictionTauDivDamp;
};
class hknpMotionProperties
{
public:
	enum FlagsEnum {};
	unsigned int m_isExclusive;
	hkFlags<hknpMotionProperties::FlagsEnum,unsigned int> m_flags;
	float m_gravityFactor;
	float m_timeFactor;
	float m_maxLinearSpeed;
	float m_maxAngularSpeed;
	float m_linearDamping;
	float m_angularDamping;
	float m_solverStabilizationSpeedThreshold;
	float m_solverStabilizationSpeedReduction;
	float m_maxDistSqrd;
	float m_maxRotSqrd;
	float m_invBlockSize;
	short m_pathingUpperThreshold;
	short m_pathingLowerThreshold;
	unsigned char m_numDeactivationFrequencyPasses;
	unsigned char m_deactivationVelocityScaleSquare;
	unsigned char m_minimumPathingVelocityScaleSquare;
	unsigned char m_spikingVelocityScaleThresholdSquared;
	unsigned char m_minimumSpikingVelocityScaleSquared;
};
template<> void hknpSolverIntegrator::_stabilize<4>(hknpSolverInfo const & solverInfo, hknpMotionProperties const * __restrict * const motionProperties, hkMxVector<4> & velInOut)
{
	hkMxReal<4> velLenSqrd;
	velLenSqrd.setDot<3>(velInOut, velInOut);
	hkMxReal<4> invVelLen;
	invVelLen.setSqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>(velLenSqrd);
	hkMxReal<4> velLen;
	velLen.setMul(velLenSqrd, invVelLen);
	hkMxReal<4> linFactor;
	linFactor.gatherWithOffset<0x24>((const void**)motionProperties);
	hkMxReal<4> subStepDt;
	subStepDt.setBroadcast(solverInfo.m_subStepDeltaTime);
	linFactor.mul(subStepDt);
	linFactor.setMin(linFactor, velLen);
	linFactor.mul(invVelLen);
	hkMxReal<4> one;
	one.setConstant<HK_QUADREAL_1>();
	linFactor.setSub(one, linFactor);
	hkMxReal<4> threshold;
	threshold.gatherWithOffset<0x20>((const void**)motionProperties);
	hkMxMask<4> mask;
	threshold.less(velLen, mask);
	hkMxVector<4> dampledLinVel;
	dampledLinVel = velInOut;
	dampledLinVel.mul(linFactor);
	velInOut.setSelect(mask, velInOut, dampledLinVel);
}
}   // namespace ns_hknpSolverIntegrator_stabilize_4
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14199f7b0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_calcLinearVelocityLimits_forEntireFrame_4 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpSolverVelocity;
class hknpSolverSumVelocity;
class hknpMotionProperties;

// src: PDB 1.10.155 (class hknpMotion: the members at their offsets, the size, 0x80; the identifier members are plain integers here, the PDB's are hknpBodyId, a handle and hknpMotionPropertiesId)
class hknpMotion
{
public:
	hkVector4f m_centerOfMassAndMassFactor;
	hkQuaternionf m_orientation;
	hkHalf m_inverseInertia[4];
	unsigned int m_firstAttachedBodyId;
	unsigned int m_solverId;
	hkHalf m_linearVelocityCage[3];
	hkHalf m_integrationFactor;
	unsigned short m_motionPropertiesId;
	hkHalf m_maxLinearAccelerationDistancePerStep;
	hkHalf m_maxRotationToPreventTunneling;
	unsigned char m_cellIndex;
	unsigned char m_spaceSplitterWeight;
	hkVector4f m_linearVelocity;
	hkVector4f m_angularVelocity;
	hkVector4f m_previousStepLinearVelocity;
	hkVector4f m_previousStepAngularVelocity;
};

// src: Havok 2014.1.0 SDK, hkMxUnroll.h
template<int START, int END, int STEP = 1>
struct hkMxUnroller
{
	template<typename ACTION>
	__forceinline static void step(ACTION& action)
	{
		action.step<START>();
		hkMxUnroller<START+STEP, END, STEP>::step(action);
	}
};

template<int END, int STEP>
struct hkMxUnroller<END, END, STEP>
{
	template<typename ACTION>
	__forceinline static void step(ACTION& action) { }
};

// src: PDB 1.10.155 (struct MaxAccelerationCalculator<4>: the members at their offsets, the size, 0xa0)
template <int MotionLaneCount>
struct MaxAccelerationCalculator
{
	const hknpSolverSumVelocity* m_sumVels;
	const hknpMotion** m_motions;
	hkSimdFloat32 m_frameInvDeltaTime;
	hkMxVector<MotionLaneCount> m_maxDeltaVel;
	hkMxVector<MotionLaneCount> m_linearVelocityCage;

	template <int MotionLaneIndex>
	void step()
	{
		hkSimdFloat32 maxLinearAccelerationDistancePerStep;
		maxLinearAccelerationDistancePerStep.setFromHalf(m_motions[MotionLaneIndex]->m_maxLinearAccelerationDistancePerStep);
		m_maxDeltaVel.m_vec.v[MotionLaneIndex].setAll(maxLinearAccelerationDistancePerStep * m_frameInvDeltaTime);
		m_linearVelocityCage.m_vec.v[MotionLaneIndex].load<3>(m_motions[MotionLaneIndex]->m_linearVelocityCage);
		m_linearVelocityCage.m_vec.v[MotionLaneIndex].zeroComponent<3>();
	}
};

template <int MotionLaneCount>
void calcLinearVelocityLimits_forEntireFrame(const hknpSolverVelocity* __restrict solverVels, const hknpSolverSumVelocity* __restrict sumVels, const hknpMotion** const motions, const hknpMotionProperties* __restrict motionProperties, const hkSimdFloat32& frameInvDeltaTime, hkMxVector<MotionLaneCount>& upperLimit, hkMxVector<MotionLaneCount>& lowerLimit);

// src: PC_PDB_2019 0x14199f7b0
template <>
void calcLinearVelocityLimits_forEntireFrame<4>(const hknpSolverVelocity* __restrict solverVels, const hknpSolverSumVelocity* __restrict sumVels, const hknpMotion** const motions, const hknpMotionProperties* __restrict motionProperties, const hkSimdFloat32& frameInvDeltaTime, hkMxVector<4>& upperLimit, hkMxVector<4>& lowerLimit)
{
	hkMxVector<4> oldVelocity;
	oldVelocity.gatherWithOffset<0x40>((const void**)motions);

	MaxAccelerationCalculator<4> calcLimit;
	calcLimit.m_sumVels = sumVels;
	calcLimit.m_motions = motions;
	calcLimit.m_frameInvDeltaTime = frameInvDeltaTime;
	hkMxUnroller<0, 4, 1>::step(calcLimit);

	hkMxVector<4> zero;
	zero.setZero();
	lowerLimit.setMin(oldVelocity, zero);
	upperLimit.setMax(oldVelocity, zero);
	lowerLimit.setMin(lowerLimit, calcLimit.m_linearVelocityCage);
	upperLimit.setMax(upperLimit, calcLimit.m_linearVelocityCage);
	hkMxVector<4> maxDeltaVel = calcLimit.m_maxDeltaVel; // Q14: copy of the calculator max-delta vector, kept for the bytes (the PDB lists no such local); 689 B with it, 684 B without, where six instructions in the final add differ
	lowerLimit.sub(maxDeltaVel);
	upperLimit.add(maxDeltaVel);
}
}   // namespace ns_calcLinearVelocityLimits_forEntireFrame_4
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1419a0160
namespace ns_hkMxVectorf_4_scatter_128 {
// src: PC_PDB_2019 0x1419a0160
void hkMxVectorf_4_scatter_128(hkMxVectorf<4>* self, hkVector4f* dst, const int* idx)
{
	self->scatter<128>(dst, idx);
}
}   // namespace ns_hkMxVectorf_4_scatter_128

// @f4 0x1419a1dc0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpInternalMotionUtil_integrateMotionTransform {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpMotion {
public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    char inertiaAndVelocity[0x60];
};

class hknpInternalMotionUtil {
public:
    static void _integrateMotionTransform(const hkVector4f& linVel, const hkVector4f& angVelLocal,
        const hkSimdFloat32& deltaTime, hkVector4f* massCenterOut, hknpMotion* motionsInOut);
};

// src: PC_PDB_2019 0x1419a1dc0
void hknpInternalMotionUtil::_integrateMotionTransform(const hkVector4f& linVel,
    const hkVector4f& angVelLocal, const hkSimdFloat32& deltaTime, hkVector4f* massCenterOut,
    hknpMotion* motionsInOut)
{
    hkMxVector<1> linVelMx;
    linVelMx.load<4>(linVel.m_quad.m128_f32);
    hkMxVector<1> angVelMx;
    angVelMx.load<4>(angVelLocal.m_quad.m128_f32);
    hkMxRealf<1> halfDeltaTime(deltaTime * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
    angVelMx.mul(halfDeltaTime);
    hkMxQuaternion<1> dq, start, orientation;
    dq.setVector<0>(angVelMx.getVector<0>());
    hkMxRealf<1> one;
    one.setConstant<HK_QUADREAL_1>();
    dq.setW(one);
    start.gather<sizeof(hknpMotion)>(&motionsInOut->m_orientation);
    orientation.setMulQ(start, dq);
    orientation.normalize<4, HK_ACC_FULL, HK_SQRT_IGNORE>();
    *massCenterOut = motionsInOut->m_centerOfMassAndMassFactor;
    massCenterOut->addMul(deltaTime, linVelMx.getVector<0>());
    orientation.scatter<sizeof(hknpMotion)>(&motionsInOut->m_orientation);
    motionsInOut->m_centerOfMassAndMassFactor = *massCenterOut;
}
}   // namespace ns_hknpInternalMotionUtil_integrateMotionTransform
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1419a31e0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_hkMxQuaternionf_4_setMulQ {
// src: PC_PDB_2019 0x1419a31e0

extern "C" __declspec(align(16)) const int32_t hkVector4fComparison_maskToComparison_hclCapsuleShapeReflection[16 * 4];
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hclCapsuleShapeReflection
#define HK_DISABLE_MATH_CONSTRUCTORS

// Real name: hkMxQuaternionf<4>::setMulQ(const hkMxQuaternionf<4>& p, const hkMxQuaternionf<4>& q)
// (?setMulQ@?$hkMxQuaternionf@$03@@QEAAXAEBV1@0@Z), the header template's body (setMulQH<4> inlined).
// `template void hkMxQuaternionf<4>::setMulQ(...)` compiles to exactly these 474 bytes, but the build also
// emits its inlinee setMulQH<4> (twin 0x1419a08f0) at the same size, so f4check cannot tell the target apart.
// It is therefore written under its placeholder name with `this` as the first parameter and the member's body.
void hkMxQuaternionf_4_setMulQ(hkMxQuaternionf<4>* pThis, const hkMxQuaternionf<4>& p, const hkMxQuaternionf<4>& q)
{
	hkMxQuaternionf_Implementation::setMulQH<4>( (hkQuaternionf*)pThis->m_vec.v, (const hkQuaternionf*)p.m_vec.v, (const hkQuaternionf*)q.m_vec.v);
}
}   // namespace ns_hkMxQuaternionf_4_setMulQ
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
