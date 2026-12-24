// Functions of shared/tesforms/character/TESIdleManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <windows.h>
#include <ctype.h>

// @f4 0x1405ad0d0
namespace ns_BSContainer_ArrayElementDeleter_TESIdleForm_operator_call {
struct Interface
{
    virtual void unknown000(int value) = 0;
};

int BSContainer_ArrayElementDeleter_TESIdleForm_operator_call(void* owner, Interface* object)
{
    if (object != NULL)
    {
        object->unknown000(1);
    }
    return 1;
}
}   // namespace ns_BSContainer_ArrayElementDeleter_TESIdleForm_operator_call

// @f4 0x1405ad120
namespace ns_ConditionItemIsTrueForActivateObjectCheck_operator_call {
enum class ConditionCommand : unsigned {
    GET_ACTOR_VALUE = 0x100e,
    GET_LINE_OF_SIGHT = 0x101b,
    GET_DEAD = 0x102e,
    GET_ITEM_COUNT = 0x102f,
    GET_SLEEPING = 0x1031,
    GET_IS_RACE = 0x1045,
    GET_IS_ID = 0x1048,
    IS_WEAPON_MAGIC_OUT = 0x1065,
    GET_CURRENT_AI_PROCEDURE = 0x108f,
    GET_SITTING = 0x109f,
    IS_SWIMMING = 0x10b9,
    GET_GHOST = 0x10ed,
    GET_IS_USED_ITEM = 0x10f6,
    GET_IS_USED_ITEM_TYPE = 0x10f7,
    IS_SNEAKING = 0x111e,
    IS_IN_COMBAT = 0x1121,
    IS_RIDING_MOUNT = 0x1147,
    IS_ESSENTIAL = 0x1162,
    IS_CHILD = 0x116d,
    IS_IN_LIST = 0x1174,
    IS_WEAPON_IN_LIST = 0x118e,
    GET_PLANTED_EXPLOSIVE = 0x11ab,
    GET_IS_OBJECT_TYPE = 0x11b0,
    IS_FURN_ENTRYTYPE = 0x11b7,
    GET_GRAPH_VARIABLE_FLOAT = 0x11bf,
    GET_PLAYER_TEAMMATE = 0x11c5,
    IS_CARRYABLE = 0x11e7,
    HAS_KEYWORD = 0x1230,
    IS_SPRINTING = 0x1238,
    GET_RELATIVE_ANGLE = 0x1248,
    PATHING_GET_OFFSET = 0x126b,
    PATHING_GET_ANGLE_OFFSET = 0x126c,
    PATHING_GET_SPEED = 0x126d,
    PATHING_GET_SPEED_ANGLE = 0x126e,
    GET_MOVEMENT_SPEED = 0x126f,
    IS_FURN_EXITTYPE = 0x127d,
    IS_ATTACKING = 0x12a0,
    GET_GRAPH_VARIABLE_INT = 0x12a3,
    GET_ACTIVATION_HEIGHT = 0x12a8,
    WORN_HAS_KEYWORD = 0x12aa,
    PATHING_GET_CURRENT_SPEED = 0x12ab,
    PATHING_GET_CURRENT_SPEED_ANGLE = 0x12ac,
    GET_KNOCKSTATE_ENUM = 0x12d5,
    GET_ACTOR_STANCE = 0x12d9,
    MOVEMENT_IDLE_MATCHES = 0x12e8,
    GET_ACTION_DATA_BYTE = 0x12eb,
    CURR_FURN_HAS_KEYWORD = 0x12fe,
    IS_MID_ACTION = 0x1316,
    IS_MELEE_ATTACKING = 0x131b,
    PATHING_REQUESTED_QUICK_TURN = 0x132c,
};
// The stored condition index is relative to the script command section.
struct TESConditionItem {
    TESConditionItem* next;
    union {
        void* global;
        float value;
    } comparison;
    unsigned runOnRef, dataID;
    unsigned short function;
    void* parameters[2];
    unsigned char flags, runOnObject;
};
struct AnimationGraphHolder {
    void* vtable;
};
struct ConditionReference {
    char formAndHandle[0x48];
    AnimationGraphHolder graph;
};
struct ConditionCheckParams {
    ConditionReference* subject;
    ConditionReference* target;
};
struct FurnitureConditionFilter {
    unsigned entryExitMask;
    bool evaluateOtherConditions;
};
struct ConditionFilterContext {
    const FurnitureConditionFilter* filter;
};
bool IAnimationGraphManagerHolder_HasAnimationGraphManager(AnimationGraphHolder*);
bool TESConditionItem_IsTrue_ConditionCheckParams(const TESConditionItem*, ConditionCheckParams&);

bool ConditionItemIsTrueForActivateObjectCheck_operator_call(const ConditionFilterContext* context, const TESConditionItem* item,
                   ConditionCheckParams& params) {
    bool result = true;
    const FurnitureConditionFilter* filter = context->filter;
    if (filter) {
        switch (static_cast<ConditionCommand>(item->function + 0x1000u)) {
        case ConditionCommand::GET_ITEM_COUNT:
        case ConditionCommand::GET_IS_RACE:
        case ConditionCommand::GET_IS_ID:
        case ConditionCommand::GET_GHOST:
        case ConditionCommand::GET_IS_USED_ITEM:
        case ConditionCommand::GET_IS_USED_ITEM_TYPE:
        case ConditionCommand::IS_IN_COMBAT:
        case ConditionCommand::IS_ESSENTIAL:
        case ConditionCommand::IS_CHILD:
        case ConditionCommand::IS_IN_LIST:
        case ConditionCommand::GET_IS_OBJECT_TYPE:
        case ConditionCommand::IS_CARRYABLE:
        case ConditionCommand::HAS_KEYWORD:
        case ConditionCommand::GET_ACTIVATION_HEIGHT:
        case ConditionCommand::GET_KNOCKSTATE_ENUM:
        case ConditionCommand::CURR_FURN_HAS_KEYWORD:
            if (item->runOnObject == 1 || params.subject != params.target)
                result = TESConditionItem_IsTrue_ConditionCheckParams(item, params);
            break;
        case ConditionCommand::GET_ACTOR_VALUE:
        case ConditionCommand::GET_LINE_OF_SIGHT:
        case ConditionCommand::GET_DEAD:
        case ConditionCommand::GET_SLEEPING:
        case ConditionCommand::IS_WEAPON_MAGIC_OUT:
        case ConditionCommand::GET_SITTING:
        case ConditionCommand::IS_SWIMMING:
        case ConditionCommand::IS_SNEAKING:
        case ConditionCommand::IS_RIDING_MOUNT:
        case ConditionCommand::IS_WEAPON_IN_LIST:
        case ConditionCommand::GET_PLAYER_TEAMMATE:
        case ConditionCommand::IS_SPRINTING:
        case ConditionCommand::GET_RELATIVE_ANGLE:
        case ConditionCommand::PATHING_GET_OFFSET:
        case ConditionCommand::PATHING_GET_ANGLE_OFFSET:
        case ConditionCommand::PATHING_GET_SPEED:
        case ConditionCommand::PATHING_GET_SPEED_ANGLE:
        case ConditionCommand::GET_MOVEMENT_SPEED:
        case ConditionCommand::IS_ATTACKING:
        case ConditionCommand::WORN_HAS_KEYWORD:
        case ConditionCommand::PATHING_GET_CURRENT_SPEED:
        case ConditionCommand::PATHING_GET_CURRENT_SPEED_ANGLE:
        case ConditionCommand::GET_ACTOR_STANCE:
        case ConditionCommand::MOVEMENT_IDLE_MATCHES:
        case ConditionCommand::GET_ACTION_DATA_BYTE:
        case ConditionCommand::IS_MID_ACTION:
        case ConditionCommand::IS_MELEE_ATTACKING:
        case ConditionCommand::PATHING_REQUESTED_QUICK_TURN:
            result = true;
            break;
        case ConditionCommand::GET_CURRENT_AI_PROCEDURE:
        case ConditionCommand::GET_PLANTED_EXPLOSIVE:
            result = false;
            break;
        case ConditionCommand::IS_FURN_ENTRYTYPE:
        case ConditionCommand::IS_FURN_EXITTYPE:
            result = (reinterpret_cast<uintptr_t>(item->parameters[0]) & filter->entryExitMask) > 0;
            break;
        case ConditionCommand::GET_GRAPH_VARIABLE_FLOAT:
        case ConditionCommand::GET_GRAPH_VARIABLE_INT:
            if ((item->runOnObject == 0 && params.subject && IAnimationGraphManagerHolder_HasAnimationGraphManager(&params.subject->graph)) ||
                (item->runOnObject == 0 && params.target && IAnimationGraphManagerHolder_HasAnimationGraphManager(&params.target->graph)))
                result = TESConditionItem_IsTrue_ConditionCheckParams(item, params);
            break;
        default:
            result = !filter->evaluateOtherConditions || TESConditionItem_IsTrue_ConditionCheckParams(item, params);
            break;
        }
    } else {
        result = TESConditionItem_IsTrue_ConditionCheckParams(item, params);
    }
    return result;
}
}   // namespace ns_ConditionItemIsTrueForActivateObjectCheck_operator_call

// @f4 0x1405ad5a0
namespace ns_ObjectEventFinder_operator_call {
// src: PC_PDB_2019 0x1405ad5a0 (declaration types; members are read and written at byte offsets)

bool TESCondition_IsTrue_ConditionItemIsTrueForActivateObjectCheck(uint8_t*, uint8_t*, uint8_t*);
uint32_t BSTArray_TESIdleForm_BSScrapArrayAllocator_Add_BGSInteractionUtils(uint8_t*, uint8_t*);
uint32_t BSFixedString_QLength(uint8_t*);
void ConditionCheckParams_ctor_TESObjectREFR_TESObjectREFR_TESForm(uint8_t*, uint8_t*, uint8_t*, uint8_t*);

uint32_t ObjectEventFinder_operator_call(uint8_t* a0, uint64_t a1)
{
    uint8_t* form = (uint8_t*)a1;
    uint32_t result = 0;
    if (form != 0 && ((uint8_t)(*(uint32_t*)(form + 0x10) >> 5) & 1) == 0) {
        uint64_t l78[14];
        ConditionCheckParams_ctor_TESObjectREFR_TESObjectREFR_TESForm((uint8_t*)l78, *(uint8_t**)(a0), *(uint8_t**)(a0 + 0x8), 0);
        uint64_t h18 = *(uint64_t*)(a0 + 0x18);
        if (*(uint8_t*)(a0 + 0x20) != 0 || TESCondition_IsTrue_ConditionItemIsTrueForActivateObjectCheck(form + 0x20, (uint8_t*)l78, (uint8_t*)&h18)) {
            if (BSFixedString_QLength(form + 0x50) != 0) {
                BSTArray_TESIdleForm_BSScrapArrayAllocator_Add_BGSInteractionUtils(*(uint8_t**)(a0 + 0x10), (uint8_t*)&a1);
                *(uint8_t*)(a0 + 0x21) = 1;
            }
            result = 1;
        }
    }
    return result;
}
}   // namespace ns_ObjectEventFinder_operator_call

// @f4 0x1405ad660
namespace ns_BSTCaseInsensitiveStringMap_IDLE_ANIM_ROOT_scalar_deleting_dtor {
struct MemoryManager;
struct IdleAnimationMapDispatch;

struct IdleAnimationMap
{
    const IdleAnimationMapDispatch* dispatch;
};

extern const IdleAnimationMapDispatch BSTCaseInsensitiveStringMap_IDLE_ANIM_ROOT_vftable;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void NiTStringTemplateMap_NiTMap_char_IDLE_ANIM_ROOT_IDLE_ANIM_ROOT_dtor(IdleAnimationMap* map);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

IdleAnimationMap* BSTCaseInsensitiveStringMap_IDLE_ANIM_ROOT_scalar_deleting_dtor(IdleAnimationMap* map, uint32_t flags)
{
    map->dispatch = &BSTCaseInsensitiveStringMap_IDLE_ANIM_ROOT_vftable;
    NiTStringTemplateMap_NiTMap_char_IDLE_ANIM_ROOT_IDLE_ANIM_ROOT_dtor(map);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, map, false);
    }
    return map;
}
}   // namespace ns_BSTCaseInsensitiveStringMap_IDLE_ANIM_ROOT_scalar_deleting_dtor

// @f4 0x1405ad6c0
namespace ns_NiTMap_char_IDLE_ANIM_ROOT_scalar_deleting_dtor {
void NiTMapBase_RemoveAll_TESIdleManager(void* map);
void NiFree_void(void* storage);
extern const void* const NiTMap_char_IDLE_ANIM_ROOT_vftable[];
extern const void* const NiTMapBase_vftable_5[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI NiTMapCharConstIDLE_ANIM_ROOT; REASONED destroys the object and conditionally releases its storage.
void* DeleteNiTMapCharConstIDLE_ANIM_ROOT(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = NiTMap_char_IDLE_ANIM_ROOT_vftable;
    NiTMapBase_RemoveAll_TESIdleManager(object);
    *static_cast<const void* const**>(object) = NiTMapBase_vftable_5;
    NiTMapBase_RemoveAll_TESIdleManager(object);
    NiFree_void(*reinterpret_cast<void**>(static_cast<unsigned char*>(object) + 0x10));
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_NiTMap_char_IDLE_ANIM_ROOT_scalar_deleting_dtor

// @f4 0x1405ad740
namespace ns_NiTMapBase_scalar_deleting_dtor_TESIdleManager {
void NiTMapBase_RemoveAll_TESIdleManager(void* map);
void NiFree_void(void* storage);
extern const void* const NiTMapBase_vftable_5[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI NiTMapBaseDFALLNiTMapItemCharConstIDLE_ANIM_ROOTCharConstIDLE_ANIM_ROOT; REASONED destroys the object and conditionally releases its storage.
void* DeleteNiTMapBaseDFALLNiTMapItemCharConstIDLE_ANIM_ROOTCharConstIDLE_ANIM_ROOT(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = NiTMapBase_vftable_5;
    NiTMapBase_RemoveAll_TESIdleManager(object);
    NiFree_void(*reinterpret_cast<void**>(static_cast<unsigned char*>(object) + 0x10));
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_NiTMapBase_scalar_deleting_dtor_TESIdleManager

// @f4 0x1405ad7b0
namespace ns_NiTStringMap_IDLE_ANIM_ROOT_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void NiTStringTemplateMap_NiTMap_char_IDLE_ANIM_ROOT_IDLE_ANIM_ROOT_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* NiTStringMap_IDLE_ANIM_ROOT_scalar_deleting_dtor(void* object, uint32_t flags)
{
    NiTStringTemplateMap_NiTMap_char_IDLE_ANIM_ROOT_IDLE_ANIM_ROOT_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_NiTStringMap_IDLE_ANIM_ROOT_scalar_deleting_dtor

// @f4 0x1405ad810
namespace ns_NiTStringTemplateMap_scalar_deleting_dtor_TESIdleManager {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void NiTStringTemplateMap_NiTMap_char_IDLE_ANIM_ROOT_IDLE_ANIM_ROOT_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* NiTStringTemplateMap_scalar_deleting_dtor_TESIdleManager(void* object, uint32_t flags)
{
    NiTStringTemplateMap_NiTMap_char_IDLE_ANIM_ROOT_IDLE_ANIM_ROOT_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_NiTStringTemplateMap_scalar_deleting_dtor_TESIdleManager

// @f4 0x1405ad870
namespace ns_IDLE_ANIM_ROOT_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x10];
    void* m20; // +0x20
    void* m28; // +0x28
    uint8_t pad30[0x10];
    unsigned char m40; // +0x40
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char NiTLargeArray_TESForm_NiTMallocInterface_TESForm_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* NiFree_void(void*);
void* BSFixedString_dtor(void*, int);

void* IDLE_ANIM_ROOT_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    BSFixedString_dtor(&apArg1->m40, apArg2);
    void* value2 = apArg1->m28;
    apArg1->m20 = NiTLargeArray_TESForm_NiTMallocInterface_TESForm_vftable;
    NiFree_void(value2);
    void* value4 = apArg1->m8;
    apArg1->m0 = NiTLargeArray_TESForm_NiTMallocInterface_TESForm_vftable;
    NiFree_void(value4);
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
}   // namespace ns_IDLE_ANIM_ROOT_scalar_deleting_dtor

// @f4 0x1405ad900
namespace ns_BSTArray_IDLE_ANIM_ROOT_BSScrapArrayAllocator_Add {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t BSTArray_IDLE_ANIM_ROOT_BSScrapArrayAllocator_Add(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_IDLE_ANIM_ROOT_BSScrapArrayAllocator_Add

// @f4 0x1405ad960
namespace ns_BSTArray_TESIdleForm_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_TESIdleForm_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_TESIdleForm_BSTArrayHeapAllocator_Add

// @f4 0x1405ad9c0
namespace ns_BSTArray_IDLE_ANIM_ROOT_BSScrapArrayAllocator_AddUninitialized {
struct IDLE_ANIM_ROOT;  // IDLE_ANIM_ROOT
class ScrapHeap;

// BSTArray<IDLE_ANIM_ROOT*, BSScrapArrayAllocator>
struct IDLE_ANIM_ROOTPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t IDLE_ANIM_ROOTPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(IDLE_ANIM_ROOT*));
}
}   // namespace ns_BSTArray_IDLE_ANIM_ROOT_BSScrapArrayAllocator_AddUninitialized

// @f4 0x1405ada00
namespace ns_BSTArray_TESIdleForm_BSTArrayHeapAllocator_AddUninitialized {
struct TESIdleForm;  // TESIdleForm

// BSTArray<TESIdleForm*, BSTArrayHeapAllocator>
struct TESIdleFormPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESIdleFormPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESIdleForm*));
}
}   // namespace ns_BSTArray_TESIdleForm_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1405ada40
namespace ns_DFALL_NiTMapItem_char_IDLE_ANIM_ROOT_Allocate {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* DFALL_NiTMapItem_char_IDLE_ANIM_ROOT_Allocate()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 24, 0, false);
}
}   // namespace ns_DFALL_NiTMapItem_char_IDLE_ANIM_ROOT_Allocate

// @f4 0x1405ada80
namespace ns_BSTArray_IDLE_ANIM_ROOT_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_IDLE_ANIM_ROOT_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_IDLE_ANIM_ROOT_BSScrapArrayAllocator_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_IDLE_ANIM_ROOT_BSScrapArrayAllocator_Clear

// @f4 0x1405adab0
namespace ns_BSTArray_TESIdleForm_BSTArrayHeapAllocator_Clear {
struct TESIdleForm;  // TESIdleForm

// BSTArray<TESIdleForm*, BSTArrayHeapAllocator>
struct TESIdleFormPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESIdleFormPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_TESIdleForm_BSTArrayHeapAllocator_Clear

// @f4 0x1405adae0
namespace ns_NiTMapBase_ClearValue_NiTMapItem_char_IDLE_ANIM_ROOT {
// Does nothing (an empty override or callback).
void NiTMapBase_ClearValue_NiTMapItem_char_IDLE_ANIM_ROOT()
{
}
}   // namespace ns_NiTMapBase_ClearValue_NiTMapItem_char_IDLE_ANIM_ROOT

// @f4 0x1405adaf0
namespace ns_NiTStringTemplateMap_ClearValue_NiTMapItem_char_IDLE_ANIM_ROOT {
struct NiTStringTemplateMap_ClearValue_NiTMapItem_char_IDLE_ANIM_ROOT_Target
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint8_t flag_20;
    uint32_t unk_field_5;
    uint16_t unk_field_6;
    uint8_t unk_field_7;
};

extern "C" void NiFree_void(void* ptr);

extern "C" void NiTStringTemplateMap_ClearValue_NiTMapItem_char_IDLE_ANIM_ROOT(NiTStringTemplateMap_ClearValue_NiTMapItem_char_IDLE_ANIM_ROOT_Target* rcx, void* rdx)
{
    if (rcx->flag_20 != 0)
    {
        struct NiTStringTemplateMap_ClearValue_NiTMapItem_char_IDLE_ANIM_ROOT_RDX
        {
            void* unk00;
            void* unk08;
        };

        NiTStringTemplateMap_ClearValue_NiTMapItem_char_IDLE_ANIM_ROOT_RDX* rdx_struct = (NiTStringTemplateMap_ClearValue_NiTMapItem_char_IDLE_ANIM_ROOT_RDX*)rdx;
        NiFree_void(rdx_struct->unk08);
    }
}
}   // namespace ns_NiTStringTemplateMap_ClearValue_NiTMapItem_char_IDLE_ANIM_ROOT

// @f4 0x1405adb10
namespace ns_DFALL_NiTMapItem_char_IDLE_ANIM_ROOT_Deallocate {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void DFALL_NiTMapItem_char_IDLE_ANIM_ROOT_Deallocate(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_DFALL_NiTMapItem_char_IDLE_ANIM_ROOT_Deallocate

// @f4 0x1405adb50
namespace ns_NiTMap_char_IDLE_ANIM_ROOT_DeleteItem {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct NiTMap_TESFile_TESWorldSpace_OFFSET_DATA_DeleteItem_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void NiTMap_char_IDLE_ANIM_ROOT_DeleteItem(void* self, NiTMap_TESFile_TESWorldSpace_OFFSET_DATA_DeleteItem_Struct* ptr)
{
    ptr->unk10 = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, false);
}
}   // namespace ns_NiTMap_char_IDLE_ANIM_ROOT_DeleteItem

// @f4 0x1405adbc0
namespace ns_NiTMapBase_GetAt_char_IDLE_ANIM_ROOT {
struct Cls {
    void** vtable;
    uint8_t unk08[8];
    void** buckets;
};

extern "C" bool NiTMapBase_GetAt_char_IDLE_ANIM_ROOT(Cls* self, void* key, void** out)
{
    uint32_t idx = reinterpret_cast<uint32_t(*)(Cls*)>(self->vtable[1])(self);
    void* node = self->buckets[idx];
    if (node != nullptr) {
        do {
            void* value = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(node) + 8);
            if (reinterpret_cast<bool(*)(Cls*, void*, void*)>(self->vtable[2])(self, key, value)) {
                *out = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(node) + 0x10);
                return true;
            }
            node = *reinterpret_cast<void**>(node);
        } while (node != nullptr);
    }
    return false;
}
}   // namespace ns_NiTMapBase_GetAt_char_IDLE_ANIM_ROOT

// @f4 0x1405adc80
namespace ns_NiTMapBase_GetNext_void_char_IDLE_ANIM_ROOT {
// NiTMapBase<DFALL<NiTMapItem<const char*, IDLE_ANIM_ROOT*>>, const char*, IDLE_ANIM_ROOT*>::GetNext: returns the
// item at the iterator and advances it to the next item in the chain or the next non-empty bucket.
// src: claim signature (Gamebryo NiTMap iteration)

class IDLE_ANIM_ROOT;

template <class T>
class DFALL
{
};

template <class TKEY, class TVAL>
class NiTMapItem
{
public:
    NiTMapItem* m_pkNext;
    TKEY m_key;
    TVAL m_val;
};

template <class TheAllocator, class TKEY, class TVAL>
class NiTMapBase
{
public:
    virtual ~NiTMapBase();
    virtual unsigned int KeyToHashIndex(TKEY key) const;

    void GetNext(void*& pos, TKEY& key, TVAL& val) const;

    unsigned int m_uiHashSize;
    NiTMapItem<TKEY, TVAL>** m_ppkHashTable;
};

template <>
void NiTMapBase<DFALL<NiTMapItem<const char*, IDLE_ANIM_ROOT*> >, const char*, IDLE_ANIM_ROOT*>::GetNext(
    void*& pos, const char*& key, IDLE_ANIM_ROOT*& val) const
{
    NiTMapItem<const char*, IDLE_ANIM_ROOT*>* pkItem = (NiTMapItem<const char*, IDLE_ANIM_ROOT*>*)pos;
    key = pkItem->m_key;
    val = pkItem->m_val;
    if (pkItem->m_pkNext)
    {
        pos = pkItem->m_pkNext;
        return;
    }
    unsigned int i = KeyToHashIndex(pkItem->m_key);
    for (++i; i < m_uiHashSize; i++)
    {
        pkItem = m_ppkHashTable[i];
        if (pkItem)
        {
            pos = pkItem;
            return;
        }
    }
    pos = 0;
}
}   // namespace ns_NiTMapBase_GetNext_void_char_IDLE_ANIM_ROOT

// @f4 0x1405add40
namespace ns_BSTArray_IDLE_ANIM_ROOT_BSScrapArrayAllocator_InitialReserve {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_IDLE_ANIM_ROOT_BSScrapArrayAllocator_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_IDLE_ANIM_ROOT_BSScrapArrayAllocator_InitialReserve(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_IDLE_ANIM_ROOT_BSScrapArrayAllocator_InitialReserve

// @f4 0x1405add80
namespace ns_BSTCaseInsensitiveStringMap_IDLE_ANIM_ROOT_IsKeysEqual {
bool BSTCaseInsensitiveStringMap_IDLE_ANIM_ROOT_IsKeysEqual(void*, const char* object, const char* object2)
{
    return _stricmp(object, object2) == 0;
}
}   // namespace ns_BSTCaseInsensitiveStringMap_IDLE_ANIM_ROOT_IsKeysEqual

// @f4 0x1405adda0
namespace ns_NiTMapBase_IsKeysEqual_TESIdleManager {
bool NiTMapBase_IsKeysEqual_TESIdleManager(const void* context, const void* left, const void* right)
{
    return left == right;
}
}   // namespace ns_NiTMapBase_IsKeysEqual_TESIdleManager

// @f4 0x1405addb0
namespace ns_NiTStringTemplateMap_IsKeysEqual_TESIdleManager {
bool NiTStringTemplateMap_IsKeysEqual_TESIdleManager(void*, const char* object, const char* object2)
{
    return _stricmp(object, object2) == 0;
}
}   // namespace ns_NiTStringTemplateMap_IsKeysEqual_TESIdleManager

// @f4 0x1405addd0
namespace ns_BSTCaseInsensitiveStringMap_IDLE_ANIM_ROOT_KeyToHashIndex {
struct LookupTable
{
    uint8_t unknown000[8];
    uint32_t modulus;
};

uint32_t BSTCaseInsensitiveStringMap_IDLE_ANIM_ROOT_KeyToHashIndex(LookupTable* object, const char* text)
{
    uint32_t hash = 0;
    for (const char* current = text; *current; ++current)
        hash = hash * 33 + (char)tolower(*current);
    return hash % object->modulus;
}
}   // namespace ns_BSTCaseInsensitiveStringMap_IDLE_ANIM_ROOT_KeyToHashIndex

// @f4 0x1405ade30
namespace ns_NiTMapBase_KeyToHashIndex_TESIdleManager {
unsigned int NiTMapBase_KeyToHashIndex_TESIdleManager(char* apThis, unsigned __int64 auiKey)
{
	return static_cast<unsigned int>(auiKey % *reinterpret_cast<unsigned int*>(apThis + 8));
}
}   // namespace ns_NiTMapBase_KeyToHashIndex_TESIdleManager

// @f4 0x1405ade40
namespace ns_NiTStringTemplateMap_KeyToHashIndex_TESIdleManager {
unsigned int NiTStringTemplateMap_KeyToHashIndex_TESIdleManager(unsigned int* divisor, const char* text)
{
    unsigned int hash = 0;
    while (*text != '\0')
    {
        hash = hash * 0x21 + (int)(signed char)*text;
        ++text;
    }

    return hash % divisor[2];
}
}   // namespace ns_NiTStringTemplateMap_KeyToHashIndex_TESIdleManager

// @f4 0x1405ade70
namespace ns_BSTArray_TESIdleForm_BSTArrayHeapAllocator_MoveItems {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTArray_TESIdleForm_BSTArrayHeapAllocator_MoveItems(CharPtrArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(char*));
}
}   // namespace ns_BSTArray_TESIdleForm_BSTArrayHeapAllocator_MoveItems

// @f4 0x1405adea0
namespace ns_NiTMap_char_IDLE_ANIM_ROOT_NewItem {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

class IDLE_ANIM_ROOT;
template <class Key, class Value>
class NiTMap;

template <class Key, class Value>
class NiTMapItem {
public:
    NiTMapItem* next;
    Key first;
    Value second;
};

// src: RTTI and modding community, map item allocation.
NiTMapItem<const char*, IDLE_ANIM_ROOT*>* NiTMap_char_IDLE_ANIM_ROOT_NewItem(NiTMap<const char*, IDLE_ANIM_ROOT*>*)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    return static_cast<NiTMapItem<const char*, IDLE_ANIM_ROOT*>*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(NiTMapItem<const char*, IDLE_ANIM_ROOT*>), 0, false));
}
}   // namespace ns_NiTMap_char_IDLE_ANIM_ROOT_NewItem

// @f4 0x1405adf50
namespace ns_BSTArray_TESIdleForm_BSTArrayHeapAllocator_Remove {
void BSTArray_TESIdleForm_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace ns_BSTArray_TESIdleForm_BSTArrayHeapAllocator_Remove

// @f4 0x1405adfb0
namespace ns_NiTMapBase_RemoveAll_TESIdleManager {
// src: New Vegas Hash-map clear / remove all entries reference.
struct MapEntry
{
    MapEntry* next;
};
struct PointerMap
{
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10(MapEntry*);
    virtual void vf14();
    virtual void vf18(MapEntry*);

    unsigned int unk04;
    MapEntry** unk08;
    int unk0C;

    void __thiscall NiTMapBase_RemoveAll_TESIdleManager();
};
void __thiscall PointerMap::NiTMapBase_RemoveAll_TESIdleManager()
{
    unsigned int index;

    for (index = 0; index < this->unk04; ++index)
    {
        while (this->unk08[index] != 0)
        {
            MapEntry* item = this->unk08[index];
            this->unk08[index] = this->unk08[index]->next;
            this->vf10(item);
            this->vf18(item);
        }
    }

    this->unk0C = 0;
}
}   // namespace ns_NiTMapBase_RemoveAll_TESIdleManager
