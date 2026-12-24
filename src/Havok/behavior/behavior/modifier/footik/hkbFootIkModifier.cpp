// Functions of Havok/behavior/behavior/modifier/footik/hkbFootIkModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <new>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <cstdint>

// @f4 0x141ed8710
namespace ns_hkMath_quadCos_hkbFootIkModifier {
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

// src: PC_PDB_2019 0x141ed8710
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
}   // namespace ns_hkMath_quadCos_hkbFootIkModifier

// @f4 0x141ed8840
namespace ns_hkMath_cos_hkbFootIkModifier {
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

// src: PC_PDB_2019 0x141ed8840
namespace hkMath {
float cos(float r) {
    __m128 rr = _mm_load_ss(&r);
    return _mm_cvtss_f32(hkMath::quadCosInl(rr));
}

}  // namespace hkMath
}   // namespace ns_hkMath_cos_hkbFootIkModifier

// @f4 0x141ed8980
namespace ns_hkbFootIkModifier_ctor_void {
// src: PC_PDB_2019 0x141ed8980 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

enum hkbNodeType {};

class hkbNode
{
public:
    hkbNode(hkbNodeType);
    virtual ~hkbNode();
    uint8_t pad08[0x48];
};

class hkbModifier : public hkbNode
{
public:
    hkbModifier(hkbNodeType c0) : hkbNode(c0), unk50((uint8_t)0x1) {}

    uint8_t unk50;   // 50
    uint8_t pad51[0x7];
};

struct hkbFootIkGains
{
    hkbFootIkGains() : unk00((uint32_t)0x3e4ccccd), unk04((uint32_t)0x3f800000), unk08((uint32_t)0x3f800000), unk0C((uint32_t)0x3f800000), unk10((uint32_t)0x3f800000), unk14((uint32_t)0x3f800000), unk18(0), unk1C((uint32_t)0x3f800000), unk20(0), unk24(0), unk28(0), unk2C((uint32_t)0x3f000000) {}

    uint32_t unk00;   // 00
    uint32_t unk04;   // 04
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
    uint32_t unk10;   // 10
    uint32_t unk14;   // 14
    uint32_t unk18;   // 18
    uint32_t unk1C;   // 1C
    uint32_t unk20;   // 20
    uint32_t unk24;   // 24
    uint32_t unk28;   // 28
    uint32_t unk2C;   // 2C
};

struct hkArray_hkbFootIkModifier_Leg_hkContainerHeapAll_e3c2
{
    hkArray_hkbFootIkModifier_Leg_hkContainerHeapAll_e3c2() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkBool
{
    hkBool() : unk00(0) {}

    uint8_t unk00;   // 00
};

struct hkBool_BD
{
    hkBool_BD() : unk00(0) {}

    uint8_t unk00;   // 00
};

struct hkBool_BE
{
    hkBool_BE() : unk00(0) {}

    uint8_t unk00;   // 00
};

struct hkBool_BF
{
    hkBool_BF() : unk00((uint8_t)0x1) {}

    uint8_t unk00;   // 00
};

struct hkEnum_enum_hkbFootIkModifier_AlignMode_signed_c_cedd
{
    hkEnum_enum_hkbFootIkModifier_AlignMode_signed_c_cedd() : unk00(0) {}

    uint8_t unk00;   // 00
    uint8_t pad01[0x7];
};

struct hkArray_hkbFootIkModifier_InternalLegData_hkCont_9fa6
{
    hkArray_hkbFootIkModifier_InternalLegData_hkCont_9fa6() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkBool_DC
{
    hkBool_DC() : unk00(0) {}

    uint8_t unk00;   // 00
};

struct hkBool_DD
{
    hkBool_DD() : unk00(0) {}

    uint8_t unk00;   // 00
    uint8_t pad01[0x2];
};

class hkbFootIkModifier : public hkbModifier
{
public:
    hkbFootIkModifier();

    hkbFootIkGains m_gains;   // 58 hkbFootIkGains
    hkArray_hkbFootIkModifier_Leg_hkContainerHeapAll_e3c2 m_legs;   // 88 hkArray<hkbFootIkModifier::Leg,hkContainerHeapAllocator>
    float m_raycastDistanceUp;   // 98
    float m_raycastDistanceDown;   // 9C
    float m_originalGroundHeightMS;   // A0
    float m_errorOut;   // A4
    float m_verticalOffset;   // A8
    unsigned int m_collisionFilterInfo;   // AC
    float m_forwardAlignFraction;   // B0
    float m_sidewaysAlignFraction;   // B4
    float m_sidewaysSampleWidth;   // B8
    hkBool m_useTrackData;   // BC hkBool
    hkBool_BD m_lockFeetWhenPlanted;   // BD hkBool
    hkBool_BE m_useCharacterUpVector;   // BE hkBool
    hkBool_BF m_keepSourceFootEndAboveGround;   // BF hkBool
    hkEnum_enum_hkbFootIkModifier_AlignMode_signed_c_cedd m_alignMode;   // C0 hkEnum<enum hkbFootIkModifier::AlignMode,signed char>
    hkArray_hkbFootIkModifier_InternalLegData_hkCont_9fa6 m_internalLegData;   // C8 hkArray<hkbFootIkModifier::InternalLegData,hkContainerHeapAllocator>
    float m_prevIsFootIkEnabled;   // D8
    hkBool_DC m_isSetUp;   // DC hkBool
    hkBool_DD m_isGroundPositionValid;   // DD hkBool
};

hkbFootIkModifier::hkbFootIkModifier()
    : hkbModifier((hkbNodeType)0x67), m_gains(), m_legs(), m_raycastDistanceUp(0.5f), m_raycastDistanceDown(0.8f), m_originalGroundHeightMS(0.0f), m_errorOut(0.0f), m_verticalOffset(0.0f), m_collisionFilterInfo((unsigned int)0x3), m_forwardAlignFraction(1.0f), m_sidewaysAlignFraction(0.0f), m_sidewaysSampleWidth(0.2f), m_useTrackData(), m_lockFeetWhenPlanted(), m_useCharacterUpVector(), m_keepSourceFootEndAboveGround(), m_alignMode(), m_internalLegData(), m_prevIsFootIkEnabled(0.0f), m_isSetUp(), m_isGroundPositionValid()
{
}
}   // namespace ns_hkbFootIkModifier_ctor_void

// @f4 0x141ed8ec0
#pragma push_macro("g_vectorfConstants")
namespace ns_hkbFootIkModifier_activate {
#define g_vectorfConstants g_vectorfConstants_2

class hkbContext;

struct hkbFootIkLeg {
  char m_pad0[0x78];
  float m_verticalError;
  short m_hipIndex, m_kneeIndex, m_ankleIndex;
  hkBool m_hitSomething, m_isPlantedMS, m_isOriginalAnkleTransformMSSet;
  char m_pad1[0x90 - 0x85];
};

struct hkbFootIkInternalLegData {
  hkVector4f m_groundPosition;
  void *m_footIkSolver;
  hkbFootIkInternalLegData() : m_groundPosition(hkVector4f::getZero()), m_footIkSolver(0) {}
};

class hkbFootIkModifier {
public:
  virtual void activate(const hkbContext &context);
  char m_pad0[0x88 - 8];
  hkArray<hkbFootIkLeg> m_legs;
  float m_raycastDistanceUp;
  float m_raycastDistanceDown;
  float m_originalGroundHeightMS;
  float m_errorOut;
  float m_verticalOffset;
  char m_pad1[0xc8 - 0xac];
  hkArray<hkbFootIkInternalLegData> m_internalLegData;
  float m_prevIsFootIkEnabled;
  hkBool m_isSetUp;
  hkBool m_isGroundPositionValid;
};

// src: PC_PDB_2019 0x141ed8ec0
void hkbFootIkModifier::activate(const hkbContext &context) {
  const int numLegs = m_legs.getSize();
  m_internalLegData.setSize(numLegs);
  for (int i = 0; i < numLegs; i++) {
    m_internalLegData[i].m_footIkSolver = 0;
    hkbFootIkLeg &leg = m_legs[i];
    leg.m_isPlantedMS = false;
    leg.m_hitSomething = false;
    leg.m_verticalError = 0.0f;
  }
  m_isGroundPositionValid = false;
  m_errorOut = 0.0f;
  m_verticalOffset = 0.0f;
}
}   // namespace ns_hkbFootIkModifier_activate
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141edd0d0
namespace ns_hkbFootIkModifier_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbFootIkModifier_dtor(void* self);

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
    hkbFootIkModifier_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xe0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbFootIkModifier_scalar_deleting_dtor

// @f4 0x141edd130
namespace ns_hkArrayBase_hkbFootIkModifier_InternalLegData_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141edd130)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_hkbFootIkModifier_InternalLegData_clearAndDeallocate

// @f4 0x141edd190
namespace ns_hkArrayBase_hkbFootIkModifier_Leg_clearAndDeallocate {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

namespace hkArrayUtil
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    // src: PC_PDB_2019 0x141edd190
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkVector4f
{
public:
    __m128 m_quad;
};

struct hkBool
{
    char m_bool;
};

class hkbEventPayload : public hkReferencedObject
{
};

class hkbEventBase
{
public:
    int                       m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
};

class hkQsTransformf
{
public:
    hkVector4f m_translation;
    hkVector4f m_rotation;
    hkVector4f m_scale;
};

typedef short hkInt16;

class hkbFootIkModifier
{
public:
    struct Leg
    {
        hkQsTransformf   m_originalAnkleTransformMS;
        hkVector4f       m_kneeAxisLS;
        hkVector4f       m_footEndLS;
        hkbEventProperty m_ungroundedEvent;
        float            m_footPlantedAnkleHeightMS;
        float            m_footRaisedAnkleHeightMS;
        float            m_maxAnkleHeightMS;
        float            m_minAnkleHeightMS;
        float            m_maxKneeAngleDegrees;
        float            m_minKneeAngleDegrees;
        float            m_verticalError;
        float            m_maxAnkleAngleDegrees;
        hkInt16          m_hipIndex;
        hkInt16          m_kneeIndex;
        hkInt16          m_ankleIndex;
        hkBool           m_hitSomething;
        hkBool           m_isPlantedMS;
        hkBool           m_isOriginalAnkleTransformMSSet;
    };
};

template void hkArrayBase<hkbFootIkModifier::Leg>::_clearAndDeallocate(hkMemoryAllocator& alloc);
}   // namespace ns_hkArrayBase_hkbFootIkModifier_Leg_clearAndDeallocate

// @f4 0x141edd270
namespace ns_hkArrayBase_hkbFootIkModifier_InternalLegData_reserve {
struct HashSlot_141ed2640;
struct HashTable_141ed2640;

struct HashSlot_141edd270
{
    uint32_t value;
};

struct HashTable_141edd270
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_141ed2640*,void*,HashTable_141ed2640*,int,int);

HashSlot_141edd270* hkArrayBase_hkbFootIkModifier_InternalLegData_reserve(HashTable_141edd270* table, HashSlot_141edd270* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_141ed2640*)slot, key, (HashTable_141ed2640*)table, capacity, 0x20);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkbFootIkModifier_InternalLegData_reserve

// @f4 0x141edd2c0
namespace ns_hkArrayBase_hkbFootIkModifier_Leg_reserve {
struct HashSlot_141ed2640;
struct HashTable_141ed2640;

struct HashSlot_141edd2c0
{
    uint32_t value;
};

struct HashTable_141edd2c0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_141ed2640*, void*, HashTable_141ed2640*, int, int);

HashSlot_141edd2c0* hkArrayBase_hkbFootIkModifier_Leg_reserve(HashTable_141edd2c0* table, HashSlot_141edd2c0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(reinterpret_cast<HashSlot_141ed2640*>(slot), key, reinterpret_cast<HashTable_141ed2640*>(table), capacity, 0x90);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkbFootIkModifier_Leg_reserve

// @f4 0x141edd310
namespace ns_hkArrayBase_hkbFootIkModifier_InternalLegData_setSize {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    // Resizes to n elements, destroying removed ones and default-constructing new ones.
    // src: PC_PDB_2019 0x141edd310
    void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    hkArray()
    {
        this->m_data = 0;
        this->m_size = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};


class hkVector4f
{
public:
    hkVector4f() {}
    hkVector4f(const hkVector4f& v) : m_quad(v.m_quad) {}

    __m128 m_quad;
};

// An hkVector4f constant in the game's data (the default ground position).
extern const hkVector4f g_vectorfConstants_2_m128_f32_0;

class hkaFootPlacementIkSolver;

class hkbFootIkModifier
{
public:
    struct InternalLegData
    {
        InternalLegData() : m_groundPosition(g_vectorfConstants_2_m128_f32_0), m_footIkSolver(0) {}

        hkVector4f                m_groundPosition;
        hkaFootPlacementIkSolver* m_footIkSolver;
    };
};

template void hkArrayBase<hkbFootIkModifier::InternalLegData>::_setSize(hkMemoryAllocator& alloc, int n);
}   // namespace ns_hkArrayBase_hkbFootIkModifier_InternalLegData_setSize

// @f4 0x141edd3a0
namespace ns_hkArrayBase_hkbFootIkModifier_Leg_clear {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

namespace hkArrayUtil
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Destroys the elements.
    // src: PC_PDB_2019 0x141edd3a0
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkVector4f
{
public:
    __m128 m_quad;
};

struct hkBool
{
    char m_bool;
};

class hkbEventPayload : public hkReferencedObject
{
};

class hkbEventBase
{
public:
    int                       m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
};

class hkQsTransformf
{
public:
    hkVector4f m_translation;
    hkVector4f m_rotation;
    hkVector4f m_scale;
};

typedef short hkInt16;

class hkbFootIkModifier
{
public:
    struct Leg
    {
        hkQsTransformf   m_originalAnkleTransformMS;
        hkVector4f       m_kneeAxisLS;
        hkVector4f       m_footEndLS;
        hkbEventProperty m_ungroundedEvent;
        float            m_footPlantedAnkleHeightMS;
        float            m_footRaisedAnkleHeightMS;
        float            m_maxAnkleHeightMS;
        float            m_minAnkleHeightMS;
        float            m_maxKneeAngleDegrees;
        float            m_minKneeAngleDegrees;
        float            m_verticalError;
        float            m_maxAnkleAngleDegrees;
        hkInt16          m_hipIndex;
        hkInt16          m_kneeIndex;
        hkInt16          m_ankleIndex;
        hkBool           m_hitSomething;
        hkBool           m_isPlantedMS;
        hkBool           m_isOriginalAnkleTransformMSSet;
    };
};

template void hkArrayBase<hkbFootIkModifier::Leg>::clear();
}   // namespace ns_hkArrayBase_hkbFootIkModifier_Leg_clear

// @f4 0x141edd460
namespace ns_hkArray_clearAndDeallocate_hkbFootIkModifier {
// src: PC_PDB_2019 0x140060630 (twin 0x141edd460)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hkbFootIkModifier

// @f4 0x141edd4c0
namespace ns_hkArray_clearAndDeallocate_hkbFootIkModifier_2 {
// src: PC_PDB_2019 0x141edd4c0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hkReferencedObject
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void DeleteThis() const;

	union
	{
		mutable volatile long m_memSizeAndRefCount;
		struct
		{
			unsigned short m_refCount;
			unsigned short m_memSize;
		};
	};

	void removeReference() const
	{
		if (m_memSize == 0)
			return;
		for (;;)
		{
			long old = m_memSizeAndRefCount;
			long value = (long)((((unsigned int)old - 1) ^ (unsigned int)old) & 0xFFFF) ^ old;
			if (_InterlockedCompareExchange(&m_memSizeAndRefCount, value, old) == old)
			{
				if ((unsigned short)value == 0)
					DeleteThis();
				break;
			}
		}
	}
};

struct Elem
{
	char m_head[88];
	hkReferencedObject* m_ref;
	char m_tail[48];

	~Elem()
	{
		if (m_ref != 0)
			m_ref->removeReference();
		m_ref = 0;
	}
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x141edd4c0
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArray<Elem, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_clearAndDeallocate_hkbFootIkModifier_2

// @f4 0x141edd590
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkArrayBase_hkbFootIkModifier_Leg_copy {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 0x141edd590

struct hkbEventPayload : hkReferencedObject
{
};

struct hkbEventProperty
{
    int m_id;
    int m_reserved;
    hkbEventPayload* m_payload;

    __forceinline void operator=(const hkbEventProperty& other)
    {
        m_id = other.m_id;
        hkbEventPayload* newPayload = other.m_payload;
        if (newPayload)
            newPayload->addReference();
        if (m_payload)
            m_payload->removeReference();
        m_payload = newPayload;
    }
};

namespace hkbFootIkModifier
{
    struct Leg
    {
        hkQsTransformf m_originalAnkleTransformMS;
        hkVector4f m_kneeAxisLS;
        hkVector4f m_footEndLS;
        hkbEventProperty m_ungroundedEvent;
        float m_footPlantedAnkleHeightMS;
        float m_footRaisedAnkleHeightMS;
        float m_maxAnkleHeightMS;
        float m_minAnkleHeightMS;
        float m_maxKneeAngleDegrees;
        float m_minKneeAngleDegrees;
        float m_verticalError;
        short m_hipIndex;
        short m_kneeIndex;
        short m_ankleIndex;
        char m_hitSomething;
        char m_isPlantedMS;
        char m_isOriginalAnkleTransformMSSet;
    };
}

void hkArrayBase_hkbFootIkModifier_Leg_copy(hkbFootIkModifier::Leg* dst, const hkbFootIkModifier::Leg* src, int count)
{
    for (int i = 0; i < count; ++i)
        dst[i] = src[i];
}
}   // namespace ns_hkArrayBase_hkbFootIkModifier_Leg_copy
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141edd8a0
namespace ns_hkArray_setSize_hkbFootIkModifier {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
extern __m128 g_vectorfConstants_2_m128_f32_0;

struct hkContainerHeapAllocator
{
};

enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult
{
    hkResult(hkResultEnum value) : m_enum(value) {}
    hkResultEnum m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
};

namespace hkbFootIkModifier
{
struct InternalLegData
{
    __m128 m_values;
    unsigned __int64 m_zero;
    unsigned __int64 m_pad;

    InternalLegData()
    {
        _mm_store_ps(reinterpret_cast<float*>(this), g_vectorfConstants_2_m128_f32_0);
        m_zero = 0;
    }
};
}

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    void setSize(int size);
};

// src: PC_PDB_2019 0x141edd8a0
template <>
void hkArray<hkbFootIkModifier::InternalLegData, hkContainerHeapAllocator>::setSize(int size)
{
    int capacity = m_capacityAndFlags & 0x3fffffff;
    if (capacity < size)
    {
        int doubled = capacity + capacity;
        int newCapacity = (size < doubled) ? doubled : size;
        hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, newCapacity, sizeof(hkbFootIkModifier::InternalLegData));
    }
    int count = size - m_size;
    hkbFootIkModifier::InternalLegData* dest = m_data + m_size;
    for (int i = 0; i < count; ++i)
    {
        new (dest + i) hkbFootIkModifier::InternalLegData();
    }
    m_size = size;
}
}   // namespace ns_hkArray_setSize_hkbFootIkModifier
