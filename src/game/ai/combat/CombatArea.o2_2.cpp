// Functions of game/ai/combat/CombatArea in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <string.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Actor.h"
#include "NiPoint3.h"
#include "TESObjectREFR.h"

// @f4 0x140ffe010
namespace ns_lambda_7be1ccda_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_7be1ccda_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(BSTSingletonSDMBase_pinstanceS + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_7be1ccda_operator_call

// @f4 0x140ffe0a0
namespace ns_lambda_35465d25_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_35465d25_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_35465d25_operator_call

// @f4 0x140ffe0c0
namespace ns_lambda_35465d25_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool lambda_35465d25_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_35465d25_helper_func_cdecl

// @f4 0x140ffe110
namespace ns_lambda_f6ebb504_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_f6ebb504_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_f6ebb504_operator_call

// @f4 0x140ffe160
namespace ns_lambda_f6ebb504_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_f6ebb504_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_f6ebb504_helper_func_cdecl

// @f4 0x140ffe1d0
namespace ns_lambda_5a5097b3_operator_call {
void BSTScatterTableBase_SetAtImpl_PipboyMapData_5(void* apThis, void* apA, void* apB);

int lambda_5a5097b3_operator_call(char** apThis, void* apA)
{
	BSTScatterTableBase_SetAtImpl_PipboyMapData_5(*apThis + 8, apA, apA);
	return 1;
}
}   // namespace ns_lambda_5a5097b3_operator_call

// @f4 0x140ffe290
namespace ns_CombatMathUtilities_GenericShape_operator_assign_CombatMathUtilities_ShapeT_CombatMathUtilities_Box {
void* CombatMathUtilities_GenericShape_operator_assign_CombatMathUtilities_ShapeT_CombatMathUtilities_Box(void* destination, const void* source)
{
    memcpy_s(destination, 0xa0, source, 0x60);
    return destination;
}
}   // namespace ns_CombatMathUtilities_GenericShape_operator_assign_CombatMathUtilities_ShapeT_CombatMathUtilities_Box

// @f4 0x140ffe2c0
namespace ns_CombatMathUtilities_GenericShape_operator_assign_CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere {
void* CombatMathUtilities_GenericShape_operator_assign_CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere(void* destination, const void* source)
{
    memcpy_s(destination, 0xa0, source, 0x14);
    return destination;
}
}   // namespace ns_CombatMathUtilities_GenericShape_operator_assign_CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere

// @f4 0x140ffe300
namespace ns_CombatBlackboard_Add_CombatArea {
struct RecursiveLock
{
    uint32_t owner;
    long depth;
};

void BSReadWriteLock_LockForWrite(RecursiveLock* lock);
void BSReadWriteLock_UnlockWrite(RecursiveLock* lock);

struct LockScope
{
    RecursiveLock* lock;

    void Enter(RecursiveLock* target)
    {
        lock = target;
        BSReadWriteLock_LockForWrite(lock);
    }

    void Leave()
    {
        if (lock)
            BSReadWriteLock_UnlockWrite(lock);
    }
};

struct GroupKey;

struct Binding
{
    uint32_t id;
};

struct BindingTable
{
    uint8_t tableData[0x28];
};

struct BindingGroup
{
    void* key;
    BindingTable bindings;
};

struct BindingRegistry
{
    uint8_t registryData[0x40];
    RecursiveLock lock;

    BindingGroup* CombatBlackboard_GetData_CombatArea(const GroupKey& key);
    void CombatBlackboard_Add_CombatArea(const GroupKey& key, const Binding& binding);
};

void BSTScatterTableBase_SetAtImpl_PipboyMapData_5(BindingTable* table, const uint32_t& id, const Binding& binding);

void BindingRegistry::CombatBlackboard_Add_CombatArea(const GroupKey& key, const Binding& binding)
{
    LockScope scope;
    scope.Enter(&lock);
    BindingGroup* group = CombatBlackboard_GetData_CombatArea(key);
    BSTScatterTableBase_SetAtImpl_PipboyMapData_5(&group->bindings, binding.id, binding);
    scope.Leave();
}
}   // namespace ns_CombatBlackboard_Add_CombatArea

// @f4 0x140ffe370
namespace ns_BSTSetBase_CopyTo_CombatArea {
// An element of the trailing array: the second word holds a reference that is
// released by BSTScatterTableKernel_NoOpFunctor_PipboyMapData before the slot is cleared.
struct Element {
    void* unk00;
    void* ref;
};

// Container whose elements are released before it is reused as a source.
struct Source {
    void* unk00;      // 0x00
    uint32_t unk08;   // 0x08
    uint32_t count;   // 0x0c
    uint32_t field10; // 0x10
    uint32_t field14; // 0x14
    void* unk18;      // 0x18
    void* unk20;      // 0x20
    Element* items;   // 0x28
};

// One-element array view handed to the copy helper.
struct ArrayView {
    void** data;
};

void BSTScatterTableKernel_NoOpFunctor_PipboyMapData(void* a1, void* a2);
void BSTScatterTableBase_ForEachImpl_CombatArea(void* dst, ArrayView* src);

void BSTSetBase_CopyTo_CombatArea(Source* self, Source* other)
{
    if (self == other)
        return;

    Element* items = other->items;
    if (items != nullptr) {
        uint32_t remaining = other->count;
        if (remaining != 0) {
            while (remaining--) {
                if (items->ref != nullptr) {
                    BSTScatterTableKernel_NoOpFunctor_PipboyMapData(items, items);
                    items->ref = nullptr;
                }
                items = reinterpret_cast<Element*>(reinterpret_cast<char*>(items) + sizeof(Element));
            }
        }
    } else {
        other->count = 0;
    }

    uint32_t n = other->count;
    other->field10 = n;
    other->field14 = n;

    void* element = other;
    ArrayView view;
    view.data = &element;
    BSTScatterTableBase_ForEachImpl_CombatArea(reinterpret_cast<void*>(reinterpret_cast<char*>(self) + 8), &view);
}
}   // namespace ns_BSTSetBase_CopyTo_CombatArea

// @f4 0x140ffe410
namespace ns_CombatDelegateUtilities_CombatDelegateFactory1_CreateDelegate_CombatArea {
void CombatPtr_ctor_void(void*);
void CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatPtr_CombatActorKilledEvent(void);

struct Object {
    uint8_t pad0[0x10];
    void* vtable;
};

void* CombatDelegateUtilities_CombatDelegateFactory1_CreateDelegate_CombatArea(void* apArg1)
{
    CombatPtr_ctor_void(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->vtable = &CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatPtr_CombatActorKilledEvent;
    return apArg1;
}
}   // namespace ns_CombatDelegateUtilities_CombatDelegateFactory1_CreateDelegate_CombatArea

// @f4 0x140ffe440
namespace ns_CombatDelegateUtilities_CombatDelegateFactory1_CreateDelegate_CombatArea_2 {
// The object being set up: the base part, then the handler that acts on it.
// src: reasoned name
struct HandlerObject {
    unsigned char unknown00[0x10];  // 0x00
    void (*handler)(void*, void*);  // 0x10
};

extern "C" HandlerObject* CombatPtr_ctor_void(HandlerObject* self, void* arg);
extern "C" void CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatPtr_CombatGroupMergedEvent(void* self, void* arg);

// Builds the object on the caller's storage, installing the handler.
// src: reasoned name
HandlerObject* MakeHandlerObject(HandlerObject* self, void* arg)
{
    CombatPtr_ctor_void(self, arg);
    self->handler = &CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatPtr_CombatGroupMergedEvent;
    return self;
}
}   // namespace ns_CombatDelegateUtilities_CombatDelegateFactory1_CreateDelegate_CombatArea_2

// @f4 0x140ffe470
namespace ns_CombatDelegateUtilities_CombatDelegateFactory1_CreateDelegate_CombatArea_3 {
void CombatPtr_ctor_void(void*);
void CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatPtr_CombatHoldPositionAreaInvalidatedEvent(void);

struct Object {
    uint8_t pad0[0x10];
    void* vtable;
};

void* CombatDelegateUtilities_CombatDelegateFactory1_CreateDelegate_CombatArea_2(void* apArg1)
{
    CombatPtr_ctor_void(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->vtable = &CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatPtr_CombatHoldPositionAreaInvalidatedEvent;
    return apArg1;
}
}   // namespace ns_CombatDelegateUtilities_CombatDelegateFactory1_CreateDelegate_CombatArea_3

// @f4 0x140ffe4a0
namespace ns_CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatPtr_CombatActorKilledEvent {
// src: PC_PDB_2019 0x140ffe4a0

class CombatActorKilledEvent
{
public:
    Actor& rActor;
    Actor* pAttacker;
};

namespace CombatDelegateUtilities
{
    template <class T, class R, class A>
    class CombatDelegateFactory1;
}

class CombatPtr
{
protected:
    void* GetObjectA() const;
    template <class T, class R, class A> friend class CombatDelegateUtilities::CombatDelegateFactory1;
private:
    const void* pPointer;
    unsigned int uiOffset;
};

struct HoldAreaEntry
{
    int32_t iHoldArea;
    uint8_t unk04[0xb4];
};

class CombatAreaHoldPosition
{
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void SaveGame(void* apBuffer);
    virtual void LoadGame(void* apBuffer);
    virtual void Unk28();
    virtual void Unk30();
    virtual bool CheckLocation(const NiPoint3& arPoint, float afRadius) const;

    void ProcessEvent(CombatActorKilledEvent const& arEvent);

protected:
    void InvalidateActiveArea();
    template <class T, class R, class A> friend class CombatDelegateUtilities::CombatDelegateFactory1;

private:
    uint8_t unk08[0x24];
    uint8_t bAreaEnabled;
    uint8_t unk2d[0xbb];
    HoldAreaEntry* pAreas;
    uint8_t unkF0[0x18];
    int32_t iActiveArea;
};

namespace CombatDelegateUtilities
{
    template <class T, class R, class A>
    class CombatDelegateFactory1
    {
    public:
        template <R (T::*F)(A)>
        static void EvaluateFunction(CombatPtr const& arObjectPtr, A aArgument1);
    };

    template <>
    template <>
    void CombatDelegateFactory1<CombatAreaHoldPosition, void, CombatActorKilledEvent const&>
        ::EvaluateFunction<&CombatAreaHoldPosition::ProcessEvent>(CombatPtr const& arObjectPtr, CombatActorKilledEvent const& aArgument1)
    {
        CombatAreaHoldPosition* pObject = (CombatAreaHoldPosition*)arObjectPtr.GetObjectA();
        if (!pObject->bAreaEnabled)
            return;
        if (pObject->iActiveArea < 0)
            return;
        if (pObject->pAreas[(uint32_t)pObject->iActiveArea].iHoldArea != 2)
            return;
        const NiPoint3& point = aArgument1.rActor.data.Location;
        if (pObject->CheckLocation(point, 0.0f))
            pObject->InvalidateActiveArea();
    }
}
}   // namespace ns_CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatPtr_CombatActorKilledEvent

// @f4 0x140ffe510
namespace ns_CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatPtr_CombatGroupMergedEvent {
extern "C" unsigned char CombatAreaInvalidatedAreaSetKey[];

// src: PDB 1.10.155
struct HoldAreaEntry
{
    unsigned int areaType;               // +0x00
    unsigned char pad[0xac];             // +0x04
    unsigned __int64 invalidatedHandle;  // +0xb0
};

// src: PDB 1.10.155  CombatAreaHoldPosition
struct CombatAreaHoldPosition_140ffe510
{
    unsigned char pad0[0x2c];
    bool bEnabled;                        // +0x2c
    unsigned char pad1[0xe8 - 0x2d];
    HoldAreaEntry* holdAreas;   // +0xe8
    unsigned char pad2[0x108 - 0xf0];
    int activeAreaIndex;                  // +0x108
};

struct CombatGroup_140ffe510
{
    unsigned char pad[0x78];
    void* blackboard;    // +0x78
};

// src: PDB 1.10.155  CombatGroupMergedEvent
struct CombatGroupMergedEvent_140ffe510
{
    CombatGroup_140ffe510* newGroup;      // +0x00  (CombatGroup& rNewGroup)
    CombatGroup_140ffe510* mergingGroup;  // +0x08
};

extern "C" {
void* CombatPtr_GetObjectA(void* combatPtr);  // CombatPtr::GetObjectA
bool CombatBlackboard_HasData(void* blackboard, const unsigned char* key, const void* handle);
void CombatAreaHoldPosition_SetActiveArea(void* object, int index);  // CombatAreaHoldPosition::SetActiveArea
}

// CombatDelegateUtilities::CombatDelegateFactory1<CombatAreaHoldPosition, void,
// CombatGroupMergedEvent const&>::EvaluateFunction<&CombatAreaHoldPosition::ProcessEvent>
// src: PC_PDB_2019 0x140ffe510
void CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatPtr_CombatGroupMergedEvent(void* arObjectPtr, CombatGroupMergedEvent_140ffe510* aArgument1)
{
    CombatAreaHoldPosition_140ffe510* objectA =
        (CombatAreaHoldPosition_140ffe510*)CombatPtr_GetObjectA(arObjectPtr);
    if (objectA->bEnabled)
    {
        int activeIndex = objectA->activeAreaIndex;
        if (activeIndex >= 0)
        {
            unsigned __int64 slot = (unsigned int)activeIndex;
            HoldAreaEntry* entries = objectA->holdAreas;
            if (entries[slot].areaType == 2)
            {
                void* blackboard = aArgument1->newGroup->blackboard;
                if (CombatBlackboard_HasData(blackboard, CombatAreaInvalidatedAreaSetKey,
                                  &entries[slot].invalidatedHandle))
                {
                    CombatAreaHoldPosition_SetActiveArea(objectA, objectA->activeAreaIndex - 1);
                }
            }
        }
    }
}
}   // namespace ns_CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatPtr_CombatGroupMergedEvent

// @f4 0x140ffe590
namespace ns_CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatPtr_CombatHoldPositionAreaInvalidatedEvent {
struct Entry {
    int kind;
    char pad[0xac];
    int id;
    int pad2;
};

struct Info {
    int pad[2];
    int id;
    int kind;
};

struct Arr {
    Entry* data;
    uint32_t cap;
    uint32_t size;
};

struct State {
    char pad0[0x2c];
    char active;
    char pad1[0xbb];
    Arr entries;
    char pad2[0xc];
    float threshold;
    int index;
};

extern const float real_ff7fffff;
State* CombatPtr_GetObjectA(void* self) throw();
void CombatAreaHoldPosition_SetActiveArea(State* state, int index) throw();

void CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatPtr_CombatHoldPositionAreaInvalidatedEvent(void* self, Info* info) {
    State* s = CombatPtr_GetObjectA(self);
    if (s->active) {
        int idx = s->index;
        if (idx >= 0) {
            Entry* data = s->entries.data;
            uint32_t i = idx;
            if (data[i].kind == info->kind && data[i].id == info->id) {
                if (data[i].kind != 1 || !(real_ff7fffff >= s->threshold))
                    CombatAreaHoldPosition_SetActiveArea(s, idx - 1);
            }
        }
    }
}
}   // namespace ns_CombatDelegateUtilities_CombatDelegateFactory1_EvaluateFunction_CombatPtr_CombatHoldPositionAreaInvalidatedEvent

// @f4 0x140ffe610
namespace ns_BSTSetBase_ForEach_CombatArea {
void BSTScatterTableBase_ForEachImpl_CombatArea(void* self, void** value);

void BSTSetBase_ForEach_CombatArea(void* self, void* value)
{
    void* saved = value;
    BSTScatterTableBase_ForEachImpl_CombatArea((uint8_t*)self + 8, &saved);
}
}   // namespace ns_BSTSetBase_ForEach_CombatArea

// @f4 0x140ffe630
namespace ns_BSTSetBase_ForEach_lambda_5a5097b3 {
void BSTScatterTableBase_ForEachImpl_CombatArea_2(void* self, void** value);

void BSTSetBase_ForEach_lambda_5a5097b3(void* self, void* value)
{
    void* saved = value;
    BSTScatterTableBase_ForEachImpl_CombatArea_2((uint8_t*)self + 8, &saved);
}
}   // namespace ns_BSTSetBase_ForEach_lambda_5a5097b3

// @f4 0x140ffe650
namespace ns_BSTSetBase_ForEach_lambda_7ac1b119 {
void BSTScatterTableBase_ForEachImpl_CombatArea_3(void* self, void** value);

void BSTSetBase_ForEach_lambda_7ac1b119(void* self, void* value)
{
    void* saved = value;
    BSTScatterTableBase_ForEachImpl_CombatArea_3((uint8_t*)self + 8, &saved);
}
}   // namespace ns_BSTSetBase_ForEach_lambda_7ac1b119

// @f4 0x140ffe670
namespace ns_BSTScatterTableBase_ForEachImpl_CombatArea {
struct Entry {
    uint32_t key;
    uint32_t field_4;
    void* value;
};

struct Table {
    uint32_t field_0;
    uint32_t bucket_count;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

static bool IsEmpty(const Entry* entry, const Entry* scan_end) { return entry < scan_end && entry->value == nullptr; }

struct Sub {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
};

struct Node {
    uint64_t field_0;
    Sub sub;
};

struct Holder {
    Node* node;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(int* result, uint32_t key, int flag);
bool BSTScatterTableKernel_SetAt_PipboyMapData_3(Sub* sub, uint64_t field, int index, Entry* entry, Entry* entry_copy, uint8_t* out);
void BSTScatterTableBase_Rehash_PipboyMapData_3(Sub* sub);

// Walks the occupied entries of a table and retries a step for each one until it succeeds.
void BSTScatterTableBase_ForEachImpl_CombatArea(Table* table, Holder* const& holder) {
    Entry* entry = nullptr;
    Entry* scan_end = nullptr;
    if (table->entries != nullptr) {
        entry = table->entries;
        scan_end = table->entries + table->bucket_count;
        while (IsEmpty(entry, scan_end))
            ++entry;
    }
    Entry* end = nullptr;
    if (table->entries != nullptr) {
        end = table->entries + table->bucket_count;
    }
    while (entry != end) {
        Sub* sub = &holder->node->sub;
        int slot;
        BSCRC32_GenerateCRC_u_int_u_int_u_int(&slot, entry->key, 0);
        int index = slot;
        uint8_t out;
        while (!BSTScatterTableKernel_SetAt_PipboyMapData_3(sub, sub->field_20, index, entry, entry, &out)) {
            BSTScatterTableBase_Rehash_PipboyMapData_3(sub);
        }
        do {
            ++entry;
        } while (entry < scan_end && entry->value == nullptr);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_CombatArea

// @f4 0x140ffe780
namespace ns_BSTScatterTableBase_ForEachImpl_CombatArea_2 {
struct Entry {
    uint32_t key;
    uint32_t field_4;
    void* value;
};

struct Table {
    uint32_t field_0;
    uint32_t bucket_count;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

static bool IsEmpty(const Entry* entry, const Entry* scan_end) { return entry < scan_end && entry->value == nullptr; }

struct Sub {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
};

struct Node {
    uint64_t field_0;
    Sub sub;
};

struct Holder {
    Node* node;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(int* result, uint32_t key, int flag);
bool BSTScatterTableKernel_SetAt_PipboyMapData_3(Sub* sub, uint64_t field, int index, Entry* entry, Entry* entry_copy, uint8_t* out);
void BSTScatterTableBase_Rehash_PipboyMapData_3(Sub* sub);

// Walks the occupied entries of a table and retries a step for each one until it succeeds.
void BSTScatterTableBase_ForEachImpl_CombatArea_2(Table* table, Holder* const& holder) {
    Entry* entry = nullptr;
    Entry* scan_end = nullptr;
    if (table->entries != nullptr) {
        entry = table->entries;
        scan_end = table->entries + table->bucket_count;
        while (IsEmpty(entry, scan_end))
            ++entry;
    }
    Entry* end = nullptr;
    if (table->entries != nullptr) {
        end = table->entries + table->bucket_count;
    }
    while (entry != end) {
        Sub* sub = &holder->node->sub;
        int slot;
        BSCRC32_GenerateCRC_u_int_u_int_u_int(&slot, entry->key, 0);
        int index = slot;
        uint8_t out;
        while (!BSTScatterTableKernel_SetAt_PipboyMapData_3(sub, sub->field_20, index, entry, entry, &out)) {
            BSTScatterTableBase_Rehash_PipboyMapData_3(sub);
        }
        do {
            ++entry;
        } while (entry < scan_end && entry->value == nullptr);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_CombatArea_2

// @f4 0x140ffe990
namespace ns_CombatBlackboard_Get_CombatArea {
struct Entry {
    uint64_t key;
    uint32_t value;
    uint8_t padc[0x4];
    Entry* next;
};

extern "C" void BSReadWriteLock_LockForRead(void* lock);
extern "C" void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* out, uint64_t key, int seed);
extern "C" void BSReadWriteLock_UnlockRead(void* lock);

struct LockGuard {
    void* lock;
    LockGuard(void* l) : lock(l) { BSReadWriteLock_LockForRead(lock); }
    ~LockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
};

class HashTable {
public:
    uint32_t unk0;
    uint32_t unk4;
    uint32_t unk8;
    uint32_t capacity;
    uint64_t unk10;
    Entry* sentinel;
    uint64_t unk20;
    Entry* table;

    bool Find(uint64_t key, Entry** out) const
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, key, 0);
        Entry* tbl = table;
        Entry* found = 0;
        if (tbl) {
            Entry* e = tbl + (uint64_t)((capacity - 1) & hash);
            if (e && e->next) {
                do {
                    if (e->key == key) {
                        found = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        bool ok = found != 0;
        if (ok) {
            *out = found;
        }
        return ok;
    }
};

class Owner {
public:
    uint64_t CombatBlackboard_Get_CombatArea(uint64_t key);

    HashTable table;
    uint64_t base;
    uint64_t unk38;
    uint64_t lock;
};

uint64_t Owner::CombatBlackboard_Get_CombatArea(uint64_t key)
{
    LockGuard guard((uint8_t*)this + 0x40);
    uint64_t result = 0;
    Entry* found = 0;
    if (table.Find(key, &found)) {
        uint32_t val = found->value;
        if (!(val & 0xf0000000)) {
            result = base + val;
        }
    }
    return result;
}
}   // namespace ns_CombatBlackboard_Get_CombatArea

// @f4 0x140ffea50
namespace ns_CombatBlackboard_GetData_CombatArea {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        const bool bfound = entry != 0;
        if (bfound)
            arValue = entry->value;
        return bfound;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
};

// src: PC_PDB_2019
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;    // 00
    volatile long iLock;        // 04
};

// Write-locks a BSReadWriteLock until Release().  src: reasoned name (BSAutoWriteLock)
struct BSAutoWriteLock
{
    BSAutoWriteLock(BSReadWriteLock* apLock) : m_lock(apLock) { m_lock->LockForWrite(); }
    void Release()
    {
        if (m_lock)
            m_lock->UnlockWrite();
    }
    BSReadWriteLock* m_lock;
};

// src: PC_PDB_2019 (vtable: dtor, then pure virtuals)
class CombatBlackboardMemberBase
{
public:
    virtual ~CombatBlackboardMemberBase();
    virtual uint32_t GetSize() const = 0;
    virtual uint32_t GetAlignment() const = 0;
    virtual void Construct(void* apData) const = 0;
    // Destroys the member's value stored at apData.  src: reasoned name
    virtual void Destroy(void* apData) const = 0;

    const char* pName;          // 08
};

// src: PC_PDB_2019
template <class T>
class CombatBlackboardKey : public CombatBlackboardMemberBase
{
};

class TESObjectREFR;

// src: symbol map (BSUntypedPointerHandle<IndexBits, AgeBits>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle;

// src: symbol map (BSPointerHandle<T, Handle>)
template <class T, class Handle>
class BSPointerHandle;

// src: symbol map (BSTSet<Key, HashPolicy>)
template <class Key, template <class> class HashPolicy>
class BSTSet;

typedef BSTSet<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTScatterTableDefaultHashPolicy> RefHandleSet;

typedef BSTScatterTableTraits<const CombatBlackboardMemberBase*, uint32_t, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const CombatBlackboardMemberBase*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const CombatBlackboardMemberBase*, uint32_t,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    BlackboardMemberTraits;

// src: PC_PDB_2019 (BSTHashMap<const CombatBlackboardMemberBase*, uint32_t, BSTDefaultScatterTable>)
struct BlackboardMemberMap
{
    uint8_t pad00[0x08];
    BSTScatterTable<BlackboardMemberTraits> m_table;    // 08
};

// src: PC_PDB_2019
class CombatBehaviorStack
{
public:
    void CheckBuffer(uint32_t auiSize);

    // Address of the value stored at auiOffset.  src: reasoned name
    void* GetData(uint32_t auiOffset) const { return pBuffer + auiOffset; }
    // A value slot on a stack: the stack and the slot's offset.  src: reasoned name
    struct Handle
    {
        Handle(CombatBehaviorStack* apStack, uint32_t auiOffset) : pStack(apStack), uiOffset(auiOffset) {}
        // Address of the slot (0 without a stack).  src: reasoned name
        void* GetData() const
        {
            void* pdata = 0;
            if (pStack)
                pdata = pStack->GetData(uiOffset);
            return pdata;
        }

        CombatBehaviorStack* pStack;    // 00
        uint32_t uiOffset;              // 08
    };

    // Reserves auiSize bytes (rounded up to 4) on top of the stack.  src: reasoned name
    Handle Allocate(uint32_t auiSize)
    {
        const uint32_t uinewSize = ((auiSize + 3) & ~3) + uiSize;
        CheckBuffer(uinewSize);
        const Handle handle(this, uiSize);
        uiSize = uinewSize;
        return handle;
    }

    char* pBuffer;              // 00
    uint32_t uiCapacity;        // 08
    uint32_t uiSize;            // 0c
};

// src: PC_PDB_2019
class CombatBlackboard
{
public:
    template <class T>
    T& GetData(const CombatBlackboardKey<T>& arKey);

    BlackboardMemberMap Map;        // 00
    CombatBehaviorStack Stack;      // 30
    BSReadWriteLock Lock;           // 40
    uint32_t uiFlags;               // 48
};

// src: PC_PDB_2019 0x140ffea50
template <>
RefHandleSet& CombatBlackboard::GetData<RefHandleSet>(const CombatBlackboardKey<RefHandleSet>& arKey)
{
    BSAutoWriteLock lock(&Lock);
    uint32_t uiOffset = 0;
    if (!Map.m_table.GetAt(&arKey, uiOffset) || (uiOffset & 0xf0000000)) {
        const uint32_t uiSize = arKey.GetSize();
        const CombatBehaviorStack::Handle handle = !(uiOffset & 0xf0000000) ? Stack.Allocate(uiSize)
                                                                             : CombatBehaviorStack::Handle(&Stack, uiOffset & 0x0fffffff);
        uiOffset = handle.uiOffset;
        void* pdata = handle.GetData();
        memset(pdata, 0, uiSize);
        arKey.Construct(pdata);
        Map.m_table.SetAt(&arKey, uiOffset);
    }
    RefHandleSet& rdata = *(RefHandleSet*)Stack.GetData(uiOffset);
    lock.Release();
    return rdata;
}
}   // namespace ns_CombatBlackboard_GetData_CombatArea

// @f4 0x140ffed10
namespace ns_CombatBlackboard_HasData_CombatArea {
// The holder owns a lock at +0x40 and a table of entries searched by key.
// src: reasoned from the lock and lookup helpers the holder calls.
struct EntryHolder {
    char pad00[0x40];
    BSSpinLock lock;  // +0x40
};

extern "C" {
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void* CombatBlackboard_Get_CombatArea(EntryHolder* holder, const void* key);
bool BSTSetBase_GetIsElement_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5(const void* entry, const void* key);
}

// Keeps the holder's lock held until the guarded lookup leaves its scope.
struct SpinLockGuard {
    BSSpinLock* lock;

    SpinLockGuard(BSSpinLock* value) : lock(value) { BSReadWriteLock_LockForRead(lock); }
    ~SpinLockGuard() {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

bool CombatBlackboard_HasData(EntryHolder* holder, const void* key, const void* value)
{
    SpinLockGuard guard(&holder->lock);
    const void* entry = CombatBlackboard_Get_CombatArea(holder, key);
    bool result;
    if (entry && BSTSetBase_GetIsElement_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5(entry, value))
        result = true;
    else
        result = false;
    return result;
}
}   // namespace ns_CombatBlackboard_HasData_CombatArea

// @f4 0x140ffeeb0
namespace ns_CombatBlackboardUtilities_LoadObject_CombatArea {
extern int BSUntypedPointerHandle_21_5_hNull;
extern unsigned char TESForm_RTTI_Type_Descriptor[];
extern unsigned char TESObjectREFR_RTTI_Type_Descriptor[];

extern "C" void* __RTDynamicCast(void*, long, void*, void*, int);
int BGSLoadGameBuffer_LoadVariableSizedValue(void*);
void* BGSLoadGameBuffer_LoadFormID(void*, void*);
void* TESForm_GetFormByNumericID(int);
void BSCRC32_GenerateCRC_u_int_u_int_u_int(void*, int, int);
void BSTScatterTableBase_Rehash_PipboyMapData_3(void*);

struct TESObjectREFRHandle
{
    uint32_t m_handle;

    TESObjectREFRHandle() { m_handle = BSUntypedPointerHandle_21_5_hNull; }
    TESObjectREFRHandle(const TESObjectREFRHandle& other) : m_handle(other.m_handle) {}
    TESObjectREFRHandle& operator=(const TESObjectREFRHandle& other) { m_handle = other.m_handle; return *this; }
    bool operator==(const TESObjectREFRHandle& other) const { return m_handle == other.m_handle; }
};

TESObjectREFRHandle BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(TESObjectREFR*);

static TESObjectREFRHandle GetHandle(TESObjectREFR* apPointer)
{
    if (!apPointer || (apPointer->m_uiRefCount & 0x3ff) != 0)
        return BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(apPointer);
    return TESObjectREFRHandle();
}

struct HandleSetEntry
{
    TESObjectREFRHandle key;
    HandleSetEntry* next;
};

struct HandleSetTable
{
    static uint32_t CalcHash(const TESObjectREFRHandle& arKey)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, arKey.m_handle, 0);
        return hash;
    }

    HandleSetEntry* GetFreeEntry(HandleSetEntry* apEntries)
    {
        HandleSetEntry* free = 0;
        const uint32_t freeCount = m_freeCount;
        if (freeCount) {
            do {
                m_freeIndex = (m_freeIndex - 1) & (m_capacity - 1);
                HandleSetEntry* candidate = &apEntries[m_freeIndex];
                if (!candidate->next)
                    free = candidate;
            } while (!free);
            m_freeCount = freeCount - 1;
        }
        return free;
    }

    __forceinline void Insert(TESObjectREFRHandle aKey)
    {
        const uint32_t hash = CalcHash(aKey);
        for (;;) {
            HandleSetEntry* entries = m_entries;
            if (entries) {
                const uint32_t mask = m_capacity - 1;
                HandleSetEntry* entry = &entries[hash & mask];
                if (!entry->next) {
                    HandleSetEntry* sentinel = m_sentinel;
                    entry->key = aKey;
                    entry->next = sentinel;
                    --m_freeCount;
                    return;
                }
                HandleSetEntry* iter = entry;
                do {
                    if (iter->key == aKey)
                        return;
                    iter = iter->next;
                } while (iter != m_sentinel);
                HandleSetEntry* free = GetFreeEntry(entries);
                if (free) {
                    HandleSetEntry* home = &entries[CalcHash(entry->key) & (m_capacity - 1)];
                    if (entry == home) {
                        HandleSetEntry* next = entry->next;
                        free->key = aKey;
                        free->next = next;
                        entry->next = free;
                    } else {
                        HandleSetEntry* prev = home;
                        while (prev->next != entry)
                            prev = prev->next;
                        memcpy_s(free, sizeof(HandleSetEntry), entry, sizeof(HandleSetEntry));
                        prev->next = free;
                        HandleSetEntry* sentinel = m_sentinel;
                        entry->key = aKey;
                        entry->next = sentinel;
                    }
                    return;
                }
            }
            BSTScatterTableBase_Rehash_PipboyMapData_3(this);
        }
    }

    uint32_t m_pad00;
    uint32_t m_capacity;
    uint32_t m_freeCount;
    uint32_t m_freeIndex;
    HandleSetEntry* m_sentinel;
    uint64_t m_pad18;
    HandleSetEntry* m_entries;
};

struct HandleSet
{
    uint64_t m_pad00;
    HandleSetTable m_table;
};

void CombatBlackboardUtilities_LoadObject_CombatArea(void* apLoadGameBuffer, HandleSet& arObject)
{
    const uint32_t uiCount = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
    for (uint32_t i = 0; i < uiCount; ++i) {
        uint32_t uiFormID = 0;
        BGSLoadGameBuffer_LoadFormID(apLoadGameBuffer, &uiFormID);
        TESObjectREFR* refr = (TESObjectREFR*)__RTDynamicCast(TESForm_GetFormByNumericID(uiFormID), 0, TESForm_RTTI_Type_Descriptor, TESObjectREFR_RTTI_Type_Descriptor, 0);
        TESObjectREFRHandle handle = GetHandle(refr);
        arObject.m_table.Insert(handle);
    }
}
}   // namespace ns_CombatBlackboardUtilities_LoadObject_CombatArea
