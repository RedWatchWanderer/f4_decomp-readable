// Functions of Havok/physics/constraint/data/wheelfriction/hkpWheelFrictionConstraintData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141f77f60
namespace ns_hkpWheelFrictionConstraintData_isValid {
struct Object {
    uint8_t unk00[0xd8];
    void* unkD8;
};

bool* hkpWheelFrictionConstraintData_isValid(Object* object, bool* out)
{
    *out = object->unkD8 != 0;
    return out;
}
}   // namespace ns_hkpWheelFrictionConstraintData_isValid

// @f4 0x141f77f80
namespace ns_hkpWheelFrictionConstraintData_getType {
class hkpWheelFrictionConstraintData {
public:
    virtual int getType() const;
};

// src: PC_PDB_2019 0x141f77f80
int hkpWheelFrictionConstraintData::getType() const
{
    return 20;
}
}   // namespace ns_hkpWheelFrictionConstraintData_getType

// @f4 0x141f77f90
namespace ns_hkpWheelFrictionConstraintData_getRuntimeInfo {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

typedef unsigned char hkBool;

struct hkpWheelFrictionConstraintData;

class hkpConstraintData
{
public:
    struct RuntimeInfo
    {
        uint32_t unknown000;
        uint32_t unknown004;
    };
};

void hkpWheelFrictionConstraintData_getRuntimeInfo(const hkpWheelFrictionConstraintData* object, hkBool wantRuntime, hkpConstraintData::RuntimeInfo& infoOut)
{
    infoOut.unknown004 = 0;
    infoOut.unknown000 = (wantRuntime != 0);
}
}   // namespace ns_hkpWheelFrictionConstraintData_getRuntimeInfo

// @f4 0x141f77fb0
namespace ns_hkpWheelFrictionConstraintData_getConstraintInfo {
struct hkpWheelFrictionConstraintData;

struct hkpWheelFrictionConstraintData
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void hkpConstraintData_getConstraintInfoUtil(void*, int, void*);

void hkpWheelFrictionConstraintData_getConstraintInfo(hkpWheelFrictionConstraintData* apArg1, void* apArg2)
{
    hkpConstraintData_getConstraintInfoUtil(&apArg1->m20, 0xc0, apArg2);
}
}   // namespace ns_hkpWheelFrictionConstraintData_getConstraintInfo

// @f4 0x141f77fd0
namespace ns_hkpWheelFrictionConstraintData_setInWorldSpace {
struct hkVector4f {
    float x;
    float y;
    float z;
    float w;
};

struct hkpWheelFrictionConstraintData {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_userData;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    hkVector4f m_atoms_m_transforms_m_transformA;
    hkVector4f m_atoms_m_transforms_m_transformA_m_rotation_m_col1;
    hkVector4f m_atoms_m_transforms_m_transformA_m_rotation_m_col2;
    hkVector4f m_atoms_m_transforms_m_transformA_m_translation;
    hkVector4f m_atoms_m_transforms_m_transformB;
    hkVector4f m_atoms_m_transforms_m_transformB_m_rotation_m_col1;
    hkVector4f m_atoms_m_transforms_m_transformB_m_rotation_m_col2;
    hkVector4f m_atoms_m_transforms_m_transformB_m_translation;
    void setInWorldSpace(void* context1, void* context2, void* extra, const hkVector4f& a, const hkVector4f& b);
};

void hkVector4f_setRotatedInverseDir_hkMatrix3f(void* dest, void* context, const hkVector4f* value);
void hkVector4f_setTransformedInversePos_hkTransformf(void* dest, void* context, void* value);

void hkpWheelFrictionConstraintData::setInWorldSpace(void* context1, void* context2, void* extra, const hkVector4f& a, const hkVector4f& b)
{
    __m128 crossed;
    __m128 va = _mm_load_ps(&a.x);
    __m128 vb = _mm_load_ps(&b.x);
    __m128 other = _mm_shuffle_ps(va, va, 0xc9);
    other = _mm_mul_ps(other, vb);
    __m128 temp = _mm_shuffle_ps(vb, vb, 0xc9);
    temp = _mm_mul_ps(temp, va);
    temp = _mm_sub_ps(temp, other);
    crossed = _mm_shuffle_ps(temp, temp, 0xc9);

    hkVector4f_setRotatedInverseDir_hkMatrix3f(&m_atoms_m_transforms_m_transformA, context1, (const hkVector4f*)&crossed);
    hkVector4f_setRotatedInverseDir_hkMatrix3f(&m_atoms_m_transforms_m_transformA_m_rotation_m_col1, context1, &a);
    hkVector4f_setRotatedInverseDir_hkMatrix3f(&m_atoms_m_transforms_m_transformA_m_rotation_m_col2, context1, &b);
    hkVector4f_setTransformedInversePos_hkTransformf(&m_atoms_m_transforms_m_transformA_m_translation, context1, extra);
    hkVector4f_setRotatedInverseDir_hkMatrix3f(&m_atoms_m_transforms_m_transformB, context2, (const hkVector4f*)&crossed);
    hkVector4f_setRotatedInverseDir_hkMatrix3f(&m_atoms_m_transforms_m_transformB_m_rotation_m_col1, context2, &a);
    hkVector4f_setRotatedInverseDir_hkMatrix3f(&m_atoms_m_transforms_m_transformB_m_rotation_m_col2, context2, &b);
    hkVector4f_setTransformedInversePos_hkTransformf(&m_atoms_m_transforms_m_transformB_m_translation, context2, extra);
}
}   // namespace ns_hkpWheelFrictionConstraintData_setInWorldSpace
