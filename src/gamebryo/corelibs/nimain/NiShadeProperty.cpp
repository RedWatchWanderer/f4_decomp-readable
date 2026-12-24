// Functions of gamebryo/corelibs/nimain/NiShadeProperty in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "MemoryManager.h"
#include <new>
#include <stdint.h>
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x141bcf340
namespace ns_NiShadeProperty_CreateClone {
extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern void* NiShadeProperty_vftable[];
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
void NiObjectNET_ctor(void* mem);
void NiProperty_CopyMembers(void* self, void* prop, void* arg);
}

struct Tls {
    uint32_t prev;
    Tls(uint32_t v) : prev(etMemContextS) {
        etMemContextS = v;
    }
    ~Tls() {
        etMemContextS = prev;
    }
};

struct Obj {
    void* vtbl;
};

// Allocates a property under guarded TLS mode and attaches it to the target object.
// src: RTTI
void* CreateGuardedProperty(void* self, void* arg) {
    Tls guard(0x3b);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Obj* obj = (Obj*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x28, 0, false);
    if (obj) {
        NiObjectNET_ctor(obj);
        obj->vtbl = NiShadeProperty_vftable;
    } else {
        obj = 0;
    }
    NiProperty_CopyMembers(self, obj, arg);
    return obj;
}
}   // namespace ns_NiShadeProperty_CreateClone

// @f4 0x141bcf410
namespace ns_NiShadeProperty_CopyMembers {
void NiProperty_CopyMembers();

void NiShadeProperty_CopyMembers(void)
{
    NiProperty_CopyMembers();
    return;
}
}   // namespace ns_NiShadeProperty_CopyMembers

// @f4 0x141bcf420
namespace ns_NiShadeProperty_LoadBinary {
void NiProperty_LoadBinary();

void NiShadeProperty_LoadBinary(void)
{
    NiProperty_LoadBinary();
    return;
}
}   // namespace ns_NiShadeProperty_LoadBinary

// @f4 0x141bcf430
namespace ns_NiShadeProperty_LinkObject {
void NiProperty_LinkObject();

void NiShadeProperty_LinkObject(void)
{
    NiProperty_LinkObject();
    return;
}
}   // namespace ns_NiShadeProperty_LinkObject

// @f4 0x141bcf440
namespace ns_NiShadeProperty_RegisterStreamables {
void NiProperty_RegisterStreamables();

void NiShadeProperty_RegisterStreamables(void)
{
    NiProperty_RegisterStreamables();
    return;
}
}   // namespace ns_NiShadeProperty_RegisterStreamables

// @f4 0x141bcf450
namespace ns_NiShadeProperty_SaveBinary {
void NiProperty_SaveBinary();

void NiShadeProperty_SaveBinary(void)
{
    NiProperty_SaveBinary();
    return;
}
}   // namespace ns_NiShadeProperty_SaveBinary

// @f4 0x141bcf460
namespace ns_NiShadeProperty_IsEqual {
void NiProperty_IsEqual();

void NiShadeProperty_IsEqual(void)
{
    NiProperty_IsEqual();
    return;
}
}   // namespace ns_NiShadeProperty_IsEqual

// @f4 0x141bcf470
namespace ns_NiShadeProperty_CreateObject {

struct ShadeProperty
{
    const void* dispatch;
    uint32_t refCount;
    const void* name;
    void* controllers;
    void* extraData;
};

extern const char NiShadeProperty_vftable;
extern __declspec(thread) int32_t etMemContextS;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void NiObjectNET_ctor(ShadeProperty* property);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct AllocationContext
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

ShadeProperty* NiShadeProperty_CreateObject()
{
    AllocationContext context;
    context.Enter(0x3b);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ShadeProperty* property = static_cast<ShadeProperty*>(
        MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ShadeProperty), 0, false));
    if (property)
    {
        NiObjectNET_ctor(property);
        property->dispatch = &NiShadeProperty_vftable;
        context.Leave();
        return property;
    }
    context.Leave();
    return property;
}
}   // namespace ns_NiShadeProperty_CreateObject

// @f4 0x141bcf520
namespace ns_NiShadeProperty_SetupGeometry {
class NiShadeProperty;

bool NiShadeProperty_SetupGeometry(const NiShadeProperty*)
{
    return true;
}
}   // namespace ns_NiShadeProperty_SetupGeometry

// @f4 0x141bcf530
namespace ns_NiShadeProperty_SDMInit {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, bool a, bool b);
extern "C" void NiObjectNET_ctor(void* self);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;
extern "C" void* NiShadeProperty_ms_spDefault;
extern "C" void* NiShadeProperty_vftable;

struct RefCounted {
    void** vtbl;
    volatile long refCount;
};

extern "C" void NiShadeProperty_SDMInit()
{
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    RefCounted* obj = static_cast<RefCounted*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x28, false, false));
    if (obj != nullptr) {
        NiObjectNET_ctor(obj);
        obj->vtbl = reinterpret_cast<void**>(&NiShadeProperty_vftable);
    } else {
        obj = nullptr;
    }
    RefCounted* old = static_cast<RefCounted*>(NiShadeProperty_ms_spDefault);
    if (old != obj) {
        if (obj != nullptr) {
            _InterlockedIncrement(&obj->refCount);
        }
        NiShadeProperty_ms_spDefault = obj;
        if (old != nullptr) {
            if (_InterlockedDecrement(&old->refCount) == 0) {
                void** vtbl = old->vtbl;
                reinterpret_cast<void(*)(void*)>(vtbl[1])(old);
            }
        }
    }
}
}   // namespace ns_NiShadeProperty_SDMInit

// @f4 0x141bcf5d0
namespace ns_NiShadeProperty_SDMShutdown {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

extern RefCounted* NiShadeProperty_ms_spDefault;

void NiShadeProperty_SDMShutdown()
{
	RefCounted* pObject = NiShadeProperty_ms_spDefault;
	if (pObject)
	{
		NiShadeProperty_ms_spDefault = 0;
		if (_InterlockedDecrement(&pObject->iRefCount) == 0)
			pObject->DeleteThis();
	}
}
}   // namespace ns_NiShadeProperty_SDMShutdown

// @f4 0x141bcf600
namespace ns_CreateNS_NiShadeProperty_Create {
void NiShadeProperty_CreateObject();

void CreateNS_NiShadeProperty_Create(void)
{
    NiShadeProperty_CreateObject();
    return;
}
}   // namespace ns_CreateNS_NiShadeProperty_Create

// @f4 0x141bcf610
namespace ns_NiPointer_NiShadeProperty_ctor {
struct Pointer {
    void* ptr;
};

Pointer* NiPointer_NiShadeProperty_ctor(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace ns_NiPointer_NiShadeProperty_ctor

// @f4 0x141bcf620
namespace ns_NiShadeProperty_ctor {
struct DispatchObject { const void* dispatch; };
extern const char NiShadeProperty_vftable[];
void NiObjectNET_ctor(DispatchObject* self);

DispatchObject* NiShadeProperty_ctor(DispatchObject* self)
{
    NiObjectNET_ctor(self);
    self->dispatch = NiShadeProperty_vftable;
    return self;
}
}   // namespace ns_NiShadeProperty_ctor

// @f4 0x141bcf680
namespace ns_NiPointer_NiShadeProperty_operator_assign {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_NiShadeProperty_operator_assign(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_NiShadeProperty_operator_assign

// @f4 0x141bcf6c0
namespace ns_NiShadeProperty_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class NiShadeProperty;

void NiObjectNET_dtor(NiShadeProperty* object);  // NiShadeProperty's destructor

// src: RTTI (slot 0 of NiShadeProperty's vtable, .?AVNiShadeProperty@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiShadeProperty* object, unsigned int flags)
{
    NiObjectNET_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_NiShadeProperty_scalar_deleting_dtor

// @f4 0x141bcf730
namespace ns_NiShadeProperty_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiShadeProperty_ms_RTTI;

class NiShadeProperty {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiShadeProperty::GetRTTI() const
{
    return &NiShadeProperty_ms_RTTI;
}
}   // namespace ns_NiShadeProperty_GetRTTI

// @f4 0x141bcf740
namespace ns_NiPointer_NiShadeProperty_Release {
// NiPointer_NiShadeProperty_Release: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object {
    uint64_t unk00;  // 00

    void NiPointer_NiShadeProperty_Release(Inner* a_object);
};

void Object::NiPointer_NiShadeProperty_Release(Inner* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace ns_NiPointer_NiShadeProperty_Release

// @f4 0x141bcf760
namespace ns_NiShadeProperty_Type {
class NiShadeProperty;

unsigned int NiShadeProperty_Type(const NiShadeProperty*)
{
    return 0x1u;
}
}   // namespace ns_NiShadeProperty_Type

// @f4 0x142aefd20
namespace ns_init_NiShadeProperty_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiShadeProperty_ms_RTTI;
extern TypeInfo NiProperty_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiShadeProperty type by name.  src: STRING "NiShadeProperty"
void init_NiShadeProperty_ms_RTTI()
{
    NiRTTI_ctor(&NiShadeProperty_ms_RTTI, "NiShadeProperty", &NiProperty_ms_RTTI);
}
}   // namespace ns_init_NiShadeProperty_ms_RTTI

// @f4 0x142aefd40
namespace ns_init_NiShadeProperty_ms_spDefault {
void atexit_NiShadeProperty_ms_spDefault();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_NiShadeProperty_ms_spDefault()
{
    atexit_atonexit(atexit_NiShadeProperty_ms_spDefault);
}
}   // namespace ns_init_NiShadeProperty_ms_spDefault

// @f4 0x142bfe0e0
namespace ns_atexit_NiShadeProperty_ms_spDefault {
struct RefObject
{
    virtual ~RefObject();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject* NiShadeProperty_ms_spDefault;

void atexit_NiShadeProperty_ms_spDefault()
{
    RefObject* object = NiShadeProperty_ms_spDefault;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace ns_atexit_NiShadeProperty_ms_spDefault
