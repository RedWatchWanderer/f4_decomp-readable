#include "f4_common.h"
#include "MemoryManager.h"

class BGSPerkRankArray;
class BGSPerkRankArray {
protected:
    void ClearPerks(bool abRemoveFormUser);
};

extern __declspec(thread) uint32_t etMemContextS;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x140146970
void BGSPerkRankArray::ClearPerks(bool abRemoveFormUser)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t *v2;

    MemoryContextScope ctx0(0x62);
    v2 = *(uint8_t **)(self + 8);
    if (v2 != (uint8_t *)0x0) {
        MemoryManager::Instance().Deallocate((void *)(v2), false);
        *(uint64_t *)(self + 8) = 0;
        *(uint32_t *)(self + 0x10) = 0;
    }
    return;
}
