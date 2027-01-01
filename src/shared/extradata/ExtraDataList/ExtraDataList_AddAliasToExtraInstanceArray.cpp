#include "f4_common.h"
#include "BSExtraData.h"
#include "types/ExtraDataList.h"
#include "enums/EXTRA_DATA_TYPE.h"
#include "MemoryManager.h"

void ExtraDataList_AddAliasToExtraInstanceArray(uint8_t *self,uint8_t *a1,uint8_t *a2, uint8_t *a3);

extern __declspec(thread) uint32_t etMemContextS;

uint64_t ExtraAliasInstanceArray_ctor(uint8_t *);
void ExtraAliasInstanceArray_AddAlias(uint8_t *, uint8_t *, uint8_t *, uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
void ExtraDataList_AddAliasToExtraInstanceArray(uint8_t *self,uint8_t *apQuest,uint8_t *apAlias, uint8_t *apPackageArrayA)
{
    uint8_t *this_00;
    uint8_t *this_01;

    MemoryContextScope ctx0(0x5e);
    this_00 = ((uint8_t *)(((::ExtraDataList *)(self))->GetExtraData(EXTRA_ALIAS_INSTANCE_ARRAY)));
    if (this_00 == (uint8_t *)0x0) {
        this_01 = ((uint8_t *)(MemoryManager::Instance().Allocate(0x38, 0, false)));
        if (this_01 != (uint8_t *)0x0) {
            this_00 = (uint8_t *)ExtraAliasInstanceArray_ctor(this_01);
        }
        else {
            this_00 = (uint8_t *)0x0;
        }
        ((::ExtraDataList *)(self))->AddExtra((::BSExtraData *)(this_00));
    }
    ExtraAliasInstanceArray_AddAlias(this_00,apQuest,apAlias,apPackageArrayA);
    return;
}
