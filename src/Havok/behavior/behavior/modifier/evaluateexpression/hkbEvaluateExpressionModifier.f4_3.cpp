// Functions of Havok/behavior/behavior/modifier/evaluateexpression/hkbEvaluateExpressionModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <new>
#include <intrin.h>
#include "havok_base.h"

// @f4 0x141ed23a0
#pragma push_macro("s_alloc")
namespace ns_hkArray_hkbExpressionData_hkContainerHeapAllocator_operator_assign {
extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];
#define s_alloc hkContainerHeapAllocator_s_alloc

struct hkbExpressionData
{
	hkStringPtr m_expression;
	int m_i0;
	int m_i1;
	char m_c0;
	char m_c1;
	char m_c2;
};

// src: PC_PDB_2019 0x141ed23a0
hkArray<hkbExpressionData,hkContainerHeapAllocator>& hkArray_hkbExpressionData_hkContainerHeapAllocator_operator_assign(hkArray<hkbExpressionData,hkContainerHeapAllocator>* self, hkArray<hkbExpressionData,hkContainerHeapAllocator> const* a)
{
	*self = *a;
	return *self;
}
}   // namespace ns_hkArray_hkbExpressionData_hkContainerHeapAllocator_operator_assign
#pragma pop_macro("s_alloc")

// @f4 0x141ed27c0
namespace ns_hkArrayBase_hkbExpressionData_copyFromArray {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int32_t numBytes) = 0;
    virtual void blockFree(void* p, int32_t numBytes) = 0;
    virtual void* bufAlloc(int32_t& reqNumBytesInOut) = 0;
    virtual void bufFree(void* p, int32_t numBytes) = 0;
};

struct hkResult {
    int32_t m_enum;
    hkResult() {}
};

struct hkArrayUtil {
    static hkResult __cdecl _reserve(hkMemoryAllocator& a, void* array, int32_t reqElem, int32_t sizeElem);
};

class hkStringPtr {
public:
    const char* m_stringAndFlag;
    hkStringPtr();
    hkStringPtr(const hkStringPtr& other);
    ~hkStringPtr();
    hkStringPtr& operator=(const hkStringPtr& other);
};

namespace hkTrait {
template <bool B>
struct TraitBool {};
}

template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    static __forceinline void destruct(T* p, int32_t n)
    {
        for (int32_t i = n - 1; i >= 0; --i) {
            p[i].~T();
        }
    }

    static __forceinline void copy(T* dst, const T* src, int32_t n)
    {
        for (int32_t i = 0; i < n; ++i) {
            dst[i] = src[i];
        }
    }

    static __forceinline void construct(T* dst, const T* src, int32_t n)
    {
        for (int32_t i = 0; i < n; ++i) {
            new (&dst[i]) T(src[i]);
        }
    }

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& a, const hkArrayBase& other, hkTrait::TraitBool<false>);
    hkArrayBase& copyFromArray(hkMemoryAllocator& a, const hkArrayBase& other, hkTrait::TraitBool<true>);
};

struct hkbExpressionData {
    hkStringPtr m_expression;
    int32_t m_assignmentVariableIndex;
    int32_t m_assignmentEventIndex;
    uint8_t m_eventMode;
    uint8_t m_raisedEvent;
    uint8_t m_wasTrueInPreviousFrame;
};

// src: PC_PDB_2019 0x141ed27c0
template <>
hkArrayBase<hkbExpressionData>&
hkArrayBase<hkbExpressionData>::copyFromArray(
    hkMemoryAllocator& a,
    const hkArrayBase<hkbExpressionData>& other,
    hkTrait::TraitBool<false>)
{
    int32_t oldSize = m_size;
    int32_t newSize = other.m_size;
    int32_t common = (newSize > oldSize) ? oldSize : newSize;
    int32_t cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int32_t cap2 = 2 * cap;
        int32_t nextCap = (newSize < cap2) ? cap2 : newSize;
        hkArrayUtil::_reserve(a, this, nextCap, sizeof(hkbExpressionData));
    }
    destruct(m_data + newSize, oldSize - newSize);
    copy(m_data, other.m_data, common);
    construct(m_data + common, other.m_data + common, newSize - common);
    m_size = newSize;
    return *this;
}
}   // namespace ns_hkArrayBase_hkbExpressionData_copyFromArray
