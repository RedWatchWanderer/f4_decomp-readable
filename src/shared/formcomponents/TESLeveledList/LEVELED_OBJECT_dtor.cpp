#include "f4_common.h"
#include "MemoryManager.h"

void LEVELED_OBJECT_dtor(uint8_t *self);

extern __declspec(thread) uint32_t etMemContextS;
void ContainerItemExtra_dtor(uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
void LEVELED_OBJECT_dtor(uint8_t *self)
{
    uint8_t *this_00;

    MemoryContextScope ctx0(0x62);
    this_00 = *(uint8_t **)(self + 8);
    if (this_00 != (uint8_t *)0x0) {
        ContainerItemExtra_dtor(this_00);
        MemoryManager::Instance().Deallocate((void *)(this_00), false);
    }
    return;
}
