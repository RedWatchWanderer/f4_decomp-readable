// Functions of game/ai/combat/CombatMagicCaster in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x14107c750
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_17 {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern long NiRefObject_ms_uiObjects;
extern char NiRefObject_vftable;
extern char CombatMagicCaster_vftable;
extern char CombatMagicCasterArmor_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct RefOwner {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4();
    virtual void slot_5();
    virtual void slot_6();
    virtual void slot_7();
    virtual void slot_8();
    virtual void slot_9();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_20();
    virtual void slot_21();
    virtual void* slot_22();

    uint32_t refCount;
};

struct RefPtr {
    RefOwner* ptr;

    RefPtr& operator=(RefOwner* newPtr)
    {
        ptr = newPtr;
        if (newPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&newPtr->refCount));
        return *this;
    }

    RefOwner* operator->() const { return ptr; }
};

struct HeldObject {
    const void* vtable;
    uint32_t refCount;
    RefPtr owner;
    void* value;
};

// Allocates a 0x20-byte object, holds a reference to the owner and stores a value obtained from it.
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_17(RefOwner* owner)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    HeldObject* object = static_cast<HeldObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false));
    if (object) {
        object->vtable = &NiRefObject_vftable;
        object->refCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
        object->vtable = &CombatMagicCaster_vftable;
        object->owner = owner;
        object->value = object->owner->slot_22();
        object->vtable = &CombatMagicCasterArmor_vftable;
        return object;
    }
    return 0;
}
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_17

// @f4 0x14107c800
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_18 {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern long NiRefObject_ms_uiObjects;
extern char NiRefObject_vftable;
extern char CombatMagicCaster_vftable;
extern char CombatMagicCasterBoundItem_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct RefOwner {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4();
    virtual void slot_5();
    virtual void slot_6();
    virtual void slot_7();
    virtual void slot_8();
    virtual void slot_9();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_20();
    virtual void slot_21();
    virtual void* slot_22();

    uint32_t refCount;
};

struct RefPtr {
    RefOwner* ptr;

    RefPtr& operator=(RefOwner* newPtr)
    {
        ptr = newPtr;
        if (newPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&newPtr->refCount));
        return *this;
    }

    RefOwner* operator->() const { return ptr; }
};

struct HeldObject {
    const void* vtable;
    uint32_t refCount;
    RefPtr owner;
    void* value;
};

// Allocates a 0x20-byte object, holds a reference to the owner and stores a value obtained from it.
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_18(RefOwner* owner)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    HeldObject* object = static_cast<HeldObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false));
    if (object) {
        object->vtable = &NiRefObject_vftable;
        object->refCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
        object->vtable = &CombatMagicCaster_vftable;
        object->owner = owner;
        object->value = object->owner->slot_22();
        object->vtable = &CombatMagicCasterBoundItem_vftable;
        return object;
    }
    return 0;
}
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_18

// @f4 0x14107c8b0
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_19 {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern long NiRefObject_ms_uiObjects;
extern char NiRefObject_vftable;
extern char CombatMagicCaster_vftable;
extern char CombatMagicCasterChameleon_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct RefOwner {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4();
    virtual void slot_5();
    virtual void slot_6();
    virtual void slot_7();
    virtual void slot_8();
    virtual void slot_9();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_20();
    virtual void slot_21();
    virtual void* slot_22();

    uint32_t refCount;
};

struct RefPtr {
    RefOwner* ptr;

    RefPtr& operator=(RefOwner* newPtr)
    {
        ptr = newPtr;
        if (newPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&newPtr->refCount));
        return *this;
    }

    RefOwner* operator->() const { return ptr; }
};

struct HeldObject {
    const void* vtable;
    uint32_t refCount;
    RefPtr owner;
    void* value;
};

// Allocates a 0x20-byte object, holds a reference to the owner and stores a value obtained from it.
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_19(RefOwner* owner)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    HeldObject* object = static_cast<HeldObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false));
    if (object) {
        object->vtable = &NiRefObject_vftable;
        object->refCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
        object->vtable = &CombatMagicCaster_vftable;
        object->owner = owner;
        object->value = object->owner->slot_22();
        object->vtable = &CombatMagicCasterChameleon_vftable;
        return object;
    }
    return 0;
}
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_19

// @f4 0x14107c960
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_20 {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern long NiRefObject_ms_uiObjects;
extern char NiRefObject_vftable;
extern char CombatMagicCaster_vftable;
extern char CombatMagicCasterCloak_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct RefOwner {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4();
    virtual void slot_5();
    virtual void slot_6();
    virtual void slot_7();
    virtual void slot_8();
    virtual void slot_9();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_20();
    virtual void slot_21();
    virtual void* slot_22();

    uint32_t refCount;
};

struct RefPtr {
    RefOwner* ptr;

    RefPtr& operator=(RefOwner* newPtr)
    {
        ptr = newPtr;
        if (newPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&newPtr->refCount));
        return *this;
    }

    RefOwner* operator->() const { return ptr; }
};

struct HeldObject {
    const void* vtable;
    uint32_t refCount;
    RefPtr owner;
    void* value;
};

// Allocates a 0x20-byte object, holds a reference to the owner and stores a value obtained from it.
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_20(RefOwner* owner)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    HeldObject* object = static_cast<HeldObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false));
    if (object) {
        object->vtable = &NiRefObject_vftable;
        object->refCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
        object->vtable = &CombatMagicCaster_vftable;
        object->owner = owner;
        object->value = object->owner->slot_22();
        object->vtable = &CombatMagicCasterCloak_vftable;
        return object;
    }
    return 0;
}
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_20

// @f4 0x14107ca10
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_21 {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern long NiRefObject_ms_uiObjects;
extern char NiRefObject_vftable;
extern char CombatMagicCaster_vftable;
extern char CombatMagicCasterDisarm_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct RefOwner {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4();
    virtual void slot_5();
    virtual void slot_6();
    virtual void slot_7();
    virtual void slot_8();
    virtual void slot_9();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_20();
    virtual void slot_21();
    virtual void* slot_22();

    uint32_t refCount;
};

struct RefPtr {
    RefOwner* ptr;

    RefPtr& operator=(RefOwner* newPtr)
    {
        ptr = newPtr;
        if (newPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&newPtr->refCount));
        return *this;
    }

    RefOwner* operator->() const { return ptr; }
};

struct HeldObject {
    const void* vtable;
    uint32_t refCount;
    RefPtr owner;
    void* value;
};

// Allocates a 0x20-byte object, holds a reference to the owner and stores a value obtained from it.
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_21(RefOwner* owner)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    HeldObject* object = static_cast<HeldObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false));
    if (object) {
        object->vtable = &NiRefObject_vftable;
        object->refCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
        object->vtable = &CombatMagicCaster_vftable;
        object->owner = owner;
        object->value = object->owner->slot_22();
        object->vtable = &CombatMagicCasterDisarm_vftable;
        return object;
    }
    return 0;
}
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_21

// @f4 0x14107cac0
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_22 {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern long NiRefObject_ms_uiObjects;
extern char NiRefObject_vftable;
extern char CombatMagicCaster_vftable;
extern char CombatMagicCasterInvisibility_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct RefOwner {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4();
    virtual void slot_5();
    virtual void slot_6();
    virtual void slot_7();
    virtual void slot_8();
    virtual void slot_9();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_20();
    virtual void slot_21();
    virtual void* slot_22();

    uint32_t refCount;
};

struct RefPtr {
    RefOwner* ptr;

    RefPtr& operator=(RefOwner* newPtr)
    {
        ptr = newPtr;
        if (newPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&newPtr->refCount));
        return *this;
    }

    RefOwner* operator->() const { return ptr; }
};

struct HeldObject {
    const void* vtable;
    uint32_t refCount;
    RefPtr owner;
    void* value;
};

// Allocates a 0x20-byte object, holds a reference to the owner and stores a value obtained from it.
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_22(RefOwner* owner)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    HeldObject* object = static_cast<HeldObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false));
    if (object) {
        object->vtable = &NiRefObject_vftable;
        object->refCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
        object->vtable = &CombatMagicCaster_vftable;
        object->owner = owner;
        object->value = object->owner->slot_22();
        object->vtable = &CombatMagicCasterInvisibility_vftable;
        return object;
    }
    return 0;
}
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_22

// @f4 0x14107cb70
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_23 {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern long NiRefObject_ms_uiObjects;
extern char NiRefObject_vftable;
extern char CombatMagicCaster_vftable;
extern char CombatMagicCasterLight_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct RefOwner {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4();
    virtual void slot_5();
    virtual void slot_6();
    virtual void slot_7();
    virtual void slot_8();
    virtual void slot_9();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_20();
    virtual void slot_21();
    virtual void* slot_22();

    uint32_t refCount;
};

struct RefPtr {
    RefOwner* ptr;

    RefPtr& operator=(RefOwner* newPtr)
    {
        ptr = newPtr;
        if (newPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&newPtr->refCount));
        return *this;
    }

    RefOwner* operator->() const { return ptr; }
};

struct HeldObject {
    const void* vtable;
    uint32_t refCount;
    RefPtr owner;
    void* value;
};

// Allocates a 0x20-byte object, holds a reference to the owner and stores a value obtained from it.
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_23(RefOwner* owner)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    HeldObject* object = static_cast<HeldObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false));
    if (object) {
        object->vtable = &NiRefObject_vftable;
        object->refCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
        object->vtable = &CombatMagicCaster_vftable;
        object->owner = owner;
        object->value = object->owner->slot_22();
        object->vtable = &CombatMagicCasterLight_vftable;
        return object;
    }
    return 0;
}
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_23

// @f4 0x14107cc20
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_24 {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void CombatMagicCasterOffensive_ctor(void*, void*);
void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);

void CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_24(void* object)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 48, 0, 0);
    if (result != 0) {
        CombatMagicCasterOffensive_ctor(result, object);
    }
}
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_24

// @f4 0x14107cc80
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_25 {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern long NiRefObject_ms_uiObjects;
extern char NiRefObject_vftable;
extern char CombatMagicCaster_vftable;
extern char CombatMagicCasterParalyze_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct RefOwner {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4();
    virtual void slot_5();
    virtual void slot_6();
    virtual void slot_7();
    virtual void slot_8();
    virtual void slot_9();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_20();
    virtual void slot_21();
    virtual void* slot_22();

    uint32_t refCount;
};

struct RefPtr {
    RefOwner* ptr;

    RefPtr& operator=(RefOwner* newPtr)
    {
        ptr = newPtr;
        if (newPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&newPtr->refCount));
        return *this;
    }

    RefOwner* operator->() const { return ptr; }
};

struct HeldObject {
    const void* vtable;
    uint32_t refCount;
    RefPtr owner;
    void* value;
};

// Allocates a 0x20-byte object, holds a reference to the owner and stores a value obtained from it.
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_25(RefOwner* owner)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    HeldObject* object = static_cast<HeldObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false));
    if (object) {
        object->vtable = &NiRefObject_vftable;
        object->refCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
        object->vtable = &CombatMagicCaster_vftable;
        object->owner = owner;
        object->value = object->owner->slot_22();
        object->vtable = &CombatMagicCasterParalyze_vftable;
        return object;
    }
    return 0;
}
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_25

// @f4 0x14107cd30
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_26 {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void CombatMagicCasterReanimate_ctor(void*, void*);
void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);

void CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_26(void* object)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 48, 0, 0);
    if (result != 0) {
        CombatMagicCasterReanimate_ctor(result, object);
    }
}
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_26

// @f4 0x14107cd90
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_27 {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void CombatMagicCasterRestore_ctor(void*, void*);
void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);

void CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_27(void* object)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 48, 0, 0);
    if (result != 0) {
        CombatMagicCasterRestore_ctor(result, object);
    }
}
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_27

// @f4 0x14107cdf0
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_28 {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern long NiRefObject_ms_uiObjects;
extern char NiRefObject_vftable;
extern char CombatMagicCaster_vftable;
extern char CombatMagicCasterScript_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct RefOwner {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4();
    virtual void slot_5();
    virtual void slot_6();
    virtual void slot_7();
    virtual void slot_8();
    virtual void slot_9();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_20();
    virtual void slot_21();
    virtual void* slot_22();

    uint32_t refCount;
};

struct RefPtr {
    RefOwner* ptr;

    RefPtr& operator=(RefOwner* newPtr)
    {
        ptr = newPtr;
        if (newPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&newPtr->refCount));
        return *this;
    }

    RefOwner* operator->() const { return ptr; }
};

struct HeldObject {
    const void* vtable;
    uint32_t refCount;
    RefPtr owner;
    void* value;
};

// Allocates a 0x20-byte object, holds a reference to the owner and stores a value obtained from it.
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_28(RefOwner* owner)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    HeldObject* object = static_cast<HeldObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false));
    if (object) {
        object->vtable = &NiRefObject_vftable;
        object->refCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
        object->vtable = &CombatMagicCaster_vftable;
        object->owner = owner;
        object->value = object->owner->slot_22();
        object->vtable = &CombatMagicCasterScript_vftable;
        return object;
    }
    return 0;
}
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_28

// @f4 0x14107cea0
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_29 {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern long NiRefObject_ms_uiObjects;
extern char NiRefObject_vftable;
extern char CombatMagicCaster_vftable;
extern char CombatMagicCasterStagger_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct RefOwner {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4();
    virtual void slot_5();
    virtual void slot_6();
    virtual void slot_7();
    virtual void slot_8();
    virtual void slot_9();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_20();
    virtual void slot_21();
    virtual void* slot_22();

    uint32_t refCount;
};

struct RefPtr {
    RefOwner* ptr;

    RefPtr& operator=(RefOwner* newPtr)
    {
        ptr = newPtr;
        if (newPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&newPtr->refCount));
        return *this;
    }

    RefOwner* operator->() const { return ptr; }
};

struct HeldObject {
    const void* vtable;
    uint32_t refCount;
    RefPtr owner;
    void* value;
};

// Allocates a 0x20-byte object, holds a reference to the owner and stores a value obtained from it.
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_29(RefOwner* owner)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    HeldObject* object = static_cast<HeldObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false));
    if (object) {
        object->vtable = &NiRefObject_vftable;
        object->refCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
        object->vtable = &CombatMagicCaster_vftable;
        object->owner = owner;
        object->value = object->owner->slot_22();
        object->vtable = &CombatMagicCasterStagger_vftable;
        return object;
    }
    return 0;
}
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_29

// @f4 0x14107cf50
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_30 {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern long NiRefObject_ms_uiObjects;
extern char NiRefObject_vftable;
extern char CombatMagicCaster_vftable;
extern char CombatMagicCasterSummon_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct RefOwner {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4();
    virtual void slot_5();
    virtual void slot_6();
    virtual void slot_7();
    virtual void slot_8();
    virtual void slot_9();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_20();
    virtual void slot_21();
    virtual void* slot_22();

    uint32_t refCount;
};

struct RefPtr {
    RefOwner* ptr;

    RefPtr& operator=(RefOwner* newPtr)
    {
        ptr = newPtr;
        if (newPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&newPtr->refCount));
        return *this;
    }

    RefOwner* operator->() const { return ptr; }
};

struct HeldObject {
    const void* vtable;
    uint32_t refCount;
    RefPtr owner;
    void* value;
};

// Allocates a 0x20-byte object, holds a reference to the owner and stores a value obtained from it.
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_30(RefOwner* owner)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    HeldObject* object = static_cast<HeldObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false));
    if (object) {
        object->vtable = &NiRefObject_vftable;
        object->refCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
        object->vtable = &CombatMagicCaster_vftable;
        object->owner = owner;
        object->value = object->owner->slot_22();
        object->vtable = &CombatMagicCasterSummon_vftable;
        return object;
    }
    return 0;
}
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_30

// @f4 0x14107d000
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_31 {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern long NiRefObject_ms_uiObjects;
extern char NiRefObject_vftable;
extern char CombatMagicCaster_vftable;
extern char CombatMagicCasterTargetEffect_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct RefOwner {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4();
    virtual void slot_5();
    virtual void slot_6();
    virtual void slot_7();
    virtual void slot_8();
    virtual void slot_9();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_20();
    virtual void slot_21();
    virtual void* slot_22();

    uint32_t refCount;
};

struct RefPtr {
    RefOwner* ptr;

    RefPtr& operator=(RefOwner* newPtr)
    {
        ptr = newPtr;
        if (newPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&newPtr->refCount));
        return *this;
    }

    RefOwner* operator->() const { return ptr; }
};

struct HeldObject {
    const void* vtable;
    uint32_t refCount;
    RefPtr owner;
    void* value;
};

// Allocates a 0x20-byte object, holds a reference to the owner and stores a value obtained from it.
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_31(RefOwner* owner)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    HeldObject* object = static_cast<HeldObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false));
    if (object) {
        object->vtable = &NiRefObject_vftable;
        object->refCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
        object->vtable = &CombatMagicCaster_vftable;
        object->owner = owner;
        object->value = object->owner->slot_22();
        object->vtable = &CombatMagicCasterTargetEffect_vftable;
        return object;
    }
    return 0;
}
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_31

// @f4 0x14107d0b0
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_32 {

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void CombatMagicCasterWard_ctor(void*, void*);
void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);

void CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_32(void* object)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 40, 0, 0);
    if (result != 0) {
        CombatMagicCasterWard_ctor(result, object);
    }
}
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_32

// @f4 0x14107d110
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_33 {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern long NiRefObject_ms_uiObjects;
extern char NiRefObject_vftable;
extern char CombatMagicCaster_vftable;
extern char CombatMagicCasterArmor_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct RefOwner {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4();
    virtual void slot_5();
    virtual void slot_6();
    virtual void slot_7();
    virtual void slot_8();
    virtual void slot_9();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_20();
    virtual void slot_21();
    virtual void* slot_22();

    uint32_t refCount;
};

struct RefPtr {
    RefOwner* ptr;

    RefPtr& operator=(RefOwner* newPtr)
    {
        ptr = newPtr;
        if (newPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&newPtr->refCount));
        return *this;
    }

    RefOwner* operator->() const { return ptr; }
};

struct HeldObject {
    const void* vtable;
    uint32_t refCount;
    RefPtr owner;
    void* value;
};

// Allocates a 0x20-byte object, holds a reference to the owner and stores a value obtained from it.
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_33(RefOwner* owner)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    HeldObject* object = static_cast<HeldObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false));
    if (object) {
        object->vtable = &NiRefObject_vftable;
        object->refCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
        object->vtable = &CombatMagicCaster_vftable;
        object->owner = owner;
        object->value = object->owner->slot_22();
        object->vtable = &CombatMagicCasterArmor_vftable;
        return object;
    }
    return 0;
}
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_33

// @f4 0x14107d1c0
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_34 {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern long NiRefObject_ms_uiObjects;
extern char NiRefObject_vftable;
extern char CombatMagicCaster_vftable;
extern char CombatMagicCasterBoundItem_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct RefOwner {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4();
    virtual void slot_5();
    virtual void slot_6();
    virtual void slot_7();
    virtual void slot_8();
    virtual void slot_9();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_20();
    virtual void slot_21();
    virtual void* slot_22();

    uint32_t refCount;
};

struct RefPtr {
    RefOwner* ptr;

    RefPtr& operator=(RefOwner* newPtr)
    {
        ptr = newPtr;
        if (newPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&newPtr->refCount));
        return *this;
    }

    RefOwner* operator->() const { return ptr; }
};

struct HeldObject {
    const void* vtable;
    uint32_t refCount;
    RefPtr owner;
    void* value;
};

// Allocates a 0x20-byte object, holds a reference to the owner and stores a value obtained from it.
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_34(RefOwner* owner)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    HeldObject* object = static_cast<HeldObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false));
    if (object) {
        object->vtable = &NiRefObject_vftable;
        object->refCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
        object->vtable = &CombatMagicCaster_vftable;
        object->owner = owner;
        object->value = object->owner->slot_22();
        object->vtable = &CombatMagicCasterBoundItem_vftable;
        return object;
    }
    return 0;
}
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_34

// @f4 0x14107d270
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_35 {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern long NiRefObject_ms_uiObjects;
extern char NiRefObject_vftable;
extern char CombatMagicCaster_vftable;
extern char CombatMagicCasterChameleon_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct RefOwner {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4();
    virtual void slot_5();
    virtual void slot_6();
    virtual void slot_7();
    virtual void slot_8();
    virtual void slot_9();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_20();
    virtual void slot_21();
    virtual void* slot_22();

    uint32_t refCount;
};

struct RefPtr {
    RefOwner* ptr;

    RefPtr& operator=(RefOwner* newPtr)
    {
        ptr = newPtr;
        if (newPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&newPtr->refCount));
        return *this;
    }

    RefOwner* operator->() const { return ptr; }
};

struct HeldObject {
    const void* vtable;
    uint32_t refCount;
    RefPtr owner;
    void* value;
};

// Allocates a 0x20-byte object, holds a reference to the owner and stores a value obtained from it.
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_35(RefOwner* owner)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    HeldObject* object = static_cast<HeldObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false));
    if (object) {
        object->vtable = &NiRefObject_vftable;
        object->refCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
        object->vtable = &CombatMagicCaster_vftable;
        object->owner = owner;
        object->value = object->owner->slot_22();
        object->vtable = &CombatMagicCasterChameleon_vftable;
        return object;
    }
    return 0;
}
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_35

// @f4 0x14107d320
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_36 {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern long NiRefObject_ms_uiObjects;
extern char NiRefObject_vftable;
extern char CombatMagicCaster_vftable;
extern char CombatMagicCasterCloak_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct RefOwner {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4();
    virtual void slot_5();
    virtual void slot_6();
    virtual void slot_7();
    virtual void slot_8();
    virtual void slot_9();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_20();
    virtual void slot_21();
    virtual void* slot_22();

    uint32_t refCount;
};

struct RefPtr {
    RefOwner* ptr;

    RefPtr& operator=(RefOwner* newPtr)
    {
        ptr = newPtr;
        if (newPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&newPtr->refCount));
        return *this;
    }

    RefOwner* operator->() const { return ptr; }
};

struct HeldObject {
    const void* vtable;
    uint32_t refCount;
    RefPtr owner;
    void* value;
};

// Allocates a 0x20-byte object, holds a reference to the owner and stores a value obtained from it.
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_36(RefOwner* owner)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    HeldObject* object = static_cast<HeldObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false));
    if (object) {
        object->vtable = &NiRefObject_vftable;
        object->refCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
        object->vtable = &CombatMagicCaster_vftable;
        object->owner = owner;
        object->value = object->owner->slot_22();
        object->vtable = &CombatMagicCasterCloak_vftable;
        return object;
    }
    return 0;
}
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_36

// @f4 0x14107d3d0
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_37 {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern long NiRefObject_ms_uiObjects;
extern char NiRefObject_vftable;
extern char CombatMagicCaster_vftable;
extern char CombatMagicCasterDisarm_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct RefOwner {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4();
    virtual void slot_5();
    virtual void slot_6();
    virtual void slot_7();
    virtual void slot_8();
    virtual void slot_9();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_20();
    virtual void slot_21();
    virtual void* slot_22();

    uint32_t refCount;
};

struct RefPtr {
    RefOwner* ptr;

    RefPtr& operator=(RefOwner* newPtr)
    {
        ptr = newPtr;
        if (newPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&newPtr->refCount));
        return *this;
    }

    RefOwner* operator->() const { return ptr; }
};

struct HeldObject {
    const void* vtable;
    uint32_t refCount;
    RefPtr owner;
    void* value;
};

// Allocates a 0x20-byte object, holds a reference to the owner and stores a value obtained from it.
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_37(RefOwner* owner)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    HeldObject* object = static_cast<HeldObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false));
    if (object) {
        object->vtable = &NiRefObject_vftable;
        object->refCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
        object->vtable = &CombatMagicCaster_vftable;
        object->owner = owner;
        object->value = object->owner->slot_22();
        object->vtable = &CombatMagicCasterDisarm_vftable;
        return object;
    }
    return 0;
}
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_37

// @f4 0x14107d480
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_38 {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern long NiRefObject_ms_uiObjects;
extern char NiRefObject_vftable;
extern char CombatMagicCaster_vftable;
extern char CombatMagicCasterInvisibility_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct RefOwner {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4();
    virtual void slot_5();
    virtual void slot_6();
    virtual void slot_7();
    virtual void slot_8();
    virtual void slot_9();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_20();
    virtual void slot_21();
    virtual void* slot_22();

    uint32_t refCount;
};

struct RefPtr {
    RefOwner* ptr;

    RefPtr& operator=(RefOwner* newPtr)
    {
        ptr = newPtr;
        if (newPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&newPtr->refCount));
        return *this;
    }

    RefOwner* operator->() const { return ptr; }
};

struct HeldObject {
    const void* vtable;
    uint32_t refCount;
    RefPtr owner;
    void* value;
};

// Allocates a 0x20-byte object, holds a reference to the owner and stores a value obtained from it.
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_38(RefOwner* owner)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    HeldObject* object = static_cast<HeldObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false));
    if (object) {
        object->vtable = &NiRefObject_vftable;
        object->refCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
        object->vtable = &CombatMagicCaster_vftable;
        object->owner = owner;
        object->value = object->owner->slot_22();
        object->vtable = &CombatMagicCasterInvisibility_vftable;
        return object;
    }
    return 0;
}
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_38

// @f4 0x14107d530
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_39 {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern long NiRefObject_ms_uiObjects;
extern char NiRefObject_vftable;
extern char CombatMagicCaster_vftable;
extern char CombatMagicCasterLight_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct RefOwner {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4();
    virtual void slot_5();
    virtual void slot_6();
    virtual void slot_7();
    virtual void slot_8();
    virtual void slot_9();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_20();
    virtual void slot_21();
    virtual void* slot_22();

    uint32_t refCount;
};

struct RefPtr {
    RefOwner* ptr;

    RefPtr& operator=(RefOwner* newPtr)
    {
        ptr = newPtr;
        if (newPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&newPtr->refCount));
        return *this;
    }

    RefOwner* operator->() const { return ptr; }
};

struct HeldObject {
    const void* vtable;
    uint32_t refCount;
    RefPtr owner;
    void* value;
};

// Allocates a 0x20-byte object, holds a reference to the owner and stores a value obtained from it.
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_39(RefOwner* owner)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    HeldObject* object = static_cast<HeldObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false));
    if (object) {
        object->vtable = &NiRefObject_vftable;
        object->refCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
        object->vtable = &CombatMagicCaster_vftable;
        object->owner = owner;
        object->value = object->owner->slot_22();
        object->vtable = &CombatMagicCasterLight_vftable;
        return object;
    }
    return 0;
}
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_39

// @f4 0x14107d5e0
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_40 {

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void CombatMagicCasterOffensive_ctor(void*, void*);
void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);

void CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_40(void* object)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 48, 0, 0);
    if (result != 0) {
        CombatMagicCasterOffensive_ctor(result, object);
    }
}
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_40

// @f4 0x14107d640
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_41 {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern long NiRefObject_ms_uiObjects;
extern char NiRefObject_vftable;
extern char CombatMagicCaster_vftable;
extern char CombatMagicCasterParalyze_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct RefOwner {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4();
    virtual void slot_5();
    virtual void slot_6();
    virtual void slot_7();
    virtual void slot_8();
    virtual void slot_9();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_20();
    virtual void slot_21();
    virtual void* slot_22();

    uint32_t refCount;
};

struct RefPtr {
    RefOwner* ptr;

    RefPtr& operator=(RefOwner* newPtr)
    {
        ptr = newPtr;
        if (newPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&newPtr->refCount));
        return *this;
    }

    RefOwner* operator->() const { return ptr; }
};

struct HeldObject {
    const void* vtable;
    uint32_t refCount;
    RefPtr owner;
    void* value;
};

// Allocates a 0x20-byte object, holds a reference to the owner and stores a value obtained from it.
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_41(RefOwner* owner)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    HeldObject* object = static_cast<HeldObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false));
    if (object) {
        object->vtable = &NiRefObject_vftable;
        object->refCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
        object->vtable = &CombatMagicCaster_vftable;
        object->owner = owner;
        object->value = object->owner->slot_22();
        object->vtable = &CombatMagicCasterParalyze_vftable;
        return object;
    }
    return 0;
}
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_41

// @f4 0x14107d6f0
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_42 {

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void CombatMagicCasterReanimate_ctor(void*, void*);
void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);

void CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_42(void* object)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 48, 0, 0);
    if (result != 0) {
        CombatMagicCasterReanimate_ctor(result, object);
    }
}
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_42

// @f4 0x14107d750
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_43 {

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void CombatMagicCasterRestore_ctor(void*, void*);
void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);

void CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_43(void* object)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 48, 0, 0);
    if (result != 0) {
        CombatMagicCasterRestore_ctor(result, object);
    }
}
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_43

// @f4 0x14107d7b0
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_44 {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern long NiRefObject_ms_uiObjects;
extern char NiRefObject_vftable;
extern char CombatMagicCaster_vftable;
extern char CombatMagicCasterScript_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct RefOwner {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4();
    virtual void slot_5();
    virtual void slot_6();
    virtual void slot_7();
    virtual void slot_8();
    virtual void slot_9();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_20();
    virtual void slot_21();
    virtual void* slot_22();

    uint32_t refCount;
};

struct RefPtr {
    RefOwner* ptr;

    RefPtr& operator=(RefOwner* newPtr)
    {
        ptr = newPtr;
        if (newPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&newPtr->refCount));
        return *this;
    }

    RefOwner* operator->() const { return ptr; }
};

struct HeldObject {
    const void* vtable;
    uint32_t refCount;
    RefPtr owner;
    void* value;
};

// Allocates a 0x20-byte object, holds a reference to the owner and stores a value obtained from it.
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_44(RefOwner* owner)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    HeldObject* object = static_cast<HeldObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false));
    if (object) {
        object->vtable = &NiRefObject_vftable;
        object->refCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
        object->vtable = &CombatMagicCaster_vftable;
        object->owner = owner;
        object->value = object->owner->slot_22();
        object->vtable = &CombatMagicCasterScript_vftable;
        return object;
    }
    return 0;
}
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_44

// @f4 0x14107d860
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_45 {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern long NiRefObject_ms_uiObjects;
extern char NiRefObject_vftable;
extern char CombatMagicCaster_vftable;
extern char CombatMagicCasterStagger_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct RefOwner {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4();
    virtual void slot_5();
    virtual void slot_6();
    virtual void slot_7();
    virtual void slot_8();
    virtual void slot_9();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_20();
    virtual void slot_21();
    virtual void* slot_22();

    uint32_t refCount;
};

struct RefPtr {
    RefOwner* ptr;

    RefPtr& operator=(RefOwner* newPtr)
    {
        ptr = newPtr;
        if (newPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&newPtr->refCount));
        return *this;
    }

    RefOwner* operator->() const { return ptr; }
};

struct HeldObject {
    const void* vtable;
    uint32_t refCount;
    RefPtr owner;
    void* value;
};

// Allocates a 0x20-byte object, holds a reference to the owner and stores a value obtained from it.
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_45(RefOwner* owner)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    HeldObject* object = static_cast<HeldObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false));
    if (object) {
        object->vtable = &NiRefObject_vftable;
        object->refCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
        object->vtable = &CombatMagicCaster_vftable;
        object->owner = owner;
        object->value = object->owner->slot_22();
        object->vtable = &CombatMagicCasterStagger_vftable;
        return object;
    }
    return 0;
}
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_45

// @f4 0x14107d910
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_46 {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern long NiRefObject_ms_uiObjects;
extern char NiRefObject_vftable;
extern char CombatMagicCaster_vftable;
extern char CombatMagicCasterSummon_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct RefOwner {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4();
    virtual void slot_5();
    virtual void slot_6();
    virtual void slot_7();
    virtual void slot_8();
    virtual void slot_9();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_20();
    virtual void slot_21();
    virtual void* slot_22();

    uint32_t refCount;
};

struct RefPtr {
    RefOwner* ptr;

    RefPtr& operator=(RefOwner* newPtr)
    {
        ptr = newPtr;
        if (newPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&newPtr->refCount));
        return *this;
    }

    RefOwner* operator->() const { return ptr; }
};

struct HeldObject {
    const void* vtable;
    uint32_t refCount;
    RefPtr owner;
    void* value;
};

// Allocates a 0x20-byte object, holds a reference to the owner and stores a value obtained from it.
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_46(RefOwner* owner)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    HeldObject* object = static_cast<HeldObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false));
    if (object) {
        object->vtable = &NiRefObject_vftable;
        object->refCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
        object->vtable = &CombatMagicCaster_vftable;
        object->owner = owner;
        object->value = object->owner->slot_22();
        object->vtable = &CombatMagicCasterSummon_vftable;
        return object;
    }
    return 0;
}
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_46

// @f4 0x14107d9c0
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_47 {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern long NiRefObject_ms_uiObjects;
extern char NiRefObject_vftable;
extern char CombatMagicCaster_vftable;
extern char CombatMagicCasterTargetEffect_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct RefOwner {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4();
    virtual void slot_5();
    virtual void slot_6();
    virtual void slot_7();
    virtual void slot_8();
    virtual void slot_9();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_20();
    virtual void slot_21();
    virtual void* slot_22();

    uint32_t refCount;
};

struct RefPtr {
    RefOwner* ptr;

    RefPtr& operator=(RefOwner* newPtr)
    {
        ptr = newPtr;
        if (newPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&newPtr->refCount));
        return *this;
    }

    RefOwner* operator->() const { return ptr; }
};

struct HeldObject {
    const void* vtable;
    uint32_t refCount;
    RefPtr owner;
    void* value;
};

// Allocates a 0x20-byte object, holds a reference to the owner and stores a value obtained from it.
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_47(RefOwner* owner)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    HeldObject* object = static_cast<HeldObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false));
    if (object) {
        object->vtable = &NiRefObject_vftable;
        object->refCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
        object->vtable = &CombatMagicCaster_vftable;
        object->owner = owner;
        object->value = object->owner->slot_22();
        object->vtable = &CombatMagicCasterTargetEffect_vftable;
        return object;
    }
    return 0;
}
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_47

// @f4 0x14107da70
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_48 {

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void CombatMagicCasterWard_ctor(void*, void*);
void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);

void CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_48(void* object)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 40, 0, 0);
    if (result != 0) {
        CombatMagicCasterWard_ctor(result, object);
    }
}
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_48

// @f4 0x14107dad0
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_49 {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern long NiRefObject_ms_uiObjects;
extern char NiRefObject_vftable;
extern char CombatMagicCaster_vftable;
extern char CombatMagicCasterArmor_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct RefOwner {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4();
    virtual void slot_5();
    virtual void slot_6();
    virtual void slot_7();
    virtual void slot_8();
    virtual void slot_9();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_20();
    virtual void slot_21();
    virtual void* slot_22();

    uint32_t refCount;
};

struct RefPtr {
    RefOwner* ptr;

    RefPtr& operator=(RefOwner* newPtr)
    {
        ptr = newPtr;
        if (newPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&newPtr->refCount));
        return *this;
    }

    RefOwner* operator->() const { return ptr; }
};

struct HeldObject {
    const void* vtable;
    uint32_t refCount;
    RefPtr owner;
    void* value;
};

// Allocates a 0x20-byte object, holds a reference to the owner and stores a value obtained from it.
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_49(RefOwner* owner)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    HeldObject* object = static_cast<HeldObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false));
    if (object) {
        object->vtable = &NiRefObject_vftable;
        object->refCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
        object->vtable = &CombatMagicCaster_vftable;
        object->owner = owner;
        object->value = object->owner->slot_22();
        object->vtable = &CombatMagicCasterArmor_vftable;
        return object;
    }
    return 0;
}
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_49

// @f4 0x14107db80
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_50 {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern long NiRefObject_ms_uiObjects;
extern char NiRefObject_vftable;
extern char CombatMagicCaster_vftable;
extern char CombatMagicCasterBoundItem_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct RefOwner {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4();
    virtual void slot_5();
    virtual void slot_6();
    virtual void slot_7();
    virtual void slot_8();
    virtual void slot_9();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_20();
    virtual void slot_21();
    virtual void* slot_22();

    uint32_t refCount;
};

struct RefPtr {
    RefOwner* ptr;

    RefPtr& operator=(RefOwner* newPtr)
    {
        ptr = newPtr;
        if (newPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&newPtr->refCount));
        return *this;
    }

    RefOwner* operator->() const { return ptr; }
};

struct HeldObject {
    const void* vtable;
    uint32_t refCount;
    RefPtr owner;
    void* value;
};

// Allocates a 0x20-byte object, holds a reference to the owner and stores a value obtained from it.
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_50(RefOwner* owner)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    HeldObject* object = static_cast<HeldObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false));
    if (object) {
        object->vtable = &NiRefObject_vftable;
        object->refCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
        object->vtable = &CombatMagicCaster_vftable;
        object->owner = owner;
        object->value = object->owner->slot_22();
        object->vtable = &CombatMagicCasterBoundItem_vftable;
        return object;
    }
    return 0;
}
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_50

// @f4 0x14107dc30
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_51 {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern long NiRefObject_ms_uiObjects;
extern char NiRefObject_vftable;
extern char CombatMagicCaster_vftable;
extern char CombatMagicCasterChameleon_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct RefOwner {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4();
    virtual void slot_5();
    virtual void slot_6();
    virtual void slot_7();
    virtual void slot_8();
    virtual void slot_9();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_20();
    virtual void slot_21();
    virtual void* slot_22();

    uint32_t refCount;
};

struct RefPtr {
    RefOwner* ptr;

    RefPtr& operator=(RefOwner* newPtr)
    {
        ptr = newPtr;
        if (newPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&newPtr->refCount));
        return *this;
    }

    RefOwner* operator->() const { return ptr; }
};

struct HeldObject {
    const void* vtable;
    uint32_t refCount;
    RefPtr owner;
    void* value;
};

// Allocates a 0x20-byte object, holds a reference to the owner and stores a value obtained from it.
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_51(RefOwner* owner)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    HeldObject* object = static_cast<HeldObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false));
    if (object) {
        object->vtable = &NiRefObject_vftable;
        object->refCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
        object->vtable = &CombatMagicCaster_vftable;
        object->owner = owner;
        object->value = object->owner->slot_22();
        object->vtable = &CombatMagicCasterChameleon_vftable;
        return object;
    }
    return 0;
}
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_51

// @f4 0x14107dce0
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_52 {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern long NiRefObject_ms_uiObjects;
extern char NiRefObject_vftable;
extern char CombatMagicCaster_vftable;
extern char CombatMagicCasterCloak_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct RefOwner {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4();
    virtual void slot_5();
    virtual void slot_6();
    virtual void slot_7();
    virtual void slot_8();
    virtual void slot_9();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_20();
    virtual void slot_21();
    virtual void* slot_22();

    uint32_t refCount;
};

struct RefPtr {
    RefOwner* ptr;

    RefPtr& operator=(RefOwner* newPtr)
    {
        ptr = newPtr;
        if (newPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&newPtr->refCount));
        return *this;
    }

    RefOwner* operator->() const { return ptr; }
};

struct HeldObject {
    const void* vtable;
    uint32_t refCount;
    RefPtr owner;
    void* value;
};

// Allocates a 0x20-byte object, holds a reference to the owner and stores a value obtained from it.
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_52(RefOwner* owner)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    HeldObject* object = static_cast<HeldObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false));
    if (object) {
        object->vtable = &NiRefObject_vftable;
        object->refCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
        object->vtable = &CombatMagicCaster_vftable;
        object->owner = owner;
        object->value = object->owner->slot_22();
        object->vtable = &CombatMagicCasterCloak_vftable;
        return object;
    }
    return 0;
}
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_52

// @f4 0x14107dd90
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_53 {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern long NiRefObject_ms_uiObjects;
extern char NiRefObject_vftable;
extern char CombatMagicCaster_vftable;
extern char CombatMagicCasterDisarm_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct RefOwner {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4();
    virtual void slot_5();
    virtual void slot_6();
    virtual void slot_7();
    virtual void slot_8();
    virtual void slot_9();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_20();
    virtual void slot_21();
    virtual void* slot_22();

    uint32_t refCount;
};

struct RefPtr {
    RefOwner* ptr;

    RefPtr& operator=(RefOwner* newPtr)
    {
        ptr = newPtr;
        if (newPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&newPtr->refCount));
        return *this;
    }

    RefOwner* operator->() const { return ptr; }
};

struct HeldObject {
    const void* vtable;
    uint32_t refCount;
    RefPtr owner;
    void* value;
};

// Allocates a 0x20-byte object, holds a reference to the owner and stores a value obtained from it.
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_53(RefOwner* owner)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    HeldObject* object = static_cast<HeldObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false));
    if (object) {
        object->vtable = &NiRefObject_vftable;
        object->refCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
        object->vtable = &CombatMagicCaster_vftable;
        object->owner = owner;
        object->value = object->owner->slot_22();
        object->vtable = &CombatMagicCasterDisarm_vftable;
        return object;
    }
    return 0;
}
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_53

// @f4 0x14107de40
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_54 {
// CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_54: virtual slot 21 of CombatInventoryItemMagicT<CombatInventoryItemStaff,
// CombatMagicCasterInvisibility>; constructs a CombatMagicCasterInvisibility bound to this item.
// src: RTTI

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern long NiRefObject_ms_uiObjects;

extern char NiRefObject_vftable;  // NiRefObject vtable
extern char CombatMagicCaster_vftable;  // CombatMagicCaster vtable
extern char CombatMagicCasterInvisibility_vftable;  // CombatMagicCasterInvisibility vtable

extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* pool, unsigned int size, unsigned int c, unsigned int d);
extern "C" long _InterlockedIncrement(long* p);

struct CombatInventoryItemStaff {
    virtual void vfunc01() {}
    virtual void vfunc02() {}
    virtual void vfunc03() {}
    virtual void vfunc04() {}
    virtual void vfunc05() {}
    virtual void vfunc06() {}
    virtual void vfunc07() {}
    virtual void vfunc08() {}
    virtual void vfunc09() {}
    virtual void vfunc10() {}
    virtual void vfunc11() {}
    virtual void vfunc12() {}
    virtual void vfunc13() {}
    virtual void vfunc14() {}
    virtual void vfunc15() {}
    virtual void vfunc16() {}
    virtual void vfunc17() {}
    virtual void vfunc18() {}
    virtual void vfunc19() {}
    virtual void vfunc20() {}
    virtual void vfunc21() {}
    virtual void vfunc22() {}
    virtual void* getCasterData() { return nullptr; }

    long refCount;
};

struct NiRefObject {
    NiRefObject() : refCount(0) {
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    }
    virtual void niVfunc() {}
    long refCount;
};

struct VptrOverlay { void* vptr; };

struct CombatMagicCasterInvisibility : NiRefObject {
    CombatInventoryItemStaff* owner;
    void* data;
};

CombatMagicCasterInvisibility* CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_54(CombatInventoryItemStaff* item) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CombatMagicCasterInvisibility), 0, 0);
    if (mem) {
        CombatMagicCasterInvisibility* obj = (CombatMagicCasterInvisibility*)mem;
        obj->NiRefObject::NiRefObject();
        ((VptrOverlay*)obj)->vptr = &CombatMagicCaster_vftable;
        CombatInventoryItemStaff* CombatMagicCasterInvisibility::* pOwner = &CombatMagicCasterInvisibility::owner;
        obj->*pOwner = item;
        if (item) _InterlockedIncrement(&item->refCount);
        obj->data = obj->owner->getCasterData();
        ((VptrOverlay*)obj)->vptr = &CombatMagicCasterInvisibility_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_54

// @f4 0x14107def0
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_55 {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern long NiRefObject_ms_uiObjects;
extern char NiRefObject_vftable;
extern char CombatMagicCaster_vftable;
extern char CombatMagicCasterLight_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct RefOwner {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4();
    virtual void slot_5();
    virtual void slot_6();
    virtual void slot_7();
    virtual void slot_8();
    virtual void slot_9();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_20();
    virtual void slot_21();
    virtual void* slot_22();

    uint32_t refCount;
};

struct RefPtr {
    RefOwner* ptr;

    RefPtr& operator=(RefOwner* newPtr)
    {
        ptr = newPtr;
        if (newPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&newPtr->refCount));
        return *this;
    }

    RefOwner* operator->() const { return ptr; }
};

struct HeldObject {
    const void* vtable;
    uint32_t refCount;
    RefPtr owner;
    void* value;
};

// Allocates a 0x20-byte object, holds a reference to the owner and stores a value obtained from it.
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_55(RefOwner* owner)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    HeldObject* object = static_cast<HeldObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false));
    if (object) {
        object->vtable = &NiRefObject_vftable;
        object->refCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
        object->vtable = &CombatMagicCaster_vftable;
        object->owner = owner;
        object->value = object->owner->slot_22();
        object->vtable = &CombatMagicCasterLight_vftable;
        return object;
    }
    return 0;
}
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_55

// @f4 0x14107dfa0
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_56 {

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void CombatMagicCasterOffensive_ctor(void*, void*);
void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);

void CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_56(void* object)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 48, 0, 0);
    if (result != 0) {
        CombatMagicCasterOffensive_ctor(result, object);
    }
}
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_56

// @f4 0x14107e000
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_57 {
// Stand-in for the staff-type inventory item the caster is built from.  src: RTTI
// (??_R0?AVCombatInventoryItemStaff@@@8).  Only the refcount at +0x8 and the virtual
// slot at 0xb0 are used by this factory.
class CombatInventoryItemStaff {
public:
    virtual void vm00();
    virtual void vm01();
    virtual void vm02();
    virtual void vm03();
    virtual void vm04();
    virtual void vm05();
    virtual void vm06();
    virtual void vm07();
    virtual void vm08();
    virtual void vm09();
    virtual void vm10();
    virtual void vm11();
    virtual void vm12();
    virtual void vm13();
    virtual void vm14();
    virtual void vm15();
    virtual void vm16();
    virtual void vm17();
    virtual void vm18();
    virtual void vm19();
    virtual void vm20();
    virtual void vm21();
    virtual void* vm22();       // slot 0xb0: the object the caster keeps
    volatile long refCount;     // +0x8
};

// Counted pointer to a refcounted object: the constructor stores the pointer and then
// takes a reference.  src: reasoned (Gamebryo counted-pointer idiom)
template <class T>
class NiPointer {
public:
    NiPointer(T* a_object) : object(a_object)
    {
        if (a_object)
            _InterlockedIncrement(&a_object->refCount);
    }
    T* object;  // +0x0
};

extern volatile long NiRefObject_ms_uiObjects;  // live refcounted-object counter
extern unsigned char MemoryManager_Instance_cbuffer;  // shared memory heap
extern unsigned int MemoryManager_Instance_uiinitFence;   // heap init state (2 = ready)

void MemoryManager_UpdateInitState(void* heap, unsigned int* state);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int align, unsigned int flags);

// src: RTTI (??_7NiRefObject@@6B@)
class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual void vm00();
    unsigned int refCount;  // +0x8
};

// src: RTTI (??_7CombatMagicCaster@@6B@)
class CombatMagicCaster : public NiRefObject {
public:
    CombatMagicCaster(CombatInventoryItemStaff* a_item) : item(a_item)
    {
        caster = item.object->vm22();
    }
    virtual void vm00();
    NiPointer<CombatInventoryItemStaff> item;  // +0x10
    void* caster;                              // +0x18
};

// src: RTTI (??_7CombatMagicCasterParalyze@@6B@)
class CombatMagicCasterParalyze : public CombatMagicCaster {
public:
    CombatMagicCasterParalyze(CombatInventoryItemStaff* a_item) : CombatMagicCaster(a_item) {}
    virtual void vm00();
};

// src: RTTI (owner ?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterParalyze@@)
CombatMagicCasterParalyze* CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_57(CombatInventoryItemStaff* item)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CombatMagicCasterParalyze* mem =
        (CombatMagicCasterParalyze*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, 0);
    if (mem)
    {
        mem->CombatMagicCasterParalyze::CombatMagicCasterParalyze(item);
        return mem;
    }
    return 0;
}
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_57

// @f4 0x14107e0b0
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_58 {

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void CombatMagicCasterReanimate_ctor(void*, void*);
void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);

void CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_58(void* object)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 48, 0, 0);
    if (result != 0) {
        CombatMagicCasterReanimate_ctor(result, object);
    }
}
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_58

// @f4 0x14107e110
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_59 {

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void CombatMagicCasterRestore_ctor(void*, void*);
void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);

void CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_59(void* object)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 48, 0, 0);
    if (result != 0) {
        CombatMagicCasterRestore_ctor(result, object);
    }
}
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_59

// @f4 0x14107e170
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_60 {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern long NiRefObject_ms_uiObjects;
extern char NiRefObject_vftable;
extern char CombatMagicCaster_vftable;
extern char CombatMagicCasterScript_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct RefOwner {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4();
    virtual void slot_5();
    virtual void slot_6();
    virtual void slot_7();
    virtual void slot_8();
    virtual void slot_9();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_20();
    virtual void slot_21();
    virtual void* slot_22();

    uint32_t refCount;
};

struct RefPtr {
    RefOwner* ptr;

    RefPtr& operator=(RefOwner* newPtr)
    {
        ptr = newPtr;
        if (newPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&newPtr->refCount));
        return *this;
    }

    RefOwner* operator->() const { return ptr; }
};

struct HeldObject {
    const void* vtable;
    uint32_t refCount;
    RefPtr owner;
    void* value;
};

// Allocates a 0x20-byte object, holds a reference to the owner and stores a value obtained from it.
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_60(RefOwner* owner)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    HeldObject* object = static_cast<HeldObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false));
    if (object) {
        object->vtable = &NiRefObject_vftable;
        object->refCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
        object->vtable = &CombatMagicCaster_vftable;
        object->owner = owner;
        object->value = object->owner->slot_22();
        object->vtable = &CombatMagicCasterScript_vftable;
        return object;
    }
    return 0;
}
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_60

// @f4 0x14107e220
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_61 {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern long NiRefObject_ms_uiObjects;
extern char NiRefObject_vftable;
extern char CombatMagicCaster_vftable;
extern char CombatMagicCasterStagger_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct RefOwner {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4();
    virtual void slot_5();
    virtual void slot_6();
    virtual void slot_7();
    virtual void slot_8();
    virtual void slot_9();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_20();
    virtual void slot_21();
    virtual void* slot_22();

    uint32_t refCount;
};

struct RefPtr {
    RefOwner* ptr;

    RefPtr& operator=(RefOwner* newPtr)
    {
        ptr = newPtr;
        if (newPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&newPtr->refCount));
        return *this;
    }

    RefOwner* operator->() const { return ptr; }
};

struct HeldObject {
    const void* vtable;
    uint32_t refCount;
    RefPtr owner;
    void* value;
};

// Allocates a 0x20-byte object, holds a reference to the owner and stores a value obtained from it.
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_61(RefOwner* owner)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    HeldObject* object = static_cast<HeldObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false));
    if (object) {
        object->vtable = &NiRefObject_vftable;
        object->refCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
        object->vtable = &CombatMagicCaster_vftable;
        object->owner = owner;
        object->value = object->owner->slot_22();
        object->vtable = &CombatMagicCasterStagger_vftable;
        return object;
    }
    return 0;
}
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_61

// @f4 0x14107e2d0
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_62 {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern long NiRefObject_ms_uiObjects;
extern char NiRefObject_vftable;
extern char CombatMagicCaster_vftable;
extern char CombatMagicCasterSummon_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct RefOwner {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4();
    virtual void slot_5();
    virtual void slot_6();
    virtual void slot_7();
    virtual void slot_8();
    virtual void slot_9();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_20();
    virtual void slot_21();
    virtual void* slot_22();

    uint32_t refCount;
};

struct RefPtr {
    RefOwner* ptr;

    RefPtr& operator=(RefOwner* newPtr)
    {
        ptr = newPtr;
        if (newPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&newPtr->refCount));
        return *this;
    }

    RefOwner* operator->() const { return ptr; }
};

struct HeldObject {
    const void* vtable;
    uint32_t refCount;
    RefPtr owner;
    void* value;
};

// Allocates a 0x20-byte object, holds a reference to the owner and stores a value obtained from it.
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_62(RefOwner* owner)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    HeldObject* object = static_cast<HeldObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false));
    if (object) {
        object->vtable = &NiRefObject_vftable;
        object->refCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
        object->vtable = &CombatMagicCaster_vftable;
        object->owner = owner;
        object->value = object->owner->slot_22();
        object->vtable = &CombatMagicCasterSummon_vftable;
        return object;
    }
    return 0;
}
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_62

// @f4 0x14107e380
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_63 {
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern long NiRefObject_ms_uiObjects;
extern char NiRefObject_vftable;
extern char CombatMagicCaster_vftable;
extern char CombatMagicCasterTargetEffect_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

struct RefOwner {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4();
    virtual void slot_5();
    virtual void slot_6();
    virtual void slot_7();
    virtual void slot_8();
    virtual void slot_9();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_20();
    virtual void slot_21();
    virtual void* slot_22();

    uint32_t refCount;
};

struct RefPtr {
    RefOwner* ptr;

    RefPtr& operator=(RefOwner* newPtr)
    {
        ptr = newPtr;
        if (newPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&newPtr->refCount));
        return *this;
    }

    RefOwner* operator->() const { return ptr; }
};

struct HeldObject {
    const void* vtable;
    uint32_t refCount;
    RefPtr owner;
    void* value;
};

// Allocates a 0x20-byte object, holds a reference to the owner and stores a value obtained from it.
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_63(RefOwner* owner)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    HeldObject* object = static_cast<HeldObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false));
    if (object) {
        object->vtable = &NiRefObject_vftable;
        object->refCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
        object->vtable = &CombatMagicCaster_vftable;
        object->owner = owner;
        object->value = object->owner->slot_22();
        object->vtable = &CombatMagicCasterTargetEffect_vftable;
        return object;
    }
    return 0;
}
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_63

// @f4 0x14107e430
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_64 {

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void CombatMagicCasterWard_ctor(void*, void*);
void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);

void CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_64(void* object)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 40, 0, 0);
    if (result != 0) {
        CombatMagicCasterWard_ctor(result, object);
    }
}
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatMagicCaster_64

// @f4 0x14107e490
namespace ns_BSTScatterTableHeapAllocator_Deallocate_CombatMagicCaster {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_CombatMagicCaster(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_CombatMagicCaster

// @f4 0x14107e4d0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatMagicCaster(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e4f0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_2 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatMagicCaster_2(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_2
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e510
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_3 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatMagicCaster_3(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_3
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e530
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_4 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatMagicCaster_4(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_4
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e550
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_5 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatMagicCaster_5(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_5
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e570
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_6 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatMagicCaster_6(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_6
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e590
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_7 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatMagicCaster_7(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_7
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e5b0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_8 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatMagicCaster_8(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_8
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e5d0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_9 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatMagicCaster_9(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_9
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e5f0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_10 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatMagicCaster_10(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_10
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e610
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_11 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatMagicCaster_11(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_11
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e630
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_12 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatMagicCaster_12(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_12
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e650
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_13 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatMagicCaster_13(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_13
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e670
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_14 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatMagicCaster_14(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_14
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e690
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_15 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatMagicCaster_15(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_15
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e6b0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_16 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatMagicCaster_16(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_16
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e6d0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_17 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatMagicCaster_17(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_17
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e6f0
namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_18 {
// A polymorphic object whose deleting destructor occupies vtable slot 0.
struct Something {
    virtual ~Something();
};

// Deletes the carried object when one is present. The first parameter is part of the
// caller's uniform signature and is not used here.
void BSTDerivedCreator_Destroy_CombatMagicCaster_18(void* a1, Something* a2) {
    if (a2 != 0) {
        delete a2;
    }
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_18

// @f4 0x14107e710
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_19 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatMagicCaster_19(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_19
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e730
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_20 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatMagicCaster_20(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_20
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e750
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_21 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatMagicCaster_21(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_21
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e770
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_22 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatMagicCaster_22(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_22
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e790
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_23 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatMagicCaster_23(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_23
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e7b0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_24 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatMagicCaster_24(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_24
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e7d0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_25 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatMagicCaster_25(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_25
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e7f0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_26 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatMagicCaster_26(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_26
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e810
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_27 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatMagicCaster_27(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_27
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e830
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_28 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatMagicCaster_28(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_28
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e850
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_29 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatMagicCaster_29(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_29
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e870
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_30 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatMagicCaster_30(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_30
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e890
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_31 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatMagicCaster_31(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_31
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e8b0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_32 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatMagicCaster_32(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_32
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e8d0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_33 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatMagicCaster_33(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_33
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e8f0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_34 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatMagicCaster_34(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_34
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e910
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_35 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatMagicCaster_35(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_35
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e930
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_36 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatMagicCaster_36(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_36
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e950
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_37 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatMagicCaster_37(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_37
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e970
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_38 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatMagicCaster_38(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_38
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e990
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_39 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatMagicCaster_39(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_39
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e9b0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_40 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatMagicCaster_40(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_40
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e9d0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_41 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatMagicCaster_41(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_41
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e9f0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_42 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatMagicCaster_42(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_42
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107ea10
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_43 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatMagicCaster_43(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_43
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107ea30
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_44 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatMagicCaster_44(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_44
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107ea50
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_45 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatMagicCaster_45(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_45
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107ea70
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_46 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatMagicCaster_46(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_46
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107ea90
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_47 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatMagicCaster_47(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_47
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107eab0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_48 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatMagicCaster_48(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_48
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107ead0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_49 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatMagicCaster_49(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_49
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107eaf0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_50 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatMagicCaster_50(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_50
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107eb10
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_51 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatMagicCaster_51(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_51
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107eb30
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_52 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatMagicCaster_52(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_52
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107eb50
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_53 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatMagicCaster_53(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_53
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107eb70
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_54 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatMagicCaster_54(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_54
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107eb90
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_55 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatMagicCaster_55(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_55
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107ebb0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_56 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatMagicCaster_56(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_56
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107ebd0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_57 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatMagicCaster_57(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_57
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107ebf0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_58 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatMagicCaster_58(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_58
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107ec10
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_59 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatMagicCaster_59(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_59
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107ec30
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_60 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatMagicCaster_60(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_60
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107ec50
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_61 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatMagicCaster_61(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_61
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107ec70
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_62 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatMagicCaster_62(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_62
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107ec90
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_63 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatMagicCaster_63(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_63
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107ecb0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_64 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatMagicCaster_64(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatMagicCaster_64
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107ecd0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_CombatMagicCasterArmor_CombatObjectBase_Destroy {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_CombatMagicCasterArmor_CombatObjectBase_Destroy(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_CombatMagicCasterArmor_CombatObjectBase_Destroy
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107ecf0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_CombatMagicCasterBoundItem_CombatObjectBase_Destroy {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_CombatMagicCasterBoundItem_CombatObjectBase_Destroy(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_CombatMagicCasterBoundItem_CombatObjectBase_Destroy
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107ed10
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_CombatMagicCasterChameleon_CombatObjectBase_Destroy {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_CombatMagicCasterChameleon_CombatObjectBase_Destroy(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_CombatMagicCasterChameleon_CombatObjectBase_Destroy
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107ed30
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_CombatMagicCasterCloak_CombatObjectBase_Destroy {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_CombatMagicCasterCloak_CombatObjectBase_Destroy(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_CombatMagicCasterCloak_CombatObjectBase_Destroy
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107ed50
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_CombatMagicCasterDisarm_CombatObjectBase_Destroy {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_CombatMagicCasterDisarm_CombatObjectBase_Destroy(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_CombatMagicCasterDisarm_CombatObjectBase_Destroy
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107ed70
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_CombatMagicCasterInvisibility_CombatObjectBase_Destroy {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_CombatMagicCasterInvisibility_CombatObjectBase_Destroy(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_CombatMagicCasterInvisibility_CombatObjectBase_Destroy
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107ed90
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_CombatMagicCasterLight_CombatObjectBase_Destroy {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_CombatMagicCasterLight_CombatObjectBase_Destroy(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_CombatMagicCasterLight_CombatObjectBase_Destroy
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107edb0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_CombatMagicCasterOffensive_CombatObjectBase_Destroy {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_CombatMagicCasterOffensive_CombatObjectBase_Destroy(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_CombatMagicCasterOffensive_CombatObjectBase_Destroy
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107edd0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_CombatMagicCasterParalyze_CombatObjectBase_Destroy {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_CombatMagicCasterParalyze_CombatObjectBase_Destroy(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_CombatMagicCasterParalyze_CombatObjectBase_Destroy
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107edf0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_CombatMagicCasterReanimate_CombatObjectBase_Destroy {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_CombatMagicCasterReanimate_CombatObjectBase_Destroy(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_CombatMagicCasterReanimate_CombatObjectBase_Destroy
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107ee10
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_CombatMagicCasterRestore_CombatObjectBase_Destroy {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_CombatMagicCasterRestore_CombatObjectBase_Destroy(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_CombatMagicCasterRestore_CombatObjectBase_Destroy
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107ee30
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_CombatMagicCasterScript_CombatObjectBase_Destroy {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_CombatMagicCasterScript_CombatObjectBase_Destroy(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_CombatMagicCasterScript_CombatObjectBase_Destroy
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107ee50
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_CombatMagicCasterStagger_CombatObjectBase_Destroy {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_CombatMagicCasterStagger_CombatObjectBase_Destroy(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_CombatMagicCasterStagger_CombatObjectBase_Destroy
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107ee70
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_CombatMagicCasterSummon_CombatObjectBase_Destroy {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_CombatMagicCasterSummon_CombatObjectBase_Destroy(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_CombatMagicCasterSummon_CombatObjectBase_Destroy
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107ee90
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_CombatMagicCasterTargetEffect_CombatObjectBase_Destroy {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_CombatMagicCasterTargetEffect_CombatObjectBase_Destroy(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_CombatMagicCasterTargetEffect_CombatObjectBase_Destroy
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107eeb0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_CombatMagicCasterWard_CombatObjectBase_Destroy {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_CombatMagicCasterWard_CombatObjectBase_Destroy(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_CombatMagicCasterWard_CombatObjectBase_Destroy
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107eed0
namespace ns_BSTScatterTableKernel_DestructEntry_CombatMagicCaster {
struct Self {
    void* f0;
    void* f1;
    void* value;
};

void BSTScatterTableKernel_DestructEntry_CombatMagicCaster(Self* self)
{
    self->value = nullptr;
}
}   // namespace ns_BSTScatterTableKernel_DestructEntry_CombatMagicCaster

// @f4 0x14107eee0
namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster {
class CombatInventoryItemMagic;

class CombatMagicCasterArmor;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterArmor>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatMagicCaster(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterArmor>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster

// @f4 0x14107eef0
namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_2 {
class CombatInventoryItemMagic;

class CombatMagicCasterBoundItem;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterBoundItem>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatMagicCaster_2(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterBoundItem>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_2

// @f4 0x14107ef00
namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_3 {
class CombatInventoryItemMagic;

class CombatMagicCasterChameleon;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterChameleon>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatMagicCaster_3(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterChameleon>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_3

// @f4 0x14107ef10
namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_4 {
class CombatInventoryItemMagic;

class CombatMagicCasterCloak;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterCloak>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatMagicCaster_4(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterCloak>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_4

// @f4 0x14107ef20
namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_5 {
class CombatInventoryItemMagic;

class CombatMagicCasterDisarm;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterDisarm>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatMagicCaster_5(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterDisarm>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_5

// @f4 0x14107ef30
namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_6 {
class CombatInventoryItemMagic;

class CombatMagicCasterInvisibility;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterInvisibility>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatMagicCaster_6(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterInvisibility>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_6

// @f4 0x14107ef40
namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_7 {
class CombatInventoryItemMagic;

class CombatMagicCasterLight;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatMagicCaster_7(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_7

// @f4 0x14107ef50
namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_8 {
class CombatInventoryItemMagic;

class CombatMagicCasterOffensive;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatMagicCaster_8(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_8

// @f4 0x14107ef60
namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_9 {
class CombatInventoryItemMagic;

class CombatMagicCasterParalyze;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterParalyze>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatMagicCaster_9(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterParalyze>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_9

// @f4 0x14107ef70
namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_10 {
class CombatInventoryItemMagic;

class CombatMagicCasterReanimate;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatMagicCaster_10(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_10

// @f4 0x14107ef80
namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_11 {
class CombatInventoryItemMagic;

class CombatMagicCasterRestore;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterRestore>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatMagicCaster_11(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterRestore>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_11

// @f4 0x14107ef90
namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_12 {
class CombatInventoryItemMagic;

class CombatMagicCasterScript;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterScript>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatMagicCaster_12(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterScript>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_12

// @f4 0x14107efa0
namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_13 {
class CombatInventoryItemMagic;

class CombatMagicCasterStagger;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterStagger>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatMagicCaster_13(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterStagger>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_13

// @f4 0x14107efb0
namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_14 {
class CombatInventoryItemMagic;

class CombatMagicCasterSummon;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterSummon>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatMagicCaster_14(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterSummon>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_14

// @f4 0x14107efc0
namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_15 {
class CombatInventoryItemMagic;

class CombatMagicCasterTargetEffect;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatMagicCaster_15(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_15

// @f4 0x14107efd0
namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_16 {
class CombatInventoryItemMagic;

class CombatMagicCasterWard;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterWard>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatMagicCaster_16(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterWard>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_16

// @f4 0x14107efe0
namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_17 {
class CombatInventoryItemPotion;

class CombatMagicCasterArmor;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterArmor>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatMagicCaster_17(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterArmor>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_17

// @f4 0x14107eff0
namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_18 {
class CombatInventoryItemPotion;

class CombatMagicCasterBoundItem;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterBoundItem>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatMagicCaster_18(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterBoundItem>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_18

// @f4 0x14107f000
namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_19 {
class CombatInventoryItemPotion;

class CombatMagicCasterChameleon;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterChameleon>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatMagicCaster_19(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterChameleon>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_19

// @f4 0x14107f010
namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_20 {
class CombatInventoryItemPotion;

class CombatMagicCasterCloak;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterCloak>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatMagicCaster_20(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterCloak>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_20

// @f4 0x14107f020
namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_21 {
class CombatInventoryItemPotion;

class CombatMagicCasterDisarm;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterDisarm>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatMagicCaster_21(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterDisarm>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_21

// @f4 0x14107f030
namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_22 {
class CombatInventoryItemPotion;

class CombatMagicCasterInvisibility;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterInvisibility>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatMagicCaster_22(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterInvisibility>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_22

// @f4 0x14107f040
namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_23 {
class CombatInventoryItemPotion;

class CombatMagicCasterLight;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterLight>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatMagicCaster_23(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterLight>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_23

// @f4 0x14107f050
namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_24 {
class CombatInventoryItemPotion;

class CombatMagicCasterOffensive;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterOffensive>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatMagicCaster_24(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterOffensive>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_24

// @f4 0x14107f060
namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_25 {
class CombatInventoryItemPotion;

class CombatMagicCasterParalyze;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterParalyze>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatMagicCaster_25(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterParalyze>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_25

// @f4 0x14107f070
namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_26 {
class CombatInventoryItemPotion;

class CombatMagicCasterReanimate;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterReanimate>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatMagicCaster_26(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterReanimate>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_26

// @f4 0x14107f080
namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_27 {
class CombatInventoryItemPotion;

class CombatMagicCasterRestore;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterRestore>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatMagicCaster_27(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterRestore>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_27

// @f4 0x14107f090
namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_28 {
class CombatInventoryItemPotion;

class CombatMagicCasterScript;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterScript>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatMagicCaster_28(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterScript>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_28

// @f4 0x14107f0a0
namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_29 {
class CombatInventoryItemPotion;

class CombatMagicCasterStagger;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterStagger>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatMagicCaster_29(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterStagger>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_29

// @f4 0x14107f0b0
namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_30 {
class CombatInventoryItemPotion;

class CombatMagicCasterSummon;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterSummon>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatMagicCaster_30(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterSummon>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_30

// @f4 0x14107f0c0
namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_31 {
class CombatInventoryItemPotion;

class CombatMagicCasterTargetEffect;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterTargetEffect>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatMagicCaster_31(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterTargetEffect>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_31

// @f4 0x14107f0d0
namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_32 {
class CombatInventoryItemPotion;

class CombatMagicCasterWard;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterWard>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatMagicCaster_32(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterWard>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_32

// @f4 0x14107f0e0
namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_33 {
class CombatInventoryItemScroll;

class CombatMagicCasterArmor;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterArmor>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatMagicCaster_33(CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterArmor>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_33

// @f4 0x14107f0f0
namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_34 {
class CombatInventoryItemScroll;

class CombatMagicCasterBoundItem;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterBoundItem>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatMagicCaster_34(CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterBoundItem>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_34

// @f4 0x14107f100
namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_35 {
class CombatInventoryItemScroll;

class CombatMagicCasterChameleon;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterChameleon>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatMagicCaster_35(CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterChameleon>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_35

// @f4 0x14107f110
namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_36 {
class CombatInventoryItemScroll;

class CombatMagicCasterCloak;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterCloak>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatMagicCaster_36(CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterCloak>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_36

// @f4 0x14107f120
namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_37 {
class CombatInventoryItemScroll;

class CombatMagicCasterDisarm;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterDisarm>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatMagicCaster_37(CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterDisarm>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_37

// @f4 0x14107f130
namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_38 {
class CombatInventoryItemScroll;

class CombatMagicCasterInvisibility;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterInvisibility>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatMagicCaster_38(CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterInvisibility>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_38

// @f4 0x14107f140
namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_39 {
class CombatInventoryItemScroll;

class CombatMagicCasterLight;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterLight>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatMagicCaster_39(CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterLight>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_39

// @f4 0x14107f150
namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_40 {
class CombatInventoryItemScroll;

class CombatMagicCasterOffensive;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterOffensive>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatMagicCaster_40(CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterOffensive>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_40

// @f4 0x14107f160
namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_41 {
class CombatInventoryItemScroll;

class CombatMagicCasterParalyze;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatMagicCaster_41(CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_41

// @f4 0x14107f170
namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_42 {
class CombatInventoryItemScroll;

class CombatMagicCasterReanimate;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterReanimate>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatMagicCaster_42(CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterReanimate>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_42

// @f4 0x14107f180
namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_43 {
class CombatInventoryItemScroll;

class CombatMagicCasterRestore;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterRestore>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatMagicCaster_43(CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterRestore>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_43

// @f4 0x14107f190
namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_44 {
class CombatInventoryItemScroll;

class CombatMagicCasterScript;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterScript>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatMagicCaster_44(CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterScript>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_44

// @f4 0x14107f1a0
namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_45 {
class CombatInventoryItemScroll;

class CombatMagicCasterStagger;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterStagger>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatMagicCaster_45(CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterStagger>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_45

// @f4 0x14107f1b0
namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_46 {
class CombatInventoryItemScroll;

class CombatMagicCasterSummon;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterSummon>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatMagicCaster_46(CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterSummon>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_46

// @f4 0x14107f1c0
namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_47 {
class CombatInventoryItemScroll;

class CombatMagicCasterTargetEffect;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterTargetEffect>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatMagicCaster_47(CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterTargetEffect>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_47

// @f4 0x14107f1d0
namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_48 {
class CombatInventoryItemScroll;

class CombatMagicCasterWard;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterWard>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatMagicCaster_48(CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterWard>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_48

// @f4 0x14107f1e0
namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_49 {
class CombatInventoryItemStaff;

class CombatMagicCasterArmor;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterArmor>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatMagicCaster_49(CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterArmor>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_49

// @f4 0x14107f1f0
namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_50 {
class CombatInventoryItemStaff;

class CombatMagicCasterBoundItem;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterBoundItem>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatMagicCaster_50(CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterBoundItem>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_50

// @f4 0x14107f200
namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_51 {
class CombatInventoryItemStaff;

class CombatMagicCasterChameleon;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterChameleon>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatMagicCaster_51(CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterChameleon>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_51

// @f4 0x14107f210
namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_52 {
class CombatInventoryItemStaff;

class CombatMagicCasterCloak;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterCloak>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatMagicCaster_52(CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterCloak>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_52

// @f4 0x14107f220
namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_53 {
class CombatInventoryItemStaff;

class CombatMagicCasterDisarm;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterDisarm>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatMagicCaster_53(CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterDisarm>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_53

// @f4 0x14107f230
namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_54 {
class CombatInventoryItemStaff;

class CombatMagicCasterInvisibility;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterInvisibility>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatMagicCaster_54(CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterInvisibility>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_54

// @f4 0x14107f240
namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_55 {
class CombatInventoryItemStaff;

class CombatMagicCasterLight;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterLight>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatMagicCaster_55(CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterLight>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_55

// @f4 0x14107f250
namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_56 {
class CombatInventoryItemStaff;

class CombatMagicCasterOffensive;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterOffensive>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatMagicCaster_56(CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterOffensive>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_56

// @f4 0x14107f260
namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_57 {
class CombatInventoryItemStaff;

class CombatMagicCasterParalyze;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterParalyze>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatMagicCaster_57(CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterParalyze>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_57

// @f4 0x14107f270
namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_58 {
class CombatInventoryItemStaff;

class CombatMagicCasterReanimate;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterReanimate>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatMagicCaster_58(CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterReanimate>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_58

// @f4 0x14107f280
namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_59 {
class CombatInventoryItemStaff;

class CombatMagicCasterRestore;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterRestore>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatMagicCaster_59(CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterRestore>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_59

// @f4 0x14107f290
namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_60 {
class CombatInventoryItemStaff;

class CombatMagicCasterScript;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterScript>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatMagicCaster_60(CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterScript>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_60

// @f4 0x14107f2a0
namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_61 {
class CombatInventoryItemStaff;

class CombatMagicCasterStagger;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterStagger>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatMagicCaster_61(CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterStagger>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_61

// @f4 0x14107f2b0
namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_62 {
class CombatInventoryItemStaff;

class CombatMagicCasterSummon;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterSummon>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatMagicCaster_62(CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterSummon>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_62

// @f4 0x14107f2c0
namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_63 {
class CombatInventoryItemStaff;

class CombatMagicCasterTargetEffect;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterTargetEffect>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatMagicCaster_63(CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterTargetEffect>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_63

// @f4 0x14107f2d0
namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_64 {
class CombatInventoryItemStaff;

class CombatMagicCasterWard;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterWard>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatMagicCaster_64(CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterWard>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatMagicCaster_64

// @f4 0x14107f2e0
namespace ns_CombatMagicCaster_Equip {
// Does nothing (an empty override or callback).
void CombatMagicCaster_Equip()
{
}
}   // namespace ns_CombatMagicCaster_Equip

// @f4 0x14107f2f0
namespace ns_BSTArray_NiPointer_CombatThreat_BSTArrayHeapAllocator_GetAt {
// BSTArray_NiPointer_CombatThreat_BSTArrayHeapAllocator_GetAt: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object {
    uint64_t* data;  // 00

    uint64_t* BSTArray_NiPointer_CombatThreat_BSTArrayHeapAllocator_GetAt(uint32_t a_index);
};

uint64_t* Object::BSTArray_NiPointer_CombatThreat_BSTArrayHeapAllocator_GetAt(uint32_t a_index)
{
    return &data[a_index];
}
}   // namespace ns_BSTArray_NiPointer_CombatThreat_BSTArrayHeapAllocator_GetAt

// @f4 0x14107f300
namespace ns_BSTHashMapBase_GetAt_u_int64_CombatMagicEffectData {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_u_int64_CombatMagicEffectData(void*);

void BSTHashMapBase_GetAt_u_int64_CombatMagicEffectData(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_u_int64_CombatMagicEffectData(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_GetAt_u_int64_CombatMagicEffectData

// @f4 0x14107f310
namespace ns_BSTScatterTableKernel_GetAt_CombatMagicCaster_2 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_CombatMagicCaster_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_CombatMagicCaster_2(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_CombatMagicCaster_2

// @f4 0x14107f370
namespace ns_BSTScatterTableBase_GetAtImpl_u_int64_CombatMagicEffectData {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl_u_int64_CombatMagicEffectData(HashTable *table, const void **key, uint64_t *out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_u_int64_CombatMagicEffectData

// @f4 0x14107f410
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster {
struct Object
{
    uint8_t unknown000[0x40];
    float unknown040;
};

extern float fCombatMagicTacticalDuration_uValue_str;

int CombatInventoryItemMagicT_GetCategory_CombatMagicCaster(Object* object)
{
    return 4 + (fCombatMagicTacticalDuration_uValue_str > object->unknown040);
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster

// @f4 0x14107f430
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_2 {
extern "C" float fCombatMagicTacticalDuration_uValue_str;

struct TargetStruct
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    float unk40;
};

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_2(TargetStruct* self)
{
    float val = fCombatMagicTacticalDuration_uValue_str;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_2

// @f4 0x14107f450
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_3 {
extern "C" float fCombatMagicTacticalDuration_uValue_str;

struct TargetStruct
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    float unk40;
};

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_3(TargetStruct* self)
{
    float val = fCombatMagicTacticalDuration_uValue_str;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_3

// @f4 0x14107f470
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_4 {
extern "C" float fCombatMagicTacticalDuration_uValue_str;

struct TargetStruct
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    float unk40;
};

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_4(TargetStruct* self)
{
    float val = fCombatMagicTacticalDuration_uValue_str;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_4

// @f4 0x14107f490
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_5 {
class CombatInventoryItemMagic;
class CombatMagicCasterDisarm;
template <class Item, class Caster> class CombatInventoryItemMagicT;

unsigned int CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_5(const CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterDisarm>*)
{
    return 4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_5

// @f4 0x14107f4a0
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_6 {
extern "C" float fCombatMagicTacticalDuration_uValue_str;

struct TargetStruct
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    float unk40;
};

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_6(TargetStruct* self)
{
    float val = fCombatMagicTacticalDuration_uValue_str;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_6

// @f4 0x14107f4c0
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_7 {
class CombatInventoryItemMagic;
class CombatMagicCasterLight;
template <class Item, class Caster> class CombatInventoryItemMagicT;

unsigned int CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_7(const CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight>*)
{
    return 4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_7

// @f4 0x14107f4d0
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_8 {
int CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_8()
{
    return 0;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_8

// @f4 0x14107f4e0
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_9 {
extern "C" float fCombatParalyzeTacticalDuration_uValue_str;

struct TargetStruct
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    float unk40;
};

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_9(TargetStruct* self)
{
    float val = fCombatParalyzeTacticalDuration_uValue_str;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_9

// @f4 0x14107f500
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_10 {
class CombatInventoryItem {
public:
    enum CATEGORY : int;
};

struct EffectItemData {
    float magnitude;
    int area;
    int duration;
};

class EffectSetting {
public:
    unsigned char precedingData[0x70];
    struct EffectSettingData {
        unsigned char precedingArchetype[0x60];
        int archetype;
    } data;
};

class EffectItem {
public:
    EffectItemData data;
    EffectSetting* effectSetting;
};

class CombatInventoryItemMagic {
protected:
    virtual CombatInventoryItem::CATEGORY GetCategory() const;
    unsigned char precedingEffect[0x38 - sizeof(void*)];
    EffectItem* pEffect;
    float fDuration;
};

class CombatMagicCasterReanimate;
template <class Item, class Caster> class CombatInventoryItemMagicT;
template <> class CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate> : public CombatInventoryItemMagic {
protected:
    virtual CombatInventoryItem::CATEGORY GetCategory() const;
};

extern "C" const float real_7f7fffff;
extern "C" const float fCombatMagicTacticalDuration_uValue_str;

// src: PC_PDB_2019 0x14107f500
CombatInventoryItem::CATEGORY CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate>::GetCategory() const
{
    const float score = pEffect->effectSetting->data.archetype == 0x2f ? real_7f7fffff : fDuration;
    return static_cast<CombatInventoryItem::CATEGORY>(4 + !(score >= fCombatMagicTacticalDuration_uValue_str));
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_10

// @f4 0x14107f540
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_11 {
class CombatInventoryItemMagic;
class CombatMagicCasterRestore;
template <class Item, class Caster> class CombatInventoryItemMagicT;

unsigned int CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_10(const CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterRestore>*)
{
    return 1;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_11

// @f4 0x14107f570
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_13 {
extern "C" float fCombatMagicTacticalDuration_uValue_str;

struct TargetStruct
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    float unk40;
};

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_12(TargetStruct* self)
{
    float val = fCombatMagicTacticalDuration_uValue_str;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_13

// @f4 0x14107f590
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_14 {
extern "C" float fCombatMagicTacticalDuration_uValue_str;

struct TargetStruct
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    float unk40;
};

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_13(TargetStruct* self)
{
    float val = fCombatMagicTacticalDuration_uValue_str;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_14

// @f4 0x14107f5e0
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_16 {
// src: reasoned layout from this function: the inventory item (a float at +0x40)
struct CombatMagicItemView {
    uint8_t unk00[0x38];
    void* unk38;        // 38 (the item's magic data)
    float value;        // 40
};

extern float fCombatMagicBuffDuration_uValue_str;   // the threshold

// src: RTTI (slot 20 of .?AV?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterWard@@@@'s vtable); the function's name is not known. It returns 2, or 3 when the threshold fCombatMagicBuffDuration_uValue_str is above the item's +0x40 value.
uint32_t CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_15(CombatMagicItemView* item)
{
    return 2 + (fCombatMagicBuffDuration_uValue_str > item->value);
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_16

// @f4 0x14107f600
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_17 {
extern "C" float fCombatMagicTacticalDuration_uValue_str;

struct TargetStruct
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    float unk40;
};

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_16(TargetStruct* self)
{
    float val = fCombatMagicTacticalDuration_uValue_str;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_17

// @f4 0x14107f620
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_18 {
extern "C" float fCombatMagicTacticalDuration_uValue_str;

struct TargetStruct
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    float unk40;
};

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_17(TargetStruct* self)
{
    float val = fCombatMagicTacticalDuration_uValue_str;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_18

// @f4 0x14107f640
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_19 {
extern "C" float fCombatMagicTacticalDuration_uValue_str;

struct TargetStruct
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    float unk40;
};

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_18(TargetStruct* self)
{
    float val = fCombatMagicTacticalDuration_uValue_str;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_19

// @f4 0x14107f660
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_20 {
extern "C" float fCombatMagicTacticalDuration_uValue_str;

struct TargetStruct
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    float unk40;
};

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_19(TargetStruct* self)
{
    float val = fCombatMagicTacticalDuration_uValue_str;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_20

// @f4 0x14107f680
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_21 {
class CombatInventoryItemPotion;
class CombatMagicCasterDisarm;
template <class Item, class Caster> class CombatInventoryItemMagicT;

unsigned int CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_20(const CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterDisarm>*)
{
    return 4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_21

// @f4 0x14107f690
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_22 {
extern "C" float fCombatMagicTacticalDuration_uValue_str;

struct TargetStruct
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    float unk40;
};

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_21(TargetStruct* self)
{
    float val = fCombatMagicTacticalDuration_uValue_str;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_22

// @f4 0x14107f6b0
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_23 {
class CombatInventoryItemPotion;
class CombatMagicCasterLight;
template <class Item, class Caster> class CombatInventoryItemMagicT;

unsigned int CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_22(const CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterLight>*)
{
    return 4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_23

// @f4 0x14107f6c0
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_24 {
// Virtual slot 20 of CombatInventoryItemMagicT<CombatInventoryItemPotion,
// CombatMagicCasterOffensive> (RTTI): reports zero.
int CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_23()
{
    return 0;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_24

// @f4 0x14107f6d0
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_25 {
extern "C" float fCombatParalyzeTacticalDuration_uValue_str;

struct TargetStruct
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    float unk40;
};

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_24(TargetStruct* self)
{
    float val = fCombatParalyzeTacticalDuration_uValue_str;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_25

// @f4 0x14107f6f0
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_26 {
class CombatInventoryItem {
public:
    enum CATEGORY : int;
};

struct EffectItemData {
    float magnitude;
    int area;
    int duration;
};

class EffectSetting {
public:
    unsigned char precedingData[0x70];
    struct EffectSettingData {
        unsigned char precedingArchetype[0x60];
        int archetype;
    } data;
};

class EffectItem {
public:
    EffectItemData data;
    EffectSetting* effectSetting;
};

class CombatInventoryItemPotion {
protected:
    virtual CombatInventoryItem::CATEGORY GetCategory() const;
    unsigned char precedingEffect[0x38 - sizeof(void*)];
    EffectItem* pEffect;
    float fDuration;
};

class CombatMagicCasterReanimate;
template <class Item, class Caster> class CombatInventoryItemMagicT;
template <> class CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterReanimate> : public CombatInventoryItemPotion {
protected:
    virtual CombatInventoryItem::CATEGORY GetCategory() const;
};

extern "C" const float real_7f7fffff;
extern "C" const float fCombatMagicTacticalDuration_uValue_str;

// src: PC_PDB_2019 0x14107f6f0
CombatInventoryItem::CATEGORY CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterReanimate>::GetCategory() const
{
    const float score = pEffect->effectSetting->data.archetype == 0x2f ? real_7f7fffff : fDuration;
    return static_cast<CombatInventoryItem::CATEGORY>(4 + !(score >= fCombatMagicTacticalDuration_uValue_str));
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_26

// @f4 0x14107f730
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_27 {
class CombatInventoryItemPotion;
class CombatMagicCasterRestore;
template <class Item, class Caster> class CombatInventoryItemMagicT;

unsigned int CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_25(const CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterRestore>*)
{
    return 1;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_27

// @f4 0x14107f760
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_29 {
extern "C" float fCombatMagicTacticalDuration_uValue_str;

struct TargetStruct
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    float unk40;
};

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_27(TargetStruct* self)
{
    float val = fCombatMagicTacticalDuration_uValue_str;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_29

// @f4 0x14107f780
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_30 {
extern "C" float fCombatMagicTacticalDuration_uValue_str;

struct TargetStruct
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    float unk40;
};

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_28(TargetStruct* self)
{
    float val = fCombatMagicTacticalDuration_uValue_str;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_30

// @f4 0x14107f7d0
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_32 {
// src: reasoned layout from this function: the inventory item (a float at +0x40)
struct CombatMagicItemView {
    uint8_t unk00[0x38];
    void* unk38;        // 38 (the item's magic data)
    float value;        // 40
};

extern float fCombatMagicBuffDuration_uValue_str;   // the threshold

// src: RTTI (slot 20 of .?AV?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterWard@@@@'s vtable); the function's name is not known. It returns 2, or 3 when the threshold fCombatMagicBuffDuration_uValue_str is above the item's +0x40 value.
uint32_t CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_30(CombatMagicItemView* item)
{
    return 2 + (fCombatMagicBuffDuration_uValue_str > item->value);
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_32

// @f4 0x14107f7f0
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_33 {
extern "C" float fCombatMagicTacticalDuration_uValue_str;

struct TargetStruct
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    float unk40;
};

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_31(TargetStruct* self)
{
    float val = fCombatMagicTacticalDuration_uValue_str;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_33

// @f4 0x14107f810
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_34 {
extern "C" float fCombatMagicTacticalDuration_uValue_str;

struct TargetStruct
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    float unk40;
};

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_32(TargetStruct* self)
{
    float val = fCombatMagicTacticalDuration_uValue_str;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_34

// @f4 0x14107f830
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_35 {
extern "C" float fCombatMagicTacticalDuration_uValue_str;

struct TargetStruct
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    float unk40;
};

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_33(TargetStruct* self)
{
    float val = fCombatMagicTacticalDuration_uValue_str;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_35

// @f4 0x14107f850
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_36 {
extern "C" float fCombatMagicTacticalDuration_uValue_str;

struct TargetStruct
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    float unk40;
};

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_34(TargetStruct* self)
{
    float val = fCombatMagicTacticalDuration_uValue_str;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_36

// @f4 0x14107f870
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_37 {
class CombatInventoryItemScroll;
class CombatMagicCasterDisarm;
template <class Item, class Caster> class CombatInventoryItemMagicT;

unsigned int CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_35(const CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterDisarm>*)
{
    return 4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_37

// @f4 0x14107f880
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_38 {
extern "C" float fCombatMagicTacticalDuration_uValue_str;

struct TargetStruct
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    float unk40;
};

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_36(TargetStruct* self)
{
    float val = fCombatMagicTacticalDuration_uValue_str;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_38

// @f4 0x14107f8a0
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_39 {
class CombatInventoryItemScroll;
class CombatMagicCasterLight;
template <class Item, class Caster> class CombatInventoryItemMagicT;

unsigned int CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_37(const CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterLight>*)
{
    return 4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_39

// @f4 0x14107f8b0
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_40 {
// CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterOffensive> (src: RTTI).
// The real type is not in include/ yet; this stand-in declares only what the target needs.
class CombatInventoryItemMagicT {
public:
    // Virtual function slot 20 (src: RTTI).
    virtual int GetCategory();
};

int CombatInventoryItemMagicT::GetCategory() {
    return 0;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_40

// @f4 0x14107f8c0
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_41 {
extern "C" float fCombatParalyzeTacticalDuration_uValue_str;

struct TargetStruct
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    float unk40;
};

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_39(TargetStruct* self)
{
    float val = fCombatParalyzeTacticalDuration_uValue_str;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_41

// @f4 0x14107f8e0
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_42 {
class CombatInventoryItem {
public:
    enum CATEGORY : int;
};

struct EffectItemData {
    float magnitude;
    int area;
    int duration;
};

class EffectSetting {
public:
    unsigned char precedingData[0x70];
    struct EffectSettingData {
        unsigned char precedingArchetype[0x60];
        int archetype;
    } data;
};

class EffectItem {
public:
    EffectItemData data;
    EffectSetting* effectSetting;
};

class CombatInventoryItemScroll {
protected:
    virtual CombatInventoryItem::CATEGORY GetCategory() const;
    unsigned char precedingEffect[0x38 - sizeof(void*)];
    EffectItem* pEffect;
    float fDuration;
};

class CombatMagicCasterReanimate;
template <class Item, class Caster> class CombatInventoryItemMagicT;
template <> class CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterReanimate> : public CombatInventoryItemScroll {
protected:
    virtual CombatInventoryItem::CATEGORY GetCategory() const;
};

extern "C" const float real_7f7fffff;
extern "C" const float fCombatMagicTacticalDuration_uValue_str;

// src: PC_PDB_2019 0x14107f8e0
CombatInventoryItem::CATEGORY CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterReanimate>::GetCategory() const
{
    const float score = pEffect->effectSetting->data.archetype == 0x2f ? real_7f7fffff : fDuration;
    return static_cast<CombatInventoryItem::CATEGORY>(4 + !(score >= fCombatMagicTacticalDuration_uValue_str));
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_42

// @f4 0x14107f920
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_43 {
// Reports that the object may be used: always true.
unsigned int CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_40(const void* object)
{
    (void)object;
    return 1;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_43

// @f4 0x14107f950
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_45 {
extern "C" float fCombatMagicTacticalDuration_uValue_str;

struct TargetStruct
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    float unk40;
};

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_42(TargetStruct* self)
{
    float val = fCombatMagicTacticalDuration_uValue_str;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_45

// @f4 0x14107f970
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_46 {
struct Sample;

extern float fCombatMagicTacticalDuration_uValue_str;

uint32_t CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_43(const Sample* sample)
{
    const size_t valueOffset = 0x40;
    const float value = *reinterpret_cast<const float*>(
        reinterpret_cast<const unsigned char*>(sample) + valueOffset);
    return 4 + (fCombatMagicTacticalDuration_uValue_str > value);
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_46

// @f4 0x14107f9c0
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_48 {
// src: reasoned layout from this function: the inventory item (a float at +0x40)
struct CombatMagicItemView {
    uint8_t unk00[0x38];
    void* unk38;        // 38 (the item's magic data)
    float value;        // 40
};

extern float fCombatMagicBuffDuration_uValue_str;   // the threshold

// src: RTTI (slot 20 of .?AV?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterWard@@@@'s vtable); the function's name is not known. It returns 2, or 3 when the threshold fCombatMagicBuffDuration_uValue_str is above the item's +0x40 value.
uint32_t CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_45(CombatMagicItemView* item)
{
    return 2 + (fCombatMagicBuffDuration_uValue_str > item->value);
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_48

// @f4 0x14107f9e0
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_49 {
// CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterArmor> virtual function slot 20: returns 5
// when the item's value at +40 is below the threshold setting, else 4.  The class is a stand-in for that
// specialisation.  src: RTTI (owner class)

extern const float fCombatMagicTacticalDuration_uValue_str;  // threshold (a game setting's value)

class StaffArmorItem
{
public:
	uint32_t CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_46();

	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
	uint64_t unk38;  // 38
	float value;     // 40
};

uint32_t StaffArmorItem::CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_46()
{
	return (fCombatMagicTacticalDuration_uValue_str > value) + 4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_49

// @f4 0x14107fa00
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_50 {
extern "C" float fCombatMagicTacticalDuration_uValue_str;

struct TargetStruct
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    float unk40;
};

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_47(TargetStruct* self)
{
    float val = fCombatMagicTacticalDuration_uValue_str;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_50

// @f4 0x14107fa20
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_51 {
extern "C" float fCombatMagicTacticalDuration_uValue_str;

struct TargetStruct
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    float unk40;
};

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_48(TargetStruct* self)
{
    float val = fCombatMagicTacticalDuration_uValue_str;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_51

// @f4 0x14107fa40
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_52 {
extern "C" float fCombatMagicTacticalDuration_uValue_str;

struct TargetStruct
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    float unk40;
};

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_49(TargetStruct* self)
{
    float val = fCombatMagicTacticalDuration_uValue_str;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_52

// @f4 0x14107fa60
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_53 {
// Returns the fixed value 0x4; what the value means is not known yet.
int CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_50()
{
    return 0x4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_53

// @f4 0x14107fa70
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_54 {
extern "C" float fCombatMagicTacticalDuration_uValue_str;

struct TargetStruct
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    float unk40;
};

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_51(TargetStruct* self)
{
    float val = fCombatMagicTacticalDuration_uValue_str;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_54

// @f4 0x14107fa90
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_55 {
// Returns the fixed value 0x4; what the value means is not known yet.
int CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_52()
{
    return 0x4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_55

// @f4 0x14107faa0
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_56 {
// Slot 20 of CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterOffensive>
// (RTTI): reports no value.
int CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_53()
{
    return 0;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_56

// @f4 0x14107fab0
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_57 {
extern "C" float fCombatParalyzeTacticalDuration_uValue_str;

struct TargetStruct
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    float unk40;
};

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_54(TargetStruct* self)
{
    float val = fCombatParalyzeTacticalDuration_uValue_str;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_57

// @f4 0x14107fad0
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_58 {
class CombatInventoryItem {
public:
    enum CATEGORY : int;
};

struct EffectItemData {
    float magnitude;
    int area;
    int duration;
};

class EffectSetting {
public:
    unsigned char precedingData[0x70];
    struct EffectSettingData {
        unsigned char precedingArchetype[0x60];
        int archetype;
    } data;
};

class EffectItem {
public:
    EffectItemData data;
    EffectSetting* effectSetting;
};

class CombatInventoryItemStaff {
protected:
    virtual CombatInventoryItem::CATEGORY GetCategory() const;
    unsigned char precedingEffect[0x38 - sizeof(void*)];
    EffectItem* pEffect;
    float fDuration;
};

class CombatMagicCasterReanimate;
template <class Item, class Caster> class CombatInventoryItemMagicT;
template <> class CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterReanimate> : public CombatInventoryItemStaff {
protected:
    virtual CombatInventoryItem::CATEGORY GetCategory() const;
};

extern "C" const float real_7f7fffff;
extern "C" const float fCombatMagicTacticalDuration_uValue_str;

// src: PC_PDB_2019 0x14107fad0
CombatInventoryItem::CATEGORY CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterReanimate>::GetCategory() const
{
    const float score = pEffect->effectSetting->data.archetype == 0x2f ? real_7f7fffff : fDuration;
    return static_cast<CombatInventoryItem::CATEGORY>(4 + !(score >= fCombatMagicTacticalDuration_uValue_str));
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_58

// @f4 0x14107fb10
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_59 {
// Returns the fixed value 0x1; what the value means is not known yet.
int CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_55()
{
    return 0x1;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_59

// @f4 0x14107fb40
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_61 {
extern "C" float fCombatMagicTacticalDuration_uValue_str;

struct TargetStruct
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    float unk40;
};

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_57(TargetStruct* self)
{
    float val = fCombatMagicTacticalDuration_uValue_str;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_61

// @f4 0x14107fb60
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_62 {
extern "C" float fCombatMagicTacticalDuration_uValue_str;

struct TargetStruct
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    float unk40;
};

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_58(TargetStruct* self)
{
    float val = fCombatMagicTacticalDuration_uValue_str;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_62

// @f4 0x14107fbb0
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_64 {
// src: reasoned layout from this function: the inventory item (a float at +0x40)
struct CombatMagicItemView {
    uint8_t unk00[0x38];
    void* unk38;        // 38 (the item's magic data)
    float value;        // 40
};

extern float fCombatMagicBuffDuration_uValue_str;   // the threshold

// src: RTTI (slot 20 of .?AV?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterWard@@@@'s vtable); the function's name is not known. It returns 2, or 3 when the threshold fCombatMagicBuffDuration_uValue_str is above the item's +0x40 value.
uint32_t CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_60(CombatMagicItemView* item)
{
    return 2 + (fCombatMagicBuffDuration_uValue_str > item->value);
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatMagicCaster_64

// @f4 0x14107fbd0
namespace ns_CombatMagicCasterDisarm_GetCategory_CombatInventoryItemMagic {
// src: reasoned - constant getter
int CombatMagicCasterDisarm_GetCategory_CombatInventoryItemMagic()
{
    return 4;
}
}   // namespace ns_CombatMagicCasterDisarm_GetCategory_CombatInventoryItemMagic

// @f4 0x14107fbe0
namespace ns_CombatMagicCasterLight_GetCategory_CombatInventoryItemMagic {
int CombatMagicCasterLight_GetCategory_CombatInventoryItemMagic()
{
    return 4;
}
}   // namespace ns_CombatMagicCasterLight_GetCategory_CombatInventoryItemMagic

// @f4 0x14107fbf0
namespace ns_CombatMagicCasterOffensive_GetCategory_CombatInventoryItemMagic {
// CombatMagicCasterOffensive_GetCategory_CombatInventoryItemMagic: returns zero.
int CombatMagicCasterOffensive_GetCategory_CombatInventoryItemMagic()
{
    return 0;
}
}   // namespace ns_CombatMagicCasterOffensive_GetCategory_CombatInventoryItemMagic

// @f4 0x14107fc00
namespace ns_CombatMagicCasterRestore_GetCategory_CombatInventoryItemMagic {
int CombatMagicCasterRestore_GetCategory_CombatInventoryItemMagic()
{
    return 1;
}
}   // namespace ns_CombatMagicCasterRestore_GetCategory_CombatInventoryItemMagic

// @f4 0x14107fc10
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster {
extern uint32_t CombatInventoryItemMagic_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemMagic_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterArmor_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterArmor_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_45;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_45;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster()
{
    if ((CombatInventoryItemMagicT_local_static_guard_45 & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_45 |= 1;
        if ((CombatInventoryItemMagic_GetClassType_local_static_guard & 1) == 0) {
            CombatInventoryItemMagic_GetClassType_local_static_guard |= 1;
            CombatInventoryItemMagic_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatInventoryItemMagic");
        }
        uint32_t value = CombatInventoryItemMagic_GetClassType_uiclassType;
        if ((CombatMagicCasterArmor_GetClassType_local_static_guard & 1) == 0) {
            CombatMagicCasterArmor_GetClassType_local_static_guard |= 1;
            CombatMagicCasterArmor_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterArmor");
        }
        uint32_t value2 = CombatMagicCasterArmor_GetClassType_uiclassType;
        CombatInventoryItemMagicT_uiclassType_45 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_45;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster

// @f4 0x14107fcd0
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_2 {
extern uint32_t CombatInventoryItemMagic_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemMagic_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterBoundItem_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterBoundItem_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_41;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_41;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_2()
{
    if ((CombatInventoryItemMagicT_local_static_guard_41 & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_41 |= 1;
        if ((CombatInventoryItemMagic_GetClassType_local_static_guard & 1) == 0) {
            CombatInventoryItemMagic_GetClassType_local_static_guard |= 1;
            CombatInventoryItemMagic_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatInventoryItemMagic");
        }
        uint32_t value = CombatInventoryItemMagic_GetClassType_uiclassType;
        if ((CombatMagicCasterBoundItem_GetClassType_local_static_guard & 1) == 0) {
            CombatMagicCasterBoundItem_GetClassType_local_static_guard |= 1;
            CombatMagicCasterBoundItem_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterBoundItem");
        }
        uint32_t value2 = CombatMagicCasterBoundItem_GetClassType_uiclassType;
        CombatInventoryItemMagicT_uiclassType_41 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_41;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_2

// @f4 0x14107fd90
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_3 {
extern uint32_t CombatInventoryItemMagic_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemMagic_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterChameleon_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterChameleon_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_37;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_37;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_3()
{
    if ((CombatInventoryItemMagicT_local_static_guard_37 & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_37 |= 1;
        if ((CombatInventoryItemMagic_GetClassType_local_static_guard & 1) == 0) {
            CombatInventoryItemMagic_GetClassType_local_static_guard |= 1;
            CombatInventoryItemMagic_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatInventoryItemMagic");
        }
        uint32_t value = CombatInventoryItemMagic_GetClassType_uiclassType;
        if ((CombatMagicCasterChameleon_GetClassType_local_static_guard & 1) == 0) {
            CombatMagicCasterChameleon_GetClassType_local_static_guard |= 1;
            CombatMagicCasterChameleon_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterChameleon");
        }
        uint32_t value2 = CombatMagicCasterChameleon_GetClassType_uiclassType;
        CombatInventoryItemMagicT_uiclassType_37 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_37;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_3

// @f4 0x14107fe50
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_4 {
extern uint32_t CombatInventoryItemMagic_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemMagic_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterCloak_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterCloak_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_25;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_25;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_4()
{
    if ((CombatInventoryItemMagicT_local_static_guard_25 & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_25 |= 1;
        if ((CombatInventoryItemMagic_GetClassType_local_static_guard & 1) == 0) {
            CombatInventoryItemMagic_GetClassType_local_static_guard |= 1;
            CombatInventoryItemMagic_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatInventoryItemMagic");
        }
        uint32_t value = CombatInventoryItemMagic_GetClassType_uiclassType;
        if ((CombatMagicCasterCloak_GetClassType_local_static_guard & 1) == 0) {
            CombatMagicCasterCloak_GetClassType_local_static_guard |= 1;
            CombatMagicCasterCloak_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterCloak");
        }
        uint32_t value2 = CombatMagicCasterCloak_GetClassType_uiclassType;
        CombatInventoryItemMagicT_uiclassType_25 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_25;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_4

// @f4 0x14107ff10
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_5 {
extern uint32_t CombatInventoryItemMagic_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemMagic_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterDisarm_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterDisarm_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_21;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_21;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_5()
{
    if ((CombatInventoryItemMagicT_local_static_guard_21 & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_21 |= 1;
        if ((CombatInventoryItemMagic_GetClassType_local_static_guard & 1) == 0) {
            CombatInventoryItemMagic_GetClassType_local_static_guard |= 1;
            CombatInventoryItemMagic_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatInventoryItemMagic");
        }
        uint32_t value = CombatInventoryItemMagic_GetClassType_uiclassType;
        if ((CombatMagicCasterDisarm_GetClassType_local_static_guard & 1) == 0) {
            CombatMagicCasterDisarm_GetClassType_local_static_guard |= 1;
            CombatMagicCasterDisarm_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterDisarm");
        }
        uint32_t value2 = CombatMagicCasterDisarm_GetClassType_uiclassType;
        CombatInventoryItemMagicT_uiclassType_21 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_21;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_5

// @f4 0x14107ffd0
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_6 {
extern uint32_t CombatInventoryItemMagic_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemMagic_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterInvisibility_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterInvisibility_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_33;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_33;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_6()
{
    if ((CombatInventoryItemMagicT_local_static_guard_33 & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_33 |= 1;
        if ((CombatInventoryItemMagic_GetClassType_local_static_guard & 1) == 0) {
            CombatInventoryItemMagic_GetClassType_local_static_guard |= 1;
            CombatInventoryItemMagic_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatInventoryItemMagic");
        }
        uint32_t value = CombatInventoryItemMagic_GetClassType_uiclassType;
        if ((CombatMagicCasterInvisibility_GetClassType_local_static_guard & 1) == 0) {
            CombatMagicCasterInvisibility_GetClassType_local_static_guard |= 1;
            CombatMagicCasterInvisibility_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterInvisibility");
        }
        uint32_t value2 = CombatMagicCasterInvisibility_GetClassType_uiclassType;
        CombatInventoryItemMagicT_uiclassType_33 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_33;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_6

// @f4 0x141080090
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_7 {

extern uint32_t CombatInventoryItemMagic_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemMagic_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterLight_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterLight_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_29;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_29;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_7()
{
    if ((CombatInventoryItemMagicT_local_static_guard_29 & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_29 |= 1;
        if ((CombatInventoryItemMagic_GetClassType_local_static_guard & 1) == 0) {
            CombatInventoryItemMagic_GetClassType_local_static_guard |= 1;
            CombatInventoryItemMagic_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatInventoryItemMagic");
        }
        uint32_t value = CombatInventoryItemMagic_GetClassType_uiclassType;
        if ((CombatMagicCasterLight_GetClassType_local_static_guard & 1) == 0) {
            CombatMagicCasterLight_GetClassType_local_static_guard |= 1;
            CombatMagicCasterLight_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterLight");
        }
        uint32_t value2 = CombatMagicCasterLight_GetClassType_uiclassType;
        CombatInventoryItemMagicT_uiclassType_29 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_29;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_7

// @f4 0x141080150
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_8 {
// CombatObjectBase::GenerateClassType  // src: PDB 1.10.155
extern unsigned int CombatObjectBase_GenerateClassType(const char* className);

// Class-type id and init guard of CombatInventoryItemMagic::GetClassType.  // src: PDB 1.10.155
extern unsigned int CombatInventoryItemMagic_GetClassType_uiclassType;
extern unsigned int CombatInventoryItemMagic_GetClassType_local_static_guard;

// Class-type id and init guard of CombatMagicCasterOffensive::GetClassType.  // src: PDB 1.10.155
extern unsigned int CombatMagicCasterOffensive_GetClassType_uiclassType;
extern unsigned int CombatMagicCasterOffensive_GetClassType_local_static_guard;

// Class-type id and init guard of this instantiation.  // src: PDB 1.10.155
extern unsigned int CombatInventoryItemMagicT_uiclassType;
extern unsigned int CombatInventoryItemMagicT_local_static_guard;

class CombatInventoryItemMagic;
class CombatMagicCasterOffensive;

template <class Inventory, class Caster>
class CombatInventoryItemMagicT
{
public:
    static unsigned int GetClassType();
};

// Combines the class-type ids of the inventory item and the caster classes with
// this instantiation's own id, initializing each once.  // src: PDB 1.10.155
template <>
unsigned int CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive>::GetClassType()
{
    unsigned int inventoryClassType;
    unsigned int casterClassType;
    unsigned int classType;

    if ((CombatInventoryItemMagicT_local_static_guard & 1) == 0)
    {
        CombatInventoryItemMagicT_local_static_guard |= 1;

        if ((CombatInventoryItemMagic_GetClassType_local_static_guard & 1) == 0) {
            CombatInventoryItemMagic_GetClassType_local_static_guard |= 1;
            CombatInventoryItemMagic_GetClassType_uiclassType = inventoryClassType = CombatObjectBase_GenerateClassType("CombatInventoryItemMagic");
        } else {
            inventoryClassType = CombatInventoryItemMagic_GetClassType_uiclassType;
        }

        if ((CombatMagicCasterOffensive_GetClassType_local_static_guard & 1) == 0) {
            CombatMagicCasterOffensive_GetClassType_local_static_guard |= 1;
            CombatMagicCasterOffensive_GetClassType_uiclassType = casterClassType = CombatObjectBase_GenerateClassType("CombatMagicCasterOffensive");
        } else {
            casterClassType = CombatMagicCasterOffensive_GetClassType_uiclassType;
        }

        classType = inventoryClassType ^ casterClassType ^ CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT");
        CombatInventoryItemMagicT_uiclassType = classType;
        return classType;
    }

    return CombatInventoryItemMagicT_uiclassType;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_8

// @f4 0x141080210
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_9 {

extern uint32_t CombatInventoryItemMagic_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemMagic_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterParalyze_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterParalyze_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_57;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_57;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_9()
{
    if ((CombatInventoryItemMagicT_local_static_guard_57 & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_57 |= 1;
        if ((CombatInventoryItemMagic_GetClassType_local_static_guard & 1) == 0) {
            CombatInventoryItemMagic_GetClassType_local_static_guard |= 1;
            CombatInventoryItemMagic_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatInventoryItemMagic");
        }
        uint32_t value = CombatInventoryItemMagic_GetClassType_uiclassType;
        if ((CombatMagicCasterParalyze_GetClassType_local_static_guard & 1) == 0) {
            CombatMagicCasterParalyze_GetClassType_local_static_guard |= 1;
            CombatMagicCasterParalyze_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterParalyze");
        }
        uint32_t value2 = CombatMagicCasterParalyze_GetClassType_uiclassType;
        CombatInventoryItemMagicT_uiclassType_57 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_57;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_9

// @f4 0x1410802d0
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_10 {

extern uint32_t CombatInventoryItemMagic_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemMagic_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterReanimate_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterReanimate_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_53;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_53;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_10()
{
    if ((CombatInventoryItemMagicT_local_static_guard_53 & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_53 |= 1;
        if ((CombatInventoryItemMagic_GetClassType_local_static_guard & 1) == 0) {
            CombatInventoryItemMagic_GetClassType_local_static_guard |= 1;
            CombatInventoryItemMagic_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatInventoryItemMagic");
        }
        uint32_t value = CombatInventoryItemMagic_GetClassType_uiclassType;
        if ((CombatMagicCasterReanimate_GetClassType_local_static_guard & 1) == 0) {
            CombatMagicCasterReanimate_GetClassType_local_static_guard |= 1;
            CombatMagicCasterReanimate_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterReanimate");
        }
        uint32_t value2 = CombatMagicCasterReanimate_GetClassType_uiclassType;
        CombatInventoryItemMagicT_uiclassType_53 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_53;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_10

// @f4 0x141080390
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_11 {

extern uint32_t CombatInventoryItemMagic_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemMagic_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterRestore_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterRestore_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_9;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_9;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_11()
{
    if ((CombatInventoryItemMagicT_local_static_guard_9 & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_9 |= 1;
        if ((CombatInventoryItemMagic_GetClassType_local_static_guard & 1) == 0) {
            CombatInventoryItemMagic_GetClassType_local_static_guard |= 1;
            CombatInventoryItemMagic_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatInventoryItemMagic");
        }
        uint32_t value = CombatInventoryItemMagic_GetClassType_uiclassType;
        if ((CombatMagicCasterRestore_GetClassType_local_static_guard & 1) == 0) {
            CombatMagicCasterRestore_GetClassType_local_static_guard |= 1;
            CombatMagicCasterRestore_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterRestore");
        }
        uint32_t value2 = CombatMagicCasterRestore_GetClassType_uiclassType;
        CombatInventoryItemMagicT_uiclassType_9 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_9;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_11

// @f4 0x141080450
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_12 {

extern uint32_t CombatInventoryItemMagic_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemMagic_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterScript_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterScript_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_61;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_61;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_12()
{
    if ((CombatInventoryItemMagicT_local_static_guard_61 & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_61 |= 1;
        if ((CombatInventoryItemMagic_GetClassType_local_static_guard & 1) == 0) {
            CombatInventoryItemMagic_GetClassType_local_static_guard |= 1;
            CombatInventoryItemMagic_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatInventoryItemMagic");
        }
        uint32_t value = CombatInventoryItemMagic_GetClassType_uiclassType;
        if ((CombatMagicCasterScript_GetClassType_local_static_guard & 1) == 0) {
            CombatMagicCasterScript_GetClassType_local_static_guard |= 1;
            CombatMagicCasterScript_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterScript");
        }
        uint32_t value2 = CombatMagicCasterScript_GetClassType_uiclassType;
        CombatInventoryItemMagicT_uiclassType_61 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_61;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_12

// @f4 0x141080510
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_13 {

extern uint32_t CombatInventoryItemMagic_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemMagic_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterStagger_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterStagger_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_17;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_17;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_13()
{
    if ((CombatInventoryItemMagicT_local_static_guard_17 & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_17 |= 1;
        if ((CombatInventoryItemMagic_GetClassType_local_static_guard & 1) == 0) {
            CombatInventoryItemMagic_GetClassType_local_static_guard |= 1;
            CombatInventoryItemMagic_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatInventoryItemMagic");
        }
        uint32_t value = CombatInventoryItemMagic_GetClassType_uiclassType;
        if ((CombatMagicCasterStagger_GetClassType_local_static_guard & 1) == 0) {
            CombatMagicCasterStagger_GetClassType_local_static_guard |= 1;
            CombatMagicCasterStagger_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterStagger");
        }
        uint32_t value2 = CombatMagicCasterStagger_GetClassType_uiclassType;
        CombatInventoryItemMagicT_uiclassType_17 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_17;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_13

// @f4 0x1410805d0
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_14 {

extern uint32_t CombatInventoryItemMagic_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemMagic_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterSummon_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterSummon_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_13;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_13;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_14()
{
    if ((CombatInventoryItemMagicT_local_static_guard_13 & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_13 |= 1;
        if ((CombatInventoryItemMagic_GetClassType_local_static_guard & 1) == 0) {
            CombatInventoryItemMagic_GetClassType_local_static_guard |= 1;
            CombatInventoryItemMagic_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatInventoryItemMagic");
        }
        uint32_t value = CombatInventoryItemMagic_GetClassType_uiclassType;
        if ((CombatMagicCasterSummon_GetClassType_local_static_guard & 1) == 0) {
            CombatMagicCasterSummon_GetClassType_local_static_guard |= 1;
            CombatMagicCasterSummon_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterSummon");
        }
        uint32_t value2 = CombatMagicCasterSummon_GetClassType_uiclassType;
        CombatInventoryItemMagicT_uiclassType_13 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_13;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_14

// @f4 0x141080690
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_15 {

extern uint32_t CombatInventoryItemMagic_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemMagic_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterTargetEffect_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterTargetEffect_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_49;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_49;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_15()
{
    if ((CombatInventoryItemMagicT_local_static_guard_49 & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_49 |= 1;
        if ((CombatInventoryItemMagic_GetClassType_local_static_guard & 1) == 0) {
            CombatInventoryItemMagic_GetClassType_local_static_guard |= 1;
            CombatInventoryItemMagic_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatInventoryItemMagic");
        }
        uint32_t value = CombatInventoryItemMagic_GetClassType_uiclassType;
        if ((CombatMagicCasterTargetEffect_GetClassType_local_static_guard & 1) == 0) {
            CombatMagicCasterTargetEffect_GetClassType_local_static_guard |= 1;
            CombatMagicCasterTargetEffect_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterTargetEffect");
        }
        uint32_t value2 = CombatMagicCasterTargetEffect_GetClassType_uiclassType;
        CombatInventoryItemMagicT_uiclassType_49 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_49;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_15

// @f4 0x141080750
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_16 {

extern uint32_t CombatInventoryItemMagic_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemMagic_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterWard_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterWard_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_5;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_5;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_16()
{
    if ((CombatInventoryItemMagicT_local_static_guard_5 & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_5 |= 1;
        if ((CombatInventoryItemMagic_GetClassType_local_static_guard & 1) == 0) {
            CombatInventoryItemMagic_GetClassType_local_static_guard |= 1;
            CombatInventoryItemMagic_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatInventoryItemMagic");
        }
        uint32_t value = CombatInventoryItemMagic_GetClassType_uiclassType;
        if ((CombatMagicCasterWard_GetClassType_local_static_guard & 1) == 0) {
            CombatMagicCasterWard_GetClassType_local_static_guard |= 1;
            CombatMagicCasterWard_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterWard");
        }
        uint32_t value2 = CombatMagicCasterWard_GetClassType_uiclassType;
        CombatInventoryItemMagicT_uiclassType_5 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_5;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_16

// @f4 0x141080810
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_17 {

extern uint32_t CombatInventoryItemPotion_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemPotion_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterArmor_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterArmor_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_47;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_47;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_17()
{
    if ((CombatInventoryItemMagicT_local_static_guard_47 & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_47 |= 1;
        if ((CombatInventoryItemPotion_GetClassType_local_static_guard & 1) == 0) {
            CombatInventoryItemPotion_GetClassType_local_static_guard |= 1;
            CombatInventoryItemPotion_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatInventoryItemPotion");
        }
        uint32_t value = CombatInventoryItemPotion_GetClassType_uiclassType;
        if ((CombatMagicCasterArmor_GetClassType_local_static_guard & 1) == 0) {
            CombatMagicCasterArmor_GetClassType_local_static_guard |= 1;
            CombatMagicCasterArmor_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterArmor");
        }
        uint32_t value2 = CombatMagicCasterArmor_GetClassType_uiclassType;
        CombatInventoryItemMagicT_uiclassType_47 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_47;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_17

// @f4 0x1410808d0
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_18 {

extern uint32_t CombatInventoryItemPotion_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemPotion_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterBoundItem_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterBoundItem_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_43;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_43;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_18()
{
    if ((CombatInventoryItemMagicT_local_static_guard_43 & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_43 |= 1;
        if ((CombatInventoryItemPotion_GetClassType_local_static_guard & 1) == 0) {
            CombatInventoryItemPotion_GetClassType_local_static_guard |= 1;
            CombatInventoryItemPotion_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatInventoryItemPotion");
        }
        uint32_t value = CombatInventoryItemPotion_GetClassType_uiclassType;
        if ((CombatMagicCasterBoundItem_GetClassType_local_static_guard & 1) == 0) {
            CombatMagicCasterBoundItem_GetClassType_local_static_guard |= 1;
            CombatMagicCasterBoundItem_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterBoundItem");
        }
        uint32_t value2 = CombatMagicCasterBoundItem_GetClassType_uiclassType;
        CombatInventoryItemMagicT_uiclassType_43 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_43;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_18

// @f4 0x141080990
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_19 {

extern uint32_t CombatInventoryItemPotion_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemPotion_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterChameleon_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterChameleon_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_39;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_39;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_19()
{
    if ((CombatInventoryItemMagicT_local_static_guard_39 & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_39 |= 1;
        if ((CombatInventoryItemPotion_GetClassType_local_static_guard & 1) == 0) {
            CombatInventoryItemPotion_GetClassType_local_static_guard |= 1;
            CombatInventoryItemPotion_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatInventoryItemPotion");
        }
        uint32_t value = CombatInventoryItemPotion_GetClassType_uiclassType;
        if ((CombatMagicCasterChameleon_GetClassType_local_static_guard & 1) == 0) {
            CombatMagicCasterChameleon_GetClassType_local_static_guard |= 1;
            CombatMagicCasterChameleon_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterChameleon");
        }
        uint32_t value2 = CombatMagicCasterChameleon_GetClassType_uiclassType;
        CombatInventoryItemMagicT_uiclassType_39 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_39;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_19

// @f4 0x141080a50
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_20 {

extern uint32_t CombatInventoryItemPotion_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemPotion_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterCloak_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterCloak_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_27;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_27;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_20()
{
    if ((CombatInventoryItemMagicT_local_static_guard_27 & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_27 |= 1;
        if ((CombatInventoryItemPotion_GetClassType_local_static_guard & 1) == 0) {
            CombatInventoryItemPotion_GetClassType_local_static_guard |= 1;
            CombatInventoryItemPotion_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatInventoryItemPotion");
        }
        uint32_t value = CombatInventoryItemPotion_GetClassType_uiclassType;
        if ((CombatMagicCasterCloak_GetClassType_local_static_guard & 1) == 0) {
            CombatMagicCasterCloak_GetClassType_local_static_guard |= 1;
            CombatMagicCasterCloak_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterCloak");
        }
        uint32_t value2 = CombatMagicCasterCloak_GetClassType_uiclassType;
        CombatInventoryItemMagicT_uiclassType_27 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_27;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_20

// @f4 0x141080b10
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_21 {

extern uint32_t CombatInventoryItemPotion_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemPotion_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterDisarm_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterDisarm_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_23;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_23;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_21()
{
    if ((CombatInventoryItemMagicT_local_static_guard_23 & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_23 |= 1;
        if ((CombatInventoryItemPotion_GetClassType_local_static_guard & 1) == 0) {
            CombatInventoryItemPotion_GetClassType_local_static_guard |= 1;
            CombatInventoryItemPotion_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatInventoryItemPotion");
        }
        uint32_t value = CombatInventoryItemPotion_GetClassType_uiclassType;
        if ((CombatMagicCasterDisarm_GetClassType_local_static_guard & 1) == 0) {
            CombatMagicCasterDisarm_GetClassType_local_static_guard |= 1;
            CombatMagicCasterDisarm_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterDisarm");
        }
        uint32_t value2 = CombatMagicCasterDisarm_GetClassType_uiclassType;
        CombatInventoryItemMagicT_uiclassType_23 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_23;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_21

// @f4 0x141080bd0
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_22 {

extern uint32_t CombatInventoryItemPotion_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemPotion_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterInvisibility_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterInvisibility_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_35;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_35;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_22()
{
    if ((CombatInventoryItemMagicT_local_static_guard_35 & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_35 |= 1;
        if ((CombatInventoryItemPotion_GetClassType_local_static_guard & 1) == 0) {
            CombatInventoryItemPotion_GetClassType_local_static_guard |= 1;
            CombatInventoryItemPotion_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatInventoryItemPotion");
        }
        uint32_t value = CombatInventoryItemPotion_GetClassType_uiclassType;
        if ((CombatMagicCasterInvisibility_GetClassType_local_static_guard & 1) == 0) {
            CombatMagicCasterInvisibility_GetClassType_local_static_guard |= 1;
            CombatMagicCasterInvisibility_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterInvisibility");
        }
        uint32_t value2 = CombatMagicCasterInvisibility_GetClassType_uiclassType;
        CombatInventoryItemMagicT_uiclassType_35 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_35;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_22

// @f4 0x141080c90
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_23 {

extern uint32_t CombatInventoryItemPotion_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemPotion_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterLight_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterLight_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_31;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_31;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_23()
{
    if ((CombatInventoryItemMagicT_local_static_guard_31 & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_31 |= 1;
        if ((CombatInventoryItemPotion_GetClassType_local_static_guard & 1) == 0) {
            CombatInventoryItemPotion_GetClassType_local_static_guard |= 1;
            CombatInventoryItemPotion_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatInventoryItemPotion");
        }
        uint32_t value = CombatInventoryItemPotion_GetClassType_uiclassType;
        if ((CombatMagicCasterLight_GetClassType_local_static_guard & 1) == 0) {
            CombatMagicCasterLight_GetClassType_local_static_guard |= 1;
            CombatMagicCasterLight_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterLight");
        }
        uint32_t value2 = CombatMagicCasterLight_GetClassType_uiclassType;
        CombatInventoryItemMagicT_uiclassType_31 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_31;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_23

// @f4 0x141080d50
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_24 {

extern uint32_t CombatInventoryItemPotion_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemPotion_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterOffensive_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterOffensive_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_3;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_3;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_24()
{
    if ((CombatInventoryItemMagicT_local_static_guard_3 & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_3 |= 1;
        if ((CombatInventoryItemPotion_GetClassType_local_static_guard & 1) == 0) {
            CombatInventoryItemPotion_GetClassType_local_static_guard |= 1;
            CombatInventoryItemPotion_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatInventoryItemPotion");
        }
        uint32_t value = CombatInventoryItemPotion_GetClassType_uiclassType;
        if ((CombatMagicCasterOffensive_GetClassType_local_static_guard & 1) == 0) {
            CombatMagicCasterOffensive_GetClassType_local_static_guard |= 1;
            CombatMagicCasterOffensive_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterOffensive");
        }
        uint32_t value2 = CombatMagicCasterOffensive_GetClassType_uiclassType;
        CombatInventoryItemMagicT_uiclassType_3 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_3;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_24

// @f4 0x141080e10
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_25 {

extern uint32_t CombatInventoryItemPotion_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemPotion_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterParalyze_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterParalyze_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_59;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_59;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_25()
{
    if ((CombatInventoryItemMagicT_local_static_guard_59 & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_59 |= 1;
        if ((CombatInventoryItemPotion_GetClassType_local_static_guard & 1) == 0) {
            CombatInventoryItemPotion_GetClassType_local_static_guard |= 1;
            CombatInventoryItemPotion_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatInventoryItemPotion");
        }
        uint32_t value = CombatInventoryItemPotion_GetClassType_uiclassType;
        if ((CombatMagicCasterParalyze_GetClassType_local_static_guard & 1) == 0) {
            CombatMagicCasterParalyze_GetClassType_local_static_guard |= 1;
            CombatMagicCasterParalyze_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterParalyze");
        }
        uint32_t value2 = CombatMagicCasterParalyze_GetClassType_uiclassType;
        CombatInventoryItemMagicT_uiclassType_59 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_59;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_25

// @f4 0x141080ed0
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_26 {

extern uint32_t CombatInventoryItemPotion_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemPotion_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterReanimate_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterReanimate_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_55;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_55;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_26()
{
    if ((CombatInventoryItemMagicT_local_static_guard_55 & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_55 |= 1;
        if ((CombatInventoryItemPotion_GetClassType_local_static_guard & 1) == 0) {
            CombatInventoryItemPotion_GetClassType_local_static_guard |= 1;
            CombatInventoryItemPotion_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatInventoryItemPotion");
        }
        uint32_t value = CombatInventoryItemPotion_GetClassType_uiclassType;
        if ((CombatMagicCasterReanimate_GetClassType_local_static_guard & 1) == 0) {
            CombatMagicCasterReanimate_GetClassType_local_static_guard |= 1;
            CombatMagicCasterReanimate_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterReanimate");
        }
        uint32_t value2 = CombatMagicCasterReanimate_GetClassType_uiclassType;
        CombatInventoryItemMagicT_uiclassType_55 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_55;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_26

// @f4 0x141080f90
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_27 {

extern uint32_t CombatInventoryItemPotion_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemPotion_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterRestore_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterRestore_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_11;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_11;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_27()
{
    if ((CombatInventoryItemMagicT_local_static_guard_11 & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_11 |= 1;
        if ((CombatInventoryItemPotion_GetClassType_local_static_guard & 1) == 0) {
            CombatInventoryItemPotion_GetClassType_local_static_guard |= 1;
            CombatInventoryItemPotion_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatInventoryItemPotion");
        }
        uint32_t value = CombatInventoryItemPotion_GetClassType_uiclassType;
        if ((CombatMagicCasterRestore_GetClassType_local_static_guard & 1) == 0) {
            CombatMagicCasterRestore_GetClassType_local_static_guard |= 1;
            CombatMagicCasterRestore_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterRestore");
        }
        uint32_t value2 = CombatMagicCasterRestore_GetClassType_uiclassType;
        CombatInventoryItemMagicT_uiclassType_11 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_11;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_27

// @f4 0x141081050
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_28 {

extern uint32_t CombatInventoryItemPotion_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemPotion_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterScript_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterScript_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_63;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_63;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_28()
{
    if ((CombatInventoryItemMagicT_local_static_guard_63 & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_63 |= 1;
        if ((CombatInventoryItemPotion_GetClassType_local_static_guard & 1) == 0) {
            CombatInventoryItemPotion_GetClassType_local_static_guard |= 1;
            CombatInventoryItemPotion_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatInventoryItemPotion");
        }
        uint32_t value = CombatInventoryItemPotion_GetClassType_uiclassType;
        if ((CombatMagicCasterScript_GetClassType_local_static_guard & 1) == 0) {
            CombatMagicCasterScript_GetClassType_local_static_guard |= 1;
            CombatMagicCasterScript_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterScript");
        }
        uint32_t value2 = CombatMagicCasterScript_GetClassType_uiclassType;
        CombatInventoryItemMagicT_uiclassType_63 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_63;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_28

// @f4 0x141081110
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_29 {

extern uint32_t CombatInventoryItemPotion_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemPotion_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterStagger_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterStagger_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_19;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_19;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_29()
{
    if ((CombatInventoryItemMagicT_local_static_guard_19 & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_19 |= 1;
        if ((CombatInventoryItemPotion_GetClassType_local_static_guard & 1) == 0) {
            CombatInventoryItemPotion_GetClassType_local_static_guard |= 1;
            CombatInventoryItemPotion_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatInventoryItemPotion");
        }
        uint32_t value = CombatInventoryItemPotion_GetClassType_uiclassType;
        if ((CombatMagicCasterStagger_GetClassType_local_static_guard & 1) == 0) {
            CombatMagicCasterStagger_GetClassType_local_static_guard |= 1;
            CombatMagicCasterStagger_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterStagger");
        }
        uint32_t value2 = CombatMagicCasterStagger_GetClassType_uiclassType;
        CombatInventoryItemMagicT_uiclassType_19 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_19;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_29

// @f4 0x1410811d0
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_30 {

extern uint32_t CombatInventoryItemPotion_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemPotion_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterSummon_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterSummon_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_15;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_15;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_30()
{
    if ((CombatInventoryItemMagicT_local_static_guard_15 & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_15 |= 1;
        if ((CombatInventoryItemPotion_GetClassType_local_static_guard & 1) == 0) {
            CombatInventoryItemPotion_GetClassType_local_static_guard |= 1;
            CombatInventoryItemPotion_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatInventoryItemPotion");
        }
        uint32_t value = CombatInventoryItemPotion_GetClassType_uiclassType;
        if ((CombatMagicCasterSummon_GetClassType_local_static_guard & 1) == 0) {
            CombatMagicCasterSummon_GetClassType_local_static_guard |= 1;
            CombatMagicCasterSummon_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterSummon");
        }
        uint32_t value2 = CombatMagicCasterSummon_GetClassType_uiclassType;
        CombatInventoryItemMagicT_uiclassType_15 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_15;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_30

// @f4 0x141081290
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_31 {
extern uint32_t CombatInventoryItemMagicT_local_static_guard_51;
extern uint32_t CombatInventoryItemMagicT_uiclassType_51;
extern uint32_t CombatInventoryItemPotion_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemPotion_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterTargetEffect_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterTargetEffect_GetClassType_uiclassType;

extern uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_31()
{
    uint32_t fl = CombatInventoryItemMagicT_local_static_guard_51;
    if ((fl & 1) == 0) {
        fl |= 1;
        CombatInventoryItemMagicT_local_static_guard_51 = fl;
        uint32_t h2;
        uint32_t f2 = CombatInventoryItemPotion_GetClassType_local_static_guard;
        if ((f2 & 1) == 0) {
            f2 |= 1;
            CombatInventoryItemPotion_GetClassType_local_static_guard = f2;
            h2 = CombatObjectBase_GenerateClassType("CombatInventoryItemPotion");
            CombatInventoryItemPotion_GetClassType_uiclassType = h2;
        } else {
            h2 = CombatInventoryItemPotion_GetClassType_uiclassType;
        }
        uint32_t h3;
        uint32_t f3 = CombatMagicCasterTargetEffect_GetClassType_local_static_guard;
        if ((f3 & 1) == 0) {
            f3 |= 1;
            CombatMagicCasterTargetEffect_GetClassType_local_static_guard = f3;
            h3 = CombatObjectBase_GenerateClassType("CombatMagicCasterTargetEffect");
            CombatMagicCasterTargetEffect_GetClassType_uiclassType = h3;
        } else {
            h3 = CombatMagicCasterTargetEffect_GetClassType_uiclassType;
        }
        uint32_t r = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT");
        r ^= h3;
        r ^= h2;
        CombatInventoryItemMagicT_uiclassType_51 = r;
        return r;
    }
    return CombatInventoryItemMagicT_uiclassType_51;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_31

// @f4 0x141081350
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_32 {

extern uint32_t CombatInventoryItemPotion_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemPotion_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterWard_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterWard_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_7;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_7;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_32()
{
    if ((CombatInventoryItemMagicT_local_static_guard_7 & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_7 |= 1;
        if ((CombatInventoryItemPotion_GetClassType_local_static_guard & 1) == 0) {
            CombatInventoryItemPotion_GetClassType_local_static_guard |= 1;
            CombatInventoryItemPotion_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatInventoryItemPotion");
        }
        uint32_t value = CombatInventoryItemPotion_GetClassType_uiclassType;
        if ((CombatMagicCasterWard_GetClassType_local_static_guard & 1) == 0) {
            CombatMagicCasterWard_GetClassType_local_static_guard |= 1;
            CombatMagicCasterWard_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterWard");
        }
        uint32_t value2 = CombatMagicCasterWard_GetClassType_uiclassType;
        CombatInventoryItemMagicT_uiclassType_7 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_7;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_32

// @f4 0x141081410
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_33 {
extern uint32_t CombatInventoryItemMagicT_local_static_guard_48, CombatInventoryItemMagicT_uiclassType_48;
extern uint32_t CombatInventoryItemScroll_GetClassType_local_static_guard, CombatInventoryItemScroll_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterArmor_GetClassType_local_static_guard, CombatMagicCasterArmor_GetClassType_uiclassType;

uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

inline uint32_t TypeId(const char* name, uint32_t& guard, uint32_t& cachedId)
{
    if (!(guard & 1))
    {
        guard |= 1;
        const uint32_t id = CombatObjectBase_GenerateClassType(name);
        cachedId = id;
        return id;
    }
    return cachedId;
}

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_33()
{
    if (!(CombatInventoryItemMagicT_local_static_guard_48 & 1))
    {
        CombatInventoryItemMagicT_local_static_guard_48 |= 1;
        const uint32_t scroll = TypeId("CombatInventoryItemScroll", CombatInventoryItemScroll_GetClassType_local_static_guard, CombatInventoryItemScroll_GetClassType_uiclassType);
        const uint32_t armor = TypeId("CombatMagicCasterArmor", CombatMagicCasterArmor_GetClassType_local_static_guard, CombatMagicCasterArmor_GetClassType_uiclassType);
        const uint32_t magic = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT");
        const uint32_t id = (magic ^ armor) ^ scroll;
        CombatInventoryItemMagicT_uiclassType_48 = id;
        return id;
    }
    return CombatInventoryItemMagicT_uiclassType_48;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_33

// @f4 0x1410814d0
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_34 {
extern uint32_t CombatInventoryItemScroll_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemScroll_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterBoundItem_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterBoundItem_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_44;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_44;

uint32_t CombatObjectBase_GenerateClassType(const char* className);

inline uint32_t ScrollClassID()
{
    if (!(CombatInventoryItemScroll_GetClassType_local_static_guard & 1))
    {
        CombatInventoryItemScroll_GetClassType_local_static_guard |= 1;
        return CombatInventoryItemScroll_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatInventoryItemScroll");
    }
    return CombatInventoryItemScroll_GetClassType_uiclassType;
}

inline uint32_t BoundItemClassID()
{
    if (!(CombatMagicCasterBoundItem_GetClassType_local_static_guard & 1))
    {
        CombatMagicCasterBoundItem_GetClassType_local_static_guard |= 1;
        return CombatMagicCasterBoundItem_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterBoundItem");
    }
    return CombatMagicCasterBoundItem_GetClassType_uiclassType;
}

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_34()
{
    if (!(CombatInventoryItemMagicT_local_static_guard_44 & 1))
    {
        CombatInventoryItemMagicT_local_static_guard_44 |= 1;
        const uint32_t scroll = ScrollClassID();
        const uint32_t boundItem = BoundItemClassID();
        const uint32_t magicItem = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT");
        return CombatInventoryItemMagicT_uiclassType_44 = (magicItem ^ boundItem) ^ scroll;
    }
    return CombatInventoryItemMagicT_uiclassType_44;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_34

// @f4 0x141081590
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_35 {

extern uint32_t CombatInventoryItemScroll_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemScroll_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterChameleon_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterChameleon_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_40;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_40;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_35()
{
    if ((CombatInventoryItemMagicT_local_static_guard_40 & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_40 |= 1;
        if ((CombatInventoryItemScroll_GetClassType_local_static_guard & 1) == 0) {
            CombatInventoryItemScroll_GetClassType_local_static_guard |= 1;
            CombatInventoryItemScroll_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatInventoryItemScroll");
        }
        uint32_t value = CombatInventoryItemScroll_GetClassType_uiclassType;
        if ((CombatMagicCasterChameleon_GetClassType_local_static_guard & 1) == 0) {
            CombatMagicCasterChameleon_GetClassType_local_static_guard |= 1;
            CombatMagicCasterChameleon_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterChameleon");
        }
        uint32_t value2 = CombatMagicCasterChameleon_GetClassType_uiclassType;
        CombatInventoryItemMagicT_uiclassType_40 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_40;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_35

// @f4 0x141081650
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_36 {

extern uint32_t CombatInventoryItemScroll_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemScroll_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterCloak_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterCloak_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_28;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_28;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_36()
{
    if ((CombatInventoryItemMagicT_local_static_guard_28 & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_28 |= 1;
        if ((CombatInventoryItemScroll_GetClassType_local_static_guard & 1) == 0) {
            CombatInventoryItemScroll_GetClassType_local_static_guard |= 1;
            CombatInventoryItemScroll_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatInventoryItemScroll");
        }
        uint32_t value = CombatInventoryItemScroll_GetClassType_uiclassType;
        if ((CombatMagicCasterCloak_GetClassType_local_static_guard & 1) == 0) {
            CombatMagicCasterCloak_GetClassType_local_static_guard |= 1;
            CombatMagicCasterCloak_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterCloak");
        }
        uint32_t value2 = CombatMagicCasterCloak_GetClassType_uiclassType;
        CombatInventoryItemMagicT_uiclassType_28 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_28;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_36

// @f4 0x141081710
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_37 {

extern uint32_t CombatInventoryItemScroll_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemScroll_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterDisarm_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterDisarm_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_24;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_24;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_37()
{
    if ((CombatInventoryItemMagicT_local_static_guard_24 & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_24 |= 1;
        if ((CombatInventoryItemScroll_GetClassType_local_static_guard & 1) == 0) {
            CombatInventoryItemScroll_GetClassType_local_static_guard |= 1;
            CombatInventoryItemScroll_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatInventoryItemScroll");
        }
        uint32_t value = CombatInventoryItemScroll_GetClassType_uiclassType;
        if ((CombatMagicCasterDisarm_GetClassType_local_static_guard & 1) == 0) {
            CombatMagicCasterDisarm_GetClassType_local_static_guard |= 1;
            CombatMagicCasterDisarm_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterDisarm");
        }
        uint32_t value2 = CombatMagicCasterDisarm_GetClassType_uiclassType;
        CombatInventoryItemMagicT_uiclassType_24 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_24;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_37

// @f4 0x1410817d0
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_38 {
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

extern uint32_t CombatInventoryItemScroll_GetClassType_local_static_guard;  // guard bit of the scroll type id
extern uint32_t CombatInventoryItemScroll_GetClassType_uiclassType;  // scroll type id
extern uint32_t CombatMagicCasterInvisibility_GetClassType_local_static_guard;  // guard bit of the invisibility type id
extern uint32_t CombatMagicCasterInvisibility_GetClassType_uiclassType;  // invisibility type id
extern uint32_t CombatInventoryItemMagicT_local_static_guard_36;  // guard bit of the combined type id
extern uint32_t CombatInventoryItemMagicT_uiclassType_36;  // combined type id

// Type id of CombatInventoryItemScroll, computed on first use.
inline uint32_t ScrollTypeID()
{
    if (!(CombatInventoryItemScroll_GetClassType_local_static_guard & 1)) {
        CombatInventoryItemScroll_GetClassType_local_static_guard |= 1;
        CombatInventoryItemScroll_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatInventoryItemScroll");
    }
    return CombatInventoryItemScroll_GetClassType_uiclassType;
}

// Type id of CombatMagicCasterInvisibility, computed on first use.
inline uint32_t InvisibilityTypeID()
{
    if (!(CombatMagicCasterInvisibility_GetClassType_local_static_guard & 1)) {
        CombatMagicCasterInvisibility_GetClassType_local_static_guard |= 1;
        CombatMagicCasterInvisibility_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterInvisibility");
    }
    return CombatMagicCasterInvisibility_GetClassType_uiclassType;
}

// Type id of CombatInventoryItemMagicT<Scroll, Invisibility>: its own name's id combined with both parameters' ids.
uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_38()
{
    if (!(CombatInventoryItemMagicT_local_static_guard_36 & 1)) {
        CombatInventoryItemMagicT_local_static_guard_36 |= 1;
        uint32_t scroll = ScrollTypeID();
        uint32_t invisibility = InvisibilityTypeID();
        CombatInventoryItemMagicT_uiclassType_36 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ invisibility ^ scroll;
    }
    return CombatInventoryItemMagicT_uiclassType_36;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_38

// @f4 0x141081890
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_39 {

extern uint32_t CombatInventoryItemScroll_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemScroll_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterLight_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterLight_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_32;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_32;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_39()
{
    if ((CombatInventoryItemMagicT_local_static_guard_32 & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_32 |= 1;
        if ((CombatInventoryItemScroll_GetClassType_local_static_guard & 1) == 0) {
            CombatInventoryItemScroll_GetClassType_local_static_guard |= 1;
            CombatInventoryItemScroll_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatInventoryItemScroll");
        }
        uint32_t value = CombatInventoryItemScroll_GetClassType_uiclassType;
        if ((CombatMagicCasterLight_GetClassType_local_static_guard & 1) == 0) {
            CombatMagicCasterLight_GetClassType_local_static_guard |= 1;
            CombatMagicCasterLight_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterLight");
        }
        uint32_t value2 = CombatMagicCasterLight_GetClassType_uiclassType;
        CombatInventoryItemMagicT_uiclassType_32 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_32;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_39

// @f4 0x141081950
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_40 {

extern uint32_t CombatInventoryItemScroll_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemScroll_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterOffensive_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterOffensive_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_4;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_4;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_40()
{
    if ((CombatInventoryItemMagicT_local_static_guard_4 & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_4 |= 1;
        if ((CombatInventoryItemScroll_GetClassType_local_static_guard & 1) == 0) {
            CombatInventoryItemScroll_GetClassType_local_static_guard |= 1;
            CombatInventoryItemScroll_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatInventoryItemScroll");
        }
        uint32_t value = CombatInventoryItemScroll_GetClassType_uiclassType;
        if ((CombatMagicCasterOffensive_GetClassType_local_static_guard & 1) == 0) {
            CombatMagicCasterOffensive_GetClassType_local_static_guard |= 1;
            CombatMagicCasterOffensive_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterOffensive");
        }
        uint32_t value2 = CombatMagicCasterOffensive_GetClassType_uiclassType;
        CombatInventoryItemMagicT_uiclassType_4 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_40

// @f4 0x141081a10
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_41 {

extern uint32_t CombatInventoryItemScroll_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemScroll_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterParalyze_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterParalyze_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_60;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_60;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_41()
{
    if ((CombatInventoryItemMagicT_local_static_guard_60 & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_60 |= 1;
        if ((CombatInventoryItemScroll_GetClassType_local_static_guard & 1) == 0) {
            CombatInventoryItemScroll_GetClassType_local_static_guard |= 1;
            CombatInventoryItemScroll_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatInventoryItemScroll");
        }
        uint32_t value = CombatInventoryItemScroll_GetClassType_uiclassType;
        if ((CombatMagicCasterParalyze_GetClassType_local_static_guard & 1) == 0) {
            CombatMagicCasterParalyze_GetClassType_local_static_guard |= 1;
            CombatMagicCasterParalyze_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterParalyze");
        }
        uint32_t value2 = CombatMagicCasterParalyze_GetClassType_uiclassType;
        CombatInventoryItemMagicT_uiclassType_60 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_60;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_41

// @f4 0x141081ad0
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_42 {

extern uint32_t CombatInventoryItemScroll_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemScroll_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterReanimate_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterReanimate_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_56;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_56;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_42()
{
    if ((CombatInventoryItemMagicT_local_static_guard_56 & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_56 |= 1;
        if ((CombatInventoryItemScroll_GetClassType_local_static_guard & 1) == 0) {
            CombatInventoryItemScroll_GetClassType_local_static_guard |= 1;
            CombatInventoryItemScroll_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatInventoryItemScroll");
        }
        uint32_t value = CombatInventoryItemScroll_GetClassType_uiclassType;
        if ((CombatMagicCasterReanimate_GetClassType_local_static_guard & 1) == 0) {
            CombatMagicCasterReanimate_GetClassType_local_static_guard |= 1;
            CombatMagicCasterReanimate_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterReanimate");
        }
        uint32_t value2 = CombatMagicCasterReanimate_GetClassType_uiclassType;
        CombatInventoryItemMagicT_uiclassType_56 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_56;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_42

// @f4 0x141081b90
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_43 {
uint32_t CombatObjectBase_GenerateClassType(const char* name);

extern uint32_t CombatInventoryItemScroll_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemScroll_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterRestore_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterRestore_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_12;
extern uint32_t CombatInventoryItemMagicT_uiclassType_12;

// Type ID of CombatInventoryItemScroll, computed on first use.
inline uint32_t ScrollTypeID()
{
    if (!(CombatInventoryItemScroll_GetClassType_local_static_guard & 1))
    {
        CombatInventoryItemScroll_GetClassType_local_static_guard |= 1;
        CombatInventoryItemScroll_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatInventoryItemScroll");
    }
    return CombatInventoryItemScroll_GetClassType_uiclassType;
}

// Type ID of CombatMagicCasterRestore, computed on first use.
inline uint32_t RestoreTypeID()
{
    if (!(CombatMagicCasterRestore_GetClassType_local_static_guard & 1))
    {
        CombatMagicCasterRestore_GetClassType_local_static_guard |= 1;
        CombatMagicCasterRestore_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterRestore");
    }
    return CombatMagicCasterRestore_GetClassType_uiclassType;
}

// Type ID of the scroll's magic item type: its own name hash combined with its two component types.
uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_43()
{
    if (!(CombatInventoryItemMagicT_local_static_guard_12 & 1))
    {
        CombatInventoryItemMagicT_local_static_guard_12 |= 1;
        uint32_t scroll = ScrollTypeID();
        uint32_t restore = RestoreTypeID();
        CombatInventoryItemMagicT_uiclassType_12 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ restore ^ scroll;
    }
    return CombatInventoryItemMagicT_uiclassType_12;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_43

// @f4 0x141081c50
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_44 {

extern uint32_t CombatInventoryItemScroll_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemScroll_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterScript_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterScript_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_64;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_64;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_44()
{
    if ((CombatInventoryItemMagicT_local_static_guard_64 & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_64 |= 1;
        if ((CombatInventoryItemScroll_GetClassType_local_static_guard & 1) == 0) {
            CombatInventoryItemScroll_GetClassType_local_static_guard |= 1;
            CombatInventoryItemScroll_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatInventoryItemScroll");
        }
        uint32_t value = CombatInventoryItemScroll_GetClassType_uiclassType;
        if ((CombatMagicCasterScript_GetClassType_local_static_guard & 1) == 0) {
            CombatMagicCasterScript_GetClassType_local_static_guard |= 1;
            CombatMagicCasterScript_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterScript");
        }
        uint32_t value2 = CombatMagicCasterScript_GetClassType_uiclassType;
        CombatInventoryItemMagicT_uiclassType_64 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_64;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_44

// @f4 0x141081d10
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_45 {
uint32_t CombatObjectBase_GenerateClassType(const char* name);

extern uint32_t CombatInventoryItemScroll_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemScroll_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterStagger_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterStagger_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_20;
extern uint32_t CombatInventoryItemMagicT_uiclassType_20;

// Type ID of CombatInventoryItemScroll, computed on first use.
inline uint32_t ScrollTypeID()
{
    if (!(CombatInventoryItemScroll_GetClassType_local_static_guard & 1))
    {
        CombatInventoryItemScroll_GetClassType_local_static_guard |= 1;
        CombatInventoryItemScroll_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatInventoryItemScroll");
    }
    return CombatInventoryItemScroll_GetClassType_uiclassType;
}

// Type ID of CombatMagicCasterStagger, computed on first use.
inline uint32_t StaggerTypeID()
{
    if (!(CombatMagicCasterStagger_GetClassType_local_static_guard & 1))
    {
        CombatMagicCasterStagger_GetClassType_local_static_guard |= 1;
        CombatMagicCasterStagger_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterStagger");
    }
    return CombatMagicCasterStagger_GetClassType_uiclassType;
}

// Type ID of the scroll's magic item type: its own name hash combined with its two component types.
uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_45()
{
    if (!(CombatInventoryItemMagicT_local_static_guard_20 & 1))
    {
        CombatInventoryItemMagicT_local_static_guard_20 |= 1;
        uint32_t scroll = ScrollTypeID();
        uint32_t stagger = StaggerTypeID();
        CombatInventoryItemMagicT_uiclassType_20 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ stagger ^ scroll;
    }
    return CombatInventoryItemMagicT_uiclassType_20;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_45

// @f4 0x141081dd0
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_46 {

extern uint32_t CombatInventoryItemScroll_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemScroll_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterSummon_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterSummon_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_16;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_16;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_46()
{
    if ((CombatInventoryItemMagicT_local_static_guard_16 & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_16 |= 1;
        if ((CombatInventoryItemScroll_GetClassType_local_static_guard & 1) == 0) {
            CombatInventoryItemScroll_GetClassType_local_static_guard |= 1;
            CombatInventoryItemScroll_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatInventoryItemScroll");
        }
        uint32_t value = CombatInventoryItemScroll_GetClassType_uiclassType;
        if ((CombatMagicCasterSummon_GetClassType_local_static_guard & 1) == 0) {
            CombatMagicCasterSummon_GetClassType_local_static_guard |= 1;
            CombatMagicCasterSummon_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterSummon");
        }
        uint32_t value2 = CombatMagicCasterSummon_GetClassType_uiclassType;
        CombatInventoryItemMagicT_uiclassType_16 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_16;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_46

// @f4 0x141081e90
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_47 {
extern uint32_t CombatInventoryItemMagicT_uiclassType_52;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_52;
extern uint32_t CombatInventoryItemScroll_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemScroll_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterTargetEffect_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterTargetEffect_GetClassType_local_static_guard;

uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

inline uint32_t GetScrollType()
{
    if (!(CombatInventoryItemScroll_GetClassType_local_static_guard & 1))
    {
        CombatInventoryItemScroll_GetClassType_local_static_guard |= 1;
        return CombatInventoryItemScroll_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatInventoryItemScroll");
    }
    return CombatInventoryItemScroll_GetClassType_uiclassType;
}

inline uint32_t GetTargetEffectType()
{
    if (!(CombatMagicCasterTargetEffect_GetClassType_local_static_guard & 1))
    {
        CombatMagicCasterTargetEffect_GetClassType_local_static_guard |= 1;
        return CombatMagicCasterTargetEffect_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterTargetEffect");
    }
    return CombatMagicCasterTargetEffect_GetClassType_uiclassType;
}

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_47()
{
    if (!(CombatInventoryItemMagicT_local_static_guard_52 & 1))
    {
        CombatInventoryItemMagicT_local_static_guard_52 |= 1;
        const uint32_t scrollType = GetScrollType();
        const uint32_t targetEffectType = GetTargetEffectType();
        const uint32_t magicItemType = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT");
        return CombatInventoryItemMagicT_uiclassType_52 = magicItemType ^ targetEffectType ^ scrollType;
    }
    return CombatInventoryItemMagicT_uiclassType_52;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_47

// @f4 0x141081f50
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_48 {
extern unsigned int CombatObjectBase_GenerateClassType(const char* aClassName);  // CombatObjectBase::GenerateClassType  // src: PDB 1.10.155

extern const char string_911[];  // "CombatInventoryItemScroll"
extern const char string_913[];  // "CombatMagicCasterWard"
extern const char string_935[];  // "CombatInventoryItemMagicT"
extern unsigned CombatInventoryItemScroll_GetClassType_uiclassType;
extern unsigned CombatInventoryItemScroll_GetClassType_local_static_guard;
extern unsigned CombatMagicCasterWard_GetClassType_uiclassType;
extern unsigned CombatMagicCasterWard_GetClassType_local_static_guard;
extern unsigned CombatInventoryItemMagicT_uiclassType_8;
extern unsigned CombatInventoryItemMagicT_local_static_guard_8;

// CombatInventoryItemMagicT<CombatInventoryItemScroll,CombatMagicCasterWard>::GetClassType  // src: PDB 1.10.155
unsigned int CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_48()
{
    if ((CombatInventoryItemMagicT_local_static_guard_8 & 1u) == 0)
    {
        CombatInventoryItemMagicT_local_static_guard_8 |= 1u;

        unsigned int itemType;
        if ((CombatInventoryItemScroll_GetClassType_local_static_guard & 1u) == 0)
        {
            CombatInventoryItemScroll_GetClassType_local_static_guard |= 1u;
            itemType = CombatObjectBase_GenerateClassType(string_911);
            CombatInventoryItemScroll_GetClassType_uiclassType = itemType;
        }
        else
        {
            itemType = CombatInventoryItemScroll_GetClassType_uiclassType;
        }

        unsigned int casterType;
        if ((CombatMagicCasterWard_GetClassType_local_static_guard & 1u) == 0)
        {
            CombatMagicCasterWard_GetClassType_local_static_guard |= 1u;
            casterType = CombatObjectBase_GenerateClassType(string_913);
            CombatMagicCasterWard_GetClassType_uiclassType = casterType;
        }
        else
        {
            casterType = CombatMagicCasterWard_GetClassType_uiclassType;
        }

        unsigned int result = CombatObjectBase_GenerateClassType(string_935) ^ casterType ^ itemType;
        CombatInventoryItemMagicT_uiclassType_8 = result;
        return result;
    }
    return CombatInventoryItemMagicT_uiclassType_8;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_48

// @f4 0x141082010
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_49 {
extern uint32_t CombatInventoryItemStaff_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemStaff_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterArmor_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterArmor_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_46;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_46;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_49()
{
    if ((CombatInventoryItemMagicT_local_static_guard_46 & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_46 |= 1;
        if ((CombatInventoryItemStaff_GetClassType_local_static_guard & 1) == 0) {
            CombatInventoryItemStaff_GetClassType_local_static_guard |= 1;
            CombatInventoryItemStaff_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatInventoryItemStaff");
        }
        uint32_t value = CombatInventoryItemStaff_GetClassType_uiclassType;
        if ((CombatMagicCasterArmor_GetClassType_local_static_guard & 1) == 0) {
            CombatMagicCasterArmor_GetClassType_local_static_guard |= 1;
            CombatMagicCasterArmor_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterArmor");
        }
        uint32_t value2 = CombatMagicCasterArmor_GetClassType_uiclassType;
        CombatInventoryItemMagicT_uiclassType_46 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_46;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_49

// @f4 0x1410820d0
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_50 {
extern uint32_t CombatInventoryItemStaff_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemStaff_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterBoundItem_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterBoundItem_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_42;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_42;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_50()
{
    if ((CombatInventoryItemMagicT_local_static_guard_42 & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_42 |= 1;
        if ((CombatInventoryItemStaff_GetClassType_local_static_guard & 1) == 0) {
            CombatInventoryItemStaff_GetClassType_local_static_guard |= 1;
            CombatInventoryItemStaff_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatInventoryItemStaff");
        }
        uint32_t value = CombatInventoryItemStaff_GetClassType_uiclassType;
        if ((CombatMagicCasterBoundItem_GetClassType_local_static_guard & 1) == 0) {
            CombatMagicCasterBoundItem_GetClassType_local_static_guard |= 1;
            CombatMagicCasterBoundItem_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterBoundItem");
        }
        uint32_t value2 = CombatMagicCasterBoundItem_GetClassType_uiclassType;
        CombatInventoryItemMagicT_uiclassType_42 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_42;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_50

// @f4 0x141082190
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_51 {
extern uint32_t CombatInventoryItemStaff_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemStaff_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterChameleon_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterChameleon_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_38;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_38;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_51()
{
    if ((CombatInventoryItemMagicT_local_static_guard_38 & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_38 |= 1;
        if ((CombatInventoryItemStaff_GetClassType_local_static_guard & 1) == 0) {
            CombatInventoryItemStaff_GetClassType_local_static_guard |= 1;
            CombatInventoryItemStaff_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatInventoryItemStaff");
        }
        uint32_t value = CombatInventoryItemStaff_GetClassType_uiclassType;
        if ((CombatMagicCasterChameleon_GetClassType_local_static_guard & 1) == 0) {
            CombatMagicCasterChameleon_GetClassType_local_static_guard |= 1;
            CombatMagicCasterChameleon_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterChameleon");
        }
        uint32_t value2 = CombatMagicCasterChameleon_GetClassType_uiclassType;
        CombatInventoryItemMagicT_uiclassType_38 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_38;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_51

// @f4 0x141082250
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_52 {
extern uint32_t CombatInventoryItemStaff_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemStaff_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterCloak_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterCloak_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_26;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_26;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_52()
{
    if ((CombatInventoryItemMagicT_local_static_guard_26 & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_26 |= 1;
        if ((CombatInventoryItemStaff_GetClassType_local_static_guard & 1) == 0) {
            CombatInventoryItemStaff_GetClassType_local_static_guard |= 1;
            CombatInventoryItemStaff_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatInventoryItemStaff");
        }
        uint32_t value = CombatInventoryItemStaff_GetClassType_uiclassType;
        if ((CombatMagicCasterCloak_GetClassType_local_static_guard & 1) == 0) {
            CombatMagicCasterCloak_GetClassType_local_static_guard |= 1;
            CombatMagicCasterCloak_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterCloak");
        }
        uint32_t value2 = CombatMagicCasterCloak_GetClassType_uiclassType;
        CombatInventoryItemMagicT_uiclassType_26 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_26;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_52

// @f4 0x141082310
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_53 {
extern uint32_t CombatInventoryItemStaff_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemStaff_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterDisarm_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterDisarm_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_22;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_22;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_53()
{
    if ((CombatInventoryItemMagicT_local_static_guard_22 & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_22 |= 1;
        if ((CombatInventoryItemStaff_GetClassType_local_static_guard & 1) == 0) {
            CombatInventoryItemStaff_GetClassType_local_static_guard |= 1;
            CombatInventoryItemStaff_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatInventoryItemStaff");
        }
        uint32_t value = CombatInventoryItemStaff_GetClassType_uiclassType;
        if ((CombatMagicCasterDisarm_GetClassType_local_static_guard & 1) == 0) {
            CombatMagicCasterDisarm_GetClassType_local_static_guard |= 1;
            CombatMagicCasterDisarm_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterDisarm");
        }
        uint32_t value2 = CombatMagicCasterDisarm_GetClassType_uiclassType;
        CombatInventoryItemMagicT_uiclassType_22 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_22;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_53

// @f4 0x1410823d0
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_54 {
extern uint32_t CombatInventoryItemStaff_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemStaff_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterInvisibility_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterInvisibility_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_34;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_34;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_54()
{
    if ((CombatInventoryItemMagicT_local_static_guard_34 & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_34 |= 1;
        if ((CombatInventoryItemStaff_GetClassType_local_static_guard & 1) == 0) {
            CombatInventoryItemStaff_GetClassType_local_static_guard |= 1;
            CombatInventoryItemStaff_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatInventoryItemStaff");
        }
        uint32_t value = CombatInventoryItemStaff_GetClassType_uiclassType;
        if ((CombatMagicCasterInvisibility_GetClassType_local_static_guard & 1) == 0) {
            CombatMagicCasterInvisibility_GetClassType_local_static_guard |= 1;
            CombatMagicCasterInvisibility_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterInvisibility");
        }
        uint32_t value2 = CombatMagicCasterInvisibility_GetClassType_uiclassType;
        CombatInventoryItemMagicT_uiclassType_34 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_34;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_54

// @f4 0x141082490
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_55 {
extern uint32_t CombatInventoryItemStaff_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemStaff_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterLight_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterLight_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_30;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_30;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_55()
{
    if ((CombatInventoryItemMagicT_local_static_guard_30 & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_30 |= 1;
        if ((CombatInventoryItemStaff_GetClassType_local_static_guard & 1) == 0) {
            CombatInventoryItemStaff_GetClassType_local_static_guard |= 1;
            CombatInventoryItemStaff_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatInventoryItemStaff");
        }
        uint32_t value = CombatInventoryItemStaff_GetClassType_uiclassType;
        if ((CombatMagicCasterLight_GetClassType_local_static_guard & 1) == 0) {
            CombatMagicCasterLight_GetClassType_local_static_guard |= 1;
            CombatMagicCasterLight_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterLight");
        }
        uint32_t value2 = CombatMagicCasterLight_GetClassType_uiclassType;
        CombatInventoryItemMagicT_uiclassType_30 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_30;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_55

// @f4 0x141082550
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_56 {
extern uint32_t CombatInventoryItemStaff_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemStaff_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterOffensive_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterOffensive_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_2;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_2;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_56()
{
    if ((CombatInventoryItemMagicT_local_static_guard_2 & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_2 |= 1;
        if ((CombatInventoryItemStaff_GetClassType_local_static_guard & 1) == 0) {
            CombatInventoryItemStaff_GetClassType_local_static_guard |= 1;
            CombatInventoryItemStaff_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatInventoryItemStaff");
        }
        uint32_t value = CombatInventoryItemStaff_GetClassType_uiclassType;
        if ((CombatMagicCasterOffensive_GetClassType_local_static_guard & 1) == 0) {
            CombatMagicCasterOffensive_GetClassType_local_static_guard |= 1;
            CombatMagicCasterOffensive_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterOffensive");
        }
        uint32_t value2 = CombatMagicCasterOffensive_GetClassType_uiclassType;
        CombatInventoryItemMagicT_uiclassType_2 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_2;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_56

// @f4 0x141082610
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_57 {
extern uint32_t CombatInventoryItemStaff_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemStaff_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterParalyze_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterParalyze_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_58;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_58;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_57()
{
    if ((CombatInventoryItemMagicT_local_static_guard_58 & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_58 |= 1;
        if ((CombatInventoryItemStaff_GetClassType_local_static_guard & 1) == 0) {
            CombatInventoryItemStaff_GetClassType_local_static_guard |= 1;
            CombatInventoryItemStaff_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatInventoryItemStaff");
        }
        uint32_t value = CombatInventoryItemStaff_GetClassType_uiclassType;
        if ((CombatMagicCasterParalyze_GetClassType_local_static_guard & 1) == 0) {
            CombatMagicCasterParalyze_GetClassType_local_static_guard |= 1;
            CombatMagicCasterParalyze_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterParalyze");
        }
        uint32_t value2 = CombatMagicCasterParalyze_GetClassType_uiclassType;
        CombatInventoryItemMagicT_uiclassType_58 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_58;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_57

// @f4 0x1410826d0
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_58 {
extern uint32_t CombatInventoryItemStaff_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemStaff_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterReanimate_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterReanimate_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_54;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_54;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_58()
{
    if ((CombatInventoryItemMagicT_local_static_guard_54 & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_54 |= 1;
        if ((CombatInventoryItemStaff_GetClassType_local_static_guard & 1) == 0) {
            CombatInventoryItemStaff_GetClassType_local_static_guard |= 1;
            CombatInventoryItemStaff_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatInventoryItemStaff");
        }
        uint32_t value = CombatInventoryItemStaff_GetClassType_uiclassType;
        if ((CombatMagicCasterReanimate_GetClassType_local_static_guard & 1) == 0) {
            CombatMagicCasterReanimate_GetClassType_local_static_guard |= 1;
            CombatMagicCasterReanimate_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterReanimate");
        }
        uint32_t value2 = CombatMagicCasterReanimate_GetClassType_uiclassType;
        CombatInventoryItemMagicT_uiclassType_54 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_54;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_58

// @f4 0x141082790
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_59 {
extern uint32_t CombatInventoryItemStaff_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemStaff_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterRestore_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterRestore_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_10;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_10;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_59()
{
    if ((CombatInventoryItemMagicT_local_static_guard_10 & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_10 |= 1;
        if ((CombatInventoryItemStaff_GetClassType_local_static_guard & 1) == 0) {
            CombatInventoryItemStaff_GetClassType_local_static_guard |= 1;
            CombatInventoryItemStaff_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatInventoryItemStaff");
        }
        uint32_t value = CombatInventoryItemStaff_GetClassType_uiclassType;
        if ((CombatMagicCasterRestore_GetClassType_local_static_guard & 1) == 0) {
            CombatMagicCasterRestore_GetClassType_local_static_guard |= 1;
            CombatMagicCasterRestore_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterRestore");
        }
        uint32_t value2 = CombatMagicCasterRestore_GetClassType_uiclassType;
        CombatInventoryItemMagicT_uiclassType_10 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_10;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_59

// @f4 0x141082850
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_60 {
extern uint32_t CombatInventoryItemStaff_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemStaff_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterScript_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterScript_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_62;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_62;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_60()
{
    if ((CombatInventoryItemMagicT_local_static_guard_62 & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_62 |= 1;
        if ((CombatInventoryItemStaff_GetClassType_local_static_guard & 1) == 0) {
            CombatInventoryItemStaff_GetClassType_local_static_guard |= 1;
            CombatInventoryItemStaff_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatInventoryItemStaff");
        }
        uint32_t value = CombatInventoryItemStaff_GetClassType_uiclassType;
        if ((CombatMagicCasterScript_GetClassType_local_static_guard & 1) == 0) {
            CombatMagicCasterScript_GetClassType_local_static_guard |= 1;
            CombatMagicCasterScript_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterScript");
        }
        uint32_t value2 = CombatMagicCasterScript_GetClassType_uiclassType;
        CombatInventoryItemMagicT_uiclassType_62 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_62;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_60

// @f4 0x141082910
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_61 {
extern uint32_t CombatInventoryItemStaff_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemStaff_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterStagger_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterStagger_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_18;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_18;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_61()
{
    if ((CombatInventoryItemMagicT_local_static_guard_18 & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_18 |= 1;
        if ((CombatInventoryItemStaff_GetClassType_local_static_guard & 1) == 0) {
            CombatInventoryItemStaff_GetClassType_local_static_guard |= 1;
            CombatInventoryItemStaff_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatInventoryItemStaff");
        }
        uint32_t value = CombatInventoryItemStaff_GetClassType_uiclassType;
        if ((CombatMagicCasterStagger_GetClassType_local_static_guard & 1) == 0) {
            CombatMagicCasterStagger_GetClassType_local_static_guard |= 1;
            CombatMagicCasterStagger_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterStagger");
        }
        uint32_t value2 = CombatMagicCasterStagger_GetClassType_uiclassType;
        CombatInventoryItemMagicT_uiclassType_18 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_18;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_61

// @f4 0x1410829d0
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_62 {
extern uint32_t CombatInventoryItemStaff_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemStaff_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterSummon_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterSummon_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_14;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_14;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_62()
{
    if ((CombatInventoryItemMagicT_local_static_guard_14 & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_14 |= 1;
        if ((CombatInventoryItemStaff_GetClassType_local_static_guard & 1) == 0) {
            CombatInventoryItemStaff_GetClassType_local_static_guard |= 1;
            CombatInventoryItemStaff_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatInventoryItemStaff");
        }
        uint32_t value = CombatInventoryItemStaff_GetClassType_uiclassType;
        if ((CombatMagicCasterSummon_GetClassType_local_static_guard & 1) == 0) {
            CombatMagicCasterSummon_GetClassType_local_static_guard |= 1;
            CombatMagicCasterSummon_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterSummon");
        }
        uint32_t value2 = CombatMagicCasterSummon_GetClassType_uiclassType;
        CombatInventoryItemMagicT_uiclassType_14 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_14;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_62

// @f4 0x141082a90
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_63 {
extern uint32_t CombatInventoryItemStaff_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemStaff_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterTargetEffect_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterTargetEffect_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_50;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_50;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_63()
{
    if ((CombatInventoryItemMagicT_local_static_guard_50 & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_50 |= 1;
        if ((CombatInventoryItemStaff_GetClassType_local_static_guard & 1) == 0) {
            CombatInventoryItemStaff_GetClassType_local_static_guard |= 1;
            CombatInventoryItemStaff_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatInventoryItemStaff");
        }
        uint32_t value = CombatInventoryItemStaff_GetClassType_uiclassType;
        if ((CombatMagicCasterTargetEffect_GetClassType_local_static_guard & 1) == 0) {
            CombatMagicCasterTargetEffect_GetClassType_local_static_guard |= 1;
            CombatMagicCasterTargetEffect_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterTargetEffect");
        }
        uint32_t value2 = CombatMagicCasterTargetEffect_GetClassType_uiclassType;
        CombatInventoryItemMagicT_uiclassType_50 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_50;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_63

// @f4 0x141082b50
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_64 {
extern uint32_t CombatInventoryItemStaff_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemStaff_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterWard_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterWard_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_6;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_6;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_64()
{
    if ((CombatInventoryItemMagicT_local_static_guard_6 & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_6 |= 1;
        if ((CombatInventoryItemStaff_GetClassType_local_static_guard & 1) == 0) {
            CombatInventoryItemStaff_GetClassType_local_static_guard |= 1;
            CombatInventoryItemStaff_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatInventoryItemStaff");
        }
        uint32_t value = CombatInventoryItemStaff_GetClassType_uiclassType;
        if ((CombatMagicCasterWard_GetClassType_local_static_guard & 1) == 0) {
            CombatMagicCasterWard_GetClassType_local_static_guard |= 1;
            CombatMagicCasterWard_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatMagicCasterWard");
        }
        uint32_t value2 = CombatMagicCasterWard_GetClassType_uiclassType;
        CombatInventoryItemMagicT_uiclassType_6 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_6;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_64

// @f4 0x141082c10
namespace ns_CombatInventoryItemMagic_GetClassType {
extern uint32_t CombatInventoryItemMagic_GetClassType_local_static_guard, CombatInventoryItemMagic_GetClassType_uiclassType;
extern const char string_908[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatInventoryItemMagic; caches the registered type ID.
uint32_t CombatInventoryItemMagic_GetClassType() {
    if (!(CombatInventoryItemMagic_GetClassType_local_static_guard & 1)) {
        CombatInventoryItemMagic_GetClassType_local_static_guard |= 1;
        return CombatInventoryItemMagic_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_908);
    }
    return CombatInventoryItemMagic_GetClassType_uiclassType;
}
}   // namespace ns_CombatInventoryItemMagic_GetClassType

// @f4 0x141082c50
namespace ns_CombatInventoryItemPotion_GetClassType {
extern uint32_t CombatInventoryItemPotion_GetClassType_local_static_guard, CombatInventoryItemPotion_GetClassType_uiclassType;
extern const char string_910[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatInventoryItemPotion; caches the registered type ID.
uint32_t CombatInventoryItemPotion_GetClassType() {
    if (!(CombatInventoryItemPotion_GetClassType_local_static_guard & 1)) {
        CombatInventoryItemPotion_GetClassType_local_static_guard |= 1;
        return CombatInventoryItemPotion_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_910);
    }
    return CombatInventoryItemPotion_GetClassType_uiclassType;
}
}   // namespace ns_CombatInventoryItemPotion_GetClassType

// @f4 0x141082c90
namespace ns_CombatInventoryItemScroll_GetClassType {
extern uint32_t CombatInventoryItemScroll_GetClassType_local_static_guard, CombatInventoryItemScroll_GetClassType_uiclassType;
extern const char string_911[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatInventoryItemScroll; caches the registered type ID.
uint32_t CombatInventoryItemScroll_GetClassType() {
    if (!(CombatInventoryItemScroll_GetClassType_local_static_guard & 1)) {
        CombatInventoryItemScroll_GetClassType_local_static_guard |= 1;
        return CombatInventoryItemScroll_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_911);
    }
    return CombatInventoryItemScroll_GetClassType_uiclassType;
}
}   // namespace ns_CombatInventoryItemScroll_GetClassType

// @f4 0x141082cd0
namespace ns_CombatInventoryItemStaff_GetClassType {
extern uint32_t CombatInventoryItemStaff_GetClassType_local_static_guard, CombatInventoryItemStaff_GetClassType_uiclassType;
extern const char string_909[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatInventoryItemStaff; caches the registered type ID.
uint32_t CombatInventoryItemStaff_GetClassType() {
    if (!(CombatInventoryItemStaff_GetClassType_local_static_guard & 1)) {
        CombatInventoryItemStaff_GetClassType_local_static_guard |= 1;
        return CombatInventoryItemStaff_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_909);
    }
    return CombatInventoryItemStaff_GetClassType_uiclassType;
}
}   // namespace ns_CombatInventoryItemStaff_GetClassType

// @f4 0x141082d10
namespace ns_CombatMagicCasterArmor_GetClassType {
extern uint32_t CombatMagicCasterArmor_GetClassType_local_static_guard, CombatMagicCasterArmor_GetClassType_uiclassType;
extern const char string_923[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMagicCasterArmor; caches the registered type ID.
uint32_t CombatMagicCasterArmor_GetClassType() {
    if (!(CombatMagicCasterArmor_GetClassType_local_static_guard & 1)) {
        CombatMagicCasterArmor_GetClassType_local_static_guard |= 1;
        return CombatMagicCasterArmor_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_923);
    }
    return CombatMagicCasterArmor_GetClassType_uiclassType;
}
}   // namespace ns_CombatMagicCasterArmor_GetClassType

// @f4 0x141082d50
namespace ns_CombatMagicCasterBoundItem_GetClassType {
extern uint32_t CombatMagicCasterBoundItem_GetClassType_local_static_guard, CombatMagicCasterBoundItem_GetClassType_uiclassType;
extern const char string_922[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMagicCasterBoundItem; caches the registered type ID.
uint32_t CombatMagicCasterBoundItem_GetClassType() {
    if (!(CombatMagicCasterBoundItem_GetClassType_local_static_guard & 1)) {
        CombatMagicCasterBoundItem_GetClassType_local_static_guard |= 1;
        return CombatMagicCasterBoundItem_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_922);
    }
    return CombatMagicCasterBoundItem_GetClassType_uiclassType;
}
}   // namespace ns_CombatMagicCasterBoundItem_GetClassType

// @f4 0x141082d90
namespace ns_CombatMagicCasterChameleon_GetClassType {
extern uint32_t CombatMagicCasterChameleon_GetClassType_local_static_guard, CombatMagicCasterChameleon_GetClassType_uiclassType;
extern const char string_921[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMagicCasterChameleon; caches the registered type ID.
uint32_t CombatMagicCasterChameleon_GetClassType() {
    if (!(CombatMagicCasterChameleon_GetClassType_local_static_guard & 1)) {
        CombatMagicCasterChameleon_GetClassType_local_static_guard |= 1;
        return CombatMagicCasterChameleon_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_921);
    }
    return CombatMagicCasterChameleon_GetClassType_uiclassType;
}
}   // namespace ns_CombatMagicCasterChameleon_GetClassType

// @f4 0x141082dd0
namespace ns_CombatMagicCasterCloak_GetClassType {
extern uint32_t CombatMagicCasterCloak_GetClassType_local_static_guard, CombatMagicCasterCloak_GetClassType_uiclassType;
extern const char string_918[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMagicCasterCloak; caches the registered type ID.
uint32_t CombatMagicCasterCloak_GetClassType() {
    if (!(CombatMagicCasterCloak_GetClassType_local_static_guard & 1)) {
        CombatMagicCasterCloak_GetClassType_local_static_guard |= 1;
        return CombatMagicCasterCloak_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_918);
    }
    return CombatMagicCasterCloak_GetClassType_uiclassType;
}
}   // namespace ns_CombatMagicCasterCloak_GetClassType

// @f4 0x141082e10
namespace ns_CombatMagicCasterDisarm_GetClassType {
extern uint32_t CombatMagicCasterDisarm_GetClassType_local_static_guard, CombatMagicCasterDisarm_GetClassType_uiclassType;
extern const char string_917[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMagicCasterDisarm; caches the registered type ID.
uint32_t CombatMagicCasterDisarm_GetClassType() {
    if (!(CombatMagicCasterDisarm_GetClassType_local_static_guard & 1)) {
        CombatMagicCasterDisarm_GetClassType_local_static_guard |= 1;
        return CombatMagicCasterDisarm_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_917);
    }
    return CombatMagicCasterDisarm_GetClassType_uiclassType;
}
}   // namespace ns_CombatMagicCasterDisarm_GetClassType

// @f4 0x141082e50
namespace ns_CombatMagicCasterInvisibility_GetClassType {
extern uint32_t CombatMagicCasterInvisibility_GetClassType_local_static_guard, CombatMagicCasterInvisibility_GetClassType_uiclassType;
extern const char string_920[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMagicCasterInvisibility; caches the registered type ID.
uint32_t CombatMagicCasterInvisibility_GetClassType() {
    if (!(CombatMagicCasterInvisibility_GetClassType_local_static_guard & 1)) {
        CombatMagicCasterInvisibility_GetClassType_local_static_guard |= 1;
        return CombatMagicCasterInvisibility_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_920);
    }
    return CombatMagicCasterInvisibility_GetClassType_uiclassType;
}
}   // namespace ns_CombatMagicCasterInvisibility_GetClassType

// @f4 0x141082e90
namespace ns_CombatMagicCasterLight_GetClassType {
extern uint32_t CombatMagicCasterLight_GetClassType_local_static_guard, CombatMagicCasterLight_GetClassType_uiclassType;
extern const char string_919[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMagicCasterLight; caches the registered type ID.
uint32_t CombatMagicCasterLight_GetClassType() {
    if (!(CombatMagicCasterLight_GetClassType_local_static_guard & 1)) {
        CombatMagicCasterLight_GetClassType_local_static_guard |= 1;
        return CombatMagicCasterLight_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_919);
    }
    return CombatMagicCasterLight_GetClassType_uiclassType;
}
}   // namespace ns_CombatMagicCasterLight_GetClassType

// @f4 0x141082ed0
namespace ns_CombatMagicCasterOffensive_GetClassType {
extern uint32_t CombatMagicCasterOffensive_GetClassType_local_static_guard, CombatMagicCasterOffensive_GetClassType_uiclassType;
extern const char string_912[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMagicCasterOffensive; caches the registered type ID.
uint32_t CombatMagicCasterOffensive_GetClassType() {
    if (!(CombatMagicCasterOffensive_GetClassType_local_static_guard & 1)) {
        CombatMagicCasterOffensive_GetClassType_local_static_guard |= 1;
        return CombatMagicCasterOffensive_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_912);
    }
    return CombatMagicCasterOffensive_GetClassType_uiclassType;
}
}   // namespace ns_CombatMagicCasterOffensive_GetClassType

// @f4 0x141082f10
namespace ns_CombatMagicCasterParalyze_GetClassType {
extern uint32_t CombatMagicCasterParalyze_GetClassType_local_static_guard, CombatMagicCasterParalyze_GetClassType_uiclassType;
extern const char string_926[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMagicCasterParalyze; caches the registered type ID.
uint32_t CombatMagicCasterParalyze_GetClassType() {
    if (!(CombatMagicCasterParalyze_GetClassType_local_static_guard & 1)) {
        CombatMagicCasterParalyze_GetClassType_local_static_guard |= 1;
        return CombatMagicCasterParalyze_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_926);
    }
    return CombatMagicCasterParalyze_GetClassType_uiclassType;
}
}   // namespace ns_CombatMagicCasterParalyze_GetClassType

// @f4 0x141082f50
namespace ns_CombatMagicCasterReanimate_GetClassType {
extern uint32_t CombatMagicCasterReanimate_GetClassType_local_static_guard, CombatMagicCasterReanimate_GetClassType_uiclassType;
extern const char string_925[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMagicCasterReanimate; caches the registered type ID.
uint32_t CombatMagicCasterReanimate_GetClassType() {
    if (!(CombatMagicCasterReanimate_GetClassType_local_static_guard & 1)) {
        CombatMagicCasterReanimate_GetClassType_local_static_guard |= 1;
        return CombatMagicCasterReanimate_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_925);
    }
    return CombatMagicCasterReanimate_GetClassType_uiclassType;
}
}   // namespace ns_CombatMagicCasterReanimate_GetClassType

// @f4 0x141082f90
namespace ns_CombatMagicCasterRestore_GetClassType {
extern uint32_t CombatMagicCasterRestore_GetClassType_local_static_guard, CombatMagicCasterRestore_GetClassType_uiclassType;
extern const char string_914[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMagicCasterRestore; caches the registered type ID.
uint32_t CombatMagicCasterRestore_GetClassType() {
    if (!(CombatMagicCasterRestore_GetClassType_local_static_guard & 1)) {
        CombatMagicCasterRestore_GetClassType_local_static_guard |= 1;
        return CombatMagicCasterRestore_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_914);
    }
    return CombatMagicCasterRestore_GetClassType_uiclassType;
}
}   // namespace ns_CombatMagicCasterRestore_GetClassType

// @f4 0x141082fd0
namespace ns_CombatMagicCasterScript_GetClassType {
extern uint32_t CombatMagicCasterScript_GetClassType_local_static_guard, CombatMagicCasterScript_GetClassType_uiclassType;
extern const char string_927[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMagicCasterScript; caches the registered type ID.
uint32_t CombatMagicCasterScript_GetClassType() {
    if (!(CombatMagicCasterScript_GetClassType_local_static_guard & 1)) {
        CombatMagicCasterScript_GetClassType_local_static_guard |= 1;
        return CombatMagicCasterScript_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_927);
    }
    return CombatMagicCasterScript_GetClassType_uiclassType;
}
}   // namespace ns_CombatMagicCasterScript_GetClassType

// @f4 0x141083010
namespace ns_CombatMagicCasterStagger_GetClassType {
extern uint32_t CombatMagicCasterStagger_GetClassType_local_static_guard, CombatMagicCasterStagger_GetClassType_uiclassType;
extern const char string_916[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMagicCasterStagger; caches the registered type ID.
uint32_t CombatMagicCasterStagger_GetClassType() {
    if (!(CombatMagicCasterStagger_GetClassType_local_static_guard & 1)) {
        CombatMagicCasterStagger_GetClassType_local_static_guard |= 1;
        return CombatMagicCasterStagger_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_916);
    }
    return CombatMagicCasterStagger_GetClassType_uiclassType;
}
}   // namespace ns_CombatMagicCasterStagger_GetClassType

// @f4 0x141083050
namespace ns_CombatMagicCasterSummon_GetClassType {
extern uint32_t CombatMagicCasterSummon_GetClassType_local_static_guard, CombatMagicCasterSummon_GetClassType_uiclassType;
extern const char string_915[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMagicCasterSummon; caches the registered type ID.
uint32_t CombatMagicCasterSummon_GetClassType() {
    if (!(CombatMagicCasterSummon_GetClassType_local_static_guard & 1)) {
        CombatMagicCasterSummon_GetClassType_local_static_guard |= 1;
        return CombatMagicCasterSummon_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_915);
    }
    return CombatMagicCasterSummon_GetClassType_uiclassType;
}
}   // namespace ns_CombatMagicCasterSummon_GetClassType

// @f4 0x141083090
namespace ns_CombatMagicCasterTargetEffect_GetClassType {
extern uint32_t CombatMagicCasterTargetEffect_GetClassType_local_static_guard, CombatMagicCasterTargetEffect_GetClassType_uiclassType;
extern const char string_924[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMagicCasterTargetEffect; caches the registered type ID.
uint32_t CombatMagicCasterTargetEffect_GetClassType() {
    if (!(CombatMagicCasterTargetEffect_GetClassType_local_static_guard & 1)) {
        CombatMagicCasterTargetEffect_GetClassType_local_static_guard |= 1;
        return CombatMagicCasterTargetEffect_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_924);
    }
    return CombatMagicCasterTargetEffect_GetClassType_uiclassType;
}
}   // namespace ns_CombatMagicCasterTargetEffect_GetClassType

// @f4 0x1410830d0
namespace ns_CombatMagicCasterWard_GetClassType {
extern uint32_t CombatMagicCasterWard_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterWard_GetClassType_local_static_guard;
uint32_t CombatObjectBase_GenerateClassType(const char* name);

uint32_t CombatMagicCasterWard_GetClassType()
{
    if (!(CombatMagicCasterWard_GetClassType_local_static_guard & 1))
    {
        CombatMagicCasterWard_GetClassType_local_static_guard |= 1;
        uint32_t casterType = CombatObjectBase_GenerateClassType("CombatMagicCasterWard");
        CombatMagicCasterWard_GetClassType_uiclassType = casterType;
        return casterType;
    }

    return CombatMagicCasterWard_GetClassType_uiclassType;
}
}   // namespace ns_CombatMagicCasterWard_GetClassType

// @f4 0x141083110
namespace ns_CombatMagicEffectDataManager_GetEffectData {
struct Member {
    uint64_t value;
};
struct Owner {
    uint8_t pad00[0x10];
    Member member;   // 0x10
};
void BSTScatterTableBase_GetAtImpl_u_int64_CombatMagicEffectData(Member* member, void* const* item);

void CombatMagicEffectDataManager_GetEffectData(Owner* owner, void* item)
{
    BSTScatterTableBase_GetAtImpl_u_int64_CombatMagicEffectData(&owner->member, &item);
}
}   // namespace ns_CombatMagicEffectDataManager_GetEffectData

// @f4 0x141083130
namespace ns_BSTScatterTableKernel_GetNewEntry_CombatMagicCaster {
// BSTScatterTableEntry<unsigned___int64, CombatMagicEffectData*>: one slot of the hash table.
struct UInt64CombatMagicEffectDataEntry {
    uint64_t key;
    void* value;
    UInt64CombatMagicEffectDataEntry* next;
};

// BSTScatterTableKernel for keys unsigned___int64 and values CombatMagicEffectData*: the counts of a hash table.
struct UInt64CombatMagicEffectDataEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UInt64CombatMagicEffectDataEntry* GetNewEntry(UInt64CombatMagicEffectDataEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UInt64CombatMagicEffectDataEntry* UInt64CombatMagicEffectDataEntryKernel::GetNewEntry(UInt64CombatMagicEffectDataEntry* entries)
{
    UInt64CombatMagicEffectDataEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_CombatMagicCaster

// @f4 0x141083190
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster {
void CombatInventoryItemMagicT_GetClassType_CombatMagicCaster();

void CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatMagicCaster();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster

// @f4 0x1410831a0
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_2 {
void CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_2();

void CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_2(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_2();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_2

// @f4 0x1410831b0
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_3 {
void CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_3();

void CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_3(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_3();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_3

// @f4 0x1410831c0
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_4 {
void CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_4();

void CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_4(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_4();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_4

// @f4 0x1410831d0
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_5 {
void CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_5();

void CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_5(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_5();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_5

// @f4 0x1410831e0
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_6 {
void CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_6();

void CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_6(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_6();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_6

// @f4 0x1410831f0
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_7 {
void CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_7();

void CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_7(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_7();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_7

// @f4 0x141083200
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_8 {
void CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_8();

void CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_8(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_8();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_8

// @f4 0x141083210
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_9 {
void CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_9();

void CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_9(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_9();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_9

// @f4 0x141083220
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_10 {
void CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_10();

void CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_10(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_10();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_10

// @f4 0x141083230
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_11 {
void CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_11();

void CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_11(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_11();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_11

// @f4 0x141083240
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_12 {
void CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_12();

void CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_12(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_12();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_12

// @f4 0x141083250
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_13 {
void CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_13();

void CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_13(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_13();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_13

// @f4 0x141083260
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_14 {
void CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_14();

void CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_14(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_14();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_14

// @f4 0x141083270
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_15 {
void CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_15();

void CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_15(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_15();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_15

// @f4 0x141083280
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_16 {
void CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_16();

void CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_16(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_16();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_16

// @f4 0x141083290
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_17 {
void CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_17();

void CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_17(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_17();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_17

// @f4 0x1410832a0
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_18 {
void CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_18();

void CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_18(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_18();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_18

// @f4 0x1410832b0
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_19 {
void CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_19();

void CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_19(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_19();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_19

// @f4 0x1410832c0
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_20 {
void CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_20();

void CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_20(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_20();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_20

// @f4 0x1410832d0
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_21 {
// src: PC_PDB_2019 0x1410832d0
class CombatInventoryItemPotion;
class CombatMagicCasterLight;
class CombatMagicCasterDisarm;

template <class Item, class Caster>
class CombatInventoryItemMagicT
{
public:
    static unsigned int GetClassType();
    virtual unsigned int GetObjectType() const;
};

// src: PC_PDB_2019 0x1410832d0
template <>
unsigned int CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterLight>::GetObjectType() const
{
    return CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterDisarm>::GetClassType();
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_21

// @f4 0x1410832e0
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_22 {
void CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_22();

void CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_21(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_22();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_22

// @f4 0x1410832f0
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_23 {
void CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_23();

void CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_22(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_23();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_23

// @f4 0x141083300
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_24 {
void CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_24();

void CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_23(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_24();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_24

// @f4 0x141083310
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_25 {
void CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_25();

void CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_24(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_25();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_25

// @f4 0x141083320
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_26 {
void CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_26();

void CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_25(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_26();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_26

// @f4 0x141083330
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_27 {
void CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_27();

void CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_26(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_27();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_27

// @f4 0x141083340
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_28 {
void CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_28();

void CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_27(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_28();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_28

// @f4 0x141083350
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_29 {
void CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_29();

void CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_28(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_29();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_29

// @f4 0x141083360
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_30 {
void CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_30();

void CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_29(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_30();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_30

// @f4 0x141083370
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_31 {
void CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_31();

void CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_30(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_31();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_31

// @f4 0x141083380
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_32 {
// src: PC_PDB_2019 0x141083380
class CombatInventoryItemPotion;
class CombatMagicCasterWard;

template <class Item, class Caster>
class CombatInventoryItemMagicT
{
public:
    static unsigned int GetClassType();
    virtual unsigned int GetObjectType() const;
};

template <>
unsigned int CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterWard>::GetObjectType() const
{
    return GetClassType();
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_32

// @f4 0x141083390
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_33 {
void CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_33();

void CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_31(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_33();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_33

// @f4 0x1410833a0
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_34 {
void CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_34();

void CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_32(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_34();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_34

// @f4 0x1410833b0
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_35 {
void CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_35();

void CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_33(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_35();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_35

// @f4 0x1410833c0
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_36 {
void CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_36();

void CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_34(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_36();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_36

// @f4 0x1410833d0
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_37 {
void CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_37();

void CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_35(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_37();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_37

// @f4 0x1410833e0
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_38 {
void CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_38();

void CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_36(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_38();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_38

// @f4 0x1410833f0
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_39 {
void CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_39();

void CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_37(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_39();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_39

// @f4 0x141083400
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_40 {
void CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_40();

void CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_38(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_40();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_40

// @f4 0x141083410
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_41 {
void CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_41();

void CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_39(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_41();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_41

// @f4 0x141083420
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_42 {
void CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_42();

void CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_40(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_42();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_42

// @f4 0x141083430
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_43 {
void CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_43();

void CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_41(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_43();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_43

// @f4 0x141083440
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_44 {
void CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_44();

void CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_42(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_44();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_44

// @f4 0x141083450
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_45 {
void CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_45();

void CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_43(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_45();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_45

// @f4 0x141083460
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_46 {
void CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_46();

void CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_44(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_46();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_46

// @f4 0x141083470
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_47 {
extern "C" unsigned int CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_47();
// src: PC_PDB_2019 0x141083470
unsigned int CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_45() { return CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_47(); }
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_47

// @f4 0x141083480
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_48 {
void CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_48();

void CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_46(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_48();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_48

// @f4 0x141083490
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_49 {
void CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_49();

void CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_47(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_49();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_49

// @f4 0x1410834a0
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_50 {
void CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_50();

void CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_48(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_50();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_50

// @f4 0x1410834b0
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_51 {
void CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_51();

void CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_49(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_51();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_51

// @f4 0x1410834c0
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_52 {
void CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_52();

void CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_50(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_52();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_52

// @f4 0x1410834d0
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_53 {
void CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_53();

void CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_51(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_53();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_53

// @f4 0x1410834e0
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_54 {
void CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_54();

void CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_52(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_54();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_54

// @f4 0x1410834f0
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_55 {
void CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_55();

void CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_53(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatMagicCaster_55();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatMagicCaster_55
