// Functions of Havok/physics/physics/dynamics/world/hknpWorldShiftUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <stdint.h>

// @f4 0x141789ce0
namespace ns_shiftConstraint {
// src: Havok SDK (hknpBodyId: HK_DECLARE_HANDLE over a 32-bit serial and index; 0 is the world body)
struct hknpBodyId
{
	hkUint32 m_serialAndIndex;
	hkUint32 value() const { return m_serialAndIndex; }
};

// src: Havok SDK hkpConstraintAtom.h (the atoms the shift touches)
struct hkpConstraintAtom
{
	hkUint16 m_type;
};

struct __declspec(align(16)) hkpSetLocalTranslationsConstraintAtom : public hkpConstraintAtom
{
	hkVector4f m_translationA;   // 10
	hkVector4f m_translationB;   // 20
};

struct __declspec(align(16)) hkpSetLocalTransformsConstraintAtom : public hkpConstraintAtom
{
	hkTransformf m_transformA;   // 10
	hkTransformf m_transformB;   // 50
};

// src: Havok SDK hkpConstraintData.h
class hkpConstraintData : public hkReferencedObject
{
public:
	enum ConstraintType
	{
		CONSTRAINT_TYPE_BALLANDSOCKET = 0,
		CONSTRAINT_TYPE_HINGE = 1,
		CONSTRAINT_TYPE_LIMITEDHINGE = 2,
		CONSTRAINT_TYPE_POINTTOPATH = 3,
		CONSTRAINT_TYPE_PRISMATIC = 6,
		CONSTRAINT_TYPE_RAGDOLL = 7,
		CONSTRAINT_TYPE_STIFFSPRING = 8,
		CONSTRAINT_TYPE_WHEEL = 9,
		CONSTRAINT_TYPE_GENERIC = 10,
		CONSTRAINT_TYPE_CONTACT = 11,
		CONSTRAINT_TYPE_BREAKABLE = 12,
		CONSTRAINT_TYPE_MALLEABLE = 13,
		CONSTRAINT_TYPE_POINTTOPLANE = 14,
		CONSTRAINT_TYPE_PULLEY = 15,
		CONSTRAINT_TYPE_ROTATIONAL = 16,
		CONSTRAINT_TYPE_HINGE_LIMITS = 18,
		CONSTRAINT_TYPE_RAGDOLL_LIMITS = 19,
		CONSTRAINT_TYPE_CUSTOM = 20,
		CONSTRAINT_TYPE_RACK_AND_PINION = 21,
		CONSTRAINT_TYPE_COG_WHEEL = 22,
		CONSTRAINT_TYPE_FIXED = 23,
	};

	virtual int getType() const = 0;   // 20
	virtual void vf28();
	virtual void vf30();
	virtual void vf38();
	virtual void vf40();
	virtual void vf48();
	virtual void vf50();
	virtual void vf58();
	virtual void vf60();
	virtual void vf68();
	virtual void vf70();
	virtual void vf78();
	virtual void vf80();
	virtual void vf88();
	virtual void vf90();
	virtual void vf98();
	virtual void vfa0();
	virtual void vfa8();
	virtual void vfb0();
	virtual void vfb8();
	virtual void vfc0();

	hkUlong m_userData;   // 10
};

// src: Havok SDK hkpWrappedConstraintData.h (base of the breakable and malleable wrappers)
class hkpWrappedConstraintData : public hkpConstraintData
{
public:
	virtual hkpConstraintData* getWrappedConstraintData();   // c8

	hkpConstraintData* m_constraintData;
};

class hkpBallAndSocketConstraintData : public hkpConstraintData
{
public:
	struct Atoms
	{
		hkpSetLocalTranslationsConstraintAtom m_pivots;
	};
	__declspec(align(16)) Atoms m_atoms;   // 20
};

class hkpHingeConstraintData : public hkpConstraintData
{
public:
	struct Atoms
	{
		hkpSetLocalTransformsConstraintAtom m_transforms;
	};
	__declspec(align(16)) Atoms m_atoms;   // 20
};

class hkpStiffSpringConstraintData : public hkpConstraintData
{
public:
	struct Atoms
	{
		hkpSetLocalTranslationsConstraintAtom m_pivots;
	};
	__declspec(align(16)) Atoms m_atoms;   // 20
};

class hkpLimitedHingeConstraintData : public hkpConstraintData
{
public:
	struct Atoms
	{
		hkpSetLocalTransformsConstraintAtom m_transforms;
	};
	__declspec(align(16)) Atoms m_atoms;   // 20
};

class hkpPrismaticConstraintData : public hkpConstraintData
{
public:
	struct Atoms
	{
		hkpSetLocalTransformsConstraintAtom m_transforms;
	};
	__declspec(align(16)) Atoms m_atoms;   // 20
};

class hkpRagdollConstraintData : public hkpConstraintData
{
public:
	struct Atoms
	{
		hkpSetLocalTransformsConstraintAtom m_transforms;
	};
	__declspec(align(16)) Atoms m_atoms;   // 20
};

class hkpPointToPlaneConstraintData : public hkpConstraintData
{
public:
	struct Atoms
	{
		hkpSetLocalTransformsConstraintAtom m_transforms;
	};
	__declspec(align(16)) Atoms m_atoms;   // 20
};

class hkpRackAndPinionConstraintData : public hkpConstraintData
{
public:
	struct Atoms
	{
		hkpSetLocalTransformsConstraintAtom m_transforms;
	};
	__declspec(align(16)) Atoms m_atoms;   // 20
};

class hkpCogWheelConstraintData : public hkpConstraintData
{
public:
	struct Atoms
	{
		hkpSetLocalTransformsConstraintAtom m_transforms;
	};
	__declspec(align(16)) Atoms m_atoms;   // 20
};

class hkpFixedConstraintData : public hkpConstraintData
{
public:
	struct Atoms
	{
		hkpSetLocalTransformsConstraintAtom m_transforms;
	};
	__declspec(align(16)) Atoms m_atoms;   // 20
};

class hkpBreakableConstraintData : public hkpWrappedConstraintData
{
};

class hkpMalleableConstraintData : public hkpWrappedConstraintData
{
};

// src: PC_PDB_2019 0x141789ce0
void shiftConstraint_hknpWorldShiftUtil(hkpConstraintData* ctData, hkVector4fParameter offset, const hknpBodyId& bodyA, const hknpBodyId& bodyB)
{
	bool bWrapped;
	do
	{
		bWrapped = false;
		switch (ctData->getType())
		{
		case hkpConstraintData::CONSTRAINT_TYPE_BALLANDSOCKET:
		{
			hkpBallAndSocketConstraintData* data = static_cast<hkpBallAndSocketConstraintData*>(ctData);
			if (bodyA.value() == 0)
				data->m_atoms.m_pivots.m_translationA.add(offset);
			if (bodyB.value() == 0)
				data->m_atoms.m_pivots.m_translationB.setAdd(data->m_atoms.m_pivots.m_translationB, offset);
			break;
		}
		case hkpConstraintData::CONSTRAINT_TYPE_STIFFSPRING:
		{
			hkpStiffSpringConstraintData* data = static_cast<hkpStiffSpringConstraintData*>(ctData);
			if (bodyA.value() == 0)
				data->m_atoms.m_pivots.m_translationA.add(offset);
			if (bodyB.value() == 0)
				data->m_atoms.m_pivots.m_translationB.setAdd(data->m_atoms.m_pivots.m_translationB, offset);
			break;
		}
		case hkpConstraintData::CONSTRAINT_TYPE_HINGE:
		{
			hkpHingeConstraintData* data = static_cast<hkpHingeConstraintData*>(ctData);
			if (bodyA.value() == 0)
				data->m_atoms.m_transforms.m_transformA.getTranslation().add(offset);
			if (bodyB.value() == 0)
				data->m_atoms.m_transforms.m_transformB.getTranslation().add(offset);
			break;
		}
		case hkpConstraintData::CONSTRAINT_TYPE_LIMITEDHINGE:
		{
			hkpLimitedHingeConstraintData* data = static_cast<hkpLimitedHingeConstraintData*>(ctData);
			if (bodyA.value() == 0)
				data->m_atoms.m_transforms.m_transformA.getTranslation().add(offset);
			if (bodyB.value() == 0)
				data->m_atoms.m_transforms.m_transformB.getTranslation().add(offset);
			break;
		}
		case hkpConstraintData::CONSTRAINT_TYPE_PRISMATIC:
		{
			hkpPrismaticConstraintData* data = static_cast<hkpPrismaticConstraintData*>(ctData);
			if (bodyA.value() == 0)
				data->m_atoms.m_transforms.m_transformA.getTranslation().add(offset);
			if (bodyB.value() == 0)
				data->m_atoms.m_transforms.m_transformB.getTranslation().add(offset);
			break;
		}
		case hkpConstraintData::CONSTRAINT_TYPE_RAGDOLL:
		{
			hkpRagdollConstraintData* data = static_cast<hkpRagdollConstraintData*>(ctData);
			if (bodyA.value() == 0)
				data->m_atoms.m_transforms.m_transformA.getTranslation().add(offset);
			if (bodyB.value() == 0)
				data->m_atoms.m_transforms.m_transformB.getTranslation().add(offset);
			break;
		}
		case hkpConstraintData::CONSTRAINT_TYPE_POINTTOPLANE:
		{
			hkpPointToPlaneConstraintData* data = static_cast<hkpPointToPlaneConstraintData*>(ctData);
			if (bodyA.value() == 0)
				data->m_atoms.m_transforms.m_transformA.getTranslation().add(offset);
			if (bodyB.value() == 0)
				data->m_atoms.m_transforms.m_transformB.getTranslation().add(offset);
			break;
		}
		case hkpConstraintData::CONSTRAINT_TYPE_RACK_AND_PINION:
		{
			hkpRackAndPinionConstraintData* data = static_cast<hkpRackAndPinionConstraintData*>(ctData);
			if (bodyA.value() == 0)
				data->m_atoms.m_transforms.m_transformA.getTranslation().add(offset);
			if (bodyB.value() == 0)
				data->m_atoms.m_transforms.m_transformB.getTranslation().add(offset);
			break;
		}
		case hkpConstraintData::CONSTRAINT_TYPE_COG_WHEEL:
		{
			hkpCogWheelConstraintData* data = static_cast<hkpCogWheelConstraintData*>(ctData);
			if (bodyA.value() == 0)
				data->m_atoms.m_transforms.m_transformA.getTranslation().add(offset);
			if (bodyB.value() == 0)
				data->m_atoms.m_transforms.m_transformB.getTranslation().add(offset);
			break;
		}
		case hkpConstraintData::CONSTRAINT_TYPE_FIXED:
		{
			hkpFixedConstraintData* data = static_cast<hkpFixedConstraintData*>(ctData);
			if (bodyA.value() == 0)
				data->m_atoms.m_transforms.m_transformA.getTranslation().add(offset);
			if (bodyB.value() == 0)
				data->m_atoms.m_transforms.m_transformB.getTranslation().add(offset);
			break;
		}
		case hkpConstraintData::CONSTRAINT_TYPE_BREAKABLE:
		{
			hkpBreakableConstraintData* data = static_cast<hkpBreakableConstraintData*>(ctData);
			ctData = data->getWrappedConstraintData();
			bWrapped = true;
			break;
		}
		case hkpConstraintData::CONSTRAINT_TYPE_MALLEABLE:
		{
			hkpMalleableConstraintData* data = static_cast<hkpMalleableConstraintData*>(ctData);
			ctData = data->getWrappedConstraintData();
			bWrapped = true;
			break;
		}
		default:
			break;
		}
	} while (bWrapped);
}
}   // namespace ns_shiftConstraint

// @f4 0x141789ea0
namespace ns_hkSignal2_hknpWorld_hkVector4f_fire_hknpWorldShiftUtil {
struct ListNode;

struct ListNodeVtbl {
    void* (*unk00)(ListNode* self, uint32_t flags);
    void* unk08;
    void (*unk10)(ListNode* self, void* a, void* b);
};

struct ListNode {
    ListNodeVtbl* vtbl;
    union {
        uint64_t next;
        uint8_t nextFlags;
    };
};

void hkSignal2_hknpWorld_hkVector4f_fire_hknpWorldShiftUtil(uint64_t* head, void* a, void* b)
{
    uint64_t* link = head;
    *head &= ~(uint64_t)2;
    *head |= 1;
    ListNode* node = (ListNode*)(*head & ~(uint64_t)3);
    while (node) {
        uint64_t next = node->next & ~(uint64_t)3;
        if (node->nextFlags & 3) {
            node->vtbl->unk00(node, 1);
            *link = (*link & 3) | next;
        } else {
            node->vtbl->unk10(node, a, b);
            if (node->nextFlags & 3) {
                node->vtbl->unk00(node, 1);
                *link = (*link & 3) | next;
            } else {
                link = &node->next;
            }
        }
        node = (ListNode*)next;
    }
    *head &= ~(uint64_t)3;
}
}   // namespace ns_hkSignal2_hknpWorld_hkVector4f_fire_hknpWorldShiftUtil

// @f4 0x141789f80
namespace ns_hkSignal2_hknpWorld_hkVector4f_fire_hknpWorldShiftUtil_2 {
struct ListNode;

struct ListNodeVtbl {
    void* (*unk00)(ListNode* self, uint32_t flags);
    void* unk08;
    void (*unk10)(ListNode* self, void* a, void* b);
};

struct ListNode {
    ListNodeVtbl* vtbl;
    union {
        uint64_t next;
        uint8_t nextFlags;
    };
};

void hkSignal2_hknpWorld_hkVector4f_fire_hknpWorldShiftUtil_2(uint64_t* head, void* a, void* b)
{
    uint64_t* link = head;
    *head &= ~(uint64_t)2;
    *head |= 1;
    ListNode* node = (ListNode*)(*head & ~(uint64_t)3);
    while (node) {
        uint64_t next = node->next & ~(uint64_t)3;
        if (node->nextFlags & 3) {
            node->vtbl->unk00(node, 1);
            *link = (*link & 3) | next;
        } else {
            node->vtbl->unk10(node, a, b);
            if (node->nextFlags & 3) {
                node->vtbl->unk00(node, 1);
                *link = (*link & 3) | next;
            } else {
                link = &node->next;
            }
        }
        node = (ListNode*)next;
    }
    *head &= ~(uint64_t)3;
}
}   // namespace ns_hkSignal2_hknpWorld_hkVector4f_fire_hknpWorldShiftUtil_2
