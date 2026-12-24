// Functions of Umbra/StaticHeap in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <float.h>
#include <intrin.h>
#include <math.h>

// @f4 0x14290baa0
namespace ns_Umbra_StaticHeap_float_Umbra_ClusterPathNode_2000_dtor {
// Does nothing (an empty override or callback).
void Umbra_StaticHeap_float_Umbra_ClusterPathNode_2000_dtor()
{
}
}   // namespace ns_Umbra_StaticHeap_float_Umbra_ClusterPathNode_2000_dtor

// @f4 0x14290bcd0
namespace ns_Umbra_StaticHeap_float_Umbra_ClusterPathNode_2000_decreaseKey {
// Umbra_StaticHeap_float_Umbra_ClusterPathNode_2000_decreaseKey: no name in the executable. It sits among the Umbra occlusion library's path code
// (Umbra::ImpPath::pushNode follows), and is the decrease-key step of a fixed-size binary min-heap:
// it finds the entry for a node, lowers its cost and sifts it up.

struct UmbraHeapEntry
{
	int iNode;
	int iData;
};

struct UmbraNodeHeap
{
	enum
	{
		MAX_ENTRIES = 2000,
	};

	int iCount;                               // 0000
	float afCost[MAX_ENTRIES];                // 0004
	UmbraHeapEntry aEntries[MAX_ENTRIES];     // 1F44
};

bool Umbra_StaticHeap_float_Umbra_ClusterPathNode_2000_decreaseKey(UmbraNodeHeap* apHeap, const float& arCost, const UmbraHeapEntry& arEntry)
{
	for (int i = 0; i < apHeap->iCount; ++i)
	{
		if (apHeap->aEntries[i].iNode == arEntry.iNode)
		{
			if (arCost >= apHeap->afCost[i])
				return false;
			apHeap->afCost[i] = arCost;

			while (i > 0)
			{
				int iParent = ((i + 1) >> 1) - 1;
				if (arCost >= apHeap->afCost[iParent])
					break;
				apHeap->afCost[i] = apHeap->afCost[iParent];
				apHeap->aEntries[i] = apHeap->aEntries[iParent];
				i = iParent;
			}
			apHeap->afCost[i] = arCost;
			apHeap->aEntries[i] = arEntry;
			return true;
		}
	}
	return false;
}
}   // namespace ns_Umbra_StaticHeap_float_Umbra_ClusterPathNode_2000_decreaseKey
