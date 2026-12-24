// Functions of game/magic/DispelEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include "MemoryManager.h"
#include <intrin.h>
#include <type_traits>
#include "BSTArray.h"

// @f4 0x140c5bf80
namespace ns_DispelEffect_lambda_3763db3e_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* DispelEffect_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_DispelEffect_lambda_3763db3e_ctor

// @f4 0x140c5bfa0
namespace ns_DispelEffect_lambda_3763db3e_operator_call {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool DispelEffect_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::DispelEffect_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace ns_DispelEffect_lambda_3763db3e_operator_call

// @f4 0x140c5bfe0
namespace ns_DispelEffect_lambda_3917b636_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* DispelEffect_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_DispelEffect_lambda_3917b636_ctor

// @f4 0x140c5bff0
namespace ns_DispelEffect_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool DispelEffect_lambda_3917b636_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_DispelEffect_lambda_3917b636_operator_call

// @f4 0x140c5c040
namespace ns_DispelEffect_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool DispelEffect_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_DispelEffect_lambda_4b841932_operator_call

// @f4 0x140c5c090
namespace ns_DispelEffect_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DispelEffect_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* DispelEffect_ctor();
};
// Base class constructor.
void ActiveEffect_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::DispelEffect_ctor()
{
    ActiveEffect_ctor(this);
    vftable = DispelEffect_vftable;
    return this;
}
}   // namespace ns_DispelEffect_ctor

// @f4 0x140c5c0c0
namespace ns_DispelEffect_Instantiate {
extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern uint8_t MemoryManager_Instance_cbuffer[];
    extern void* DispelEffect_vftable[];
    void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
    void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
    void* ActiveEffect_ctor(void* mem, void* a, void* b, void* c);
}

struct Tls {
    uint32_t prev;
    Tls(uint32_t v) : prev(etMemContextS) { etMemContextS = v; }
    ~Tls() { etMemContextS = prev; }
};

struct Obj {
    void* vtbl;
};

// Allocates and constructs an active effect instance under guarded TLS state.
// src: reasoned name
void* CreateEffect(void* a, void* b, void* c) {
    Tls guard(0x5c);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Obj* obj = (Obj*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x98, 0, false);
    if (obj) {
        ActiveEffect_ctor(obj, a, b, c);
        obj->vtbl = DispelEffect_vftable;
    } else {
        obj = 0;
    }
    return obj;
}
}   // namespace ns_DispelEffect_Instantiate

// @f4 0x140c5c320
namespace ns_CheckDispelEffectTarget {
char* RTDynamicCast(char*, uint32_t, char*, char*, uint32_t);
extern char Actor_RTTI_Type_Descriptor[];
extern char MagicTarget_RTTI_Type_Descriptor[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool CheckDispelEffectTarget(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* result2 = RTDynamicCast(value1, 0, MagicTarget_RTTI_Type_Descriptor, Actor_RTTI_Type_Descriptor, 0);
    bool value3 = result2 != 0;
    return value3;
}
}   // namespace ns_CheckDispelEffectTarget

// @f4 0x140c5c370
namespace ns_DispelEffect_lambda_b78d31a6_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool DispelEffect_lambda_b78d31a6_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_DispelEffect_lambda_b78d31a6_operator_call

// @f4 0x140c5c3f0
namespace ns_DispelEffect_lambda_6eb83a35_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool DispelEffect_lambda_6eb83a35_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_DispelEffect_lambda_6eb83a35_operator_call

// @f4 0x140c5c470
namespace ns_DispelEffect_lambda_c7ca2996_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool DispelEffect_lambda_c7ca2996_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_DispelEffect_lambda_c7ca2996_operator_call

// @f4 0x140c5c500
namespace ns_DispelEffect_lambda_d985c95a_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool DispelEffect_lambda_d985c95a_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_DispelEffect_lambda_d985c95a_operator_call

// @f4 0x140c5c520
namespace ns_DispelEffect_lambda_d985c95a_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool DispelEffect_lambda_d985c95a_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, apArg);
	return true;
}
}   // namespace ns_DispelEffect_lambda_d985c95a_helper_func_cdecl

// @f4 0x140c5c570
namespace ns_DispelEffect_lambda_6d63c86e_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool DispelEffect_lambda_6d63c86e_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_DispelEffect_lambda_6d63c86e_operator_call

// @f4 0x140c5c5c0
namespace ns_DispelEffect_lambda_6d63c86e_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool DispelEffect_lambda_6d63c86e_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_DispelEffect_lambda_6d63c86e_helper_func_cdecl

// @f4 0x140c5c620
namespace ns_DispelEffect_lambda_d8870181_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool DispelEffect_lambda_d8870181_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_DispelEffect_lambda_d8870181_operator_call

// @f4 0x140c5c670
namespace ns_DispelEffect_lambda_d8870181_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool DispelEffect_lambda_d8870181_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_DispelEffect_lambda_d8870181_helper_func_cdecl

// @f4 0x140c5c6d0
namespace ns_BSTArray_ForEach_DispelAppropriateEffectsVisitor {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int DispelAppropriateEffectsVisitor_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_DispelAppropriateEffectsVisitor(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = DispelAppropriateEffectsVisitor_operator_call(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_DispelAppropriateEffectsVisitor

// @f4 0x140c5c740
namespace ns_ActiveEffectList_ForEach_DispelAppropriateEffectsVisitor {
class TESObjectREFR;

void BSTArray_ForEach_DispelAppropriateEffectsVisitor(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_DispelAppropriateEffectsVisitor();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_DispelAppropriateEffectsVisitor()
{
    unk18++;
    BSTArray_ForEach_DispelAppropriateEffectsVisitor(this);
    unk18--;
}
}   // namespace ns_ActiveEffectList_ForEach_DispelAppropriateEffectsVisitor

// @f4 0x140c5c760
namespace ns_MagicTarget_ForEachActiveEffect_DispelAppropriateEffectsVisitor {
struct UpdateArgs;

// Node whose processing depth is tracked in a byte at 0x18.
struct ProcessedNode
{
    uint8_t headerData[0x18];
    uint8_t depth;  // 0x18
};

// Object exposing its node through slot 7.
class NodeOwner
{
public:
    virtual ~NodeOwner();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual ProcessedNode* GetNode();
};

void BSTArray_ForEach_DispelAppropriateEffectsVisitor(ProcessedNode* node, UpdateArgs* args);

// Updates the owner's node, marking it as in progress for the duration.
void MagicTarget_ForEachActiveEffect_DispelAppropriateEffectsVisitor(NodeOwner* owner, UpdateArgs* args)
{
    ProcessedNode* node = owner->GetNode();
    if (node)
    {
        ++node->depth;
        BSTArray_ForEach_DispelAppropriateEffectsVisitor(node, args);
        --node->depth;
    }
}
}   // namespace ns_MagicTarget_ForEachActiveEffect_DispelAppropriateEffectsVisitor

// @f4 0x140c5c810
namespace ns_DispelAppropriateEffectsVisitor_operator_call {
struct Sub {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63();
    virtual void v64(); virtual void v65(); virtual void v66(); virtual void v67();
    virtual void v68(); virtual void v69(); virtual void v70(); virtual void v71();
    virtual void v72(); virtual void v73(); virtual void v74(); virtual void v75();
    virtual void v76(); virtual void v77(); virtual void v78(); virtual void v79();
    virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83();
    virtual void v84(); virtual void v85(); virtual void v86(); virtual void v87();
    virtual void v88(); virtual void v89(); virtual void v90(); virtual void v91();
    virtual void v92(); virtual void v93(); virtual void v94(); virtual void v95();
    virtual void v96(); virtual void v97(); virtual void v98(); virtual void v99();
    virtual void v100(); virtual void v101(); virtual void v102();
    virtual int v103();
};

struct Obj {
};

struct Holder {
    Obj* obj;
};

extern float fMagicDispelMagnitudeMult_uValue_str;

float MagicItem_GetCost(Sub* sub, void* target);
float ActiveEffect_GetMagnitude(Obj* obj);
void ActiveEffect_Dispel(Obj* obj, int flag);

struct Ctx {
    Obj* obj;
    void* target;

    int DispelAppropriateEffectsVisitor_operator_call(Holder* holder);
};

int Ctx::DispelAppropriateEffectsVisitor_operator_call(Holder* holder)
{
    Obj* obj = holder->obj;
    if (obj && obj != this->obj)
    {
        Sub* sub = *(Sub**)((uint8_t*)obj + 0x48);
        if (sub->v103() == 0 || sub->v103() == 0xd)
        {
            Obj* selfObj = this->obj;
            float scale = fMagicDispelMagnitudeMult_uValue_str;
            float dist = MagicItem_GetCost(sub, this->target);
            if (dist > ActiveEffect_GetMagnitude(selfObj) * scale)
                return 1;
            ActiveEffect_Dispel(holder->obj, 0);
        }
    }
    return 1;
}
}   // namespace ns_DispelAppropriateEffectsVisitor_operator_call

// @f4 0x140c5c8d0
namespace ns_DispelEffect_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class DispelEffect;

void ActiveEffect_dtor(DispelEffect* object);  // DispelEffect's destructor

// src: RTTI (slot 0 of DispelEffect's vtable, .?AVDispelEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(DispelEffect* object, unsigned int flags)
{
    ActiveEffect_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_DispelEffect_scalar_deleting_dtor

// @f4 0x142a95a00
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DispelEffect {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DispelEffect();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DispelEffect() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DispelEffect);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DispelEffect

// @f4 0x142a95a30
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_DispelEffect {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_DispelEffect()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_DispelEffect

// @f4 0x142a95a40
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DispelEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DispelEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DispelEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DispelEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DispelEffect

// @f4 0x142a95a50
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DispelEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DispelEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DispelEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DispelEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DispelEffect

// @f4 0x142a95a60
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DispelEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DispelEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DispelEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DispelEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DispelEffect

// @f4 0x142a95a70
namespace ns_init_DEG_15_DispelEffect {
extern float DEG_1_DispelEffect;
extern float real_41700000;
extern float DEG_15_DispelEffect;

void init_DEG_15_DispelEffect()
{
	DEG_15_DispelEffect = real_41700000 * DEG_1_DispelEffect;
}
}   // namespace ns_init_DEG_15_DispelEffect

// @f4 0x142a95a90
namespace ns_init_DEG_1_DispelEffect {
extern float DEG_TO_RAD_DispelEffect;
extern float DEG_1_DispelEffect;

void init_DEG_1_DispelEffect()
{
    DEG_1_DispelEffect = DEG_TO_RAD_DispelEffect;
}
}   // namespace ns_init_DEG_1_DispelEffect

// @f4 0x142a95ab0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_DispelEffect {
extern unsigned char EmptyIdentifierSC_DispelEffect[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_DispelEffect()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_DispelEffect, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_DispelEffect

// @f4 0x142a95ac0
namespace ns_init_dispelRegistrar {
extern unsigned char dispelRegistrar[];

void DispelEffect_Instantiate();
void CheckDispelEffectTarget();
void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());

void init_dispelRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(dispelRegistrar, 2, DispelEffect_Instantiate, 0, CheckDispelEffectTarget);
}
}   // namespace ns_init_dispelRegistrar

// @f4 0x142a95af0
namespace ns_init_bhkConvert_fBS2HkScaleSC_DispelEffect {
extern float fHk2BSScaleSC_DispelEffect;
extern float fBS2HkScaleSC_DispelEffect;

float init_bhkConvert_fBS2HkScaleSC_DispelEffect()
{
    fBS2HkScaleSC_DispelEffect = 1.0f / fHk2BSScaleSC_DispelEffect;
    return 1.0f / fHk2BSScaleSC_DispelEffect;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_DispelEffect

// @f4 0x142a95b10
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_DispelEffect {
extern float DEG_15_DispelEffect;
extern float fMaxAngleToConsiderForwardC_DispelEffect;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_DispelEffect()
{
    fMaxAngleToConsiderForwardC_DispelEffect = DEG_15_DispelEffect;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_DispelEffect

// @f4 0x142a95b30
namespace ns_init_Movement_Constants_fSmallAngleS_DispelEffect {
extern float DEG_1_DispelEffect;
extern float fSmallAngleS_DispelEffect;

void init_Movement_Constants_fSmallAngleS_DispelEffect()
{
    fSmallAngleS_DispelEffect = DEG_1_DispelEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_DispelEffect

// @f4 0x142a95b50
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_DispelEffect {
extern float DEG_1_DispelEffect;
extern float fSmallAngleSpeedS_DispelEffect;

void init_Movement_Constants_fSmallAngleSpeedS_DispelEffect()
{
    fSmallAngleSpeedS_DispelEffect = DEG_1_DispelEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_DispelEffect

// @f4 0x142a95b70
namespace ns_init_bhkConvert_vBS2HkScaleSC_DispelEffect {
extern float fBS2HkScaleSC_DispelEffect;
extern float vBS2HkScaleSC_DispelEffect;
extern float vBS2HkScaleSC_m128_f32_1_DispelEffect;
extern float vBS2HkScaleSC_m128_f32_2_DispelEffect;

void init_bhkConvert_vBS2HkScaleSC_DispelEffect()
{
	vBS2HkScaleSC_DispelEffect = fBS2HkScaleSC_DispelEffect;
	vBS2HkScaleSC_m128_f32_1_DispelEffect = fBS2HkScaleSC_DispelEffect;
	vBS2HkScaleSC_m128_f32_2_DispelEffect = fBS2HkScaleSC_DispelEffect;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_DispelEffect

// @f4 0x142a95ba0
namespace ns_init_bhkConvert_vHk2BSScaleSC_DispelEffect {
extern float fHk2BSScaleSC_DispelEffect;
extern float vHk2BSScaleSC_DispelEffect;
extern float vHk2BSScaleSC_m128_f32_1_DispelEffect;
extern float vHk2BSScaleSC_m128_f32_2_DispelEffect;

void init_bhkConvert_vHk2BSScaleSC_DispelEffect()
{
	vHk2BSScaleSC_DispelEffect = fHk2BSScaleSC_DispelEffect;
	vHk2BSScaleSC_m128_f32_1_DispelEffect = fHk2BSScaleSC_DispelEffect;
	vHk2BSScaleSC_m128_f32_2_DispelEffect = fHk2BSScaleSC_DispelEffect;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_DispelEffect

// @f4 0x142bd4f60
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DispelEffect {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DispelEffect

// @f4 0x142bd4fc0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DispelEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DispelEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DispelEffect

// @f4 0x142bd4fd0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DispelEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DispelEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DispelEffect

// @f4 0x142bd4fe0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DispelEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DispelEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DispelEffect
