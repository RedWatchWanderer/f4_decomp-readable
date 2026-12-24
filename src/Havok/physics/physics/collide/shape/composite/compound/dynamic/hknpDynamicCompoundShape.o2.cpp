// Functions of Havok/physics/physics/collide/shape/composite/compound/dynamic/hknpDynamicCompoundShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14165d000
namespace ns_hkHandle_short_32767_hknpShapeInstanceIdDiscriminant_invalid {
struct Object;

struct Object
{
    unsigned short m0; // +0x0
};


Object* hkHandle_short_32767_hknpShapeInstanceIdDiscriminant_invalid(Object* apArg1)
{
    apArg1->m0 = 0x7fff;
    return apArg1;
}
}   // namespace ns_hkHandle_short_32767_hknpShapeInstanceIdDiscriminant_invalid

// @f4 0x14165d010
namespace ns_hkFreeListArray_isFull {
struct hknpShapeInstanceIdDiscriminant;

// A handle into a free-list array: an index with a discriminant that tells handles of different
// arrays apart.
template <class T, T Value, class D>
struct hkHandle;

struct hknpShapeInstance;

// A free list of shape instances; the index of the first free entry is -1 when none is left.
template <class T, class Handle, int N, class T2>
class hkFreeListArray
{
public:
    unsigned int isFull() const;

private:
    uint8_t Storage[0x10];          // the element storage; not touched here
    int     m_firstFree;            // 0x10
};

template <class T, class Handle, int N, class T2>
unsigned int hkFreeListArray<T, Handle, N, T2>::isFull() const
{
    return m_firstFree == -1;
}

template class hkFreeListArray<hknpShapeInstance,
                               hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant>,
                               8,
                               hknpShapeInstance>;

// src: PC_PDB_2019 0x14165d010
}   // namespace ns_hkFreeListArray_isFull

// @f4 0x14165d020
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkFreeListArray_release_hkHandle_short_32767_hknpShapeInstanceIdDiscriminant {
#define HK_FORCE_INLINE __forceinline

// src: PC_PDB_2019 0x14165d020
// hkFreeListArray<hknpShapeInstance, ...>::release: destroys the instance in the slot, resets it to a default
// instance, marks it empty and links it into the free list.

// src: Havok (hkVector4f)
struct hkVector4f
{
    __m128 m_quad;
};

// src: Havok (hkTransformf)
struct hkTransformf
{
    hkVector4f m_rotation[3];     // 00
    hkVector4f m_translation;     // 30
};

extern __m128 g_vectorfConstants_29_m128_f32_0;   // (1, 0, 0, 0)
extern __m128 g_vectorfConstants_30_m128_f32_0;   // (0, 1, 0, 0)
extern __m128 g_vectorfConstants_31_m128_f32_0;   // (0, 0, 1, 0)
extern __m128 g_vectorfConstants_32_m128_f32_0;   // (0, 0, 0, 1)
extern __m128 g_vectorfConstants_3_m128_f32_0;   // (1, 1, 1, 1)

// hkString::memSet (src: Havok; the address is bound under another name)
void hkString_memSet(void* dst, int c, int n) throw();

// src: Havok (hkReferencedObject, reduced: 16-bit reference count in the low half of the word at +8, memory size
// and flags in the high half; a size of 0 marks an object that is never freed)
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void deleteThisReferencedObject() const;   // slot 3

    HK_FORCE_INLINE void removeReference() const
    {
        if (m_memSizeAndFlags != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_countAndSize;
                newValue = ((oldValue - 1) ^ oldValue) & 0xffff ^ oldValue;
            } while (_InterlockedCompareExchange(&m_countAndSize, newValue, oldValue) != oldValue);
            if ((short)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        mutable volatile long m_countAndSize;   // 08
        struct
        {
            short m_referenceCount;             // 08
            unsigned short m_memSizeAndFlags;   // 0a
        };
    };
};

// src: Havok (hkRefPtr<T>)
template <class T>
class hkRefPtr
{
public:
    HK_FORCE_INLINE ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

class hknpShape : public hkReferencedObject
{
};

// src: Havok (hkHandle)
template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE value() const { return m_value; }

    TYPE m_value;
};

struct hknpShapeInstanceIdDiscriminant
{
};

typedef hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant> hknpShapeInstanceId;

// src: Havok (hknpShapeInstance, reduced)
struct hknpShapeInstance
{
    HK_FORCE_INLINE hknpShapeInstance()
    {
        _mm_storeu_ps((float*)&m_transform.m_rotation[0], g_vectorfConstants_29_m128_f32_0);
        _mm_storeu_ps((float*)&m_transform.m_rotation[1], g_vectorfConstants_30_m128_f32_0);
        _mm_storeu_ps((float*)&m_transform.m_rotation[2], g_vectorfConstants_31_m128_f32_0);
        _mm_storeu_ps((float*)&m_transform.m_translation, g_vectorfConstants_32_m128_f32_0);
        _mm_storeu_ps((float*)&m_scale, g_vectorfConstants_3_m128_f32_0);
        m_shape.m_pntr = 0;
        m_shapeTag = -1;
        m_transform.m_rotation[0].m_quad.m128_i32[3] = 0x3f000040;
        hkString_memSet(m_padding, 0, sizeof(m_padding));
    }

    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}

    static HK_FORCE_INLINE void setEmpty(hknpShapeInstance& element, unsigned int next)
    {
        new (&element) hknpShapeInstance();
        element.m_padding[4] = 0xff;
        *(unsigned int*)element.m_padding = next;
    }

    hkTransformf m_transform;               // 00
    hkVector4f m_scale;                         // 40
    hkRefPtr<const hknpShape> m_shape;      // 50
    int m_shapeTag;                         // 58
    unsigned char m_padding[30];            // 5c
};

// src: Havok (hkFreeListArrayElement<T>)
template <typename T>
struct hkFreeListArrayElement
{
    T m_element;
};

// src: Havok (hkArray<T>, reduced)
template <typename T>
struct hkArray
{
    T& operator[](int i) { return m_data[i]; }

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkFreeListArray)
template <typename T, typename INDEX, int GROWTH, typename OPS>
struct hkFreeListArray
{
    void release(INDEX index);

    hkArray<hkFreeListArrayElement<T> > m_elements;    // 00
    int m_firstFree;                                    // 10
};

template <typename T, typename INDEX, int GROWTH, typename OPS>
void hkFreeListArray<T, INDEX, GROWTH, OPS>::release(INDEX index)
{
    T& element = m_elements[index.value()].m_element;
    element.~T();
    OPS::setEmpty(element, m_firstFree);
    m_firstFree = index.value();
}

template struct hkFreeListArray<hknpShapeInstance, hknpShapeInstanceId, 8, hknpShapeInstance>;
}   // namespace ns_hkFreeListArray_release_hkHandle_short_32767_hknpShapeInstanceIdDiscriminant
#pragma pop_macro("HK_FORCE_INLINE")
