// Functions of Umbra/StaticHeap in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <float.h>
#include <math.h>
#include <xmmintrin.h>

// @f4 0x14290f400
namespace ns_Umbra_StaticHeap_float_Umbra_ClusterPathNode_2000_removeFirst {
struct HeapItem
{
    int32_t first;
    int32_t second;
};

class MinHeap
{
public:
    void Umbra_StaticHeap_float_Umbra_ClusterPathNode_2000_removeFirst();

    int32_t m_count;
    float m_keys[2000];
    HeapItem m_values[2000];
};

void MinHeap::Umbra_StaticHeap_float_Umbra_ClusterPathNode_2000_removeFirst()
{
    if (--m_count == 0)
    {
        return;
    }

    int32_t lastIndex = m_count;
    float* keys = m_keys;
    HeapItem* values = m_values;
    float lastKey = keys[lastIndex];
    HeapItem lastValue = values[lastIndex];
    int32_t holeIndex = 0;

    for (int32_t childIndex = 1; childIndex < lastIndex; childIndex = childIndex * 2 + 1)
    {
        if (childIndex + 1 < lastIndex && keys[childIndex] >= keys[childIndex + 1])
        {
            ++childIndex;
        }
        if (keys[childIndex] >= lastKey)
        {
            break;
        }
        keys[holeIndex] = keys[childIndex];
        values[holeIndex] = values[childIndex];
        holeIndex = childIndex;
    }

    keys[holeIndex] = lastKey;
    values[holeIndex] = lastValue;
}
}   // namespace ns_Umbra_StaticHeap_float_Umbra_ClusterPathNode_2000_removeFirst
