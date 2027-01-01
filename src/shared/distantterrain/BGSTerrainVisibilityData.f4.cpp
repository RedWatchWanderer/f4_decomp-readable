// Functions of shared/distantterrain/BGSTerrainVisibilityData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x1407cb3a0  shared/distantterrain/BGSTerrainVisibilityData.cpp:76
class BSBitFieldHeapAllocator {
public:
    unsigned* allocation;
    void Allocate(unsigned words);
    BSBitFieldHeapAllocator() : allocation(0) {}
};
template<class Allocator> class BSBitField : public Allocator {
    union { unsigned* heap; unsigned local; };
    unsigned uiArraySize;
public:
    static void* operator new(size_t bytes) {
        return MemoryManager::Instance().Allocate(bytes, 0, false);
    }
    explicit BSBitField(unsigned bits) : heap(0), uiArraySize((bits + 31) / 32) {
        if (uiArraySize > 1) {
            Allocate(uiArraySize);
            heap = allocation;
        }
    }
    void BSBitField_BSBitFieldHeapAllocator_scalar_deleting_dtor(unsigned flags);
    unsigned* Data() { return uiArraySize > 1 ? heap : &local; }
};
class TESFile {
public:
    char fileState[0x2b8];
    unsigned m_actualChunkSize;
    bool GetChunkData(void*, unsigned);
};
class BGSTerrainVisibilityData {
    BSBitField<BSBitFieldHeapAllocator>* pVisData;
public:
    void Load(TESFile*);
};
void BGSTerrainVisibilityData::Load(TESFile* apFile) {
    if (apFile) {
        unsigned uibytesize = apFile->m_actualChunkSize;
        if (uibytesize) {
            if (pVisData) pVisData->BSBitField_BSBitFieldHeapAllocator_scalar_deleting_dtor(1);
            pVisData = new BSBitField<BSBitFieldHeapAllocator>(uibytesize * 8);
            apFile->GetChunkData(pVisData->Data(), uibytesize / 4 * 4);
        }
    }
}
