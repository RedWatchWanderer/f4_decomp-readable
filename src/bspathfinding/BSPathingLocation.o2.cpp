// Functions of bspathfinding/BSPathingLocation in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include "BSTArray.inl"

// @f4 0x142489790  bspathfinding/BSPathingLocation.cpp:469
namespace ns_BSPathingLocation_GetNavMeshInfos {
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArray_CopyTo_BSNavmeshInfo_BSPathingLocation(void* p);

class BSPathingLocation {
public:
    bool Fill(ScrapArray* out);

    void* pad0;
    void* pad1;
    void* pNavMesh;
    void* pNavMeshes;
};

bool BSPathingLocation::Fill(ScrapArray* arRetInfos)
{
    if (arRetInfos->data) {
        arRetInfos->size = 0;
    }
    if (pNavMesh) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(arRetInfos);
        uint32_t index = arRetInfos->AddUninitialized(functor, arRetInfos->capacity, 8);
        if (index != 0xffffffff) {
            void** slot = (void**)((uint8_t*)arRetInfos->data + (uint64_t)index * 8);
            if (slot) {
                *slot = pNavMesh;
            }
        }
    } else {
        if (pNavMeshes) {
            BSTArray_CopyTo_BSNavmeshInfo_BSPathingLocation(pNavMeshes);
        }
    }
    return arRetInfos->size != 0;
}
}   // namespace ns_BSPathingLocation_GetNavMeshInfos

// @f4 0x14248c1b0  bscore/BSTArray.inl:451
class BSNavmeshInfo;
template bool BSTArray<BSNavmeshInfo const*, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
