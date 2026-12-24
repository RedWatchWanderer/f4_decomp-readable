// Functions of Havok/common/base/math/vector/hkVectorNf in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <cstdint>

// @f4 0x1419b9160
namespace ns_hkVectorNf_set {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void hkVectorNf_setValues(void*, void*, int);
void hkVectorNf_setSize(void*, int, int);

void hkVectorNf_set(Object* apArg1, void* apArg2, int apArg3)
{
    hkVectorNf_setSize(apArg1, apArg3, apArg3);
    if (apArg3 > 0)
    {
        hkVectorNf_setValues(apArg1->m0, apArg2, apArg3);
    }
}
}   // namespace ns_hkVectorNf_set

// @f4 0x1419b91b0
namespace ns_hkVectorNf_setSizeAndZero {
void hkVectorNf_setZero(void*);
void hkVectorNf_setSize(void*);

void hkVectorNf_setSizeAndZero(void* apArg1)
{
    hkVectorNf_setSize(apArg1);
    hkVectorNf_setZero(apArg1);
}
}   // namespace ns_hkVectorNf_setSizeAndZero

// @f4 0x1419b91e0
namespace ns_hkVectorNf_setZero {
struct Object
{
    uint8_t* data;
    uint32_t size;
};

void hkVectorNf_setZero(Object* buffer)
{
    uint8_t* begin = buffer->data;
    int count = buffer->size + 3;
    uint8_t* end = begin + ((int64_t)count >> 2) * 16;
    if (begin != end)
    {
        __m128 zero = _mm_setzero_ps();
        do
        {
            _mm_store_ps((float*)begin, zero);
            begin += 16;
        } while (begin != end);
    }
}
}   // namespace ns_hkVectorNf_setZero

// @f4 0x1419b9220
namespace ns_hkVectorNf_negate {
class hkVector4f {
public:
    __m128 m_quad;
};
class hkVectorNf {
public:
    void negate();
    hkVector4f* m_elements;   // 00
    int m_size;               // 08
    int m_flags;              // 0c
};

// src: PC_PDB_2019 0x1419b9220
void hkVectorNf::negate() {
    hkVector4f* v = m_elements;
    hkVector4f* end = v + ((m_size + 3) >> 2);
    if (v != end) {
        const __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0));
        for (; v != end; v++)
            v->m_quad = _mm_xor_ps(v->m_quad, signMask);
    }
}
}   // namespace ns_hkVectorNf_negate

// @f4 0x1419b9360
namespace ns_hkVectorNf_ctor_int {
extern "C" void* (__stdcall* imp_TlsGetValue)(unsigned long dwTlsIndex);   // TlsGetValue import
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)
class hkMemoryAllocator;
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(imp_TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    static void* alignedAlloc(hkMemoryAllocator& b, int nbytes, int align);
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    hkMemoryAllocator* m_heap;   // 58
};
class hkVector4f { public: void setZero() { m_quad = _mm_setzero_ps(); } __m128 m_quad; };
class hkVectorNf {
public:
    enum { IS_ALLOCATED = 0x80000000 };
    hkVectorNf(int size);
    hkVector4f* m_elements;   // 00
    int m_size;               // 08
    int m_flags;              // 0c
};

// src: PC_PDB_2019 0x1419b9360
hkVectorNf::hkVectorNf(int size) : m_size(size), m_flags(0) {
    if (size > 0) {
        const int numVecs = (size + 3) >> 2;
        m_elements = static_cast<hkVector4f*>(hkMemoryRouter::alignedAlloc(hkMemoryRouter::getInstance().heap(), numVecs * static_cast<int>(sizeof(hkVector4f)), 16));
        m_elements[numVecs - 1].setZero();
        m_flags = IS_ALLOCATED;
    }
}
}   // namespace ns_hkVectorNf_ctor_int

// @f4 0x1419b9460
namespace ns_hkVectorNf_ctor_hkVectorNf {
struct hkVector4f {
    __m128 m_quad;
};

class hkVectorNf {
public:
    hkVector4f* m_elements;
    int m_size;
    int m_flags;

    hkVectorNf(hkVectorNf const& rhs);
};

extern uint32_t hkMemoryRouter_s_memoryRouter;
extern void* imp_TlsGetValue;

void* hkMemoryRouter_alignedAlloc(void* allocator, int size, int alignment);

// src: PC_PDB_2019 0x1419b9460
hkVectorNf::hkVectorNf(hkVectorNf const& rhs)
{
    int size = rhs.m_size;
    m_flags = 0;
    m_size = size;

    int count = rhs.m_size;
    if (count == 0)
        return;

    int chunks = (count + 3) >> 2;

    void* tls = reinterpret_cast<void* (*)(uint32_t)>(imp_TlsGetValue)(hkMemoryRouter_s_memoryRouter);
    void* allocator = *reinterpret_cast<void**>(static_cast<uint8_t*>(tls) + 0x58);
    hkVector4f* buffer = reinterpret_cast<hkVector4f*>(hkMemoryRouter_alignedAlloc(allocator, chunks << 4, 0x10));

    m_elements = buffer;

    __m128* src = reinterpret_cast<__m128*>(rhs.m_elements);
    __m128* dst = reinterpret_cast<__m128*>(buffer);
    __m128* end = dst + chunks;

    while (dst != end) {
        __m128 v = *src;
        __m128* cur = dst;
        ++dst;
        *cur = v;
        ++src;
    }

    m_flags = 0x80000000;
}
}   // namespace ns_hkVectorNf_ctor_hkVectorNf

// @f4 0x1419b9510
namespace ns_hkVectorNf_operator_assign {
struct DestArray {
    __m128* data;
};

struct SourceArray {
    __m128* data;
    int count;
};

void hkVectorNf_setSize(DestArray* dest, int count);

void hkVectorNf_operator_assign(DestArray* dest, SourceArray* source)
{
    hkVectorNf_setSize(dest, source->count);

    __m128* out = dest->data;
    int count = source->count;
    __m128* in = source->data;
    __m128* end = out + ((int64_t)(count + 3) >> 2);

    while (out != end)
    {
        __m128 value = *in;
        __m128* current = out;
        ++out;
        *current = value;
        ++in;
    }
}
}   // namespace ns_hkVectorNf_operator_assign

// @f4 0x1419b9580
namespace ns_hkVectorNf_alias {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkMemoryRouter_alignedFree(uint64_t, uint64_t);

void hkVectorNf_alias(uint64_t *argument1,uint64_t argument2,uint32_t argument3)
{
  uint64_t value1;
  int64_t value2;

  if ((*(uint32_t *)((int64_t)argument1 + 0xc) & 0x80000000) != 0) {
    value1 = *argument1;
    value2 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    hkMemoryRouter_alignedFree((uint64_t)(*(uint64_t *)(value2 + 0x58)), (uint64_t)(value1));
  }
  *argument1 = argument2;
  *(uint32_t *)(argument1 + 1) = argument3;
  *(uint32_t *)((int64_t)argument1 + 0xc) = 0;
  return;
}
}   // namespace ns_hkVectorNf_alias

// @f4 0x1419b95f0
namespace ns_hkVectorNf_unalias {
extern "C" unsigned long hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern "C" void* hkMemoryRouter_alignedAlloc(void* allocator, int bytes, int alignment);

struct TLSData
{
    char gap[0x58];
    void* allocator;
};

struct hkVectorNf
{
    __m128* m_elements;
    int m_size;
    int m_flags;
    void unalias();
};

// src: PC_PDB_2019 0x1419b95f0
void hkVectorNf::unalias()
{
    if (m_flags & 0x80000000)
        return;
    int count = m_size;
    if (count <= 0)
        return;
    int vectors = (count + 3) >> 2;
    __m128* oldElements = m_elements;
    TLSData* tls = (TLSData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    __m128* fresh = (__m128*)hkMemoryRouter_alignedAlloc(tls->allocator, vectors << 4, 0x10);
    for (int i = 0; i < vectors; ++i)
        fresh[i] = oldElements[i];
    m_flags |= 0x80000000;
    m_elements = fresh;
}
}   // namespace ns_hkVectorNf_unalias

// @f4 0x1419b9690
namespace ns_hkVectorNf_calcUnitAxes {
// src: PC_PDB_2019 0x1419b9690 (declaration types; members are read and written at byte offsets)

extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) uint64_t __stdcall TlsGetValue(uint32_t);
uint64_t hkVectorNf_dot(uint8_t*, uint8_t*, uint64_t);
void hkMemoryRouter_alignedFree(uint8_t*, uint8_t*);
void hkVectorNf_setSub(uint8_t*, uint8_t*, uint8_t*);
void hkVectorNf_sub(uint8_t*, uint8_t*);
void hkVectorNf_setMul(uint8_t*, uint8_t*, uint8_t*);
void hkVectorNf_normalize(uint8_t*, uint8_t*);

void hkVectorNf_calcUnitAxes(uint8_t* a0, uint8_t* a1, uint8_t* a2, uint8_t* a3, uint8_t* a4)
{
    uint64_t l28[2];
    uint64_t l18[2];
    uint64_t r0;
    uint32_t t1;
    uint64_t r2;
    hkVectorNf_setSub(a3, a1, a0);
    hkVectorNf_normalize(a3, ((uint8_t*)l28));
    hkVectorNf_setSub((uint8_t*)a4, a2, a0);
    *(uint64_t*)((uint8_t*)l28) = (uint64_t)0;
    *(uint64_t*)((uint8_t*)l28 + 0x8) = (uint64_t)0;
    r0 = hkVectorNf_dot(a3, ((uint8_t*)l18), (uint64_t)a4);
    hkVectorNf_setMul(((uint8_t*)l28), (uint8_t*)r0, a3);
    hkVectorNf_sub((uint8_t*)a4, ((uint8_t*)l28));
    hkVectorNf_normalize((uint8_t*)a4, ((uint8_t*)l18));
    if (((*(uint32_t*)((uint8_t*)l28 + 0xc) & 0x80000000u) != 0)) {
        t1 = hkMemoryRouter_s_memoryRouter;
        r2 = TlsGetValue(t1);
        hkMemoryRouter_alignedFree((uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)r2 + 0x58), (uint8_t*)*(uint64_t*)((uint8_t*)l28));
    }
}
}   // namespace ns_hkVectorNf_calcUnitAxes

// @f4 0x1419b9760
namespace ns_hkVectorNf_calcPlaneDistanceSquared {
// src: PC_PDB_2019 0x1419b9760 (Havok/Common/Base/Math/Vector/hkVectorNf.cpp)
// hkVectorNf::calcPlaneDistanceSquared: squared distance of p from the plane through planePoint spanned by the
// orthonormal e1, e2 (|u|^2 - (u.e1)^2 - (u.e2)^2 with u = p - planePoint).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot of the thread's router)

class hkMemoryAllocator;

// src: Havok (hkMemoryRouter, reduced: the heap allocator at +0x58)
class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryAllocator& heap() { return *m_heap; }

    static void alignedFree(hkMemoryAllocator& b, void* p);

    char unk00[0x58];
    hkMemoryAllocator* m_heap;   // +0x58
};

// src: Havok (hkSimdFloat32: one float broadcast over an SSE register)
class hkSimdFloat32
{
public:
    void setSubMul(const hkSimdFloat32& a, const hkSimdFloat32& b, const hkSimdFloat32& c)
    {
        m_real = _mm_sub_ps(a.m_real, _mm_mul_ps(b.m_real, c.m_real));
    }

    __m128 m_real;
};

class hkVector4f;

// src: PC_PDB_2019 (hkVectorNf)
class hkVectorNf
{
public:
    enum
    {
        IS_ALLOCATED = 0x80000000
    };

    hkVectorNf() : m_elements(0), m_size(0), m_flags(0) {}
    ~hkVectorNf()
    {
        if (m_flags & IS_ALLOCATED)
            hkMemoryRouter::alignedFree(hkMemoryRouter::getInstance().heap(), m_elements);
    }

    void setSub(const hkVectorNf& a, const hkVectorNf& b);
    hkSimdFloat32 dot(const hkVectorNf& v) const;
    hkSimdFloat32 lengthSquared() const;

    static hkSimdFloat32 calcPlaneDistanceSquared(const hkVectorNf& p, hkVectorNf& e1, hkVectorNf& e2,
                                                  const hkVectorNf& planePoint) throw();

    hkVector4f* m_elements;
    int m_size;
    int m_flags;
};

hkSimdFloat32 hkVectorNf::calcPlaneDistanceSquared(const hkVectorNf& p, hkVectorNf& e1, hkVectorNf& e2,
                                                   const hkVectorNf& planePoint) throw()
{
    hkVectorNf u;
    u.setSub(p, planePoint);

    hkSimdFloat32 t0 = u.dot(e1);
    hkSimdFloat32 t1 = u.dot(e2);

    hkSimdFloat32 distanceSquared;
    distanceSquared.setSubMul(u.lengthSquared(), t0, t0);
    distanceSquared.setSubMul(distanceSquared, t1, t1);
    return distanceSquared;
}
}   // namespace ns_hkVectorNf_calcPlaneDistanceSquared

// @f4 0x1419b9830
namespace ns_hkVectorNf_setValues {
struct hkVector4f
{
    __m128 m_quad;
};

extern const int hkVectorNf_s_zeroMask[];     // table of mask indices by (size & 3)
extern const unsigned int hkVector4fComparison_maskToComparison_hkVectorNf[];     // table of 4-float masks

class hkVectorNf
{
public:
    static void _setValues(hkVector4f* dst, const float* v, int size);
};

// src: PC_PDB_2019 0x1419b9830
void hkVectorNf::_setValues(hkVector4f* dst, const float* v, int size)
{
    int numVecs = (size + 3) >> 2;
    hkVector4f* end = dst + numVecs;
    if (((uintptr_t)v & 0xf) == 0)
    {
        for (hkVector4f* p = dst; p != end; ++p, v += 4)
            p->m_quad = _mm_load_ps(v);
    }
    else
    {
        for (hkVector4f* p = dst; p != end; ++p, v += 4)
            p->m_quad = _mm_loadu_ps(v);
    }
    const __m128 mask = *(const __m128*)&hkVector4fComparison_maskToComparison_hkVectorNf[hkVectorNf_s_zeroMask[size & 3] << 2];
    end[-1].m_quad = _mm_and_ps(mask, end[-1].m_quad);
}
}   // namespace ns_hkVectorNf_setValues

// @f4 0x1419b98c0
namespace ns_hkVectorNf_setSize {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern uint64_t hkMemoryRouter_alignedAlloc(uint64_t, uint32_t, uint64_t);
extern void hkMemoryRouter_alignedFree(uint64_t, uint64_t);

void hkVectorNf_setSize(uint64_t *argument1,int argument2)
{
  int value1;
  int64_t value2;
  uint64_t value3;
  int value4;

  value4 = (argument2 + 3) >> 2;
  value1 = (*(int *)(argument1 + 1) + 3) >> 2;
  if (value1 == value4) {
finish:
    *(int *)(argument1 + 1) = argument2;
    return;
  }
  if ((*(uint32_t *)((int64_t)argument1 + 0xc) & 0x80000000) == 0) {
    if (value4 <= value1) goto finish;
  }
  else {
    if (value1 != 0) {
      value3 = *argument1;
      value2 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
      hkMemoryRouter_alignedFree((uint64_t)(*(uint64_t *)(value2 + 0x58)), (uint64_t)(value3));
      *(uint32_t *)((int64_t)argument1 + 0xc) = 0;
    }
    if (value4 == 0) goto done;
  }
  value2 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value3 = hkMemoryRouter_alignedAlloc((uint64_t)(*(uint64_t *)(value2 + 0x58)), (uint32_t)(value4 << 4), (uint64_t)(0x10));
  *(uint32_t *)((int64_t)argument1 + 0xc) = 0x80000000;
  *argument1 = value3;
done:
  *(int *)(argument1 + 1) = argument2;
  return;
}
}   // namespace ns_hkVectorNf_setSize

// @f4 0x1419b9980
namespace ns_hkVectorNf_setSizeAndZeroLast {
// Lane-mask bits that keep the first n lanes, indexed by n (0..3).
extern const int hkVectorNf_s_zeroMask[4];
// The 16 lane masks (four 32-bit words each), indexed by their bit pattern.
extern const unsigned int hkVector4fComparison_maskToComparison_hkVectorNf[64];

class hkVector4f
{
public:
    __m128 m_quad;
};

class hkVectorNf
{
protected:
    void _setSize(int size);

    void _setSizeAndZeroLast(int size);

public:
    hkVector4f* m_elements;
    int         m_size;
    int         m_flags;
};

// Resizes to size elements and clears the unused lanes of the last vector.
// src: PC_PDB_2019 0x1419b9980
void hkVectorNf::_setSizeAndZeroLast(int size)
{
    _setSize(size);
    if (size & 3)
    {
        hkVector4f& last = m_elements[((m_size + 3) >> 2) - 1];
        last.m_quad = _mm_and_ps(_mm_load_ps(reinterpret_cast<const float*>(&hkVector4fComparison_maskToComparison_hkVectorNf[hkVectorNf_s_zeroMask[size & 3] * 4])), last.m_quad);
    }
}
}   // namespace ns_hkVectorNf_setSizeAndZeroLast

// @f4 0x1419b9a00
namespace ns_hkVectorNf_dtor {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkMemoryRouter_alignedFree(uint64_t, uint64_t);

void hkVectorNf_dtor(uint64_t *argument1)
{
  uint64_t value1;
  int64_t value2;

  if ((*(uint32_t *)((int64_t)argument1 + 0xc) & 0x80000000) == 0) {
    return;
  }
  value1 = *argument1;
  value2 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  hkMemoryRouter_alignedFree((uint64_t)(*(uint64_t *)(value2 + 0x58)), (uint64_t)(value1));
  return;
}
}   // namespace ns_hkVectorNf_dtor
