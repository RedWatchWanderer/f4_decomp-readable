// Functions of Havok/physics/constraint/data/cogwheel/hkpCogWheelConstraintData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x141f714b0
namespace ns_hkpCogWheelConstraintData_getType {
class hkpCogWheelConstraintData { public: virtual int getType() const; };
// src: PC_PDB_2019 0x141f714b0
int hkpCogWheelConstraintData::getType() const { return 22; }
}   // namespace ns_hkpCogWheelConstraintData_getType

// @f4 0x141f714c0
namespace ns_hkpCogWheelConstraintData_isValid {
// src: PC_PDB_2019 0x141f714c0
// hkpCogWheelConstraintData::isValid() const -- validates both rotations and
// the two angular limits stored at +0xb4/+0xb8 against a 1e-5 tolerance.

// The two isOrthonormal calls are bound by their decorated names via the
// shared hkRotationf declaration in hkPlanarPrelude.h.

extern "C" { extern const float real_3727c5ac; }

class hkpCogWheelConstraintData
{
public:
    virtual hkBool isValid() const;
private:
    char pad0[0x20];
    hkRotationf m_rotA;
    char padA[0x10];
    hkRotationf m_rotB;
    float pad1[5];
    float m_limitA;
    float m_limitB;
};

hkBool hkpCogWheelConstraintData::isValid() const
{
    bool ok = m_rotA.isOrthonormal(real_3727c5ac)
           && m_rotB.isOrthonormal(real_3727c5ac)
           && !hkMath::equal(0.0f, m_limitA, 1.192092896e-07F)
           && !hkMath::equal(0.0f, m_limitB, 1.192092896e-07F);
    return hkBool(ok);
}
}   // namespace ns_hkpCogWheelConstraintData_isValid

// @f4 0x141f715b0
namespace ns_hkpCogWheelConstraintData_getConstraintInfo {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void hkpConstraintData_getConstraintInfoUtil(void*, int, void*);

void hkpCogWheelConstraintData_getConstraintInfo(Object* apArg1, void* apArg2)
{
    hkpConstraintData_getConstraintInfoUtil(&apArg1->m20, 0xa0, apArg2);
}
}   // namespace ns_hkpCogWheelConstraintData_getConstraintInfo

// @f4 0x141f715d0
namespace ns_hkpCogWheelConstraintData_getRuntimeInfo {
struct Object;

struct Object
{
    int m0; // +0x0
    int m4; // +0x4
};


void hkpCogWheelConstraintData_getRuntimeInfo(void* apArg1, void* apArg2, Object* apArg3)
{
    apArg3->m4 = 1;
    apArg3->m0 = 0x20;
}
}   // namespace ns_hkpCogWheelConstraintData_getRuntimeInfo

// @f4 0x141f715e0
namespace ns_hkpCogWheelConstraintData_Atoms_ctor {
struct Object
{
	unsigned short u0;
	char pad02[0x8e];
	unsigned short u90;
};


Object* hkpCogWheelConstraintData_Atoms_ctor(Object* apThis)
{
	apThis->u0 = 2;
	apThis->u90 = 0x16;
	return apThis;
}
}   // namespace ns_hkpCogWheelConstraintData_Atoms_ctor

// @f4 0x141f71600
namespace ns_hkpCogWheelConstraintAtom_ctor {
struct Object
{
	unsigned short u0;
};


Object* hkpCogWheelConstraintAtom_ctor(Object* apThis)
{
	apThis->u0 = 0x16;
	return apThis;
}
}   // namespace ns_hkpCogWheelConstraintAtom_ctor

// @f4 0x141f71610
namespace ns_hkpCogWheelConstraintData_Atoms_getAtoms {
// Returns its argument unchanged.
void* hkpCogWheelConstraintData_Atoms_getAtoms(void* object)
{
    return object;
}
}   // namespace ns_hkpCogWheelConstraintData_Atoms_getAtoms

// @f4 0x141f71620
namespace ns_hkpCogWheelConstraintData_Atoms_getSizeOfAllAtoms {
// src: reasoned - constant getter
int hkpCogWheelConstraintData_Atoms_getSizeOfAllAtoms()
{
    return 0xa0;
}
}   // namespace ns_hkpCogWheelConstraintData_Atoms_getSizeOfAllAtoms
