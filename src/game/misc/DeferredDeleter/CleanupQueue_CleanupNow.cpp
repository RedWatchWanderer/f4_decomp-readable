#include "f4_common.h"
typedef uint64_t vfunc_t(...);

class TESDataHandler;
class TESForm;
void CleanupQueue_CleanupNow_TESBoundObject(uint64_t a1,uint64_t *a2);
class TESDataHandler {
public:
    void ReleaseForm(::TESForm *);
};

extern uint8_t * BSTSingletonSDMBase_pinstanceS_17;
extern __declspec(thread) uint32_t etMemContextS_2;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }
    uint32_t uiPrevious;
};
void CleanupQueue_CleanupNow_TESBoundObject(uint64_t a1,uint64_t *a2)
{
    uint8_t *v2;
    uint8_t *self;

    self = BSTSingletonSDMBase_pinstanceS_17;
    MemoryContextScope ctx0(0x56);
    v2 = (uint8_t *)*a2;
    ((::TESDataHandler *)(self))->ReleaseForm((::TESForm *)(v2));
    if (v2 != (uint8_t *)0x0) {
        (*(vfunc_t *)**(uint64_t **)v2)(v2,1);
    }
    return;
}
