#include "f4_common.h"
#include "BSExtraData.h"
#include "types/ExtraDataList.h"
#include "MemoryManager.h"

uint8_t * ExtraDataList_SetBipedPtr(uint8_t *self,uint8_t *a1);

extern __declspec(thread) uint32_t etMemContextS;

uint8_t * BSTSmartPointer_operator_assign_BipedAnim_ExtraDataList(uint8_t *, uint8_t *);
uint64_t ExtraBiped_ctor(uint8_t *, uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
uint8_t * ExtraDataList_SetBipedPtr(uint8_t *self,uint8_t *aspBiped)
{
    uint8_t *v2;
    uint8_t *this_00;

    MemoryContextScope ctx0(0x5e);
    v2 = ((uint8_t *)(((::ExtraDataList *)(self))->GetExtraData('\x11')));
    if (v2 != (uint8_t *)0x0) {
        BSTSmartPointer_operator_assign_BipedAnim_ExtraDataList((uint8_t *)(v2 + 0x18), aspBiped);
    }
    else {
        this_00 = ((uint8_t *)(MemoryManager::Instance().Allocate(0x20, 0, false)));
        if (this_00 != (uint8_t *)0x0) {
            v2 = (uint8_t *)ExtraBiped_ctor(this_00,aspBiped);
        }
        else {
            v2 = (uint8_t *)0x0;
        }
        ((::ExtraDataList *)(self))->AddExtra((::BSExtraData *)(v2));
    }
    return v2;
}
