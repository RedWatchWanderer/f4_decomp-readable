// Functions of bshavok/hknpUniqueBodyIdHitCollector in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include "BSTArray.h"

// @f4 0x141db5000
namespace ns_hkArrayBase_hknpCollisionResult_removeAt {
// hkArrayBase_hknpCollisionResult_removeAt: removes entry a_index (96-byte entries) by moving the last entry into its
// place.

struct Entry96
{
    unsigned long long data[12];
};

struct Entry96List
{
    void hkArrayBase_hknpCollisionResult_removeAt(int a_index);

    Entry96* entries;
    int count;
};

void Entry96List::hkArrayBase_hknpCollisionResult_removeAt(int a_index)
{
    --count;
    int last = count;
    if (last != a_index) {
        Entry96* list = entries;
        const unsigned long long* source = list[last].data;
        unsigned long long* destination = list[a_index].data;
        for (unsigned long long i = 0; i < 12; ++i) {
            destination[i] = source[i];
        }
    }
}
}   // namespace ns_hkArrayBase_hknpCollisionResult_removeAt
