// Functions of Havok/physics/constraint/data/ragdoll/hkpRagdollConstraintData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include "havok_base.h"

// @f4 0x14192f9f0
namespace ns_hkpRagdollConstraintData_Atoms_ctor_hkFinishLoadedObjectFlag {
struct hkFinishLoadedObjectFlag
{
    int m_finishing;
};

struct hkpRagdollMotorConstraintAtom
{
    hkpRagdollMotorConstraintAtom(hkFinishLoadedObjectFlag f) throw()
    {
        m_initializedOffset = -1;
        m_previousTargetAnglesOffset = -1;
        if (f.m_finishing)
        {
            m_initializedOffset = 0x90;
            m_previousTargetAnglesOffset = 0x94;
        }
    }
    char pad00[4];
    short m_initializedOffset;              // +0x04
    short m_previousTargetAnglesOffset;     // +0x06
    char pad08[0x60 - 8];
};

struct hkpRagdollConstraintData
{
    struct Atoms
    {
        Atoms(hkFinishLoadedObjectFlag f);

        char pad00[160];
        hkpRagdollMotorConstraintAtom m_ragdollMotors;      // 160
        char pad100[384 - 256];
    };
};

// src: PC_PDB_2019 0x14192f9f0
hkpRagdollConstraintData::Atoms::Atoms(hkFinishLoadedObjectFlag f)
    : m_ragdollMotors(f)
{
}
}   // namespace ns_hkpRagdollConstraintData_Atoms_ctor_hkFinishLoadedObjectFlag

// @f4 0x14192fc40
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkpRagdollConstraintData_setInWorldSpace {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

class hkpConstraintData : public hkReferencedObject {
    hkUlong m_userData;
};
struct hkpSetLocalTransformsConstraintAtom {
    hkUint16 m_type;
    hkTransformf m_transformA, m_transformB;
};
struct hkpRagdollMotorConstraintAtom {
    hkUint16 m_type;
    hkBool m_isEnabled;
    short m_initializedOffset, m_previousTargetAnglesOffset;
    hkMatrix3f m_target_bRca;
};
class hkpRagdollConstraintData : public hkpConstraintData {
public:
    struct Atoms {
        hkpSetLocalTransformsConstraintAtom m_transforms;
        hkUint8 m_setupStabilization[16];
        hkpRagdollMotorConstraintAtom m_ragdollMotors;
    } m_atoms;
    void setInWorldSpace(const hkTransformf&, const hkTransformf&, const hkVector4f&,
                         const hkVector4f&, const hkVector4f&);
};

// src: PC_PDB_2019 0x14192fc40
void hkpRagdollConstraintData::setInWorldSpace(const hkTransformf& bodyATransform,
    const hkTransformf& bodyBTransform, const hkVector4f& pivot, const hkVector4f& twistAxisW,
    const hkVector4f& planeAxisW) {
    hkRotationf constraintBaseInW;
    constraintBaseInW.getColumn(0) = twistAxisW;
    constraintBaseInW.getColumn(0).normalize<3>();
    constraintBaseInW.getColumn(1) = planeAxisW;
    constraintBaseInW.getColumn(1).normalize<3>();
    constraintBaseInW.getColumn(2).setCross(constraintBaseInW.getColumn(0), constraintBaseInW.getColumn(1));
    hkVector4UtilImpl<float>::rotateInversePoints(bodyATransform.getRotation(), &constraintBaseInW.getColumn(0), 3, &m_atoms.m_transforms.m_transformA.getColumn(0));
    hkVector4UtilImpl<float>::rotateInversePoints(bodyBTransform.getRotation(), &constraintBaseInW.getColumn(0), 3, &m_atoms.m_transforms.m_transformB.getColumn(0));
    m_atoms.m_transforms.m_transformA.getTranslation().setTransformedInversePos(bodyATransform, pivot);
    m_atoms.m_transforms.m_transformB.getTranslation().setTransformedInversePos(bodyBTransform, pivot);
    m_atoms.m_ragdollMotors.m_target_bRca = m_atoms.m_transforms.m_transformB.getRotation();
}
}   // namespace ns_hkpRagdollConstraintData_setInWorldSpace
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14192fea0
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkpRagdollConstraintData_setInBodySpace {
extern "C" __declspec(align(16)) const int32_t hkVector4fComparison_maskToComparison_hclCapsuleShapeReflection[16 * 4];
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hclCapsuleShapeReflection
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

// src: RTTI .?AVhkpRagdollConstraintData@@, Havok 2014.1 hkpRagdollConstraintData::setInBodySpace
struct hkpRagdollConstraintData_14192fea0 : public hkReferencedObject
{
    struct Atoms
    {
        struct SetLocalTransforms
        {
            hkUint8 m_header[0x10];
            hkTransformf m_transformA;
            hkTransformf m_transformB;
        } m_transforms;
        hkUint8 m_setupStabilization[0x10];
        struct RagdollMotor
        {
            hkUint8 m_header[0x10];
            hkMatrix3f m_target_bRca;
        } m_ragdollMotors;
    };

    hkUlong m_userData;
    __declspec(align(16)) Atoms m_atoms;

    void setInBodySpace(
        const hkVector4f& pivotA,
        const hkVector4f& pivotB,
        const hkVector4f& planeAxisA,
        const hkVector4f& planeAxisB,
        const hkVector4f& twistAxisA,
        const hkVector4f& twistAxisB);
};

void hkpRagdollConstraintData_14192fea0::setInBodySpace(
    const hkVector4f& pivotA,
    const hkVector4f& pivotB,
    const hkVector4f& planeAxisA,
    const hkVector4f& planeAxisB,
    const hkVector4f& twistAxisA,
    const hkVector4f& twistAxisB)
{
    hkRotationf& bodyA = m_atoms.m_transforms.m_transformA.getRotation();
    hkRotationf& bodyB = m_atoms.m_transforms.m_transformB.getRotation();

    bodyA.getColumn<0>() = twistAxisA;
    bodyA.getColumn<0>().normalize<3>();
    bodyA.getColumn<1>() = planeAxisA;
    bodyA.getColumn<1>().normalize<3>();
    bodyA.getColumn<2>().setCross(bodyA.getColumn<0>(), bodyA.getColumn<1>());
    m_atoms.m_transforms.m_transformA.setTranslation(pivotA);

    bodyB.getColumn<0>() = twistAxisB;
    bodyB.getColumn<0>().normalize<3>();
    bodyB.getColumn<1>() = planeAxisB;
    bodyB.getColumn<1>().normalize<3>();
    bodyB.getColumn<2>().setCross(bodyB.getColumn<0>(), bodyB.getColumn<1>());
    m_atoms.m_transforms.m_transformB.setTranslation(pivotB);

    m_atoms.m_ragdollMotors.m_target_bRca = bodyB;
}
}   // namespace ns_hkpRagdollConstraintData_setInBodySpace
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
