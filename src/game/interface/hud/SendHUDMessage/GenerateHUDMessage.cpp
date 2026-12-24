#include "f4_common.h"
typedef uint64_t vfunc_t(...);

class BSFixedString;
class MemoryManager;
void ** AssignStringHandle(void **, char const *);
namespace InterfaceStrings { ::BSFixedString const & QHUDMenu(); }
void GenerateHUDMessage_BSFixedString_bool_char_u_int(uint8_t *a1,uint8_t a2,char *a3,uint32_t a4);
class MemoryManager {
    friend void ::GenerateHUDMessage_BSFixedString_bool_char_u_int(uint8_t *a1,uint8_t a2,char *a3,uint32_t a4);
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t * BSTSingletonSDMBase_pinstanceS_35;
extern __declspec(thread) uint32_t etMemContextS_2;
void UIMessageQueue_AddMessage_HUDData(uint8_t *, uint8_t *, uint32_t, uint8_t *);
uint64_t HUDData_ctor(uint8_t *);

uint8_t * BSFixedString_operator_assign_BSFixedString(uint8_t *, uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }
    uint32_t uiPrevious;
};
void GenerateHUDMessage_BSFixedString_bool_char_u_int(uint8_t *a1,uint8_t a2,char *a3,uint32_t a4)
{
    uint8_t *self;
    uint8_t *this_00;
    uint64_t *v2;
    uint8_t *v3;
    bool v5;
    uint64_t *s28 [2];

    v5 = BSTSingletonSDMBase_pinstanceS_35 != (uint8_t *)0x0;
    MemoryContextScope ctx0(0x42);
    if (v5) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            ::MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
        }
        this_00 = ((uint8_t *)(((::MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(0x50, 0, false)));
        if (this_00 != (uint8_t *)0x0) {
            v2 = (uint64_t *)HUDData_ctor(this_00);
        }
        else {
            v2 = (uint64_t *)0x0;
        }
        s28[0] = v2;
        BSFixedString_operator_assign_BSFixedString((uint8_t *)(v2 + 3),a1);
        *(uint8_t *)((int64_t)v2 + 0x3c) = a2;
        ::AssignStringHandle((void **)((uint8_t **)(v2 + 5)), (char const *)(a3));
        *(uint32_t *)(v2 + 8) = a4;
        self = BSTSingletonSDMBase_pinstanceS_35;
        v3 = ((uint8_t *)&(::InterfaceStrings::QHUDMenu()));
        UIMessageQueue_AddMessage_HUDData(self,v3,0,(uint8_t *)s28) ;
        if (s28[0] != (uint64_t *)0x0) {
            (*(vfunc_t *)(*(vfunc_t **)*s28[0]))(s28[0],1);
        }
    }
    return;
}
