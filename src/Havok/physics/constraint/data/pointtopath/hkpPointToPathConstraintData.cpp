// Functions of Havok/physics/constraint/data/pointtopath/hkpPointToPathConstraintData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x1419310e0
namespace ns_hkpPointToPathConstraintData_setInWorldSpace {
class hkpParametricCurve : public hkReferencedObject {
public:
    virtual void getPoint(float, hkVector4f&) const;
    virtual float getNearestPoint(float, const hkVector4f&, hkVector4f&) const;
    virtual void getTangent(float, hkVector4f&) const;
    virtual float getStart() const;
    virtual float getEnd() const;
    virtual float getLengthFromStart(float) const;
    virtual void getBinormal(float, hkVector4f&) const;
};
class hkpConstraintData : public hkReferencedObject {
    hkUlong m_userData;
};
struct __declspec(align(16)) hkpBridgeAtoms {
    char m_bridgeAtom[32];
};
class hkpPointToPathConstraintData : public hkpConstraintData {
    hkpBridgeAtoms m_atoms;
    hkpParametricCurve* m_path;
    float m_maxFrictionForce;
    signed char m_angularConstrainedDOF;
    hkTransformf m_transform_OS_KS[2];
public:
    void setInWorldSpace(const hkTransformf&, const hkTransformf&, const hkVector4f&, hkpParametricCurve*, const hkTransformf&);
};

// src: PC_PDB_2019 0x1419310e0
void hkpPointToPathConstraintData::setInWorldSpace(const hkTransformf& ws_T_Aos, const hkTransformf& ws_T_Ros,
    const hkVector4f& pivotWs, hkpParametricCurve* path, const hkTransformf& os_T_Rks) {
    if (path) path->addReference();
    if (m_path) m_path->removeReference();
    m_path = path;
    m_transform_OS_KS[1] = os_T_Rks;
    hkTransformf ws_T_Rks;
    ws_T_Rks.setMul(ws_T_Ros, os_T_Rks);
    hkVector4f pathPoint;
    pathPoint._setTransformedInversePos(ws_T_Rks, pivotWs);
    float t = m_path->getNearestPoint(0, pathPoint, pathPoint);
    hkVector4f tangent, rightR;
    m_path->getTangent(t, tangent);
    m_path->getBinormal(t, rightR);
    hkTransformf ks_T_Rks;
    hkVector4f normal;
    normal.setCross(tangent, rightR);
    ks_T_Rks.getRotation().setCols(tangent, rightR, normal);
    ks_T_Rks.getTranslation() = pathPoint;
    hkTransformf os_T_RAks, ws_T_Aks, os_T_Aks;
    os_T_RAks.setMul(os_T_Rks, ks_T_Rks);
    ws_T_Aks.setMul(ws_T_Ros, os_T_RAks);
    os_T_Aks.setMulInverseMul(ws_T_Aos, ws_T_Aks);
    m_transform_OS_KS[0] = os_T_Aks;
}
}   // namespace ns_hkpPointToPathConstraintData_setInWorldSpace

// @f4 0x141931320
namespace ns_hkpPointToPathConstraintData_setInBodySpace {
// src: PC_PDB_2019 0x141931320
// src: Havok Content Tools 2012.1.0
// The point-to-path constraint keeps a path and two body-space transforms.
// Replacing the path retains the new one and releases the old one; the
// transforms are reset to the identity rotation with the pivots as origins.

typedef unsigned short hkUint16;

class PointPathVector {
public:
    __m128 m_quad;
};

class PointPathTransform {
public:
    __m128 m_rotation[3];
    __m128 m_translation;
};

class hkpBridgeAtoms {
public:
    char m_storage[32];
};

// The reference count is the low half of the word at +8; the high half holds
// the object's memory size and flags.
class hkpParametricCurve {
public:
    void* m_vtable;
    hkUint16 m_refCount;
    hkUint16 m_flags;

    __forceinline void addReference() {
        if (m_flags == 0) return;
        long* ref = (long*)&m_refCount;
        long old;
        long next;
        do {
            old = *ref;
            next = (((old + 1) ^ old) & 0xffff) ^ old;
        } while (_InterlockedCompareExchange(ref, next, old) != old);
    }

    __forceinline void removeReference() {
        if (m_flags == 0) return;
        long* ref = (long*)&m_refCount;
        long old;
        long next;
        do {
            old = *ref;
            next = (((old - 1) ^ old) & 0xffff) ^ old;
        } while (_InterlockedCompareExchange(ref, next, old) != old);
        if ((hkUint16)next == 0) {
            void** vt = (void**)m_vtable;
            typedef void (__fastcall *DestroyFn)(hkpParametricCurve*);
            ((DestroyFn)vt[3])(this);
        }
    }
};

class hkpConstraintData {
public:
    void* m_vtable;
    char m_storage[0x18];
};

extern const __m128 g_vectorfConstants_29_m128_f32_0;
extern const __m128 g_vectorfConstants_30_m128_f32_0;
extern const __m128 g_vectorfConstants_31_m128_f32_0;

class hkpPointToPathConstraintData : public hkpConstraintData {
public:
    hkpBridgeAtoms m_atoms;
    hkpParametricCurve* m_path;
    float m_maxFrictionForce;
    signed char m_angularConstrainedDOF;
    char m_reserved[3];
    PointPathTransform m_transform_OS_KS[2];

    void setInBodySpace(const PointPathVector& pivotA, const PointPathVector& pivotB, hkpParametricCurve* path);
};


__forceinline void putTranslations(PointPathTransform* transforms, const __m128& first, const __m128& second)
{
    transforms[0].m_translation = first;
    transforms[1].m_translation = second;
}

void hkpPointToPathConstraintData::setInBodySpace(const PointPathVector& pivotA, const PointPathVector& pivotB, hkpParametricCurve* path)
{
    if (path) path->addReference();

    hkpParametricCurve* oldPath = m_path;
    if (oldPath) oldPath->removeReference();

    m_path = path;

    m_transform_OS_KS[0].m_rotation[0] = g_vectorfConstants_29_m128_f32_0;
    m_transform_OS_KS[0].m_rotation[1] = g_vectorfConstants_30_m128_f32_0;
    m_transform_OS_KS[0].m_rotation[2] = g_vectorfConstants_31_m128_f32_0;
    m_transform_OS_KS[0].m_translation = _mm_setzero_ps();
    m_transform_OS_KS[1].m_rotation[0] = g_vectorfConstants_29_m128_f32_0;
    m_transform_OS_KS[1].m_rotation[1] = g_vectorfConstants_30_m128_f32_0;
    m_transform_OS_KS[1].m_rotation[2] = g_vectorfConstants_31_m128_f32_0;
    m_transform_OS_KS[1].m_translation = _mm_setzero_ps();

    putTranslations(m_transform_OS_KS, pivotA.m_quad, pivotB.m_quad);
}
}   // namespace ns_hkpPointToPathConstraintData_setInBodySpace

// @f4 0x141931440
namespace ns_hkpPointToPathConstraintData_setPath {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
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

void hkpPointToPathConstraintData_setPath(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        HkAddReference(apArg2);
    }
    if (apArg1->m40 != 0)
    {
        HkRemoveReference(apArg1->m40);
    }
    apArg1->m40 = apArg2;
}
}   // namespace ns_hkpPointToPathConstraintData_setPath

// @f4 0x1419314f0
namespace ns_hkpPointToPathConstraintData_getType {
// src: RTTI, NiColorInterpolator, virtual function slot 63.
int hkpPointToPathConstraintData_getType()
{
    return 3;
}
}   // namespace ns_hkpPointToPathConstraintData_getType

// @f4 0x141931500
namespace ns_hkpPointToPathConstraintData_isValid {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
    uint8_t pad48[0x4];
    unsigned char m4c; // +0x4c
};

struct Object2
{
    unsigned char m0; // +0x0
};


Object2* hkpPointToPathConstraintData_isValid(Object* apArg1, Object2* apArg2)
{
    if (apArg1->m40 != 0)
    {
        if (apArg1->m4c != 0)
        {
            apArg2->m0 = 1;
            return apArg2;
        }
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace ns_hkpPointToPathConstraintData_isValid

// @f4 0x141931530
namespace ns_hkpPointToPathConstraintData_getConstraintInfo {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
    int mc; // +0xc
    void* m10; // +0x10
    int m18; // +0x18
};


void* hkpPointToPathConstraintData_getConstraintInfo(Object* apArg1, Object2* apArg2)
{
    apArg2->m18 = 0x20;
    apArg2->m0 = 0;
    apArg2->m4 = 0x190;
    apArg2->m8 = 8;
    apArg2->mc = 8;
    apArg2->m10 = &apArg1->m20;
    return &apArg1->m20;
}
}   // namespace ns_hkpPointToPathConstraintData_getConstraintInfo

// @f4 0x141931570
namespace ns_hkpPointToPathConstraintData_getRuntimeInfo {
struct Object;

struct Object
{
    int m0; // +0x0
    int m4; // +0x4
};


void hkpPointToPathConstraintData_getRuntimeInfo(void* apArg1, void* apArg2, Object* apArg3)
{
    apArg3->m4 = 8;
    apArg3->m0 = 0x44;
}
}   // namespace ns_hkpPointToPathConstraintData_getRuntimeInfo

// @f4 0x141931a90
namespace ns_hkpPointToPathConstraintData_operator_delete {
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

void hkpPointToPathConstraintData_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkpPointToPathConstraintData_operator_delete

// @f4 0x141931b30
namespace ns_hkpPointToPathConstraintData_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkpPointToPathConstraintData_dtor(void* self);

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
    hkpPointToPathConstraintData_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xd0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkpPointToPathConstraintData_scalar_deleting_dtor
