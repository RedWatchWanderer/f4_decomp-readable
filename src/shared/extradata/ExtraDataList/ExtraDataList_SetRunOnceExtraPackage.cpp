#include "f4_common.h"
#include "BSExtraData.h"
#include "types/ExtraRunOncePacks.h"
#include "types/TESPackage.h"
#include "MemoryManager.h"

class ExtraDataList;
class ExtraDataList {
public:
    ::BSExtraData * AddExtra(::BSExtraData *);
    ::BSExtraData * GetExtraData(unsigned char) const;
    void SetRunOnceExtraPackage(::TESPackage * apPack, char acDay);
};

extern __declspec(thread) uint32_t etMemContextS;

uint64_t ExtraRunOncePacks_ctor(uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x140088970
void ExtraDataList::SetRunOnceExtraPackage(::TESPackage * apPack, char acDay)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apPack;
    uint8_t *this_00;
    uint8_t *this_01;

    MemoryContextScope ctx0(0x5e);
    this_00 = ((uint8_t *)(((::ExtraDataList *)(self))->GetExtraData('\x1b')));
    if (this_00 == (uint8_t *)0x0) {
        this_01 = ((uint8_t *)(MemoryManager::Instance().Allocate(0x20, 0, false)));
        if (this_01 != (uint8_t *)0x0) {
            this_00 = (uint8_t *)ExtraRunOncePacks_ctor(this_01);
        }
        else {
            this_00 = (uint8_t *)0x0;
        }
        ((::ExtraDataList *)(self))->AddExtra((::BSExtraData *)(this_00));
    }
    ((::ExtraRunOncePacks *)(this_00))->AddRunOncePack((::TESPackage *)(a1), acDay);
    return;
}
