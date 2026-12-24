// Functions of game/ai/camera/DialogueCameraState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "NiPoint3.h"
#include <stdint.h>

// @f4 0x140838f30
namespace ns_lambda_3917b636_operator_call_DialogueCameraState {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_4;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_3917b636_operator_call_DialogueCameraState(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_lambda_3917b636_operator_call_DialogueCameraState

// @f4 0x140838f80
namespace ns_lambda_4b841932_operator_call_DialogueCameraState {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_DialogueCameraState(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_DialogueCameraState

// @f4 0x140838fd0
namespace ns_DialogueCameraState_ctor {
extern uint8_t DialogueCameraState_vftable;
extern uint8_t bDialgoueCameraPlayShootCameras_uValue_str;
extern float NiPoint3_ZERO_2;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
uint8_t ThirdPersonState_ctor(uint8_t *, uint8_t *, uint32_t);

uint8_t * DialogueCameraState_ctor(uint8_t *self,uint8_t *a1,uint32_t a2)
{
    uint8_t DVar1;

    ThirdPersonState_ctor((uint8_t *)self,a1,a2);
    *(uint8_t ***)self = (uint8_t **)(&DialogueCameraState_vftable);
    *(uint64_t *)(self + 0x138) = 0;
    *(uint64_t *)(self + 0x140) = 0;
    *(uint64_t *)(self + 0x148) = 0;
    *(uint64_t *)(self + 0x170) = 0;
    *(uint64_t *)(self + 0x178) = 0;
    *(uint64_t *)(self + 0x180) = 0;
    *(uint64_t *)(self + 0x188) = 0;
    *(uint64_t *)(self + 400) = 0;
    *(uint64_t *)(self + 0x198) = 0;
    *(uint64_t *)(self + 0x1a0) = 0;
    *(uint64_t *)(self + 0x1a8) = 0;
    *(uint64_t *)(self + 0x1b0) = 0;
    *(uint64_t *)(self + 0x1b8) = 0;
    *(uint64_t *)(self + 0x1c0) = 0;
    *(uint64_t *)(self + 0x1c8) = 0;
    *(uint64_t *)(self + 0x1d0) = 0;
    *(uint32_t *)(self + 0x1d8) = 0;
    *(uint64_t *)(self + 0x1e0) = 0;
    *(uint64_t *)(self + 0x1ec) = 0;
    *(float *)(self + 500) = NiPoint3_ZERO_2;
    *(float *)(self + 0x1f8) = NiPoint3_ZERO_y;
    *(float *)(self + 0x1fc) = NiPoint3_ZERO_z;
    *(float *)(self + 0x200) = NiPoint3_ZERO_2;
    *(float *)(self + 0x204) = NiPoint3_ZERO_y;
    *(float *)(self + 0x208) = NiPoint3_ZERO_z;
    *(float *)(self + 0x20c) = NiPoint3_ZERO_2;
    *(float *)(self + 0x210) = NiPoint3_ZERO_y;
    *(float *)(self + 0x214) = NiPoint3_ZERO_z;
    self[0x218] = (uint8_t)0x0;
    DVar1 = bDialgoueCameraPlayShootCameras_uValue_str;
    *(uint32_t *)(self + 0x21a) = 0x10000;
    self[0x219] = DVar1;
    return self;
}
}   // namespace ns_DialogueCameraState_ctor

// @f4 0x14083d060
namespace ns_lambda_18948491_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool lambda_18948491_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_18948491_operator_call

// @f4 0x14083d080
namespace ns_lambda_18948491_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_18948491_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, item);
    return true;
}
}   // namespace ns_lambda_18948491_helper_func_cdecl

// @f4 0x14083d0d0
namespace ns_lambda_6ba8fdd5_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_6ba8fdd5_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_6ba8fdd5_operator_call

// @f4 0x14083d120
namespace ns_lambda_6ba8fdd5_helper_func_cdecl {
// lambda_6ba8fdd5_helper_func_cdecl: visitor body. Queues the visited object with the manager when its state bits
// (28-30) say state 1 or 2. Returns true to keep visiting.

struct StatefulObject
{
    unsigned char pad00[0xc];
    volatile unsigned int stateFlags;
};

struct ObjectQueue
{
    void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(StatefulObject* a_object);
};

struct ObjectManager
{
    unsigned char pad000[0x100];
    ObjectQueue queue;
};

extern ObjectManager* BSTSingletonSDMBase_pinstanceS;

inline void QueueIfPending(StatefulObject* a_object, ObjectManager* a_manager)
{
    unsigned int state = a_object->stateFlags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        a_manager->queue.BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(a_object);
        state = a_object->stateFlags;
    }
}

bool lambda_6ba8fdd5_helper_func_cdecl(StatefulObject** a_object)
{
    QueueIfPending(*a_object, BSTSingletonSDMBase_pinstanceS);
    return true;
}
}   // namespace ns_lambda_6ba8fdd5_helper_func_cdecl

// @f4 0x14083d1e0
namespace ns_lambda_aa89d414_operator_call {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_aa89d414_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, slot);
    return 1;
}
}   // namespace ns_lambda_aa89d414_operator_call

// @f4 0x14083d220
namespace ns_lambda_ff38ce62_operator_call {
class VisitedItem;

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item its holder points at to the handler and
// asks for the next.
uint32_t lambda_ff38ce62_operator_call(VisitedItem* const* const& holder)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*holder);
    return 1;
}
}   // namespace ns_lambda_ff38ce62_operator_call

// @f4 0x14083d260
namespace ns_lambda_85c25bac_operator_call {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_85c25bac_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, slot);
    return 1;
}
}   // namespace ns_lambda_85c25bac_operator_call

// @f4 0x14083d2a0
namespace ns_ThirdPersonState_dtor {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void* ThirdPersonState_vftable;
extern "C" void* BSInputEventUser_vftable;

struct RefCounted {
    void** vtable;
    volatile long refCount;
};

struct ThirdPersonState {
    void* vtable;
    uint8_t unk08[0xC0];
    void* unkC8;
    uint8_t unkD0[0x10];
    RefCounted* unkE0;
};

extern "C" void ThirdPersonState_dtor(ThirdPersonState* self)
{
    self->vtable = &ThirdPersonState_vftable;
    RefCounted* ref = self->unkE0;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            reinterpret_cast<void(*)(RefCounted*)>(ref->vtable[1])(ref);
        }
    }
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 0xC8);
    self->vtable = &BSInputEventUser_vftable;
}
}   // namespace ns_ThirdPersonState_dtor

// @f4 0x14083d2f0
namespace ns_BSPointerHandleSmartPointer_operator_assign_NiPointer_TESObjectREFR {
class Counted
{
public:
    virtual void v0();
    virtual void Destroy();
    volatile long refCount;     // 0x08
};

struct Target
{
    char pad00[0x20];
    Counted counted;  // 0x20
};

struct Ref
{
    Ref* BSPointerHandleSmartPointer_operator_assign_NiPointer_TESObjectREFR(Ref* source);

    Target* ptr;
};

Ref* Ref::BSPointerHandleSmartPointer_operator_assign_NiPointer_TESObjectREFR(Ref* source)
{
    Target* newObj = source->ptr;
    Target* old = ptr;
    if (old != newObj)
    {
        if (newObj)
            _InterlockedIncrement(&newObj->counted.refCount);
        ptr = newObj;
        if (old)
        {
            Counted* c = &old->counted;
            if (((_InterlockedExchangeAdd(&c->refCount, -1) - 1) & 0x3ff) == 0)
                c->Destroy();
        }
    }
    return this;
}
}   // namespace ns_BSPointerHandleSmartPointer_operator_assign_NiPointer_TESObjectREFR

// @f4 0x14083d340
namespace ns_DialogueCameraState_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void DialogueCameraState_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* DialogueCameraState_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    DialogueCameraState_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_DialogueCameraState_scalar_deleting_dtor

// @f4 0x14083d3a0
namespace ns_ThirdPersonState_scalar_deleting_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0xc0];
    unsigned char mc8; // +0xc8
    uint8_t padc9[0x17];
    Object2* me0; // +0xe0
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1(int);
    int m8; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSInputEventUser_vftable[];
extern unsigned char ThirdPersonState_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);

void* ThirdPersonState_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = ThirdPersonState_vftable;
    if (apArg1->me0 != 0)
    {
        Object2* value = apArg1->me0;
        if (_InterlockedDecrement((long*)&apArg1->me0->m8) == 0)
        {
            value->vf1(apArg2);
        }
    }
    BSFixedString_dtor(&apArg1->mc8);
    apArg1->m0 = BSInputEventUser_vftable;
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_ThirdPersonState_scalar_deleting_dtor

// @f4 0x14083d480
namespace ns_UserEvents_QBack {
extern int UserEvents_QBack_local_static_guard;
extern unsigned char UserEvents_QBack_BackStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QBack_BackStr();

void* UserEvents_QBack()
{
    if ((UserEvents_QBack_local_static_guard & 1) == 0)
    {
        UserEvents_QBack_local_static_guard = UserEvents_QBack_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QBack_BackStr, "Back");
        atexit_atonexit(atexit_UserEvents_QBack_BackStr);
    }
    return UserEvents_QBack_BackStr;
}
}   // namespace ns_UserEvents_QBack

// @f4 0x14083d4f0
namespace ns_UserEvents_QForward {
extern int UserEvents_QForward_local_static_guard;
extern unsigned char UserEvents_QForward_ForwardStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QForward_ForwardStr();

void* UserEvents_QForward()
{
    if ((UserEvents_QForward_local_static_guard & 1) == 0)
    {
        UserEvents_QForward_local_static_guard = UserEvents_QForward_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QForward_ForwardStr, "Forward");
        atexit_atonexit(atexit_UserEvents_QForward_ForwardStr);
    }
    return UserEvents_QForward_ForwardStr;
}
}   // namespace ns_UserEvents_QForward

// @f4 0x14083d5a0
namespace ns_UserEvents_QLook {
struct FixedString
{
    const char* text;
};

extern FixedString UserEvents_QLook_LookStr;
extern uint32_t UserEvents_QLook_local_static_guard;

void BSFixedString_ctor_char(FixedString* string, const char* text);
int atexit_atonexit(void (*cleanup)());
void atexit_UserEvents_QLook_LookStr();

const FixedString* UserEvents_QLook()
{
    if ((UserEvents_QLook_local_static_guard & 1) == 0)
    {
        UserEvents_QLook_local_static_guard |= 1;
        BSFixedString_ctor_char(&UserEvents_QLook_LookStr, "Look");
        atexit_atonexit(atexit_UserEvents_QLook_LookStr);
    }
    return &UserEvents_QLook_LookStr;
}
}   // namespace ns_UserEvents_QLook

// @f4 0x14083d630
namespace ns_UserEvents_QMove {
extern int UserEvents_QMove_local_static_guard;
extern unsigned char UserEvents_QMove_MoveStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QMove_MoveStr();

void* UserEvents_QMove()
{
    if ((UserEvents_QMove_local_static_guard & 1) == 0)
    {
        UserEvents_QMove_local_static_guard = UserEvents_QMove_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QMove_MoveStr, "Move");
        atexit_atonexit(atexit_UserEvents_QMove_MoveStr);
    }
    return UserEvents_QMove_MoveStr;
}
}   // namespace ns_UserEvents_QMove

// @f4 0x14083d6b0
namespace ns_UserEvents_QStrafeLeft {
extern int UserEvents_QStrafeLeft_local_static_guard;
extern unsigned char UserEvents_QStrafeLeft_StrafeLeftStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QStrafeLeft_StrafeLeftStr();

void* UserEvents_QStrafeLeft()
{
    if ((UserEvents_QStrafeLeft_local_static_guard & 1) == 0)
    {
        UserEvents_QStrafeLeft_local_static_guard = UserEvents_QStrafeLeft_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QStrafeLeft_StrafeLeftStr, "StrafeLeft");
        atexit_atonexit(atexit_UserEvents_QStrafeLeft_StrafeLeftStr);
    }
    return UserEvents_QStrafeLeft_StrafeLeftStr;
}
}   // namespace ns_UserEvents_QStrafeLeft

// @f4 0x14083d710
namespace ns_UserEvents_QStrafeRight {
extern int UserEvents_QStrafeRight_local_static_guard;
extern unsigned char UserEvents_QStrafeRight_StrafeRightStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QStrafeRight_StrafeRightStr();

void* UserEvents_QStrafeRight()
{
    if ((UserEvents_QStrafeRight_local_static_guard & 1) == 0)
    {
        UserEvents_QStrafeRight_local_static_guard = UserEvents_QStrafeRight_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QStrafeRight_StrafeRightStr, "StrafeRight");
        atexit_atonexit(atexit_UserEvents_QStrafeRight_StrafeRightStr);
    }
    return UserEvents_QStrafeRight_StrafeRightStr;
}
}   // namespace ns_UserEvents_QStrafeRight

// @f4 0x14083d780
namespace ns_UserEvents_QTogglePOV {
extern int UserEvents_QTogglePOV_local_static_guard;
extern unsigned char UserEvents_QTogglePOV_TogglePOVStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QTogglePOV_TogglePOVStr();

void* UserEvents_QTogglePOV()
{
    if ((UserEvents_QTogglePOV_local_static_guard & 1) == 0)
    {
        UserEvents_QTogglePOV_local_static_guard = UserEvents_QTogglePOV_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QTogglePOV_TogglePOVStr, "TogglePOV");
        atexit_atonexit(atexit_UserEvents_QTogglePOV_TogglePOVStr);
    }
    return UserEvents_QTogglePOV_TogglePOVStr;
}
}   // namespace ns_UserEvents_QTogglePOV
