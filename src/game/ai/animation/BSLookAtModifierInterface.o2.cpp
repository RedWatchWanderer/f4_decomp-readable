// Functions of game/ai/animation/BSLookAtModifierInterface in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <windows.h>

// @f4 0x140834840
namespace ns_lambda_3917b636_operator_call_BSLookAtModifierInterface {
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
bool lambda_3917b636_operator_call_BSLookAtModifierInterface(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_lambda_3917b636_operator_call_BSLookAtModifierInterface

// @f4 0x140834890
namespace ns_lambda_4b841932_operator_call_BSLookAtModifierInterface {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_BSLookAtModifierInterface(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_4b841932_operator_call_BSLookAtModifierInterface

// @f4 0x1408348e0
namespace ns_BSLookAtModifierInterface_ctor {
extern "C" void BSILookAtModifierSingleton_ctor(void* self);
extern "C" void* BSLookAtModifierInterface_vftable;
extern "C" void* BSTSingletonSDMBase_pinstanceS_109;

struct BSLookAtModifierInterface {
    void* vtable;
    uint64_t unk08;
};

extern "C" BSLookAtModifierInterface* BSLookAtModifierInterface_ctor(BSLookAtModifierInterface* self)
{
    BSILookAtModifierSingleton_ctor(self);
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 8;
    if (p != nullptr) {
        BSTSingletonSDMBase_pinstanceS_109 = p - 8;
    } else {
        BSTSingletonSDMBase_pinstanceS_109 = nullptr;
    }
    self->vtable = &BSLookAtModifierInterface_vftable;
    return self;
}
}   // namespace ns_BSLookAtModifierInterface_ctor

// @f4 0x140834960
namespace ns_BSLookAtModifierInterface_GetTargetInfoImpl {
extern "C" bool Actor_GetLookAt(void* self);
extern "C" float* Actor_GetLookAtLocation(void* self);

struct Cls_b {
    void* unk00;
    void* unk08;
};

struct Cls_c {
    uint8_t unk00[0x1a];
    uint8_t unk1a;
    uint8_t unk1b[0x300 - 0x1b];
    void* unk300;
    uint8_t unk308[0x380 - 0x308];
    void* unk380;
};

extern "C" void BSLookAtModifierInterface_GetTargetInfoImpl(Cls_c* self, Cls_b* b, uint8_t* outFlag, float* outVec)
{
    *outFlag = 0;
    void* rax = b->unk08;
    if (rax == nullptr) {
        rax = b->unk00;
        rax = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0x80);
        if (rax == nullptr) {
            return;
        }
    }
    void* rbx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0x30);
    if (rbx == nullptr) {
        return;
    }
    rbx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) + 0x380);
    if (rbx == nullptr) {
        return;
    }
    Cls_c* c = static_cast<Cls_c*>(rbx);
    if (c->unk1a != 0x41) {
        return;
    }
    if (c->unk300 == nullptr) {
        return;
    }
    bool r = Actor_GetLookAt(c);
    *outFlag = r;
    float* v = Actor_GetLookAtLocation(c);
    float x = v[0];
    float y = v[1];
    float z = v[2];
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(outVec) + 0xc) = 0;
    outVec[0] = x;
    outVec[1] = y;
    outVec[2] = z;
}
}   // namespace ns_BSLookAtModifierInterface_GetTargetInfoImpl

// @f4 0x140834a10
namespace ns_BSLookAtModifierInterface_TransformTargetLocationToCharacterWorldSpaceImpl {
void BGSAnimationSystemUtils_TransformTargetLocationToCharacterWorldSpaceHelper(void*, void*, void*);

void BSLookAtModifierInterface_TransformTargetLocationToCharacterWorldSpaceImpl(void* apArg1, void* apArg2, void* apArg3)
{
    BGSAnimationSystemUtils_TransformTargetLocationToCharacterWorldSpaceHelper(apArg2, apArg3, apArg3);
}
}   // namespace ns_BSLookAtModifierInterface_TransformTargetLocationToCharacterWorldSpaceImpl

// @f4 0x140834a30
namespace ns_lambda_4fe12740_ctor {
// src: reasoned name. A 32-bit handle or value wrapper.
struct Handle32 {
    Handle32& lambda_4fe12740_ctor(const Handle32& other);

    uint32_t value;  // 00
};

// Copies the other's value (one instance of the wrapper's assignment).
Handle32& Handle32::lambda_4fe12740_ctor(const Handle32& other)
{
    value = other.value;
    return *this;
}
}   // namespace ns_lambda_4fe12740_ctor

// @f4 0x140834a40
namespace ns_lambda_4fe12740_operator_call {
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

extern RegistryHost* BSTSingletonSDMBase_pinstanceS;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_4fe12740_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(BSTSingletonSDMBase_pinstanceS->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_lambda_4fe12740_operator_call

// @f4 0x140834ac0
namespace ns_lambda_58c3b6b2_operator_call {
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

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_2;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_58c3b6b2_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(BSTSingletonSDMBase_pinstanceS_2->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_lambda_58c3b6b2_operator_call

// @f4 0x140834b50
namespace ns_lambda_ed700779_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_ed700779_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_ed700779_operator_call

// @f4 0x140834ba0
namespace ns_lambda_ed700779_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_ed700779_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_ed700779_helper_func_cdecl

// @f4 0x140834c20
namespace ns_lambda_30aa7e06_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool lambda_30aa7e06_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_30aa7e06_operator_call

// @f4 0x140834c40
namespace ns_lambda_30aa7e06_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_30aa7e06_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, item);
    return true;
}
}   // namespace ns_lambda_30aa7e06_helper_func_cdecl

// @f4 0x140834d10
namespace ns_BSLookAtModifierInterface_scalar_deleting_dtor {
// BSLookAtModifierInterface // src: PDB 1.10.155
struct BSLookAtModifierInterface
{
    const void **__vftable;
};

extern const void *BSLookAtModifierInterface_vftable[]; // vtable
extern BSLookAtModifierInterface *BSTSingletonSDMBase_pinstanceS_109; // singleton instance ptr
extern unsigned char MemoryManager_Instance_cbuffer[]; // MemoryManager buffer
extern unsigned int MemoryManager_Instance_uiinitFence; // MemoryManager init fence

// Callees
void BSILookAtModifierSingleton_dtor(BSLookAtModifierInterface *thisPtr); // BSILookAtModifierSingleton::~BSILookAtModifierSingleton
void MemoryManager_UpdateInitState(unsigned char *buffer, unsigned int *fence); // MemoryManager::UpdateInitState
void MemoryManager_Deallocate(unsigned char *buffer, BSLookAtModifierInterface *ptr, int zero); // MemoryManager::Deallocate

// Scalar deleting destructor for BSLookAtModifierInterface // src: PDB 1.10.155
BSLookAtModifierInterface *BSLookAtModifierInterface_scalar_deleting_dtor(BSLookAtModifierInterface *thisPtr, int flags)
{
    thisPtr->__vftable = BSLookAtModifierInterface_vftable;
    BSTSingletonSDMBase_pinstanceS_109 = nullptr;
    BSILookAtModifierSingleton_dtor(thisPtr);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, thisPtr, 0);
    }
    return thisPtr;
}
}   // namespace ns_BSLookAtModifierInterface_scalar_deleting_dtor
