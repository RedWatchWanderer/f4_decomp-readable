#include "f4_common.h"

class BSClothExtraData;
class NiCloningProcess;
class NiExtraData;
class BSClothExtraData {
public:
    void CopyMembers(::BSClothExtraData * apDest, ::NiCloningProcess & arCloning);
};
class NiExtraData {
public:
    void CopyMembers(::NiExtraData *, ::NiCloningProcess &);
};

extern __declspec(thread) uint32_t etMemContextS_2;

void BSTSetBase_CopyTo_BSClothExtraData(uint8_t *, uint8_t *);
bool BSTArray_CopyTo_BSTArray_hkRefPtr_hclClothData_BSTArrayHeapAllocator(uint8_t *, uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x141da6390
void BSClothExtraData::CopyMembers(::BSClothExtraData * apDest, ::NiCloningProcess & arCloning)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apDest;
    uint8_t * a2 = (uint8_t *)&arCloning;
    MemoryContextScope ctx0(0x32);
    ((::NiExtraData *)((uint8_t *)self))->CopyMembers((::NiExtraData *)((uint8_t *)a1), *(::NiCloningProcess *)(a2));
    BSTArray_CopyTo_BSTArray_hkRefPtr_hclClothData_BSTArrayHeapAllocator ((uint8_t *)(self + 0x18), (uint8_t *)(a1 + 0x18));
    BSTSetBase_CopyTo_BSClothExtraData ((uint8_t *)(self + 0x30), (uint8_t *)(a1 + 0x30));
    return;
}
