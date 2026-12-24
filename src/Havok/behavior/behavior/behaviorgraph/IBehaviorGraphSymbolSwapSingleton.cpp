// Functions of Havok/behavior/behavior/behaviorgraph/IBehaviorGraphSymbolSwapSingleton in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418a4d80
namespace ns_IBehaviorGraphSymbolSwapSingleton_GetExternalEventID {
struct Object;

struct Manager
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual uint32_t Adjust(Object* source, Object* target, uint32_t value); // slot 4
};

struct Modifier
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual uint32_t Adjust(uint32_t value); // slot 4
};

extern Manager* IBehaviorGraphSymbolSwapSingleton_pInstance;

struct Object
{
    uint32_t IBehaviorGraphSymbolSwapSingleton_GetExternalEventID(Object* target, uint32_t value);

    uint8_t             unk000[0x30];
    void*               unk030;   // 0x30
    uint8_t             unk038[0xB8];
    Modifier* modifier; // 0xF0
    uint8_t             unk0F8[0xB2];
    bool                managed;  // 0x1AA
};

// Adjusts the value through the manager when both objects take part, otherwise through the target's modifier.
uint32_t Object::IBehaviorGraphSymbolSwapSingleton_GetExternalEventID(Object* target, uint32_t value)
{
    Manager* manager = IBehaviorGraphSymbolSwapSingleton_pInstance;
    if (manager && managed && this != target && target->unk030)
    {
        return manager->Adjust(this, target, value);
    }
    Modifier* modifier = target->modifier;
    if (!modifier)
    {
        return value;
    }
    return modifier->Adjust(value);
}
}   // namespace ns_IBehaviorGraphSymbolSwapSingleton_GetExternalEventID

// @f4 0x1418a4de0
namespace ns_IBehaviorGraphSymbolSwapSingleton_dtor {
// src: RTTI
class IBehaviorGraphSymbolSwapSingleton
{
public:
    IBehaviorGraphSymbolSwapSingleton() {}
    virtual ~IBehaviorGraphSymbolSwapSingleton();

    void IBehaviorGraphSymbolSwapSingleton_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void IBehaviorGraphSymbolSwapSingleton::IBehaviorGraphSymbolSwapSingleton_dtor()
{
    this->IBehaviorGraphSymbolSwapSingleton::IBehaviorGraphSymbolSwapSingleton();
}
}   // namespace ns_IBehaviorGraphSymbolSwapSingleton_dtor
