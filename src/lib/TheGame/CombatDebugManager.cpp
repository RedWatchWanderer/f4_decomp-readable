// Functions of lib/TheGame/CombatDebugManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>

// @f4 0x1410225c0
namespace ns_CombatDebugManager_lambda_3917b636_operator_call {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool CombatDebugManager_lambda_3917b636_operator_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_NiNode((char*)BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_CombatDebugManager_lambda_3917b636_operator_call

// @f4 0x141022610
namespace ns_CombatDebugManager_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatDebugManager_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_CombatDebugManager_lambda_4b841932_operator_call

// @f4 0x1410226a0
namespace ns_CombatDebugManager_lambda_312c6c38_operator_call {
struct ConditionOperand
{
    uint16_t identifier;
    uint8_t type;
    uint8_t flags;
};

struct ConditionContext
{
    const ConditionOperand* operand;
};

typedef bool (*ConditionTest)(const ConditionOperand* condition, const ConditionOperand* operand);
extern const ConditionTest* const* CombatMathUtilities_pCheckIntersectionFunctionArray;

int32_t CombatDebugManager_lambda_312c6c38_operator_call(const ConditionContext* context, const ConditionOperand* condition)
{
    if (!(condition->flags & 0x80))
    {
        const ConditionOperand* operand = context->operand;
        const bool result = CombatMathUtilities_pCheckIntersectionFunctionArray[condition->type][operand->type](condition, operand);
        const bool expected = (condition->flags & 1) != 0;
        if (result == expected)
        {
            return 0;
        }
    }
    return 1;
}
}   // namespace ns_CombatDebugManager_lambda_312c6c38_operator_call

// @f4 0x141022710
namespace ns_CombatDebugManager_lambda_7c2605e3_operator_call {
struct Node
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node* a_node, Node* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef
{
    Node* node;
};

uint32_t CombatDebugManager_lambda_7c2605e3_operator_call(NodeRef* a_this, Node* a_node)
{
    if ((a_node->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace ns_CombatDebugManager_lambda_7c2605e3_operator_call

// @f4 0x141022780
namespace ns_CombatDebugManager_lambda_28df5d8c_operator_call {
struct Node {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*PredFn)(Node*, Node*);
extern PredFn** CombatMathUtilities_pCheckIntersectionFunctionArray;

// src: reasoned name (evaluate node predicate via 2D dispatch table)
int CombatDebugManager_lambda_28df5d8c_operator_call(Node** a, Node* b) {
    if ((b->flags & 0x80) != 0) {
        Node* n = *a;
        if (CombatMathUtilities_pCheckIntersectionFunctionArray[b->type][n->type](b, n) != ((b->flags & 1) != 0)) {
            return false;
        }
    }
    return true;
}
}   // namespace ns_CombatDebugManager_lambda_28df5d8c_operator_call

// @f4 0x1410227f0
namespace ns_CombatDebugManager_lambda_30a45caa_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int CombatDebugManager_lambda_30a45caa_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_CombatDebugManager_lambda_30a45caa_operator_call

// @f4 0x141022820
namespace ns_CombatDebugManager_lambda_63e13f2d_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int CombatDebugManager_lambda_63e13f2d_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_CombatDebugManager_lambda_63e13f2d_operator_call

// @f4 0x141022850
namespace ns_CombatDebugManager_lambda_9dbcc149_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool CombatDebugManager_lambda_9dbcc149_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_CombatDebugManager_lambda_9dbcc149_operator_call

// @f4 0x1410228d0
namespace ns_CombatDebugManager_lambda_35b237c6_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool CombatDebugManager_lambda_35b237c6_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_CombatDebugManager_lambda_35b237c6_operator_call

// @f4 0x141022960
namespace ns_CombatDebugManager_lambda_43f0f261_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool CombatDebugManager_lambda_43f0f261_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_CombatDebugManager_lambda_43f0f261_operator_call

// @f4 0x141022980
namespace ns_CombatDebugManager_lambda_43f0f261_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool CombatDebugManager_lambda_43f0f261_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_CombatDebugManager_lambda_43f0f261_helper_func_cdecl

// @f4 0x1410229d0
namespace ns_CombatDebugManager_lambda_94641e86_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatDebugManager_lambda_94641e86_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_CombatDebugManager_lambda_94641e86_operator_call

// @f4 0x141022a20
namespace ns_CombatDebugManager_lambda_94641e86_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatDebugManager_lambda_94641e86_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_CombatDebugManager_lambda_94641e86_helper_func_cdecl

// @f4 0x141022b00
namespace ns_CombatDebugManager_lambda_c3e357c4_operator_call {
struct EntryFilter { const uint8_t* acceptedType; void** receiver; };
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* receiver, const void* const* entry);

int CombatDebugManager_lambda_c3e357c4_operator_call(const EntryFilter* self, const void* const* entry)
{
    const void* incoming = *entry;
    uint8_t expected = *self->acceptedType;
    uint8_t actual = static_cast<const uint8_t*>(incoming)[0x1a];
    if (actual == expected) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*self->receiver, entry);
    }
    return 1;
}
}   // namespace ns_CombatDebugManager_lambda_c3e357c4_operator_call

// @f4 0x141022b40
namespace ns_CombatDebugManager_lambda_89ddda00_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int CombatDebugManager_lambda_89ddda00_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}
}   // namespace ns_CombatDebugManager_lambda_89ddda00_operator_call

// @f4 0x141022b80
namespace ns_CombatDebugManager_lambda_6450b3a1_operator_call {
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

uint32_t CombatDebugManager_lambda_6450b3a1_operator_call(Functor* self, Form** form)
{
    return (*self)(form);
}
}   // namespace ns_CombatDebugManager_lambda_6450b3a1_operator_call

// @f4 0x142ab81a0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatDebugManager {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatDebugManager();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatDebugManager() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatDebugManager);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatDebugManager

// @f4 0x142ab81d0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatDebugManager {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatDebugManager()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatDebugManager

// @f4 0x142ab81e0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatDebugManager {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatDebugManager();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatDebugManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatDebugManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatDebugManager

// @f4 0x142ab81f0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_CombatDebugManager {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_CombatDebugManager();

void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_CombatDebugManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_CombatDebugManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_CombatDebugManager

// @f4 0x142ab8200
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatDebugManager {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatDebugManager();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatDebugManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatDebugManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatDebugManager

// @f4 0x142ab8210
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatDebugManager {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatDebugManager();

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatDebugManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatDebugManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatDebugManager

// @f4 0x142ab8220
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_CombatDebugManager {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_CombatDebugManager();

void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_CombatDebugManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_CombatDebugManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_CombatDebugManager

// @f4 0x142ab8230
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatDebugManager {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatDebugManager();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatDebugManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatDebugManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatDebugManager

// @f4 0x142ab8240
namespace ns_init_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName_CombatDebugManager {
struct GlobalObject;
extern GlobalObject BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName_CombatDebugManager();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName_CombatDebugManager()
{
    BSFixedString_ctor(&BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName);
    return atexit_atonexit(atexit_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName_CombatDebugManager);
}
}   // namespace ns_init_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName_CombatDebugManager

// @f4 0x142ab8260
namespace ns_init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_CombatDebugManager {
struct GlobalObject;
extern GlobalObject BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_CombatDebugManager();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_CombatDebugManager()
{
    BSFixedString_ctor(&BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName);
    return atexit_atonexit(atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_CombatDebugManager);
}
}   // namespace ns_init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_CombatDebugManager

// @f4 0x142ab8280
namespace ns_init_DEG_15_CombatDebugManager {
extern float DEG_1_CombatDebugManager;
extern float DEG_15_CombatDebugManager;

// Derives one global setting from another at startup.
void init_DEG_15_CombatDebugManager()
{
    DEG_15_CombatDebugManager = DEG_1_CombatDebugManager * 15.0f;
}
}   // namespace ns_init_DEG_15_CombatDebugManager

// @f4 0x142ab82a0
namespace ns_init_DEG_1_CombatDebugManager {
extern float DEG_TO_RAD_CombatDebugManager;
extern float DEG_1_CombatDebugManager;

void init_DEG_1_CombatDebugManager()
{
    DEG_1_CombatDebugManager = DEG_TO_RAD_CombatDebugManager;
}
}   // namespace ns_init_DEG_1_CombatDebugManager

// @f4 0x142ab82c0
namespace ns_init_DEG_360_CombatDebugManager {
extern float DEG_1_CombatDebugManager;
extern float DEG_360_CombatDebugManager;

// Derives one global setting from another at startup.
void init_DEG_360_CombatDebugManager()
{
    DEG_360_CombatDebugManager = DEG_1_CombatDebugManager * 360.0f;
}
}   // namespace ns_init_DEG_360_CombatDebugManager

// @f4 0x142ab82e0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatDebugManager {
extern unsigned char EmptyIdentifierSC_CombatDebugManager[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatDebugManager()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatDebugManager, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatDebugManager

// @f4 0x142ab82f0
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatDebugManager {
extern float fHk2BSScaleSC_CombatDebugManager;
extern float fBS2HkScaleSC_CombatDebugManager;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_CombatDebugManager()
{
    fBS2HkScaleSC_CombatDebugManager = 1.0f / fHk2BSScaleSC_CombatDebugManager;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatDebugManager

// @f4 0x142ab8310
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatDebugManager {
extern float DEG_15_CombatDebugManager;
extern float fMaxAngleToConsiderForwardC_CombatDebugManager;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatDebugManager()
{
    fMaxAngleToConsiderForwardC_CombatDebugManager = DEG_15_CombatDebugManager;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatDebugManager

// @f4 0x142ab8330
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatDebugManager {
extern float DEG_15_CombatDebugManager;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatDebugManager;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatDebugManager()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatDebugManager = DEG_15_CombatDebugManager;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatDebugManager

// @f4 0x142ab8350
namespace ns_init_Movement_Constants_fSmallAngleS_CombatDebugManager {
extern float DEG_1_CombatDebugManager;
extern float fSmallAngleS_CombatDebugManager;

void init_Movement_Constants_fSmallAngleS_CombatDebugManager()
{
    fSmallAngleS_CombatDebugManager = DEG_1_CombatDebugManager;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatDebugManager

// @f4 0x142ab8370
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatDebugManager {
extern float DEG_1_CombatDebugManager;
extern float fSmallAngleSpeedS_CombatDebugManager;

void init_Movement_Constants_fSmallAngleSpeedS_CombatDebugManager()
{
    fSmallAngleSpeedS_CombatDebugManager = DEG_1_CombatDebugManager;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatDebugManager

// @f4 0x142ab8390
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatDebugManager {
extern float fBS2HkScaleSC_CombatDebugManager;
extern float vBS2HkScaleSC_CombatDebugManager;
extern float vBS2HkScaleSC_m128_f32_1_CombatDebugManager;
extern float vBS2HkScaleSC_m128_f32_2_CombatDebugManager;

void init_bhkConvert_vBS2HkScaleSC_CombatDebugManager()
{
	vBS2HkScaleSC_CombatDebugManager = fBS2HkScaleSC_CombatDebugManager;
	vBS2HkScaleSC_m128_f32_1_CombatDebugManager = fBS2HkScaleSC_CombatDebugManager;
	vBS2HkScaleSC_m128_f32_2_CombatDebugManager = fBS2HkScaleSC_CombatDebugManager;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatDebugManager

// @f4 0x142ab83c0
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatDebugManager {
extern float fHk2BSScaleSC_CombatDebugManager;
extern float vHk2BSScaleSC_CombatDebugManager;
extern float vHk2BSScaleSC_m128_f32_1_CombatDebugManager;
extern float vHk2BSScaleSC_m128_f32_2_CombatDebugManager;

void init_bhkConvert_vHk2BSScaleSC_CombatDebugManager()
{
	vHk2BSScaleSC_CombatDebugManager = fHk2BSScaleSC_CombatDebugManager;
	vHk2BSScaleSC_m128_f32_1_CombatDebugManager = fHk2BSScaleSC_CombatDebugManager;
	vHk2BSScaleSC_m128_f32_2_CombatDebugManager = fHk2BSScaleSC_CombatDebugManager;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatDebugManager

// @f4 0x142bea180
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatDebugManager {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatDebugManager()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatDebugManager

// @f4 0x142bea1e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatDebugManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatDebugManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatDebugManager

// @f4 0x142bea1f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_CombatDebugManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_CombatDebugManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_CombatDebugManager

// @f4 0x142bea200
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatDebugManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatDebugManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatDebugManager

// @f4 0x142bea210
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatDebugManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatDebugManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatDebugManager

// @f4 0x142bea220
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_CombatDebugManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_CombatDebugManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_CombatDebugManager

// @f4 0x142bea230
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatDebugManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatDebugManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatDebugManager

// @f4 0x142bea240
namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName_CombatDebugManager {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName_CombatDebugManager() { BSFixedString_dtor(&BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName_CombatDebugManager

// @f4 0x142bea250
namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_CombatDebugManager {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_CombatDebugManager() { BSFixedString_dtor(&BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_CombatDebugManager
