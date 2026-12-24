// Functions of shared/ai/BGSProcedureRange in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"

// @f4 0x140027200
namespace ns_hknpClosestHitCollector_getHits {
class hknpCollisionResult;
class hknpClosestHitCollector { public: unsigned __int64 prefix[3]; unsigned char hitStorage[1]; virtual const hknpCollisionResult* getHits() const; };
// src: PC_PDB_2019 0x140027200
const hknpCollisionResult* hknpClosestHitCollector::getHits() const {
 return reinterpret_cast<const hknpCollisionResult*>(hitStorage);
}
}   // namespace ns_hknpClosestHitCollector_getHits

// @f4 0x140027210
namespace ns_hkMemoryRouter_getInstance {
// src: PC_PDB_2019 0x140027210

extern unsigned long hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance();
};

hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
}
}   // namespace ns_hkMemoryRouter_getInstance

// @f4 0x140027220
namespace ns_hkReferencedObject_getMemorySizeAndFlags {
class hkBaseObject {
    unsigned int unk00;
    unsigned int unk04;
};

class hkReferencedObject : public hkBaseObject {
public:
    // src: PC_PDB_2019 0x140027220
    int getMemorySizeAndFlags() const;

private:
    unsigned int m_memSizeAndRefCount;
    unsigned int unk0c;
};

int hkReferencedObject::getMemorySizeAndFlags() const {
    return static_cast<int>(m_memSizeAndRefCount >> 16);
}
}   // namespace ns_hkReferencedObject_getMemorySizeAndFlags

// @f4 0x140027230
namespace ns_hknpClosestHitCollector_getNumHits {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class hknpClosestHitCollector
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual bool hasHit() const;
    virtual int unknown028() const;
    virtual const void* unknown030() const;
};

int hknpClosestHitCollector_getNumHits(const hknpClosestHitCollector* object)
{
    return object->hasHit() == true;
}
}   // namespace ns_hknpClosestHitCollector_getNumHits

// @f4 0x140027260
namespace ns_hknpClosestHitCollector_hasHit {
struct Object;

struct Object
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
};


bool hknpClosestHitCollector_hasHit(Object* apArg1)
{
    return (apArg1->m80 != 0);
}
}   // namespace ns_hknpClosestHitCollector_hasHit

// @f4 0x140027270
namespace ns_hkMemoryRouter_heap {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator() {}
};

class hkLifoAllocator {
public:
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
};

class hkMemoryRouter {
public:
    hkLifoAllocator m_stack;             // 0x00, 80 bytes
    hkMemoryAllocator* m_temp;           // 0x50
    hkMemoryAllocator* m_heap;           // 0x58
    hkMemoryAllocator* m_debug;          // 0x60
    hkMemoryAllocator* m_solver;         // 0x68
    void* m_userData;                    // 0x70
    unsigned int m_refObjLocalStore;     // 0x78
    hkMemoryAllocator& heap();
};

// src: PC_PDB_2019 0x140027270
hkMemoryAllocator& hkMemoryRouter::heap() {
    return *m_heap;
}
}   // namespace ns_hkMemoryRouter_heap

// @f4 0x140027280
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdRay_setDirection {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkcdRay {
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

// src: PC_PDB_2019 0x140027280
void hkcdRay_setDirection(const hkVector4f& direction, const hkSimdFloat32& fraction, hkcdRay* __restrict ray)
{
    hkVector4f packedDirection;
    packedDirection.setXYZ_W(direction, fraction);
    packedDirection.zeroIfTrue(packedDirection.equalZero());
    hkVector4f invDirection;
    invDirection.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(packedDirection);
    invDirection.setInt24W(packedDirection.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
    // Q14: Keep the direction local until both ray fields are ready to store.
    ray->m_direction = packedDirection;
    ray->m_invDirection = invDirection;
}
}   // namespace ns_hkcdRay_setDirection
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x140027330
namespace ns_ourFree {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void ourFree_void(void* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
}
}   // namespace ns_ourFree

// @f4 0x140027370
namespace ns_ourMalloc {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Allocate(void*, void*, int, int);
void MemoryManager_UpdateInitState(void*, void*);

void ourMalloc_u_int64(void* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Allocate(MemoryManager_Instance_cbuffer, apArg1, 0, 0);
}
}   // namespace ns_ourMalloc

// @f4 0x1400273b0
namespace ns_hkReferencedObject_removeReference {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

class hkBaseObject
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
};

class hkReferencedObject : public hkBaseObject
{
public:
    unsigned int m_memSizeAndRefCount; // +0x8
    void removeReference() const;
};

// src: PC_PDB_2019 0x1400273b0
void hkReferencedObject::removeReference() const
{
    hkReferencedObject* o = const_cast<hkReferencedObject*>(this);
    if (((o->m_memSizeAndRefCount >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m_memSizeAndRefCount;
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
}   // namespace ns_hkReferencedObject_removeReference

// @f4 0x1400273f0
namespace ns_hknpClosestHitCollector_reset {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    __m128 m10; // +0x10
    __m128 m20; // +0x20
    __m128 m30; // +0x30
    int m40; // +0x40
    uint8_t pad44[0x4];
    int m48; // +0x48
    unsigned short m4c; // +0x4c
    uint8_t pad4e[0x2];
    unsigned int m50; // +0x50
    int m54; // +0x54
    void* m58; // +0x58
    int m60; // +0x60
    unsigned short m64; // +0x64
    uint8_t pad66[0x2];
    unsigned int m68; // +0x68
    int m6c; // +0x6c
    void* m70; // +0x70
    void* m78; // +0x78
    unsigned char m80; // +0x80
};


extern __m128 g_vectorfConstants_34_m128_f32_0;

int hknpClosestHitCollector_reset(Object* apArg1)
{
    apArg1->m10 = g_vectorfConstants_34_m128_f32_0;
    apArg1->m78 = 0;
    apArg1->m40 = 0x7f7fffee;
    apArg1->m20 = _mm_setzero_ps();
    apArg1->m30 = _mm_setzero_ps();
    (&apArg1->m48)[0] = 0x7fffffff;
    apArg1->m50 = 0xffffffff;
    apArg1->m4c = 0xffff;
    apArg1->m54 = 0;
    apArg1->m58 = 0;
    apArg1->m60 = 0x7fffffff;
    apArg1->m68 = 0xffffffff;
    apArg1->m64 = 0xffff;
    apArg1->m6c = 0;
    apArg1->m70 = 0;
    apArg1->m80 = 0;
    return 0xffff;
}
}   // namespace ns_hknpClosestHitCollector_reset

// @f4 0x140027460
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hkcdRay_setEndPoints {
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define g_vectorfConstants g_vectorfConstants_2

// src: reasoned name (hkcdRay from the SDK's hkcdRay.h/.inl, members under their real names)
struct hkcdRay
{
    void setEndPoints(hkVector4fParameter start, hkVector4fParameter end, hkSimdFloat32Parameter fraction);
    void setOriginDirection(hkVector4fParameter origin, hkVector4fParameter direction, hkSimdFloat32Parameter fraction);
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

static __forceinline void hkcdRay_setDirection(hkVector4fParameter direction, hkSimdFloat32Parameter fraction, hkcdRay* ray)
{
    hkVector4f directionV;
    directionV.setXYZ_W(direction, fraction);
    directionV.zeroIfTrue(directionV.equalZero());

    hkVector4f invDirection; invDirection.setReciprocal<HK_ACC_MID, HK_DIV_SET_MAX>(directionV);
    invDirection.setInt24W(int(directionV.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
    ray->m_direction = directionV;
    ray->m_invDirection = invDirection;
}

void hkcdRay::setEndPoints(hkVector4fParameter start, hkVector4fParameter end, hkSimdFloat32Parameter fraction)
{
    hkVector4f direction; direction.setSub(end, start);
    hkcdRay_setDirection(direction, fraction, this);
    m_origin = start;
}
}   // namespace ns_hkcdRay_setEndPoints
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")
