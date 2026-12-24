// Functions of game/ai/combat/CombatMagicCaster in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x14107c750
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemPotion_CombatMagicCasterArmor {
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
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemPotion_CombatMagicCasterArmor(RefOwner* owner)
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
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemPotion_CombatMagicCasterArmor

// @f4 0x14107c800
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemPotion_CombatMagicCasterBoundItem {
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
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemPotion_CombatMagicCasterBoundItem(RefOwner* owner)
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
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemPotion_CombatMagicCasterBoundItem

// @f4 0x14107c8b0
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemPotion_CombatMagicCasterChameleon {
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
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemPotion_CombatMagicCasterChameleon(RefOwner* owner)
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
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemPotion_CombatMagicCasterChameleon

// @f4 0x14107c960
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemPotion_CombatMagicCasterCloak {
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
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemPotion_CombatMagicCasterCloak(RefOwner* owner)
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
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemPotion_CombatMagicCasterCloak

// @f4 0x14107ca10
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemPotion_CombatMagicCasterDisarm {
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
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemPotion_CombatMagicCasterDisarm(RefOwner* owner)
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
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemPotion_CombatMagicCasterDisarm

// @f4 0x14107cac0
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemPotion_CombatMagicCasterInvisibility {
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
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemPotion_CombatMagicCasterInvisibility(RefOwner* owner)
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
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemPotion_CombatMagicCasterInvisibility

// @f4 0x14107cb70
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemPotion_CombatMagicCasterLight {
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
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemPotion_CombatMagicCasterLight(RefOwner* owner)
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
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemPotion_CombatMagicCasterLight

// @f4 0x14107cc20
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemPotion_CombatMagicCasterOffensive {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void CombatMagicCasterOffensive_ctor(void*, void*);
void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);

void CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemPotion_CombatMagicCasterOffensive(void* object)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 48, 0, 0);
    if (result != 0) {
        CombatMagicCasterOffensive_ctor(result, object);
    }
}
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemPotion_CombatMagicCasterOffensive

// @f4 0x14107cc80
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemPotion_CombatMagicCasterParalyze {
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
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemPotion_CombatMagicCasterParalyze(RefOwner* owner)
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
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemPotion_CombatMagicCasterParalyze

// @f4 0x14107cd30
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemPotion_CombatMagicCasterReanimate {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void CombatMagicCasterReanimate_ctor(void*, void*);
void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);

void CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemPotion_CombatMagicCasterReanimate(void* object)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 48, 0, 0);
    if (result != 0) {
        CombatMagicCasterReanimate_ctor(result, object);
    }
}
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemPotion_CombatMagicCasterReanimate

// @f4 0x14107cd90
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemPotion_CombatMagicCasterRestore {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void CombatMagicCasterRestore_ctor(void*, void*);
void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);

void CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemPotion_CombatMagicCasterRestore(void* object)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 48, 0, 0);
    if (result != 0) {
        CombatMagicCasterRestore_ctor(result, object);
    }
}
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemPotion_CombatMagicCasterRestore

// @f4 0x14107cdf0
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemPotion_CombatMagicCasterScript {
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
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemPotion_CombatMagicCasterScript(RefOwner* owner)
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
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemPotion_CombatMagicCasterScript

// @f4 0x14107cea0
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemPotion_CombatMagicCasterStagger {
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
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemPotion_CombatMagicCasterStagger(RefOwner* owner)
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
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemPotion_CombatMagicCasterStagger

// @f4 0x14107cf50
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemPotion_CombatMagicCasterSummon {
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
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemPotion_CombatMagicCasterSummon(RefOwner* owner)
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
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemPotion_CombatMagicCasterSummon

// @f4 0x14107d000
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemPotion_CombatMagicCasterTargetEffect {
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
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemPotion_CombatMagicCasterTargetEffect(RefOwner* owner)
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
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemPotion_CombatMagicCasterTargetEffect

// @f4 0x14107d0b0
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemPotion_CombatMagicCasterWard {

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void CombatMagicCasterWard_ctor(void*, void*);
void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);

void CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemPotion_CombatMagicCasterWard(void* object)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 40, 0, 0);
    if (result != 0) {
        CombatMagicCasterWard_ctor(result, object);
    }
}
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemPotion_CombatMagicCasterWard

// @f4 0x14107d110
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemScroll_CombatMagicCasterArmor {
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
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemScroll_CombatMagicCasterArmor(RefOwner* owner)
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
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemScroll_CombatMagicCasterArmor

// @f4 0x14107d1c0
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemScroll_CombatMagicCasterBoundItem {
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
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemScroll_CombatMagicCasterBoundItem(RefOwner* owner)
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
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemScroll_CombatMagicCasterBoundItem

// @f4 0x14107d270
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemScroll_CombatMagicCasterChameleon {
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
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemScroll_CombatMagicCasterChameleon(RefOwner* owner)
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
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemScroll_CombatMagicCasterChameleon

// @f4 0x14107d320
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemScroll_CombatMagicCasterCloak {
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
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemScroll_CombatMagicCasterCloak(RefOwner* owner)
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
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemScroll_CombatMagicCasterCloak

// @f4 0x14107d3d0
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemScroll_CombatMagicCasterDisarm {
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
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemScroll_CombatMagicCasterDisarm(RefOwner* owner)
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
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemScroll_CombatMagicCasterDisarm

// @f4 0x14107d480
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemScroll_CombatMagicCasterInvisibility {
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
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemScroll_CombatMagicCasterInvisibility(RefOwner* owner)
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
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemScroll_CombatMagicCasterInvisibility

// @f4 0x14107d530
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemScroll_CombatMagicCasterLight {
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
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemScroll_CombatMagicCasterLight(RefOwner* owner)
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
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemScroll_CombatMagicCasterLight

// @f4 0x14107d5e0
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemScroll_CombatMagicCasterOffensive {

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void CombatMagicCasterOffensive_ctor(void*, void*);
void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);

void CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemScroll_CombatMagicCasterOffensive(void* object)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 48, 0, 0);
    if (result != 0) {
        CombatMagicCasterOffensive_ctor(result, object);
    }
}
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemScroll_CombatMagicCasterOffensive

// @f4 0x14107d640
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemScroll_CombatMagicCasterParalyze {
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
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemScroll_CombatMagicCasterParalyze(RefOwner* owner)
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
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemScroll_CombatMagicCasterParalyze

// @f4 0x14107d6f0
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemScroll_CombatMagicCasterReanimate {

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void CombatMagicCasterReanimate_ctor(void*, void*);
void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);

void CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemScroll_CombatMagicCasterReanimate(void* object)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 48, 0, 0);
    if (result != 0) {
        CombatMagicCasterReanimate_ctor(result, object);
    }
}
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemScroll_CombatMagicCasterReanimate

// @f4 0x14107d750
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemScroll_CombatMagicCasterRestore {

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void CombatMagicCasterRestore_ctor(void*, void*);
void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);

void CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemScroll_CombatMagicCasterRestore(void* object)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 48, 0, 0);
    if (result != 0) {
        CombatMagicCasterRestore_ctor(result, object);
    }
}
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemScroll_CombatMagicCasterRestore

// @f4 0x14107d7b0
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemScroll_CombatMagicCasterScript {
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
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemScroll_CombatMagicCasterScript(RefOwner* owner)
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
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemScroll_CombatMagicCasterScript

// @f4 0x14107d860
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemScroll_CombatMagicCasterStagger {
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
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemScroll_CombatMagicCasterStagger(RefOwner* owner)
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
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemScroll_CombatMagicCasterStagger

// @f4 0x14107d910
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemScroll_CombatMagicCasterSummon {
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
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemScroll_CombatMagicCasterSummon(RefOwner* owner)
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
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemScroll_CombatMagicCasterSummon

// @f4 0x14107d9c0
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemScroll_CombatMagicCasterTargetEffect {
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
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemScroll_CombatMagicCasterTargetEffect(RefOwner* owner)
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
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemScroll_CombatMagicCasterTargetEffect

// @f4 0x14107da70
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemScroll_CombatMagicCasterWard {

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void CombatMagicCasterWard_ctor(void*, void*);
void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);

void CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemScroll_CombatMagicCasterWard(void* object)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 40, 0, 0);
    if (result != 0) {
        CombatMagicCasterWard_ctor(result, object);
    }
}
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemScroll_CombatMagicCasterWard

// @f4 0x14107dad0
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemStaff_CombatMagicCasterArmor {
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
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemStaff_CombatMagicCasterArmor(RefOwner* owner)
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
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemStaff_CombatMagicCasterArmor

// @f4 0x14107db80
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemStaff_CombatMagicCasterBoundItem {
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
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemStaff_CombatMagicCasterBoundItem(RefOwner* owner)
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
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemStaff_CombatMagicCasterBoundItem

// @f4 0x14107dc30
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemStaff_CombatMagicCasterChameleon {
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
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemStaff_CombatMagicCasterChameleon(RefOwner* owner)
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
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemStaff_CombatMagicCasterChameleon

// @f4 0x14107dce0
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemStaff_CombatMagicCasterCloak {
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
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemStaff_CombatMagicCasterCloak(RefOwner* owner)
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
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemStaff_CombatMagicCasterCloak

// @f4 0x14107dd90
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemStaff_CombatMagicCasterDisarm {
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
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemStaff_CombatMagicCasterDisarm(RefOwner* owner)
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
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemStaff_CombatMagicCasterDisarm

// @f4 0x14107de40
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemStaff_CombatMagicCasterInvisibility {
// CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemStaff_CombatMagicCasterInvisibility: virtual slot 21 of CombatInventoryItemMagicT<CombatInventoryItemStaff,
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

CombatMagicCasterInvisibility* CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemStaff_CombatMagicCasterInvisibility(CombatInventoryItemStaff* item) {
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
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemStaff_CombatMagicCasterInvisibility

// @f4 0x14107def0
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemStaff_CombatMagicCasterLight {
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
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemStaff_CombatMagicCasterLight(RefOwner* owner)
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
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemStaff_CombatMagicCasterLight

// @f4 0x14107dfa0
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemStaff_CombatMagicCasterOffensive {

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void CombatMagicCasterOffensive_ctor(void*, void*);
void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);

void CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemStaff_CombatMagicCasterOffensive(void* object)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 48, 0, 0);
    if (result != 0) {
        CombatMagicCasterOffensive_ctor(result, object);
    }
}
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemStaff_CombatMagicCasterOffensive

// @f4 0x14107e000
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemStaff_CombatMagicCasterParalyze {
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
CombatMagicCasterParalyze* CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemStaff_CombatMagicCasterParalyze(CombatInventoryItemStaff* item)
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
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemStaff_CombatMagicCasterParalyze

// @f4 0x14107e0b0
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemStaff_CombatMagicCasterReanimate {

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void CombatMagicCasterReanimate_ctor(void*, void*);
void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);

void CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemStaff_CombatMagicCasterReanimate(void* object)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 48, 0, 0);
    if (result != 0) {
        CombatMagicCasterReanimate_ctor(result, object);
    }
}
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemStaff_CombatMagicCasterReanimate

// @f4 0x14107e110
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemStaff_CombatMagicCasterRestore {

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void CombatMagicCasterRestore_ctor(void*, void*);
void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);

void CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemStaff_CombatMagicCasterRestore(void* object)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 48, 0, 0);
    if (result != 0) {
        CombatMagicCasterRestore_ctor(result, object);
    }
}
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemStaff_CombatMagicCasterRestore

// @f4 0x14107e170
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemStaff_CombatMagicCasterScript {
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
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemStaff_CombatMagicCasterScript(RefOwner* owner)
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
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemStaff_CombatMagicCasterScript

// @f4 0x14107e220
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemStaff_CombatMagicCasterStagger {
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
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemStaff_CombatMagicCasterStagger(RefOwner* owner)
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
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemStaff_CombatMagicCasterStagger

// @f4 0x14107e2d0
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemStaff_CombatMagicCasterSummon {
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
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemStaff_CombatMagicCasterSummon(RefOwner* owner)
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
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemStaff_CombatMagicCasterSummon

// @f4 0x14107e380
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemStaff_CombatMagicCasterTargetEffect {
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
HeldObject* CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemStaff_CombatMagicCasterTargetEffect(RefOwner* owner)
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
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemStaff_CombatMagicCasterTargetEffect

// @f4 0x14107e430
namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemStaff_CombatMagicCasterWard {

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void CombatMagicCasterWard_ctor(void*, void*);
void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);

void CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemStaff_CombatMagicCasterWard(void* object)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 40, 0, 0);
    if (result != 0) {
        CombatMagicCasterWard_ctor(result, object);
    }
}
}   // namespace ns_CombatInventoryItemMagicT_CreateCaster_CombatInventoryItemStaff_CombatMagicCasterWard

// @f4 0x14107e490
namespace ns_BSTScatterTableHeapAllocator_Deallocate_CombatMagicEffectData {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_CombatMagicEffectData(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_CombatMagicEffectData

// @f4 0x14107e4d0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemMagic_CombatMagicCasterArmor {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatInventoryItemMagic_CombatMagicCasterArmor(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemMagic_CombatMagicCasterArmor
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e4f0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemMagic_CombatMagicCasterBoundItem {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatInventoryItemMagic_CombatMagicCasterBoundItem(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemMagic_CombatMagicCasterBoundItem
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e510
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemMagic_CombatMagicCasterChameleon {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatInventoryItemMagic_CombatMagicCasterChameleon(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemMagic_CombatMagicCasterChameleon
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e530
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemMagic_CombatMagicCasterCloak {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatInventoryItemMagic_CombatMagicCasterCloak(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemMagic_CombatMagicCasterCloak
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e550
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemMagic_CombatMagicCasterDisarm {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatInventoryItemMagic_CombatMagicCasterDisarm(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemMagic_CombatMagicCasterDisarm
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e570
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemMagic_CombatMagicCasterInvisibility {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatInventoryItemMagic_CombatMagicCasterInvisibility(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemMagic_CombatMagicCasterInvisibility
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e590
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemMagic_CombatMagicCasterLight {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatInventoryItemMagic_CombatMagicCasterLight(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemMagic_CombatMagicCasterLight
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e5b0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemMagic_CombatMagicCasterOffensive {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatInventoryItemMagic_CombatMagicCasterOffensive(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemMagic_CombatMagicCasterOffensive
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e5d0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemMagic_CombatMagicCasterParalyze {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatInventoryItemMagic_CombatMagicCasterParalyze(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemMagic_CombatMagicCasterParalyze
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e5f0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemMagic_CombatMagicCasterReanimate {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatInventoryItemMagic_CombatMagicCasterReanimate(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemMagic_CombatMagicCasterReanimate
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e610
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemMagic_CombatMagicCasterRestore {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatInventoryItemMagic_CombatMagicCasterRestore(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemMagic_CombatMagicCasterRestore
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e630
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemMagic_CombatMagicCasterScript {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatInventoryItemMagic_CombatMagicCasterScript(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemMagic_CombatMagicCasterScript
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e650
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemMagic_CombatMagicCasterStagger {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatInventoryItemMagic_CombatMagicCasterStagger(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemMagic_CombatMagicCasterStagger
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e670
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemMagic_CombatMagicCasterSummon {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatInventoryItemMagic_CombatMagicCasterSummon(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemMagic_CombatMagicCasterSummon
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e690
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemMagic_CombatMagicCasterTargetEffect {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatInventoryItemMagic_CombatMagicCasterTargetEffect(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemMagic_CombatMagicCasterTargetEffect
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e6b0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemMagic_CombatMagicCasterWard {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatInventoryItemMagic_CombatMagicCasterWard(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemMagic_CombatMagicCasterWard
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e6d0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemPotion_CombatMagicCasterArmor {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatInventoryItemPotion_CombatMagicCasterArmor(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemPotion_CombatMagicCasterArmor
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e6f0
namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemPotion_CombatMagicCasterBoundItem {
// A polymorphic object whose deleting destructor occupies vtable slot 0.
struct Something {
    virtual ~Something();
};

// Deletes the carried object when one is present. The first parameter is part of the
// caller's uniform signature and is not used here.
void BSTDerivedCreator_Destroy_CombatInventoryItemPotion_CombatMagicCasterBoundItem(void* a1, Something* a2) {
    if (a2 != 0) {
        delete a2;
    }
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemPotion_CombatMagicCasterBoundItem

// @f4 0x14107e710
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemPotion_CombatMagicCasterChameleon {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatInventoryItemPotion_CombatMagicCasterChameleon(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemPotion_CombatMagicCasterChameleon
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e730
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemPotion_CombatMagicCasterCloak {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatInventoryItemPotion_CombatMagicCasterCloak(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemPotion_CombatMagicCasterCloak
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e750
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemPotion_CombatMagicCasterDisarm {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatInventoryItemPotion_CombatMagicCasterDisarm(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemPotion_CombatMagicCasterDisarm
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e770
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemPotion_CombatMagicCasterInvisibility {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatInventoryItemPotion_CombatMagicCasterInvisibility(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemPotion_CombatMagicCasterInvisibility
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e790
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemPotion_CombatMagicCasterLight {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatInventoryItemPotion_CombatMagicCasterLight(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemPotion_CombatMagicCasterLight
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e7b0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemPotion_CombatMagicCasterOffensive {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatInventoryItemPotion_CombatMagicCasterOffensive(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemPotion_CombatMagicCasterOffensive
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e7d0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemPotion_CombatMagicCasterParalyze {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatInventoryItemPotion_CombatMagicCasterParalyze(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemPotion_CombatMagicCasterParalyze
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e7f0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemPotion_CombatMagicCasterReanimate {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatInventoryItemPotion_CombatMagicCasterReanimate(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemPotion_CombatMagicCasterReanimate
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e810
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemPotion_CombatMagicCasterRestore {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatInventoryItemPotion_CombatMagicCasterRestore(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemPotion_CombatMagicCasterRestore
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e830
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemPotion_CombatMagicCasterScript {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatInventoryItemPotion_CombatMagicCasterScript(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemPotion_CombatMagicCasterScript
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e850
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemPotion_CombatMagicCasterStagger {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatInventoryItemPotion_CombatMagicCasterStagger(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemPotion_CombatMagicCasterStagger
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e870
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemPotion_CombatMagicCasterSummon {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatInventoryItemPotion_CombatMagicCasterSummon(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemPotion_CombatMagicCasterSummon
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e890
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemPotion_CombatMagicCasterTargetEffect {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatInventoryItemPotion_CombatMagicCasterTargetEffect(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemPotion_CombatMagicCasterTargetEffect
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e8b0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemPotion_CombatMagicCasterWard {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatInventoryItemPotion_CombatMagicCasterWard(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemPotion_CombatMagicCasterWard
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e8d0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemScroll_CombatMagicCasterArmor {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatInventoryItemScroll_CombatMagicCasterArmor(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemScroll_CombatMagicCasterArmor
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e8f0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemScroll_CombatMagicCasterBoundItem {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatInventoryItemScroll_CombatMagicCasterBoundItem(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemScroll_CombatMagicCasterBoundItem
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e910
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemScroll_CombatMagicCasterChameleon {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatInventoryItemScroll_CombatMagicCasterChameleon(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemScroll_CombatMagicCasterChameleon
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e930
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemScroll_CombatMagicCasterCloak {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatInventoryItemScroll_CombatMagicCasterCloak(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemScroll_CombatMagicCasterCloak
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e950
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemScroll_CombatMagicCasterDisarm {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatInventoryItemScroll_CombatMagicCasterDisarm(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemScroll_CombatMagicCasterDisarm
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e970
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemScroll_CombatMagicCasterInvisibility {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatInventoryItemScroll_CombatMagicCasterInvisibility(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemScroll_CombatMagicCasterInvisibility
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e990
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemScroll_CombatMagicCasterLight {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatInventoryItemScroll_CombatMagicCasterLight(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemScroll_CombatMagicCasterLight
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e9b0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemScroll_CombatMagicCasterOffensive {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatInventoryItemScroll_CombatMagicCasterOffensive(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemScroll_CombatMagicCasterOffensive
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e9d0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemScroll_CombatMagicCasterParalyze {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatInventoryItemScroll_CombatMagicCasterParalyze(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemScroll_CombatMagicCasterParalyze
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107e9f0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemScroll_CombatMagicCasterReanimate {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatInventoryItemScroll_CombatMagicCasterReanimate(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemScroll_CombatMagicCasterReanimate
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107ea10
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemScroll_CombatMagicCasterRestore {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatInventoryItemScroll_CombatMagicCasterRestore(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemScroll_CombatMagicCasterRestore
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107ea30
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemScroll_CombatMagicCasterScript {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatInventoryItemScroll_CombatMagicCasterScript(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemScroll_CombatMagicCasterScript
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107ea50
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemScroll_CombatMagicCasterStagger {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatInventoryItemScroll_CombatMagicCasterStagger(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemScroll_CombatMagicCasterStagger
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107ea70
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemScroll_CombatMagicCasterSummon {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatInventoryItemScroll_CombatMagicCasterSummon(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemScroll_CombatMagicCasterSummon
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107ea90
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemScroll_CombatMagicCasterTargetEffect {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatInventoryItemScroll_CombatMagicCasterTargetEffect(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemScroll_CombatMagicCasterTargetEffect
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107eab0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemScroll_CombatMagicCasterWard {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatInventoryItemScroll_CombatMagicCasterWard(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemScroll_CombatMagicCasterWard
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107ead0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemStaff_CombatMagicCasterArmor {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatInventoryItemStaff_CombatMagicCasterArmor(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemStaff_CombatMagicCasterArmor
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107eaf0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemStaff_CombatMagicCasterBoundItem {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatInventoryItemStaff_CombatMagicCasterBoundItem(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemStaff_CombatMagicCasterBoundItem
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107eb10
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemStaff_CombatMagicCasterChameleon {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatInventoryItemStaff_CombatMagicCasterChameleon(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemStaff_CombatMagicCasterChameleon
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107eb30
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemStaff_CombatMagicCasterCloak {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatInventoryItemStaff_CombatMagicCasterCloak(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemStaff_CombatMagicCasterCloak
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107eb50
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemStaff_CombatMagicCasterDisarm {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatInventoryItemStaff_CombatMagicCasterDisarm(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemStaff_CombatMagicCasterDisarm
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107eb70
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemStaff_CombatMagicCasterInvisibility {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatInventoryItemStaff_CombatMagicCasterInvisibility(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemStaff_CombatMagicCasterInvisibility
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107eb90
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemStaff_CombatMagicCasterLight {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatInventoryItemStaff_CombatMagicCasterLight(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemStaff_CombatMagicCasterLight
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107ebb0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemStaff_CombatMagicCasterOffensive {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatInventoryItemStaff_CombatMagicCasterOffensive(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemStaff_CombatMagicCasterOffensive
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107ebd0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemStaff_CombatMagicCasterParalyze {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatInventoryItemStaff_CombatMagicCasterParalyze(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemStaff_CombatMagicCasterParalyze
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107ebf0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemStaff_CombatMagicCasterReanimate {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatInventoryItemStaff_CombatMagicCasterReanimate(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemStaff_CombatMagicCasterReanimate
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107ec10
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemStaff_CombatMagicCasterRestore {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatInventoryItemStaff_CombatMagicCasterRestore(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemStaff_CombatMagicCasterRestore
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107ec30
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemStaff_CombatMagicCasterScript {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatInventoryItemStaff_CombatMagicCasterScript(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemStaff_CombatMagicCasterScript
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107ec50
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemStaff_CombatMagicCasterStagger {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatInventoryItemStaff_CombatMagicCasterStagger(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemStaff_CombatMagicCasterStagger
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107ec70
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemStaff_CombatMagicCasterSummon {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatInventoryItemStaff_CombatMagicCasterSummon(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemStaff_CombatMagicCasterSummon
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107ec90
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemStaff_CombatMagicCasterTargetEffect {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatInventoryItemStaff_CombatMagicCasterTargetEffect(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemStaff_CombatMagicCasterTargetEffect
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14107ecb0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemStaff_CombatMagicCasterWard {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatInventoryItemStaff_CombatMagicCasterWard(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItemStaff_CombatMagicCasterWard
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
namespace ns_BSTScatterTableKernel_DestructEntry_uint64 {
struct Self {
    void* f0;
    void* f1;
    void* value;
};

void BSTScatterTableKernel_DestructEntry_uint64(Self* self)
{
    self->value = nullptr;
}
}   // namespace ns_BSTScatterTableKernel_DestructEntry_uint64

// @f4 0x14107eee0
namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemMagic_CombatMagicCasterArmor {
class CombatInventoryItemMagic;

class CombatMagicCasterArmor;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterArmor>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatInventoryItemMagic_CombatMagicCasterArmor(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterArmor>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemMagic_CombatMagicCasterArmor

// @f4 0x14107eef0
namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemMagic_CombatMagicCasterBoundItem {
class CombatInventoryItemMagic;

class CombatMagicCasterBoundItem;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterBoundItem>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatInventoryItemMagic_CombatMagicCasterBoundItem(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterBoundItem>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemMagic_CombatMagicCasterBoundItem

// @f4 0x14107ef00
namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemMagic_CombatMagicCasterChameleon {
class CombatInventoryItemMagic;

class CombatMagicCasterChameleon;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterChameleon>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatInventoryItemMagic_CombatMagicCasterChameleon(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterChameleon>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemMagic_CombatMagicCasterChameleon

// @f4 0x14107ef10
namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemMagic_CombatMagicCasterCloak {
class CombatInventoryItemMagic;

class CombatMagicCasterCloak;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterCloak>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatInventoryItemMagic_CombatMagicCasterCloak(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterCloak>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemMagic_CombatMagicCasterCloak

// @f4 0x14107ef20
namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemMagic_CombatMagicCasterDisarm {
class CombatInventoryItemMagic;

class CombatMagicCasterDisarm;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterDisarm>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatInventoryItemMagic_CombatMagicCasterDisarm(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterDisarm>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemMagic_CombatMagicCasterDisarm

// @f4 0x14107ef30
namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemMagic_CombatMagicCasterInvisibility {
class CombatInventoryItemMagic;

class CombatMagicCasterInvisibility;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterInvisibility>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatInventoryItemMagic_CombatMagicCasterInvisibility(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterInvisibility>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemMagic_CombatMagicCasterInvisibility

// @f4 0x14107ef40
namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemMagic_CombatMagicCasterLight {
class CombatInventoryItemMagic;

class CombatMagicCasterLight;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatInventoryItemMagic_CombatMagicCasterLight(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemMagic_CombatMagicCasterLight

// @f4 0x14107ef50
namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemMagic_CombatMagicCasterOffensive {
class CombatInventoryItemMagic;

class CombatMagicCasterOffensive;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatInventoryItemMagic_CombatMagicCasterOffensive(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemMagic_CombatMagicCasterOffensive

// @f4 0x14107ef60
namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemMagic_CombatMagicCasterParalyze {
class CombatInventoryItemMagic;

class CombatMagicCasterParalyze;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterParalyze>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatInventoryItemMagic_CombatMagicCasterParalyze(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterParalyze>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemMagic_CombatMagicCasterParalyze

// @f4 0x14107ef70
namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemMagic_CombatMagicCasterReanimate {
class CombatInventoryItemMagic;

class CombatMagicCasterReanimate;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatInventoryItemMagic_CombatMagicCasterReanimate(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemMagic_CombatMagicCasterReanimate

// @f4 0x14107ef80
namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemMagic_CombatMagicCasterRestore {
class CombatInventoryItemMagic;

class CombatMagicCasterRestore;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterRestore>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatInventoryItemMagic_CombatMagicCasterRestore(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterRestore>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemMagic_CombatMagicCasterRestore

// @f4 0x14107ef90
namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemMagic_CombatMagicCasterScript {
class CombatInventoryItemMagic;

class CombatMagicCasterScript;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterScript>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatInventoryItemMagic_CombatMagicCasterScript(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterScript>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemMagic_CombatMagicCasterScript

// @f4 0x14107efa0
namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemMagic_CombatMagicCasterStagger {
class CombatInventoryItemMagic;

class CombatMagicCasterStagger;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterStagger>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatInventoryItemMagic_CombatMagicCasterStagger(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterStagger>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemMagic_CombatMagicCasterStagger

// @f4 0x14107efb0
namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemMagic_CombatMagicCasterSummon {
class CombatInventoryItemMagic;

class CombatMagicCasterSummon;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterSummon>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatInventoryItemMagic_CombatMagicCasterSummon(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterSummon>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemMagic_CombatMagicCasterSummon

// @f4 0x14107efc0
namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemMagic_CombatMagicCasterTargetEffect {
class CombatInventoryItemMagic;

class CombatMagicCasterTargetEffect;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatInventoryItemMagic_CombatMagicCasterTargetEffect(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemMagic_CombatMagicCasterTargetEffect

// @f4 0x14107efd0
namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemMagic_CombatMagicCasterWard {
class CombatInventoryItemMagic;

class CombatMagicCasterWard;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterWard>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatInventoryItemMagic_CombatMagicCasterWard(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterWard>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemMagic_CombatMagicCasterWard

// @f4 0x14107efe0
namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemPotion_CombatMagicCasterArmor {
class CombatInventoryItemPotion;

class CombatMagicCasterArmor;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterArmor>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatInventoryItemPotion_CombatMagicCasterArmor(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterArmor>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemPotion_CombatMagicCasterArmor

// @f4 0x14107eff0
namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemPotion_CombatMagicCasterBoundItem {
class CombatInventoryItemPotion;

class CombatMagicCasterBoundItem;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterBoundItem>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatInventoryItemPotion_CombatMagicCasterBoundItem(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterBoundItem>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemPotion_CombatMagicCasterBoundItem

// @f4 0x14107f000
namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemPotion_CombatMagicCasterChameleon {
class CombatInventoryItemPotion;

class CombatMagicCasterChameleon;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterChameleon>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatInventoryItemPotion_CombatMagicCasterChameleon(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterChameleon>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemPotion_CombatMagicCasterChameleon

// @f4 0x14107f010
namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemPotion_CombatMagicCasterCloak {
class CombatInventoryItemPotion;

class CombatMagicCasterCloak;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterCloak>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatInventoryItemPotion_CombatMagicCasterCloak(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterCloak>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemPotion_CombatMagicCasterCloak

// @f4 0x14107f020
namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemPotion_CombatMagicCasterDisarm {
class CombatInventoryItemPotion;

class CombatMagicCasterDisarm;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterDisarm>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatInventoryItemPotion_CombatMagicCasterDisarm(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterDisarm>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemPotion_CombatMagicCasterDisarm

// @f4 0x14107f030
namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemPotion_CombatMagicCasterInvisibility {
class CombatInventoryItemPotion;

class CombatMagicCasterInvisibility;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterInvisibility>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatInventoryItemPotion_CombatMagicCasterInvisibility(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterInvisibility>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemPotion_CombatMagicCasterInvisibility

// @f4 0x14107f040
namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemPotion_CombatMagicCasterLight {
class CombatInventoryItemPotion;

class CombatMagicCasterLight;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterLight>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatInventoryItemPotion_CombatMagicCasterLight(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterLight>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemPotion_CombatMagicCasterLight

// @f4 0x14107f050
namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemPotion_CombatMagicCasterOffensive {
class CombatInventoryItemPotion;

class CombatMagicCasterOffensive;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterOffensive>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatInventoryItemPotion_CombatMagicCasterOffensive(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterOffensive>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemPotion_CombatMagicCasterOffensive

// @f4 0x14107f060
namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemPotion_CombatMagicCasterParalyze {
class CombatInventoryItemPotion;

class CombatMagicCasterParalyze;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterParalyze>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatInventoryItemPotion_CombatMagicCasterParalyze(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterParalyze>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemPotion_CombatMagicCasterParalyze

// @f4 0x14107f070
namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemPotion_CombatMagicCasterReanimate {
class CombatInventoryItemPotion;

class CombatMagicCasterReanimate;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterReanimate>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatInventoryItemPotion_CombatMagicCasterReanimate(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterReanimate>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemPotion_CombatMagicCasterReanimate

// @f4 0x14107f080
namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemPotion_CombatMagicCasterRestore {
class CombatInventoryItemPotion;

class CombatMagicCasterRestore;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterRestore>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatInventoryItemPotion_CombatMagicCasterRestore(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterRestore>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemPotion_CombatMagicCasterRestore

// @f4 0x14107f090
namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemPotion_CombatMagicCasterScript {
class CombatInventoryItemPotion;

class CombatMagicCasterScript;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterScript>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatInventoryItemPotion_CombatMagicCasterScript(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterScript>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemPotion_CombatMagicCasterScript

// @f4 0x14107f0a0
namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemPotion_CombatMagicCasterStagger {
class CombatInventoryItemPotion;

class CombatMagicCasterStagger;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterStagger>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatInventoryItemPotion_CombatMagicCasterStagger(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterStagger>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemPotion_CombatMagicCasterStagger

// @f4 0x14107f0b0
namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemPotion_CombatMagicCasterSummon {
class CombatInventoryItemPotion;

class CombatMagicCasterSummon;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterSummon>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatInventoryItemPotion_CombatMagicCasterSummon(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterSummon>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemPotion_CombatMagicCasterSummon

// @f4 0x14107f0c0
namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemPotion_CombatMagicCasterTargetEffect {
class CombatInventoryItemPotion;

class CombatMagicCasterTargetEffect;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterTargetEffect>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatInventoryItemPotion_CombatMagicCasterTargetEffect(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterTargetEffect>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemPotion_CombatMagicCasterTargetEffect

// @f4 0x14107f0d0
namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemPotion_CombatMagicCasterWard {
class CombatInventoryItemPotion;

class CombatMagicCasterWard;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterWard>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatInventoryItemPotion_CombatMagicCasterWard(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterWard>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemPotion_CombatMagicCasterWard

// @f4 0x14107f0e0
namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemScroll_CombatMagicCasterArmor {
class CombatInventoryItemScroll;

class CombatMagicCasterArmor;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterArmor>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatInventoryItemScroll_CombatMagicCasterArmor(CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterArmor>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemScroll_CombatMagicCasterArmor

// @f4 0x14107f0f0
namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemScroll_CombatMagicCasterBoundItem {
class CombatInventoryItemScroll;

class CombatMagicCasterBoundItem;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterBoundItem>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatInventoryItemScroll_CombatMagicCasterBoundItem(CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterBoundItem>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemScroll_CombatMagicCasterBoundItem

// @f4 0x14107f100
namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemScroll_CombatMagicCasterChameleon {
class CombatInventoryItemScroll;

class CombatMagicCasterChameleon;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterChameleon>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatInventoryItemScroll_CombatMagicCasterChameleon(CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterChameleon>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemScroll_CombatMagicCasterChameleon

// @f4 0x14107f110
namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemScroll_CombatMagicCasterCloak {
class CombatInventoryItemScroll;

class CombatMagicCasterCloak;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterCloak>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatInventoryItemScroll_CombatMagicCasterCloak(CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterCloak>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemScroll_CombatMagicCasterCloak

// @f4 0x14107f120
namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemScroll_CombatMagicCasterDisarm {
class CombatInventoryItemScroll;

class CombatMagicCasterDisarm;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterDisarm>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatInventoryItemScroll_CombatMagicCasterDisarm(CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterDisarm>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemScroll_CombatMagicCasterDisarm

// @f4 0x14107f130
namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemScroll_CombatMagicCasterInvisibility {
class CombatInventoryItemScroll;

class CombatMagicCasterInvisibility;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterInvisibility>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatInventoryItemScroll_CombatMagicCasterInvisibility(CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterInvisibility>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemScroll_CombatMagicCasterInvisibility

// @f4 0x14107f140
namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemScroll_CombatMagicCasterLight {
class CombatInventoryItemScroll;

class CombatMagicCasterLight;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterLight>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatInventoryItemScroll_CombatMagicCasterLight(CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterLight>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemScroll_CombatMagicCasterLight

// @f4 0x14107f150
namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemScroll_CombatMagicCasterOffensive {
class CombatInventoryItemScroll;

class CombatMagicCasterOffensive;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterOffensive>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatInventoryItemScroll_CombatMagicCasterOffensive(CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterOffensive>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemScroll_CombatMagicCasterOffensive

// @f4 0x14107f160
namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemScroll_CombatMagicCasterParalyze {
class CombatInventoryItemScroll;

class CombatMagicCasterParalyze;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatInventoryItemScroll_CombatMagicCasterParalyze(CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemScroll_CombatMagicCasterParalyze

// @f4 0x14107f170
namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemScroll_CombatMagicCasterReanimate {
class CombatInventoryItemScroll;

class CombatMagicCasterReanimate;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterReanimate>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatInventoryItemScroll_CombatMagicCasterReanimate(CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterReanimate>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemScroll_CombatMagicCasterReanimate

// @f4 0x14107f180
namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemScroll_CombatMagicCasterRestore {
class CombatInventoryItemScroll;

class CombatMagicCasterRestore;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterRestore>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatInventoryItemScroll_CombatMagicCasterRestore(CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterRestore>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemScroll_CombatMagicCasterRestore

// @f4 0x14107f190
namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemScroll_CombatMagicCasterScript {
class CombatInventoryItemScroll;

class CombatMagicCasterScript;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterScript>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatInventoryItemScroll_CombatMagicCasterScript(CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterScript>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemScroll_CombatMagicCasterScript

// @f4 0x14107f1a0
namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemScroll_CombatMagicCasterStagger {
class CombatInventoryItemScroll;

class CombatMagicCasterStagger;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterStagger>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatInventoryItemScroll_CombatMagicCasterStagger(CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterStagger>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemScroll_CombatMagicCasterStagger

// @f4 0x14107f1b0
namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemScroll_CombatMagicCasterSummon {
class CombatInventoryItemScroll;

class CombatMagicCasterSummon;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterSummon>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatInventoryItemScroll_CombatMagicCasterSummon(CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterSummon>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemScroll_CombatMagicCasterSummon

// @f4 0x14107f1c0
namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemScroll_CombatMagicCasterTargetEffect {
class CombatInventoryItemScroll;

class CombatMagicCasterTargetEffect;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterTargetEffect>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatInventoryItemScroll_CombatMagicCasterTargetEffect(CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterTargetEffect>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemScroll_CombatMagicCasterTargetEffect

// @f4 0x14107f1d0
namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemScroll_CombatMagicCasterWard {
class CombatInventoryItemScroll;

class CombatMagicCasterWard;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterWard>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatInventoryItemScroll_CombatMagicCasterWard(CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterWard>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemScroll_CombatMagicCasterWard

// @f4 0x14107f1e0
namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemStaff_CombatMagicCasterArmor {
class CombatInventoryItemStaff;

class CombatMagicCasterArmor;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterArmor>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatInventoryItemStaff_CombatMagicCasterArmor(CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterArmor>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemStaff_CombatMagicCasterArmor

// @f4 0x14107f1f0
namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemStaff_CombatMagicCasterBoundItem {
class CombatInventoryItemStaff;

class CombatMagicCasterBoundItem;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterBoundItem>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatInventoryItemStaff_CombatMagicCasterBoundItem(CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterBoundItem>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemStaff_CombatMagicCasterBoundItem

// @f4 0x14107f200
namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemStaff_CombatMagicCasterChameleon {
class CombatInventoryItemStaff;

class CombatMagicCasterChameleon;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterChameleon>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatInventoryItemStaff_CombatMagicCasterChameleon(CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterChameleon>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemStaff_CombatMagicCasterChameleon

// @f4 0x14107f210
namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemStaff_CombatMagicCasterCloak {
class CombatInventoryItemStaff;

class CombatMagicCasterCloak;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterCloak>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatInventoryItemStaff_CombatMagicCasterCloak(CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterCloak>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemStaff_CombatMagicCasterCloak

// @f4 0x14107f220
namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemStaff_CombatMagicCasterDisarm {
class CombatInventoryItemStaff;

class CombatMagicCasterDisarm;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterDisarm>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatInventoryItemStaff_CombatMagicCasterDisarm(CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterDisarm>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemStaff_CombatMagicCasterDisarm

// @f4 0x14107f230
namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemStaff_CombatMagicCasterInvisibility {
class CombatInventoryItemStaff;

class CombatMagicCasterInvisibility;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterInvisibility>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatInventoryItemStaff_CombatMagicCasterInvisibility(CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterInvisibility>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemStaff_CombatMagicCasterInvisibility

// @f4 0x14107f240
namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemStaff_CombatMagicCasterLight {
class CombatInventoryItemStaff;

class CombatMagicCasterLight;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterLight>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatInventoryItemStaff_CombatMagicCasterLight(CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterLight>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemStaff_CombatMagicCasterLight

// @f4 0x14107f250
namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemStaff_CombatMagicCasterOffensive {
class CombatInventoryItemStaff;

class CombatMagicCasterOffensive;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterOffensive>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatInventoryItemStaff_CombatMagicCasterOffensive(CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterOffensive>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemStaff_CombatMagicCasterOffensive

// @f4 0x14107f260
namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemStaff_CombatMagicCasterParalyze {
class CombatInventoryItemStaff;

class CombatMagicCasterParalyze;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterParalyze>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatInventoryItemStaff_CombatMagicCasterParalyze(CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterParalyze>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemStaff_CombatMagicCasterParalyze

// @f4 0x14107f270
namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemStaff_CombatMagicCasterReanimate {
class CombatInventoryItemStaff;

class CombatMagicCasterReanimate;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterReanimate>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatInventoryItemStaff_CombatMagicCasterReanimate(CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterReanimate>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemStaff_CombatMagicCasterReanimate

// @f4 0x14107f280
namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemStaff_CombatMagicCasterRestore {
class CombatInventoryItemStaff;

class CombatMagicCasterRestore;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterRestore>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatInventoryItemStaff_CombatMagicCasterRestore(CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterRestore>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemStaff_CombatMagicCasterRestore

// @f4 0x14107f290
namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemStaff_CombatMagicCasterScript {
class CombatInventoryItemStaff;

class CombatMagicCasterScript;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterScript>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatInventoryItemStaff_CombatMagicCasterScript(CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterScript>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemStaff_CombatMagicCasterScript

// @f4 0x14107f2a0
namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemStaff_CombatMagicCasterStagger {
class CombatInventoryItemStaff;

class CombatMagicCasterStagger;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterStagger>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatInventoryItemStaff_CombatMagicCasterStagger(CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterStagger>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemStaff_CombatMagicCasterStagger

// @f4 0x14107f2b0
namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemStaff_CombatMagicCasterSummon {
class CombatInventoryItemStaff;

class CombatMagicCasterSummon;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterSummon>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatInventoryItemStaff_CombatMagicCasterSummon(CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterSummon>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemStaff_CombatMagicCasterSummon

// @f4 0x14107f2c0
namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemStaff_CombatMagicCasterTargetEffect {
class CombatInventoryItemStaff;

class CombatMagicCasterTargetEffect;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterTargetEffect>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatInventoryItemStaff_CombatMagicCasterTargetEffect(CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterTargetEffect>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemStaff_CombatMagicCasterTargetEffect

// @f4 0x14107f2d0
namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemStaff_CombatMagicCasterWard {
class CombatInventoryItemStaff;

class CombatMagicCasterWard;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 14 of CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterWard>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItemMagicT_Equip_CombatInventoryItemStaff_CombatMagicCasterWard(CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterWard>* object)
{
}
}   // namespace ns_CombatInventoryItemMagicT_Equip_CombatInventoryItemStaff_CombatMagicCasterWard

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
namespace ns_BSTHashMapBase_GetAt_CombatMagicEffectData {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_CombatMagicEffectData(void*);

void BSTHashMapBase_GetAt_CombatMagicEffectData(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_CombatMagicEffectData(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_GetAt_CombatMagicEffectData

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
namespace ns_BSTScatterTableBase_GetAtImpl_CombatMagicEffectData {
void BSCRC32_GenerateCRC_uint64(uint32_t *hash, const void *key, uint32_t unk);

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

bool BSTScatterTableBase_GetAtImpl_CombatMagicEffectData(HashTable *table, const void **key, uint64_t *out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);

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
}   // namespace ns_BSTScatterTableBase_GetAtImpl_CombatMagicEffectData

// @f4 0x14107f410
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemMagic_CombatMagicCasterArmor {
struct Object
{
    uint8_t unknown000[0x40];
    float unknown040;
};

extern float fCombatMagicTacticalDuration_uValue_str;

int CombatInventoryItemMagicT_GetCategory_CombatInventoryItemMagic_CombatMagicCasterArmor(Object* object)
{
    return 4 + (fCombatMagicTacticalDuration_uValue_str > object->unknown040);
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemMagic_CombatMagicCasterArmor

// @f4 0x14107f430
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemMagic_CombatMagicCasterBoundItem {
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

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_CombatInventoryItemMagic_CombatMagicCasterBoundItem(TargetStruct* self)
{
    float val = fCombatMagicTacticalDuration_uValue_str;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemMagic_CombatMagicCasterBoundItem

// @f4 0x14107f450
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemMagic_CombatMagicCasterChameleon {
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

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_CombatInventoryItemMagic_CombatMagicCasterChameleon(TargetStruct* self)
{
    float val = fCombatMagicTacticalDuration_uValue_str;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemMagic_CombatMagicCasterChameleon

// @f4 0x14107f470
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemMagic_CombatMagicCasterCloak {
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

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_CombatInventoryItemMagic_CombatMagicCasterCloak(TargetStruct* self)
{
    float val = fCombatMagicTacticalDuration_uValue_str;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemMagic_CombatMagicCasterCloak

// @f4 0x14107f490
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemMagic_CombatMagicCasterDisarm {
class CombatInventoryItemMagic;
class CombatMagicCasterDisarm;
template <class Item, class Caster> class CombatInventoryItemMagicT;

unsigned int CombatInventoryItemMagicT_GetCategory_CombatInventoryItemMagic_CombatMagicCasterDisarm(const CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterDisarm>*)
{
    return 4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemMagic_CombatMagicCasterDisarm

// @f4 0x14107f4a0
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemMagic_CombatMagicCasterInvisibility {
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

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_CombatInventoryItemMagic_CombatMagicCasterInvisibility(TargetStruct* self)
{
    float val = fCombatMagicTacticalDuration_uValue_str;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemMagic_CombatMagicCasterInvisibility

// @f4 0x14107f4c0
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemMagic_CombatMagicCasterLight {
class CombatInventoryItemMagic;
class CombatMagicCasterLight;
template <class Item, class Caster> class CombatInventoryItemMagicT;

unsigned int CombatInventoryItemMagicT_GetCategory_CombatInventoryItemMagic_CombatMagicCasterLight(const CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight>*)
{
    return 4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemMagic_CombatMagicCasterLight

// @f4 0x14107f4d0
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemMagic_CombatMagicCasterOffensive {
int CombatInventoryItemMagicT_GetCategory_CombatInventoryItemMagic_CombatMagicCasterOffensive()
{
    return 0;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemMagic_CombatMagicCasterOffensive

// @f4 0x14107f4e0
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemMagic_CombatMagicCasterParalyze {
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

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_CombatInventoryItemMagic_CombatMagicCasterParalyze(TargetStruct* self)
{
    float val = fCombatParalyzeTacticalDuration_uValue_str;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemMagic_CombatMagicCasterParalyze

// @f4 0x14107f500
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemMagic_CombatMagicCasterReanimate {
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
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemMagic_CombatMagicCasterReanimate

// @f4 0x14107f540
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemMagic_CombatMagicCasterRestore {
class CombatInventoryItemMagic;
class CombatMagicCasterRestore;
template <class Item, class Caster> class CombatInventoryItemMagicT;

unsigned int CombatInventoryItemMagicT_GetCategory_CombatInventoryItemMagic_CombatMagicCasterRestore(const CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterRestore>*)
{
    return 1;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemMagic_CombatMagicCasterRestore

// @f4 0x14107f570
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemMagic_CombatMagicCasterStagger {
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

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_CombatInventoryItemMagic_CombatMagicCasterStagger(TargetStruct* self)
{
    float val = fCombatMagicTacticalDuration_uValue_str;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemMagic_CombatMagicCasterStagger

// @f4 0x14107f590
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemMagic_CombatMagicCasterSummon {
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

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_CombatInventoryItemMagic_CombatMagicCasterSummon(TargetStruct* self)
{
    float val = fCombatMagicTacticalDuration_uValue_str;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemMagic_CombatMagicCasterSummon

// @f4 0x14107f5e0
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemMagic_CombatMagicCasterWard {
// src: reasoned layout from this function: the inventory item (a float at +0x40)
struct CombatMagicItemView {
    uint8_t unk00[0x38];
    void* unk38;        // 38 (the item's magic data)
    float value;        // 40
};

extern float fCombatMagicBuffDuration_uValue_str;   // the threshold

// src: RTTI (slot 20 of .?AV?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterWard@@@@'s vtable); the function's name is not known. It returns 2, or 3 when the threshold fCombatMagicBuffDuration_uValue_str is above the item's +0x40 value.
uint32_t CombatInventoryItemMagicT_GetCategory_CombatInventoryItemMagic_CombatMagicCasterWard(CombatMagicItemView* item)
{
    return 2 + (fCombatMagicBuffDuration_uValue_str > item->value);
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemMagic_CombatMagicCasterWard

// @f4 0x14107f600
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemPotion_CombatMagicCasterArmor {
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

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_CombatInventoryItemPotion_CombatMagicCasterArmor(TargetStruct* self)
{
    float val = fCombatMagicTacticalDuration_uValue_str;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemPotion_CombatMagicCasterArmor

// @f4 0x14107f620
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemPotion_CombatMagicCasterBoundItem {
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

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_CombatInventoryItemPotion_CombatMagicCasterBoundItem(TargetStruct* self)
{
    float val = fCombatMagicTacticalDuration_uValue_str;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemPotion_CombatMagicCasterBoundItem

// @f4 0x14107f640
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemPotion_CombatMagicCasterChameleon {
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

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_CombatInventoryItemPotion_CombatMagicCasterChameleon(TargetStruct* self)
{
    float val = fCombatMagicTacticalDuration_uValue_str;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemPotion_CombatMagicCasterChameleon

// @f4 0x14107f660
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemPotion_CombatMagicCasterCloak {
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

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_CombatInventoryItemPotion_CombatMagicCasterCloak(TargetStruct* self)
{
    float val = fCombatMagicTacticalDuration_uValue_str;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemPotion_CombatMagicCasterCloak

// @f4 0x14107f680
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemPotion_CombatMagicCasterDisarm {
class CombatInventoryItemPotion;
class CombatMagicCasterDisarm;
template <class Item, class Caster> class CombatInventoryItemMagicT;

unsigned int CombatInventoryItemMagicT_GetCategory_CombatInventoryItemPotion_CombatMagicCasterDisarm(const CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterDisarm>*)
{
    return 4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemPotion_CombatMagicCasterDisarm

// @f4 0x14107f690
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemPotion_CombatMagicCasterInvisibility {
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

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_CombatInventoryItemPotion_CombatMagicCasterInvisibility(TargetStruct* self)
{
    float val = fCombatMagicTacticalDuration_uValue_str;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemPotion_CombatMagicCasterInvisibility

// @f4 0x14107f6b0
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemPotion_CombatMagicCasterLight {
class CombatInventoryItemPotion;
class CombatMagicCasterLight;
template <class Item, class Caster> class CombatInventoryItemMagicT;

unsigned int CombatInventoryItemMagicT_GetCategory_CombatInventoryItemPotion_CombatMagicCasterLight(const CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterLight>*)
{
    return 4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemPotion_CombatMagicCasterLight

// @f4 0x14107f6c0
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemPotion_CombatMagicCasterOffensive {
// Virtual slot 20 of CombatInventoryItemMagicT<CombatInventoryItemPotion,
// CombatMagicCasterOffensive> (RTTI): reports zero.
int CombatInventoryItemMagicT_GetCategory_CombatInventoryItemPotion_CombatMagicCasterOffensive()
{
    return 0;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemPotion_CombatMagicCasterOffensive

// @f4 0x14107f6d0
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemPotion_CombatMagicCasterParalyze {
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

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_CombatInventoryItemPotion_CombatMagicCasterParalyze(TargetStruct* self)
{
    float val = fCombatParalyzeTacticalDuration_uValue_str;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemPotion_CombatMagicCasterParalyze

// @f4 0x14107f6f0
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemPotion_CombatMagicCasterReanimate {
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
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemPotion_CombatMagicCasterReanimate

// @f4 0x14107f730
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemPotion_CombatMagicCasterRestore {
class CombatInventoryItemPotion;
class CombatMagicCasterRestore;
template <class Item, class Caster> class CombatInventoryItemMagicT;

unsigned int CombatInventoryItemMagicT_GetCategory_CombatInventoryItemPotion_CombatMagicCasterRestore(const CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterRestore>*)
{
    return 1;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemPotion_CombatMagicCasterRestore

// @f4 0x14107f760
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemPotion_CombatMagicCasterStagger {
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

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_CombatInventoryItemPotion_CombatMagicCasterStagger(TargetStruct* self)
{
    float val = fCombatMagicTacticalDuration_uValue_str;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemPotion_CombatMagicCasterStagger

// @f4 0x14107f780
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemPotion_CombatMagicCasterSummon {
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

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_CombatInventoryItemPotion_CombatMagicCasterSummon(TargetStruct* self)
{
    float val = fCombatMagicTacticalDuration_uValue_str;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemPotion_CombatMagicCasterSummon

// @f4 0x14107f7d0
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemPotion_CombatMagicCasterWard {
// src: reasoned layout from this function: the inventory item (a float at +0x40)
struct CombatMagicItemView {
    uint8_t unk00[0x38];
    void* unk38;        // 38 (the item's magic data)
    float value;        // 40
};

extern float fCombatMagicBuffDuration_uValue_str;   // the threshold

// src: RTTI (slot 20 of .?AV?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterWard@@@@'s vtable); the function's name is not known. It returns 2, or 3 when the threshold fCombatMagicBuffDuration_uValue_str is above the item's +0x40 value.
uint32_t CombatInventoryItemMagicT_GetCategory_CombatInventoryItemPotion_CombatMagicCasterWard(CombatMagicItemView* item)
{
    return 2 + (fCombatMagicBuffDuration_uValue_str > item->value);
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemPotion_CombatMagicCasterWard

// @f4 0x14107f7f0
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemScroll_CombatMagicCasterArmor {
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

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_CombatInventoryItemScroll_CombatMagicCasterArmor(TargetStruct* self)
{
    float val = fCombatMagicTacticalDuration_uValue_str;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemScroll_CombatMagicCasterArmor

// @f4 0x14107f810
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemScroll_CombatMagicCasterBoundItem {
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

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_CombatInventoryItemScroll_CombatMagicCasterBoundItem(TargetStruct* self)
{
    float val = fCombatMagicTacticalDuration_uValue_str;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemScroll_CombatMagicCasterBoundItem

// @f4 0x14107f830
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemScroll_CombatMagicCasterChameleon {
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

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_CombatInventoryItemScroll_CombatMagicCasterChameleon(TargetStruct* self)
{
    float val = fCombatMagicTacticalDuration_uValue_str;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemScroll_CombatMagicCasterChameleon

// @f4 0x14107f850
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemScroll_CombatMagicCasterCloak {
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

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_CombatInventoryItemScroll_CombatMagicCasterCloak(TargetStruct* self)
{
    float val = fCombatMagicTacticalDuration_uValue_str;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemScroll_CombatMagicCasterCloak

// @f4 0x14107f870
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemScroll_CombatMagicCasterDisarm {
class CombatInventoryItemScroll;
class CombatMagicCasterDisarm;
template <class Item, class Caster> class CombatInventoryItemMagicT;

unsigned int CombatInventoryItemMagicT_GetCategory_CombatInventoryItemScroll_CombatMagicCasterDisarm(const CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterDisarm>*)
{
    return 4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemScroll_CombatMagicCasterDisarm

// @f4 0x14107f880
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemScroll_CombatMagicCasterInvisibility {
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

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_CombatInventoryItemScroll_CombatMagicCasterInvisibility(TargetStruct* self)
{
    float val = fCombatMagicTacticalDuration_uValue_str;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemScroll_CombatMagicCasterInvisibility

// @f4 0x14107f8a0
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemScroll_CombatMagicCasterLight {
class CombatInventoryItemScroll;
class CombatMagicCasterLight;
template <class Item, class Caster> class CombatInventoryItemMagicT;

unsigned int CombatInventoryItemMagicT_GetCategory_CombatInventoryItemScroll_CombatMagicCasterLight(const CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterLight>*)
{
    return 4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemScroll_CombatMagicCasterLight

// @f4 0x14107f8b0
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemScroll_CombatMagicCasterOffensive {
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
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemScroll_CombatMagicCasterOffensive

// @f4 0x14107f8c0
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemScroll_CombatMagicCasterParalyze {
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

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_CombatInventoryItemScroll_CombatMagicCasterParalyze(TargetStruct* self)
{
    float val = fCombatParalyzeTacticalDuration_uValue_str;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemScroll_CombatMagicCasterParalyze

// @f4 0x14107f8e0
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemScroll_CombatMagicCasterReanimate {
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
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemScroll_CombatMagicCasterReanimate

// @f4 0x14107f920
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemScroll_CombatMagicCasterRestore {
// Reports that the object may be used: always true.
unsigned int CombatInventoryItemMagicT_GetCategory_CombatInventoryItemScroll_CombatMagicCasterRestore(const void* object)
{
    (void)object;
    return 1;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemScroll_CombatMagicCasterRestore

// @f4 0x14107f950
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemScroll_CombatMagicCasterStagger {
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

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_CombatInventoryItemScroll_CombatMagicCasterStagger(TargetStruct* self)
{
    float val = fCombatMagicTacticalDuration_uValue_str;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemScroll_CombatMagicCasterStagger

// @f4 0x14107f970
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemScroll_CombatMagicCasterSummon {
struct Sample;

extern float fCombatMagicTacticalDuration_uValue_str;

uint32_t CombatInventoryItemMagicT_GetCategory_CombatInventoryItemScroll_CombatMagicCasterSummon(const Sample* sample)
{
    const size_t valueOffset = 0x40;
    const float value = *reinterpret_cast<const float*>(
        reinterpret_cast<const unsigned char*>(sample) + valueOffset);
    return 4 + (fCombatMagicTacticalDuration_uValue_str > value);
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemScroll_CombatMagicCasterSummon

// @f4 0x14107f9c0
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemScroll_CombatMagicCasterWard {
// src: reasoned layout from this function: the inventory item (a float at +0x40)
struct CombatMagicItemView {
    uint8_t unk00[0x38];
    void* unk38;        // 38 (the item's magic data)
    float value;        // 40
};

extern float fCombatMagicBuffDuration_uValue_str;   // the threshold

// src: RTTI (slot 20 of .?AV?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterWard@@@@'s vtable); the function's name is not known. It returns 2, or 3 when the threshold fCombatMagicBuffDuration_uValue_str is above the item's +0x40 value.
uint32_t CombatInventoryItemMagicT_GetCategory_CombatInventoryItemScroll_CombatMagicCasterWard(CombatMagicItemView* item)
{
    return 2 + (fCombatMagicBuffDuration_uValue_str > item->value);
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemScroll_CombatMagicCasterWard

// @f4 0x14107f9e0
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemStaff_CombatMagicCasterArmor {
// CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterArmor> virtual function slot 20: returns 5
// when the item's value at +40 is below the threshold setting, else 4.  The class is a stand-in for that
// specialisation.  src: RTTI (owner class)

extern const float fCombatMagicTacticalDuration_uValue_str;  // threshold (a game setting's value)

class StaffArmorItem
{
public:
	uint32_t CombatInventoryItemMagicT_GetCategory_CombatInventoryItemStaff_CombatMagicCasterArmor();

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

uint32_t StaffArmorItem::CombatInventoryItemMagicT_GetCategory_CombatInventoryItemStaff_CombatMagicCasterArmor()
{
	return (fCombatMagicTacticalDuration_uValue_str > value) + 4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemStaff_CombatMagicCasterArmor

// @f4 0x14107fa00
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemStaff_CombatMagicCasterBoundItem {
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

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_CombatInventoryItemStaff_CombatMagicCasterBoundItem(TargetStruct* self)
{
    float val = fCombatMagicTacticalDuration_uValue_str;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemStaff_CombatMagicCasterBoundItem

// @f4 0x14107fa20
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemStaff_CombatMagicCasterChameleon {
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

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_CombatInventoryItemStaff_CombatMagicCasterChameleon(TargetStruct* self)
{
    float val = fCombatMagicTacticalDuration_uValue_str;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemStaff_CombatMagicCasterChameleon

// @f4 0x14107fa40
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemStaff_CombatMagicCasterCloak {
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

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_CombatInventoryItemStaff_CombatMagicCasterCloak(TargetStruct* self)
{
    float val = fCombatMagicTacticalDuration_uValue_str;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemStaff_CombatMagicCasterCloak

// @f4 0x14107fa60
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemStaff_CombatMagicCasterDisarm {
// Returns the fixed value 0x4; what the value means is not known yet.
int CombatInventoryItemMagicT_GetCategory_CombatInventoryItemStaff_CombatMagicCasterDisarm()
{
    return 0x4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemStaff_CombatMagicCasterDisarm

// @f4 0x14107fa70
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemStaff_CombatMagicCasterInvisibility {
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

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_CombatInventoryItemStaff_CombatMagicCasterInvisibility(TargetStruct* self)
{
    float val = fCombatMagicTacticalDuration_uValue_str;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemStaff_CombatMagicCasterInvisibility

// @f4 0x14107fa90
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemStaff_CombatMagicCasterLight {
// Returns the fixed value 0x4; what the value means is not known yet.
int CombatInventoryItemMagicT_GetCategory_CombatInventoryItemStaff_CombatMagicCasterLight()
{
    return 0x4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemStaff_CombatMagicCasterLight

// @f4 0x14107faa0
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemStaff_CombatMagicCasterOffensive {
// Slot 20 of CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterOffensive>
// (RTTI): reports no value.
int CombatInventoryItemMagicT_GetCategory_CombatInventoryItemStaff_CombatMagicCasterOffensive()
{
    return 0;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemStaff_CombatMagicCasterOffensive

// @f4 0x14107fab0
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemStaff_CombatMagicCasterParalyze {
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

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_CombatInventoryItemStaff_CombatMagicCasterParalyze(TargetStruct* self)
{
    float val = fCombatParalyzeTacticalDuration_uValue_str;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemStaff_CombatMagicCasterParalyze

// @f4 0x14107fad0
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemStaff_CombatMagicCasterReanimate {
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
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemStaff_CombatMagicCasterReanimate

// @f4 0x14107fb10
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemStaff_CombatMagicCasterRestore {
// Returns the fixed value 0x1; what the value means is not known yet.
int CombatInventoryItemMagicT_GetCategory_CombatInventoryItemStaff_CombatMagicCasterRestore()
{
    return 0x1;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemStaff_CombatMagicCasterRestore

// @f4 0x14107fb40
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemStaff_CombatMagicCasterStagger {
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

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_CombatInventoryItemStaff_CombatMagicCasterStagger(TargetStruct* self)
{
    float val = fCombatMagicTacticalDuration_uValue_str;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemStaff_CombatMagicCasterStagger

// @f4 0x14107fb60
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemStaff_CombatMagicCasterSummon {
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

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_CombatInventoryItemStaff_CombatMagicCasterSummon(TargetStruct* self)
{
    float val = fCombatMagicTacticalDuration_uValue_str;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemStaff_CombatMagicCasterSummon

// @f4 0x14107fbb0
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemStaff_CombatMagicCasterWard {
// src: reasoned layout from this function: the inventory item (a float at +0x40)
struct CombatMagicItemView {
    uint8_t unk00[0x38];
    void* unk38;        // 38 (the item's magic data)
    float value;        // 40
};

extern float fCombatMagicBuffDuration_uValue_str;   // the threshold

// src: RTTI (slot 20 of .?AV?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterWard@@@@'s vtable); the function's name is not known. It returns 2, or 3 when the threshold fCombatMagicBuffDuration_uValue_str is above the item's +0x40 value.
uint32_t CombatInventoryItemMagicT_GetCategory_CombatInventoryItemStaff_CombatMagicCasterWard(CombatMagicItemView* item)
{
    return 2 + (fCombatMagicBuffDuration_uValue_str > item->value);
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemStaff_CombatMagicCasterWard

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
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterArmor {
extern uint32_t CombatInventoryItemMagic_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemMagic_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterArmor_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterArmor_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_CombatInventoryItemMagic_CombatMagicCasterArmor;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemMagic_CombatMagicCasterArmor;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterArmor()
{
    if ((CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemMagic_CombatMagicCasterArmor & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemMagic_CombatMagicCasterArmor |= 1;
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
        CombatInventoryItemMagicT_uiclassType_CombatInventoryItemMagic_CombatMagicCasterArmor = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_CombatInventoryItemMagic_CombatMagicCasterArmor;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterArmor

// @f4 0x14107fcd0
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterBoundItem {
extern uint32_t CombatInventoryItemMagic_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemMagic_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterBoundItem_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterBoundItem_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_CombatInventoryItemMagic_CombatMagicCasterBoundItem;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemMagic_CombatMagicCasterBoundItem;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterBoundItem()
{
    if ((CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemMagic_CombatMagicCasterBoundItem & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemMagic_CombatMagicCasterBoundItem |= 1;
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
        CombatInventoryItemMagicT_uiclassType_CombatInventoryItemMagic_CombatMagicCasterBoundItem = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_CombatInventoryItemMagic_CombatMagicCasterBoundItem;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterBoundItem

// @f4 0x14107fd90
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterChameleon {
extern uint32_t CombatInventoryItemMagic_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemMagic_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterChameleon_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterChameleon_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_CombatInventoryItemMagic_CombatMagicCasterChameleon;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemMagic_CombatMagicCasterChameleon;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterChameleon()
{
    if ((CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemMagic_CombatMagicCasterChameleon & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemMagic_CombatMagicCasterChameleon |= 1;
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
        CombatInventoryItemMagicT_uiclassType_CombatInventoryItemMagic_CombatMagicCasterChameleon = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_CombatInventoryItemMagic_CombatMagicCasterChameleon;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterChameleon

// @f4 0x14107fe50
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterCloak {
extern uint32_t CombatInventoryItemMagic_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemMagic_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterCloak_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterCloak_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_CombatInventoryItemMagic_CombatMagicCasterCloak;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemMagic_CombatMagicCasterCloak;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterCloak()
{
    if ((CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemMagic_CombatMagicCasterCloak & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemMagic_CombatMagicCasterCloak |= 1;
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
        CombatInventoryItemMagicT_uiclassType_CombatInventoryItemMagic_CombatMagicCasterCloak = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_CombatInventoryItemMagic_CombatMagicCasterCloak;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterCloak

// @f4 0x14107ff10
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterDisarm {
extern uint32_t CombatInventoryItemMagic_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemMagic_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterDisarm_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterDisarm_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_CombatInventoryItemMagic_CombatMagicCasterDisarm;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemMagic_CombatMagicCasterDisarm;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterDisarm()
{
    if ((CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemMagic_CombatMagicCasterDisarm & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemMagic_CombatMagicCasterDisarm |= 1;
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
        CombatInventoryItemMagicT_uiclassType_CombatInventoryItemMagic_CombatMagicCasterDisarm = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_CombatInventoryItemMagic_CombatMagicCasterDisarm;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterDisarm

// @f4 0x14107ffd0
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterInvisibility {
extern uint32_t CombatInventoryItemMagic_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemMagic_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterInvisibility_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterInvisibility_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_CombatInventoryItemMagic_CombatMagicCasterInvisibility;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemMagic_CombatMagicCasterInvisibility;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterInvisibility()
{
    if ((CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemMagic_CombatMagicCasterInvisibility & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemMagic_CombatMagicCasterInvisibility |= 1;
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
        CombatInventoryItemMagicT_uiclassType_CombatInventoryItemMagic_CombatMagicCasterInvisibility = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_CombatInventoryItemMagic_CombatMagicCasterInvisibility;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterInvisibility

// @f4 0x141080090
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterLight {

extern uint32_t CombatInventoryItemMagic_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemMagic_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterLight_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterLight_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_CombatInventoryItemMagic_CombatMagicCasterLight;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemMagic_CombatMagicCasterLight;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterLight()
{
    if ((CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemMagic_CombatMagicCasterLight & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemMagic_CombatMagicCasterLight |= 1;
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
        CombatInventoryItemMagicT_uiclassType_CombatInventoryItemMagic_CombatMagicCasterLight = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_CombatInventoryItemMagic_CombatMagicCasterLight;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterLight

// @f4 0x141080150
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterOffensive {
// CombatObjectBase::GenerateClassType  // src: PDB 1.10.155
extern unsigned int CombatObjectBase_GenerateClassType(const char* className);

// Class-type id and init guard of CombatInventoryItemMagic::GetClassType.  // src: PDB 1.10.155
extern unsigned int CombatInventoryItemMagic_GetClassType_uiclassType;
extern unsigned int CombatInventoryItemMagic_GetClassType_local_static_guard;

// Class-type id and init guard of CombatMagicCasterOffensive::GetClassType.  // src: PDB 1.10.155
extern unsigned int CombatMagicCasterOffensive_GetClassType_uiclassType;
extern unsigned int CombatMagicCasterOffensive_GetClassType_local_static_guard;

// Class-type id and init guard of this instantiation.  // src: PDB 1.10.155
extern unsigned int CombatInventoryItemMagicT_uiclassType_CombatInventoryItemMagic_CombatMagicCasterOffensive;
extern unsigned int CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemMagic_CombatMagicCasterOffensive;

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

    if ((CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemMagic_CombatMagicCasterOffensive & 1) == 0)
    {
        CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemMagic_CombatMagicCasterOffensive |= 1;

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
        CombatInventoryItemMagicT_uiclassType_CombatInventoryItemMagic_CombatMagicCasterOffensive = classType;
        return classType;
    }

    return CombatInventoryItemMagicT_uiclassType_CombatInventoryItemMagic_CombatMagicCasterOffensive;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterOffensive

// @f4 0x141080210
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterParalyze {

extern uint32_t CombatInventoryItemMagic_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemMagic_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterParalyze_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterParalyze_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_CombatInventoryItemMagic_CombatMagicCasterParalyze;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemMagic_CombatMagicCasterParalyze;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterParalyze()
{
    if ((CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemMagic_CombatMagicCasterParalyze & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemMagic_CombatMagicCasterParalyze |= 1;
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
        CombatInventoryItemMagicT_uiclassType_CombatInventoryItemMagic_CombatMagicCasterParalyze = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_CombatInventoryItemMagic_CombatMagicCasterParalyze;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterParalyze

// @f4 0x1410802d0
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterReanimate {

extern uint32_t CombatInventoryItemMagic_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemMagic_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterReanimate_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterReanimate_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_CombatInventoryItemMagic_CombatMagicCasterReanimate;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemMagic_CombatMagicCasterReanimate;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterReanimate()
{
    if ((CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemMagic_CombatMagicCasterReanimate & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemMagic_CombatMagicCasterReanimate |= 1;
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
        CombatInventoryItemMagicT_uiclassType_CombatInventoryItemMagic_CombatMagicCasterReanimate = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_CombatInventoryItemMagic_CombatMagicCasterReanimate;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterReanimate

// @f4 0x141080390
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterRestore {

extern uint32_t CombatInventoryItemMagic_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemMagic_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterRestore_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterRestore_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_CombatInventoryItemMagic_CombatMagicCasterRestore;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemMagic_CombatMagicCasterRestore;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterRestore()
{
    if ((CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemMagic_CombatMagicCasterRestore & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemMagic_CombatMagicCasterRestore |= 1;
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
        CombatInventoryItemMagicT_uiclassType_CombatInventoryItemMagic_CombatMagicCasterRestore = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_CombatInventoryItemMagic_CombatMagicCasterRestore;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterRestore

// @f4 0x141080450
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterScript {

extern uint32_t CombatInventoryItemMagic_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemMagic_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterScript_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterScript_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_CombatInventoryItemMagic_CombatMagicCasterScript;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemMagic_CombatMagicCasterScript;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterScript()
{
    if ((CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemMagic_CombatMagicCasterScript & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemMagic_CombatMagicCasterScript |= 1;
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
        CombatInventoryItemMagicT_uiclassType_CombatInventoryItemMagic_CombatMagicCasterScript = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_CombatInventoryItemMagic_CombatMagicCasterScript;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterScript

// @f4 0x141080510
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterStagger {

extern uint32_t CombatInventoryItemMagic_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemMagic_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterStagger_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterStagger_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_CombatInventoryItemMagic_CombatMagicCasterStagger;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemMagic_CombatMagicCasterStagger;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterStagger()
{
    if ((CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemMagic_CombatMagicCasterStagger & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemMagic_CombatMagicCasterStagger |= 1;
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
        CombatInventoryItemMagicT_uiclassType_CombatInventoryItemMagic_CombatMagicCasterStagger = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_CombatInventoryItemMagic_CombatMagicCasterStagger;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterStagger

// @f4 0x1410805d0
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterSummon {

extern uint32_t CombatInventoryItemMagic_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemMagic_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterSummon_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterSummon_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_CombatInventoryItemMagic_CombatMagicCasterSummon;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemMagic_CombatMagicCasterSummon;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterSummon()
{
    if ((CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemMagic_CombatMagicCasterSummon & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemMagic_CombatMagicCasterSummon |= 1;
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
        CombatInventoryItemMagicT_uiclassType_CombatInventoryItemMagic_CombatMagicCasterSummon = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_CombatInventoryItemMagic_CombatMagicCasterSummon;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterSummon

// @f4 0x141080690
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterTargetEffect {

extern uint32_t CombatInventoryItemMagic_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemMagic_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterTargetEffect_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterTargetEffect_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_CombatInventoryItemMagic_CombatMagicCasterTargetEffect;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemMagic_CombatMagicCasterTargetEffect;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterTargetEffect()
{
    if ((CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemMagic_CombatMagicCasterTargetEffect & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemMagic_CombatMagicCasterTargetEffect |= 1;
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
        CombatInventoryItemMagicT_uiclassType_CombatInventoryItemMagic_CombatMagicCasterTargetEffect = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_CombatInventoryItemMagic_CombatMagicCasterTargetEffect;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterTargetEffect

// @f4 0x141080750
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterWard {

extern uint32_t CombatInventoryItemMagic_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemMagic_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterWard_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterWard_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_CombatInventoryItemMagic_CombatMagicCasterWard;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemMagic_CombatMagicCasterWard;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterWard()
{
    if ((CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemMagic_CombatMagicCasterWard & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemMagic_CombatMagicCasterWard |= 1;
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
        CombatInventoryItemMagicT_uiclassType_CombatInventoryItemMagic_CombatMagicCasterWard = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_CombatInventoryItemMagic_CombatMagicCasterWard;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterWard

// @f4 0x141080810
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterArmor {

extern uint32_t CombatInventoryItemPotion_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemPotion_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterArmor_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterArmor_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_CombatInventoryItemPotion_CombatMagicCasterArmor;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemPotion_CombatMagicCasterArmor;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterArmor()
{
    if ((CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemPotion_CombatMagicCasterArmor & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemPotion_CombatMagicCasterArmor |= 1;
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
        CombatInventoryItemMagicT_uiclassType_CombatInventoryItemPotion_CombatMagicCasterArmor = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_CombatInventoryItemPotion_CombatMagicCasterArmor;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterArmor

// @f4 0x1410808d0
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterBoundItem {

extern uint32_t CombatInventoryItemPotion_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemPotion_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterBoundItem_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterBoundItem_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_CombatInventoryItemPotion_CombatMagicCasterBoundItem;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemPotion_CombatMagicCasterBoundItem;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterBoundItem()
{
    if ((CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemPotion_CombatMagicCasterBoundItem & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemPotion_CombatMagicCasterBoundItem |= 1;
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
        CombatInventoryItemMagicT_uiclassType_CombatInventoryItemPotion_CombatMagicCasterBoundItem = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_CombatInventoryItemPotion_CombatMagicCasterBoundItem;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterBoundItem

// @f4 0x141080990
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterChameleon {

extern uint32_t CombatInventoryItemPotion_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemPotion_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterChameleon_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterChameleon_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_CombatInventoryItemPotion_CombatMagicCasterChameleon;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemPotion_CombatMagicCasterChameleon;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterChameleon()
{
    if ((CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemPotion_CombatMagicCasterChameleon & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemPotion_CombatMagicCasterChameleon |= 1;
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
        CombatInventoryItemMagicT_uiclassType_CombatInventoryItemPotion_CombatMagicCasterChameleon = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_CombatInventoryItemPotion_CombatMagicCasterChameleon;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterChameleon

// @f4 0x141080a50
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterCloak {

extern uint32_t CombatInventoryItemPotion_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemPotion_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterCloak_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterCloak_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_CombatInventoryItemPotion_CombatMagicCasterCloak;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemPotion_CombatMagicCasterCloak;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterCloak()
{
    if ((CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemPotion_CombatMagicCasterCloak & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemPotion_CombatMagicCasterCloak |= 1;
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
        CombatInventoryItemMagicT_uiclassType_CombatInventoryItemPotion_CombatMagicCasterCloak = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_CombatInventoryItemPotion_CombatMagicCasterCloak;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterCloak

// @f4 0x141080b10
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterDisarm {

extern uint32_t CombatInventoryItemPotion_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemPotion_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterDisarm_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterDisarm_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_CombatInventoryItemPotion_CombatMagicCasterDisarm;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemPotion_CombatMagicCasterDisarm;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterDisarm()
{
    if ((CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemPotion_CombatMagicCasterDisarm & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemPotion_CombatMagicCasterDisarm |= 1;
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
        CombatInventoryItemMagicT_uiclassType_CombatInventoryItemPotion_CombatMagicCasterDisarm = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_CombatInventoryItemPotion_CombatMagicCasterDisarm;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterDisarm

// @f4 0x141080bd0
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterInvisibility {

extern uint32_t CombatInventoryItemPotion_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemPotion_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterInvisibility_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterInvisibility_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_CombatInventoryItemPotion_CombatMagicCasterInvisibility;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemPotion_CombatMagicCasterInvisibility;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterInvisibility()
{
    if ((CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemPotion_CombatMagicCasterInvisibility & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemPotion_CombatMagicCasterInvisibility |= 1;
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
        CombatInventoryItemMagicT_uiclassType_CombatInventoryItemPotion_CombatMagicCasterInvisibility = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_CombatInventoryItemPotion_CombatMagicCasterInvisibility;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterInvisibility

// @f4 0x141080c90
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterLight {

extern uint32_t CombatInventoryItemPotion_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemPotion_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterLight_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterLight_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_CombatInventoryItemPotion_CombatMagicCasterLight;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemPotion_CombatMagicCasterLight;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterLight()
{
    if ((CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemPotion_CombatMagicCasterLight & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemPotion_CombatMagicCasterLight |= 1;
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
        CombatInventoryItemMagicT_uiclassType_CombatInventoryItemPotion_CombatMagicCasterLight = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_CombatInventoryItemPotion_CombatMagicCasterLight;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterLight

// @f4 0x141080d50
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterOffensive {

extern uint32_t CombatInventoryItemPotion_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemPotion_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterOffensive_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterOffensive_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_CombatInventoryItemPotion_CombatMagicCasterOffensive;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemPotion_CombatMagicCasterOffensive;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterOffensive()
{
    if ((CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemPotion_CombatMagicCasterOffensive & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemPotion_CombatMagicCasterOffensive |= 1;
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
        CombatInventoryItemMagicT_uiclassType_CombatInventoryItemPotion_CombatMagicCasterOffensive = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_CombatInventoryItemPotion_CombatMagicCasterOffensive;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterOffensive

// @f4 0x141080e10
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterParalyze {

extern uint32_t CombatInventoryItemPotion_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemPotion_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterParalyze_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterParalyze_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_CombatInventoryItemPotion_CombatMagicCasterParalyze;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemPotion_CombatMagicCasterParalyze;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterParalyze()
{
    if ((CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemPotion_CombatMagicCasterParalyze & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemPotion_CombatMagicCasterParalyze |= 1;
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
        CombatInventoryItemMagicT_uiclassType_CombatInventoryItemPotion_CombatMagicCasterParalyze = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_CombatInventoryItemPotion_CombatMagicCasterParalyze;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterParalyze

// @f4 0x141080ed0
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterReanimate {

extern uint32_t CombatInventoryItemPotion_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemPotion_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterReanimate_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterReanimate_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_CombatInventoryItemPotion_CombatMagicCasterReanimate;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemPotion_CombatMagicCasterReanimate;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterReanimate()
{
    if ((CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemPotion_CombatMagicCasterReanimate & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemPotion_CombatMagicCasterReanimate |= 1;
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
        CombatInventoryItemMagicT_uiclassType_CombatInventoryItemPotion_CombatMagicCasterReanimate = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_CombatInventoryItemPotion_CombatMagicCasterReanimate;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterReanimate

// @f4 0x141080f90
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterRestore {

extern uint32_t CombatInventoryItemPotion_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemPotion_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterRestore_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterRestore_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_CombatInventoryItemPotion_CombatMagicCasterRestore;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemPotion_CombatMagicCasterRestore;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterRestore()
{
    if ((CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemPotion_CombatMagicCasterRestore & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemPotion_CombatMagicCasterRestore |= 1;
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
        CombatInventoryItemMagicT_uiclassType_CombatInventoryItemPotion_CombatMagicCasterRestore = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_CombatInventoryItemPotion_CombatMagicCasterRestore;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterRestore

// @f4 0x141081050
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterScript {

extern uint32_t CombatInventoryItemPotion_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemPotion_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterScript_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterScript_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_CombatInventoryItemPotion_CombatMagicCasterScript;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemPotion_CombatMagicCasterScript;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterScript()
{
    if ((CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemPotion_CombatMagicCasterScript & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemPotion_CombatMagicCasterScript |= 1;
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
        CombatInventoryItemMagicT_uiclassType_CombatInventoryItemPotion_CombatMagicCasterScript = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_CombatInventoryItemPotion_CombatMagicCasterScript;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterScript

// @f4 0x141081110
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterStagger {

extern uint32_t CombatInventoryItemPotion_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemPotion_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterStagger_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterStagger_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_CombatInventoryItemPotion_CombatMagicCasterStagger;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemPotion_CombatMagicCasterStagger;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterStagger()
{
    if ((CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemPotion_CombatMagicCasterStagger & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemPotion_CombatMagicCasterStagger |= 1;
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
        CombatInventoryItemMagicT_uiclassType_CombatInventoryItemPotion_CombatMagicCasterStagger = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_CombatInventoryItemPotion_CombatMagicCasterStagger;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterStagger

// @f4 0x1410811d0
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterSummon {

extern uint32_t CombatInventoryItemPotion_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemPotion_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterSummon_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterSummon_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_CombatInventoryItemPotion_CombatMagicCasterSummon;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemPotion_CombatMagicCasterSummon;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterSummon()
{
    if ((CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemPotion_CombatMagicCasterSummon & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemPotion_CombatMagicCasterSummon |= 1;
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
        CombatInventoryItemMagicT_uiclassType_CombatInventoryItemPotion_CombatMagicCasterSummon = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_CombatInventoryItemPotion_CombatMagicCasterSummon;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterSummon

// @f4 0x141081290
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterTargetEffect {
extern uint32_t CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemPotion_CombatMagicCasterTargetEffect;
extern uint32_t CombatInventoryItemMagicT_uiclassType_CombatInventoryItemPotion_CombatMagicCasterTargetEffect;
extern uint32_t CombatInventoryItemPotion_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemPotion_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterTargetEffect_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterTargetEffect_GetClassType_uiclassType;

extern uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterTargetEffect()
{
    uint32_t fl = CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemPotion_CombatMagicCasterTargetEffect;
    if ((fl & 1) == 0) {
        fl |= 1;
        CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemPotion_CombatMagicCasterTargetEffect = fl;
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
        CombatInventoryItemMagicT_uiclassType_CombatInventoryItemPotion_CombatMagicCasterTargetEffect = r;
        return r;
    }
    return CombatInventoryItemMagicT_uiclassType_CombatInventoryItemPotion_CombatMagicCasterTargetEffect;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterTargetEffect

// @f4 0x141081350
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterWard {

extern uint32_t CombatInventoryItemPotion_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemPotion_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterWard_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterWard_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_CombatInventoryItemPotion_CombatMagicCasterWard;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemPotion_CombatMagicCasterWard;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterWard()
{
    if ((CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemPotion_CombatMagicCasterWard & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemPotion_CombatMagicCasterWard |= 1;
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
        CombatInventoryItemMagicT_uiclassType_CombatInventoryItemPotion_CombatMagicCasterWard = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_CombatInventoryItemPotion_CombatMagicCasterWard;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterWard

// @f4 0x141081410
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterArmor {
extern uint32_t CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemScroll_CombatMagicCasterArmor, CombatInventoryItemMagicT_uiclassType_CombatInventoryItemScroll_CombatMagicCasterArmor;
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

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterArmor()
{
    if (!(CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemScroll_CombatMagicCasterArmor & 1))
    {
        CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemScroll_CombatMagicCasterArmor |= 1;
        const uint32_t scroll = TypeId("CombatInventoryItemScroll", CombatInventoryItemScroll_GetClassType_local_static_guard, CombatInventoryItemScroll_GetClassType_uiclassType);
        const uint32_t armor = TypeId("CombatMagicCasterArmor", CombatMagicCasterArmor_GetClassType_local_static_guard, CombatMagicCasterArmor_GetClassType_uiclassType);
        const uint32_t magic = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT");
        const uint32_t id = (magic ^ armor) ^ scroll;
        CombatInventoryItemMagicT_uiclassType_CombatInventoryItemScroll_CombatMagicCasterArmor = id;
        return id;
    }
    return CombatInventoryItemMagicT_uiclassType_CombatInventoryItemScroll_CombatMagicCasterArmor;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterArmor

// @f4 0x1410814d0
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterBoundItem {
extern uint32_t CombatInventoryItemScroll_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemScroll_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterBoundItem_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterBoundItem_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_CombatInventoryItemScroll_CombatMagicCasterBoundItem;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemScroll_CombatMagicCasterBoundItem;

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

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterBoundItem()
{
    if (!(CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemScroll_CombatMagicCasterBoundItem & 1))
    {
        CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemScroll_CombatMagicCasterBoundItem |= 1;
        const uint32_t scroll = ScrollClassID();
        const uint32_t boundItem = BoundItemClassID();
        const uint32_t magicItem = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT");
        return CombatInventoryItemMagicT_uiclassType_CombatInventoryItemScroll_CombatMagicCasterBoundItem = (magicItem ^ boundItem) ^ scroll;
    }
    return CombatInventoryItemMagicT_uiclassType_CombatInventoryItemScroll_CombatMagicCasterBoundItem;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterBoundItem

// @f4 0x141081590
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterChameleon {

extern uint32_t CombatInventoryItemScroll_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemScroll_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterChameleon_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterChameleon_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_CombatInventoryItemScroll_CombatMagicCasterChameleon;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemScroll_CombatMagicCasterChameleon;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterChameleon()
{
    if ((CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemScroll_CombatMagicCasterChameleon & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemScroll_CombatMagicCasterChameleon |= 1;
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
        CombatInventoryItemMagicT_uiclassType_CombatInventoryItemScroll_CombatMagicCasterChameleon = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_CombatInventoryItemScroll_CombatMagicCasterChameleon;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterChameleon

// @f4 0x141081650
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterCloak {

extern uint32_t CombatInventoryItemScroll_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemScroll_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterCloak_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterCloak_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_CombatInventoryItemScroll_CombatMagicCasterCloak;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemScroll_CombatMagicCasterCloak;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterCloak()
{
    if ((CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemScroll_CombatMagicCasterCloak & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemScroll_CombatMagicCasterCloak |= 1;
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
        CombatInventoryItemMagicT_uiclassType_CombatInventoryItemScroll_CombatMagicCasterCloak = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_CombatInventoryItemScroll_CombatMagicCasterCloak;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterCloak

// @f4 0x141081710
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterDisarm {

extern uint32_t CombatInventoryItemScroll_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemScroll_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterDisarm_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterDisarm_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_CombatInventoryItemScroll_CombatMagicCasterDisarm;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemScroll_CombatMagicCasterDisarm;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterDisarm()
{
    if ((CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemScroll_CombatMagicCasterDisarm & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemScroll_CombatMagicCasterDisarm |= 1;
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
        CombatInventoryItemMagicT_uiclassType_CombatInventoryItemScroll_CombatMagicCasterDisarm = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_CombatInventoryItemScroll_CombatMagicCasterDisarm;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterDisarm

// @f4 0x1410817d0
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterInvisibility {
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

extern uint32_t CombatInventoryItemScroll_GetClassType_local_static_guard;  // guard bit of the scroll type id
extern uint32_t CombatInventoryItemScroll_GetClassType_uiclassType;  // scroll type id
extern uint32_t CombatMagicCasterInvisibility_GetClassType_local_static_guard;  // guard bit of the invisibility type id
extern uint32_t CombatMagicCasterInvisibility_GetClassType_uiclassType;  // invisibility type id
extern uint32_t CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemScroll_CombatMagicCasterInvisibility;  // guard bit of the combined type id
extern uint32_t CombatInventoryItemMagicT_uiclassType_CombatInventoryItemScroll_CombatMagicCasterInvisibility;  // combined type id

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
uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterInvisibility()
{
    if (!(CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemScroll_CombatMagicCasterInvisibility & 1)) {
        CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemScroll_CombatMagicCasterInvisibility |= 1;
        uint32_t scroll = ScrollTypeID();
        uint32_t invisibility = InvisibilityTypeID();
        CombatInventoryItemMagicT_uiclassType_CombatInventoryItemScroll_CombatMagicCasterInvisibility = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ invisibility ^ scroll;
    }
    return CombatInventoryItemMagicT_uiclassType_CombatInventoryItemScroll_CombatMagicCasterInvisibility;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterInvisibility

// @f4 0x141081890
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterLight {

extern uint32_t CombatInventoryItemScroll_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemScroll_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterLight_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterLight_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_CombatInventoryItemScroll_CombatMagicCasterLight;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemScroll_CombatMagicCasterLight;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterLight()
{
    if ((CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemScroll_CombatMagicCasterLight & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemScroll_CombatMagicCasterLight |= 1;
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
        CombatInventoryItemMagicT_uiclassType_CombatInventoryItemScroll_CombatMagicCasterLight = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_CombatInventoryItemScroll_CombatMagicCasterLight;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterLight

// @f4 0x141081950
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterOffensive {

extern uint32_t CombatInventoryItemScroll_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemScroll_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterOffensive_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterOffensive_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_CombatInventoryItemScroll_CombatMagicCasterOffensive;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemScroll_CombatMagicCasterOffensive;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterOffensive()
{
    if ((CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemScroll_CombatMagicCasterOffensive & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemScroll_CombatMagicCasterOffensive |= 1;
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
        CombatInventoryItemMagicT_uiclassType_CombatInventoryItemScroll_CombatMagicCasterOffensive = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_CombatInventoryItemScroll_CombatMagicCasterOffensive;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterOffensive

// @f4 0x141081a10
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterParalyze {

extern uint32_t CombatInventoryItemScroll_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemScroll_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterParalyze_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterParalyze_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_CombatInventoryItemScroll_CombatMagicCasterParalyze;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemScroll_CombatMagicCasterParalyze;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterParalyze()
{
    if ((CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemScroll_CombatMagicCasterParalyze & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemScroll_CombatMagicCasterParalyze |= 1;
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
        CombatInventoryItemMagicT_uiclassType_CombatInventoryItemScroll_CombatMagicCasterParalyze = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_CombatInventoryItemScroll_CombatMagicCasterParalyze;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterParalyze

// @f4 0x141081ad0
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterReanimate {

extern uint32_t CombatInventoryItemScroll_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemScroll_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterReanimate_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterReanimate_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_CombatInventoryItemScroll_CombatMagicCasterReanimate;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemScroll_CombatMagicCasterReanimate;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterReanimate()
{
    if ((CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemScroll_CombatMagicCasterReanimate & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemScroll_CombatMagicCasterReanimate |= 1;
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
        CombatInventoryItemMagicT_uiclassType_CombatInventoryItemScroll_CombatMagicCasterReanimate = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_CombatInventoryItemScroll_CombatMagicCasterReanimate;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterReanimate

// @f4 0x141081b90
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterRestore {
uint32_t CombatObjectBase_GenerateClassType(const char* name);

extern uint32_t CombatInventoryItemScroll_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemScroll_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterRestore_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterRestore_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemScroll_CombatMagicCasterRestore;
extern uint32_t CombatInventoryItemMagicT_uiclassType_CombatInventoryItemScroll_CombatMagicCasterRestore;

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
uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterRestore()
{
    if (!(CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemScroll_CombatMagicCasterRestore & 1))
    {
        CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemScroll_CombatMagicCasterRestore |= 1;
        uint32_t scroll = ScrollTypeID();
        uint32_t restore = RestoreTypeID();
        CombatInventoryItemMagicT_uiclassType_CombatInventoryItemScroll_CombatMagicCasterRestore = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ restore ^ scroll;
    }
    return CombatInventoryItemMagicT_uiclassType_CombatInventoryItemScroll_CombatMagicCasterRestore;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterRestore

// @f4 0x141081c50
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterScript {

extern uint32_t CombatInventoryItemScroll_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemScroll_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterScript_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterScript_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_CombatInventoryItemScroll_CombatMagicCasterScript;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemScroll_CombatMagicCasterScript;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterScript()
{
    if ((CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemScroll_CombatMagicCasterScript & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemScroll_CombatMagicCasterScript |= 1;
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
        CombatInventoryItemMagicT_uiclassType_CombatInventoryItemScroll_CombatMagicCasterScript = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_CombatInventoryItemScroll_CombatMagicCasterScript;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterScript

// @f4 0x141081d10
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterStagger {
uint32_t CombatObjectBase_GenerateClassType(const char* name);

extern uint32_t CombatInventoryItemScroll_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemScroll_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterStagger_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterStagger_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemScroll_CombatMagicCasterStagger;
extern uint32_t CombatInventoryItemMagicT_uiclassType_CombatInventoryItemScroll_CombatMagicCasterStagger;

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
uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterStagger()
{
    if (!(CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemScroll_CombatMagicCasterStagger & 1))
    {
        CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemScroll_CombatMagicCasterStagger |= 1;
        uint32_t scroll = ScrollTypeID();
        uint32_t stagger = StaggerTypeID();
        CombatInventoryItemMagicT_uiclassType_CombatInventoryItemScroll_CombatMagicCasterStagger = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ stagger ^ scroll;
    }
    return CombatInventoryItemMagicT_uiclassType_CombatInventoryItemScroll_CombatMagicCasterStagger;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterStagger

// @f4 0x141081dd0
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterSummon {

extern uint32_t CombatInventoryItemScroll_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemScroll_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterSummon_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterSummon_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_CombatInventoryItemScroll_CombatMagicCasterSummon;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemScroll_CombatMagicCasterSummon;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterSummon()
{
    if ((CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemScroll_CombatMagicCasterSummon & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemScroll_CombatMagicCasterSummon |= 1;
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
        CombatInventoryItemMagicT_uiclassType_CombatInventoryItemScroll_CombatMagicCasterSummon = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_CombatInventoryItemScroll_CombatMagicCasterSummon;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterSummon

// @f4 0x141081e90
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterTargetEffect {
extern uint32_t CombatInventoryItemMagicT_uiclassType_CombatInventoryItemScroll_CombatMagicCasterTargetEffect;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemScroll_CombatMagicCasterTargetEffect;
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

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterTargetEffect()
{
    if (!(CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemScroll_CombatMagicCasterTargetEffect & 1))
    {
        CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemScroll_CombatMagicCasterTargetEffect |= 1;
        const uint32_t scrollType = GetScrollType();
        const uint32_t targetEffectType = GetTargetEffectType();
        const uint32_t magicItemType = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT");
        return CombatInventoryItemMagicT_uiclassType_CombatInventoryItemScroll_CombatMagicCasterTargetEffect = magicItemType ^ targetEffectType ^ scrollType;
    }
    return CombatInventoryItemMagicT_uiclassType_CombatInventoryItemScroll_CombatMagicCasterTargetEffect;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterTargetEffect

// @f4 0x141081f50
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterWard {
extern unsigned int CombatObjectBase_GenerateClassType(const char* aClassName);  // CombatObjectBase::GenerateClassType  // src: PDB 1.10.155

extern const char str_CombatInventoryItemScroll[];  // "CombatInventoryItemScroll"
extern const char str_CombatMagicCasterWard[];  // "CombatMagicCasterWard"
extern const char str_CombatInventoryItemMagicT[];  // "CombatInventoryItemMagicT"
extern unsigned CombatInventoryItemScroll_GetClassType_uiclassType;
extern unsigned CombatInventoryItemScroll_GetClassType_local_static_guard;
extern unsigned CombatMagicCasterWard_GetClassType_uiclassType;
extern unsigned CombatMagicCasterWard_GetClassType_local_static_guard;
extern unsigned CombatInventoryItemMagicT_uiclassType_CombatInventoryItemScroll_CombatMagicCasterWard;
extern unsigned CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemScroll_CombatMagicCasterWard;

// CombatInventoryItemMagicT<CombatInventoryItemScroll,CombatMagicCasterWard>::GetClassType  // src: PDB 1.10.155
unsigned int CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterWard()
{
    if ((CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemScroll_CombatMagicCasterWard & 1u) == 0)
    {
        CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemScroll_CombatMagicCasterWard |= 1u;

        unsigned int itemType;
        if ((CombatInventoryItemScroll_GetClassType_local_static_guard & 1u) == 0)
        {
            CombatInventoryItemScroll_GetClassType_local_static_guard |= 1u;
            itemType = CombatObjectBase_GenerateClassType(str_CombatInventoryItemScroll);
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
            casterType = CombatObjectBase_GenerateClassType(str_CombatMagicCasterWard);
            CombatMagicCasterWard_GetClassType_uiclassType = casterType;
        }
        else
        {
            casterType = CombatMagicCasterWard_GetClassType_uiclassType;
        }

        unsigned int result = CombatObjectBase_GenerateClassType(str_CombatInventoryItemMagicT) ^ casterType ^ itemType;
        CombatInventoryItemMagicT_uiclassType_CombatInventoryItemScroll_CombatMagicCasterWard = result;
        return result;
    }
    return CombatInventoryItemMagicT_uiclassType_CombatInventoryItemScroll_CombatMagicCasterWard;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterWard

// @f4 0x141082010
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterArmor {
extern uint32_t CombatInventoryItemStaff_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemStaff_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterArmor_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterArmor_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_CombatInventoryItemStaff_CombatMagicCasterArmor;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemStaff_CombatMagicCasterArmor;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterArmor()
{
    if ((CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemStaff_CombatMagicCasterArmor & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemStaff_CombatMagicCasterArmor |= 1;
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
        CombatInventoryItemMagicT_uiclassType_CombatInventoryItemStaff_CombatMagicCasterArmor = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_CombatInventoryItemStaff_CombatMagicCasterArmor;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterArmor

// @f4 0x1410820d0
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterBoundItem {
extern uint32_t CombatInventoryItemStaff_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemStaff_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterBoundItem_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterBoundItem_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_CombatInventoryItemStaff_CombatMagicCasterBoundItem;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemStaff_CombatMagicCasterBoundItem;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterBoundItem()
{
    if ((CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemStaff_CombatMagicCasterBoundItem & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemStaff_CombatMagicCasterBoundItem |= 1;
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
        CombatInventoryItemMagicT_uiclassType_CombatInventoryItemStaff_CombatMagicCasterBoundItem = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_CombatInventoryItemStaff_CombatMagicCasterBoundItem;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterBoundItem

// @f4 0x141082190
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterChameleon {
extern uint32_t CombatInventoryItemStaff_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemStaff_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterChameleon_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterChameleon_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_CombatInventoryItemStaff_CombatMagicCasterChameleon;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemStaff_CombatMagicCasterChameleon;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterChameleon()
{
    if ((CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemStaff_CombatMagicCasterChameleon & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemStaff_CombatMagicCasterChameleon |= 1;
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
        CombatInventoryItemMagicT_uiclassType_CombatInventoryItemStaff_CombatMagicCasterChameleon = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_CombatInventoryItemStaff_CombatMagicCasterChameleon;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterChameleon

// @f4 0x141082250
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterCloak {
extern uint32_t CombatInventoryItemStaff_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemStaff_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterCloak_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterCloak_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_CombatInventoryItemStaff_CombatMagicCasterCloak;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemStaff_CombatMagicCasterCloak;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterCloak()
{
    if ((CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemStaff_CombatMagicCasterCloak & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemStaff_CombatMagicCasterCloak |= 1;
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
        CombatInventoryItemMagicT_uiclassType_CombatInventoryItemStaff_CombatMagicCasterCloak = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_CombatInventoryItemStaff_CombatMagicCasterCloak;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterCloak

// @f4 0x141082310
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterDisarm {
extern uint32_t CombatInventoryItemStaff_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemStaff_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterDisarm_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterDisarm_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_CombatInventoryItemStaff_CombatMagicCasterDisarm;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemStaff_CombatMagicCasterDisarm;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterDisarm()
{
    if ((CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemStaff_CombatMagicCasterDisarm & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemStaff_CombatMagicCasterDisarm |= 1;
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
        CombatInventoryItemMagicT_uiclassType_CombatInventoryItemStaff_CombatMagicCasterDisarm = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_CombatInventoryItemStaff_CombatMagicCasterDisarm;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterDisarm

// @f4 0x1410823d0
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterInvisibility {
extern uint32_t CombatInventoryItemStaff_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemStaff_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterInvisibility_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterInvisibility_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_CombatInventoryItemStaff_CombatMagicCasterInvisibility;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemStaff_CombatMagicCasterInvisibility;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterInvisibility()
{
    if ((CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemStaff_CombatMagicCasterInvisibility & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemStaff_CombatMagicCasterInvisibility |= 1;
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
        CombatInventoryItemMagicT_uiclassType_CombatInventoryItemStaff_CombatMagicCasterInvisibility = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_CombatInventoryItemStaff_CombatMagicCasterInvisibility;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterInvisibility

// @f4 0x141082490
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterLight {
extern uint32_t CombatInventoryItemStaff_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemStaff_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterLight_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterLight_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_CombatInventoryItemStaff_CombatMagicCasterLight;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemStaff_CombatMagicCasterLight;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterLight()
{
    if ((CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemStaff_CombatMagicCasterLight & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemStaff_CombatMagicCasterLight |= 1;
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
        CombatInventoryItemMagicT_uiclassType_CombatInventoryItemStaff_CombatMagicCasterLight = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_CombatInventoryItemStaff_CombatMagicCasterLight;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterLight

// @f4 0x141082550
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterOffensive {
extern uint32_t CombatInventoryItemStaff_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemStaff_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterOffensive_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterOffensive_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_CombatInventoryItemStaff_CombatMagicCasterOffensive;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemStaff_CombatMagicCasterOffensive;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterOffensive()
{
    if ((CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemStaff_CombatMagicCasterOffensive & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemStaff_CombatMagicCasterOffensive |= 1;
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
        CombatInventoryItemMagicT_uiclassType_CombatInventoryItemStaff_CombatMagicCasterOffensive = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_CombatInventoryItemStaff_CombatMagicCasterOffensive;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterOffensive

// @f4 0x141082610
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterParalyze {
extern uint32_t CombatInventoryItemStaff_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemStaff_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterParalyze_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterParalyze_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_CombatInventoryItemStaff_CombatMagicCasterParalyze;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemStaff_CombatMagicCasterParalyze;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterParalyze()
{
    if ((CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemStaff_CombatMagicCasterParalyze & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemStaff_CombatMagicCasterParalyze |= 1;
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
        CombatInventoryItemMagicT_uiclassType_CombatInventoryItemStaff_CombatMagicCasterParalyze = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_CombatInventoryItemStaff_CombatMagicCasterParalyze;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterParalyze

// @f4 0x1410826d0
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterReanimate {
extern uint32_t CombatInventoryItemStaff_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemStaff_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterReanimate_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterReanimate_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_CombatInventoryItemStaff_CombatMagicCasterReanimate;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemStaff_CombatMagicCasterReanimate;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterReanimate()
{
    if ((CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemStaff_CombatMagicCasterReanimate & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemStaff_CombatMagicCasterReanimate |= 1;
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
        CombatInventoryItemMagicT_uiclassType_CombatInventoryItemStaff_CombatMagicCasterReanimate = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_CombatInventoryItemStaff_CombatMagicCasterReanimate;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterReanimate

// @f4 0x141082790
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterRestore {
extern uint32_t CombatInventoryItemStaff_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemStaff_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterRestore_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterRestore_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_CombatInventoryItemStaff_CombatMagicCasterRestore;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemStaff_CombatMagicCasterRestore;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterRestore()
{
    if ((CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemStaff_CombatMagicCasterRestore & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemStaff_CombatMagicCasterRestore |= 1;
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
        CombatInventoryItemMagicT_uiclassType_CombatInventoryItemStaff_CombatMagicCasterRestore = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_CombatInventoryItemStaff_CombatMagicCasterRestore;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterRestore

// @f4 0x141082850
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterScript {
extern uint32_t CombatInventoryItemStaff_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemStaff_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterScript_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterScript_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_CombatInventoryItemStaff_CombatMagicCasterScript;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemStaff_CombatMagicCasterScript;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterScript()
{
    if ((CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemStaff_CombatMagicCasterScript & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemStaff_CombatMagicCasterScript |= 1;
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
        CombatInventoryItemMagicT_uiclassType_CombatInventoryItemStaff_CombatMagicCasterScript = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_CombatInventoryItemStaff_CombatMagicCasterScript;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterScript

// @f4 0x141082910
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterStagger {
extern uint32_t CombatInventoryItemStaff_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemStaff_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterStagger_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterStagger_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_CombatInventoryItemStaff_CombatMagicCasterStagger;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemStaff_CombatMagicCasterStagger;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterStagger()
{
    if ((CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemStaff_CombatMagicCasterStagger & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemStaff_CombatMagicCasterStagger |= 1;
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
        CombatInventoryItemMagicT_uiclassType_CombatInventoryItemStaff_CombatMagicCasterStagger = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_CombatInventoryItemStaff_CombatMagicCasterStagger;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterStagger

// @f4 0x1410829d0
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterSummon {
extern uint32_t CombatInventoryItemStaff_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemStaff_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterSummon_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterSummon_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_CombatInventoryItemStaff_CombatMagicCasterSummon;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemStaff_CombatMagicCasterSummon;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterSummon()
{
    if ((CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemStaff_CombatMagicCasterSummon & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemStaff_CombatMagicCasterSummon |= 1;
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
        CombatInventoryItemMagicT_uiclassType_CombatInventoryItemStaff_CombatMagicCasterSummon = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_CombatInventoryItemStaff_CombatMagicCasterSummon;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterSummon

// @f4 0x141082a90
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterTargetEffect {
extern uint32_t CombatInventoryItemStaff_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemStaff_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterTargetEffect_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterTargetEffect_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_CombatInventoryItemStaff_CombatMagicCasterTargetEffect;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemStaff_CombatMagicCasterTargetEffect;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterTargetEffect()
{
    if ((CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemStaff_CombatMagicCasterTargetEffect & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemStaff_CombatMagicCasterTargetEffect |= 1;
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
        CombatInventoryItemMagicT_uiclassType_CombatInventoryItemStaff_CombatMagicCasterTargetEffect = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_CombatInventoryItemStaff_CombatMagicCasterTargetEffect;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterTargetEffect

// @f4 0x141082b50
namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterWard {
extern uint32_t CombatInventoryItemStaff_GetClassType_uiclassType;
extern uint32_t CombatInventoryItemStaff_GetClassType_local_static_guard;
extern uint32_t CombatMagicCasterWard_GetClassType_uiclassType;
extern uint32_t CombatMagicCasterWard_GetClassType_local_static_guard;
extern uint32_t CombatInventoryItemMagicT_uiclassType_CombatInventoryItemStaff_CombatMagicCasterWard;
extern uint32_t CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemStaff_CombatMagicCasterWard;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterWard()
{
    if ((CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemStaff_CombatMagicCasterWard & 1) == 0) {
        CombatInventoryItemMagicT_local_static_guard_CombatInventoryItemStaff_CombatMagicCasterWard |= 1;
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
        CombatInventoryItemMagicT_uiclassType_CombatInventoryItemStaff_CombatMagicCasterWard = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return CombatInventoryItemMagicT_uiclassType_CombatInventoryItemStaff_CombatMagicCasterWard;
}
}   // namespace ns_CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterWard

// @f4 0x141082c10
namespace ns_CombatInventoryItemMagic_GetClassType {
extern uint32_t CombatInventoryItemMagic_GetClassType_local_static_guard, CombatInventoryItemMagic_GetClassType_uiclassType;
extern const char str_CombatInventoryItemMagic[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatInventoryItemMagic; caches the registered type ID.
uint32_t CombatInventoryItemMagic_GetClassType() {
    if (!(CombatInventoryItemMagic_GetClassType_local_static_guard & 1)) {
        CombatInventoryItemMagic_GetClassType_local_static_guard |= 1;
        return CombatInventoryItemMagic_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatInventoryItemMagic);
    }
    return CombatInventoryItemMagic_GetClassType_uiclassType;
}
}   // namespace ns_CombatInventoryItemMagic_GetClassType

// @f4 0x141082c50
namespace ns_CombatInventoryItemPotion_GetClassType {
extern uint32_t CombatInventoryItemPotion_GetClassType_local_static_guard, CombatInventoryItemPotion_GetClassType_uiclassType;
extern const char str_CombatInventoryItemPotion[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatInventoryItemPotion; caches the registered type ID.
uint32_t CombatInventoryItemPotion_GetClassType() {
    if (!(CombatInventoryItemPotion_GetClassType_local_static_guard & 1)) {
        CombatInventoryItemPotion_GetClassType_local_static_guard |= 1;
        return CombatInventoryItemPotion_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatInventoryItemPotion);
    }
    return CombatInventoryItemPotion_GetClassType_uiclassType;
}
}   // namespace ns_CombatInventoryItemPotion_GetClassType

// @f4 0x141082c90
namespace ns_CombatInventoryItemScroll_GetClassType {
extern uint32_t CombatInventoryItemScroll_GetClassType_local_static_guard, CombatInventoryItemScroll_GetClassType_uiclassType;
extern const char str_CombatInventoryItemScroll[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatInventoryItemScroll; caches the registered type ID.
uint32_t CombatInventoryItemScroll_GetClassType() {
    if (!(CombatInventoryItemScroll_GetClassType_local_static_guard & 1)) {
        CombatInventoryItemScroll_GetClassType_local_static_guard |= 1;
        return CombatInventoryItemScroll_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatInventoryItemScroll);
    }
    return CombatInventoryItemScroll_GetClassType_uiclassType;
}
}   // namespace ns_CombatInventoryItemScroll_GetClassType

// @f4 0x141082cd0
namespace ns_CombatInventoryItemStaff_GetClassType {
extern uint32_t CombatInventoryItemStaff_GetClassType_local_static_guard, CombatInventoryItemStaff_GetClassType_uiclassType;
extern const char str_CombatInventoryItemStaff[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatInventoryItemStaff; caches the registered type ID.
uint32_t CombatInventoryItemStaff_GetClassType() {
    if (!(CombatInventoryItemStaff_GetClassType_local_static_guard & 1)) {
        CombatInventoryItemStaff_GetClassType_local_static_guard |= 1;
        return CombatInventoryItemStaff_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatInventoryItemStaff);
    }
    return CombatInventoryItemStaff_GetClassType_uiclassType;
}
}   // namespace ns_CombatInventoryItemStaff_GetClassType

// @f4 0x141082d10
namespace ns_CombatMagicCasterArmor_GetClassType {
extern uint32_t CombatMagicCasterArmor_GetClassType_local_static_guard, CombatMagicCasterArmor_GetClassType_uiclassType;
extern const char str_CombatMagicCasterArmor[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMagicCasterArmor; caches the registered type ID.
uint32_t CombatMagicCasterArmor_GetClassType() {
    if (!(CombatMagicCasterArmor_GetClassType_local_static_guard & 1)) {
        CombatMagicCasterArmor_GetClassType_local_static_guard |= 1;
        return CombatMagicCasterArmor_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatMagicCasterArmor);
    }
    return CombatMagicCasterArmor_GetClassType_uiclassType;
}
}   // namespace ns_CombatMagicCasterArmor_GetClassType

// @f4 0x141082d50
namespace ns_CombatMagicCasterBoundItem_GetClassType {
extern uint32_t CombatMagicCasterBoundItem_GetClassType_local_static_guard, CombatMagicCasterBoundItem_GetClassType_uiclassType;
extern const char str_CombatMagicCasterBoundItem[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMagicCasterBoundItem; caches the registered type ID.
uint32_t CombatMagicCasterBoundItem_GetClassType() {
    if (!(CombatMagicCasterBoundItem_GetClassType_local_static_guard & 1)) {
        CombatMagicCasterBoundItem_GetClassType_local_static_guard |= 1;
        return CombatMagicCasterBoundItem_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatMagicCasterBoundItem);
    }
    return CombatMagicCasterBoundItem_GetClassType_uiclassType;
}
}   // namespace ns_CombatMagicCasterBoundItem_GetClassType

// @f4 0x141082d90
namespace ns_CombatMagicCasterChameleon_GetClassType {
extern uint32_t CombatMagicCasterChameleon_GetClassType_local_static_guard, CombatMagicCasterChameleon_GetClassType_uiclassType;
extern const char str_CombatMagicCasterChameleon[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMagicCasterChameleon; caches the registered type ID.
uint32_t CombatMagicCasterChameleon_GetClassType() {
    if (!(CombatMagicCasterChameleon_GetClassType_local_static_guard & 1)) {
        CombatMagicCasterChameleon_GetClassType_local_static_guard |= 1;
        return CombatMagicCasterChameleon_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatMagicCasterChameleon);
    }
    return CombatMagicCasterChameleon_GetClassType_uiclassType;
}
}   // namespace ns_CombatMagicCasterChameleon_GetClassType

// @f4 0x141082dd0
namespace ns_CombatMagicCasterCloak_GetClassType {
extern uint32_t CombatMagicCasterCloak_GetClassType_local_static_guard, CombatMagicCasterCloak_GetClassType_uiclassType;
extern const char str_CombatMagicCasterCloak[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMagicCasterCloak; caches the registered type ID.
uint32_t CombatMagicCasterCloak_GetClassType() {
    if (!(CombatMagicCasterCloak_GetClassType_local_static_guard & 1)) {
        CombatMagicCasterCloak_GetClassType_local_static_guard |= 1;
        return CombatMagicCasterCloak_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatMagicCasterCloak);
    }
    return CombatMagicCasterCloak_GetClassType_uiclassType;
}
}   // namespace ns_CombatMagicCasterCloak_GetClassType

// @f4 0x141082e10
namespace ns_CombatMagicCasterDisarm_GetClassType {
extern uint32_t CombatMagicCasterDisarm_GetClassType_local_static_guard, CombatMagicCasterDisarm_GetClassType_uiclassType;
extern const char str_CombatMagicCasterDisarm[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMagicCasterDisarm; caches the registered type ID.
uint32_t CombatMagicCasterDisarm_GetClassType() {
    if (!(CombatMagicCasterDisarm_GetClassType_local_static_guard & 1)) {
        CombatMagicCasterDisarm_GetClassType_local_static_guard |= 1;
        return CombatMagicCasterDisarm_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatMagicCasterDisarm);
    }
    return CombatMagicCasterDisarm_GetClassType_uiclassType;
}
}   // namespace ns_CombatMagicCasterDisarm_GetClassType

// @f4 0x141082e50
namespace ns_CombatMagicCasterInvisibility_GetClassType {
extern uint32_t CombatMagicCasterInvisibility_GetClassType_local_static_guard, CombatMagicCasterInvisibility_GetClassType_uiclassType;
extern const char str_CombatMagicCasterInvisibility[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMagicCasterInvisibility; caches the registered type ID.
uint32_t CombatMagicCasterInvisibility_GetClassType() {
    if (!(CombatMagicCasterInvisibility_GetClassType_local_static_guard & 1)) {
        CombatMagicCasterInvisibility_GetClassType_local_static_guard |= 1;
        return CombatMagicCasterInvisibility_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatMagicCasterInvisibility);
    }
    return CombatMagicCasterInvisibility_GetClassType_uiclassType;
}
}   // namespace ns_CombatMagicCasterInvisibility_GetClassType

// @f4 0x141082e90
namespace ns_CombatMagicCasterLight_GetClassType {
extern uint32_t CombatMagicCasterLight_GetClassType_local_static_guard, CombatMagicCasterLight_GetClassType_uiclassType;
extern const char str_CombatMagicCasterLight[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMagicCasterLight; caches the registered type ID.
uint32_t CombatMagicCasterLight_GetClassType() {
    if (!(CombatMagicCasterLight_GetClassType_local_static_guard & 1)) {
        CombatMagicCasterLight_GetClassType_local_static_guard |= 1;
        return CombatMagicCasterLight_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatMagicCasterLight);
    }
    return CombatMagicCasterLight_GetClassType_uiclassType;
}
}   // namespace ns_CombatMagicCasterLight_GetClassType

// @f4 0x141082ed0
namespace ns_CombatMagicCasterOffensive_GetClassType {
extern uint32_t CombatMagicCasterOffensive_GetClassType_local_static_guard, CombatMagicCasterOffensive_GetClassType_uiclassType;
extern const char str_CombatMagicCasterOffensive[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMagicCasterOffensive; caches the registered type ID.
uint32_t CombatMagicCasterOffensive_GetClassType() {
    if (!(CombatMagicCasterOffensive_GetClassType_local_static_guard & 1)) {
        CombatMagicCasterOffensive_GetClassType_local_static_guard |= 1;
        return CombatMagicCasterOffensive_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatMagicCasterOffensive);
    }
    return CombatMagicCasterOffensive_GetClassType_uiclassType;
}
}   // namespace ns_CombatMagicCasterOffensive_GetClassType

// @f4 0x141082f10
namespace ns_CombatMagicCasterParalyze_GetClassType {
extern uint32_t CombatMagicCasterParalyze_GetClassType_local_static_guard, CombatMagicCasterParalyze_GetClassType_uiclassType;
extern const char str_CombatMagicCasterParalyze[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMagicCasterParalyze; caches the registered type ID.
uint32_t CombatMagicCasterParalyze_GetClassType() {
    if (!(CombatMagicCasterParalyze_GetClassType_local_static_guard & 1)) {
        CombatMagicCasterParalyze_GetClassType_local_static_guard |= 1;
        return CombatMagicCasterParalyze_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatMagicCasterParalyze);
    }
    return CombatMagicCasterParalyze_GetClassType_uiclassType;
}
}   // namespace ns_CombatMagicCasterParalyze_GetClassType

// @f4 0x141082f50
namespace ns_CombatMagicCasterReanimate_GetClassType {
extern uint32_t CombatMagicCasterReanimate_GetClassType_local_static_guard, CombatMagicCasterReanimate_GetClassType_uiclassType;
extern const char str_CombatMagicCasterReanimate[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMagicCasterReanimate; caches the registered type ID.
uint32_t CombatMagicCasterReanimate_GetClassType() {
    if (!(CombatMagicCasterReanimate_GetClassType_local_static_guard & 1)) {
        CombatMagicCasterReanimate_GetClassType_local_static_guard |= 1;
        return CombatMagicCasterReanimate_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatMagicCasterReanimate);
    }
    return CombatMagicCasterReanimate_GetClassType_uiclassType;
}
}   // namespace ns_CombatMagicCasterReanimate_GetClassType

// @f4 0x141082f90
namespace ns_CombatMagicCasterRestore_GetClassType {
extern uint32_t CombatMagicCasterRestore_GetClassType_local_static_guard, CombatMagicCasterRestore_GetClassType_uiclassType;
extern const char str_CombatMagicCasterRestore[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMagicCasterRestore; caches the registered type ID.
uint32_t CombatMagicCasterRestore_GetClassType() {
    if (!(CombatMagicCasterRestore_GetClassType_local_static_guard & 1)) {
        CombatMagicCasterRestore_GetClassType_local_static_guard |= 1;
        return CombatMagicCasterRestore_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatMagicCasterRestore);
    }
    return CombatMagicCasterRestore_GetClassType_uiclassType;
}
}   // namespace ns_CombatMagicCasterRestore_GetClassType

// @f4 0x141082fd0
namespace ns_CombatMagicCasterScript_GetClassType {
extern uint32_t CombatMagicCasterScript_GetClassType_local_static_guard, CombatMagicCasterScript_GetClassType_uiclassType;
extern const char str_CombatMagicCasterScript[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMagicCasterScript; caches the registered type ID.
uint32_t CombatMagicCasterScript_GetClassType() {
    if (!(CombatMagicCasterScript_GetClassType_local_static_guard & 1)) {
        CombatMagicCasterScript_GetClassType_local_static_guard |= 1;
        return CombatMagicCasterScript_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatMagicCasterScript);
    }
    return CombatMagicCasterScript_GetClassType_uiclassType;
}
}   // namespace ns_CombatMagicCasterScript_GetClassType

// @f4 0x141083010
namespace ns_CombatMagicCasterStagger_GetClassType {
extern uint32_t CombatMagicCasterStagger_GetClassType_local_static_guard, CombatMagicCasterStagger_GetClassType_uiclassType;
extern const char str_CombatMagicCasterStagger[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMagicCasterStagger; caches the registered type ID.
uint32_t CombatMagicCasterStagger_GetClassType() {
    if (!(CombatMagicCasterStagger_GetClassType_local_static_guard & 1)) {
        CombatMagicCasterStagger_GetClassType_local_static_guard |= 1;
        return CombatMagicCasterStagger_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatMagicCasterStagger);
    }
    return CombatMagicCasterStagger_GetClassType_uiclassType;
}
}   // namespace ns_CombatMagicCasterStagger_GetClassType

// @f4 0x141083050
namespace ns_CombatMagicCasterSummon_GetClassType {
extern uint32_t CombatMagicCasterSummon_GetClassType_local_static_guard, CombatMagicCasterSummon_GetClassType_uiclassType;
extern const char str_CombatMagicCasterSummon[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMagicCasterSummon; caches the registered type ID.
uint32_t CombatMagicCasterSummon_GetClassType() {
    if (!(CombatMagicCasterSummon_GetClassType_local_static_guard & 1)) {
        CombatMagicCasterSummon_GetClassType_local_static_guard |= 1;
        return CombatMagicCasterSummon_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatMagicCasterSummon);
    }
    return CombatMagicCasterSummon_GetClassType_uiclassType;
}
}   // namespace ns_CombatMagicCasterSummon_GetClassType

// @f4 0x141083090
namespace ns_CombatMagicCasterTargetEffect_GetClassType {
extern uint32_t CombatMagicCasterTargetEffect_GetClassType_local_static_guard, CombatMagicCasterTargetEffect_GetClassType_uiclassType;
extern const char str_CombatMagicCasterTargetEffect[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMagicCasterTargetEffect; caches the registered type ID.
uint32_t CombatMagicCasterTargetEffect_GetClassType() {
    if (!(CombatMagicCasterTargetEffect_GetClassType_local_static_guard & 1)) {
        CombatMagicCasterTargetEffect_GetClassType_local_static_guard |= 1;
        return CombatMagicCasterTargetEffect_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatMagicCasterTargetEffect);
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
void BSTScatterTableBase_GetAtImpl_CombatMagicEffectData(Member* member, void* const* item);

void CombatMagicEffectDataManager_GetEffectData(Owner* owner, void* item)
{
    BSTScatterTableBase_GetAtImpl_CombatMagicEffectData(&owner->member, &item);
}
}   // namespace ns_CombatMagicEffectDataManager_GetEffectData

// @f4 0x141083130
namespace ns_BSTScatterTableKernel_GetNewEntry_CombatMagicEffectData {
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_CombatMagicEffectData

// @f4 0x141083190
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemMagic_CombatMagicCasterArmor {
void CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterArmor();

void CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemMagic_CombatMagicCasterArmor(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterArmor();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemMagic_CombatMagicCasterArmor

// @f4 0x1410831a0
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemMagic_CombatMagicCasterBoundItem {
void CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterBoundItem();

void CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemMagic_CombatMagicCasterBoundItem(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterBoundItem();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemMagic_CombatMagicCasterBoundItem

// @f4 0x1410831b0
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemMagic_CombatMagicCasterChameleon {
void CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterChameleon();

void CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemMagic_CombatMagicCasterChameleon(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterChameleon();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemMagic_CombatMagicCasterChameleon

// @f4 0x1410831c0
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemMagic_CombatMagicCasterCloak {
void CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterCloak();

void CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemMagic_CombatMagicCasterCloak(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterCloak();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemMagic_CombatMagicCasterCloak

// @f4 0x1410831d0
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemMagic_CombatMagicCasterDisarm {
void CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterDisarm();

void CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemMagic_CombatMagicCasterDisarm(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterDisarm();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemMagic_CombatMagicCasterDisarm

// @f4 0x1410831e0
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemMagic_CombatMagicCasterInvisibility {
void CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterInvisibility();

void CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemMagic_CombatMagicCasterInvisibility(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterInvisibility();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemMagic_CombatMagicCasterInvisibility

// @f4 0x1410831f0
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemMagic_CombatMagicCasterLight {
void CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterLight();

void CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemMagic_CombatMagicCasterLight(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterLight();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemMagic_CombatMagicCasterLight

// @f4 0x141083200
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemMagic_CombatMagicCasterOffensive {
void CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterOffensive();

void CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemMagic_CombatMagicCasterOffensive(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterOffensive();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemMagic_CombatMagicCasterOffensive

// @f4 0x141083210
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemMagic_CombatMagicCasterParalyze {
void CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterParalyze();

void CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemMagic_CombatMagicCasterParalyze(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterParalyze();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemMagic_CombatMagicCasterParalyze

// @f4 0x141083220
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemMagic_CombatMagicCasterReanimate {
void CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterReanimate();

void CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemMagic_CombatMagicCasterReanimate(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterReanimate();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemMagic_CombatMagicCasterReanimate

// @f4 0x141083230
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemMagic_CombatMagicCasterRestore {
void CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterRestore();

void CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemMagic_CombatMagicCasterRestore(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterRestore();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemMagic_CombatMagicCasterRestore

// @f4 0x141083240
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemMagic_CombatMagicCasterScript {
void CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterScript();

void CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemMagic_CombatMagicCasterScript(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterScript();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemMagic_CombatMagicCasterScript

// @f4 0x141083250
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemMagic_CombatMagicCasterStagger {
void CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterStagger();

void CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemMagic_CombatMagicCasterStagger(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterStagger();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemMagic_CombatMagicCasterStagger

// @f4 0x141083260
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemMagic_CombatMagicCasterSummon {
void CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterSummon();

void CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemMagic_CombatMagicCasterSummon(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterSummon();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemMagic_CombatMagicCasterSummon

// @f4 0x141083270
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemMagic_CombatMagicCasterTargetEffect {
void CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterTargetEffect();

void CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemMagic_CombatMagicCasterTargetEffect(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterTargetEffect();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemMagic_CombatMagicCasterTargetEffect

// @f4 0x141083280
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemMagic_CombatMagicCasterWard {
void CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterWard();

void CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemMagic_CombatMagicCasterWard(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatInventoryItemMagic_CombatMagicCasterWard();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemMagic_CombatMagicCasterWard

// @f4 0x141083290
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemPotion_CombatMagicCasterArmor {
void CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterArmor();

void CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemPotion_CombatMagicCasterArmor(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterArmor();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemPotion_CombatMagicCasterArmor

// @f4 0x1410832a0
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemPotion_CombatMagicCasterBoundItem {
void CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterBoundItem();

void CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemPotion_CombatMagicCasterBoundItem(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterBoundItem();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemPotion_CombatMagicCasterBoundItem

// @f4 0x1410832b0
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemPotion_CombatMagicCasterChameleon {
void CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterChameleon();

void CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemPotion_CombatMagicCasterChameleon(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterChameleon();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemPotion_CombatMagicCasterChameleon

// @f4 0x1410832c0
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemPotion_CombatMagicCasterCloak {
void CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterCloak();

void CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemPotion_CombatMagicCasterCloak(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterCloak();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemPotion_CombatMagicCasterCloak

// @f4 0x1410832d0
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemPotion_CombatMagicCasterDisarm {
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
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemPotion_CombatMagicCasterDisarm

// @f4 0x1410832e0
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemPotion_CombatMagicCasterInvisibility {
void CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterInvisibility();

void CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemPotion_CombatMagicCasterInvisibility(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterInvisibility();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemPotion_CombatMagicCasterInvisibility

// @f4 0x1410832f0
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemPotion_CombatMagicCasterLight {
void CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterLight();

void CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemPotion_CombatMagicCasterLight(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterLight();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemPotion_CombatMagicCasterLight

// @f4 0x141083300
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemPotion_CombatMagicCasterOffensive {
void CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterOffensive();

void CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemPotion_CombatMagicCasterOffensive(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterOffensive();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemPotion_CombatMagicCasterOffensive

// @f4 0x141083310
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemPotion_CombatMagicCasterParalyze {
void CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterParalyze();

void CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemPotion_CombatMagicCasterParalyze(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterParalyze();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemPotion_CombatMagicCasterParalyze

// @f4 0x141083320
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemPotion_CombatMagicCasterReanimate {
void CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterReanimate();

void CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemPotion_CombatMagicCasterReanimate(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterReanimate();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemPotion_CombatMagicCasterReanimate

// @f4 0x141083330
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemPotion_CombatMagicCasterRestore {
void CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterRestore();

void CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemPotion_CombatMagicCasterRestore(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterRestore();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemPotion_CombatMagicCasterRestore

// @f4 0x141083340
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemPotion_CombatMagicCasterScript {
void CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterScript();

void CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemPotion_CombatMagicCasterScript(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterScript();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemPotion_CombatMagicCasterScript

// @f4 0x141083350
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemPotion_CombatMagicCasterStagger {
void CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterStagger();

void CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemPotion_CombatMagicCasterStagger(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterStagger();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemPotion_CombatMagicCasterStagger

// @f4 0x141083360
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemPotion_CombatMagicCasterSummon {
void CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterSummon();

void CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemPotion_CombatMagicCasterSummon(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterSummon();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemPotion_CombatMagicCasterSummon

// @f4 0x141083370
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemPotion_CombatMagicCasterTargetEffect {
void CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterTargetEffect();

void CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemPotion_CombatMagicCasterTargetEffect(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatInventoryItemPotion_CombatMagicCasterTargetEffect();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemPotion_CombatMagicCasterTargetEffect

// @f4 0x141083380
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemPotion_CombatMagicCasterWard {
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
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemPotion_CombatMagicCasterWard

// @f4 0x141083390
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemScroll_CombatMagicCasterArmor {
void CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterArmor();

void CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemScroll_CombatMagicCasterArmor(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterArmor();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemScroll_CombatMagicCasterArmor

// @f4 0x1410833a0
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemScroll_CombatMagicCasterBoundItem {
void CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterBoundItem();

void CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemScroll_CombatMagicCasterBoundItem(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterBoundItem();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemScroll_CombatMagicCasterBoundItem

// @f4 0x1410833b0
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemScroll_CombatMagicCasterChameleon {
void CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterChameleon();

void CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemScroll_CombatMagicCasterChameleon(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterChameleon();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemScroll_CombatMagicCasterChameleon

// @f4 0x1410833c0
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemScroll_CombatMagicCasterCloak {
void CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterCloak();

void CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemScroll_CombatMagicCasterCloak(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterCloak();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemScroll_CombatMagicCasterCloak

// @f4 0x1410833d0
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemScroll_CombatMagicCasterDisarm {
void CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterDisarm();

void CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemScroll_CombatMagicCasterDisarm(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterDisarm();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemScroll_CombatMagicCasterDisarm

// @f4 0x1410833e0
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemScroll_CombatMagicCasterInvisibility {
void CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterInvisibility();

void CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemScroll_CombatMagicCasterInvisibility(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterInvisibility();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemScroll_CombatMagicCasterInvisibility

// @f4 0x1410833f0
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemScroll_CombatMagicCasterLight {
void CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterLight();

void CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemScroll_CombatMagicCasterLight(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterLight();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemScroll_CombatMagicCasterLight

// @f4 0x141083400
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemScroll_CombatMagicCasterOffensive {
void CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterOffensive();

void CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemScroll_CombatMagicCasterOffensive(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterOffensive();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemScroll_CombatMagicCasterOffensive

// @f4 0x141083410
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemScroll_CombatMagicCasterParalyze {
void CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterParalyze();

void CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemScroll_CombatMagicCasterParalyze(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterParalyze();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemScroll_CombatMagicCasterParalyze

// @f4 0x141083420
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemScroll_CombatMagicCasterReanimate {
void CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterReanimate();

void CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemScroll_CombatMagicCasterReanimate(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterReanimate();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemScroll_CombatMagicCasterReanimate

// @f4 0x141083430
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemScroll_CombatMagicCasterRestore {
void CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterRestore();

void CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemScroll_CombatMagicCasterRestore(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterRestore();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemScroll_CombatMagicCasterRestore

// @f4 0x141083440
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemScroll_CombatMagicCasterScript {
void CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterScript();

void CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemScroll_CombatMagicCasterScript(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterScript();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemScroll_CombatMagicCasterScript

// @f4 0x141083450
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemScroll_CombatMagicCasterStagger {
void CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterStagger();

void CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemScroll_CombatMagicCasterStagger(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterStagger();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemScroll_CombatMagicCasterStagger

// @f4 0x141083460
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemScroll_CombatMagicCasterSummon {
void CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterSummon();

void CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemScroll_CombatMagicCasterSummon(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterSummon();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemScroll_CombatMagicCasterSummon

// @f4 0x141083470
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemScroll_CombatMagicCasterTargetEffect {
extern "C" unsigned int CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterTargetEffect();
// src: PC_PDB_2019 0x141083470
unsigned int CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemScroll_CombatMagicCasterTargetEffect() { return CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterTargetEffect(); }
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemScroll_CombatMagicCasterTargetEffect

// @f4 0x141083480
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemScroll_CombatMagicCasterWard {
void CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterWard();

void CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemScroll_CombatMagicCasterWard(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatInventoryItemScroll_CombatMagicCasterWard();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemScroll_CombatMagicCasterWard

// @f4 0x141083490
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemStaff_CombatMagicCasterArmor {
void CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterArmor();

void CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemStaff_CombatMagicCasterArmor(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterArmor();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemStaff_CombatMagicCasterArmor

// @f4 0x1410834a0
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemStaff_CombatMagicCasterBoundItem {
void CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterBoundItem();

void CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemStaff_CombatMagicCasterBoundItem(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterBoundItem();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemStaff_CombatMagicCasterBoundItem

// @f4 0x1410834b0
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemStaff_CombatMagicCasterChameleon {
void CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterChameleon();

void CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemStaff_CombatMagicCasterChameleon(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterChameleon();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemStaff_CombatMagicCasterChameleon

// @f4 0x1410834c0
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemStaff_CombatMagicCasterCloak {
void CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterCloak();

void CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemStaff_CombatMagicCasterCloak(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterCloak();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemStaff_CombatMagicCasterCloak

// @f4 0x1410834d0
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemStaff_CombatMagicCasterDisarm {
void CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterDisarm();

void CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemStaff_CombatMagicCasterDisarm(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterDisarm();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemStaff_CombatMagicCasterDisarm

// @f4 0x1410834e0
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemStaff_CombatMagicCasterInvisibility {
void CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterInvisibility();

void CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemStaff_CombatMagicCasterInvisibility(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterInvisibility();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemStaff_CombatMagicCasterInvisibility

// @f4 0x1410834f0
namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemStaff_CombatMagicCasterLight {
void CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterLight();

void CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemStaff_CombatMagicCasterLight(void)
{
    CombatInventoryItemMagicT_GetClassType_CombatInventoryItemStaff_CombatMagicCasterLight();
    return;
}
}   // namespace ns_CombatInventoryItemMagicT_GetObjectType_CombatInventoryItemStaff_CombatMagicCasterLight
