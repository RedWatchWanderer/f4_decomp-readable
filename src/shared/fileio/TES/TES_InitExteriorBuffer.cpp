#include "f4_common.h"
#include "MemoryManager.h"
#include <string.h>

inline void* operator new[](size_t size) {
    return MemoryManager::Instance().Allocate(size, 0, false);
}

extern int32_t uGridsToLoad_uValue_str;
extern int32_t iExteriorBufferSize_uValue_str;

struct TES {
    void TES_InitExteriorBuffer();

    uint8_t unk00[0x68];
    void** pExteriorBuffer;
};

// Reallocates the slot table for the current grid size.
void TES::TES_InitExteriorBuffer() {
    void** old = pExteriorBuffer;
    if (old) {
        MemoryManager::Instance().Deallocate(old, false);
    }
    uint32_t needed = (uGridsToLoad_uValue_str + 4) * uGridsToLoad_uValue_str + 2;
    if (static_cast<uint32_t>(iExteriorBufferSize_uValue_str) < needed) {
        iExteriorBufferSize_uValue_str = needed;
    }
    if (iExteriorBufferSize_uValue_str) {
        pExteriorBuffer = new void*[iExteriorBufferSize_uValue_str];
        memset(pExteriorBuffer, 0, iExteriorBufferSize_uValue_str * sizeof(void*));
    }
}
