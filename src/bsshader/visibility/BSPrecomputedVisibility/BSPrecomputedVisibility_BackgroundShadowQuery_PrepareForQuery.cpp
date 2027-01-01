#include "f4_common.h"
#include "MemoryManager.h"

void BSPrecomputedVisibility_BackgroundShadowQuery_PrepareForQuery(uint8_t *self,uint8_t *a1,uint8_t *a2);

int Umbra_TomeCollection_getObjectCount(uint8_t *);
uint64_t Umbra_IndexList_ctor_int(uint8_t *, uint8_t *, int, uint64_t);
uint8_t Umbra_IndexList_operator_assign(uint8_t *, uint64_t);
uint8_t Umbra_Query_init_TomeCollection();

void BSPrecomputedVisibility_BackgroundShadowQuery_PrepareForQuery(uint8_t *self,uint8_t *apTome,uint8_t *apShadowCuller)
{
    int newObjectCount;
    uint8_t *v2;
    uint64_t v3;
    uint8_t s28 [32];

    Umbra_Query_init_TomeCollection();
    newObjectCount = Umbra_TomeCollection_getObjectCount(apTome);
    if (newObjectCount > *(int *)(self + 0x19030)) {
        if (*(int64_t *)(self + 0x19028) != 0) {
            MemoryManager::Instance().Deallocate((void *)(*(uint8_t **)(self + 0x19028)), true);
        }
        v2 = ((uint8_t *)(MemoryManager::Instance().Allocate((int64_t)newObjectCount << 2, 0x10, true)));
        *(uint8_t **)(self + 0x19028) = v2;
        v3 = Umbra_IndexList_ctor_int(s28,v2,newObjectCount,0);
        Umbra_IndexList_operator_assign(self + 0x19008,v3);
    }
    *(int *)(self + 0x19030) = newObjectCount;
    *(uint8_t **)(self + 0x19000) = apShadowCuller;
    return;
}
