// Functions of Havok/physics/internal/dynamics/solver/constraintatom/hknpConstraintAtomSolver in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1417a7770
#pragma push_macro("g_vectorfConstants")
namespace ns_hknpAtomSolverFunctions_solveStableStiffSpring {
#define g_vectorfConstants g_vectorfConstants_2

struct hkpSolverInfo;
struct hknpAtomSolverStep;
struct hkpSolverElemTemp {
  hkFloat32 m_impulseApplied;
};
class hknpVelocityAccumulator {
public:
  hkVector4f m_linearVel, m_angularVel, m_invMasses;
};
class hknpStableStiffSpringSchema {
public:
  hkVector4f m_limits, m_armVecA, m_armVecB;
  hkVector4f m_comAinWorld;
  hkQuaternionf m_coreQworldA;
  hkVector4f m_comBinWorld;
  hkQuaternionf m_coreQworldB;
};
extern void hknpAtomSolverFunctions_getFuturePositions(const hkpSolverInfo &,
                          const hknpVelocityAccumulator *, const hkVector4f &,
                          const hkQuaternionf &,
                          const hknpVelocityAccumulator *, const hkVector4f &,
                          const hkQuaternionf &, hkQTransform *__restrict,
                          hkQTransform *__restrict);

static inline hkVector4f rotateArm(const hkQuaternionf &rotation,
                                   const hkVector4f &localArm) {
  hkVector4f result;
  result._setRotatedDir(rotation, localArm);
  result.mul(localArm.getComponent<3>());
  return result;
}

static inline hkVector4f localAngular(hkQuaternionf rotation,
                                      const hkVector4f &impulse) {
  hkVector4f delta;
  delta._setRotatedInverseDir(rotation, impulse);
  return delta;
}
namespace hknpAtomSolverFunctions {
// src: SYMBOL_MAP 0x1417a7770
template <class Accumulator, class SolverInfo, class SolverStep, class Schema>
void solveStableStiffSpring(const SolverInfo &solverInfo, const SolverStep &,
                            const Schema &schema, Accumulator *__restrict regA,
                            Accumulator *__restrict regB,
                            hkpSolverElemTemp *__restrict temps) {
  hkQTransform futureA, futureB;
  hknpAtomSolverFunctions_getFuturePositions(solverInfo, regA, schema.m_comAinWorld, schema.m_coreQworldA,
                regB, schema.m_comBinWorld, schema.m_coreQworldB, &futureA,
                &futureB);
  hkVector4f armA = rotateArm(futureA.getRotation(), schema.m_armVecA);
  hkVector4f armB = rotateArm(futureB.getRotation(), schema.m_armVecB);
  const hkVector4f &weightsA = regA->m_invMasses;
  hkVector4f pivotA, pivotB, delta, direction;
  pivotA.setAdd(futureA.getTranslation(), armA);
  pivotB.setAdd(futureB.getTranslation(), armB);
  delta.setSub(pivotA, pivotB);
  hkSimdFloat32 length = direction.setNormalizedEnsureUnitLength<3>(delta);
  const hkVector4f &limits = schema.m_limits;
  hkSimdFloat32 high = limits.getComponent<2>();
  hkSimdFloat32 low = limits.getComponent<1>();
  hkSimdFloat32 upper, bounded;
  hkVector4fComparison below = length.less(low);
  upper.setSelect(high.less(length), high, length);
  bounded.setSelect(below, low, upper);
  hkSimdFloat32 error = bounded - length;
  if (error.isNotEqualZero()) {
    hkVector4f torqueA, torqueB;
    const hkVector4f &weightsB = regB->m_invMasses;
    torqueA.setCross(armA, direction);
    torqueB.setCross(armB, direction);
    hkVector4f linearMass, angularA, angularB;
    linearMass.setAdd(weightsA, weightsB);
    linearMass.setMax(linearMass,
                      hkVector4f::getConstant<HK_QUADREAL_EPS_SQRD>());
    angularA.setMul(torqueA, torqueA);
    angularA.mul(weightsA);
    angularB.setMul(torqueB, torqueB);
    angularB.mul(weightsB);
    hkVector4f combined;
    combined.setAdd(angularA, angularB);
    combined.setW(linearMass);
    hkSimdFloat32 effectiveMass;
    effectiveMass.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(
        combined.horizontalAdd<4>());
    hkSimdFloat32 impulse =
        (schema.m_limits.template getComponent<3>() * error) * effectiveMass;
    impulse.mul(schema.m_comAinWorld.template getComponent<3>());
    torqueA.mul(impulse);
    torqueB.mul(impulse);
    direction.mul(impulse);
    hkVector4f localDeltaA = localAngular(futureA.getRotation(), torqueA);
    hkVector4f localDeltaB = localAngular(futureB.getRotation(), torqueB);
    hkVector4f weightedA;
    weightedA.setMul(weightsA, localDeltaA);
    regA->m_angularVel.add(weightedA);
    hkVector4f weightedB;
    weightedB.setMul(weightsB, localDeltaB);
    regB->m_angularVel.sub(weightedB);
    regA->m_linearVel.addMul(direction,
                             regA->m_invMasses.template getComponent<3>());
    regB->m_linearVel.subMul(direction,
                             regB->m_invMasses.template getComponent<3>());
    hkSimdFloat32 accumulated;
    accumulated.load<1>(&temps->m_impulseApplied);
    accumulated.add(impulse);
    accumulated.store<1>(&temps->m_impulseApplied);
  }
}
template void
solveStableStiffSpring<hknpVelocityAccumulator, hkpSolverInfo,
                       hknpAtomSolverStep, hknpStableStiffSpringSchema>(
    const hkpSolverInfo &, const hknpAtomSolverStep &,
    const hknpStableStiffSpringSchema &, hknpVelocityAccumulator *__restrict,
    hknpVelocityAccumulator *__restrict, hkpSolverElemTemp *__restrict);
} // namespace hknpAtomSolverFunctions
}   // namespace ns_hknpAtomSolverFunctions_solveStableStiffSpring
#pragma pop_macro("g_vectorfConstants")
