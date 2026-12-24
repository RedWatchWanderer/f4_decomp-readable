// Functions of Havok/physics/physics/dynamics/simulation/spacesplitter/hknpSpaceSplitter in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1417786c0
namespace ns_hknpSpaceSplitter_dtor {
class hkMemoryAllocator
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern void* hkContainerHeapAllocator_s_alloc[];

struct hkContainerHeapAllocator
{
};

template <class Element>
class hkArrayBase
{
public:
    ~hkArrayBase()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
        {
            int cap = (m_capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(Element));
            reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->bufFree(m_data, cap);
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int>(0x80000000);
    }

protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hknpSpaceSplitter : public hkBaseObject
{
public:
    virtual ~hknpSpaceSplitter();

    hkArray<uint16_t, hkContainerHeapAllocator> m_cells;
};

// src: PC_PDB_2019 0x1417786c0
hknpSpaceSplitter::~hknpSpaceSplitter()
{
}
}   // namespace ns_hknpSpaceSplitter_dtor
