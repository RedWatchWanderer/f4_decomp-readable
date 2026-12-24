// Functions of Havok/physics/constraint/data/prismatic/hkpPrismaticConstraintData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <stdint.h>
#include "havok_base.h"

// @f4 0x14192eff0
namespace ns_hkpPrismaticConstraintData_Atoms_ctor_hkFinishLoadedObjectFlag {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class hkFinishLoadedObjectFlag
{
public:
    uint32_t value;
};

class hkpPrismaticConstraintData
{
public:
    class Atoms
    {
    public:
        uint8_t unknown000[0x94];
        int16_t unknown094;
        int16_t unknown096;
    };
};

hkpPrismaticConstraintData::Atoms* hkpPrismaticConstraintData_Atoms_ctor_hkFinishLoadedObjectFlag(hkpPrismaticConstraintData::Atoms* object, hkFinishLoadedObjectFlag f)
{
    object->unknown094 = -1;
    object->unknown096 = -1;
    if (f.value != 0)
    {
        object->unknown094 = 0x50;
        object->unknown096 = 0x54;
    }
    return object;
}
}   // namespace ns_hkpPrismaticConstraintData_Atoms_ctor_hkFinishLoadedObjectFlag

// @f4 0x14192f020
#pragma push_macro("HK_FORCE_INLINE")
#pragma push_macro("HK_OFFSET_OF")
#pragma push_macro("HK_REAL_MAX")
namespace ns_hkpPrismaticConstraintData_ctor {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    // A new object holds one reference and has no size of its own until the heap gives one.  src: reasoned
    HK_FORCE_INLINE hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}
    long m_memSizeAndRefCount;
};

// Entries of Havok's vector constant table: the unit vectors along x, y and z.  src: reasoned (values read from the
// game's data; the symbol map has no names for them)
extern const __m128 g_vectorfConstants_29_m128_f32_0;
extern const __m128 g_vectorfConstants_30_m128_f32_0;
extern const __m128 g_vectorfConstants_31_m128_f32_0;

// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
struct hkVector4f {
    HK_FORCE_INLINE void setZero() { m_quad = _mm_setzero_ps(); }
    __m128 m_quad;
};
// A 3x3 matrix as three columns.  src: modding community (Buffout 4 PDB)
struct hkMatrix3f {
    HK_FORCE_INLINE void setIdentity()
    {
        m_col0.m_quad = g_vectorfConstants_29_m128_f32_0;
        m_col1.m_quad = g_vectorfConstants_30_m128_f32_0;
        m_col2.m_quad = g_vectorfConstants_31_m128_f32_0;
    }
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};
// A rotation matrix.  src: modding community (Buffout 4 PDB)
struct hkRotationf : public hkMatrix3f {
};
// A rotation and a translation.  src: modding community (Buffout 4 PDB)
struct hkTransformf {
    HK_FORCE_INLINE void setIdentity()
    {
        m_rotation.setIdentity();
        m_translation.setZero();
    }
    hkRotationf m_rotation;
    hkVector4f m_translation;
};
// Havok's one-byte boolean.  src: modding community (Buffout 4 PDB)
class hkBool {
public:
    HK_FORCE_INLINE hkBool() {}
    HK_FORCE_INLINE hkBool(bool b) { m_bool = static_cast<char>(b); }
    HK_FORCE_INLINE hkBool& operator=(bool e) { m_bool = static_cast<char>(e); return *this; }
    char m_bool;
};
class hkpConstraintMotor;

// The byte offset of a member, computed as Havok does.  src: modding community (Havok headers)
#define HK_OFFSET_OF(CLASS, MEMBER) int(reinterpret_cast<unsigned __int64>(&(reinterpret_cast<CLASS*>(16)->MEMBER)) - 16)

// Havok's enum stored in a smaller integer.  src: modding community (Havok headers)
template <typename ENUM, typename STORAGE>
class hkEnum {
public:
    HK_FORCE_INLINE hkEnum(ENUM e) : m_storage(static_cast<STORAGE>(e)) {}
    STORAGE m_storage;
};
class hkpConstraintMotor;

// The impulse and the position error of one solver row.  src: modding community (Havok headers)
class hkpSolverResults {
public:
    float m_impulseApplied;    // +00
    float m_internalSolverData;    // +04
};

// The byte offset of a member, computed as Havok does.  src: modding community (Havok headers)
#define HK_OFFSET_OF(CLASS, MEMBER) int(reinterpret_cast<unsigned __int64>(&(reinterpret_cast<CLASS*>(16)->MEMBER)) - 16)

// The largest float value Havok uses as "no limit".  src: modding community (Havok headers)
#define HK_REAL_MAX 3.40282e+38f

// The constraint atoms used here.  src: modding community (Havok headers); offsets src: reasoned (from the stores)
struct hkpConstraintAtom {
    // src: modding community (Havok headers)
    enum AtomType {
        TYPE_SET_LOCAL_TRANSFORMS = 2,
        TYPE_LIN = 7,
        TYPE_LIN_LIMIT = 9,
        TYPE_LIN_FRICTION = 10,
        TYPE_LIN_MOTOR = 11,
        TYPE_ANG = 13
    };
    HK_FORCE_INLINE hkpConstraintAtom(AtomType type) : m_type(type) {}
    hkEnum<AtomType, unsigned short> m_type;
};
struct __declspec(align(16)) hkpSetLocalTransformsConstraintAtom : public hkpConstraintAtom {
    HK_FORCE_INLINE hkpSetLocalTransformsConstraintAtom() : hkpConstraintAtom(TYPE_SET_LOCAL_TRANSFORMS) {}
    hkTransformf m_transformA;       // +10
    hkTransformf m_transformB;       // +50
};
struct hkpLinMotorConstraintAtom : public hkpConstraintAtom {
    HK_FORCE_INLINE hkpLinMotorConstraintAtom() : hkpConstraintAtom(TYPE_LIN_MOTOR), m_isEnabled(true),
        m_initializedOffset(-1), m_previousTargetPositionOffset(-1) {}
    hkBool m_isEnabled;                       // +02
    unsigned char m_motorAxis;                // +03
    short m_initializedOffset;                // +04
    short m_previousTargetPositionOffset;     // +06
    float m_targetPosition;                   // +08
    hkpConstraintMotor* m_motor;              // +10
};
struct hkpLinFrictionConstraintAtom : public hkpConstraintAtom {
    HK_FORCE_INLINE hkpLinFrictionConstraintAtom() : hkpConstraintAtom(TYPE_LIN_FRICTION), m_isEnabled(true) {}
    hkBool m_isEnabled;              // +02
    unsigned char m_frictionAxis;    // +03
    float m_maxFrictionForce;        // +04
    unsigned char m_padding[8];      // +08
};
struct hkpAngConstraintAtom : public hkpConstraintAtom {
    HK_FORCE_INLINE hkpAngConstraintAtom() : hkpConstraintAtom(TYPE_ANG) {}
    unsigned char m_firstConstrainedAxis;   // +02
    unsigned char m_numConstrainedAxes;     // +03
    unsigned char m_padding[12];            // +04
};
struct hkpLinConstraintAtom : public hkpConstraintAtom {
    HK_FORCE_INLINE hkpLinConstraintAtom() : hkpConstraintAtom(TYPE_LIN) {}
    unsigned char m_axisIndex;       // +02
    unsigned char m_padding[13];     // +03
};
struct hkpLinLimitConstraintAtom : public hkpConstraintAtom {
    HK_FORCE_INLINE hkpLinLimitConstraintAtom() : hkpConstraintAtom(TYPE_LIN_LIMIT) {}
    unsigned char m_axisIndex;       // +02
    float m_min;                     // +04
    float m_max;                     // +08
    unsigned char m_padding[4];      // +0C
};

// The base of constraint data.  src: modding community (Buffout 4 PDB)
class hkpConstraintData : public hkReferencedObject {
public:
    HK_FORCE_INLINE hkpConstraintData() : m_userData(0) {}
    unsigned __int64 m_userData;    // +10
};

// A slider: one free linear axis, with a limit, friction and an optional motor.  src: PC_PDB_2019 (class name)
class hkpPrismaticConstraintData : public hkpConstraintData {
public:
    // The block of solver state kept for each constraint instance.  src: modding community (Havok headers);
    // offsets src: reasoned (from the stores)
    struct Runtime {
        hkpSolverResults m_solverResults[10];    // +00
        unsigned char m_initialized;             // +50
        float m_previousTargetPosition;          // +54
    };

    // The atoms of the slider, in solver order.  src: PC_PDB_2019 (struct name); members src: modding community
    // (Havok headers)
    struct __declspec(align(16)) Atoms {
        hkpSetLocalTransformsConstraintAtom m_transforms;   // +00
        hkpLinMotorConstraintAtom m_motor;                  // +90
        hkpLinFrictionConstraintAtom m_friction;            // +A8
        hkpAngConstraintAtom m_ang;                         // +B8
        hkpLinConstraintAtom m_lin0;                        // +C8
        hkpLinConstraintAtom m_lin1;                        // +D8
        hkpLinLimitConstraintAtom m_linLimit;               // +E8
    };

    hkpPrismaticConstraintData();

    Atoms m_atoms;    // +20
};

// Sets the default slider along x: no limit, no friction, motor off, identity frames.
// src: PC_PDB_2019 0x14192f020
hkpPrismaticConstraintData::hkpPrismaticConstraintData()
{
    m_atoms.m_transforms.m_transformA.setIdentity();
    m_atoms.m_transforms.m_transformB.setIdentity();
    m_atoms.m_linLimit.m_min = -HK_REAL_MAX;
    m_atoms.m_linLimit.m_max = HK_REAL_MAX;
    m_atoms.m_linLimit.m_axisIndex = 0;
    m_atoms.m_friction.m_maxFrictionForce = 0.0f;
    m_atoms.m_friction.m_frictionAxis = 0;
    m_atoms.m_motor.m_isEnabled = false;
    m_atoms.m_motor.m_motorAxis = 0;
    m_atoms.m_motor.m_initializedOffset = HK_OFFSET_OF(Runtime, m_initialized);
    m_atoms.m_motor.m_previousTargetPositionOffset = HK_OFFSET_OF(Runtime, m_previousTargetPosition);
    m_atoms.m_motor.m_targetPosition = 0.0f;
    m_atoms.m_motor.m_motor = 0;
    m_atoms.m_ang.m_firstConstrainedAxis = 0;
    m_atoms.m_ang.m_numConstrainedAxes = 3;
    m_atoms.m_lin0.m_axisIndex = 1;
    m_atoms.m_lin1.m_axisIndex = 2;
}
}   // namespace ns_hkpPrismaticConstraintData_ctor
#pragma pop_macro("HK_FORCE_INLINE")
#pragma pop_macro("HK_OFFSET_OF")
#pragma pop_macro("HK_REAL_MAX")

// @f4 0x14192f170
namespace ns_hkpPrismaticConstraintData_dtor {
struct Object;

struct Object
{
    void* m0;
    uint8_t pad8[0xb8];
    void* mc0;
};

extern unsigned char hkBaseObject_vftable[];
extern unsigned char hkpPrismaticConstraintData_vftable[];
void hkpPrismaticConstraintData_dtor(void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8;
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void hkpPrismaticConstraintData_dtor(Object* apArg1)
{
    apArg1->m0 = hkpPrismaticConstraintData_vftable;
    if (apArg1->mc0 != 0)
    {
        HkRemoveReference(apArg1->mc0);
    }
    apArg1->m0 = hkBaseObject_vftable;
}
}   // namespace ns_hkpPrismaticConstraintData_dtor

// @f4 0x14192f1f0
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkpPrismaticConstraintData_setInWorldSpace {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

class hkpConstraintData : public hkReferencedObject {
    hkUlong m_userData;
};

class hkpPrismaticConstraintData : public hkpConstraintData {
    struct Atoms {
        struct Transforms {
            unsigned short m_type;
            hkTransformf m_transformA, m_transformB;
        } m_transforms;
    } m_atoms;
public:
    void setInWorldSpace(const hkTransformf&, const hkTransformf&, const hkVector4f&, const hkVector4f&);
};

// src: PC_PDB_2019 0x14192f1f0
void hkpPrismaticConstraintData::setInWorldSpace(const hkTransformf& bodyATransform,
    const hkTransformf& bodyBTransform, const hkVector4f& pivot, const hkVector4f& axis) {
    hkVector4f basis[3];
    basis[0] = axis;
    basis[0].normalize<3>();
    hkVector4Util::calculatePerpendicularVector(basis[0], basis[1]);
    basis[1].normalize<3>();
    basis[2].setCross(basis[0], basis[1]);

    hkVector4Util::rotateInversePoints(bodyATransform.getRotation(), &basis[0], 3, &m_atoms.m_transforms.m_transformA.getColumn(0));
    hkVector4Util::rotateInversePoints(bodyBTransform.getRotation(), &basis[0], 3, &m_atoms.m_transforms.m_transformB.getColumn(0));
    m_atoms.m_transforms.m_transformA.getTranslation().setTransformedInversePos(bodyATransform, pivot);
    m_atoms.m_transforms.m_transformB.getTranslation().setTransformedInversePos(bodyBTransform, pivot);
}
}   // namespace ns_hkpPrismaticConstraintData_setInWorldSpace
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14192f490
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkpPrismaticConstraintData_setInBodySpace {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#undef hkSse_floatThree
#undef hkSse_floatHalf

struct Prismatic
{
    char pad[0x30];
    __m128 axisA;        // 0x30
    __m128 axisAPerp;    // 0x40
    __m128 binormalA;    // 0x50
    __m128 pivotA;       // 0x60
    __m128 axisB;        // 0x70
    __m128 axisBPerp;    // 0x80
    __m128 binormalB;    // 0x90
    __m128 pivotB;       // 0xa0
};

static __forceinline void normalize3(__m128& v)
{
    const __m128 x = v;
    const __m128 sq = _mm_mul_ps(x, x);
    __m128 s = _mm_add_ps(_mm_shuffle_ps(sq, sq, 0x55), _mm_shuffle_ps(sq, sq, 0x00));
    s = _mm_add_ps(s, _mm_shuffle_ps(sq, sq, 0xaa));
    const __m128 inv = hkMath::quadReciprocalSquareRoot(s);
    const __m128 zm = _mm_cmple_ps(s, _mm_setzero_ps());
    v = _mm_mul_ps(x, _mm_andnot_ps(zm, inv));
}

static __forceinline __m128 perpendicular(__m128 axis, __m128 perp)
{
    __m128 c = _mm_mul_ps(_mm_shuffle_ps(perp, perp, 0xc9), axis);
    c = _mm_sub_ps(c, _mm_mul_ps(_mm_shuffle_ps(axis, axis, 0xc9), perp));
    return _mm_shuffle_ps(c, c, 0xc9);
}

// src: PC_PDB_2019 0x14192f490
void hkpPrismaticConstraintData_setInBodySpace(Prismatic* self, const __m128* pivotA, const __m128* pivotB,
                   const __m128* axisA, const __m128* axisB,
                   const __m128* axisAPerp, const __m128* axisBPerp)
{
    self->pivotA = *pivotA;
    self->pivotB = *pivotB;
    self->axisA = *axisA;
    normalize3(self->axisA);
    self->axisAPerp = *axisAPerp;
    normalize3(self->axisAPerp);
    self->binormalA = perpendicular(self->axisA, self->axisAPerp);
    self->axisB = *axisB;
    normalize3(self->axisB);
    self->axisBPerp = *axisBPerp;
    normalize3(self->axisBPerp);
    self->binormalB = perpendicular(self->axisB, self->axisBPerp);
}
}   // namespace ns_hkpPrismaticConstraintData_setInBodySpace
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14192f670
namespace ns_hkpPrismaticConstraintData_setMotor {
struct Object;

struct Object
{
    uint8_t pad0[0xc0];
    void* mc0; // +0xc0
};

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void hkpPrismaticConstraintData_setMotor(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        HkAddReference(apArg2);
    }
    if (apArg1->mc0 != 0)
    {
        HkRemoveReference(apArg1->mc0);
    }
    apArg1->mc0 = apArg2;
}
}   // namespace ns_hkpPrismaticConstraintData_setMotor

// @f4 0x14192f740
namespace ns_hkpPrismaticConstraintData_getType {
struct Obj
{
    int hkpPrismaticConstraintData_getType();
};

int Obj::hkpPrismaticConstraintData_getType()
{
    return 6;
}
}   // namespace ns_hkpPrismaticConstraintData_getType

// @f4 0x14192f750
namespace ns_hkpPrismaticConstraintData_isValid {
struct hkBool
{
    char m_bool;
    hkBool(bool b) : m_bool(b) {}
};

struct hkRotationf
{
    bool isOrthonormal(float epsilon) const;
    float m_col[12];
};

extern const float real_3727c5ac;

class hkpConstraintData
{
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02();
    virtual void Slot03(); virtual void Slot04(); virtual void Slot05();
    virtual hkBool isValid() const;
    char pad08[0x20 - 8];
};

class hkpPrismaticConstraintData : public hkpConstraintData
{
public:
    virtual hkBool isValid() const;

    char pad20[0x10];
    hkRotationf m_transformA;       // 0x30
    char pad60[0x10];
    hkRotationf m_transformB;       // 0x70
    char padA0[0x10c - 0xa0];
    float m_minLimit;               // 0x10c
    float m_maxLimit;               // 0x110
};

// src: PC_PDB_2019 0x14192f750
hkBool hkpPrismaticConstraintData::isValid() const
{
    return hkBool(m_transformA.isOrthonormal(real_3727c5ac)
               && m_transformB.isOrthonormal(real_3727c5ac)
               && m_maxLimit >= m_minLimit);
}
}   // namespace ns_hkpPrismaticConstraintData_isValid

// @f4 0x14192f7d0
namespace ns_hkpPrismaticConstraintData_getConstraintInfo {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void hkpConstraintData_getConstraintInfoUtil(void*, int, void*);

void hkpPrismaticConstraintData_getConstraintInfo(Object* apArg1, void* apArg2)
{
    hkpConstraintData_getConstraintInfoUtil(&apArg1->m20, 0xf8, apArg2);
}
}   // namespace ns_hkpPrismaticConstraintData_getConstraintInfo

// @f4 0x14192f7f0
namespace ns_hkpPrismaticConstraintData_getRuntimeInfo {
struct Object;

struct Object
{
    int m0; // +0x0
    int m4; // +0x4
};


void hkpPrismaticConstraintData_getRuntimeInfo(void* apArg1, void* apArg2, Object* apArg3)
{
    apArg3->m4 = 0xa;
    apArg3->m0 = 0x58;
}
}   // namespace ns_hkpPrismaticConstraintData_getRuntimeInfo

// @f4 0x14192f800
namespace ns_hkpPrismaticConstraintData_Atoms_ctor {
struct SlotRecord {
	uint16_t kind;
	char gap0[0x8E];
	uint16_t slotA;
	bool flagA;
	int16_t slotB;
	int16_t slotC;
	char gap1[0x10];
	uint16_t slotD;
	bool flagD;
	char gap2[0xD];
	uint16_t slotE;
	char gap3[0xE];
	uint16_t slotF;
	char gap4[0xE];
	uint16_t slotG;
	char gap5[0xE];
	uint16_t slotH;
};

// src: reasoned name
SlotRecord* hkpPrismaticConstraintData_Atoms_ctor(SlotRecord* self)
{
	self->kind = 2;
	bool* flags = &self->flagA;
	uint16_t* ids = &self->slotA;

	ids[0] = 11;
	*flags = 1;
	int16_t none = -1;
	self->slotB = none;
	self->slotC = none;
	self->slotD = 10;
	flags[0x18] = 1;
	self->slotE = 13;
	self->slotF = 7;
	self->slotG = 7;
	self->slotH = 9;
	return self;
}
}   // namespace ns_hkpPrismaticConstraintData_Atoms_ctor

// @f4 0x14192f870
namespace ns_hkpAngConstraintAtom_ctor_hkFinishLoadedObjectFlag {
// src: PC_PDB_2019 0x14192f870  hkpLinConstraintAtom::hkpLinConstraintAtom(hkFinishLoadedObjectFlag f)
struct hkpAngConstraintAtom_ctor_hkFinishLoadedObjectFlag
{
    hkpAngConstraintAtom_ctor_hkFinishLoadedObjectFlag();
};

hkpAngConstraintAtom_ctor_hkFinishLoadedObjectFlag::hkpAngConstraintAtom_ctor_hkFinishLoadedObjectFlag()
{
}
}   // namespace ns_hkpAngConstraintAtom_ctor_hkFinishLoadedObjectFlag

// @f4 0x14192f880
namespace ns_hkpAngConstraintAtom_ctor_hkpPrismaticConstraintData {
struct Object;

struct Object
{
    unsigned short m0; // +0x0
};


Object* hkpAngConstraintAtom_ctor_hkpPrismaticConstraintData(Object* apArg1)
{
    apArg1->m0 = 0xd;
    return apArg1;
}
}   // namespace ns_hkpAngConstraintAtom_ctor_hkpPrismaticConstraintData

// @f4 0x14192f890
namespace ns_hkpLinConstraintAtom_ctor_hkFinishLoadedObjectFlag {
// src: PC_PDB_2019 0x14192f890  hkpLinLimitConstraintAtom::hkpLinLimitConstraintAtom(hkFinishLoadedObjectFlag f)
struct hkpLinConstraintAtom_ctor_hkFinishLoadedObjectFlag
{
    hkpLinConstraintAtom_ctor_hkFinishLoadedObjectFlag();
};

hkpLinConstraintAtom_ctor_hkFinishLoadedObjectFlag::hkpLinConstraintAtom_ctor_hkFinishLoadedObjectFlag()
{
}
}   // namespace ns_hkpLinConstraintAtom_ctor_hkFinishLoadedObjectFlag

// @f4 0x14192f8a0
namespace ns_hkpLinFrictionConstraintAtom_ctor_hkFinishLoadedObjectFlag {
// src: PC_PDB_2019 0x14192f8a0  hkpLinConstraintAtom::hkpLinConstraintAtom(hkFinishLoadedObjectFlag f)
struct hkpLinFrictionConstraintAtom_ctor_hkFinishLoadedObjectFlag
{
    hkpLinFrictionConstraintAtom_ctor_hkFinishLoadedObjectFlag();
};

hkpLinFrictionConstraintAtom_ctor_hkFinishLoadedObjectFlag::hkpLinFrictionConstraintAtom_ctor_hkFinishLoadedObjectFlag()
{
}
}   // namespace ns_hkpLinFrictionConstraintAtom_ctor_hkFinishLoadedObjectFlag

// @f4 0x14192f8b0
namespace ns_hkpLinFrictionConstraintAtom_ctor_hkpPrismaticConstraintData {
// addr: 0x14192f8b0
// src: reasoned

struct Record
{
    unsigned short m_value;  // 0x00
    unsigned char m_flag;    // 0x02
};

Record* hkpLinFrictionConstraintAtom_ctor_hkpPrismaticConstraintData(Record* self)
{
    unsigned short& value = self->m_value;
    unsigned char& flag = self->m_flag;
    value = 10;
    flag = 1;
    return self;
}
}   // namespace ns_hkpLinFrictionConstraintAtom_ctor_hkpPrismaticConstraintData

// @f4 0x14192f8c0
namespace ns_hkpLinLimitConstraintAtom_ctor_hkFinishLoadedObjectFlag {
// src: PC_PDB_2019 0x14192f8c0
struct hkpLinLimitConstraintAtom_ctor_hkFinishLoadedObjectFlag
{
    hkpLinLimitConstraintAtom_ctor_hkFinishLoadedObjectFlag();
};

hkpLinLimitConstraintAtom_ctor_hkFinishLoadedObjectFlag::hkpLinLimitConstraintAtom_ctor_hkFinishLoadedObjectFlag()
{
}
}   // namespace ns_hkpLinLimitConstraintAtom_ctor_hkFinishLoadedObjectFlag

// @f4 0x14192f8d0
namespace ns_hkpLinMotorConstraintAtom_ctor_hkFinishLoadedObjectFlag {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkFinishLoadedObjectFlag
{
};

struct hkpLinMotorConstraintAtom
{
    uint8_t unknown000[0x2];
    uint8_t m_isEnabled;
    uint8_t m_motorAxis;
    int16_t m_initializedOffset;
    int16_t m_previousTargetPositionOffset;
    float m_targetPosition;
    void* m_motor;
};

hkpLinMotorConstraintAtom* hkpLinMotorConstraintAtom_ctor(hkpLinMotorConstraintAtom* const object, hkFinishLoadedObjectFlag f)
{
    object->m_initializedOffset = -1;
    object->m_previousTargetPositionOffset = -1;
    return object;
}
}   // namespace ns_hkpLinMotorConstraintAtom_ctor_hkFinishLoadedObjectFlag

// @f4 0x14192f8e0
namespace ns_hkpLinMotorConstraintAtom_ctor_hkpPrismaticConstraintData {
class hkBool
{
public:
    hkBool() : m_bool(false) {}
    hkBool(bool b) : m_bool(b) {}
    hkBool& operator=(bool b)
    {
        m_bool = b;
        return *this;
    }

private:
    bool m_bool;
};

class hkpConstraintAtom
{
public:
    hkpConstraintAtom(uint16_t type) : m_type(type) {}

    uint16_t m_type;  // 0x00
};

class hkpLinMotorConstraintAtom : public hkpConstraintAtom
{
public:
    hkpLinMotorConstraintAtom();

    hkBool        m_isEnabled;                     // 0x02
    unsigned char m_motorAxis;                     // 0x03
    short         m_initializedOffset;             // 0x04
    short         m_previousTargetPositionOffset;  // 0x06
    float         m_targetPosition;                // 0x08
    void*         m_motor;                         // 0x10
};

hkpLinMotorConstraintAtom::hkpLinMotorConstraintAtom()
    : hkpConstraintAtom(11)
{
    m_isEnabled = true;
    m_initializedOffset = -1;
    m_previousTargetPositionOffset = -1;
}
}   // namespace ns_hkpLinMotorConstraintAtom_ctor_hkpPrismaticConstraintData

// @f4 0x14192f900
namespace ns_hkpPrismaticConstraintData_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkpPrismaticConstraintData_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkpPrismaticConstraintData_operator_delete

// @f4 0x14192f950
namespace ns_hkpPrismaticConstraintData_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkpPrismaticConstraintData_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkpPrismaticConstraintData_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x120 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkpPrismaticConstraintData_scalar_deleting_dtor
