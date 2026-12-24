// Functions of Havok/cloth/internal/cloth/utilities/landscape/hclLandscapeUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkAabb16.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141fbe170
namespace ns_hclAabb16Sorter_sort {
// src: PC_PDB_2019 0x141fbe170
class hclAabb16Sorter
{
public:
    static void sort(int numEntries, hkAabb16* __restrict aabbs);
};

// src: PC_PDB_2019 0x141fbe170
void hclAabb16Sorter::sort(int numEntries, hkAabb16* __restrict aabbs)
{
    const int bucketShift = 7;
    const int numBuckets = 256;

    hkMath::prefetch128(aabbs);
    hkMath::prefetch128(aabbs + 8);
    hkMath::prefetch128(aabbs + 16);
    hkMath::prefetch128(aabbs + 24);

    hkUint16* bucketOffsets = hkAllocateStack<hkUint16>(numBuckets + 1);
    hkString::memSet(bucketOffsets, 0, (numBuckets + 1) * sizeof(*bucketOffsets));

    // Q14: Keep separate views for the shifted histogram and the bucket offsets.
    hkUint16* bucketCounts = bucketOffsets + 1;

    // Count entries by the upper bits of their minimum coordinate.
    for (int index = 0; index < numEntries; ++index) {
        ++bucketCounts[aabbs[index].m_min[0] >> bucketShift];
    }
    for (int bucket = 1; bucket < numBuckets; ++bucket) {
        bucketOffsets[bucket] += bucketOffsets[bucket - 1];
    }

    hkUint16* sourceIndices = hkAllocateStack<hkUint16>(numEntries);
    for (hkUint16 index = 0; index < numEntries; ++index) {
        const hkLong bucket = static_cast<hkUlong>(aabbs[index].m_min[0]) >> bucketShift;
        const hkUint16 destination = bucketOffsets[bucket];
        aabbs[index].m_key1 = destination;
        ++bucketCounts[bucket - 1];
        sourceIndices[destination] = index;
    }

    // Apply the permutation in place and track each entry's current index.
    hkIntVector* packedEntries = reinterpret_cast<hkIntVector*>(aabbs);
    for (hkUint16 index = 0; index < numEntries;) {
        const hkUint16 entryIndex = index;
        const hkUint16 sourceIndex = sourceIndices[entryIndex];
        hkAabb16& sourceEntry = aabbs[sourceIndex];
        hkAabb16& entry = aabbs[entryIndex];
        hkMath::swapAligned(packedEntries[entryIndex], packedEntries[sourceIndex]);

        sourceIndices[entry.m_key1] = index;
        const hkUint16 sourceDestination = sourceEntry.m_key1;
        ++index;
        sourceIndices[sourceDestination] = sourceIndex;
    }

    hkDeallocateStack(sourceIndices, numEntries);
    hkDeallocateStack(bucketOffsets, numBuckets + 1);
}
}   // namespace ns_hclAabb16Sorter_sort
