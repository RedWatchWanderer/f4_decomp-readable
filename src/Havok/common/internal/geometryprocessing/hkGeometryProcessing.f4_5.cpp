// Functions of Havok/common/internal/geometryprocessing/hkGeometryProcessing in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14180bd80
namespace ns_hkGeometryProcessing_HashTable_ctor_hkGeometryProcessing {
namespace hkGeometryProcessingInternals
{
    // An edge key and the value stored for it (12 bytes).
    struct HashedEdgeValue
    {
        int m_vertexA;
        int m_vertexB;
        int m_value;
    };
}

struct hkGeometryProcessing
{
    // A table of buckets, each an array of the items whose hash falls into it.
    template <typename T, typename ALLOCATOR>
    struct HashTable
    {
        HashTable(int numBuckets);

        hkArray<hkArray<T, ALLOCATOR>, ALLOCATOR> m_buckets;
        int m_numItems;
    };
};

// src: PC_PDB_2019 0x14180bd80
template <typename T, typename ALLOCATOR>
hkGeometryProcessing::HashTable<T, ALLOCATOR>::HashTable(int numBuckets) : m_numItems(0)
{
    m_buckets.clear();
    m_numItems = 0;
    m_buckets.setSize(numBuckets);
    for (int i = 0; i < numBuckets; i++)
    {
        m_buckets[i].clear();
    }
}

template struct hkGeometryProcessing::HashTable<hkGeometryProcessingInternals::HashedEdgeValue, hkContainerHeapAllocator>;
}   // namespace ns_hkGeometryProcessing_HashTable_ctor_hkGeometryProcessing
