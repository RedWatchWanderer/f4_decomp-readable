#include "f4_common.h"

namespace BSScript {
class Object;
class Variable;
}
void BSScript_Variable_FromObject_BSScriptVariable_2(uint8_t *self, uint8_t *a1, uint8_t *a2);
namespace BSScript {
class Object {
public:
    void IncRef();
};
class Variable {
    friend void ::BSScript_Variable_FromObject_BSScriptVariable_2(uint8_t *self, uint8_t *a1, uint8_t *a2);
private:
    void Cleanup();
};
}

extern __declspec(thread) uint32_t etMemContextS_2;

uint64_t BSScript_TypeInfo_ctor_BSScriptTypeInfo(uint8_t *, uint8_t *, bool);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }
    uint32_t uiPrevious;
};
void BSScript_Variable_FromObject_BSScriptVariable_2(uint8_t *self, uint8_t *a1, uint8_t *a2)
{
    uint64_t *v2;
    uint8_t home_8[8];

    MemoryContextScope ctx0(0x12);
    ((::BSScript::Variable *)(self))->Cleanup();
    v2 = (uint64_t *)BSScript_TypeInfo_ctor_BSScriptTypeInfo(home_8,a2,false);
    *(uint64_t *)self = *v2;
    if (self + 8 != (uint8_t *)0x0) {
        *(uint64_t *)(self + 8) = *(uint64_t *)a1;
        if (*(uint8_t **)a1 != (uint8_t *)0x0) {
            ((::BSScript::Object *)(*(uint8_t **)a1))->IncRef();
        }
    }
    return;
}
