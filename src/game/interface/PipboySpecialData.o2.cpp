// Functions of game/interface/PipboySpecialData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <windows.h>
#include <intrin.h>
#include <stddef.h>
#include <atomic>

// @f4 0x140c40040
namespace ns_InitSpecialActorValuePointers_PipboySpecialData {
extern void* PipboySpecialData_SpecialStatTypesSC;
extern void* PipboySpecialData_SpecialStatTypesSC_1;
extern void* PipboySpecialData_SpecialStatTypesSC_2;
extern void* PipboySpecialData_SpecialStatTypesSC_3;
extern void* PipboySpecialData_SpecialStatTypesSC_4;
extern void* PipboySpecialData_SpecialStatTypesSC_5;
extern void* PipboySpecialData_SpecialStatTypesSC_6;
void* BSTSingletonImplicit_ActorValue_QInstance();

void InitSpecialActorValuePointers_PipboySpecialData()
{
    void* ptr1 = BSTSingletonImplicit_ActorValue_QInstance();
    PipboySpecialData_SpecialStatTypesSC = *(void**)((uint8_t*)ptr1 + 0x248);
    void* ptr2 = BSTSingletonImplicit_ActorValue_QInstance();
    PipboySpecialData_SpecialStatTypesSC_1 = *(void**)((uint8_t*)ptr2 + 0x170);
    void* ptr3 = BSTSingletonImplicit_ActorValue_QInstance();
    PipboySpecialData_SpecialStatTypesSC_2 = *(void**)((uint8_t*)ptr3 + 0xc0);
    void* ptr4 = BSTSingletonImplicit_ActorValue_QInstance();
    PipboySpecialData_SpecialStatTypesSC_3 = *(void**)((uint8_t*)ptr4 + 0x88);
    void* ptr5 = BSTSingletonImplicit_ActorValue_QInstance();
    PipboySpecialData_SpecialStatTypesSC_4 = *(void**)((uint8_t*)ptr5 + 0x100);
    void* ptr6 = BSTSingletonImplicit_ActorValue_QInstance();
    PipboySpecialData_SpecialStatTypesSC_5 = *(void**)((uint8_t*)ptr6 + 0x18);
    void* ptr7 = BSTSingletonImplicit_ActorValue_QInstance();
    PipboySpecialData_SpecialStatTypesSC_6 = *(void**)((uint8_t*)ptr7 + 0x140);
}
}   // namespace ns_InitSpecialActorValuePointers_PipboySpecialData

// @f4 0x140c400f0
namespace ns_lambda_00d55c77_operator_call {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_00d55c77_operator_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation((char*)BSTSingletonSDMBase_pinstanceS_2 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_lambda_00d55c77_operator_call

// @f4 0x140c40170
namespace ns_lambda_46a24a3f_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_46a24a3f_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(BSTSingletonSDMBase_pinstanceS + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_46a24a3f_operator_call

// @f4 0x140c40200
namespace ns_lambda_114518cd_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_114518cd_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_114518cd_operator_call

// @f4 0x140c40220
namespace ns_lambda_114518cd_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_114518cd_helper_func_cdecl(EventSink* sink)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, sink);
    return true;
}
}   // namespace ns_lambda_114518cd_helper_func_cdecl

// @f4 0x140c40270
namespace ns_lambda_4b061c22_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b061c22_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_lambda_4b061c22_operator_call

// @f4 0x140c402c0
namespace ns_lambda_4b061c22_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b061c22_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_4b061c22_helper_func_cdecl

// @f4 0x140c40320
namespace ns_MainStatusHandler_ctor_PipboySpecialData {
extern void* MainStatusHandler_vftable_2[];
void MainStatus_RegisterForStageEvents(void* apThis);

void** MainStatusHandler_ctor_PipboySpecialData(void** apThis)
{
	*apThis = MainStatusHandler_vftable_2;
	MainStatus_RegisterForStageEvents(apThis);
	return apThis;
}
}   // namespace ns_MainStatusHandler_ctor_PipboySpecialData

// @f4 0x140c40350
namespace ns_MainStatusHandler_dtor_PipboySpecialData {
extern void* MainStatusHandler_vftable_2[];
extern void* BSTEventSink_MainStatus_StageEvent_vftable[];
void MainStatus_UnregisterForStageEvents(void* apThis);

void MainStatusHandler_dtor_PipboySpecialData(void** apThis)
{
	*apThis = MainStatusHandler_vftable_2;
	MainStatus_UnregisterForStageEvents(apThis);
	*apThis = BSTEventSink_MainStatus_StageEvent_vftable;
}
}   // namespace ns_MainStatusHandler_dtor_PipboySpecialData

// @f4 0x140c40390
namespace ns_MainStatusHandler_scalar_deleting_dtor_PipboySpecialData {
// ExtraOcclusionPlaneRefData constructor. // src: RTTI (owner in pack.json)

extern "C" {
    extern char MainStatusHandler_vftable_2[];
    extern char BSTEventSink_MainStatus_StageEvent_vftable[];
    extern int MemoryManager_Instance_uiinitFence;
    extern char MemoryManager_Instance_cbuffer[];
    void MainStatus_UnregisterForStageEvents(void*);
    void MemoryManager_UpdateInitState(void*, void*);
    void MemoryManager_Deallocate(void*, void*, void*);
}

struct MainStatusHandler_scalar_deleting_dtor_PipboySpecialData {
    void* vptr;

    MainStatusHandler_scalar_deleting_dtor_PipboySpecialData(int flag);
};

MainStatusHandler_scalar_deleting_dtor_PipboySpecialData::MainStatusHandler_scalar_deleting_dtor_PipboySpecialData(int flag)
{
    vptr = MainStatusHandler_vftable_2;
    MainStatus_UnregisterForStageEvents(this);
    vptr = BSTEventSink_MainStatus_StageEvent_vftable;
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
}
}   // namespace ns_MainStatusHandler_scalar_deleting_dtor_PipboySpecialData

// @f4 0x140c40400
namespace ns_PipboySpecialData_scalar_deleting_dtor {
extern "C" {
    extern char MemoryManager_Instance_cbuffer[];
    extern unsigned int MemoryManager_Instance_uiinitFence;
    extern char PipboyDataGroup_vftable[];
    extern char BSTEventSink_ActorValueEvents_ActorValueChangedEvent_vftable[];
    void MemoryManager_UpdateInitState(char*, unsigned int*);
}

struct PipboyValueChangedEvent;

template <class T>
class BSTEventSource {
public:
    ~BSTEventSource() throw();
};

// src: PC_PDB_2019 0x140c40400
extern "C" void* PipboySpecialData_scalar_deleting_dtor(void* p, unsigned int flags)
{
    char* self = (char*)p;
    unsigned int f = flags;
    *(void**)(self + 0x98) = BSTEventSink_ActorValueEvents_ActorValueChangedEvent_vftable;
    *(void**)self = PipboyDataGroup_vftable;
    DeleteCriticalSection((CRITICAL_SECTION*)(self + 0x60));
    ((BSTEventSource<PipboyValueChangedEvent>*)(self + 8))->~BSTEventSource();
    if (f & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)MemoryManager_Instance_cbuffer)->Deallocate(p, false);
    }
    return p;
}
}   // namespace ns_PipboySpecialData_scalar_deleting_dtor

// @f4 0x140c40480
namespace ns_MainStatusHandler_ProcessEvent_PipboySpecialData {
void InitSpecialActorValuePointers_PipboySpecialData(void* object, const uint32_t& value);

int MainStatusHandler_ProcessEvent_PipboySpecialData(void* object, const uint32_t& value)
{
    if (value == 2)
        InitSpecialActorValuePointers_PipboySpecialData(object, value);
    return 0;
}
}   // namespace ns_MainStatusHandler_ProcessEvent_PipboySpecialData
