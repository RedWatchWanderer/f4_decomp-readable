// Functions of Havok/physics/constraint/data/ballandsocket/hkpBallAndSocketConstraintData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <emmintrin.h>

// @f4 0x14192d3b0
namespace ns_hkpBallAndSocketConstraintData_setInBodySpace {
struct Transform
{
    uint8_t unk00[0x30];
    __m128 field30;
    __m128 field40;
};

void hkpBallAndSocketConstraintData_setInBodySpace(Transform* self, const __m128* a, const __m128* b)
{
    self->field30 = *a;
    self->field40 = *b;
}
}   // namespace ns_hkpBallAndSocketConstraintData_setInBodySpace

// @f4 0x14192d3d0
namespace ns_hkpBallAndSocketConstraintData_setInWorldSpace {
struct hkpConstraintAtom
{
	unsigned short m_type;
};

struct hkpSetLocalTranslationsConstraintAtom : hkpConstraintAtom
{
	hkVector4f m_translationA;
	hkVector4f m_translationB;
};

class hkpConstraintData
{
public:
	virtual ~hkpConstraintData();
	unsigned char m_padding[24];
};

class hkpBallAndSocketConstraintData : public hkpConstraintData
{
public:
	struct Atoms
	{
		hkpSetLocalTranslationsConstraintAtom m_pivots;
		unsigned char m_padding[32];
	};

	Atoms m_atoms;

	void setInWorldSpace(hkTransformf const& bodyATransform, hkTransformf const& bodyBTransform, hkVector4f const& pivot);
};

// src: PC_PDB_2019 0x14192d3d0
void hkpBallAndSocketConstraintData::setInWorldSpace(hkTransformf const& bodyATransform, hkTransformf const& bodyBTransform, hkVector4f const& pivot)
{
	m_atoms.m_pivots.m_translationA._setTransformedInversePos(bodyATransform, pivot);
	m_atoms.m_pivots.m_translationB._setTransformedInversePos(bodyBTransform, pivot);
}
}   // namespace ns_hkpBallAndSocketConstraintData_setInWorldSpace

// @f4 0x14192d490
namespace ns_hkpBallAndSocketConstraintData_getType {
// src: PC_PDB_2019 (hkpBallAndSocketConstraintData), 112 bytes
class hkpBallAndSocketConstraintData {
public:
    virtual int getType() const;
};

// The base constraint data reports type 0.
// src: PC_PDB_2019 0x14192d490
int hkpBallAndSocketConstraintData::getType() const
{
    return 0;
}
}   // namespace ns_hkpBallAndSocketConstraintData_getType

// @f4 0x14192d4a0
namespace ns_hkpBallAndSocketConstraintData_isValid {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x52];
    unsigned char m52; // +0x52
    uint8_t pad53[0xf];
    unsigned char m62; // +0x62
};

struct Object2
{
    unsigned char m0; // +0x0
};


Object2* hkpBallAndSocketConstraintData_isValid(Object* apArg1, Object2* apArg2)
{
    if (apArg1->m62 == 0)
    {
        if (apArg1->m52 == 0)
        {
            apArg2->m0 = 0;
            return apArg2;
        }
    }
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace ns_hkpBallAndSocketConstraintData_isValid

// @f4 0x14192d4c0
namespace ns_hkpBallAndSocketConstraintData_getConstraintInfo {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void hkpConstraintData_getConstraintInfoUtil(void*, int, void*);

void hkpBallAndSocketConstraintData_getConstraintInfo(Object* apArg1, void* apArg2)
{
    hkpConstraintData_getConstraintInfoUtil(&apArg1->m20, 0x50, apArg2);
}
}   // namespace ns_hkpBallAndSocketConstraintData_getConstraintInfo

// @f4 0x14192d4e0
namespace ns_hkpBallAndSocketConstraintData_setBreachImpulse {
struct Obj
{
    char pad[104];
    float f;
    void hkpBallAndSocketConstraintData_setBreachImpulse(float v);
};

void Obj::hkpBallAndSocketConstraintData_setBreachImpulse(float v)
{
    f = v;
}
}   // namespace ns_hkpBallAndSocketConstraintData_setBreachImpulse

// @f4 0x14192d4f0
namespace ns_hkpBallAndSocketConstraintData_getBreachImpulse {
struct Obj
{
    char pad[104];
    float f;
    float hkpBallAndSocketConstraintData_getBreachImpulse();
};

float Obj::hkpBallAndSocketConstraintData_getBreachImpulse()
{
    return f;
}
}   // namespace ns_hkpBallAndSocketConstraintData_getBreachImpulse

// @f4 0x14192d520
namespace ns_hkpBallAndSocketConstraintData_getMaximumLinearImpulse {
struct Obj
{
    char pad[84];
    float f;
    float hkpBallAndSocketConstraintData_getMaximumLinearImpulse();
};

float Obj::hkpBallAndSocketConstraintData_getMaximumLinearImpulse()
{
    return f;
}
}   // namespace ns_hkpBallAndSocketConstraintData_getMaximumLinearImpulse

// @f4 0x14192d530
namespace ns_hkpBallAndSocketConstraintData_setBodyToNotify {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class hkpConstraintData
{
public:
    uint8_t unknown000[0x20];
};

class hkpBallAndSocketConstraintData : public hkpConstraintData
{
public:
    uint8_t unknown020[0x43];
    uint8_t notifiedBodyIndex;
};

void hkpBallAndSocketConstraintData_setBodyToNotify(hkpBallAndSocketConstraintData *object, int bodyIdx)
{
    uint8_t mask = 1;
    object->notifiedBodyIndex = mask << bodyIdx;
}
}   // namespace ns_hkpBallAndSocketConstraintData_setBodyToNotify

// @f4 0x14192d550
namespace ns_hkpBallAndSocketConstraintData_getNotifiedBodyIndex {
// src: PC_PDB_2019 0x14192d550
// hkpBallAndSocketConstraintData::getNotifiedBodyIndex() const
// The notified body index is stored as a one-bit field inside the constraint
// data; extracting it amounts to reading the packed byte and shifting it down.
class hkpBallAndSocketConstraintData {
    // The vtable pointer occupies the first eight bytes; the packed byte
    // holding the bit fields sits at offset 0x63.
    char m_pad[0x63 - 8];
    unsigned char m_packedBodyIndices;

public:
    virtual unsigned char getNotifiedBodyIndex() const;
};

unsigned char hkpBallAndSocketConstraintData::getNotifiedBodyIndex() const {
    return m_packedBodyIndices >> 1;
}
}   // namespace ns_hkpBallAndSocketConstraintData_getNotifiedBodyIndex

// @f4 0x14192d560
namespace ns_hkpBallAndSocketConstraintData_setSolvingMethod {
// src: PC_PDB_2019 0x14192d560
void hkpBallAndSocketConstraintData_setSolvingMethod(void* self, unsigned int n) {
    switch (n) { case 0: *(unsigned char*)((char*)self + 0x52) = 1; *(unsigned char*)((char*)self + 0x62) = 0; break; case 1: *(unsigned char*)((char*)self + 0x52) = 0; *(unsigned char*)((char*)self + 0x62) = 1; break; }
}
}   // namespace ns_hkpBallAndSocketConstraintData_setSolvingMethod

// @f4 0x14192d580
namespace ns_hkpBallAndSocketConstraintData_getInertiaStabilizationFactor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x6c];
    int m6c; // +0x6c
};

struct Object2
{
    int m0; // +0x0
};

struct Object3
{
    int m0; // +0x0
};


Object2* hkpBallAndSocketConstraintData_getInertiaStabilizationFactor(Object* apArg1, Object2* apArg2, Object3* apArg3)
{
    int value = apArg1->m6c;
    apArg2->m0 = 0;
    apArg3->m0 = value;
    return apArg2;
}
}   // namespace ns_hkpBallAndSocketConstraintData_getInertiaStabilizationFactor

// @f4 0x14192d5a0
namespace ns_hkpBallAndSocketConstraintData_setInertiaStabilizationFactor {
extern float real_3f800000;

struct Out { int value; };
struct Target { char pad[0x6c]; float value; };

inline float clampval(Out* out, float value, float low, float high)
{
    out->value = 0;
    return _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(_mm_load_ss(&value), _mm_load_ss(&low)), _mm_load_ss(&high)));
}

Out* hkpBallAndSocketConstraintData_setInertiaStabilizationFactor(Target* self, Out* out, float val)
{
    self->value = clampval(out, val, 0.0f, real_3f800000);
    return out;
}
}   // namespace ns_hkpBallAndSocketConstraintData_setInertiaStabilizationFactor

// @f4 0x14192d620
#pragma push_macro("HK_FORCE_INLINE")
#pragma push_macro("HK_REAL_HIGH")
#pragma push_macro("HK_REAL_MAX")
namespace ns_hkpBallAndSocketConstraintData_Atoms_ctor {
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

// The constraint atoms used here.  src: modding community (Havok headers); offsets src: reasoned (from the stores)
// An unsigned float packed into one byte.  src: modding community (Buffout 4 PDB)
class hkUFloat8 {
public:
    // src: PC_PDB_2019 (bound name)
    hkUFloat8& operator=(const float& fv);
    unsigned char m_value;
};

// The largest float value Havok uses as "no limit", and the square root of it.  src: modding community (Havok
// headers)
#define HK_REAL_MAX 3.40282e+38f
#define HK_REAL_HIGH 1.8446726e+19f

// Havok's enum stored in a smaller integer.  src: modding community (Havok headers)
template <typename ENUM, typename STORAGE>
class hkEnum {
public:
    HK_FORCE_INLINE hkEnum() {}
    HK_FORCE_INLINE hkEnum(ENUM e) : m_storage(static_cast<STORAGE>(e)) {}
    HK_FORCE_INLINE hkEnum& operator=(ENUM e) { m_storage = static_cast<STORAGE>(e); return *this; }
    STORAGE m_storage;
};

// The constraint atoms used here.  src: modding community (Havok headers); offsets src: reasoned (from the stores)
struct hkpConstraintAtom {
    // src: modding community (Havok headers)
    enum AtomType {
        TYPE_SET_LOCAL_TRANSFORMS = 2,
        TYPE_SET_LOCAL_TRANSLATIONS = 3,
        TYPE_BALL_SOCKET = 5,
        TYPE_2D_ANG = 12,
        TYPE_SETUP_STABILIZATION = 23,
        TYPE_3D_ANG = 24
    };
    // src: modding community (Havok headers)
    enum SolvingMethod {
        METHOD_STABILIZED = 0,
        METHOD_OLD = 1
    };
    HK_FORCE_INLINE hkpConstraintAtom(AtomType type) : m_type(type) {}
    hkEnum<AtomType, unsigned short> m_type;
};
struct __declspec(align(16)) hkpSetLocalTransformsConstraintAtom : public hkpConstraintAtom {
    HK_FORCE_INLINE hkpSetLocalTransformsConstraintAtom() : hkpConstraintAtom(TYPE_SET_LOCAL_TRANSFORMS) {}
    hkTransformf m_transformA;       // +10
    hkTransformf m_transformB;       // +50
};
struct hkpSetupStabilizationAtom : public hkpConstraintAtom {
    HK_FORCE_INLINE hkpSetupStabilizationAtom() : hkpConstraintAtom(TYPE_SETUP_STABILIZATION)
    {
        m_enabled = false;
        m_maxLinImpulse = HK_REAL_MAX;
        m_maxAngImpulse = HK_REAL_MAX;
        m_maxAngle = HK_REAL_HIGH;
    }
    hkBool m_enabled;                // +02
    float m_maxLinImpulse;           // +04
    float m_maxAngImpulse;           // +08
    float m_maxAngle;                // +0C
};
struct __declspec(align(16)) hkpSetLocalTranslationsConstraintAtom : public hkpConstraintAtom {
    HK_FORCE_INLINE hkpSetLocalTranslationsConstraintAtom() : hkpConstraintAtom(TYPE_SET_LOCAL_TRANSLATIONS) {}
    hkVector4f m_translationA;       // +10
    hkVector4f m_translationB;       // +20
};
struct hkpBallSocketConstraintAtom : public hkpConstraintAtom {
    HK_FORCE_INLINE hkpBallSocketConstraintAtom() : hkpConstraintAtom(TYPE_BALL_SOCKET)
    {
        m_solvingMethod = METHOD_OLD;
        m_bodiesToNotify = 0;
        m_velocityStabilizationFactor = 1.0f;
        m_enableLinearImpulseLimit = false;
        m_breachImpulse = HK_REAL_MAX;
        m_inertiaStabilizationFactor = 0.0f;
    }
    hkEnum<SolvingMethod, unsigned char> m_solvingMethod;   // +02
    unsigned char m_bodiesToNotify;                         // +03
    hkUFloat8 m_velocityStabilizationFactor;                // +04
    hkBool m_enableLinearImpulseLimit;                      // +05
    float m_breachImpulse;                                  // +08
    float m_inertiaStabilizationFactor;                     // +0C
};

// A ball socket: two pivots held together, free rotation.  src: PC_PDB_2019 (class name)
class hkpBallAndSocketConstraintData {
public:
    // The atoms, in solver order.  src: PC_PDB_2019 (struct name); members src: modding community (Havok headers)
    struct __declspec(align(16)) Atoms {
        Atoms();
        hkpSetLocalTranslationsConstraintAtom m_pivots;       // +00
        hkpSetupStabilizationAtom m_setupStabilization;       // +30
        hkpBallSocketConstraintAtom m_ballSocket;             // +40
    };
};

// Each atom sets its own defaults.  src: PC_PDB_2019 0x14192d620
hkpBallAndSocketConstraintData::Atoms::Atoms()
{
}
}   // namespace ns_hkpBallAndSocketConstraintData_Atoms_ctor
#pragma pop_macro("HK_FORCE_INLINE")
#pragma pop_macro("HK_REAL_HIGH")
#pragma pop_macro("HK_REAL_MAX")

// @f4 0x14192d6a0
namespace ns_hkpBallAndSocketConstraintData_operator_delete {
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

void hkpBallAndSocketConstraintData_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkpBallAndSocketConstraintData_operator_delete

// @f4 0x14192d6f0
namespace ns_hkpBallAndSocketConstraintData_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0x70 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkpBallAndSocketConstraintData_scalar_deleting_dtor
