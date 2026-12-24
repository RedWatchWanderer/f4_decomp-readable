#include "f4_common.h"

class MemoryManager;
class NiObject;
class NiStringExtraData;
class MemoryManager {
    friend class ::NiStringExtraData;
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};
class NiStringExtraData {
public:
    static ::NiObject * CreateObject();
};

extern uint8_t NiStringExtraData_vftable;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern __declspec(thread) uint32_t etMemContextS_2;

uint8_t BSFixedString_ctor_void(uint8_t *);
uint8_t NiExtraData_ctor_void(uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x141baa010
::NiObject * NiStringExtraData::CreateObject()
{
    uint8_t *self;
    bool v3;

    v3 = MemoryManager_Instance_uiinitFence != 2;
    MemoryContextScope ctx0(0x3c);
    if (v3) {
        ::MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
    }
    self = ((uint8_t *)(((::MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(0x20, 0, false)));
    if (self != (uint8_t *)0x0) {
        NiExtraData_ctor_void(self);
        *(uint8_t ***)self = (uint8_t **)(&NiStringExtraData_vftable);
        BSFixedString_ctor_void((uint8_t *)(self + 0x18));
        return (::NiObject *)((uint8_t *)self);
    }
    return (::NiObject *)((uint8_t *)0x0);
}
