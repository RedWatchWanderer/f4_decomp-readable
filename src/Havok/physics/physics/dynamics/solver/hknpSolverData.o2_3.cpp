// Functions of Havok/physics/physics/dynamics/solver/hknpSolverData in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>
#include <stdint.h>

// @f4 0x1418f6680
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkArrayBase_hknpCsContactJacRange_setSize {
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif


class hknpCsContactJacRange
{
public:
    hknpCsContactJacRange()
    {
        m_headerHi = 0;
        m_headerLo = 0;
        m_contactPtr = 0;
        m_activeFlag = 0;
        m_acc0 = 0;
        m_acc1 = 0;
        m_acc2 = 0;
    }

    uint8_t pad00[0x0c];
    uint16_t m_headerLo;
    uint16_t m_headerHi;
    uint64_t m_contactPtr;
    uint8_t pad18[0x08];
    uint8_t m_activeFlag;
    uint8_t pad21[0x1b];
    uint32_t m_acc0;
    uint32_t m_acc1;
    uint32_t m_acc2;
    uint8_t pad48[0x08];
};

struct hknpCsContactJacRangeArray : public hkArrayBase<hknpCsContactJacRange>
{
    using hkArrayBase<hknpCsContactJacRange>::m_data;
    using hkArrayBase<hknpCsContactJacRange>::m_size;
    using hkArrayBase<hknpCsContactJacRange>::m_capacityAndFlags;
};

// src: PC_PDB_2019 0x1418f6680
void hkArrayBase_hknpCsContactJacRange_setSize(hkArrayBase<hknpCsContactJacRange>* self, hkMemoryAllocator& alloc, int n)
{
    hknpCsContactJacRangeArray* arr = static_cast<hknpCsContactJacRangeArray*>(self);
    const int capacity = static_cast<int>(arr->m_capacityAndFlags & 0x3FFFFFFF);
    if (capacity < n)
    {
        int cap2 = 2 * capacity;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, self, newSize, static_cast<int>(sizeof(hknpCsContactJacRange)));
    }

    int oldSize = arr->m_size;
    int count = n - oldSize;
    hknpCsContactJacRange* dst = arr->m_data + oldSize;
    for (int i = 0; i < count; ++i)
    {
        ::new (dst + i) hknpCsContactJacRange();
    }
    arr->m_size = n;
}
}   // namespace ns_hkArrayBase_hknpCsContactJacRange_setSize
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
