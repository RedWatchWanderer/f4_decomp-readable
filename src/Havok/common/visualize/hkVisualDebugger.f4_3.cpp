// Functions of Havok/common/visualize/hkVisualDebugger in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x1419c7b50
namespace ns_hkArray_hkStringPtr_hkContainerHeapAllocator_expandOne {
class hkStringPtr
{
public:
    hkStringPtr();

private:
    const char* m_stringAndFlag;
};

class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator {};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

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
    Element& expandOne();
};

// src: PC_PDB_2019 0x1419c7b50
template <>
hkStringPtr& hkArray<hkStringPtr, hkContainerHeapAllocator>::expandOne()
{
    const int capacityMask = 0x3fffffff;
    if (m_size == (m_capacityAndFlags & capacityMask))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hkStringPtr));
    new (m_data + m_size) hkStringPtr;
    return m_data[m_size++];
}
}   // namespace ns_hkArray_hkStringPtr_hkContainerHeapAllocator_expandOne
