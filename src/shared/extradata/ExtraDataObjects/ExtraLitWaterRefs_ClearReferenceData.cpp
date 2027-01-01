#include "f4_common.h"
#include "MemoryManager.h"
typedef uint64_t vfunc_t(...);

class ExtraLitWaterRefs;
class ExtraLitWaterRefs {
public:
    void ClearReferenceData();
};

extern __declspec(thread) uint32_t etMemContextS;
void BSSimpleList_TESObjectREFR_RemoveAll(uint8_t *, vfunc_t *, uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x1400bc070
void ExtraLitWaterRefs::ClearReferenceData()
{
    uint8_t *self = (uint8_t *)this;
    int64_t v2;
    uint8_t *this_00;

    MemoryContextScope ctx0(0x5e);
    v2 = *(int64_t *)(self + 0x20);
    while (v2 != 0) {
        v2 = *(int64_t *)(*(int64_t *)(self + 0x20) + 8);
        *(uint64_t *)(*(int64_t *)(self + 0x20) + 8) = 0;
        this_00 = *(uint8_t **)(self + 0x20);
        if (this_00 != (uint8_t *)0x0) {
            BSSimpleList_TESObjectREFR_RemoveAll(this_00,(vfunc_t *)0x0, (uint8_t *)0x0);
            MemoryManager::Instance().Deallocate((void *)(this_00), false);
        }
        *(int64_t *)(self + 0x20) = v2;
    }
    *(uint64_t *)(self + 0x18) = 0;
    return;
}
