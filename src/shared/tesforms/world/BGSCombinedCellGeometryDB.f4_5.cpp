// Functions of shared/tesforms/world/BGSCombinedCellGeometryDB in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x14035deb0  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:1309
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#define BSTARRAY_SPECIAL_MEMBERS

void BSBTreeFile_BPTree_CursorGoto_BGSCombinedCellGeometryDB(void* a, void* b, void* c);
bool BSBTreeFile_BPTree_CursorNext_BGSCombinedCellGeometryDB(void* a, void* b, void* c);

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void push_back(const T& val) {
        uint32_t idx = AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this), capacity, sizeof(T));
        T* dst = (T*)data + idx;
        if (dst) {
            *dst = val;
        }
    }
};

namespace BGSCombinedCellGeometryDB {

struct CDXInfoKey {
    uint64_t HighBits;
    uint64_t LowBits;
};

struct LoadTask {
    uint8_t pad0[0x100];
    BSTArray<uint32_t> KeyA;
    uint8_t pad1[0x1c];
    uint32_t CellID;
};

struct CDX {
    uint8_t pad0[0x18];
    uint8_t Tr;

    void GetRefrKeys(void* aCursor, const CDXInfoKey& aCellKey, LoadTask* apTask);
};

void CDX::GetRefrKeys(void* aCursor, const CDXInfoKey& aCellKey, LoadTask* apTask)
{
    if (apTask->KeyA.size == 0) {
        uint64_t keyPrefix = (aCellKey.HighBits & 0xffffffffffffff86ULL) | 6;
        CDXInfoKey workingKey;
        {
            CDXInfoKey startRefrKey;
            startRefrKey.LowBits = 0;
            workingKey.HighBits = 0;
            workingKey.LowBits = 0;
            startRefrKey.HighBits = keyPrefix;
            BSBTreeFile_BPTree_CursorGoto_BGSCombinedCellGeometryDB(&Tr, aCursor, &startRefrKey);
        }
        if (BSBTreeFile_BPTree_CursorNext_BGSCombinedCellGeometryDB(&Tr, aCursor, &workingKey) && workingKey.HighBits == keyPrefix) {
            uint32_t fileindex = apTask->CellID & 0xff000000;
            apTask->CellID = (uint32_t)(workingKey.LowBits >> 32);
            *((uint8_t*)&apTask->CellID + 3) = 0;
            apTask->CellID |= fileindex;
            do {
                apTask->KeyA.push_back((uint32_t)workingKey.LowBits);
            } while (BSBTreeFile_BPTree_CursorNext_BGSCombinedCellGeometryDB(&Tr, aCursor, &workingKey) && workingKey.HighBits == keyPrefix);
        }
    }
}

}
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
