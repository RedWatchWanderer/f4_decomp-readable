#include "f4_common.h"

class BSExtraData;
class ExtraDataList;
class MemoryManager;
void ExtraDataList_AddAliasToExtraInstanceArray(uint8_t *self,uint8_t *a1,uint8_t *a2, uint8_t *a3);
class ExtraDataList {
public:
    ::BSExtraData * AddExtra(::BSExtraData *);
    ::BSExtraData * GetExtraData(unsigned char) const;
};
class MemoryManager {
    friend void ::ExtraDataList_AddAliasToExtraInstanceArray(uint8_t *self,uint8_t *a1,uint8_t *a2, uint8_t *a3);
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern __declspec(thread) uint32_t etMemContextS_2;

uint64_t ExtraAliasInstanceArray_ctor(uint8_t *);
void ExtraAliasInstanceArray_AddAlias(uint8_t *, uint8_t *, uint8_t *, uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }
    uint32_t uiPrevious;
};
void ExtraDataList_AddAliasToExtraInstanceArray(uint8_t *self,uint8_t *a1,uint8_t *a2, uint8_t *a3)
{
    uint8_t *this_00;
    uint8_t *this_01;

    MemoryContextScope ctx0(0x5e);
    this_00 = ((uint8_t *)(((::ExtraDataList *)(self))->GetExtraData(0x88)));
    if (this_00 == (uint8_t *)0x0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            ::MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
        }
        this_01 = ((uint8_t *)(((::MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(0x38, 0, false)));
        if (this_01 != (uint8_t *)0x0) {
            this_00 = (uint8_t *)ExtraAliasInstanceArray_ctor(this_01);
        }
        else {
            this_00 = (uint8_t *)0x0;
        }
        ((::ExtraDataList *)(self))->AddExtra((::BSExtraData *)(this_00));
    }
    ExtraAliasInstanceArray_AddAlias((uint8_t *)this_00,a1,a2,a3);
    return;
}
