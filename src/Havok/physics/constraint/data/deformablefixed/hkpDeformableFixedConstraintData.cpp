// Functions of Havok/physics/constraint/data/deformablefixed/hkpDeformableFixedConstraintData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <new>

// @f4 0x14192baa0
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkpDeformableFixedConstraintData_ctor_void {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class RefCountBase_b2de {
public:
    virtual ~RefCountBase_b2de();
    // A new object holds one reference and has no size of its own until the heap gives one.  src: reasoned
    HK_FORCE_INLINE RefCountBase_b2de() : m_memSizeAndRefCount(0xffff0001) {}
    long m_memSizeAndRefCount;
};

// Entries of Havok's vector constant table: the unit vectors along x, y and z.  src: reasoned (values read from the
// game's data; the symbol map has no names for them)
extern const __m128 g_vectorfConstants_29_m128_f32_0;
extern const __m128 g_vectorfConstants_30_m128_f32_0;
extern const __m128 g_vectorfConstants_31_m128_f32_0;
// Entries of Havok's vector constant table: the identity quaternion and four copies of the largest real.
// src: reasoned (values read from the game's data; the symbol map has no names for them)
extern const __m128 g_vectorfConstants_32_m128_f32_0;
extern const __m128 g_vectorfConstants_33_m128_f32_0;

// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
struct SimdFloat_b2de {
    __m128 m_real;
};
struct Vec4_b2de {
    HK_FORCE_INLINE void setZero() { m_quad = _mm_setzero_ps(); }
    HK_FORCE_INLINE void operator=(const Vec4_b2de& v) { m_quad = v.m_quad; }
    HK_FORCE_INLINE SimdFloat_b2de getW() const { SimdFloat_b2de r; r.m_real = _mm_shuffle_ps(m_quad, m_quad, 0xff); return r; }
    HK_FORCE_INLINE void setW(const SimdFloat_b2de& w)
    {
        m_quad = _mm_shuffle_ps(m_quad, _mm_unpackhi_ps(m_quad, w.m_real), _MM_SHUFFLE(3, 0, 1, 0));
    }
    __m128 m_quad;
};
// A 3x3 matrix as three columns.  src: modding community (Buffout 4 PDB)
struct Mat3_b2de {
    HK_FORCE_INLINE void setIdentity()
    {
        Mat3_b2de* __restrict d = this;
        d->m_col0.m_quad = g_vectorfConstants_29_m128_f32_0;
        d->m_col1.m_quad = g_vectorfConstants_30_m128_f32_0;
        d->m_col2.m_quad = g_vectorfConstants_31_m128_f32_0;
    }
    Vec4_b2de m_col0;
    Vec4_b2de m_col1;
    Vec4_b2de m_col2;
};
// A quaternion as one vector.  src: modding community (Buffout 4 PDB)
struct Quat_b2de {
    HK_FORCE_INLINE void setIdentity() { m_vec.m_quad = g_vectorfConstants_32_m128_f32_0; }
    Vec4_b2de m_vec;
};
// A symmetric 3x3 matrix: its diagonal and its three off-diagonal values.  src: modding community (Buffout 4 PDB)
struct SymMat3_b2de {
    Vec4_b2de m_diag;
    Vec4_b2de m_offDiag;
};
// A rotation matrix.  src: modding community (Buffout 4 PDB)
struct Rot3_b2de : public Mat3_b2de {
};
// A rotation and a translation.  src: modding community (Buffout 4 PDB)
struct Transform_b2de {
    HK_FORCE_INLINE void setIdentity()
    {
        m_rotation.setIdentity();
        m_translation.setZero();
    }
    Rot3_b2de m_rotation;
    Vec4_b2de m_translation;
};
// Havok's one-byte boolean.  src: modding community (Buffout 4 PDB)
class SmallBool_b2de {
public:
    HK_FORCE_INLINE SmallBool_b2de() {}
    HK_FORCE_INLINE SmallBool_b2de(bool b) { m_bool = static_cast<char>(b); }
    HK_FORCE_INLINE SmallBool_b2de& operator=(bool e) { m_bool = static_cast<char>(e); return *this; }
    char m_bool;
};
// Havok's enum stored in a smaller integer.  src: modding community (Havok headers)
template <typename ENUM, typename STORAGE>
class SmallEnum_b2de {
public:
    HK_FORCE_INLINE SmallEnum_b2de(ENUM e) : m_storage(static_cast<STORAGE>(e)) {}
    STORAGE m_storage;
};

// The constraint atoms used here.  src: modding community (Havok headers); offsets src: reasoned (from the stores)
struct AtomBase_b2de {
    // src: modding community (Havok headers)
    enum AtomType {
        TYPE_SET_LOCAL_TRANSFORMS = 2,
        TYPE_DEFORMABLE_3D_LIN = 25,
        TYPE_DEFORMABLE_3D_ANG = 26
    };
    HK_FORCE_INLINE AtomBase_b2de(AtomType type) : m_type(type) {}
    SmallEnum_b2de<AtomType, unsigned short> m_type;
};
struct __declspec(align(16)) SetLocalTransformsAtom_b2de : public AtomBase_b2de {
    HK_FORCE_INLINE SetLocalTransformsAtom_b2de() : AtomBase_b2de(TYPE_SET_LOCAL_TRANSFORMS) {}
    Transform_b2de m_transformA;       // +10
    Transform_b2de m_transformB;       // +50
};
struct __declspec(align(16)) DeformableLinAtom_b2de : public AtomBase_b2de {
    HK_FORCE_INLINE DeformableLinAtom_b2de() : AtomBase_b2de(TYPE_DEFORMABLE_3D_LIN) { m_offset.setZero(); }
    Vec4_b2de m_offset;                       // +10
    SymMat3_b2de m_yieldStrength;       // +20
    SymMat3_b2de m_ultimateStrength;    // +40
};
struct __declspec(align(16)) DeformableAngAtom_b2de : public AtomBase_b2de {
    HK_FORCE_INLINE DeformableAngAtom_b2de() : AtomBase_b2de(TYPE_DEFORMABLE_3D_ANG) { m_offset.setIdentity(); }
    Quat_b2de m_offset;                    // +10
    SymMat3_b2de m_yieldStrength;       // +20
    SymMat3_b2de m_ultimateStrength;    // +40
};

// The base of constraint data.  src: modding community (Buffout 4 PDB)
class ConstraintDataBase_b2de : public RefCountBase_b2de {
public:
    HK_FORCE_INLINE ConstraintDataBase_b2de() : m_userData(0) {}
    unsigned __int64 m_userData;    // +10
};

// A fixed constraint that bends and breaks under load.  src: PC_PDB_2019 (class name)
class hkpDeformableFixedConstraintData : public ConstraintDataBase_b2de {
public:
    // The atoms, in solver order.  src: PC_PDB_2019 (struct name); members src: modding community (Havok headers)
    struct __declspec(align(16)) Atoms {
        SetLocalTransformsAtom_b2de m_transforms;   // +00
        DeformableLinAtom_b2de m_lin;               // +90
        DeformableAngAtom_b2de m_ang;               // +F0
    };

    hkpDeformableFixedConstraintData();

    Atoms m_atoms;    // +20
};

// Sets identity frames, no offsets and strengths too large to ever yield.
// src: PC_PDB_2019 0x14192baa0
hkpDeformableFixedConstraintData::hkpDeformableFixedConstraintData()
{
    m_atoms.m_transforms.m_transformA.setIdentity();
    m_atoms.m_transforms.m_transformB.setIdentity();

    SymMat3_b2de maxStrength;
    maxStrength.m_diag.m_quad = g_vectorfConstants_33_m128_f32_0;
    maxStrength.m_offDiag.setZero();
    m_atoms.m_lin.m_yieldStrength = maxStrength;
    m_atoms.m_lin.m_ultimateStrength = maxStrength;
    Vec4_b2de& angDiag = m_atoms.m_ang.m_yieldStrength.m_diag;
    const SimdFloat_b2de angW = angDiag.getW();
    m_atoms.m_ang.m_yieldStrength = maxStrength;
    angDiag.setW(angW);
    m_atoms.m_ang.m_ultimateStrength = maxStrength;
}
}   // namespace ns_hkpDeformableFixedConstraintData_ctor_void
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x14192bbb0
namespace ns_hkpDeformableFixedConstraintData_setInBodySpace {
struct Matrix
{
    __m128 unk00;
    __m128 unk10;
    __m128 unk20;
    __m128 unk30;
};

struct Transform
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Matrix unk30;
    Matrix unk70;
};

void hkpDeformableFixedConstraintData_setInBodySpace(Transform* transform, const Matrix* first, const Matrix* second)
{
    transform->unk30 = *first;
    transform->unk70 = *second;
}
}   // namespace ns_hkpDeformableFixedConstraintData_setInBodySpace

// @f4 0x14192bc10
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkpDeformableFixedConstraintData_setInWorldSpace {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
// src: PC_PDB_2019 0x14192bc10

class hkpDeformableFixedConstraintData
{
public:
    void setInWorldSpace(const hkTransformf& bodyATransform, const hkTransformf& bodyBTransform, const hkTransformf& pivotA, const hkTransformf& pivotB);

    char m_pad0[0x30];
    hkTransformf m_transformA;     // 0x30
    hkTransformf m_transformB;     // 0x70
    char m_pad1[0x10];
    hkVector4f m_linOffset;       // 0xc0
    char m_pad2[0x50];
    hkQuaternionf m_angOffset;     // 0x120
};

__forceinline void SetMulInverseMul(hkTransformf& t, const hkTransformf& a, const hkTransformf& b) { t._setMulInverseMul(a, b); }
void hkpDeformableFixedConstraintData::setInWorldSpace(const hkTransformf& bodyATransform, const hkTransformf& bodyBTransform, const hkTransformf& pivotA, const hkTransformf& pivotB)
{
    const hkTransformf& pA = pivotA;
    SetMulInverseMul(m_transformA, bodyATransform, pA);
    hkTransformf& tB = m_transformB; tB._setMulInverseMul(bodyBTransform, pivotB);
    hkVector4f d = pivotB.getTranslation(); d.sub(pivotA.getTranslation());
    hkVector4f l; l._setRotatedInverseDir(bodyATransform.getRotation(), d);
    hkRotationf relRotAB;
    relRotAB.setMulInverseMul(pivotA.getRotation(), pivotB.getRotation());
    hkQuaternionf q; q.setAndNormalize(relRotAB);
    m_linOffset.setXYZ_W(l, m_linOffset.getComponent<3>());
    m_angOffset = q;
}
}   // namespace ns_hkpDeformableFixedConstraintData_setInWorldSpace
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14192c020
namespace ns_hkpDeformableFixedConstraintData_getType {
struct Obj
{
    int hkpDeformableFixedConstraintData_getType();
};

int Obj::hkpDeformableFixedConstraintData_getType()
{
    return 0x18;
}
}   // namespace ns_hkpDeformableFixedConstraintData_getType

// @f4 0x14192c030
namespace ns_hkpDeformableFixedConstraintData_isValid {
class hkBool
{
public:
    hkBool() : m_bool(0) {}
    hkBool(char b) : m_bool(b) {}
    hkBool(const hkBool& other) : m_bool(other.m_bool) {}
    hkBool& operator=(const hkBool& other) { m_bool = other.m_bool; return *this; }

    char m_bool;
};

class hkpDeformableFixedConstraintData
{
public:
    virtual hkBool isValid() const;
};

// src: PC_PDB_2019 0x14192c030
hkBool hkpDeformableFixedConstraintData::isValid() const
{
    return hkBool(1);
}
}   // namespace ns_hkpDeformableFixedConstraintData_isValid

// @f4 0x14192c040
namespace ns_hkpDeformableFixedConstraintData_getConstraintInfo {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void hkpConstraintData_getConstraintInfoUtil(void*, int, void*);

void hkpDeformableFixedConstraintData_getConstraintInfo(Object* apArg1, void* apArg2)
{
    hkpConstraintData_getConstraintInfoUtil(&apArg1->m20, 0x150, apArg2);
}
}   // namespace ns_hkpDeformableFixedConstraintData_getConstraintInfo

// @f4 0x14192c060
namespace ns_hkpDeformableFixedConstraintData_getRuntimeInfo {
struct Result
{
    uint32_t unk00;
    uint32_t unk04;
};

void hkpDeformableFixedConstraintData_getRuntimeInfo(void* unused, uint8_t flag, Result* result)
{
    if (flag)
    {
        result->unk04 = 6;
        result->unk00 = 0x30;
    }
    else
    {
        result->unk00 = 0;
        result->unk04 = 0;
    }
}
}   // namespace ns_hkpDeformableFixedConstraintData_getRuntimeInfo

// @f4 0x14192c080
namespace ns_hkpDeformableFixedConstraintData_Atoms_ctor {
struct InitObject
{
    uint16_t unk00;
    uint8_t unk02[0x8e];
    uint16_t unk90;
    uint8_t unk92[0xe];
    __m128 unka0;
    uint8_t unkb0[0x40];
    uint16_t unkf0;
    uint8_t unkf2[0xe];
    __m128 unk100;
};

extern __m128 g_vectorfConstants_32_m128_f32_0;

InitObject* hkpDeformableFixedConstraintData_Atoms_ctor(InitObject* object)
{
    object->unk00 = 2;
    object->unk90 = 0x19;
    object->unka0 = _mm_setzero_ps();
    object->unkf0 = 0x1a;
    object->unk100 = g_vectorfConstants_32_m128_f32_0;
    return object;
}
}   // namespace ns_hkpDeformableFixedConstraintData_Atoms_ctor

// @f4 0x14192c0c0
namespace ns_hkpDeformableAngConstraintAtom_ctor {
// src: PC_PDB_2019 0x14192c0c0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

extern __m128 g_vectorfConstants_32_m128_f32_0;

class hkpDeformableAngConstraintAtom
{
public:
    hkpDeformableAngConstraintAtom();

    uint16_t unk00;   // 00
    uint8_t pad02[0xe];
    struct { __m128 unk00; } m_offset;   // 10 hkQuaternionf
    uint8_t m_yieldStrengthDiag[0x10];   // 20 hkVector4f
    uint8_t m_yieldStrengthOffDiag[0x10];   // 30 hkVector4f
    uint8_t m_ultimateStrengthDiag[0x10];   // 40 hkVector4f
    uint8_t m_ultimateStrengthOffDiag[0x10];   // 50 hkVector4f
};

hkpDeformableAngConstraintAtom::hkpDeformableAngConstraintAtom()
{
    unk00 = (uint16_t)0x1a;
    m_offset.unk00 = g_vectorfConstants_32_m128_f32_0;
}
}   // namespace ns_hkpDeformableAngConstraintAtom_ctor

// @f4 0x14192c0e0
namespace ns_hkpDeformableLinConstraintAtom_ctor {
// src: PC_PDB_2019 0x14192c0e0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkpConstraintAtom
{
public:
    hkpConstraintAtom() : unk00((uint16_t)0x19) {}

    uint16_t unk00;   // 00
    uint8_t pad02[0xe];
};

struct hkVector4f
{
    hkVector4f() : unk00(_mm_setzero_ps()) {}

    __m128 unk00;   // 00
};

class hkpDeformableLinConstraintAtom : public hkpConstraintAtom
{
public:
    hkpDeformableLinConstraintAtom();

    hkVector4f m_offset;   // 10 hkVector4f
    uint8_t m_yieldStrengthDiag[0x10];   // 20 hkVector4f
    uint8_t m_yieldStrengthOffDiag[0x10];   // 30 hkVector4f
    uint8_t m_ultimateStrengthDiag[0x10];   // 40 hkVector4f
    uint8_t m_ultimateStrengthOffDiag[0x10];   // 50 hkVector4f
};

hkpDeformableLinConstraintAtom::hkpDeformableLinConstraintAtom()
    : m_offset()
{
}
}   // namespace ns_hkpDeformableLinConstraintAtom_ctor

// @f4 0x14192c100
namespace ns_hkpDeformableFixedConstraintData_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hkpDeformableFixedConstraintData_dtor(Object* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkpDeformableFixedConstraintData_dtor

// @f4 0x14192c110
namespace ns_hkpDeformableFixedConstraintData_operator_delete {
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

void hkpDeformableFixedConstraintData_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkpDeformableFixedConstraintData_operator_delete

// @f4 0x14192c160
namespace ns_hkpDeformableFixedConstraintData_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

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
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x170 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkpDeformableFixedConstraintData_scalar_deleting_dtor
