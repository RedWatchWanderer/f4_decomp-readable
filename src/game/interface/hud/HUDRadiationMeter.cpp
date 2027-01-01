// Functions of game/interface/hud/HUDRadiationMeter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include <intrin.h>
#include <new>
#include <stdarg.h>
#include <stdio.h>
#include "shared/BSTArrayIterator.h"
#include "shared/GlobalEventSourceHolder.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OptionalEventValue.h"
#include "shared/OwnerStandIn.h"
#include "shared/FixedLengthMemoryManagementPol.h"
#include "MemoryManager.h"
#include "BSTEventSource.h"
#include "BSTEventSink.h"
#include "shared/BSTValueRequestEvent.h"
#include "enums/BSEventNotifyControl.h"
#include "layout/BSResource_RHandleType_Entry_BSAnimationDBData.h"
#include "layout/BSResource_RHandleType_Entry_CpuBuffer.h"

template <class L, class R> struct ArrayEqualFunctor;
struct CurrentRadsDisplayMagnitude;

// @f4 0x140aa7590  game/interface/hud/HUDRadiationMeter.cpp:124
// src: reasoned name. An object shut down in two steps.
class TwoStepObject {
public:
    void HUDRadiationMeter_UpdateRadsCounter();  // first step
    void HUDComponentBase_UpdateDisplayObject();  // second step
    void HUDRadiationMeter_UpdateDisplayObject();
};

// Runs both shutdown steps.
void TwoStepObject::HUDRadiationMeter_UpdateDisplayObject()
{
    HUDRadiationMeter_UpdateRadsCounter();
    HUDComponentBase_UpdateDisplayObject();
}

// @f4 0x140aa7830  game/interface/hud/HUDRadiationMeter.cpp:114
namespace ns_HUDRadiationMeter_SetRadsNumber {
extern "C" __declspec(dllimport) int __cdecl _stricmp(const char*, const char*);

extern "C" bool BSStringT_char_16_FixedLengthMemoryManagementPol_Set(void*, const char*, unsigned long long);
extern "C" bool BSGFxDisplayObject_SetText(void*, void*);

struct StaticString16
{
    uint8_t pad0[0x10];
    const char* pString;
    const char* c_str() const { return pString ? pString : ""; }
    bool empty() const { return pString == 0; }
};

struct HUDRadiationMeter
{
    uint8_t pad0[0x308];
    StaticString16 CurrentRadsText;

    void SetRadsNumber(StaticString16 const& nextRadsText);
};

void HUDRadiationMeter::SetRadsNumber(StaticString16 const& nextRadsText)
{
    StaticString16& curText = CurrentRadsText;
    const char* next = nextRadsText.c_str();
    const char* cur = curText.c_str();
    if (next)
    {
        if (_stricmp(cur, next) == 0)
            return;
    }
    else if (curText.empty())
        return;
    BSStringT_char_16_FixedLengthMemoryManagementPol_Set(&curText, nextRadsText.c_str(), 0);
    BSGFxDisplayObject_SetText((uint8_t*)this + 0xf8, (void*)curText.c_str());
}
}   // namespace ns_HUDRadiationMeter_SetRadsNumber

// @f4 0x140aa7950  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDRadiationMeter_lambda_2377c59e_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, layout::BSResource_Entry_BSAnimationDBData* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool HUDRadiationMeter_lambda_2377c59e_operator_call(uint32_t* key, layout::BSResource_RHandleType_Entry_BSAnimationDBData* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, aHandle->pEntry, *key);
    }
    return false;
}
}   // namespace ns_HUDRadiationMeter_lambda_2377c59e_operator_call

// @f4 0x140aa79d0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDRadiationMeter_lambda_996ec5d6_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, layout::BSResource_Entry_CpuBuffer* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool HUDRadiationMeter_lambda_996ec5d6_operator_call(uint32_t* key, layout::BSResource_RHandleType_Entry_CpuBuffer* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, aHandle->pEntry, *key);
    }
    return false;
}
}   // namespace ns_HUDRadiationMeter_lambda_996ec5d6_operator_call

// @f4 0x140aa7a60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDRadiationMeter_lambda_4ab58f07_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDRadiationMeter_lambda_4ab58f07_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_HUDRadiationMeter_lambda_4ab58f07_operator_call

// @f4 0x140aa7ab0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDRadiationMeter_lambda_4ab58f07_helper_func_cdecl(ManagedObject* const& object)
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

// @f4 0x140aa7b30  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDRadiationMeter_lambda_c3b96594_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool HUDRadiationMeter_lambda_c3b96594_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_HUDRadiationMeter_lambda_c3b96594_operator_call

// @f4 0x140aa7b50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDRadiationMeter_lambda_c3b96594_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool HUDRadiationMeter_lambda_c3b96594_helper_func_cdecl(void* aHandle) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_HUDRadiationMeter_lambda_c3b96594_helper_func_cdecl

// @f4 0x140aa7c00  bscore/bstarrayalg.h:197
namespace ns_Find_CurrentRadsDisplayMagnitude_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_CurrentRadsDisplayMagnitude_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex,
    const ArrayEqualFunctor<BSTEventSink<CurrentRadsDisplayMagnitude>*,BSTEventSink<CurrentRadsDisplayMagnitude>*>& arFunctor) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_CurrentRadsDisplayMagnitude_ArrayEqualFunctor

// @f4 0x140aa7c50  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_CurrentRadsDisplayMagnitude {
struct BSTArray_BSTEventSink_CurrentRadsDisplayMagnitude__ptr {
    void** pBuffer;
    uint32_t iAllocSize;
    uint32_t field_c;
    uint32_t iSize;
};
int32_t Find_BSTEventSink_CurrentRadsDisplayMagnitude(BSTArray_BSTEventSink_CurrentRadsDisplayMagnitude__ptr* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->iSize && index == -1; ++i) {
        if (arArray->pBuffer[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_CurrentRadsDisplayMagnitude

// @f4 0x140aa7ca0  bscore/bstarrayalg.h:197
namespace ns_Find_BSTValueRequestEvent_CurrentRadsDisplayMagnitude_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BSTValueRequestEvent_CurrentRadsDisplayMagnitude_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex,
    const ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude> >*,BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude> >*>& arFunctor) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTValueRequestEvent_CurrentRadsDisplayMagnitude_ArrayEqualFunctor

// @f4 0x140aa7cf0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BSTValueRequestEvent_CurrentRadsDisplayMagnitude {
struct BSTArray {
    void** pBuffer;
    uint32_t iAllocSize;
    uint32_t field_c;
    uint32_t iSize;
};
int32_t Find_BSTEventSink_BSTValueRequestEvent_CurrentRadsDisplayMagnitude(BSTArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->iSize && index == -1; ++i) {
        if (arArray->pBuffer[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BSTValueRequestEvent_CurrentRadsDisplayMagnitude

// @f4 0x140aa7d40  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_CurrentRadsDisplayMagnitude {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_CurrentRadsDisplayMagnitude[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsDisplayMagnitude;
void* BSTGlobalEvent_EventSource_CurrentRadsDisplayMagnitude_ctor(void*, void*);

void BSTSingletonSDM_InitSDM_BSTGlobalEvent_CurrentRadsDisplayMagnitude(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsDisplayMagnitude == 0)
    {
        BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsDisplayMagnitude = BSTGlobalEvent_EventSource_CurrentRadsDisplayMagnitude_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_CurrentRadsDisplayMagnitude, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_CurrentRadsDisplayMagnitude

// @f4 0x140aa7d70  bscore/bstsingleton.h:186
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_CurrentRadsDisplayMagnitude[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadsDisplayMagnitude;
void* BSTGlobalEvent_EventSource_ctor_CurrentRadsDisplayMagnitude(void*, void*);

void BSTSingletonSDM_InitSDM_BSTValueRequestEvent_CurrentRadsDisplayMagnitude(void* apArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadsDisplayMagnitude == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadsDisplayMagnitude = BSTGlobalEvent_EventSource_ctor_CurrentRadsDisplayMagnitude(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_CurrentRadsDisplayMagnitude, apArg1);
    }
}

// @f4 0x140aa7da0  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_CurrentRadsDisplayMagnitude {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_CurrentRadsDisplayMagnitude[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsDisplayMagnitude;
void* BSTGlobalEvent_EventSource_CurrentRadsDisplayMagnitude_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM_EventSource_CurrentRadsDisplayMagnitude(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsDisplayMagnitude == 0)
    {
        BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsDisplayMagnitude = BSTGlobalEvent_EventSource_CurrentRadsDisplayMagnitude_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_CurrentRadsDisplayMagnitude, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_CurrentRadsDisplayMagnitude

// @f4 0x140aa7dd0  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_CurrentRadsDisplayMagnitude {
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadsDisplayMagnitude;
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_CurrentRadsDisplayMagnitude[];

void* BSTGlobalEvent_EventSource_ctor_CurrentRadsDisplayMagnitude(void* storage, void* arg);

void BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_CurrentRadsDisplayMagnitude(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadsDisplayMagnitude == nullptr) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadsDisplayMagnitude = BSTGlobalEvent_EventSource_ctor_CurrentRadsDisplayMagnitude(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_CurrentRadsDisplayMagnitude, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_CurrentRadsDisplayMagnitude

// @f4 0x140aa7e00  bscore/bstarrayalg.h:305
namespace ns_IsInArray_CurrentRadsDisplayMagnitude_ArrayEqualFunctor {
struct BSTEventSinkCurrentRadsDisplayMagnitude;  // BSTEventSink<CurrentRadsDisplayMagnitude>

// BSTArray<BSTEventSink<CurrentRadsDisplayMagnitude>*, BSTArrayHeapAllocator>
struct BSTEventSinkCurrentRadsDisplayMagnitudePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<CurrentRadsDisplayMagnitude>*, BSTEventSink<CurrentRadsDisplayMagnitude>*>: tells whether two items are the same.
struct BSTEventSinkCurrentRadsDisplayMagnitudeEqualFunctor {
    bool operator()(const BSTEventSinkCurrentRadsDisplayMagnitude* a, const BSTEventSinkCurrentRadsDisplayMagnitude* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkCurrentRadsDisplayMagnitudePtrArray& arArray, BSTEventSinkCurrentRadsDisplayMagnitude*& arValue, BSTEventSinkCurrentRadsDisplayMagnitudeEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkCurrentRadsDisplayMagnitude**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_CurrentRadsDisplayMagnitude_ArrayEqualFunctor

// @f4 0x140aa7e60  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_CurrentRadsDisplayMagnitude {
struct BSTEventSinkCurrentRadsDisplayMagnitude;  // BSTEventSink<CurrentRadsDisplayMagnitude>

// BSTArray<BSTEventSink<CurrentRadsDisplayMagnitude>*, BSTArrayHeapAllocator>
struct BSTEventSinkCurrentRadsDisplayMagnitudePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkCurrentRadsDisplayMagnitudePtrArray& arArray, BSTEventSinkCurrentRadsDisplayMagnitude*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkCurrentRadsDisplayMagnitude**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_CurrentRadsDisplayMagnitude

// @f4 0x140aa7ec0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSTValueRequestEvent_CurrentRadsDisplayMagnitude_ArrayEqualFunctor {
// Private type for IsInArray_CurrentRadsDisplayMagnitude (shared headers do not define it yet — Q5 debt).
struct BSTArray {
    void** pBuffer;              // 0x000
    char pad0008[8];
    unsigned int iSize;        // 0x010
};

// True when one of the array's entries equals the referenced candidate;
// reports the first index in found.
bool IsInArray_CurrentRadsDisplayMagnitude(BSTArray* arArray, void* const* arValue,
    const ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude> >*,BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude> >*>& arFunctor)
{
    int found = -1;

    for (unsigned int i = 0; i < arArray->iSize; ++i) {
        if (found != -1) {
            break;
        }
        if (arArray->pBuffer[i] == *arValue) {
            found = i;
        }
    }

    return found != -1;
}
}   // namespace ns_IsInArray_BSTValueRequestEvent_CurrentRadsDisplayMagnitude_ArrayEqualFunctor

// @f4 0x140aa7f20  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_CurrentRadsDisplayMagnitude {
struct BSTEventSinkBSTValueRequestEventCurrentRadsDisplayMagnitude;  // BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCurrentRadsDisplayMagnitudePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSTValueRequestEventCurrentRadsDisplayMagnitudePtrArray& arArray, BSTEventSinkBSTValueRequestEventCurrentRadsDisplayMagnitude*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSTValueRequestEventCurrentRadsDisplayMagnitude**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_CurrentRadsDisplayMagnitude

// @f4 0x140aa7f80  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_CurrentRadsDisplayMagnitude {
struct Manager {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadsDisplayMagnitude;
extern Source* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_CurrentRadsDisplayMagnitude[];
Manager* BSTGlobalEvent_EventSource_ctor_CurrentRadsDisplayMagnitude(void* storage, void* source);
void BSTEventSource_BSTValueRequestEvent_CurrentRadsDisplayMagnitude_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_BSTValueRequestEvent_CurrentRadsDisplayMagnitude(void* arEvent)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadsDisplayMagnitude;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor_CurrentRadsDisplayMagnitude(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_CurrentRadsDisplayMagnitude, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->data);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadsDisplayMagnitude = manager;
    }
    BSTEventSource_BSTValueRequestEvent_CurrentRadsDisplayMagnitude_Notify(manager->items, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_CurrentRadsDisplayMagnitude

// @f4 0x140aa7fd0  bscore/BSTGlobalEvent.h:58
namespace ns_BSTGlobalEvent_RegisterSink_CurrentRadsDisplayMagnitude {
struct Manager {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager* BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsDisplayMagnitude;
extern Source* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_CurrentRadsDisplayMagnitude[];
Manager* BSTGlobalEvent_EventSource_CurrentRadsDisplayMagnitude_ctor(void* storage, void* source);
void BSTEventSource_CurrentRadsDisplayMagnitude_RegisterSink(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_RegisterSink_CurrentRadsDisplayMagnitude(void* apSink)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsDisplayMagnitude;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_CurrentRadsDisplayMagnitude_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_CurrentRadsDisplayMagnitude, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->data);
        BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsDisplayMagnitude = manager;
    }
    BSTEventSource_CurrentRadsDisplayMagnitude_RegisterSink(manager->items, apSink);
}
}   // namespace ns_BSTGlobalEvent_RegisterSink_CurrentRadsDisplayMagnitude

// @f4 0x140aa8060  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSTEventSink_CurrentRadsDisplayMagnitude {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BSTEventSink_CurrentRadsDisplayMagnitude(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSTEventSink_CurrentRadsDisplayMagnitude

// @f4 0x140aa8080  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSTValueRequestEvent_CurrentRadsDisplayMagnitude {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BSTValueRequestEvent_CurrentRadsDisplayMagnitude(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSTValueRequestEvent_CurrentRadsDisplayMagnitude

// @f4 0x140aa80d0  bscore/bstevent.h:126
namespace ns_BSTEventSource_CurrentRadsDisplayMagnitude_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct BSTEventSource_CurrentRadsDisplayMagnitude {
    Lock mLock;
    Array pSinksA;
    Array pPendingRegistersA;
    Array pPendingUnregistersA;
    bool cNotifying;

    BSTEventSource_CurrentRadsDisplayMagnitude();
};

// Starts unlocked with empty lists.
BSTEventSource_CurrentRadsDisplayMagnitude::BSTEventSource_CurrentRadsDisplayMagnitude() : cNotifying(false)
{
}
}   // namespace ns_BSTEventSource_CurrentRadsDisplayMagnitude_ctor

// @f4 0x140aa8140  bscore/bstevent.h:126
namespace ns_BSTEventSource_BSTValueRequestEvent_CurrentRadsDisplayMagnitude_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct BSTEventSource_BSTValueRequestEvent_CurrentRadsDisplayMagnitude {
    Lock mLock;
    Array pSinksA;
    Array pPendingRegistersA;
    Array pPendingUnregistersA;
    bool cNotifying;

    BSTEventSource_BSTValueRequestEvent_CurrentRadsDisplayMagnitude();
};

// Starts unlocked with empty lists.
BSTEventSource_BSTValueRequestEvent_CurrentRadsDisplayMagnitude::BSTEventSource_BSTValueRequestEvent_CurrentRadsDisplayMagnitude() : cNotifying(false)
{
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_CurrentRadsDisplayMagnitude_ctor

// @f4 0x140aa8290  bscore/BSTValueEvent.h:192
namespace ns_BSTValueEventSink_CurrentRadsDisplayMagnitude_ctor {
// Value event CurrentRadsDisplayMagnitude.  src: RTTI
struct CurrentRadsDisplayMagnitude {
    int value;
};

// Request sent to the value source asking it to resend its current value.  src: RTTI
template <class T>
class BSTValueRequestEvent {
public:
    void* rValueEventSink;
};

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual int ProcessEvent(const T& event, void* source) = 0;
};

// Spin lock guarding the cached value.
struct ValueLock {
    ValueLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

// The cached value and whether it is set.
template <class T>
struct BSTValueState {
    BSTValueState() : hasValue(false) {}

    T value;
    bool hasValue;
};

// Sink that caches the latest value of a value event.  src: RTTI
template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    BSTValueEventSink();
    virtual int ProcessEvent(const T& event, void* source);

    BSTValueState<T> EventDataStruct_OptionalValue;
    bool EventDataStruct_EventReceived;
    ValueLock DataLock;
};

extern GlobalEventSourceHolder* BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsDisplayMagnitude;
extern GlobalEventSourceHolder* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadsDisplayMagnitude;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_CurrentRadsDisplayMagnitude[];
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_CurrentRadsDisplayMagnitude[];
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

GlobalEventSourceHolder* BSTGlobalEvent_EventSource_CurrentRadsDisplayMagnitude_ctor(void* buffer, void* manager);
GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ctor_CurrentRadsDisplayMagnitude(void* buffer, void* manager);
void BSTEventSource_CurrentRadsDisplayMagnitude_RegisterSink(void* source, BSTEventSink<CurrentRadsDisplayMagnitude>* sink);
void BSTEventSource_BSTValueRequestEvent_CurrentRadsDisplayMagnitude_Notify(void* source, BSTValueRequestEvent<CurrentRadsDisplayMagnitude>* event);

template <>
BSTValueEventSink<CurrentRadsDisplayMagnitude>::BSTValueEventSink() : EventDataStruct_EventReceived(false)
{
    GlobalEventSourceHolder* holder = BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsDisplayMagnitude;
    if (!holder) {
        holder = BSTGlobalEvent_EventSource_CurrentRadsDisplayMagnitude_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_CurrentRadsDisplayMagnitude, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsDisplayMagnitude = holder;
    }
    BSTEventSource_CurrentRadsDisplayMagnitude_RegisterSink(holder->source, this);

    BSTValueRequestEvent<CurrentRadsDisplayMagnitude> request;
    request.rValueEventSink = this;
    GlobalEventSourceHolder* requestHolder = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadsDisplayMagnitude;
    if (!requestHolder) {
        requestHolder = BSTGlobalEvent_EventSource_ctor_CurrentRadsDisplayMagnitude(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_CurrentRadsDisplayMagnitude, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadsDisplayMagnitude = requestHolder;
    }
    BSTEventSource_BSTValueRequestEvent_CurrentRadsDisplayMagnitude_Notify(requestHolder->source, &request);
}
}   // namespace ns_BSTValueEventSink_CurrentRadsDisplayMagnitude_ctor

// @f4 0x140aa8530  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTEventSink_CurrentRadsDisplayMagnitude {
struct BSTEventSinkCurrentRadsDisplayMagnitude;  // BSTEventSink<CurrentRadsDisplayMagnitude>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<CurrentRadsDisplayMagnitude>*, BSTArrayHeapAllocator>
struct BSTEventSinkCurrentRadsDisplayMagnitudePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSTEventSink_CurrentRadsDisplayMagnitude();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkCurrentRadsDisplayMagnitudePtrArray::BSTArray_dtor_BSTEventSink_CurrentRadsDisplayMagnitude()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSTEventSink_CurrentRadsDisplayMagnitude

// @f4 0x140aa8570  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTValueRequestEvent_CurrentRadsDisplayMagnitude {
struct BSTEventSinkBSTValueRequestEventCurrentRadsDisplayMagnitude;  // BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCurrentRadsDisplayMagnitudePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSTValueRequestEvent_CurrentRadsDisplayMagnitude();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventCurrentRadsDisplayMagnitudePtrArray::BSTArray_dtor_BSTValueRequestEvent_CurrentRadsDisplayMagnitude()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSTValueRequestEvent_CurrentRadsDisplayMagnitude

// @f4 0x140aa85e0
namespace ns_BSTEventSource_CurrentRadsDisplayMagnitude_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct BSTEventSource_CurrentRadsDisplayMagnitude {
    void* vtable;
    ArrayStorage pSinksA;
    ArrayStorage pPendingRegistersA;
    ArrayStorage pPendingUnregistersA;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_CurrentRadsDisplayMagnitude_dtor(BSTEventSource_CurrentRadsDisplayMagnitude* object) {
    {
        ArrayStorage& array = object->pPendingUnregistersA;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->pPendingRegistersA;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->pSinksA;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_CurrentRadsDisplayMagnitude_dtor

// @f4 0x140aa8680
namespace ns_BSTEventSource_BSTValueRequestEvent_CurrentRadsDisplayMagnitude_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct BSTEventSource_BSTValueRequestEvent_CurrentRadsDisplayMagnitude {
    void* vtable;
    ArrayStorage pSinksA;
    ArrayStorage pPendingRegistersA;
    ArrayStorage pPendingUnregistersA;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_BSTValueRequestEvent_CurrentRadsDisplayMagnitude_dtor(BSTEventSource_BSTValueRequestEvent_CurrentRadsDisplayMagnitude* object) {
    {
        ArrayStorage& array = object->pPendingUnregistersA;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->pPendingRegistersA;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->pSinksA;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_CurrentRadsDisplayMagnitude_dtor

// @f4 0x140aa8780  bscore/BSTValueEvent.h:201
namespace ns_BSTValueEventSink_CurrentRadsDisplayMagnitude_dtor {
// The current-radiation-magnitude value event sink.  src: RTTI
struct BSTValueEventSink_CurrentRadsDisplayMagnitude {
    void* volatile vfptr;  // 0x00
    int EventDataStruct_OptionalValue_AlignedBuffer;             // 0x08
    bool EventDataStruct_OptionalValue_hasValue;             // 0x0c
};

// The two vftables this sink switches between.  src: RTTI
extern "C" char BSTValueEventSink_CurrentRadsDisplayMagnitude_vftable[];  // BSTValueEventSink<CurrentRadsDisplayMagnitude> vftable
extern "C" char BSTEventSink_CurrentRadsDisplayMagnitude_vftable[];  // BSTEventSink<CurrentRadsDisplayMagnitude> vftable

// The global dispatcher that owns the registered sink array.  src: sibling registration routine
extern BSTValueEventSink_CurrentRadsDisplayMagnitude* BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsDisplayMagnitude;

// Removes a sink from a dispatcher's sink array.  src: this function's call site
extern "C" void BSTEventSource_CurrentRadsDisplayMagnitude_UnregisterSink(void* dispatcher, BSTValueEventSink_CurrentRadsDisplayMagnitude* sink);

// Destroys the value event sink: detaches it from the global dispatcher,
// clears its registration flag and restores the base vftable.
void BSTValueEventSink_CurrentRadsDisplayMagnitude_dtor(BSTValueEventSink_CurrentRadsDisplayMagnitude* sink)
{
    sink->vfptr = BSTValueEventSink_CurrentRadsDisplayMagnitude_vftable;
    BSTValueEventSink_CurrentRadsDisplayMagnitude* dispatcher = BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsDisplayMagnitude;
    if (dispatcher) {
        BSTEventSource_CurrentRadsDisplayMagnitude_UnregisterSink((char*)dispatcher + 0x10, sink);
    }
    if (sink->EventDataStruct_OptionalValue_hasValue) {
        sink->EventDataStruct_OptionalValue_hasValue = false;
    }
    sink->vfptr = BSTEventSink_CurrentRadsDisplayMagnitude_vftable;
}
}   // namespace ns_BSTValueEventSink_CurrentRadsDisplayMagnitude_dtor

// @f4 0x140aa87d0
namespace ns_BSTGlobalEvent_EventSource_CurrentRadsDisplayMagnitude_dtor {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsDisplayMagnitude;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_CurrentRadsDisplayMagnitude_dtor();
};
// BSTEventSource destructor.
void BSTEventSource_CurrentRadsDisplayMagnitude_dtor(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void LocalEventSource::BSTGlobalEvent_EventSource_CurrentRadsDisplayMagnitude_dtor()
{
    BSTEventSource_CurrentRadsDisplayMagnitude_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsDisplayMagnitude = NULL;
}
}   // namespace ns_BSTGlobalEvent_EventSource_CurrentRadsDisplayMagnitude_dtor

// @f4 0x140aa8800
namespace ns_BSTGlobalEvent_EventSource_dtor_CurrentRadsDisplayMagnitude {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadsDisplayMagnitude;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_dtor_CurrentRadsDisplayMagnitude();
};
// BSTEventSource destructor.
void BSTEventSource_BSTValueRequestEvent_CurrentRadsDisplayMagnitude_dtor(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void LocalEventSource::BSTGlobalEvent_EventSource_dtor_CurrentRadsDisplayMagnitude()
{
    BSTEventSource_BSTValueRequestEvent_CurrentRadsDisplayMagnitude_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadsDisplayMagnitude = NULL;
}
}   // namespace ns_BSTGlobalEvent_EventSource_dtor_CurrentRadsDisplayMagnitude

// @f4 0x140aa8850
namespace ns_HUDRadiationMeter_dtor {
// addr: 0x140aa8850
// src: PC_PDB_2019 0x140aa8850
// src: RTTI HUDRadiationMeter::~HUDRadiationMeter


// Types not in shared headers (flagged Q5, accepted) // src: PC_PDB_2019 0x140aa8850

struct HUDComponentBase { // src: PC_PDB_2019 0x140aa8850
    void* vtable;
    char pad_8[0xf0];
};

struct BSGFxShaderFXTarget { // src: PC_PDB_2019 0x140aa8850
    void* vtable;
    char pad_8[0xa8];
};

struct BSTEventSink_ShowingWideSubtitleEvent { // src: PC_PDB_2019 0x140aa8850
    void* __vftable;
};

struct BSTValueEventSink_ShowingWideSubtitleEvent : BSTEventSink_ShowingWideSubtitleEvent { // src: PC_PDB_2019 0x140aa8850
    struct {
        struct {
            char AlignedBuffer;
            bool hasValue;
        } OptionalValue;
        bool EventReceived;
    } EventDataStruct;
    BSSpinLock DataLock;
};

struct BSTEventSink_CurrentRadsDisplayMagnitude { // src: PC_PDB_2019 0x140aa8850
    void* __vftable;
};

struct BSTValueEventSink_CurrentRadsDisplayMagnitude : BSTEventSink_CurrentRadsDisplayMagnitude { // src: PC_PDB_2019 0x140aa8850
    struct __declspec(align(4)) {
        struct __declspec(align(4)) {
            char AlignedBuffer[4];
            bool hasValue;
        } OptionalValue;
        bool EventReceived;
    } EventDataStruct;
    BSSpinLock DataLock;
};

struct BSStaticStringT_16 { // src: PC_PDB_2019 0x140aa8850
    char pMemberString[16];
    char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

struct __declspec(novtable) HUDRadiationMeter : HUDComponentBase { // src: PC_PDB_2019 0x140aa8850
    BSGFxShaderFXTarget RadsNumber_tf;
    BSGFxShaderFXTarget RADS_tf;
    BSGFxShaderFXTarget RadsIcon_mc;
    BSStaticStringT_16 CurrentRadsText;
    BSTValueEventSink_CurrentRadsDisplayMagnitude RadsCount;
    BSTValueEventSink_ShowingWideSubtitleEvent ShowingWideSubtitle;

    ~HUDRadiationMeter();
};

extern "C" {
    void HUDComponentBase_dtor(HUDRadiationMeter* thisPtr);
    void BSTEventSource_ShowingWideSubtitleEvent_UnregisterSink(void* a, void* b);
    void BSTEventSource_CurrentRadsDisplayMagnitude_UnregisterSink(void* a, void* b);
    void BSGFxShaderFXTarget_dtor(void* thisPtr);
}

extern const unsigned char BSTEventSink_ShowingWideSubtitleEvent_vftable[];
extern const unsigned char BSTValueEventSink_ShowingWideSubtitleEvent_vftable[];
extern const unsigned char BSTEventSink_CurrentRadsDisplayMagnitude_vftable[];
extern const unsigned char BSTValueEventSink_CurrentRadsDisplayMagnitude_vftable[];
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_EventSource_ShowingWideSubtitleEvent;
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsDisplayMagnitude;

HUDRadiationMeter::~HUDRadiationMeter() // src: PC_PDB_2019 0x140aa8850
{
    this->ShowingWideSubtitle.__vftable = (void*)BSTValueEventSink_ShowingWideSubtitleEvent_vftable;
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ShowingWideSubtitleEvent != 0) {
        BSTEventSource_ShowingWideSubtitleEvent_UnregisterSink((void*)(BSTSingletonSDMBase_pinstanceS_EventSource_ShowingWideSubtitleEvent + 0x10), &this->ShowingWideSubtitle);
    }
    if (this->ShowingWideSubtitle.EventDataStruct.OptionalValue.hasValue) {
        this->ShowingWideSubtitle.EventDataStruct.OptionalValue.hasValue = false;
    }
    this->ShowingWideSubtitle.__vftable = (void*)BSTEventSink_ShowingWideSubtitleEvent_vftable;
    this->RadsCount.__vftable = (void*)BSTValueEventSink_CurrentRadsDisplayMagnitude_vftable;
    if (BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsDisplayMagnitude != 0) {
        BSTEventSource_CurrentRadsDisplayMagnitude_UnregisterSink((void*)(BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsDisplayMagnitude + 0x10), &this->RadsCount);
    }
    if (this->RadsCount.EventDataStruct.OptionalValue.hasValue) {
        this->RadsCount.EventDataStruct.OptionalValue.hasValue = false;
    }
    this->RadsCount.__vftable = (void*)BSTEventSink_CurrentRadsDisplayMagnitude_vftable;
    char** ppString = &this->CurrentRadsText.pString;
    if (*ppString != nullptr) {
        *ppString = nullptr;
    }
    BSGFxShaderFXTarget_dtor(&this->RadsIcon_mc);
    BSGFxShaderFXTarget_dtor(&this->RADS_tf);
    BSGFxShaderFXTarget_dtor(&this->RadsNumber_tf);
    HUDComponentBase_dtor(this);
}
}   // namespace ns_HUDRadiationMeter_dtor

// @f4 0x140aa8940  bscore/bsstring.h:972
namespace ns_BSStaticStringT_16_operator_assign {

void BSStringT_char_16_FixedLengthMemoryManagementPol_Set(void* object, const char* text, uint32_t flags);  // sets the text

// src: reasoned name. A source with an optional text at +0x10.
struct BSStaticStringT_16 {
    char unk00[0x10];
    const char* pString;  // 10
};

// src: reasoned name (a constructor, written out). Sets the object up from the source's text (or the empty text)
// and returns it.
void* BSStaticStringT_16_operator_assign(void* object, const BSStaticStringT_16* arString)
{
    const char* text = arString->pString;
    const char* used = "";
    if (text) {
        used = text;
    }
    BSStringT_char_16_FixedLengthMemoryManagementPol_Set(object, used, 0);
    return object;
}
}   // namespace ns_BSStaticStringT_16_operator_assign

// @f4 0x140aa8970  bscore/bsstring.h:563
namespace ns_BSStringT_char_16_FixedLengthMemoryManagementPol_operator_eq {
// src: PC_PDB_2019 0x140aa8970
// BSStringT<char,16,FixedLengthMemoryManagementPol>::operator==



extern "C" __declspec(dllimport) int __cdecl _stricmp(const char* a, const char* b);

template <class T, int N, class P>
class BSStringT {
public:
    char pMemberString[16];      // base FixedLengthMemoryManagementPol<char,16> storage, +0x00
    char* pString;           // +0x10
    unsigned short sLen;     // +0x18
    unsigned short sMaxLen;  // +0x1A


    bool operator==(BSStringT const& arString) const;
};

bool BSStringT<char, 16, FixedLengthMemoryManagementPol>::operator==(BSStringT const& arString) const {
    const char* rhs = arString.pString ? arString.pString : "";
    const char* lhs = pString ? pString : "";
    int result;
    if (rhs)
        result = _stricmp(lhs, rhs);
    else
        result = pString != 0;
    return result == 0;
}
}   // namespace ns_BSStringT_char_16_FixedLengthMemoryManagementPol_operator_eq

// @f4 0x140aa89d0  bscore/bsstring.h:569
struct NamedObject
{
    char pad00[0x10];
    const char* pString;       // 0x10

    int Compare(const char* other) const
    {
        const char* mine = pString ? pString : "";
        if (other)
            return _stricmp(mine, other);
        return pString != 0;
    }

    bool BSStringT_char_16_FixedLengthMemoryManagementPol_operator_ne(const NamedObject* arString) const;
};

bool NamedObject::BSStringT_char_16_FixedLengthMemoryManagementPol_operator_ne(const NamedObject* arString) const
{
    const char* theirs = arString->pString ? arString->pString : "";
    return Compare(theirs) != 0;
}

// @f4 0x140aa8ab0
namespace ns_BSTEventSink_CurrentRadsDisplayMagnitude_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct CurrentRadsDisplayMagnitude;

// src: RTTI (BSTEventSink<CurrentRadsDisplayMagnitude>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_CurrentRadsDisplayMagnitude_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<CurrentRadsDisplayMagnitude>::BSTEventSink_CurrentRadsDisplayMagnitude_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_CurrentRadsDisplayMagnitude_scalar_deleting_dtor

// @f4 0x140aa8b00
namespace ns_BSTValueEventSink_CurrentRadsDisplayMagnitude_scalar_deleting_dtor {
struct MemoryManager;
struct RadDisplaySink;

struct RadDisplayDispatcher
{
    const void* vtable;
    void* cachedValue;
    struct List
    {
        void* entries;
    } sinks;
};

struct RadDisplaySink
{
    const void* vtable;
    float magnitude;
    bool hasValue;
};

extern const void* BSTValueEventSink_CurrentRadsDisplayMagnitude_vftable;
extern const void* BSTEventSink_CurrentRadsDisplayMagnitude_vftable;
extern RadDisplayDispatcher* BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsDisplayMagnitude;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSTEventSource_CurrentRadsDisplayMagnitude_UnregisterSink(RadDisplayDispatcher::List* listeners, RadDisplaySink* sink);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

RadDisplaySink* BSTValueEventSink_CurrentRadsDisplayMagnitude_scalar_deleting_dtor(RadDisplaySink* sink, uint32_t flags)
{
    sink->vtable = &BSTValueEventSink_CurrentRadsDisplayMagnitude_vftable;
    if (BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsDisplayMagnitude)
        BSTEventSource_CurrentRadsDisplayMagnitude_UnregisterSink(&BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsDisplayMagnitude->sinks, sink);
    if (sink->hasValue)
        sink->hasValue = false;
    sink->vtable = &BSTEventSink_CurrentRadsDisplayMagnitude_vftable;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, sink, false);
    }
    return sink;
}
}   // namespace ns_BSTValueEventSink_CurrentRadsDisplayMagnitude_scalar_deleting_dtor

// @f4 0x140aa8b90
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_CurrentRadsDisplayMagnitude {
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsDisplayMagnitude;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_CurrentRadsDisplayMagnitude_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfCurrentRadsDisplayMagnitude; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfCurrentRadsDisplayMagnitude(void* object, uint32_t flags) {
    BSTEventSource_CurrentRadsDisplayMagnitude_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsDisplayMagnitude = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_CurrentRadsDisplayMagnitude

// @f4 0x140aa8c00
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadsDisplayMagnitude;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_BSTValueRequestEvent_CurrentRadsDisplayMagnitude_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventCurrentRadsDisplayMagnitude; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventCurrentRadsDisplayMagnitude(void* object, uint32_t flags) {
    BSTEventSource_BSTValueRequestEvent_CurrentRadsDisplayMagnitude_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadsDisplayMagnitude = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}

// @f4 0x140aa8c70
namespace ns_HUDRadiationMeter_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void HUDRadiationMeter_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDRadiationMeter_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    HUDRadiationMeter_dtor(apArg1, apArg2);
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
}   // namespace ns_HUDRadiationMeter_scalar_deleting_dtor

// @f4 0x140aa8cd0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BSTEventSink_CurrentRadsDisplayMagnitude {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_BSTEventSink_CurrentRadsDisplayMagnitude(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t iindex = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (iindex != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[iindex];
        if (slot) {
            *slot = aValue;
        }
    }
    return iindex;
}
}   // namespace ns_BSTArray_Add_BSTEventSink_CurrentRadsDisplayMagnitude

// @f4 0x140aa8d30  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BSTValueRequestEvent_CurrentRadsDisplayMagnitude {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_BSTValueRequestEvent_CurrentRadsDisplayMagnitude(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t iindex = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (iindex != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[iindex];
        if (slot) {
            *slot = aValue;
        }
    }
    return iindex;
}
}   // namespace ns_BSTArray_Add_BSTValueRequestEvent_CurrentRadsDisplayMagnitude

// @f4 0x140aa8d90  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTEventSink_CurrentRadsDisplayMagnitude {
struct BSTEventSinkCurrentRadsDisplayMagnitude;  // BSTEventSink<CurrentRadsDisplayMagnitude>

// BSTArray<BSTEventSink<CurrentRadsDisplayMagnitude>*, BSTArrayHeapAllocator>
struct BSTEventSinkCurrentRadsDisplayMagnitudePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkCurrentRadsDisplayMagnitudePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkCurrentRadsDisplayMagnitude*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTEventSink_CurrentRadsDisplayMagnitude

// @f4 0x140aa8dd0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_CurrentRadsDisplayMagnitude {
struct BSTEventSinkBSTValueRequestEventCurrentRadsDisplayMagnitude;  // BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCurrentRadsDisplayMagnitudePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventCurrentRadsDisplayMagnitudePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventCurrentRadsDisplayMagnitude*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_CurrentRadsDisplayMagnitude

// @f4 0x140aa8e20  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTEventSink_CurrentRadsDisplayMagnitude {
struct BSTEventSinkCurrentRadsDisplayMagnitude;  // BSTEventSink<CurrentRadsDisplayMagnitude>

// BSTArray<BSTEventSink<CurrentRadsDisplayMagnitude>*, BSTArrayHeapAllocator>
struct BSTEventSinkCurrentRadsDisplayMagnitudePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkCurrentRadsDisplayMagnitudePtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTEventSink_CurrentRadsDisplayMagnitude

// @f4 0x140aa8e50  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTValueRequestEvent_CurrentRadsDisplayMagnitude {
struct BSTEventSinkBSTValueRequestEventCurrentRadsDisplayMagnitude;  // BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCurrentRadsDisplayMagnitudePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventCurrentRadsDisplayMagnitudePtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTValueRequestEvent_CurrentRadsDisplayMagnitude

// @f4 0x140aa8fc0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_CurrentRadsDisplayMagnitude {
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsDisplayMagnitude;

// The static instance pointer holds an event sink whose lifetime is managed
// through its polymorphic interface; slot 0 of its vtable is the scalar
// deleting destructor.
class SinkDtorVTable // src: reasoned (private stand-in for BSTEventSink<KillSDMEvent>, not in include/)
{
public:
	virtual ~SinkDtorVTable();
};

// BSTSingletonSDM<BSTGlobalEvent::EventSource<CurrentRadsDisplayMagnitude>,
//                 BSTSingletonSDMOpStaticBuffer>::KillSDM // src: PDB 1.10.155
void BSTSingletonSDM_KillSDM_CurrentRadsDisplayMagnitude()
{
	if (BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsDisplayMagnitude) {
		SinkDtorVTable* instance = (SinkDtorVTable*)BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsDisplayMagnitude;
		instance->~SinkDtorVTable();
		BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsDisplayMagnitude = 0;
	}
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_CurrentRadsDisplayMagnitude

// @f4 0x140aa8ff0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_CurrentRadsDisplayMagnitude {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadsDisplayMagnitude {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadsDisplayMagnitude();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadsDisplayMagnitude* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadsDisplayMagnitude_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadsDisplayMagnitudeSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadsDisplayMagnitudeSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadsDisplayMagnitude_global) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadsDisplayMagnitude_global->~BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadsDisplayMagnitude();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadsDisplayMagnitude_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_CurrentRadsDisplayMagnitude

// @f4 0x140aa9020  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_CurrentRadsDisplayMagnitude {
// BSTGlobalEvent::EventSource<CurrentRadsDisplayMagnitude>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceCurrentRadsDisplayMagnitude {
public:
    virtual ~BSTGlobalEvent_EventSourceCurrentRadsDisplayMagnitude();
};

extern BSTGlobalEvent_EventSourceCurrentRadsDisplayMagnitude* BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsDisplayMagnitude_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<CurrentRadsDisplayMagnitude>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CurrentRadsDisplayMagnitude>>>>
struct BSTGlobalEvent_EventSourceCurrentRadsDisplayMagnitudeSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceCurrentRadsDisplayMagnitudeSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsDisplayMagnitude_global) {
        BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsDisplayMagnitude_global->~BSTGlobalEvent_EventSourceCurrentRadsDisplayMagnitude();
        BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsDisplayMagnitude_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_CurrentRadsDisplayMagnitude

// @f4 0x140aa9050  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_CurrentRadsDisplayMagnitude {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadsDisplayMagnitude {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadsDisplayMagnitude();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadsDisplayMagnitude* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadsDisplayMagnitude;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadsDisplayMagnitudeSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadsDisplayMagnitudeSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadsDisplayMagnitude) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadsDisplayMagnitude->~BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadsDisplayMagnitude();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadsDisplayMagnitude = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_CurrentRadsDisplayMagnitude

// @f4 0x140aa9080  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTEventSink_CurrentRadsDisplayMagnitude {
struct BSTEventSinkCurrentRadsDisplayMagnitude;  // BSTEventSink<CurrentRadsDisplayMagnitude>

// BSTArray<BSTEventSink<CurrentRadsDisplayMagnitude>*, BSTArrayHeapAllocator>
struct BSTEventSinkCurrentRadsDisplayMagnitudePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkCurrentRadsDisplayMagnitudePtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkCurrentRadsDisplayMagnitude*));
}
}   // namespace ns_BSTArray_MoveItems_BSTEventSink_CurrentRadsDisplayMagnitude

// @f4 0x140aa90b0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_CurrentRadsDisplayMagnitude {
struct BSTEventSinkBSTValueRequestEventCurrentRadsDisplayMagnitude;  // BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadsDisplayMagnitude>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCurrentRadsDisplayMagnitudePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventCurrentRadsDisplayMagnitudePtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkBSTValueRequestEventCurrentRadsDisplayMagnitude*));
}
}   // namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_CurrentRadsDisplayMagnitude

// @f4 0x140aa90e0  bscore/bstevent.h:207
namespace ns_BSTEventSource_BSTValueRequestEvent_CurrentRadsDisplayMagnitude_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class BSTEventSource_BSTValueRequestEvent_CurrentRadsDisplayMagnitude;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, BSTEventSource_BSTValueRequestEvent_CurrentRadsDisplayMagnitude* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class BSTEventSource_BSTValueRequestEvent_CurrentRadsDisplayMagnitude {
public:
    BSSpinLock mLock;
    BSTArray<UnknownSink*> pSinksA;
    BSTArray<UnknownSink*> pPendingRegistersA;
    BSTArray<UnknownSink*> pPendingUnregistersA;
    int8_t cNotifying;

    void BSTEventSource_BSTValueRequestEvent_CurrentRadsDisplayMagnitude_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void BSTEventSource_BSTValueRequestEvent_CurrentRadsDisplayMagnitude::BSTEventSource_BSTValueRequestEvent_CurrentRadsDisplayMagnitude_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&mLock, nullptr);
    if (!cNotifying && pPendingRegistersA.size) {
        for (auto& sink : pPendingRegistersA) {
            if (pSinksA.GetItemIndex(sink) == (uint32_t)-1) {
                pSinksA.Add(sink);
            }
        }
        pPendingRegistersA.Clear();
    }
    ++cNotifying;
    for (auto& sink : pSinksA) {
        if (!pPendingUnregistersA.size || pPendingUnregistersA.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--cNotifying && pPendingUnregistersA.size) {
        for (auto& sink : pPendingUnregistersA) {
            uint32_t index = pSinksA.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                pSinksA.RemoveFast(index);
            }
        }
        pPendingUnregistersA.Clear();
    }
    mLock.Unlock();
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_CurrentRadsDisplayMagnitude_Notify

// @f4 0x140aa93e0  bscore/BSTValueEvent.h:294
namespace ns_BSTValueEventSink_CurrentRadsDisplayMagnitude_OnEventReceived {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. BSTValueEventSink<Event> seen as its fields: the held value, a changed flag and the lock
// guarding them.
template <class Event>
struct ValueEventSinkFields {
    void* vtable;                      // 00
    OptionalEventValue<Event> EventDataStruct_OptionalValue;   // 08
    bool EventDataStruct_EventReceived;                      // 0A
    char pad0B;                        // 0B
    BSSpinLock DataLock;                   // 0C
};

// src: RTTI (CurrentRadsDisplayMagnitude): the event; its value is four bytes.
struct CurrentRadsDisplayMagnitude {
    uint32_t value;
};

// src: reasoned name (BSTValueEventSink<CurrentRadsDisplayMagnitude>, called from its ProcessEvent at 0x140aa9480). Stores the value
// sent and marks it changed, under the sink's lock.
void BSTValueEventSink_CurrentRadsDisplayMagnitude_OnEventReceived(ValueEventSinkFields<CurrentRadsDisplayMagnitude>* sink, const OptionalEventValue<CurrentRadsDisplayMagnitude>* arRHS)
{
    BSAutoSpinLock locker(&sink->DataLock);
    sink->EventDataStruct_OptionalValue = *arRHS;
    sink->EventDataStruct_EventReceived = true;
}
}   // namespace ns_BSTValueEventSink_CurrentRadsDisplayMagnitude_OnEventReceived

// @f4 0x140aa9480  bscore/BSTValueEvent.h:210
namespace ns_BSTValueEventSink_CurrentRadsDisplayMagnitude_ProcessEvent {
void BSTValueEventSink_CurrentRadsDisplayMagnitude_OnEventReceived();

int BSTValueEventSink_CurrentRadsDisplayMagnitude_ProcessEvent()
{
    BSTValueEventSink_CurrentRadsDisplayMagnitude_OnEventReceived();
    return Continue;
}
}   // namespace ns_BSTValueEventSink_CurrentRadsDisplayMagnitude_ProcessEvent

// @f4 0x140aa9490  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_CurrentRadsDisplayMagnitude_ProcessEvent {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsDisplayMagnitude;
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink(void* target, void* source);

// src: REASONED; Runs the callback and releases the static object.
int BSTGlobalEvent_EventSource_CurrentRadsDisplayMagnitude_ProcessEvent(void* source, void*, void* apEventSource) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink(apEventSource, source);
    if (BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsDisplayMagnitude) {
        BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsDisplayMagnitude->Destroy(false);
        BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsDisplayMagnitude = nullptr;
    }
    return Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_CurrentRadsDisplayMagnitude_ProcessEvent

// @f4 0x140aa94d0  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_CurrentRadsDisplayMagnitude {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    Continue = 0,
    Stop = 1
};



struct CurrentRadsDisplayMagnitude;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude > >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadsDisplayMagnitude;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsDisplayMagnitude > >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadsDisplayMagnitude) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadsDisplayMagnitude->~EventSource();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadsDisplayMagnitude = nullptr;
    }
    return Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_CurrentRadsDisplayMagnitude

// @f4 0x140aa9610  bscore/bstevent.h:131
namespace ns_BSTEventSource_CurrentRadsDisplayMagnitude_RegisterSink {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct BSTEventSource_CurrentRadsDisplayMagnitude
{
	BSSpinLock mLock;
	PointerArray pSinksA;
	PointerArray pPendingRegistersA;
	PointerArray pPendingUnregistersA;
	uint8_t cNotifying;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_CurrentRadsDisplayMagnitude_RegisterSink(BSTEventSource_CurrentRadsDisplayMagnitude* lists, void* pSink)
{
	if (!pSink)
		return;
	BSSpinLock_Lock(&lists->mLock, 0);
	if (lists->cNotifying > 0)
		lists->pPendingRegistersA.AddUnique(pSink);
	else
		lists->pSinksA.AddUnique(pSink);
	uint32_t index = lists->pPendingUnregistersA.Find(pSink);
	if (index != 0xFFFFFFFF)
		lists->pPendingUnregistersA.RemoveAt(index);
	uint32_t count = lists->mLock.lockCount;
	if (count - 1 == 0)
	{
		lists->mLock.owningThread = 0;
		_mm_mfence();
		_InterlockedCompareExchange((long*)&lists->mLock.lockCount, 0, count);
	}
	else
	{
		_InterlockedDecrement((long*)&lists->mLock.lockCount);
	}
}
}   // namespace ns_BSTEventSource_CurrentRadsDisplayMagnitude_RegisterSink

// @f4 0x140aa97c0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSTEventSink_CurrentRadsDisplayMagnitude {
void BSTArray_RemoveFast_BSTEventSink_CurrentRadsDisplayMagnitude(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_BSTEventSink_CurrentRadsDisplayMagnitude

// @f4 0x140aa9820  bscore/BSTArray.inl:1146
void BSTArray_RemoveFast_BSTValueRequestEvent_CurrentRadsDisplayMagnitude(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}

// @f4 0x140aa9880  bscore/bsstring.h:813
namespace ns_BSStringT_char_16_FixedLengthMemoryManagementPol_SPrintF {
void BSStringT_char_16_FixedLengthMemoryManagementPol_VSPrintF(void* target, const char* format, va_list arguments);  // the va_list form

// src: reasoned name (one instance of a variadic forwarder). Collects the arguments after the format and hands
// them to 0x140aa9c90.
void BSStringT_char_16_FixedLengthMemoryManagementPol_SPrintF(void* target, const char* apFormat, ...)
{
    va_list arguments;
    va_start(arguments, apFormat);
    BSStringT_char_16_FixedLengthMemoryManagementPol_VSPrintF(target, apFormat, arguments);
}
}   // namespace ns_BSStringT_char_16_FixedLengthMemoryManagementPol_SPrintF

// @f4 0x140aa98d0  bscore/bsstring.h:717
struct StaticString {
    char pMemberString[0x10];
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;

    // Copies up to maxLen characters into fixed inline buffer storage.
    // src: reasoned name
    bool Set(const char* src, size_t maxLen);
};


bool StaticString::Set(const char* src, size_t maxLen) {
    size_t slen = src ? strlen(src) : 0;
    if (!maxLen) {
        maxLen = slen + 1;
    } else {
        ++maxLen;
    }
    if (maxLen > sMaxLen) {
        pString = pMemberString;
        sMaxLen = 0x10;
        if (maxLen > 0x10) {
            maxLen = 0x10;
        }
    }
    if (maxLen <= slen) {
        slen = maxLen - 1;
    }
    if (pString) {
        if (src) {
            if (sMaxLen >= 1) {
                size_t copyCap = (sMaxLen < slen) ? sMaxLen : slen;
                if (src + slen > pString && pString + copyCap > src) {
                    memmove_s(pString, copyCap, src, slen);
                } else {
                    memcpy_s(pString, copyCap, src, slen);
                }
                pString[slen] = '\0';
                sLen = (uint16_t)(slen <= 0xffff ? slen : 0xffff);
            } else {
                sLen = 0;
            }
        } else if (maxLen) {
            *pString = '\0';
            sLen = 0;
        } else {
            pString = 0;
            sLen = 0;
            sMaxLen = 0;
        }
    }
    return slen != 0;
}

// @f4 0x140aa9af0  bscore/bstevent.h:166
namespace ns_BSTEventSource_CurrentRadsDisplayMagnitude_UnregisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct BSTEventSource_CurrentRadsDisplayMagnitude
{
    BSSpinLock mLock;
    SinkArray sinks;
    SinkArray pPendingRegistersA;
    SinkArray pPendingUnregistersA;
    uint8_t cNotifying;
};

void BSTArray_RemoveFast_BSTEventSink_CurrentRadsDisplayMagnitude(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void BSTEventSource_CurrentRadsDisplayMagnitude_UnregisterSink(BSTEventSource_CurrentRadsDisplayMagnitude* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->mLock, 0);
    if (source->cNotifying > 0)
    {
        SinkArray* list = &source->pPendingUnregistersA;
        if (source->pPendingUnregistersA.Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        uint32_t found = list->Find(pSink);
        if (found != 0xFFFFFFFF)
            BSTArray_RemoveFast_BSTEventSink_CurrentRadsDisplayMagnitude(list, found, 1);
    }
    uint32_t index = source->pPendingRegistersA.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pPendingRegistersA.RemoveAt(index);
    uint32_t count = source->mLock.lockCount;
    if (count - 1 == 0)
    {
        source->mLock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&source->mLock.lockCount, 0, count);
    }
    else
    {
        _InterlockedDecrement((long*)&source->mLock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_CurrentRadsDisplayMagnitude_UnregisterSink

// @f4 0x140aa9c90  bscore/bsstring.h:779
namespace ns_BSStringT_char_16_FixedLengthMemoryManagementPol_VSPrintF {
struct BSStringT_char_16_FixedLengthMemoryManagementPol {
    uint64_t b000;
    uint64_t b008;
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;

    int BSStringT_char_16_FixedLengthMemoryManagementPol_VSPrintF(char* fmt, va_list args);
};

// Formats a va_list string into a 4KB stack buffer and assigns it to the fixed-capacity string.
// src: reasoned name
int BSStringT_char_16_FixedLengthMemoryManagementPol::BSStringT_char_16_FixedLengthMemoryManagementPol_VSPrintF(char* apFormat, va_list aList) {
    char pstring[4096];
    if (strlen(apFormat) > 4096) {
        apFormat[4095] = '\0';
    }
    int res = vsprintf_s(pstring, sizeof(pstring), apFormat, aList);
    size_t len = strlen(pstring);
    size_t needed = len + 1;
    size_t curCap = sMaxLen;
    if (needed > curCap) {
        pString = reinterpret_cast<char*>(this);
        sMaxLen = 16;
        if (needed > 16) {
            needed = 16;
        }
    }
    if (needed <= len) {
        len = needed - 1;
    }
    if (pString) {
        uint16_t cap16 = sMaxLen;
        if (cap16 >= 1) {
            size_t capSz = cap16;
            size_t copyLen = (capSz < len) ? capSz : len;
            if (pstring + len > pString && pString + copyLen > pstring) {
                memmove_s(pString, copyLen, pstring, len);
            } else {
                memcpy_s(pString, copyLen, pstring, len);
            }
            pString[len] = '\0';
            sLen = static_cast<uint16_t>(len <= 0xffff ? len : 0xffff);
        } else {
            sLen = 0;
        }
    }
    return res;
}
}   // namespace ns_BSStringT_char_16_FixedLengthMemoryManagementPol_VSPrintF

// @f4 0x142a80ed0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_HUDRadiationMeter[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_HUDRadiationMeter()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_HUDRadiationMeter, 0);
}

// @f4 0x142bcac40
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
