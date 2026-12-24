// Functions of Havok/behavior/custom/modifier/bsragdollcontactlistener/BSIRagdollContactListenerModifierSingleton in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"

// @f4 0x141739930
namespace ns_BSIRagdollContactListenerModifierSingleton_ModifyListenerAttachment {
class Listener {
public:
    virtual void Slot00();
    virtual void Slot01(void* a, void* b, bool flag);
    virtual bool Slot02(unsigned int a, unsigned int b);
};

extern Listener* BSIRagdollContactListenerModifierSingleton_pInstanceS;

// src: reasoned; forwards to slot 1 of the global listener when there is one. Name unknown.
void BSIRagdollContactListenerModifierSingleton_ModifyListenerAttachment(void* a, void* b, bool flag)
{
    Listener* listener = BSIRagdollContactListenerModifierSingleton_pInstanceS;
    if (listener) {
        listener->Slot01(a, b, flag);
    }
}
}   // namespace ns_BSIRagdollContactListenerModifierSingleton_ModifyListenerAttachment

// @f4 0x141739960
namespace ns_BSIRagdollContactListenerModifierSingleton_ShouldBodiesCollide {
struct Interface
{
    virtual void unknown000();
    virtual void unknown008();
    virtual bool unknown010(uint32_t first, uint32_t second);
};

extern Interface* BSIRagdollContactListenerModifierSingleton_pInstanceS;

bool BSIRagdollContactListenerModifierSingleton_ShouldBodiesCollide(uint32_t first, uint32_t second)
{
    Interface* object = BSIRagdollContactListenerModifierSingleton_pInstanceS;
    return object == NULL || object->unknown010(first, second);
}
}   // namespace ns_BSIRagdollContactListenerModifierSingleton_ShouldBodiesCollide

// @f4 0x1417399a0
namespace ns_BSIRagdollContactListenerModifierSingleton_ctor {
struct DispatchObject { const void* dispatch; };
extern const char BSIRagdollContactListenerModifierSingleton_vftable[];

DispatchObject* BSIRagdollContactListenerModifierSingleton_ctor(DispatchObject* self)
{
    self->dispatch = BSIRagdollContactListenerModifierSingleton_vftable;
    return self;
}
}   // namespace ns_BSIRagdollContactListenerModifierSingleton_ctor

// @f4 0x1417399c0
namespace ns_BSIRagdollContactListenerModifierSingleton_dtor {
struct C1417399c0 {
    char* vptr;               // 0x00
};

// src: reasoned - constructor/destructor step that installs a vtable
extern "C" char BSIRagdollContactListenerModifierSingleton_vftable;

void BSIRagdollContactListenerModifierSingleton_dtor(C1417399c0* self)
{
    self->vptr = &BSIRagdollContactListenerModifierSingleton_vftable;
}
}   // namespace ns_BSIRagdollContactListenerModifierSingleton_dtor

// @f4 0x1417399d0
namespace ns_BSIRagdollContactListenerModifierSingleton_scalar_deleting_dtor {
void BSIRagdollContactListenerModifierSingleton_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* BSIRagdollContactListenerModifierSingleton_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSIRagdollContactListenerModifierSingleton_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_BSIRagdollContactListenerModifierSingleton_scalar_deleting_dtor
