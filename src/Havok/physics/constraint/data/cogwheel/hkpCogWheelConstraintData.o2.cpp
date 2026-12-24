// Functions of Havok/physics/constraint/data/cogwheel/hkpCogWheelConstraintData in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141f70e50
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkpCogWheelConstraintData_setInWorldSpace {
// src: Havok 2013.2 hkpCogWheelConstraintData.cpp:29 (body); PC_PDB_2019 0x141f70e50 (layouts); Havok 2014.1.0 hkVector4f.inl/hkVector4Util.inl (inlines, in prelude)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

struct hkpCogWheelConstraintAtom;
class hkpCogWheelConstraintData;
struct hkpConstraintAtom;
class hkpConstraintData;
struct hkpSetLocalTransformsConstraintAtom;
// havok/source/physics/constraint/atom/hkpconstraintatom.h:32  (size 0x2)
struct hkpConstraintAtom
{
    enum AtomType {};   // enumerators are not in the PDB facts
    hkEnum<hkpConstraintAtom::AtomType,unsigned short> m_type;   // 0x0
};
// havok/source/physics/constraint/atom/hkpconstraintatom.h:1301  (size 0x10)
struct hkpCogWheelConstraintAtom : public hkpConstraintAtom
{
    float m_cogWheelRadiusA;   // 0x4
    float m_cogWheelRadiusB;   // 0x8
    hkBool m_isScrew;   // 0xc
    char m_memOffsetToInitialAngleOffset;   // 0xd
    char m_memOffsetToPrevAngle;   // 0xe
    char m_memOffsetToRevolutionCounter;   // 0xf
};
// havok/source/physics/constraint/data/hkpconstraintdata.h:33  (size 0x18)
class hkpConstraintData : public hkReferencedObject
{
public:
    unsigned __int64 m_userData;   // 0x10
};
// havok/source/physics/constraint/atom/hkpconstraintatom.h:507  (size 0x90)
struct hkpSetLocalTransformsConstraintAtom : public hkpConstraintAtom
{
    hkTransformf m_transformA;   // 0x10
    hkTransformf m_transformB;   // 0x50
};
// Havok/physics/constraint/data/cogwheel/hkpcogwheelconstraintdata.h:28  (size 0xc0)
class hkpCogWheelConstraintData : public hkpConstraintData
{
public:
    struct Atoms;
    // Havok/physics/constraint/data/cogwheel/hkpcogwheelconstraintdata.h:57  (size 0xa0)
    struct Atoms
    {
        hkpSetLocalTransformsConstraintAtom m_transforms;   // 0x0
        hkpCogWheelConstraintAtom m_cogWheels;   // 0x90
    };
    void setInWorldSpace(hkTransformf const & bodyATransform, hkTransformf const & bodyBTransform, hkVector4f const & rotationPivotA, hkVector4f const & rotationAxisA, float radiusA, hkVector4f const & rotationPivotB, hkVector4f const & rotationAxisB, float radiusB);   // the target
    hkpCogWheelConstraintData::Atoms m_atoms;   // 0x20
};

void hkpCogWheelConstraintData::setInWorldSpace(hkTransformf const & bodyATransform, hkTransformf const & bodyBTransform, hkVector4f const & rotationPivotA, hkVector4f const & rotationAxisA, float radiusA, hkVector4f const & rotationPivotB, hkVector4f const & rotationAxisB, float radiusB)
{
    {
        hkVector4f baseA[3];
        hkVector4f baseB[3];

        baseA[0] = rotationAxisA;
        baseB[0] = rotationAxisB;
        hkVector4Util::calculatePerpendicularVector(baseA[0], baseA[1]);
        hkVector4Util::calculatePerpendicularVector(baseB[0], baseB[1]);
        baseA[1].normalize<3>();
        baseB[1].normalize<3>();
        baseA[2].setCross(baseA[0], baseA[1]);
        baseB[2].setCross(baseB[0], baseB[1]);

        hkVector4f* dstRotationA = &m_atoms.m_transforms.m_transformA.getRotation().getColumn(0);
        hkVector4f* dstRotationB = &m_atoms.m_transforms.m_transformB.getRotation().getColumn(0);
        hkVector4Util::rotateInversePoints(bodyATransform.getRotation(), baseA, 3, dstRotationA);
        hkVector4Util::rotateInversePoints(bodyBTransform.getRotation(), baseB, 3, dstRotationB);
    }

    // Q14: Express _setTransformedInversePos via transposed rotation columns (loaded 2, 1, 0) and component-wise multiply-add.
    {
        hkVector4f t0; t0.setSub(rotationPivotA, bodyATransform.getTranslation());
        hkVector4f inv[3];
        inv[2] = bodyATransform.getRotation().getColumn<2>();
        inv[1] = bodyATransform.getRotation().getColumn<1>();
        inv[0] = bodyATransform.getRotation().getColumn<0>();
        hkVector4Util::transpose(inv[0], inv[1], inv[2]);
        hkVector4f r0; r0.setMul(inv[0], t0.getComponent<0>());
        hkVector4f r1; r1.setMul(inv[1], t0.getComponent<1>());
        hkVector4f r2; r2.setMul(inv[2], t0.getComponent<2>());
        hkVector4f out; out.setAdd(r0, r1); out.add(r2);
        m_atoms.m_transforms.m_transformA.setTranslation(out);
    }
    {
        hkVector4f t0; t0.setSub(rotationPivotB, bodyBTransform.getTranslation());
        hkVector4f inv[3];
        inv[2] = bodyBTransform.getRotation().getColumn<2>();
        inv[1] = bodyBTransform.getRotation().getColumn<1>();
        inv[0] = bodyBTransform.getRotation().getColumn<0>();
        hkVector4Util::transpose(inv[0], inv[1], inv[2]);
        hkVector4f r0; r0.setMul(inv[0], t0.getComponent<0>());
        hkVector4f r1; r1.setMul(inv[1], t0.getComponent<1>());
        hkVector4f r2; r2.setMul(inv[2], t0.getComponent<2>());
        hkVector4f out; out.setAdd(r0, r1); out.add(r2);
        m_atoms.m_transforms.m_transformB.setTranslation(out);
    }

    m_atoms.m_cogWheels.m_cogWheelRadiusA = radiusA;
    m_atoms.m_cogWheels.m_cogWheelRadiusB = radiusB;
}
}   // namespace ns_hkpCogWheelConstraintData_setInWorldSpace
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f71270
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkpCogWheelConstraintData_setInBodySpace {
// src: rebuilt from the listing and PDB layouts; hkVector4Util::calculatePerpendicularVector (havokstuff 2014SDK Source/Common/Base/Math/Vector/hkVector4Util.inl:515, HK_FORCE_INLINE there), hkVector4f::normalize<3>, setCross
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
struct hkpCogWheelConstraintAtom;
class hkpCogWheelConstraintData;
struct hkpConstraintAtom;
class hkpConstraintData;
struct hkpSetLocalTransformsConstraintAtom;
struct hkpConstraintAtom
{
	enum AtomType {};
	hkEnum<hkpConstraintAtom::AtomType,unsigned short> m_type;
};
struct hkpCogWheelConstraintAtom : public hkpConstraintAtom
{
	float m_cogWheelRadiusA;
	float m_cogWheelRadiusB;
	hkBool m_isScrew;
	char m_memOffsetToInitialAngleOffset;
	char m_memOffsetToPrevAngle;
	char m_memOffsetToRevolutionCounter;
};
class hkpConstraintData : public hkReferencedObject
{
public:
	unsigned __int64 m_userData;
};
struct hkpSetLocalTransformsConstraintAtom : public hkpConstraintAtom
{
	hkTransformf m_transformA;
	hkTransformf m_transformB;
};
class hkpCogWheelConstraintData : public hkpConstraintData
{
public:
	struct Atoms;
	struct Atoms
	{
		hkpSetLocalTransformsConstraintAtom m_transforms;
		hkpCogWheelConstraintAtom m_cogWheels;
	};
	void setInBodySpace(hkVector4f const & rotationPivotAInA, hkVector4f const & rotationAxisAInA, float radiusA, hkVector4f const & rotationPivotBInB, hkVector4f const & rotationAxisBInB, float radiusB);
	hkpCogWheelConstraintData::Atoms m_atoms;
};
void hkpCogWheelConstraintData::setInBodySpace(hkVector4f const & rotationPivotAInA, hkVector4f const & rotationAxisAInA, float radiusA, hkVector4f const & rotationPivotBInB, hkVector4f const & rotationAxisBInB, float radiusB)
{
	hkRotationf& rA = m_atoms.m_transforms.m_transformA.getRotation();
	hkRotationf& rB = m_atoms.m_transforms.m_transformB.getRotation();
	rA.getColumn(0) = rotationAxisAInA;
	rB.getColumn(0) = rotationAxisBInB;
	hkVector4Util::calculatePerpendicularVector(rA.getColumn(0), rA.getColumn(1));
	hkVector4Util::calculatePerpendicularVector(rB.getColumn(0), rB.getColumn(1));
	rA.getColumn(1).normalize<3>();
	rB.getColumn(1).normalize<3>();
	rA.getColumn(2).setCross(rA.getColumn(0), rA.getColumn(1));
	rB.getColumn(2).setCross(rB.getColumn(0), rB.getColumn(1));
	m_atoms.m_transforms.m_transformA.getTranslation() = rotationPivotAInA;
	m_atoms.m_transforms.m_transformB.getTranslation() = rotationPivotBInB;
	m_atoms.m_cogWheels.m_cogWheelRadiusA = radiusA;
	m_atoms.m_cogWheels.m_cogWheelRadiusB = radiusB;
}
}   // namespace ns_hkpCogWheelConstraintData_setInBodySpace
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
