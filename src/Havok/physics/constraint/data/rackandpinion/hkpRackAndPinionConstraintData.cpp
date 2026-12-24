// Functions of Havok/physics/constraint/data/rackandpinion/hkpRackAndPinionConstraintData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141f77030
namespace ns_hkpRackAndPinionConstraintData_getConstraintInfo {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void hkpConstraintData_getConstraintInfoUtil(void*, int, void*);

void hkpRackAndPinionConstraintData_getConstraintInfo(Object* apArg1, void* apArg2)
{
    hkpConstraintData_getConstraintInfoUtil(&apArg1->m20, 0xa0, apArg2);
}
}   // namespace ns_hkpRackAndPinionConstraintData_getConstraintInfo

// @f4 0x141f77050
namespace ns_hkpRackAndPinionConstraintData_getRuntimeInfo {
struct Object;

struct Object
{
    int m0; // +0x0
    int m4; // +0x4
};


void hkpRackAndPinionConstraintData_getRuntimeInfo(void* apArg1, void* apArg2, Object* apArg3)
{
    apArg3->m4 = 1;
    apArg3->m0 = 0x14;
}
}   // namespace ns_hkpRackAndPinionConstraintData_getRuntimeInfo

// @f4 0x141f77060
namespace ns_hkpRackAndPinionConstraintData_Atoms_ctor {
// A partially initialised description record: two 16-bit type codes.  src: reasoned name
struct Record {
    uint16_t first;           // 0x00
    uint8_t pad002[0x8e];     // 0x02
    uint16_t second;          // 0x90
};

// Fills in the two type codes and returns the record.  src: reasoned name
Record* hkpRackAndPinionConstraintData_Atoms_ctor(Record* self)
{
    self->first = 2;
    self->second = 0x15;
    return self;
}
}   // namespace ns_hkpRackAndPinionConstraintData_Atoms_ctor

// @f4 0x141f77080
namespace ns_hkpRackAndPinionConstraintAtom_ctor {
struct Object
{
	unsigned short u0;
};


Object* hkpRackAndPinionConstraintAtom_ctor(Object* apThis)
{
	apThis->u0 = 0x15;
	return apThis;
}
}   // namespace ns_hkpRackAndPinionConstraintAtom_ctor

// @f4 0x141f77090
namespace ns_hkpRackAndPinionConstraintData_Atoms_getAtoms {
void* hkpRackAndPinionConstraintData_Atoms_getAtoms(void* value)
{
    return value;
}
}   // namespace ns_hkpRackAndPinionConstraintData_Atoms_getAtoms

// @f4 0x141f770a0
namespace ns_hkpRackAndPinionConstraintData_Atoms_getSizeOfAllAtoms {
// src: reasoned - constant getter
int hkpRackAndPinionConstraintData_Atoms_getSizeOfAllAtoms()
{
    return 0xa0;
}
}   // namespace ns_hkpRackAndPinionConstraintData_Atoms_getSizeOfAllAtoms
