#include "f4_common.h"

class MemoryManager;
void BSPrecomputedVisibility_BackgroundShadowQuery_PrepareForQuery(uint8_t *self,uint8_t *a1,uint8_t *a2);
class MemoryManager {
    friend void ::BSPrecomputedVisibility_BackgroundShadowQuery_PrepareForQuery(uint8_t *self,uint8_t *a1,uint8_t *a2);
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

int Umbra_TomeCollection_getObjectCount(uint8_t *);
uint64_t Umbra_IndexList_ctor_int_int_int(uint8_t *, uint8_t *, int, uint64_t);
uint8_t Umbra_IndexList_operator_assign(uint8_t *, uint64_t);
uint8_t Umbra_Query_init_Umbra_TomeCollection();

void BSPrecomputedVisibility_BackgroundShadowQuery_PrepareForQuery(uint8_t *self,uint8_t *a1,uint8_t *a2)
{
    int v1;
    uint8_t *v2;
    uint64_t v3;
    uint8_t s28 [32];

    Umbra_Query_init_Umbra_TomeCollection();
    v1 = Umbra_TomeCollection_getObjectCount(a1);
    if (v1 > *(int *)(self + 0x19030)) {
        if (*(int64_t *)(self + 0x19028) != 0) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                ::MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
            }
            ((::MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Deallocate((void *)(*(uint8_t **)(self + 0x19028)), true);
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            ::MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
        }
        v2 = ((uint8_t *)(((::MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate((int64_t)v1 << 2, 0x10, true)));
        *(uint8_t **)(self + 0x19028) = v2;
        v3 = Umbra_IndexList_ctor_int_int_int(s28,v2,v1,0);
        Umbra_IndexList_operator_assign(self + 0x19008,v3);
    }
    *(int *)(self + 0x19030) = v1;
    *(uint8_t **)(self + 0x19000) = a2;
    return;
}
