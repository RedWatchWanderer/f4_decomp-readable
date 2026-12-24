// Functions of Havok/physics/constraint/data/hkpConstraintData in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include "hkPlanarPrelude.h"

// @f4 0x1419c8270
namespace ns_hkMath_max2_int_int_hkpConstraintData {
int hkMath_max2_int_int_hkpConstraintData(int apArg1, int apArg2)
{
    return (apArg1 > apArg2 ? apArg1 : apArg2);
}
}   // namespace ns_hkMath_max2_int_int_hkpConstraintData

// @f4 0x1419c8280
namespace ns_hkMath_max2_int {
int hkMath_max2_int(int apArg1, int apArg2)
{
    return (apArg1 > apArg2 ? apArg1 : apArg2);
}
}   // namespace ns_hkMath_max2_int

// @f4 0x1419c8290
namespace ns_hkpConstraintData_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkpConstraintData_vftable[];

Object* hkpConstraintData_ctor(Object* apArg1)
{
    apArg1->m0 = hkpConstraintData_vftable;
    return apArg1;
}
}   // namespace ns_hkpConstraintData_ctor

// @f4 0x1419c82b0
namespace ns_hkpConstraintData_setMaximumLinearImpulse {
struct Obj
{
    void hkpConstraintData_setMaximumLinearImpulse();
};

void Obj::hkpConstraintData_setMaximumLinearImpulse()
{
}
}   // namespace ns_hkpConstraintData_setMaximumLinearImpulse

// @f4 0x1419c82c0
namespace ns_hkpConstraintData_setMaximumAngularImpulse {
struct Obj
{
    void hkpConstraintData_setMaximumAngularImpulse();
};

void Obj::hkpConstraintData_setMaximumAngularImpulse()
{
}
}   // namespace ns_hkpConstraintData_setMaximumAngularImpulse

// @f4 0x1419c82d0
namespace ns_hkpConstraintData_setBreachImpulse {
// hkpConstraintData::setBodyToNotify - notification hook with no work to do.
// src: PC_PDB_2019 0x1419c82d0

class hkpConstraintData {
public:
    virtual void setBodyToNotify(int bodyIdx);
};

void hkpConstraintData::setBodyToNotify(int bodyIdx) {
}
}   // namespace ns_hkpConstraintData_setBreachImpulse

// @f4 0x1419c82e0
namespace ns_hkpConstraintData_getMaximumLinearImpulse {
// src: PC_PDB_2019 0x1419c82e0
//
// hkpConstraintData::getMaximumLinearImpulse: the base constraint data has no
// impulse limit, so it reports the largest impulse the solver can hold.

class hkpConstraintData
{
public:
	virtual float getMaximumLinearImpulse() const;
};

float hkpConstraintData::getMaximumLinearImpulse() const
{
	return 3.40282e38f;
}
}   // namespace ns_hkpConstraintData_getMaximumLinearImpulse

// @f4 0x1419c82f0
namespace ns_hkpConstraintData_getMaximumAngularImpulse {
// Havok's largest finite real (stored as 0x7f7fffee).
static const float HK_REAL_MAX = 3.40282e+38f;

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject() {}

    unsigned short m_memSizeAndFlags;
    short m_referenceCount;
};

class hkpConstraintData : public hkReferencedObject
{
public:
    virtual float getMaximumAngularImpulse() const;

    unsigned __int64 m_userData;
};

// src: PC_PDB_2019 0x1419c82f0
// Plain constraints never break: the breaking impulse is the largest real.
// (The linker folded this identical body into slot 11 as well.)
float hkpConstraintData::getMaximumAngularImpulse() const
{
    return HK_REAL_MAX;
}
}   // namespace ns_hkpConstraintData_getMaximumAngularImpulse

// @f4 0x1419c8300
namespace ns_hkpConstraintData_getBreachImpulse {
// Havok's largest finite real (stored as 0x7f7fffee).
static const float HK_REAL_MAX = 3.40282e+38f;

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject() {}

    unsigned short m_memSizeAndFlags;
    short m_referenceCount;
};

class hkpConstraintData : public hkReferencedObject
{
public:
    virtual float getBreachImpulse() const;

    unsigned __int64 m_userData;
};

// src: PC_PDB_2019 0x1419c8300
// Plain constraints never break: the breaking impulse is the largest real.
float hkpConstraintData::getBreachImpulse() const
{
    return HK_REAL_MAX;
}
}   // namespace ns_hkpConstraintData_getBreachImpulse

// @f4 0x1419c8310
namespace ns_hkpConstraintData_setBodyToNotify {
struct Obj
{
    void hkpConstraintData_setBodyToNotify();
};

void Obj::hkpConstraintData_setBodyToNotify()
{
}
}   // namespace ns_hkpConstraintData_setBodyToNotify

// @f4 0x1419c8320
namespace ns_hkpConstraintData_getNotifiedBodyIndex {
unsigned char hkpConstraintData_getNotifiedBodyIndex()
{
    return 0xff;
}
}   // namespace ns_hkpConstraintData_getNotifiedBodyIndex

// @f4 0x1419c8330
namespace ns_hkpConstraintData_setSolvingMethod {
struct Obj
{
    void hkpConstraintData_setSolvingMethod();
};

void Obj::hkpConstraintData_setSolvingMethod()
{
}
}   // namespace ns_hkpConstraintData_setSolvingMethod

// @f4 0x1419c8340
namespace ns_hkpConstraintData_setInertiaStabilizationFactor {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* hkpConstraintData_setInertiaStabilizationFactor(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace ns_hkpConstraintData_setInertiaStabilizationFactor

// @f4 0x1419c8350
namespace ns_hkpConstraintData_getInertiaStabilizationFactor {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* hkpConstraintData_getInertiaStabilizationFactor(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace ns_hkpConstraintData_getInertiaStabilizationFactor

// @f4 0x1419c8360
namespace ns_hkpConstraintData_getSolverResults {
// src: PC_PDB_2019 0x1419c8360  virtual hkpSolverResults* hkpConstraintData::getSolverResults(hkpConstraintRuntime* runtime) const
void* hkpConstraintData_getSolverResults(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace ns_hkpConstraintData_getSolverResults

// @f4 0x1419c8370
namespace ns_hkpConstraintData_addInstance {
extern void hkString_memSet(uint64_t, uint64_t);

void hkpConstraintData_addInstance(uint64_t argument1,int64_t argument2)
{
  if (argument2 == 0) {
    return;
  }
  hkString_memSet((uint64_t)(argument2), (uint64_t)(0));
  return;
}
}   // namespace ns_hkpConstraintData_addInstance

// @f4 0x1419c8390
namespace ns_hkpConstraintData_buildJacobian {
class hkpConstraintQueryIn;
class hkpConstraintQueryOut;

// src: PC_PDB_2019 0x1419c8390
class hkpConstraintData
{
public:
    virtual void buildJacobian(hkpConstraintQueryIn const& in, hkpConstraintQueryOut const& out);
};

void hkpConstraintData::buildJacobian(hkpConstraintQueryIn const& in, hkpConstraintQueryOut const& out)
{
}
}   // namespace ns_hkpConstraintData_buildJacobian

// @f4 0x1419c83a0
namespace ns_hkpConstraintData_buildJacobianCallback {
class hkpConstraintQueryIn;
class hkpConstraintQueryOut;

class hkpConstraintData {
public:
    virtual void buildJacobianCallback(hkpConstraintQueryIn const& in, hkpConstraintQueryOut const& out);
};

// src: PC_PDB_2019 0x1419c83a0
void hkpConstraintData::buildJacobianCallback(hkpConstraintQueryIn const& in, hkpConstraintQueryOut const& out) {}
}   // namespace ns_hkpConstraintData_buildJacobianCallback

// @f4 0x1419c83b0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkpConstraintData_getConstraintInfoUtil {
// src: rebuilt from the listing, jump table and PDB layouts (Havok 2014 hkpConstraintData::getConstraintInfoUtil; atom enum from havokstuff 2014SDK Physics/Constraint/Atom/hkpConstraintAtom.h:39-94)
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?getConstraintInfoUtil@hkpConstraintData@@SAXPEBUhkpConstraintAtom@@HAEAUConstraintInfo@1@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -Gd -TP
// source: Havok/Physics/Constraint/Data/hkpConstraintData.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
struct hkpConstraintAtom;
class hkpConstraintData;
struct hkpConstraintInfo;
struct hkpConstraintInfo
{
	int m_maxSizeOfSchema;
	int m_sizeOfSchemas;
	int m_numSolverResults;
	int m_numSolverElemTemps;
};
class hkpConstraintData : public hkReferencedObject
{
public:
	struct ConstraintInfo;
	struct ConstraintInfo : public hkpConstraintInfo
	{
		hkpConstraintAtom* m_atoms;
		unsigned int m_sizeOfAllAtoms;
		unsigned int m_extraSchemaSize;
	};
	static void getConstraintInfoUtil(hkpConstraintAtom const * atoms, int sizeOfAllAtoms, hkpConstraintData::ConstraintInfo & infoOut);
	unsigned __int64 m_userData;
};
struct hkpConstraintAtom
{
	enum AtomType {};
	hkEnum<hkpConstraintAtom::AtomType,unsigned short> m_type;
};
void hkpConstraintData::getConstraintInfoUtil(hkpConstraintAtom const * atoms, int sizeOfAllAtoms, hkpConstraintData::ConstraintInfo & infoOut)
{
	infoOut.m_atoms = const_cast<hkpConstraintAtom*>(atoms);
	infoOut.m_sizeOfAllAtoms = sizeOfAllAtoms;
	infoOut.m_maxSizeOfSchema = 0;
	infoOut.m_sizeOfSchemas = 0;
	infoOut.m_numSolverResults = 0;
	infoOut.m_numSolverElemTemps = 0;
	infoOut.m_sizeOfSchemas += 0x20;
	const hkpConstraintAtom* atom = atoms;
	const hkpConstraintAtom* end = hkAddByteOffsetConst(atoms, sizeOfAllAtoms);
	while (atom < end)
	{
	next_switch:
		bool skipAdvance = false;
		switch (atom->m_type)
		{
		case 0:
			atom = (const hkpConstraintAtom*)(((hkUlong)atom + 15) & ~(hkUlong)15);
			goto next_switch;
		case 5:
			infoOut.m_sizeOfSchemas += 0x90; infoOut.m_numSolverResults += 3; infoOut.m_numSolverElemTemps += 3; infoOut.m_extraSchemaSize += -0x10;
			break;
		case 24:
			infoOut.m_sizeOfSchemas += 0x30; infoOut.m_numSolverResults += 3; infoOut.m_numSolverElemTemps += 3; infoOut.m_extraSchemaSize += 0x40;
			break;
		case 25:
		case 26:
			infoOut.m_sizeOfSchemas += 0x80; infoOut.m_numSolverResults += 3; infoOut.m_numSolverElemTemps += 3; infoOut.m_extraSchemaSize += 0x40;
			atom = hkAddByteOffsetConst(atom, 0x60);
			continue;
		case 6:
			infoOut.m_sizeOfSchemas += 0x30; infoOut.m_numSolverResults += 1; infoOut.m_numSolverElemTemps += 1; infoOut.m_extraSchemaSize += 0x40;
			atom = hkAddByteOffsetConst(atom, 0xc);
			continue;
		case 7:
		case 14:
			infoOut.m_sizeOfSchemas += 0x30; infoOut.m_numSolverResults += 1; infoOut.m_numSolverElemTemps += 1;
			break;
		case 23:
			break;
		case 8:
		case 9:
		case 21:
		case 22:
			infoOut.m_sizeOfSchemas += 0x40; infoOut.m_numSolverResults += 1; infoOut.m_numSolverElemTemps += 1;
			break;
		case 10:
		case 12:
			infoOut.m_sizeOfSchemas += 0x40; infoOut.m_numSolverResults += 2; infoOut.m_numSolverElemTemps += 2;
			break;
		case 11:
			infoOut.m_sizeOfSchemas += 0x50; infoOut.m_numSolverResults += 2; infoOut.m_numSolverElemTemps += 2;
			atom = hkAddByteOffsetConst(atom, 0x18);
			continue;
		case 13:
			{
				const int n = ((const unsigned char*)atom)[3];
				infoOut.m_numSolverResults += n;
				infoOut.m_sizeOfSchemas += n * 32;
				infoOut.m_numSolverElemTemps += n;
			}
			break;
		case 15:
		case 16:
			infoOut.m_sizeOfSchemas += 0x30; infoOut.m_numSolverResults += 1; infoOut.m_numSolverElemTemps += 1;
			atom = hkAddByteOffsetConst(atom, 0x20);
			continue;
		case 17:
			{
				const int n = ((const unsigned char*)atom)[4];
				infoOut.m_sizeOfSchemas += n * 48;
				infoOut.m_numSolverResults += n * 2;
				infoOut.m_numSolverElemTemps += n * 2;
			}
			break;
		case 18:
			infoOut.m_sizeOfSchemas += 0x40; infoOut.m_numSolverResults += 2; infoOut.m_numSolverElemTemps += 2;
			atom = hkAddByteOffsetConst(atom, 0x28);
			continue;
		case 19:
			infoOut.m_sizeOfSchemas += 0xc0; infoOut.m_numSolverResults += 6; infoOut.m_numSolverElemTemps += 6;
			atom = hkAddByteOffsetConst(atom, 0x60);
			continue;
		case 20:
			infoOut.m_sizeOfSchemas += 0x40; infoOut.m_numSolverResults += 1; infoOut.m_numSolverElemTemps += 1;
			atom = hkAddByteOffsetConst(atom, 0x40);
			continue;
		case 28:
			infoOut.m_sizeOfSchemas += 0x70; infoOut.m_numSolverElemTemps += 2;
			atom = hkAddByteOffsetConst(atom, 0x30);
			continue;
		case 3:
			atom = hkAddByteOffsetConst(atom, 0x30);
			continue;
		case 2:
			atom = hkAddByteOffsetConst(atom, 0x90);
			continue;
		case 4:
			atom = hkAddByteOffsetConst(atom, 0x70);
			continue;
		case 1:
			return;
		case 30:
		case 31:
		case 32:
		case 33:
		case 34:
			return;
		case 27:
		case 29:
		default:
			skipAdvance = true;
			break;
		}
		if (!skipAdvance)
			atom = hkAddByteOffsetConst(atom, 0x10);
	}
}
}   // namespace ns_hkpConstraintData_getConstraintInfoUtil
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1419c8610
namespace ns_hkpConstraintInfo_add_hkpJacobianSchemaInfo_AngularLimits1D {
// src: PC_PDB_2019 0x1419c8610
namespace hkpJacobianSchemaInfo {
struct Bilateral1D;
}

struct hkpConstraintInfo
{
    int m_maxSizeOfSchema;
    int m_sizeOfSchemas;
    int m_numSolverResults;
    int m_numSolverElemTemps;

    template <class T> void add();
};

template <> void hkpConstraintInfo::add<hkpJacobianSchemaInfo::Bilateral1D>()
{
    m_sizeOfSchemas += 0x30;
    ++m_numSolverResults;
    ++m_numSolverElemTemps;
}
}   // namespace ns_hkpConstraintInfo_add_hkpJacobianSchemaInfo_AngularLimits1D

// @f4 0x1419c8620
namespace ns_hkpConstraintInfo_add_hkpJacobianSchemaInfo_AngularMotor1D {
// src: PC_PDB_2019 0x1419c8620
//
// Adds the angular-motor schema's contribution to the constraint info.

struct hkpConstraintInfo {
    unsigned char pad_0000[0x04];
    unsigned int m_uiMaxSchemaSize;     // +0x04
    unsigned int m_uiSchemaSize;        // +0x08
    unsigned int m_uiNumSolverResults;  // +0x0C
};

void hkpConstraintInfo_add_hkpJacobianSchemaInfo_AngularMotor1D(hkpConstraintInfo* apInfo)
{
    apInfo->m_uiMaxSchemaSize += 0x40;
    apInfo->m_uiSchemaSize += 2;
    apInfo->m_uiNumSolverResults += 2;
}
}   // namespace ns_hkpConstraintInfo_add_hkpJacobianSchemaInfo_AngularMotor1D

// @f4 0x1419c8630
namespace ns_hkpConstraintInfo_add_hkpJacobianSchemaInfo_Bilateral1D {
struct hkpJacobianSchemaInfo {
    struct BilateralUserTau1D {};
};

struct hkpConstraintInfo {
    int m_maxSizeOfSchema;
    int m_sizeOfSchemas;
    int m_numSolverResults;
    int m_numSolverElemTemps;

    template <typename T> void add();
};

// src: PC_PDB_2019 0x1419c8630
template <>
void hkpConstraintInfo::add<hkpJacobianSchemaInfo::BilateralUserTau1D>() {
    m_sizeOfSchemas += 0x30;
    ++m_numSolverResults;
    ++m_numSolverElemTemps;
}
}   // namespace ns_hkpConstraintInfo_add_hkpJacobianSchemaInfo_Bilateral1D

// @f4 0x1419c8640
namespace ns_hkpConstraintInfo_add_hkpJacobianSchemaInfo_BilateralUserTau1D {
struct Counter
{
    uint32_t unk00;
    uint32_t a;
    uint32_t b;
    uint32_t c;
};

void hkpConstraintInfo_add_hkpJacobianSchemaInfo_BilateralUserTau1D(Counter* counter)
{
    counter->a += 0x40;
    counter->b++;
    counter->c++;
}
}   // namespace ns_hkpConstraintInfo_add_hkpJacobianSchemaInfo_BilateralUserTau1D

// @f4 0x1419c8650
namespace ns_hkpConstraintInfo_add_hkpJacobianSchemaInfo_DeformableAngular3D {
struct Counter
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
};

void hkpConstraintInfo_add_hkpJacobianSchemaInfo_DeformableAngular3D(Counter* counter)
{
    counter->unk04 -= 0xFFFFFF80;
    counter->unk08 += 3;
    counter->unk0c += 3;
}
}   // namespace ns_hkpConstraintInfo_add_hkpJacobianSchemaInfo_DeformableAngular3D

// @f4 0x1419c8660
namespace ns_hkpConstraintInfo_add_hkpJacobianSchemaInfo_DeformableLinear3D {
struct Counter
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
};

void hkpConstraintInfo_add_hkpJacobianSchemaInfo_DeformableLinear3D(Counter* counter)
{
    counter->unk04 -= 0xFFFFFF80;
    counter->unk08 += 3;
    counter->unk0c += 3;
}
}   // namespace ns_hkpConstraintInfo_add_hkpJacobianSchemaInfo_DeformableLinear3D

// @f4 0x1419c8670
namespace ns_hkpConstraintInfo_add_hkpJacobianSchemaInfo_LinearMotor1D {
struct Counter
{
    uint32_t unk00;
    uint32_t a;
    uint32_t b;
    uint32_t c;
};

void hkpConstraintInfo_add_hkpJacobianSchemaInfo_LinearMotor1D(Counter* counter)
{
    counter->a += 0x50;
    counter->b += 2;
    counter->c += 2;
}
}   // namespace ns_hkpConstraintInfo_add_hkpJacobianSchemaInfo_LinearMotor1D

// @f4 0x1419c8680
namespace ns_hkpConstraintInfo_add_hkpJacobianSchemaInfo_Pulley1D {
struct Counter
{
    uint32_t unk00;
    uint32_t a;
    uint32_t b;
    uint32_t c;
};

void hkpConstraintInfo_add_hkpJacobianSchemaInfo_Pulley1D(Counter* counter)
{
    counter->a += 0x40;
    counter->b++;
    counter->c++;
}
}   // namespace ns_hkpConstraintInfo_add_hkpJacobianSchemaInfo_Pulley1D

// @f4 0x1419c8690
namespace ns_hkpConstraintInfo_add_hkpJacobianSchemaInfo_StableAngular3D {
namespace hkpJacobianSchemaInfo
{
	struct StableAngular3D
	{
		enum
		{
			SCHEMA_SIZE = 48,
			NUM_SOLVER_RESULTS = 3,
			NUM_SOLVER_ELEM_TEMPS = 3
		};
	};
}

struct hkpConstraintInfo
{
	int m_maxSizeOfSchema;
	int m_sizeOfSchemas;
	int m_numSolverResults;
	int m_numSolverElemTemps;

	template <typename T>
	void add()
	{
		m_sizeOfSchemas += T::SCHEMA_SIZE;
		m_numSolverResults += T::NUM_SOLVER_RESULTS;
		m_numSolverElemTemps += T::NUM_SOLVER_ELEM_TEMPS;
	}
};

// src: PC_PDB_2019 0x1419c8690
template void hkpConstraintInfo::add<hkpJacobianSchemaInfo::StableAngular3D>();
}   // namespace ns_hkpConstraintInfo_add_hkpJacobianSchemaInfo_StableAngular3D

// @f4 0x1419c86a0
namespace ns_hkpConstraintInfo_add_hkpJacobianSchemaInfo_StableStiffSpring {
// The schema sizes and solver result counts of one constraint atom type.
struct hkpJacobianSchemaInfo {
    struct StableStiffSpring {
        enum { Sizeof = 0x30, NumSolverResults = 1, NumSolverElemTemps = 1 };
    };
};

// What a constraint needs from the solver: schema bytes, results and temporaries.
struct hkpConstraintInfo {
    // Accounts for one atom of the given schema type.
    template <typename SCHEMA>
    void add()
    {
        m_sizeOfSchemas += SCHEMA::Sizeof;
        m_numSolverResults += SCHEMA::NumSolverResults;
        m_numSolverElemTemps += SCHEMA::NumSolverElemTemps;
    }

    int m_maxSizeOfSchema;
    int m_sizeOfSchemas;
    int m_numSolverResults;
    int m_numSolverElemTemps;
};

// src: PC_PDB_2019 0x1419c86a0
template void hkpConstraintInfo::add<hkpJacobianSchemaInfo::StableStiffSpring>();
}   // namespace ns_hkpConstraintInfo_add_hkpJacobianSchemaInfo_StableStiffSpring

// @f4 0x1419c86b0
namespace ns_hkpConstraintInfo_add_hkpJacobianSchemaInfo_WheelFriction {
struct hkpJacobianSchemaInfo
{
    struct WheelFriction
    {
        enum
        {
            Sizeof = 0x70,
            NumSolverResults = 0,
            NumSolverElemTemps = 2
        };
    };
};

struct hkpConstraintInfo
{
    // src: PC_PDB_2019 0x1419c86b0
    template<typename SCHEMA>
    void add()
    {
        m_sizeOfSchemas += SCHEMA::Sizeof;
        m_numSolverResults += SCHEMA::NumSolverResults;
        m_numSolverElemTemps += SCHEMA::NumSolverElemTemps;
    }

    int m_maxSizeOfSchema;
    int m_sizeOfSchemas;
    int m_numSolverResults;
    int m_numSolverElemTemps;
};

template void hkpConstraintInfo::add<hkpJacobianSchemaInfo::WheelFriction>();
}   // namespace ns_hkpConstraintInfo_add_hkpJacobianSchemaInfo_WheelFriction

// @f4 0x1419c86c0
namespace ns_hkpConstraintInfo_addMultiple_hkpJacobianSchemaInfo_Angular1D {
// src: PC_PDB_2019 0x1419c86c0
//
// hkpConstraintInfo::addMultiple: adds n solver results and n element temporaries,
// and grows the schema-size total by the block each schema of the given kind
// takes, which is 32 bytes for the angular 1-D schema.

namespace hkpJacobianSchemaInfo
{
struct Angular1D
{
};
}

class hkpConstraintInfo
{
public:
	template <class Schema>
	void addMultiple(int n)
	{
		m_sizeOfSchemas += n * 32;
		m_numSolverResults += n;
		m_numSolverElemTemps += n;
	}

	int m_maxSizeOfSchema;     // +0
	int m_sizeOfSchemas;       // +4
	int m_numSolverResults;    // +8
	int m_numSolverElemTemps;  // +0xc
};

template void hkpConstraintInfo::addMultiple<hkpJacobianSchemaInfo::Angular1D>(int n);
}   // namespace ns_hkpConstraintInfo_addMultiple_hkpJacobianSchemaInfo_Angular1D

// @f4 0x1419c86d0
namespace ns_hkpConstraintInfo_addMultiple_hkpJacobianSchemaInfo_AngularFriction1D {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkpConstraintInfo
{
    int m_maxSizeOfSchema;
    int m_sizeOfSchemas;
    int m_numSolverResults;
    int m_numSolverElemTemps;
};

void hkpConstraintInfo_addMultiple_hkpJacobianSchemaInfo_AngularFriction1D(hkpConstraintInfo* info, int n)
{
    info->m_sizeOfSchemas += (n * 3) * 16;
    info->m_numSolverResults += n * 2;
    info->m_numSolverElemTemps += n * 2;
}
}   // namespace ns_hkpConstraintInfo_addMultiple_hkpJacobianSchemaInfo_AngularFriction1D

// @f4 0x1419c86f0
namespace ns_hkpConstraintInfo_addMultiple_hkpJacobianSchemaInfo_AngularMotor1D {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkpConstraintInfo
{
    int m_maxSizeOfSchema;
    int m_sizeOfSchemas;
    int m_numSolverResults;
    int m_numSolverElemTemps;
};

void hkpConstraintInfo_addMultiple_hkpJacobianSchemaInfo_AngularMotor1D(hkpConstraintInfo* object, int n)
{
    object->m_sizeOfSchemas += n << 6;
    object->m_numSolverResults += n + n;
    object->m_numSolverElemTemps += n + n;
}
}   // namespace ns_hkpConstraintInfo_addMultiple_hkpJacobianSchemaInfo_AngularMotor1D

// @f4 0x1419c8710
namespace ns_hkAddByteOffsetConst_hkpConstraintAtom {
// hkAddByteOffsetConst_hkpConstraintAtom: adds a byte offset to a buffer pointer.
char* hkAddByteOffsetConst_hkpConstraintAtom(char* a, size_t b) {
    return a + b;
}
}   // namespace ns_hkAddByteOffsetConst_hkpConstraintAtom

// @f4 0x1419c8720
namespace ns_hkEnum_operator_enum_hkpConstraintAtom_AtomType {
// src: PC_PDB_2019 0x1419c8720  hkEnum<hkpConstraintAtom::AtomType,unsigned short>::operator hkpConstraintAtom::AtomType() const
struct hkEnum_operator_enum_hkpConstraintAtom_AtomType
{
    uint16_t value;           // 0x00
    unsigned int get() const;
};

unsigned int hkEnum_operator_enum_hkpConstraintAtom_AtomType::get() const
{
    return value;
}
}   // namespace ns_hkEnum_operator_enum_hkpConstraintAtom_AtomType

// @f4 0x1419c8730
namespace ns_hkp2dAngConstraintAtom_addToConstraintInfo {
struct AllocationStats {
    uint32_t pad0;
    uint32_t bytes;
    uint32_t countA;
    uint32_t countB;
};

void hkp2dAngConstraintAtom_addToConstraintInfo(void*, AllocationStats* stats) {
    stats->bytes += 0x40;
    stats->countA += 2;
    stats->countB += 2;
}
}   // namespace ns_hkp2dAngConstraintAtom_addToConstraintInfo

// @f4 0x1419c8740
namespace ns_hkp3dAngConstraintAtom_addToConstraintInfo {
struct Counter
{
    uint32_t unk00;
    uint32_t a;
    uint32_t b;
    uint32_t c;
};

void hkp3dAngConstraintAtom_addToConstraintInfo(void* unused, Counter* counters)
{
    counters->a += 0x30;
    counters->b += 3;
    counters->c += 3;
}
}   // namespace ns_hkp3dAngConstraintAtom_addToConstraintInfo

// @f4 0x1419c8750
namespace ns_hkpAngConstraintAtom_addToConstraintInfo {
// src: PC_PDB_2019 0x1419c8750
//
// hkpAngConstraintAtom::addToConstraintInfo: one angular row per constrained axis
// goes into the constraint's totals, each row taking a 32-byte schema block.

class hkpConstraintInfo
{
public:
	int m_maxSizeOfSchema;     // +0
	int m_sizeOfSchemas;       // +4
	int m_numSolverResults;    // +8
	int m_numSolverElemTemps;  // +0xc
};

class hkpConstraintAtom
{
public:
	unsigned short m_type;   // +0
};

class hkpAngConstraintAtom : public hkpConstraintAtom
{
public:
	void addToConstraintInfo(hkpConstraintInfo& infoOut) const;

	unsigned char m_firstConstrainedAxis;   // +2
	unsigned char m_numConstrainedAxes;     // +3
};

void hkpAngConstraintAtom::addToConstraintInfo(hkpConstraintInfo& infoOut) const
{
	unsigned char ucAxes = m_numConstrainedAxes;
	infoOut.m_sizeOfSchemas += ucAxes * 32;
	infoOut.m_numSolverResults += ucAxes;
	infoOut.m_numSolverElemTemps += ucAxes;
}
}   // namespace ns_hkpAngConstraintAtom_addToConstraintInfo

// @f4 0x1419c8770
namespace ns_hkpAngFrictionConstraintAtom_addToConstraintInfo {
struct hkpConstraintInfo {
    int m_maxSizeOfSchema;
    int m_sizeOfSchemas;
    int m_numSolverResults;
    int m_numSolverElemTemps;
};

struct hkpAngFrictionConstraintAtom {
    unsigned short m_type;
    unsigned char m_isEnabled;
    unsigned char m_firstFrictionAxis;
    unsigned char m_numFrictionAxes;
    unsigned char m_pad5;
    unsigned char m_pad6;
    unsigned char m_pad7;
    float m_maxFrictionTorque;
    int m_padding;

    void addToConstraintInfo(hkpConstraintInfo& infoOut) const;
};

// src: PC_PDB_2019 0x1419c8770
void hkpAngFrictionConstraintAtom::addToConstraintInfo(hkpConstraintInfo& infoOut) const
{
    int n = m_numFrictionAxes;
    infoOut.m_sizeOfSchemas += 48 * n;
    infoOut.m_numSolverResults += 2 * n;
    infoOut.m_numSolverElemTemps += 2 * n;
}
}   // namespace ns_hkpAngFrictionConstraintAtom_addToConstraintInfo

// @f4 0x1419c8790
namespace ns_hkpAngLimitConstraintAtom_addToConstraintInfo {
struct Stats
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
};

void hkpAngLimitConstraintAtom_addToConstraintInfo(void* unused, Stats* stats)
{
    stats->unk04 += 0x30;
    stats->unk08++;
    stats->unk0c++;
}
}   // namespace ns_hkpAngLimitConstraintAtom_addToConstraintInfo

// @f4 0x1419c87a0
namespace ns_hkpAngMotorConstraintAtom_addToConstraintInfo {
// src: PC_PDB_2019 0x1419c87a0
//
// Adds the angular-motor atom's schema contribution to the constraint info.

struct hkpConstraintInfo {
    unsigned char pad_0000[0x04];
    unsigned int m_uiMaxSchemaSize;     // +0x04
    unsigned int m_uiSchemaSize;        // +0x08
    unsigned int m_uiNumSolverResults;  // +0x0C
};

class hkpAngMotorConstraintAtom {
public:
    void addToConstraintInfo(hkpConstraintInfo& apInfo) const;
};

void hkpAngMotorConstraintAtom::addToConstraintInfo(hkpConstraintInfo& apInfo) const
{
    apInfo.m_uiMaxSchemaSize += 0x40;
    apInfo.m_uiSchemaSize += 2;
    apInfo.m_uiNumSolverResults += 2;
}
}   // namespace ns_hkpAngMotorConstraintAtom_addToConstraintInfo

// @f4 0x1419c87b0
namespace ns_hkpBallSocketConstraintAtom_addToConstraintInfo {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkpConstraintInfo
{
    uint8_t unknown000[0x4];
    uint32_t unknown004;
    uint32_t unknown008;
    uint32_t unknown00c;
};

struct hkpBallSocketConstraintAtom
{
    uint8_t unknown000[0x10];
};

void hkpBallSocketConstraintAtom_addToConstraintInfo(const hkpBallSocketConstraintAtom* object, hkpConstraintInfo& infoOut)
{
    infoOut.unknown004 += 0x90;
    infoOut.unknown008 += 3;
    infoOut.unknown00c += 3;
}
}   // namespace ns_hkpBallSocketConstraintAtom_addToConstraintInfo

// @f4 0x1419c87c0
namespace ns_hkpCogWheelConstraintAtom_addToConstraintInfo {
struct Stats
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
};

void hkpCogWheelConstraintAtom_addToConstraintInfo(void* unused, Stats* stats)
{
    stats->unk04 += 0x40;
    stats->unk08++;
    stats->unk0c++;
}
}   // namespace ns_hkpCogWheelConstraintAtom_addToConstraintInfo

// @f4 0x1419c87d0
namespace ns_hkpConeLimitConstraintAtom_addToConstraintInfo {
struct Stats
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
};

void hkpConeLimitConstraintAtom_addToConstraintInfo(void* unused, Stats* stats)
{
    stats->unk04 += 0x30;
    stats->unk08++;
    stats->unk0c++;
}
}   // namespace ns_hkpConeLimitConstraintAtom_addToConstraintInfo

// @f4 0x1419c87e0
namespace ns_hkpDeformableAngConstraintAtom_addToConstraintInfo {
// src: PC_PDB_2019 0x1419c87e0
// hkpDeformableAngConstraintAtom::addToConstraintInfo
// Adds the size and the solver counts of this constraint atom to the constraint info.

struct hkpConstraintInfo
{
    int m_maxSizeOfSchema;      // 0x00
    int m_sizeOfSchemas;        // 0x04
    int m_numSolverResults;     // 0x08
    int m_numSolverElemTemps;   // 0x0c
};

struct hkpDeformableAngConstraintAtom
{
    void addToConstraintInfo(hkpConstraintInfo& infoOut) const;
};

void hkpDeformableAngConstraintAtom::addToConstraintInfo(hkpConstraintInfo& infoOut) const
{
    infoOut.m_sizeOfSchemas += 128;
    infoOut.m_numSolverResults += 3;
    infoOut.m_numSolverElemTemps += 3;
}
}   // namespace ns_hkpDeformableAngConstraintAtom_addToConstraintInfo

// @f4 0x1419c87f0
namespace ns_hkpDeformableLinConstraintAtom_addToConstraintInfo {
// The counter block the update touches: three words at +0x04, +0x08 and +0x0c.
struct CounterBlock {
    int m_reserved;   // +0x00
    int m_a;          // +0x04
    int m_b;          // +0x08
    int m_c;          // +0x0c
};

// src: no development-build name is bound to this address
void hkpDeformableLinConstraintAtom_addToConstraintInfo(void* owner, CounterBlock* counters)
{
    counters->m_a += 128;
    counters->m_b += 3;
    counters->m_c += 3;
}
}   // namespace ns_hkpDeformableLinConstraintAtom_addToConstraintInfo

// @f4 0x1419c8800
namespace ns_hkpLinConstraintAtom_addToConstraintInfo {
struct Stats
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
};

void hkpLinConstraintAtom_addToConstraintInfo(void* unused, Stats* stats)
{
    stats->unk04 += 0x30;
    stats->unk08++;
    stats->unk0c++;
}
}   // namespace ns_hkpLinConstraintAtom_addToConstraintInfo

// @f4 0x1419c8810
namespace ns_hkpLinFrictionConstraintAtom_addToConstraintInfo {
// src: PC_PDB_2019 0x1419c8810

struct hkpConstraintInfo
{
    int m_maxSizeOfSchema;     // 0x00
    int m_sizeOfSchemas;       // 0x04
    int m_numSolverResults;    // 0x08
    int m_numSolverElemTemps;  // 0x0c
};

struct hkpLinMotorConstraintAtom
{
    void addToConstraintInfo(hkpConstraintInfo& infoOut) const;

    unsigned char m_unk000[2];             // 0x00
    bool m_isEnabled;                      // 0x02
    unsigned char m_motorAxis;             // 0x03
    short m_initializedOffset;             // 0x04
    short m_previousTargetPositionOffset;  // 0x06
    float m_targetPosition;                // 0x08
    void* m_motor;                         // 0x10
};

void hkpLinMotorConstraintAtom::addToConstraintInfo(hkpConstraintInfo& infoOut) const
{
    infoOut.m_sizeOfSchemas += 0x40;
    infoOut.m_numSolverResults += 2;
    infoOut.m_numSolverElemTemps += 2;
}
}   // namespace ns_hkpLinFrictionConstraintAtom_addToConstraintInfo

// @f4 0x1419c8820
namespace ns_hkpLinLimitConstraintAtom_addToConstraintInfo {
struct Stats
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
};

void hkpLinLimitConstraintAtom_addToConstraintInfo(void* unused, Stats* stats)
{
    stats->unk04 += 0x40;
    stats->unk08++;
    stats->unk0c++;
}
}   // namespace ns_hkpLinLimitConstraintAtom_addToConstraintInfo

// @f4 0x1419c8830
namespace ns_hkpLinMotorConstraintAtom_addToConstraintInfo {
struct Stats
{
    uint32_t unk00;
    uint32_t field04;
    uint32_t field08;
    uint32_t field0c;
};

void hkpLinMotorConstraintAtom_addToConstraintInfo(void* unused, Stats* stats)
{
    stats->field04 += 0x50;
    stats->field08 += 2;
    stats->field0c += 2;
}
}   // namespace ns_hkpLinMotorConstraintAtom_addToConstraintInfo

// @f4 0x1419c8840
namespace ns_hkpLinSoftConstraintAtom_addToConstraintInfo {
struct Stats
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
};

void hkpLinSoftConstraintAtom_addToConstraintInfo(void* unused, Stats* stats)
{
    stats->unk04 += 0x40;
    stats->unk08++;
    stats->unk0c++;
}
}   // namespace ns_hkpLinSoftConstraintAtom_addToConstraintInfo

// @f4 0x1419c8850
namespace ns_hkpPulleyConstraintAtom_addToConstraintInfo {
struct Stats
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
};

void hkpPulleyConstraintAtom_addToConstraintInfo(void* unused, Stats* stats)
{
    stats->unk04 += 0x40;
    stats->unk08++;
    stats->unk0c++;
}
}   // namespace ns_hkpPulleyConstraintAtom_addToConstraintInfo

// @f4 0x1419c8860
namespace ns_hkpRackAndPinionConstraintAtom_addToConstraintInfo {
struct Stats
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
};

void hkpRackAndPinionConstraintAtom_addToConstraintInfo(void* unused, Stats* stats)
{
    stats->unk04 += 0x40;
    stats->unk08++;
    stats->unk0c++;
}
}   // namespace ns_hkpRackAndPinionConstraintAtom_addToConstraintInfo

// @f4 0x1419c8870
namespace ns_hkpRagdollMotorConstraintAtom_addToConstraintInfo {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkpConstraintInfo
{
    uint8_t unknown000[0x4];
    uint32_t unknown004;
    uint32_t unknown008;
    uint32_t unknown00c;
};

struct hkpRagdollMotorConstraintAtom
{
    uint8_t unknown000[0x4];
};

void hkpRagdollMotorConstraintAtom_addToConstraintInfo(const hkpRagdollMotorConstraintAtom* object, hkpConstraintInfo& info)
{
    info.unknown004 += 0xc0;
    info.unknown008 += 6;
    info.unknown00c += 6;
}
}   // namespace ns_hkpRagdollMotorConstraintAtom_addToConstraintInfo

// @f4 0x1419c8880
namespace ns_hkpStiffSpringConstraintAtom_addToConstraintInfo {
struct Stats
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
};

void hkpStiffSpringConstraintAtom_addToConstraintInfo(void* unused, Stats* stats)
{
    stats->unk04 += 0x30;
    stats->unk08++;
    stats->unk0c++;
}
}   // namespace ns_hkpStiffSpringConstraintAtom_addToConstraintInfo

// @f4 0x1419c8890
namespace ns_hkpTwistLimitConstraintAtom_addToConstraintInfo {
struct Stats
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
};

void hkpTwistLimitConstraintAtom_addToConstraintInfo(void* unused, Stats* stats)
{
    stats->unk04 += 0x30;
    stats->unk08++;
    stats->unk0c++;
}
}   // namespace ns_hkpTwistLimitConstraintAtom_addToConstraintInfo

// @f4 0x1419c88a0
namespace ns_hkpWheelFrictionConstraintAtom_addToConstraintInfo {
struct hkpConstraintInfo {
    int m_maxSizeOfSchema;
    int m_sizeOfSchemas;
    int m_numSolverResults;
    int m_numSolverElemTemps;
};

class hkpWheelFrictionConstraintAtom {
public:
    void addToConstraintInfo(hkpConstraintInfo& infoOut) const;
};

// src: PC_PDB_2019 0x1419c88a0
void hkpWheelFrictionConstraintAtom::addToConstraintInfo(hkpConstraintInfo& infoOut) const {
    infoOut.m_sizeOfSchemas += 0x70;
    infoOut.m_numSolverElemTemps += 2;
}
}   // namespace ns_hkpWheelFrictionConstraintAtom_addToConstraintInfo

// @f4 0x1419c88b0
namespace ns_hkp2dAngConstraintAtom_next {
// src: PC_PDB_2019 0x1419c88b0
struct hkpConstraintAtom;
class hkpAngConstraintAtom {
public:
    struct hkpConstraintAtom * next() const;
};

struct hkpConstraintAtom * hkpAngConstraintAtom::next() const
{
    return reinterpret_cast<struct hkpConstraintAtom *>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x10);
}
}   // namespace ns_hkp2dAngConstraintAtom_next

// @f4 0x1419c88c0
namespace ns_hkp3dAngConstraintAtom_next {
// src: PC_PDB_2019 0x1419c88c0
struct hkpConstraintAtom;
class hkp3dAngConstraintAtom {
public:
    struct hkpConstraintAtom * next() const;
};

struct hkpConstraintAtom * hkp3dAngConstraintAtom::next() const
{
    return reinterpret_cast<struct hkpConstraintAtom *>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x10);
}
}   // namespace ns_hkp3dAngConstraintAtom_next

// @f4 0x1419c88d0
namespace ns_hkpAngConstraintAtom_next {
// src: PC_PDB_2019 0x1419c88d0
struct hkpConstraintAtom;
class hkpAngLimitConstraintAtom {
public:
    struct hkpConstraintAtom * next() const;
};

struct hkpConstraintAtom * hkpAngLimitConstraintAtom::next() const
{
    return reinterpret_cast<struct hkpConstraintAtom *>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x10);
}
}   // namespace ns_hkpAngConstraintAtom_next

// @f4 0x1419c88e0
namespace ns_hkpAngFrictionConstraintAtom_next {
// src: PC_PDB_2019 0x1419c88e0
struct hkpConstraintAtom;
class hkpAngFrictionConstraintAtom {
public:
    struct hkpConstraintAtom * next() const;
};

struct hkpConstraintAtom * hkpAngFrictionConstraintAtom::next() const
{
    return reinterpret_cast<struct hkpConstraintAtom *>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x10);
}
}   // namespace ns_hkpAngFrictionConstraintAtom_next

// @f4 0x1419c88f0
namespace ns_hkpAngLimitConstraintAtom_next {
// src: PC_PDB_2019 0x1419c88f0
struct hkpConstraintAtom;
class hkpBallSocketConstraintAtom {
public:
    struct hkpConstraintAtom * next() const;
};

struct hkpConstraintAtom * hkpBallSocketConstraintAtom::next() const
{
    return reinterpret_cast<struct hkpConstraintAtom *>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x10);
}
}   // namespace ns_hkpAngLimitConstraintAtom_next

// @f4 0x1419c8900
namespace ns_hkpAngMotorConstraintAtom_next {
// src: PC_PDB_2019 0x1419c8900
struct hkpConstraintAtom;
class hkpAngMotorConstraintAtom {
public:
    struct hkpConstraintAtom * next() const;
};

struct hkpConstraintAtom * hkpAngMotorConstraintAtom::next() const
{
    return reinterpret_cast<struct hkpConstraintAtom *>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x28);
}
}   // namespace ns_hkpAngMotorConstraintAtom_next

// @f4 0x1419c8910
namespace ns_hkpBallSocketConstraintAtom_next {
struct Obj
{
    char pad[16];
    char f;
};

void* hkpBallSocketConstraintAtom_next(Obj* p)
{
    return &p->f;
}
}   // namespace ns_hkpBallSocketConstraintAtom_next

// @f4 0x1419c8920
namespace ns_hkpCogWheelConstraintAtom_next {
// src: PC_PDB_2019 0x1419c8920
struct hkpConstraintAtom;
class hkpCogWheelConstraintAtom {
public:
    struct hkpConstraintAtom * next() const;
};

struct hkpConstraintAtom * hkpCogWheelConstraintAtom::next() const
{
    return reinterpret_cast<struct hkpConstraintAtom *>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x10);
}
}   // namespace ns_hkpCogWheelConstraintAtom_next

// @f4 0x1419c8930
namespace ns_hkpConeLimitConstraintAtom_next {
struct Obj
{
    char pad[32];
    char f;
};

void* hkpConeLimitConstraintAtom_next(Obj* p)
{
    return &p->f;
}
}   // namespace ns_hkpConeLimitConstraintAtom_next

// @f4 0x1419c8940
namespace ns_hkpDeformableAngConstraintAtom_next {
// src: PC_PDB_2019 0x1419c8940
struct hkpConstraintAtom;
class hkpDeformableAngConstraintAtom {
public:
    struct hkpConstraintAtom * next() const;
};

struct hkpConstraintAtom * hkpDeformableAngConstraintAtom::next() const
{
    return reinterpret_cast<struct hkpConstraintAtom *>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x60);
}
}   // namespace ns_hkpDeformableAngConstraintAtom_next

// @f4 0x1419c8950
namespace ns_hkpDeformableLinConstraintAtom_next {
struct Obj
{
    char pad[96];
    char f;
};

void* hkpDeformableLinConstraintAtom_next(Obj* p)
{
    return &p->f;
}
}   // namespace ns_hkpDeformableLinConstraintAtom_next

// @f4 0x1419c8960
namespace ns_hkpLinFrictionConstraintAtom_next {
// src: PC_PDB_2019 0x1419c8960
struct hkpConstraintAtom;
class hkpLinFrictionConstraintAtom {
public:
    struct hkpConstraintAtom * next() const;
};

struct hkpConstraintAtom * hkpLinFrictionConstraintAtom::next() const
{
    return reinterpret_cast<struct hkpConstraintAtom *>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x10);
}
}   // namespace ns_hkpLinFrictionConstraintAtom_next

// @f4 0x1419c8970
namespace ns_hkpLinLimitConstraintAtom_next {
// src: PC_PDB_2019 0x1419c8970
struct hkpConstraintAtom;
class hkpLinSoftConstraintAtom {
public:
    struct hkpConstraintAtom * next() const;
};

struct hkpConstraintAtom * hkpLinSoftConstraintAtom::next() const
{
    return reinterpret_cast<struct hkpConstraintAtom *>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x10);
}
}   // namespace ns_hkpLinLimitConstraintAtom_next

// @f4 0x1419c8980
namespace ns_hkpLinMotorConstraintAtom_next {
// src: PC_PDB_2019 0x1419c8980
struct hkpConstraintAtom;
class hkpLinMotorConstraintAtom {
public:
    struct hkpConstraintAtom * next() const;
};

struct hkpConstraintAtom * hkpLinMotorConstraintAtom::next() const
{
    return reinterpret_cast<struct hkpConstraintAtom *>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x18);
}
}   // namespace ns_hkpLinMotorConstraintAtom_next

// @f4 0x1419c8990
namespace ns_hkpLinSoftConstraintAtom_next {
// src: PC_PDB_2019 0x1419c8990
struct hkpConstraintAtom;
class hkpRackAndPinionConstraintAtom {
public:
    struct hkpConstraintAtom * next() const;
};

struct hkpConstraintAtom * hkpRackAndPinionConstraintAtom::next() const
{
    return reinterpret_cast<struct hkpConstraintAtom *>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x10);
}
}   // namespace ns_hkpLinSoftConstraintAtom_next

// @f4 0x1419c89a0
namespace ns_hkpPulleyConstraintAtom_next {
// src: PC_PDB_2019 0x1419c89a0
struct hkpConstraintAtom;
class hkpPulleyConstraintAtom {
public:
    struct hkpConstraintAtom * next() const;
};

struct hkpConstraintAtom * hkpPulleyConstraintAtom::next() const
{
    return reinterpret_cast<struct hkpConstraintAtom *>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x40);
}
}   // namespace ns_hkpPulleyConstraintAtom_next

// @f4 0x1419c89b0
namespace ns_hkpRackAndPinionConstraintAtom_next {
// Returns a pointer to the member located at offset 0x10 of the object.
void* hkpRackAndPinionConstraintAtom_next(void* pThis) {
    return static_cast<char*>(pThis) + 0x10;
}
}   // namespace ns_hkpRackAndPinionConstraintAtom_next

// @f4 0x1419c89c0
namespace ns_hkpRagdollMotorConstraintAtom_next {
// src: PC_PDB_2019 0x1419c89c0
struct hkpConstraintAtom;
class hkpRagdollMotorConstraintAtom {
public:
    struct hkpConstraintAtom * next() const;
};

struct hkpConstraintAtom * hkpRagdollMotorConstraintAtom::next() const
{
    return reinterpret_cast<struct hkpConstraintAtom *>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x60);
}
}   // namespace ns_hkpRagdollMotorConstraintAtom_next

// @f4 0x1419c89d0
namespace ns_hkpSetLocalRotationsConstraintAtom_next {
// Object whose data member begins at byte offset 0x70.
struct Container {
    char prefix[0x70];
    int value;
};

// Returns the address of the value member held by the container.
int* hkpSetLocalRotationsConstraintAtom_next(Container* container) {
    return &container->value;
}
}   // namespace ns_hkpSetLocalRotationsConstraintAtom_next

// @f4 0x1419c89e0
namespace ns_hkpSetLocalTransformsConstraintAtom_next {
struct Object;

struct Object
{
    uint8_t pad0[0x90];
    unsigned char m90; // +0x90
};


void* hkpSetLocalTransformsConstraintAtom_next(Object* apArg1)
{
    return &apArg1->m90;
}
}   // namespace ns_hkpSetLocalTransformsConstraintAtom_next

// @f4 0x1419c89f0
namespace ns_hkpSetLocalTranslationsConstraintAtom_next {
// hkpSetLocalTranslationsConstraintAtom_next: returns a pointer to the object's data at offset 0x30.
void* hkpSetLocalTranslationsConstraintAtom_next(void* object)
{
    return (char*)object + 0x30;
}
}   // namespace ns_hkpSetLocalTranslationsConstraintAtom_next

// @f4 0x1419c8a00
namespace ns_hkpSetupStabilizationAtom_next {
// src: PC_PDB_2019 0x1419c8a00
struct hkpConstraintAtom;
class hkpSetupStabilizationAtom {
public:
    struct hkpConstraintAtom * next() const;
};

struct hkpConstraintAtom * hkpSetupStabilizationAtom::next() const
{
    return reinterpret_cast<struct hkpConstraintAtom *>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x10);
}
}   // namespace ns_hkpSetupStabilizationAtom_next

// @f4 0x1419c8a10
namespace ns_hkpStiffSpringConstraintAtom_next {
// Returns a pointer to the member at offset 0xC of the supplied object.
void* hkpStiffSpringConstraintAtom_next(void* a1) {
    return (char*)a1 + 0xC;
}
}   // namespace ns_hkpStiffSpringConstraintAtom_next

// @f4 0x1419c8a20
namespace ns_hkpTwistLimitConstraintAtom_next {
// src: PC_PDB_2019 0x1419c8a20
struct hkpConstraintAtom;
class hkpTwistLimitConstraintAtom {
public:
    struct hkpConstraintAtom * next() const;
};

struct hkpConstraintAtom * hkpTwistLimitConstraintAtom::next() const
{
    return reinterpret_cast<struct hkpConstraintAtom *>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x20);
}
}   // namespace ns_hkpTwistLimitConstraintAtom_next

// @f4 0x1419c8a30
namespace ns_hkpWheelFrictionConstraintAtom_next {
// src: PC_PDB_2019 0x1419c8a30
struct hkpConstraintAtom;
class hkpWheelFrictionConstraintAtom {
public:
    struct hkpConstraintAtom * next() const;
};

struct hkpConstraintAtom * hkpWheelFrictionConstraintAtom::next() const
{
    return reinterpret_cast<struct hkpConstraintAtom *>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x30);
}
}   // namespace ns_hkpWheelFrictionConstraintAtom_next

// @f4 0x1419c8a40
namespace ns_hkpBallSocketConstraintAtom_numSolverResults {
// src: RTTI, NiColorInterpolator, virtual function slot 63.
int hkpBallSocketConstraintAtom_numSolverResults()
{
    return 3;
}
}   // namespace ns_hkpBallSocketConstraintAtom_numSolverResults
