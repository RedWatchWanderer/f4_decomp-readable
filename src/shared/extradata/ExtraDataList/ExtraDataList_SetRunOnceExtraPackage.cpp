#include "f4_common.h"

class BSExtraData;
class ExtraDataList;
class ExtraRunOncePacks;
class MemoryManager;
class TESPackage;
class ExtraDataList {
public:
    ::BSExtraData * AddExtra(::BSExtraData *);
    ::BSExtraData * GetExtraData(unsigned char) const;
    void SetRunOnceExtraPackage(::TESPackage * apPack, char acDay);
};
class ExtraRunOncePacks {
public:
    void AddRunOncePack(::TESPackage *, char);
};
class MemoryManager {
    friend class ::ExtraDataList;
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern __declspec(thread) uint32_t etMemContextS_2;

uint64_t ExtraRunOncePacks_ctor(uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }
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
        if (MemoryManager_Instance_uiinitFence != 2) {
            ::MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
        }
        this_01 = ((uint8_t *)(((::MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(0x20, 0, false)));
        if (this_01 != (uint8_t *)0x0) {
            this_00 = (uint8_t *)ExtraRunOncePacks_ctor(this_01);
        }
        else {
            this_00 = (uint8_t *)0x0;
        }
        ((::ExtraDataList *)(self))->AddExtra((::BSExtraData *)(this_00));
    }
    ((::ExtraRunOncePacks *)((uint8_t *)this_00))->AddRunOncePack((::TESPackage *)(a1), acDay);
    return;
}
