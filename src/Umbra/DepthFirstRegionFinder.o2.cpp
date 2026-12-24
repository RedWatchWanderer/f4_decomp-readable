// Functions of Umbra/DepthFirstRegionFinder in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <xmmintrin.h>
#include <float.h>
#include <new>
#include <stdint.h>
#include <emmintrin.h>

// @f4 0x1428a89c0
namespace ns_Umbra_DepthFirstRegionFinder_dtor {
namespace Umbra
{
class StackAlloc
{
 public:
    void deallocate(void* memory);

 private:
    unsigned char m_data[0x28];
};

class ArrayMapper
{
 public:
    ~ArrayMapper();

 private:
    unsigned char m_data[0x38];
};

class QueryContext
{
 public:
    StackAlloc* getAllocator()
    {
        return &m_allocator;
    }

 private:
    void* m_state;
    StackAlloc m_allocator;
};

class DepthFirstRegionFinder
{
 public:
    ~DepthFirstRegionFinder();

 private:
    QueryContext* m_query;
    unsigned char m_pad8[8];
    ArrayMapper m_mapperA;
    ArrayMapper m_mapperB;
    unsigned char m_pad80[0x13938 - 0x80];
    int* m_stack;
};

// src: PDB 1.10.155 0x1428a89c0 (Umbra::DepthFirstRegionFinder::~DepthFirstRegionFinder)
DepthFirstRegionFinder::~DepthFirstRegionFinder()
{
    if (m_stack)
        m_query->getAllocator()->deallocate((char*)m_stack - 16);
}
}
}   // namespace ns_Umbra_DepthFirstRegionFinder_dtor
