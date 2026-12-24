// Functions of Havok/geometry/collide/datastructures/planar/utils/hkcdPlanarGeometryWeldUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141ffdc60
namespace ns_hkAlgorithm_binarySearch {
typedef int (*CompareFunc)(void* element, void* context);

int hkAlgorithm_binarySearch(void* context, void* base, int count, CompareFunc compare)
{
    int lo = 0;
    int hi = count - 1;

    while (hi > lo) {
        int mid = (lo + hi) >> 1;
        void* element = (char*)base + ((int64_t)mid << 4);
        if (compare(element, context))
            lo = mid + 1;
        else
            hi = mid;
    }

    if (lo == hi) {
        void* element = (char*)base + ((int64_t)lo << 4);
        if (!compare(element, context) && !compare(context, element))
            return lo;
    }

    return -1;
}
}   // namespace ns_hkAlgorithm_binarySearch
