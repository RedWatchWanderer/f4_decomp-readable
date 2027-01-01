#include "f4_common.h"
#include "BSExtraData.h"
#include "TESForm.h"
#include "types/ExtraPromotedRef.h"
#include "enums/EXTRA_DATA_TYPE.h"
#include "MemoryManager.h"

class ExtraDataList;
class ExtraDataList {
public:
    ::BSExtraData * AddExtra(::BSExtraData *);
    ::BSExtraData * GetExtraData(unsigned char) const;
    void AddPromotedRefOwner(::TESForm * apOwner);
};

extern __declspec(thread) uint32_t etMemContextS;

uint64_t ExtraPromotedRef_ctor(uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x140098cd0
void ExtraDataList::AddPromotedRefOwner(::TESForm * apOwner)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apOwner;
    uint8_t *this_00;
    uint8_t *this_01;

    MemoryContextScope ctx0(0x5e);
    this_00 = ((uint8_t *)(((::ExtraDataList *)(self))->GetExtraData(EXTRA_PROMOTED_REF)));
    if (this_00 == (uint8_t *)0x0) {
        this_01 = ((uint8_t *)(MemoryManager::Instance().Allocate(0x30, 0, false)));
        if (this_01 != (uint8_t *)0x0) {
            this_00 = (uint8_t *)ExtraPromotedRef_ctor(this_01);
        }
        else {
            this_00 = (uint8_t *)0x0;
        }
        ((::ExtraDataList *)(self))->AddExtra((::BSExtraData *)(this_00));
    }
    ((::ExtraPromotedRef *)(this_00))->AddOwner((::TESForm *)(a1));
    return;
}
