// Functions of gamebryo/corelibs/nimain/NiTCollection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <winsock2.h>
#include <Windows.h>
#include <windows.h>
#include <string.h>
#include <stdlib.h>
#include <intrin.h>
#include "types/ScrapHeap.h"
#include "MemoryManager.h"

// @f4 0x142971b60  gamebryo/corelibs/nimain/NiTCollection.cpp:18
namespace ns_NiBSScrapAdapter_AllocateFromBSScrap {
// Allocates a block of the given size (8-byte aligned) from the current thread's heap, after making sure the memory
// manager is initialised; returns null when there is no heap.


void* NiBSScrapAdapter_AllocateFromBSScrap(uint32_t auiSize)
{
	ScrapHeap* pscrapHeap = MemoryManager::Instance().GetThreadScrapHeap();
	if (pscrapHeap)
		return pscrapHeap->Allocate(auiSize, 8);
	return 0;
}
}   // namespace ns_NiBSScrapAdapter_AllocateFromBSScrap

// @f4 0x142971bc0  gamebryo/corelibs/nimain/NiTCollection.cpp:28

void ScrapHeap_Deallocate(void*, void*);

void NiBSScrapAdapter_DeallocateFromScrap(void* apBuffer)
{
    void* pscrapHeap = MemoryManager::Instance().GetThreadScrapHeap();
    if (apBuffer != 0) {
        if (pscrapHeap != 0) {
            ScrapHeap_Deallocate(pscrapHeap, apBuffer);
        }
    }
}
