// Functions of bsshader/BSPackedCombinedGeomDataExtra in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "NiPoint3.h"
#include <new>
#include <xmmintrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include "BSTAlignedHeapArrayAllocatorBase.h"
#include "BSScrapArray.h"
#include "BSTArray.inl"

// @f4 0x1428490d0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_GeomData {
class __declspec(align(16)) NiMatrix3 {
public:
    float m_pEntry[3][4];
    NiMatrix3() {}
    NiMatrix3(const NiMatrix3& other)
    {
        _mm_store_ps(m_pEntry[0], _mm_load_ps(other.m_pEntry[0]));
        _mm_store_ps(m_pEntry[1], _mm_load_ps(other.m_pEntry[1]));
        _mm_store_ps(m_pEntry[2], _mm_load_ps(other.m_pEntry[2]));
    }
};

class __declspec(align(16)) NiTransform {
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
    NiTransform(const NiTransform& other)
        : m_Rotate(other.m_Rotate), m_fScale(1.0f)
    {
        _mm_store_ps(&m_Translate.x, _mm_load_ps(&other.m_Translate.x));
    }
};

class NiBound {
public:
    NiPoint3 m_kCenter;
    union {
        float m_fRadius;
        int m_iRadiusAsInt;
    };
    NiBound(const NiBound& other)
        : m_kCenter(other.m_kCenter), m_fRadius(other.m_fRadius) { m_iRadiusAsInt = other.m_iRadiusAsInt; }
};

class BSPackedCombinedGeomDataExtra {
public:
    struct __declspec(align(16)) GeomData {
        NiTransform Transform;
        NiBound BoundingObject;
        float LookupScale;
        GeomData(const GeomData& other)
            : Transform(other.Transform), BoundingObject(other.BoundingObject), LookupScale(other.LookupScale) {}
    };
};


template<unsigned int Alignment>
class BSTAlignedHeapArrayAllocator {
public:
    class Allocator;
    class AllocatorFunctor : public BSTArrayBase::IAllocatorFunctor {
    public:
        Allocator* allocator;
        AllocatorFunctor(Allocator* value) : allocator(value) {}
        bool Allocate(unsigned int, unsigned int);
        bool Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
        void Deallocate();
    };
};

template<unsigned int Alignment>
class BSTAlignedHeapArrayAllocator<Alignment>::Allocator : public BSTAlignedHeapArrayAllocatorBase {};

template<class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    unsigned int Add(const T& aValue);
};

extern const void* const BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable;
unsigned int BSTArrayBase_AddUninitialized(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& functor, unsigned int count, unsigned int elemSize);

// src: PC_PDB_2019 0x1428490d0
template<>
unsigned int BSTArray<BSPackedCombinedGeomDataExtra::GeomData, BSTAlignedHeapArrayAllocator<16>::Allocator>::Add(const BSPackedCombinedGeomDataExtra::GeomData& aValue)
{
    unsigned int uiCapacity = iAllocSize;
    BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor functor(static_cast<BSTAlignedHeapArrayAllocator<16>::Allocator*>(this));
    unsigned int index = AddUninitialized(functor, uiCapacity, sizeof(BSPackedCombinedGeomDataExtra::GeomData));
    if (index != (unsigned int)-1) {
        new (static_cast<BSPackedCombinedGeomDataExtra::GeomData*>(pBuffer) + index) BSPackedCombinedGeomDataExtra::GeomData(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_GeomData

// @f4 0x142849180  bscore/BSTArray.inl:616
namespace ns_BSTArray_Add_ShapeData {
struct ShapeData {
    uint64_t f[5];   // size 0x28
};
}   // namespace ns_BSTArray_Add_ShapeData
template unsigned int BSTArray<ns_BSTArray_Add_ShapeData::ShapeData, BSTArrayHeapAllocator>::Add();

// @f4 0x142849250  bscore/BSTArray.inl:714
namespace ns_BSTArray_bool_BSScrapArrayAllocator_AddN {

bool BSTArrayBase_SetAllocSize(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t AddN(const T& aValue, uint32_t aiHowMany);
};

// src: PC_PDB_2019 0x142849250
template <class T, class Allocator>
uint32_t BSTArray<T, Allocator>::AddN(const T& aValue, uint32_t aiHowMany)
{
    uint32_t ipreviousSize = size;
    BSTArrayAllocatorFunctor<Allocator> functor(this);
    if (!BSTArrayBase_SetAllocSize(this, functor, this->capacity, ipreviousSize + aiHowMany, 1))
        return 0xffffffff;
    T* item = (T*)this->data + size;
    for (uint32_t i = 0; i < aiHowMany; ++i, ++item)
    {
        if (item)
            *item = aValue;
    }
    size += aiHowMany;
    return ipreviousSize;
}

template uint32_t BSTArray<bool, BSScrapArrayAllocator>::AddN(const bool&, uint32_t);
}   // namespace ns_BSTArray_bool_BSScrapArrayAllocator_AddN

// @f4 0x142849340  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_ShapeData {
struct ShapeData {
    uint64_t f[5];   // size 0x28
};
}   // namespace ns_BSTArray_AddUninitialized_ShapeData
template unsigned int BSTArray<ns_BSTArray_AddUninitialized_ShapeData::ShapeData, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x142849d30  bscore/BSTArray.inl:451
namespace ns_BSTArray_SetAllocSize_BSPackedCombinedGeomDataExtra {
struct ShapeData {
    uint64_t f[5];   // size 0x28
};
}   // namespace ns_BSTArray_SetAllocSize_BSPackedCombinedGeomDataExtra
template bool BSTArray<ns_BSTArray_SetAllocSize_BSPackedCombinedGeomDataExtra::ShapeData, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);

// @f4 0x142849db0  bscore/BSTArray.inl:451
template bool BSTArray<bool, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
