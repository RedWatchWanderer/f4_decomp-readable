// Functions of game/ai/animation/BSDirectAtModifierInterface in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140f9b060
namespace ns_BSDirectAtModifierInterface_TransformTargetLocationToCharacterWorldSpaceImpl {
void BGSAnimationSystemUtils_TransformTargetLocationToCharacterWorldSpaceHelper(void*, void*, void*);

void BSDirectAtModifierInterface_TransformTargetLocationToCharacterWorldSpaceImpl(void* apArg1, void* apArg2, void* apArg3)
{
    BGSAnimationSystemUtils_TransformTargetLocationToCharacterWorldSpaceHelper(apArg2, apArg3, apArg3);
}
}   // namespace ns_BSDirectAtModifierInterface_TransformTargetLocationToCharacterWorldSpaceImpl

// @f4 0x140f9b080
namespace ns_lambda_34bd34e5_ctor {
void* lambda_34bd34e5_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace ns_lambda_34bd34e5_ctor

// @f4 0x140f9b090
namespace ns_lambda_34bd34e5_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_34bd34e5_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_lambda_34bd34e5_operator_call

// @f4 0x140f9b0c0
namespace ns_lambda_df370d3e_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_df370d3e_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_lambda_df370d3e_operator_call

// @f4 0x140f9b0f0
namespace ns_lambda_8db18616_operator_call {
extern "C" {

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* a1, void* a2, uint32_t a3);

extern void* BSTSingletonSDMBase_pinstanceS;

}

// Owner of the lookup key used by the handler dispatch.
struct RequestKey {
    uint32_t key;
};

// Holds the value handed to the handler when it is present.
struct RequestValue {
    void* value;
};

// Dispatches a request to the registered handler table when a value is present.
// Always reports that it did not handle the request itself.
bool lambda_8db18616_operator_call(RequestKey* self, RequestValue* arg) {
    void* value = arg->value;
    if (value != nullptr) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2((uint8_t*)BSTSingletonSDMBase_pinstanceS + 0x200, value, self->key);
    }
    return false;
}
}   // namespace ns_lambda_8db18616_operator_call

// @f4 0x140f9b170
namespace ns_lambda_8d76c7ae_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* apList, void* apObject, unsigned int auiValue);

bool lambda_8d76c7ae_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(BSTSingletonSDMBase_pinstanceS_2 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_8d76c7ae_operator_call

// @f4 0x140f9b200
namespace ns_lambda_fd84e153_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_fd84e153_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_fd84e153_operator_call

// @f4 0x140f9b250
namespace ns_lambda_fd84e153_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_fd84e153_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_fd84e153_helper_func_cdecl

// @f4 0x140f9b2d0
namespace ns_lambda_258f163d_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_258f163d_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_258f163d_operator_call

// @f4 0x140f9b2f0
namespace ns_lambda_258f163d_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool lambda_258f163d_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_258f163d_helper_func_cdecl

// @f4 0x140f9b360
namespace ns_lambda_061922b9_operator_call {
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
int lambda_061922b9_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, slot);
    return 1;
}
}   // namespace ns_lambda_061922b9_operator_call

// @f4 0x140f9b3a0
namespace ns_lambda_98b78308_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int lambda_98b78308_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}
}   // namespace ns_lambda_98b78308_operator_call

// @f4 0x140f9b3e0
namespace ns_lambda_ed34933f_operator_call {
struct Form
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector
{
    void* unk00;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* collector, Form** form);

struct Functor
{
    const uint8_t* formType;
    Collector** collector;

    uint32_t operator()(Form** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_ed34933f_operator_call(Functor* self, Form** form)
{
    return (*self)(form);
}
}   // namespace ns_lambda_ed34933f_operator_call

// @f4 0x140f9b4b0
namespace ns_BSDirectAtModifierInterface_scalar_deleting_dtor {
extern void* BSTSingletonSDMBase_pinstanceS_298;
extern const void* const BSDirectAtModifierInterface_vftable[];
void BSIDirectAtModifierSingleton_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSDirectAtModifierInterface; REASONED; destroys the object and conditionally releases its storage.
void* DeleteBSDirectAtModifierInterface(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = BSDirectAtModifierInterface_vftable;
    BSTSingletonSDMBase_pinstanceS_298 = nullptr;
    BSIDirectAtModifierSingleton_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSDirectAtModifierInterface_scalar_deleting_dtor
