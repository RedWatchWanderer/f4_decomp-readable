// Functions of bshavok/bhkBipedOrientationController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <math.h>

// @f4 0x141dd60f0
namespace ns_bhkBipedOrientationController_ResetSupportImpl {
class bhkBipedOrientationController;

// src: RTTI (slot 9 of bhkBipedOrientationController's vtable); the function's name is not known. It does nothing (an empty virtual function).
void bhkBipedOrientationController_ResetSupportImpl(bhkBipedOrientationController* object)
{
}
}   // namespace ns_bhkBipedOrientationController_ResetSupportImpl

// @f4 0x141dd6100
namespace ns_bhkBipedOrientationController_IsReleasableImpl {
class bhkBipedOrientationController;

bool bhkBipedOrientationController_IsReleasableImpl(const bhkBipedOrientationController*)
{
    return false;
}
}   // namespace ns_bhkBipedOrientationController_IsReleasableImpl

// @f4 0x141dd6110
namespace ns_BSTSingletonSDM_ctor {
struct Head {
    char bytes[0x8];
};

struct Interface {
    void* vtable;
};

struct Instance : public Head, public Interface {
};

extern Instance* BSTSingletonSDMBase_pinstanceS_351;  // the current instance

// Records the full object behind the interface pointer as the current instance (null for null) and returns the
// interface pointer.
Interface* BSTSingletonSDM_ctor(Interface* object)
{
    BSTSingletonSDMBase_pinstanceS_351 = static_cast<Instance*>(object);
    return object;
}
}   // namespace ns_BSTSingletonSDM_ctor

// @f4 0x141dd6140
namespace ns_BSTSingletonSDMBase_ctor_bhkBipedOrientationController {
struct Head {
    char bytes[0x8];
};

struct Interface {
    void* vtable;
};

struct Instance : public Head, public Interface {
};

extern Instance* BSTSingletonSDMBase_pinstanceS_351;  // the current instance

// Records the full object behind the interface pointer as the current instance (null for null) and returns the
// interface pointer.
Interface* BSTSingletonSDMBase_ctor_bhkBipedOrientationController(Interface* object)
{
    BSTSingletonSDMBase_pinstanceS_351 = static_cast<Instance*>(object);
    return object;
}
}   // namespace ns_BSTSingletonSDMBase_ctor_bhkBipedOrientationController

// @f4 0x141dd6170
namespace ns_BSTSingletonSDMOpStaticBuffer_bhkBipedOrientationController_ctor {
void* BSTSingletonSDMOpStaticBuffer_bhkBipedOrientationController_ctor(void* value)
{
    return value;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_bhkBipedOrientationController_ctor

// @f4 0x141dd6180
namespace ns_bhkICharOrientationController_ctor {
struct DispatchObject { const void* dispatch; };
extern const char bhkICharOrientationController_vftable[];

DispatchObject* bhkICharOrientationController_ctor(DispatchObject* self)
{
    self->dispatch = bhkICharOrientationController_vftable;
    return self;
}
}   // namespace ns_bhkICharOrientationController_ctor

// @f4 0x141dd6190
namespace ns_BSTSingletonSDM_dtor_bhkBipedOrientationController {
extern void* BSTSingletonSDMBase_pinstanceS_351;

void BSTSingletonSDM_dtor_bhkBipedOrientationController()
{
    BSTSingletonSDMBase_pinstanceS_351 = 0;
}
}   // namespace ns_BSTSingletonSDM_dtor_bhkBipedOrientationController

// @f4 0x141dd61a0
namespace ns_BSTSingletonSDMBase_dtor_bhkBipedOrientationController {
extern void* BSTSingletonSDMBase_pinstanceS_351;

void BSTSingletonSDMBase_dtor_bhkBipedOrientationController()
{
    BSTSingletonSDMBase_pinstanceS_351 = 0;
}
}   // namespace ns_BSTSingletonSDMBase_dtor_bhkBipedOrientationController

// @f4 0x141dd61b0
namespace ns_BSTSingletonSDMOpStaticBuffer_bhkBipedOrientationController_dtor {
// Does nothing (an empty override or callback).
void BSTSingletonSDMOpStaticBuffer_bhkBipedOrientationController_dtor()
{
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_bhkBipedOrientationController_dtor

// @f4 0x141dd61c0
namespace ns_bhkBipedOrientationController_scalar_deleting_dtor {
extern void* BSTSingletonSDMBase_pinstanceS_351;
extern const void* const bhkBipedOrientationController_vftable[];
void bhkICharOrientationController_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI bhkBipedOrientationController; REASONED; destroys the object and conditionally releases its storage.
void* DeletebhkBipedOrientationController(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = bhkBipedOrientationController_vftable;
    BSTSingletonSDMBase_pinstanceS_351 = nullptr;
    bhkICharOrientationController_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_bhkBipedOrientationController_scalar_deleting_dtor
