// Functions of game/ai/AIProcess_High in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSSimpleList.h"
#include <new>
#include <stdint.h>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "Actor.h"
#include "BSFixedString.h"
#include <float.h>
#include <type_traits>
#include "NiAVObject.h"
#include "BSFaceGenAnimationData.h"
#include <cstdint>
#include <emmintrin.h>
#include <string.h>
#include "BSSpinLock.h"

// @f4 0x140e34a20
namespace ns_lambda_3917b636_operator_call_AIProcess_High {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_operator_call_AIProcess_High(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_3917b636_operator_call_AIProcess_High

// @f4 0x140e34a70
namespace ns_lambda_4b841932_operator_call_AIProcess_High {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_AIProcess_High(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_4b841932_operator_call_AIProcess_High

// @f4 0x140e34ac0
namespace ns_AIProcessUtils_ClearWanderStarted {
// src: reasoned - clear the global flag byte at bWanderStarted
extern "C" char bWanderStarted;

void AIProcessUtils_ClearWanderStarted()
{
    bWanderStarted = 0;
}
}   // namespace ns_AIProcessUtils_ClearWanderStarted

// @f4 0x140e34ad0
namespace ns_AIProcessUtils_UpdateGreetingIdleChatterTickets {
// The "was empty" flag.  src: reasoned name
extern "C" uint8_t AIProcessUtils_GreetingIdleChatterTicket_bDeniedAnyRequests;

// The reset counter.  src: reasoned name
extern "C" uint32_t AIProcessUtils_GreetingIdleChatterTicket_NumQueriesAllowed;

// The remembered empty state.  src: reasoned name
extern "C" bool AIProcessUtils_GreetingIdleChatterTicket_bGrantingTickets;

// Clears the state and remembers whether it was already empty.
// src: reasoned name
void AIProcessUtils_UpdateGreetingIdleChatterTickets()
{
    AIProcessUtils_GreetingIdleChatterTicket_bGrantingTickets = AIProcessUtils_GreetingIdleChatterTicket_bDeniedAnyRequests == 0;

    AIProcessUtils_GreetingIdleChatterTicket_NumQueriesAllowed = 0;
    AIProcessUtils_GreetingIdleChatterTicket_bDeniedAnyRequests = 0;
}
}   // namespace ns_AIProcessUtils_UpdateGreetingIdleChatterTickets

// @f4 0x140e34b00
namespace ns_AIProcess_dtor {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    void* m8;
    Object2* m10;
    unsigned char m18;
    uint8_t pad19[0x3f];
    void* m58;
    uint8_t pad60[0x8];
    unsigned char m68;
    uint8_t pad69[0xf];
    void* m78;
    Object3* m80;
};

struct Object2
{
    uint8_t pad0[0x308];
    unsigned char m308;
};

struct Object3
{
    uint8_t pad0[0x8];
    void* m8;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSSimpleList_TESObjectREFR_dtor(void*);
void ActorPackage_dtor(void*);
void ActorPackage_NullOut(void*);
void BSSimpleList_ObjectstoAcquire_dtor(void*);
void AIProcess_ClearData(void*);
void MiddleHighUtil_ClearReservation(Object*, void*);
void ClearArray_QueuedDialogueType_BSTArrayHeapAllocator(void*, bool);
void HighProcessData_dtor(void*);
void AIProcess_RemoveAllQueuedItems(Object*);
void MiddleHighProcessData_dtor(void*);
void CachedValues_dtor(void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

static inline void free_memory(void* ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void AIProcess_dtor(Object* apArg1)
{
    if (apArg1->m10 != 0)
    {
        ClearArray_QueuedDialogueType_BSTArrayHeapAllocator(&apArg1->m10->m308, true);
        void* highData = apArg1->m10;
        if (highData != 0)
        {
            HighProcessData_dtor(highData);
            free_memory(highData);
        }
    }
    if (apArg1->m8 != 0)
    {
        MiddleHighUtil_ClearReservation(apArg1, apArg1->m8);
        AIProcess_RemoveAllQueuedItems(apArg1);
        void* middleData = apArg1->m8;
        if (middleData != 0)
        {
            MiddleHighProcessData_dtor(middleData);
            free_memory(middleData);
        }
    }
    void* baseData = apArg1->m0;
    if (baseData != 0)
    {
        free_memory(baseData);
    }
    ActorPackage_NullOut(&apArg1->m18);
    AIProcess_ClearData(apArg1);
    void* cached = apArg1->m58;
    if (cached != 0)
    {
        CachedValues_dtor(cached);
        free_memory(cached);
        (&apArg1->m58)[0] = 0;
    }
    if (apArg1->m80 != 0)
    {
        void* next;
        do
        {
            Object3* node = apArg1->m80;
            next = node->m8;
            (&node->m8)[0] = 0;
            void* listNode = apArg1->m80;
            if (listNode != 0)
            {
                BSSimpleList_TESObjectREFR_dtor(listNode);
                free_memory(listNode);
            }
            (&apArg1->m80)[0] = (Object3*)next;
        } while (next != 0);
    }
    (&apArg1->m78)[0] = 0;
    BSSimpleList_ObjectstoAcquire_dtor(&apArg1->m68);
    ActorPackage_dtor(&apArg1->m18);
}
}   // namespace ns_AIProcess_dtor

// @f4 0x140e34d00
namespace ns_AIProcess_MoveToHigh {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct Counter {
    Counter() : value(0) {}

    uint32_t value;
};

struct Part1 {
    uint8_t unk00[0x4c0];
};

struct Part2 {
    uint8_t unk00[0x5a0];
};

struct Part3 {
    uint8_t unk00[0x60];
};

// Lazily created sub-objects.
struct Holder {
    Counter* counter;     // 0x00
    Part1* part1;         // 0x08
    Part2* part2;         // 0x10
    uint8_t unk18[0x40];
    Part3* part3;         // 0x58
    uint8_t unk60[0x7f];
    uint8_t ready;                  // 0xdf
};

Part1* MiddleHighProcessData_ctor(void* memory);
Part2* HighProcessData_ctor(void* memory);
Part3* CachedValues_ctor(void* memory);

void AIProcess_MoveToHigh(Holder* holder)
{
    holder->ready = 0;
    if (holder->counter == 0) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 4, 0, false);
        holder->counter = memory ? new (memory) Counter : 0;
    }
    if (holder->part1 == 0) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x4c0, 0, false);
        holder->part1 = memory ? MiddleHighProcessData_ctor(memory) : 0;
    }
    if (holder->part2 == 0) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x5a0, 0, false);
        holder->part2 = memory ? HighProcessData_ctor(memory) : 0;
    }
    if (holder->part3 == 0) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x60, 0, false);
        holder->part3 = memory ? CachedValues_ctor(memory) : 0;
    }
}
}   // namespace ns_AIProcess_MoveToHigh

// @f4 0x140e34fd0
namespace ns_AIProcess_MoveToMiddleLow {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct Counter {
    Counter() : value(0) {}

    uint32_t value;
};

struct Part1 {
    uint8_t unk00[0x4c0];
};

struct Part2 {
    uint8_t unk00[0x5a0];
};

struct Part3 {
    uint8_t unk00[0x60];
};

// Lazily created sub-objects.
struct Holder {
    Counter* counter;     // 0x00
    Part1* part1;         // 0x08
    Part2* part2;         // 0x10
    uint8_t unk18[0x40];
    Part3* part3;         // 0x58
    uint8_t unk60[0x7f];
    uint8_t ready;                  // 0xdf
};

void HighProcessData_dtor(Part2* part);
void MiddleHighProcessData_dtor(Part1* part);
void CachedValues_dtor(Part3* part);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void AIProcess_MoveToMiddleLow(Holder* holder)
{
    Part2* part2 = holder->part2;
    holder->ready = 2;
    if (part2) {
        HighProcessData_dtor(part2);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, part2, false);
        holder->part2 = 0;
    }
    Part1* part1 = holder->part1;
    if (part1) {
        MiddleHighProcessData_dtor(part1);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, part1, false);
        Part3* part3 = holder->part3;
        holder->part1 = 0;
        if (part3) {
            CachedValues_dtor(part3);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, part3, false);
        }
        holder->part3 = 0;
    }
    if (holder->counter == 0) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 4, 0, false);
        holder->counter = memory ? new (memory) Counter : 0;
    }
}
}   // namespace ns_AIProcess_MoveToMiddleLow

// @f4 0x140e35130
namespace ns_AIProcess_MoveToLow {
// Forward declarations for types referenced by offset
struct HighProcessData; // src: PDB 1.10.155
struct MiddleHighProcessData; // src: PDB 1.10.155
struct CachedValues; // src: PDB 1.10.155
struct MiddleLowProcessData; // src: PDB 1.10.155

// AIProcess layout (src: PDB 1.10.155)
// Offset 0x00: MiddleLowProcessData *pMiddleLow
// Offset 0x08: MiddleHighProcessData *pMiddleHigh
// Offset 0x10: HighProcessData *pHigh
// Offset 0x58: CachedValues *pCachedValues
// Offset 0xDF: unsigned char ucProcessLevel
struct AIProcess // src: PDB 1.10.155
{
    MiddleLowProcessData *pMiddleLow;
    MiddleHighProcessData *pMiddleHigh;
    HighProcessData *pHigh;
    char pad_0x18[0x58 - 0x18];
    CachedValues *pCachedValues;
    char pad_0x60[0xDF - 0x60];
    unsigned char ucProcessLevel;
};

// Callees
extern void HighProcessData_dtor(HighProcessData *pHigh); // src: PDB 1.10.155 (HighProcessData::~HighProcessData)
extern void MiddleHighProcessData_dtor(MiddleHighProcessData *pMiddleHigh); // src: PDB 1.10.155 (MiddleHighProcessData::~MiddleHighProcessData)
extern void CachedValues_dtor(CachedValues *pCachedValues); // src: PDB 1.10.155 (CachedValues::~CachedValues)
extern void MemoryManager_Deallocate(void *cbuffer, void *ptr, int b); // MemoryManager::Deallocate
extern void MemoryManager_UpdateInitState(void *cbuffer, unsigned *uiinitFence); // MemoryManager::UpdateInitState

// Globals
extern unsigned char MemoryManager_Instance_cbuffer[]; // MemoryManager cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence; // MemoryManager uiinitFence

// AIProcess::MoveToLow  // src: PDB 1.10.155
void AIProcess_MoveToLow(AIProcess *process)
{
    HighProcessData *pHigh = process->pHigh;
    process->ucProcessLevel = 3;
    if (pHigh != nullptr)
    {
        HighProcessData_dtor(pHigh);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pHigh, 0);
        process->pHigh = nullptr;
    }
    MiddleHighProcessData *pMiddleHigh = process->pMiddleHigh;
    if (pMiddleHigh != nullptr)
    {
        MiddleHighProcessData_dtor(pMiddleHigh);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pMiddleHigh, 0);
        CachedValues *pCachedValues = process->pCachedValues;
        process->pMiddleHigh = nullptr;
        if (pCachedValues != nullptr)
        {
            CachedValues_dtor(pCachedValues);
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pCachedValues, 0);
        }
        process->pCachedValues = nullptr;
    }
    MiddleLowProcessData *pMiddleLow = process->pMiddleLow;
    if (process->pMiddleLow != nullptr)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pMiddleLow, 0);
        process->pMiddleLow = nullptr;
    }
}
}   // namespace ns_AIProcess_MoveToLow

// @f4 0x140e35270
namespace ns_AIProcess_SetActivateReady {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void AIProcess_SetActivateReady(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x57c] = v; }
}   // namespace ns_AIProcess_SetActivateReady

// @f4 0x140e35290
namespace ns_AIProcess_QActivateReady {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset57C(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1404]) {
        return true;
    }
    return false;
}
}   // namespace ns_AIProcess_QActivateReady

// @f4 0x140e352b0
namespace ns_AIProcess_GetReplayDelayArray {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's member at +0x20.  src: reasoned name
struct Part {
    char unknown000[0x20];
    Member member;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    Member* AIProcess_GetReplayDelayArray() const;
};

// The part's member, or the default when there is no part.
Member* Owner::AIProcess_GetReplayDelayArray() const
{
    return part ? &part->member : 0;
}
}   // namespace ns_AIProcess_GetReplayDelayArray

// @f4 0x140e35d50
namespace ns_AIProcess_SetPickNewIdle {
void AIProcess_SetPickNewIdle(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (value1 == 0) {
        return;
    }
    *reinterpret_cast<uint8_t*>(value1 + 0x571) = static_cast<uint8_t>(arg2);
    if (static_cast<uint8_t>(arg2) == 0) {
        return;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (value3 == 0) {
        return;
    }
    *reinterpret_cast<uint8_t*>(value3 + 0x596) = 1;
    return;
}
}   // namespace ns_AIProcess_SetPickNewIdle

// @f4 0x140e35d80
namespace ns_AIProcess_GetPickNewIdle {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x571.  src: reasoned name
struct Part {
    char unknown000[0x571];
    bool flag;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    bool AIProcess_GetPickNewIdle() const;
};

// The part's value, or the default when there is no part.
bool Owner::AIProcess_GetPickNewIdle() const
{
    return part ? part->flag : false;
}
}   // namespace ns_AIProcess_GetPickNewIdle

// @f4 0x140e35da0
namespace ns_AIProcess_ToggleDonotInterruptAnimation {
struct AIProcess_ToggleDonotInterruptAnimation_Target
{
    uint8_t unk00[0x10];
    void* ptr_rdx;
};

struct AIProcess_ToggleDonotInterruptAnimation_Data
{
    uint8_t unk00[0x59c];
    uint8_t flag;
};

extern "C" void AIProcess_ToggleDonotInterruptAnimation(AIProcess_ToggleDonotInterruptAnimation_Target* self)
{
    AIProcess_ToggleDonotInterruptAnimation_Data* data = (AIProcess_ToggleDonotInterruptAnimation_Data*)self->ptr_rdx;
    if (data != nullptr)
    {
        data->flag = (data->flag == 0);
    }
}
}   // namespace ns_AIProcess_ToggleDonotInterruptAnimation

// @f4 0x140e35dd0
namespace ns_AIProcess_GetDonotInterruptAnimation {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x59c.  src: reasoned name
struct Part {
    char unknown000[0x59c];
    bool flag;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    bool AIProcess_GetDonotInterruptAnimation() const;
};

// The part's value, or the default when there is no part.
bool Owner::AIProcess_GetDonotInterruptAnimation() const
{
    return part ? part->flag : false;
}
}   // namespace ns_AIProcess_GetDonotInterruptAnimation

// @f4 0x140e35df0
namespace ns_AIProcess_IsQueueDialogueInterrupt {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x59d.  src: reasoned name
struct Part {
    char unknown000[0x59d];
    bool flag;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    bool AIProcess_IsQueueDialogueInterrupt() const;
};

// The part's value, or the default when there is no part.
bool Owner::AIProcess_IsQueueDialogueInterrupt() const
{
    return part ? part->flag : false;
}
}   // namespace ns_AIProcess_IsQueueDialogueInterrupt

// @f4 0x140e35e10
namespace ns_AIProcess_QueueDialogueInterrupt {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void AIProcess_QueueDialogueInterrupt(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x59d] = v; }
}   // namespace ns_AIProcess_QueueDialogueInterrupt

// @f4 0x140e35e30
namespace ns_AIProcess_SetSkipVoiceEndIdleStop {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void AIProcess_SetSkipVoiceEndIdleStop(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x572] = v; }
}   // namespace ns_AIProcess_SetSkipVoiceEndIdleStop

// @f4 0x140e35e50
namespace ns_AIProcess_GetSkipVoiceEndIdleStop {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x572.  src: reasoned name
struct Part {
    char unknown000[0x572];
    bool flag;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    bool AIProcess_GetSkipVoiceEndIdleStop() const;
};

// The part's value, or the default when there is no part.
bool Owner::AIProcess_GetSkipVoiceEndIdleStop() const
{
    return part ? part->flag : false;
}
}   // namespace ns_AIProcess_GetSkipVoiceEndIdleStop

// @f4 0x140e35e70
namespace ns_AIProcess_SetLastCrippledValue {
// The part's setting at +0x458.  src: reasoned name
struct Part {
    char unknown000[0x458];
    void* setting;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void AIProcess_SetLastCrippledValue(void* value);
};

// Sets the part's setting, if there is a part.
void Owner::AIProcess_SetLastCrippledValue(void* value)
{
    if (part)
        part->setting = value;
}
}   // namespace ns_AIProcess_SetLastCrippledValue

// @f4 0x140e35e90
namespace ns_AIProcess_GetLastCrippledValue {
// The part's value at +0x458.  src: reasoned name
struct Part {
    char unknown000[0x458];
    void* value;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void* AIProcess_GetLastCrippledValue() const;
};

// The part's value, or null when there is no part.
void* Owner::AIProcess_GetLastCrippledValue() const
{
    return part ? part->value : 0;
}
}   // namespace ns_AIProcess_GetLastCrippledValue

// @f4 0x140e35eb0
namespace ns_AIProcess_SetReturnFaceTimer {
// AIProcess_SetReturnFaceTimer: sets the float at +0x544 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    uint64_t unk400;  // 400
    uint64_t unk408;  // 408
    uint64_t unk410;  // 410
    uint64_t unk418;  // 418
    uint64_t unk420;  // 420
    uint64_t unk428;  // 428
    uint64_t unk430;  // 430
    uint64_t unk438;  // 438
    uint64_t unk440;  // 440
    uint64_t unk448;  // 448
    uint64_t unk450;  // 450
    uint64_t unk458;  // 458
    uint64_t unk460;  // 460
    uint64_t unk468;  // 468
    uint64_t unk470;  // 470
    uint64_t unk478;  // 478
    uint64_t unk480;  // 480
    uint64_t unk488;  // 488
    uint64_t unk490;  // 490
    uint64_t unk498;  // 498
    uint64_t unk4A0;  // 4A0
    uint64_t unk4A8;  // 4A8
    uint64_t unk4B0;  // 4B0
    uint64_t unk4B8;  // 4B8
    uint64_t unk4C0;  // 4C0
    uint64_t unk4C8;  // 4C8
    uint64_t unk4D0;  // 4D0
    uint64_t unk4D8;  // 4D8
    uint64_t unk4E0;  // 4E0
    uint64_t unk4E8;  // 4E8
    uint64_t unk4F0;  // 4F0
    uint64_t unk4F8;  // 4F8
    uint64_t unk500;  // 500
    uint64_t unk508;  // 508
    uint64_t unk510;  // 510
    uint64_t unk518;  // 518
    uint64_t unk520;  // 520
    uint64_t unk528;  // 528
    uint64_t unk530;  // 530
    uint64_t unk538;  // 538
    uint32_t unk540;  // 540
    float    value;  // 544
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner* inner;  // 10

    void AIProcess_SetReturnFaceTimer(float a_value);
};

void Object::AIProcess_SetReturnFaceTimer(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace ns_AIProcess_SetReturnFaceTimer

// @f4 0x140e35ed0
namespace ns_AIProcess_GetReturnFaceTimer {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset544(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[337];
    }
    return 0.0f;
}
}   // namespace ns_AIProcess_GetReturnFaceTimer

// @f4 0x140e35ef0
namespace ns_AIProcess_UpdateHoldFaceTimer {
struct TimerOwner;

struct TimedActor {
    uint8_t unk000[0x544];
    float remainingTime;
};

struct TimerOwner {
    uint8_t unk00[0x10];
    TimedActor* actor;
};

extern float appTimer_fDelta;

void Actor_SetFaceToArchetypeExpression(void* target);

void AIProcess_UpdateHoldFaceTimer(TimerOwner* owner, void* target)
{
    if (target == 0)
        return;

    if (owner->actor != 0 && owner->actor->remainingTime > 0.0f)
    {
        owner->actor->remainingTime -= appTimer_fDelta;
        if (0.0f >= owner->actor->remainingTime)
        {
            Actor_SetFaceToArchetypeExpression(target);
            owner->actor->remainingTime = 0.0f;
        }
    }
}
}   // namespace ns_AIProcess_UpdateHoldFaceTimer

// @f4 0x140e35f60
namespace ns_AIProcess_SetTryTalkTimer {
// Sets the float at +0x548 of the object at +0x10, when there is one.

struct Target
{
	uint64_t unk000;  // 000
	uint64_t unk008;  // 008
	uint64_t unk010;  // 010
	uint64_t unk018;  // 018
	uint64_t unk020;  // 020
	uint64_t unk028;  // 028
	uint64_t unk030;  // 030
	uint64_t unk038;  // 038
	uint64_t unk040;  // 040
	uint64_t unk048;  // 048
	uint64_t unk050;  // 050
	uint64_t unk058;  // 058
	uint64_t unk060;  // 060
	uint64_t unk068;  // 068
	uint64_t unk070;  // 070
	uint64_t unk078;  // 078
	uint64_t unk080;  // 080
	uint64_t unk088;  // 088
	uint64_t unk090;  // 090
	uint64_t unk098;  // 098
	uint64_t unk0A0;  // 0A0
	uint64_t unk0A8;  // 0A8
	uint64_t unk0B0;  // 0B0
	uint64_t unk0B8;  // 0B8
	uint64_t unk0C0;  // 0C0
	uint64_t unk0C8;  // 0C8
	uint64_t unk0D0;  // 0D0
	uint64_t unk0D8;  // 0D8
	uint64_t unk0E0;  // 0E0
	uint64_t unk0E8;  // 0E8
	uint64_t unk0F0;  // 0F0
	uint64_t unk0F8;  // 0F8
	uint64_t unk100;  // 100
	uint64_t unk108;  // 108
	uint64_t unk110;  // 110
	uint64_t unk118;  // 118
	uint64_t unk120;  // 120
	uint64_t unk128;  // 128
	uint64_t unk130;  // 130
	uint64_t unk138;  // 138
	uint64_t unk140;  // 140
	uint64_t unk148;  // 148
	uint64_t unk150;  // 150
	uint64_t unk158;  // 158
	uint64_t unk160;  // 160
	uint64_t unk168;  // 168
	uint64_t unk170;  // 170
	uint64_t unk178;  // 178
	uint64_t unk180;  // 180
	uint64_t unk188;  // 188
	uint64_t unk190;  // 190
	uint64_t unk198;  // 198
	uint64_t unk1A0;  // 1A0
	uint64_t unk1A8;  // 1A8
	uint64_t unk1B0;  // 1B0
	uint64_t unk1B8;  // 1B8
	uint64_t unk1C0;  // 1C0
	uint64_t unk1C8;  // 1C8
	uint64_t unk1D0;  // 1D0
	uint64_t unk1D8;  // 1D8
	uint64_t unk1E0;  // 1E0
	uint64_t unk1E8;  // 1E8
	uint64_t unk1F0;  // 1F0
	uint64_t unk1F8;  // 1F8
	uint64_t unk200;  // 200
	uint64_t unk208;  // 208
	uint64_t unk210;  // 210
	uint64_t unk218;  // 218
	uint64_t unk220;  // 220
	uint64_t unk228;  // 228
	uint64_t unk230;  // 230
	uint64_t unk238;  // 238
	uint64_t unk240;  // 240
	uint64_t unk248;  // 248
	uint64_t unk250;  // 250
	uint64_t unk258;  // 258
	uint64_t unk260;  // 260
	uint64_t unk268;  // 268
	uint64_t unk270;  // 270
	uint64_t unk278;  // 278
	uint64_t unk280;  // 280
	uint64_t unk288;  // 288
	uint64_t unk290;  // 290
	uint64_t unk298;  // 298
	uint64_t unk2A0;  // 2A0
	uint64_t unk2A8;  // 2A8
	uint64_t unk2B0;  // 2B0
	uint64_t unk2B8;  // 2B8
	uint64_t unk2C0;  // 2C0
	uint64_t unk2C8;  // 2C8
	uint64_t unk2D0;  // 2D0
	uint64_t unk2D8;  // 2D8
	uint64_t unk2E0;  // 2E0
	uint64_t unk2E8;  // 2E8
	uint64_t unk2F0;  // 2F0
	uint64_t unk2F8;  // 2F8
	uint64_t unk300;  // 300
	uint64_t unk308;  // 308
	uint64_t unk310;  // 310
	uint64_t unk318;  // 318
	uint64_t unk320;  // 320
	uint64_t unk328;  // 328
	uint64_t unk330;  // 330
	uint64_t unk338;  // 338
	uint64_t unk340;  // 340
	uint64_t unk348;  // 348
	uint64_t unk350;  // 350
	uint64_t unk358;  // 358
	uint64_t unk360;  // 360
	uint64_t unk368;  // 368
	uint64_t unk370;  // 370
	uint64_t unk378;  // 378
	uint64_t unk380;  // 380
	uint64_t unk388;  // 388
	uint64_t unk390;  // 390
	uint64_t unk398;  // 398
	uint64_t unk3A0;  // 3A0
	uint64_t unk3A8;  // 3A8
	uint64_t unk3B0;  // 3B0
	uint64_t unk3B8;  // 3B8
	uint64_t unk3C0;  // 3C0
	uint64_t unk3C8;  // 3C8
	uint64_t unk3D0;  // 3D0
	uint64_t unk3D8;  // 3D8
	uint64_t unk3E0;  // 3E0
	uint64_t unk3E8;  // 3E8
	uint64_t unk3F0;  // 3F0
	uint64_t unk3F8;  // 3F8
	uint64_t unk400;  // 400
	uint64_t unk408;  // 408
	uint64_t unk410;  // 410
	uint64_t unk418;  // 418
	uint64_t unk420;  // 420
	uint64_t unk428;  // 428
	uint64_t unk430;  // 430
	uint64_t unk438;  // 438
	uint64_t unk440;  // 440
	uint64_t unk448;  // 448
	uint64_t unk450;  // 450
	uint64_t unk458;  // 458
	uint64_t unk460;  // 460
	uint64_t unk468;  // 468
	uint64_t unk470;  // 470
	uint64_t unk478;  // 478
	uint64_t unk480;  // 480
	uint64_t unk488;  // 488
	uint64_t unk490;  // 490
	uint64_t unk498;  // 498
	uint64_t unk4A0;  // 4A0
	uint64_t unk4A8;  // 4A8
	uint64_t unk4B0;  // 4B0
	uint64_t unk4B8;  // 4B8
	uint64_t unk4C0;  // 4C0
	uint64_t unk4C8;  // 4C8
	uint64_t unk4D0;  // 4D0
	uint64_t unk4D8;  // 4D8
	uint64_t unk4E0;  // 4E0
	uint64_t unk4E8;  // 4E8
	uint64_t unk4F0;  // 4F0
	uint64_t unk4F8;  // 4F8
	uint64_t unk500;  // 500
	uint64_t unk508;  // 508
	uint64_t unk510;  // 510
	uint64_t unk518;  // 518
	uint64_t unk520;  // 520
	uint64_t unk528;  // 528
	uint64_t unk530;  // 530
	uint64_t unk538;  // 538
	uint64_t unk540;  // 540
	float value;  // 548
};

struct Holder
{
	void AIProcess_SetTryTalkTimer(float a_value);

	uint64_t unk00;   // 00
	uint64_t unk08;   // 08
	Target* target;   // 10
};

void Holder::AIProcess_SetTryTalkTimer(float a_value)
{
	if (target)
		target->value = a_value;
}
}   // namespace ns_AIProcess_SetTryTalkTimer

// @f4 0x140e35f80
namespace ns_AIProcess_GetTryTalkTimer {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x548.  src: reasoned name
struct Part {
    char unknown000[0x548];
    float value;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    float AIProcess_GetTryTalkTimer() const;
};

// The part's value, or the default when there is no part.
float Owner::AIProcess_GetTryTalkTimer() const
{
    return part ? part->value : -1.0f;
}
}   // namespace ns_AIProcess_GetTryTalkTimer

// @f4 0x140e35fb0
namespace ns_AIProcess_SetTryTalkAmount {
struct AIProcess_SetTryTalkAmount_Data
{
    uint8_t  unk000[0x54c];
    uint16_t value; // 0x54c
};

// Reasoned: updates the 16-bit value of the optional data at 0x10.
struct AIProcess_SetTryTalkAmount_Owner
{
    void AIProcess_SetTryTalkAmount(uint16_t v);

    uint8_t        unk00[0x10];
    AIProcess_SetTryTalkAmount_Data* data; // 0x10
};

void AIProcess_SetTryTalkAmount_Owner::AIProcess_SetTryTalkAmount(uint16_t v)
{
    if (data)
        data->value = v;
}
}   // namespace ns_AIProcess_SetTryTalkAmount

// @f4 0x140e35fd0
namespace ns_AIProcess_GetTryTalkAmount {
struct AIProcess_GetTryTalkAmount_Data
{
    uint8_t  unk000[0x54c];
    uint16_t value; // 0x54c
};

// Reasoned: the 16-bit value of the data at 0x10, or 0.
struct AIProcess_GetTryTalkAmount_Owner
{
    uint16_t AIProcess_GetTryTalkAmount() const;

    uint8_t             unk00[0x10];
    AIProcess_GetTryTalkAmount_Data* data; // 0x10
};

uint16_t AIProcess_GetTryTalkAmount_Owner::AIProcess_GetTryTalkAmount() const
{
    uint16_t result = 0;
    if (data)
        result = data->value;
    return result;
}
}   // namespace ns_AIProcess_GetTryTalkAmount

// @f4 0x140e36080
namespace ns_AIProcess_SetLastSeenLocation {
void AIProcess_SetLastSeenLocation(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (!(value1 == 0)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg2);
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        *reinterpret_cast<uint32_t*>(value3 + 0xe8) = value2;
        const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg2 + 0x4);
        *reinterpret_cast<uint32_t*>(value3 + 0xec) = value5;
        const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
        *reinterpret_cast<uint32_t*>(value3 + 0xf0) = value7;
    }
}
}   // namespace ns_AIProcess_SetLastSeenLocation

// @f4 0x140e360b0
namespace ns_AIProcess_GetLastSeenLocation {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" uint64_t AIProcess_GetLastSeenLocation(TargetStruct* self)
{
    if (self->unk10 != 0)
    {
        return self->unk08 + 0xe8;
    }

    return 0;
}
}   // namespace ns_AIProcess_GetLastSeenLocation

// @f4 0x140e368f0
namespace ns_AIProcess_SetDoingSayTo {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void AIProcess_SetDoingSayTo(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x584] = v; }
}   // namespace ns_AIProcess_SetDoingSayTo

// @f4 0x140e374c0
namespace ns_AIProcess_CallVampireFeedAttack {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0xbc];
    unsigned char mbc; // +0xbc
};

struct Object2
{
    uint8_t pad0[0x1a];
    unsigned char m1a; // +0x1a
};

struct Object3
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern void* pPlayer_2;
void* BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void*, void*);
void* Actor_Kill(void*, void*, float, unsigned char, unsigned char);
void* SandmanKill_NotifyOfSandmanKill();

void AIProcess_CallVampireFeedAttack(Object* apArg1, void* apArg2)
{
    Object2* tmp;
    tmp = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&apArg1->mbc, &tmp);
    void* value11 = 0;
    void* value12 = tmp;
    if (tmp != 0)
    {
        void* value6 = (tmp->m1a == 0x41 ? tmp : 0);
        Object3* value7 = (Object3*)tmp;
        if ((tmp->m1a == 0x41 ? tmp : 0) != 0)
        {
            void* value2 = (tmp->m1a == 0x41 ? tmp : 0);
            void* value3 = tmp;
            Actor_Kill((tmp->m1a == 0x41 ? tmp : 0), apArg2, 0.0f, 1, 0);
            if ((void*)apArg2 == (void*)pPlayer_2)
            {
                SandmanKill_NotifyOfSandmanKill();
            }
            value6 = value2;
            value7 = (Object3*)value3;
        }
        Object4* sub = (Object4*)&value7->m20;
        long result4 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result4 - 1) & 0x3ff) == 0)
        {
            sub->vf1();
        }
        value11 = value6;
        value12 = value7;
    }
}
}   // namespace ns_AIProcess_CallVampireFeedAttack

// @f4 0x140e37560
namespace ns_AIProcess_ProcessCannibal {
extern const unsigned BSUntypedPointerHandle_21_5_hNull;
class BSHandleRefObject : public NiRefObject {
public:
  void DecRefCount() throw() {
    unsigned remaining =
        _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
class TESBoundObject;
class BGSAction;
class TESPackage;
class AIProcess;
class __declspec(align(16)) NiPoint3A : public NiPoint3 {};
struct OBJ_REFR {
  NiPoint3A Angle, Location;
  TESBoundObject *pObjectReference;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceComponents[0x90];
  OBJ_REFR data;
  bool TestFlag(unsigned bit) const { return ((iFormFlags >> bit) & 1) != 0; }
  void ReenableInputForPlayer();
  bool GetEditorDead() const;
};
class Actor : public TESObjectREFR {
public:
  char actorComponents[0x134 - 0xf0];
  unsigned bReanimating : 1;
  unsigned nWeaponState : 3;
  int GetWeaponState() const { return nWeaponState; }
  char actorData[0x300 - 0x138];
  AIProcess *pCurrentProcess;
  struct Methods {
    void *actorMethods[201];
    void (*DrawWeaponMagicHands)(Actor *, bool);
  };
  void DrawWeaponMagicHands(bool draw) {
    (*reinterpret_cast<Methods **>(this))->DrawWeaponMagicHands(this, draw);
  }
  bool PerformAction(BGSAction *, TESObjectREFR *);
  void SetHasBeenEaten(bool);
  void AttackAlarm(Actor *, bool);
};
class PlayerCharacter : public Actor {
public:
  void SetAIControlledPackage(bool);
};
class PlayerCamera {
public:
  void StopTempForced3rdPerson();
};
extern PlayerCharacter *pPlayer_2;
extern Actor *TESObjectREFR_pPlayerRefr;
extern PlayerCamera *BSTSingletonSDMBase_pinstanceS_6;
namespace CorpseEaten {
void NotifyOfCorpseEaten();
}
extern BGSAction *AnimationSystemUtils_GetDefaultObjectForActionPerkCannibal();
template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  explicit NiPointer(T *object) : m_pObject(object) {
    if (object)
      object->IncRefCount();
  }
  NiPointer(const NiPointer &rhs) : m_pObject(rhs.m_pObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    if (m_pObject != apObject) {
      T *pOld = m_pObject;
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(BSUntypedPointerHandle_21_5_hNull) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager
    : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5>> {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut);
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut);
};
// @f4-second-body 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    ReferenceHandles;

struct HighProcessData {
  char processState[0x17c];
  float fActivationHeight;
  char animationAndIdleState[0x571 - 0x180];
  bool bPlayIdle;
};
class AIProcess {
public:
  void *lowAndMiddleData[2];
  HighProcessData *pHigh;
  char packageState[0xbc - 0x18];
  ObjectHandle hTarget;
  void ProcessCannibal(Actor *apActor) throw();
  bool SetTargetForPackage(Actor *);
  bool GetCurrentActionComplete() const;
  void SetCurrentActionComplete(bool);
  void AddToProcedureIndexRunning(Actor *, int);
  void SetRunOncePackage(TESPackage *, Actor *);
  bool StopCurrentIdle(Actor &, bool, bool);
};
// src: PC_PDB_2019 0x140e37560
void AIProcess::ProcessCannibal(Actor *apActor) throw() {
  if (!pHigh)
    return;
  if (apActor->nWeaponState) {
    apActor->DrawWeaponMagicHands(false);
    return;
  }
  NiPointer<TESObjectREFR> sptarget;
  ReferenceHandles::GetSmartPointer(hTarget, sptarget);
  if (!sptarget) {
    SetTargetForPackage(apActor);
    ReferenceHandles::GetSmartPointer(hTarget, sptarget);
  }
  if (sptarget && !sptarget.m_pObject->TestFlag(11) &&
      !sptarget.m_pObject->TestFlag(5)) {
    if (apActor->GetWeaponState() >= 3)
      apActor->DrawWeaponMagicHands(false);
    Actor *target = sptarget.m_pObject->cFormType == 0x41
                        ? static_cast<Actor *>(sptarget.m_pObject)
                        : 0;
    if (!GetCurrentActionComplete()) {
      if (pHigh)
        pHigh->fActivationHeight =
            sptarget.m_pObject->data.Location.z - apActor->data.Location.z;
      if (apActor->PerformAction(AnimationSystemUtils_GetDefaultObjectForActionPerkCannibal(), target)) {
        if (apActor == TESObjectREFR_pPlayerRefr)
          CorpseEaten::NotifyOfCorpseEaten();
        if (target)
          target->SetHasBeenEaten(true);
        SetCurrentActionComplete(true);
        if (pHigh)
          pHigh->bPlayIdle = false;
        if (pHigh)
          pHigh->fActivationHeight = 0;
      }
    } else if (pHigh && pHigh->bPlayIdle) {
      AddToProcedureIndexRunning(apActor, 1);
      pPlayer_2->ReenableInputForPlayer();
      if (target) {
        if (!target->GetEditorDead()) {
          target->AttackAlarm(apActor, false);
          target->pCurrentProcess->SetRunOncePackage(0, target);
        }
        apActor->pCurrentProcess->SetRunOncePackage(0, pPlayer_2);
        pPlayer_2->SetAIControlledPackage(false);
        BSTSingletonSDMBase_pinstanceS_6->StopTempForced3rdPerson();
      }
    }
  } else {
    apActor->pCurrentProcess->StopCurrentIdle(*apActor, true, true);
    AddToProcedureIndexRunning(apActor, 1);
    apActor->pCurrentProcess->SetRunOncePackage(0, pPlayer_2);
    pPlayer_2->SetAIControlledPackage(false);
  }
}
}   // namespace ns_AIProcess_ProcessCannibal

// @f4 0x140e37830
namespace ns_AIProcess_ClearDialogTarget {
extern "C" {
    extern uint32_t BSUntypedPointerHandle_21_5_hNull;
}

struct AIProcess_ClearDialogTarget_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void AIProcess_ClearDialogTarget(AIProcess_ClearDialogTarget_Struct* self)
{
    uint64_t rdx = self->unk10;

    if (rdx != 0)
    {
        uint32_t val = BSUntypedPointerHandle_21_5_hNull;
        uint32_t* target = (uint32_t*)rdx;
        target[0x440 / 4] = val;
    }
}
}   // namespace ns_AIProcess_ClearDialogTarget

// @f4 0x140e37850
namespace ns_AIProcess_GetSandboxLocation {
// AIProcess_GetSandboxLocation: returns the value at +0x70 of the linked object, or null without one.

struct LinkedObject
{
    unsigned char pad00[0x70];
    void* value;
};

struct LinkHolder
{
    void* AIProcess_GetSandboxLocation() const;

    unsigned char pad00[0x10];
    LinkedObject* linked;
};

void* LinkHolder::AIProcess_GetSandboxLocation() const
{
    LinkedObject* object = linked;
    if (object) {
        return object->value;
    }
    return object;
}
}   // namespace ns_AIProcess_GetSandboxLocation

// @f4 0x140e37870
namespace ns_AIProcess_SetSandboxLocation {
// The part's setting at +0x70.  src: reasoned name
struct Part {
    char unknown000[0x70];
    void* setting;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void AIProcess_SetSandboxLocation(void* value);
};

// Sets the part's setting, if there is a part.
void Owner::AIProcess_SetSandboxLocation(void* value)
{
    if (part)
        part->setting = value;
}
}   // namespace ns_AIProcess_SetSandboxLocation

// @f4 0x140e37890
namespace ns_AIProcess_GetSocialTalkTimer {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset384(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[225];
    }
    return 0.0f;
}
}   // namespace ns_AIProcess_GetSocialTalkTimer

// @f4 0x140e378b0
namespace ns_AIProcess_SetSocialTalkTimer {
// AIProcess_SetSocialTalkTimer: sets the float at +0x384 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint32_t unk380;  // 380
    float    value;  // 384
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner* inner;  // 10

    void AIProcess_SetSocialTalkTimer(float a_value);
};

void Object::AIProcess_SetSocialTalkTimer(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace ns_AIProcess_SetSocialTalkTimer

// @f4 0x140e378d0
namespace ns_AIProcess_GetDetectAlert {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset573(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1395]) {
        return true;
    }
    return false;
}
}   // namespace ns_AIProcess_GetDetectAlert

// @f4 0x140e378f0
namespace ns_AIProcess_SetDetectAlert {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void AIProcess_SetDetectAlert(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x573] = v; }
}   // namespace ns_AIProcess_SetDetectAlert

// @f4 0x140e37910
namespace ns_AIProcess_SetFistsDrawn {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void AIProcess_SetFistsDrawn(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x58b] = v; }
}   // namespace ns_AIProcess_SetFistsDrawn

// @f4 0x140e37e80
namespace ns_AIProcess_ResetSearchChatterTimer {
// The part's setting at +0x36c.  src: reasoned name
struct Part {
    char unknown000[0x36c];
    uint32_t setting;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void AIProcess_ResetSearchChatterTimer();
};

// Sets the part's setting to 2139095039, if there is a part.
void Owner::AIProcess_ResetSearchChatterTimer()
{
    if (part)
        part->setting = 2139095039;
}
}   // namespace ns_AIProcess_ResetSearchChatterTimer

// @f4 0x140e37ea0
namespace ns_AIProcess_GetActorsDetectionEvent {
struct LinkedData
{
    uint8_t unk000[0x4b8];
    void* target;  // 0x4b8
};

struct DataHolder
{
    void* unk00;
    void* unk08;
    LinkedData* data;  // 0x10
};

// Returns the target of the holder's data, or null when there is no data.
void* AIProcess_GetActorsDetectionEvent(const DataHolder* holder)
{
    LinkedData* data = holder->data;
    return data ? data->target : 0;
}
}   // namespace ns_AIProcess_GetActorsDetectionEvent

// @f4 0x140e38000
namespace ns_AIProcess_RemoveDetectionEvent {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Cls {
    uint8_t unk00[0x10];
    uint8_t* unk10;
};

extern "C" void AIProcess_RemoveDetectionEvent(Cls* self)
{
    uint8_t* rax = self->unk10;
    if (rax == nullptr) {
        return;
    }
    void* rbx = *reinterpret_cast<void**>(rax + 0x4b8);
    if (rbx == nullptr) {
        return;
    }
    *reinterpret_cast<void**>(rax + 0x4b8) = nullptr;
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rbx, false);
}
}   // namespace ns_AIProcess_RemoveDetectionEvent

// @f4 0x140e38070
namespace ns_AIProcess_CheckForExpiredDetectionEvent {
extern float AITimer_fTimer;
extern float fDetectionEventExpireTime_uValue_str;

struct FadeNode
{
    char pad00[0x10];
    float fadeValue;
};

struct ActorOwner
{
    char pad00[0x10];
    void* unk10;
};

// src: RTTI
struct Actor
{
    char pad00[0x4b8];
    FadeNode* fadeNode;
};

void AIProcess_RemoveDetectionEvent(ActorOwner* owner);

void AIProcess_CheckForExpiredDetectionEvent(ActorOwner* owner)
{
    Actor* actor = (Actor*)owner->unk10;
    if (actor == NULL)
        return;
    FadeNode* fadeNode = actor->fadeNode;
    if (fadeNode == NULL)
        return;
    float diff = AITimer_fTimer - fadeNode->fadeValue;
    if (diff > fDetectionEventExpireTime_uValue_str)
        AIProcess_RemoveDetectionEvent(owner);
}
}   // namespace ns_AIProcess_CheckForExpiredDetectionEvent

// @f4 0x140e380b0
namespace ns_AIProcess_ResetDelayTimer {
// The part's setting at +0x398.  src: reasoned name
struct Part {
    char unknown000[0x398];
    uint32_t setting;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void AIProcess_ResetDelayTimer();
};

// Sets the part's setting to 0, if there is a part.
void Owner::AIProcess_ResetDelayTimer()
{
    if (part)
        part->setting = 0;
}
}   // namespace ns_AIProcess_ResetDelayTimer

// @f4 0x140e380d0
namespace ns_AIProcess_ResetTalkTimer {
extern "C" {
    extern float fAItalktoNPCtimer_uValue_str;
}

struct AIProcess_ResetTalkTimer_Object {
    uint8_t unk00[0x10];
    void* ptr;
};

extern "C" void AIProcess_ResetTalkTimer(AIProcess_ResetTalkTimer_Object* self) {
    void* target = self->ptr;

    if (target != nullptr) {
        float val = fAItalktoNPCtimer_uValue_str;
        *reinterpret_cast<float*>(static_cast<uint8_t*>(target) + 0x364) = val;
    }
}
}   // namespace ns_AIProcess_ResetTalkTimer

// @f4 0x140e38100
namespace ns_AIProcess_ClearSubGraphs {
class Actor;
struct SubgraphHandle;

class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    uint32_t capacity;
};

template <class T, unsigned int InlineCount>
class BSTSmallArray;

template <>
class BSTSmallArray<SubgraphHandle, 2> {
public:
    const void* Data() const
    {
        return (allocator.capacity & 0x80000000u) ? storage.inlineData : storage.heapData;
    }

    void Clear()
    {
        if (Data()) {
            allocator.Deallocate();
            size = 0;
        }
    }

    BSTSmallArrayHeapAllocatorCore allocator;
    union Storage {
        void* heapData;
        uint64_t inlineData[2];
    } storage;
    uint32_t size;
};

namespace BGSAnimationSystemUtils {
void ReleaseSubGraph(const Actor& actor, BSTSmallArray<SubgraphHandle, 2>& subgraphs, bool releaseAssets);
}

struct SubgraphArray : BSTArrayHeapAllocator, BSTArrayBase {
    BSTSmallArray<SubgraphHandle, 2>& operator[](uint32_t index)
    {
        return static_cast<BSTSmallArray<SubgraphHandle, 2>*>(data)[index];
    }
};

struct MiddleHighProcessData {
    char reserved[0x2b8];
    SubgraphArray subgraphs;
    BSTSmallArray<SubgraphHandle, 2> activeSubgraphs;
    BSTSmallArray<SubgraphHandle, 2> previousSubgraphs;
    BSTSmallArray<SubgraphHandle, 2> queuedSubgraphs;
    BSTSmallArray<SubgraphHandle, 2> pendingSubgraphs;
};

class AIProcess {
public:
    void ClearSubGraphs(const Actor& actor, bool releaseAssets);

    void* high;
    MiddleHighProcessData* middleHigh;
};

// src: PC_PDB_2019 0x140e38100
void AIProcess::ClearSubGraphs(const Actor& actor, bool releaseAssets)
{
    if (middleHigh) {
        for (uint32_t index = 0; index < middleHigh->subgraphs.size; ++index) {
            if (middleHigh->subgraphs[index].size != 0) {
                BGSAnimationSystemUtils::ReleaseSubGraph(actor, middleHigh->subgraphs[index], releaseAssets);
            }
        }
        middleHigh->activeSubgraphs.Clear();
        middleHigh->previousSubgraphs.Clear();
        middleHigh->queuedSubgraphs.Clear();
        middleHigh->pendingSubgraphs.Clear();
    }
}
}   // namespace ns_AIProcess_ClearSubGraphs

// @f4 0x140e38270
namespace ns_AIProcess_SetPreloadedInitialSubgraphs {
void BGSAnimationSystemUtils_ReleaseSubGraph(uint64_t, uint64_t, uint8_t);
void BSTArray_CopyTo_AIProcess_High_2(uint64_t, uint64_t);
void BSTArray_CopyTo_BSTArray_SubgraphIdentifier_BSTSmallArrayHeapAllocator_16(uint64_t, uint64_t);
void BGSAnimationSystemUtils_AddSubgraphIdleManagerRootsToProcess_BGSAnimationSystemUtils(uint64_t, uint64_t);

void AIProcess_SetPreloadedInitialSubgraphs(int64_t argument1,uint64_t argument2,int64_t argument3)

{
  uint64_t value1;
  int64_t value2;
  int64_t value3;

  value1 = *(uint64_t *)(argument3 + 0x30);
  if (*(int64_t *)(argument1 + 8) != 0) {
    value2 = *(int64_t *)(*(int64_t *)(argument1 + 8) + 0x2b8);
    if (*(int *)(value2 + 0x18) != 0) {
      BGSAnimationSystemUtils_ReleaseSubGraph((uint64_t)(argument2),(uint64_t)(value2),(uint8_t)(1));
    }
    BSTArray_CopyTo_AIProcess_High_2((uint64_t)(value1),(uint64_t)(*(uint64_t *)(*(int64_t *)(argument1 + 8) + 0x2b8)));
    BSTArray_CopyTo_BSTArray_SubgraphIdentifier_BSTSmallArrayHeapAllocator_16((uint64_t)(argument3 + 0xf0),(uint64_t)(*(int64_t *)(argument1 + 8) + 0x2d0));
  }
  value2 = *(int64_t *)(argument3 + 0x30);
  if (*(int64_t *)(argument1 + 8) != 0) {
    value3 = *(int64_t *)(*(int64_t *)(argument1 + 8) + 0x2b8);
    if (*(int *)(value3 + 0x58) != 0) {
      BGSAnimationSystemUtils_ReleaseSubGraph((uint64_t)(argument2),(uint64_t)(value3 + 0x40),(uint8_t)(1));
    }
    BSTArray_CopyTo_AIProcess_High_2((uint64_t)(value2 + 0x40),(uint64_t)(*(int64_t *)(*(int64_t *)(argument1 + 8) + 0x2b8) + 0x40));
    BSTArray_CopyTo_BSTArray_SubgraphIdentifier_BSTSmallArrayHeapAllocator_16((uint64_t)(argument3 + 0x110),(uint64_t)(*(int64_t *)(argument1 + 8) + 0x310));
  }
  BGSAnimationSystemUtils_AddSubgraphIdleManagerRootsToProcess_BGSAnimationSystemUtils((uint64_t)(argument3 + 0x48),(uint64_t)(argument1));
  BGSAnimationSystemUtils_AddSubgraphIdleManagerRootsToProcess_BGSAnimationSystemUtils((uint64_t)(argument3 + 0x80),(uint64_t)(argument1));
  *(uint8_t *)(argument3 + 0x154) = 1;
  return;
}
}   // namespace ns_AIProcess_SetPreloadedInitialSubgraphs

// @f4 0x140e384c0
namespace ns_AIProcess_LoadInitialSubGraphs {
struct Object;
struct Arg1;
struct Local8;

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
};

struct Arg1
{
	char pad00[0xb8];
	unsigned __int64 ub8;
};

struct Local8
{
	unsigned int u0;
	char pad04[0x4];
};

extern unsigned __int64 tes_2;
unsigned int TES_GetCellPriority(unsigned __int64, unsigned __int64, unsigned int);
unsigned char LoadInitialSubgraphsHelper_AIProcess_High(Arg1*, unsigned __int64, void*, unsigned __int64);

unsigned char AIProcess_LoadInitialSubGraphs(Object* apThis, Arg1* apArg1, unsigned __int64 auiArg2)
{
	Local8 kLocal8;
	if (apThis->u8)
	{
	unsigned int r0 = TES_GetCellPriority(tes_2, apArg1->ub8, 0);
	unsigned __int64 v0 = apThis->u8;
	kLocal8.u0 = (unsigned int)r0;
	unsigned char r1 = LoadInitialSubgraphsHelper_AIProcess_High(apArg1, auiArg2, &kLocal8, v0);
	return (unsigned char)r1;
	}
	return 0;
}
}   // namespace ns_AIProcess_LoadInitialSubGraphs

// @f4 0x140e386a0
namespace ns_AIProcess_AreInitialSubGraphsLoaded {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x2b8];
    Object3* m2b8; // +0x2b8
};

struct Object3
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
    uint8_t pad41[0x5f];
    unsigned char ma0; // +0xa0
};

unsigned char BGSAnimationSystemUtils_IsAnimationSubGraphLoaded(void*, void*, void*);

bool AIProcess_AreInitialSubGraphsLoaded(Object* apArg1, void* apArg2, int apArg3)
{
    if (apArg1->m8 != 0)
    {
        Object3* hoist0 = apArg1->m8->m2b8;
        if ((BGSAnimationSystemUtils_IsAnimationSubGraphLoaded(apArg2, hoist0, &apArg3)) != 0)
        {
            if ((BGSAnimationSystemUtils_IsAnimationSubGraphLoaded(apArg2, &apArg1->m8->m2b8->m40, &apArg3)) != 0)
            {
                if ((BGSAnimationSystemUtils_IsAnimationSubGraphLoaded(apArg2, &apArg1->m8->m2b8->ma0, &apArg3)) != 0)
                {
                    return true;
                }
            }
        }
        return false;
    }
    return true;
}
}   // namespace ns_AIProcess_AreInitialSubGraphsLoaded

// @f4 0x140e38740
namespace ns_AIProcess_LoadInstantInteractionAnimations {
// addr: 0x140e38740
// src: reasoned from PC_PDB_2019 0x140e38740 (AIProcess::LoadInstantInteractionAnimations)

class NiPoint3;
class TESObjectCELL;
class SubgraphHandleArray;

enum IO_TASK_PRIORITY { kPriorityDefault = 0 };
enum Role { kRoleFurniture = 2 };

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis() throw();

    long m_uiRefCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

class IKeywordFormBase {
public:
    void* vtbl;
};

class TESObjectREFR {
public:
    char pad00[0x20];
    BSHandleRefObject handleRef;    // 0x20
    char pad30[0x20];
    IKeywordFormBase keywordForm;   // 0x50
    char pad58[0x60];
    TESObjectCELL* pParentCell;     // 0xb8
    char padC0[0x74];
    unsigned int uiFormFlags;                 // 0x134
};

class Actor_140e38740 : public TESObjectREFR {
public:
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->handleRef.DecRefCount();
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

struct BSPointerHandle {
    unsigned int uiHandle;
};

// GetSmartPointer
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(const BSPointerHandle& arHandle, TESObjectREFR*& arOut) throw();

class TES {
public:
    IO_TASK_PRIORITY TES_GetCellPriority(const TESObjectCELL* apCell, NiPoint3* apPos) throw(); // GetCellPriority
};

extern TES* tes_2;

// RequestAnimationSubGraph
bool BGSAnimationSystemUtils_RequestAnimationSubGraph_BGSAnimationSystemUtils(const Actor_140e38740& arActor, const Role& arRole,
                   const IKeywordFormBase& arKeyword, const IO_TASK_PRIORITY& arPriority,
                   SubgraphHandleArray& arHandles) throw();
// InitializeActorInstant
bool BGSAnimationSystemUtils_InitializeActorInstant(Actor_140e38740& arActor, bool abInstant) throw();

struct HighProcessData {
    char pad000[0xa0];
    char subGraphs[0x20]; // 0xa0
};

struct MiddleHighProcessData {
    char pad000[0x2b8];
    HighProcessData* pHighData;     // 0x2b8
    char pad2c0[0x3a4 - 0x2c0];
    BSPointerHandle hFurniture;     // 0x3a4
    char pad3a8[0x4b8 - 0x3a8];
    bool bInstantInteractionLoaded;           // 0x4b8
};

class AIProcess_140e38740 {
public:
    bool AIProcess_LoadInstantInteractionAnimations(Actor_140e38740& arActor);
    void* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh; // 0x08
};

bool AIProcess_140e38740::AIProcess_LoadInstantInteractionAnimations(Actor_140e38740& arActor)
{
    bool bloaded = false;
    if (pMiddleHigh) {
        TESObjectREFR* pfurniture = 0;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(pMiddleHigh->hFurniture, pfurniture);
        IO_TASK_PRIORITY epriority = tes_2->TES_GetCellPriority(arActor.pParentCell, 0);
        NiPointer<TESObjectREFR> spfurniture;
        spfurniture.m_pObject = pfurniture;
        if (spfurniture) {
            if (BGSAnimationSystemUtils_RequestAnimationSubGraph_BGSAnimationSystemUtils(arActor, kRoleFurniture, spfurniture->keywordForm, epriority,
                              *(SubgraphHandleArray*)pMiddleHigh->pHighData->subGraphs)) {
                pMiddleHigh->bInstantInteractionLoaded = true;
                bloaded = true;
            }
        }
    }
    if (!bloaded) {
        if (BGSAnimationSystemUtils_InitializeActorInstant(arActor, true))
            bloaded = (arActor.uiFormFlags & 0xc0000) == 0x80000;
    }
    return bloaded;
}
}   // namespace ns_AIProcess_LoadInstantInteractionAnimations

// @f4 0x140e38a80
namespace ns_AIProcess_IsInstantInteractionInProgress {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt8Offset4B8(const uint8_t* const* fields) {
    const uint8_t* values = fields[1];
    if (values && values[1208]) {
        return true;
    }
    return false;
}
}   // namespace ns_AIProcess_IsInstantInteractionInProgress

// @f4 0x140e38aa0
namespace ns_AIProcess_IsCurrentFurnitureSubgraphFinishedLoading {
class TESObjectCELL;
class NiPoint3;
enum IO_TASK_PRIORITY : int;
class TES {
public:
    IO_TASK_PRIORITY GetCellPriority(const TESObjectCELL*, NiPoint3*);
};
extern TES* tes_2;

template <class T>
inline const T& FieldAt(const void* object, size_t offset)
{
    return *reinterpret_cast<const T*>(static_cast<const char*>(object) + offset);
}

class TESObjectREFR {
public:
    TESObjectCELL* GetParentCell() const { return FieldAt<TESObjectCELL*>(this, 0xb8); }
};
class Actor : public TESObjectREFR {};
struct SubgraphHandle { uint64_t value; };
template <class T, unsigned N>
struct SmallArrayStorage {
    uint32_t capacityAndFlags;
    union { T* heap; T local[N]; } storage;
};
template <class T, unsigned N>
class BSTSmallArray : public SmallArrayStorage<T, N>, public BSTArrayBase {};
typedef BSTSmallArray<SubgraphHandle, 2> SubgraphHandles;
namespace BGSAnimationSystemUtils {
    bool IsAnimationSubGraphLoaded(const Actor&, const SubgraphHandles&, const IO_TASK_PRIORITY&);
}

struct ActorSubgraphs {
    const SubgraphHandles& CurrentFurniture() const { return FieldAt<SubgraphHandles>(this, 0xa0); }
};
struct MiddleHighProcessData {
    const ActorSubgraphs* Subgraphs() const { return FieldAt<ActorSubgraphs*>(this, 0x2b8); }
};
class AIProcess {
public:
    bool IsCurrentFurnitureSubgraphFinishedLoading(const Actor&) const;
private:
    class MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
};

static inline bool IsSubgraphLoaded(const Actor& actor, const SubgraphHandles& handles, IO_TASK_PRIORITY priority)
{
    return handles.size && BGSAnimationSystemUtils::IsAnimationSubGraphLoaded(actor, handles, priority);
}

// src: PC_PDB_2019 0x140e38aa0
bool AIProcess::IsCurrentFurnitureSubgraphFinishedLoading(const Actor& actor) const
{
    if (const MiddleHighProcessData* middleHigh = pMiddleHigh) {
        const SubgraphHandles& furniture = middleHigh->Subgraphs()->CurrentFurniture();
        if (IsSubgraphLoaded(actor, furniture, tes_2->GetCellPriority(actor.GetParentCell(), 0)))
            return true;
    }
    return false;
}
}   // namespace ns_AIProcess_IsCurrentFurnitureSubgraphFinishedLoading

// @f4 0x140e38b20
namespace ns_AIProcess_IsDefaultSubgraphFinishedLoading {
class NiPoint3;
enum IO_TASK_PRIORITY : int;
class TES {
public:
    IO_TASK_PRIORITY GetCellPriority(const TESObjectCELL*, NiPoint3*);
};
extern TES* tes_2;

struct SubgraphHandle { uint64_t value; };
template <class T, unsigned N>
struct SmallArrayStorage {
    uint32_t capacityAndFlags;
    union { T* heap; T local[N]; } storage;
};
template <class T, unsigned N>
class BSTSmallArray : public SmallArrayStorage<T, N>, public BSTArrayBase {};
typedef BSTSmallArray<SubgraphHandle, 2> SubgraphHandles;
namespace BGSAnimationSystemUtils {
    bool IsAnimationSubGraphLoaded(const Actor&, const SubgraphHandles&, const IO_TASK_PRIORITY&);
}

static inline bool IsPendingSubgraphLoaded(const Actor& actor, const SubgraphHandles& pending, IO_TASK_PRIORITY priority)
{
    return pending.size && BGSAnimationSystemUtils::IsAnimationSubGraphLoaded(actor, pending, priority);
}
struct ActorSubgraphs {
    SubgraphHandles currentDefault;
    SubgraphHandles pendingDefault;
    SubgraphHandles currentWeapon;
    SubgraphHandles pendingWeapon;
};
struct MiddleHighProcessData {
    char precedingSubgraphs[0x2b8];
    ActorSubgraphs* subgraphs;
};
class AIProcess {
public:
    bool IsDefaultSubgraphFinishedLoading(const Actor&) const;
    class MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
};

// src: PC_PDB_2019 0x140e38b20
bool AIProcess::IsDefaultSubgraphFinishedLoading(const Actor& actor) const
{
    if (const MiddleHighProcessData* middleHigh = pMiddleHigh) {
        const SubgraphHandles& pending = middleHigh->subgraphs->pendingDefault;
        if (IsPendingSubgraphLoaded(actor, pending, tes_2->GetCellPriority(actor.pParentCell, 0)))
            return true;
    }
    return false;
}
}   // namespace ns_AIProcess_IsDefaultSubgraphFinishedLoading

// @f4 0x140e38ba0
namespace ns_AIProcess_RequestLoadAnimationsForDefaultChange {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8;
};

struct Object2
{
    uint8_t pad0[0x2b8];
    Object3* __restrict m2b8;
    uint8_t pad2c0[0x10];
    unsigned char m2d0;
    bool pad2d1[0x1f];
    unsigned char m2f0;
};

struct Object3
{
    uint8_t pad0[0x20];
    bool m20;
    uint8_t pad21[0x17];
    uint32_t m38;
};

struct Object4
{
    int m0;
    int8_t pad4[4];
    void* m8;
    uint8_t pad10[0x8];
    int m18;
};

struct Object5
{
    uint8_t pad0[184];
    void* __restrict mb8;
};

extern void* TESObjectREFR_pPlayerRefr;
extern void* tes_2;
extern "C" int TES_GetCellPriority(void*, void*, int) throw();
extern "C" bool RequestDefaultSubGraph_AIProcess_High_2(void*, void*, void*, void*) throw();
extern "C" unsigned char IsDefaultAnimationChangeNecessary_Actor_BSTSmallArray_SubgraphIdentifier_2(void*, void*);
extern "C" void BGSAnimationSystemUtils_ReleaseSubGraph(void*, void*, unsigned char);
extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void*) throw();
char AIProcess_RequestLoadAnimationsForDefaultChange(Object* apArg1, Object5* __restrict apArg2)
{
    bool ret_p2;

    if ((&apArg1->m8)[0] != 0)
    {

        Object3* value = (&apArg1->m8->m2b8)[0];
        unsigned char result;
        Object4* value2 = (Object4*)&apArg1->m8->m2f0;
        result = IsDefaultAnimationChangeNecessary_Actor_BSTSmallArray_SubgraphIdentifier_2(apArg2, &apArg1->m8->m2d0);
        if (0 != result)
        {
            int tmp;
            if (0 != (&value->m38)[0])
            {
                {
                  unsigned char result2 = IsDefaultAnimationChangeNecessary_Actor_BSTSmallArray_SubgraphIdentifier_2(apArg2, value2);
                  if (0 == result2)
                  {
                      { ret_p2 = true; goto exit_p2; }
                  }
                  BGSAnimationSystemUtils_ReleaseSubGraph(apArg2, &value->m20, 1);
                }
                void* value6 = &value2->m8;
                if ((0x80000000 & value2->m0) != 0)
                {
                    value6 = &value2->m8;
                }
                else
                {
                    value6 = (&value2->m8)[0];
                }
                if (value6 != 0)
                {
                    BSTSmallArrayHeapAllocatorCore_Deallocate(value2);
                    (&value2->m18)[0] = 0;
                }
            }
            if ((void*)apArg2 == (void*)TESObjectREFR_pPlayerRefr)
            {
                tmp = 0;
            }
            else
            {
                tmp = (TES_GetCellPriority(tes_2, (&apArg2->mb8)[0], 0));
            }
            unsigned char result6 = RequestDefaultSubGraph_AIProcess_High_2(apArg2, &tmp, &value->m20, value2);
            if (result6 != 0)
            {
                { ret_p2 = true; goto exit_p2; }
            }
        }
    }
    ret_p2 = false;
    exit_p2:
    return ret_p2;
}
}   // namespace ns_AIProcess_RequestLoadAnimationsForDefaultChange

// @f4 0x140e38ca0
namespace ns_AIProcess_ClearUnusedDefaultAnimationSet {
uint64_t ClearUnusedSubgraph_bool_cdecl_Actor_BSTSmallArray_SubgraphIdentifier_2(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

extern unsigned char IsDefaultAnimationChangeNecessary_Actor_BSTSmallArray_SubgraphIdentifier_2_address[];

void AIProcess_ClearUnusedDefaultAnimationSet(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (value1 == 0) {
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x2b8);
    ClearUnusedSubgraph_bool_cdecl_Actor_BSTSmallArray_SubgraphIdentifier_2(arg2, reinterpret_cast<uintptr_t>(IsDefaultAnimationChangeNecessary_Actor_BSTSmallArray_SubgraphIdentifier_2_address), (value1 + 0x2d0), value2, value1 + 0x2f0, value2 + 0x20);
    return;
}
}   // namespace ns_AIProcess_ClearUnusedDefaultAnimationSet

// @f4 0x140e38cf0
namespace ns_AIProcess_HasDefaultAnimationSet {
struct Object;
struct Type1_8;
struct Type2_2b8;

struct Object
{
	char pad00[0x8];
	Type1_8* p8;
};

struct Type1_8
{
	char pad00[0x2b8];
	Type2_2b8* p2b8;
};

struct Type2_2b8
{
	char pad00[0x18];
	unsigned int u18;
	char pad1c[0x1c];
	unsigned int u38;
};

unsigned char AIProcess_HasDefaultAnimationSet(Object* apThis)
{
	Type1_8* v0 = apThis->p8;
	if (v0)
	{
	Type2_2b8* v1 = v0->p2b8;
	if (v1->u18 || v1->u38)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_AIProcess_HasDefaultAnimationSet

// @f4 0x140e38d20
namespace ns_AIProcess_CurrentlyLoadingDefaultSet {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalDwordAt8Offset308(const uint32_t* const* fields) {
    const uint32_t* values = fields[1];
    if (values && values[194]) {
        return true;
    }
    return false;
}
}   // namespace ns_AIProcess_CurrentlyLoadingDefaultSet

// @f4 0x140e38d40
namespace ns_AIProcess_IsWeaponSubgraphFinishedLoading {
class NiPoint3;
enum IO_TASK_PRIORITY : int;
class TES {
public:
    IO_TASK_PRIORITY GetCellPriority(const TESObjectCELL*, NiPoint3*);
};
extern TES* tes_2;

struct SubgraphHandle { uint64_t value; };
template <class T, unsigned N>
struct SmallArrayStorage {
    uint32_t capacityAndFlags;
    union { T* heap; T local[N]; } storage;
};
template <class T, unsigned N>
class BSTSmallArray : public SmallArrayStorage<T, N>, public BSTArrayBase {};
typedef BSTSmallArray<SubgraphHandle, 2> SubgraphHandles;
namespace BGSAnimationSystemUtils {
    bool IsAnimationSubGraphLoaded(const Actor&, const SubgraphHandles&, const IO_TASK_PRIORITY&);
}

static inline bool IsPendingSubgraphLoaded(const Actor& actor, const SubgraphHandles& pending, IO_TASK_PRIORITY priority)
{
    return pending.size && BGSAnimationSystemUtils::IsAnimationSubGraphLoaded(actor, pending, priority);
}
struct ActorSubgraphs {
    SubgraphHandles currentDefault;
    SubgraphHandles pendingDefault;
    SubgraphHandles currentWeapon;
    SubgraphHandles pendingWeapon;
};
struct MiddleHighProcessData {
    char precedingSubgraphs[0x2b8];
    ActorSubgraphs* subgraphs;
};
class AIProcess {
public:
    bool IsWeaponSubgraphFinishedLoading(const Actor&) const;
    class MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
};

// src: PC_PDB_2019 0x140e38d40
bool AIProcess::IsWeaponSubgraphFinishedLoading(const Actor& actor) const
{
    if (const MiddleHighProcessData* middleHigh = pMiddleHigh) {
        const SubgraphHandles& pending = middleHigh->subgraphs->pendingWeapon;
        if (IsPendingSubgraphLoaded(actor, pending, tes_2->GetCellPriority(actor.pParentCell, 0)))
            return true;
    }
    return false;
}
}   // namespace ns_AIProcess_IsWeaponSubgraphFinishedLoading

// @f4 0x140e38dc0
namespace ns_AIProcess_RequestLoadAnimationsForWeaponChange {
// src: PC_PDB_2019 0x140e38dc0
// bool AIProcess::RequestLoadAnimationsForWeaponChange(Actor& arActor) (Game/AI/Process/AIProcess.cpp): when the
// equipped weapon needs other animations, releases the weapon subgraphs held so far and requests the new ones at the
// actor's cell priority (the player's at the highest).

class NiPoint3;

// src: PC_PDB_2019 (IO_TASK_PRIORITY)
enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_CRITICAL = 0
};

// src: PC_PDB_2019 (TES)
class TES
{
public:
    IO_TASK_PRIORITY GetCellPriority(const TESObjectCELL* apCell, NiPoint3* apPosition);
};

// src: PC_PDB_2019 (SubgraphHandle)
struct SubgraphHandle
{
    unsigned __int64 uiHandle;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, heap beyond that)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    __forceinline void Clear()
    {
        if (this->GetBuffer()) {
            this->Deallocate();
            this->size = 0;
        }
    }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

typedef BSTSmallArray<SubgraphHandle, 2> SubgraphHandleArray;

namespace BGSAnimationSystemUtils
{
    void ReleaseSubGraph(const Actor& arActor, SubgraphHandleArray& arSubGraphs, bool abForce);
}

// `anonymous namespace'::IsWeaponAnimationChangeNecessary
bool IsWeaponAnimationChangeNecessary_Actor_BSTSmallArray_SubgraphIdentifier_2(Actor& arActor, SubgraphHandleArray& arSubGraphs);
// `anonymous namespace'::RequestWeaponSubGraph
bool RequestWeaponSubGraph_AIProcess_High_2(Actor& arActor, const IO_TASK_PRIORITY& aePriority, SubgraphHandleArray& arReleased,
                   SubgraphHandleArray& arRequested);

// src: PC_PDB_2019 (the weapon animation state, reduced)
struct WeaponAnimationData
{
    char unk00[0x60];
    SubgraphHandleArray WeaponSubGraphs;   // 60
};

// src: PC_PDB_2019 (MiddleHighProcessData, reduced)
class MiddleHighProcessData
{
public:
    char unk000[0x2B8];
    WeaponAnimationData* pWeaponAnimation;       // 2B8
    char unk2C0[0x310 - 0x2C0];
    SubgraphHandleArray CurrentWeaponSubGraphs;  // 310
    SubgraphHandleArray LoadingWeaponSubGraphs;  // 330
};

class PlayerCharacter;
extern Actor* TESObjectREFR_pPlayerRefr;   // PlayerCharacter::Singleton
extern TES* tes_2;     // TES singleton

class AIProcess
{
public:
    bool RequestLoadAnimationsForWeaponChange(Actor& arActor);

    void* pMiddleLow;                      // 00
    MiddleHighProcessData* pMiddleHigh;    // 08
};

bool AIProcess::RequestLoadAnimationsForWeaponChange(Actor& arActor)
{
    MiddleHighProcessData* pData = pMiddleHigh;
    if (pData) {
        WeaponAnimationData* pWeapon = pData->pWeaponAnimation;
        SubgraphHandleArray& rLoading = pData->LoadingWeaponSubGraphs;
        if (IsWeaponAnimationChangeNecessary_Actor_BSTSmallArray_SubgraphIdentifier_2(arActor, pData->CurrentWeaponSubGraphs)) {
            if (pWeapon->WeaponSubGraphs.size) {
                if (!IsWeaponAnimationChangeNecessary_Actor_BSTSmallArray_SubgraphIdentifier_2(arActor, rLoading))
                    goto Requested;
                BGSAnimationSystemUtils::ReleaseSubGraph(arActor, pWeapon->WeaponSubGraphs, true);
                rLoading.Clear();
            }
            IO_TASK_PRIORITY ePriority;
            if (&arActor == TESObjectREFR_pPlayerRefr)
                ePriority = IO_TASK_PRIORITY_CRITICAL;
            else
                ePriority = tes_2->GetCellPriority(arActor.pParentCell, 0);
            if (RequestWeaponSubGraph_AIProcess_High_2(arActor, ePriority, pWeapon->WeaponSubGraphs, rLoading)) {
            Requested:
                return true;
            }
        }
    }
    return false;
}
}   // namespace ns_AIProcess_RequestLoadAnimationsForWeaponChange

// @f4 0x140e38ec0
namespace ns_AIProcess_ClearUnusedWeaponAnimationSet {
uint64_t ClearUnusedSubgraph_bool_cdecl_Actor_BSTSmallArray_SubgraphIdentifier_2(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

extern unsigned char IsWeaponAnimationChangeNecessary_Actor_BSTSmallArray_SubgraphIdentifier_2_address[];

void AIProcess_ClearUnusedWeaponAnimationSet(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (value1 == 0) {
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x2b8);
    ClearUnusedSubgraph_bool_cdecl_Actor_BSTSmallArray_SubgraphIdentifier_2(arg2, reinterpret_cast<uintptr_t>(IsWeaponAnimationChangeNecessary_Actor_BSTSmallArray_SubgraphIdentifier_2_address), (value1 + 0x310), (value2 + 0x40), value1 + 0x330, value2 + 0x60);
    return;
}
}   // namespace ns_AIProcess_ClearUnusedWeaponAnimationSet

// @f4 0x140e38f20
namespace ns_AIProcess_CurrentlyLoadingWeaponSet {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalDwordAt8Offset348(const uint32_t* const* fields) {
    const uint32_t* values = fields[1];
    if (values && values[210]) {
        return true;
    }
    return false;
}
}   // namespace ns_AIProcess_CurrentlyLoadingWeaponSet

// @f4 0x140e38f40
namespace ns_AIProcess_GetWeaponSubgraphID {
// addr: 0x140e38f40
// src: public symbols, PC_PDB_2019 0x140e38f40 (AIProcess::GetWeaponSubgraphID)

struct SubgraphIdentifier {
    unsigned __int64 ulIdentifier;
};

SubgraphIdentifier* SubgraphIdentifier_ctor_void(SubgraphIdentifier* apOut);

struct MiddleHighProcessData {
    char pad[0x310];
    unsigned int capacity;
    unsigned int pad2;
    union { SubgraphIdentifier* heap; SubgraphIdentifier inl; } data;
    unsigned int pad3[2];
    unsigned int size;
};

class AIProcess_140e38f40 {
public:
    void* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    SubgraphIdentifier AIProcess_GetWeaponSubgraphID();
};

SubgraphIdentifier AIProcess_140e38f40::AIProcess_GetWeaponSubgraphID()
{
    SubgraphIdentifier tmp;
    SubgraphIdentifier* p;
    if (pMiddleHigh && pMiddleHigh->size) {
        const SubgraphIdentifier* e = (pMiddleHigh->capacity & 0x80000000) ? &pMiddleHigh->data.inl : pMiddleHigh->data.heap;
        tmp = *e;
        p = &tmp;
    } else {
        p = SubgraphIdentifier_ctor_void(&tmp);
    }
    return *p;
}
}   // namespace ns_AIProcess_GetWeaponSubgraphID

// @f4 0x140e38fd0
namespace ns_AIProcess_QueueItemEquip {
struct Sub {
    uint8_t unk000[0x594];
    uint8_t unk594;
};

struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    Sub* unk10;
};

extern "C" bool AIProcess_QueueItemEquip(Obj* self)
{
    Sub* sub = self->unk10;
    bool result = sub != nullptr;
    if (result)
    {
        sub->unk594 = 1;
    }
    return result;
}
}   // namespace ns_AIProcess_QueueItemEquip

// @f4 0x140e38ff0
namespace ns_AIProcess_IsItemEquipQueued {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset594(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1428]) {
        return true;
    }
    return false;
}
}   // namespace ns_AIProcess_IsItemEquipQueued

// @f4 0x140e39010
namespace ns_AIProcess_ClearItemEquipQueued {
// The part's setting at +0x594.  src: reasoned name
struct Part {
    char unknown000[0x594];
    uint8_t setting;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void AIProcess_ClearItemEquipQueued();
};

// Sets the part's setting to 0, if there is a part.
void Owner::AIProcess_ClearItemEquipQueued()
{
    if (part)
        part->setting = 0;
}
}   // namespace ns_AIProcess_ClearItemEquipQueued

// @f4 0x140e39030
namespace ns_AIProcess_SetProcessingForceEquip {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void AIProcess_SetProcessingForceEquip(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x599] = v; }
}   // namespace ns_AIProcess_SetProcessingForceEquip

// @f4 0x140e39050
namespace ns_AIProcess_IsProcessingForceEquip {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset599(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1433]) {
        return true;
    }
    return false;
}
}   // namespace ns_AIProcess_IsProcessingForceEquip

// @f4 0x140e39070
namespace ns_AIProcess_IsDoingCommand {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset595(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1429]) {
        return true;
    }
    return false;
}
}   // namespace ns_AIProcess_IsDoingCommand

// @f4 0x140e39090
namespace ns_AIProcess_SetDoingCommand {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void AIProcess_SetDoingCommand(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x595] = v; }
}   // namespace ns_AIProcess_SetDoingCommand

// @f4 0x140e390b0
namespace ns_AIProcess_IsPCapLineFired {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x596.  src: reasoned name
struct Part {
    char unknown000[0x596];
    bool flag;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    bool AIProcess_IsPCapLineFired() const;
};

// The part's value, or the default when there is no part.
bool Owner::AIProcess_IsPCapLineFired() const
{
    return part ? part->flag : false;
}
}   // namespace ns_AIProcess_IsPCapLineFired

// @f4 0x140e390d0
namespace ns_AIProcess_SetPCapLineFired {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void AIProcess_SetPCapLineFired(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x596] = v; }
}   // namespace ns_AIProcess_SetPCapLineFired

// @f4 0x140e390f0
namespace ns_AIProcess_IsPlayingPCap {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x59a.  src: reasoned name
struct Part {
    char unknown000[0x59a];
    bool flag;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    bool AIProcess_IsPlayingPCap() const;
};

// The part's value, or the default when there is no part.
bool Owner::AIProcess_IsPlayingPCap() const
{
    return part ? part->flag : false;
}
}   // namespace ns_AIProcess_IsPlayingPCap

// @f4 0x140e39110
namespace ns_AIProcess_SetPlayingPCap {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void AIProcess_SetPlayingPCap(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x59a] = v; }
}   // namespace ns_AIProcess_SetPlayingPCap

// @f4 0x140e39130
namespace ns_AIProcess_IsPCapLineFailed {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x59e.  src: reasoned name
struct Part {
    char unknown000[0x59e];
    bool flag;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    bool AIProcess_IsPCapLineFailed() const;
};

// The part's value, or the default when there is no part.
bool Owner::AIProcess_IsPCapLineFailed() const
{
    return part ? part->flag : false;
}
}   // namespace ns_AIProcess_IsPCapLineFailed

// @f4 0x140e39150
namespace ns_AIProcess_SetPCapLineFailed {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void AIProcess_SetPCapLineFailed(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x59e] = v; }
}   // namespace ns_AIProcess_SetPCapLineFailed

// @f4 0x140e39170
namespace ns_AIProcess_LoadFurnitureSubGraph {
class NiPoint3;
class TESObjectCELL;
class SubgraphHandleArray;

enum IO_TASK_PRIORITY { kPriorityDefault = 0 };

enum Role { kRoleFurniture = 2 };

class IKeywordFormBase {
public:
    void* vtbl;
};

class TESFormData {
public:
    char pad00[0x50];
};

class TESObjectREFR : public TESFormData, public IKeywordFormBase {
public:
    char pad58[0x60];
    TESObjectCELL* pParentCell; // 0xb8
};

class Actor : public TESObjectREFR {
public:
    TESObjectCELL* GetParentCell() const { return pParentCell; }
};

class TES {
public:
    IO_TASK_PRIORITY TES_GetCellPriority(const TESObjectCELL* apCell, NiPoint3* apPos); // GetCellPriority
};

extern TES* tes_2;

// ReleaseSubGraph
void BGSAnimationSystemUtils_ReleaseSubGraph(const Actor& arActor, SubgraphHandleArray& arHandles, bool abFlag);
// RequestAnimationSubGraph
bool BGSAnimationSystemUtils_RequestAnimationSubGraph_BGSAnimationSystemUtils(const Actor& arActor, const Role& arRole,
                   const IKeywordFormBase& arKeyword, const IO_TASK_PRIORITY& arPriority,
                   SubgraphHandleArray& arHandles);

struct HighProcessData {
    char pad000[0xc0];
    char furnitureSubGraphs[0x20]; // 0xc0
};

struct MiddleHighProcessData {
    char pad000[0x2b8];
    HighProcessData* pHighData; // 0x2b8
    char pad2c0[0x1f7];
    bool bFurnitureAnimPlayed; // 0x4b7
};

class AIProcess_140e39170 {
public:
    void AIProcess_LoadFurnitureSubGraph(const Actor& arActor, TESObjectREFR* arFurniture, bool abResetFurnitureAnimPlayed);
    void* pad00;
    MiddleHighProcessData* pMiddleHigh; // 0x08
};

// addr: 0x140e39170
// src: reasoned from PC_PDB_2019 0x140e39170 (AIProcess::LoadFurnitureSubGraph)
void AIProcess_140e39170::AIProcess_LoadFurnitureSubGraph(const Actor& arActor, TESObjectREFR* arFurniture, bool abResetFurnitureAnimPlayed)
{
    if (pMiddleHigh) {
        BGSAnimationSystemUtils_ReleaseSubGraph(arActor, *(SubgraphHandleArray*)pMiddleHigh->pHighData->furnitureSubGraphs, true);
        pMiddleHigh->bFurnitureAnimPlayed = !abResetFurnitureAnimPlayed && pMiddleHigh->bFurnitureAnimPlayed;
        IO_TASK_PRIORITY epriority = tes_2->TES_GetCellPriority(arActor.GetParentCell(), 0);
        BGSAnimationSystemUtils_RequestAnimationSubGraph_BGSAnimationSystemUtils(arActor, kRoleFurniture, *(IKeywordFormBase*)arFurniture, epriority, *(SubgraphHandleArray*)pMiddleHigh->pHighData->furnitureSubGraphs);
    }
}
}   // namespace ns_AIProcess_LoadFurnitureSubGraph

// @f4 0x140e39250
namespace ns_AIProcess_SwapFurnitureSubGraphs {
uint64_t BGSAnimationSystemUtils_SwapSubGraphContainers(uint64_t, uint64_t);

void AIProcess_SwapFurnitureSubGraphs(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (value1 == 0) {
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x2b8);
    BGSAnimationSystemUtils_SwapSubGraphContainers((value2 + 0xa0), value2 + 0xc0);
    return;
}
}   // namespace ns_AIProcess_SwapFurnitureSubGraphs

// @f4 0x140e39280
namespace ns_AIProcess_ReleaseFurnitureSubGraphs {
// The part of the owner this function uses.  src: reasoned name
struct AttachTarget
{
    char pad0[0x2B8];
    void* m_pField2B8;  // +0x2B8
};

// The owner of the attachment target.  src: reasoned name
struct AttachOwner
{
    char pad0[8];
    AttachTarget* m_pTarget;  // +0x08
};

// Applies one attachment point to the object.  src: reasoned name
extern "C" void BGSAnimationSystemUtils_ReleaseSubGraph(void* aObject, void* aPoint, bool aFlag);

// Applies the two requested attachment points.
// src: reasoned name
void AIProcess_ReleaseFurnitureSubGraphs(AttachOwner* self, void* aObject, bool aFirst, bool aSecond)
{
    AttachTarget* target = self->m_pTarget;
    if (!target)
        return;

    if (aFirst)
        BGSAnimationSystemUtils_ReleaseSubGraph(aObject, (char*)target->m_pField2B8 + 0xC0, true);

    if (aSecond)
    {
        AttachTarget* again = self->m_pTarget;
        BGSAnimationSystemUtils_ReleaseSubGraph(aObject, (char*)again->m_pField2B8 + 0xA0, true);
    }
}
}   // namespace ns_AIProcess_ReleaseFurnitureSubGraphs

// @f4 0x140e39300
namespace ns_AIProcess_QueueAnimationAction {
extern "C" {
    extern void BSTArray_DEFAULT_OBJECT_BSTSmallArrayHeapAllocator_8_Add(void* rcx);
}

extern "C" void AIProcess_QueueAnimationAction(void* rcx)
{
    void* unk10 = *(void**)((uint8_t*)rcx + 0x10);

    if (unk10 != nullptr)
    {
        void* adjusted_ptr = (uint8_t*)unk10 + 0x4d8;
        BSTArray_DEFAULT_OBJECT_BSTSmallArrayHeapAllocator_8_Add(adjusted_ptr);
    }
}
}   // namespace ns_AIProcess_QueueAnimationAction

// @f4 0x140e39320
namespace ns_AIProcess_QueueAnimationGraphAdjustments {
// The record kept at +0x4f0 inside the object that Holder points to at +0x10 (its layout is not known).
struct Record4F0;
void BSTObjectArena_AppendTo_AIProcess_High(void* a_out, Record4F0* a_record);

struct Holder
{
	void* m_unk00;
	void* m_unk08;
	char* m_object;

	void AIProcess_QueueAnimationGraphAdjustments(void* a_out);
};

// Fills a_out from the record at +0x4f0 of the object at +0x10, when there is an object.
void Holder::AIProcess_QueueAnimationGraphAdjustments(void* a_out)
{
	if (m_object)
		BSTObjectArena_AppendTo_AIProcess_High(a_out, reinterpret_cast<Record4F0*>(m_object + 0x4f0));
}
}   // namespace ns_AIProcess_QueueAnimationGraphAdjustments

// @f4 0x140e39350
namespace ns_AIProcess_GetLastQueuedAnimationGraphAdjustments {
extern "C" {
    extern void BSTArray_CopyTo_AIProcess_High(void* rcx);
}

extern "C" void AIProcess_GetLastQueuedAnimationGraphAdjustments(void* rcx)
{
    void* unk10 = *(void**)((uint8_t*)rcx + 0x10);

    if (unk10 != nullptr)
    {
        void* adjusted_ptr = (uint8_t*)unk10 + 0x508;
        BSTArray_CopyTo_AIProcess_High(adjusted_ptr);
    }
}
}   // namespace ns_AIProcess_GetLastQueuedAnimationGraphAdjustments

// @f4 0x140e39370
namespace ns_AIProcess_RunQueuedAnimationActionAndAdjustments {
class BGSAction;
class TESObjectREFR;
extern void BSFixedString_ctor_void(BSFixedString*) throw();
extern void BSFixedString_dtor(BSFixedString*) throw();
extern unsigned BSFixedString_QLength(const BSFixedString*) throw();
struct ActionString : BSFixedString {
    ActionString() { BSFixedString_ctor_void(this); }
    ~ActionString() { BSFixedString_dtor(this); }
};
class ActionInput {
public:
    enum ACTIONPRIORITY { Normal = 2 };
    struct Data {
        union {
            float f;
            unsigned u;
        };
        Data(float value) : f(value) {}
    };

protected:
    ActionInput(ACTIONPRIORITY, TESObjectREFR*, BGSAction*, TESObjectREFR*, Data) throw();

public:
    virtual ~ActionInput() throw();
    virtual void* GetSourceContext() const;
    virtual void* GetTargetContext() const;
    virtual void* GetSourceObject() const;
    TESObjectREFR* spRef;
    TESObjectREFR* spTargetRef;
    BGSAction* pAction;
    unsigned ePriority;
    Data ActionData;
};
class TESIdleForm;
class ActionOutput {
public:
    ActionString AnimEvent, TargetAnimEvent;
    unsigned iResult;
    TESIdleForm* pSequence;
    const TESIdleForm* pAnimObjIdle;
    unsigned uiSequenceIndex;
    ActionOutput() throw() : iResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0) {}
};
class BGSActionData : public ActionInput, public ActionOutput {
public:
    virtual ~BGSActionData() throw() {}
    virtual BGSActionData* CreateCopy() const;
    virtual bool DoIt() throw();
    unsigned uiFlags;
    BGSActionData(ACTIONPRIORITY priority, TESObjectREFR* source, BGSAction* action, TESObjectREFR* target,
                  Data data) throw()
        : ActionInput(priority, source, action, target, data), uiFlags(0) {}
};
class TESActionData : public BGSActionData {
public:
    virtual void* GetSourceContext() const;
    virtual void* GetTargetContext() const;
    virtual void* GetSourceObject() const;
    virtual BGSActionData* CreateCopy() const;
    virtual bool DoIt() throw();
    TESActionData(ACTIONPRIORITY priority, TESObjectREFR* source, BGSAction* action, TESObjectREFR* target,
                  Data data) throw()
        : BGSActionData(priority, source, action, target, data) {}
};

class TESObjectREFR {
public:
    char formAndReference[0x48];
};
struct IAnimationGraphManagerHolder {
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraph(const BSFixedString&);
};
class Actor : public TESObjectREFR { public: IAnimationGraphManagerHolder graph; };
struct Adjustment {
    BSFixedString name;
    union { int i; float f; } value;
    bool isFloat, isVariable;
};
struct Adjustments : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    Adjustment* begin() const { return empty() ? 0 : static_cast<Adjustment*>(data); }
    Adjustment* end() const { return empty() ? 0 : static_cast<Adjustment*>(data)+size; }
    void clear() {
        Adjustment* p = static_cast<Adjustment*>(data);
        if (p) {
            unsigned n = size;
            if (n) {
                size_t count = n;
                do {
                    BSFixedString_dtor(&p->name);
                    ++p;
                } while (--count);
            }
            size = 0;
        }
    }
};
struct ActionQueue {
    unsigned capacity;
    union { int* external; int local[2]; };
    unsigned size;
    int* buffer() { return capacity & 0x80000000 ? local : external; }
};
struct HighProcessData {
    char state[0x4d8];
    ActionQueue queuedActions;
    Adjustments queuedAdjustments, previousAdjustments;
};
class AIProcess {
public:
    char lowerProcess[16];
    HighProcessData* pHigh;
    void SetDesiredPathingDataFromMovementController(const Actor&) throw();
    void ClearDesiredPathingData() throw();
    void RunQueuedAnimationActionAndAdjustments(Actor& arActor);
};
struct BGSDefaultObjectManager { char formState[32]; BGSAction* objects[394]; };
extern BGSDefaultObjectManager& BSTSingletonImplicit_BGSDefaultObjectManager_QInstance() throw();
extern bool IsInArray_AIProcess_High_2(const Adjustments&,const Adjustment&) throw();
extern bool IAnimationGraphManagerHolder_SetGraphVariable_BSFixedString_float(IAnimationGraphManagerHolder*,const BSFixedString&,float) throw();
extern bool IAnimationGraphManagerHolder_SetGraphVariable_BSFixedString_int(IAnimationGraphManagerHolder*,const BSFixedString&,int) throw();
extern bool bAllowQueuedEventsSentS_uValue_str;
template<class T> inline void Swap(T& a,T& b) { T tmp=a; a=b; b=tmp; }

// src: PC_PDB_2019 0x140e39370
void AIProcess::RunQueuedAnimationActionAndAdjustments(Actor& arActor) {
    if (!pHigh) return;
    if (pHigh->queuedActions.size || pHigh->queuedAdjustments.size) {
        SetDesiredPathingDataFromMovementController(arActor);
        for (const Adjustment& item : pHigh->queuedAdjustments) {
            if (!IsInArray_AIProcess_High_2(pHigh->previousAdjustments,item) && BSFixedString_QLength(&item.name)) {
                if (item.isVariable) {
                    if (item.isFloat) IAnimationGraphManagerHolder_SetGraphVariable_BSFixedString_float(&arActor.graph,item.name,item.value.f);
                    else IAnimationGraphManagerHolder_SetGraphVariable_BSFixedString_int(&arActor.graph,item.name,item.value.i);
                } else if (bAllowQueuedEventsSentS_uValue_str) arActor.graph.NotifyAnimationGraph(item.name);
            }
        }
        for (unsigned i=0;i<pHigh->queuedActions.size;++i) {
            int key=pHigh->queuedActions.buffer()[i];
            BGSAction* action = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance().objects[key];
            if (action) {
                TESActionData actionData(ActionInput::Normal,&arActor,action,0,ActionInput::Data(0));
                actionData.DoIt();
            }
        }
    }
    if (pHigh->queuedActions.buffer()) pHigh->queuedActions.size=0;
    HighProcessData* high=pHigh;
    Swap(high->previousAdjustments.size,high->queuedAdjustments.size);
    Swap(high->previousAdjustments.capacity,high->queuedAdjustments.capacity);
    Swap(high->previousAdjustments.data,high->queuedAdjustments.data);
    pHigh->queuedAdjustments.clear();
    ClearDesiredPathingData();
}
}   // namespace ns_AIProcess_RunQueuedAnimationActionAndAdjustments

// @f4 0x140e398c0
namespace ns_AIProcess_GetAwarePlayerTimer {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset3F8(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[254];
    }
    return 0.0f;
}
}   // namespace ns_AIProcess_GetAwarePlayerTimer

// @f4 0x140e398e0
namespace ns_AIProcess_ModAwarePlayerTimer {
void AIProcess_ModAwarePlayerTimer(uint64_t arg1, float arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (!(value1 == 0)) {
        const float value2 = *reinterpret_cast<const float*>(value1 + 0x3f8);
        *reinterpret_cast<float*>(value1 + 0x3f8) = (arg2 + value2);
    }
}
}   // namespace ns_AIProcess_ModAwarePlayerTimer

// @f4 0x140e39910
namespace ns_AIProcess_SetAwarePlayerTimer {
// AIProcess_SetAwarePlayerTimer: sets the float at +0x3F8 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    float    value;  // 3F8
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner* inner;  // 10

    void AIProcess_SetAwarePlayerTimer(float a_value);
};

void Object::AIProcess_SetAwarePlayerTimer(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace ns_AIProcess_SetAwarePlayerTimer

// @f4 0x140e39930
namespace ns_AIProcess_GetHelloTimer {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset3FC(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[255];
    }
    return 0.0f;
}
}   // namespace ns_AIProcess_GetHelloTimer

// @f4 0x140e39950
namespace ns_AIProcess_ModHelloTimer {
struct AIProcess_ModHelloTimer_Target
{
    uint8_t unk00[0x10];
    float* float_ptr;
};

extern "C" void AIProcess_ModHelloTimer(AIProcess_ModHelloTimer_Target* self, float value)
{
    float* target = self->float_ptr;
    if (target != nullptr)
    {
        float* offset_ptr = reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(target) + 0x3fc);
        *offset_ptr += value;
    }
}
}   // namespace ns_AIProcess_ModHelloTimer

// @f4 0x140e39980
namespace ns_AIProcess_SetHelloTimer {
// AIProcess_SetHelloTimer: sets the float at +0x3FC of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint32_t unk3F8;  // 3F8
    float    value;  // 3FC
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner* inner;  // 10

    void AIProcess_SetHelloTimer(float a_value);
};

void Object::AIProcess_SetHelloTimer(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace ns_AIProcess_SetHelloTimer

// @f4 0x140e399a0
namespace ns_AIProcess_ComputeCanInitiateDialogueWithNPC {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x10];
    void* m10;
};

struct Object2
{
    uint8_t pad0[0x128];
    unsigned char m128;
    uint8_t pad129[0x313];
    unsigned int m43c;
};

struct Object3
{
    uint8_t pad0[0x300];
    void* m300;
    uint8_t pad308[0x134];
    unsigned int m43c;
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual int vf36();
};

struct Object5
{
    uint8_t pad0[0x30];
    unsigned char m30;
};

struct Object6
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void* vf140();
};

extern void* pPlayer_2;
extern void* BSTSingletonSDMBase_pinstanceS_15;
extern float fDistancetoPlayerforConversations_uValue_str;
float TESObjectREFR_GetDistanceSqFromReference(void*, void*, int, int, unsigned char);
unsigned char Actor_ShouldSkipFallOutBehavior(void*, int);
unsigned char Actor_ShouldTalkTo(void*, void*);
int Actor_RequestDetectionLevel(void*, void*, int);
unsigned char Actor_IsInActiveCombat(void*);
unsigned char AIProcess_ComputeCanRespondToDialogueFromNPC(void*, void*, void*);
unsigned char PlayerCharacter_IsImportantConversationRunning(void*);

bool AIProcess_ComputeCanInitiateDialogueWithNPC(Object* apArg1, Object2* apArg2, Object3* apArg3, unsigned char apArg4)
{
    bool result = 0;
    if (apArg1->m10 != 0 && apArg3 != (Object3*)apArg2 && apArg3 != (Object3*)pPlayer_2)
    {
        if (((uint8_t)(apArg2->m43c >> 0xd) & 1) != 0)
        {
            if (((uint8_t)(apArg3->m43c >> 0xd) & 1) != 0)
            {
                if (Actor_IsInActiveCombat(apArg2) == 0)
                {
                    if (Actor_IsInActiveCombat(apArg3) == 0)
                    {
                        if (Actor_ShouldSkipFallOutBehavior(apArg2, 1) == 0)
                        {
                            if (PlayerCharacter_IsImportantConversationRunning(pPlayer_2) == 0)
                            {
                                Object4* sub = (Object4*)&apArg2->m128;
                                if (sub->vf36() != 7)
                                {
                                    Object6* obj = (Object6*)apArg3;
                                    if (obj->vf140() != 0)
                                    {
                                        if (Actor_ShouldTalkTo(apArg3, apArg2) != 0)
                                        {
                                            float range = fDistancetoPlayerforConversations_uValue_str;
                                            float dist = TESObjectREFR_GetDistanceSqFromReference(pPlayer_2, apArg3, 0, 0, 1);
                                            if (dist > range * range)
                                            {
                                                result = result;
                                            }
                                            else if (apArg3->m300 != 0)
                                            {
                                                if (AIProcess_ComputeCanRespondToDialogueFromNPC(apArg3->m300, apArg3, apArg2) != 0)
                                                {
                                                    if (apArg4 == 0 || ((Object5*)BSTSingletonSDMBase_pinstanceS_15)->m30 == 0)
                                                    {
                                                        result = 1;
                                                    }
                                                    else
                                                    {
                                                        result = Actor_RequestDetectionLevel(apArg2, apArg3, 3) > 0;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return result;
}
}   // namespace ns_AIProcess_ComputeCanInitiateDialogueWithNPC

// @f4 0x140e39b30
namespace ns_AIProcess_ComputeCanRespondToDialogueFromNPC {
extern "C" void* AIProcess_GetCommandingActor(void* self, void* out);
extern "C" bool Actor_ShouldSkipFallOutBehavior(void* self, int flag);
extern "C" bool TESPackage_IsInterruptPackage(void* self);

struct Cls {
    uint8_t unk00[0x10];
    void* unk10;
    uint8_t unk18[8];
    void* unk20;
};

struct Cls_570 {
    uint8_t unk00[0x570];
    uint8_t unk570;
};

extern "C" bool AIProcess_ComputeCanRespondToDialogueFromNPC(Cls* self, void* arg)
{
    if (self->unk10 != nullptr) {
        void* out;
        void* rax = AIProcess_GetCommandingActor(self, &out);
        if (*reinterpret_cast<int*>(rax) == 0) {
            void* p = self->unk10;
            if (p != nullptr) {
                if (reinterpret_cast<Cls_570*>(p)->unk570 != 0) {
                    return false;
                }
            }
            if (Actor_ShouldSkipFallOutBehavior(arg, 1)) {
                return false;
            }
            void* q = self->unk20;
            if (q != nullptr) {
                if (TESPackage_IsInterruptPackage(q)) {
                    return false;
                }
            }
            return true;
        }
    }
    return false;
}
}   // namespace ns_AIProcess_ComputeCanRespondToDialogueFromNPC

// @f4 0x140e39bb0
namespace ns_AIProcess_RemoveSpokenToActor {
uint32_t* TESObjectREFR_GetHandle(void* obj, void* out);
void BSTArray_Remove_BGSProcedureRange(void* arr, uint32_t index, uint32_t count);

struct IdArray {
    uint32_t* data;
    uint64_t cap;
    uint32_t size;
};

struct Inner {
    uint8_t pad[0x78];
    IdArray ids;
};

struct Owner {
    uint64_t unk00;
    uint64_t unk08;
    Inner* inner;

    void Remove(void* obj);
};

void Owner::Remove(void* obj)
{
    if (inner && obj) {
        uint64_t scratch;
        uint32_t* key = TESObjectREFR_GetHandle(obj, &scratch);
        IdArray* arr = &inner->ids;
        uint32_t found = 0xffffffff;
        for (uint32_t i = 0; i < arr->size; ++i) {
            if (found == 0xffffffff) {
                if (arr->data[i] == *key) {
                    found = i;
                }
            } else {
                break;
            }
        }
        if (found != 0xffffffff) {
            BSTArray_Remove_BGSProcedureRange(arr, found, 1);
        }
    }
}
}   // namespace ns_AIProcess_RemoveSpokenToActor

// @f4 0x140e39c40
namespace ns_AIProcess_AddSpokenToActor {
class Actor;

template <unsigned int FREE_LIST_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& o) : iBits(o.iBits) {}
    uint32_t iBits;
};

template <class T, class Base>
class BSPointerHandle : public Base
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& o) : Base(o) {}
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

class ActorHandleArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;      // 0x10 relative

    void push_back(const ActorHandle& item)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t index = base.AddUninitialized(functor, capacity, 4);
        if (index != 0xFFFFFFFF)
        {
            ActorHandle* slot = (ActorHandle*)data + index;
            new (slot) ActorHandle(item);
        }
    }
};

class HighProcessData
{
public:
    char pad00[0x78];
    ActorHandleArray SpokenToActors;    // 0x78
};

class AIProcess
{
public:
    void AddSpokenToActor(ActorHandle ahActor);

    void* pMiddleLow;               // 0x00
    void* pMiddleHigh;              // 0x08
    HighProcessData* pHigh;         // 0x10
};

// src: PC_PDB_2019 0x140e39c40
void AIProcess::AddSpokenToActor(ActorHandle ahActor)
{
    if (pHigh)
        pHigh->SpokenToActors.push_back(ahActor);
}
}   // namespace ns_AIProcess_AddSpokenToActor

// @f4 0x140e39cd0
namespace ns_AIProcess_ClearSpokenList {
// src: PDB 1.10.155
struct LastSpokenArray {
    BSTArrayHeapAllocator allocator;  // data pointer + capacity
    uint32_t iSize;
};

// src: PDB 1.10.155
struct HighProcessData {
    char pad[0x78];
    LastSpokenArray LastSpokenToArray;
};

// src: PDB 1.10.155
struct AIProcess {
    char pad[0x10];
    HighProcessData* pHigh;
};

// BSTArrayHeapAllocator::Deallocate  // src: PDB 1.10.155
extern "C" void BSTArrayHeapAllocator_Deallocate(LastSpokenArray* array);

// AIProcess::ClearSpokenList  // src: PDB 1.10.155
void AIProcess_ClearSpokenList(AIProcess* process)
{
    HighProcessData* pHigh = process->pHigh;
    if (pHigh == nullptr)
        return;
    LastSpokenArray& array = pHigh->LastSpokenToArray;
    if (array.allocator.data == nullptr)
        return;
    BSTArrayHeapAllocator_Deallocate(&array);
    array.iSize = 0;
}
}   // namespace ns_AIProcess_ClearSpokenList

// @f4 0x140e39d10
namespace ns_AIProcess_IsActorInSpokenList {
struct Object;
struct Local8;
struct Type2_10;

struct Object
{
	char pad00[0x10];
	Type2_10* p10;
};

struct Local8
{
	char pad00[0x8];
};

struct Member78_Type2_10
{
	char data[0x8];
};

struct Type2_10
{
	char pad00[0x78];
	Member78_Type2_10 k78;
};

unsigned __int64 TESObjectREFR_GetHandle(unsigned __int64, void*);
unsigned char IsInArray_BGSProcedureEscort(void*, unsigned __int64);

unsigned char AIProcess_IsActorInSpokenList(Object* apThis, unsigned __int64 auiArg1)
{
	Local8 kLocal8;
	if (apThis->p10)
	{
	if (auiArg1)
	{
	unsigned __int64 r0 = TESObjectREFR_GetHandle(auiArg1, &kLocal8);
	unsigned char r1 = IsInArray_BGSProcedureEscort(&apThis->p10->k78, r0);
	if ((unsigned char)r1)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace ns_AIProcess_IsActorInSpokenList

// @f4 0x140e39da0
namespace ns_AIProcess_IsActorInsideAmbushArea {
// addr: 0x140e39da0
// src: public symbol name, PC_PDB_2019 0x140e39da0
// AIProcess::IsActorInsideAmbushArea(apActor, apTarget): asks the current package
// whether the target is inside its ambush area as seen from the actor.

struct Actor;

struct AmbushArea {
	virtual void v00();
	virtual void v01();
	virtual void v02();
	virtual void v03();
	virtual void v04();
	virtual void v05();
	virtual void v06();
	virtual void v07();
	virtual void v08();
	virtual void v09();
	virtual void v0a();
	virtual void v0b();
	virtual void v0c();
	virtual void v0d();
	virtual void v0e();
	virtual void v0f();
	virtual void v10();
	virtual void v11();
	virtual void v12();
	virtual void v13();
	virtual void v14();
	virtual void v15();
	virtual void v16();
	virtual void v17();
	virtual void v18();
	virtual void v19();
	virtual void v1a();
	virtual void v1b();
	virtual void v1c();
	virtual void v1d();
	virtual void v1e();
	virtual void v1f();
	virtual void v20();
	virtual void v21();
	virtual void v22();
	virtual void v23();
	virtual void v24();
	virtual void v25();
	virtual void v26();
	virtual void v27();
	virtual void v28();
	virtual void v29();
	virtual void v2a();
	virtual void v2b();
	virtual void v2c();
	virtual void v2d();
	virtual void v2e();
	virtual void v2f();
	virtual void v30();
	virtual void v31();
	virtual void v32();
	virtual void v33();
	virtual void v34();
	virtual void v35();
	virtual void v36();
	virtual void v37();
	virtual void v38();
	virtual void v39();
	virtual void v3a();
	virtual void v3b();
	virtual void v3c();
	virtual void v3d();
	virtual void v3e();
	virtual void v3f();
	virtual void v40();
	virtual void v41();
	virtual void v42();
	virtual void v43();
	virtual void v44();
	virtual void v45();
	virtual void v46();
	virtual void v47();
	virtual void v48();
	virtual void v49();
	virtual void v4a();
	virtual bool IsInside(Actor* apTarget, Actor* apActor, void* apUnk, float afDistance, bool abFlag);
};

struct AIProcess_140e39da0 {
	__int64 pad0;
	__int64 pad8;
	void* pMiddleHigh;
};

AmbushArea* __fastcall AIProcess_GetPackageThatIsRunning_AIProcess_2(AIProcess_140e39da0* thisPtr);

bool __fastcall AIProcess_IsActorInsideAmbushArea(AIProcess_140e39da0* thisPtr, Actor* apActor, Actor* apTarget)
{
	if (thisPtr->pMiddleHigh) {
		AmbushArea* area = AIProcess_GetPackageThatIsRunning_AIProcess_2(thisPtr);
		if (!area)
			return false;
		if (area->IsInside(apTarget, apActor, 0, -1.0f, false))
			return true;
	}
	return false;
}
}   // namespace ns_AIProcess_IsActorInsideAmbushArea

// @f4 0x140e39e10
namespace ns_AIProcess_CheckIfThereSomeoneTalkWith {
struct Actor
{
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00a();
    virtual void Unk00b();
    virtual void Unk00c();
    virtual void Unk00d();
    virtual void Unk00e();
    virtual void Unk00f();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01a();
    virtual void Unk01b();
    virtual void Unk01c();
    virtual void Unk01d();
    virtual void Unk01e();
    virtual void Unk01f();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02a();
    virtual void Unk02b();
    virtual void Unk02c();
    virtual void Unk02d();
    virtual void Unk02e();
    virtual void Unk02f();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk03a();
    virtual void Unk03b();
    virtual void Unk03c();
    virtual void Unk03d();
    virtual void Unk03e();
    virtual void Unk03f();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk04a();
    virtual void Unk04b();
    virtual void Unk04c();
    virtual void Unk04d();
    virtual void Unk04e();
    virtual void Unk04f();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk05a();
    virtual void Unk05b();
    virtual void* GetCurrentTarget();         // 0x2e0
    virtual void Unk05d();
    virtual void Unk05e();
    virtual void Unk05f();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk06a();
    virtual void Unk06b();
    virtual void Unk06c();
    virtual void Unk06d();
    virtual void Unk06e();
    virtual void Unk06f();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk07a();
    virtual void Unk07b();
    virtual void Unk07c();
    virtual void Unk07d();
    virtual void Unk07e();
    virtual void Unk07f();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk08a();
    virtual void Unk08b();
    virtual void Unk08c();
    virtual void Unk08d();
    virtual void Unk08e();
    virtual void Unk08f();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk09a();
    virtual void Unk09b();
    virtual void Unk09c();
    virtual void Unk09d();
    virtual void Unk09e();
    virtual void Unk09f();
    virtual void Unk0a0();
    virtual void Unk0a1();
    virtual void Unk0a2();
    virtual void Unk0a3();
    virtual void Unk0a4();
    virtual void Unk0a5();
    virtual void Unk0a6();
    virtual void Unk0a7();
    virtual void Unk0a8();
    virtual void Unk0a9();
    virtual void Unk0aa();
    virtual void Unk0ab();
    virtual void Unk0ac();
    virtual void Unk0ad();
    virtual void Unk0ae();
    virtual void Unk0af();
    virtual void Unk0b0();
    virtual void Unk0b1();
    virtual void Unk0b2();
    virtual void Unk0b3();
    virtual void Unk0b4();
    virtual void Unk0b5();
    virtual void Unk0b6();
    virtual void Unk0b7();
    virtual void Unk0b8();
    virtual void Unk0b9();
    virtual void Unk0ba();
    virtual void Unk0bb();
    virtual void Unk0bc();
    virtual void Unk0bd();
    virtual void Unk0be();
    virtual void Unk0bf();
    virtual void Unk0c0();
    virtual void Unk0c1();
    virtual void Unk0c2();
    virtual void Unk0c3();
    virtual void Unk0c4();
    virtual void Unk0c5();
    virtual void Unk0c6();
    virtual void Unk0c7();
    virtual void Unk0c8();
    virtual void Unk0c9();
    virtual void Unk0ca();
    virtual void Unk0cb();
    virtual void Unk0cc();
    virtual void Unk0cd();
    virtual void Unk0ce();
    virtual void Unk0cf();
    virtual void Unk0d0();
    virtual void Unk0d1();
    virtual void Unk0d2();
    virtual void Unk0d3();
    virtual void Unk0d4();
    virtual void Unk0d5();
    virtual void Unk0d6();
    virtual void Unk0d7();
    virtual void Unk0d8();
    virtual void Unk0d9();
    virtual void Unk0da();
    virtual void Unk0db();
    virtual void Unk0dc();
    virtual void Unk0dd();
    virtual void Unk0de();
    virtual void Unk0df();
    virtual void Unk0e0();
    virtual void Unk0e1();
    virtual void Unk0e2();
    virtual void Unk0e3();
    virtual void Unk0e4();
    virtual void Unk0e5();
    virtual void Unk0e6();
    virtual void Unk0e7();
    virtual void Unk0e8();
    virtual void Unk0e9();
    virtual void Unk0ea();
    virtual void Unk0eb();
    virtual void Unk0ec();
    virtual void Unk0ed();
    virtual void Unk0ee();
    virtual void Unk0ef();
    virtual void Unk0f0();
    virtual void Unk0f1();
    virtual void Unk0f2();
    virtual void Unk0f3();
    virtual void Unk0f4();
    virtual void Unk0f5();
    virtual void Unk0f6();
    virtual void Unk0f7();
    virtual void Unk0f8();
    virtual void Unk0f9();
    virtual void Unk0fa();
    virtual void Unk0fb();
    virtual void Unk0fc();
    virtual void Unk0fd();
    virtual bool IsBusy();                    // 0x7f0
};

struct Data
{
    uint8_t pad000[0x384];
    float timer;            // 0x384
    int32_t target;         // 0x388
};

struct Object;

struct Manager
{
    bool ProcessLists_IsInRandomDialogueActorList(uint32_t* handle);
    void ProcessLists_InsertRandomDialogueActorList(uint32_t* handle);
};

extern Manager* BSTSingletonSDMBase_pinstanceS_15;
extern float fAISocialTimerForConversationsMax_uValue_str;
extern float fAISocialTimerForConversationsMin_uValue_str;

bool TESPackage_IsInterruptPackage(Object* object);
bool Actor_ShouldSkipFallOutBehavior(Actor* actor, uint32_t flag);
uint32_t* Actor_GetActorHandle(Actor* actor, uint32_t* handle);
float CombatFormulas_GetRandomBetween(float low, float high);

struct Handler
{
    void* vtable;
    uint64_t unk08;
    Data* data;   // 0x10

    Object* AIProcess_GetPackageThatIsRunning_AIProcess_2();
    bool AIProcess_CheckIfThereSomeoneTalkWith(Actor* actor);
};

bool Handler::AIProcess_CheckIfThereSomeoneTalkWith(Actor* actor)
{
    if (data)
    {
        Object* object = AIProcess_GetPackageThatIsRunning_AIProcess_2();
        if (object && !TESPackage_IsInterruptPackage(object) && !Actor_ShouldSkipFallOutBehavior(actor, 1) && !actor->IsBusy())
        {
            Manager* manager = BSTSingletonSDMBase_pinstanceS_15;
            uint32_t handle;
            if (!manager->ProcessLists_IsInRandomDialogueActorList(Actor_GetActorHandle(actor, &handle)) &&
                data->timer <= 0.0f && data->target == -1 && !actor->GetCurrentTarget())
            {
                manager = BSTSingletonSDMBase_pinstanceS_15;
                manager->ProcessLists_InsertRandomDialogueActorList(Actor_GetActorHandle(actor, &handle));
                data->timer = CombatFormulas_GetRandomBetween(fAISocialTimerForConversationsMin_uValue_str, fAISocialTimerForConversationsMax_uValue_str);
            }
        }
    }
    return false;
}
}   // namespace ns_AIProcess_CheckIfThereSomeoneTalkWith

// @f4 0x140e39f20
namespace ns_AIProcess_SendRandomDialogue {
namespace BSContainer {enum ForEachResult {Stop,Continue};}
class Actor;
template<unsigned IndexBits,unsigned AgeBits>class BSUntypedPointerHandle {public:unsigned iBits;BSUntypedPointerHandle(const BSUntypedPointerHandle&o):iBits(o.iBits){}};
template<class T,class H=BSUntypedPointerHandle<21,5> >class BSPointerHandle:public H {public:BSPointerHandle(const BSPointerHandle&o):H(o){}};
typedef BSPointerHandle<Actor> ActorHandle;
namespace {struct RandomDialogueFunctor {Actor*pStartActor;};}
extern BSContainer::ForEachResult RandomDialogueFunctor_operator_call(RandomDialogueFunctor*,ActorHandle);
template<class T,class A=BSTArrayHeapAllocator>class BSTArray:public A,public BSTArrayBase {
public:const T*begin()const{if(size==0)return 0;return static_cast<const T*>(this->data);}const T*end()const{if(size==0)return 0;return static_cast<const T*>(this->data)+size;}
};
class ProcessLists {public:const BSTArray<ActorHandle>& HighActors()const{return *reinterpret_cast<const BSTArray<ActorHandle>*>(reinterpret_cast<const char*>(this)+64);}};
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_15;
class AIProcess {public:void SendRandomDialogue(Actor*);};
// src: PC_PDB_2019 0x140e39f20
// ProcessLists::HighActorHandleArray at64; RandomDialogueFunctor captures the requesting actor.
void AIProcess::SendRandomDialogue(Actor*apActor){
 RandomDialogueFunctor func={apActor};
 const BSTArray<ActorHandle>&actors=BSTSingletonSDMBase_pinstanceS_15->HighActors();
 const ActorHandle*current=actors.begin();const ActorHandle*finish=actors.end();
 for(;current!=finish;++current){if(RandomDialogueFunctor_operator_call(&func,*current)!=BSContainer::Continue)break;}
}
}   // namespace ns_AIProcess_SendRandomDialogue

// @f4 0x140e39fa0
namespace ns_AIProcess_ClearGreetingInfoData {
struct AIProcess_ClearGreetingInfoData_State
{
    uint8_t unk000[0x438];
    void*   target; // 0x438
};

// Reasoned: clears the state's target (0x10 -> 0x438) and refreshes, when there is a state.
struct AIProcess_ClearGreetingInfoData_Owner
{
    void AIProcess_ClearSubtitleItem();
    void AIProcess_ClearGreetingInfoData();

    uint8_t              unk00[0x10];
    AIProcess_ClearGreetingInfoData_State* state; // 0x10
};

void AIProcess_ClearGreetingInfoData_Owner::AIProcess_ClearGreetingInfoData()
{
    if (state)
    {
        state->target = NULL;
        AIProcess_ClearSubtitleItem();
    }
}
}   // namespace ns_AIProcess_ClearGreetingInfoData

// @f4 0x140e39fd0
namespace ns_AIProcess_SetupNewPackage {
uint64_t AIProcess_SetCurrentActionComplete(uint64_t, uint32_t);
uint64_t AIProcess_SetTargetActivated(uint64_t, uint32_t);
uint64_t AIProcess_SetPackageIdleDone(uint64_t, uint32_t);
uint64_t AIProcess_SetPackageDoneOnce(uint64_t, uint32_t);
uint64_t AIProcess_SetFollowTarget(uint64_t, uint64_t);
uint64_t AIProcess_SetEscortingPlayer(uint64_t, uint32_t);
uint64_t AIProcess_ClearTarget(uint64_t);
uint64_t AIProcess_ClearAcquireList(uint64_t);
uint64_t MiddleHighUtil_ClearReservation(uint64_t, uint64_t);

extern uint32_t BSUntypedPointerHandle_21_5_hNull;

void AIProcess_SetupNewPackage(uint64_t arg1)
{
    uint32_t outputValue1;
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0xa8) = static_cast<uint64_t>(0);
    if (!(value101 == 0)) {
        *reinterpret_cast<uint16_t*>(value101 + 0x494) = static_cast<uint16_t>(2);
        const uint64_t value471 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        if (!(value471 == 0)) {
            *reinterpret_cast<uint8_t*>(value471 + 0x577) = static_cast<uint8_t>(0);
        }
        AIProcess_SetCurrentActionComplete(arg1, 0);
        AIProcess_SetTargetActivated(arg1, 0);
        AIProcess_SetPackageIdleDone(arg1, 0);
        AIProcess_SetPackageDoneOnce(arg1, 0);
        const uint32_t value1031 = BSUntypedPointerHandle_21_5_hNull;
        outputValue1 = value1031;
        AIProcess_SetFollowTarget(arg1, reinterpret_cast<uintptr_t>(&outputValue1));
        AIProcess_SetEscortingPlayer(arg1, 0);
        AIProcess_ClearTarget(arg1);
        AIProcess_ClearAcquireList(arg1);
        const uint64_t value1521 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        MiddleHighUtil_ClearReservation(arg1, value1521);
        const uint64_t value1641 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        *reinterpret_cast<uint64_t*>(value1641 + 0x3b0) = static_cast<uint64_t>(0);
    }
    const uint64_t value1751 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (!(value1751 == 0)) {
        *reinterpret_cast<uint8_t*>(value1751 + 0x578) = static_cast<uint8_t>(0);
        const uint64_t value1911 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        *reinterpret_cast<uint32_t*>(value1911 + 0x450) = 0;
        const uint64_t value2011 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        *reinterpret_cast<uint32_t*>(value2011 + 0x37c) = 0;
        const uint64_t value2111 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        *reinterpret_cast<uint8_t*>(value2111 + 0x579) = static_cast<uint8_t>(0);
        const uint64_t value2221 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        *reinterpret_cast<uint32_t*>(value2221 + 0x3a4) = 0;
        const uint64_t value2321 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        *reinterpret_cast<uint8_t*>(value2321 + 0x573) = static_cast<uint8_t>(0);
        const uint64_t value2431 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        *reinterpret_cast<uint8_t*>(value2431 + 0x58b) = static_cast<uint8_t>(0);
        const uint64_t value2541 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        *reinterpret_cast<uint8_t*>(value2541 + 0x588) = static_cast<uint8_t>(0);
    }
}
}   // namespace ns_AIProcess_SetupNewPackage

// @f4 0x140e3a0f0
namespace ns_AIProcess_GetSubtitleItem {
extern "C" void BSFixedStringCS_ctor_char(void* self, void* name);
extern "C" void atexit_atonexit(void* self);
extern "C" uint32_t BSFixedStringCS_QEmptyString_local_static_guard;
extern "C" char BSFixedStringCS_QEmptyString_empty;
extern "C" char string_2;
extern "C" char atexit_BSFixedStringCS_QEmptyString_empty_address;

struct Cls {
    uint8_t unk00[0x10];
    uint8_t* ptr10;
};

extern "C" void* AIProcess_GetSubtitleItem(Cls* self)
{
    uint8_t* p = self->ptr10;
    if (p != nullptr) {
        return p + 0x2E0;
    }
    if ((BSFixedStringCS_QEmptyString_local_static_guard & 1U) == 0) {
        BSFixedStringCS_QEmptyString_local_static_guard |= 1U;
        BSFixedStringCS_ctor_char(&BSFixedStringCS_QEmptyString_empty, &string_2);
        atexit_atonexit(&atexit_BSFixedStringCS_QEmptyString_empty_address);
    }
    return &BSFixedStringCS_QEmptyString_empty;
}
}   // namespace ns_AIProcess_GetSubtitleItem

// @f4 0x140e3a170
namespace ns_AIProcess_ClearSubtitleItem {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x2e0];
    unsigned char m2e0; // +0x2e0
};

extern int BSFixedStringCS_QEmptyString_local_static_guard;
extern unsigned char string_2[];
extern unsigned char BSFixedStringCS_QEmptyString_empty[];
void* BSFixedStringCS_ctor_char(void*, void*);
void BSFixedStringCS_operator_assign_BSFixedString(void*, void*);
void* atexit_atonexit(void (*)());
void atexit_BSFixedStringCS_QEmptyString_empty();

void AIProcess_ClearSubtitleItem(Object* apArg1)
{
    if (apArg1->m10 != 0)
    {
        if ((BSFixedStringCS_QEmptyString_local_static_guard & 1) == 0)
        {
            BSFixedStringCS_QEmptyString_local_static_guard = BSFixedStringCS_QEmptyString_local_static_guard | 1;
            BSFixedStringCS_ctor_char(BSFixedStringCS_QEmptyString_empty, string_2);
            atexit_atonexit(atexit_BSFixedStringCS_QEmptyString_empty);
        }
        BSFixedStringCS_operator_assign_BSFixedString(&apArg1->m10->m2e0, BSFixedStringCS_QEmptyString_empty);
        return;
    }
}
}   // namespace ns_AIProcess_ClearSubtitleItem

// @f4 0x140e3a380
namespace ns_AIProcess_SetAvoidWaitTimer {
// AIProcess_SetAvoidWaitTimer: sets the float at +0x2D8 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    float    value;  // 2D8
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner* inner;  // 10

    void AIProcess_SetAvoidWaitTimer(float a_value);
};

void Object::AIProcess_SetAvoidWaitTimer(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace ns_AIProcess_SetAvoidWaitTimer

// @f4 0x140e3a3a0
namespace ns_AIProcess_RemoveAvoidPathingNode {
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);
extern void MemoryManager_UpdateInitState(uint64_t, uint64_t);

void AIProcess_RemoveAvoidPathingNode(int64_t argument1,int64_t argument2)
{
  int64_t value1;
  int64_t value2;

  value1 = *(int64_t *)(argument1 + 0x10);
  if ((value1 == 0) || (value2 = *(int64_t *)(value1 + 0x2d0), value2 == 0)) {
    return;
  }
  do {
  } while (*(int64_t *)(value2 + 0x28) != argument2);
  *(uint64_t *)(value1 + 0x2d0) = *(uint64_t *)(value2 + 0x30);
  if (MemoryManager_Instance_uiinitFence != 2) {
    MemoryManager_UpdateInitState((uint64_t)(MemoryManager_Instance_cbuffer), (uint64_t)(&MemoryManager_Instance_uiinitFence));
  }
  MemoryManager_Deallocate((uint64_t)(MemoryManager_Instance_cbuffer), (uint64_t)(value2), (uint64_t)(0));
  return;
}
}   // namespace ns_AIProcess_RemoveAvoidPathingNode

// @f4 0x140e3a420
namespace ns_AIProcess_GetHeadTrackChangeTimer {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x254.  src: reasoned name
struct Part {
    char unknown000[0x254];
    float value;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    float AIProcess_GetHeadTrackChangeTimer() const;
};

// The part's value, or the default when there is no part.
float Owner::AIProcess_GetHeadTrackChangeTimer() const
{
    return part ? part->value : 1.0f;
}
}   // namespace ns_AIProcess_GetHeadTrackChangeTimer

// @f4 0x140e3a450
namespace ns_AIProcess_SetHeadTrackChangeTimer {
// The object whose field is written; the written float lives at offset 0x254.
struct TargetObject {
    char pad00[0x254];
    float value;
};

// The receiver: holds the target pointer at offset 0x10.
struct Container {
    char pad00[0x10];
    TargetObject* target;
};

void AIProcess_SetHeadTrackChangeTimer(Container* self, float value) {
    TargetObject* target = self->target;
    if (target)
        target->value = value;
}
}   // namespace ns_AIProcess_SetHeadTrackChangeTimer

// @f4 0x140e3a470
namespace ns_AIProcess_GetActivationHeight {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset17C(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[95];
    }
    return 0.0f;
}
}   // namespace ns_AIProcess_GetActivationHeight

// @f4 0x140e3a490
namespace ns_AIProcess_SetActivationHeight {
// AIProcess_SetActivationHeight: sets the float at +0x17C of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint32_t unk178;  // 178
    float    value;  // 17C
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner* inner;  // 10

    void AIProcess_SetActivationHeight(float a_value);
};

void Object::AIProcess_SetActivationHeight(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace ns_AIProcess_SetActivationHeight

// @f4 0x140e3a4b0
namespace ns_AIProcess_ClearLastHeadTrackTarget {
extern "C" {
    extern uint32_t BSUntypedPointerHandle_21_5_hNull;
}

struct AIProcess_ClearLastHeadTrackTarget_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void AIProcess_ClearLastHeadTrackTarget(AIProcess_ClearLastHeadTrackTarget_Struct* self)
{
    uint64_t rdx = self->unk10;

    if (rdx != 0)
    {
        uint32_t val = BSUntypedPointerHandle_21_5_hNull;
        uint32_t* target = (uint32_t*)rdx;
        target[0x270 / 4] = val;
    }
}
}   // namespace ns_AIProcess_ClearLastHeadTrackTarget

// @f4 0x140e3a690
namespace ns_AIProcess_CleanUpGreetingInfo {
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
void DialogueItem_dtor(uint64_t);
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);

void AIProcess_CleanUpGreetingInfo(int64_t argument1)

{
  int64_t value1;

  if (*(int64_t *)(argument1 + 0x10) != 0) {
    value1 = *(int64_t *)(*(int64_t *)(argument1 + 0x10) + 0x438);
    if (value1 != 0) {
      DialogueItem_dtor((uint64_t)(value1));
      if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
      }
      MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(value1),(uint64_t)(0));
    }
    *(uint64_t *)(*(int64_t *)(argument1 + 0x10) + 0x438) = 0;
    *(uint32_t *)(*(int64_t *)(argument1 + 0x10) + 0x440) = 0;
    *(uint8_t *)(*(int64_t *)(argument1 + 0x10) + 0x579) = 0;
    *(uint8_t *)(*(int64_t *)(argument1 + 0x10) + 0x570) = 0;
    *(uint32_t *)(*(int64_t *)(argument1 + 0x10) + 0x548) = 0xbf800000;
    *(uint16_t *)(*(int64_t *)(argument1 + 0x10) + 0x54c) = 0;
  }
  return;
}
}   // namespace ns_AIProcess_CleanUpGreetingInfo

// @f4 0x140e3a750
namespace ns_AIProcess_QueueDeathDialogue {
extern "C" void* pPlayer_2;
extern "C" void AIProcess_QueueDialogueToSay(void* self, void* a, uint32_t b, uint32_t c, void* d, void* e);

struct Cls {
    uint8_t unk00[0x10];
    uint8_t* ptr10;
};

extern "C" void AIProcess_QueueDeathDialogue(Cls* self, void* arg)
{
    uint8_t* p = self->ptr10;
    if (p != nullptr && arg != nullptr && p[0x58a] == 0) {
        void* v = pPlayer_2;
        AIProcess_QueueDialogueToSay(self, arg, 3, 0x20, nullptr, v);
        self->ptr10[0x58a] = 1;
    }
}
}   // namespace ns_AIProcess_QueueDeathDialogue

// @f4 0x140e3a7b0
namespace ns_AIProcess_ClearDeathDialogue {
// The part's setting at +0x58a.  src: reasoned name
struct Part {
    char unknown000[0x58a];
    uint8_t setting;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void AIProcess_ClearDeathDialogue();
};

// Sets the part's setting to 0, if there is a part.
void Owner::AIProcess_ClearDeathDialogue()
{
    if (part)
        part->setting = 0;
}
}   // namespace ns_AIProcess_ClearDeathDialogue

// @f4 0x140e3a9c0
namespace ns_AIProcess_PlayQueuedGreeting {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x10];
    Object3* m10;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual unsigned char vf78();
};

struct Object3
{
    uint8_t pad0[0x308];
    unsigned char m308;
    uint8_t pad309[0xf];
    unsigned int m318;
};

struct Object4
{
    Object5* m0;
};

struct Object5
{
    Object6* m0;
};

struct Object6
{
    int m0;
    int m4;
    void* m8;
    void* m10;
};

extern void* pPlayer_2;
void operator_delete_void(void*);
void* AIProcess_ProcessGreet_Actor_TESTopic_TESTopicInfo_bool_bool_bool_bool(Object*, void*, void*, void*, unsigned char, unsigned char, unsigned char, unsigned char);
void* AIProcess_ProcessGreet_AIProcess_High(Object*, void*, int, int, void*, __int64, unsigned char, unsigned char, unsigned char, unsigned char);
void* BSTArray_QueuedDialogueType_BSTArrayHeapAllocator_Remove(Object4*, int, int);

void AIProcess_PlayQueuedGreeting(Object* apArg1, Object2* apArg2)
{
    if (apArg1->m10 != 0)
    {
        unsigned char result = apArg2->vf78();
        if (result == 0 && apArg1->m10->m318 > 0)
        {
            Object4* sub = (Object4*)&apArg1->m10->m308;
            Object6* value3 = sub->m0->m0;
            BSTArray_QueuedDialogueType_BSTArrayHeapAllocator_Remove(sub, 0, 0 + 1);
            if (value3 != 0)
            {
                if (value3->m8 != 0)
                {
                    AIProcess_ProcessGreet_Actor_TESTopic_TESTopicInfo_bool_bool_bool_bool(apArg1, apArg2, value3->m8, value3->m10, 0, 0, 0, 0);
                }
                else
                {
                    AIProcess_ProcessGreet_AIProcess_High(apArg1, apArg2, value3->m0, value3->m4, pPlayer_2, 0, 0, 0, 0, 0);
                }
            }
            operator_delete_void(value3);
            return;
        }
        AIProcess_ProcessGreet_Actor_TESTopic_TESTopicInfo_bool_bool_bool_bool(apArg1, apArg2, 0, 0, 0, 0, 0, 0);
    }
}
}   // namespace ns_AIProcess_PlayQueuedGreeting

// @f4 0x140e3aaf0
namespace ns_AIProcess_ClearQueueofGreetings {
extern "C" {
    extern void ClearArray_QueuedDialogueType_BSTArrayHeapAllocator(void* rcx, uint8_t dl);
}

struct AIProcess_ClearQueueofGreetings_Object
{
    uint8_t unk00[0x10];
    void* unk10;
};

extern "C" void AIProcess_ClearQueueofGreetings(AIProcess_ClearQueueofGreetings_Object* rcx)
{
    void* ptr = rcx->unk10;

    if (ptr != nullptr)
    {
        void* adjusted_ptr = (uint8_t*)ptr + 0x308;
        ClearArray_QueuedDialogueType_BSTArrayHeapAllocator(adjusted_ptr, 1);
    }
}
}   // namespace ns_AIProcess_ClearQueueofGreetings

// @f4 0x140e3ab10
namespace ns_AIProcess_GetGreetingsQueued {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalDwordAt10Offset318(const uint32_t* const* fields) {
    const uint32_t* values = fields[2];
    if (values && values[198]) {
        return true;
    }
    return false;
}
}   // namespace ns_AIProcess_GetGreetingsQueued

// @f4 0x140e3ab30
namespace ns_AIProcess_GetGreetingInfo {
extern "C" void AIProcess_CleanUpGreetingInfo(void* self);

// src: reasoned name
struct Object
{
    uint8_t m_auGap000[0x20];
    void*   m_pField20;   // 0x20
};

// src: reasoned name
struct Node
{
    uint8_t m_auGap000[0x438];
    Object* m_pField438;  // 0x438
};

// src: reasoned name
struct Self
{
    uint8_t m_auGap00[0x10];
    Node*   m_pField10;   // 0x10
};

// src: reasoned name
Object* AIProcess_GetGreetingInfo(Self* self)
{
    Node* node = self->m_pField10;
    if (!node)
        return NULL;

    Object* object = node->m_pField438;
    if (!object || object->m_pField20)
        return object;

    AIProcess_CleanUpGreetingInfo(self);
    return NULL;
}
}   // namespace ns_AIProcess_GetGreetingInfo

// @f4 0x140e3ab70
namespace ns_AIProcess_SkipRestofGreeting {
struct AIProcess_SkipRestofGreeting_Input
{
    uint8_t unk00[0x10];
    void* ptr_rax;
};

struct AIProcess_SkipRestofGreeting_SubTarget
{
    uint8_t unk00[0x438];
    void* ptr_rax_final;
};

extern "C" void AIProcess_SkipRestofGreeting(AIProcess_SkipRestofGreeting_Input* self)
{
    void* rax_val = self->ptr_rax;
    if (rax_val != nullptr)
    {
        AIProcess_SkipRestofGreeting_SubTarget* sub_target = (AIProcess_SkipRestofGreeting_SubTarget*)rax_val;
        void* rax_final = sub_target->ptr_rax_final;
        if (rax_final != nullptr)
        {
            uint8_t* target = (uint8_t*)rax_final;
            target[0x3c] = 1;
        }
    }
}
}   // namespace ns_AIProcess_SkipRestofGreeting

// @f4 0x140e3aba0
namespace ns_AIProcess_GetSkippingRestofGreeting {
struct SubData
{
    uint8_t unk00[0x3c];
    uint8_t flag;
};

struct IntermediateData
{
    uint8_t unk00[0x438];
    SubData* subData;
};

struct TargetStruct
{
    uint8_t unk00[0x10];
    IntermediateData* intermediate;
};

extern "C" uint8_t AIProcess_GetSkippingRestofGreeting(TargetStruct* self)
{
    if (self->intermediate != nullptr)
    {
        if (self->intermediate->subData != nullptr)
        {
            return self->intermediate->subData->flag;
        }
    }

    return 0;
}
}   // namespace ns_AIProcess_GetSkippingRestofGreeting

// @f4 0x140e3abd0
namespace ns_AIProcess_ProcessObserveCombat {
struct PathingRefCounted {
  virtual ~PathingRefCounted() throw();
  long uiRefCount;
  void Inc() throw() { _InterlockedIncrement(&uiRefCount); }
  void Dec() throw() {
    if (_InterlockedDecrement(&uiRefCount) == 0)
      delete this;
  }
};
template <class T> struct BSTSmartPointer {
  T *ptr;
  BSTSmartPointer(T *p = 0) throw() : ptr(p) {
    if (p)
      p->Inc();
  }
  ~BSTSmartPointer() throw() {
    T *old = ptr;
    if (old)
      old->Dec();
  }
  __forceinline void Set(T *p) throw() {
    T *old = ptr;
    if (old != p) {
      if (p)
        p->Inc();
      ptr = p;
      if (old)
        old->Dec();
    }
  }
  __forceinline void Assign(const BSTSmartPointer &other) throw() {
    T *old = ptr;
    T *p = other.ptr;
    if (p != old) {
      if (p)
        p->Inc();
      ptr = p;
      if (old)
        old->Dec();
    }
  }
  T *operator->() const { return ptr; }
};
struct IMovementParameters : PathingRefCounted {};
class BSPathingAvoidNodeArray;
extern void BSTArrayRefCounted_BSPathingAvoidNode_BSTArrayHeapAllocator_DecRefCount(BSPathingAvoidNodeArray *) throw();
class BSPathingAvoidNodeArray {
public:
  char nodes[24];
  long uiRefCount;
  void Inc() throw() { _InterlockedIncrement(&uiRefCount); }
  void Dec() throw() { BSTArrayRefCounted_BSPathingAvoidNode_BSTArrayHeapAllocator_DecRefCount(this); }
};
class BSPathingLocation {
public:
  NiPoint3 Location;
  void *pNavMesh, *pNavMeshes, *spCell;
  unsigned short usTriangle;
  unsigned char uiFlags, uiClientData;
  void ClearAlternateTangent() { uiClientData &= ~2; }
  void MarkStartTangent() { uiClientData |= 1; }
  BSPathingLocation &operator=(const BSPathingLocation &) throw();
  ~BSPathingLocation() throw();
};
struct BSPathingStart {
  BSPathingLocation Location;
  float fHeading;
  void SetLocation(const BSPathingLocation &loc) {
    unsigned char data = Location.uiClientData;
    Location = loc;
    Location.uiClientData = data;
  }
  void SetHeading(float angle) {
    fHeading = angle;
    Location.ClearAlternateTangent();
    Location.MarkStartTangent();
  }
};
class BSPathingGoal {
public:
  NiPoint3 TargetPoint;
  float fTargetAngleTolerance;
  BSPathingLocation Location;
  float fZDelta, fGoalRadius, fNormalizedSpeedAtGoal;
  void SetPointToFace(const NiPoint3 &, float) throw();
};
struct BSPathingRequest : PathingRefCounted {
  BSPathingStart Start;
  BSPathingGoal Goal;
  BSTSmartPointer<BSPathingAvoidNodeArray> spAvoidNodes;
  char restrictionsAndSearch[0xd8 - 0xa0];
  unsigned actorFlags;
  unsigned char traversalFlags;
  char actorAvoidance[0x100 - 0xdd];
  BSTSmartPointer<IMovementParameters> spDefaultParameters;
  char meanderAndIdle[0x140 - 0x108];
};
extern void *operator_new(size_t) throw();
class PathingRequestFlee : public BSPathingRequest {
public:
  static void *operator new(size_t n) throw() { return operator_new(n); }
  PathingRequestFlee() throw();
  float fFleeDistance;
};
class Actor;
class Pathing {
public:
  BSPathingLocation MakePathingLocation(const Actor *) throw();
};
extern Pathing *BSTSingletonSDMBase_pinstanceS_3;
extern unsigned __int64 appTimer_uiLastTime;
class TESPackage : public TESForm {
public:
  unsigned packFlags;
  unsigned char packageType;
  char packageData[0xc8 - 0x25];
};
class SpectatorPackage : public TESPackage {
public:
  unsigned __int64 iLastPathRequestTime;
  bool IsComplete() const throw();
  void Update(Actor *) throw();
  bool IsActorWithinThreatArea(Actor &) const throw();
  void LookAtCombatants(Actor *, bool) throw();
  void MakeCombatComment(Actor *, bool) throw();
  float GetEventRadius() const throw();
  BSPathingAvoidNodeArray *CreateAvoidNodeArray() const throw();
  NiPoint3 GetEventCenter() const throw();
};
struct ActorState {
  void *state;
  unsigned flags[2];
};
struct TESRace : TESForm {
  char raceData[0x1a0 - 0x20];
  unsigned dataFlags;
  bool HasFlag(unsigned bit) const { return (dataFlags >> bit) & 1; }
};
struct ActorDispatch {
  void *referenceMethods[199];
  float (*GetHeading)(Actor *) throw();
};
class Actor {
public:
  ActorDispatch *dispatch;
  char referenceState[0x128 - 8];
  ActorState movement;
  char actorData[0x418 - 0x138];
  TESRace *pRace;
  void EndInterruptPackage(bool) throw();
  unsigned char GetTraversalFlags() const throw();
};
class AIProcess {
public:
  void *pMiddleLow, *pMiddleHigh, *pHigh;
  void ProcessObserveCombat(Actor *apActor) throw();
};
extern TESPackage *AIProcess_GetPackageThatIsRunning_AIProcess_2(AIProcess *) throw();
extern bool Actor_IsPathing(const Actor *) throw();
extern bool ActorState_DoSetMoveMode(ActorState *, unsigned short) throw();
extern void Actor_MakeMovementParametersRun(Actor *,
                          BSTSmartPointer<IMovementParameters> &) throw();
extern void BSPathingRequest_SetActorAvoidanceParametersAllActors(BSPathingRequest *) throw();
extern bool Actor_SetPathfindingFlee(Actor *,
                          const BSTSmartPointer<PathingRequestFlee> &) throw();

// src: PC_PDB_2019 0x140e3abd0
void AIProcess::ProcessObserveCombat(Actor *apActor) throw() {
  if (!pHigh)
    return;
  SpectatorPackage *package =
      static_cast<SpectatorPackage *>(AIProcess_GetPackageThatIsRunning_AIProcess_2(this));
  if (!package || package->packageType != 24)
    return;
  if (package->IsComplete()) {
    apActor->EndInterruptPackage(false);
    return;
  }
  package->Update(apActor);
  bool threatened = package->IsActorWithinThreatArea(*apActor);
  if (!Actor_IsPathing(apActor)) {
    package->LookAtCombatants(apActor, true);
    package->MakeCombatComment(apActor, true);
    if (appTimer_uiLastTime > package->iLastPathRequestTime + 1500) {
      package->iLastPathRequestTime = appTimer_uiLastTime;
      float radius = package->GetEventRadius();
      ActorState_DoSetMoveMode(&apActor->movement, 128);
      if (threatened) {
        BSTSmartPointer<PathingRequestFlee> spfleeRequest(
            new PathingRequestFlee);
        spfleeRequest->traversalFlags = apActor->GetTraversalFlags();
        spfleeRequest->Start.SetLocation(
            BSTSingletonSDMBase_pinstanceS_3->MakePathingLocation(apActor));
        spfleeRequest->actorFlags =
            (spfleeRequest->actorFlags & ~4u) |
            ((unsigned(!apActor->pRace->HasFlag(20)) | 2u) << 2);
        spfleeRequest->Goal.fGoalRadius = 64.0f;
        {
          BSTSmartPointer<BSPathingAvoidNodeArray> avoid(
              package->CreateAvoidNodeArray());
          spfleeRequest->spAvoidNodes.Set(avoid.ptr);
        }
        spfleeRequest->fFleeDistance = radius + 128.0f;
        spfleeRequest->Start.SetHeading(apActor->dispatch->GetHeading(apActor));
        spfleeRequest->Goal.SetPointToFace(package->GetEventCenter(), FLT_MIN);
        spfleeRequest->Goal.Location.uiFlags |= 2;
        BSTSmartPointer<IMovementParameters> spparameters;
        Actor_MakeMovementParametersRun(apActor, spparameters);
        spfleeRequest->spDefaultParameters.Assign(spparameters);
        BSPathingRequest_SetActorAvoidanceParametersAllActors(spfleeRequest.ptr);
        Actor_SetPathfindingFlee(apActor, spfleeRequest);
      }
    }
  } else {
    package->LookAtCombatants(apActor, true);
    package->MakeCombatComment(apActor, true);
  }
  if (!threatened)
    apActor->EndInterruptPackage(false);
}
}   // namespace ns_AIProcess_ProcessObserveCombat

// @f4 0x140e3af60
namespace ns_AIProcess_SetCommandState {
struct Inner {
    uint8_t unk0[0x430];
    uint64_t f430;
    uint8_t unk438[0x55c - 0x438];
    uint32_t f55c;
    uint8_t unk560[0x575 - 0x560];
    uint8_t f575;
    uint8_t f576;
    uint8_t unk577[0x595 - 0x577];
    uint8_t f595;
};

struct Self {
    uint64_t unk0[2];
    Inner* inner;
};

void Actor_EvaluatePackage(void* r9, bool a2, uint32_t a3);

void AIProcess_SetCommandState(Self* self, uint8_t dl, uint8_t r8b, void* r9) {
    if (!self->inner) {
        return;
    }
    self->inner->f575 = dl;
    if (!dl) {
        r8b = 0;
        if (self->inner->f576 != 0) {
            if (self->inner) {
                self->inner->f430 = 0;
                if (self->inner) {
                    self->inner->f595 = 0;
                }
            }
            if (self->inner) {
                self->inner->f55c = 0;
            }
            if (self->inner) {
                self->inner->f430 = 0;
                if (self->inner) {
                    self->inner->f595 = 0;
                }
            }
            Actor_EvaluatePackage(r9, true, 0);
        }
    }
    self->inner->f576 = r8b;
}
}   // namespace ns_AIProcess_SetCommandState

// @f4 0x140e3b010
namespace ns_AIProcess_GetCommandState {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset575(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1397]) {
        return true;
    }
    return false;
}
}   // namespace ns_AIProcess_GetCommandState

// @f4 0x140e3b030
namespace ns_AIProcess_GetCommandWorkShopState {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset576(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1398]) {
        return true;
    }
    return false;
}
}   // namespace ns_AIProcess_GetCommandWorkShopState

// @f4 0x140e3b050
namespace ns_AIProcess_GetCommandPackage {
// The object referenced through the owner's state pointer. Its layout is only
// known as far as the slot this accessor reads.  src: reasoned name
struct Target
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    void* slot430;                 // +0x430
};

// The owner of the state pointer.  src: reasoned name
struct Owner
{
    uint64_t unk000;                 // +0x00
    uint64_t unk008;                 // +0x08
    Target* target;                  // +0x10
};

// Returns the state slot of the target, or null when no target is set.
void* AIProcess_GetCommandPackage(Owner* self)
{
    Target* target = self->target;
    return target ? target->slot430 : nullptr;
}
}   // namespace ns_AIProcess_GetCommandPackage

// @f4 0x140e3b070
namespace ns_AIProcess_SetCommandPackage {
struct ActorOwner
{
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

struct ActorProcess
{
    char pad00[0x430];
    void* unk430;
    char pad438[0x595 - 0x438];
    bool unk595;
};

void AIProcess_SetCommandPackage(ActorOwner* owner, void* value)
{
    ActorProcess* process = (ActorProcess*)owner->unk10;
    if (process == NULL)
        return;

    process->unk430 = value;

    process = (ActorProcess*)owner->unk10;
    if (value == NULL)
    {
        if (process != NULL)
            process->unk595 = false;
    }
    else
    {
        if (process != NULL)
            process->unk595 = true;
    }
}
}   // namespace ns_AIProcess_SetCommandPackage

// @f4 0x140e3b0b0
namespace ns_AIProcess_QCommandType {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

int AIProcess_QCommandType(Obj* self) { return self->m_value ? *(int*)(self->m_value + 0x55c) : 0; }
}   // namespace ns_AIProcess_QCommandType

// @f4 0x140e3b0d0
namespace ns_AIProcess_SetCommandType {
// The part's setting at +0x55c.  src: reasoned name
struct Part {
    char unknown000[0x55c];
    uint32_t setting;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void AIProcess_SetCommandType(uint32_t value);
};

// Sets the part's setting, if there is a part.
void Owner::AIProcess_SetCommandType(uint32_t value)
{
    if (part)
        part->setting = value;
}
}   // namespace ns_AIProcess_SetCommandType

// @f4 0x140e3b0f0
namespace ns_AIProcess_QBlockPackageEvalForCompanionCommand {
unsigned char AIProcess_IsPackageDone(__int64, __int64, int);

unsigned char AIProcess_QBlockPackageEvalForCompanionCommand(__int64 obj, __int64 value)
{
    __int64 ptr;
    unsigned int value2;
    ptr = *(__int64*)((char*)obj + 0x10);
    if (ptr != 0) {
        value2 = *(int*)((char*)ptr + 0x55c);
        if ((int)value2 > 0) {
            if ((int)value2 > 9) {
                if (value2 != 10) {
                    if (value2 == 11) goto done;
                    if (value2 != 12) goto done2;
                }
                return AIProcess_IsPackageDone(obj, value, value2) == 0;
            }
            done:
            return 1;
        }
    }
    done2:
    return 0;
}
}   // namespace ns_AIProcess_QBlockPackageEvalForCompanionCommand

// @f4 0x140e3b150
namespace ns_AIProcess_GetCurrentRetrieveTarget {
// The part's value at +0x560.  src: reasoned name
struct Part {
    char unknown000[0x560];
    void* value;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void* AIProcess_GetCurrentRetrieveTarget() const;
};

// The part's value, or null when there is no part.
void* Owner::AIProcess_GetCurrentRetrieveTarget() const
{
    return part ? part->value : 0;
}
}   // namespace ns_AIProcess_GetCurrentRetrieveTarget

// @f4 0x140e3b170
namespace ns_AIProcess_SetCurrentRetrieveTarget {
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual __int64 Unk_33();
};
struct VObject2 {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual __int64 Unk_33();
};
struct VObject3 {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual __int64 Unk_33();
};

extern unsigned char BSTSingletonExplicit_pInstanceS[];
void ExtraDataList_SetExtraFlag(__int64, int, int);
void BGSDynamicPersistenceManager_PromoteReference(__int64, __int64, __int64);
void BGSDynamicPersistenceManager_DemoteReference(__int64, __int64, __int64, int);

void AIProcess_SetCurrentRetrieveTarget(__int64 obj, __int64 value, __int64 value2)
{
    __int64 ptr2;
    __int64 ptr3;
    __int64 ptr4;
    __int64 ptr5;
    __int64 value3;
    __int64 ptr6;
    __int64 ptr = *(__int64*)((char*)obj + 0x10);
    if (ptr != 0) {
        ptr2 = *(__int64*)((char*)ptr + 0x560);
        if (ptr2 != 0) {
            ptr3 = ((VObject*)ptr2)->Unk_33();
            if (ptr3 != 0) {
                ExtraDataList_SetExtraFlag(*(__int64*)((char*)ptr3 + 0x100), (unsigned int)(0 + 2), 0);
                BGSDynamicPersistenceManager_DemoteReference(*(__int64*)BSTSingletonExplicit_pInstanceS, ptr3, value2, 0);
            }
        }
        *(__int64*)((char*)*(__int64*)((char*)obj + 0x10) + 0x560) = value;
        ptr4 = *(__int64*)((char*)*(__int64*)((char*)obj + 0x10) + 0x560);
        if (ptr4 != 0) {
            if (((VObject2*)ptr4)->Unk_33() != 0) {
                ptr5 = *(__int64*)((char*)obj + 0x10);
                value3 = *(__int64*)BSTSingletonExplicit_pInstanceS;
                ptr6 = *(__int64*)((char*)ptr5 + 0x560);
                BGSDynamicPersistenceManager_PromoteReference(value3, ((VObject3*)ptr6)->Unk_33(), value2);
            }
        }
    }
}
}   // namespace ns_AIProcess_SetCurrentRetrieveTarget

// @f4 0x140e3b250
namespace ns_AIProcess_SetQueuedDialogueTarget {
// src: RTTI (class key)
class Actor;

// A handle into the object handle table: index and age bits.  src: modding community (Buffout 4 PDB)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

// A typed handle.  src: modding community (Buffout 4 PDB)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) { this->handle = other.handle; }
};

// src: RTTI
class MiddleHighProcessData {
public:
    uint8_t pad000[0x568];
    BSPointerHandle<Actor> queuedDialogueTarget;
};

// An actor's AI state, in parts that exist only while the actor is processed at that level.  src: RTTI
class AIProcess {
public:
    void SetQueuedDialogueTarget(BSPointerHandle<Actor> handle);

    uint8_t pad00[0x10];
    MiddleHighProcessData* middleHigh;
};

// Stores the handle when the process has its middleHigh part.  src: modding community (Buffout 4 PDB)
void AIProcess::SetQueuedDialogueTarget(BSPointerHandle<Actor> handle)
{
    if (middleHigh) {
        middleHigh->queuedDialogueTarget = handle;
    }
}
}   // namespace ns_AIProcess_SetQueuedDialogueTarget

// @f4 0x140e3b270
namespace ns_AIProcess_QTalkingtoPC {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset574(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1396]) {
        return true;
    }
    return false;
}
}   // namespace ns_AIProcess_QTalkingtoPC

// @f4 0x140e3b290
namespace ns_AIProcess_SetTalkingtoPC {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void AIProcess_SetTalkingtoPC(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x574] = v; }
}   // namespace ns_AIProcess_SetTalkingtoPC

// @f4 0x140e3b2b0
namespace ns_AIProcess_SetBreathTimer {
// AIProcess_SetBreathTimer: sets the float at +0x3EC of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint32_t unk3E8;  // 3E8
    float    value;  // 3EC
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner* inner;  // 10

    void AIProcess_SetBreathTimer(float a_value);
};

void Object::AIProcess_SetBreathTimer(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace ns_AIProcess_SetBreathTimer

// @f4 0x140e3b2d0
namespace ns_AIProcess_GetBreathTimer {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x3ec.  src: reasoned name
struct Part {
    char unknown000[0x3ec];
    float value;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    float AIProcess_GetBreathTimer() const;
};

// The part's value, or the default when there is no part.
float Owner::AIProcess_GetBreathTimer() const
{
    return part ? part->value : 20.0f;
}
}   // namespace ns_AIProcess_GetBreathTimer

// @f4 0x140e3b300
namespace ns_AIProcess_GetGreetingFlag {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset570(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1392]) {
        return true;
    }
    return false;
}
}   // namespace ns_AIProcess_GetGreetingFlag

// @f4 0x140e3b320
namespace ns_AIProcess_SetGreetingFlag {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void AIProcess_SetGreetingFlag(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x570] = v; }
}   // namespace ns_AIProcess_SetGreetingFlag

// @f4 0x140e3b340
namespace ns_AIProcess_GetSoundDelay {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset3C8(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[242];
    }
    return 0.0f;
}
}   // namespace ns_AIProcess_GetSoundDelay

// @f4 0x140e3b360
namespace ns_AIProcess_SetSoundDelay {
// AIProcess_SetSoundDelay: sets the float at +0x3C8 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    float    value;  // 3C8
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner* inner;  // 10

    void AIProcess_SetSoundDelay(float a_value);
};

void Object::AIProcess_SetSoundDelay(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace ns_AIProcess_SetSoundDelay

// @f4 0x140e3b380
namespace ns_AIProcess_AddDynamicIdleCRCImpl {
struct SomeData
{
    char pad00[0x190];
    uint32_t field190;
    uint32_t field194;
    uint32_t field198;
};

struct SomeOwner
{
    char pad00[0x10];
    SomeData* data;
};

void AIProcess_AddDynamicIdleCRCImpl(SomeOwner* owner, uint32_t value)
{
    SomeData* data = owner->data;
    if (data != 0)
    {
        data->field198 = data->field194;
        data = owner->data;
        data->field194 = data->field190;
        owner->data->field190 = value;
    }
}
}   // namespace ns_AIProcess_AddDynamicIdleCRCImpl

// @f4 0x140e3b3c0
namespace ns_AIProcess_GetPreviousDynamicIdleCRCSImpl {
struct HighProcessData { char unk00[0x190]; unsigned int uiPreviousDynamicIdleCRCs[3]; };
class AIProcess
{
public:
    char unk00[0x10];
    HighProcessData* pHigh;
    void GetPreviousDynamicIdleCRCSImpl(unsigned int* CRCA, unsigned int auiRequestSize) const;
};
// src: PC_PDB_2019 0x140e3b3c0
void AIProcess::GetPreviousDynamicIdleCRCSImpl(unsigned int* CRCA, unsigned int auiRequestSize) const
{
    if (pHigh && CRCA)
    {
        unsigned int n = auiRequestSize < 3 ? auiRequestSize : 3;
        for (unsigned int i = 0; i < n; ++i)
            CRCA[i] = pHigh->uiPreviousDynamicIdleCRCs[i];
    }
}
}   // namespace ns_AIProcess_GetPreviousDynamicIdleCRCSImpl

// @f4 0x140e3b410
namespace ns_AIProcess_SetIdleTimer {
// AIProcess_SetIdleTimer: sets the float at +0x3E4 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint32_t unk3E0;  // 3E0
    float    value;  // 3E4
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner* inner;  // 10

    void AIProcess_SetIdleTimer(float a_value);
};

void Object::AIProcess_SetIdleTimer(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace ns_AIProcess_SetIdleTimer

// @f4 0x140e3b720
namespace ns_AIProcess_StartCombatFleePackage {
// Engine types reached by this function. Layouts follow the 1.10.155 symbols.
// src: PDB 1.10.155

class Actor;
class TESNPC;
class TESPackage;
class FleePackage;
class NiAVObject;
struct TESObjectCELL;
struct MiddleHighProcessData;
struct HighProcessData;

// A reference handle is a 32-bit index into the reference table.
struct BSPointerHandle
{
	unsigned int uiHandle;
};

// An interned string; the pointer is the string pool entry.
struct BSFixedString
{
	const void* pData;
};

// The virtual functions of Actor this code reaches.
struct ActorVtbl
{
	void* pUnk000[140];                                            // 0x000
	NiAVObject* (__fastcall* Get3D)(Actor* apThis);                // 0x460
	void* pUnk468[107];                                            // 0x468
	void (__fastcall* InitiateFlee)(Actor* apThis, Actor* apTarget, bool abCheckLineOfSight, bool abRunOnce, bool abFleeToReference,
		TESObjectCELL* apCell, Actor* apFleeTo, float afRadius, float afDelay);  // 0x7C0
};

class Actor
{
public:
	ActorVtbl* pVtbl;  // 0x000
};

// A package keeps its type byte at 0x24; 22 is the flee package.
class TESPackage
{
public:
	char pad00[0x24];          // 0x000
	unsigned char ucPackType;  // 0x024
};

class AIProcess
{
public:
	MiddleHighProcessData* pMiddleLow;    // 0x000
	MiddleHighProcessData* pMiddleHigh;   // 0x008
	HighProcessData* pHigh;               // 0x010

	void StartCombatFleePackage(Actor* apActor, Actor* apTarget);
};

// Data the unit reads, by address.
extern "C" const float real_bf800000;          // -1.0f
extern "C" const char string_46[];         // "%s%s"
extern "C" const char string_842[];         // "AnimFaceArchetypeAfraid"
extern "C" unsigned __int64 sexName_1;     // the female entry of the sex-name table

// Functions the unit calls, by address.
TESNPC* Actor_GetActorBase(Actor* apActor);                                          // Actor::GetActorBase
TESPackage* TESNPC_ComputeEnterCombatOverrideInteruptPackage(TESNPC* apActorBase, Actor* apActor);                 // TESNPC::ComputeEnterCombatOverrideInteruptPackage
void AIProcess_InitiateCombatInterruptOverridePackage_MiddleHigh(AIProcess* apThis, Actor* apActor, TESPackage* apPackage,
	Actor* apTarget);                                                           // AIProcess::InitiateCombatInterruptOverridePackage_MiddleHigh
TESPackage* AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(AIProcess* apThis);                                   // AIProcess::GetRunOncePackage
BSPointerHandle* TESObjectREFR_GetHandle(Actor* apReference, BSPointerHandle* pResult);   // TESObjectREFR::GetHandle
void FleePackage_AddAvoidedRef(FleePackage* apPackage, BSPointerHandle* pHandle);           // FleePackage::AddAvoidedRef
unsigned int Actor_GetSex(Actor* apActor);                                     // Actor::GetSex
BSFixedString* BSFixedString_ctor_char(BSFixedString* pString, const char* pText);                  // BSFixedString::BSFixedString
void BSFixedString_dtor(BSFixedString* pString);                                     // BSFixedString::~BSFixedString
const char* BSFixedString_QString(BSFixedString* pString);                              // BSFixedString::QString
bool AIProcess_TransitionToExpression(AIProcess* apThis, Actor* apActor,
	const BSFixedString& arExpression);                                         // AIProcess::TransitionToExpression
int BSsprintf_char_u_int64_char(char* pBuffer, size_t uiSize, const char* pFormat, ...);      // BSsprintf

// AIProcess::StartCombatFleePackage
// src: PC_PDB_2019 0x140e3b720
void AIProcess::StartCombatFleePackage(Actor* apActor, Actor* apTarget)
{
	char buffer[0x100];
	BSFixedString sAfraid;

	if (this->pMiddleHigh == nullptr)
		return;

	TESPackage* pOverridePackage = TESNPC_ComputeEnterCombatOverrideInteruptPackage(Actor_GetActorBase(apActor), apActor);
	if (pOverridePackage != nullptr)
	{
		if (this->pHigh == nullptr || apActor->pVtbl->Get3D(apActor) != nullptr)
			AIProcess_InitiateCombatInterruptOverridePackage_MiddleHigh(this, apActor, pOverridePackage, apTarget);
		return;
	}

	TESPackage* pRunOncePackage = AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(this);
	if (pRunOncePackage != nullptr && pRunOncePackage->ucPackType == 22)
	{
		// The handle is written into the storage the face name reuses later.
		FleePackage_AddAvoidedRef((FleePackage*)pRunOncePackage, TESObjectREFR_GetHandle(apTarget, (BSPointerHandle*)&sAfraid));
		return;
	}

	apActor->pVtbl->InitiateFlee(apActor, apTarget, true, true, false, nullptr, nullptr,
		real_bf800000, real_bf800000);

	BSFixedString_ctor_char(&sAfraid, string_842);

	if (Actor_GetSex(apActor) == 1)
	{
		BSsprintf_char_u_int64_char(buffer, 0x100, string_46, (const char*)sexName_1,
			BSFixedString_QString(&sAfraid));
		BSFixedString sExpression;
		bool bTransitioned = AIProcess_TransitionToExpression(this, apActor, *BSFixedString_ctor_char(&sExpression, buffer));
		BSFixedString_dtor(&sExpression);
		if (bTransitioned)
			goto finished;
	}
	AIProcess_TransitionToExpression(this, apActor, sAfraid);

finished:
	BSFixedString_dtor(&sAfraid);
}
}   // namespace ns_AIProcess_StartCombatFleePackage

// @f4 0x140e3b8d0
namespace ns_AIProcess_CallforHelp {
extern void* TaskQueueInterface_pInstance;

void TaskQueueInterface_QueueCallForHelp(void*);

void AIProcess_CallforHelp(void*, void*, void* value3)
{
    if (value3 != 0) {
        TaskQueueInterface_QueueCallForHelp(TaskQueueInterface_pInstance);
    }
}
}   // namespace ns_AIProcess_CallforHelp

// @f4 0x140e3ba60
namespace ns_AIProcess_SetStaggerDirection {
// AIProcess_SetStaggerDirection: sets the float at +0x358 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    float    value;  // 358
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner* inner;  // 10

    void AIProcess_SetStaggerDirection(float a_value);
};

void Object::AIProcess_SetStaggerDirection(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace ns_AIProcess_SetStaggerDirection

// @f4 0x140e3ba80
namespace ns_AIProcess_GetStaggerDirection {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset358(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[214];
    }
    return 0.0f;
}
}   // namespace ns_AIProcess_GetStaggerDirection

// @f4 0x140e3baa0
namespace ns_AIProcess_SetStaggerMagnitude {
// AIProcess_SetStaggerMagnitude: sets the float at +0x35C of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint32_t unk358;  // 358
    float    value;  // 35C
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner* inner;  // 10

    void AIProcess_SetStaggerMagnitude(float a_value);
};

void Object::AIProcess_SetStaggerMagnitude(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace ns_AIProcess_SetStaggerMagnitude

// @f4 0x140e3bac0
namespace ns_AIProcess_GetStaggerMagnitude {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset35C(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[215];
    }
    return 0.0f;
}
}   // namespace ns_AIProcess_GetStaggerMagnitude

// @f4 0x140e3bae0
namespace ns_AIProcess_CalculateMoveMode {
class AIProcess;

class ActorState
{
    friend class AIProcess;
public:
    virtual ~ActorState();

    uint16_t GetMoveModeForMaxSpeed(uint8_t aucMaxSpeed);

    // src: CommonLibF4
    uint32_t : 14;
    uint32_t flyState : 3;
    uint32_t lifeState : 4;
    uint32_t : 8;
    uint32_t forceRun : 1;

    uint32_t GetLifeState() const { return lifeState; }
    uint32_t GetFlyState() const { return flyState; }
    bool GetForceRun() const { return static_cast<bool>(forceRun); }
    uint16_t GetMoveMode() const { return DoGetMoveMode(); }

protected:
    uint16_t DoGetMoveMode() const;
};

class TESObjectREFR : public TESForm
{
    uint64_t pad020[(0x110 - 0x20) / sizeof(uint64_t)];
};

class MagicTarget
{
public:
    virtual ~MagicTarget();

private:
    uint64_t pad008[2];
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    virtual void V72(); virtual void V73(); virtual void V74(); virtual void V75();
    virtual void V76(); virtual void V77(); virtual void V78(); virtual void V79();
    virtual void V80(); virtual void V81(); virtual void V82(); virtual void V83();
    virtual void V84(); virtual void V85(); virtual void V86(); virtual void V87();
    virtual void V88(); virtual void V89(); virtual void V90(); virtual void V91();
    virtual void V92(); virtual void V93(); virtual void V94(); virtual void V95();
    virtual void V96(); virtual void V97(); virtual void V98(); virtual void V99();
    virtual void V100(); virtual void V101(); virtual void V102(); virtual void V103();
    virtual void V104(); virtual void V105(); virtual void V106(); virtual void V107();
    virtual void V108(); virtual void V109(); virtual void V110(); virtual void V111();
    virtual void V112(); virtual void V113(); virtual void V114(); virtual void V115();
    virtual void V116(); virtual void V117(); virtual void V118(); virtual void V119();
    virtual void V120(); virtual void V121(); virtual void V122(); virtual void V123();
    virtual void V124(); virtual void V125(); virtual void V126(); virtual void V127();
    virtual void V128(); virtual void V129(); virtual void V130(); virtual void V131();
    virtual void V132(); virtual void V133(); virtual void V134(); virtual void V135();
    virtual void V136(); virtual void V137(); virtual void V138(); virtual void V139();
    virtual void V140(); virtual void V141(); virtual void V142(); virtual void V143();
    virtual void V144(); virtual void V145(); virtual void V146(); virtual void V147();
    virtual void V148(); virtual void V149(); virtual void V150(); virtual void V151();
    virtual void V152(); virtual void V153(); virtual void V154(); virtual void V155();
    virtual void V156(); virtual void V157(); virtual void V158(); virtual void V159();
    virtual void V160(); virtual void V161(); virtual void V162(); virtual void V163();
    virtual void V164(); virtual void V165(); virtual void V166(); virtual void V167();
    virtual void V168(); virtual void V169(); virtual void V170(); virtual void V171();
    virtual void V172(); virtual void V173(); virtual void V174(); virtual void V175();
    virtual void V176(); virtual void V177(); virtual void V178(); virtual void V179();
    virtual void V180(); virtual void V181(); virtual void V182(); virtual void V183();
    virtual void V184(); virtual void V185(); virtual void V186(); virtual void V187();
    virtual void V188(); virtual void V189(); virtual void V190(); virtual void V191();
    virtual void V192(); virtual void V193(); virtual void V194(); virtual void V195();
    virtual void V196(); virtual void V197(); virtual void V198(); virtual void V199();
    virtual void V200(); virtual void V201(); virtual void V202(); virtual void V203();
    virtual void V204(); virtual void V205(); virtual void V206(); virtual void V207();
    virtual void V208(); virtual void V209(); virtual void V210(); virtual void V211();
    virtual void V212(); virtual void V213(); virtual void V214(); virtual void V215();
    virtual void V216(); virtual void V217(); virtual void V218(); virtual void V219();
    virtual void V220(); virtual void V221(); virtual void V222(); virtual void V223();
    virtual void V224(); virtual void V225(); virtual void V226(); virtual void V227();
    virtual void V228(); virtual void V229(); virtual void V230(); virtual void V231();
    virtual void V232(); virtual void V233(); virtual void V234(); virtual void V235();
    virtual void V236(); virtual void V237(); virtual void V238(); virtual void V239();
    virtual void V240(); virtual void V241(); virtual void V242(); virtual void V243();
    virtual void V244(); virtual void V245(); virtual void V246(); virtual void V247();
    virtual void V248(); virtual void V249(); virtual void V250(); virtual void V251();
    virtual bool IsInCombat() const;

};

struct MiddleLowProcessData;
struct MiddleHighProcessData;
struct HighProcessData;

class ActorPackage
{
public:
    // src: CommonLibF4
    uint64_t pad000[3];
    uint32_t target;
    int currentProcedureIndex;
    float packageStartTime;
    uint32_t modifiedPackageFlag;
    uint16_t modifiedInterruptFlag;
    int8_t actorPackageFlags;
    uint8_t preferredSpeed;

    bool HasMaxSpeed() const { return static_cast<bool>((modifiedPackageFlag >> 13) & 1); }
};

class AIProcess
{
public:
    ActorPackage* GetActorPackageThatIsRunning();
    int CalculateMoveMode(Actor* apActor, float afDistanceSq, float afShortDistSq, float afLongDistSq, bool balarmcombat, bool abpuretravel);

    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
};

// src: PC_PDB_2019 0x140e3bae0
int AIProcess::CalculateMoveMode(Actor* apActor, float afDistanceSq, float afShortDistSq, float afLongDistSq, bool balarmcombat, bool abpuretravel)
{
    int iMoveMode = 0x41;
    if (pHigh)
    {
        iMoveMode = apActor->GetMoveMode();
        ActorPackage* pPkg = GetActorPackageThatIsRunning();
        uint32_t uiLifeState = apActor->GetLifeState();
        if (uiLifeState == 6 || uiLifeState == 3)
            return 0;

        if (apActor->IsInCombat())
            return 0x81;

        if (pPkg && pPkg->HasMaxSpeed())
            return apActor->GetMoveModeForMaxSpeed(pPkg->preferredSpeed);

        if (apActor->GetForceRun())
            return 0x81;

        if (!iMoveMode)
            iMoveMode = 0x41;

        if (balarmcombat)
        {
            iMoveMode = 0x81;
        }
        else if (abpuretravel)
        {
            const ActorState& rState = *apActor;
            uint32_t uiFlyState = rState.GetFlyState();
            if (uiFlyState == 0 || uiFlyState == 5)
                iMoveMode = 0x41;
            else
                iMoveMode |= 0x800;
        }
        else
        {
            if (apActor->GetMoveMode() & 0x80)
                iMoveMode = (afDistanceSq < afShortDistSq) ? 0x41 : 0x81;
            else
                iMoveMode = (afDistanceSq > afLongDistSq) ? 0x81 : 0x41;
        }
    }
    return iMoveMode;
}
}   // namespace ns_AIProcess_CalculateMoveMode

// @f4 0x140e3bf50
namespace ns_AIProcess_SetEvalTimer {
struct ControlledObjectData
{
    char unk000[0x378];
    float value;
};

struct ControlledObjectOwner
{
    void* vtable;
    void* unk08;
    ControlledObjectData* data;
};

// src: reasoned name (forwards a float to the owned data when present)
void AIProcess_SetEvalTimer(ControlledObjectOwner* owner, float value)
{
    if (owner->data)
        owner->data->value = value;
}
}   // namespace ns_AIProcess_SetEvalTimer

// @f4 0x140e3bfc0
namespace ns_AIProcess_GetProcedureEvalTimer {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset380(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[224];
    }
    return 0.0f;
}
}   // namespace ns_AIProcess_GetProcedureEvalTimer

// @f4 0x140e3bfe0
namespace ns_AIProcess_SetProcedureEvalTimer {
// AIProcess_SetProcedureEvalTimer: sets the float at +0x380 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    float    value;  // 380
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner* inner;  // 10

    void AIProcess_SetProcedureEvalTimer(float a_value);
};

void Object::AIProcess_SetProcedureEvalTimer(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace ns_AIProcess_SetProcedureEvalTimer

// @f4 0x140e3c000
namespace ns_AIProcess_FinishDying {
// src: PC_PDB_2019 0x140e3c000
class TESForm;
class TESObjectREFR;
class ExtraDataList;
class Actor;
class Calendar;
class bhkWorld;
extern "C" float Calendar_GetHour(void* p);
extern "C" Calendar* BSTSingletonSDMBase_pinstanceS_34;
extern "C" const float real_3a03126f;
class TESObjectREFR { public: virtual NiAVObject* Get3D() const; };
class TESForm { public: void SetHavokDeath(bool b); };
class ExtraDataList { public: void SetRagDollData(TESObjectREFR* p); };
class Calendar { public: float GetTimeScale() const; };
class bhkWorld { public: static bool IsActive(NiAVObject* obj, bool a, bool b); };
class Actor {
public:
    char pad0[0x100];
    ExtraDataList* m_extraData;
    void DoDeathStuff();
};
class HighProcessData;
class AIProcess {
    char pad0[0x10];
    HighProcessData* pHigh;
    char pad1[0x30];
    float fHourLastProcessed;
public:
    void FinishDying(Actor* apActor);
};
void AIProcess::FinishDying(Actor* apActor)
{
    if (pHigh)
    {
        bool active = bhkWorld::IsActive(((TESObjectREFR*)apActor)->TESObjectREFR::Get3D(), true, false);
        if (active)
        {
            float last = fHourLastProcessed;
            float hour = Calendar_GetHour(BSTSingletonSDMBase_pinstanceS_34);
            float elapsed;
            if (!(hour >= last))
                elapsed = last + 23.0f - hour;
            else
                elapsed = hour - last;
            float threshold = BSTSingletonSDMBase_pinstanceS_34->GetTimeScale() * real_3a03126f;
            bool skip = threshold > elapsed;
            bool* pskip = &skip;
            if (*pskip)
                return;
        }
        apActor->DoDeathStuff();
        void** vtable = *(void***)apActor;
        ((void (*)(void*, int))vtable[0x420 / 8])(apActor, 0);
        ((TESForm*)apActor)->SetHavokDeath(true);
        apActor->m_extraData->SetRagDollData((TESObjectREFR*)apActor);
    }
}
}   // namespace ns_AIProcess_FinishDying

// @f4 0x140e3c0d0
namespace ns_AIProcess_GetWaitingForVoice {
extern "C" bool BSSoundHandle_IsValid(void* self);
extern "C" bool BSSoundHandle_IsReady(void* self);
extern "C" uint8_t BSSoundHandle_NullHandle;

extern "C" bool AIProcess_GetWaitingForVoice(void* self)
{
    uint8_t* obj = reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x10));
    if (obj != nullptr) {
        obj += 0x3CC;
    } else {
        obj = &BSSoundHandle_NullHandle;
    }
    if (BSSoundHandle_IsValid(obj)) {
        if (!BSSoundHandle_IsReady(obj)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_AIProcess_GetWaitingForVoice

// @f4 0x140e3c120
namespace ns_AIProcess_GetWaitingforLipFile {
struct Inner {
    char pad00[0xc];
    uint32_t flags;         // 0x0c
};

struct Middle {
    char pad00[0x4a0];
    Inner* inner; // 0x4a0
};

struct Owner {
    char pad00[0x10];
    Middle* middle;   // 0x10

    bool AIProcess_GetWaitingforLipFile();
};

bool Owner::AIProcess_GetWaitingforLipFile()
{
    if (middle) {
        Inner* inner = middle->inner;
        if (inner) {
            uint32_t state = inner->flags & 0x70000000;
            if (state == 0x10000000 || state == 0x20000000)
                return true;
        }
    }
    return false;
}
}   // namespace ns_AIProcess_GetWaitingforLipFile

// @f4 0x140e3c160
namespace ns_AIProcess_GetLipQueued {
template <class T>
inline const T& FieldAt(const void* object, size_t offset)
{
    return *reinterpret_cast<const T*>(static_cast<const char*>(object) + offset);
}

namespace BSResource
{
    struct FileID { uint32_t file, ext; };
    struct ID : FileID { uint32_t dir; };
    struct EntryBase
    {
        ID id;
        volatile long control;
        uint32_t State() const { return control & 0x70000000; }
    };
    template <class Traits> class EntryDB;
    template <class Traits, class DB> struct EntryDBTraits { struct CArgs; };
    template <class T, class Args> class Entry : public EntryBase {};
}

namespace LipSynchAnimDB { struct DBTraits; }
class LipSynchAnim;
typedef BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits> > LipTraits;
typedef BSResource::Entry<LipSynchAnim*, LipTraits::CArgs> LipAnimEntry;

struct HighProcessData
{
    const LipAnimEntry* LipAnim() const { return FieldAt<LipAnimEntry*>(this, 0x4a0); }
};

class AIProcess
{
public:
    bool GetWaitingforLipFile() const
    {
        const HighProcessData* high = FieldAt<HighProcessData*>(this, 0x10);
        if (!high || !high->LipAnim())
            return false;
        const uint32_t state = high->LipAnim()->State();
        return state == 0x10000000 || state == 0x20000000;
    }

    bool GetLipFileFailed() const
    {
        const HighProcessData* high = FieldAt<HighProcessData*>(this, 0x10);
        if (!high || !high->LipAnim())
            return false;
        const uint32_t state = high->LipAnim()->State();
        return state == 0x50000000 || state == 0;
    }

    bool GetLipQueued() const;
};

// src: PC_PDB_2019 0x140e3c160
bool AIProcess::GetLipQueued() const
{
    return GetWaitingforLipFile() && !GetLipFileFailed();
}
}   // namespace ns_AIProcess_GetLipQueued

// @f4 0x140e3c1c0
namespace ns_AIProcess_GetLipFileFailed {
// The wrapper reached through the owner: the pointer at +0x4a0.  src: reasoned name
struct KindHolder {
    char pad00[0x0c];
    uint32_t m_uiKind;   // +0x0c
};

// The object reached first; it holds the kind holder.  src: reasoned name
struct KindSource {
    char pad00[0x4a0];
    KindHolder* m_pHolder;   // +0x4a0
};

// The queried object: the source at +0x10.  src: reasoned name
struct KindOwner {
    char pad00[0x10];
    KindSource* m_pSource;   // +0x10
};

// Reports whether the owner's kind field is one of the two accepted values.
// src: reasoned name
bool AIProcess_GetLipFileFailed(KindOwner* pOwner)
{
    if (pOwner->m_pSource && pOwner->m_pSource->m_pHolder)
    {
        uint32_t uiKind = pOwner->m_pSource->m_pHolder->m_uiKind;
        if ((uiKind & 0x70000000) == 0x50000000 ||
            (uiKind & 0x70000000) == 0)
            return true;
    }
    return false;
}
}   // namespace ns_AIProcess_GetLipFileFailed

// @f4 0x140e3c200
namespace ns_AIProcess_GetLipAnim {
// A form whose type sits in bits 28-30 of its flags.
struct Form
{
    uint8_t  unk00[0xc];
    volatile uint32_t flags; // 0x0c
    uint8_t  unk10[0x10];
    void*    data;  // 0x20
};

struct Actor
{
    uint8_t         unk000[0x4a0];
    Form* form; // 0x4a0

    // The form when it is of type 3 or 4.
    Form* GetTypedForm() const
    {
        if (form)
        {
            uint32_t type = form->flags & 0x70000000;
            if (type == 0x30000000 || type == 0x40000000)
            {
                return form;
            }
        }
        return NULL;
    }
};

struct Object
{
    void* AIProcess_GetLipAnim() const;

    uint8_t          unk00[0x10];
    Actor* actor; // 0x10
};

void* Object::AIProcess_GetLipAnim() const
{
    if (actor)
    {
        Form* form = actor->GetTypedForm();
        if (form)
        {
            return form->data;
        }
    }
    return NULL;
}
}   // namespace ns_AIProcess_GetLipAnim

// @f4 0x140e3c250
namespace ns_AIProcess_GetLipAnimHandle {
// src: reasoned name
struct Member {
    char unknown000[1];
};
extern Member hNullLipHandleC;

// The part's member at +0x4a0.  src: reasoned name
struct Part {
    char unknown000[0x4a0];
    Member member;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    Member* AIProcess_GetLipAnimHandle() const;
};

// The part's member, or the default when there is no part.
Member* Owner::AIProcess_GetLipAnimHandle() const
{
    return part ? &part->member : &hNullLipHandleC;
}
}   // namespace ns_AIProcess_GetLipAnimHandle

// @f4 0x140e3c270
namespace ns_AIProcess_SetLipAnim {
extern "C" void BSResource_RHandleType_operator_assign_TESObjectREFR(void* self);

extern "C" void AIProcess_SetLipAnim(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void* obj = *reinterpret_cast<void**>(p + 0x10);
    if (obj != nullptr) {
        BSResource_RHandleType_operator_assign_TESObjectREFR(reinterpret_cast<uint8_t*>(obj) + 0x4A0);
        uint8_t* q = *reinterpret_cast<uint8_t**>(p + 0x10);
        *reinterpret_cast<uint32_t*>(q + 0x4A8) = 0;
    }
}
}   // namespace ns_AIProcess_SetLipAnim

// @f4 0x140e3c2b0
namespace ns_AIProcess_ClearLipAnim {
class Actor;
class BSFaceGenNiNode;
class LipSynchAnim;
struct MiddleLowProcessData;
struct MiddleHighProcessData;

namespace LipSynchAnimDB
{
    struct DBTraits;
}

namespace BSResource
{
    struct EntryBase;

    template <class Traits>
    class EntryDB;

    template <class Traits, class DB>
    struct EntryDBTraits
    {
        struct CArgs;
    };

    template <class Resource, class Args>
    class Entry;

    // src: PC_PDB_2019 0x140011ed0
    template <class T>
    class EntryQueue
    {
    public:
        void Push(T* entry);

    private:
        std::aligned_storage<24, 8>::type queueState;
    };

    // src: PC_PDB_2019 0x1400dabd0
    template <class T, unsigned int BucketCount>
    struct EntryBucketQueue
    {
        EntryQueue<T> buckets[BucketCount];
        unsigned int currentBucket;
    };

    // src: PC_PDB_2019 0x1401d9120
    template <class T, class DB>
    class RHandleType
    {
    public:
        RHandleType() : entry(nullptr) {}

        RHandleType& operator=(T* entry);
        operator bool() const { return entry != nullptr; }
        T* GetEntry() const { return entry; }

    private:
        T* entry;
    };

    // src: PC_PDB_2019 0x141b6e100
    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* entry);
    };
}

// src: PC_PDB_2019 0x140011ed0
typedef BSResource::EntryDB<LipSynchAnimDB::DBTraits> LipAnimDB;
typedef BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, LipAnimDB> LipAnimDBTraits;
typedef BSResource::Entry<LipSynchAnim*, LipAnimDBTraits::CArgs> LipAnimEntry;
typedef BSResource::RHandleType<LipAnimEntry, LipAnimDB> LipAnimHandle;
typedef BSResource::EntryBucketQueue<LipAnimEntry, 2> LipAnimReleaseQueue;

// src: PC_PDB_2019 0x1401d8790
struct LipAnimDatabaseLayout
{
    std::aligned_storage<0x2700, 8>::type entryDBState;
    LipAnimReleaseQueue releaseQueue;
};

extern LipAnimDatabaseLayout* BSTSingletonSDMBase_pinstanceS_22;

// src: PC_PDB_2019 0x1409c45e0
class BSSoundHandle
{
public:
    BSSoundHandle() : soundID(0xffffffff), assumeSuccess(false), state(0) {}

private:
    unsigned int soundID;
    bool assumeSuccess;
    unsigned char state;
};

namespace NonMorphFaceManagement
{
    // src: PC_PDB_2019 0x1409c45e0
    struct InstanceData
    {
        void* activeInstance; // src: reasoned name for the active face instance.
    };

    void SpeakSound(InstanceData& data, const LipAnimHandle& handle, BSSoundHandle sound);
}

// src: PC_PDB_2019 0x140e690c0
struct HighProcessData
{
    NonMorphFaceManagement::InstanceData faceInstance;
    std::aligned_storage<0x498, 8>::type processState;
    LipAnimHandle lipAnim;
};

// src: PC_PDB_2019 0x140668e70
class BSFaceGenAnimationData
{
public:
    void SetLipSynchAnimResource(LipAnimHandle& handle);
};

// src: reasoned dispatch layout for the face node accessor.
struct ActorFaceDispatch
{
    std::aligned_storage<0x460, 8>::type earlierMethods;
    BSFaceGenNiNode* (*GetFaceNodeSkinned)(Actor* actor); // src: PC_PDB_2019 0x140da21d0
};

// src: PC_PDB_2019 0x140e3c2b0
class Actor
{
public:
    const ActorFaceDispatch* faceDispatch;
};

// src: PC_PDB_2019 0x140e3c2b0
class AIProcess
{
public:
    void ClearLipAnim(Actor* apActor);
    BSFaceGenAnimationData* GetFaceAnimationData(Actor& actor); // src: PC_PDB_2019 0x140e703c0

private:
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
};

// src: PC_PDB_2019 0x140e3c2b0
void AIProcess::ClearLipAnim(Actor* apActor)
{
    if (!pHigh)
        return;

    if (pHigh->lipAnim && pHigh->faceInstance.activeInstance)
    {
        LipAnimHandle&& emptyHandle = LipAnimHandle();
        NonMorphFaceManagement::SpeakSound(pHigh->faceInstance, emptyHandle, BSSoundHandle());
        if (LipAnimEntry* entry = emptyHandle.GetEntry())
        {
            LipAnimDatabaseLayout* database = BSTSingletonSDMBase_pinstanceS_22;
            if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(reinterpret_cast<BSResource::EntryBase*>(entry)))
            {
                LipAnimReleaseQueue& releaseQueue = database->releaseQueue;
                const unsigned int nextBucket = releaseQueue.currentBucket + 1;
                const unsigned int completedBuckets = nextBucket & ~1u;
                releaseQueue.buckets[nextBucket ^ completedBuckets].Push(entry);
            }
        }
    }

    pHigh->lipAnim = nullptr;

    if (apActor && apActor->faceDispatch->GetFaceNodeSkinned(apActor))
    {
        BSFaceGenAnimationData* faceData = GetFaceAnimationData(*apActor);
        if (faceData)
        {
            LipAnimHandle hanim;
            faceData->SetLipSynchAnimResource(hanim);
            if (LipAnimEntry* entry = hanim.GetEntry())
            {
                LipAnimDatabaseLayout* database = BSTSingletonSDMBase_pinstanceS_22;
                if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(reinterpret_cast<BSResource::EntryBase*>(entry)))
                {
                    LipAnimReleaseQueue& releaseQueue = database->releaseQueue;
                    const unsigned int nextBucket = releaseQueue.currentBucket + 1;
                    const unsigned int completedBuckets = nextBucket & ~1u;
                    releaseQueue.buckets[nextBucket ^ completedBuckets].Push(entry);
                }
            }
        }
    }
}
}   // namespace ns_AIProcess_ClearLipAnim

// @f4 0x140e3c400
namespace ns_AIProcess_SetPlantedExplosive {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void AIProcess_SetPlantedExplosive(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x57e] = v; }
}   // namespace ns_AIProcess_SetPlantedExplosive

// @f4 0x140e3c420
namespace ns_AIProcess_GetPlantedExplosive {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset57E(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1406]) {
        return true;
    }
    return false;
}
}   // namespace ns_AIProcess_GetPlantedExplosive

// @f4 0x140e3c440
namespace ns_AIProcess_QAggroRadiusStarted {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x592.  src: reasoned name
struct Part {
    char unknown000[0x592];
    bool flag;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    bool AIProcess_QAggroRadiusStarted() const;
};

// The part's value, or the default when there is no part.
bool Owner::AIProcess_QAggroRadiusStarted() const
{
    return part ? part->flag : false;
}
}   // namespace ns_AIProcess_QAggroRadiusStarted

// @f4 0x140e3c460
namespace ns_AIProcess_SetAggroRadiusStarted {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void AIProcess_SetAggroRadiusStarted(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x592] = v; }
}   // namespace ns_AIProcess_SetAggroRadiusStarted

// @f4 0x140e3c480
namespace ns_AIProcess_GetSoundOutPutModel {
// The part's value at +0x338.  src: reasoned name
struct Part {
    char unknown000[0x338];
    void* value;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void* AIProcess_GetSoundOutPutModel() const;
};

// The part's value, or null when there is no part.
void* Owner::AIProcess_GetSoundOutPutModel() const
{
    return part ? part->value : 0;
}
}   // namespace ns_AIProcess_GetSoundOutPutModel

// @f4 0x140e3c4a0
namespace ns_AIProcess_SetSoundOutPutModel {
// The part's setting at +0x338.  src: reasoned name
struct Part {
    char unknown000[0x338];
    void* setting;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void AIProcess_SetSoundOutPutModel(void* value);
};

// Sets the part's setting, if there is a part.
void Owner::AIProcess_SetSoundOutPutModel(void* value)
{
    if (part)
        part->setting = value;
}
}   // namespace ns_AIProcess_SetSoundOutPutModel

// @f4 0x140e3c4c0
namespace ns_AIProcess_GetIsDualCasting {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset57D(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1405]) {
        return true;
    }
    return false;
}
}   // namespace ns_AIProcess_GetIsDualCasting

// @f4 0x140e3c4e0
namespace ns_AIProcess_SetDualCasting {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void AIProcess_SetDualCasting(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x57d] = v; }
}   // namespace ns_AIProcess_SetDualCasting

// @f4 0x140e3c500
namespace ns_AIProcess_GetLocationOffsetByWaterLevel {
extern "C" void Actor_OffsetLocationByWaterLevel(void* self, void* other);

struct Obj {
    uint8_t unk00[0x10];
    uint8_t* ptr10;
};

extern "C" void* AIProcess_GetLocationOffsetByWaterLevel(Obj* self, void* arg)
{
    uint8_t* p = self->ptr10;
    if (p != nullptr) {
        Actor_OffsetLocationByWaterLevel(arg, p + 0x328);
        return self->ptr10 + 0x328;
    }
    return static_cast<uint8_t*>(arg) + 0xD0;
}
}   // namespace ns_AIProcess_GetLocationOffsetByWaterLevel

// @f4 0x140e3c550
namespace ns_AIProcess_SetLookAt {
extern "C" bool PendingHeadTrackQueue_CheckPendingAndUpdateTarget(void* self, void* arg);
extern "C" void PendingHeadTrackQueue_DoLookAt(void* self, void* a, void* b);

struct Cls {
    uint8_t unk00[8];
    uint8_t* ptr08;
};

struct Cls_target {
    uint8_t unk00[0x4aa];
    uint8_t flag4aa;
};

extern "C" void AIProcess_SetLookAt(Cls* self, void* a, void* b)
{
    uint8_t* p = self->ptr08;
    if (p != nullptr) {
        if (!PendingHeadTrackQueue_CheckPendingAndUpdateTarget(p, b)) {
            reinterpret_cast<Cls_target*>(self->ptr08)->flag4aa = 1;
            PendingHeadTrackQueue_DoLookAt(self->ptr08, a, b);
        }
    }
}
}   // namespace ns_AIProcess_SetLookAt

// @f4 0x140e3c5b0
namespace ns_AIProcess_GetLookAt {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt8Offset4AA(const uint8_t* const* fields) {
    const uint8_t* values = fields[1];
    if (values && values[1194]) {
        return true;
    }
    return false;
}
}   // namespace ns_AIProcess_GetLookAt

// @f4 0x140e3c5d0
namespace ns_AIProcess_GetLookAtLocation {
// src: reasoned name
struct Member {
    char unknown000[1];
};
extern Member NiPoint3_ZERO_2;

// The part's member at +0x408.  src: reasoned name
struct Part {
    char unknown000[0x408];
    Member member;
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    Member* AIProcess_GetLookAtLocation() const;
};

// The part's member, or the default when there is no part.
Member* Owner::AIProcess_GetLookAtLocation() const
{
    return part ? &part->member : &NiPoint3_ZERO_2;
}
}   // namespace ns_AIProcess_GetLookAtLocation

// @f4 0x140e3c5f0
namespace ns_AIProcess_DisableLookAt {
struct MiddleHighProcessData;
struct Actor;

// Actor's virtual table: only the slot this unit calls is named.  src: PDB 1.10.155
struct ActorVirtualTable
{
    unsigned char unknown[0x7F0];
    bool (*IsInCombat)(Actor *arActor);
};

struct Actor
{
    ActorVirtualTable *vtable;
};

// Middle-high process flags touched here.  src: PDB 1.10.155
struct __declspec(align(8)) MiddleHighProcessData
{
    unsigned char unknown[0x4AA];
    bool bLookAt;
    bool bEating;
    bool bCalcLight;
    bool bPreventCombat;
    bool bDyingFromBleedout;
    bool bFleeing;
    bool bInstantGetOut;
    bool bHostileGuard;
    bool bStopIdleFailed;
    bool bKillQueued;
    bool bRagdollInstant;
    bool bScriptDeferredKill;
    bool bFurnitureEntryLeftFootFirst;
    bool bFurnitureAnimationPlayed;
    bool bQueuedInstantInteractionAnimation;
    bool bQueuedModifyInitialAnimationPose;
    bool bAvoidPlayer;
    bool bUsingPathingFaceTargetWhileTrackingOutOfRange;
};

struct AIProcess
{
    void *pMiddleLow;
    MiddleHighProcessData *pMiddleHigh;

    void DisableLookAt(Actor *arActor);  // src: PDB 1.10.155
};

void PendingHeadTrackQueue_RemovePending(MiddleHighProcessData *apData);
void Actor_ClearLookAtTarget(Actor *arActor);

// AIProcess::DisableLookAt  src: PDB 1.10.155
void AIProcess::DisableLookAt(Actor *arActor)
{
    if (pMiddleHigh != nullptr)
    {
        pMiddleHigh->bLookAt = false;
        PendingHeadTrackQueue_RemovePending(pMiddleHigh);
        if (pMiddleHigh != nullptr)
        {
            if (pMiddleHigh->bUsingPathingFaceTargetWhileTrackingOutOfRange &&
                !arActor->vtable->IsInCombat(arActor))
            {
                Actor_ClearLookAtTarget(arActor);
            }
            pMiddleHigh->bUsingPathingFaceTargetWhileTrackingOutOfRange = false;
        }
    }
}
}   // namespace ns_AIProcess_DisableLookAt

// @f4 0x140e3c660
namespace ns_AIProcess_SetHeadTrackPathingFaceTarget {
uint64_t Actor_SetLookAtTarget_NiPoint3_float_float_float(uint64_t, uint64_t, float, float, float);

extern float real_3f800000;
extern float real_00800000;

uint64_t AIProcess_SetHeadTrackPathingFaceTarget(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (value1 == 0) {
        return arg2;
    }
    const float value2 = real_3f800000;
    const float value3 = real_00800000;
    Actor_SetLookAtTarget_NiPoint3_float_float_float(arg2, arg3, value3, value2, value2);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    *reinterpret_cast<uint8_t*>(value5 + 0x4bb) = 1;
    return value5;
}
}   // namespace ns_AIProcess_SetHeadTrackPathingFaceTarget

// @f4 0x140e3c6b0
namespace ns_AIProcess_ClearHeadTrackFaceTarget {
extern "C" void Actor_ClearLookAtTarget(void* self);

struct Cls {
    uint8_t unk00[8];
    uint8_t* ptr08;
};

struct Cls_arg {
    void** vtable;
};

extern "C" void AIProcess_ClearHeadTrackFaceTarget(Cls* self, Cls_arg* arg)
{
    uint8_t* p = self->ptr08;
    if (p != nullptr) {
        if (p[0x4bb] != 0) {
            void** vtbl = arg->vtable;
            typedef bool (*Fn)(void*);
            bool r = reinterpret_cast<Fn>(vtbl[0x7f0 / 8])(arg);
            if (!r) {
                Actor_ClearLookAtTarget(arg);
            }
        }
        self->ptr08[0x4bb] = 0;
    }
}
}   // namespace ns_AIProcess_ClearHeadTrackFaceTarget

// @f4 0x140e3c710
namespace ns_AIProcess_IsHeadTrackPathingToFaceTarget {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt8Offset4BB(const uint8_t* const* fields) {
    const uint8_t* values = fields[1];
    if (values && values[1211]) {
        return true;
    }
    return false;
}
}   // namespace ns_AIProcess_IsHeadTrackPathingToFaceTarget

// @f4 0x140e3c730
namespace ns_AIProcess_GetAutomaticFireAtLeastOnce {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset56F(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1391]) {
        return true;
    }
    return false;
}
}   // namespace ns_AIProcess_GetAutomaticFireAtLeastOnce

// @f4 0x140e3c750
namespace ns_AIProcess_SetAutomaticFireAtLeastOnce {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void AIProcess_SetAutomaticFireAtLeastOnce(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x56f] = v; }
}   // namespace ns_AIProcess_SetAutomaticFireAtLeastOnce

// @f4 0x140e3c770
namespace ns_AIProcess_CanForceGreet {
// AIProcess::CanForceGreet // src: PDB 1.10.155

struct MiddleLowProcessData;
struct MiddleHighProcessData;
struct HighProcessData;
struct TESObjectCELL;
struct TESBoundObject;
struct AIProcess;
struct Actor;

enum SIT_SLEEP_STATE // src: PDB 1.10.155
{
    SIT_SLEEP_NORMAL = 0,
    SIT_SLEEP_IS_SITTING = 3,
    SIT_SLEEP_IS_SLEEPING = 7
};

struct VATS // src: PDB 1.10.155
{
    char m_pad0[0x40];
    int eMode; // 0x40 // src: PDB 1.10.155
};

struct TESPackage // src: PDB 1.10.155
{
    char m_pad0[0x24];
    struct
    {
        unsigned char cPackType; // 0x24 // src: PDB 1.10.155
    } PackData;
};

struct BSHandleRefObject // src: PDB 1.10.155
{
    virtual void slot0();
    virtual void DeleteThis(); // src: PDB 1.10.155
    unsigned int m_uiRefCount; // src: PDB 1.10.155
};

struct OBJ_REFR // src: PDB 1.10.155
{
    NiPoint3 angle;
    float m_padAngle;
    NiPoint3 location;
    float m_padLoc;
    TESBoundObject* pObjectReference;
};

struct TESObjectREFR // src: PDB 1.10.155
{
    char m_pad0[0x20];
    BSHandleRefObject BSHandleRefObject; // 0x20
    char m_pad1[0x90];
    OBJ_REFR data; // 0xC0
};

struct ActorState // src: PDB 1.10.155
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk0a();
    virtual void unk0b();
    virtual void unk0c();
    virtual void unk0d();
    virtual void unk0e();
    virtual void unk0f();
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13();
    virtual void unk14();
    virtual void unk15();
    virtual void unk16();
    virtual void unk17();
    virtual void unk18();
    virtual void unk19();
    virtual void unk1a();
    virtual void unk1b();
    virtual void unk1c();
    virtual void unk1d();
    virtual void unk1e();
    virtual void unk1f();
    virtual void unk20();
    virtual void unk21();
    virtual void unk22();
    virtual void unk23();
    virtual SIT_SLEEP_STATE DoGetSitSleepState() const; // 0x24 (offset 0x120)
};

struct Actor // src: PDB 1.10.155
{
    char m_pad0[0xB8];
    TESObjectCELL* pParentCell; // 0xB8
    OBJ_REFR data;              // 0xC0 -> location at 0xD0
    char m_pad1[0x40];          // 0x128
    ActorState ActorState;      // 0x128
    char m_pad2[0x1D0];         // 0x300
    AIProcess* pCurrentProcess; // 0x300
};

struct BSPointerHandle // src: PDB 1.10.155
{
    unsigned int m_handle;
};

template <typename T>
struct BSPointerHandleSmartPointer // src: PDB 1.10.155
{
    T* m_pObject;
};

struct AIProcess // src: PDB 1.10.155
{
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh; // 0x10

    bool CanForceGreet(Actor* apActor); // src: PDB 1.10.155 - AIProcess::CanForceGreet
};

extern const float real_3f600000;
extern VATS* BSTSingletonSDMBase_pinstanceS_57;
extern Actor* pPlayer_2;

bool Actor_Request360LOS(Actor* apActor, Actor* apTarget, int aPriority);
TESPackage* Actor_GetCurrentPackage(Actor* apActor);
float Actor_IsPointDeepUnderWater(Actor* apActor, const NiPoint3* apLocation, TESObjectCELL* apCell, void* apReserved);
const BSPointerHandle* AIProcess_GetCurrentFurniture(AIProcess* apProcess, BSPointerHandle* apHandle);
void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const BSPointerHandle* apHandle, BSPointerHandleSmartPointer<TESObjectREFR>* apSmartPtr);
bool TESFurniture_IsWorkbench(TESBoundObject* apBoundObject, TESObjectREFR* apRefr);

bool AIProcess::CanForceGreet(Actor* apActor)
{
    if (this->pHigh)
    {
        if (BSTSingletonSDMBase_pinstanceS_57->eMode != 0)
            return false;
    }
    else
    {
        return false;
    }

    if (!Actor_Request360LOS(apActor, pPlayer_2, 3))
        return false;

    SIT_SLEEP_STATE v4 = pPlayer_2->ActorState.DoGetSitSleepState();
    if (Actor_GetCurrentPackage(pPlayer_2) != nullptr && Actor_GetCurrentPackage(pPlayer_2)->PackData.cPackType == 6)
        return false;

    if (v4 != SIT_SLEEP_NORMAL && v4 != SIT_SLEEP_IS_SITTING)
        return false;

    if (Actor_IsPointDeepUnderWater(pPlayer_2, &pPlayer_2->data.location, pPlayer_2->pParentCell, nullptr) >= real_3f600000)
        return false;

    SIT_SLEEP_STATE v5 = apActor->ActorState.DoGetSitSleepState();
    switch (v5)
    {
    case SIT_SLEEP_NORMAL:
    case SIT_SLEEP_IS_SITTING:
    case SIT_SLEEP_IS_SLEEPING:
        break;
    default:
        return false;
    }

    AIProcess* pCurrentProcess = pPlayer_2->pCurrentProcess;
    if (pCurrentProcess != nullptr)
    {
        BSPointerHandle handle;
        const BSPointerHandle* pHandle = AIProcess_GetCurrentFurniture(pCurrentProcess, &handle);
        BSPointerHandleSmartPointer<TESObjectREFR> spfurn;
        spfurn.m_pObject = nullptr;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(pHandle, &spfurn);
        TESObjectREFR* m_pObject = spfurn.m_pObject;
        if (m_pObject != nullptr)
        {
            if (TESFurniture_IsWorkbench(m_pObject->data.pObjectReference, m_pObject))
            {
                BSHandleRefObject* refObj = &m_pObject->BSHandleRefObject;
                if ((_InterlockedDecrement(reinterpret_cast<long*>(&refObj->m_uiRefCount)) & 0x3FF) == 0)
                    refObj->DeleteThis();
                return false;
            }
            BSHandleRefObject* refObj = &m_pObject->BSHandleRefObject;
            if ((_InterlockedDecrement(reinterpret_cast<long*>(&refObj->m_uiRefCount)) & 0x3FF) == 0)
                refObj->DeleteThis();
        }
    }

    return true;
}
}   // namespace ns_AIProcess_CanForceGreet

// @f4 0x140e3c8f0
namespace ns_AIProcess_GetTracerCounter {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x55a.  src: reasoned name
struct Part {
    char unknown000[0x55a];
    bool flag;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    bool AIProcess_GetTracerCounter() const;
};

// The part's value, or the default when there is no part.
bool Owner::AIProcess_GetTracerCounter() const
{
    return part ? part->flag : false;
}
}   // namespace ns_AIProcess_GetTracerCounter

// @f4 0x140e3c910
namespace ns_AIProcess_SetTracerCounter {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void AIProcess_SetTracerCounter(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x55a] = v; }
}   // namespace ns_AIProcess_SetTracerCounter

// @f4 0x140e3c930
namespace ns_AIProcess_SaveWeaponLastPos {
struct Cls {
    uint8_t unk00[0x10];
    uint8_t* ptr10;
};

struct Vec3 {
    uint32_t x;
    uint32_t y;
    uint32_t z;
};

extern "C" void AIProcess_SaveWeaponLastPos(Cls* self, uint32_t flag, Vec3* src)
{
    uint8_t* p = self->ptr10;
    if (p == nullptr) {
        return;
    }
    uint32_t x = src->x;
    if (flag != 0) {
        *reinterpret_cast<uint32_t*>(p + 0x3ac) = x;
        *reinterpret_cast<uint32_t*>(p + 0x3b0) = src->y;
        *reinterpret_cast<uint32_t*>(p + 0x3b4) = src->z;
    } else {
        *reinterpret_cast<uint32_t*>(p + 0x3b8) = x;
        *reinterpret_cast<uint32_t*>(p + 0x3bc) = src->y;
        *reinterpret_cast<uint32_t*>(p + 0x3c0) = src->z;
    }
}
}   // namespace ns_AIProcess_SaveWeaponLastPos

// @f4 0x140e3c990
namespace ns_AIProcess_GetWeaponLastPos {
extern unsigned char NiPoint3_ZERO_2[];

uint64_t AIProcess_GetWeaponLastPos(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (!(value1 == 0)) {
        if (!(static_cast<uint32_t>(arg2) == 0)) {
            return (value1 + 0x3ac);
        }
        return (value1 + 0x3b8);
    }
    return reinterpret_cast<uintptr_t>(NiPoint3_ZERO_2);
}
}   // namespace ns_AIProcess_GetWeaponLastPos

// @f4 0x140e3caf0
namespace ns_AIProcess_SetLastGreeted {
// src: RTTI (class key)
class TESObjectREFR;

// A handle into the object handle table: index and age bits.  src: modding community (Buffout 4 PDB)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

// A typed handle.  src: modding community (Buffout 4 PDB)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) { this->handle = other.handle; }
};

// src: RTTI
class MiddleHighProcessData {
public:
    uint8_t pad000[0x3C4];
    BSPointerHandle<TESObjectREFR> lastGreeted;
};

// An actor's AI state, in parts that exist only while the actor is processed at that level.  src: RTTI
class AIProcess {
public:
    void SetLastGreeted(BSPointerHandle<TESObjectREFR> handle);

    uint8_t pad00[0x10];
    MiddleHighProcessData* middleHigh;
};

// Stores the handle when the process has its middleHigh part.  src: modding community (Buffout 4 PDB)
void AIProcess::SetLastGreeted(BSPointerHandle<TESObjectREFR> handle)
{
    if (middleHigh) {
        middleHigh->lastGreeted = handle;
    }
}
}   // namespace ns_AIProcess_SetLastGreeted

// @f4 0x140e3cb10
namespace ns_AIProcess_GetSoundHandle {
struct AIProcess_GetSoundHandle_Entry
{
    uint8_t data[8];
};

struct AIProcess_GetSoundHandle_Data
{
    uint8_t             unk00[0x3cc];
    AIProcess_GetSoundHandle_Entry entries[1]; // 0x3cc
};

extern AIProcess_GetSoundHandle_Entry BSSoundHandle_NullHandle;

// Reasoned: the indexed entry of the data (0x10), or the shared default.
struct AIProcess_GetSoundHandle_Object
{
    AIProcess_GetSoundHandle_Entry* AIProcess_GetSoundHandle(int32_t index) const;

    uint8_t             unk00[0x10];
    AIProcess_GetSoundHandle_Data* data; // 0x10
};

AIProcess_GetSoundHandle_Entry* AIProcess_GetSoundHandle_Object::AIProcess_GetSoundHandle(int32_t index) const
{
    if (data)
        return &data->entries[index];
    return &BSSoundHandle_NullHandle;
}
}   // namespace ns_AIProcess_GetSoundHandle

// @f4 0x140e3cb40
namespace ns_AIProcess_SetSoundHandle {
extern "C" {
    void AIProcess_SetSoundHandle(void* rcx_ptr, int32_t edx_val, void* r8_ptr);
}

struct AIProcess_SetSoundHandle_RCX
{
    uint8_t unk00[0x10];
    void* r9_ptr;
};

extern "C" void AIProcess_SetSoundHandle(void* rcx_ptr, int32_t edx_val, void* r8_ptr)
{
    AIProcess_SetSoundHandle_RCX* self = (AIProcess_SetSoundHandle_RCX*)rcx_ptr;
    void* r9_val = self->r9_ptr;
    if (r9_val != nullptr)
    {
        uint64_t rax_val = *(uint64_t*)r8_ptr;
        int64_t offset = (int64_t)edx_val * 8 + 0x3cc;
        uint64_t* target = (uint64_t*)((uint8_t*)r9_val + offset);
        target[0] = rax_val;
    }
}
}   // namespace ns_AIProcess_SetSoundHandle

// @f4 0x140e3cb60
namespace ns_AIProcess_StopSoundHandle {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x3cc];
    unsigned char m3cc; // +0x3cc
};

extern void* BSSoundHandle_NullHandle;
void BSSoundHandle_Stop(void*);
unsigned char BSSoundHandle_IsPlaying(void*);
unsigned char BSSoundHandle_IsValid(void*, int);
void BSSoundHandle_Release(void*, unsigned char);

void AIProcess_StopSoundHandle(Object* apArg1, int apArg2)
{
    if (apArg1->m10 != 0)
    {
        if ((BSSoundHandle_IsValid((uint8_t*)&apArg1->m10->m3cc + ((__int64)apArg2 * 8), apArg2)) != 0)
        {
            if ((BSSoundHandle_IsPlaying((uint8_t*)&apArg1->m10->m3cc + ((__int64)apArg2 * 8))) != 0)
            {
                BSSoundHandle_Stop((uint8_t*)&apArg1->m10->m3cc + ((__int64)apArg2 * 8));
            }
            BSSoundHandle_Release((uint8_t*)&apArg1->m10->m3cc + ((__int64)apArg2 * 8), 1);
            (*(void**)((uint8_t*)apArg1->m10 + ((__int64)apArg2 * 8) + 0x3cc)) = BSSoundHandle_NullHandle;
        }
    }
}
}   // namespace ns_AIProcess_StopSoundHandle

// @f4 0x140e3cc00
namespace ns_AIProcess_StartTorchSound {
extern "C" bool BSSoundHandle_IsValid(void* self);
extern "C" void AIProcess_ForEachEquippedItem_lambda_c5a9f73b(void* self, uint8_t flag, void* args);

struct Cls {
    uint8_t unk00[0x10];
    void* ptr10;
};

extern "C" void AIProcess_StartTorchSound(Cls* self, void* arg)
{
    void* p = self->ptr10;
    if (p != nullptr) {
        if (!BSSoundHandle_IsValid(static_cast<uint8_t*>(p) + 0x3D4)) {
            struct {
                void* a;
                void* b;
            } args;
            args.a = self;
            args.b = &arg;
            AIProcess_ForEachEquippedItem_lambda_c5a9f73b(self, 0x22, &args);
        }
    }
}
}   // namespace ns_AIProcess_StartTorchSound

// @f4 0x140e3cc50
namespace ns_AIProcess_GetMovementStopped {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset579(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1401]) {
        return true;
    }
    return false;
}
}   // namespace ns_AIProcess_GetMovementStopped

// @f4 0x140e3cc70
namespace ns_AIProcess_ClearMovementStopped {
// The part's setting at +0x579.  src: reasoned name
struct Part {
    char unknown000[0x579];
    uint8_t setting;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void AIProcess_ClearMovementStopped();
};

// Sets the part's setting to 0, if there is a part.
void Owner::AIProcess_ClearMovementStopped()
{
    if (part)
        part->setting = 0;
}
}   // namespace ns_AIProcess_ClearMovementStopped

// @f4 0x140e3cc90
namespace ns_AIProcess_GetDoorActivated {
// name: ref handle with null-handle default

extern uint32_t BSUntypedPointerHandle_21_5_hNull;

// src: reasoned name (reads a 32-bit value from a member object, or a global default when the member is null)
uint32_t* AIProcess_GetHighRefHandle(void* self, uint32_t* out)
{
    char* member = *(char**)((char*)self + 0x10);
    uint32_t* value;
    if (member) {
        value = (uint32_t*)(member + 0x178);
    } else {
        value = &BSUntypedPointerHandle_21_5_hNull;
    }
    *out = *value;
    return out;
}
}   // namespace ns_AIProcess_GetDoorActivated

// @f4 0x140e3ccc0
namespace ns_AIProcess_SetDoorActivated {
extern float fActivateDoorFailedTimer_uValue_str;

void AIProcess_SetDoorActivated(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (!(value1 == 0)) {
        const float value2 = fActivateDoorFailedTimer_uValue_str;
        *reinterpret_cast<float*>(value1 + 0x4ac) = value2;
        const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg2);
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        *reinterpret_cast<uint32_t*>(value5 + 0x178) = value4;
        const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        *reinterpret_cast<uint8_t*>(value7 + 0x590) = static_cast<uint8_t>(arg3);
    }
}
}   // namespace ns_AIProcess_SetDoorActivated

// @f4 0x140e3ce00
namespace ns_AIProcess_SetDetectionModifier {
extern float fDetectionActionTimer_uValue_str;

void AIProcess_SetDetectionModifier(uint64_t arg1, float arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (!(value1 == 0)) {
        const float value2 = fDetectionActionTimer_uValue_str;
        *reinterpret_cast<float*>(value1 + 0x48c) = value2;
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        *reinterpret_cast<float*>(value4 + 0x488) = arg2;
    }
}
}   // namespace ns_AIProcess_SetDetectionModifier

// @f4 0x140e3ce30
namespace ns_AIProcess_GetDetectionModifier {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset488(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[290];
    }
    return 0.0f;
}
}   // namespace ns_AIProcess_GetDetectionModifier

// @f4 0x140e3ce50
namespace ns_AIProcess_ForceDetectionUpdate {
// The part's setting at +0x4cc.  src: reasoned name
struct Part {
    char unknown000[0x4cc];
    uint32_t setting;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void AIProcess_ForceDetectionUpdate();
};

// Sets the part's setting to 3212836864, if there is a part.
void Owner::AIProcess_ForceDetectionUpdate()
{
    if (part)
        part->setting = 3212836864;
}
}   // namespace ns_AIProcess_ForceDetectionUpdate

// @f4 0x140e3ce70
namespace ns_AIProcess_GetGreetingTimer {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset3DC(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[247];
    }
    return 0.0f;
}
}   // namespace ns_AIProcess_GetGreetingTimer

// @f4 0x140e3ce90
namespace ns_AIProcess_SetGreetingTimer {
// AIProcess_SetGreetingTimer: sets the float at +0x3DC of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint32_t unk3D8;  // 3D8
    float    value;  // 3DC
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner* inner;  // 10

    void AIProcess_SetGreetingTimer(float a_value);
};

void Object::AIProcess_SetGreetingTimer(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace ns_AIProcess_SetGreetingTimer

// @f4 0x140e3ceb0
namespace ns_AIProcess_GetLastGreeting {
// The part's value at +0x400.  src: reasoned name
struct Part {
    char unknown000[0x400];
    void* value;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void* AIProcess_GetLastGreeting() const;
};

// The part's value, or null when there is no part.
void* Owner::AIProcess_GetLastGreeting() const
{
    return part ? part->value : 0;
}
}   // namespace ns_AIProcess_GetLastGreeting

// @f4 0x140e3ced0
namespace ns_AIProcess_SetLastGreeting {
// The part's setting at +0x400.  src: reasoned name
struct Part {
    char unknown000[0x400];
    void* setting;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void AIProcess_SetLastGreeting(void* value);
};

// Sets the part's setting, if there is a part.
void Owner::AIProcess_SetLastGreeting(void* value)
{
    if (part)
        part->setting = value;
}
}   // namespace ns_AIProcess_SetLastGreeting

// @f4 0x140e3cef0
namespace ns_AIProcess_GetNextGreeting {
// The part's value at +0x408.  src: reasoned name
struct Part {
    char unknown000[0x408];
    void* value;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void* AIProcess_GetNextGreeting() const;
};

// The part's value, or null when there is no part.
void* Owner::AIProcess_GetNextGreeting() const
{
    return part ? part->value : 0;
}
}   // namespace ns_AIProcess_GetNextGreeting

// @f4 0x140e3cf10
namespace ns_AIProcess_SetNextGreeting {
// The part's setting at +0x408.  src: reasoned name
struct Part {
    char unknown000[0x408];
    void* setting;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void AIProcess_SetNextGreeting(void* value);
};

// Sets the part's setting, if there is a part.
void Owner::AIProcess_SetNextGreeting(void* value)
{
    if (part)
        part->setting = value;
}
}   // namespace ns_AIProcess_SetNextGreeting

// @f4 0x140e3cf30
namespace ns_AIProcess_GetExclusiveTimer {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset3E0(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[248];
    }
    return 0.0f;
}
}   // namespace ns_AIProcess_GetExclusiveTimer

// @f4 0x140e3cf50
namespace ns_AIProcess_SetExclusiveTimer {
// AIProcess_SetExclusiveTimer: sets the float at +0x3E0 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    float    value;  // 3E0
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner* inner;  // 10

    void AIProcess_SetExclusiveTimer(float a_value);
};

void Object::AIProcess_SetExclusiveTimer(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace ns_AIProcess_SetExclusiveTimer

// @f4 0x140e3cf70
namespace ns_AIProcess_GetDyingTimer {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset3F4(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[253];
    }
    return 0.0f;
}
}   // namespace ns_AIProcess_GetDyingTimer

// @f4 0x140e3cf90
namespace ns_AIProcess_SetDyingTimer {
// AIProcess_SetDyingTimer: sets the float at +0x3F4 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint32_t unk3F0;  // 3F0
    float    value;  // 3F4
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner* inner;  // 10

    void AIProcess_SetDyingTimer(float a_value);
};

void Object::AIProcess_SetDyingTimer(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace ns_AIProcess_SetDyingTimer

// @f4 0x140e3d0a0
namespace ns_AIProcess_ContinuingPackageforPC {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset577(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1399]) {
        return true;
    }
    return false;
}
}   // namespace ns_AIProcess_ContinuingPackageforPC

// @f4 0x140e3d0c0
namespace ns_AIProcess_SetContinuingPackage {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void AIProcess_SetContinuingPackage(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x577] = v; }
}   // namespace ns_AIProcess_SetContinuingPackage

// @f4 0x140e3d0e0
namespace ns_AIProcess_GetLightLevelTimeStamp {
// src: PC_PDB_2019 0x140e3d0e0
class AITimeStamp {
    float fTimeStamp;
public:
    AITimeStamp() : fTimeStamp(0.0f) {}
};
struct HighProcessData {
    char padding[0x49c];
    AITimeStamp fLightLevelTimeStamp;
};
class AIProcess {
    char padding[0x10];
    HighProcessData* pHigh;
public:
    AITimeStamp GetLightLevelTimeStamp() const;
};
AITimeStamp AIProcess::GetLightLevelTimeStamp() const {
    return pHigh ? pHigh->fLightLevelTimeStamp : AITimeStamp();
}
}   // namespace ns_AIProcess_GetLightLevelTimeStamp

// @f4 0x140e3d120
namespace ns_AIProcess_SetLightLevelTimeStamp {
// The part's setting at +0x49c.  src: reasoned name
struct Part {
    char unknown000[0x49c];
    uint32_t setting;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void AIProcess_SetLightLevelTimeStamp(uint32_t value);
};

// Sets the part's setting, if there is a part.
void Owner::AIProcess_SetLightLevelTimeStamp(uint32_t value)
{
    if (part)
        part->setting = value;
}
}   // namespace ns_AIProcess_SetLightLevelTimeStamp

// @f4 0x140e3d140
namespace ns_AIProcess_SetPackageEndTimerValue {
// AIProcess_SetPackageEndTimerValue: sets the float at +0x450 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    uint64_t unk400;  // 400
    uint64_t unk408;  // 408
    uint64_t unk410;  // 410
    uint64_t unk418;  // 418
    uint64_t unk420;  // 420
    uint64_t unk428;  // 428
    uint64_t unk430;  // 430
    uint64_t unk438;  // 438
    uint64_t unk440;  // 440
    uint64_t unk448;  // 448
    float    value;  // 450
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner* inner;  // 10

    void AIProcess_SetPackageEndTimerValue(float a_value);
};

void Object::AIProcess_SetPackageEndTimerValue(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace ns_AIProcess_SetPackageEndTimerValue

// @f4 0x140e3d160
namespace ns_AIProcess_GetPackageEndTimerValue {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset450(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[276];
    }
    return 0.0f;
}
}   // namespace ns_AIProcess_GetPackageEndTimerValue

// @f4 0x140e3d180
namespace ns_AIProcess_GetStartedConversation {
// The linked object; only its flag byte at +0x591 is read here (its layout is not known yet).
struct LinkedData;

struct Holder {
    void* unk00;
    void* unk08;
    LinkedData* linked;

    bool AIProcess_GetStartedConversation() const;
};

// Returns the linked object's flag byte at +0x591, or false when nothing is linked.
bool Holder::AIProcess_GetStartedConversation() const {
    if (linked) {
        return *reinterpret_cast<bool*>((uint8_t*)linked + 0x591);
    }
    return false;
}
}   // namespace ns_AIProcess_GetStartedConversation

// @f4 0x140e3d1a0
namespace ns_AIProcess_SetStartedConversation {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void AIProcess_SetStartedConversation(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x591] = v; }
}   // namespace ns_AIProcess_SetStartedConversation

// @f4 0x140e3d1c0
namespace ns_AIProcess_SaveGame {
struct AIProcess;
struct MiddleLowProcessData;
struct MiddleHighProcessData;
struct HighProcessData;
struct SaveBuffer;
struct Point3 {
    float x, y, z;
    Point3(const Point3& point) : x(point.x), y(point.y), z(point.z) {}
    Point3& operator=(const Point3& point) {
        x = point.x;
        y = point.y;
        z = point.z;
        return *this;
    }
};
struct __declspec(align(16)) AlignedPoint { float x, y, z, w; };
struct MovementOutput {
    AlignedPoint movementRotation, rotationSpeed;
    float movementSpeed;
    float alignment[3];
    Point3 velocity, angularVelocity;
};
struct Timer { float start, target; };
struct GunState { uintptr_t collisionRequest; Timer updateTimer; float changedTime; };
struct FixedString { const char* data; };
struct AttackData { uintptr_t referenceState[2]; FixedString event; };
struct EquippedItem { void* object; void* instance; void* slot; uint32_t index; void* data; };
struct KnowledgeEntry { uint32_t formID; void* knowledge; };
struct AvoidArea { Point3 avoidanceBounds[3]; float expiration; void* reference; AvoidArea* next; };
struct ReferenceList { void* value; ReferenceList* next; };
template<class T> struct ProcessArray : BSTArrayHeapAllocator, BSTArrayBase {
    T* Items() const { return static_cast<T*>(data); }
    static uint32_t Count(const ProcessArray* array) { return array ? array->size : 0; }
};
template<size_t Size> struct ProcessComponent { unsigned char storage[Size]; };
struct OwnedReference {
    const void* formDispatch;
    uint64_t formHeader[3];
    struct HandleReference {
        virtual void Destroy();
        virtual void DeleteThis();
        volatile long refCount;
    } handle;
};

void BGSSaveGameBuffer_ExpandBuffer(SaveBuffer*, uint32_t);
void BGSSaveGameBuffer_SaveData_NiPoint3A_u_int_u_int(SaveBuffer*, const void*, uint32_t, bool);
struct SaveBuffer {
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void* GetActor();
    unsigned char* data;
    uint32_t capacity;
    uint32_t position;
    uintptr_t formContext;
    uint8_t version;

    static bool SwapsBytes() { return false; }
    template<class T> void Write(T value) {
        if (!SwapsBytes()) {
            const uint32_t end = position + sizeof(T);
            if (end > capacity)
                BGSSaveGameBuffer_ExpandBuffer(this, end);
            *reinterpret_cast<T*>(data + position) = value;
            position = end;
        }
    }
    template<class T> void SaveData(const T& value) {
        if (sizeof(T) > 12) {
            BGSSaveGameBuffer_SaveData_NiPoint3A_u_int_u_int(this, &value, sizeof(T), false);
            return;
        }
        if (!SwapsBytes()) {
            const T copy = value;
            const uint32_t end = position + sizeof(T);
            if (end > capacity)
                BGSSaveGameBuffer_ExpandBuffer(this, end);
            *reinterpret_cast<T*>(data + position) = copy;
            position = end;
        }
    }
};
void BGSSaveGameBuffer_SaveFormID_u_int_u_int(SaveBuffer*, uint32_t, bool);
void BGSSaveGameBuffer_SaveFormID_TESForm_u_int(SaveBuffer*, const void*, bool);
void BGSSaveGameBuffer_SaveString(SaveBuffer*, const char*, bool);
uint32_t BGSSaveGameBuffer_StartVariableSizedValue(SaveBuffer*);
void BGSSaveGameBuffer_SaveVariableSizedValue_u_int(SaveBuffer*, uint32_t);
void BGSSaveGameBuffer_SaveVariableSizedValue_u_int_u_int(SaveBuffer*, uint32_t, uint32_t);
void BGSSaveGameBuffer_SaveDataEndian(SaveBuffer*, const void*, uint32_t, uint32_t, uint32_t);
void BGSSaveGameBuffer_SaveData_NiPoint3A_u_int_u_int(SaveBuffer*, const void*, uint32_t, bool);
void BGSSaveGameBuffer_SaveFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(SaveBuffer*, const uint32_t*, bool);
void BGSSaveGameBuffer_SaveFormID_Actor_BSUntypedPointerHandle_21_5(SaveBuffer*, const uint32_t*, bool);
void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(const uint32_t*, OwnedReference**);
void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(const uint32_t*, OwnedReference**);
uint32_t MiddleHighUtil_SaveQueuedItems(void*, SaveBuffer*);
bool Actor_ShouldSaveAnimationData(void*);
void AIProcess_SaveCharController(AIProcess*, SaveBuffer*);
void BSFixedString_ctor_char(FixedString*, const char*);
const char* BSFixedString_QString(FixedString*);
extern FixedString BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern void atexit_BSFixedString_QEmptyString_empty();
void atexit_atonexit(void (*)());


void CachedValues_SaveGame(void*, SaveBuffer*);
void ActorPackage_SaveGame(void*, SaveBuffer*);
void AITimer_SaveGame(void*, SaveBuffer*);
void ActiveEffectList_Save(void*, SaveBuffer*);
void EquippedItem_SaveGame(void*, SaveBuffer*);
void AITimeStamp_SaveGame(void*, SaveBuffer*);
void DialogueItem_SaveGame(void*, SaveBuffer*);
void SaveGame_AvoidArea(void*, SaveBuffer*);
void SaveGame_DetectionEvent_DetectionEvent_BGSSaveFormBuffer(void*, SaveBuffer*);
void SaveGame_QueuedDialogType(void*, SaveBuffer*);
void ActorKnowledge_SaveGame(void*, SaveBuffer*);
void BGSAnimationSystemUtils_SaveActiveDynamicIdlesForActor(void*, SaveBuffer*);
void BGSAnimationSystemUtils_SaveUnrecoverableSubgraphsForActor(void*, SaveBuffer*);
void SaveGame_ReanimateData(void*, SaveBuffer*);

struct MiddleLowProcessData {
    int32_t hourPackageEvaluated;
};

struct MiddleHighProcessData {
    ProcessComponent<0x58> inventoryEventSource;
    void* poseBound;
    ProcessComponent<0x30> runOncePackage;
    ProcessArray<uint32_t> deadDetectList;
    ReferenceList refListChairBed;
    Point3 rotation;
    Point3 rotationSpeed;
    Point3 actorMountPosition;
    Point3 furniturePathPoint;
    Point3 lastSeenPosition;
    uint32_t bleedoutAttacker;
    uint32_t wardState;
    void* animResponse;
    ProcessComponent<0x18> commandedActors;
    void* damageRootNode[26];
    void* weaponBone;
    void* headNode;
    void* torsoNode;
    void* faceTargetSourceNode;
    void* faceNodeSkinned;
    void* lightingProperty;
    void* listItemstoEquipUnequip;
    void* lastHitData;
    void* headDeferredHideLimb;
    ProcessComponent<0x20> activeEffects;
    void* animationGraphManager;
    void* animationVariableCache;
    ProcessComponent<0x18> subGraphIdleManagerRoots;
    ProcessComponent<0x8> equippedItemsLock;
    ProcessArray<EquippedItem> equippedItems;
    ProcessComponent<0x18> clothExtraDataCache;
    ProcessComponent<0x18> subGraphHandles;
    ProcessComponent<0x20> currentDefaultSubGraphID;
    ProcessComponent<0x20> requestedDefaultSubGraphID;
    ProcessComponent<0x20> currentWeaponSubGraphID;
    ProcessComponent<0x20> requestedWeaponSubGraphID;
    void* stanceData;
    ProcessComponent<0x18> nodeLocationArray;
    float stanceHeightArray[6][2];
    float headHeightOffset;
    uint32_t currentFurniture;
    uint32_t occupiedFurniture;
    void* currentIdle;
    uint32_t commandingActor;
    void* furnitureIdle;
    void* faceAnimationData;
    void* currentPackageSpell;
    void* lastBoundWeapon;
    void* charController;
    void* penetrationDetectUtil;
    void* bodyPartPreload;
    void* lastIdlePlayed;
    void* perkData;
    Point3 lookAtLocation;
    float pursueTimer;
    float furnitureAngle;
    float furnitureEntryFootstepDeltaTarget;
    float packageIdleTimer;
    float equippedWeight;
    float desiredSpeed;
    float animationSpeed;
    float bleedoutTimer;
    float bleedoutRate;
    float bleedoutMaxHealth;
    float maxWardPower;
    float animGraphEventTimeout;
    float torchEvalTimer;
    float alphaMult;
    float scriptRefractPower;
    float sleepingTimer;
    float deferredKillTimer;
    float killMoveTimer;
    float staggerTimer;
    float mountDismountSafetyTimer;
    float rangeWaypointIdleTimer;
    int32_t packageIdleNumber;
    int32_t reservationSlot;
    ProcessComponent<0x8> currentFurnitureSubgraphID;
    uint32_t currentFurnitureMarkerID;
    uint32_t occupiedFurnitureMarkerID;
    uint64_t nextExtraArrow3DUpdate;
    uint32_t deferredKill;
    uint32_t flareFlags;
    uint32_t useItem;
    int16_t animActionSuccess;
    uint16_t update3DModel;
    int8_t weaponCullCounter;
    int8_t archetypeChangeType;
    bool animWeaponCull;
    bool aimingTarget;
    bool doneClothesChange;
    bool pickPackIdle;
    bool doneOnce;
    bool refreshFlareFlags;
    bool pickPocketed;
    bool summonedCreature;
    bool forceNextUpdate;
    bool playedBeginIdles;
    bool playedEndIdles;
    bool quickPlacement;
    bool beenAttacked;
    bool alwaysHit;
    bool doNoDamage;
    bool soulTrapped;
    bool lookAt;
    bool eating;
    bool calcLight;
    bool preventCombat;
    bool dyingFromBleedout;
    bool fleeing;
    bool instantGetOut;
    bool hostileGuard;
    bool stopIdleFailed;
    bool killQueued;
    bool ragdollInstant;
    bool scriptDeferredKill;
    bool furnitureEntryLeftFootFirst;
    bool furnitureAnimationPlayed;
    bool queuedInstantInteractionAnimation;
    bool queuedModifyInitialAnimationPose;
    bool avoidPlayer;
    bool usingPathingFaceTargetWhileTrackingOutOfRange;
};

struct HighProcessData {
    ProcessComponent<0x8> nonMorphChannelsInstance;
    GunState gunState;
    ProcessComponent<0x20> replayDelay;
    uint32_t voiceState;
    void* currentShout;
    uint32_t currentShoutVariation;
    float voiceTimeElapsed;
    float voiceRecoveryTime;
    float healthRegenDelay;
    float conditionRegenDelay;
    float staminaRegenDelay;
    float apRegenDelay;
    float radsRegenDelay;
    void* sandBoxLocation;
    ProcessComponent<0x18> lastSpokenToArray;
    ProcessComponent<0x38> animSequencer;
    Point3 pathingCurrentMovementSpeed;
    Point3 pathingCurrentRotationSpeed;
    Point3 pathingDesiredPosition;
    Point3 pathingDesiredOrientation;
    Point3 pathingDesiredMovementSpeed;
    Point3 pathingDesiredRotationSpeed;
    ProcessComponent<0x10> pathingIdleSelectionEnums;
    MovementOutput movementOutput;
    float motionFeedbackTimer;
    float lastBumpDirection;
    uint32_t lastExtDoorActivated;
    float activationHeight;
    ProcessComponent<0x10> myReanimateData;
    uint32_t CRCA[3];
    uint8_t currentMovementTypeAlignment[4];
    ProcessComponent<0x80> currentMovementType;
    uint32_t fadeState;
    float fadeAlpha;
    void* teleportFadeRef;
    float elevatorFadeTimer;
    uint32_t headTrackingTargets[6];
    bool headTrackingTargetFlags[6];
    float headTrackTargetTimer;
    Point3 headTrackTargetOffset;
    float headTrackHoldOffsetHoldTimer;
    float headTrackTargetOffsetTimer;
    uint32_t eyeTrackHandle;
    uint32_t lastTarget;
    uint32_t pathLookAtTarget;
    ProcessComponent<0x30> cachedPathingLocation;
    void* cachedPathingLocationNavmesh;
    ProcessComponent<0x8> cachedPathingLocationLock;
    float prevTailPitchChange;
    float cachedActorHeight;
    float bumpTimer;
    float bumpReactionTimer;
    uint32_t bumped;
    float takeBackTimer;
    AvoidArea* avoidAreas;
    float avoidWaitTimer;
    uint32_t playerActionReactionType;
    FixedString strVoiceSubtitle;
    ProcessArray<KnowledgeEntry> knowledgeArray;
    ProcessComponent<0x8> knowledgeLock;
    ProcessArray<void*> queueofGreetingsArray;
    AttackData* attackData;
    Point3 locationOffsetByWaterPoint;
    void* outputModel;
    uint32_t activateTopicID;
    float distanceSqFromPlayer;
    Point3 deathForceDirection;
    float deathForce;
    float staggerDirection;
    float staggerMagnitude;
    float lastAngleToCamera;
    float talkTimer;
    float detectListTimer;
    float idleChatterTimer;
    float clearTalkToListTimer;
    float maxAlpha;
    float packageEvalTimer;
    float useItemTimer;
    float procedureEvalTimer;
    float checkToTalkTimer;
    uint32_t randomEventID;
    void* node;
    float delayTimer;
    float distanceMoved;
    float turnTime;
    float evaluateAcquireTimer;
    int16_t lastDetection;
    Point3 leftWeaponLastPos;
    Point3 rightWeaponLastPos;
    uint32_t greetActor;
    float soundDelay;
    ProcessComponent<0x8> soundHandle[2];
    float greetingTimer;
    float exclusiveTimer;
    float idleTimer;
    float detectGreetTimer;
    float breathTimer;
    float voiceTimer;
    float dyingTimer;
    float awarePlayerTimer;
    float helloTimer;
    void* lastGreeting;
    void* nextGreeting;
    void* idleToPlay;
    void* talkIdle;
    FixedString loadingDynamicIdleFilename;
    uint32_t idleTarget;
    void* commandPackage;
    void* greetTopic;
    uint32_t dialogTarget;
    void* faceGenGeomHandle;
    float scriptPackageEndTime;
    void* lastCrippleValue;
    float healthBarAlphaValue;
    void* healthBarNode;
    float actorHealthPercentage;
    float healthBarEmittanceValue;
    int32_t numberGuardsPursuing;
    float reEquipArmorTimer;
    void* leveledSpellList;
    float detectionModifier;
    float detectionModifierTimer;
    float lightLevel;
    float sceneHeadTrackTimer;
    float pCapVoiceFailsafeTimer;
    float lightLevelTimeStamp;
    void* lipSynchAnim;
    float lipTime;
    float activateDoorFailedTimer;
    uint32_t detectionCounter;
    void* actorsGeneratedDetectionEvent;
    void* detectionListener;
    Timer updateDetectionTimer;
    void* pathingRequest;
    ProcessComponent<0x18> queuedActions;
    ProcessComponent<0x18> queuedAdjustments;
    ProcessComponent<0x18> lastQueuedAdjustments;
    Point3 animationDelta;
    Point3 animationAngleMod;
    float animationUpdateDeltaTime;
    float absorbVisualTimer;
    float hitReactionTimer;
    float holdFaceTimer;
    float tryTalkIdleTimer;
    uint16_t tryTalk;
    void* crimeToReactTo;
    uint8_t lastTurnDir;
    uint8_t lastTurn;
    uint8_t tracerCounter;
    uint32_t commandType;
    void* retrieveTarget;
    uint32_t queuedDialogueTarget;
    bool processGreetSayTo;
    bool checkDeadTalk;
    bool skippedUpdate;
    bool automaticFireAtLeastOne;
    bool greetingFlag;
    bool pickNewIdle;
    bool skipVoiceEndIdleStop;
    bool weaponAlertDrawn;
    bool dialoguewithPlayer;
    bool inCommandState;
    bool inWorkShopCommandState;
    bool continuingPackageforPC;
    bool activateAnim;
    bool stop;
    bool unequippedArmorToSwim;
    bool allowForceReadyWeapon;
    bool activateReady;
    bool dualCasting;
    bool plantedExplosive;
    bool approachingAutoTeleportDoor;
    bool allowDeathForce;
    bool arrested;
    bool forceGreeting;
    bool queuedActivation;
    bool isDoingSayTo;
    bool hiding;
    bool stopShoutAudioManually;
    bool farGeometry;
    bool procedureDoesEquip;
    bool forceRotate;
    bool speakingDeathLine;
    bool fistsDrawn;
    bool freezeGraphLocomotionChannels;
    bool freezeGraphLocomotionEvents;
    bool lastGraphAllowRotation;
    bool lastGraphDriven;
    bool activateDoor;
    bool startedDialogue;
    bool startingAggroRadius;
    bool playerActivated;
    bool itemEquipQueued;
    bool doingCommand;
    bool pCapLineFired;
    bool updateMovmentTypeCacheQueued;
    bool hasGreetingIdleChatterTicket;
    bool processingForceEquip;
    bool pCapLinePlaying;
    bool faceGenLoadPending;
    bool donotInterruptAnimation;
    bool dialogueInterruptQueued;
    bool pCapLineFailed;
    bool pathingRequestQuickTurn;
};

struct AIProcess {
    MiddleLowProcessData* middleLow;
    MiddleHighProcessData* middleHigh;
    HighProcessData* high;
    ProcessComponent<0x30> currentPackage;
    float hourLastProcessed;
    float timeAdjustmentsMade;
    uint32_t dateLastProcessed;
    void* cachedValues;
    int32_t numberItemsActivate;
    ReferenceList objectList;
    ReferenceList genericLocationsList;
    void* acquireObject;
    void* savedAcquireObject;
    float essentialDownTimer;
    float deathTime;
    float trackedDamage;
    void* itemBeingUsed;
    Timer combatDelayTimer;
    uint32_t followTarget;
    uint32_t target;
    uint32_t genericLocation;
    uint32_t genericSecondLocation;
    void* targetFormList;
    uint32_t currentSpeakingTopicID;
    uint32_t patrolLocation;
    uint32_t idleTarget;
    int16_t formListNumb;
    char lowProcessFlags;
    char processLevel;
    bool skippedTimeStampForPathing;
    bool ignoringCombat;
    bool endAlarmOnActor;
    bool escortingPlayer;
    bool updateEditorDeadModel;
    bool editorDeadActive;
    bool initializingPosition;
};

static_assert(sizeof(AIProcess) == 0xe8, "Process record layout");
static_assert(offsetof(MiddleHighProcessData, scriptDeferredKill) == 0x4b5, "Middle-high process layout");
static_assert(offsetof(HighProcessData, pathingRequestQuickTurn) == 0x59f, "High process layout");
static_assert(sizeof(EquippedItem) == 0x28, "Equipped item layout");

static inline OwnedReference* ResolveActor(const uint32_t& arHandle)
{
    OwnedReference* reference = 0;
    const uint32_t handle = arHandle;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&handle, &reference);
    return reference;
}

void AIProcess_SaveGame(AIProcess* process, SaveBuffer* writer)
{
    writer->Write(process->hourLastProcessed);
    writer->Write(process->dateLastProcessed);
    bool bcachedValuesExist = process->cachedValues != 0;
    writer->SaveData(bcachedValuesExist);
    if (process->cachedValues)
        CachedValues_SaveGame(process->cachedValues, writer);
    ActorPackage_SaveGame(&process->currentPackage, writer);
    writer->Write(process->lowProcessFlags);
    writer->Write(process->essentialDownTimer);
    BGSSaveGameBuffer_SaveFormID_TESForm_u_int(writer, process->itemBeingUsed, false);
    writer->Write(process->numberItemsActivate);
    writer->Write(process->deathTime);
    writer->Write(process->trackedDamage);
    writer->Write(process->skippedTimeStampForPathing);
    writer->Write(process->formListNumb);
    AITimer_SaveGame(&process->combatDelayTimer, writer);
    BGSSaveGameBuffer_SaveFormID_TESForm_u_int(writer, process->targetFormList, false);
    uint32_t locationCount = 0;
    const uint32_t locationOffset = BGSSaveGameBuffer_StartVariableSizedValue(writer);
    for (ReferenceList* item = &process->genericLocationsList; item; item = item->next) {
        if (item->value) {
            BGSSaveGameBuffer_SaveFormID_TESForm_u_int(writer, item->value, false);
            ++locationCount;
        }
    }
    BGSSaveGameBuffer_SaveVariableSizedValue_u_int_u_int(writer, locationCount, locationOffset);
    writer->Write(process->ignoringCombat);
    BGSSaveGameBuffer_SaveFormID_u_int_u_int(writer, process->currentSpeakingTopicID, false);
    writer->Write(process->initializingPosition);
    if (!process->middleLow)
        return;
    writer->Write(process->middleLow->hourPackageEvaluated);
    if (!process->middleHigh)
        return;

    writer->Write(process->middleHigh->alphaMult);
    writer->Write(process->middleHigh->scriptRefractPower);
    BGSSaveGameBuffer_SaveDataEndian(writer, &process->middleHigh->useItem, 4, 4, false);
    writer->Write(process->middleHigh->beenAttacked);
    writer->Write(process->middleHigh->lastSeenPosition);
    writer->Write(process->middleHigh->equippedWeight);
    writer->Write(process->middleHigh->currentFurnitureMarkerID);
    writer->Write(process->middleHigh->doneOnce);
    writer->Write(process->middleHigh->pickPocketed);
    writer->Write(process->middleHigh->doneClothesChange);
    writer->Write(process->middleHigh->pursueTimer);
    writer->Write(process->middleHigh->summonedCreature);
    writer->Write(process->middleHigh->animActionSuccess);
    writer->Write(process->middleHigh->reservationSlot);
    writer->Write(process->middleHigh->aimingTarget);
    writer->Write(process->middleHigh->packageIdleNumber);
    writer->Write(process->middleHigh->packageIdleTimer);
    writer->Write(process->middleHigh->playedBeginIdles);
    writer->Write(process->middleHigh->playedEndIdles);
    writer->Write(process->middleHigh->pickPackIdle);
    BGSSaveGameBuffer_SaveFormID_TESForm_u_int(writer, process->middleHigh->lastIdlePlayed, false);
    BGSSaveGameBuffer_SaveFormID_TESForm_u_int(writer, process->middleHigh->currentIdle, false);
    const uint32_t commandingActorHandle = process->middleHigh->commandingActor;
    BGSSaveGameBuffer_SaveFormID_Actor_BSUntypedPointerHandle_21_5(writer, &commandingActorHandle, false);
    const uint32_t currentFurnitureHandle = process->middleHigh->currentFurniture;
    BGSSaveGameBuffer_SaveFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(writer, &currentFurnitureHandle, false);
    BGSSaveGameBuffer_SaveFormID_TESForm_u_int(writer, process->middleHigh->furnitureIdle, false);
    writer->Write(process->middleHigh->actorMountPosition);
    writer->Write(process->middleHigh->furniturePathPoint);
    writer->Write(process->middleHigh->furnitureAngle);
    writer->Write(process->middleHigh->furnitureEntryFootstepDeltaTarget);
    writer->Write(process->middleHigh->furnitureEntryLeftFootFirst);
    writer->Write(process->middleHigh->queuedInstantInteractionAnimation);
    writer->Write(process->middleHigh->quickPlacement);
    writer->Write(process->middleHigh->animGraphEventTimeout);
    const uint32_t deadCount = (&process->middleHigh->deadDetectList) ? process->middleHigh->deadDetectList.size : 0;
    BGSSaveGameBuffer_SaveVariableSizedValue_u_int(writer, deadCount);
    for (uint32_t i = 0; i < deadCount; ++i) {
        OwnedReference* resolved = ResolveActor(process->middleHigh->deadDetectList.Items()[i]);
        BGSSaveGameBuffer_SaveFormID_TESForm_u_int(writer, resolved, false);
        if (resolved) {
            OwnedReference::HandleReference& handleRef = resolved->handle;
            if (((_InterlockedExchangeAdd(&handleRef.refCount,-1) - 1) & 0x3ff) == 0)
                handleRef.DeleteThis();
        }
    }
    ActorPackage_SaveGame(&process->middleHigh->runOncePackage, writer);
    ActiveEffectList_Save(&process->middleHigh->activeEffects, writer);
    BGSSaveGameBuffer_SaveFormID_TESForm_u_int(writer, process->middleHigh->currentPackageSpell, false);
    const uint32_t queueOffset = BGSSaveGameBuffer_StartVariableSizedValue(writer);
    const uint32_t queued = MiddleHighUtil_SaveQueuedItems(process->middleHigh->listItemstoEquipUnequip, writer);
    BGSSaveGameBuffer_SaveVariableSizedValue_u_int_u_int(writer, queued, queueOffset);
    writer->Write(process->middleHigh->bleedoutRate);
    writer->Write(process->middleHigh->bleedoutTimer);
    writer->Write(process->middleHigh->bleedoutMaxHealth);
    {
        OwnedReference* resolved = ResolveActor(process->middleHigh->bleedoutAttacker);
        BGSSaveGameBuffer_SaveFormID_TESForm_u_int(writer, resolved, false);
        if (resolved) {
            OwnedReference::HandleReference& handleRef = resolved->handle;
            if (((_InterlockedExchangeAdd(&handleRef.refCount,-1) - 1) & 0x3ff) == 0)
                handleRef.DeleteThis();
        }
    }
    BGSSaveGameBuffer_SaveDataEndian(writer, &process->middleHigh->wardState, 4, 4, false);
    writer->Write(process->middleHigh->maxWardPower);
    writer->Write(process->middleHigh->soulTrapped);
    writer->Write(process->middleHigh->deferredKill);
    writer->Write(process->middleHigh->doNoDamage);
    writer->Write(process->middleHigh->preventCombat);
    writer->Write(process->middleHigh->dyingFromBleedout);
    writer->Write(process->middleHigh->eating);
    writer->Write(process->middleHigh->fleeing);
    writer->Write(process->middleHigh->hostileGuard);
    writer->Write(process->middleHigh->furnitureAnimationPlayed);
    writer->Write(process->middleHigh->occupiedFurnitureMarkerID);
    {
        const uint32_t handle = process->middleHigh->occupiedFurniture;
        OwnedReference* reference = 0;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&handle, &reference);
        OwnedReference* resolved = reference;
        BGSSaveGameBuffer_SaveFormID_TESForm_u_int(writer, resolved, false);
        if (resolved) {
            OwnedReference::HandleReference& handleRef = resolved->handle;
            if (((_InterlockedExchangeAdd(&handleRef.refCount,-1) - 1) & 0x3ff) == 0)
                handleRef.DeleteThis();
        }
    }
    writer->Write(process->middleHigh->weaponCullCounter);
    writer->Write(process->middleHigh->animWeaponCull);
    int8_t archetypeChangeType = process->middleHigh->archetypeChangeType;
    writer->SaveData(archetypeChangeType);
    writer->Write(process->middleHigh->avoidPlayer);
    const uint32_t equipped = (&process->middleHigh->equippedItems) ? process->middleHigh->equippedItems.size : 0;
    BGSSaveGameBuffer_SaveVariableSizedValue_u_int(writer, equipped);
    for (uint32_t i = 0; i < equipped; ++i)
        EquippedItem_SaveGame(&process->middleHigh->equippedItems.Items()[i], writer);
    writer->Write(process->middleHigh->rotation);
    writer->Write(process->middleHigh->rotationSpeed);
    writer->Write(process->middleHigh->desiredSpeed);
    writer->Write(process->middleHigh->animationSpeed);
    writer->Write(process->middleHigh->usingPathingFaceTargetWhileTrackingOutOfRange);
    AITimeStamp_SaveGame(&process->middleHigh->rangeWaypointIdleTimer, writer);
    if (process->high) {
        writer->Write(process->high->greetingFlag);
        writer->Write(process->high->continuingPackageforPC);
        writer->Write(process->high->activateAnim);
        writer->Write(process->high->lastDetection);
        writer->Write(process->high->packageEvalTimer);
        writer->Write(process->high->soundDelay);
        writer->Write(process->high->greetingTimer);
        writer->Write(process->high->idleTimer);
        writer->Write(process->high->detectGreetTimer);
        writer->Write(process->high->awarePlayerTimer);
        writer->Write(process->high->detectListTimer);
        writer->Write(process->high->useItemTimer);
        writer->Write(process->high->idleChatterTimer);
        writer->Write(process->high->weaponAlertDrawn);
        writer->Write(process->high->rightWeaponLastPos);
        writer->Write(process->high->leftWeaponLastPos);
        BGSSaveGameBuffer_SaveDataEndian(writer, &process->high->fadeState, 4, 4, false);
        writer->Write(process->high->fadeAlpha);
        writer->Write(process->high->breathTimer);
        writer->Write(process->high->talkTimer);
        writer->Write(process->high->scriptPackageEndTime);
        writer->Write(process->high->stop);
        writer->Write(process->high->numberGuardsPursuing);
        writer->Write(process->high->unequippedArmorToSwim);
        writer->Write(process->high->reEquipArmorTimer);
        writer->Write(process->high->forceRotate);
        writer->Write(process->high->detectionModifier);
        writer->Write(process->high->detectionModifierTimer);
        writer->Write(process->high->checkDeadTalk);
        writer->Write(process->high->lipTime);
        writer->Write(process->high->delayTimer);
        writer->Write(process->high->distanceMoved);
        writer->Write(process->high->turnTime);
        writer->Write(process->high->lastTurn);
        writer->Write(process->high->lastTurnDir);
        writer->Write(process->high->evaluateAcquireTimer);
        writer->Write(process->high->voiceTimer);
        writer->Write(process->high->lastTurnDir);
        writer->Write(process->high->lastTurnDir);
        writer->Write(process->high->detectionCounter);
        writer->Write(process->high->takeBackTimer);
        writer->Write(process->high->processGreetSayTo);
        writer->Write(process->high->maxAlpha);
        writer->Write(process->high->checkToTalkTimer);
        writer->Write(process->high->headTrackTargetTimer);
        writer->Write(process->high->prevTailPitchChange);
        writer->Write(process->high->plantedExplosive);
        writer->Write(process->high->approachingAutoTeleportDoor);
        writer->Write(process->high->arrested);
        writer->Write(process->high->avoidWaitTimer);
        writer->Write(process->high->hiding);
        writer->Write(process->high->isDoingSayTo);
        writer->Write(process->high->clearTalkToListTimer);
        bool blipqueued = false;
        writer->SaveData(blipqueued);
        bool bhasLipSyncAnim = process->high->lipSynchAnim != 0;
        writer->SaveData(bhasLipSyncAnim);
        const uint32_t greetActorHandle = process->high->greetActor;
        BGSSaveGameBuffer_SaveFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(writer, &greetActorHandle, false);
        BGSSaveGameBuffer_SaveFormID_TESForm_u_int(writer, process->high->teleportFadeRef, false);
        const uint32_t lastTargetHandle = process->high->lastTarget;
        BGSSaveGameBuffer_SaveFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(writer, &lastTargetHandle, false);
        const uint32_t dialogTargetHandle = process->high->dialogTarget;
        BGSSaveGameBuffer_SaveFormID_Actor_BSUntypedPointerHandle_21_5(writer, &dialogTargetHandle, false);
        BGSSaveGameBuffer_SaveFormID_TESForm_u_int(writer, process->high->idleToPlay, false);
        const uint32_t idleTargetHandle = process->high->idleTarget;
        BGSSaveGameBuffer_SaveFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(writer, &idleTargetHandle, false);
        const uint32_t pathLookAtTargetHandle = process->high->pathLookAtTarget;
        BGSSaveGameBuffer_SaveFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(writer, &pathLookAtTargetHandle, false);
        for (unsigned i = 0; i < 6; ++i) {
            const uint32_t handle = process->high->headTrackingTargets[i];
            BGSSaveGameBuffer_SaveFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(writer, &handle, false);
            writer->Write(process->high->headTrackingTargetFlags[i]);
        }
        bool hasGreeting = process->high->greetTopic != 0;
        writer->SaveData(hasGreeting);
        if (hasGreeting)
            DialogueItem_SaveGame(process->high->greetTopic, writer);
        const uint32_t areaOffset = BGSSaveGameBuffer_StartVariableSizedValue(writer);
        for (AvoidArea* area = process->high->avoidAreas; area; area = area->next)
            SaveGame_AvoidArea(area, writer);
        BGSSaveGameBuffer_SaveVariableSizedValue_u_int_u_int(writer, 0, areaOffset);
        bool hasDetectionEvent = process->high->actorsGeneratedDetectionEvent != 0;
        writer->SaveData(hasDetectionEvent);
        if (hasDetectionEvent)
            SaveGame_DetectionEvent_DetectionEvent_BGSSaveFormBuffer(process->high->actorsGeneratedDetectionEvent, writer);
        uint8_t ucversion = writer->version;
        writer->SaveData(ucversion);
        const uint32_t dataOffset = BGSSaveGameBuffer_StartVariableSizedValue(writer);
        const uint32_t dataStart = writer->position;
        AIProcess_SaveCharController(process, writer);
        BGSSaveGameBuffer_SaveVariableSizedValue_u_int_u_int(writer, writer->position - dataStart, dataOffset);
        writer->Write(process->high->dualCasting);
        const uint32_t greetings = (&process->high->queueofGreetingsArray) ? process->high->queueofGreetingsArray.size : 0;
        BGSSaveGameBuffer_SaveVariableSizedValue_u_int(writer, greetings);
        for (uint32_t i = 0; i < greetings; ++i)
            SaveGame_QueuedDialogType(process->high->queueofGreetingsArray.Items()[i], writer);
        const uint32_t known = (&process->high->knowledgeArray) ? process->high->knowledgeArray.size : 0;
        BGSSaveGameBuffer_SaveVariableSizedValue_u_int(writer, known);
        for (uint32_t i = 0; i < known; ++i) {
            const KnowledgeEntry& entry = process->high->knowledgeArray.Items()[i];
            BGSSaveGameBuffer_SaveFormID_u_int_u_int(writer, entry.formID, false);
            ActorKnowledge_SaveGame(entry.knowledge, writer);
        }
        BGSSaveGameBuffer_SaveDataEndian(writer, &process->high->voiceState, 4, 4, false);
        BGSSaveGameBuffer_SaveFormID_TESForm_u_int(writer, process->high->currentShout, false);
        BGSSaveGameBuffer_SaveDataEndian(writer, &process->high->currentShoutVariation, 4, 4, false);
        writer->Write(process->high->voiceTimeElapsed);
        writer->Write(process->high->voiceRecoveryTime);
        writer->Write(process->high->healthRegenDelay);
        writer->Write(process->high->conditionRegenDelay);
        writer->Write(process->high->staminaRegenDelay);
        writer->Write(process->high->apRegenDelay);
        writer->Write(process->high->radsRegenDelay);
        writer->Write(process->high->stopShoutAudioManually);
        writer->Write(process->high->exclusiveTimer);
        BGSSaveGameBuffer_SaveDataEndian(writer, &process->high->bumped, 4, 4, false);
        AITimeStamp_SaveGame(&process->high->bumpTimer, writer);
        AITimeStamp_SaveGame(&process->high->bumpReactionTimer, writer);
        BGSSaveGameBuffer_SaveFormID_TESForm_u_int(writer, process->high->commandPackage, false);
        const uint32_t lastExtDoorActivatedHandle = process->high->lastExtDoorActivated;
        BGSSaveGameBuffer_SaveFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(writer, &lastExtDoorActivatedHandle, false);
        FixedString* attackEvent;
        if (process->high->attackData) {
            attackEvent = &process->high->attackData->event;
        } else {
            if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
                BSFixedString_QEmptyString_local_static_guard |= 1;
                BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
                atexit_atonexit(&atexit_BSFixedString_QEmptyString_empty);
            }
            attackEvent = &BSFixedString_QEmptyString_empty;
        }
        BGSSaveGameBuffer_SaveString(writer, BSFixedString_QString(attackEvent), false);
        void* actor = writer->GetActor();
        if (actor && Actor_ShouldSaveAnimationData(actor)) {
            writer->Write(true);
            writer->Write(process->high->pickNewIdle);
            BGSAnimationSystemUtils_SaveActiveDynamicIdlesForActor(actor, writer);
            BGSAnimationSystemUtils_SaveUnrecoverableSubgraphsForActor(actor, writer);
        } else {
            writer->Write(false);
        }
        writer->Write(process->high->speakingDeathLine);
        writer->Write(process->high->fistsDrawn);
        writer->Write(process->high->freezeGraphLocomotionChannels);
        writer->Write(process->high->freezeGraphLocomotionEvents);
        writer->Write(process->high->lastGraphAllowRotation);
        writer->Write(process->high->lastGraphDriven);
        writer->Write(process->high->dyingTimer);
        writer->Write(process->high->activateDoor);
        writer->Write(process->high->inCommandState);
        writer->Write(process->high->randomEventID);
        SaveGame_ReanimateData(&process->high->myReanimateData, writer);
        AITimer_SaveGame(&process->high->updateDetectionTimer, writer);
        writer->Write(process->high->startedDialogue);
        writer->Write(process->middleHigh->stopIdleFailed);
        BGSSaveGameBuffer_SaveFormID_u_int_u_int(writer, process->high->activateTopicID, false);
        writer->Write(process->high->forceGreeting);
        writer->Write(process->high->queuedActivation);
        writer->Write(process->high->lightLevel);
        AITimeStamp_SaveGame(&process->high->lightLevelTimeStamp, writer);
        writer->Write(process->high->startingAggroRadius);
        writer->Write(process->high->procedureDoesEquip);
        AITimer_SaveGame(&process->high->gunState.updateTimer, writer);
        AITimeStamp_SaveGame(&process->high->gunState.changedTime, writer);
        writer->Write(process->high->tracerCounter);
        writer->Write(process->high->movementOutput.movementSpeed);
        BGSSaveGameBuffer_SaveData_NiPoint3A_u_int_u_int(writer, &process->high->movementOutput.movementRotation, 16, false);
        BGSSaveGameBuffer_SaveData_NiPoint3A_u_int_u_int(writer, &process->high->movementOutput.rotationSpeed, 16, false);
        writer->Write(process->high->movementOutput.velocity);
        writer->Write(process->high->movementOutput.angularVelocity);
        BGSSaveGameBuffer_SaveFormID_TESForm_u_int(writer, process->high->lastCrippleValue, false);
        BGSSaveGameBuffer_SaveFormID_TESForm_u_int(writer, process->high->outputModel, false);
        writer->Write(process->high->doingCommand);
        BGSSaveGameBuffer_SaveFormID_TESForm_u_int(writer, process->high->retrieveTarget, false);
        BGSSaveGameBuffer_SaveDataEndian(writer, &process->high->commandType, 4, 4, false);
        writer->Write(process->high->pCapLineFired);
        writer->Write(process->high->pCapVoiceFailsafeTimer);
        writer->Write(process->high->inWorkShopCommandState);
        writer->Write(process->high->tryTalkIdleTimer);
        writer->Write(process->high->tryTalk);
        writer->Write(process->high->processingForceEquip);
        writer->Write(process->high->pCapLinePlaying);
        const uint32_t queuedDialogueTargetHandle = process->high->queuedDialogueTarget;
        BGSSaveGameBuffer_SaveFormID_Actor_BSUntypedPointerHandle_21_5(writer, &queuedDialogueTargetHandle, false);
        writer->Write(process->high->donotInterruptAnimation);
        writer->Write(process->high->dialogueInterruptQueued);
        writer->Write(process->high->pCapLineFailed);
        writer->Write(process->high->itemEquipQueued);
    }

    writer->Write(process->middleHigh->scriptDeferredKill);
    writer->Write(process->middleHigh->lookAt);
    writer->Write(process->middleHigh->lookAtLocation);
}
}   // namespace ns_AIProcess_SaveGame

// @f4 0x140e3f8b0
namespace ns_AIProcess_LoadGame {
class AIProcess;
class Actor;
struct MiddleLowProcessData;
struct MiddleHighProcessData;
struct HighProcessData;
struct ReaderFormContext { uint32_t formID; uintptr_t reserved; void* form; };
class BGSLoadFormBuffer {
public:
    virtual void Reserved();
    virtual uint8_t GetVersion();
    uintptr_t bufferState[4];
    ReaderFormContext formContext;
};
typedef BGSLoadFormBuffer SaveReader;
struct Point3 {
    Point3() {}
    float x, y, z;
    Point3(const Point3& point) : x(point.x), y(point.y), z(point.z) {}
    Point3& operator=(const Point3& point) {
        x = point.x;
        y = point.y;
        z = point.z;
        return *this;
    }
};
struct __declspec(align(16)) AlignedPoint { float x, y, z, w; };
struct MovementOutput {
    AlignedPoint movementRotation, rotationSpeed;
    float movementSpeed;
    float alignment[3];
    Point3 velocity, angularVelocity;
};
struct Timer { float start, target; };
struct GunState { uintptr_t collisionRequest; Timer updateTimer; float changedTime; };
struct RefObject {
    virtual ~RefObject();
    virtual void DeleteThis();
    long count;
    void DecRefCount() {
        if (!(_InterlockedDecrement(&count) & 0x3ff))
            DeleteThis();
    }
};
struct PointerHandle {
    uint32_t handle;
    PointerHandle() : handle(0) {}
    PointerHandle(uint32_t v) : handle(v) {}
    PointerHandle& operator=(uint32_t v) { handle = v; return *this; }
    operator uint32_t() const { return handle; }
};
struct TimeStamp {
    float value;
    TimeStamp() : value(-FLT_MAX) {}
    TimeStamp& operator=(float v) { value = v; return *this; }
};
extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern float NiPoint3_ZERO_2, NiPoint3_ZERO_y, NiPoint3_ZERO_z;
struct DetectionEvent {
    uint32_t level;
    Point3 position;
    TimeStamp time;
    PointerHandle actor;
    DetectionEvent() {
        level = 0;
        position.x = NiPoint3_ZERO_2;
        position.y = NiPoint3_ZERO_y;
        position.z = NiPoint3_ZERO_z;
        time = -FLT_MAX;
        actor = BSUntypedPointerHandle_21_5_hNull;
    }
};
struct ReanimateData { uint32_t actor; void* spell; };
struct FixedString { const char* data; };
struct AttackData { uintptr_t referenceState[2]; FixedString event; };
struct EquippedItem { void* object; void* instance; void* slot; uint32_t index; void* data; };
struct KnowledgeEntry { uint32_t formID; void* knowledge; };
struct AvoidArea {
    Point3 avoidanceBounds[3];
    float expiration;
    void* reference;
    AvoidArea* next;
    AvoidArea() : expiration(FLT_MAX), reference(nullptr), next(nullptr) {}
};
struct ReferenceList { void* value; ReferenceList* next; explicit ReferenceList(void* item) : value(item), next(0) {} };
template<class T> struct ProcessArray : BSTArrayHeapAllocator, BSTArrayBase {
    T* Items() const { return static_cast<T*>(data); }
    T& operator[](uint32_t i) const { return static_cast<T*>(data)[i]; }
    static uint32_t Count(const ProcessArray* array) { return array ? array->size : 0; }
};
template<size_t Size> struct ProcessComponent { unsigned char storage[Size]; };
struct MiddleLowProcessData {
    int32_t hourPackageEvaluated;
};

struct MiddleHighProcessData {
    ProcessComponent<0x58> inventoryEventSource;
    void* poseBound;
    ProcessComponent<0x30> runOncePackage;
    ProcessArray<uint32_t> deadDetectList;
    ReferenceList refListChairBed;
    Point3 rotation;
    Point3 rotationSpeed;
    Point3 actorMountPosition;
    Point3 furniturePathPoint;
    Point3 lastSeenPosition;
    uint32_t bleedoutAttacker;
    uint32_t wardState;
    void* animResponse;
    ProcessComponent<0x18> commandedActors;
    void* damageRootNode[26];
    void* weaponBone;
    void* headNode;
    void* torsoNode;
    void* faceTargetSourceNode;
    void* faceNodeSkinned;
    void* lightingProperty;
    void* listItemstoEquipUnequip;
    void* lastHitData;
    void* headDeferredHideLimb;
    ProcessComponent<0x20> activeEffects;
    void* animationGraphManager;
    void* animationVariableCache;
    ProcessComponent<0x18> subGraphIdleManagerRoots;
    ProcessComponent<0x8> equippedItemsLock;
    ProcessArray<EquippedItem> equippedItems;
    ProcessComponent<0x18> clothExtraDataCache;
    ProcessComponent<0x18> subGraphHandles;
    ProcessComponent<0x20> currentDefaultSubGraphID;
    ProcessComponent<0x20> requestedDefaultSubGraphID;
    ProcessComponent<0x20> currentWeaponSubGraphID;
    ProcessComponent<0x20> requestedWeaponSubGraphID;
    void* stanceData;
    ProcessComponent<0x18> nodeLocationArray;
    float stanceHeightArray[6][2];
    float headHeightOffset;
    uint32_t currentFurniture;
    uint32_t occupiedFurniture;
    void* currentIdle;
    uint32_t commandingActor;
    void* furnitureIdle;
    void* faceAnimationData;
    void* currentPackageSpell;
    void* lastBoundWeapon;
    void* charController;
    void* penetrationDetectUtil;
    void* bodyPartPreload;
    void* lastIdlePlayed;
    void* perkData;
    Point3 lookAtLocation;
    float pursueTimer;
    float furnitureAngle;
    float furnitureEntryFootstepDeltaTarget;
    float packageIdleTimer;
    float equippedWeight;
    float desiredSpeed;
    float animationSpeed;
    float bleedoutTimer;
    float bleedoutRate;
    float bleedoutMaxHealth;
    float maxWardPower;
    float animGraphEventTimeout;
    float torchEvalTimer;
    float alphaMult;
    float scriptRefractPower;
    float sleepingTimer;
    float deferredKillTimer;
    float killMoveTimer;
    float staggerTimer;
    float mountDismountSafetyTimer;
    float rangeWaypointIdleTimer;
    int32_t packageIdleNumber;
    int32_t reservationSlot;
    ProcessComponent<0x8> currentFurnitureSubgraphID;
    uint32_t currentFurnitureMarkerID;
    uint32_t occupiedFurnitureMarkerID;
    uint64_t nextExtraArrow3DUpdate;
    uint32_t deferredKill;
    uint32_t flareFlags;
    uint32_t useItem;
    int16_t animActionSuccess;
    uint16_t update3DModel;
    int8_t weaponCullCounter;
    int8_t archetypeChangeType;
    bool animWeaponCull;
    bool aimingTarget;
    bool doneClothesChange;
    bool pickPackIdle;
    bool doneOnce;
    bool refreshFlareFlags;
    bool pickPocketed;
    bool summonedCreature;
    bool forceNextUpdate;
    bool playedBeginIdles;
    bool playedEndIdles;
    bool quickPlacement;
    bool beenAttacked;
    bool alwaysHit;
    bool doNoDamage;
    bool soulTrapped;
    bool lookAt;
    bool eating;
    bool calcLight;
    bool preventCombat;
    bool dyingFromBleedout;
    bool fleeing;
    bool instantGetOut;
    bool hostileGuard;
    bool stopIdleFailed;
    bool killQueued;
    bool ragdollInstant;
    bool scriptDeferredKill;
    bool furnitureEntryLeftFootFirst;
    bool furnitureAnimationPlayed;
    bool queuedInstantInteractionAnimation;
    bool queuedModifyInitialAnimationPose;
    bool avoidPlayer;
    bool usingPathingFaceTargetWhileTrackingOutOfRange;
};

struct HighProcessData {
    void* nonMorphChannelsInstance;
    GunState gunState;
    ProcessComponent<0x20> replayDelay;
    uint32_t voiceState;
    void* currentShout;
    uint32_t currentShoutVariation;
    float voiceTimeElapsed;
    float voiceRecoveryTime;
    float healthRegenDelay;
    float conditionRegenDelay;
    float staminaRegenDelay;
    float apRegenDelay;
    float radsRegenDelay;
    void* sandBoxLocation;
    ProcessComponent<0x18> lastSpokenToArray;
    ProcessComponent<0x38> animSequencer;
    Point3 pathingCurrentMovementSpeed;
    Point3 pathingCurrentRotationSpeed;
    Point3 pathingDesiredPosition;
    Point3 pathingDesiredOrientation;
    Point3 pathingDesiredMovementSpeed;
    Point3 pathingDesiredRotationSpeed;
    ProcessComponent<0x10> pathingIdleSelectionEnums;
    MovementOutput movementOutput;
    float motionFeedbackTimer;
    float lastBumpDirection;
    uint32_t lastExtDoorActivated;
    float activationHeight;
    ReanimateData myReanimateData;
    uint32_t CRCA[3];
    uint8_t currentMovementTypeAlignment[4];
    ProcessComponent<0x80> currentMovementType;
    uint32_t fadeState;
    float fadeAlpha;
    void* teleportFadeRef;
    float elevatorFadeTimer;
    uint32_t headTrackingTargets[6];
    bool headTrackingTargetFlags[6];
    float headTrackTargetTimer;
    Point3 headTrackTargetOffset;
    float headTrackHoldOffsetHoldTimer;
    float headTrackTargetOffsetTimer;
    uint32_t eyeTrackHandle;
    uint32_t lastTarget;
    uint32_t pathLookAtTarget;
    ProcessComponent<0x30> cachedPathingLocation;
    void* cachedPathingLocationNavmesh;
    ProcessComponent<0x8> cachedPathingLocationLock;
    float prevTailPitchChange;
    float cachedActorHeight;
    float bumpTimer;
    float bumpReactionTimer;
    uint32_t bumped;
    float takeBackTimer;
    AvoidArea* avoidAreas;
    float avoidWaitTimer;
    uint32_t playerActionReactionType;
    FixedString strVoiceSubtitle;
    ProcessArray<KnowledgeEntry> knowledgeArray;
    ProcessComponent<0x8> knowledgeLock;
    ProcessArray<void*> queueofGreetingsArray;
    AttackData* attackData;
    Point3 locationOffsetByWaterPoint;
    void* outputModel;
    uint32_t activateTopicID;
    float distanceSqFromPlayer;
    Point3 deathForceDirection;
    float deathForce;
    float staggerDirection;
    float staggerMagnitude;
    float lastAngleToCamera;
    float talkTimer;
    float detectListTimer;
    float idleChatterTimer;
    float clearTalkToListTimer;
    float maxAlpha;
    float packageEvalTimer;
    float useItemTimer;
    float procedureEvalTimer;
    float checkToTalkTimer;
    uint32_t randomEventID;
    void* node;
    float delayTimer;
    float distanceMoved;
    float turnTime;
    float evaluateAcquireTimer;
    int16_t lastDetection;
    Point3 leftWeaponLastPos;
    Point3 rightWeaponLastPos;
    uint32_t greetActor;
    float soundDelay;
    ProcessComponent<0x8> soundHandle[2];
    float greetingTimer;
    float exclusiveTimer;
    float idleTimer;
    float detectGreetTimer;
    float breathTimer;
    float voiceTimer;
    float dyingTimer;
    float awarePlayerTimer;
    float helloTimer;
    void* lastGreeting;
    void* nextGreeting;
    void* idleToPlay;
    void* talkIdle;
    FixedString loadingDynamicIdleFilename;
    uint32_t idleTarget;
    void* commandPackage;
    void* greetTopic;
    uint32_t dialogTarget;
    void* faceGenGeomHandle;
    float scriptPackageEndTime;
    void* lastCrippleValue;
    float healthBarAlphaValue;
    void* healthBarNode;
    float actorHealthPercentage;
    float healthBarEmittanceValue;
    int32_t numberGuardsPursuing;
    float reEquipArmorTimer;
    void* leveledSpellList;
    float detectionModifier;
    float detectionModifierTimer;
    float lightLevel;
    float sceneHeadTrackTimer;
    float pCapVoiceFailsafeTimer;
    float lightLevelTimeStamp;
    void* lipSynchAnim;
    float lipTime;
    float activateDoorFailedTimer;
    uint32_t detectionCounter;
    DetectionEvent* actorsGeneratedDetectionEvent;
    void* detectionListener;
    Timer updateDetectionTimer;
    void* pathingRequest;
    ProcessComponent<0x18> queuedActions;
    ProcessComponent<0x18> queuedAdjustments;
    ProcessComponent<0x18> lastQueuedAdjustments;
    Point3 animationDelta;
    Point3 animationAngleMod;
    float animationUpdateDeltaTime;
    float absorbVisualTimer;
    float hitReactionTimer;
    float holdFaceTimer;
    float tryTalkIdleTimer;
    uint16_t tryTalk;
    void* crimeToReactTo;
    uint8_t lastTurnDir;
    uint8_t lastTurn;
    uint8_t tracerCounter;
    uint32_t commandType;
    void* retrieveTarget;
    uint32_t queuedDialogueTarget;
    bool processGreetSayTo;
    bool checkDeadTalk;
    bool skippedUpdate;
    bool automaticFireAtLeastOne;
    bool greetingFlag;
    bool pickNewIdle;
    bool skipVoiceEndIdleStop;
    bool weaponAlertDrawn;
    bool dialoguewithPlayer;
    bool inCommandState;
    bool inWorkShopCommandState;
    bool continuingPackageforPC;
    bool activateAnim;
    bool stop;
    bool unequippedArmorToSwim;
    bool allowForceReadyWeapon;
    bool activateReady;
    bool dualCasting;
    bool plantedExplosive;
    bool approachingAutoTeleportDoor;
    bool allowDeathForce;
    bool arrested;
    bool forceGreeting;
    bool queuedActivation;
    bool isDoingSayTo;
    bool hiding;
    bool stopShoutAudioManually;
    bool farGeometry;
    bool procedureDoesEquip;
    bool forceRotate;
    bool speakingDeathLine;
    bool fistsDrawn;
    bool freezeGraphLocomotionChannels;
    bool freezeGraphLocomotionEvents;
    bool lastGraphAllowRotation;
    bool lastGraphDriven;
    bool activateDoor;
    bool startedDialogue;
    bool startingAggroRadius;
    bool playerActivated;
    bool itemEquipQueued;
    bool doingCommand;
    bool pCapLineFired;
    bool updateMovmentTypeCacheQueued;
    bool hasGreetingIdleChatterTicket;
    bool processingForceEquip;
    bool pCapLinePlaying;
    bool faceGenLoadPending;
    bool donotInterruptAnimation;
    bool dialogueInterruptQueued;
    bool pCapLineFailed;
    bool pathingRequestQuickTurn;
};

class AIProcess {
public:
    void LoadGame(Actor& arActor, BGSLoadFormBuffer* apLoadGameBuffer);
    PointerHandle GetIdleTarget() const {
        const uint32_t& ref = high ? high->idleTarget : BSUntypedPointerHandle_21_5_hNull;
        return PointerHandle(ref);
    }
    MiddleLowProcessData* middleLow;
    MiddleHighProcessData* middleHigh;
    HighProcessData* high;
    ProcessComponent<0x30> currentPackage;
    float hourLastProcessed;
    float timeAdjustmentsMade;
    uint32_t dateLastProcessed;
    void* cachedValues;
    int32_t numberItemsActivate;
    ReferenceList objectList;
    ReferenceList genericLocationsList;
    void* acquireObject;
    void* savedAcquireObject;
    float essentialDownTimer;
    float deathTime;
    float trackedDamage;
    void* itemBeingUsed;
    Timer combatDelayTimer;
    uint32_t followTarget;
    uint32_t target;
    uint32_t genericLocation;
    uint32_t genericSecondLocation;
    void* targetFormList;
    uint32_t currentSpeakingTopicID;
    uint32_t patrolLocation;
    uint32_t idleTarget;
    int16_t formListNumb;
    char lowProcessFlags;
    char processLevel;
    bool skippedTimeStampForPathing;
    bool ignoringCombat;
    bool endAlarmOnActor;
    bool escortingPlayer;
    bool updateEditorDeadModel;
    bool editorDeadActive;
    bool initializingPosition;
};

static_assert(sizeof(AIProcess) == 0xe8, "Process record layout");
static_assert(offsetof(MiddleHighProcessData, scriptDeferredKill) == 0x4b5, "Middle-high process layout");
static_assert(offsetof(HighProcessData, pathingRequestQuickTurn) == 0x59f, "High process layout");
static_assert(sizeof(EquippedItem) == 0x28, "Equipped item layout");

extern void BGSLoadGameBuffer_LoadFormID(SaveReader*, void*);
struct PackageState;
struct MemoryManager;
extern __declspec(thread) int32_t etMemContextS_2;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, size_t, bool);
extern PackageState* CachedValues_ctor(void*);
extern void CachedValues_LoadGame(PackageState*, SaveReader*);
extern void ActorPackage_LoadGame(void*, SaveReader*);
extern void BGSLoadGameBuffer_LoadDataEndian(SaveReader*, void*, uint32_t, uint32_t);
extern float fEssentialDeathTime_uValue_str;

class TESForm { public: virtual ~TESForm(); unsigned char formData[0x18]; };
class TESBoundObject : public TESForm {};
class BGSListForm : public TESForm {};
class TESObjectREFR : public TESForm, public RefObject {};
class Actor : public TESObjectREFR {};
class MagicItem : public TESForm {};
class TESIdleForm : public TESForm {};
class TESShout : public TESForm {};
class TESPackage : public TESForm {};
class ActorValueInfo : public TESForm {};
class BGSSoundOutput : public TESForm {};
extern TESForm* TESForm_GetFormByNumericID(uint32_t);
extern uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(SaveReader*);
extern void AITimer_LoadGame(void*, SaveReader*);

template<class T> inline T* ReadForm(SaveReader* reader) {
    uint32_t id = 0;
    BGSLoadGameBuffer_LoadFormID(reader, &id);
    return dynamic_cast<T*>(TESForm_GetFormByNumericID(id));
}

extern uint32_t BSUntypedPointerHandle_21_5_hNull;
void BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(uint32_t*, Actor*);
void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(uint32_t*, TESObjectREFR*);
inline uint32_t GetHandle(TESObjectREFR* object) {
    uint32_t result;
    if (object && !(object->count & 0x3ff))
        result = BSUntypedPointerHandle_21_5_hNull;
    else
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&result, object);
    return result;
}
inline uint32_t GetHandle(Actor* actor) {
    uint32_t result;
    if (actor && !(actor->count & 0x3ff))
        result = BSUntypedPointerHandle_21_5_hNull;
    else
        BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(&result, actor);
    return result;
}
template<class T> inline void ReadFormInto(SaveReader* reader, void*& destination) {
    destination = ReadForm<T>(reader);
}
template<class T> inline void ReadFormInto(SaveReader* reader, void*& destination, uint32_t& id) {
    id = 0;
    BGSLoadGameBuffer_LoadFormID(reader, &id);
    destination = dynamic_cast<T*>(TESForm_GetFormByNumericID(id));
}
template<class T> inline void ReadHandleInto(SaveReader* reader, uint32_t& destination) {
    destination = GetHandle(ReadForm<T>(reader));
}
template<class T> inline void ReadHandleInto(SaveReader* reader, uint32_t& destination, uint32_t& id) {
    id = 0;
    BGSLoadGameBuffer_LoadFormID(reader, &id);
    destination = GetHandle(dynamic_cast<T*>(TESForm_GetFormByNumericID(id)));
}
inline void* Allocate(size_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}
void BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(SaveReader*, uint32_t*);
void BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(SaveReader*, uint32_t*);
void BSTArray_SetSize_BGSProcedureRange(ProcessArray<uint32_t>*, uint32_t);
void AIProcess_Set3DUpdateFlag(AIProcess*, uint32_t);
void ActiveEffectList_Load(void*, SaveReader*);
void MiddleHighUtil_LoadQueuedItems(void*, uint32_t, SaveReader*);
void BSTArray_EquippedItem_BSTArrayHeapAllocator_SetSize(ProcessArray<EquippedItem>*, uint32_t);
void EquippedItem_LoadGame(EquippedItem*, SaveReader*);
void BSTArray_EquippedItem_BSTArrayHeapAllocator_Remove(ProcessArray<EquippedItem>*, uint32_t, uint32_t);
void AITimeStamp_LoadGame(void*, SaveReader*);
void* BGSLoadFormData_GetActor(void*);
struct LipAnimation { virtual ~LipAnimation(); long refCount; volatile uint32_t flags; };
void BSResource_EntryQueue_Push_BGSProcedureHeadtrack(void*, void*);
template <uint32_t N>
struct EntryBucketQueue {
    ProcessArray<void*> buckets[N];
    uint32_t currentBucket;
    void Push(void* entry, bool defer = true) {
        uint32_t index = currentBucket;
        if (defer)
            index += N - 1;
        BSResource_EntryQueue_Push_BGSProcedureHeadtrack(&buckets[index & (N - 1)], entry);
    }
};
struct AnimationManager {
    char prefix[0x2700];
    EntryBucketQueue<2> releaseQueue;
};
extern AnimationManager* BSTSingletonSDMBase_pinstanceS_22;
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void*);
struct BSSoundHandle {
    union { uint32_t soundID; struct { uint16_t lo; uint16_t hi; }; };
    bool assumeSuccess;
    uint8_t state;
    BSSoundHandle() : lo(0xffff), hi(0xffff), assumeSuccess(false), state(0) {}
};
void NonMorphFaceManagement_SpeakSound(HighProcessData*, void**, BSSoundHandle);
inline void ReleaseAnimation(void* object) {
    if (object) {
        auto manager = BSTSingletonSDMBase_pinstanceS_22;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(object))
            manager->releaseQueue.Push(object);
    }
}
class DialogueItem {
public:
    DialogueItem() throw();
    char pad[0x40];
    static void* operator new(size_t size) { return Allocate(size); }
};
void DialogueItem_LoadGame(void*, SaveReader*);
struct PathingStreamLoadGame { void* dispatch; SaveReader* reader; };
void PathingStreamLoadGame_ctor(PathingStreamLoadGame*, SaveReader*);
void BSPathingAvoidNode_Read(AvoidArea*, PathingStreamLoadGame*);
void PathingStreamLoadGame_dtor(PathingStreamLoadGame*);
extern float NiPoint3_ZERO_2, NiPoint3_ZERO_y, NiPoint3_ZERO_z;
extern void* pSaveLoadGame_2;
void BGSSaveLoadGame_QueueSubBuffer(void*, unsigned, SaveReader*, bool);
bool BSTArrayHeapAllocator_Allocate(void*, uint32_t, unsigned);
bool BSTArrayHeapAllocator_Reallocate(void*, uint32_t, uint32_t, unsigned, unsigned, unsigned);
inline void ResizeGreetings(ProcessArray<void*>& queue, uint32_t greetings) {
    if (greetings == 0) {
        if (queue.data) queue.size = 0;
    } else if (greetings != queue.size) {
        if (greetings > queue.capacity) {
            bool ok = !queue.capacity
                ? BSTArrayHeapAllocator_Allocate(&queue, greetings, 8)
                : BSTArrayHeapAllocator_Reallocate(&queue, greetings, queue.size, 0, 0, 8);
            if (!ok) return;
        }
    }
    queue.size = greetings;
}
void LoadGame_QueuedDialogType(void*, SaveReader*);
void BSTArray_SetSize_AIProcess_High(ProcessArray<KnowledgeEntry>*, uint32_t);
RefObject* ActorKnowledge_ctor(void*);
void ActorKnowledge_LoadGame(void*, SaveReader*);
void BSTArrayInternal_SwapElements(void*, void*, void*, unsigned);
void ArrayQuickSortRecursive_AIProcess_High(ProcessArray<KnowledgeEntry>*, void*, unsigned, unsigned);
void BSFixedString_ctor_void(FixedString*);
void BSFixedString_ctor_char(FixedString*, const char*);
void BSFixedString_dtor(FixedString*);
void BGSLoadGameBuffer_LoadStringA_BSFixedString(SaveReader*, FixedString*);
extern FixedString BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern void atexit_BSFixedString_QEmptyString_empty();
void atexit_atonexit(void(*)());
void** Actor_GetAttackDataMap(void*);
void BGSAttackDataMap_FindAttackData(void*, FixedString*, AttackData**);
void MiddleHighUtil_ClearAnimationInfo(MiddleHighProcessData*);
void BGSAnimationSystemUtils_LoadActiveDynamicIdlesForActor(void*, SaveReader*);
void BGSAnimationSystemUtils_LoadUnrecoverableSubgraphsForActor(void*, SaveReader*);
struct MemoryContext {
    int32_t previous;
    void Enter(int32_t next) { previous = etMemContextS_2; etMemContextS_2 = next; }
    void Leave() { etMemContextS_2 = previous; }
};

template<class T> struct NiPointer {
    T* ptr;
    NiPointer() : ptr(nullptr) {}
    void Assign(T* p) {
        if (ptr != p) {
            if (p) _InterlockedIncrement(&p->count);
            T* old = ptr;
            ptr = p;
            if (old) old->DecRefCount();
        }
    }
    void Release() { if (ptr) ptr->DecRefCount(); }
};
struct HandleEntry { uint32_t flags; RefObject* object; };
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
inline bool GetSmartPointer(const PointerHandle& arHandle, NiPointer<TESObjectREFR>& arTarget) {
    const uint32_t handle = arHandle.handle;
    if (handle) {
        uint32_t index = handle & 0x1fffff;
        uint32_t age = handle & 0x3e00000;
        HandleEntry& slot = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        if (slot.object) {
            arTarget.Assign(static_cast<TESObjectREFR*>(slot.object));
        }
        if (!(slot.flags & 0x4000000) || (slot.flags & 0x3e00000) != age ||
            (uint32_t(arTarget.ptr->count) >> 11) != index) {
            arTarget.Assign(nullptr);
        }
    } else {
        arTarget.Assign(nullptr);
    }
    return arTarget.ptr != nullptr;
}
void AIProcess_SetupSpecialIdle(AIProcess*, void*, uint32_t, void*, bool, void*);
void BGSLoadGameBuffer_LoadData_NiPoint3A_u_int(SaveReader*, void*, uint32_t);


// src: PC_PDB_2019 0x140e3f8b0
void AIProcess::LoadGame(Actor& arActor, BGSLoadFormBuffer* apLoadGameBuffer)
{
    AIProcess* process = this;
    void* owner = &arActor;
    {
        MemoryContext previousContext;
        previousContext.Enter(111);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->hourLastProcessed, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->dateLastProcessed, 4, 4);
        bool hasPackage = false;
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &hasPackage, 1, 1);
        if (hasPackage) {
            void*& package = process->cachedValues;
            if (!package) {
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x60, 0, false);
                package = storage ? CachedValues_ctor(storage) : 0;
            }
            CachedValues_LoadGame(static_cast<PackageState*>(package), apLoadGameBuffer);
        }
        ActorPackage_LoadGame(&process->currentPackage, apLoadGameBuffer);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->lowProcessFlags, 1, 1);
        float& timer = process->essentialDownTimer;
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &timer, 4, 4);
        if (!(fEssentialDeathTime_uValue_str >= timer))
            timer = 0.0f;

        process->itemBeingUsed = ReadForm<TESBoundObject>(apLoadGameBuffer);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->numberItemsActivate, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->deathTime, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->trackedDamage, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->skippedTimeStampForPathing, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->formListNumb, 2, 2);
        AITimer_LoadGame(&process->combatDelayTimer, apLoadGameBuffer);
        process->targetFormList = ReadForm<BGSListForm>(apLoadGameBuffer);

        ReferenceList& head = process->genericLocationsList;
        uint32_t locCount = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
        for (uint32_t i = 0; i < locCount; ++i) {
            TESObjectREFR* reference = ReadForm<TESObjectREFR>(apLoadGameBuffer);
            if (!reference)
                continue;
            if (head.value) {
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ReferenceList), 0, false);
                ReferenceList* prior = storage ? new (storage) ReferenceList(head.value) : 0;
                prior->next = head.next;
                head.next = prior;
                head.value = reference;
            } else {
                head.value = reference;
            }
        }
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->ignoringCombat, 1, 1);
        BGSLoadGameBuffer_LoadFormID(apLoadGameBuffer, &process->currentSpeakingTopicID);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->initializingPosition, 1, 1);
        previousContext.Leave();
    }

    if (!process->middleLow)
        return;
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleLow->hourPackageEvaluated, 4, 4);
    if (!process->middleHigh)
        return;
    MemoryContext middleContext;
    middleContext.Enter(110);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->alphaMult, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->scriptRefractPower, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->useItem, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->beenAttacked, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->lastSeenPosition, 12, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->equippedWeight, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->currentFurnitureMarkerID, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->doneOnce, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->pickPocketed, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->doneClothesChange, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->pursueTimer, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->summonedCreature, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->animActionSuccess, 2, 2);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->reservationSlot, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->aimingTarget, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->packageIdleNumber, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->packageIdleTimer, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->playedBeginIdles, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->playedEndIdles, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->pickPackIdle, 1, 1);
    ReadFormInto<TESIdleForm>(apLoadGameBuffer, process->middleHigh->lastIdlePlayed);
    ReadFormInto<TESIdleForm>(apLoadGameBuffer, process->middleHigh->currentIdle);
    BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(apLoadGameBuffer, &process->middleHigh->commandingActor);
    BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(apLoadGameBuffer, &process->middleHigh->currentFurniture);
    ReadFormInto<TESIdleForm>(apLoadGameBuffer, process->middleHigh->furnitureIdle);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->actorMountPosition, 12, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->furniturePathPoint, 12, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->furnitureAngle, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->furnitureEntryFootstepDeltaTarget, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->furnitureEntryLeftFootFirst, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->queuedInstantInteractionAnimation, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->quickPlacement, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->animGraphEventTimeout, 4, 4);
    const uint32_t deadCount = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
    BSTArray_SetSize_BGSProcedureRange(&process->middleHigh->deadDetectList, deadCount);
    for (uint32_t i = 0; i < deadCount; ++i)
        ReadHandleInto<Actor>(apLoadGameBuffer, process->middleHigh->deadDetectList[i]);
    ActorPackage_LoadGame(&process->middleHigh->runOncePackage, apLoadGameBuffer);
    AIProcess_Set3DUpdateFlag(process, 1);
    ActiveEffectList_Load(&process->middleHigh->activeEffects, apLoadGameBuffer);
    ReadFormInto<MagicItem>(apLoadGameBuffer, process->middleHigh->currentPackageSpell);
    uint32_t equipCount = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
    MiddleHighUtil_LoadQueuedItems(&process->middleHigh->listItemstoEquipUnequip, equipCount, apLoadGameBuffer);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->bleedoutRate, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->bleedoutTimer, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->bleedoutMaxHealth, 4, 4);
    ReadHandleInto<Actor>(apLoadGameBuffer, process->middleHigh->bleedoutAttacker);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->wardState, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->maxWardPower, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->soulTrapped, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->deferredKill, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->doNoDamage, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->preventCombat, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->dyingFromBleedout, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->eating, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->fleeing, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->hostileGuard, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->furnitureAnimationPlayed, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->occupiedFurnitureMarkerID, 4, 4);
    ReadHandleInto<TESObjectREFR>(apLoadGameBuffer, process->middleHigh->occupiedFurniture);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->weaponCullCounter, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->animWeaponCull, 1, 1);
    if (apLoadGameBuffer->GetVersion() >= 0x21) {
        uint8_t archetype;
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &archetype, 1, 1);
        process->middleHigh->archetypeChangeType = archetype;
    }
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->avoidPlayer, 1, 1);
    auto& equipped = process->middleHigh->equippedItems;
    if (EquippedItem* items = equipped.Items()) {
        uint32_t count = equipped.size;
        for (uint32_t i = 0; i < count; ++i) {
            RefObject* data = static_cast<RefObject*>(items[i].data);
            if (data && !_InterlockedDecrement(&data->count)) data->DeleteThis();
            RefObject* instance = static_cast<RefObject*>(items[i].instance);
            if (instance && !_InterlockedDecrement(&instance->count)) delete instance;
        }
        equipped.Deallocate();
        equipped.size = 0;
    }
    uint32_t equippedCount = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
    BSTArray_EquippedItem_BSTArrayHeapAllocator_SetSize(&process->middleHigh->equippedItems, equippedCount);
    for (uint32_t i = 0; i < equippedCount; ++i) {
        EquippedItem& item = process->middleHigh->equippedItems.Items()[i];
        EquippedItem_LoadGame(&item, apLoadGameBuffer);
        if (!item.object) {
            BSTArray_EquippedItem_BSTArrayHeapAllocator_Remove(&process->middleHigh->equippedItems, i, 1);
            --equippedCount;
            --i;
        }
    }
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->rotation, 12, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->rotationSpeed, 12, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->desiredSpeed, 4, 4);
    if (apLoadGameBuffer->GetVersion() >= 0x11)
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->animationSpeed, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->usingPathingFaceTargetWhileTrackingOutOfRange, 1, 1);
    if (apLoadGameBuffer->GetVersion() >= 0xe)
        AITimeStamp_LoadGame(&process->middleHigh->rangeWaypointIdleTimer, apLoadGameBuffer);
    if (process->high) {
        MemoryContext highContext;
        highContext.Enter(109);
        void* savedActor = BGSLoadFormData_GetActor(&apLoadGameBuffer->formContext);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->greetingFlag, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->continuingPackageforPC, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->activateAnim, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->lastDetection, 2, 2);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->packageEvalTimer, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->soundDelay, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->greetingTimer, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->idleTimer, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->detectGreetTimer, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->awarePlayerTimer, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->detectListTimer, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->useItemTimer, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->idleChatterTimer, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->weaponAlertDrawn, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->rightWeaponLastPos, 12, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->leftWeaponLastPos, 12, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->fadeState, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->fadeAlpha, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->breathTimer, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->talkTimer, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->scriptPackageEndTime, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->stop, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->numberGuardsPursuing, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->unequippedArmorToSwim, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->reEquipArmorTimer, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->forceRotate, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->detectionModifier, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->detectionModifierTimer, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->checkDeadTalk, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->lipTime, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->delayTimer, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->distanceMoved, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->turnTime, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->lastTurn, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->lastTurnDir, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->evaluateAcquireTimer, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->voiceTimer, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->lastTurnDir, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->lastTurnDir, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->detectionCounter, 4, 4);
        process->high->detectionCounter %= 12;
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->takeBackTimer, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->processGreetSayTo, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->maxAlpha, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->checkToTalkTimer, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->headTrackTargetTimer, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->prevTailPitchChange, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->plantedExplosive, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->approachingAutoTeleportDoor, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->arrested, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->avoidWaitTimer, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->hiding, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->isDoingSayTo, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->clearTalkToListTimer, 4, 4);
        uint8_t unused;
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &unused, 1, 1);
        bool hadLipSync = false;
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &hadLipSync, 1, 1);
        bool lipQueuedAway = false;
        if (process->high && process->high->lipSynchAnim) {
            uint32_t state = static_cast<LipAnimation*>(process->high->lipSynchAnim)->flags & 0x70000000;
            if (state == 0x10000000 || state == 0x20000000)
                lipQueuedAway = true;
        }
        if (lipQueuedAway || hadLipSync) {
            if (HighProcessData* h = process->high) {
                if (h->lipSynchAnim && h->nonMorphChannelsInstance) {
                    void* old = nullptr;
                    NonMorphFaceManagement_SpeakSound(h, &old, BSSoundHandle());
                    ReleaseAnimation(old);
                }
                h = process->high;
                void* current = h->lipSynchAnim;
                if (current) {
                    h->lipSynchAnim = nullptr;
                    ReleaseAnimation(current);
                }
            }
        }
        uint32_t greetActorID, teleportFadeID, lastTargetID, dialogTargetID;
        uint32_t idleToPlayID, idleTargetID, pathLookAtID, headTrackID;
        ReadHandleInto<TESObjectREFR>(apLoadGameBuffer, process->high->greetActor, greetActorID);
        ReadFormInto<TESObjectREFR>(apLoadGameBuffer, process->high->teleportFadeRef, teleportFadeID);
        ReadHandleInto<TESObjectREFR>(apLoadGameBuffer, process->high->lastTarget, lastTargetID);
        ReadHandleInto<Actor>(apLoadGameBuffer, process->high->dialogTarget, dialogTargetID);
        ReadFormInto<TESIdleForm>(apLoadGameBuffer, process->high->idleToPlay, idleToPlayID);
        ReadHandleInto<TESObjectREFR>(apLoadGameBuffer, process->high->idleTarget, idleTargetID);
        ReadHandleInto<TESObjectREFR>(apLoadGameBuffer, process->high->pathLookAtTarget, pathLookAtID);
        for (uint32_t i = 0; i < 6; ++i) {
            ReadHandleInto<TESObjectREFR>(apLoadGameBuffer, process->high->headTrackingTargets[i], headTrackID);
            BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->headTrackingTargetFlags[i], 1, 1);
        }

        bool hasGreeting = false;
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &hasGreeting, 1, 1);
        if (hasGreeting) {
            process->high->greetTopic = new DialogueItem();
            DialogueItem_LoadGame(process->high->greetTopic, apLoadGameBuffer);
        }
        uint32_t areas = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
        process->high->avoidAreas = nullptr;
        while (areas > 0) {
            void* storage = Allocate(sizeof(AvoidArea));
            AvoidArea* area = storage ? new (storage) AvoidArea() : nullptr;
            PathingStreamLoadGame bounds;
            PathingStreamLoadGame_ctor(&bounds, apLoadGameBuffer);
            BSPathingAvoidNode_Read(area, &bounds);
            BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &area->expiration, 4, 4);
            area->reference = ReadForm<TESObjectREFR>(apLoadGameBuffer);
            PathingStreamLoadGame_dtor(&bounds);
            area->next = process->high->avoidAreas;
            process->high->avoidAreas = area;
            --areas;
        }
        bool hasDetection = false;
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &hasDetection, 1, 1);
        if (hasDetection) {
            if (!process->high->actorsGeneratedDetectionEvent) {
                void* storage = Allocate(sizeof(DetectionEvent));
                DetectionEvent* event = storage ? new (storage) DetectionEvent() : nullptr;
                process->high->actorsGeneratedDetectionEvent = event;
            }
            auto event = process->high->actorsGeneratedDetectionEvent;
            BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &event->level, 4, 4);
            BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &event->position, 12, 4);
            AITimeStamp_LoadGame(&event->time, apLoadGameBuffer);
            event->actor = GetHandle(ReadForm<TESObjectREFR>(apLoadGameBuffer));
        }
        BGSSaveLoadGame_QueueSubBuffer(pSaveLoadGame_2, 1, apLoadGameBuffer, false);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->dualCasting, 1, 1);
        const uint32_t greetings = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
        auto& queue = process->high->queueofGreetingsArray;
        ResizeGreetings(queue, greetings);
        for (uint32_t i = 0; i < greetings; ++i) {
            auto& slot = process->high->queueofGreetingsArray.Items()[i];
            void* greeting = Allocate(0x20);
            if (greeting)
                memset(greeting, 0, 0x20);
            slot = greeting;
            LoadGame_QueuedDialogType(greeting, apLoadGameBuffer);
        }
        uint32_t known = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
        BSTArray_SetSize_AIProcess_High(&process->high->knowledgeArray, known);
        for (uint32_t i = 0; i < known; ++i) {
            auto& entry = process->high->knowledgeArray.Items()[i];
            BGSLoadGameBuffer_LoadFormID(apLoadGameBuffer, &entry.formID);
            void* storage = Allocate(0x58);
            RefObject* knowledge = storage ? ActorKnowledge_ctor(storage) : nullptr;
            auto old = static_cast<RefObject*>(entry.knowledge);
            if (old != knowledge) {
                if (knowledge) _InterlockedIncrement(&knowledge->count);
                entry.knowledge = knowledge;
                if (old && !_InterlockedDecrement(&old->count)) old->DeleteThis();
            }
            ActorKnowledge_LoadGame(entry.knowledge, apLoadGameBuffer);
        }
        auto& knowledge = process->high->knowledgeArray;
        if (knowledge.size > 1) {
            const uint32_t last = knowledge.size - 1;
            if (last > 0) {
                uint32_t left = 0, right = last;
                auto first = knowledge.Items();
                for (;;) {
                    auto items = knowledge.Items();
                    const auto pivot = first->formID;
                    do {
                        if (items[right].formID <= pivot)
                            break;
                        --right;
                    } while (left < right);
                    while (left < right && knowledge.Items()[left].formID <= pivot) ++left;
                    if (left >= right) break;
                    KnowledgeEntry tmp;
                    BSTArrayInternal_SwapElements(&knowledge.Items()[left], &knowledge.Items()[right], &tmp, sizeof(tmp));
                }
                KnowledgeEntry tmp;
                BSTArrayInternal_SwapElements(knowledge.Items(), &knowledge.Items()[right], &tmp, sizeof(tmp));
                char comparator;
                if (right > 0) ArrayQuickSortRecursive_AIProcess_High(&knowledge, &comparator, 0, right - 1);
                if (right < knowledge.size - 1) ArrayQuickSortRecursive_AIProcess_High(&knowledge, &comparator, right + 1, last);
            }
        }
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->voiceState, 4, 4);
        ReadFormInto<TESShout>(apLoadGameBuffer, process->high->currentShout);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->currentShoutVariation, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->voiceTimeElapsed, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->voiceRecoveryTime, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->healthRegenDelay, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->conditionRegenDelay, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->staminaRegenDelay, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->apRegenDelay, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->radsRegenDelay, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->stopShoutAudioManually, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->exclusiveTimer, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->bumped, 4, 4);
        AITimeStamp_LoadGame(&process->high->bumpTimer, apLoadGameBuffer);
        AITimeStamp_LoadGame(&process->high->bumpReactionTimer, apLoadGameBuffer);
        ReadFormInto<TESPackage>(apLoadGameBuffer, process->high->commandPackage);
        ReadHandleInto<TESObjectREFR>(apLoadGameBuffer, process->high->lastExtDoorActivated);
        FixedString attackEvent;
        BSFixedString_ctor_void(&attackEvent);
        BGSLoadGameBuffer_LoadStringA_BSFixedString(apLoadGameBuffer, &attackEvent);
        if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
            atexit_atonexit(&atexit_BSFixedString_QEmptyString_empty);
        }
        if (attackEvent.data != BSFixedString_QEmptyString_empty.data)
            BGSAttackDataMap_FindAttackData(*Actor_GetAttackDataMap(savedActor), &attackEvent, &process->high->attackData);
        bool restoreIdle = true;
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &restoreIdle, 1, 1);
        uint32_t diagK = process->high->idleTarget;
        if (restoreIdle) {
            MiddleHighUtil_ClearAnimationInfo(process->middleHigh);
            BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->pickNewIdle, 1, 1);
            BGSAnimationSystemUtils_LoadActiveDynamicIdlesForActor(owner, apLoadGameBuffer);
            BGSAnimationSystemUtils_LoadUnrecoverableSubgraphsForActor(owner, apLoadGameBuffer);
            if (process->high->idleToPlay) {
                const uint32_t& handleRef = process->high ? process->high->idleTarget : BSUntypedPointerHandle_21_5_hNull;
                const uint32_t handle = handleRef;
                NiPointer<TESObjectREFR> target;
                if (handle) {
                    uint32_t index = handle & 0x1fffff;
                    uint32_t age = handle & 0x3e00000;
                    HandleEntry& slot = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
                    if (slot.object) {
                        target.Assign(static_cast<TESObjectREFR*>(slot.object));
                    }
                    if (!(slot.flags & 0x4000000) || (slot.flags & 0x3e00000) != age ||
                        (uint32_t(target.ptr->count) >> 11) != index) {
                        target.Assign(nullptr);
                    }
                }
                AIProcess_SetupSpecialIdle(process, owner, 0x35, process->high->idleToPlay, true, target.ptr);
                target.Release();
            }
        }
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->speakingDeathLine, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->fistsDrawn, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->freezeGraphLocomotionChannels, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->freezeGraphLocomotionEvents, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->lastGraphAllowRotation, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->lastGraphDriven, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->dyingTimer, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->activateDoor, 1, 1);
        process->high->procedureEvalTimer = 0;
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->inCommandState, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->randomEventID, 4, 4);
        auto& reanimate = process->high->myReanimateData;
        uint32_t reanimID;
        if (diagK != 0) reanimID = 0; else reanimID = 0;
        BGSLoadGameBuffer_LoadFormID(apLoadGameBuffer, &reanimID);
        reanimate.actor = GetHandle(dynamic_cast<Actor*>(TESForm_GetFormByNumericID(reanimID)));
        reanimate.spell = ReadForm<MagicItem>(apLoadGameBuffer);
        AITimer_LoadGame(&process->high->updateDetectionTimer, apLoadGameBuffer);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->startedDialogue, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->stopIdleFailed, 1, 1);
        BGSLoadGameBuffer_LoadFormID(apLoadGameBuffer, &process->high->activateTopicID);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->forceGreeting, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->queuedActivation, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->lightLevel, 4, 4);
        AITimeStamp_LoadGame(&process->high->lightLevelTimeStamp, apLoadGameBuffer);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->startingAggroRadius, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->procedureDoesEquip, 1, 1);
        AITimer_LoadGame(&process->high->gunState.updateTimer, apLoadGameBuffer);
        AITimeStamp_LoadGame(&process->high->gunState.changedTime, apLoadGameBuffer);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->tracerCounter, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->movementOutput.movementSpeed, 4, 4);
        BGSLoadGameBuffer_LoadData_NiPoint3A_u_int(apLoadGameBuffer, &process->high->movementOutput.movementRotation, 16);
        BGSLoadGameBuffer_LoadData_NiPoint3A_u_int(apLoadGameBuffer, &process->high->movementOutput.rotationSpeed, 16);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->movementOutput.velocity, 12, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->movementOutput.angularVelocity, 12, 4);
        ReadFormInto<ActorValueInfo>(apLoadGameBuffer, process->high->lastCrippleValue);
        ReadFormInto<BGSSoundOutput>(apLoadGameBuffer, process->high->outputModel);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->doingCommand, 1, 1);
        void*& retrieveTarget = process->high->retrieveTarget;
        uint32_t retrieveID = 0;
        BGSLoadGameBuffer_LoadFormID(apLoadGameBuffer, &retrieveID);
        retrieveTarget = TESForm_GetFormByNumericID(retrieveID);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->commandType, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->pCapLineFired, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->pCapVoiceFailsafeTimer, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->inWorkShopCommandState, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->tryTalkIdleTimer, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->tryTalk, 2, 2);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->processingForceEquip, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->pCapLinePlaying, 1, 1);
        ReadHandleInto<Actor>(apLoadGameBuffer, process->high->queuedDialogueTarget);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->donotInterruptAnimation, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->dialogueInterruptQueued, 1, 1);
        if (apLoadGameBuffer->GetVersion() >= 3)
            BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->pCapLineFailed, 1, 1);
        if (apLoadGameBuffer->GetVersion() >= 0x30)
            BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->itemEquipQueued, 1, 1);
        BSFixedString_dtor(&attackEvent);
        highContext.Leave();
    }
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->scriptDeferredKill, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->lookAt, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->lookAtLocation, 12, 4);
    middleContext.Leave();
}
}   // namespace ns_AIProcess_LoadGame

// @f4 0x140e438f0
namespace ns_AIProcess_StartNewPackage {
// src: PC_PDB_2019 0x140e438f0

class Actor;
class TESPackage;
class TESObjectREFR;
class TESTopicInfo;
class TESIdleForm;
class AIProcess;

struct SmartPtr {
    TESObjectREFR* ptr;
};

struct MiddleHighProcessData {
    char reserved[0x49d];
    bool bIdleFlag;
};

struct RefCountBlock {
    long count;
    virtual void first();
    virtual void release();
};

class AIProcess {
public:
    void StartNewPackage(Actor* apActor, TESPackage* apPack);

private:
    void* pMiddleLow;              // +0x00
    MiddleHighProcessData* pMiddleHigh; // +0x08
    void* pHigh;                   // +0x10
};

extern "C" {
uint64_t TESObjectREFR_GetHandle(Actor* actor, void* outHandle);
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(uint64_t handle, SmartPtr& outPtr);
void TESObjectREFR_Events_SendPackage(unsigned int value, SmartPtr& ptr, int eventType);
TESTopicInfo* TESPackage_GetOnBeginTopicInfo(TESPackage* pack, Actor* actor);
bool AIProcess_SetupSpecialIdle(AIProcess* process, Actor& actor, int defaultObject, TESIdleForm* idle, bool arg4, void* arg5);
void AIProcess_SetBeginIdlesPlayed(AIProcess* process, bool value);
void AIProcess_CalculateIgnoreCombatState(AIProcess* process, Actor* actor, TESPackage* pack);
bool AIProcess_ProcessGreet_Actor_TESTopic_TESTopicInfo_bool_bool_bool_bool(AIProcess* process, Actor* actor, void* topic, TESTopicInfo* info, bool a, bool b, bool c, bool d);
}

void AIProcess::StartNewPackage(Actor* apActor, TESPackage* apPack)
{
    if (!apPack)
        return;

    unsigned int handleSlot;
    uint64_t handle = TESObjectREFR_GetHandle(apActor, &handleSlot);

    SmartPtr smartPtr;
    smartPtr.ptr = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(handle, smartPtr);

    TESObjectREFR_Events_SendPackage(*(unsigned int*)((char*)apPack + 0x14), smartPtr, 0);

    TESObjectREFR* refr = smartPtr.ptr;
    if (refr) {
        RefCountBlock* block = (RefCountBlock*)((char*)refr + 0x20);
        long oldValue = _InterlockedExchangeAdd(&block->count, -1) - 1;
        if ((oldValue & 0x3ff) == 0)
            block->release();
    }

    bool bHigh = false;
    if (pHigh) {
        bHigh = true;
        TESIdleForm* idle = *(TESIdleForm**)((char*)apPack + 0x78);
        if (idle) {
            AIProcess_SetupSpecialIdle(this, *apActor, 0x35, idle, bHigh, nullptr);
            AIProcess_SetBeginIdlesPlayed(this, bHigh);
        } else {
            pMiddleHigh->bIdleFlag = true;
        }
    }

    TESTopicInfo* info = TESPackage_GetOnBeginTopicInfo(apPack, apActor);
    if (info) {
        void* topic = *(void**)((char*)info + 0x20);
        AIProcess_ProcessGreet_Actor_TESTopic_TESTopicInfo_bool_bool_bool_bool(this, apActor, topic, info, false, true, bHigh, false);
    }

    AIProcess_CalculateIgnoreCombatState(this, apActor, apPack);
}
}   // namespace ns_AIProcess_StartNewPackage

// @f4 0x140e43a10
namespace ns_AIProcess_ChangePackage {
// addr: 0x140e43a10
// src: public symbol name, PC_PDB_2019 0x140e43a10

class Actor;
class TESTopic;
class TESTopicInfo;
class TESIdleForm;
class TESObjectREFR;

struct Handle
{
    Handle() : m_uiHandle(0) {}
    Handle(const Handle& arRhs) : m_uiHandle(arRhs.m_uiHandle) {}
    uint32_t m_uiHandle;
};

class RefObject
{
public:
    virtual void Unk_00();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }

    volatile long m_uiRefCount;
    long m_uiPad;
};

class Form
{
public:
    virtual void Unk_00();

    uint8_t pad_08[0x0c];
    uint32_t formID;
    uint64_t pad_18;
};

struct Handle;
class TESObjectREFR : public Form, public RefObject
{
public:
    Handle TESObjectREFR_GetHandle();
};

class Actor : public TESObjectREFR
{
};

template <class T>
class Pointer;

extern "C" bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const Handle& arHandle,
                              Pointer<TESObjectREFR>& arOut);

template <class T>
class Pointer
{
public:
    Pointer() : m_pObject(0) {}
    template <class H>
    Pointer(const H& h) : m_pObject(0)
    {
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(h, *this);
    }

    T* m_pObject;
};

struct PackageEventAction
{
    TESIdleForm*  pIdle;
    TESTopic*     pTopic;
    TESTopicInfo* pTopicInfo;
};

class Package : public Form
{
public:
    uint8_t pad_20[0x88];
    PackageEventAction OnChange;
};

class TESTopicInfo
{
public:
    uint8_t pad_00[0x20];
    TESTopic* pTopic;
};

extern "C" void TESObjectREFR_Events_SendPackage(unsigned int auiFormID,
                              const Pointer<TESObjectREFR>& arRef,
                              int aeType);
extern "C" TESTopicInfo* TESPackage_GetOnChangeTopicInfo(Package* apPack,
                                                 Actor* apActor);

class Process
{
public:
    void* pMiddleLow;
    void* pMiddleHigh;
    void* pHigh;

    void AIProcess_ChangePackage(Actor* apActor, Package* apPack);
};

extern "C" bool AIProcess_SetupSpecialIdle(Process* apThis, Actor& arActor, int aeObject,
                              TESIdleForm* apIdle, bool abUnk,
                              TESObjectREFR* apTarget);
extern "C" bool AIProcess_ProcessGreet_Actor_TESTopic_TESTopicInfo_bool_bool_bool_bool(Process* apThis, Actor* apActor,
                              TESTopic* apTopic, TESTopicInfo* apInfo,
                              bool abUnk1, bool abUnk2, bool abUnk3, bool abUnk4);

void Process::AIProcess_ChangePackage(Actor* apActor, Package* apPack)
{
    if (!apPack)
        return;

    Pointer<TESObjectREFR> spActor(apActor->TESObjectREFR_GetHandle());
    TESObjectREFR_Events_SendPackage(apPack->formID, spActor, 2);
    if (spActor.m_pObject)
        spActor.m_pObject->DecRefCount();

    bool bHighProcess = false;
    if (pHigh)
    {
        TESIdleForm* pIdle = apPack->OnChange.pIdle;
        bHighProcess = true;
        if (pIdle)
            AIProcess_SetupSpecialIdle(this, *apActor, 0x35, pIdle, true, 0);
    }

    TESTopicInfo* pInfo = TESPackage_GetOnChangeTopicInfo(apPack, apActor);
    if (pInfo)
        AIProcess_ProcessGreet_Actor_TESTopic_TESTopicInfo_bool_bool_bool_bool(this, apActor, pInfo->pTopic, pInfo, false, true, bHighProcess, false);
}
}   // namespace ns_AIProcess_ChangePackage

// @f4 0x140e43eb0
namespace ns_AIProcess_GetSceneHeadTrackTimer {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset494(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[293];
    }
    return 0.0f;
}
}   // namespace ns_AIProcess_GetSceneHeadTrackTimer

// @f4 0x140e43ed0
namespace ns_AIProcess_SetSceneHeadTrackTimer {
void AIProcess_SetSceneHeadTrackTimer(uint64_t arg1, float arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (!(value1 == 0)) {
        *reinterpret_cast<float*>(value1 + 0x494) = arg2;
    }
}
}   // namespace ns_AIProcess_SetSceneHeadTrackTimer

// @f4 0x140e43ef0
namespace ns_AIProcess_GetPCapVoiceFailsafeTimer {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset498(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[294];
    }
    return 0.0f;
}
}   // namespace ns_AIProcess_GetPCapVoiceFailsafeTimer

// @f4 0x140e43f10
namespace ns_AIProcess_SetPCapVoiceFailsafeTimer {
// AIProcess_SetPCapVoiceFailsafeTimer: sets the float at +0x498 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    uint64_t unk400;  // 400
    uint64_t unk408;  // 408
    uint64_t unk410;  // 410
    uint64_t unk418;  // 418
    uint64_t unk420;  // 420
    uint64_t unk428;  // 428
    uint64_t unk430;  // 430
    uint64_t unk438;  // 438
    uint64_t unk440;  // 440
    uint64_t unk448;  // 448
    uint64_t unk450;  // 450
    uint64_t unk458;  // 458
    uint64_t unk460;  // 460
    uint64_t unk468;  // 468
    uint64_t unk470;  // 470
    uint64_t unk478;  // 478
    uint64_t unk480;  // 480
    uint64_t unk488;  // 488
    uint64_t unk490;  // 490
    float    value;  // 498
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner* inner;  // 10

    void AIProcess_SetPCapVoiceFailsafeTimer(float a_value);
};

void Object::AIProcess_SetPCapVoiceFailsafeTimer(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace ns_AIProcess_SetPCapVoiceFailsafeTimer

// @f4 0x140e43f30
namespace ns_AIProcess_GetNumberGuardsArresting {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

int AIProcess_GetNumberGuardsArresting(Obj* self) { return self->m_value ? *(int*)(self->m_value + 0x478) : 0; }
}   // namespace ns_AIProcess_GetNumberGuardsArresting

// @f4 0x140e43f50
namespace ns_AIProcess_ModNumberGuardsArresting {
struct AIProcess_ModNumberGuardsArresting_Data
{
    uint8_t unk000[0x478];
    int32_t total; // 0x478
};

// Reasoned: adds to the total of the optional data at 0x10.
struct AIProcess_ModNumberGuardsArresting_Owner
{
    void AIProcess_ModNumberGuardsArresting(int32_t amount);

    uint8_t             unk00[0x10];
    AIProcess_ModNumberGuardsArresting_Data* data; // 0x10
};

void AIProcess_ModNumberGuardsArresting_Owner::AIProcess_ModNumberGuardsArresting(int32_t amount)
{
    if (data)
        data->total += amount;
}
}   // namespace ns_AIProcess_ModNumberGuardsArresting

// @f4 0x140e43f70
namespace ns_AIProcess_SetNumberGuardsArresting {
// The part's setting at +0x478.  src: reasoned name
struct Part {
    char unknown000[0x478];
    uint32_t setting;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void AIProcess_SetNumberGuardsArresting(uint32_t value);
};

// Sets the part's setting, if there is a part.
void Owner::AIProcess_SetNumberGuardsArresting(uint32_t value)
{
    if (part)
        part->setting = value;
}
}   // namespace ns_AIProcess_SetNumberGuardsArresting

// @f4 0x140e447d0
namespace ns_AIProcess_SetArrested {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void AIProcess_SetArrested(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x581] = v; }
}   // namespace ns_AIProcess_SetArrested

// @f4 0x140e447f0
namespace ns_AIProcess_GetArrested {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset581(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1409]) {
        return true;
    }
    return false;
}
}   // namespace ns_AIProcess_GetArrested

// @f4 0x140e44890
namespace ns_AIProcess_SetBumped {
// The part's setting at +0x2c8.  src: reasoned name
struct Part {
    char unknown000[0x2c8];
    uint32_t setting;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void AIProcess_SetBumped(uint32_t value);
};

// Sets the part's setting, if there is a part.
void Owner::AIProcess_SetBumped(uint32_t value)
{
    if (part)
        part->setting = value;
}
}   // namespace ns_AIProcess_SetBumped

// @f4 0x140e448b0
namespace ns_AIProcess_GetBumped {
struct TargetStruct
{
    uint8_t unk00[0x10];
    void* unk10;
};

struct DataStruct
{
    uint8_t unk00[0x2c8];
    uint32_t unk2c8;
};

extern "C" uint32_t AIProcess_GetBumped(TargetStruct* self)
{
    void* data_ptr = self->unk10;

    if (data_ptr != nullptr)
    {
        DataStruct* data = (DataStruct*)data_ptr;
        return data->unk2c8;
    }
    else
    {
        return 0xffffffff;
    }
}
}   // namespace ns_AIProcess_GetBumped

// @f4 0x140e448d0
namespace ns_AIProcess_FillBumpTimer {
extern float fBumpReactionSmallWaitTimer_uValue_str;
extern float AITimer_fTimer;

struct AIProcess_FillBumpTimer_Target
{
    uint8_t unk00[0x2c4];
    float   value; // 0x2c4
};

// Reasoned: sets the target's value to the base value plus the global offset.
struct AIProcess_FillBumpTimer_Object
{
    void AIProcess_FillBumpTimer();

    uint8_t           unk00[0x10];
    AIProcess_FillBumpTimer_Target*    target; // 0x10
};

void AIProcess_FillBumpTimer_Object::AIProcess_FillBumpTimer()
{
    if (target)
        target->value = AITimer_fTimer + fBumpReactionSmallWaitTimer_uValue_str;
}
}   // namespace ns_AIProcess_FillBumpTimer

// @f4 0x140e44900
namespace ns_AIProcess_ClearBumpTimer {
extern "C" {
    extern float real_ff7fffff;
}

struct AIProcess_ClearBumpTimer_Object {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void AIProcess_ClearBumpTimer(AIProcess_ClearBumpTimer_Object* self) {
    uint64_t rdx_val = self->unk10;

    if (rdx_val != 0) {
        float val = real_ff7fffff;
        uint32_t* target = reinterpret_cast<uint32_t*>(rdx_val);
        target[0x2c4 / 4] = *reinterpret_cast<uint32_t*>(&val);
    }
}
}   // namespace ns_AIProcess_ClearBumpTimer

// @f4 0x140e44ad0
namespace ns_AIProcess_GetFadeState {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

int AIProcess_GetFadeState(Obj* self) { return self->m_value ? *(int*)(self->m_value + 0x220) : 0; }
}   // namespace ns_AIProcess_GetFadeState

// @f4 0x140e44af0
namespace ns_AIProcess_DoesFadeProhibitAction {
// The middle-high AI data.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct MiddleHighProcessData {
    uint8_t pad000[0x220];
    int32_t fadeState;  // src: reasoned
};

// An actor's AI state.  src: modding community (Buffout 4 PDB)
class AIProcess {
public:
    bool DoesFadeProhibitAction();

    uint8_t pad00[0x10];
    MiddleHighProcessData* middleHigh;  // src: modding community
};

// True while the actor is fading (states 3 to 6).  src: modding community (Buffout 4 PDB, name); body src: reasoned
bool AIProcess::DoesFadeProhibitAction()
{
    bool prohibited = false;
    if (middleHigh) {
        switch (middleHigh->fadeState) {
        case 3:
        case 4:
        case 5:
        case 6:
            prohibited = true;
            break;
        }
    }
    return prohibited;
}
}   // namespace ns_AIProcess_DoesFadeProhibitAction

// @f4 0x140e44b20
namespace ns_AIProcess_FadeIn {
extern float real_3f800000;

void AIProcess_FadeIn(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (value1 == 0) {
        return;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x220);
    if ((value2 - 5) <= 1) {
        return;
    }
    const float value3 = real_3f800000;
    *reinterpret_cast<uint32_t*>(value1 + 0x220) = (static_cast<uint8_t>(arg3) != 0) ? 3 : 1;
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    *reinterpret_cast<uint64_t*>(value5 + 0x228) = static_cast<uint64_t>(0);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const float value8 = *reinterpret_cast<const float*>(value7 + 0x224);
    if (value3 > value8) {
        return;
    }
    *reinterpret_cast<uint32_t*>(value7 + 0x224) = 0;
    return;
}
}   // namespace ns_AIProcess_FadeIn

// @f4 0x140e450f0
namespace ns_AIProcess_GetFadeAlpha {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x224.  src: reasoned name
struct Part {
    char unknown000[0x224];
    float value;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    float AIProcess_GetFadeAlpha() const;
};

// The part's value, or the default when there is no part.
float Owner::AIProcess_GetFadeAlpha() const
{
    return part ? part->value : 1.0f;
}
}   // namespace ns_AIProcess_GetFadeAlpha

// @f4 0x140e45120
namespace ns_AIProcess_SkipFadeIn {
struct AIProcess_SkipFadeIn_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t* unk10;
};

extern "C" void AIProcess_SkipFadeIn(AIProcess_SkipFadeIn_Struct* self, void* obj)
{
    uint8_t* p = self->unk10;
    if (p == nullptr) {
        return;
    }
    uint32_t v = *reinterpret_cast<uint32_t*>(p + 0x220);
    v = v - 1;
    if ((v & 0xFFFFFFFD) != 0) {
        return;
    }
    *reinterpret_cast<uint32_t*>(p + 0x224) = 0x3F800000;
    uint8_t* q = self->unk10;
    *reinterpret_cast<uint32_t*>(q + 0x220) = 0;
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef void (*Func)(void*);
    Func f = reinterpret_cast<Func>(vtable[0x7D8 / 8]);
    f(obj);
}
}   // namespace ns_AIProcess_SkipFadeIn

// @f4 0x140e45170
namespace ns_AIProcess_ForceFadeToNormal {
struct State
{
    uint8_t unknown000[0x220];
    uint32_t unknown220;
    uint32_t unknown224;
};

struct Target
{
    uint8_t unknown000[0x10];
    State* state;
};

struct Source
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual void unknown1d8();
    virtual void unknown1e0();
    virtual void unknown1e8();
    virtual void unknown1f0();
    virtual void unknown1f8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void unknown248();
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();
    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual void unknown2e0();
    virtual void unknown2e8();
    virtual void unknown2f0();
    virtual void unknown2f8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3a0();
    virtual void unknown3a8();
    virtual void unknown3b0();
    virtual void unknown3b8();
    virtual void unknown3c0();
    virtual void unknown3c8();
    virtual void unknown3d0();
    virtual void unknown3d8();
    virtual void unknown3e0();
    virtual void unknown3e8();
    virtual void unknown3f0();
    virtual void unknown3f8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual void unknown458();
    virtual void unknown460();
    virtual void unknown468();
    virtual void unknown470();
    virtual void unknown478();
    virtual void unknown480();
    virtual void unknown488();
    virtual void unknown490();
    virtual void unknown498();
    virtual void unknown4a0();
    virtual void unknown4a8();
    virtual void unknown4b0();
    virtual void unknown4b8();
    virtual void unknown4c0();
    virtual void unknown4c8();
    virtual void unknown4d0();
    virtual void unknown4d8();
    virtual void unknown4e0();
    virtual void unknown4e8();
    virtual void unknown4f0();
    virtual void unknown4f8();
    virtual void unknown500();
    virtual void unknown508();
    virtual void unknown510();
    virtual void unknown518();
    virtual void unknown520();
    virtual void unknown528();
    virtual void unknown530();
    virtual void unknown538();
    virtual void unknown540();
    virtual void unknown548();
    virtual void unknown550();
    virtual void unknown558();
    virtual void unknown560();
    virtual void unknown568();
    virtual void unknown570();
    virtual void unknown578();
    virtual void unknown580();
    virtual void unknown588();
    virtual void unknown590();
    virtual void unknown598();
    virtual void unknown5a0();
    virtual void unknown5a8();
    virtual void unknown5b0();
    virtual void unknown5b8();
    virtual void unknown5c0();
    virtual void unknown5c8();
    virtual void unknown5d0();
    virtual void unknown5d8();
    virtual void unknown5e0();
    virtual void unknown5e8();
    virtual void unknown5f0();
    virtual void unknown5f8();
    virtual void unknown600();
    virtual void unknown608();
    virtual void unknown610();
    virtual void unknown618();
    virtual void unknown620();
    virtual void unknown628();
    virtual void unknown630();
    virtual void unknown638();
    virtual void unknown640();
    virtual void unknown648();
    virtual void unknown650();
    virtual void unknown658();
    virtual void unknown660();
    virtual void unknown668();
    virtual void unknown670();
    virtual void unknown678();
    virtual void unknown680();
    virtual void unknown688();
    virtual void unknown690();
    virtual void unknown698();
    virtual void unknown6a0();
    virtual void unknown6a8();
    virtual void unknown6b0();
    virtual void unknown6b8();
    virtual void unknown6c0();
    virtual void unknown6c8();
    virtual void unknown6d0();
    virtual void unknown6d8();
    virtual void unknown6e0();
    virtual void unknown6e8();
    virtual void unknown6f0();
    virtual void unknown6f8();
    virtual void unknown700();
    virtual void unknown708();
    virtual void unknown710();
    virtual void unknown718();
    virtual void unknown720();
    virtual void unknown728();
    virtual void unknown730();
    virtual void unknown738();
    virtual void unknown740();
    virtual void unknown748();
    virtual void unknown750();
    virtual void unknown758();
    virtual void unknown760();
    virtual void unknown768();
    virtual void unknown770();
    virtual void unknown778();
    virtual void unknown780();
    virtual void unknown788();
    virtual void unknown790();
    virtual void unknown798();
    virtual void unknown7a0();
    virtual void unknown7a8();
    virtual void unknown7b0();
    virtual void unknown7b8();
    virtual void unknown7c0();
    virtual void unknown7c8();
    virtual void unknown7d0();
    virtual void unknown7d8();
};

void AIProcess_ForceFadeToNormal(Target* object, Source* source)
{
    if (object->state != NULL)
    {
        object->state->unknown224 = 0x3f800000;
        object->state->unknown220 = 0;
        source->unknown7d8();
    }
}
}   // namespace ns_AIProcess_ForceFadeToNormal

// @f4 0x140e451b0
namespace ns_AIProcess_GetElevatorFadeTimer {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset230(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[140];
    }
    return 0.0f;
}
}   // namespace ns_AIProcess_GetElevatorFadeTimer

// @f4 0x140e451d0
namespace ns_AIProcess_SetElevatorFadeTimer {
// AIProcess_SetElevatorFadeTimer: sets the float at +0x230 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    float    value;  // 230
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner* inner;  // 10

    void AIProcess_SetElevatorFadeTimer(float a_value);
};

void Object::AIProcess_SetElevatorFadeTimer(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace ns_AIProcess_SetElevatorFadeTimer

// @f4 0x140e451f0
namespace ns_AIProcess_SetDefaultHeadTrackTarget {
void SetHeadTrackTargetUtil(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t AIProcess_GetFaceAnimationData(uint64_t, uint64_t);

void AIProcess_SetDefaultHeadTrackTarget(int64_t arg1,uint64_t arg2,uint64_t arg3)
{
  uint64_t value1;

  if (*(int64_t *)(arg1 + 0x10) != 0) {
    value1 = AIProcess_GetFaceAnimationData((uint64_t)(arg1), (uint64_t)(arg2));
    SetHeadTrackTargetUtil((uint64_t)(*(uint64_t *)(arg1 + 0x10)), (uint64_t)(*(uint64_t *)(arg1 + 8)), (uint64_t)(arg2), (uint64_t)(0), (uint64_t)(arg3), (uint64_t)(value1));
  }
  return;
}
}   // namespace ns_AIProcess_SetDefaultHeadTrackTarget

// @f4 0x140e45250
namespace ns_AIProcess_SetActionHeadTrackTarget {
class Actor;
class TESObjectREFR;
class HighProcessData;
class MiddleHighProcessData;

void SetHeadTrackTargetActorsOnly(HighProcessData* apHigh, MiddleHighProcessData* apMiddleHigh, Actor* apActor, uint32_t auiFlag, TESObjectREFR* apRef, BSFaceGenAnimationData* apFaceData);

class AIProcess
{
public:
    BSFaceGenAnimationData* GetFaceAnimationData(Actor& akActor);
    void SetActionHeadTrackTarget(Actor* apForActor, TESObjectREFR* apRef);

    void* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
};

// src: PC_PDB_2019 0x140e45250
void AIProcess::SetActionHeadTrackTarget(Actor* apForActor, TESObjectREFR* apRef)
{
    if (pHigh)
    {
        BSFaceGenAnimationData* pFaceData = GetFaceAnimationData(*apForActor);
        SetHeadTrackTargetActorsOnly(pHigh, pMiddleHigh, apForActor, 1, apRef, pFaceData);
    }
}
}   // namespace ns_AIProcess_SetActionHeadTrackTarget

// @f4 0x140e452b0
namespace ns_AIProcess_SetScriptHeadTrackTarget {
uint64_t AIProcess_ClearAllHeadTrackTargets();
uint64_t AIProcess_GetFaceAnimationData(uint64_t, uint64_t);
uint64_t SetHeadTrackTargetUtil(uint64_t, uint64_t, uint64_t, uint32_t, uint64_t, uint64_t);

void AIProcess_SetScriptHeadTrackTarget(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (value1 == 0) {
        return;
    }
    if (arg2 == arg3) {
        return;
    }
    AIProcess_ClearAllHeadTrackTargets();
    const uint64_t callResult2 = AIProcess_GetFaceAnimationData(arg1, arg2);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    SetHeadTrackTargetUtil(value5, value4, arg2, 4, arg3, callResult2);
    return;
}
}   // namespace ns_AIProcess_SetScriptHeadTrackTarget

// @f4 0x140e45320
namespace ns_AIProcess_SetCombatHeadTrackTarget {
struct Target;

struct Owner
{
    void AIProcess_SetCombatHeadTrackTarget(void* a, void* b);

    char pad00[8];
    void* first;                // 0x08
    Target* target;   // 0x10
};

void* AIProcess_GetFaceAnimationData(Owner* owner, void* a);
void SetHeadTrackTargetUtil(Target* target, void* first, void* a, uint32_t mode, void* b, void* extra);

void Owner::AIProcess_SetCombatHeadTrackTarget(void* a, void* b)
{
    if (target)
    {
        void* extra = AIProcess_GetFaceAnimationData(this, a);
        SetHeadTrackTargetUtil(target, first, a, 2, b, extra);
    }
}
}   // namespace ns_AIProcess_SetCombatHeadTrackTarget

// @f4 0x140e45380
namespace ns_AIProcess_SetDialogHeadTrackTarget {
struct AIProcess;

struct AIProcess
{
    void SetDialogHeadTrackTarget(void*, void*);

    uint8_t unknown000[0x8];
    uint64_t unknown008;
    int64_t unknown010;
};

void SetHeadTrackTargetUtil(uint64_t, uint64_t, void*, int, void*, void*);
void* AIProcess_GetFaceAnimationData(AIProcess*, void*);  // AIProcess::GetFaceAnimationData (src: PDB 1.10.155)

// src: PDB 1.10.155 (function name, parameter names, class names)
void AIProcess::SetDialogHeadTrackTarget(void* forActor, void* ref)
{
    void* object;

    if (this->unknown010 != 0)
    {
        object = AIProcess_GetFaceAnimationData(this, forActor);
        SetHeadTrackTargetUtil((uint64_t)this->unknown010, this->unknown008, forActor, 3, ref, object);
    }
}
}   // namespace ns_AIProcess_SetDialogHeadTrackTarget

// @f4 0x140e453e0
namespace ns_AIProcess_SetProcedureHeadTrackTarget {
struct AIProcess;

struct AIProcess
{
    void SetProcedureHeadTrackTarget(void*, void*);

    uint8_t unknown000[0x8];
    uint64_t unknown008;
    int64_t unknown010;
};

void SetHeadTrackTargetUtil(uint64_t, uint64_t, void*, int, void*, void*);
void* AIProcess_GetFaceAnimationData(AIProcess*, void*);  // AIProcess::GetFaceAnimationData (src: PDB 1.10.155)

// src: PDB 1.10.155 (function name, parameter names, class names)
void AIProcess::SetProcedureHeadTrackTarget(void* forActor, void* ref)
{
    void* object;

    if (this->unknown010 != 0)
    {
        object = AIProcess_GetFaceAnimationData(this, forActor);
        SetHeadTrackTargetUtil((uint64_t)this->unknown010, this->unknown008, forActor, 5, ref, object);
    }
}
}   // namespace ns_AIProcess_SetProcedureHeadTrackTarget

// @f4 0x140e45440
namespace ns_AIProcess_ClearDefaultHeadTrackTarget {
extern "C" void* AIProcess_GetFaceAnimationData(void* self);
extern "C" void OnNewHeadTrackTarget_AIProcess_High(void* a, void* b, void* c, void* d);
extern "C" uint32_t BSUntypedPointerHandle_21_5_hNull;

struct Cls {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
};

extern "C" void AIProcess_ClearDefaultHeadTrackTarget(Cls* self, void* arg)
{
    if (self->unk10 != nullptr) {
        void* rax = AIProcess_GetFaceAnimationData(self);
        uint32_t r8d = BSUntypedPointerHandle_21_5_hNull;
        uint8_t* rcx = static_cast<uint8_t*>(self->unk10);
        void* rdx = self->unk08;
        *reinterpret_cast<uint32_t*>(rcx + 0x234) = r8d;
        rcx[0x24c] = 0;
        OnNewHeadTrackTarget_AIProcess_High(rcx, rdx, arg, rax);
    }
}
}   // namespace ns_AIProcess_ClearDefaultHeadTrackTarget

// @f4 0x140e454a0
namespace ns_AIProcess_ClearActionHeadTrackTarget {
struct AIProcess;

struct AIProcess
{
    void ClearActionHeadTrackTarget(void*, bool);

    uint8_t unknown000[0x8];
    uint64_t unknown008;
    int64_t unknown010;
};

void ClearHeadTrackTarget_OptionalDefaultHold_AIProcess_High(uint64_t, uint64_t, void*, int, bool, void*);
void* AIProcess_GetFaceAnimationData(AIProcess*, void*);  // AIProcess::GetFaceAnimationData (src: PDB 1.10.155)

// src: PDB 1.10.155 (function name, parameter names, class names)
void AIProcess::ClearActionHeadTrackTarget(void* forActor, bool holdDefault)
{
    void* object;

    if (this->unknown010 != 0)
    {
        object = AIProcess_GetFaceAnimationData(this, forActor);
        ClearHeadTrackTarget_OptionalDefaultHold_AIProcess_High((uint64_t)this->unknown010, this->unknown008, forActor, 1, holdDefault, object);
    }
}
}   // namespace ns_AIProcess_ClearActionHeadTrackTarget

// @f4 0x140e45500
namespace ns_AIProcess_ClearScriptHeadTrackTarget {
uint64_t AIProcess_GetFaceAnimationData();
uint64_t OnNewHeadTrackTarget_AIProcess_High(uint64_t, uint64_t, uint64_t, uint64_t);

extern uint32_t BSUntypedPointerHandle_21_5_hNull;

void AIProcess_ClearScriptHeadTrackTarget(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (value1 == 0) {
        return;
    }
    const uint64_t callResult1 = AIProcess_GetFaceAnimationData();
    const uint32_t value3 = BSUntypedPointerHandle_21_5_hNull;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    *reinterpret_cast<uint32_t*>(value4 + 0x244) = value3;
    *reinterpret_cast<uint8_t*>(value4 + 0x250) = 0;
    OnNewHeadTrackTarget_AIProcess_High(value4, value5, arg2, callResult1);
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    *reinterpret_cast<uint32_t*>(value9 + 0x254) = 0;
    if (arg2 == 0) {
        return;
    }
    *reinterpret_cast<uint32_t*>(arg2 + 0x2d4) = 0;
    return;
}
}   // namespace ns_AIProcess_ClearScriptHeadTrackTarget

// @f4 0x140e45570
namespace ns_AIProcess_ClearCombatHeadTrackTarget {
uint64_t AIProcess_GetFaceAnimationData();
uint64_t OnNewHeadTrackTarget_AIProcess_High(uint64_t, uint64_t, uint64_t, uint64_t);

extern uint32_t BSUntypedPointerHandle_21_5_hNull;

void AIProcess_ClearCombatHeadTrackTarget(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (value1 == 0) {
        return;
    }
    const uint64_t callResult1 = AIProcess_GetFaceAnimationData();
    const uint32_t value3 = BSUntypedPointerHandle_21_5_hNull;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    *reinterpret_cast<uint32_t*>(value4 + 0x23c) = value3;
    *reinterpret_cast<uint8_t*>(value4 + 0x24e) = 0;
    OnNewHeadTrackTarget_AIProcess_High(value4, value5, arg2, callResult1);
    return;
}
}   // namespace ns_AIProcess_ClearCombatHeadTrackTarget

// @f4 0x140e455d0
namespace ns_AIProcess_ClearDialogHeadTrackTarget {
 // src: PDB 1.10.155

struct HighProcessData { // src: PDB 1.10.155
    char pad[0x254];
    float fHeadTrackTargetTimer; // src: PDB 1.10.155
};

struct MiddleHighProcessData {}; // src: PDB 1.10.155

struct AIProcess { // src: PDB 1.10.155
    char pad[8];
    MiddleHighProcessData *pMiddleHigh; // src: PDB 1.10.155
    HighProcessData *pHigh; // src: PDB 1.10.155
};

// src: PDB 1.10.155

// Declarations
extern BSFaceGenAnimationData *AIProcess_GetFaceAnimationData(AIProcess *thisptr, Actor *apForActor); // src: PDB 1.10.155
extern void ClearHeadTrackTarget_OptionalDefaultHold_AIProcess_High(HighProcessData *pHigh, MiddleHighProcessData *pMiddleHigh, Actor *apForActor, unsigned int type, bool abHoldDefault, BSFaceGenAnimationData *apFaceAnimData); // src: PDB 1.10.155
extern float fAIHoldDefaultHeadTrackTimer_uValue_str;

void AIProcess_ClearDialogHeadTrackTarget(AIProcess *thisptr, Actor *apForActor, bool abHoldDefault) // AIProcess::ClearDialogHeadTrackTarget // src: PDB 1.10.155
{
    if (thisptr->pHigh != nullptr) {
        BSFaceGenAnimationData *apFaceAnimData = AIProcess_GetFaceAnimationData(thisptr, apForActor);
        ClearHeadTrackTarget_OptionalDefaultHold_AIProcess_High(thisptr->pHigh, thisptr->pMiddleHigh, apForActor, 3, abHoldDefault, apFaceAnimData);
        if (abHoldDefault) {
            HighProcessData *pHigh = thisptr->pHigh;
            if (pHigh != nullptr) {
                pHigh->fHeadTrackTargetTimer = fAIHoldDefaultHeadTrackTimer_uValue_str;
            }
        }
    }
}
}   // namespace ns_AIProcess_ClearDialogHeadTrackTarget

// @f4 0x140e45650
namespace ns_AIProcess_ClearProcedureHeadTrackTarget {
extern "C" void* AIProcess_GetFaceAnimationData(void* self);
extern "C" void ClearHeadTrackTarget_OptionalDefaultHold_AIProcess_High(void* a, void* b, void* c, uint32_t d, uint8_t e, void* f);
extern "C" uint32_t BSUntypedPointerHandle_21_5_hNull;
extern "C" float fAIHoldDefaultHeadTrackTimer_uValue_str;

struct Cls {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
};

extern "C" void AIProcess_ClearProcedureHeadTrackTarget(Cls* self, void* arg2, uint8_t arg3)
{
    if (self->unk10 != nullptr) {
        void* rax = AIProcess_GetFaceAnimationData(self);
        ClearHeadTrackTarget_OptionalDefaultHold_AIProcess_High(self->unk10, self->unk08, arg2, 5, arg3, rax);
        if (arg3 != 0) {
            void* p = self->unk10;
            uint32_t* rcx;
            if (p != nullptr) {
                rcx = reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 0x234);
            } else {
                rcx = &BSUntypedPointerHandle_21_5_hNull;
            }
            if (*rcx != 0 && p != nullptr) {
                *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(p) + 0x254) = fAIHoldDefaultHeadTrackTimer_uValue_str;
            }
        }
    }
}
}   // namespace ns_AIProcess_ClearProcedureHeadTrackTarget

// @f4 0x140e456f0
namespace ns_AIProcess_ResetEyeTracking {
extern uint32_t EyeTrackingService_uiInvalidEyeHandleC;

struct Target
{
	char pad[0x26c];
	uint32_t id;    // 0x26c
};

struct Owner
{
	char pad[0x10];
	Target* target;   // 0x10
	void AIProcess_ResetEyeTracking(void* arg);
};

void EyeTrackingService_RemoveEyeTarget(uint32_t* id, uint32_t value);
void* AIProcess_GetFaceAnimationData(Owner* self, void* arg);
void SetupEyeTrackingTarget_HighProcessData_Actor_NiAVObject_BSFaceGenAnimationData(Target* target, void* arg, void* b, void* c);

void Owner::AIProcess_ResetEyeTracking(void* arg)
{
	if (target) {
		uint32_t* id = &target->id;
		if (*id != EyeTrackingService_uiInvalidEyeHandleC)
			EyeTrackingService_RemoveEyeTarget(id, 0);
		void* result = AIProcess_GetFaceAnimationData(this, arg);
		SetupEyeTrackingTarget_HighProcessData_Actor_NiAVObject_BSFaceGenAnimationData(target, arg, 0, result);
	}
}
}   // namespace ns_AIProcess_ResetEyeTracking

// @f4 0x140e45750
namespace ns_AIProcess_SetHeadTrackOffsetTimer {
// AIProcess_SetHeadTrackOffsetTimer: sets the float at +0x268 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    float    value;  // 268
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner* inner;  // 10

    void AIProcess_SetHeadTrackOffsetTimer(float a_value);
};

void Object::AIProcess_SetHeadTrackOffsetTimer(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace ns_AIProcess_SetHeadTrackOffsetTimer

// @f4 0x140e45770
namespace ns_AIProcess_ModDetectionModifierTimer {
extern float appTimer_fDelta;

void AIProcess_ModDetectionModifierTimer(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (!(value1 == 0)) {
        const float value2 = *reinterpret_cast<const float*>(value1 + 0x48c);
        const float value3 = appTimer_fDelta;
        *reinterpret_cast<float*>(value1 + 0x48c) = (value2 - value3);
    }
}
}   // namespace ns_AIProcess_ModDetectionModifierTimer

// @f4 0x140e457a0
namespace ns_AIProcess_GetDetectionModifierTimer {
struct HighProcessData
{
    char pad0[0x48c];
    float fDetectionModifierTimer; // 0x48c  // src: PDB 1.10.155
};

struct AIProcess
{
    void* pMiddleLow;       // 0x0   // src: PDB 1.10.155
    void* pMiddleHigh;      // 0x8   // src: PDB 1.10.155
    HighProcessData* pHigh; // 0x10  // src: PDB 1.10.155

    float GetDetectionModifierTimer(); // src: PDB 1.10.155
};

float AIProcess::GetDetectionModifierTimer() // src: PDB 1.10.155
{
    HighProcessData* pHigh = this->pHigh;
    if (pHigh != nullptr)
        return pHigh->fDetectionModifierTimer;
    return 0.0f;
}
}   // namespace ns_AIProcess_GetDetectionModifierTimer

// @f4 0x140e45b70
namespace ns_AIProcess_RemoveHeadTrackTarget {
class Actor;
class HandleManager;
class TESObjectREFR;
struct MiddleLowProcessData;

class BSHandleRefObject {
public:
    void* vtable;
    uint32_t refCount;
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t value;
};

template <class T, class Handle>
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& rhs) : handle(rhs.handle) {}
    Handle handle;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;

extern "C" ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static ObjectRefHandle CreateHandle(T* object);
};

class TESObjectREFR {
public:
    ObjectRefHandle GetHandle()
    {
        if (this && !(handleRefObject.refCount & 0x3ff))
            return BSUntypedPointerHandle_21_5_hNull;
        return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(this);
    }

    unsigned char baseData[0x20];
    BSHandleRefObject handleRefObject;
};

struct MiddleHighProcessData {
    unsigned char processData[0x234];
    ObjectRefHandle headTrackTargets[6];
    bool headTrackTargetSet[6];
};

extern "C" void OnNewHeadTrackTarget_AIProcess_High(MiddleHighProcessData* middleHigh, MiddleLowProcessData* middleLow, Actor* actor,
                             BSFaceGenAnimationData* faceAnimationData);

class AIProcess {
public:
    void RemoveHeadTrackTarget(Actor* actor, TESObjectREFR* target);
    BSFaceGenAnimationData* GetFaceAnimationData(Actor& actor);

private:
    void* processData;
    MiddleLowProcessData* middleLow;
    MiddleHighProcessData* middleHigh;
};

// src: symbol map
void AIProcess::RemoveHeadTrackTarget(Actor* actor, TESObjectREFR* target)
{
    if (middleHigh) {
        const uint32_t targetHandle = target->GetHandle().handle.value;
        for (int i = 0; i < 6; ++i) {
            if (middleHigh->headTrackTargets[i].handle.value == targetHandle) {
                middleHigh->headTrackTargets[i] = BSUntypedPointerHandle_21_5_hNull;
                middleHigh->headTrackTargetSet[i] = false;
            }
        }
        OnNewHeadTrackTarget_AIProcess_High(middleHigh, middleLow, actor, GetFaceAnimationData(*actor));
    }
}
}   // namespace ns_AIProcess_RemoveHeadTrackTarget

// @f4 0x140e45cc0
namespace ns_AIProcess_CanSetDefaultHeadTrackTarget {
// State block: per-slot flags (slot 0 unused) and a signed level.
struct SlotState
{
    char pad00[0x24c];
    bool slotFlags[8];
    float level;
};

struct SlotOwner
{
    char pad00[0x10];
    SlotState* state;
};

// True when no slot from 1 to 5 is flagged and the level is negative.
bool AIProcess_CanSetDefaultHeadTrackTarget(SlotOwner* owner)
{
    SlotState* state = owner->state;
    if (state == NULL)
        return false;
    bool flagged = false;
    for (uint32_t slot = 5; slot != 0 && !flagged; --slot)
        flagged = state->slotFlags[slot];
    if (!flagged && state->level < 0.0f)
        return true;
    return false;
}
}   // namespace ns_AIProcess_CanSetDefaultHeadTrackTarget

// @f4 0x140e45d00
namespace ns_AIProcess_CanSetActionHeadTrackTarget {
template <class T>
inline const T& FieldAt(const void* object, size_t offset)
{
    return *reinterpret_cast<const T*>(static_cast<const char*>(object) + offset);
}

struct MiddleLowProcessData;
struct MiddleHighProcessData;

struct HighProcessData
{
    typedef bool TargetFlags[6];
    const TargetFlags& HeadTrackTargetsActive() const { return FieldAt<TargetFlags>(this, 0x24c); }
    bool HasHeadTrackTarget(int type) const { return HeadTrackTargetsActive()[type]; }
};

class AIProcess
{
public:
    enum HEAD_TRACK_TYPE { kDefault, kAction, kCombat, kDialog, kScript, kProcedure };
    bool CanSetActionHeadTrackTarget() const;
private:
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
};

// src: PC_PDB_2019 0x140e45d00
bool AIProcess::CanSetActionHeadTrackTarget() const
{
    bool canSet = false;
    if (pHigh) {
        bool active = false;
        for (int type = kProcedure; type >= kAction && !active; --type)
            active = pHigh->HasHeadTrackTarget(type);
        canSet = !active;
    }
    return canSet;
}
}   // namespace ns_AIProcess_CanSetActionHeadTrackTarget

// @f4 0x140e45d40
namespace ns_AIProcess_CanSetCombatHeadTrackTarget {
struct TargetStruct
{
    uint8_t unk00[0x10];
    void* ptr;
};

struct DataStruct
{
    uint8_t unk00[0x24f];
    uint8_t flag;
};

extern "C" bool AIProcess_CanSetCombatHeadTrackTarget(TargetStruct* self)
{
    DataStruct* data = (DataStruct*)self->ptr;
    if (data != nullptr)
    {
        if (data->flag == 0)
        {
            return true;
        }
    }

    return false;
}
}   // namespace ns_AIProcess_CanSetCombatHeadTrackTarget

// @f4 0x140e45d60
namespace ns_AIProcess_GetCurrentHeadTrackTarget_void {
extern unsigned int BSUntypedPointerHandle_21_5_hNull;

class TESObjectREFR;

template <unsigned int FreeListBits, unsigned int AgeShift>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : handle(BSUntypedPointerHandle_21_5_hNull) {}
    bool operator==(const BSUntypedPointerHandle& other) const { return handle == other.handle; }

private:
    unsigned int handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle {
public:
    bool operator==(const BSPointerHandle& other) const { return handle == other.handle; }

private:
    Handle handle;
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;
class MiddleLowProcessData;
class MiddleHighProcessData;

class HighProcessData {
public:
    struct HeadTrackingData {
        ObjectRefHandle headTrackingTargets[6];
        bool headTrackingTargetFlags[6];
    };

    const HeadTrackingData& GetHeadTrackingData() const
    {
        return *reinterpret_cast<const HeadTrackingData*>(reinterpret_cast<const char*>(this) + 0x234);
    }
};

class AIProcess {
public:
    ObjectRefHandle GetCurrentHeadTrackTarget() const;

private:
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
};

// src: PC_PDB_2019 0x140e45d60
ObjectRefHandle AIProcess::GetCurrentHeadTrackTarget() const
{
    const HighProcessData* high = pHigh;
    const ObjectRefHandle nullHandle;
    ObjectRefHandle target = nullHandle;
    if (high) {
        const HighProcessData::HeadTrackingData& tracking = high->GetHeadTrackingData();
        const ObjectRefHandle* entry = tracking.headTrackingTargets + 6;
        for (int i = 5; i >= 0 && target == nullHandle; --i, --entry) {
            if (tracking.headTrackingTargetFlags[i])
                target = entry[-1];
        }
    }
    return target;
}
}   // namespace ns_AIProcess_GetCurrentHeadTrackTarget_void

// @f4 0x140e45db0
namespace ns_AIProcess_GetCurrentHeadTrackTarget_AIProcess_HEAD_TRACK_TYPE {
class TESObjectREFR;
template<int IndexBits, int AgeBits> class BSUntypedPointerHandle {
public:
    unsigned int value;
};
template<class T, class Handle> class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) { this->value = other.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectHandle;
class MiddleLowProcessData;
class MiddleHighProcessData;
class HighProcessData;
extern ObjectHandle BSUntypedPointerHandle_21_5_hNull;
class AIProcess {
public:
    enum HEAD_TRACK_TYPE { HEAD_TRACK_DEFAULT };
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
    ObjectHandle GetCurrentHeadTrackTarget(HEAD_TRACK_TYPE aType) const;
};
// src: PC_PDB_2019 0x140e45db0
ObjectHandle AIProcess::GetCurrentHeadTrackTarget(HEAD_TRACK_TYPE aType) const
{
    const ObjectHandle& selected = pHigh ? reinterpret_cast<ObjectHandle*>(pHigh)[static_cast<long long>(aType) + 141] : BSUntypedPointerHandle_21_5_hNull;
    return selected;
}
}   // namespace ns_AIProcess_GetCurrentHeadTrackTarget_AIProcess_HEAD_TRACK_TYPE

// @f4 0x140e45df0
namespace ns_AIProcess_GetCurrentHeadTrackType {
struct Data {
	char pad[0x24d];
	uint8_t flags[5];
};

struct Owner {
	char pad[0x10];
	Data* data;

	int AIProcess_GetCurrentHeadTrackType();
};

int Owner::AIProcess_GetCurrentHeadTrackType()
{
	int result = 0;
	if (data) {
		for (int i = 5; i > 0; --i) {
			if (data->flags[i - 1]) {
				result = i;
				break;
			}
		}
	}
	return result;
}
}   // namespace ns_AIProcess_GetCurrentHeadTrackType

// @f4 0x140e45e30
namespace ns_AIProcess_GetCurrentHeadTrackTypeString {
struct ProcessData {
    uint8_t unk000[0x24c];
    uint8_t priorities[6];
};

struct ProcessHolder {
    const char* AIProcess_GetCurrentHeadTrackTypeString() const;

    uint8_t unk00[0x10];
    ProcessData* process;
};

// The name of the highest active priority level.
const char* ProcessHolder::AIProcess_GetCurrentHeadTrackTypeString() const {
    int32_t level = 0;
    if (process) {
        for (int32_t i = 5; i > 0; --i) {
            if (process->priorities[i]) {
                level = i;
                break;
            }
        }
    }
    switch (level) {
    case 0:
        return "DEFAULT";
    case 1:
        return "ACTION";
    case 2:
        return "COMBAT";
    case 3:
        return "DIALOG";
    case 4:
        return "SCRIPT";
    default:
        return "NONE";
    }
}
}   // namespace ns_AIProcess_GetCurrentHeadTrackTypeString

// @f4 0x140e45ec0
namespace ns_AIProcess_GetForceRotate {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset589(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1417]) {
        return true;
    }
    return false;
}
}   // namespace ns_AIProcess_GetForceRotate

// @f4 0x140e45ee0
namespace ns_AIProcess_GetLastHeadTrackTarget {
// name: ref handle with null-handle default

extern uint32_t BSUntypedPointerHandle_21_5_hNull;

// src: reasoned name (reads a 32-bit value from a member at +0x270 of the object at +0x10, or a global default, into an out-parameter)
uint32_t* AIProcess_GetHighRefHandle(void* self, uint32_t* out)
{
    void* owner = *(void**)((char*)self + 0x10);
    uint32_t* source;
    if (owner) {
        source = (uint32_t*)((char*)owner + 0x270);
    } else {
        source = &BSUntypedPointerHandle_21_5_hNull;
    }
    *out = *source;
    return out;
}
}   // namespace ns_AIProcess_GetLastHeadTrackTarget

// @f4 0x140e45f10
namespace ns_AIProcess_GetDeathForce {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x354.  src: reasoned name
struct Part {
    char unknown000[0x354];
    float value;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    float AIProcess_GetDeathForce() const;
};

// The part's value, or the default when there is no part.
float Owner::AIProcess_GetDeathForce() const
{
    return part ? part->value : 1.0f;
}
}   // namespace ns_AIProcess_GetDeathForce

// @f4 0x140e45f40
namespace ns_AIProcess_SetDeathForce {
// AIProcess_SetDeathForce: sets the float at +0x354 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint32_t unk350;  // 350
    float    value;  // 354
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner* inner;  // 10

    void AIProcess_SetDeathForce(float a_value);
};

void Object::AIProcess_SetDeathForce(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace ns_AIProcess_SetDeathForce

// @f4 0x140e45f60
namespace ns_AIProcess_ClearDeathForce {
extern "C" {
    extern float fDeathForceCleared_uValue_str;
}

struct AIProcess_ClearDeathForce_Object {
    uint8_t unk00[0x10];
    void* ptr;
};

extern "C" void AIProcess_ClearDeathForce(AIProcess_ClearDeathForce_Object* self) {
    void* target = self->ptr;

    if (target != nullptr) {
        float val = fDeathForceCleared_uValue_str;
        *reinterpret_cast<float*>(static_cast<uint8_t*>(target) + 0x354) = val;
    }
}
}   // namespace ns_AIProcess_ClearDeathForce

// @f4 0x140e45f90
namespace ns_AIProcess_GetDeathForceDirection {
// src: reasoned name
struct Member {
    char unknown000[1];
};
extern Member NiPoint3_ZERO_2;

// The part's member at +0x348.  src: reasoned name
struct Part {
    char unknown000[0x348];
    Member member;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    Member* AIProcess_GetDeathForceDirection() const;
};

// The part's member, or the default when there is no part.
Member* Owner::AIProcess_GetDeathForceDirection() const
{
    return part ? &part->member : &NiPoint3_ZERO_2;
}
}   // namespace ns_AIProcess_GetDeathForceDirection

// @f4 0x140e45fb0
namespace ns_AIProcess_SetDeathForceDirection {
extern "C" void NiPoint3_Unitize(void* self);

struct Vec3 {
    uint32_t x;
    uint32_t y;
    uint32_t z;
};

struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t* unk10;
};

extern "C" void AIProcess_SetDeathForceDirection(Obj* self, Vec3* value)
{
    uint8_t* target = self->unk10;
    if (target != nullptr) {
        *reinterpret_cast<uint32_t*>(target + 0x348) = value->x;
        *reinterpret_cast<uint32_t*>(target + 0x34C) = value->y;
        *reinterpret_cast<uint32_t*>(target + 0x350) = value->z;
        NiPoint3_Unitize(self->unk10 + 0x348);
    }
}
}   // namespace ns_AIProcess_SetDeathForceDirection

// @f4 0x140e45ff0
namespace ns_AIProcess_GetAllowDeathForce {
struct ContainerStruct
{
    uint8_t unk00[0x10];
    void* unk10;
};

struct DataStruct
{
    uint8_t unk00[0x580];
    uint8_t unk580;
};

extern "C" uint8_t AIProcess_GetAllowDeathForce(ContainerStruct* self)
{
    void* data_ptr = self->unk10;

    if (data_ptr != nullptr)
    {
        DataStruct* data = (DataStruct*)data_ptr;
        return data->unk580;
    }

    return 1;
}
}   // namespace ns_AIProcess_GetAllowDeathForce

// @f4 0x140e46010
namespace ns_AIProcess_SetAllowDeathForce {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void AIProcess_SetAllowDeathForce(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x580] = v; }
}   // namespace ns_AIProcess_SetAllowDeathForce

// @f4 0x140e46030
namespace ns_AIProcess_GetCurrentProcessIdle {
// The part's value at +0x410.  src: reasoned name
struct Part {
    char unknown000[0x410];
    void* value;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void* AIProcess_GetCurrentProcessIdle() const;
};

// The part's value, or null when there is no part.
void* Owner::AIProcess_GetCurrentProcessIdle() const
{
    return part ? part->value : 0;
}
}   // namespace ns_AIProcess_GetCurrentProcessIdle

// @f4 0x140e46050
namespace ns_AIProcess_SetCurrentProcessIdle {
struct HandlerTarget
{
    char pad000[0x410];
    void* handler;
};

struct HandlerOwner
{
    char pad00[0x10];
    HandlerTarget* target;
};

// src: reasoned name (stores the handler on the target when one is attached)
void SetTargetHandler(HandlerOwner* owner, void* handler)
{
    if (owner->target)
        owner->target->handler = handler;
}
}   // namespace ns_AIProcess_SetCurrentProcessIdle

// @f4 0x140e46070
namespace ns_AIProcess_GetCurrentProcessIdleTarget {
// A 32-bit handle with a copy constructor.
struct Handle {
    uint32_t value;

    Handle(const Handle& other) : value(other.value) {}
};

extern const Handle BSUntypedPointerHandle_21_5_hNull;  // the empty handle

struct Owner {
    uint64_t unk00;
    uint64_t unk08;
    char* linked;

    Handle AIProcess_GetCurrentProcessIdleTarget() const;
};

// AIProcess_GetCurrentProcessIdleTarget: the handle at +0x428 of the linked object, or the empty handle when nothing is linked.  src: reasoned name (placeholder kept)
Handle Owner::AIProcess_GetCurrentProcessIdleTarget() const
{
    const Handle* source = linked ? (const Handle*)(linked + 0x428) : &BSUntypedPointerHandle_21_5_hNull;
    return *source;
}
}   // namespace ns_AIProcess_GetCurrentProcessIdleTarget

// @f4 0x140e460a0
namespace ns_AIProcess_SetCurrentProcessIdleTarget {
struct AIProcess_SetCurrentProcessIdleTarget_Target
{
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
    uint64_t unk18;
};

extern "C" void AIProcess_SetCurrentProcessIdleTarget(AIProcess_SetCurrentProcessIdleTarget_Target* self, uint32_t* val_rdx)
{
    void* r8_val = self->unk10;
    if (r8_val != nullptr)
    {
        uint32_t rdx_val = *val_rdx;
        int32_t* target = (int32_t*)r8_val;
        target[0x428 / 4] = rdx_val;
    }
}
}   // namespace ns_AIProcess_SetCurrentProcessIdleTarget

// @f4 0x140e460c0
namespace ns_AIProcess_GetActorLightLevel {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset490(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[292];
    }
    return 0.0f;
}
}   // namespace ns_AIProcess_GetActorLightLevel

// @f4 0x140e460e0
namespace ns_AIProcess_SetActorLightLevel {
// AIProcess_SetActorLightLevel: sets the float at +0x490 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    uint64_t unk400;  // 400
    uint64_t unk408;  // 408
    uint64_t unk410;  // 410
    uint64_t unk418;  // 418
    uint64_t unk420;  // 420
    uint64_t unk428;  // 428
    uint64_t unk430;  // 430
    uint64_t unk438;  // 438
    uint64_t unk440;  // 440
    uint64_t unk448;  // 448
    uint64_t unk450;  // 450
    uint64_t unk458;  // 458
    uint64_t unk460;  // 460
    uint64_t unk468;  // 468
    uint64_t unk470;  // 470
    uint64_t unk478;  // 478
    uint64_t unk480;  // 480
    uint64_t unk488;  // 488
    float    value;  // 490
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner* inner;  // 10

    void AIProcess_SetActorLightLevel(float a_value);
};

void Object::AIProcess_SetActorLightLevel(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace ns_AIProcess_SetActorLightLevel

// @f4 0x140e461d0
namespace ns_AIProcess_QFaceGenLoadPending {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x59b.  src: reasoned name
struct Part {
    char unknown000[0x59b];
    bool flag;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    bool AIProcess_QFaceGenLoadPending() const;
};

// The part's value, or the default when there is no part.
bool Owner::AIProcess_QFaceGenLoadPending() const
{
    return part ? part->flag : false;
}
}   // namespace ns_AIProcess_QFaceGenLoadPending

// @f4 0x140e46270
namespace ns_AIProcess_ClearFaceGenLoadPending {
// addr: 0x140e46270
// src: RTTI (BSHandleRefObject); PC_PDB_2019 0x140e46270 (AIProcess::ClearFaceGenLoadPending); Gamebryo (NiPointer<T>)

struct BSHandleRefObject_140e46270
{
	virtual void V00();
	virtual void DeleteThis();  // 08

	uint32_t uiRefCountAndHandle;  // 08
};

struct MiddleHighProcessData
{
	uint8_t unk000[0x59B];
	bool bFaceGenLoadPending;  // 59B
};

struct AIProcess_140e46270
{
	uint8_t unk00[0x10];
	MiddleHighProcessData* middleHigh;  // 10
};

struct TESObjectREFR_140e46270
{
	uint8_t unk00[0x1A];
	uint8_t formType;                       // 1A
	uint8_t unk1B[5];
	BSHandleRefObject_140e46270 handleRef;  // 20
	uint8_t unk30[0x2D0];
	AIProcess_140e46270* currentProcess;    // 300
};

struct Actor : public TESObjectREFR_140e46270
{
};

template <class T>
struct NiPointer_140e46270
{
	~NiPointer_140e46270()
	{
		if (m_pObject) {
			BSHandleRefObject_140e46270* pRef = &m_pObject->handleRef;
			if (((_InterlockedExchangeAdd(reinterpret_cast<long*>(&pRef->uiRefCountAndHandle), -1) - 1) & 0x3FF) == 0)
				pRef->DeleteThis();
		}
	}
	T* m_pObject;
};

struct BSPointerHandle
{
	uint32_t uiHandle;
};

// BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer
__declspec(noalias) bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(BSPointerHandle& arHandle, NiPointer_140e46270<TESObjectREFR_140e46270>& arSmartPointer) throw();

// AIProcess::ClearFaceGenLoadPending
void AIProcess_ClearFaceGenLoadPending(void* apData)
{
	BSPointerHandle href;
	href.uiHandle = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(apData));
	NiPointer_140e46270<TESObjectREFR_140e46270> spref;
	spref.m_pObject = 0;
	BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(href, spref);
	if (spref.m_pObject) {
		Actor* pActor = spref.m_pObject->formType == 0x41 ? static_cast<Actor*>(spref.m_pObject) : 0;
		if (pActor && pActor->currentProcess && pActor->currentProcess->middleHigh)
			pActor->currentProcess->middleHigh->bFaceGenLoadPending = false;
	}
}
}   // namespace ns_AIProcess_ClearFaceGenLoadPending

// @f4 0x140e462f0
namespace ns_AIProcess_GetPathLookAtTarget {
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

struct Inner
{
    char pad[0x274];
    uint32_t value;
};

struct Holder
{
    char pad[0x10];
    Inner* inner;
};

uint32_t* AIProcess_GetPathLookAtTarget(Holder* self, uint32_t* out)
{
    const uint32_t* p;
    if (self->inner)
        p = &self->inner->value;
    else
        p = &BSUntypedPointerHandle_21_5_hNull;
    *out = *p;
    return out;
}
}   // namespace ns_AIProcess_GetPathLookAtTarget

// @f4 0x140e46320
namespace ns_AIProcess_SetPathLookAtTarget {
// src: RTTI (class key)
class TESObjectREFR;

// A handle into the object handle table: index and age bits.  src: modding community (Buffout 4 PDB)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

// A typed handle.  src: modding community (Buffout 4 PDB)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) { this->handle = other.handle; }
};

// src: RTTI
class MiddleHighProcessData {
public:
    uint8_t pad000[0x274];
    BSPointerHandle<TESObjectREFR> pathLookAtTarget;
};

// An actor's AI state, in parts that exist only while the actor is processed at that level.  src: RTTI
class AIProcess {
public:
    void SetPathLookAtTarget(BSPointerHandle<TESObjectREFR> handle);

    uint8_t pad00[0x10];
    MiddleHighProcessData* middleHigh;
};

// Stores the handle when the process has its middleHigh part.  src: modding community (Buffout 4 PDB)
void AIProcess::SetPathLookAtTarget(BSPointerHandle<TESObjectREFR> handle)
{
    if (middleHigh) {
        middleHigh->pathLookAtTarget = handle;
    }
}
}   // namespace ns_AIProcess_SetPathLookAtTarget

// @f4 0x140e46340
namespace ns_AIProcess_ClearPathLookTarget {
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

void AIProcess_ClearPathLookTarget(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (value1 == 0) {
        return;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg2);
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(value1 + 0x274);
    if (value3 != value2) {
        return;
    }
    const uint32_t value4 = BSUntypedPointerHandle_21_5_hNull;
    *reinterpret_cast<uint32_t*>(value1 + 0x274) = value4;
    return;
}
}   // namespace ns_AIProcess_ClearPathLookTarget

// @f4 0x140e46370
namespace ns_AIProcess_GetActorKnowledge {
struct Part;
int GetActorKnowledge_Util(Part* part);

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    int AIProcess_GetActorKnowledge();
};

// Hands the part on when there is one.
int Owner::AIProcess_GetActorKnowledge()
{
    if (part)
        return GetActorKnowledge_Util(part);
    return 0;
}
}   // namespace ns_AIProcess_GetActorKnowledge

// @f4 0x140e46930
namespace ns_AIProcess_UpdateDetection_Actor_Actor {
class Actor;
class DetectionListener;
class HighProcessData;
class ActorKnowledge;
class AIProcess;

enum DETECTION_PRIORITY
{
    DETECTION_PRIORITY_0,
    DETECTION_PRIORITY_1,
    DETECTION_PRIORITY_2,
    DETECTION_PRIORITY_3
};

class ProcessLists
{
public:
    char pad[0x30];
    bool bDetectionEnabled;
};

extern ProcessLists* BSTSingletonSDMBase_pinstanceS_15;

class BGSAIOperationsMeter
{
public:
    void LogUpdateDetection();
};
extern BGSAIOperationsMeter* BSTSingletonSDMBase_pinstanceS_92;

class HighProcessData
{
public:
    char pad[0x4c0];
    DetectionListener* pDetectionListener;
};

class ActorKnowledge
{
public:
    void AddDetectionListener(DetectionListener* apListener, DETECTION_PRIORITY aePriority);
    void RemoveDetectionListener(DetectionListener* apListener);

    char pad[0x48];
    uint32_t uiFlags;

    bool IsListening() const { return (uiFlags >> 1) & 1; }
};

class AIProcess
{
public:
    ActorKnowledge* CreateActorKnowledge(Actor* apOwner, Actor* apTarget);
    void UpdateDetection(Actor* apOwner, Actor* apTarget);

    char pad00[0x10];
    HighProcessData* pHigh;
};

class Actor
{
public:
    char pad[0x300];
    AIProcess* pCurrentProcess;
};

ActorKnowledge* GetActorKnowledge_Util(HighProcessData* pHigh, Actor* apTarget);
bool CheckShouldListen_Actor_Actor(Actor* apOwner, Actor* apTarget);

// src: PC_PDB_2019 0x140e46930
void AIProcess::UpdateDetection(Actor* apOwner, Actor* apTarget)
{
    if (pHigh && apTarget->pCurrentProcess && apTarget->pCurrentProcess->pHigh && BSTSingletonSDMBase_pinstanceS_15->bDetectionEnabled)
    {
        ActorKnowledge* pKnowledge = GetActorKnowledge_Util(pHigh, apTarget);
        if (CheckShouldListen_Actor_Actor(apOwner, apTarget))
        {
            if (!pKnowledge)
            {
                pKnowledge = CreateActorKnowledge(apOwner, apTarget);
                pKnowledge->AddDetectionListener(pHigh->pDetectionListener, DETECTION_PRIORITY_3);
            }
            else if (!pKnowledge->IsListening())
            {
                pKnowledge->AddDetectionListener(pHigh->pDetectionListener, DETECTION_PRIORITY_3);
            }
        }
        else if (pKnowledge)
        {
            pKnowledge->RemoveDetectionListener(pHigh->pDetectionListener);
        }
        BSTSingletonSDMBase_pinstanceS_92->LogUpdateDetection();
    }
}
}   // namespace ns_AIProcess_UpdateDetection_Actor_Actor

// @f4 0x140e46a30
namespace ns_AIProcess_ClearDetection {
struct Item { void* key; void* value; };

struct List
{
    Item* data;
    uint32_t cap; uint32_t pad; uint32_t size;
    Item* begin() { return size == 0 ? 0 : data; }
    Item* end() { return size == 0 ? 0 : data + size; }
};

struct Inner
{
    char pad[0x2e8];
    List list;        // 0x2e8
};

void ActorKnowledge_ClearDetectionState(void* value);

struct Owner
{
    char pad[0x10];
    Inner* inner;     // 0x10

    void AIProcess_ClearDetection();
};

void Owner::AIProcess_ClearDetection()
{
    Inner* p = inner;
    if (p)
    {
        Item* it = p->list.begin();
        Item* last = p->list.end();
        for (; it != last; ++it)
            ActorKnowledge_ClearDetectionState(it->value);
    }
}
}   // namespace ns_AIProcess_ClearDetection

// @f4 0x140e46d90
namespace ns_AIProcess_FinishCurrentShout {
struct Timer {
    uint8_t unk00;
};

struct Effect {
    uint8_t unk00;
};

struct State {
    uint32_t unk00[0x10];
    uint32_t mode40;              // 0x40
    uint8_t unk44[4];
    uint64_t target48;            // 0x48
    int32_t unk50;                // 0x50
    uint32_t unk54;               // 0x54
    uint8_t unk58[0x2b0];
    Effect effect308;   // 0x308
    uint8_t unk309[0xc3];
    Timer timer3cc;     // 0x3cc
    uint8_t unk3cd[0x1b9];
    uint8_t active586;            // 0x586
};

struct Owner {
    uint8_t unk00[0x10];
    State* state;       // 0x10
};

void BSSoundHandle_Stop(Timer* timer);
void ClearArray_QueuedDialogueType_BSTArrayHeapAllocator(Effect* effect, bool flag);

void AIProcess_FinishCurrentShout(Owner* owner, bool reset)
{
    State* state = owner->state;
    if (!state)
        return;
    if (reset) {
        state->target48 = 0;
        owner->state->unk50 = -1;
        owner->state->unk54 = 0;
        owner->state->mode40 = 0;
        if (!owner->state->active586)
            return;
        BSSoundHandle_Stop(&owner->state->timer3cc);
        if (owner->state)
            ClearArray_QueuedDialogueType_BSTArrayHeapAllocator(&owner->state->effect308, true);
        owner->state->active586 = 0;
    } else {
        state->mode40 = state->target48 ? 6 : 0;
        BSSoundHandle_Stop(&owner->state->timer3cc);
        if (owner->state)
            ClearArray_QueuedDialogueType_BSTArrayHeapAllocator(&owner->state->effect308, true);
    }
}
}   // namespace ns_AIProcess_FinishCurrentShout

// @f4 0x140e46e60
namespace ns_AIProcess_GetCurrentVoiceState {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

int AIProcess_GetCurrentVoiceState(Obj* self) { return self->m_value ? *(int*)(self->m_value + 0x40) : 0; }
}   // namespace ns_AIProcess_GetCurrentVoiceState

// @f4 0x140e46e80
namespace ns_AIProcess_SetCurrentVoiceState {
// The part's setting at +0x40.  src: reasoned name
struct Part {
    char unknown000[0x40];
    uint32_t setting;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void AIProcess_SetCurrentVoiceState(uint32_t value);
};

// Sets the part's setting, if there is a part.
void Owner::AIProcess_SetCurrentVoiceState(uint32_t value)
{
    if (part)
        part->setting = value;
}
}   // namespace ns_AIProcess_SetCurrentVoiceState

// @f4 0x140e46ea0
namespace ns_AIProcess_GetCurrentShout {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void* AIProcess_GetCurrentShout(Obj* self) { return self->m_value ? *(void**)(self->m_value + 0x48) : 0; }
}   // namespace ns_AIProcess_GetCurrentShout

// @f4 0x140e46ec0
namespace ns_AIProcess_GetCurrentShoutVariation {
struct BaseStruct
{
    uint8_t unk00[0x10];
    void* unk10;
};

struct DataStruct
{
    uint8_t unk00[0x50];
    uint32_t unk50;
};

extern "C" uint32_t AIProcess_GetCurrentShoutVariation(BaseStruct* self)
{
    void* data_ptr = self->unk10;

    if (data_ptr != nullptr)
    {
        DataStruct* data = (DataStruct*)data_ptr;
        return data->unk50;
    }
    else
    {
        return 0xffffffff;
    }
}
}   // namespace ns_AIProcess_GetCurrentShoutVariation

// @f4 0x140e46ee0
namespace ns_AIProcess_SetCurrentShoutVariation {
// The part's setting at +0x50.  src: reasoned name
struct Part {
    char unknown000[0x50];
    uint32_t setting;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void AIProcess_SetCurrentShoutVariation(uint32_t value);
};

// Sets the part's setting, if there is a part.
void Owner::AIProcess_SetCurrentShoutVariation(uint32_t value)
{
    if (part)
        part->setting = value;
}
}   // namespace ns_AIProcess_SetCurrentShoutVariation

// @f4 0x140e46f00
namespace ns_AIProcess_GetVoiceTimeElapsed {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset54(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[21];
    }
    return 0.0f;
}
}   // namespace ns_AIProcess_GetVoiceTimeElapsed

// @f4 0x140e46f20
namespace ns_AIProcess_SetVoiceTimeElapsed {
// AIProcess_SetVoiceTimeElapsed: sets the float at +0x54 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint32_t unk50;  // 50
    float    value;  // 54
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner* inner;  // 10

    void AIProcess_SetVoiceTimeElapsed(float a_value);
};

void Object::AIProcess_SetVoiceTimeElapsed(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace ns_AIProcess_SetVoiceTimeElapsed

// @f4 0x140e46f40
namespace ns_AIProcess_GetVoiceRecoveryTime {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset58(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[22];
    }
    return 0.0f;
}
}   // namespace ns_AIProcess_GetVoiceRecoveryTime

// @f4 0x140e46f60
namespace ns_AIProcess_SetVoiceRecoveryTime {
struct Target
{
    uint8_t unk00[0x58];
    float   value; // 0x58
};

struct Owner
{
    void AIProcess_SetVoiceRecoveryTime(float value);

    uint8_t           unk00[0x10];
    Target* target; // 0x10
};

// Passes the value on to the target, when there is one.
void Owner::AIProcess_SetVoiceRecoveryTime(float value)
{
    if (target)
    {
        target->value = value;
    }
}
}   // namespace ns_AIProcess_SetVoiceRecoveryTime

// @f4 0x140e46f80
namespace ns_AIProcess_GetRegenDelay {
extern "C" void* BSTSingletonImplicit_ActorValue_QInstance();

struct Cls {
    uint8_t unk00[0x10];
    uint8_t* unk10;
};

struct Cls_arg {
    uint8_t unk00[0x170];
    uint32_t unk170;
};

extern "C" float AIProcess_GetRegenDelay(Cls* self, Cls_arg* arg)
{
    uint8_t* p = self->unk10;
    if (p == nullptr) {
        return 0.0f;
    }
    if (arg->unk170 == 5U) {
        return *reinterpret_cast<float*>(p + 0x60);
    }
    void* r = BSTSingletonImplicit_ActorValue_QInstance();
    if (arg == *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r) + 0xd8)) {
        return *reinterpret_cast<float*>(self->unk10 + 0x5c);
    }
    r = BSTSingletonImplicit_ActorValue_QInstance();
    if (arg == *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r) + 0x240)) {
        return *reinterpret_cast<float*>(self->unk10 + 0x64);
    }
    r = BSTSingletonImplicit_ActorValue_QInstance();
    if (arg == *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r) + 8)) {
        return *reinterpret_cast<float*>(self->unk10 + 0x68);
    }
    r = BSTSingletonImplicit_ActorValue_QInstance();
    if (arg == *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r) + 0x1d0)) {
        return *reinterpret_cast<float*>(self->unk10 + 0x6c);
    }
    return 0.0f;
}
}   // namespace ns_AIProcess_GetRegenDelay

// @f4 0x140e47050
namespace ns_AIProcess_UpdateRegenDelay {
extern "C" void* BSTSingletonImplicit_ActorValue_QInstance();

struct Cls {
    uint8_t unk00[0x10];
    uint8_t* unk10;
};

struct Cls_arg {
    uint8_t unk00[0x170];
    uint32_t unk170;
};

extern "C" void AIProcess_UpdateRegenDelay(Cls* self, Cls_arg* arg, float value)
{
    uint8_t* p = self->unk10;
    if (p == nullptr) {
        return;
    }
    if (arg->unk170 == 5U) {
        *reinterpret_cast<float*>(p + 0x60) = value;
        return;
    }
    void* r = BSTSingletonImplicit_ActorValue_QInstance();
    if (arg == *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r) + 0xd8)) {
        *reinterpret_cast<float*>(self->unk10 + 0x5c) = value;
        return;
    }
    r = BSTSingletonImplicit_ActorValue_QInstance();
    if (arg == *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r) + 0x240)) {
        *reinterpret_cast<float*>(self->unk10 + 0x64) = value;
        return;
    }
    r = BSTSingletonImplicit_ActorValue_QInstance();
    if (arg == *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r) + 8)) {
        *reinterpret_cast<float*>(self->unk10 + 0x68) = value;
        return;
    }
    r = BSTSingletonImplicit_ActorValue_QInstance();
    if (arg == *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r) + 0x1d0)) {
        *reinterpret_cast<float*>(self->unk10 + 0x6c) = value;
    }
}
}   // namespace ns_AIProcess_UpdateRegenDelay

// @f4 0x140e47320
namespace ns_AIProcess_GetAttackData {
// src: reasoned name
struct Member {
    char unknown000[1];
};
extern Member BGSAttackData_spNull;

// The part's member at +0x320.  src: reasoned name
struct Part {
    char unknown000[0x320];
    Member member;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    Member* AIProcess_GetAttackData() const;
};

// The part's member, or the default when there is no part.
Member* Owner::AIProcess_GetAttackData() const
{
    return part ? &part->member : &BGSAttackData_spNull;
}
}   // namespace ns_AIProcess_GetAttackData

// @f4 0x140e47340
namespace ns_AIProcess_FindAttackData {
// addr: 0x140e47340
// src: public symbol PC_PDB_2019 0x140e47340
// AIProcess::FindAttackData(Actor*, const BSFixedString&, NiPointer<BGSAttackData>&)

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        long lRef = _InterlockedDecrement(&m_uiRefCount);
        if (lRef == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

template <class T>
class NiPointer_140e47340 {
public:
    NiPointer_140e47340& operator=(const NiPointer_140e47340& arPointer)
    {
        T* pOld = m_pObject;
        T* pNew = arPointer.m_pObject;
        if (pOld != pNew) {
            if (pNew)
                pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

struct BSFixedString_140e47340 {
    const char* pData;
};

class BGSAttackData_140e47340 : public NiRefObject {
};

class BGSAttackDataMap_140e47340 : public NiRefObject {
public:
    // BGSAttackDataMap::FindAttackData
    bool BGSAttackDataMap_FindAttackData(const BSFixedString_140e47340& arAttackEvent, NiPointer_140e47340<BGSAttackData_140e47340>& arspAttackData) const;
};

struct Actor_140e47340 {
    // Actor::GetAttackDataMap
    const NiPointer_140e47340<BGSAttackDataMap_140e47340>& Actor_GetAttackDataMap() const;
};

struct HighProcessData {
    char pad000[0x320];
    NiPointer_140e47340<BGSAttackData_140e47340> spAttackData;
};

struct AIProcess_140e47340 {
    bool AIProcess_FindAttackData(Actor_140e47340* apActor, const BSFixedString_140e47340& arAttackEvent, NiPointer_140e47340<BGSAttackData_140e47340>& arspAttackData);

    void* pMiddleLow;
    void* pMiddleHigh;
    HighProcessData* pHigh;
};

bool AIProcess_140e47340::AIProcess_FindAttackData(Actor_140e47340* apActor, const BSFixedString_140e47340& arAttackEvent, NiPointer_140e47340<BGSAttackData_140e47340>& arspAttackData)
{
    bool bResult = false;
    if (pHigh) {
        bResult = apActor->Actor_GetAttackDataMap()->BGSAttackDataMap_FindAttackData(arAttackEvent, pHigh->spAttackData);
        arspAttackData = pHigh->spAttackData;
    }
    return bResult;
}
}   // namespace ns_AIProcess_FindAttackData

// @f4 0x140e473f0
namespace ns_AIProcess_ClearAttackData {
class RefObject
{
public:
    virtual void v0();
    virtual void DeleteThis();      // 0x08
    volatile long refCount;         // 0x08
};

struct Target
{
    char pad000[0x320];
    RefObject* held;      // 0x320
};

struct Owner
{
    char pad00[0x10];
    Target* target;       // 0x10
};

void AIProcess_ClearAttackData(Owner* owner)
{
    Target* target = owner->target;
    if (target)
    {
        RefObject* object = target->held;
        if (object)
        {
            target->held = 0;
            if (_InterlockedDecrement(&object->refCount) == 0)
                object->DeleteThis();
        }
    }
}
}   // namespace ns_AIProcess_ClearAttackData

// @f4 0x140e47430
namespace ns_AIProcess_QAllowForceReadyWeapon {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset57B(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1403]) {
        return true;
    }
    return false;
}
}   // namespace ns_AIProcess_QAllowForceReadyWeapon

// @f4 0x140e47450
namespace ns_AIProcess_SetAllowForceReadyWeapon {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void AIProcess_SetAllowForceReadyWeapon(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x57b] = v; }
}   // namespace ns_AIProcess_SetAllowForceReadyWeapon

// @f4 0x140e47470
namespace ns_AIProcess_QProcedureDoesEquip {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset588(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1416]) {
        return true;
    }
    return false;
}
}   // namespace ns_AIProcess_QProcedureDoesEquip

// @f4 0x140e47490
namespace ns_AIProcess_SetProcedureDoesEquip {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void AIProcess_SetProcedureDoesEquip(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x588] = v; }
}   // namespace ns_AIProcess_SetProcedureDoesEquip

// @f4 0x140e474b0
namespace ns_AIProcess_GetDialogueQueueEmpty {
struct AIProcess_GetDialogueQueueEmpty_Data
{
    uint8_t  unk000[0x318];
    uint32_t count; // 0x318
};

// Reasoned: whether there is no data (0x10) or its count is 0.
struct AIProcess_GetDialogueQueueEmpty_Owner
{
    bool AIProcess_GetDialogueQueueEmpty() const;

    uint8_t             unk00[0x10];
    AIProcess_GetDialogueQueueEmpty_Data* data; // 0x10
};

bool AIProcess_GetDialogueQueueEmpty_Owner::AIProcess_GetDialogueQueueEmpty() const
{
    if (!data || data->count == 0)
        return true;
    return false;
}
}   // namespace ns_AIProcess_GetDialogueQueueEmpty

// @f4 0x140e474d0
namespace ns_AIProcess_UpdatePassByCameraEffects {
extern void IMovementState_GetDirectionVector(void *component, NiPoint3 *point, bool alternate);
extern void IAnimationGraphManagerHolder_SetGraphVariable_BSFixedString_NiPoint3(void *component, const void *key, const NiPoint3 *point);
extern uint8_t FixedStrings_strMovementDirection;

// src: reasoned update of a reference property from its active motion state.
void UpdateReferenceMotionPoint(const void *capture, void *reference) {
  if (*reinterpret_cast<void *const *>(
          static_cast<const uint8_t *>(capture) + 0x10)) {
    uint8_t *data = static_cast<uint8_t *>(reference);
    void *motion = data + 0x128;
    uint32_t mode = (*reinterpret_cast<const uint32_t *>(
                         static_cast<const uint8_t *>(motion) + 8) >>
                     14) &
                    7;
    if (mode != 0 && mode != 5) {
      NiPoint3 point;
      IMovementState_GetDirectionVector(motion, &point, false);
      IAnimationGraphManagerHolder_SetGraphVariable_BSFixedString_NiPoint3(data + 0x48, &FixedStrings_strMovementDirection, &point);
    }
  }
}
}   // namespace ns_AIProcess_UpdatePassByCameraEffects

// @f4 0x140e47530
namespace ns_AIProcess_GetPlayerActionReactionType {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

int AIProcess_GetPlayerActionReactionType(Obj* self) { return self->m_value ? *(int*)(self->m_value + 0x2dc) : 0; }
}   // namespace ns_AIProcess_GetPlayerActionReactionType

// @f4 0x140e47550
namespace ns_AIProcess_SetPlayerActionReactionType {
// The part's setting at +0x2dc.  src: reasoned name
struct Part {
    char unknown000[0x2dc];
    uint32_t setting;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void AIProcess_SetPlayerActionReactionType(uint32_t value);
};

// Sets the part's setting, if there is a part.
void Owner::AIProcess_SetPlayerActionReactionType(uint32_t value)
{
    if (part)
        part->setting = value;
}
}   // namespace ns_AIProcess_SetPlayerActionReactionType

// @f4 0x140e47900
namespace ns_AIProcess_SetLastBumpDirection {
// AIProcess_SetLastBumpDirection: sets the float at +0x174 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint32_t unk170;  // 170
    float    value;  // 174
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner* inner;  // 10

    void AIProcess_SetLastBumpDirection(float a_value);
};

void Object::AIProcess_SetLastBumpDirection(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace ns_AIProcess_SetLastBumpDirection

// @f4 0x140e47920
namespace ns_AIProcess_GetLastBumpDirection {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset174(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[93];
    }
    return 0.0f;
}
}   // namespace ns_AIProcess_GetLastBumpDirection

// @f4 0x140e47940
namespace ns_AIProcess_QueueUpdateMovmentTypeCache {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void AIProcess_QueueUpdateMovmentTypeCache(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x597] = v; }
}   // namespace ns_AIProcess_QueueUpdateMovmentTypeCache

// @f4 0x140e47960
namespace ns_AIProcess_ShouldPerformQueuedMovmentTypeCache {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset597(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1431]) {
        return true;
    }
    return false;
}
}   // namespace ns_AIProcess_ShouldPerformQueuedMovmentTypeCache

// @f4 0x140e47980
namespace ns_AIProcess_GetCachedMovementType {
extern "C" int BSFixedString_QLength(void* self);
extern "C" void Movement_TypeData_operator_assign(void* self, void* other);

struct Cls {
    uint8_t unk00[0x10];
    void* ptr10;
};

extern "C" bool AIProcess_GetCachedMovementType(Cls* self, void* arg)
{
    void* p = self->ptr10;
    if (p != nullptr) {
        if (BSFixedString_QLength(static_cast<uint8_t*>(p) + 0x1A0) != 0) {
            Movement_TypeData_operator_assign(arg, static_cast<uint8_t*>(self->ptr10) + 0x1A0);
            return true;
        }
    }
    return false;
}
}   // namespace ns_AIProcess_GetCachedMovementType

// @f4 0x140e479e0
namespace ns_AIProcess_GetCachedMovementSpeeds {
class BSFixedString {
public:
    uint32_t QLength() const;

    const char* pData;
};

namespace Movement {
struct MaxSpeeds {
    MaxSpeeds& operator=(const MaxSpeeds& arSpeeds) {
        for (int i = 0; i < 7; ++i) {
            for (int j = 0; j < 4; ++j) {
                Speeds[i][j] = arSpeeds.Speeds[i][j];
            }
        }
        return *this;
    }

    float Speeds[7][4];
};
}  // namespace Movement

// The high-detail process data; only the cached movement type name (+0x1A0) and speeds (+0x1A8) are read here.
class HighProcessData {
public:
    void* pUnknown000;
    void* pUnknown008;
    void* pUnknown010;
    void* pUnknown018;
    void* pUnknown020;
    void* pUnknown028;
    void* pUnknown030;
    void* pUnknown038;
    void* pUnknown040;
    void* pUnknown048;
    void* pUnknown050;
    void* pUnknown058;
    void* pUnknown060;
    void* pUnknown068;
    void* pUnknown070;
    void* pUnknown078;
    void* pUnknown080;
    void* pUnknown088;
    void* pUnknown090;
    void* pUnknown098;
    void* pUnknown0A0;
    void* pUnknown0A8;
    void* pUnknown0B0;
    void* pUnknown0B8;
    void* pUnknown0C0;
    void* pUnknown0C8;
    void* pUnknown0D0;
    void* pUnknown0D8;
    void* pUnknown0E0;
    void* pUnknown0E8;
    void* pUnknown0F0;
    void* pUnknown0F8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
    void* pUnknown120;
    void* pUnknown128;
    void* pUnknown130;
    void* pUnknown138;
    void* pUnknown140;
    void* pUnknown148;
    void* pUnknown150;
    void* pUnknown158;
    void* pUnknown160;
    void* pUnknown168;
    void* pUnknown170;
    void* pUnknown178;
    void* pUnknown180;
    void* pUnknown188;
    void* pUnknown190;
    void* pUnknown198;
    BSFixedString CachedMovementTypeName;
    Movement::MaxSpeeds CachedMovementSpeeds;
};

class MiddleLowProcessData;
class MiddleHighProcessData;

class AIProcess {
public:
    bool GetCachedMovementSpeeds(Movement::MaxSpeeds& arOutSpeeds) const;

    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
};

// src: PC_PDB_2019 0x140e479e0
bool AIProcess::GetCachedMovementSpeeds(Movement::MaxSpeeds& arOutSpeeds) const {
    bool bCached = pHigh && pHigh->CachedMovementTypeName.QLength();
    if (bCached) {
        arOutSpeeds = pHigh->CachedMovementSpeeds;
    }
    return bCached;
}
}   // namespace ns_AIProcess_GetCachedMovementSpeeds

// @f4 0x140e47a70
namespace ns_AIProcess_SetCrimeReaction {
struct MiddleLowProcessData;
struct MiddleHighProcessData;
struct Crime;

struct HighProcessData
{
    char m_unused[0x550];
    Crime* pCrimeToReactTo; // src: PDB 1.10.155
};

struct AIProcess
{
    MiddleLowProcessData* pMiddleLow;  // src: PDB 1.10.155
    MiddleHighProcessData* pMiddleHigh; // src: PDB 1.10.155
    HighProcessData* pHigh;             // src: PDB 1.10.155

    void SetCrimeReaction(Crime* apCrime);
};

// src: PDB 1.10.155 - AIProcess::SetCrimeReaction
void AIProcess::SetCrimeReaction(Crime* apCrime)
{
    HighProcessData* pHigh = this->pHigh;
    if (pHigh != nullptr)
        pHigh->pCrimeToReactTo = apCrime;
}
}   // namespace ns_AIProcess_SetCrimeReaction

// @f4 0x140e47a90
namespace ns_AIProcess_GetCrimeReaction {
// The part's value at +0x550.  src: reasoned name
struct Part {
    char unknown000[0x550];
    void* value;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void* AIProcess_GetCrimeReaction() const;
};

// The part's value, or null when there is no part.
void* Owner::AIProcess_GetCrimeReaction() const
{
    return part ? part->value : 0;
}
}   // namespace ns_AIProcess_GetCrimeReaction

// @f4 0x140e47ab0
namespace ns_AIProcess_GetFreezeGraphLocomotionChannel {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset58C(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1420]) {
        return true;
    }
    return false;
}
}   // namespace ns_AIProcess_GetFreezeGraphLocomotionChannel

// @f4 0x140e47ad0
namespace ns_AIProcess_FreezeGraphLocomotionChannel {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void AIProcess_FreezeGraphLocomotionChannel(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x58c] = v; }
}   // namespace ns_AIProcess_FreezeGraphLocomotionChannel

// @f4 0x140e47af0
namespace ns_AIProcess_GetFreezeGraphLocomotionEvents {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset58D(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1421]) {
        return true;
    }
    return false;
}
}   // namespace ns_AIProcess_GetFreezeGraphLocomotionEvents

// @f4 0x140e47b10
namespace ns_AIProcess_FreezeGraphLocomotionEvents {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void AIProcess_FreezeGraphLocomotionEvents(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x58d] = v; }
}   // namespace ns_AIProcess_FreezeGraphLocomotionEvents

// @f4 0x140e47b30
namespace ns_AIProcess_GetLastGraphMotionVariables {
// Object probed by the two flags.  src: reasoned name
struct FlagObject {
    char pad000[0x58e];
    uint8_t firstFlag;      // +0x58e
    uint8_t secondFlag;     // +0x58f
};

// Holder of the object pointer.  src: reasoned name
struct FlagHolder {
    char pad000[0x10];
    FlagObject* object;     // +0x10
};

// Reports the two flags of the held object.  src: reasoned name
void AIProcess_GetLastGraphMotionVariables(FlagHolder* self, bool* first, bool* second)
{
    FlagObject* object = self->object;
    *first = object && object->firstFlag;

    FlagObject* object2 = self->object;
    if (object2 && object2->secondFlag)
        *second = true;
    else
        *second = false;
}
}   // namespace ns_AIProcess_GetLastGraphMotionVariables

// @f4 0x140e47b70
namespace ns_AIProcess_SetLastGraphMotionVariables {
struct AIProcess_SetLastGraphMotionVariables_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t* unk10;
};

extern "C" void AIProcess_SetLastGraphMotionVariables(AIProcess_SetLastGraphMotionVariables_Struct* self, uint8_t val_dl, uint8_t val_r8b)
{
    uint8_t* p = self->unk10;

    if (p != nullptr)
    {
        p[0x58e] = val_dl;
        p = self->unk10;
        p[0x58f] = val_r8b;
    }
}
}   // namespace ns_AIProcess_SetLastGraphMotionVariables

// @f4 0x140e47ba0
namespace ns_AIProcess_GetAbsorbTimer {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset53C(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[335];
    }
    return 0.0f;
}
}   // namespace ns_AIProcess_GetAbsorbTimer

// @f4 0x140e47bc0
namespace ns_AIProcess_SetAbsorbTimer {
// name: clamp >= 0 store

// src: reasoned name (stores a clamped-to-nonnegative float into a node's field when the node exists)
void SetNonNegativeFloat(void* self, float value)
{
    void* node = *(void**)((char*)self + 0x10);
    if (node) {
        if (!(value > 0.0f))
            value = 0.0f;
        *(float*)((char*)node + 0x53c) = value;
    }
}
}   // namespace ns_AIProcess_SetAbsorbTimer

// @f4 0x140e47bf0
namespace ns_AIProcess_SetFaceGenGeomHandle {
// Forwards to the component at offset 0x448 of the owner object, when there is one.

struct OwnerComponent
{
	void BSResource_RHandleType_operator_assign_BGSGrassManager();

	uint64_t unk00;  // 00
};

struct Owner
{
	uint64_t unk000;  // 000
	uint64_t unk008;  // 008
	uint64_t unk010;  // 010
	uint64_t unk018;  // 018
	uint64_t unk020;  // 020
	uint64_t unk028;  // 028
	uint64_t unk030;  // 030
	uint64_t unk038;  // 038
	uint64_t unk040;  // 040
	uint64_t unk048;  // 048
	uint64_t unk050;  // 050
	uint64_t unk058;  // 058
	uint64_t unk060;  // 060
	uint64_t unk068;  // 068
	uint64_t unk070;  // 070
	uint64_t unk078;  // 078
	uint64_t unk080;  // 080
	uint64_t unk088;  // 088
	uint64_t unk090;  // 090
	uint64_t unk098;  // 098
	uint64_t unk0A0;  // 0A0
	uint64_t unk0A8;  // 0A8
	uint64_t unk0B0;  // 0B0
	uint64_t unk0B8;  // 0B8
	uint64_t unk0C0;  // 0C0
	uint64_t unk0C8;  // 0C8
	uint64_t unk0D0;  // 0D0
	uint64_t unk0D8;  // 0D8
	uint64_t unk0E0;  // 0E0
	uint64_t unk0E8;  // 0E8
	uint64_t unk0F0;  // 0F0
	uint64_t unk0F8;  // 0F8
	uint64_t unk100;  // 100
	uint64_t unk108;  // 108
	uint64_t unk110;  // 110
	uint64_t unk118;  // 118
	uint64_t unk120;  // 120
	uint64_t unk128;  // 128
	uint64_t unk130;  // 130
	uint64_t unk138;  // 138
	uint64_t unk140;  // 140
	uint64_t unk148;  // 148
	uint64_t unk150;  // 150
	uint64_t unk158;  // 158
	uint64_t unk160;  // 160
	uint64_t unk168;  // 168
	uint64_t unk170;  // 170
	uint64_t unk178;  // 178
	uint64_t unk180;  // 180
	uint64_t unk188;  // 188
	uint64_t unk190;  // 190
	uint64_t unk198;  // 198
	uint64_t unk1A0;  // 1A0
	uint64_t unk1A8;  // 1A8
	uint64_t unk1B0;  // 1B0
	uint64_t unk1B8;  // 1B8
	uint64_t unk1C0;  // 1C0
	uint64_t unk1C8;  // 1C8
	uint64_t unk1D0;  // 1D0
	uint64_t unk1D8;  // 1D8
	uint64_t unk1E0;  // 1E0
	uint64_t unk1E8;  // 1E8
	uint64_t unk1F0;  // 1F0
	uint64_t unk1F8;  // 1F8
	uint64_t unk200;  // 200
	uint64_t unk208;  // 208
	uint64_t unk210;  // 210
	uint64_t unk218;  // 218
	uint64_t unk220;  // 220
	uint64_t unk228;  // 228
	uint64_t unk230;  // 230
	uint64_t unk238;  // 238
	uint64_t unk240;  // 240
	uint64_t unk248;  // 248
	uint64_t unk250;  // 250
	uint64_t unk258;  // 258
	uint64_t unk260;  // 260
	uint64_t unk268;  // 268
	uint64_t unk270;  // 270
	uint64_t unk278;  // 278
	uint64_t unk280;  // 280
	uint64_t unk288;  // 288
	uint64_t unk290;  // 290
	uint64_t unk298;  // 298
	uint64_t unk2A0;  // 2A0
	uint64_t unk2A8;  // 2A8
	uint64_t unk2B0;  // 2B0
	uint64_t unk2B8;  // 2B8
	uint64_t unk2C0;  // 2C0
	uint64_t unk2C8;  // 2C8
	uint64_t unk2D0;  // 2D0
	uint64_t unk2D8;  // 2D8
	uint64_t unk2E0;  // 2E0
	uint64_t unk2E8;  // 2E8
	uint64_t unk2F0;  // 2F0
	uint64_t unk2F8;  // 2F8
	uint64_t unk300;  // 300
	uint64_t unk308;  // 308
	uint64_t unk310;  // 310
	uint64_t unk318;  // 318
	uint64_t unk320;  // 320
	uint64_t unk328;  // 328
	uint64_t unk330;  // 330
	uint64_t unk338;  // 338
	uint64_t unk340;  // 340
	uint64_t unk348;  // 348
	uint64_t unk350;  // 350
	uint64_t unk358;  // 358
	uint64_t unk360;  // 360
	uint64_t unk368;  // 368
	uint64_t unk370;  // 370
	uint64_t unk378;  // 378
	uint64_t unk380;  // 380
	uint64_t unk388;  // 388
	uint64_t unk390;  // 390
	uint64_t unk398;  // 398
	uint64_t unk3A0;  // 3A0
	uint64_t unk3A8;  // 3A8
	uint64_t unk3B0;  // 3B0
	uint64_t unk3B8;  // 3B8
	uint64_t unk3C0;  // 3C0
	uint64_t unk3C8;  // 3C8
	uint64_t unk3D0;  // 3D0
	uint64_t unk3D8;  // 3D8
	uint64_t unk3E0;  // 3E0
	uint64_t unk3E8;  // 3E8
	uint64_t unk3F0;  // 3F0
	uint64_t unk3F8;  // 3F8
	uint64_t unk400;  // 400
	uint64_t unk408;  // 408
	uint64_t unk410;  // 410
	uint64_t unk418;  // 418
	uint64_t unk420;  // 420
	uint64_t unk428;  // 428
	uint64_t unk430;  // 430
	uint64_t unk438;  // 438
	uint64_t unk440;  // 440
	OwnerComponent component;  // 448
};

struct Holder
{
	void AIProcess_SetFaceGenGeomHandle();

	uint64_t unk00;          // 00
	uint64_t unk08;          // 08
	Owner* owner;  // 10
};

void Holder::AIProcess_SetFaceGenGeomHandle()
{
	if (owner)
		owner->component.BSResource_RHandleType_operator_assign_BGSGrassManager();
}
}   // namespace ns_AIProcess_SetFaceGenGeomHandle

// @f4 0x140e47c10
namespace ns_AIProcess_QEventID {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

int AIProcess_QEventID(Obj* self) { return self->m_value ? *(int*)(self->m_value + 0x388) : -1; }
}   // namespace ns_AIProcess_QEventID

// @f4 0x140e47c30
namespace ns_AIProcess_SetEventID {
// AIProcess::SetEventID  // src: PDB 1.10.155
struct HighProcessData
{
    char pad0[0x388];
    unsigned int uiRandomEventID; // src: PDB 1.10.155
};

struct AIProcess
{
    void* pMiddleLow;        // src: PDB 1.10.155
    void* pMiddleHigh;       // src: PDB 1.10.155
    HighProcessData* pHigh;  // src: PDB 1.10.155
};

void AIProcess_SetEventID(AIProcess* aThis, unsigned int aiID)
{
    HighProcessData* pHigh = aThis->pHigh;
    if (pHigh != nullptr)
        pHigh->uiRandomEventID = aiID;
}
}   // namespace ns_AIProcess_SetEventID

// @f4 0x140e47c50
namespace ns_AIProcess_SetDialogueTarget {
// src: RTTI (class key)
class Actor;

// A handle into the object handle table: index and age bits.  src: modding community (Buffout 4 PDB)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

// A typed handle.  src: modding community (Buffout 4 PDB)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) { this->handle = other.handle; }
};

// src: RTTI
class MiddleHighProcessData {
public:
    uint8_t pad000[0x440];
    BSPointerHandle<Actor> dialogueTarget;
};

// An actor's AI state, in parts that exist only while the actor is processed at that level.  src: RTTI
class AIProcess {
public:
    void SetDialogueTarget(BSPointerHandle<Actor> handle);

    uint8_t pad00[0x10];
    MiddleHighProcessData* middleHigh;
};

// Stores the handle when the process has its middleHigh part.  src: modding community (Buffout 4 PDB)
void AIProcess::SetDialogueTarget(BSPointerHandle<Actor> handle)
{
    if (middleHigh) {
        middleHigh->dialogueTarget = handle;
    }
}
}   // namespace ns_AIProcess_SetDialogueTarget

// @f4 0x140e47c70
namespace ns_AIProcess_InvalidateReanimateData {
extern "C" {
    extern uint32_t BSUntypedPointerHandle_21_5_hNull;
}

struct AIProcess_InvalidateReanimateData_Target
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" void AIProcess_InvalidateReanimateData(AIProcess_InvalidateReanimateData_Target* self)
{
    uint64_t rdx_val = self->unk10;

    if (rdx_val != 0)
    {
        uint32_t val_eax = BSUntypedPointerHandle_21_5_hNull;
        uint32_t* target_u32 = (uint32_t*)rdx_val;
        target_u32[0x180 / 4] = val_eax;

        uint64_t* target_u64 = (uint64_t*)rdx_val;
        target_u64[0x188 / 8] = 0;
    }
}
}   // namespace ns_AIProcess_InvalidateReanimateData

// @f4 0x140e47ca0
namespace ns_AIProcess_GetReanimateCaster {
class RefBase
{
public:
	virtual void v0();
	virtual void Destroy();

	volatile long refCount;     // 0x08
};

struct Object
{
	char pad00[0x20];
	RefBase ref;      // 0x20
};

struct Registry
{
	char pad00[0x180];
	char table[1];              // 0x180
};

struct Owner
{
	char pad00[0x10];
	Registry* registry;   // 0x10
};

void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(void* table, Object** result) throw();

Object* AIProcess_GetReanimateCaster(Owner* self)
{
	Object* result = 0;
	Registry* registry = self->registry;
	if (registry)
	{
		Object* object = 0;
		BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(registry->table, &object);
		result = object;
		if (object)
		{
			RefBase* ref = &object->ref;
			if (((_InterlockedExchangeAdd(&ref->refCount, -1) - 1) & 0x3ff) == 0)
				ref->Destroy();
		}
	}
	return result;
}
}   // namespace ns_AIProcess_GetReanimateCaster

// @f4 0x140e47d10
namespace ns_AIProcess_GetReanimateSpell {
// The part's value at +0x188.  src: reasoned name
struct Part {
    char unknown000[0x188];
    void* value;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void* AIProcess_GetReanimateSpell() const;
};

// The part's value, or null when there is no part.
void* Owner::AIProcess_GetReanimateSpell() const
{
    return part ? part->value : 0;
}
}   // namespace ns_AIProcess_GetReanimateSpell

// @f4 0x140e47d30
namespace ns_AIProcess_SetReanimateData {
struct SettingsInner {
    uint8_t unk00[0x180];
    uint32_t value180;
    uint32_t pad184;
    void* ptr188;
};

struct SettingsOwner {
    uint8_t unk00[0x10];
    SettingsInner* inner;
};

struct SettingsKey {
    uint32_t value;
};

SettingsKey* BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(SettingsKey** out, void* source);

void AIProcess_SetReanimateData(SettingsOwner* owner, uint32_t* keyValue, void* ptr)
{
    if (owner->inner != 0) {
        SettingsKey* key;
        SettingsKey* result = BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(&key, keyValue);
        owner->inner->value180 = result->value;
        owner->inner->ptr188 = ptr;
    }
}
}   // namespace ns_AIProcess_SetReanimateData

// @f4 0x140e48310
namespace ns_AIProcess_SetFarGeometry {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void AIProcess_SetFarGeometry(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x587] = v; }
}   // namespace ns_AIProcess_SetFarGeometry

// @f4 0x140e48330
namespace ns_AIProcess_QFarGeometry {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset587(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1415]) {
        return true;
    }
    return false;
}
}   // namespace ns_AIProcess_QFarGeometry

// @f4 0x140e48350
namespace ns_AIProcess_GetActorHeight {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x2bc.  src: reasoned name
struct Part {
    char unknown000[0x2bc];
    float value;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    float AIProcess_GetActorHeight() const;
};

// The part's value, or the default when there is no part.
float Owner::AIProcess_GetActorHeight() const
{
    return part ? part->value : -1.0f;
}
}   // namespace ns_AIProcess_GetActorHeight

// @f4 0x140e48380
namespace ns_AIProcess_SetActorHeight {
// AIProcess_SetActorHeight: sets the float at +0x2BC of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint32_t unk2B8;  // 2B8
    float    value;  // 2BC
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner* inner;  // 10

    void AIProcess_SetActorHeight(float a_value);
};

void Object::AIProcess_SetActorHeight(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace ns_AIProcess_SetActorHeight

// @f4 0x140e483a0
namespace ns_AIProcess_GetAnimationGraphDelta {
struct Target
{
    uint8_t unknown000[0x520];
    uint32_t unknown520;
    uint32_t unknown524;
    uint32_t unknown528;
    uint8_t unknown52c[0xc];
    uint32_t unknown538;
};

struct Source
{
    uint8_t unknown000[0x10];
    Target* target;
};

bool AIProcess_GetAnimationGraphDelta(Source* source, uint32_t* valuesOut, uint32_t* extraOut)
{
    if (source->target != nullptr)
    {
        Target* target = source->target;
        valuesOut[0] = target->unknown520;
        valuesOut[1] = target->unknown524;
        valuesOut[2] = target->unknown528;
        *extraOut = source->target->unknown538;
    }
    return source->target != nullptr;
}
}   // namespace ns_AIProcess_GetAnimationGraphDelta

// @f4 0x140e483f0
namespace ns_AIProcess_SetAnimationGraphDelta {
struct Point3
{
    float x;
    float y;
    float z;
};

struct TargetData
{
    char pad00[0x520];
    Point3 position;
    char pad2c[0x538 - 0x52c];
    float value;
};

struct Owner
{
    char pad00[0x10];
    TargetData* target;
};

void AIProcess_SetAnimationGraphDelta(Owner* owner, const Point3* point, float value)
{
    TargetData* target = owner->target;
    if (target != 0)
    {
        target->position = *point;
        owner->target->value = value;
    }
}
}   // namespace ns_AIProcess_SetAnimationGraphDelta

// @f4 0x140e48430
namespace ns_AIProcess_QAnimationHeadingMod {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset534(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[333];
    }
    return 0.0f;
}
}   // namespace ns_AIProcess_QAnimationHeadingMod

// @f4 0x140e48450
namespace ns_AIProcess_SetAnimationHeadingMod {
// AIProcess_SetAnimationHeadingMod: sets the float at +0x534 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    uint64_t unk400;  // 400
    uint64_t unk408;  // 408
    uint64_t unk410;  // 410
    uint64_t unk418;  // 418
    uint64_t unk420;  // 420
    uint64_t unk428;  // 428
    uint64_t unk430;  // 430
    uint64_t unk438;  // 438
    uint64_t unk440;  // 440
    uint64_t unk448;  // 448
    uint64_t unk450;  // 450
    uint64_t unk458;  // 458
    uint64_t unk460;  // 460
    uint64_t unk468;  // 468
    uint64_t unk470;  // 470
    uint64_t unk478;  // 478
    uint64_t unk480;  // 480
    uint64_t unk488;  // 488
    uint64_t unk490;  // 490
    uint64_t unk498;  // 498
    uint64_t unk4A0;  // 4A0
    uint64_t unk4A8;  // 4A8
    uint64_t unk4B0;  // 4B0
    uint64_t unk4B8;  // 4B8
    uint64_t unk4C0;  // 4C0
    uint64_t unk4C8;  // 4C8
    uint64_t unk4D0;  // 4D0
    uint64_t unk4D8;  // 4D8
    uint64_t unk4E0;  // 4E0
    uint64_t unk4E8;  // 4E8
    uint64_t unk4F0;  // 4F0
    uint64_t unk4F8;  // 4F8
    uint64_t unk500;  // 500
    uint64_t unk508;  // 508
    uint64_t unk510;  // 510
    uint64_t unk518;  // 518
    uint64_t unk520;  // 520
    uint64_t unk528;  // 528
    uint32_t unk530;  // 530
    float    value;  // 534
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner* inner;  // 10

    void AIProcess_SetAnimationHeadingMod(float a_value);
};

void Object::AIProcess_SetAnimationHeadingMod(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace ns_AIProcess_SetAnimationHeadingMod

// @f4 0x140e48470
namespace ns_AIProcess_QAnimationPitchMod {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset52C(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[331];
    }
    return 0.0f;
}
}   // namespace ns_AIProcess_QAnimationPitchMod

// @f4 0x140e48490
namespace ns_AIProcess_SetAnimationPitchMod {
// AIProcess_SetAnimationPitchMod: sets the float at +0x52C of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    uint64_t unk400;  // 400
    uint64_t unk408;  // 408
    uint64_t unk410;  // 410
    uint64_t unk418;  // 418
    uint64_t unk420;  // 420
    uint64_t unk428;  // 428
    uint64_t unk430;  // 430
    uint64_t unk438;  // 438
    uint64_t unk440;  // 440
    uint64_t unk448;  // 448
    uint64_t unk450;  // 450
    uint64_t unk458;  // 458
    uint64_t unk460;  // 460
    uint64_t unk468;  // 468
    uint64_t unk470;  // 470
    uint64_t unk478;  // 478
    uint64_t unk480;  // 480
    uint64_t unk488;  // 488
    uint64_t unk490;  // 490
    uint64_t unk498;  // 498
    uint64_t unk4A0;  // 4A0
    uint64_t unk4A8;  // 4A8
    uint64_t unk4B0;  // 4B0
    uint64_t unk4B8;  // 4B8
    uint64_t unk4C0;  // 4C0
    uint64_t unk4C8;  // 4C8
    uint64_t unk4D0;  // 4D0
    uint64_t unk4D8;  // 4D8
    uint64_t unk4E0;  // 4E0
    uint64_t unk4E8;  // 4E8
    uint64_t unk4F0;  // 4F0
    uint64_t unk4F8;  // 4F8
    uint64_t unk500;  // 500
    uint64_t unk508;  // 508
    uint64_t unk510;  // 510
    uint64_t unk518;  // 518
    uint64_t unk520;  // 520
    uint32_t unk528;  // 528
    float    value;  // 52C
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner* inner;  // 10

    void AIProcess_SetAnimationPitchMod(float a_value);
};

void Object::AIProcess_SetAnimationPitchMod(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace ns_AIProcess_SetAnimationPitchMod

// @f4 0x140e484b0
namespace ns_AIProcess_QAnimationRollMod {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset530(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[332];
    }
    return 0.0f;
}
}   // namespace ns_AIProcess_QAnimationRollMod

// @f4 0x140e484d0
namespace ns_AIProcess_SetAnimationRollMod {
// AIProcess_SetAnimationRollMod: sets the float at +0x530 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    uint64_t unk400;  // 400
    uint64_t unk408;  // 408
    uint64_t unk410;  // 410
    uint64_t unk418;  // 418
    uint64_t unk420;  // 420
    uint64_t unk428;  // 428
    uint64_t unk430;  // 430
    uint64_t unk438;  // 438
    uint64_t unk440;  // 440
    uint64_t unk448;  // 448
    uint64_t unk450;  // 450
    uint64_t unk458;  // 458
    uint64_t unk460;  // 460
    uint64_t unk468;  // 468
    uint64_t unk470;  // 470
    uint64_t unk478;  // 478
    uint64_t unk480;  // 480
    uint64_t unk488;  // 488
    uint64_t unk490;  // 490
    uint64_t unk498;  // 498
    uint64_t unk4A0;  // 4A0
    uint64_t unk4A8;  // 4A8
    uint64_t unk4B0;  // 4B0
    uint64_t unk4B8;  // 4B8
    uint64_t unk4C0;  // 4C0
    uint64_t unk4C8;  // 4C8
    uint64_t unk4D0;  // 4D0
    uint64_t unk4D8;  // 4D8
    uint64_t unk4E0;  // 4E0
    uint64_t unk4E8;  // 4E8
    uint64_t unk4F0;  // 4F0
    uint64_t unk4F8;  // 4F8
    uint64_t unk500;  // 500
    uint64_t unk508;  // 508
    uint64_t unk510;  // 510
    uint64_t unk518;  // 518
    uint64_t unk520;  // 520
    uint64_t unk528;  // 528
    float    value;  // 530
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner* inner;  // 10

    void AIProcess_SetAnimationRollMod(float a_value);
};

void Object::AIProcess_SetAnimationRollMod(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace ns_AIProcess_SetAnimationRollMod

// @f4 0x140e484f0
namespace ns_AIProcess_QAnimationGraphAngleMod {
// src: reasoned name
struct Member {
    char unknown000[1];
};
extern Member NiPoint3_ZERO_2;

// The part's member at +0x52c.  src: reasoned name
struct Part {
    char unknown000[0x52c];
    Member member;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    Member* AIProcess_QAnimationGraphAngleMod() const;
};

// The part's member, or the default when there is no part.
Member* Owner::AIProcess_QAnimationGraphAngleMod() const
{
    return part ? &part->member : &NiPoint3_ZERO_2;
}
}   // namespace ns_AIProcess_QAnimationGraphAngleMod

// @f4 0x140e48510
namespace ns_AIProcess_SetAnimationGraphAngleMod {
struct Point3 {
    float x;
    float y;
    float z;
};

struct Target {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4A0;
    uint64_t unk4A8;
    uint64_t unk4B0;
    uint64_t unk4B8;
    uint64_t unk4C0;
    uint64_t unk4C8;
    uint64_t unk4D0;
    uint64_t unk4D8;
    uint64_t unk4E0;
    uint64_t unk4E8;
    uint64_t unk4F0;
    uint64_t unk4F8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint32_t unk528;
    Point3 point;
};

struct Owner {
    void AIProcess_SetAnimationGraphAngleMod(const Point3& point);

    uint64_t unk00;
    uint64_t unk08;
    Target* target;
};

// Copies the point into the target at 0x52C, when there is a target.
void Owner::AIProcess_SetAnimationGraphAngleMod(const Point3& point)
{
    if (target) {
        target->point = point;
    }
}
}   // namespace ns_AIProcess_SetAnimationGraphAngleMod

// @f4 0x140e48540
namespace ns_AIProcess_EndBumpTimer {
extern float real_ff7fffff;

struct AIProcess_EndBumpTimer_Target
{
    uint8_t  unk00[0x2c0];
    uint32_t bits; // 0x2c0
};

// Reasoned: stores the default value's bits into the target (0x10).
struct AIProcess_EndBumpTimer_Object
{
    void AIProcess_EndBumpTimer();

    uint8_t               unk00[0x10];
    AIProcess_EndBumpTimer_Target* target; // 0x10
};

void AIProcess_EndBumpTimer_Object::AIProcess_EndBumpTimer()
{
    if (target)
    {
        float value = real_ff7fffff;
        target->bits = *(uint32_t*)&value;
    }
}
}   // namespace ns_AIProcess_EndBumpTimer

// @f4 0x140e48570
namespace ns_AIProcess_ResetBumpTimer {
extern "C" float AITimer_fTimer;

// The object the value is written through.  src: reasoned name
struct ValueOwner
{
    uint8_t m_auGap00[0x10];
    void* m_pTarget;  // 0x10
};

// The target whose 0x2c0 word receives the bit pattern.  src: reasoned name
struct ValueTarget
{
    uint8_t m_auGap00[0x2c0];
    uint32_t m_uiField2C0;  // 0x2c0
};

// src: reasoned name — copies the global float's bit pattern into the target word.
void AIProcess_ResetBumpTimer(ValueOwner* self)
{
    ValueTarget* target = (ValueTarget*)self->m_pTarget;
    if (target != NULL)
    {
        union
        {
            float m_fValue;
            uint32_t m_uiBits;
        } value;
        value.m_fValue = AITimer_fTimer;
        target->m_uiField2C0 = value.m_uiBits;
    }
}
}   // namespace ns_AIProcess_ResetBumpTimer

// @f4 0x140e485a0
namespace ns_AIProcess_SetCachedMovementType {
extern "C" {
    extern void Movement_TypeData_operator_assign(void* rcx);
}

extern "C" void AIProcess_SetCachedMovementType(void* rcx)
{
    void* unk10 = *(void**)((uint8_t*)rcx + 0x10);

    if (unk10 != nullptr)
    {
        void* adjusted_ptr = (uint8_t*)unk10 + 0x1a0;
        Movement_TypeData_operator_assign(adjusted_ptr);
    }
}
}   // namespace ns_AIProcess_SetCachedMovementType

// @f4 0x140e485c0
namespace ns_AIProcess_SetVoiceTimer {
// AIProcess_SetVoiceTimer: sets the float at +0x3F0 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    float    value;  // 3F0
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner* inner;  // 10

    void AIProcess_SetVoiceTimer(float a_value);
};

void Object::AIProcess_SetVoiceTimer(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace ns_AIProcess_SetVoiceTimer

// @f4 0x140e485e0
namespace ns_AIProcess_GetVoiceTimer {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset3F0(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[252];
    }
    return 0.0f;
}
}   // namespace ns_AIProcess_GetVoiceTimer

// @f4 0x140e48600
namespace ns_AIProcess_SetHitReactionTimer {
// AIProcess_SetHitReactionTimer: sets the float at +0x540 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    uint64_t unk400;  // 400
    uint64_t unk408;  // 408
    uint64_t unk410;  // 410
    uint64_t unk418;  // 418
    uint64_t unk420;  // 420
    uint64_t unk428;  // 428
    uint64_t unk430;  // 430
    uint64_t unk438;  // 438
    uint64_t unk440;  // 440
    uint64_t unk448;  // 448
    uint64_t unk450;  // 450
    uint64_t unk458;  // 458
    uint64_t unk460;  // 460
    uint64_t unk468;  // 468
    uint64_t unk470;  // 470
    uint64_t unk478;  // 478
    uint64_t unk480;  // 480
    uint64_t unk488;  // 488
    uint64_t unk490;  // 490
    uint64_t unk498;  // 498
    uint64_t unk4A0;  // 4A0
    uint64_t unk4A8;  // 4A8
    uint64_t unk4B0;  // 4B0
    uint64_t unk4B8;  // 4B8
    uint64_t unk4C0;  // 4C0
    uint64_t unk4C8;  // 4C8
    uint64_t unk4D0;  // 4D0
    uint64_t unk4D8;  // 4D8
    uint64_t unk4E0;  // 4E0
    uint64_t unk4E8;  // 4E8
    uint64_t unk4F0;  // 4F0
    uint64_t unk4F8;  // 4F8
    uint64_t unk500;  // 500
    uint64_t unk508;  // 508
    uint64_t unk510;  // 510
    uint64_t unk518;  // 518
    uint64_t unk520;  // 520
    uint64_t unk528;  // 528
    uint64_t unk530;  // 530
    uint64_t unk538;  // 538
    float    value;  // 540
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner* inner;  // 10

    void AIProcess_SetHitReactionTimer(float a_value);
};

void Object::AIProcess_SetHitReactionTimer(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace ns_AIProcess_SetHitReactionTimer

// @f4 0x140e48620
namespace ns_AIProcess_GetHitReactionTimer {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset540(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[336];
    }
    return 0.0f;
}
}   // namespace ns_AIProcess_GetHitReactionTimer

// @f4 0x140e48640
namespace ns_AIProcess_GetSkippedLastUpdate {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset56E(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1390]) {
        return true;
    }
    return false;
}
}   // namespace ns_AIProcess_GetSkippedLastUpdate

// @f4 0x140e48660
namespace ns_AIProcess_SetSkippedLastUpdate {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void AIProcess_SetSkippedLastUpdate(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x56e] = v; }
}   // namespace ns_AIProcess_SetSkippedLastUpdate

// @f4 0x140e48680
namespace ns_AIProcess_QueuePlayerActivation {
// Sets a flag and optionally copies a dword value from a source structure.
// src: reasoned name
void SetFlagAndCopyValue(void* pThis, unsigned char flag, void* pSrc)
{
    void* pTarget = *(void**)((char*)pThis + 0x10);
    if (pTarget == 0)
    {
        return;
    }

    if (pSrc != 0)
    {
        *(uint32_t*)((char*)pTarget + 0x340) = *(uint32_t*)((char*)pSrc + 0x14);
    }

    *(unsigned char*)((char*)*(void**)((char*)pThis + 0x10) + 0x582) = flag;
    *(unsigned char*)((char*)*(void**)((char*)pThis + 0x10) + 0x583) = 1;
}
}   // namespace ns_AIProcess_QueuePlayerActivation

// @f4 0x140e486c0
namespace ns_AIProcess_QPlayerActivationQueued {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x583.  src: reasoned name
struct Part {
    char unknown000[0x583];
    bool flag;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    bool AIProcess_QPlayerActivationQueued() const;
};

// The part's value, or the default when there is no part.
bool Owner::AIProcess_QPlayerActivationQueued() const
{
    return part ? part->flag : false;
}
}   // namespace ns_AIProcess_QPlayerActivationQueued

// @f4 0x140e486e0
namespace ns_AIProcess_GetAnimationSequencer {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's member at +0x90.  src: reasoned name
struct Part {
    char unknown000[0x90];
    Member member;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    Member* AIProcess_GetAnimationSequencer() const;
};

// The part's member, or the default when there is no part.
Member* Owner::AIProcess_GetAnimationSequencer() const
{
    return part ? &part->member : 0;
}
}   // namespace ns_AIProcess_GetAnimationSequencer

// @f4 0x140e488b0
namespace ns_AIProcess_SetMaxAlpha {
// src: PDB 1.10.155
struct MiddleLowProcessData;
// src: PDB 1.10.155
struct MiddleHighProcessData;

// src: PDB 1.10.155
struct HighProcessData
{
    char pad[0x374];
    float fMaxAlpha;
};

// src: PDB 1.10.155
struct AIProcess
{
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
};

// AIProcess::SetMaxAlpha  // src: PDB 1.10.155
void AIProcess_SetMaxAlpha(AIProcess* process, float afAlpha)
{
    HighProcessData* pHigh = process->pHigh;
    if (pHigh != nullptr)
        pHigh->fMaxAlpha = afAlpha;
}
}   // namespace ns_AIProcess_SetMaxAlpha

// @f4 0x140e488d0
namespace ns_AIProcess_QMaxAlpha {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x374.  src: reasoned name
struct Part {
    char unknown000[0x374];
    float value;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    float AIProcess_QMaxAlpha() const;
};

// The part's value, or the default when there is no part.
float Owner::AIProcess_QMaxAlpha() const
{
    return part ? part->value : 1.0f;
}
}   // namespace ns_AIProcess_QMaxAlpha

// @f4 0x140e48900
namespace ns_AIProcess_GetPlayerActivated {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x593.  src: reasoned name
struct Part {
    char unknown000[0x593];
    bool flag;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    bool AIProcess_GetPlayerActivated() const;
};

// The part's value, or the default when there is no part.
bool Owner::AIProcess_GetPlayerActivated() const
{
    return part ? part->flag : false;
}
}   // namespace ns_AIProcess_GetPlayerActivated

// @f4 0x140e48920
namespace ns_AIProcess_SetPlayerActivated {
struct HighProcessData
{
    uint8_t& StatusFlag()
    {
        const size_t statusFlagOffset = 0x593;
        return reinterpret_cast<uint8_t*>(this)[statusFlagOffset];
    }
};

struct ActorProcess
{
    void* processDispatch;
    void* middleProcess;
    HighProcessData* highProcess;

    void AIProcess_SetPlayerActivated(uint8_t status);
};

void ActorProcess::AIProcess_SetPlayerActivated(uint8_t status)
{
    HighProcessData* process = highProcess;
    if (process)
        process->StatusFlag() = status;
}
}   // namespace ns_AIProcess_SetPlayerActivated

// @f4 0x140e48940
namespace ns_AIProcess_SetDesiredPathingData {
struct Point3
{
    float x;
    float y;
    float z;
};

struct Source
{
    int32_t mode;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    Point3 p0;
    uint32_t pad0;
    Point3 p1;
    uint32_t pad1;
    Point3 p2;
    uint32_t pad2;
    Point3 p3;
    uint32_t pad3;
    Point3 p4;
    uint32_t pad4;
    Point3 p5;
    uint32_t unk6c;
    uint32_t unk70;
    uint32_t unk74;
    uint32_t unk78;
    uint32_t unk7c;
    uint32_t unk80;
    uint32_t unk84;
    uint32_t unk88;
    uint32_t unk8c;
    uint32_t unk90;
    uint32_t unk94;
    uint32_t unk98;
    uint32_t unk9c;
    uint32_t unka0;
    uint32_t unka4;
    uint32_t unka8;
    uint32_t unkac;
    uint32_t unkb0;
    uint32_t unkb4;
    uint32_t unkb8;
    uint32_t unkbc;
    uint32_t unkc0;
    uint32_t unkc4;
    uint32_t unkc8;
    uint32_t unkcc;
    uint32_t unkd0;
    uint32_t unkd4;
    uint32_t unkd8;
    uint32_t unkdc;
    uint8_t flag;
};

struct Target
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;
    uint32_t unk3c;
    uint32_t unk40;
    uint32_t unk44;
    uint32_t unk48;
    uint32_t unk4c;
    uint32_t unk50;
    uint32_t unk54;
    uint32_t unk58;
    uint32_t unk5c;
    uint32_t unk60;
    uint32_t unk64;
    uint32_t unk68;
    uint32_t unk6c;
    uint32_t unk70;
    uint32_t unk74;
    uint32_t unk78;
    uint32_t unk7c;
    uint32_t unk80;
    uint32_t unk84;
    uint32_t unk88;
    uint32_t unk8c;
    uint32_t unk90;
    uint32_t unk94;
    uint32_t unk98;
    uint32_t unk9c;
    uint32_t unka0;
    uint32_t unka4;
    uint32_t unka8;
    uint32_t unkac;
    uint32_t unkb0;
    uint32_t unkb4;
    uint32_t unkb8;
    uint32_t unkbc;
    uint32_t unkc0;
    uint32_t unkc4;
    Point3 p0;
    Point3 p1;
    Point3 p2;
    Point3 p3;
    Point3 p4;
    Point3 p5;
    uint32_t unk110;
    uint32_t unk114;
    uint32_t unk118;
    uint32_t unk11c;
    uint32_t unk120;
    uint32_t unk124;
    uint32_t unk128;
    uint32_t unk12c;
    uint32_t unk130;
    uint32_t unk134;
    uint32_t unk138;
    uint32_t unk13c;
    uint32_t unk140;
    uint32_t unk144;
    uint32_t unk148;
    uint32_t unk14c;
    uint32_t unk150;
    uint32_t unk154;
    uint32_t unk158;
    uint32_t unk15c;
    uint32_t unk160;
    uint32_t unk164;
    uint32_t unk168;
    uint32_t unk16c;
    uint32_t unk170;
    uint32_t unk174;
    uint32_t unk178;
    uint32_t unk17c;
    uint32_t unk180;
    uint32_t unk184;
    uint32_t unk188;
    uint32_t unk18c;
    uint32_t unk190;
    uint32_t unk194;
    uint32_t unk198;
    uint32_t unk19c;
    uint32_t unk1a0;
    uint32_t unk1a4;
    uint32_t unk1a8;
    uint32_t unk1ac;
    uint32_t unk1b0;
    uint32_t unk1b4;
    uint32_t unk1b8;
    uint32_t unk1bc;
    uint32_t unk1c0;
    uint32_t unk1c4;
    uint32_t unk1c8;
    uint32_t unk1cc;
    uint32_t unk1d0;
    uint32_t unk1d4;
    uint32_t unk1d8;
    uint32_t unk1dc;
    uint32_t unk1e0;
    uint32_t unk1e4;
    uint32_t unk1e8;
    uint32_t unk1ec;
    uint32_t unk1f0;
    uint32_t unk1f4;
    uint32_t unk1f8;
    uint32_t unk1fc;
    uint32_t unk200;
    uint32_t unk204;
    uint32_t unk208;
    uint32_t unk20c;
    uint32_t unk210;
    uint32_t unk214;
    uint32_t unk218;
    uint32_t unk21c;
    uint32_t unk220;
    uint32_t unk224;
    uint32_t unk228;
    uint32_t unk22c;
    uint32_t unk230;
    uint32_t unk234;
    uint32_t unk238;
    uint32_t unk23c;
    uint32_t unk240;
    uint32_t unk244;
    uint32_t unk248;
    uint32_t unk24c;
    uint32_t unk250;
    uint32_t unk254;
    uint32_t unk258;
    uint32_t unk25c;
    uint32_t unk260;
    uint32_t unk264;
    uint32_t unk268;
    uint32_t unk26c;
    uint32_t unk270;
    uint32_t unk274;
    uint32_t unk278;
    uint32_t unk27c;
    uint32_t unk280;
    uint32_t unk284;
    uint32_t unk288;
    uint32_t unk28c;
    uint32_t unk290;
    uint32_t unk294;
    uint32_t unk298;
    uint32_t unk29c;
    uint32_t unk2a0;
    uint32_t unk2a4;
    uint32_t unk2a8;
    uint32_t unk2ac;
    uint32_t unk2b0;
    uint32_t unk2b4;
    uint32_t unk2b8;
    uint32_t unk2bc;
    uint32_t unk2c0;
    uint32_t unk2c4;
    uint32_t unk2c8;
    uint32_t unk2cc;
    uint32_t unk2d0;
    uint32_t unk2d4;
    uint32_t unk2d8;
    uint32_t unk2dc;
    uint32_t unk2e0;
    uint32_t unk2e4;
    uint32_t unk2e8;
    uint32_t unk2ec;
    uint32_t unk2f0;
    uint32_t unk2f4;
    uint32_t unk2f8;
    uint32_t unk2fc;
    uint32_t unk300;
    uint32_t unk304;
    uint32_t unk308;
    uint32_t unk30c;
    uint32_t unk310;
    uint32_t unk314;
    uint32_t unk318;
    uint32_t unk31c;
    uint32_t unk320;
    uint32_t unk324;
    uint32_t unk328;
    uint32_t unk32c;
    uint32_t unk330;
    uint32_t unk334;
    uint32_t unk338;
    uint32_t unk33c;
    uint32_t unk340;
    uint32_t unk344;
    uint32_t unk348;
    uint32_t unk34c;
    uint32_t unk350;
    uint32_t unk354;
    uint32_t unk358;
    uint32_t unk35c;
    uint32_t unk360;
    uint32_t unk364;
    uint32_t unk368;
    uint32_t unk36c;
    uint32_t unk370;
    uint32_t unk374;
    uint32_t unk378;
    uint32_t unk37c;
    uint32_t unk380;
    uint32_t unk384;
    uint32_t unk388;
    uint32_t unk38c;
    uint32_t unk390;
    uint32_t unk394;
    uint32_t unk398;
    uint32_t unk39c;
    uint32_t unk3a0;
    uint32_t unk3a4;
    uint32_t unk3a8;
    uint32_t unk3ac;
    uint32_t unk3b0;
    uint32_t unk3b4;
    uint32_t unk3b8;
    uint32_t unk3bc;
    uint32_t unk3c0;
    uint32_t unk3c4;
    uint32_t unk3c8;
    uint32_t unk3cc;
    uint32_t unk3d0;
    uint32_t unk3d4;
    uint32_t unk3d8;
    uint32_t unk3dc;
    uint32_t unk3e0;
    uint32_t unk3e4;
    uint32_t unk3e8;
    uint32_t unk3ec;
    uint32_t unk3f0;
    uint32_t unk3f4;
    uint32_t unk3f8;
    uint32_t unk3fc;
    uint32_t unk400;
    uint32_t unk404;
    uint32_t unk408;
    uint32_t unk40c;
    uint32_t unk410;
    uint32_t unk414;
    uint32_t unk418;
    uint32_t unk41c;
    uint32_t unk420;
    uint32_t unk424;
    uint32_t unk428;
    uint32_t unk42c;
    uint32_t unk430;
    uint32_t unk434;
    uint32_t unk438;
    uint32_t unk43c;
    uint32_t unk440;
    uint32_t unk444;
    uint32_t unk448;
    uint32_t unk44c;
    uint32_t unk450;
    uint32_t unk454;
    uint32_t unk458;
    uint32_t unk45c;
    uint32_t unk460;
    uint32_t unk464;
    uint32_t unk468;
    uint32_t unk46c;
    uint32_t unk470;
    uint32_t unk474;
    uint32_t unk478;
    uint32_t unk47c;
    uint32_t unk480;
    uint32_t unk484;
    uint32_t unk488;
    uint32_t unk48c;
    uint32_t unk490;
    uint32_t unk494;
    uint32_t unk498;
    uint32_t unk49c;
    uint32_t unk4a0;
    uint32_t unk4a4;
    uint32_t unk4a8;
    uint32_t unk4ac;
    uint32_t unk4b0;
    uint32_t unk4b4;
    uint32_t unk4b8;
    uint32_t unk4bc;
    uint32_t unk4c0;
    uint32_t unk4c4;
    uint32_t unk4c8;
    uint32_t unk4cc;
    uint32_t unk4d0;
    uint32_t unk4d4;
    uint32_t unk4d8;
    uint32_t unk4dc;
    uint32_t unk4e0;
    uint32_t unk4e4;
    uint32_t unk4e8;
    uint32_t unk4ec;
    uint32_t unk4f0;
    uint32_t unk4f4;
    uint32_t unk4f8;
    uint32_t unk4fc;
    uint32_t unk500;
    uint32_t unk504;
    uint32_t unk508;
    uint32_t unk50c;
    uint32_t unk510;
    uint32_t unk514;
    uint32_t unk518;
    uint32_t unk51c;
    uint32_t unk520;
    uint32_t unk524;
    uint32_t unk528;
    uint32_t unk52c;
    uint32_t unk530;
    uint32_t unk534;
    uint32_t unk538;
    uint32_t unk53c;
    uint32_t unk540;
    uint32_t unk544;
    uint32_t unk548;
    uint32_t unk54c;
    uint32_t unk550;
    uint32_t unk554;
    uint32_t unk558;
    uint32_t unk55c;
    uint32_t unk560;
    uint32_t unk564;
    uint32_t unk568;
    uint32_t unk56c;
    uint32_t unk570;
    uint32_t unk574;
    uint32_t unk578;
    uint32_t unk57c;
    uint32_t unk580;
    uint32_t unk584;
    uint32_t unk588;
    uint32_t unk58c;
    uint32_t unk590;
    uint32_t unk594;
    uint32_t unk598;
    uint8_t unk59c;
    uint8_t unk59d;
    uint8_t unk59e;
    uint8_t flag;
};

struct Owner
{
    uint64_t unk00;
    uint64_t unk08;
    Target* target;
};

void MovementLargeDelta_GenerateIdleSelectionEnums(Source*, void*);
void MovementLargeDelta_IdleSelectionData_Clear(void*);

void AIProcess_SetDesiredPathingData(Owner* owner, Source* source)
{
    Target* target = owner->target;
    if (target != nullptr)
    {
        owner->target->p0 = source->p0;
        owner->target->p1 = source->p1;
        owner->target->p2 = source->p2;
        owner->target->p3 = source->p3;
        owner->target->p4 = source->p4;
        owner->target->p5 = source->p5;
        owner->target->flag = source->flag;
        if (source->mode != -1)
            MovementLargeDelta_GenerateIdleSelectionEnums(source, (uint8_t*)owner->target + 0x110);
        else
            MovementLargeDelta_IdleSelectionData_Clear((uint8_t*)owner->target + 0x110);
    }
}
}   // namespace ns_AIProcess_SetDesiredPathingData

// @f4 0x140e48a50
namespace ns_AIProcess_SetDesiredPathingDataFromMovementController {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3& operator=(const NiPoint3& p) { x = p.x; y = p.y; z = p.z; return *this; }
    NiPoint3 operator-(const NiPoint3& p) const { return NiPoint3(x - p.x, y - p.y, z - p.z); }
    NiPoint3& operator*=(float f) { x *= f; y *= f; z *= f; return *this; }
};

extern NiPoint3 NiPoint3_ZERO_2;
extern char IMovementQueryDesiredDeltas_TypeString;

namespace MovementUtils {
    void ComputeDirectionFromEulerAngles(const NiPoint3& aAngles, NiPoint3& arOutDirection);
}

class IMovementPathingInterface {
public:
    virtual ~IMovementPathingInterface();
    virtual float GetSpeed() const;
    virtual void GetDesiredAngles(NiPoint3& arAngles) const;
    virtual void GetLocation(NiPoint3& arLocation) const;
};

struct BSTSmartPointerIntrusiveRefCount;

class MovementControllerNPC {
public:
    virtual ~MovementControllerNPC();
    virtual void v1();
    virtual void v2();
    virtual void* QueryInterface(const void* apID) const;
};

template <class T, class RefManager>
class BSTSmartPointer {
public:
    T* pObject;
    operator bool() const { return pObject != 0; }
    T* operator->() const { return pObject; }
};

class IMovementState {
public:
    virtual ~IMovementState();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual float GetMovementSpeed() const;
    virtual void v6();
    virtual void v7();
    virtual void GetDesiredLocation(NiPoint3& arLocation) const;
    virtual void GetEulerAngles(NiPoint3& arAngles) const;
};

class ActorBase {
public:
    virtual ~ActorBase();
    char pad[0x120];
};

class Actor : public ActorBase, public IMovementState {
public:
    const BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount>& QMovementControllerNPC() const;
};

struct HighProcessData {
    char pad00[0xc8];
    NiPoint3 DesiredMovementDirection;
    NiPoint3 DesiredLocation;
    NiPoint3 PathingVelocity;
    NiPoint3 PathingLocation;
    NiPoint3 PathingDirection;
    NiPoint3 PathingDesiredLocation;
    char pad110[0x59f - 0x110];
    bool bPathingDataDirty;
};

class AIProcess {
public:
    void* pMiddleLow;
    void* pMiddleHigh;
    HighProcessData* pHigh;
    void SetDesiredPathingDataFromMovementController(const Actor& arActor);
};

// src: PC_PDB_2019 0x140e48a50
void AIProcess::SetDesiredPathingDataFromMovementController(const Actor& arActor)
{
    if (pHigh && arActor.QMovementControllerNPC()) {
        IMovementPathingInterface* pPathing = static_cast<IMovementPathingInterface*>(
            arActor.QMovementControllerNPC()->QueryInterface(&IMovementQueryDesiredDeltas_TypeString));
        if (pPathing) {
            NiPoint3 movementEuler;
            arActor.GetEulerAngles(movementEuler);
            MovementUtils::ComputeDirectionFromEulerAngles(movementEuler, pHigh->DesiredMovementDirection);
            pHigh->DesiredMovementDirection *= arActor.GetMovementSpeed();
            arActor.GetDesiredLocation(pHigh->DesiredLocation);
            pHigh->PathingVelocity = NiPoint3_ZERO_2;
            pPathing->GetLocation(pHigh->PathingLocation);
            NiPoint3 desiredMovementAngle;
            pPathing->GetDesiredAngles(desiredMovementAngle);
            MovementUtils::ComputeDirectionFromEulerAngles(desiredMovementAngle - pHigh->PathingLocation, pHigh->PathingDirection);
            pHigh->PathingDirection *= pPathing->GetSpeed();
            arActor.GetDesiredLocation(pHigh->PathingDesiredLocation);
            pHigh->bPathingDataDirty = false;
        }
    }
}
}   // namespace ns_AIProcess_SetDesiredPathingDataFromMovementController

// @f4 0x140e48c30
namespace ns_AIProcess_ClearDesiredPathingData {
struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3& operator=(const NiPoint3& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }
};

extern const NiPoint3 NiPoint3_ZERO_2;

struct MiddleHighProcessData {
    uint8_t unk00[0xC8];
    NiPoint3 unkC8;
    NiPoint3 unkD4;
    NiPoint3 unkE0;
    NiPoint3 unkEC;
    NiPoint3 unkF8;
    NiPoint3 unk104;
    uint8_t unk110[0x48F];
    uint8_t unk59F;
};

class AIProcess {
public:
    uint8_t unk00[0x10];
    MiddleHighProcessData* middleHigh;

    void ClearDesiredPathingData();
};

void AIProcess::ClearDesiredPathingData() {
    if (middleHigh) {
        middleHigh->unkC8 = NiPoint3_ZERO_2;
        middleHigh->unkD4 = NiPoint3_ZERO_2;
        middleHigh->unkE0 = NiPoint3_ZERO_2;
        middleHigh->unkEC = NiPoint3_ZERO_2;
        middleHigh->unkF8 = NiPoint3_ZERO_2;
        middleHigh->unk104 = NiPoint3_ZERO_2;
        middleHigh->unk59F = 0;
    }
}
}   // namespace ns_AIProcess_ClearDesiredPathingData

// @f4 0x140e48d90
namespace ns_AIProcess_QPathingCurrentMovementSpeed {
// AIProcess::QPathingCurrentMovementSpeed  // src: PDB 1.10.155

struct HighProcessData
{
    char pad[0xc8];
    NiPoint3 PathingCurrentMovementSpeed;
};

struct AIProcess
{
    void* pMiddleLow;
    void* pMiddleHigh;
    HighProcessData* pHigh;
};

extern unsigned char NiPoint3_ZERO_2[];

const NiPoint3* AIProcess_QPathingCurrentMovementSpeed(AIProcess* apThis)
{
    HighProcessData* pHigh = apThis->pHigh;
    if (pHigh != nullptr)
        return &pHigh->PathingCurrentMovementSpeed;
    return (const NiPoint3*)NiPoint3_ZERO_2;
}
}   // namespace ns_AIProcess_QPathingCurrentMovementSpeed

// @f4 0x140e48db0
namespace ns_AIProcess_QPathingCurrentRotationSpeed {
// src: reasoned name
struct Member {
    char unknown000[1];
};
extern Member NiPoint3_ZERO_2;

// The part's member at +0xd4.  src: reasoned name
struct Part {
    char unknown000[0xd4];
    Member member;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    Member* AIProcess_QPathingCurrentRotationSpeed() const;
};

// The part's member, or the default when there is no part.
Member* Owner::AIProcess_QPathingCurrentRotationSpeed() const
{
    return part ? &part->member : &NiPoint3_ZERO_2;
}
}   // namespace ns_AIProcess_QPathingCurrentRotationSpeed

// @f4 0x140e48dd0
namespace ns_AIProcess_QPathingDesiredPosition {
// src: reasoned name
struct Member {
    char unknown000[1];
};
extern Member NiPoint3_ZERO_2;

// The part's member at +0xe0.  src: reasoned name
struct Part {
    char unknown000[0xe0];
    Member member;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    Member* AIProcess_QPathingDesiredPosition() const;
};

// The part's member, or the default when there is no part.
Member* Owner::AIProcess_QPathingDesiredPosition() const
{
    return part ? &part->member : &NiPoint3_ZERO_2;
}
}   // namespace ns_AIProcess_QPathingDesiredPosition

// @f4 0x140e48df0
namespace ns_AIProcess_QPathingDesiredOrientation {
// src: reasoned name
struct Member {
    char unknown000[1];
};
extern Member NiPoint3_ZERO_2;

// The part's member at +0xec.  src: reasoned name
struct Part {
    char unknown000[0xec];
    Member member;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    Member* AIProcess_QPathingDesiredOrientation() const;
};

// The part's member, or the default when there is no part.
Member* Owner::AIProcess_QPathingDesiredOrientation() const
{
    return part ? &part->member : &NiPoint3_ZERO_2;
}
}   // namespace ns_AIProcess_QPathingDesiredOrientation

// @f4 0x140e48e10
namespace ns_AIProcess_QPathingDesiredMovementSpeed {
// src: reasoned name
struct Member {
    char unknown000[1];
};
extern Member NiPoint3_ZERO_2;

// The part's member at +0xf8.  src: reasoned name
struct Part {
    char unknown000[0xf8];
    Member member;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    Member* AIProcess_QPathingDesiredMovementSpeed() const;
};

// The part's member, or the default when there is no part.
Member* Owner::AIProcess_QPathingDesiredMovementSpeed() const
{
    return part ? &part->member : &NiPoint3_ZERO_2;
}
}   // namespace ns_AIProcess_QPathingDesiredMovementSpeed

// @f4 0x140e48e30
namespace ns_AIProcess_QPathingDesiredRotationSpeed {
// src: reasoned name
struct Member {
    char unknown000[1];
};
extern Member NiPoint3_ZERO_2;

// The part's member at +0x104.  src: reasoned name
struct Part {
    char unknown000[0x104];
    Member member;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    Member* AIProcess_QPathingDesiredRotationSpeed() const;
};

// The part's member, or the default when there is no part.
Member* Owner::AIProcess_QPathingDesiredRotationSpeed() const
{
    return part ? &part->member : &NiPoint3_ZERO_2;
}
}   // namespace ns_AIProcess_QPathingDesiredRotationSpeed

// @f4 0x140e48e50
namespace ns_AIProcess_QPathingIdleSelectionEnums {
struct Sub {
    uint8_t unk000[0x110];
    uint32_t unk110;
    uint32_t unk114;
    uint32_t unk118;
    uint32_t unk11c;
};

struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    Sub* unk10;
};

extern "C" bool AIProcess_QPathingIdleSelectionEnums(Obj* self, uint32_t* out)
{
    Sub* sub = self->unk10;
    bool result = sub != nullptr;
    if (sub != nullptr) {
        out[0] = sub->unk110;
        out[1] = sub->unk114;
        out[2] = sub->unk118;
        out[3] = sub->unk11c;
    }
    return result;
}
}   // namespace ns_AIProcess_QPathingIdleSelectionEnums

// @f4 0x140e48e90
namespace ns_AIProcess_GetPathingRequestedQuickTurn {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset59F(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1439]) {
        return true;
    }
    return false;
}
}   // namespace ns_AIProcess_GetPathingRequestedQuickTurn

// @f4 0x140e4a000
namespace ns_AIProcess_SetAnimationActiveFlag {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void AIProcess_SetAnimationActiveFlag(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x578] = v; }
}   // namespace ns_AIProcess_SetAnimationActiveFlag

// @f4 0x140e4b2b0
namespace ns_AIProcess_SetDefaultSubgraph {
uint64_t BSTArray_CopyTo_AIProcess_High_2(uint64_t, uint64_t);
uint64_t BSTArray_CopyTo_BSTArray_SubgraphIdentifier_BSTSmallArrayHeapAllocator_16(uint64_t, uint64_t);
uint64_t BGSAnimationSystemUtils_ReleaseSubGraph(uint64_t, uint64_t, uint8_t);

uint64_t AIProcess_SetDefaultSubgraph(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value181 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (value181 == 0) {
        return arg2;
    } else {
        const uint64_t value361 = *reinterpret_cast<const uint64_t*>(value181 + 0x2b8);
        const uint32_t value431 = *reinterpret_cast<const uint32_t*>(value361 + 0x18);
        if (!(value431 == 0)) {
            BGSAnimationSystemUtils_ReleaseSubGraph(arg2, value361, 1);
        }
        const uint64_t value601 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        const uint64_t value671 = *reinterpret_cast<const uint64_t*>(value601 + 0x2b8);
        BSTArray_CopyTo_AIProcess_High_2(arg3, value671);
        const uint64_t value791 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        const uint64_t callResult931 = BSTArray_CopyTo_BSTArray_SubgraphIdentifier_BSTSmallArrayHeapAllocator_16(arg4, (value791 + 0x2d0));
        return callResult931;
    }
}
}   // namespace ns_AIProcess_SetDefaultSubgraph

// @f4 0x140e4b330
namespace ns_AIProcess_SetFurnitureSubgraph {
uint64_t BSTArray_CopyTo_AIProcess_High_2(uint64_t, uint64_t);
uint64_t BGSAnimationSystemUtils_ReleaseSubGraph(uint64_t, uint64_t, uint8_t);

uint64_t AIProcess_SetFurnitureSubgraph(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (value131 == 0) {
        return arg2;
    } else {
        const uint64_t value281 = *reinterpret_cast<const uint64_t*>(value131 + 0x2b8);
        const uint32_t value351 = *reinterpret_cast<const uint32_t*>(value281 + 0xb8);
        if (!(value351 == 0)) {
            BGSAnimationSystemUtils_ReleaseSubGraph(arg2, (value281 + 0xa0), 1);
        }
        const uint64_t value621 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        const uint64_t value691 = *reinterpret_cast<const uint64_t*>(value621 + 0x2b8);
        const uint64_t callResult831 = BSTArray_CopyTo_AIProcess_High_2(arg3, (value691 + 0xa0));
        return callResult831;
    }
}
}   // namespace ns_AIProcess_SetFurnitureSubgraph

// @f4 0x140e4b3a0
namespace ns_AIProcess_SetWeaponSubgraph {
uint64_t BSTArray_CopyTo_AIProcess_High_2(uint64_t, uint64_t);
uint64_t BSTArray_CopyTo_BSTArray_SubgraphIdentifier_BSTSmallArrayHeapAllocator_16(uint64_t, uint64_t);
uint64_t BGSAnimationSystemUtils_ReleaseSubGraph(uint64_t, uint64_t, uint8_t);

uint64_t AIProcess_SetWeaponSubgraph(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value181 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (value181 == 0) {
        return arg2;
    } else {
        const uint64_t value361 = *reinterpret_cast<const uint64_t*>(value181 + 0x2b8);
        const uint32_t value431 = *reinterpret_cast<const uint32_t*>(value361 + 0x58);
        if (!(value431 == 0)) {
            BGSAnimationSystemUtils_ReleaseSubGraph(arg2, (value361 + 0x40), 1);
        }
        const uint64_t value641 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        const uint64_t value711 = *reinterpret_cast<const uint64_t*>(value641 + 0x2b8);
        BSTArray_CopyTo_AIProcess_High_2(arg3, (value711 + 0x40));
        const uint64_t value871 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        const uint64_t callResult1011 = BSTArray_CopyTo_BSTArray_SubgraphIdentifier_BSTSmallArrayHeapAllocator_16(arg4, (value871 + 0x310));
        return callResult1011;
    }
}
}   // namespace ns_AIProcess_SetWeaponSubgraph

// @f4 0x140e4ba40
namespace ns_AIProcess_QKnowledgeLock {
// AIProcess_QKnowledgeLock: returns the address of the part at +0x300 of the object held at +0x10.
// src: reasoned (name unknown)
struct Part {
    uint64_t unk00;  // 00
};

struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    Part part;  // 300
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner* inner;  // 10

    Part* AIProcess_QKnowledgeLock();
};

Part* Object::AIProcess_QKnowledgeLock()
{
    return &inner->part;
}
}   // namespace ns_AIProcess_QKnowledgeLock

// @f4 0x140e4ba60
namespace ns_AIProcess_QKnowledgeArray {
// AIProcess_QKnowledgeArray: returns the address of the part at +0x2E8 of the object held at +0x10.
// src: reasoned (name unknown)
struct Part {
    uint64_t unk00;  // 00
};

struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    Part part;  // 2E8
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner* inner;  // 10

    Part* AIProcess_QKnowledgeArray();
};

Part* Object::AIProcess_QKnowledgeArray()
{
    return &inner->part;
}
}   // namespace ns_AIProcess_QKnowledgeArray

// @f4 0x140e4ba80
namespace ns_AIProcess_UpdateHitReactionTimer {
void AIProcess_UpdateHitReactionTimer(uint64_t arg1, float arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (value1 == 0) {
        return;
    }
    const float value2 = *reinterpret_cast<const float*>(value1 + 0x540);
    if (!(value2 >= _mm_cvtss_f32(_mm_setzero_ps()))) {
        return;
    }
    *reinterpret_cast<float*>(value1 + 0x540) = (value2 - arg2);
    return;
}
}   // namespace ns_AIProcess_UpdateHitReactionTimer

// @f4 0x140e51c30
namespace ns_AIProcess_ProcessGreet_High {
class BSHandleRefObject : public NiRefObject {
public:
  virtual void DeleteThis() throw();
  void Release() throw() {
    unsigned count =
        _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(count & 1023))
      DeleteThis();
  }
};
class BGSLocation;
class NiPoint3;
class ExtraDataList;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  virtual void Predestroy();
  virtual void PreModelLoaderQueueing();
  virtual BGSLocation *GetEditorLocation() const;
  virtual bool GetEditorLocation(NiPoint3 &, NiPoint3 &, TESForm *&, TESForm *);
  virtual bool IsTalking() const;
  virtual void ForceEditorLocation(BGSLocation *);
  virtual void Update3DPosition(bool);
  char referenceData[0x100 - 0x30];
  ExtraDataList *spExtraList;
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}
  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  operator T *() const { return ptr; }
  T *operator->() const { return ptr; }
  void Set(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned I, unsigned A> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class H> class BSPointerHandle : public H {
public:
  BSPointerHandle(unsigned bits = 0) { value = bits; }
  BSPointerHandle(const BSPointerHandle &rhs) throw() { value = rhs.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;
class HandleManager;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class M> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> H;
  static bool GetSmartPointer(const H &handle, NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (out.ptr->m_uiRefCount >> 11) != index) {

        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};

class Actor : public TESObjectREFR {
public:
  char actorData[0x37c - sizeof(TESObjectREFR)];
  ObjectRefHandle hDialogueItemTarget;
  static void DialogueConversationCallBack(void *, bool) throw();
};
class PlayerCharacter : public Actor {
public:
  char playerData[0xdfd - sizeof(Actor)];
  unsigned char : 4;
  unsigned char bGreetingPlayer : 1;
};
extern PlayerCharacter *pPlayer_2;

class TESTopicInfo;
class DialogueResponse;
class DialogueItem {
public:
  char responseData[0x3c];
  bool bEndResponse;
  DialogueResponse *GetCurrentResponse() const throw();
  bool FirstResponse() throw();
};
class TESTopic : public TESForm {
public:
  DialogueItem *CreateDialogueItem(TESObjectREFR *, TESObjectREFR *,
                                   TESTopicInfo *, TESTopic *,
                                   BSSimpleList<DialogueItem *> *) throw();
};
class BSSoundHandle {
public:
  unsigned iSoundID;
  bool bAssumeSuccess;
  unsigned char eState;
  bool IsReady() const throw();
};
extern unsigned BSSoundHandle_IsValid(const BSSoundHandle *) throw();
extern BSSoundHandle BSSoundHandle_NullHandle;
class LipSynchAnim;
struct LipSynchEntry {
  char resourceData[12];
  volatile unsigned state;
  bool IsLoading() const {
    unsigned status = state & 0x70000000;
    return status == 0x10000000 || status == 0x20000000;
  }
};
struct HighProcessData {
  char processState[0x308];
  struct Greetings : BSTArrayHeapAllocator, BSTArrayBase {
  } QueueofGreetingsArray;
  char soundData[0x3cc - 0x320];
  BSSoundHandle SoundHandle[2];
  char dialogueData[0x438 - 0x3dc];
  DialogueItem *pGreetTopic;
  ObjectRefHandle hDialogTarget;
  char resourceData[0x4a0 - 0x444];
  LipSynchEntry *hLipSynchAnim;
  char animationState[0x56c - 0x4a8];
  bool bProcessGreetSayTo;
  char greetingState[0x579 - 0x56d];
  bool bStop;
  char dialogueFlags[0x584 - 0x57a];
  bool bIsDoingSayTo;
  char sceneFlags[0x596 - 0x585];
  bool bpCapLineFired;
};
class AIProcess {
public:
  class MiddleLowProcessData *pMiddleLow;
  class MiddleHighProcessData *pMiddleHigh;
  HighProcessData *pHigh;
  const LipSynchAnim *GetLipAnim() const throw();
  bool GetLipFileFailed() const throw();
  void PlayQueuedGreeting(Actor *) throw();
  bool ProcessGreet(Actor *, TESTopic *, TESTopicInfo *, bool, bool, bool,
                    bool) throw();

private:
  void ProcessResponse(DialogueItem *, Actor *, Actor *) throw();

public:
  void CleanUpGreetingInfo() throw();
  bool SoundReady() const {
    const BSSoundHandle &sound = pHigh ? pHigh->SoundHandle[0] : BSSoundHandle_NullHandle;
    return !static_cast<unsigned char>(BSSoundHandle_IsValid(&sound)) ||
           sound.IsReady();
  }
  bool ProcessGreet_High(Actor *, TESTopic *, TESTopicInfo *, bool, bool, bool,
                         bool) throw();
};
extern void TESObjectREFR_SetSayToTopic(TESObjectREFR *, TESTopic *) throw();
extern void ExtraDataList_RemoveSayToInfoExtra(ExtraDataList *) throw();
extern __declspec(thread) unsigned etMemContextS_2;
struct MemoryContextScope {

  unsigned previous;
  explicit MemoryContextScope(unsigned value) : previous(etMemContextS_2) {
    etMemContextS_2 = value;
  }
  ~MemoryContextScope() { etMemContextS_2 = previous; }
};
// src: PC_PDB_2019 0x140e51c30
bool AIProcess::ProcessGreet_High(Actor *apActor, TESTopic *apGreetTopic,
                                  TESTopicInfo *apGreetTopicInfo, bool,
                                  bool abStop, bool,
                                  bool abSayCallBack) throw() {
  MemoryContextScope context(0x72);
  bool result = true;
  pHigh->bStop = abStop;
  if (abSayCallBack)
    pHigh->bIsDoingSayTo = true;
  NiPointer<TESObjectREFR> spactortarget;
  typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> Handles;
  Handles::GetSmartPointer(ObjectRefHandle(apActor->hDialogueItemTarget),
                           spactortarget);
  if (abSayCallBack)
    pHigh->bProcessGreetSayTo = true;
  Actor *target = 0;
  if ((apGreetTopic || apGreetTopicInfo) && pHigh)
    pHigh->bpCapLineFired = true;
  if (!spactortarget)
    Handles::GetSmartPointer(ObjectRefHandle(pHigh->hDialogTarget),
                             spactortarget);
  if (spactortarget.ptr == pPlayer_2)
    pPlayer_2->bGreetingPlayer = true;
  if ((!pHigh || !pHigh->hLipSynchAnim || !pHigh->hLipSynchAnim->IsLoading()) &&
      SoundReady() && pHigh && pHigh->bpCapLineFired) {
    if (!apActor->IsTalking()) {
      if (apGreetTopic || GetLipAnim() || GetLipFileFailed() ||
          (pHigh->pGreetTopic && pHigh->pGreetTopic->GetCurrentResponse() &&
           !pHigh->pGreetTopic->bEndResponse)) {
        if (spactortarget)
          target = spactortarget->cFormType == 0x41
                       ? static_cast<Actor *>(spactortarget.ptr)
                       : 0;
        DialogueItem *voice;
        if (apGreetTopic) {
          voice = apGreetTopic->CreateDialogueItem(apActor, spactortarget.ptr,
                                                   apGreetTopicInfo, 0, 0);
          if (voice)
            voice->FirstResponse();
        } else {
          voice = pHigh->pGreetTopic;
        }
        if (voice) {
          ProcessResponse(voice, apActor, target);
        } else {
          result = false;
          if (abSayCallBack) {
            TESObjectREFR_SetSayToTopic(apActor, 0);
            ExtraDataList_RemoveSayToInfoExtra(apActor->spExtraList);
            if (pHigh)
              pHigh->bIsDoingSayTo = false;
            CleanUpGreetingInfo();
          } else {
            Actor::DialogueConversationCallBack(
                reinterpret_cast<void *>(static_cast<size_t>(apActor->iFormID)),
                true);
          }
        }
      } else if (pHigh->pGreetTopic &&
                 pHigh->pGreetTopic->GetCurrentResponse() &&
                 !pHigh->pGreetTopic->bEndResponse) {
        ProcessGreet(apActor, 0, 0, false, false, false, false);
      } else if (pHigh->QueueofGreetingsArray.size > 0) {
        PlayQueuedGreeting(apActor);
      }
    }
  } else {
    result = true;
  }
  return result;
}
}   // namespace ns_AIProcess_ProcessGreet_High

// @f4 0x140e54a30
namespace ns_AIProcess_ProcessFleeNonCombat_High {
class TESObjectCELL;
extern void BSFixedString_ctor_void(BSFixedString *) throw();
extern void BSFixedString_dtor(BSFixedString *) throw();
class ActionEventString : public BSFixedString {
public:
  ActionEventString() { BSFixedString_ctor_void(this); }
  ~ActionEventString() { BSFixedString_dtor(this); }
};
class TESIdleForm;
class BGSAction;
class TESObjectREFR;
class AIProcess;
class Actor;
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis() throw();
  volatile long refCount;
  void release() throw() {
    unsigned count = _InterlockedDecrement(&refCount);
    if (!(count & 0x3ff))
      DeleteThis();
  }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Base> class BSPointerHandle : public Base {
public:
  explicit BSPointerHandle(unsigned v) { this->value = v; }
  BSPointerHandle(const BSPointerHandle &other) { this->value = other.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> Handle;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  Handle GetHandle() throw();
};
class ActorState {
public:
  void **vtable;
  unsigned flags;
  unsigned GetSitSleepState() {
    return reinterpret_cast<unsigned (*)(ActorState *)>(vtable[36])(this);
  }
};
class Actor : public TESObjectREFR {
public:
  char referenceData[0x128 - 0x30];
  ActorState state;
  char animationData[0x2d0 - 0x138];
  unsigned m_uFlags;
  void InitiateFlee(TESObjectREFR *from, bool once, bool knows, bool combat,
                    void *cell, TESObjectREFR *to, float fromDistance,
                    float toDistance) {
    typedef void (*Flee)(Actor *, TESObjectREFR *, bool, bool, bool, void *,
                         TESObjectREFR *, float, float);
    reinterpret_cast<Flee>((*reinterpret_cast<void ***>(this))[248])(
        this, from, once, knows, combat, cell, to, fromDistance, toDistance);
  }
  bool IsAnimationBlocked() const { return (m_uFlags >> 31) & 1; }
};
class TESBoundObject {
public:
  struct Methods {
    void *formMethods[51];
    TESObjectREFR *(*GetReference)(TESBoundObject *);
  } *methods;
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  explicit NiPointer(const Handle &h);
  ~NiPointer() {
    if (ptr)
      ptr->release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->release();
    }
  }
  NiPointer &operator=(const NiPointer &rhs) {
    if (ptr != rhs.ptr) {
      T *old = ptr;
      if (rhs.ptr)
        _InterlockedIncrement(&rhs.ptr->refCount);
      ptr = rhs.ptr;
      if (old)
        old->release();
    }
    return *this;
  }
};
typedef NiPointer<TESObjectREFR> RefPointer;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut) throw() {
    unsigned value = aHandle.value;
    if (!value) {
      spSmartPointerOut.Set(0);
    } else {
      unsigned index = value & 0x1fffff;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      spSmartPointerOut.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) ||
          ((entry.state ^ value) & 0x3e00000) != 0 ||
          (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) !=
              index) {
        aHandle.value = 0;
        spSmartPointerOut.Set(0);
      }
    }
    return spSmartPointerOut.ptr != 0;
  }
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut) throw() {
    unsigned value = aHandle.value;
    if (!value) {
      spSmartPointerOut.Set(0);
    } else {
      unsigned index = value & 0x1fffff;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      spSmartPointerOut.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) ||
          ((entry.state ^ value) & 0x3e00000) != 0 ||
          (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) !=
              index) {
        spSmartPointerOut.Set(0);
      }
    }
    return spSmartPointerOut.ptr != 0;
  }
};

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefManager;
template <>
inline NiPointer<TESObjectREFR>::NiPointer(const Handle &h) : ptr(0) {
  RefManager::GetSmartPointer(h, *this);
}
class HighProcessData {
public:
  char state[0x3e4];
  float fIdleTimer;
  char idleSettings[0x410 - 0x3e8];
  void *pIdleToPlay;
  char fileData[8];
  BSFixedString LoadingDynamicIdleFilename;
  unsigned hIdleTarget;
  char idleState[0x571 - 0x42c];
  bool bPickNewIdle, bSkipVoiceEndIdleStop;
};
class AIProcess {
public:
  void AddToProcedureIndexRunning(Actor *, int) throw();
  Handle GetGenericLocation() const throw();

private:
  void ProcessFleeNonCombat_High(Actor *) throw();

public:
  void *pMiddleLow, *pMiddleHigh;
  HighProcessData *pHigh;
  char packageState[0xa8 - 0x18];
  TESBoundObject *pItemBeingUsed;
  char targetState[0xbc - 0xb0];
  Handle hTarget;
};
class TESPackage : public TESForm {
public:
  unsigned iPackFlags;
  bool HasFlag(unsigned bit) const {
    return ((unsigned char)(iPackFlags >> bit) & 1) != 0;
  }
  unsigned char cPackType;
  char conditions[0x40 - 0x25];
  class PackageTarget *pPackTarg;
};
struct DialogueState {
  char state[0x40];
  unsigned mode;
};
class BGSSynchronizedAnimationManager {
public:
  bool IsReferenceInSynchronizedScene(Handle) const throw();
};
extern BGSSynchronizedAnimationManager *BSTSingletonSDMBase_pinstanceS_73;
extern DialogueState *BSTSingletonSDMBase_pinstanceS_57;
extern Actor *pPlayer_2;
extern unsigned BSUntypedPointerHandle_21_5_hNull, Main_iSceneIsComplex;
extern float fAIIdleWaitTimeComplexScene_uValue_str, fAIIdleWaitTime_uValue_str;
class ActionInput {
public:
  enum ACTIONPRIORITY { Normal = 2 };
  struct Data {
    union {
      float f;
      unsigned u;
    };
    Data(float value) : f(value) {}
  };

protected:
  ActionInput(ACTIONPRIORITY, TESObjectREFR *, BGSAction *, TESObjectREFR *,
              Data) throw();

public:
  virtual ~ActionInput() throw();
  virtual void *GetSourceContext() const;
  virtual void *GetTargetContext() const;
  virtual void *GetSourceObject() const;
  TESObjectREFR *spRef;
  TESObjectREFR *spTargetRef;
  BGSAction *pAction;
  unsigned ePriority;
  Data ActionData;
};
class ActionOutput {
public:
  ActionEventString AnimEvent, TargetAnimEvent;
  unsigned iResult;
  TESIdleForm *pSequence;
  const TESIdleForm *pAnimObjIdle;
  unsigned uiSequenceIndex;
  ActionOutput() throw()
      : iResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0) {}
};
class BGSActionData : public ActionInput, public ActionOutput {
public:
  virtual ~BGSActionData() throw() {}
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt() throw();
  unsigned uiFlags;
  BGSActionData(ACTIONPRIORITY priority, Actor *source, BGSAction *action,
                TESObjectREFR *target, Data data) throw()
      : ActionInput(priority, source, action, target, data), uiFlags(0) {}
};
class TESActionData : public BGSActionData {
public:
  virtual void *GetSourceContext() const;
  virtual void *GetTargetContext() const;
  virtual void *GetSourceObject() const;
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt() throw();
  TESActionData(ACTIONPRIORITY priority, Actor *source, BGSAction *action,
                TESObjectREFR *target, Data data) throw()
      : BGSActionData(priority, source, action, target, data) {}
};

class BGSDefaultObjectManager {
public:
  char formData[32];
  BGSAction *objects[394];
};
extern class TESPackage *AIProcess_GetPackageThatIsRunning_AIProcess_2(AIProcess *self) throw();
extern bool AIProcess_SetTargetForPackage(AIProcess *self, class Actor *apActor) throw();
extern bool Actor_IsKnockedOut(Actor const *self) throw();
extern bool Actor_IsKnockedDown(Actor const *self) throw();
extern class BGSDefaultObjectManager &BSTSingletonImplicit_BGSDefaultObjectManager_QInstance() throw();
extern bool BGSAnimationSystemUtils_RunActionOnActorGetFile(class Actor &arActor,
                          class TESActionData &arActionData,
                          class BSFixedString &arDynamicAnimationFilename,
                          bool abAllowActiveButReleasedRoots) throw();
__forceinline bool CanPlayIdle(AIProcess *process, Actor *actor) {
  if (!process->pHigh || (actor == pPlayer_2 && BSTSingletonSDMBase_pinstanceS_57->mode == 1))
    return false;
  BGSSynchronizedAnimationManager *manager = BSTSingletonSDMBase_pinstanceS_73;
  if (manager->IsReferenceInSynchronizedScene(actor->GetHandle()))
    return false;
  switch (actor->state.GetSitSleepState()) {
  case 0:
  case 3:
  case 7:
    break;
  default:
    return false;
  }
  return (actor->state.flags & 0x1e0000) != 0xc0000 &&
         !actor->IsAnimationBlocked() && !Actor_IsKnockedOut(actor) &&
         !Actor_IsKnockedDown(actor);
}

__forceinline void PlayIdle(AIProcess *process, Actor *actor) {
  const Handle invalid(BSUntypedPointerHandle_21_5_hNull);
  RefPointer hIdleTarget;
  RefManager::GetSmartPointer(invalid, hIdleTarget);
  {
    RefPointer packageTarget;
    RefManager::GetSmartPointer(process->hTarget, packageTarget);
    hIdleTarget = packageTarget;
  }
  TESObjectREFR *target = process->pItemBeingUsed
                              ? process->pItemBeingUsed->methods->GetReference(
                                    process->pItemBeingUsed)
                              : hIdleTarget.ptr;
  if (process->pHigh->bPickNewIdle) {
    BGSDefaultObjectManager &defaults = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
    TESActionData action(ActionInput::Normal, actor, defaults.objects[53],
                         target, ActionInput::Data(0));
    if (BGSAnimationSystemUtils_RunActionOnActorGetFile(*actor, action,
                      process->pHigh->LoadingDynamicIdleFilename, false) &&
        (action.pSequence || action.pAnimObjIdle)) {
      process->pHigh->bSkipVoiceEndIdleStop = false;
      process->pHigh->bPickNewIdle = false;
      float timer = Main_iSceneIsComplex ? fAIIdleWaitTimeComplexScene_uValue_str : fAIIdleWaitTime_uValue_str;
      if (process->pHigh)
        process->pHigh->fIdleTimer = timer;
      process->pHigh->pIdleToPlay = 0;
      process->pHigh->hIdleTarget = BSUntypedPointerHandle_21_5_hNull;
    } else {
      process->pHigh->bPickNewIdle = true;
    }
  }
}

class PackageTarget {
public:
  friend class AIProcess;

private:
  Handle GetTargReference() const throw();

public:
  int GetTargValue() const throw();
};
class FleePackage : public TESPackage {
public:
  void AddAvoidedRef(Handle) throw();
};
extern bool Actor_IsOverEncumbered(const Actor *) throw();
extern TESObjectREFR *AIProcess_SetLocationForPackage(AIProcess *, Actor *, bool) throw();
extern void AIProcess_SetTarget(AIProcess *, Actor *, const Handle &) throw();
extern unsigned TESPackage_GetLocationRadius(TESPackage *, Actor *) throw();
extern float TESObjectREFR_GetDistanceSqFromReference(const TESObjectREFR *, const TESObjectREFR *, bool,
                           bool, bool) throw();
extern void Actor_EndInterruptPackage(Actor *, bool) throw();
extern Handle BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_GetHandle(TESObjectREFR *) throw();
extern bool Actor_IsPathingComplete(const Actor *) throw();
extern void AIProcess_SetCurrentActionComplete(AIProcess *, bool) throw();
extern bool AIProcess_CheckforNewPackage(AIProcess *, Actor *, bool) throw();

// src: PC_PDB_2019 0x140e54a30
void AIProcess::ProcessFleeNonCombat_High(Actor *apActor) throw() {
  TESPackage *package = AIProcess_GetPackageThatIsRunning_AIProcess_2(this);
  if (Actor_IsOverEncumbered(apActor)) {
    AddToProcedureIndexRunning(apActor, 1);
    return;
  }
  RefPointer sptarget;
  RefManager::GetSmartPointer(hTarget, sptarget);
  if (!sptarget.ptr) {
    AIProcess_SetTargetForPackage(this, apActor);
    RefManager::GetSmartPointer(hTarget, sptarget);
  }
  AIProcess_SetLocationForPackage(this, apActor, false);
  PackageTarget *target = package->pPackTarg;
  if (!sptarget.ptr && target)
    AIProcess_SetTarget(this, apActor, target->GetTargReference());
  RefPointer sprefFleeTo(GetGenericLocation());
  if (!sptarget.ptr && !sprefFleeTo.ptr) {
    AddToProcedureIndexRunning(apActor, 1);
    return;
  }
  float toRadius = static_cast<float>(TESPackage_GetLocationRadius(package, apActor));
  float fromRadius =
      target ? static_cast<float>(target->GetTargValue()) : -1.0f;
  bool flee = sprefFleeTo.ptr
                  ? TESObjectREFR_GetDistanceSqFromReference(apActor, sprefFleeTo.ptr, false, false,
                                  true) > toRadius * toRadius
                  : TESObjectREFR_GetDistanceSqFromReference(apActor, sptarget.ptr, false, false, true) <
                        fromRadius * fromRadius;
  if (flee) {
    Actor_EndInterruptPackage(apActor, false);
    TESObjectREFR *from = sptarget.ptr;
    apActor->InitiateFlee(from, true, true, false, 0, sprefFleeTo.ptr,
                          fromRadius, toRadius);
    TESPackage *next = AIProcess_GetPackageThatIsRunning_AIProcess_2(this);
    if (from && next && next->cPackType == 0x16)
      static_cast<FleePackage *>(next)->AddAvoidedRef(BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_GetHandle(from));
  } else if (!Actor_IsPathingComplete(apActor)) {
    if (CanPlayIdle(this, apActor))
      PlayIdle(this, apActor);
  } else if (package->HasFlag(2) || package->HasFlag(1)) {
    AIProcess_SetCurrentActionComplete(this, true);
    AddToProcedureIndexRunning(apActor, 1);
    AIProcess_CheckforNewPackage(this, apActor, false);
  }
}
}   // namespace ns_AIProcess_ProcessFleeNonCombat_High

// @f4 0x140e59ac0
namespace ns_AIProcess_ProcessEatOneHour_High {
class Actor;

enum SIT_SLEEP_STATE
{
    SIT_SLEEP_STATE_NORMAL = 0,
    SIT_SLEEP_STATE_IS_SITTING = 3
};

// src: PC_PDB_2019 (ActorState is a base of Actor at +0x128; slot 36 is DoGetSitSleepState).
// Only the slot this function calls is named; the earlier slots keep the layout.
class ActorState
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual SIT_SLEEP_STATE DoGetSitSleepState() const;
};

inline ActorState* GetActorState(Actor* apActor)
{
    return (ActorState*)((char*)apActor + 0x128);
}

// src: PC_PDB_2019 (TESPackage vtable slot 74 is IsActorAtLocation).
class TESPackage
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual bool IsActorAtLocation(Actor* apActor, bool abUseSecond, float afRadius, bool abExact);
};

class AIProcess
{
public:
    TESPackage* GetPackageThatIsRunning();  // GetPackageThatIsRunning
    void SetCurrentActionComplete(bool abComplete);
    void SetProcedureIndexRunning(int aiIndex);

private:
    bool ProcessEatOneHour_High(Actor* apActor);
};

// src: PC_PDB_2019 0x140e59ac0
bool AIProcess::ProcessEatOneHour_High(Actor* apActor)
{
    TESPackage* pPackage = GetPackageThatIsRunning();
    if (!pPackage)
        return false;
    if (pPackage->IsActorAtLocation(apActor, false, -1.0f, false)
        || GetActorState(apActor)->DoGetSitSleepState() == SIT_SLEEP_STATE_IS_SITTING)
    {
        SetCurrentActionComplete(true);
        return false;
    }
    SetProcedureIndexRunning(0);
    return true;
}
}   // namespace ns_AIProcess_ProcessEatOneHour_High

// @f4 0x140e5aea0
namespace ns_AIProcess_ProcessSurfaceOneHour_High {
// AIProcess::ProcessSurfaceOneHour_High  // src: PDB 1.10.155

extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

// BSPathingRequest // src: PDB 1.10.155
struct PathingRequest
{
    virtual void Destroy(int) = 0;  // +0x00 (deleting destructor)
    volatile long uiRefCount;       // +0x08
    unsigned char pad_0x0C[0x7C];
    float fZDelta;                  // +0x88 (Goal.fZDelta)
};

float __fastcall TESObjectREFR_GetRelevantWaterHeight(Actor*);
void __fastcall MemoryManager_UpdateInitState(unsigned char*, unsigned*);
void* __fastcall MemoryManager_Allocate(void*, unsigned __int64, unsigned int, bool);
PathingRequest* __fastcall PathingRequest_ctor_void(void*);
void* __fastcall TESObjectREFR_GetWorldSpace(Actor*);
void __fastcall Actor_BuildRequest_Actor_2(Actor*, PathingRequest**, NiPoint3*, void*, void*, float, void*, bool);
void __fastcall Actor_SetPathfindingGoal_Actor(Actor*, PathingRequest**);
void __fastcall AIProcess_ClearRunOncePackage(void*, Actor*);

void __fastcall AIProcess_ProcessSurfaceOneHour_High(void* this_, Actor* apActor)
{
    if (apActor == nullptr)
        return;

    NiPoint3 surfacepos = apActor->data.Location;
    surfacepos.z = TESObjectREFR_GetRelevantWaterHeight(apActor) + 25.0f;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    PathingRequest* request;
    void* memory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x140, 0, false);
    if (memory != nullptr)
    {
        request = PathingRequest_ctor_void(memory);
        if (request != nullptr)
            _InterlockedIncrement(&request->uiRefCount);
    }
    else
    {
        request = nullptr;
    }
    PathingRequest* apActora = request;
    if (request != nullptr)
        _InterlockedIncrement(&request->uiRefCount);

    void* parentCell = apActor->pParentCell;
    void* worldSpace = TESObjectREFR_GetWorldSpace(apActor);
    Actor_BuildRequest_Actor_2(apActor, &apActora, &surfacepos, parentCell, worldSpace, 25.0f, nullptr, false);

    PathingRequest* v10 = apActora;
    if (apActora != nullptr && _InterlockedDecrement(&apActora->uiRefCount) == 0)
        v10->Destroy(1);

    request->fZDelta = 25.0f;
    PathingRequest* goal = request;
    _InterlockedIncrement(&goal->uiRefCount);
    Actor_SetPathfindingGoal_Actor(apActor, &goal);
    PathingRequest* v11 = goal;
    if (goal != nullptr && _InterlockedDecrement(&goal->uiRefCount) == 0)
        v11->Destroy(1);

    AIProcess_ClearRunOncePackage(this_, apActor);

    if (_InterlockedDecrement(&request->uiRefCount) == 0)
        request->Destroy(1);
}
}   // namespace ns_AIProcess_ProcessSurfaceOneHour_High

// @f4 0x140e5b540
namespace ns_AIProcess_ProcessClearPowerArmorExit_High {
class IMovementParameters {
public:
  virtual ~IMovementParameters() throw();
  long refCount;
};
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
  BSTSmartPointer(T *value) : ptr(value) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  template <class U>
  BSTSmartPointer(const BSTSmartPointer<U, Policy> &rhs) : ptr(rhs.ptr) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  ~BSTSmartPointer() throw() {
    T *old = ptr;
    if (old && !_InterlockedDecrement(&old->refCount))
      delete old;
  }
  BSTSmartPointer &operator=(const BSTSmartPointer &rhs) throw() {
    T *old = ptr;
    T *value = rhs.ptr;
    if (value != old) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old && !_InterlockedDecrement(&old->refCount))
        delete old;
    }
    return *this;
  }
};
class BSPathingRequest {
public:
  virtual ~BSPathingRequest() throw();
  long refCount;
  char pathData[0x100 - 12];
  BSTSmartPointer<IMovementParameters> spDefaultParameters;
  char meanderSettingsAndOptions[0x140 - 0x108];
  bool IsValid() const throw();
};
void *AllocateDefaultAlignedBytes(size_t) throw();
class PathingRequest : public BSPathingRequest {
public:
  static void *operator new(size_t size) throw() {
    return AllocateDefaultAlignedBytes(size);
  }
  PathingRequest() throw();
};
class TESWorldSpace;
class TESObjectCELL;
class ExtraDataList {
public:
  char GetPowerArmorState() const throw();
};
class TESObjectREFR {
public:
  char referenceData[0xb8];
  TESObjectCELL *parentCell;
  char orientation[0x10];
  NiPoint3 location;
  char bounds[0x100 - 0xdc];
  ExtraDataList *extraList;
  TESWorldSpace *GetWorldspace() throw();
};
class BSPathingAvoidNodeArray;
class Actor : public TESObjectREFR {
public:
  void StopMoving(float) throw();
  void BuildRequest(const BSTSmartPointer<BSPathingRequest> &, const NiPoint3 &,
                    TESObjectCELL *, TESWorldSpace *, float,
                    BSPathingAvoidNodeArray *, bool) throw();
  void
  MakeMovementParametersWalk(BSTSmartPointer<IMovementParameters> &) throw();
  bool SetPathfindingGoal(const BSTSmartPointer<BSPathingRequest> &) throw();
};
extern bool Actor_GetCurrentPathingRequest(const Actor *,
                          BSTSmartPointer<BSPathingRequest> &) throw();
extern bool Actor_IsPathingComplete(const Actor *) throw();
extern bool Actor_DidPathingFail(const Actor *) throw();
namespace PowerArmor {
bool IsExitLocationClear(const Actor &, TESObjectREFR **) throw();
void SwitchFromPowerArmorStart(Actor &) throw();
} // namespace PowerArmor
class Pathing {
public:
  bool FindPointOnNavMesh(TESWorldSpace *, TESObjectCELL *, const NiPoint3 &,
                          float, NiPoint3 *) throw();
};
extern Pathing *BSTSingletonSDMBase_pinstanceS_3;
class AIProcess {
public:
  void AddToProcedureIndexRunning(Actor *, int) throw();

private:
  void ProcessClearPowerArmorExit_High(Actor *apActor);
};

// src: PC_PDB_2019 0x140e5b540
void AIProcess::ProcessClearPowerArmorExit_High(Actor *apActor) {
  if (!apActor)
    return;
  char state = apActor->extraList->GetPowerArmorState();
  if (state == 6 || state == 7 || state == 0)
    AddToProcedureIndexRunning(apActor, 1);
  else if (state <= 2) {
    TESObjectREFR *prefInWay = 0;
    BSTSmartPointer<BSPathingRequest> spcurrentPathRequest;
    Actor_GetCurrentPathingRequest(apActor, spcurrentPathRequest);
    if (PowerArmor::IsExitLocationClear(*apActor, &prefInWay)) {
      apActor->StopMoving(1.0f);
      PowerArmor::SwitchFromPowerArmorStart(*apActor);
    } else if (!spcurrentPathRequest.ptr ||
               !spcurrentPathRequest.ptr->IsValid() || Actor_IsPathingComplete(apActor) ||
               Actor_DidPathingFail(apActor)) {
      NiPoint3 gotoPoint;
      Pathing *pathing = BSTSingletonSDMBase_pinstanceS_3;
      TESObjectCELL *cell = apActor->parentCell;
      pathing->FindPointOnNavMesh(apActor->GetWorldspace(), cell,
                                  apActor->location, 200.0f, &gotoPoint);
      BSTSmartPointer<PathingRequest> request(new PathingRequest);
      {
        BSTSmartPointer<BSPathingRequest> baseRequest(request);
        TESObjectCELL *goalCell = apActor->parentCell;
        apActor->BuildRequest(baseRequest, gotoPoint, goalCell,
                              apActor->GetWorldspace(), -1.0f, 0, false);
      }
      BSTSmartPointer<IMovementParameters> spparameters;
      apActor->MakeMovementParametersWalk(spparameters);
      request.ptr->spDefaultParameters = spparameters;
      apActor->SetPathfindingGoal(request);
    }
  }
}
}   // namespace ns_AIProcess_ProcessClearPowerArmorExit_High

// @f4 0x140e5c830
namespace ns_AIProcess_ProcessGreetDead_High {
// AIProcess::ProcessGreetDead_High  // src: PC_PDB_2019 0x140e5c830

struct Actor;
struct TESObjectREFR;
struct BGSDialogueBranch;

struct NiRefObject  // src: PDB 1.10.155
{
    void* __vftable;
    volatile long m_uiRefCount;  // src: PDB 1.10.155

    void DecRefHandle()  // src: F4SE
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
        {
            void** vtable = static_cast<void**>(__vftable);
            ((void(__fastcall*)(NiRefObject*))vtable[1])(this);
        }
    }
};

struct TESObjectREFR  // src: PDB 1.10.155
{
    void* __vftable;
    unsigned char pad08[0x12];
    unsigned char cFormType;  // src: PDB 1.10.155
    unsigned char formTail[5];
    NiRefObject BSHandleRefObject;  // src: PDB 1.10.155
    unsigned char pad30[0x384 - 0x30];
    unsigned int hDialogueItemTarget;  // src: PDB 1.10.155
};

struct BSPointerHandleSmartPointer  // src: PDB 1.10.155
{
    TESObjectREFR* m_pObject;
};

struct HighProcessData  // src: PDB 1.10.155
{
    unsigned char pad00[0x570];
    unsigned char bIgnoreGreetDead;
};

class AIProcess  // src: PC_PDB_2019 0x140e5c830
{
public:
    void* pMiddleLow;  // src: PDB 1.10.155
    void* pMiddleHigh;  // src: PDB 1.10.155
    HighProcessData* pHigh;  // src: PDB 1.10.155
    unsigned char pad18[0xbc - 0x18];
    unsigned int hTarget;  // src: PDB 1.10.155

private:
    void ProcessGreetDead_High(Actor* apActor);  // src: PC_PDB_2019 0x140e5c830
};

extern unsigned __int64 pPlayer_2;
extern float fDeadReactionDistance_uValue_str;

extern "C" {
bool __fastcall PlayerCharacter_IsSleepingorResting(void* apThis);  // PlayerCharacter::IsSleepingorResting
void __fastcall Actor_EndInterruptPackage(Actor* apActor, bool aSkip);  // Actor::EndInterruptPackage
void __declspec(noalias) __fastcall BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(const void* apHandle, BSPointerHandleSmartPointer* spOut);  // GetSmartPointer
bool __fastcall AIProcess_SetTargetForPackage(AIProcess* apThis, Actor* apActor);  // AIProcess::SetTargetForPackage
void __fastcall AIProcess_AddToProcedureIndexRunning(AIProcess* apThis, Actor* apActor, int aIndex);  // AIProcess::AddToProcedureIndexRunning
float __fastcall TESObjectREFR_GetDistanceSqFromReference(TESObjectREFR* apThis, TESObjectREFR* apTarget, bool aCheck1, bool aCheck2, bool aCheck3);  // TESObjectREFR::GetDistanceSqFromReference
unsigned int* __fastcall TESObjectREFR_GetHandle(TESObjectREFR* apThis, unsigned int* apOut);  // TESObjectREFR::GetHandle
bool __fastcall AIProcess_GetCurrentActionComplete(AIProcess* apThis);  // AIProcess::GetCurrentActionComplete
bool __fastcall AIProcess_ProcessGreet_AIProcess_High(AIProcess* apThis, Actor* apActor, int aType, int aSubType, TESObjectREFR* apTarget, BGSDialogueBranch* apBranch, bool a1, bool a2, bool a3, bool a4);  // AIProcess::ProcessGreet
void __fastcall AIProcess_SetCurrentActionComplete(AIProcess* apThis, bool aComplete);  // AIProcess::SetCurrentActionComplete
bool __fastcall AIProcess_StopCurrentIdle(AIProcess* apThis, Actor* apActor, bool a1, bool a2);  // AIProcess::StopCurrentIdle
}

void AIProcess::ProcessGreetDead_High(Actor* apActor)  // src: PC_PDB_2019 0x140e5c830
{
    if (PlayerCharacter_IsSleepingorResting(reinterpret_cast<void*>(pPlayer_2)))
    {
        Actor_EndInterruptPackage(apActor, false);
        return;
    }

    BSPointerHandleSmartPointer sptarget;
    sptarget.m_pObject = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&hTarget, &sptarget);
    if (sptarget.m_pObject == nullptr)
        AIProcess_SetTargetForPackage(this, apActor);

    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&hTarget, &sptarget);
    TESObjectREFR* target = sptarget.m_pObject;
    if (target == nullptr)
    {
        AIProcess_AddToProcedureIndexRunning(this, apActor, 1);
        return;
    }

    Actor* greetTarget = target->cFormType == 0x41 ? reinterpret_cast<Actor*>(target) : nullptr;
    if (greetTarget != nullptr)
    {
        float maxDistance = fDeadReactionDistance_uValue_str;
        float distanceSq = TESObjectREFR_GetDistanceSqFromReference(reinterpret_cast<TESObjectREFR*>(apActor), reinterpret_cast<TESObjectREFR*>(greetTarget), false, false, true);
        if (distanceSq > maxDistance * maxDistance)
            goto addProcedure;

        unsigned int handleBits;
        unsigned int* handle = TESObjectREFR_GetHandle(reinterpret_cast<TESObjectREFR*>(apActor), &handleBits);
        if (reinterpret_cast<TESObjectREFR*>(greetTarget)->hDialogueItemTarget == *handle)
        {
            AIProcess_StopCurrentIdle(this, apActor, false, true);
        }
        else
        {
            if (!AIProcess_GetCurrentActionComplete(this))
            {
                AIProcess_ProcessGreet_AIProcess_High(this, apActor, 7, 85, target, nullptr, false, false, false, false);
                AIProcess_SetCurrentActionComplete(this, true);
                goto releaseTarget;
            }
            HighProcessData* high = pHigh;
            if (high != nullptr && high->bIgnoreGreetDead)
                goto releaseTarget;
            AIProcess_StopCurrentIdle(this, apActor, false, true);
        }
    }

addProcedure:
    AIProcess_AddToProcedureIndexRunning(this, apActor, 1);

releaseTarget:
    target->BSHandleRefObject.DecRefHandle();
}
}   // namespace ns_AIProcess_ProcessGreetDead_High

// @f4 0x140e5ca00
namespace ns_AIProcess_ProcessGuardInit {
extern "C" void  AIProcess_ProcessGuardStartTravelToLocation(void* self, void* arg2);
extern "C" float fWarningTimer_uValue_str;
extern "C" float real_3dcccccd;

// src: reasoned name
struct Out
{
    uint8_t m_auGap00[0x10];
    union
    {
        uint64_t m_uField10;  // 0x10
        struct
        {
            uint32_t m_uLo;
            float    m_fField14;  // 0x14
        };
    };
};

// src: reasoned name
void AIProcess_ProcessGuardInit(void* self, void* arg2, Out* out)
{
    AIProcess_ProcessGuardStartTravelToLocation(self, arg2);
    struct Zero { uint64_t m_v; };
    Zero zero = Zero();
    out->m_uField10 = zero.m_v;
    out->m_fField14 = fWarningTimer_uValue_str - real_3dcccccd;
}
}   // namespace ns_AIProcess_ProcessGuardInit

// @f4 0x140e5d4b0
namespace ns_AIProcess_ProcessMountHorse_High {
extern "C" long _InterlockedDecrement(volatile long* addend);

extern unsigned __int64 tes_2;  // src: PDB 1.10.155 -- tes

struct Actor;
class AIProcess;
struct TESForm;

// TBO_InstanceData  // src: PDB 1.10.155
struct TBO_InstanceData
{
    void** __vftable;
    volatile long refCount;  // BSIntrusiveRefCounted
};

// BSTSmartPointer<TBO_InstanceData>  // src: PDB 1.10.155
struct TBOInstancePtr
{
    TBO_InstanceData* pPtr;
};

// BGSObjectInstanceT<TESObjectARMO>  // src: PDB 1.10.155
struct BGSObjectInstanceT
{
    void* pad0;
    TBOInstancePtr spInstanceData;
};

// The head of the object returned by GetCurrentShield.  // src: PDB 1.10.155
struct ShieldResult
{
    TESForm* pObject;
};

// An entry of the loaded-subgraph array (0x20 bytes each).  // src: PDB 1.10.155
struct SubgraphEntry
{
    unsigned char data[0x20];
};

// MiddleHighProcessData  // src: PDB 1.10.155
struct MiddleHighProcessData
{
    char pad0[0xd0];
    NiPoint3 ActorMountPosition;  // 0xd0
    char pad1[0x2b8 - 0xd0 - sizeof(NiPoint3)];
    SubgraphEntry* SubGraphHandleA_pBuffer;  // 0x2b8
};

// IKeywordFormBase  // src: PDB 1.10.155
struct IKeywordFormBase
{
    void** __vftable;
};

// Weapon state bitfield at offset 0x134.  // src: PDB 1.10.155
struct WeaponStateBits
{
    unsigned int unused0 : 1;
    unsigned int nWeaponState : 3;
    unsigned int unused1 : 28;
};

// Actor  // src: PDB 1.10.155
struct Actor
{
    void** __vftable;  // 0x00
    char pad0[0x1a - 0x08];
    unsigned char cFormType;  // 0x1a
    char pad1[0x50 - 0x1b];
    IKeywordFormBase keywordForm;  // 0x50
    char pad2[0xb8 - 0x58];
    void* pParentCell;  // 0xb8
    char pad3[0x134 - 0xc0];
    WeaponStateBits weaponBits;  // 0x134
};

// AIProcess  // src: PDB 1.10.155
class AIProcess
{
public:
    void* pMiddleLow;                 // 0x00
    MiddleHighProcessData* pMiddleHigh;  // 0x08

    void ProcessMountHorse_High(Actor* apActor, Actor* apTarget);
};

int TES_GetCellPriority(unsigned __int64 tes, void* cell, void* unused);                       // TES::GetCellPriority  // src: PDB 1.10.155
void* InteractionUtils_GetPassengerMountKeyword();                                                                    // InteractionUtils::GetPassengerMountKeyword  // src: PDB 1.10.155
bool PassengerInteraction_ActorsGettingOnOrOff(Actor* apTarget);                                                      // PassengerInteraction::ActorsGettingOnOrOff  // src: PDB 1.10.155
void Actor_HideShield(Actor* apActor, bool hide);                                            // Actor::HideShield  // src: PDB 1.10.155
void Actor_InitiateMountPackage(Actor* apActor, Actor* apTarget);                                      // Actor::InitiateMountPackage  // src: PDB 1.10.155
ShieldResult* Actor_GetCurrentShield(Actor* apActor, BGSObjectInstanceT* out);                    // Actor::GetCurrentShield  // src: PDB 1.10.155
bool Actor_Mount(Actor* apActor, Actor* apTarget, bool instant);                        // Actor::Mount  // src: PDB 1.10.155
void AIProcess_AddToProcedureIndexRunning(AIProcess* apProc, Actor* apActor, unsigned int auIndex);              // AIProcess::AddToProcedureIndexRunning  // src: PDB 1.10.155
bool BGSAnimationSystemUtils_IsAnimationSubGraphLoaded(Actor* apActor, const void* apSubgraphs, int* apriority);              // BGSAnimationSystemUtils::IsAnimationSubGraphLoaded  // src: PDB 1.10.155

typedef void (__fastcall* DrawWeaponFn)(Actor*, bool);
typedef void (__fastcall* SetPositionFn)(Actor*, NiPoint3*, bool);
typedef bool (__fastcall* HasKeywordFn)(IKeywordFormBase*, const void*, void*);

// AIProcess::ProcessMountHorse_High  // src: PDB 1.10.155
void AIProcess::ProcessMountHorse_High(Actor* apActor, Actor* apTarget)
{
    if (apTarget == nullptr)
        return;
    if (apActor == nullptr)
        return;

    Actor* pHorse = apTarget->cFormType == 65 ? apTarget : nullptr;
    if (pHorse == nullptr)
        return;

    void* parentCell = apActor->pParentCell;
    int priority = TES_GetCellPriority(tes_2, parentCell, nullptr);

    int weaponState = (int)apActor->weaponBits.nWeaponState;
    if (weaponState >= 3)
    {
        ((DrawWeaponFn)apActor->__vftable[0x648 / 8])(apActor, false);
        return;
    }
    if (weaponState != 0)
        return;

    if (!BGSAnimationSystemUtils_IsAnimationSubGraphLoaded(apActor, (const void*)((char*)this->pMiddleHigh->SubGraphHandleA_pBuffer + 0xc0), &priority))
        return;

    const void* keyword = InteractionUtils_GetPassengerMountKeyword();
    if (((HasKeywordFn)pHorse->keywordForm.__vftable[1])(&pHorse->keywordForm, keyword, nullptr)
        && PassengerInteraction_ActorsGettingOnOrOff(pHorse))
        return;

    BGSObjectInstanceT shield;
    ShieldResult* shieldData = Actor_GetCurrentShield(apActor, &shield);
    TBO_InstanceData* inst = shield.spInstanceData.pPtr;
    TESForm* shieldObject = shieldData->pObject;
    if (inst != nullptr && _InterlockedDecrement(&inst->refCount) == 0)
        ((void (__fastcall*)(TBO_InstanceData*, int))inst->__vftable[0])(inst, 1);
    if (shieldObject != nullptr)
        Actor_HideShield(apActor, true);

    ((SetPositionFn)apActor->__vftable[0x650 / 8])(apActor, &this->pMiddleHigh->ActorMountPosition, true);

    if (Actor_Mount(apActor, pHorse, false))
        AIProcess_AddToProcedureIndexRunning(this, apActor, 1);
    else
        Actor_InitiateMountPackage(apActor, pHorse);
}
}   // namespace ns_AIProcess_ProcessMountHorse_High

// @f4 0x140e5d640
namespace ns_AIProcess_ProcessDismountHorse_High {
struct RefObject
{
    struct Table
    {
        void* slot0;
        void (*DeleteThis)(RefObject* object);
    };
    const Table* vtable;
    volatile long refCount;
    uint32_t unk0c;
};

struct Entity
{
    uint8_t unk00[0x20];
    RefObject refBase;
    uint8_t unk30[0x104];
    uint32_t flags;
};

struct Manager;
struct Key;

extern Key* TESObjectREFR_pPlayerRefr;

bool Actor_GetMount(Key* key, Entity** entity);
bool Actor_IsDismountable(Entity* entity);
void Actor_Dismount(Key* key, int32_t flag);
void AIProcess_AddToProcedureIndexRunning(Manager* manager, Key* key, int32_t flag);

struct EntityRef
{
    Entity* entity;

    void Release()
    {
        if (entity)
        {
            RefObject* base = &entity->refBase;
            if ((_InterlockedDecrement(&base->refCount) & 0x3ff) == 0)
            {
                base->vtable->DeleteThis(base);
            }
        }
    }
};

// Detaches the key from the manager unless its entity exists, differs from the default key and is not flagged.
void AIProcess_ProcessDismountHorse_High(Manager* manager, Key* key)
{
    EntityRef ref;
    ref.entity = 0;
    if (!Actor_GetMount(key, &ref.entity) || key == TESObjectREFR_pPlayerRefr || Actor_IsDismountable(ref.entity))
    {
        Actor_Dismount(key, 0);
        AIProcess_AddToProcedureIndexRunning(manager, key, 1);
        if (ref.entity)
        {
            ref.entity->flags &= ~0x20u;
        }
    }
    ref.Release();
}
}   // namespace ns_AIProcess_ProcessDismountHorse_High

// @f4 0x140e5e6f0
namespace ns_AIProcess_ProcessWarning_High {
class BSFixedString {
public:
  const char *data;
  BSFixedString() throw();
  ~BSFixedString() throw();
};
class TESIdleForm;
class BGSAction;
class TESObjectREFR;
class AIProcess;
class Actor;
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis() throw();
  volatile long refCount;
  void release() throw() {
    unsigned count = _InterlockedDecrement(&refCount);
    if (!(count & 0x3ff))
      DeleteThis();
  }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Base> class BSPointerHandle : public Base {
public:
  explicit BSPointerHandle(unsigned v) { this->value = v; }
  BSPointerHandle(const BSPointerHandle &other) { this->value = other.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> Handle;
class TESForm {
public:
  virtual ~TESForm();
  char formIdentity[0x12];
  unsigned char formType;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  Handle GetHandle() throw();
};
class ActorState {
public:
  void **vtable;
  unsigned flags;
  unsigned GetSitSleepState() {
    return reinterpret_cast<unsigned (*)(ActorState *)>(vtable[36])(this);
  }
};
class Actor : public TESObjectREFR {
public:
  char referenceData[0x128 - 0x30];
  ActorState state;
  char animationData[0x2d0 - 0x138];
  unsigned boolBits;
  char processState[0x300 - 0x2d4];
  AIProcess *currentProcess;
  char actorData[0x43c - 0x308];
  unsigned moreFlags;
  bool IsTrespassing() const { return (moreFlags >> 12) & 1; }
  bool IsAnimationBlocked() const { return (boolBits >> 31) & 1; }
  void FaceTarget(TESObjectREFR *target) {
    reinterpret_cast<void (*)(Actor *, TESObjectREFR *)>(
        (*reinterpret_cast<void ***>(this))[97])(this, target);
  }
};
class TESBoundObject {
public:
  struct Methods {
    void *formMethods[51];
    TESObjectREFR *(*GetReference)(TESBoundObject *);
  } *methods;
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->release();
    }
  }
  NiPointer &operator=(const NiPointer &rhs) {
    if (ptr != rhs.ptr) {
      T *old = ptr;
      if (rhs.ptr)
        _InterlockedIncrement(&rhs.ptr->refCount);
      ptr = rhs.ptr;
      if (old)
        old->release();
    }
    return *this;
  }
};
typedef NiPointer<TESObjectREFR> RefPointer;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut) throw() {
    unsigned value = aHandle.value;
    if (!value) {
      spSmartPointerOut.Set(0);
    } else {
      unsigned index = value & 0x1fffff;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      spSmartPointerOut.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) ||
          ((entry.state ^ value) & 0x3e00000) != 0 ||
          (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) !=
              index) {
        aHandle.value = 0;
        spSmartPointerOut.Set(0);
      }
    }
    return spSmartPointerOut.ptr != 0;
  }
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut) throw() {
    unsigned value = aHandle.value;
    if (!value) {
      spSmartPointerOut.Set(0);
    } else {
      unsigned index = value & 0x1fffff;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      spSmartPointerOut.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) ||
          ((entry.state ^ value) & 0x3e00000) != 0 ||
          (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) !=
              index) {
        spSmartPointerOut.Set(0);
      }
    }
    return spSmartPointerOut.ptr != 0;
  }
};

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefManager;
class HighProcessData {
public:
  char state[0x3e4];
  float idleTimer;
  char idleSettings[0x410 - 0x3e8];
  void *currentIdle;
  char fileData[8];
  BSFixedString dynamicIdleFilename;
  unsigned idleTarget;
  char idleState[0x571 - 0x42c];
  bool bPlayIdle, bIdleStarted;
};
class AIProcess {
  void ProcessWarning_High(Actor *) throw();

public:
  void *pMiddleLow, *pMiddleHigh;
  HighProcessData *pHigh;
  char packageState[0xa8 - 0x18];
  TESBoundObject *pItemBeingUsed;
  char targetState[0xbc - 0xb0];
  Handle hTarget;
};
class TESPackage {
public:
  char formState[0x24];
  unsigned char type;
};
class TrespassPackage : public TESPackage {
public:
  char warningData[0xc8 - 0x25];
  float warningTimer;
};
struct DialogueState {
  char state[0x40];
  unsigned mode;
};
class BGSSynchronizedAnimationManager {
public:
  bool IsReferenceInSynchronizedScene(Handle) const throw();
};
extern BGSSynchronizedAnimationManager *BSTSingletonSDMBase_pinstanceS_73;
extern DialogueState *BSTSingletonSDMBase_pinstanceS_57;
extern Actor *pPlayer_2;
extern unsigned BSUntypedPointerHandle_21_5_hNull, Main_iSceneIsComplex;
extern float fAIIdleWaitTimeComplexScene_uValue_str, fAIIdleWaitTime_uValue_str, fAITrespassWarningTimer_uValue_str;
extern __declspec(thread) void *Script_pCrimeVictim;
class ActionInput {
public:
  enum ACTIONPRIORITY { Normal = 2 };
  struct Data {
    union {
      float f;
      unsigned u;
    };
    Data(float value) : f(value) {}
  };

protected:
  ActionInput(ACTIONPRIORITY, TESObjectREFR *, BGSAction *, TESObjectREFR *,
              Data) throw();

public:
  virtual ~ActionInput() throw();
  virtual void *GetSourceContext() const;
  virtual void *GetTargetContext() const;
  virtual void *GetSourceObject() const;
  TESObjectREFR *spRef;
  TESObjectREFR *spTargetRef;
  BGSAction *pAction;
  unsigned ePriority;
  Data ActionData;
};
class ActionOutput {
public:
  BSFixedString AnimEvent, TargetAnimEvent;
  unsigned iResult;
  TESIdleForm *pSequence;
  const TESIdleForm *pAnimObjIdle;
  unsigned uiSequenceIndex;
  ActionOutput() throw()
      : iResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0) {}
};
class BGSActionData : public ActionInput, public ActionOutput {
public:
  virtual ~BGSActionData() throw() {}
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt() throw();
  unsigned uiFlags;
  BGSActionData(ACTIONPRIORITY priority, Actor *source, BGSAction *action,
                TESObjectREFR *target, Data data) throw()
      : ActionInput(priority, source, action, target, data), uiFlags(0) {}
};
class TESActionData : public BGSActionData {
public:
  virtual void *GetSourceContext() const;
  virtual void *GetTargetContext() const;
  virtual void *GetSourceObject() const;
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt() throw();
  TESActionData(ACTIONPRIORITY priority, Actor *source, BGSAction *action,
                TESObjectREFR *target, Data data) throw()
      : BGSActionData(priority, source, action, target, data) {}
};

class BGSDefaultObjectManager {
public:
  char formData[32];
  BGSAction *objects[394];
};
class BGSDialogueBranch;
extern class TESPackage *AIProcess_GetPackageThatIsRunning_AIProcess_2(AIProcess *self) throw();
extern bool AIProcess_SetTargetForPackage(AIProcess *self, class Actor *apActor) throw();
extern bool Actor_IsKnockedOut(Actor const *self) throw();
extern bool Actor_IsKnockedDown(Actor const *self) throw();
extern class BGSDefaultObjectManager &BSTSingletonImplicit_BGSDefaultObjectManager_QInstance() throw();
extern bool BGSAnimationSystemUtils_RunActionOnActorGetFile(class Actor &arActor,
                          class TESActionData &arActionData,
                          class BSFixedString &arDynamicAnimationFilename,
                          bool abAllowActiveButReleasedRoots) throw();
extern bool AIProcess_ProcessGreet_AIProcess_High(AIProcess *self, class Actor *apActor, int aeType,
                          int aeSubtype, class TESObjectREFR *apTarget,
                          class BGSDialogueBranch *apBranch, bool abForceSub,
                          bool abStop, bool abQue, bool abSayCallBack) throw();
extern void TrespassPackage_ModWarning(TrespassPackage *self, int ainumb) throw();
extern void AIProcess_AddToProcedureIndexRunning(AIProcess *self, class Actor *apActor,
                          int ainumb) throw();

__forceinline bool CanPlayWarningIdle(AIProcess *process, Actor *actor) {
  if (!process->pHigh || (actor == pPlayer_2 && BSTSingletonSDMBase_pinstanceS_57->mode == 1))
    return false;
  BGSSynchronizedAnimationManager *manager = BSTSingletonSDMBase_pinstanceS_73;
  if (manager->IsReferenceInSynchronizedScene(actor->GetHandle()))
    return false;
  switch (actor->state.GetSitSleepState()) {
  case 0:
  case 3:
  case 7:
    break;
  default:
    return false;
  }
  return (actor->state.flags & 0x1e0000) != 0xc0000 &&
         !actor->IsAnimationBlocked() && !Actor_IsKnockedOut(actor) &&
         !Actor_IsKnockedDown(actor);
}

__forceinline void PlayWarningIdle(AIProcess *process, Actor *actor) {
  const Handle invalid(BSUntypedPointerHandle_21_5_hNull);
  RefPointer idleTarget;
  RefManager::GetSmartPointer(invalid, idleTarget);
  {
    RefPointer packageTarget;
    RefManager::GetSmartPointer(process->hTarget, packageTarget);
    idleTarget = packageTarget;
  }
  TESObjectREFR *target = process->pItemBeingUsed
                              ? process->pItemBeingUsed->methods->GetReference(
                                    process->pItemBeingUsed)
                              : idleTarget.ptr;
  if (process->pHigh->bPlayIdle) {
    BGSDefaultObjectManager &defaults = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
    TESActionData action(ActionInput::Normal, actor, defaults.objects[93],
                         target, ActionInput::Data(0));
    if (BGSAnimationSystemUtils_RunActionOnActorGetFile(*actor, action, process->pHigh->dynamicIdleFilename,
                      false) &&
        (action.pSequence || action.pAnimObjIdle)) {
      process->pHigh->bIdleStarted = false;
      process->pHigh->bPlayIdle = false;
      float timer = Main_iSceneIsComplex ? fAIIdleWaitTimeComplexScene_uValue_str : fAIIdleWaitTime_uValue_str;
      if (process->pHigh)
        process->pHigh->idleTimer = timer;
      process->pHigh->currentIdle = 0;
      process->pHigh->idleTarget = BSUntypedPointerHandle_21_5_hNull;
    } else {
      process->pHigh->bPlayIdle = true;
    }
  }
}

// src: PC_PDB_2019 0x140e5e6f0
void AIProcess::ProcessWarning_High(Actor *apActor) throw() {
  TESPackage *package = AIProcess_GetPackageThatIsRunning_AIProcess_2(this);
  RefPointer sptarget;
  RefManager::GetSmartPointer(hTarget, sptarget);
  if (!sptarget.ptr) {
    AIProcess_SetTargetForPackage(this, apActor);
    RefManager::GetSmartPointer(hTarget, sptarget);
    if (!sptarget.ptr)
      return;
  }
  Actor *target =
      sptarget.ptr->formType == 0x41 ? static_cast<Actor *>(sptarget.ptr) : 0;
  if (!target)
    return;
  if (package && package->type == 0x17) {
    TrespassPackage *trespass = static_cast<TrespassPackage *>(package);
    if (target->IsTrespassing()) {
      if (trespass->warningTimer <= 0.0f) {
        Script_pCrimeVictim = 0;
        apActor->FaceTarget(0);
        if (CanPlayWarningIdle(this, apActor))
          PlayWarningIdle(this, apActor);
        AIProcess_ProcessGreet_AIProcess_High(this, apActor, 3, 0x39, pPlayer_2, 0, false, false,
                      false, false);
        trespass->warningTimer += fAITrespassWarningTimer_uValue_str;
        TrespassPackage_ModWarning(trespass, 1);
        AIProcess_AddToProcedureIndexRunning(this, apActor, -1);
      }
      return;
    }
  } else {
    apActor->FaceTarget(0);
    int subtype = 0x31;
    if (package && package->type == 0x22)
      subtype = 0x2e;
    AIProcess_ProcessGreet_AIProcess_High(apActor->currentProcess, apActor, 3, subtype, target, 0,
                  false, false, true, false);
  }
  AIProcess_AddToProcedureIndexRunning(this, apActor, 1);
}
}   // namespace ns_AIProcess_ProcessWarning_High

// @f4 0x140e601b0
namespace ns_AIProcess_ProcessSleepOneHour_High {
extern "C" float real_bf800000;

struct Interface {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual int unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual bool unk250(void* arg, int zero, float value, bool flag);
};

struct Context {
    uint8_t unk000[0x128];
    Interface target;
};

Interface* AIProcess_GetPackageThatIsRunning_AIProcess_2(void* owner, Context* context);
void AIProcess_SetProcedureIndexRunning(void* owner, int zero);
void AIProcess_SetCurrentActionComplete(void* owner, bool flag);

bool AIProcess_ProcessSleepOneHour_High(void* owner, Context* context)
{
    Interface* obj = AIProcess_GetPackageThatIsRunning_AIProcess_2(owner, context);
    if (obj == 0)
        return false;
    if (obj->unk250(context, 0, real_bf800000, false) || context->target.unk120() == 7)
    {
        AIProcess_SetCurrentActionComplete(owner, true);
        return false;
    }
    AIProcess_SetProcedureIndexRunning(owner, 0);
    return false;
}
}   // namespace ns_AIProcess_ProcessSleepOneHour_High

// @f4 0x140e60240
namespace ns_AIProcess_ProcessPickPocket_High {
// src: reasoned layout from this function: the second argument (flags at +0x130)
struct GuardedFlagsSubject {
    uint8_t unk000[0x130];
    uint32_t flags;   // 130
};

bool AIProcess_ProcessActivate_High(void* owner, GuardedFlagsSubject* subject, void* extra);   // the guarded work

// src: the function's name is not known. Sets flag 0x40000000 around AIProcess_ProcessActivate_High and clears it again when that succeeds.
void AIProcess_ProcessPickPocket_High(void* owner, GuardedFlagsSubject* subject)
{
    subject->flags |= 0x40000000;
    if (AIProcess_ProcessActivate_High(owner, subject, 0)) {
        subject->flags &= ~0x40000000u;
    }
}
}   // namespace ns_AIProcess_ProcessPickPocket_High

// @f4 0x140e60280
namespace ns_AIProcess_ProcessKill_High {
// AIProcess::ProcessKill_High  // src: PDB 1.10.155

struct Actor;
struct TESObjectREFR;

struct BSHandleRefObject  // src: PDB 1.10.155
{
    virtual void slot0();
    virtual void DeleteThis();  // src: PDB 1.10.155
    unsigned int m_uiRefCount;  // src: PDB 1.10.155

    void DecRefHandle()  // src: F4SE
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct TESObjectREFR  // src: PDB 1.10.155
{
    bool(__fastcall** vtable)(TESObjectREFR*, bool);
    unsigned char pad0[0x12];
    unsigned char cFormType;  // src: PDB 1.10.155
    unsigned char formTail[5];
    BSHandleRefObject BSHandleRefObject;  // src: PDB 1.10.155

    bool IsDead(bool aCheck)  // src: PDB 1.10.155
    {
        return ((bool(__fastcall*)(TESObjectREFR*, bool))vtable[0x600 / 8])(this, aCheck);
    }
};

struct BSPointerHandleSmartPointer  // src: PDB 1.10.155
{
    TESObjectREFR* m_pObject;
};

struct AIProcess  // src: PDB 1.10.155
{
    unsigned char pad0[0xbc];
    unsigned int hTarget;  // src: PDB 1.10.155
};

extern "C" {
void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void* apHandle, BSPointerHandleSmartPointer* spOut);  // BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer  // src: PDB 1.10.155
void AIProcess_EnterCombat(AIProcess* apThis, Actor* apActor, Actor* apTarget, void* apUnused);  // AIProcess::EnterCombat  // src: PDB 1.10.155
void AIProcess_ProcessActivate_High(AIProcess* apThis, Actor* apActor, void* apUnused);  // AIProcess::ProcessActivate_High  // src: PDB 1.10.155
}

void AIProcess_ProcessKill_High(AIProcess* this_, Actor* apActor)
{
    BSPointerHandleSmartPointer sptarget;  // src: PDB 1.10.155
    sptarget.m_pObject = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&this_->hTarget, &sptarget);

    TESObjectREFR* m_pObject = sptarget.m_pObject;
    if (m_pObject != nullptr)
    {
        if (m_pObject->IsDead(false))
        {
            AIProcess_ProcessActivate_High(this_, apActor, nullptr);
        }
        else
        {
            Actor* target = m_pObject->cFormType == 0x41 ? reinterpret_cast<Actor*>(m_pObject) : nullptr;
            AIProcess_EnterCombat(this_, apActor, target, nullptr);
        }
        m_pObject->BSHandleRefObject.DecRefHandle();
    }
}
}   // namespace ns_AIProcess_ProcessKill_High

// @f4 0x140e60330
namespace ns_AIProcess_ProcessSteal_High {
// src: reasoned layout from this function: the second argument (flags at +0x130)
struct GuardedFlagsSubject {
    uint8_t unk000[0x130];
    uint32_t flags;   // 130
};

bool AIProcess_ProcessActivate_High(void* owner, GuardedFlagsSubject* subject, void* extra);   // the guarded work

// src: the function's name is not known. Sets flag 0x40000000 around AIProcess_ProcessActivate_High and clears it again when that succeeds.
void AIProcess_ProcessSteal_High(void* owner, GuardedFlagsSubject* subject)
{
    subject->flags |= 0x40000000;
    if (AIProcess_ProcessActivate_High(owner, subject, 0)) {
        subject->flags &= ~0x40000000u;
    }
}
}   // namespace ns_AIProcess_ProcessSteal_High

// @f4 0x140e610f0
namespace ns_lambda_953a2414_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_953a2414_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_lambda_953a2414_operator_call

// @f4 0x140e61120
namespace ns_lambda_a0e9cc4b_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_a0e9cc4b_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_lambda_a0e9cc4b_operator_call

// @f4 0x140e61140
namespace ns_AIProcessPriv_FindDoorsToSendYellAlarm {
struct Object;
struct Type1_e0;

struct Object
{
	char pad00[0x10];
	unsigned int u10;
	char pad14[0xcc];
	Type1_e0* pe0;
};

struct Type1_e0
{
	char pad00[0x1a];
	unsigned char u1a;
};

unsigned __int64 TESObjectREFR_GetTeleport(Object*, unsigned __int64, unsigned int);
void BSTArray_TESObjectREFR_BSScrapArrayAllocator_Add(unsigned __int64, void*);

unsigned char AIProcessPriv_FindDoorsToSendYellAlarm(Object* apThis, unsigned __int64 auiArg1)
{
	if (apThis)
	{
	unsigned int v0 = apThis->u10;
	if (!((unsigned char)(v0 >> 5) & 1))
	{
	if (!((unsigned char)(v0 >> 0xe) & 1))
	{
	if (apThis->pe0->u1a == 0x20)
	{
	unsigned __int64 r0 = TESObjectREFR_GetTeleport(apThis, auiArg1, v0 >> 0xe);
	if (r0)
	{
	BSTArray_TESObjectREFR_BSScrapArrayAllocator_Add(auiArg1, &apThis);
	}
	}
	}
	}
	}
	return 0;
}
}   // namespace ns_AIProcessPriv_FindDoorsToSendYellAlarm

// @f4 0x140e613c0
namespace ns_PendingHeadTrackQueue_InitSDM {
extern uint8_t PendingTrackStaticDataA[0x400];   // the cleared buffer
extern uint32_t uiCurrentNumPending;          // its count

// src: the function's name is not known. Clears the 0x400-byte buffer PendingTrackStaticDataA and its count uiCurrentNumPending.
void PendingHeadTrackQueue_InitSDM()
{
    memset(PendingTrackStaticDataA, 0, 0x400);
    uiCurrentNumPending = 0;
}
}   // namespace ns_PendingHeadTrackQueue_InitSDM

// @f4 0x140e613f0
namespace ns_PendingHeadTrackQueue_KillSDM {
extern uint8_t PendingTrackStaticDataA[0x400];   // the cleared buffer
extern uint32_t uiCurrentNumPending;          // its count

// src: the function's name is not known. Clears the 0x400-byte buffer PendingTrackStaticDataA and its count uiCurrentNumPending.
void PendingHeadTrackQueue_KillSDM()
{
    memset(PendingTrackStaticDataA, 0, 0x400);
    uiCurrentNumPending = 0;
}
}   // namespace ns_PendingHeadTrackQueue_KillSDM
