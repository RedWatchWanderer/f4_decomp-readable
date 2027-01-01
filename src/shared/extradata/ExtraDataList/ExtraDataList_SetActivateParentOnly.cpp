#include "f4_common.h"
#include "BSExtraData.h"
#include "MemoryManager.h"

class ExtraDataList;
class ExtraDataList {
public:
    ::BSExtraData * AddExtra(::BSExtraData *);
    ::BSExtraData * GetExtraData(unsigned char) const;
    void SetActivateParentOnly(bool abVal);
};

extern __declspec(thread) uint32_t etMemContextS;

uint64_t ExtraActivateRef_ctor(uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x14008ef60
void ExtraDataList::SetActivateParentOnly(bool abVal)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t *v2;
    uint8_t *this_00;

    MemoryContextScope ctx0(0x5e);
    v2 = ((uint8_t *)(((::ExtraDataList *)(self))->GetExtraData('R')));
    if (v2 == (uint8_t *)0x0) {
        if (!abVal) goto LAB;
        this_00 = ((uint8_t *)(MemoryManager::Instance().Allocate(0x30, 0, false)));
        if (this_00 != (uint8_t *)0x0) {
            v2 = (uint8_t *)ExtraActivateRef_ctor(this_00);
        }
        else {
            v2 = (uint8_t *)0x0;
        }
        ((::ExtraDataList *)(self))->AddExtra((::BSExtraData *)(v2));
        if (v2 == (uint8_t *)0x0) goto LAB;
    }
    if (abVal) {
        v2[0x18] = (uint8_t)((uint8_t)v2[0x18] | 1);
    }
    else {
        v2[0x18] = (uint8_t)((uint8_t)v2[0x18] & 0xfe);
    }
LAB:
    ;
    return;
}
