// Functions of Havok/physics/physics/extensions/charactercontrol/proxy/hknpCharacterProxy in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <new>

// @f4 0x141a6c0a0
namespace ns_hkMath_quadCos_hknpCharacterProxy {
extern "C" __declspec(align(16)) const float hkMath_hkSse_sinCoeff0[4];
extern "C" const __m128 hkMath_hkSse_sinCoeff1;
extern "C" const __m128 hkMath_hkSse_sinCoeff2;
extern "C" __declspec(align(16)) const float hkMath_hkSse_cosCoeff0[4];
extern "C" const __m128 hkMath_hkSse_cosCoeff1;
extern "C" const __m128 hkMath_hkSse_cosCoeff2;
extern "C" const __m128 hkMath_hkSse_signMask;
extern "C" const __m128 hkMath_hkSse_fourOverPi;
extern "C" const __m128 hkMath_hkSse_DP1;
extern "C" const __m128 hkMath_hkSse_DP2;
extern "C" const __m128 hkMath_hkSse_DP3;
extern "C" const __m128 hkMath_hkSse_floatOne;
extern "C" __declspec(align(16)) const float hkMath_hkSse_floatHalf[4];
extern "C" const __m128i hkMath_hkSse_intOne;

namespace hkMath {

// src: PC_PDB_2019 0x141a6c0a0
__m128 quadCos(const __m128& inX) {
    __m128 x = _mm_andnot_ps(hkMath_hkSse_signMask, inX);
    __m128 y = _mm_mul_ps(x, hkMath_hkSse_fourOverPi);

    __m128i one = hkMath_hkSse_intOne;
    __m128i two = _mm_add_epi32(one, one);
    __m128i four = _mm_add_epi32(two, two);

    __m128i emm2 = _mm_cvttps_epi32(y);
    emm2 = _mm_add_epi32(emm2, one);
    emm2 = _mm_andnot_si128(one, emm2);
    y = _mm_cvtepi32_ps(emm2);

    emm2 = _mm_sub_epi32(emm2, two);

    __m128i emm0 = _mm_andnot_si128(emm2, four);
    emm0 = _mm_slli_epi32(emm0, 29);

    emm2 = _mm_and_si128(emm2, two);
    emm2 = _mm_cmpeq_epi32(emm2, _mm_setzero_si128());

    __m128 sign_bit = _mm_castsi128_ps(emm0);
    __m128 poly_mask = _mm_castsi128_ps(emm2);

    __m128 xmm1 = _mm_mul_ps(y, hkMath_hkSse_DP1);
    __m128 xmm2 = _mm_mul_ps(y, hkMath_hkSse_DP2);
    __m128 xmm3 = _mm_mul_ps(y, hkMath_hkSse_DP3);
    x = _mm_add_ps(x, xmm1);
    x = _mm_add_ps(x, xmm2);
    x = _mm_add_ps(x, xmm3);

    __m128 z = _mm_mul_ps(x, x);
    __m128 y1 = _mm_load_ps(hkMath_hkSse_cosCoeff0);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, hkMath_hkSse_cosCoeff1);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, hkMath_hkSse_cosCoeff2);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_mul_ps(y1, z);
    __m128 tmp = _mm_mul_ps(_mm_load_ps(hkMath_hkSse_floatHalf), z);
    y1 = _mm_sub_ps(y1, tmp);
    y1 = _mm_add_ps(y1, hkMath_hkSse_floatOne);

    __m128 y2 = _mm_load_ps(hkMath_hkSse_sinCoeff0);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff1);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff2);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_mul_ps(y2, x);
    y2 = _mm_add_ps(y2, x);

    xmm3 = poly_mask;
    y2 = _mm_and_ps(xmm3, y2);
    y1 = _mm_andnot_ps(xmm3, y1);
    y1 = _mm_or_ps(y2, y1);

    y1 = _mm_min_ps(y1, hkMath_hkSse_floatOne);
    y1 = _mm_xor_ps(y1, sign_bit);
    return y1;
}

}  // namespace hkMath
}   // namespace ns_hkMath_quadCos_hknpCharacterProxy

// @f4 0x141a6c1d0
namespace ns_hkMath_cos_hknpCharacterProxy {
extern "C" const __m128 hkMath_hkSse_sinCoeff0;
extern "C" const __m128 hkMath_hkSse_sinCoeff1;
extern "C" const __m128 hkMath_hkSse_sinCoeff2;
extern "C" const __m128 hkMath_hkSse_cosCoeff0;
extern "C" const __m128 hkMath_hkSse_cosCoeff1;
extern "C" const __m128 hkMath_hkSse_cosCoeff2;
extern "C" const __m128 hkMath_hkSse_signMask;
extern "C" const __m128 hkMath_hkSse_fourOverPi;
extern "C" const __m128 hkMath_hkSse_DP1;
extern "C" const __m128 hkMath_hkSse_DP2;
extern "C" const __m128 hkMath_hkSse_DP3;
extern "C" const __m128 hkMath_hkSse_floatOne;
extern "C" const __m128 hkMath_hkSse_floatHalf;
extern "C" const __m128i hkMath_hkSse_intOne;

namespace hkMath {

__forceinline __m128 quadCosInl(const __m128& inX) {
    __m128 x = _mm_andnot_ps(hkMath_hkSse_signMask, inX);
    __m128 y = _mm_mul_ps(x, hkMath_hkSse_fourOverPi);

    __m128i one = hkMath_hkSse_intOne;
    __m128i two = _mm_add_epi32(one, one);
    __m128i four = _mm_add_epi32(two, two);

    __m128i emm2 = _mm_cvttps_epi32(y);
    emm2 = _mm_add_epi32(emm2, one);
    emm2 = _mm_andnot_si128(one, emm2);
    y = _mm_cvtepi32_ps(emm2);

    emm2 = _mm_sub_epi32(emm2, two);

    __m128i emm0 = _mm_andnot_si128(emm2, four);
    emm0 = _mm_slli_epi32(emm0, 29);

    emm2 = _mm_and_si128(emm2, two);
    emm2 = _mm_cmpeq_epi32(emm2, _mm_setzero_si128());

    __m128 sign_bit = _mm_castsi128_ps(emm0);
    __m128 poly_mask = _mm_castsi128_ps(emm2);

    __m128 xmm1 = _mm_mul_ps(y, hkMath_hkSse_DP1);
    __m128 xmm2 = _mm_mul_ps(y, hkMath_hkSse_DP2);
    __m128 xmm3 = _mm_mul_ps(y, hkMath_hkSse_DP3);
    x = _mm_add_ps(x, xmm1);
    x = _mm_add_ps(x, xmm2);
    x = _mm_add_ps(x, xmm3);

    __m128 z = _mm_mul_ps(x, x);
    __m128 y1 = hkMath_hkSse_cosCoeff0;
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, hkMath_hkSse_cosCoeff1);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, hkMath_hkSse_cosCoeff2);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_mul_ps(y1, z);
    __m128 tmp = _mm_mul_ps(z, hkMath_hkSse_floatHalf);
    y1 = _mm_sub_ps(y1, tmp);
    y1 = _mm_add_ps(y1, hkMath_hkSse_floatOne);

    __m128 y2 = hkMath_hkSse_sinCoeff0;
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff1);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff2);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_mul_ps(y2, x);
    y2 = _mm_add_ps(y2, x);

    xmm3 = poly_mask;
    y2 = _mm_and_ps(xmm3, y2);
    y1 = _mm_andnot_ps(xmm3, y1);
    y1 = _mm_or_ps(y2, y1);

    y1 = _mm_min_ps(y1, hkMath_hkSse_floatOne);
    y1 = _mm_xor_ps(y1, sign_bit);
    return y1;
}

}  // namespace hkMath

// src: PC_PDB_2019 0x141a6c1d0
namespace hkMath {
float cos(float r) {
    __m128 rr = _mm_load_ss(&r);
    return _mm_cvtss_f32(hkMath::quadCosInl(rr));
}

}  // namespace hkMath
}   // namespace ns_hkMath_cos_hknpCharacterProxy

// @f4 0x141a70030
namespace ns_hkSignal1_MemberSlot_operator_delete_hknpCharacterProxy {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkSignal1_MemberSlot_operator_delete_hknpCharacterProxy(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x20);
    }
}
}   // namespace ns_hkSignal1_MemberSlot_operator_delete_hknpCharacterProxy

// @f4 0x141a70070
namespace ns_hknpCharacterProxyInternals_QueryCollector_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpCharacterProxyInternals_QueryCollector_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x90);
    }
}
}   // namespace ns_hknpCharacterProxyInternals_QueryCollector_operator_delete

// @f4 0x141a700b0
namespace ns_hknpCharacterProxy_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hknpCharacterProxy_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hknpCharacterProxy_operator_delete

// @f4 0x141a701b0
namespace ns_hkSignal1_MemberSlot_scalar_deleting_dtor_hknpCharacterProxy {
extern const void* const hkSlot_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI MemberSlotOfhknpCharacterProxy; REASONED destroys the object and conditionally releases its storage.
void* DeleteMemberSlotOfhknpCharacterProxy(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkSlot_vftable;
    if (flags & 1) {
        const uint32_t size = 32;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hkSignal1_MemberSlot_scalar_deleting_dtor_hknpCharacterProxy

// @f4 0x141a70280
namespace ns_hknpCharacterProxy_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpCharacterProxy_dtor(void* self);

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
    hknpCharacterProxy_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x130 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpCharacterProxy_scalar_deleting_dtor

// @f4 0x141a702e0
namespace ns_hkArrayBase_hknpCharacterProxyListener_clearAndDeallocate {
typedef void* Element;
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_hknpCharacterProxyListener_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_hknpCharacterProxyListener_clearAndDeallocate(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hknpCharacterProxyListener_clearAndDeallocate

// @f4 0x141a70340
namespace ns_hkArrayBase_hknpCharacterProxy_Contact_clearAndDeallocate {
struct Element { __m128 normal, velocity; float friction, upFriction, downFriction, dynamic; int priority; };

struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_hknpCharacterProxy_Contact_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_hknpCharacterProxy_Contact_clearAndDeallocate(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hknpCharacterProxy_Contact_clearAndDeallocate

// @f4 0x141a703a0
namespace ns_hkArrayBase_hknpCharacterProxyInternals_TriggerHit_clearAndDeallocate {
struct Element { void* agent; void* collidable; };
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_hknpCharacterProxyInternals_TriggerHit_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_hknpCharacterProxyInternals_TriggerHit_clearAndDeallocate(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hknpCharacterProxyInternals_TriggerHit_clearAndDeallocate

// @f4 0x141a70400
namespace ns_hkArrayBase_hknpCharacterProxy_TriggerShape_clearAndDeallocate {
// Clears the count and returns owned storage through the allocator.
struct MemoryInterface {
 virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
 virtual void returnStorage(void*, int);
};
struct Buffer {
 void* storage; int used; int capacityFlags;
 void hkArrayBase_hknpCharacterProxy_TriggerShape_clearAndDeallocate(MemoryInterface& memory);
};
void Buffer::hkArrayBase_hknpCharacterProxy_TriggerShape_clearAndDeallocate(MemoryInterface& memory) {
 used=0;
 if((capacityFlags&0x80000000)==0) memory.returnStorage(storage,(capacityFlags&0x3fffffff)*12);
 storage=0; capacityFlags=0x80000000;
}
}   // namespace ns_hkArrayBase_hknpCharacterProxy_TriggerShape_clearAndDeallocate

// @f4 0x141a70450
namespace ns_hkArrayBase_hkSurfaceConstraintInfo_clearAndDeallocate {
struct Element { __m128 normal, velocity; float friction, upFriction, downFriction, dynamic; int priority; };

struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_hkSurfaceConstraintInfo_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_hkSurfaceConstraintInfo_clearAndDeallocate(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hkSurfaceConstraintInfo_clearAndDeallocate

// @f4 0x141a704b0
namespace ns_hkArrayBase_hkSurfaceConstraintInteraction_clearAndDeallocate {
struct Element { void* agent; void* collidable; };
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_hkSurfaceConstraintInteraction_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_hkSurfaceConstraintInteraction_clearAndDeallocate(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hkSurfaceConstraintInteraction_clearAndDeallocate

// @f4 0x141a70510
namespace ns_hkArrayBase_hknpCharacterProxy_ObjectInteraction_expandOne {
// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator;

// Success or failure.  src: modding community (Buffout 4 PDB)
enum hkResultEnum {
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

// src: modding community (Buffout 4 PDB)
struct hkResult {
    hkResult(hkResultEnum value) : m_enum(value) {}

    hkResultEnum m_enum;
};

// Havok's untyped array growth.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // hkArrayUtil::_reserve  // src: modding community (Buffout 4 PDB)
    static hkResult hkArrayUtil_reserve(hkMemoryAllocator& allocator, void* array, int requestedCapacity, int elementSize);
    // hkArrayUtil::_reserveMore  // src: modding community (Buffout 4 PDB)
    static void hkArrayUtil_reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

// src: RTTI (class key)
class hknpCharacterProxy {
public:
    // class key unknown (no RTTI)
    struct ObjectInteraction {
        uint8_t data[0x30];  // src: reasoned (the size the code uses)
    };
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    hkResult _reserve(hkMemoryAllocator& allocator, int n);
    T& _expandOne(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Adds one item at the end (growing the block when full) and returns it.  src: modding community (Buffout 4 PDB)
template <>
hknpCharacterProxy::ObjectInteraction& hkArrayBase<hknpCharacterProxy::ObjectInteraction>::_expandOne(hkMemoryAllocator& allocator)
{
    if (m_size == getCapacity()) {
        hkArrayUtil::hkArrayUtil_reserveMore(allocator, this, sizeof(hknpCharacterProxy::ObjectInteraction));
    }
    return m_data[m_size++];
}
}   // namespace ns_hkArrayBase_hknpCharacterProxy_ObjectInteraction_expandOne

// @f4 0x141a70560
namespace ns_hkArrayBase_hknpCharacterProxyInternals_TriggerHit_expandOne {
struct Element { void* object; void* context; };
struct Allocator;
struct Array;
void hkArrayUtil_reserveMore(Allocator& allocator, Array* array, int elementSize);
struct Array
{
    Element* data;
    int count;
    int capacity;
    Element& hkArrayBase_hknpCharacterProxyInternals_TriggerHit_expandOne(Allocator& allocator);
};

// src: New Vegas Havok array expansion reference.
Element& Array::hkArrayBase_hknpCharacterProxyInternals_TriggerHit_expandOne(Allocator& allocator)
{
    if (count == (capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(allocator, this, sizeof(Element));
    return data[count++];
}
}   // namespace ns_hkArrayBase_hknpCharacterProxyInternals_TriggerHit_expandOne

// @f4 0x141a705b0
namespace ns_hkArrayBase_hknpCharacterProxy_Contact_pushBack {
struct Transform
{
    __m128 rotationX;
    __m128 rotationY;
    __m128 rotationZ;
    __m128 translation;
};

struct TransformArray
{
    Transform* entries;
    int32_t size;
    uint32_t capacityAndFlags;
};

struct ArrayAllocator;
void hkArrayUtil_reserveMore(ArrayAllocator* allocator, TransformArray* array, uint32_t entrySize);

void hkArrayBase_hknpCharacterProxy_Contact_pushBack(TransformArray* array, ArrayAllocator* allocator, const Transform& value)
{
    if (array->size == (array->capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(allocator, array, sizeof(Transform));
    new (array->entries + array->size) Transform(value);
    ++array->size;
}
}   // namespace ns_hkArrayBase_hknpCharacterProxy_Contact_pushBack

// @f4 0x141a70620
namespace ns_hkArrayBase_hknpCharacterProxy_TriggerShape_pushBack {
// src: New Vegas reference; FO4 target uses its address-specific name.
struct Element { float t,a,b; };
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void hkArrayBase_hknpCharacterProxy_TriggerShape_pushBack(Allocator& allocator, const Element& value);
};
void Array::hkArrayBase_hknpCharacterProxy_TriggerShape_pushBack(Allocator& allocator, const Element& value) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(allocator,this,sizeof(Element));
 new (data+count) Element(value);
 ++count;
}
}   // namespace ns_hkArrayBase_hknpCharacterProxy_TriggerShape_pushBack

// @f4 0x141a70690
namespace ns_hkArrayBase_hknpCharacterProxy_ObjectInteraction_reserve {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_hknpCharacterProxy_ObjectInteraction_reserve(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x30);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_hknpCharacterProxy_ObjectInteraction_reserve

// @f4 0x141a706e0
namespace ns_hkArrayBase_hkSurfaceConstraintInfo_reserve {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_hkSurfaceConstraintInfo_reserve(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x40);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_hkSurfaceConstraintInfo_reserve

// @f4 0x141a70730
namespace ns_hkArrayBase_hkSurfaceConstraintInteraction_reserve {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_hkSurfaceConstraintInteraction_reserve(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x10);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_hkSurfaceConstraintInteraction_reserve

// @f4 0x141a70780
namespace ns_hkArrayBase_hkSurfaceConstraintInfo_setSize {
// src: Havok (hkArrayBase<T>::_setSize for a 64-byte element): sets the size to n, first reserving
// max(n, twice the capacity) through hkArrayUtil::_reserve when the capacity is too small.

class hkMemoryAllocator;

// src: Havok (hkResult)
class hkResult
{
public:
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;
};

struct Element
{
    char data[0x40];
};

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase141a70780
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    void _setSize(hkMemoryAllocator& alloc, int n);

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkArrayUtil::_reserve)
hkResult hkArrayUtil_reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

template <class T>
void hkArrayBase141a70780<T>::_setSize(hkMemoryAllocator& alloc, int n)
{
    if (getCapacity() < n) {
        int capacity2 = 2 * getCapacity();
        int newCapacity = (n < capacity2) ? capacity2 : n;
        hkArrayUtil_reserve(alloc, this, newCapacity, sizeof(T));
    }
    m_size = n;
}

template class hkArrayBase141a70780<Element>;
}   // namespace ns_hkArrayBase_hkSurfaceConstraintInfo_setSize

// @f4 0x141a707e0
namespace ns_hkArrayBase_hkSurfaceConstraintInteraction_setSize {
// Stand-in for the array this method grows: inline data pointer, element count,
// and a packed capacity word whose low 30 bits hold the real capacity.
struct StageArray {
    void* data;
    int size;
    int capacityFlags;
};

// Grows the backing store of an array to at least minCount elements and writes
// the outcome to *result.  src: call site
extern "C" void* hkArrayUtil_reserve(bool* result, void* allocator, StageArray* array,
                               int minCount, int itemSize);

void hkArrayBase_hkSurfaceConstraintInteraction_setSize(StageArray* array, void* allocator, int count)
{
    int capacity = array->capacityFlags & 0x3fffffff;
    if (capacity < count) {
        int doubled = capacity + capacity;
        int newCapacity = count < doubled ? doubled : count;
        bool result;
        hkArrayUtil_reserve(&result, allocator, array, newCapacity, 2 * sizeof(void*));
        array->size = count;
    } else {
        array->size = count;
    }
}
}   // namespace ns_hkArrayBase_hkSurfaceConstraintInteraction_setSize

// @f4 0x141a70860
namespace ns_hkSignal1_MemberSlot_call_hknpCharacterProxy {
struct Object
{
    void hkSignal1_MemberSlot_call_hknpCharacterProxy();

    uint8_t unk00[0x10];
    void* context; // 0x10
    void (*callback)(void* context); // 0x18
};

// Calls the callback with the context.
void Object::hkSignal1_MemberSlot_call_hknpCharacterProxy()
{
    callback(context);
}
}   // namespace ns_hkSignal1_MemberSlot_call_hknpCharacterProxy

// @f4 0x141a70870
namespace ns_hkArrayBase_hknpCharacterProxyListener_clear {
// hkArrayBase_hknpCharacterProxyListener_clear: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void hkArrayBase_hknpCharacterProxyListener_clear();
};

void Object::hkArrayBase_hknpCharacterProxyListener_clear()
{
    value = 0;
}
}   // namespace ns_hkArrayBase_hknpCharacterProxyListener_clear

// @f4 0x141a70880
namespace ns_hkArrayBase_hknpCharacterProxy_Contact_clear {
// hkArrayBase_hknpCharacterProxy_Contact_clear: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void hkArrayBase_hknpCharacterProxy_Contact_clear();
};

void Object::hkArrayBase_hknpCharacterProxy_Contact_clear()
{
    value = 0;
}
}   // namespace ns_hkArrayBase_hknpCharacterProxy_Contact_clear

// @f4 0x141a70890
namespace ns_hkArrayBase_hknpCharacterProxyInternals_TriggerHit_clear {
// hkArrayBase_hknpCharacterProxyInternals_TriggerHit_clear: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void hkArrayBase_hknpCharacterProxyInternals_TriggerHit_clear();
};

void Object::hkArrayBase_hknpCharacterProxyInternals_TriggerHit_clear()
{
    value = 0;
}
}   // namespace ns_hkArrayBase_hknpCharacterProxyInternals_TriggerHit_clear

// @f4 0x141a708a0
namespace ns_hkArrayBase_hknpCharacterProxy_TriggerShape_clear {
// hkArrayBase_hknpCharacterProxy_TriggerShape_clear: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void hkArrayBase_hknpCharacterProxy_TriggerShape_clear();
};

void Object::hkArrayBase_hknpCharacterProxy_TriggerShape_clear()
{
    value = 0;
}
}   // namespace ns_hkArrayBase_hknpCharacterProxy_TriggerShape_clear

// @f4 0x141a708b0
namespace ns_hkArrayBase_hkSurfaceConstraintInfo_clear {
// hkArrayBase_hkSurfaceConstraintInfo_clear: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void hkArrayBase_hkSurfaceConstraintInfo_clear();
};

void Object::hkArrayBase_hkSurfaceConstraintInfo_clear()
{
    value = 0;
}
}   // namespace ns_hkArrayBase_hkSurfaceConstraintInfo_clear

// @f4 0x141a708c0
namespace ns_hkArrayBase_hkSurfaceConstraintInteraction_clear {
// hkArrayBase_hkSurfaceConstraintInteraction_clear: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void hkArrayBase_hkSurfaceConstraintInteraction_clear();
};

void Object::hkArrayBase_hkSurfaceConstraintInteraction_clear()
{
    value = 0;
}
}   // namespace ns_hkArrayBase_hkSurfaceConstraintInteraction_clear

// @f4 0x141a708d0
namespace ns_hkArray_clearAndDeallocate_hknpCharacterProxy {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate_hknpCharacterProxy(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_clearAndDeallocate_hknpCharacterProxy

// @f4 0x141a70930
namespace ns_hkArray_clearAndDeallocate_hknpCharacterProxy_2 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate_hknpCharacterProxy_2(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 64);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_clearAndDeallocate_hknpCharacterProxy_2

// @f4 0x141a70990
namespace ns_hkArray_clearAndDeallocate_hknpCharacterProxy_3 {
// The Havok container heap allocator; slot 4 frees a buffer.
struct HeapAllocator {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void BufFree(void* buffer, int32_t bytes);
};
// The allocator instance (hkContainerHeapAllocator::s_alloc).
extern char hkContainerHeapAllocator_s_alloc[];

// A 16-byte element.
struct Item141a70990 {
    float v[4];
};

// hkArray<Item>: data, size, capacity (top bit = buffer not owned).
struct HavokArray {
    Item141a70990* data;  // 00
    int32_t size;         // 08
    int32_t capacity;     // 0C

    void hkArray_clearAndDeallocate_hknpCharacterProxy_3();
};

// hkArray::clearAndDeallocate.
void HavokArray::hkArray_clearAndDeallocate_hknpCharacterProxy_3()
{
    size = 0;
    if (capacity >= 0)
    {
        reinterpret_cast<HeapAllocator*>(hkContainerHeapAllocator_s_alloc)->BufFree(data, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(Item141a70990)));
    }
    data = NULL;
    capacity = static_cast<int32_t>(0x80000000);
}
}   // namespace ns_hkArray_clearAndDeallocate_hknpCharacterProxy_3

// @f4 0x141a709f0
namespace ns_hkArray_clearAndDeallocate_hknpCharacterProxy_4 {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_clearAndDeallocate_hknpCharacterProxy_4(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 12);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hknpCharacterProxy_4

// @f4 0x141a70a50
namespace ns_hkArray_clearAndDeallocate_hknpCharacterProxy_5 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate_hknpCharacterProxy_5(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 64);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_clearAndDeallocate_hknpCharacterProxy_5

// @f4 0x141a70ab0
namespace ns_hkArray_clearAndDeallocate_hknpCharacterProxy_6 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate_hknpCharacterProxy_6(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 16);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_clearAndDeallocate_hknpCharacterProxy_6

// @f4 0x141a70b10
namespace ns_hkArray_expandOne_hknpCharacterProxy {
struct ArrayAllocator;
extern ArrayAllocator hkContainerHeapAllocator_s_alloc;

struct Vector4
{
    float x;
    float y;
    float z;
    float w;
};

struct TransformRows
{
    Vector4 rows[3];
};

struct TransformArray
{
    TransformRows* entries;
    int32_t count;
    uint32_t capacityAndFlags;

    TransformRows* hkArray_expandOne_hknpCharacterProxy();
};

void hkArrayUtil_reserveMore(ArrayAllocator* allocator, TransformArray* array, int32_t elementSize);

TransformRows* TransformArray::hkArray_expandOne_hknpCharacterProxy()
{
    if (count == static_cast<int32_t>(capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, this, sizeof(TransformRows));

    TransformRows* entry = &entries[count];
    ++count;
    return entry;
}
}   // namespace ns_hkArray_expandOne_hknpCharacterProxy

// @f4 0x141a70b60
namespace ns_hkArray_expandOne_hknpCharacterProxy_2 {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserveMore(const void** alloc, void* arr, int elemSize);
struct Elem16 { uint64_t a, b; };
struct hkArray16 { Elem16* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
Elem16* hkArray_expandOne_hknpCharacterProxy_2(hkArray16* self) {
    if (self->m_size == (self->m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, self, (int)sizeof(Elem16));
    }
    return &self->m_data[self->m_size++];
}
}   // namespace ns_hkArray_expandOne_hknpCharacterProxy_2

// @f4 0x141a70cf0
namespace ns_hkSignal1_MemberSlot_matchMethod_hknpCharacterProxy {
// hkSignal1<hknpWorld*>::MemberSlot<hknpCharacterProxy, void (hknpCharacterProxy::*)(hknpWorld*)>::matchMethod
// src: PDB 1.10.155
// src: reasoned (hkSlot / Slot member layout: hkSignalSlots.h)

struct hkSlot
{
    virtual ~hkSlot() {}
    virtual int matchMethod(const void* methodData, int methodLength) const = 0;

    hkSlot* m_next;   // +0x08
    void* m_object;   // +0x10
};

struct hkMemberSlot : hkSlot
{
    // A pointer to a member function of hknpCharacterProxy, stored as a plain code pointer.
    void* m_method;   // +0x18
};

int hkSignal1_MemberSlot_matchMethod_hknpCharacterProxy(const hkMemberSlot* self, const void* methodData, int methodLength)
{
    return methodLength == sizeof(void*) && *(const void**)methodData == self->m_method;
}
}   // namespace ns_hkSignal1_MemberSlot_matchMethod_hknpCharacterProxy

// @f4 0x141a70d10
namespace ns_hkArray_hknpCharacterProxy_Contact_hkContainerHeapAllocator_pushBack {
// hkArray_hknpCharacterProxy_Contact_hkContainerHeapAllocator_pushBack: appends a 4x4 matrix to a growable array, growing it through the array
// allocator when it is full.

struct ArrayAllocator
{
    unsigned char pad00[0x8];
};

extern ArrayAllocator hkContainerHeapAllocator_s_alloc;

struct Matrix44
{
    __m128 rows[4];
};

struct MatrixArray
{
    void hkArray_hknpCharacterProxy_Contact_hkContainerHeapAllocator_pushBack(const Matrix44& a_value);

    Matrix44* data;
    int size;
    unsigned int capacity;
};

void hkArrayUtil_reserveMore(ArrayAllocator* a_allocator, MatrixArray* a_array, unsigned int a_elementSize);

void MatrixArray::hkArray_hknpCharacterProxy_Contact_hkContainerHeapAllocator_pushBack(const Matrix44& a_value)
{
    if (size == static_cast<int>(capacity & 0x3fffffff)) {
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, this, 0x40);
    }
    new (data + size) Matrix44(a_value);
    ++size;
}
}   // namespace ns_hkArray_hknpCharacterProxy_Contact_hkContainerHeapAllocator_pushBack

// @f4 0x141a70d80
namespace ns_hkArray_pushBack_hknpCharacterProxy_TriggerShape {
// One 12-byte stored element.  src: reasoned name
struct Element
{
    uint32_t a;   // +0x00
    uint32_t b;   // +0x04
    uint32_t c;   // +0x08
};

// The array: data, element count and the packed capacity-and-flags word.
// src: reasoned name
struct Array
{
    Element* data;             // +0x00
    int32_t  count;            // +0x08
    int32_t  capacityAndFlags; // +0x0c
};

// Grows the array to hold one more element.  src: reasoned name
extern "C" void hkArrayUtil_reserveMore(void* allocator, void* array, uint32_t elementSize);

// The array allocator singleton.  src: reasoned name
extern "C" char hkContainerHeapAllocator_s_alloc[];

// Appends one element to the array.  src: reasoned name
void hkArray_pushBack_hknpCharacterProxy_TriggerShape(Array* self, const Element* value)
{
    if (self->count == (self->capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, self, 0xc);

    Element* element = &self->data[self->count];
    if (element != NULL)
    {
        element->a = value->a;
        element->b = value->b;
        element->c = value->c;
    }
    ++self->count;
}
}   // namespace ns_hkArray_pushBack_hknpCharacterProxy_TriggerShape

// @f4 0x141a70e40
namespace ns_hkArray_reserve_hknpCharacterProxy {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray32 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* hkArray_reserve_hknpCharacterProxy(hkArray32* self, int32_t* res, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, hkContainerHeapAllocator_s_alloc, self, (numElem < cap2) ? cap2 : numElem, 0x30);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArray_reserve_hknpCharacterProxy

// @f4 0x141a70f10
namespace ns_hkArray_hkSurfaceConstraintInfo_hkContainerHeapAllocator_setSize {
// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator;

// Success or failure.  src: modding community (Buffout 4 PDB)
enum hkResultEnum {
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

// src: modding community (Buffout 4 PDB)
struct hkResult {
    hkResult(hkResultEnum value) : m_enum(value) {}

    hkResultEnum m_enum;
};

// Havok's untyped array growth.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // hkArrayUtil::_reserve  // src: modding community (Buffout 4 PDB)
    static hkResult hkArrayUtil_reserve(hkMemoryAllocator& allocator, void* array, int requestedCapacity, int elementSize);
    // hkArrayUtil::_reserveMore  // src: modding community (Buffout 4 PDB)
    static void hkArrayUtil_reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

// class key unknown (no RTTI)
struct hkSurfaceConstraintInfo {
    uint8_t data[0x40];  // src: reasoned (the size the code uses)
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    hkResult _reserve(hkMemoryAllocator& allocator, int n);
    T& _expandOne(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator Havok containers use)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
    hkResult reserveExactly(int n);
    void setSize(int n);
};

// Sets the item count, growing the block when needed.  src: modding community (Buffout 4 PDB)
template <>
void hkArray<hkSurfaceConstraintInfo, hkContainerHeapAllocator>::setSize(int n)
{
    int capacity = getCapacity();
    if (capacity < n) {
        int doubled = capacity * 2;
        int newCapacity = n < doubled ? doubled : n;
        hkArrayUtil::hkArrayUtil_reserve(hkContainerHeapAllocator::get(), this, newCapacity, sizeof(hkSurfaceConstraintInfo));
    }
    m_size = n;
}
}   // namespace ns_hkArray_hkSurfaceConstraintInfo_hkContainerHeapAllocator_setSize

// @f4 0x141a70f70
namespace ns_hkArray_hkSurfaceConstraintInteraction_hkContainerHeapAllocator_setSize {
// src: PDB 1.10.155
struct hkArrayBase_hkSurfaceConstraintInteraction {
    void* m_data;
    uint32_t m_size;
    uint32_t m_capacityAndFlags;
};

// src: PDB 1.10.155
struct hkResult {
    uint32_t code;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

// hkArrayUtil::_reserve  // src: PDB 1.10.155
void hkArrayUtil_reserve(hkResult* result, void* allocator, void** ppData, uint32_t capacity, uint32_t itemSize);

// hkArray<hkSurfaceConstraintInteraction,hkContainerHeapAllocator>::setSize  // src: PDB 1.10.155
void hkArray_hkSurfaceConstraintInteraction_hkContainerHeapAllocator_setSize(hkArrayBase_hkSurfaceConstraintInteraction* thisPtr, int size)
{
    int capacity = thisPtr->m_capacityAndFlags & 0x3FFFFFFF;
    if (capacity < size) {
        int doubled = capacity * 2;
        int newCapacity = size;
        if (size < doubled)
            newCapacity = doubled;
        hkResult result;
        hkArrayUtil_reserve(&result, hkContainerHeapAllocator_s_alloc, &thisPtr->m_data, newCapacity, 16);
        thisPtr->m_size = size;
    } else {
        thisPtr->m_size = size;
    }
}
}   // namespace ns_hkArray_hkSurfaceConstraintInteraction_hkContainerHeapAllocator_setSize
