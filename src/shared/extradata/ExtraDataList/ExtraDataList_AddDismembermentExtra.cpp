#include "f4_common.h"
#include "BSExtraData.h"
#include "MemoryManager.h"

class ExtraDataList;
class ExtraDismemberedLimbs;
class ExtraDataList {
public:
    ::BSExtraData * AddExtra(::BSExtraData *);
    ::BSExtraData * GetExtraData(unsigned char) const;
    ::ExtraDismemberedLimbs * AddDismembermentExtra();
};

extern __declspec(thread) uint32_t etMemContextS;

uint64_t ExtraDismemberedLimbs_ctor(uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x140097100
::ExtraDismemberedLimbs * ExtraDataList::AddDismembermentExtra()
{
    uint8_t *self = (uint8_t *)this;
    uint8_t *v2;

    MemoryContextScope ctx0(0x5e);
    v2 = (uint8_t *)((uint8_t *)(((::ExtraDataList *)(self))->GetExtraData('\\')));
    if (v2 == (uint8_t *)0x0) {
        v2 = ((uint8_t *)(MemoryManager::Instance().Allocate(0x48, 0, false)));
        if (v2 != (uint8_t *)0x0) {
            v2 = (uint8_t *)ExtraDismemberedLimbs_ctor(v2);
        }
        else {
            v2 = (uint8_t *)0x0;
        }
        ((::ExtraDataList *)(self))->AddExtra((::BSExtraData *)(v2));
    }
    return (::ExtraDismemberedLimbs *)(v2);
}
