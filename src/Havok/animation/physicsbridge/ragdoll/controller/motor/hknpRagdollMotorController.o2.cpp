// Functions of Havok/animation/physicsbridge/ragdoll/controller/motor/hknpRagdollMotorController in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141a74660
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpRagdollMotorController_driveToPose {
#define HK_DISABLE_MATH_CONSTRUCTORS


struct hknpConstraintIdDiscriminant;
typedef hkHandle<unsigned, 0x7fffffff, hknpConstraintIdDiscriminant>
    ConstraintId;

class hkpConstraintData : public hkReferencedObject {
public:
  hkUlong m_userData;
  virtual int getType() const = 0;
};
struct hkpSetLocalTransformsConstraintAtom {
  hkUint16 m_type;
  hkTransformf m_transformA, m_transformB;
};
struct hkpAngMotorConstraintAtom {
  hkUint16 m_type;
  hkBool m_isEnabled;
  hkUint8 m_motorAxis;
  hkInt16 m_initializedOffset, m_previousTargetAngleOffset,
      m_correspondingAngLimitSolverResultOffset;
  float m_targetAngle;
};
class hkpLimitedHingeConstraintData : public hkpConstraintData {
public:
  struct Atoms {
    hkpSetLocalTransformsConstraintAtom m_transforms;
    char m_setupStabilization[16];
    hkpAngMotorConstraintAtom m_angMotor;
  } m_atoms;
};
class hkpRagdollConstraintData : public hkpConstraintData {
public:
  struct Atoms {
    hkpSetLocalTransformsConstraintAtom m_transforms;
    char m_setupStabilization[16];
    struct MotorAtom {
      hkUint16 m_type;
      hkBool m_isEnabled;
    } m_ragdollMotors;
  } m_atoms;
  void setTargetRelativeOrientationOfBodies(const hkRotationf &);
};
struct hknpConstraint {
  unsigned m_bodyIdA, m_bodyIdB;
  hkpConstraintData *m_data;
  char m_constraintInfo[40];
};
class hknpWorld {
public:
  char m_managers[0x120];
  struct {
    hknpWorld *m_world;
    hknpConstraint *m_constraintBuffer;
  } m_constraintManager;
};
class hkaBone;
class hkaSkeleton : public hkReferencedObject {
public:
  hkStringPtr m_name;
  hkArray<short> m_parentIndices;
  hkArray<hkaBone> m_bones;
};
class hknpRagdoll : public hkReferencedObject {
public:
  void *m_data;
  hknpWorld *m_world;
  hkArray<unsigned> m_bodyIds;
  hkArray<ConstraintId> m_constraintIds;
  const hkaSkeleton *m_skeleton;
  hkArray<int> m_boneToBodyMap;
  ConstraintId getConstraintId(int bone) const {
    int index = m_boneToBodyMap[bone] - 1;
    return index < 0 ? ConstraintId(ConstraintId::InvalidValue)
                     : m_constraintIds[index];
  }
};
class hknpRagdollController : public hkReferencedObject {
public:
  hknpRagdoll *m_ragdoll;
  float m_strength;
  hkArray<hkQsTransformf> m_desiredPose;
  hkArray<float> m_boneStrengths;
};
class hknpRagdollMotorController : public hknpRagdollController {
public:
  virtual void driveToPose();

protected:
  int updateMotors();
};

// src: PC_PDB_2019 0x141a74660
void hknpRagdollMotorController::driveToPose() {
  int numBones = m_ragdoll->m_skeleton->m_bones.getSize();
  if (updateMotors() > 0) {
    for (int i = 0; i < numBones; ++i) {
      ConstraintId id = m_ragdoll->getConstraintId(i);
      if (!id.isValid())
        continue;
      const hkQsTransformf &pose = m_desiredPose[i];
      hkpConstraintData *data =
          m_ragdoll->m_world->m_constraintManager.m_constraintBuffer[id.value()]
              .m_data;
      switch (data->getType()) {
      case 7: {
        hkpRagdollConstraintData *ragdoll =
            static_cast<hkpRagdollConstraintData *>(data);
        if (ragdoll->m_atoms.m_ragdollMotors.m_isEnabled) {
          hkRotationf rotation;
          rotation.set(pose.getRotation());
          ragdoll->setTargetRelativeOrientationOfBodies(rotation);
        }
        break;
      }
      case 2: {
        hkpLimitedHingeConstraintData *hinge =
            static_cast<hkpLimitedHingeConstraintData *>(data);
        if (hinge->m_atoms.m_angMotor.m_isEnabled) {
          hkQuaternionf currRotBoneA, currRotBoneB;
          currRotBoneA.set(
              hinge->m_atoms.m_transforms.m_transformA.getRotation());
          currRotBoneB.set(
              hinge->m_atoms.m_transforms.m_transformB.getRotation());
          hkQuaternionf rotated, rotDiff;
          rotated.setMul(pose.getRotation(), currRotBoneA);
          rotDiff.setInverseMul(currRotBoneB, rotated);
          hkVector4f desiredRotAxis;
          desiredRotAxis.set(1, 0, 0, 0);
          hkQuaternionf rest;
          hkSimdFloat32 desiredAngle;
          rotDiff.decomposeRestAxis(desiredRotAxis, rest, desiredAngle);
          hinge->m_atoms.m_angMotor.m_targetAngle = desiredAngle.getReal();
        }
        break;
      }
      }
    }
  }
}
}   // namespace ns_hknpRagdollMotorController_driveToPose
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
