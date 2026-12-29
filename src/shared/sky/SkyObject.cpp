// Functions of shared/sky/SkyObject in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x140658b80
namespace ns_SkyObject_ctor {
struct Object
{
	void** pVtable;
	volatile unsigned __int64 u8;
};
extern void* SkyObject_vftable[];

Object* SkyObject_ctor(Object* apThis)
{
	apThis->pVtable = SkyObject_vftable;
	apThis->u8 = 0;
	return apThis;
}
}   // namespace ns_SkyObject_ctor

// @f4 0x140658ba0
namespace ns_SkyObject_dtor {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface_46 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface_31 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

extern unsigned char SkyObject_vftable[];

void SkyObject_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(SkyObject_vftable);
    const uint64_t value231 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    if (!(value231 == 0)) {
        *reinterpret_cast<uint64_t*>(self + 0x8) = 0;
        const uint32_t atomicValue401 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value231)->value));
        if (!(atomicValue401 != 0)) {
            const uint64_t value461 = *reinterpret_cast<const uint64_t*>(value231);
            reinterpret_cast<DispatchInterface_31*>(value231)->Invoke();
        }
    }
    const uint64_t value521 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    if (!(value521 == 0)) {
        const uint32_t atomicValue611 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value521)->value));
        if (!(atomicValue611 != 0)) {
            const uint64_t value671 = *reinterpret_cast<const uint64_t*>(value521);
            reinterpret_cast<DispatchInterface_46*>(value521)->Invoke();
        }
    }
}
}   // namespace ns_SkyObject_dtor

// @f4 0x140658c00
namespace ns_SkyObject_GetRoot {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* SkyObject_GetRoot(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_SkyObject_GetRoot

// @f4 0x140658c10
namespace ns_SkyObject_InitSkyObj {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
    uint8_t padc[0xfc];
    __int64 m108; // +0x108
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void* vf58(void*, unsigned char);
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Allocate(void*, int, int, unsigned char);
void* MemoryManager_UpdateInitState(void*, void*);
Object2* NiNode_ctor(void*, int);

void SkyObject_InitSkyObj(Object* apArg1, Object4* apArg2)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result2 = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x140, 0x10, 1);
    Object2* value4 = (Object2*)result2;
    if (result2 != 0)
    {
        Object2* result3 = (Object2*)(NiNode_ctor(result2, 0));
        value4 = result3;
    }
    if ((void*)apArg1->m8 != (void*)value4)
    {
        Object3* value6 = apArg1->m8;
        if (value4 != 0)
        {
            void* value5 = apArg1->m8;
            _InterlockedIncrement((long*)&value4->m8);
            value6 = (Object3*)value5;
        }
        apArg1->m8 = (Object3*)value4;
        if (value6 != 0)
        {
            long count0 = _InterlockedDecrement((long*)&value6->m8);
            if (count0 == 0)
            {
                value6->vf1();
            }
        }
    }
    apArg1->m8->m108 |= 2;
    apArg1->m8->m108 |= 0x20;
    if (apArg2 != 0)
    {
        apArg2->vf58(apArg1->m8, 1);
    }
}
}   // namespace ns_SkyObject_InitSkyObj

// @f4 0x140658cd0
namespace ns_SkyObject_Update {
// src: RTTI .?AVSkyObject@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class SkyObject {
public:
    virtual void Update();  // vtable slot 2
};

// Does nothing in this class.
void SkyObject::Update()
{
}
}   // namespace ns_SkyObject_Update

// @f4 0x140658ce0
namespace ns_SkyObject_SetDisplayObject {
extern "C" void SkyObject_SetDisplayObject(void* rcx, uint8_t r8)
{
    struct InnerStruct {
        uint8_t unk00[0x108];
        uint64_t value;
    };

    struct OuterStruct {
        uint8_t unk00[0x8];
        InnerStruct* inner;
    };

    OuterStruct* outer = (OuterStruct*)rcx;
    InnerStruct* inner = outer->inner;

    if (r8 != 0)
    {
        inner->value |= 0x20;
    }
    else
    {
        inner->value &= 0xffffffffffffffdf;
    }
}
}   // namespace ns_SkyObject_SetDisplayObject

// @f4 0x140658d00
namespace ns_SkyObject_scalar_deleting_dtor {
extern "C" const void* const SkyObject_vftable[];

extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint64_t MemoryManager_Instance_cbuffer;

struct RefCountedHandle
{
    virtual void unk00();
    virtual void unk08();

    long refCount;
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, void* object, int mode);

// src: RTTI
class SkyObject
{
public:
    const void* const* vtable;
    RefCountedHandle* unk08;

    void* SkyObject_scalar_deleting_dtor(uint32_t flags);
};

void* SkyObject::SkyObject_scalar_deleting_dtor(uint32_t flags)
{
    vtable = SkyObject_vftable;

    RefCountedHandle* old = unk08;
    if (old) {
        unk08 = 0;
        long count0 = _InterlockedDecrement(&old->refCount);
        if (count0 == 0)
            old->unk08();
    }

    RefCountedHandle* current = unk08;
    if (current) {
        if (_InterlockedDecrement(&current->refCount) == 0)
            current->unk08();
    }

    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_SkyObject_scalar_deleting_dtor
