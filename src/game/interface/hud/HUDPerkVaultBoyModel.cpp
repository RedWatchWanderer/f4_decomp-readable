// Functions of game/interface/hud/HUDPerkVaultBoyModel in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "MemoryManager.h"
#include "shared/BSTArrayIterator.h"
#include "shared/BSTValueEventSourceSingleton.h"
#include "shared/BSTValueState.h"
#include "shared/EntryManager.h"
#include "shared/GlobalEventSourceHolder.h"
#include "shared/LockFields.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OptionalEventValue.h"
#include "shared/OwnerStandIn.h"
#include "shared/Part.h"
#include "shared/RegisteredObject.h"
#include "shared/ShowingPerkVaultBoyState.h"
#include "BSFixedString.h"
#include "shared/QueueEntry.h"
#include "BSTEventSource.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/HUDPerkVaultBoyData.h"
#include "enums/BSEventNotifyControl.h"
#include "layout/BSResource_RHandleType_Entry_BSAnimationDBData.h"
#include "layout/BSResource_RHandleType_Entry_CpuBuffer.h"

template <class L, class R> struct ArrayEqualFunctor;
template <class Event> class BSTValueRequestEvent;
class ShowingDialogueSpeechChallengeAnim;
class ShowingVATSCritAnim;

// @f4 0x140a7ac80  game/interface/hud/HUDPerkVaultBoyModel.cpp:26
namespace ns_HUDPerkVaultBoyModel_ctor {
extern unsigned char HUDPerkVaultBoyModel_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern void* BSTSingletonSDMBase_pinstanceS_HUDPerkVaultBoyData;
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_HUDPerkVaultBoyData[];

extern "C" void BSTValueEventSource_HUDPerkVaultBoySwfDisplayEvent_ctor(void*);
extern "C" void BSTValueEventSink_ShowingPerkVaultBoyState_ctor(void*);
extern "C" void BSTValueEventSink_ShowingVATSCritAnim_ctor(void*);
extern "C" void BSTValueEventSink_ShowingDialogueSpeechChallengeAnim_ctor(void*);
extern "C" void* BSTGlobalEvent_EventSource_HUDPerkVaultBoyData_ctor(void*, void*);
extern "C" void BSTEventSource_HUDPerkVaultBoyData_RegisterSink(void*, void*);

struct BSTObjectArena_HUDPerkVaultBoyData_BSTObjectArenaHeapAlloc_32
{
    void* pHead;
    void* ppTail;
    void* pCurr;
    void* pAvail;
    void* pCurrAddPos;
    void* pCurrHeadPos;
    uint32_t Size;
};

struct CountdownTimer
{
    void* StartTime;
    void* EndTime;
    uint8_t IsActive;
};

struct BSSpinLock
{
    union
    {
        volatile uint64_t both;
        struct
        {
            volatile uint32_t m0;
            volatile uint32_t m4;
        };
    };
};

struct HUDPerkVaultBoyModel
{
    void* vftable;
    BSTObjectArena_HUDPerkVaultBoyData_BSTObjectArenaHeapAlloc_32 DisplayDataA;
    uint8_t pad40[0x30];
    uint8_t CurrentPerkVB[0x18];
    uint8_t HUDShowingVaultBoy[0x18];
    uint8_t VATSShowingAnim[0x18];
    CountdownTimer CooldownTimer;
    BSSpinLock DataLock;
};

HUDPerkVaultBoyModel* HUDPerkVaultBoyModel_ctor(HUDPerkVaultBoyModel* self)
{
    uint8_t* zero = 0;
    void* vftable = HUDPerkVaultBoyModel_vftable;
    BSTObjectArena_HUDPerkVaultBoyData_BSTObjectArenaHeapAlloc_32* arena;
    void* eventSource;

    self->vftable = vftable;
    arena = &self->DisplayDataA;
    arena->pHead = zero;
    arena->ppTail = arena;
    arena->pCurr = zero;
    arena->pAvail = zero;
    arena->pCurrAddPos = zero;
    arena->pCurrHeadPos = zero;
    arena->Size = (uint32_t)zero;
    BSTValueEventSource_HUDPerkVaultBoySwfDisplayEvent_ctor((uint8_t*)self + 0x40);
    BSTValueEventSink_ShowingPerkVaultBoyState_ctor((uint8_t*)self + 0x70);
    BSTValueEventSink_ShowingVATSCritAnim_ctor((uint8_t*)self + 0x88);
    BSTValueEventSink_ShowingDialogueSpeechChallengeAnim_ctor((uint8_t*)self + 0xa0);
    self->CooldownTimer.StartTime = zero;
    self->CooldownTimer.EndTime = zero;
    self->CooldownTimer.IsActive = (uint8_t)zero;
    (&self->DataLock.m0)[0] = (uint32_t)zero;
    (&self->DataLock.m4)[0] = (uint32_t)zero;
    eventSource = (void*)self->DataLock.both;
    eventSource = BSTSingletonSDMBase_pinstanceS_HUDPerkVaultBoyData;
    if (!eventSource)
    {
        eventSource = BSTGlobalEvent_EventSource_HUDPerkVaultBoyData_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_HUDPerkVaultBoyData[0], (uint8_t*)BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        (&BSTSingletonSDMBase_pinstanceS_HUDPerkVaultBoyData)[0] = eventSource;
    }
    BSTEventSource_HUDPerkVaultBoyData_RegisterSink((uint8_t*)eventSource + 0x10, self);
    return self;
}
}   // namespace ns_HUDPerkVaultBoyModel_ctor

// @f4 0x140a7aee0  game/interface/hud/HUDPerkVaultBoyModel.cpp:38
namespace ns_HUDPerkVaultBoyModel_UpdateHUDModel {
extern void BSSpinLock_Lock(BSSpinLock *, unsigned);
struct QueueLock {
  BSSpinLock *mutex;
  explicit QueueLock(BSSpinLock &lock) : mutex(&lock) {
    BSSpinLock_Lock(mutex, 0);
  }
  void release() const {
    if (mutex) {
      long *count = (long*)&mutex->lockCount;
      long previous = *count;
      if (previous - 1 == 0) {
        mutex->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange(count, 0, previous);
      } else
        _InterlockedDecrement(count);
    }
  }
};
extern void BSFixedString_dtor(BSFixedString *);
struct Message {
  BSFixedString text;
  unsigned long long payload;
  bool first, second, third;
};
struct BSTValueEventSource_HUDPerkVaultBoySwfDisplayEvent {
  void *binding;
  Message value;
  bool OptionalValue_hasValue;
  unsigned revision;
  BSSpinLock DataLock;
  bool hasValue() {
    QueueLock guard(DataLock);
    bool result = OptionalValue_hasValue;
    guard.release();
    return result;
  }
};
struct BoolSlot {
  void *binding;
  bool EventDataStruct_OptionalValue_AlignedBuffer, EventDataStruct_OptionalValue_hasValue;
  BSSpinLock DataLock;
  bool isSet() {
    QueueLock guard(DataLock);
    bool result = false;
    if (EventDataStruct_OptionalValue_hasValue)
      result = EventDataStruct_OptionalValue_AlignedBuffer == true;
    guard.release();
    return result;
  }
};
struct BSTObjectArena_HUDPerkVaultBoyData_BSTObjectArenaHeapAlloc_32 {
  struct Page {
    Message cBuffer[32];
    Page *pNext;
  };
  Page *pHead, **ppTail, *pCurr, *pAvail;
  Message *pCurrAddPos, *pCurrHeadPos;
  unsigned Size;
};
struct CountdownTimer {
  unsigned long long StartTime, EndTime;
  bool IsActive;
};
struct HUDPerkVaultBoyModel {
  void *model;
  BSTObjectArena_HUDPerkVaultBoyData_BSTObjectArenaHeapAlloc_32 DisplayDataA;
  BSTValueEventSource_HUDPerkVaultBoySwfDisplayEvent CurrentPerkVB;
  BoolSlot HUDShowingVaultBoy, VATSShowingAnim, ShowingSpeechChallenge;
  CountdownTimer CooldownTimer;
  BSSpinLock DataLock;
    void UpdateHUDModel();
};
extern void BSTValueEventSource_HUDPerkVaultBoySwfDisplayEvent_ClearValue(BSTValueEventSource_HUDPerkVaultBoySwfDisplayEvent *);
extern void BSTValueEventSource_HUDPerkVaultBoySwfDisplayEvent_SetValue(BSTValueEventSource_HUDPerkVaultBoySwfDisplayEvent *, Message *);
extern unsigned long long appTimer_uiLastTime;
extern unsigned uPerkVaultBoyCooldownTimeMS_uValue_str;
void HUDPerkVaultBoyModel::UpdateHUDModel() {
  bool first = CurrentPerkVB.hasValue() &&
               (CurrentPerkVB.value.first || CurrentPerkVB.value.second);
  bool third = CurrentPerkVB.hasValue() && CurrentPerkVB.value.third;
  bool general = CurrentPerkVB.hasValue() && !first && !third;
  bool showFirst = this->VATSShowingAnim.isSet();
  bool showThird = this->ShowingSpeechChallenge.isSet();
  bool showGeneral = this->HUDShowingVaultBoy.isSet();
  if ((first && !showFirst) || (third && !showThird) ||
      (general && !showGeneral)) {
    BSTValueEventSource_HUDPerkVaultBoySwfDisplayEvent_ClearValue(&CurrentPerkVB);
    unsigned duration = uPerkVaultBoyCooldownTimeMS_uValue_str;
    CooldownTimer.StartTime = appTimer_uiLastTime;
    CooldownTimer.EndTime = appTimer_uiLastTime + duration;
    CooldownTimer.IsActive = true;
  }
  if (CooldownTimer.IsActive) {
    if (appTimer_uiLastTime >= CooldownTimer.EndTime)
      CooldownTimer.IsActive = false;
    if (CooldownTimer.IsActive)
      return;
  }
  if (!CurrentPerkVB.hasValue()) {
    QueueLock guard(DataLock);
    if (DisplayDataA.Size) {
      BSTValueEventSource_HUDPerkVaultBoySwfDisplayEvent_SetValue(&CurrentPerkVB, DisplayDataA.pCurrHeadPos);
      BSTObjectArena_HUDPerkVaultBoyData_BSTObjectArenaHeapAlloc_32 &queue = DisplayDataA;
      BSFixedString_dtor(&queue.pCurrHeadPos->text);
      if (++queue.pCurrHeadPos >= queue.pHead->cBuffer + 32) {
        BSTObjectArena_HUDPerkVaultBoyData_BSTObjectArenaHeapAlloc_32::Page *next = queue.pHead->pNext;
        if (queue.pHead == queue.pCurr) {
          queue.pCurrAddPos = 0;
          queue.pCurrHeadPos = 0;
          queue.ppTail = &queue.pHead;
          queue.pCurr = 0;
        } else
          queue.pCurrHeadPos = next->cBuffer;
        queue.pHead->pNext = queue.pAvail;
        queue.pAvail = queue.pHead;
        queue.pHead = next;
      }
      --queue.Size;
    }
    guard.release();
  }
}
}   // namespace ns_HUDPerkVaultBoyModel_UpdateHUDModel

// @f4 0x140a7b230  game/interface/hud/HUDPerkVaultBoyModel.cpp:83
namespace ns_HUDPerkVaultBoyModel_ProcessEvent {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};


struct HUDPerkVaultBoyModel {
    uint8_t unk00[8];
    uint8_t sub8[0xc8];
    BSSpinLock lock;
};

extern "C" {
HUDPerkVaultBoyData* BSTObjectArena_HUDPerkVaultBoyData_BSTObjectArenaHeapAlloc_32_Reserve(void* sub8);
void BSFixedString_ctor_2(void* dst, const void* src);
}

void* HUDPerkVaultBoyModel_ProcessEvent(HUDPerkVaultBoyModel* self, const HUDPerkVaultBoyData* arEvent) {
    LockGuard guard(&self->lock);
    HUDPerkVaultBoyData* dst = BSTObjectArena_HUDPerkVaultBoyData_BSTObjectArenaHeapAlloc_32_Reserve(self->sub8);
    if (dst) {
        BSFixedString_ctor_2(&dst->SwfName, &arEvent->SwfName);
        dst->pSoundForm = arEvent->pSoundForm;
        dst->VATSCritAppliedAnim = arEvent->VATSCritAppliedAnim;
        dst->VATSCritFilledAnim = arEvent->VATSCritFilledAnim;
        dst->DialogueSpeechChallengeAnim = arEvent->DialogueSpeechChallengeAnim;
    }
    return 0;
}
}   // namespace ns_HUDPerkVaultBoyModel_ProcessEvent

// @f4 0x140a7b2f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDPerkVaultBoyModel_lambda_486da62b_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, layout::BSResource_Entry_BSAnimationDBData* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool HUDPerkVaultBoyModel_lambda_486da62b_operator_call(uint32_t* key, layout::BSResource_RHandleType_Entry_BSAnimationDBData* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, aHandle->pEntry, *key);
    }
    return false;
}
}   // namespace ns_HUDPerkVaultBoyModel_lambda_486da62b_operator_call

// @f4 0x140a7b370  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDPerkVaultBoyModel_lambda_81f865fd_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, layout::BSResource_Entry_CpuBuffer* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool HUDPerkVaultBoyModel_lambda_81f865fd_operator_call(uint32_t* key, layout::BSResource_RHandleType_Entry_CpuBuffer* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, aHandle->pEntry, *key);
    }
    return false;
}
}   // namespace ns_HUDPerkVaultBoyModel_lambda_81f865fd_operator_call

// @f4 0x140a7b400  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDPerkVaultBoyModel_lambda_61552c9b_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t Ctrl;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool HUDPerkVaultBoyModel_lambda_61552c9b_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->Ctrl & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->Ctrl;
    }
    return true;
}
}   // namespace ns_HUDPerkVaultBoyModel_lambda_61552c9b_operator_call

// @f4 0x140a7b450  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDPerkVaultBoyModel_lambda_61552c9b_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDPerkVaultBoyModel_lambda_61552c9b_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_HUDPerkVaultBoyModel_lambda_61552c9b_helper_func_cdecl

// @f4 0x140a7b4d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDPerkVaultBoyModel_lambda_0bb7c2cf_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool HUDPerkVaultBoyModel_lambda_0bb7c2cf_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_HUDPerkVaultBoyModel_lambda_0bb7c2cf_operator_call

// @f4 0x140a7b4f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDPerkVaultBoyModel_lambda_0bb7c2cf_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool HUDPerkVaultBoyModel_lambda_0bb7c2cf_helper_func_cdecl(void* aHandle) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_HUDPerkVaultBoyModel_lambda_0bb7c2cf_helper_func_cdecl

// @f4 0x140a7b660  bscore/bstarrayalg.h:197
namespace ns_Find_HUDPerkVaultBoyData_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_HUDPerkVaultBoyData_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex,
    const ArrayEqualFunctor<BSTEventSink<HUDPerkVaultBoyData>*,BSTEventSink<HUDPerkVaultBoyData>*>& arFunctor) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_HUDPerkVaultBoyData_ArrayEqualFunctor

// @f4 0x140a7b6b0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_HUDPerkVaultBoyData {
struct BSTArray_BSTEventSink_HUDPerkVaultBoyData__ptr {
    void** pBuffer;
    uint32_t iAllocSize;
    uint32_t field_c;
    uint32_t iSize;
};
int32_t Find_BSTEventSink_HUDPerkVaultBoyData(BSTArray_BSTEventSink_HUDPerkVaultBoyData__ptr* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->iSize && index == -1; ++i) {
        if (arArray->pBuffer[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_HUDPerkVaultBoyData

// @f4 0x140a7b700  bscore/bstarrayalg.h:197
namespace ns_Find_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex,
    const ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim> >*,BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim> >*>& arFunctor) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim_ArrayEqualFunctor

// @f4 0x140a7b750  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim {
struct BSTArray {
    void** pBuffer;
    uint32_t iAllocSize;
    uint32_t field_c;
    uint32_t iSize;
};
int32_t Find_BSTEventSink_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim(BSTArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->iSize && index == -1; ++i) {
        if (arArray->pBuffer[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim

// @f4 0x140a7b7a0  bscore/bstarrayalg.h:197
namespace ns_Find_BSTValueRequestEvent_ShowingVATSCritAnim_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BSTValueRequestEvent_ShowingVATSCritAnim_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex,
    const ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim> >*,BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim> >*>& arFunctor) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTValueRequestEvent_ShowingVATSCritAnim_ArrayEqualFunctor

// @f4 0x140a7b7f0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BSTValueRequestEvent_ShowingVATSCritAnim {
struct BSTArray {
    void** pBuffer;
    uint32_t iAllocSize;
    uint32_t field_c;
    uint32_t iSize;
};
int32_t Find_BSTEventSink_BSTValueRequestEvent_ShowingVATSCritAnim(BSTArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->iSize && index == -1; ++i) {
        if (arArray->pBuffer[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BSTValueRequestEvent_ShowingVATSCritAnim

// @f4 0x140a7b840  bscore/bstarrayalg.h:197
namespace ns_Find_ShowingDialogueSpeechChallengeAnim_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_ShowingDialogueSpeechChallengeAnim_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex,
    const ArrayEqualFunctor<BSTEventSink<ShowingDialogueSpeechChallengeAnim>*,BSTEventSink<ShowingDialogueSpeechChallengeAnim>*>& arFunctor) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_ShowingDialogueSpeechChallengeAnim_ArrayEqualFunctor

// @f4 0x140a7b890  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_ShowingDialogueSpeechChallengeAnim {
struct BSTArray_BSTEventSink_ShowingDialogueSpeechChallengeAnim__ptr {
    void** pBuffer;
    uint32_t iAllocSize;
    uint32_t field_c;
    uint32_t iSize;
};
int32_t Find_BSTEventSink_ShowingDialogueSpeechChallengeAnim(BSTArray_BSTEventSink_ShowingDialogueSpeechChallengeAnim__ptr* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->iSize && index == -1; ++i) {
        if (arArray->pBuffer[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_ShowingDialogueSpeechChallengeAnim

// @f4 0x140a7b8e0  bscore/bstarrayalg.h:197
namespace ns_Find_ShowingVATSCritAnim_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_ShowingVATSCritAnim_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex,
    const ArrayEqualFunctor<BSTEventSink<ShowingVATSCritAnim>*,BSTEventSink<ShowingVATSCritAnim>*>& arFunctor) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_ShowingVATSCritAnim_ArrayEqualFunctor

// @f4 0x140a7b930  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_ShowingVATSCritAnim {
struct BSTArray_BSTEventSink_ShowingVATSCritAnim__ptr {
    void** pBuffer;
    uint32_t iAllocSize;
    uint32_t field_c;
    uint32_t iSize;
};
int32_t Find_BSTEventSink_ShowingVATSCritAnim(BSTArray_BSTEventSink_ShowingVATSCritAnim__ptr* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->iSize && index == -1; ++i) {
        if (arArray->pBuffer[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_ShowingVATSCritAnim

// @f4 0x140a7b980  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_HUDPerkVaultBoyData {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_HUDPerkVaultBoyData[];
extern void* BSTSingletonSDMBase_pinstanceS_HUDPerkVaultBoyData;
void* BSTGlobalEvent_EventSource_HUDPerkVaultBoyData_ctor(void*, void*);

void BSTSingletonSDM_InitSDM_HUDPerkVaultBoyData(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_HUDPerkVaultBoyData == 0)
    {
        BSTSingletonSDMBase_pinstanceS_HUDPerkVaultBoyData = BSTGlobalEvent_EventSource_HUDPerkVaultBoyData_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_HUDPerkVaultBoyData, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_HUDPerkVaultBoyData

// @f4 0x140a7b9b0  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim;
void* BSTGlobalEvent_EventSource_ctor_ShowingDialogueSpeechChallengeAnim(void*, void*);

void BSTSingletonSDM_InitSDM_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim = BSTGlobalEvent_EventSource_ctor_ShowingDialogueSpeechChallengeAnim(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim

// @f4 0x140a7b9e0  bscore/bstsingleton.h:186
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingVATSCritAnim[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingVATSCritAnim;
void* BSTGlobalEvent_EventSource_BSTValueRequestEvent_ShowingVATSCritAnim_ctor(void*, void*);

void BSTSingletonSDM_InitSDM_BSTValueRequestEvent_ShowingVATSCritAnim(void* apArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingVATSCritAnim == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingVATSCritAnim = BSTGlobalEvent_EventSource_BSTValueRequestEvent_ShowingVATSCritAnim_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingVATSCritAnim, apArg1);
    }
}

// @f4 0x140a7ba10  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_ShowingDialogueSpeechChallengeAnim {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingDialogueSpeechChallengeAnim[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingDialogueSpeechChallengeAnim;
void* BSTGlobalEvent_EventSource_ShowingDialogueSpeechChallengeAnim_ctor(void*, void*);

void BSTSingletonSDM_InitSDM_BSTGlobalEvent_ShowingDialogueSpeechChallengeAnim(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ShowingDialogueSpeechChallengeAnim == 0)
    {
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingDialogueSpeechChallengeAnim = BSTGlobalEvent_EventSource_ShowingDialogueSpeechChallengeAnim_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingDialogueSpeechChallengeAnim, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_ShowingDialogueSpeechChallengeAnim

// @f4 0x140a7ba40  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_ShowingVATSCritAnim {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingVATSCritAnim[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim;
void* BSTGlobalEvent_EventSource_ShowingVATSCritAnim_ctor(void*, void*);

void BSTSingletonSDM_InitSDM_BSTGlobalEvent_ShowingVATSCritAnim(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim == 0)
    {
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim = BSTGlobalEvent_EventSource_ShowingVATSCritAnim_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingVATSCritAnim, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_ShowingVATSCritAnim

// @f4 0x140a7ba70  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_HUDPerkVaultBoyData {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_HUDPerkVaultBoyData[];
extern void* BSTSingletonSDMBase_pinstanceS_HUDPerkVaultBoyData;
void* BSTGlobalEvent_EventSource_HUDPerkVaultBoyData_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM_HUDPerkVaultBoyData(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_HUDPerkVaultBoyData == 0)
    {
        BSTSingletonSDMBase_pinstanceS_HUDPerkVaultBoyData = BSTGlobalEvent_EventSource_HUDPerkVaultBoyData_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_HUDPerkVaultBoyData, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_HUDPerkVaultBoyData

// @f4 0x140a7baa0  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim;
void* BSTGlobalEvent_EventSource_ctor_ShowingDialogueSpeechChallengeAnim(void*, void*);

void BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim = BSTGlobalEvent_EventSource_ctor_ShowingDialogueSpeechChallengeAnim(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim

// @f4 0x140a7bad0  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_ShowingVATSCritAnim {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingVATSCritAnim[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingVATSCritAnim;
void* BSTGlobalEvent_EventSource_BSTValueRequestEvent_ShowingVATSCritAnim_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_ShowingVATSCritAnim(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingVATSCritAnim == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingVATSCritAnim = BSTGlobalEvent_EventSource_BSTValueRequestEvent_ShowingVATSCritAnim_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingVATSCritAnim, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_ShowingVATSCritAnim

// @f4 0x140a7bb00  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_ShowingDialogueSpeechChallengeAnim {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingDialogueSpeechChallengeAnim[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingDialogueSpeechChallengeAnim;
void* BSTGlobalEvent_EventSource_ShowingDialogueSpeechChallengeAnim_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM_EventSource_ShowingDialogueSpeechChallengeAnim(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ShowingDialogueSpeechChallengeAnim == 0)
    {
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingDialogueSpeechChallengeAnim = BSTGlobalEvent_EventSource_ShowingDialogueSpeechChallengeAnim_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingDialogueSpeechChallengeAnim, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_ShowingDialogueSpeechChallengeAnim

// @f4 0x140a7bb30  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_ShowingVATSCritAnim {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingVATSCritAnim[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim;
void* BSTGlobalEvent_EventSource_ShowingVATSCritAnim_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM_EventSource_ShowingVATSCritAnim(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim == 0)
    {
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim = BSTGlobalEvent_EventSource_ShowingVATSCritAnim_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingVATSCritAnim, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_ShowingVATSCritAnim

// @f4 0x140a7bb60  bscore/bstarrayalg.h:305
namespace ns_IsInArray_HUDPerkVaultBoyData_ArrayEqualFunctor {
struct BSTEventSinkHUDPerkVaultBoyData;  // BSTEventSink<HUDPerkVaultBoyData>

// BSTArray<BSTEventSink<HUDPerkVaultBoyData>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDPerkVaultBoyDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<HUDPerkVaultBoyData>*, BSTEventSink<HUDPerkVaultBoyData>*>: tells whether two items are the same.
struct BSTEventSinkHUDPerkVaultBoyDataEqualFunctor {
    bool operator()(const BSTEventSinkHUDPerkVaultBoyData* a, const BSTEventSinkHUDPerkVaultBoyData* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkHUDPerkVaultBoyDataPtrArray& arArray, BSTEventSinkHUDPerkVaultBoyData*& arValue, BSTEventSinkHUDPerkVaultBoyDataEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkHUDPerkVaultBoyData**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_HUDPerkVaultBoyData_ArrayEqualFunctor

// @f4 0x140a7bbc0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_HUDPerkVaultBoyData {
struct BSTEventSinkHUDPerkVaultBoyData;  // BSTEventSink<HUDPerkVaultBoyData>

// BSTArray<BSTEventSink<HUDPerkVaultBoyData>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDPerkVaultBoyDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkHUDPerkVaultBoyDataPtrArray& arArray, BSTEventSinkHUDPerkVaultBoyData*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkHUDPerkVaultBoyData**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_HUDPerkVaultBoyData

// @f4 0x140a7bc20  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim_ArrayEqualFunctor {
struct BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnim;  // BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>*, BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>*>: tells whether two items are the same.
struct BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnimEqualFunctor {
    bool operator()(const BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnim* a, const BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnim* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnimPtrArray& arArray, BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnim*& arValue, BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnimEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnim**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim_ArrayEqualFunctor

// @f4 0x140a7bc80  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim {
struct BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnim;  // BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnimPtrArray& arArray, BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnim*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnim**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim

// @f4 0x140a7bce0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSTValueRequestEvent_ShowingVATSCritAnim_ArrayEqualFunctor {
struct BSTEventSinkBSTValueRequestEventShowingVATSCritAnim;  // BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingVATSCritAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>>*, BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>>*>: tells whether two items are the same.
struct BSTEventSinkBSTValueRequestEventShowingVATSCritAnimEqualFunctor {
    bool operator()(const BSTEventSinkBSTValueRequestEventShowingVATSCritAnim* a, const BSTEventSinkBSTValueRequestEventShowingVATSCritAnim* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSTValueRequestEventShowingVATSCritAnimPtrArray& arArray, BSTEventSinkBSTValueRequestEventShowingVATSCritAnim*& arValue, BSTEventSinkBSTValueRequestEventShowingVATSCritAnimEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBSTValueRequestEventShowingVATSCritAnim**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTValueRequestEvent_ShowingVATSCritAnim_ArrayEqualFunctor

// @f4 0x140a7bd40  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_ShowingVATSCritAnim {
struct BSTEventSinkBSTValueRequestEventShowingVATSCritAnim;  // BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingVATSCritAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSTValueRequestEventShowingVATSCritAnimPtrArray& arArray, BSTEventSinkBSTValueRequestEventShowingVATSCritAnim*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSTValueRequestEventShowingVATSCritAnim**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_ShowingVATSCritAnim

// @f4 0x140a7bda0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_ShowingDialogueSpeechChallengeAnim_ArrayEqualFunctor {
struct BSTEventSinkShowingDialogueSpeechChallengeAnim;  // BSTEventSink<ShowingDialogueSpeechChallengeAnim>

// BSTArray<BSTEventSink<ShowingDialogueSpeechChallengeAnim>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingDialogueSpeechChallengeAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<ShowingDialogueSpeechChallengeAnim>*, BSTEventSink<ShowingDialogueSpeechChallengeAnim>*>: tells whether two items are the same.
struct BSTEventSinkShowingDialogueSpeechChallengeAnimEqualFunctor {
    bool operator()(const BSTEventSinkShowingDialogueSpeechChallengeAnim* a, const BSTEventSinkShowingDialogueSpeechChallengeAnim* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkShowingDialogueSpeechChallengeAnimPtrArray& arArray, BSTEventSinkShowingDialogueSpeechChallengeAnim*& arValue, BSTEventSinkShowingDialogueSpeechChallengeAnimEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkShowingDialogueSpeechChallengeAnim**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_ShowingDialogueSpeechChallengeAnim_ArrayEqualFunctor

// @f4 0x140a7be00  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_ShowingDialogueSpeechChallengeAnim {
struct BSTEventSinkShowingDialogueSpeechChallengeAnim;  // BSTEventSink<ShowingDialogueSpeechChallengeAnim>

// BSTArray<BSTEventSink<ShowingDialogueSpeechChallengeAnim>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingDialogueSpeechChallengeAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkShowingDialogueSpeechChallengeAnimPtrArray& arArray, BSTEventSinkShowingDialogueSpeechChallengeAnim*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkShowingDialogueSpeechChallengeAnim**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_ShowingDialogueSpeechChallengeAnim

// @f4 0x140a7be60  bscore/bstarrayalg.h:305
namespace ns_IsInArray_ShowingVATSCritAnim_ArrayEqualFunctor {
struct BSTEventSinkShowingVATSCritAnim;  // BSTEventSink<ShowingVATSCritAnim>

// BSTArray<BSTEventSink<ShowingVATSCritAnim>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingVATSCritAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<ShowingVATSCritAnim>*, BSTEventSink<ShowingVATSCritAnim>*>: tells whether two items are the same.
struct BSTEventSinkShowingVATSCritAnimEqualFunctor {
    bool operator()(const BSTEventSinkShowingVATSCritAnim* a, const BSTEventSinkShowingVATSCritAnim* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkShowingVATSCritAnimPtrArray& arArray, BSTEventSinkShowingVATSCritAnim*& arValue, BSTEventSinkShowingVATSCritAnimEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkShowingVATSCritAnim**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_ShowingVATSCritAnim_ArrayEqualFunctor

// @f4 0x140a7bec0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_ShowingVATSCritAnim {
struct BSTEventSinkShowingVATSCritAnim;  // BSTEventSink<ShowingVATSCritAnim>

// BSTArray<BSTEventSink<ShowingVATSCritAnim>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingVATSCritAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkShowingVATSCritAnimPtrArray& arArray, BSTEventSinkShowingVATSCritAnim*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkShowingVATSCritAnim**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_ShowingVATSCritAnim

// @f4 0x140a7bf20  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_HUDPerkVaultBoyModel {
struct Pool;
struct Item;

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim;
extern Owner* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern Pool BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim;
Owner* BSTGlobalEvent_EventSource_ctor_ShowingDialogueSpeechChallengeAnim(Pool* pool, Part* part);
void BSTEventSource_Notify_ShowingDialogueSpeechChallengeAnim(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_HUDPerkVaultBoyModel(Item* arEvent)
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim)
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim = BSTGlobalEvent_EventSource_ctor_ShowingDialogueSpeechChallengeAnim(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->part);
    BSTEventSource_Notify_ShowingDialogueSpeechChallengeAnim(&BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim->part, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_HUDPerkVaultBoyModel

// @f4 0x140a7bf70  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_ShowingPerkVaultBoyState {
struct Pool;
struct Item;

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingPerkVaultBoyState;
extern Owner* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern Pool BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingPerkVaultBoyState;
Owner* BSTGlobalEvent_EventSource_ctor_ShowingPerkVaultBoyState(Pool* pool, Part* part);
void BSTEventSource_BSTValueRequestEvent_ShowingPerkVaultBoyState_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_BSTValueRequestEvent_ShowingPerkVaultBoyState(Item* arEvent)
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingPerkVaultBoyState)
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingPerkVaultBoyState = BSTGlobalEvent_EventSource_ctor_ShowingPerkVaultBoyState(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingPerkVaultBoyState, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->part);
    BSTEventSource_BSTValueRequestEvent_ShowingPerkVaultBoyState_Notify(&BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingPerkVaultBoyState->part, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_ShowingPerkVaultBoyState

// @f4 0x140a7bfc0  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_ShowingVATSCritAnim {
struct Pool;
struct Item;

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingVATSCritAnim;
extern Owner* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern Pool BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingVATSCritAnim;
Owner* BSTGlobalEvent_EventSource_BSTValueRequestEvent_ShowingVATSCritAnim_ctor(Pool* pool, Part* part);
void BSTEventSource_BSTValueRequestEvent_ShowingVATSCritAnim_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_BSTValueRequestEvent_ShowingVATSCritAnim(Item* arEvent)
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingVATSCritAnim)
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingVATSCritAnim = BSTGlobalEvent_EventSource_BSTValueRequestEvent_ShowingVATSCritAnim_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingVATSCritAnim, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->part);
    BSTEventSource_BSTValueRequestEvent_ShowingVATSCritAnim_Notify(&BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingVATSCritAnim->part, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_ShowingVATSCritAnim

// @f4 0x140a7c010  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_HUDPerkVaultBoySwfDisplayEvent {
struct Manager {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager* BSTSingletonSDMBase_pinstanceS_EventSource_HUDPerkVaultBoySwfDisplayEvent;
extern Source* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDPerkVaultBoySwfDisplayEvent[];
Manager* BSTGlobalEvent_EventSource_HUDPerkVaultBoySwfDisplayEvent_ctor(void* storage, void* source);
void BSTEventSource_HUDPerkVaultBoySwfDisplayEvent_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_HUDPerkVaultBoySwfDisplayEvent(void* arEvent)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_EventSource_HUDPerkVaultBoySwfDisplayEvent;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_HUDPerkVaultBoySwfDisplayEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDPerkVaultBoySwfDisplayEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->data);
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDPerkVaultBoySwfDisplayEvent = manager;
    }
    BSTEventSource_HUDPerkVaultBoySwfDisplayEvent_Notify(manager->items, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_HUDPerkVaultBoySwfDisplayEvent

// @f4 0x140a7c1a0  bscore/BSTGlobalEvent.h:58
namespace ns_BSTGlobalEvent_RegisterSink_ShowingVATSCritAnim {
struct Manager {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim;
extern Source* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingVATSCritAnim[];
Manager* BSTGlobalEvent_EventSource_ShowingVATSCritAnim_ctor(void* storage, void* source);
void BSTEventSource_ShowingVATSCritAnim_RegisterSink(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_RegisterSink_ShowingVATSCritAnim(void* apSink)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ShowingVATSCritAnim_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingVATSCritAnim, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->data);
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim = manager;
    }
    BSTEventSource_ShowingVATSCritAnim_RegisterSink(manager->items, apSink);
}
}   // namespace ns_BSTGlobalEvent_RegisterSink_ShowingVATSCritAnim

// @f4 0x140a7c290  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_HUDPerkVaultBoyData_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_HUDPerkVaultBoyData_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_HUDPerkVaultBoyData_BSTArrayHeapAllocator_ctor

// @f4 0x140a7c2b0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim

// @f4 0x140a7c2d0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_ShowingVATSCritAnim {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_ShowingVATSCritAnim(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_ShowingVATSCritAnim

// @f4 0x140a7c2f0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSTEventSink_ShowingDialogueSpeechChallengeAnim {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BSTEventSink_ShowingDialogueSpeechChallengeAnim(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSTEventSink_ShowingDialogueSpeechChallengeAnim

// @f4 0x140a7c310  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_ShowingVATSCritAnim_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_ShowingVATSCritAnim_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_ShowingVATSCritAnim_BSTArrayHeapAllocator_ctor

// @f4 0x140a7c400  bscore/bstevent.h:126
namespace ns_BSTEventSource_HUDPerkVaultBoyData_ctor {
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
struct BSTEventSource_HUDPerkVaultBoyData {
    Lock mLock;
    Array pSinksA;
    Array pPendingRegistersA;
    Array pPendingUnregistersA;
    bool cNotifying;

    BSTEventSource_HUDPerkVaultBoyData();
};

// Starts unlocked with empty lists.
BSTEventSource_HUDPerkVaultBoyData::BSTEventSource_HUDPerkVaultBoyData() : cNotifying(false)
{
}
}   // namespace ns_BSTEventSource_HUDPerkVaultBoyData_ctor

// @f4 0x140a7c470  bscore/bstevent.h:126
namespace ns_BSTEventSource_ctor_ShowingDialogueSpeechChallengeAnim {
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
struct BSTEventSource {
    Lock mLock;
    Array pSinksA;
    Array pPendingRegistersA;
    Array pPendingUnregistersA;
    bool cNotifying;

    BSTEventSource();
};

// Starts unlocked with empty lists.
BSTEventSource::BSTEventSource() : cNotifying(false)
{
}
}   // namespace ns_BSTEventSource_ctor_ShowingDialogueSpeechChallengeAnim

// @f4 0x140a7c4e0  bscore/bstevent.h:126
namespace ns_BSTEventSource_BSTValueRequestEvent_ShowingVATSCritAnim_ctor {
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
struct BSTEventSource_BSTValueRequestEvent_ShowingVATSCritAnim {
    Lock mLock;
    Array pSinksA;
    Array pPendingRegistersA;
    Array pPendingUnregistersA;
    bool cNotifying;

    BSTEventSource_BSTValueRequestEvent_ShowingVATSCritAnim();
};

// Starts unlocked with empty lists.
BSTEventSource_BSTValueRequestEvent_ShowingVATSCritAnim::BSTEventSource_BSTValueRequestEvent_ShowingVATSCritAnim() : cNotifying(false)
{
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_ShowingVATSCritAnim_ctor

// @f4 0x140a7c550  bscore/bstevent.h:126
namespace ns_BSTEventSource_ShowingDialogueSpeechChallengeAnim_ctor {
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
struct BSTEventSource_ShowingDialogueSpeechChallengeAnim {
    Lock mLock;
    Array pSinksA;
    Array pPendingRegistersA;
    Array pPendingUnregistersA;
    bool cNotifying;

    BSTEventSource_ShowingDialogueSpeechChallengeAnim();
};

// Starts unlocked with empty lists.
BSTEventSource_ShowingDialogueSpeechChallengeAnim::BSTEventSource_ShowingDialogueSpeechChallengeAnim() : cNotifying(false)
{
}
}   // namespace ns_BSTEventSource_ShowingDialogueSpeechChallengeAnim_ctor

// @f4 0x140a7c5c0  bscore/bstevent.h:126
namespace ns_BSTEventSource_ShowingVATSCritAnim_ctor {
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
struct BSTEventSource_ShowingVATSCritAnim {
    Lock mLock;
    Array pSinksA;
    Array pPendingRegistersA;
    Array pPendingUnregistersA;
    bool cNotifying;

    BSTEventSource_ShowingVATSCritAnim();
};

// Starts unlocked with empty lists.
BSTEventSource_ShowingVATSCritAnim::BSTEventSource_ShowingVATSCritAnim() : cNotifying(false)
{
}
}   // namespace ns_BSTEventSource_ShowingVATSCritAnim_ctor

// @f4 0x140a7c650  bscore/BSTOptional.h:155
namespace ns_BSTOptional_HUDPerkVaultBoyData_ctor_HUDPerkVaultBoyModel {
extern "C" void BSFixedString_ctor_2(void* self, const void* other);

struct BSFixedString {
    void* pData;
    uint64_t unk08;
    uint8_t unk10;
    uint8_t unk11;
    uint8_t unk12;
    uint8_t pad13;
    uint32_t unk14;
    uint8_t unk18;
};

extern "C" BSFixedString* BSTOptional_HUDPerkVaultBoyData_ctor_HUDPerkVaultBoyModel(BSFixedString* self, const BSFixedString* arValue)
{
    self->unk18 = 0;
    BSFixedString_ctor_2(self, arValue);
    self->unk08 = arValue->unk08;
    self->unk10 = arValue->unk10;
    self->unk11 = arValue->unk11;
    self->unk12 = arValue->unk12;
    self->unk18 = 1;
    return self;
}
}   // namespace ns_BSTOptional_HUDPerkVaultBoyData_ctor_HUDPerkVaultBoyModel

// @f4 0x140a7c8d0  bscore/BSTValueEvent.h:133
namespace ns_BSTValueEvent_HUDPerkVaultBoyData_ctor {
extern "C" void BSFixedString_ctor_2(void* self, const void* other);

struct BSFixedString {
    void* pData;
    uint64_t unk08;
    uint8_t unk10;
    uint8_t unk11;
    uint8_t unk12;
    uint8_t pad13;
    uint32_t unk14;
    uint8_t unk18;
};

extern "C" BSFixedString* BSTValueEvent_HUDPerkVaultBoyData_ctor(BSFixedString* self, const BSFixedString* arEventValue)
{
    self->unk18 = 0;
    BSFixedString_ctor_2(self, arEventValue);
    self->unk08 = arEventValue->unk08;
    self->unk10 = arEventValue->unk10;
    self->unk11 = arEventValue->unk11;
    self->unk12 = arEventValue->unk12;
    self->unk18 = 1;
    return self;
}
}   // namespace ns_BSTValueEvent_HUDPerkVaultBoyData_ctor

// @f4 0x140a7c930  bscore/BSTValueEvent.h:192
namespace ns_BSTValueEventSink_ShowingDialogueSpeechChallengeAnim_ctor {
// Value event ShowingDialogueSpeechChallengeAnim.  src: RTTI
class ShowingDialogueSpeechChallengeAnim {
public:
    bool value;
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

// Sink that caches the latest value of a value event.  src: RTTI
template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    BSTValueEventSink();
    virtual int ProcessEvent(const T& event, void* source);

    BSTValueState<T> EventDataStruct;
    ValueLock DataLock;
};

extern GlobalEventSourceHolder* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingDialogueSpeechChallengeAnim;
extern GlobalEventSourceHolder* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingDialogueSpeechChallengeAnim[];
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim[];
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ShowingDialogueSpeechChallengeAnim_ctor(void* buffer, void* manager);
GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ctor_ShowingDialogueSpeechChallengeAnim(void* buffer, void* manager);
void BSTEventSource_ShowingDialogueSpeechChallengeAnim_RegisterSink(void* source, BSTEventSink<ShowingDialogueSpeechChallengeAnim>* sink);
void BSTEventSource_Notify_ShowingDialogueSpeechChallengeAnim(void* source, BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>* event);

template <>
BSTValueEventSink<ShowingDialogueSpeechChallengeAnim>::BSTValueEventSink()
{
    GlobalEventSourceHolder* holder = BSTSingletonSDMBase_pinstanceS_EventSource_ShowingDialogueSpeechChallengeAnim;
    if (!holder) {
        holder = BSTGlobalEvent_EventSource_ShowingDialogueSpeechChallengeAnim_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingDialogueSpeechChallengeAnim, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingDialogueSpeechChallengeAnim = holder;
    }
    BSTEventSource_ShowingDialogueSpeechChallengeAnim_RegisterSink(holder->source, this);

    BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim> request;
    request.rValueEventSink = this;
    GlobalEventSourceHolder* requestHolder = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim;
    if (!requestHolder) {
        requestHolder = BSTGlobalEvent_EventSource_ctor_ShowingDialogueSpeechChallengeAnim(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim = requestHolder;
    }
    BSTEventSource_Notify_ShowingDialogueSpeechChallengeAnim(requestHolder->source, &request);
}
}   // namespace ns_BSTValueEventSink_ShowingDialogueSpeechChallengeAnim_ctor

// @f4 0x140a7c9e0  bscore/BSTValueEvent.h:192
namespace ns_BSTValueEventSink_ShowingPerkVaultBoyState_ctor {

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

// Sink that caches the latest value of a value event.  src: RTTI
template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    BSTValueEventSink();
    virtual int ProcessEvent(const T& event, void* source);

    BSTValueState<T> EventDataStruct;
    ValueLock DataLock;
};

extern GlobalEventSourceHolder* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingPerkVaultBoyState;
extern GlobalEventSourceHolder* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingPerkVaultBoyState;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingPerkVaultBoyState[];
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingPerkVaultBoyState[];
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ShowingPerkVaultBoyState_ctor(void* buffer, void* manager);
GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ctor_ShowingPerkVaultBoyState(void* buffer, void* manager);
void BSTEventSource_ShowingPerkVaultBoyState_RegisterSink(void* source, BSTEventSink<ShowingPerkVaultBoyState>* sink);
void BSTEventSource_BSTValueRequestEvent_ShowingPerkVaultBoyState_Notify(void* source, BSTValueRequestEvent<ShowingPerkVaultBoyState>* event);

template <>
BSTValueEventSink<ShowingPerkVaultBoyState>::BSTValueEventSink()
{
    GlobalEventSourceHolder* holder = BSTSingletonSDMBase_pinstanceS_EventSource_ShowingPerkVaultBoyState;
    if (!holder) {
        holder = BSTGlobalEvent_EventSource_ShowingPerkVaultBoyState_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingPerkVaultBoyState, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingPerkVaultBoyState = holder;
    }
    BSTEventSource_ShowingPerkVaultBoyState_RegisterSink(holder->source, this);

    BSTValueRequestEvent<ShowingPerkVaultBoyState> request;
    request.rValueEventSink = this;
    GlobalEventSourceHolder* requestHolder = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingPerkVaultBoyState;
    if (!requestHolder) {
        requestHolder = BSTGlobalEvent_EventSource_ctor_ShowingPerkVaultBoyState(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingPerkVaultBoyState, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingPerkVaultBoyState = requestHolder;
    }
    BSTEventSource_BSTValueRequestEvent_ShowingPerkVaultBoyState_Notify(requestHolder->source, &request);
}
}   // namespace ns_BSTValueEventSink_ShowingPerkVaultBoyState_ctor

// @f4 0x140a7ca90  bscore/BSTValueEvent.h:192
namespace ns_BSTValueEventSink_ShowingVATSCritAnim_ctor {
// Value event ShowingVATSCritAnim.  src: RTTI
class ShowingVATSCritAnim {
public:
    bool value;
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

// Sink that caches the latest value of a value event.  src: RTTI
template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    BSTValueEventSink();
    virtual int ProcessEvent(const T& event, void* source);

    BSTValueState<T> EventDataStruct;
    ValueLock DataLock;
};

extern GlobalEventSourceHolder* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim;
extern GlobalEventSourceHolder* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingVATSCritAnim;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingVATSCritAnim[];
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingVATSCritAnim[];
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ShowingVATSCritAnim_ctor(void* buffer, void* manager);
GlobalEventSourceHolder* BSTGlobalEvent_EventSource_BSTValueRequestEvent_ShowingVATSCritAnim_ctor(void* buffer, void* manager);
void BSTEventSource_ShowingVATSCritAnim_RegisterSink(void* source, BSTEventSink<ShowingVATSCritAnim>* sink);
void BSTEventSource_BSTValueRequestEvent_ShowingVATSCritAnim_Notify(void* source, BSTValueRequestEvent<ShowingVATSCritAnim>* event);

template <>
BSTValueEventSink<ShowingVATSCritAnim>::BSTValueEventSink()
{
    GlobalEventSourceHolder* holder = BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim;
    if (!holder) {
        holder = BSTGlobalEvent_EventSource_ShowingVATSCritAnim_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingVATSCritAnim, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim = holder;
    }
    BSTEventSource_ShowingVATSCritAnim_RegisterSink(holder->source, this);

    BSTValueRequestEvent<ShowingVATSCritAnim> request;
    request.rValueEventSink = this;
    GlobalEventSourceHolder* requestHolder = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingVATSCritAnim;
    if (!requestHolder) {
        requestHolder = BSTGlobalEvent_EventSource_BSTValueRequestEvent_ShowingVATSCritAnim_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingVATSCritAnim, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingVATSCritAnim = requestHolder;
    }
    BSTEventSource_BSTValueRequestEvent_ShowingVATSCritAnim_Notify(requestHolder->source, &request);
}
}   // namespace ns_BSTValueEventSink_ShowingVATSCritAnim_ctor

// @f4 0x140a7cb40  bscore/BSTValueEvent.h:323
namespace ns_BSTValueEventSource_HUDPerkVaultBoySwfDisplayEvent_ctor {
extern "C" void* BSTValueEventSource_HUDPerkVaultBoySwfDisplayEvent_vftable[];
extern "C" uint8_t* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent;
extern "C" uint8_t* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern "C" uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent[];
extern "C" uint8_t* BSTGlobalEvent_EventSource_ctor_HUDPerkVaultBoySwfDisplayEvent(void* guard, uint8_t* arg);
extern "C" void BSTEventSource_RegisterSink_HUDPerkVaultBoySwfDisplayEvent(void* mgrPlus10, void* self);
extern "C" void BSTValueEventSource_HUDPerkVaultBoySwfDisplayEvent_BroadcastEvent(void* self);

struct PadBase {
    uint8_t pad00[0x18];
    uint8_t flag;
    PadBase() { flag = 0; }
};

struct EventSink {
    void* vtbl;
    EventSink() { vtbl = BSTValueEventSource_HUDPerkVaultBoySwfDisplayEvent_vftable; }
};

struct EventSource : EventSink, PadBase {
    uint8_t pad_mid[0x7];
    LockFields DataLock;
    EventSource();
};

// Constructs the 7_BSTValueEventSource_VHUDPerkVaultBoySwfDisplay value event source and registers it with its manager.
// src: reasoned name
EventSource::EventSource()
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent = BSTGlobalEvent_EventSource_ctor_HUDPerkVaultBoySwfDisplayEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
    }
    BSTEventSource_RegisterSink_HUDPerkVaultBoySwfDisplayEvent(BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent + 0x10, this);
    BSTValueEventSource_HUDPerkVaultBoySwfDisplayEvent_BroadcastEvent(this);
}
}   // namespace ns_BSTValueEventSource_HUDPerkVaultBoySwfDisplayEvent_ctor

// @f4 0x140a7cf80  game/interface/hud/HUDEvents.h:213
namespace ns_HUDPerkVaultBoySwfDisplayEvent_ctor {
extern "C" void BSFixedString_ctor_2(void* self, const void* other);

struct BSFixedString {
    void* pData;
    uint64_t unk08;
    uint8_t unk10;
    uint8_t unk11;
    uint8_t unk12;
    uint8_t pad13;
    uint32_t unk14;
    uint8_t unk18;
};

extern "C" BSFixedString* HUDPerkVaultBoySwfDisplayEvent_ctor(BSFixedString* self, const BSFixedString* arValue)
{
    self->unk18 = 0;
    BSFixedString_ctor_2(self, arValue);
    self->unk08 = arValue->unk08;
    self->unk10 = arValue->unk10;
    self->unk11 = arValue->unk11;
    self->unk12 = arValue->unk12;
    self->unk18 = 1;
    return self;
}
}   // namespace ns_HUDPerkVaultBoySwfDisplayEvent_ctor

// @f4 0x140a7d000  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_HUDPerkVaultBoyData_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkHUDPerkVaultBoyData;  // BSTEventSink<HUDPerkVaultBoyData>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<HUDPerkVaultBoyData>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDPerkVaultBoyDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_HUDPerkVaultBoyData_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkHUDPerkVaultBoyDataPtrArray::BSTArray_BSTEventSink_HUDPerkVaultBoyData_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_HUDPerkVaultBoyData_BSTArrayHeapAllocator_dtor

// @f4 0x140a7d040  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim {
struct BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnim;  // BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnimPtrArray::BSTArray_dtor_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim

// @f4 0x140a7d080  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_ShowingVATSCritAnim {
struct BSTEventSinkBSTValueRequestEventShowingVATSCritAnim;  // BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingVATSCritAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_ShowingVATSCritAnim();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventShowingVATSCritAnimPtrArray::BSTArray_dtor_ShowingVATSCritAnim()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_ShowingVATSCritAnim

// @f4 0x140a7d0c0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTEventSink_ShowingDialogueSpeechChallengeAnim {
struct BSTEventSinkShowingDialogueSpeechChallengeAnim;  // BSTEventSink<ShowingDialogueSpeechChallengeAnim>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ShowingDialogueSpeechChallengeAnim>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingDialogueSpeechChallengeAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSTEventSink_ShowingDialogueSpeechChallengeAnim();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkShowingDialogueSpeechChallengeAnimPtrArray::BSTArray_dtor_BSTEventSink_ShowingDialogueSpeechChallengeAnim()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSTEventSink_ShowingDialogueSpeechChallengeAnim

// @f4 0x140a7d100  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_ShowingVATSCritAnim_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkShowingVATSCritAnim;  // BSTEventSink<ShowingVATSCritAnim>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ShowingVATSCritAnim>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingVATSCritAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_ShowingVATSCritAnim_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkShowingVATSCritAnimPtrArray::BSTArray_BSTEventSink_ShowingVATSCritAnim_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_ShowingVATSCritAnim_BSTArrayHeapAllocator_dtor

// @f4 0x140a7d210
namespace ns_BSTEventSource_HUDPerkVaultBoyData_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct BSTEventSource_HUDPerkVaultBoyData {
    void* vtable;
    ArrayStorage pSinksA;
    ArrayStorage pPendingRegistersA;
    ArrayStorage pPendingUnregistersA;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_HUDPerkVaultBoyData_dtor(BSTEventSource_HUDPerkVaultBoyData* object) {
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
}   // namespace ns_BSTEventSource_HUDPerkVaultBoyData_dtor

// @f4 0x140a7d2b0
namespace ns_BSTEventSource_dtor_ShowingDialogueSpeechChallengeAnim {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct BSTEventSource {
    void* vtable;
    ArrayStorage pSinksA;
    ArrayStorage pPendingRegistersA;
    ArrayStorage pPendingUnregistersA;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor_ShowingDialogueSpeechChallengeAnim(BSTEventSource* object) {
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
}   // namespace ns_BSTEventSource_dtor_ShowingDialogueSpeechChallengeAnim

// @f4 0x140a7d350
namespace ns_BSTEventSource_BSTValueRequestEvent_ShowingVATSCritAnim_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct BSTEventSource_BSTValueRequestEvent_ShowingVATSCritAnim {
    void* vtable;
    ArrayStorage pSinksA;
    ArrayStorage pPendingRegistersA;
    ArrayStorage pPendingUnregistersA;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_BSTValueRequestEvent_ShowingVATSCritAnim_dtor(BSTEventSource_BSTValueRequestEvent_ShowingVATSCritAnim* object) {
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
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_ShowingVATSCritAnim_dtor

// @f4 0x140a7d3f0
namespace ns_BSTEventSource_ShowingDialogueSpeechChallengeAnim_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct BSTEventSource_ShowingDialogueSpeechChallengeAnim {
    void* vtable;
    ArrayStorage pSinksA;
    ArrayStorage pPendingRegistersA;
    ArrayStorage pPendingUnregistersA;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_ShowingDialogueSpeechChallengeAnim_dtor(BSTEventSource_ShowingDialogueSpeechChallengeAnim* object) {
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
}   // namespace ns_BSTEventSource_ShowingDialogueSpeechChallengeAnim_dtor

// @f4 0x140a7d490
namespace ns_BSTEventSource_ShowingVATSCritAnim_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct BSTEventSource_ShowingVATSCritAnim {
    void* vtable;
    ArrayStorage pSinksA;
    ArrayStorage pPendingRegistersA;
    ArrayStorage pPendingUnregistersA;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_ShowingVATSCritAnim_dtor(BSTEventSource_ShowingVATSCritAnim* object) {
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
}   // namespace ns_BSTEventSource_ShowingVATSCritAnim_dtor

// @f4 0x140a7d530  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_HUDPerkVaultBoyData_BSTObjectArenaHeapAlloc_32_dtor {
struct BSFixedString {
    const char* data;
    ~BSFixedString();
};
struct QueueElem {
    BSFixedString name;
    uint64_t payload[2];
};

struct BSTObjectArena_Page {
    QueueElem cBuffer[32];
    BSTObjectArena_Page* pNext;
};

struct BSTObjectArena_HUDPerkVaultBoyData_BSTObjectArenaHeapAlloc_32 {
    BSTObjectArena_Page* pHead;
    BSTObjectArena_Page** ppTail;
    BSTObjectArena_Page* pCurr;
    BSTObjectArena_Page* pAvail;
    QueueElem* pCurrAddPos;
    QueueElem* pCurrHeadPos;
    uint32_t Size;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(BSTObjectArena_HUDPerkVaultBoyData_BSTObjectArenaHeapAlloc_32* queue, BSTObjectArena_Page* page);

inline void BSTObjectArena_HUDPerkVaultBoyData_BSTObjectArenaHeapAlloc_32::ReleaseHeadPage(bool freeMem) {
    BSTObjectArena_Page* next = pHead->pNext;
    if (pHead == pCurr) {
        pCurrAddPos = 0;
        pCurrHeadPos = 0;
        ppTail = &pHead;
        pCurr = 0;
    } else {
        pCurrHeadPos = next->cBuffer;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, pHead);
    } else {
        pHead->pNext = pAvail;
        pAvail = pHead;
    }
    pHead = next;
}

// src: reasoned name (destroy BSFixedString-keyed paged queue entries and release all pages)
void DestroyPagedQueue(BSTObjectArena_HUDPerkVaultBoyData_BSTObjectArenaHeapAlloc_32* q) {
    while (q->Size != 0) {
        q->pCurrHeadPos->~QueueElem();
        ++q->pCurrHeadPos;
        if (q->pCurrHeadPos >= q->pHead->cBuffer + 32) {
            q->ReleaseHeadPage(true);
        }
        --q->Size;
    }
    while (q->pHead != 0) {
        q->ReleaseHeadPage(true);
    }
    q->pCurr = 0;
    q->pCurrAddPos = 0;
    q->pCurrHeadPos = 0;
    q->ppTail = &q->pHead;
    while (q->pAvail != 0) {
        BSTObjectArena_Page* next = q->pAvail->pNext;
        BSTObjectArenaHeapAlloc_Deallocate(q, q->pAvail);
        q->pAvail = next;
    }
}
}   // namespace ns_BSTObjectArena_HUDPerkVaultBoyData_BSTObjectArenaHeapAlloc_32_dtor

// @f4 0x140a7d720
namespace ns_BSTValueEvent_HUDPerkVaultBoyData_dtor {
class NiAVObject {
public:
    uint8_t pad0[0x18];
    uint8_t unk18;
};

void BSFixedString_dtor(NiAVObject* object);

void BSTValueEvent_HUDPerkVaultBoyData_dtor(NiAVObject* apArg1)
{
    if (apArg1->unk18 != 0) {
        BSFixedString_dtor(apArg1);
        apArg1->unk18 = 0;
    }
}
}   // namespace ns_BSTValueEvent_HUDPerkVaultBoyData_dtor

// @f4 0x140a7d740  bscore/BSTValueEvent.h:201
namespace ns_BSTValueEventSink_ShowingDialogueSpeechChallengeAnim_dtor {
// BSTValueEventSink<ShowingDialogueSpeechChallengeAnim>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_ShowingDialogueSpeechChallengeAnim {
    const void* const* vtable;
    bool EventDataStruct_OptionalValue_AlignedBuffer;
    bool hasValue;
};

// vtables of BSTValueEventSink<ShowingDialogueSpeechChallengeAnim> and of its base BSTEventSink<ShowingDialogueSpeechChallengeAnim> (src: RTTI)
extern const void* const BSTValueEventSink_ShowingDialogueSpeechChallengeAnim_vftable[];
extern const void* const BSTEventSink_ShowingDialogueSpeechChallengeAnim_vftable[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingDialogueSpeechChallengeAnim;
// BSTEventSource<ShowingDialogueSpeechChallengeAnim>::UnregisterSink
void BSTEventSource_ShowingDialogueSpeechChallengeAnim_UnregisterSink(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<ShowingDialogueSpeechChallengeAnim> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_ShowingDialogueSpeechChallengeAnim(BSTValueEventSink_ShowingDialogueSpeechChallengeAnim* sink)
{
    sink->vtable = BSTValueEventSink_ShowingDialogueSpeechChallengeAnim_vftable;
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ShowingDialogueSpeechChallengeAnim) {
        BSTEventSource_ShowingDialogueSpeechChallengeAnim_UnregisterSink(BSTSingletonSDMBase_pinstanceS_EventSource_ShowingDialogueSpeechChallengeAnim + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = BSTEventSink_ShowingDialogueSpeechChallengeAnim_vftable;
}
}   // namespace ns_BSTValueEventSink_ShowingDialogueSpeechChallengeAnim_dtor

// @f4 0x140a7d790  bscore/BSTValueEvent.h:201
namespace ns_BSTValueEventSink_ShowingPerkVaultBoyState_dtor {
// BSTValueEventSink<ShowingPerkVaultBoyState>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_ShowingPerkVaultBoyState {
    const void* const* vtable;
    bool EventDataStruct_OptionalValue_AlignedBuffer;
    bool hasValue;
};

// vtables of BSTValueEventSink<ShowingPerkVaultBoyState> and of its base BSTEventSink<ShowingPerkVaultBoyState> (src: RTTI)
extern const void* const BSTValueEventSink_ShowingPerkVaultBoyState_vftable[];
extern const void* const BSTEventSink_ShowingPerkVaultBoyState_vftable[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingPerkVaultBoyState;
// BSTEventSource<ShowingPerkVaultBoyState>::UnregisterSink
void BSTEventSource_ShowingPerkVaultBoyState_UnregisterSink(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<ShowingPerkVaultBoyState> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_ShowingPerkVaultBoyState(BSTValueEventSink_ShowingPerkVaultBoyState* sink)
{
    sink->vtable = BSTValueEventSink_ShowingPerkVaultBoyState_vftable;
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ShowingPerkVaultBoyState) {
        BSTEventSource_ShowingPerkVaultBoyState_UnregisterSink(BSTSingletonSDMBase_pinstanceS_EventSource_ShowingPerkVaultBoyState + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = BSTEventSink_ShowingPerkVaultBoyState_vftable;
}
}   // namespace ns_BSTValueEventSink_ShowingPerkVaultBoyState_dtor

// @f4 0x140a7d7e0  bscore/BSTValueEvent.h:201
namespace ns_BSTValueEventSink_ShowingVATSCritAnim_dtor {
// BSTValueEventSink<ShowingVATSCritAnim>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_ShowingVATSCritAnim {
    const void* const* vtable;
    bool EventDataStruct_OptionalValue_AlignedBuffer;
    bool hasValue;
};

// vtables of BSTValueEventSink<ShowingVATSCritAnim> and of its base BSTEventSink<ShowingVATSCritAnim> (src: RTTI)
extern const void* const BSTValueEventSink_ShowingVATSCritAnim_vftable[];
extern const void* const BSTEventSink_ShowingVATSCritAnim_vftable[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim;
// BSTEventSource<ShowingVATSCritAnim>::UnregisterSink
void BSTEventSource_ShowingVATSCritAnim_UnregisterSink(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<ShowingVATSCritAnim> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_ShowingVATSCritAnim(BSTValueEventSink_ShowingVATSCritAnim* sink)
{
    sink->vtable = BSTValueEventSink_ShowingVATSCritAnim_vftable;
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim) {
        BSTEventSource_ShowingVATSCritAnim_UnregisterSink(BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = BSTEventSink_ShowingVATSCritAnim_vftable;
}
}   // namespace ns_BSTValueEventSink_ShowingVATSCritAnim_dtor

// @f4 0x140a7d890
extern const void* BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_HUDPerkVaultBoyData;
extern void BSTEventSource_HUDPerkVaultBoyData_dtor(void* state);

// src: RTTI BSTEventSink<BSTGlobalEvent::KillSDMEvent>; reasoned singleton cleanup name.
void DestroySingletonShutdownSinkState(void* object)
{
    BSTEventSource_HUDPerkVaultBoyData_dtor(static_cast<char*>(object) + 0x10);
    *static_cast<const void**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_HUDPerkVaultBoyData = 0;
}

// @f4 0x140a7d8c0
namespace ns_BSTGlobalEvent_EventSource_dtor_ShowingDialogueSpeechChallengeAnim {
void BSTEventSource_dtor_ShowingDialogueSpeechChallengeAnim(void* member);
extern const char BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim;

void BSTGlobalEvent_EventSource_dtor_ShowingDialogueSpeechChallengeAnim(RegisteredObject* self)
{
    BSTEventSource_dtor_ShowingDialogueSpeechChallengeAnim(&self->cleanupMember);
    self->dispatch = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim = nullptr;
}
}   // namespace ns_BSTGlobalEvent_EventSource_dtor_ShowingDialogueSpeechChallengeAnim

// @f4 0x140a7d8f0
namespace ns_BSTGlobalEvent_EventSource_BSTValueRequestEvent_ShowingVATSCritAnim_dtor {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingVATSCritAnim;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_BSTValueRequestEvent_ShowingVATSCritAnim_dtor();
};
// BSTEventSource destructor.
void BSTEventSource_BSTValueRequestEvent_ShowingVATSCritAnim_dtor(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void LocalEventSource::BSTGlobalEvent_EventSource_BSTValueRequestEvent_ShowingVATSCritAnim_dtor()
{
    BSTEventSource_BSTValueRequestEvent_ShowingVATSCritAnim_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingVATSCritAnim = NULL;
}
}   // namespace ns_BSTGlobalEvent_EventSource_BSTValueRequestEvent_ShowingVATSCritAnim_dtor

// @f4 0x140a7d920
namespace ns_BSTGlobalEvent_EventSource_ShowingDialogueSpeechChallengeAnim_dtor {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingDialogueSpeechChallengeAnim;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_ShowingDialogueSpeechChallengeAnim_dtor();
};
// BSTEventSource destructor.
void BSTEventSource_ShowingDialogueSpeechChallengeAnim_dtor(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void LocalEventSource::BSTGlobalEvent_EventSource_ShowingDialogueSpeechChallengeAnim_dtor()
{
    BSTEventSource_ShowingDialogueSpeechChallengeAnim_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_ShowingDialogueSpeechChallengeAnim = NULL;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ShowingDialogueSpeechChallengeAnim_dtor

// @f4 0x140a7d950
namespace ns_BSTGlobalEvent_EventSource_ShowingVATSCritAnim_dtor {
void BSTEventSource_ShowingVATSCritAnim_dtor(void* member);
extern const char BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim;

void BSTGlobalEvent_EventSource_ShowingVATSCritAnim_dtor(RegisteredObject* self)
{
    BSTEventSource_ShowingVATSCritAnim_dtor(&self->cleanupMember);
    self->dispatch = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim = nullptr;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ShowingVATSCritAnim_dtor

// @f4 0x140a7d9b0
namespace ns_HUDPerkVaultBoySwfDisplayEvent_dtor {
class NiAVObject {
public:
    uint8_t pad0[0x18];
    uint8_t unk18;
};

void BSFixedString_dtor(NiAVObject* object);

void HUDPerkVaultBoySwfDisplayEvent_dtor(NiAVObject* apArg1)
{
    if (apArg1->unk18 != 0) {
        BSFixedString_dtor(apArg1);
        apArg1->unk18 = 0;
    }
}
}   // namespace ns_HUDPerkVaultBoySwfDisplayEvent_dtor

// @f4 0x140a7db30
namespace ns_BSTEventSink_HUDPerkVaultBoyData_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct HUDPerkVaultBoyData;

// src: RTTI (BSTEventSink<HUDPerkVaultBoyData>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_HUDPerkVaultBoyData_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<HUDPerkVaultBoyData>::BSTEventSink_HUDPerkVaultBoyData_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_HUDPerkVaultBoyData_scalar_deleting_dtor

// @f4 0x140a7db80
namespace ns_BSTEventSink_scalar_deleting_dtor_HUDPerkVaultBoySwfDisplayEvent {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTEventSink_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTEventSink_scalar_deleting_dtor_HUDPerkVaultBoySwfDisplayEvent(void** self, uint32_t flags) {
    *self = BSTEventSink_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTEventSink_scalar_deleting_dtor_HUDPerkVaultBoySwfDisplayEvent

// @f4 0x140a7dbd0
namespace ns_BSTEventSink_ShowingDialogueSpeechChallengeAnim_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class ShowingDialogueSpeechChallengeAnim;

// src: RTTI (BSTEventSink<ShowingDialogueSpeechChallengeAnim>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_ShowingDialogueSpeechChallengeAnim_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<ShowingDialogueSpeechChallengeAnim>::BSTEventSink_ShowingDialogueSpeechChallengeAnim_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_ShowingDialogueSpeechChallengeAnim_scalar_deleting_dtor

// @f4 0x140a7dc20
namespace ns_BSTEventSink_ShowingPerkVaultBoyState_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (BSTEventSink<ShowingPerkVaultBoyState>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_ShowingPerkVaultBoyState_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<ShowingPerkVaultBoyState>::BSTEventSink_ShowingPerkVaultBoyState_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_ShowingPerkVaultBoyState_scalar_deleting_dtor

// @f4 0x140a7dc70
namespace ns_BSTEventSink_ShowingVATSCritAnim_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class ShowingVATSCritAnim;

// src: RTTI (BSTEventSink<ShowingVATSCritAnim>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_ShowingVATSCritAnim_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<ShowingVATSCritAnim>::BSTEventSink_ShowingVATSCritAnim_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_ShowingVATSCritAnim_scalar_deleting_dtor

// @f4 0x140a7dcc0
namespace ns_BSTValueEventSink_scalar_deleting_dtor_ShowingDialogueSpeechChallengeAnim {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed


// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: RTTI (BSTValueEventSink<Event>, a BSTEventSink<Event>): a sink that keeps the latest value it was sent and
// takes itself off the value source when destroyed (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    ~BSTValueEventSink();
    uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source);

    Event value;    // 08
    bool hasValue;  // 09
};

// src: RTTI (ShowingDialogueSpeechChallengeAnim): the event; its value is one byte.
class ShowingDialogueSpeechChallengeAnim {
public:
    uint8_t value;
};

extern BSTValueEventSourceSingleton<ShowingDialogueSpeechChallengeAnim>* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingDialogueSpeechChallengeAnim;  // the event's value source

void BSTEventSource_ShowingDialogueSpeechChallengeAnim_UnregisterSink(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<ShowingDialogueSpeechChallengeAnim>::~BSTValueEventSink()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ShowingDialogueSpeechChallengeAnim) {
        BSTEventSource_ShowingDialogueSpeechChallengeAnim_UnregisterSink(BSTSingletonSDMBase_pinstanceS_EventSource_ShowingDialogueSpeechChallengeAnim->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<ShowingDialogueSpeechChallengeAnim>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<ShowingDialogueSpeechChallengeAnim>* BSTValueEventSink_scalar_deleting_dtor_ShowingDialogueSpeechChallengeAnim(BSTValueEventSink<ShowingDialogueSpeechChallengeAnim>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<ShowingDialogueSpeechChallengeAnim>::~BSTValueEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace ns_BSTValueEventSink_scalar_deleting_dtor_ShowingDialogueSpeechChallengeAnim

// @f4 0x140a7dd50
namespace ns_BSTValueEventSink_ShowingPerkVaultBoyState_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed


// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: RTTI (BSTValueEventSink<Event>, a BSTEventSink<Event>): a sink that keeps the latest value it was sent and
// takes itself off the value source when destroyed (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    ~BSTValueEventSink();
    uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source);

    Event value;    // 08
    bool hasValue;  // 09
};

extern BSTValueEventSourceSingleton<ShowingPerkVaultBoyState>* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingPerkVaultBoyState;  // the event's value source

void BSTEventSource_ShowingPerkVaultBoyState_UnregisterSink(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<ShowingPerkVaultBoyState>::~BSTValueEventSink()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ShowingPerkVaultBoyState) {
        BSTEventSource_ShowingPerkVaultBoyState_UnregisterSink(BSTSingletonSDMBase_pinstanceS_EventSource_ShowingPerkVaultBoyState->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<ShowingPerkVaultBoyState>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<ShowingPerkVaultBoyState>* BSTValueEventSink_ShowingPerkVaultBoyState_scalar_deleting_dtor(BSTValueEventSink<ShowingPerkVaultBoyState>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<ShowingPerkVaultBoyState>::~BSTValueEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace ns_BSTValueEventSink_ShowingPerkVaultBoyState_scalar_deleting_dtor

// @f4 0x140a7dde0
namespace ns_BSTValueEventSink_ShowingVATSCritAnim_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed


// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: RTTI (BSTValueEventSink<Event>, a BSTEventSink<Event>): a sink that keeps the latest value it was sent and
// takes itself off the value source when destroyed (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    ~BSTValueEventSink();
    uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source);

    Event value;    // 08
    bool hasValue;  // 09
};

// src: RTTI (ShowingVATSCritAnim): the event; its value is one byte.
class ShowingVATSCritAnim {
public:
    uint8_t value;
};

extern BSTValueEventSourceSingleton<ShowingVATSCritAnim>* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim;  // the event's value source

void BSTEventSource_ShowingVATSCritAnim_UnregisterSink(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<ShowingVATSCritAnim>::~BSTValueEventSink()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim) {
        BSTEventSource_ShowingVATSCritAnim_UnregisterSink(BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<ShowingVATSCritAnim>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<ShowingVATSCritAnim>* BSTValueEventSink_ShowingVATSCritAnim_scalar_deleting_dtor(BSTValueEventSink<ShowingVATSCritAnim>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<ShowingVATSCritAnim>::~BSTValueEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace ns_BSTValueEventSink_ShowingVATSCritAnim_scalar_deleting_dtor

// @f4 0x140a7df20
namespace ns_BSTGlobalEvent_EventSource_HUDPerkVaultBoyData_scalar_deleting_dtor {
extern void* BSTSingletonSDMBase_pinstanceS_HUDPerkVaultBoyData;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_HUDPerkVaultBoyData_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfHUDPerkVaultBoyData; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfHUDPerkVaultBoyData(void* object, uint32_t flags) {
    BSTEventSource_HUDPerkVaultBoyData_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_HUDPerkVaultBoyData = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_HUDPerkVaultBoyData_scalar_deleting_dtor

// @f4 0x140a7df90
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim {
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_dtor_ShowingDialogueSpeechChallengeAnim(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventShowingDialogueSpeechChallengeAnim; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventShowingDialogueSpeechChallengeAnim(void* object, uint32_t flags) {
    BSTEventSource_dtor_ShowingDialogueSpeechChallengeAnim(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim

// @f4 0x140a7e000
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_ShowingVATSCritAnim {
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingVATSCritAnim;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_BSTValueRequestEvent_ShowingVATSCritAnim_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventShowingVATSCritAnim; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventShowingVATSCritAnim(void* object, uint32_t flags) {
    BSTEventSource_BSTValueRequestEvent_ShowingVATSCritAnim_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingVATSCritAnim = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_ShowingVATSCritAnim

// @f4 0x140a7e070
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_ShowingDialogueSpeechChallengeAnim {
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingDialogueSpeechChallengeAnim;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_ShowingDialogueSpeechChallengeAnim_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfShowingDialogueSpeechChallengeAnim; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfShowingDialogueSpeechChallengeAnim(void* object, uint32_t flags) {
    BSTEventSource_ShowingDialogueSpeechChallengeAnim_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_ShowingDialogueSpeechChallengeAnim = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_ShowingDialogueSpeechChallengeAnim

// @f4 0x140a7e0e0
namespace ns_BSTGlobalEvent_EventSource_ShowingVATSCritAnim_scalar_deleting_dtor {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    LocalEventSource* BSTGlobalEvent_EventSource_ShowingVATSCritAnim_scalar_deleting_dtor(uint32_t flags);
};
// BSTEventSource destructor.
void BSTEventSource_ShowingVATSCritAnim_dtor(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
LocalEventSource* LocalEventSource::BSTGlobalEvent_EventSource_ShowingVATSCritAnim_scalar_deleting_dtor(uint32_t flags)
{
    BSTEventSource_ShowingVATSCritAnim_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim = NULL;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ShowingVATSCritAnim_scalar_deleting_dtor

// @f4 0x140a7e150
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void HUDPerkVaultBoyModel_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDPerkVaultBoyModel_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    HUDPerkVaultBoyModel_dtor(apArg1, apArg2);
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

// @f4 0x140a7e1b0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_HUDPerkVaultBoyData_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_HUDPerkVaultBoyData_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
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
}   // namespace ns_BSTArray_BSTEventSink_HUDPerkVaultBoyData_BSTArrayHeapAllocator_Add

// @f4 0x140a7e210  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim {
struct ArrayItem;

// A BSTArray of 8-byte items on the heap allocator.
struct ItemPointerArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t BSTArray_Add_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim(ArrayItem* const& item);
};

// Appends a copy of item to the end of the array and returns its index (0xFFFFFFFF when it could not grow).
uint32_t ItemPointerArray::BSTArray_Add_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim(ArrayItem* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t iindex = AddUninitialized(functor, capacity, sizeof(ArrayItem*));
    if (iindex != 0xFFFFFFFF)
    {
        new (static_cast<ArrayItem**>(data) + iindex) ArrayItem*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_Add_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim

// @f4 0x140a7e270  bscore/BSTArray.inl:584
// The array object: the heap block first, then the element count.
struct BSTArrayObject {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one 8-byte element, returning its index or the failure value of AddUninitialized.
uint32_t BSTArray_Add_ShowingVATSCritAnim(BSTArrayObject* self, const uint64_t* item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&self->allocator);
    uint32_t iindex = self->base.AddUninitialized(functor, self->allocator.capacity, 8);
    if (iindex != 0xFFFFFFFF) {
        uint64_t* slot = static_cast<uint64_t*>(self->allocator.data) + iindex;
        if (slot) {
            *slot = *item;
        }
    }
    return iindex;
}

// @f4 0x140a7e2d0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BSTEventSink_ShowingDialogueSpeechChallengeAnim {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_BSTEventSink_ShowingDialogueSpeechChallengeAnim(PointerArray* array, void* const& aValue) {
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
}   // namespace ns_BSTArray_Add_BSTEventSink_ShowingDialogueSpeechChallengeAnim

// @f4 0x140a7e330  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_ShowingVATSCritAnim_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_ShowingVATSCritAnim_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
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
}   // namespace ns_BSTArray_BSTEventSink_ShowingVATSCritAnim_BSTArrayHeapAllocator_Add

// @f4 0x140a7e390  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_HUDPerkVaultBoyData_BSTObjectArenaHeapAlloc_32_Add {
extern "C" void* BSTObjectArena_HUDPerkVaultBoyData_BSTObjectArenaHeapAlloc_32_Reserve(void* self);
extern "C" void BSFixedString_ctor_2(void* self, const void* other);

struct BSTObjectArena_HUDPerkVaultBoyData_BSTObjectArenaHeapAlloc_32 {
    uint8_t unk00[0x30];
    uint32_t Size;
};


extern "C" uint32_t BSTObjectArena_HUDPerkVaultBoyData_BSTObjectArenaHeapAlloc_32_Add(BSTObjectArena_HUDPerkVaultBoyData_BSTObjectArenaHeapAlloc_32* self, const HUDPerkVaultBoyData* arElem)
{
    HUDPerkVaultBoyData* node = static_cast<HUDPerkVaultBoyData*>(BSTObjectArena_HUDPerkVaultBoyData_BSTObjectArenaHeapAlloc_32_Reserve(self));
    if (node != nullptr) {
        BSFixedString_ctor_2(node, arElem);
        node->pSoundForm = arElem->pSoundForm;
        node->VATSCritAppliedAnim = arElem->VATSCritAppliedAnim;
        node->VATSCritFilledAnim = arElem->VATSCritFilledAnim;
        node->DialogueSpeechChallengeAnim = arElem->DialogueSpeechChallengeAnim;
    }
    return self->Size - 1;
}
}   // namespace ns_BSTObjectArena_HUDPerkVaultBoyData_BSTObjectArenaHeapAlloc_32_Add

// @f4 0x140a7e400  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_HUDPerkVaultBoyData {
struct BSTEventSinkHUDPerkVaultBoyData;  // BSTEventSink<HUDPerkVaultBoyData>

// BSTArray<BSTEventSink<HUDPerkVaultBoyData>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDPerkVaultBoyDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkHUDPerkVaultBoyDataPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkHUDPerkVaultBoyData*));
}
}   // namespace ns_BSTArray_AddUninitialized_HUDPerkVaultBoyData

// @f4 0x140a7e440  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim {
struct BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnim;  // BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnimPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnim*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim

// @f4 0x140a7e480  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_ShowingVATSCritAnim {
struct BSTEventSinkBSTValueRequestEventShowingVATSCritAnim;  // BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingVATSCritAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventShowingVATSCritAnimPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventShowingVATSCritAnim*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_ShowingVATSCritAnim

// @f4 0x140a7e4c0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTEventSink_ShowingDialogueSpeechChallengeAnim {
struct BSTEventSinkShowingDialogueSpeechChallengeAnim;  // BSTEventSink<ShowingDialogueSpeechChallengeAnim>

// BSTArray<BSTEventSink<ShowingDialogueSpeechChallengeAnim>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingDialogueSpeechChallengeAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkShowingDialogueSpeechChallengeAnimPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkShowingDialogueSpeechChallengeAnim*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTEventSink_ShowingDialogueSpeechChallengeAnim

// @f4 0x140a7e500  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTEventSink_ShowingVATSCritAnim {
struct BSTEventSinkShowingVATSCritAnim;  // BSTEventSink<ShowingVATSCritAnim>

// BSTArray<BSTEventSink<ShowingVATSCritAnim>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingVATSCritAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkShowingVATSCritAnimPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkShowingVATSCritAnim*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTEventSink_ShowingVATSCritAnim

// @f4 0x140a7e540  bscore/BSTValueEvent.h:412
namespace ns_BSTValueEventSource_HUDPerkVaultBoySwfDisplayEvent_BroadcastEvent {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct HUDPerkVaultBoySwfDisplayEvent {
    uint64_t str;
    uint64_t unk08;
    uint8_t b0;
    uint8_t b1;
    uint8_t b2;
    uint8_t unk13[5];
    uint8_t OptionalValue_hasValue;
    uint8_t unk19[7];
};

struct Mgr_a7e540 {
    uint8_t unk00[0x10];
    uint8_t sub10[8];
};

struct BSTValueEventSource_HUDPerkVaultBoySwfDisplayEvent {
    uint8_t unk00[8];
    uint64_t str;
    uint64_t unk10;
    uint8_t b0;
    uint8_t b1;
    uint8_t b2;
    uint8_t unk1b[5];
    uint8_t OptionalValue_hasValue;
    uint8_t unk21[7];
    BSSpinLock DataLock;
};

extern Mgr_a7e540* BSTSingletonSDMBase_pinstanceS_EventSource_HUDPerkVaultBoySwfDisplayEvent;
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDPerkVaultBoySwfDisplayEvent;
extern uint8_t* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

extern "C" void __fastcall BSFixedString_ctor_2(uint64_t* dst, uint64_t* src);
extern "C" void __fastcall BSFixedString_dtor(uint64_t* s);
extern "C" Mgr_a7e540* __fastcall BSTGlobalEvent_EventSource_HUDPerkVaultBoySwfDisplayEvent_ctor(void* p1, void* p2);
extern "C" void __fastcall BSTEventSource_HUDPerkVaultBoySwfDisplayEvent_Notify(void* sub, HUDPerkVaultBoySwfDisplayEvent* opt);

void __fastcall LocalTarget(BSTValueEventSource_HUDPerkVaultBoySwfDisplayEvent* self) {
    LockGuard guard(&self->DataLock);
    if (self->OptionalValue_hasValue) {
        HUDPerkVaultBoySwfDisplayEvent opt;
        opt.OptionalValue_hasValue = 0;
        BSFixedString_ctor_2(&opt.str, &self->str);
        opt.unk08 = self->unk10;
        opt.OptionalValue_hasValue = 1;
        opt.b0 = self->b0;
        opt.b1 = self->b1;
        opt.b2 = self->b2;
        Mgr_a7e540* mgr = BSTSingletonSDMBase_pinstanceS_EventSource_HUDPerkVaultBoySwfDisplayEvent;
        if (!mgr) {
            mgr = BSTGlobalEvent_EventSource_HUDPerkVaultBoySwfDisplayEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDPerkVaultBoySwfDisplayEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
            BSTSingletonSDMBase_pinstanceS_EventSource_HUDPerkVaultBoySwfDisplayEvent = mgr;
        }
        BSTEventSource_HUDPerkVaultBoySwfDisplayEvent_Notify(mgr->sub10, &opt);
        if (opt.OptionalValue_hasValue) {
            BSFixedString_dtor(&opt.str);
        }
    } else {
        HUDPerkVaultBoySwfDisplayEvent opt2;
        opt2.OptionalValue_hasValue = 0;
        Mgr_a7e540* mgr = BSTSingletonSDMBase_pinstanceS_EventSource_HUDPerkVaultBoySwfDisplayEvent;
        if (!mgr) {
            mgr = BSTGlobalEvent_EventSource_HUDPerkVaultBoySwfDisplayEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDPerkVaultBoySwfDisplayEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
            BSTSingletonSDMBase_pinstanceS_EventSource_HUDPerkVaultBoySwfDisplayEvent = mgr;
        }
        BSTEventSource_HUDPerkVaultBoySwfDisplayEvent_Notify(mgr->sub10, &opt2);
        if (opt2.OptionalValue_hasValue) {
            BSFixedString_dtor(&opt2.str);
        }
    }
}
}   // namespace ns_BSTValueEventSource_HUDPerkVaultBoySwfDisplayEvent_BroadcastEvent

// @f4 0x140a7e670  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_HUDPerkVaultBoyData_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkHUDPerkVaultBoyData;  // BSTEventSink<HUDPerkVaultBoyData>

// BSTArray<BSTEventSink<HUDPerkVaultBoyData>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDPerkVaultBoyDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkHUDPerkVaultBoyDataPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_HUDPerkVaultBoyData_BSTArrayHeapAllocator_Clear

// @f4 0x140a7e6a0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim {
struct BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnim;  // BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnimPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim

// @f4 0x140a7e6d0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_ShowingVATSCritAnim {
struct BSTEventSinkBSTValueRequestEventShowingVATSCritAnim;  // BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingVATSCritAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventShowingVATSCritAnimPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_ShowingVATSCritAnim

// @f4 0x140a7e700  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTEventSink_ShowingDialogueSpeechChallengeAnim {
struct BSTEventSinkShowingDialogueSpeechChallengeAnim;  // BSTEventSink<ShowingDialogueSpeechChallengeAnim>

// BSTArray<BSTEventSink<ShowingDialogueSpeechChallengeAnim>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingDialogueSpeechChallengeAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkShowingDialogueSpeechChallengeAnimPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTEventSink_ShowingDialogueSpeechChallengeAnim

// @f4 0x140a7e730  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_ShowingVATSCritAnim_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkShowingVATSCritAnim;  // BSTEventSink<ShowingVATSCritAnim>

// BSTArray<BSTEventSink<ShowingVATSCritAnim>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingVATSCritAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkShowingVATSCritAnimPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_ShowingVATSCritAnim_BSTArrayHeapAllocator_Clear

// @f4 0x140a7e760  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_HUDPerkVaultBoyData_BSTObjectArenaHeapAlloc_32_Clear {
struct BSFixedString {
    const char* data;
    ~BSFixedString();
};
struct QueueElem {
    BSFixedString name;
    uint64_t payload[2];
};

struct BSTObjectArena_Page {
    QueueElem cBuffer[32];
    BSTObjectArena_Page* pNext;
};

struct BSTObjectArena_HUDPerkVaultBoyData_BSTObjectArenaHeapAlloc_32 {
    BSTObjectArena_Page* pHead;
    BSTObjectArena_Page** ppTail;
    BSTObjectArena_Page* pCurr;
    BSTObjectArena_Page* pAvail;
    QueueElem* pCurrAddPos;
    QueueElem* pCurrHeadPos;
    uint32_t Size;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(BSTObjectArena_HUDPerkVaultBoyData_BSTObjectArenaHeapAlloc_32* queue, BSTObjectArena_Page* page);

inline void BSTObjectArena_HUDPerkVaultBoyData_BSTObjectArenaHeapAlloc_32::ReleaseHeadPage(bool freeMem) {
    BSTObjectArena_Page* next = pHead->pNext;
    if (pHead == pCurr) {
        pCurrAddPos = 0;
        pCurrHeadPos = 0;
        ppTail = &pHead;
        pCurr = 0;
    } else {
        pCurrHeadPos = next->cBuffer;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, pHead);
    } else {
        pHead->pNext = pAvail;
        pAvail = pHead;
    }
    pHead = next;
}

// src: reasoned name (clear BSFixedString-keyed paged queue entries and optionally release page pool)
void ClearPagedQueue(BSTObjectArena_HUDPerkVaultBoyData_BSTObjectArenaHeapAlloc_32* q, bool abFreeMemory) {
    while (q->Size != 0) {
        q->pCurrHeadPos->~QueueElem();
        ++q->pCurrHeadPos;
        if (q->pCurrHeadPos >= q->pHead->cBuffer + 32) {
            q->ReleaseHeadPage(abFreeMemory);
        }
        --q->Size;
    }
    while (q->pHead != 0) {
        q->ReleaseHeadPage(abFreeMemory);
    }
    q->pCurr = 0;
    q->pCurrAddPos = 0;
    q->pCurrHeadPos = 0;
    q->ppTail = &q->pHead;
    if (abFreeMemory) {
        while (q->pAvail != 0) {
            BSTObjectArena_Page* next = q->pAvail->pNext;
            BSTObjectArenaHeapAlloc_Deallocate(q, q->pAvail);
            q->pAvail = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_HUDPerkVaultBoyData_BSTObjectArenaHeapAlloc_32_Clear

// @f4 0x140a7e8a0  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_HUDPerkVaultBoyData_BSTObjectArenaHeapAlloc_32_ClearFront {

// BSFixedString destructor.
void BSFixedString_dtor(QueueEntry* entry) throw();

// A queue that reads entries out of fixed blocks of 32.
class BSTObjectArena_HUDPerkVaultBoyData_BSTObjectArenaHeapAlloc_32
{
public:
    void BSTObjectArena_HUDPerkVaultBoyData_BSTObjectArenaHeapAlloc_32_ClearFront(bool flag);

    QueueEntry* pHead;    // 0x00
    char pad08[0x28 - 0x8];
    QueueEntry* pCurrHeadPos;    // 0x28
    uint32_t Size;                 // 0x30
};

void BSTObjectArena_RemoveHeadPage_HUDPerkVaultBoyData(BSTObjectArena_HUDPerkVaultBoyData_BSTObjectArenaHeapAlloc_32* queue, bool flag);

// Pops the front entry, moving to the next block when this one is used up.
void BSTObjectArena_HUDPerkVaultBoyData_BSTObjectArenaHeapAlloc_32::BSTObjectArena_HUDPerkVaultBoyData_BSTObjectArenaHeapAlloc_32_ClearFront(bool abFreeMemory)
{
    BSFixedString_dtor(pCurrHeadPos);
    ++pCurrHeadPos;
    if (pCurrHeadPos >= pHead + 32)
        BSTObjectArena_RemoveHeadPage_HUDPerkVaultBoyData(this, abFreeMemory);
    --Size;
}
}   // namespace ns_BSTObjectArena_HUDPerkVaultBoyData_BSTObjectArenaHeapAlloc_32_ClearFront

// @f4 0x140a7e8f0  bscore/BSTValueEvent.h:392
namespace ns_BSTValueEventSource_HUDPerkVaultBoySwfDisplayEvent_ClearValue {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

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

void BSFixedString_dtor(void* value) throw();  // destroys the value

// src: reasoned name. The kept value (0x18 bytes): destroying it releases what it holds.
struct KeptSourceValue_18 {
    ~KeptSourceValue_18() { BSFixedString_dtor(this); }

    char unk[0x18];
};

// src: reasoned name. A value that may be absent; resetting it destroys the value when present.
template <class T>
struct OptionalKeptValue {
    void Reset()
    {
        if (hasValue) {
            reinterpret_cast<T*>(AlignedBuffer)->~T();
            hasValue = false;
        }
    }

    char AlignedBuffer[sizeof(T)];
    bool hasValue;
};

// src: reasoned name. An object keeping an optional value at +8 (flag at +0x20) under its spin lock at +0x28.
struct BSTValueEventSource_HUDPerkVaultBoySwfDisplayEvent {
    char unk000[0x8];
    OptionalKeptValue<KeptSourceValue_18> value;  // 8
    char unk021[0x7];
    BSSpinLock DataLock;  // 28
};

void BSTValueEventSource_HUDPerkVaultBoySwfDisplayEvent_BroadcastEvent(BSTValueEventSource_HUDPerkVaultBoySwfDisplayEvent* source) throw();  // tells the sinks

// src: reasoned name (one instance of a template). Under the lock, destroys the value when present, then tells the sinks.
void BSTValueEventSource_HUDPerkVaultBoySwfDisplayEvent_ClearValue(BSTValueEventSource_HUDPerkVaultBoySwfDisplayEvent* source)
{
    BSAutoSpinLock locker(&source->DataLock);
    source->value.Reset();
    BSTValueEventSource_HUDPerkVaultBoySwfDisplayEvent_BroadcastEvent(source);
}
}   // namespace ns_BSTValueEventSource_HUDPerkVaultBoySwfDisplayEvent_ClearValue

// @f4 0x140a7ea10  bscore/BSTValueEvent.h:224
namespace ns_BSTValueEventSink_ShowingDialogueSpeechChallengeAnim_HasValueAndValueIs {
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

// src: reasoned name (one instance of the BSTValueEventSink<Event> template for a one-byte event; which event this
// copy belongs to is not recorded anywhere it can be read from). Whether the sink holds a value equal to the given
// one, checked under the sink's lock.
bool BSTValueEventSink_ShowingDialogueSpeechChallengeAnim_HasValueAndValueIs(ValueEventSinkFields<uint8_t>* sink, const uint8_t* arVal)
{
    BSAutoSpinLock locker(&sink->DataLock);
    bool same = false;
    if (sink->EventDataStruct_OptionalValue.present) {
        same = sink->EventDataStruct_OptionalValue.value == *arVal;
    }
    return same;
}
}   // namespace ns_BSTValueEventSink_ShowingDialogueSpeechChallengeAnim_HasValueAndValueIs

// @f4 0x140a7ea90  bscore/BSTValueEvent.h:224
namespace ns_BSTValueEventSink_ShowingPerkVaultBoyState_HasValueAndValueIs {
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

// src: reasoned name (one instance of the BSTValueEventSink<Event> template for a one-byte event; which event this
// copy belongs to is not recorded anywhere it can be read from). Whether the sink holds a value equal to the given
// one, checked under the sink's lock.
bool BSTValueEventSink_ShowingPerkVaultBoyState_HasValueAndValueIs(ValueEventSinkFields<uint8_t>* sink, const uint8_t* arVal)
{
    BSAutoSpinLock locker(&sink->DataLock);
    bool same = false;
    if (sink->EventDataStruct_OptionalValue.present) {
        same = sink->EventDataStruct_OptionalValue.value == *arVal;
    }
    return same;
}
}   // namespace ns_BSTValueEventSink_ShowingPerkVaultBoyState_HasValueAndValueIs

// @f4 0x140a7eb10  bscore/BSTValueEvent.h:224
namespace ns_BSTValueEventSink_ShowingVATSCritAnim_HasValueAndValueIs {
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

// src: reasoned name (one instance of the BSTValueEventSink<Event> template for a one-byte event; which event this
// copy belongs to is not recorded anywhere it can be read from). Whether the sink holds a value equal to the given
// one, checked under the sink's lock.
bool BSTValueEventSink_ShowingVATSCritAnim_HasValueAndValueIs(ValueEventSinkFields<uint8_t>* sink, const uint8_t* arVal)
{
    BSAutoSpinLock locker(&sink->DataLock);
    bool same = false;
    if (sink->EventDataStruct_OptionalValue.present) {
        same = sink->EventDataStruct_OptionalValue.value == *arVal;
    }
    return same;
}
}   // namespace ns_BSTValueEventSink_ShowingVATSCritAnim_HasValueAndValueIs

// @f4 0x140a7eb90  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_HUDPerkVaultBoyData {
// BSTGlobalEvent::EventSource<HUDPerkVaultBoyData>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDPerkVaultBoyData {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDPerkVaultBoyData();
};

extern BSTGlobalEvent_EventSourceHUDPerkVaultBoyData* BSTSingletonSDMBase_pinstanceS_HUDPerkVaultBoyData;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDPerkVaultBoyData>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceHUDPerkVaultBoyDataSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDPerkVaultBoyDataSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_HUDPerkVaultBoyData) {
        BSTSingletonSDMBase_pinstanceS_HUDPerkVaultBoyData->~BSTGlobalEvent_EventSourceHUDPerkVaultBoyData();
        BSTSingletonSDMBase_pinstanceS_HUDPerkVaultBoyData = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_HUDPerkVaultBoyData

// @f4 0x140a7ebc0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventShowingDialogueSpeechChallengeAnim {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingDialogueSpeechChallengeAnim();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventShowingDialogueSpeechChallengeAnim* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventShowingDialogueSpeechChallengeAnimSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventShowingDialogueSpeechChallengeAnimSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim->~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingDialogueSpeechChallengeAnim();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim

// @f4 0x140a7ebf0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_ShowingVATSCritAnim {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingVATSCritAnim>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventShowingVATSCritAnim {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingVATSCritAnim();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventShowingVATSCritAnim* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingVATSCritAnim_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingVATSCritAnim>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventShowingVATSCritAnimSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventShowingVATSCritAnimSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingVATSCritAnim_global) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingVATSCritAnim_global->~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingVATSCritAnim();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingVATSCritAnim_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_ShowingVATSCritAnim

// @f4 0x140a7ec20  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_ShowingDialogueSpeechChallengeAnim {
// BSTGlobalEvent::EventSource<ShowingDialogueSpeechChallengeAnim>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceShowingDialogueSpeechChallengeAnim {
public:
    virtual ~BSTGlobalEvent_EventSourceShowingDialogueSpeechChallengeAnim();
};

extern BSTGlobalEvent_EventSourceShowingDialogueSpeechChallengeAnim* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingDialogueSpeechChallengeAnim_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<ShowingDialogueSpeechChallengeAnim>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceShowingDialogueSpeechChallengeAnimSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceShowingDialogueSpeechChallengeAnimSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ShowingDialogueSpeechChallengeAnim_global) {
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingDialogueSpeechChallengeAnim_global->~BSTGlobalEvent_EventSourceShowingDialogueSpeechChallengeAnim();
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingDialogueSpeechChallengeAnim_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_ShowingDialogueSpeechChallengeAnim

// @f4 0x140a7ec50  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_ShowingVATSCritAnim {
// BSTGlobalEvent::EventSource<ShowingVATSCritAnim>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceShowingVATSCritAnim {
public:
    virtual ~BSTGlobalEvent_EventSourceShowingVATSCritAnim();
};

extern BSTGlobalEvent_EventSourceShowingVATSCritAnim* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<ShowingVATSCritAnim>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceShowingVATSCritAnimSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceShowingVATSCritAnimSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim_global) {
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim_global->~BSTGlobalEvent_EventSourceShowingVATSCritAnim();
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_ShowingVATSCritAnim

// @f4 0x140a7ec80  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_HUDPerkVaultBoyData {
// BSTGlobalEvent::EventSource<HUDPerkVaultBoyData>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDPerkVaultBoyData {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDPerkVaultBoyData();
};

extern BSTGlobalEvent_EventSourceHUDPerkVaultBoyData* BSTSingletonSDMBase_pinstanceS_HUDPerkVaultBoyData;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDPerkVaultBoyData>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDPerkVaultBoyData>>>>
struct BSTGlobalEvent_EventSourceHUDPerkVaultBoyDataSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDPerkVaultBoyDataSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_HUDPerkVaultBoyData) {
        BSTSingletonSDMBase_pinstanceS_HUDPerkVaultBoyData->~BSTGlobalEvent_EventSourceHUDPerkVaultBoyData();
        BSTSingletonSDMBase_pinstanceS_HUDPerkVaultBoyData = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_HUDPerkVaultBoyData

// @f4 0x140a7ecb0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventShowingDialogueSpeechChallengeAnim {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingDialogueSpeechChallengeAnim();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventShowingDialogueSpeechChallengeAnim* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventShowingDialogueSpeechChallengeAnimSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventShowingDialogueSpeechChallengeAnimSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim->~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingDialogueSpeechChallengeAnim();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim

// @f4 0x140a7ece0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_ShowingVATSCritAnim {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingVATSCritAnim>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventShowingVATSCritAnim {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingVATSCritAnim();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventShowingVATSCritAnim* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingVATSCritAnim_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingVATSCritAnim>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingVATSCritAnim>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventShowingVATSCritAnimSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventShowingVATSCritAnimSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingVATSCritAnim_global) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingVATSCritAnim_global->~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingVATSCritAnim();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingVATSCritAnim_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_ShowingVATSCritAnim

// @f4 0x140a7ed10  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_ShowingDialogueSpeechChallengeAnim {
// BSTGlobalEvent::EventSource<ShowingDialogueSpeechChallengeAnim>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceShowingDialogueSpeechChallengeAnim {
public:
    virtual ~BSTGlobalEvent_EventSourceShowingDialogueSpeechChallengeAnim();
};

extern BSTGlobalEvent_EventSourceShowingDialogueSpeechChallengeAnim* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingDialogueSpeechChallengeAnim_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ShowingDialogueSpeechChallengeAnim>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowingDialogueSpeechChallengeAnim>>>>
struct BSTGlobalEvent_EventSourceShowingDialogueSpeechChallengeAnimSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceShowingDialogueSpeechChallengeAnimSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ShowingDialogueSpeechChallengeAnim_global) {
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingDialogueSpeechChallengeAnim_global->~BSTGlobalEvent_EventSourceShowingDialogueSpeechChallengeAnim();
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingDialogueSpeechChallengeAnim_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_ShowingDialogueSpeechChallengeAnim

// @f4 0x140a7ed40  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_ShowingVATSCritAnim {
// BSTGlobalEvent::EventSource<ShowingVATSCritAnim>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceShowingVATSCritAnim {
public:
    virtual ~BSTGlobalEvent_EventSourceShowingVATSCritAnim();
};

extern BSTGlobalEvent_EventSourceShowingVATSCritAnim* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ShowingVATSCritAnim>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowingVATSCritAnim>>>>
struct BSTGlobalEvent_EventSourceShowingVATSCritAnimSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceShowingVATSCritAnimSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim_global) {
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim_global->~BSTGlobalEvent_EventSourceShowingVATSCritAnim();
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_ShowingVATSCritAnim

// @f4 0x140a7ed70  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_HUDPerkVaultBoyData {
struct BSTEventSinkHUDPerkVaultBoyData;  // BSTEventSink<HUDPerkVaultBoyData>

// BSTArray<BSTEventSink<HUDPerkVaultBoyData>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDPerkVaultBoyDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkHUDPerkVaultBoyDataPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkHUDPerkVaultBoyData*));
}
}   // namespace ns_BSTArray_MoveItems_HUDPerkVaultBoyData

// @f4 0x140a7eda0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim {
struct BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnim;  // BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnimPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnim*));
}
}   // namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim

// @f4 0x140a7edd0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_ShowingVATSCritAnim {
struct BSTEventSinkBSTValueRequestEventShowingVATSCritAnim;  // BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingVATSCritAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventShowingVATSCritAnimPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkBSTValueRequestEventShowingVATSCritAnim*));
}
}   // namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_ShowingVATSCritAnim

// @f4 0x140a7ee00  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTEventSink_ShowingDialogueSpeechChallengeAnim {
struct BSTEventSinkShowingDialogueSpeechChallengeAnim;  // BSTEventSink<ShowingDialogueSpeechChallengeAnim>

// BSTArray<BSTEventSink<ShowingDialogueSpeechChallengeAnim>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingDialogueSpeechChallengeAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkShowingDialogueSpeechChallengeAnimPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkShowingDialogueSpeechChallengeAnim*));
}
}   // namespace ns_BSTArray_MoveItems_BSTEventSink_ShowingDialogueSpeechChallengeAnim

// @f4 0x140a7ee30  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTEventSink_ShowingVATSCritAnim {
struct BSTEventSinkShowingVATSCritAnim;  // BSTEventSink<ShowingVATSCritAnim>

// BSTArray<BSTEventSink<ShowingVATSCritAnim>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingVATSCritAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkShowingVATSCritAnimPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkShowingVATSCritAnim*));
}
}   // namespace ns_BSTArray_MoveItems_BSTEventSink_ShowingVATSCritAnim

// @f4 0x140a7ee60  bscore/bstevent.h:207
namespace ns_BSTEventSource_Notify_ShowingDialogueSpeechChallengeAnim {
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
class BSTEventSource;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, BSTEventSource* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class BSTEventSource {
public:
    BSSpinLock mLock;
    BSTArray<UnknownSink*> pSinksA;
    BSTArray<UnknownSink*> pPendingRegistersA;
    BSTArray<UnknownSink*> pPendingUnregistersA;
    int8_t cNotifying;

    void BSTEventSource_Notify_ShowingDialogueSpeechChallengeAnim(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void BSTEventSource::BSTEventSource_Notify_ShowingDialogueSpeechChallengeAnim(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_Notify_ShowingDialogueSpeechChallengeAnim

// @f4 0x140a7f160  bscore/bstevent.h:207
namespace ns_BSTEventSource_BSTValueRequestEvent_ShowingPerkVaultBoyState_Notify {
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
class BSTEventSource_BSTValueRequestEvent_ShowingPerkVaultBoyState;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, BSTEventSource_BSTValueRequestEvent_ShowingPerkVaultBoyState* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class BSTEventSource_BSTValueRequestEvent_ShowingPerkVaultBoyState {
public:
    BSSpinLock mLock;
    BSTArray<UnknownSink*> pSinksA;
    BSTArray<UnknownSink*> pPendingRegistersA;
    BSTArray<UnknownSink*> pPendingUnregistersA;
    int8_t cNotifying;

    void BSTEventSource_BSTValueRequestEvent_ShowingPerkVaultBoyState_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void BSTEventSource_BSTValueRequestEvent_ShowingPerkVaultBoyState::BSTEventSource_BSTValueRequestEvent_ShowingPerkVaultBoyState_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_ShowingPerkVaultBoyState_Notify

// @f4 0x140a7f460  bscore/bstevent.h:207
namespace ns_BSTEventSource_BSTValueRequestEvent_ShowingVATSCritAnim_Notify {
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
class BSTEventSource_BSTValueRequestEvent_ShowingVATSCritAnim;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, BSTEventSource_BSTValueRequestEvent_ShowingVATSCritAnim* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class BSTEventSource_BSTValueRequestEvent_ShowingVATSCritAnim {
public:
    BSSpinLock mLock;
    BSTArray<UnknownSink*> pSinksA;
    BSTArray<UnknownSink*> pPendingRegistersA;
    BSTArray<UnknownSink*> pPendingUnregistersA;
    int8_t cNotifying;

    void BSTEventSource_BSTValueRequestEvent_ShowingVATSCritAnim_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void BSTEventSource_BSTValueRequestEvent_ShowingVATSCritAnim::BSTEventSource_BSTValueRequestEvent_ShowingVATSCritAnim_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_ShowingVATSCritAnim_Notify

// @f4 0x140a7f760  bscore/bstevent.h:207
namespace ns_BSTEventSource_HUDPerkVaultBoySwfDisplayEvent_Notify {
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

class HUDPerkVaultBoySwfDisplayEvent;
class BSTEventSource_HUDPerkVaultBoySwfDisplayEvent;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const HUDPerkVaultBoySwfDisplayEvent* event, BSTEventSource_HUDPerkVaultBoySwfDisplayEvent* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class BSTEventSource_HUDPerkVaultBoySwfDisplayEvent {
public:
    BSSpinLock mLock;
    BSTArray<UnknownSink*> pSinksA;
    BSTArray<UnknownSink*> pPendingRegistersA;
    BSTArray<UnknownSink*> pPendingUnregistersA;
    int8_t cNotifying;

    void BSTEventSource_HUDPerkVaultBoySwfDisplayEvent_Notify(const HUDPerkVaultBoySwfDisplayEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void BSTEventSource_HUDPerkVaultBoySwfDisplayEvent::BSTEventSource_HUDPerkVaultBoySwfDisplayEvent_Notify(const HUDPerkVaultBoySwfDisplayEvent* arEvent)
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
}   // namespace ns_BSTEventSource_HUDPerkVaultBoySwfDisplayEvent_Notify

// @f4 0x140a7fa60  bscore/BSTValueEvent.h:294
namespace ns_BSTValueEventSink_ShowingDialogueSpeechChallengeAnim_OnEventReceived {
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

// src: RTTI (ShowingDialogueSpeechChallengeAnim): the event; its value is one byte.
class ShowingDialogueSpeechChallengeAnim {
public:
    uint8_t value;
};

// src: reasoned name (BSTValueEventSink<ShowingDialogueSpeechChallengeAnim>, called from its ProcessEvent at 0x140a7fc50). Stores the value
// sent and marks it changed, under the sink's lock.
void BSTValueEventSink_ShowingDialogueSpeechChallengeAnim_OnEventReceived(ValueEventSinkFields<ShowingDialogueSpeechChallengeAnim>* sink, const OptionalEventValue<ShowingDialogueSpeechChallengeAnim>* arRHS)
{
    BSAutoSpinLock locker(&sink->DataLock);
    sink->EventDataStruct_OptionalValue = *arRHS;
    sink->EventDataStruct_EventReceived = true;
}
}   // namespace ns_BSTValueEventSink_ShowingDialogueSpeechChallengeAnim_OnEventReceived

// @f4 0x140a7fb00  bscore/BSTValueEvent.h:294
namespace ns_BSTValueEventSink_ShowingPerkVaultBoyState_OnEventReceived {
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

// src: reasoned name (BSTValueEventSink<ShowingPerkVaultBoyState>, called from its ProcessEvent at 0x140a7fc60). Stores the value
// sent and marks it changed, under the sink's lock.
void BSTValueEventSink_ShowingPerkVaultBoyState_OnEventReceived(ValueEventSinkFields<ShowingPerkVaultBoyState>* sink, const OptionalEventValue<ShowingPerkVaultBoyState>* arRHS)
{
    BSAutoSpinLock locker(&sink->DataLock);
    sink->EventDataStruct_OptionalValue = *arRHS;
    sink->EventDataStruct_EventReceived = true;
}
}   // namespace ns_BSTValueEventSink_ShowingPerkVaultBoyState_OnEventReceived

// @f4 0x140a7fba0  bscore/BSTValueEvent.h:294
namespace ns_BSTValueEventSink_ShowingVATSCritAnim_OnEventReceived {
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

// src: RTTI (ShowingVATSCritAnim): the event; its value is one byte.
class ShowingVATSCritAnim {
public:
    uint8_t value;
};

// src: reasoned name (BSTValueEventSink<ShowingVATSCritAnim>, called from its ProcessEvent at 0x140a7fc70). Stores the value
// sent and marks it changed, under the sink's lock.
void BSTValueEventSink_ShowingVATSCritAnim_OnEventReceived(ValueEventSinkFields<ShowingVATSCritAnim>* sink, const OptionalEventValue<ShowingVATSCritAnim>* arRHS)
{
    BSAutoSpinLock locker(&sink->DataLock);
    sink->EventDataStruct_OptionalValue = *arRHS;
    sink->EventDataStruct_EventReceived = true;
}
}   // namespace ns_BSTValueEventSink_ShowingVATSCritAnim_OnEventReceived

// @f4 0x140a7fc50  bscore/BSTValueEvent.h:210
namespace ns_BSTValueEventSink_ShowingDialogueSpeechChallengeAnim_ProcessEvent {
void BSTValueEventSink_ShowingDialogueSpeechChallengeAnim_OnEventReceived();

int BSTValueEventSink_ShowingDialogueSpeechChallengeAnim_ProcessEvent()
{
    BSTValueEventSink_ShowingDialogueSpeechChallengeAnim_OnEventReceived();
    return Continue;
}
}   // namespace ns_BSTValueEventSink_ShowingDialogueSpeechChallengeAnim_ProcessEvent

// @f4 0x140a7fc60  bscore/BSTValueEvent.h:210
namespace ns_BSTValueEventSink_ShowingPerkVaultBoyState_ProcessEvent {
void BSTValueEventSink_ShowingPerkVaultBoyState_OnEventReceived();

int BSTValueEventSink_ShowingPerkVaultBoyState_ProcessEvent()
{
    BSTValueEventSink_ShowingPerkVaultBoyState_OnEventReceived();
    return Continue;
}
}   // namespace ns_BSTValueEventSink_ShowingPerkVaultBoyState_ProcessEvent

// @f4 0x140a7fc70  bscore/BSTValueEvent.h:210
namespace ns_BSTValueEventSink_ShowingVATSCritAnim_ProcessEvent {
void BSTValueEventSink_ShowingVATSCritAnim_OnEventReceived();

int BSTValueEventSink_ShowingVATSCritAnim_ProcessEvent()
{
    BSTValueEventSink_ShowingVATSCritAnim_OnEventReceived();
    return Continue;
}
}   // namespace ns_BSTValueEventSink_ShowingVATSCritAnim_ProcessEvent

// @f4 0x140a7fd70  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_HUDPerkVaultBoyData_ProcessEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    Continue = 0,
    Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

struct HUDPerkVaultBoyData;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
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

extern BSTGlobalEvent::EventSource<HUDPerkVaultBoyData >* BSTSingletonSDMBase_pinstanceS_HUDPerkVaultBoyData;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<HUDPerkVaultBoyData >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_HUDPerkVaultBoyData) {
        BSTSingletonSDMBase_pinstanceS_HUDPerkVaultBoyData->~EventSource();
        BSTSingletonSDMBase_pinstanceS_HUDPerkVaultBoyData = nullptr;
    }
    return Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_HUDPerkVaultBoyData_ProcessEvent

// @f4 0x140a7fdb0  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    Continue = 0,
    Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

template <class T0>
class BSTValueRequestEvent;
class ShowingDialogueSpeechChallengeAnim;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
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

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim > >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim > >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim->~EventSource();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim = nullptr;
    }
    return Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim

// @f4 0x140a7fdf0  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_ShowingVATSCritAnim {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    Continue = 0,
    Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

template <class T0>
class BSTValueRequestEvent;
class ShowingVATSCritAnim;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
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

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingVATSCritAnim > >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingVATSCritAnim;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingVATSCritAnim > >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingVATSCritAnim) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingVATSCritAnim->~EventSource();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingVATSCritAnim = nullptr;
    }
    return Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_ShowingVATSCritAnim

// @f4 0x140a7fe30  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_ShowingDialogueSpeechChallengeAnim {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    Continue = 0,
    Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

class ShowingDialogueSpeechChallengeAnim;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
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

extern BSTGlobalEvent::EventSource<ShowingDialogueSpeechChallengeAnim >* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingDialogueSpeechChallengeAnim;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<ShowingDialogueSpeechChallengeAnim >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ShowingDialogueSpeechChallengeAnim) {
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingDialogueSpeechChallengeAnim->~EventSource();
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingDialogueSpeechChallengeAnim = nullptr;
    }
    return Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_ShowingDialogueSpeechChallengeAnim

// @f4 0x140a7fe70  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_ShowingVATSCritAnim_ProcessEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    Continue = 0,
    Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

class ShowingVATSCritAnim;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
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

extern BSTGlobalEvent::EventSource<ShowingVATSCritAnim >* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<ShowingVATSCritAnim >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim) {
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim->~EventSource();
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim = nullptr;
    }
    return Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ShowingVATSCritAnim_ProcessEvent

// @f4 0x140a7ff20  bscore/BSTValueEvent.h:385
namespace ns_BSTValueEventSource_HUDPerkVaultBoySwfDisplayEvent_QHasValue {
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

// src: reasoned name. An object with a flag at +0x20 guarded by the lock at +0x28.
struct BSTValueEventSource_HUDPerkVaultBoySwfDisplayEvent {
    char unk00[0x20];
    bool OptionalValue_hasValue;            // 20
    char pad[0x7];
    BSSpinLock DataLock;      // 28
};

// src: reasoned name (one instance of a template). Reads the flag under the lock.
bool BSTValueEventSource_HUDPerkVaultBoySwfDisplayEvent_QHasValue(BSTValueEventSource_HUDPerkVaultBoySwfDisplayEvent* object)
{
    BSAutoSpinLock locker(&object->DataLock);
    return object->OptionalValue_hasValue;
}
}   // namespace ns_BSTValueEventSource_HUDPerkVaultBoySwfDisplayEvent_QHasValue

// @f4 0x140a800f0  bscore/bstevent.h:131
namespace ns_BSTEventSource_HUDPerkVaultBoyData_RegisterSink {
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
struct BSTEventSource_HUDPerkVaultBoyData
{
    BSSpinLock mLock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pPendingUnregistersA;
    uint8_t cNotifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_HUDPerkVaultBoyData_RegisterSink(BSTEventSource_HUDPerkVaultBoyData* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->mLock, 0);
    if (source->cNotifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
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
        if (list->Find(pSink) == 0xFFFFFFFF)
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
    uint32_t index = source->pPendingUnregistersA.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pPendingUnregistersA.RemoveAt(index);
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
}   // namespace ns_BSTEventSource_HUDPerkVaultBoyData_RegisterSink

// @f4 0x140a802a0  bscore/bstevent.h:131
namespace ns_BSTEventSource_RegisterSink_HUDPerkVaultBoySwfDisplayEvent {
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
struct BSTEventSource
{
    BSSpinLock mLock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pPendingUnregistersA;
    uint8_t cNotifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_RegisterSink_HUDPerkVaultBoySwfDisplayEvent(BSTEventSource* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->mLock, 0);
    if (source->cNotifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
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
        if (list->Find(pSink) == 0xFFFFFFFF)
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
    uint32_t index = source->pPendingUnregistersA.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pPendingUnregistersA.RemoveAt(index);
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
}   // namespace ns_BSTEventSource_RegisterSink_HUDPerkVaultBoySwfDisplayEvent

// @f4 0x140a80450  bscore/bstevent.h:131
namespace ns_BSTEventSource_ShowingDialogueSpeechChallengeAnim_RegisterSink {
// A list of pointers held in the engine's growable array.
struct EntryList
{
    BSTArrayHeapAllocator storage;   // 00
    BSTArrayBase base;               // 10
};

// Keeps pointers in three lists behind a spin lock: the active list, the
// alternate list used while the flag is set, and the list of pending entries.
struct BSTEventSource_ShowingDialogueSpeechChallengeAnim
{
    BSSpinLock mLock;         // 00
    EntryList current;       // 08
    EntryList alternate;     // 20
    EntryList pPendingUnregistersA;       // 38
    uint8_t cNotifying;    // 50
};

// Waits for the lock and takes it.
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount);

void BSTEventSource_ShowingDialogueSpeechChallengeAnim_RegisterSink(BSTEventSource_ShowingDialogueSpeechChallengeAnim* queue, void* pSink)
{
    if (!pSink)
        return;

    BSSpinLock_Lock(&queue->mLock, 0);
    if (queue->cNotifying > 0)
    {
        EntryList* list = &queue->alternate;
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < list->base.size && index == (uint32_t)-1; ++i)
        {
            if (static_cast<void* const*>(list->storage.data)[i] == pSink)
                index = i;
        }
        if (index == (uint32_t)-1)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&list->storage);
            index = list->base.AddUninitialized(allocator, list->storage.capacity, sizeof(void*));
            if (index != (uint32_t)-1)
            {
                void** slot = static_cast<void**>(list->storage.data) + index;
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        EntryList* list = &queue->current;
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < list->base.size && index == (uint32_t)-1; ++i)
        {
            if (static_cast<void* const*>(list->storage.data)[i] == pSink)
                index = i;
        }
        if (index == (uint32_t)-1)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&list->storage);
            index = list->base.AddUninitialized(allocator, list->storage.capacity, sizeof(void*));
            if (index != (uint32_t)-1)
            {
                void** slot = static_cast<void**>(list->storage.data) + index;
                if (slot)
                    *slot = pSink;
            }
        }
    }

    EntryList& pending = queue->pPendingUnregistersA;
    uint32_t pendingCount = pending.base.size;
    uint32_t pendingIndex = (uint32_t)-1;
    for (uint32_t i = 0; i < pendingCount && pendingIndex == (uint32_t)-1; ++i)
    {
        if (static_cast<void* const*>(pending.storage.data)[i] == pSink)
            pendingIndex = i;
    }
    if (pendingIndex != (uint32_t)-1)
    {
        uint32_t tail = pending.base.size - pendingIndex - 1;
        uint32_t count = tail < 1 ? tail : 1;
        pending.base.MoveItems(pending.storage.data, pendingIndex,
            pending.base.size - count, count, sizeof(void*));
        --pending.base.size;
    }

    uint32_t lockCount = queue->mLock.lockCount;
    if (lockCount - 1 == 0)
    {
        queue->mLock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&queue->mLock.lockCount, 0, lockCount);
    }
    else
    {
        _InterlockedDecrement((long*)&queue->mLock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_ShowingDialogueSpeechChallengeAnim_RegisterSink

// @f4 0x140a80600  bscore/bstevent.h:131
namespace ns_BSTEventSource_ShowingPerkVaultBoyState_RegisterSink {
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
struct BSTEventSource_ShowingPerkVaultBoyState
{
    BSSpinLock mLock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pPendingUnregistersA;
    uint8_t cNotifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_ShowingPerkVaultBoyState_RegisterSink(BSTEventSource_ShowingPerkVaultBoyState* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->mLock, 0);
    if (source->cNotifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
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
        if (list->Find(pSink) == 0xFFFFFFFF)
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
    uint32_t index = source->pPendingUnregistersA.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pPendingUnregistersA.RemoveAt(index);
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
}   // namespace ns_BSTEventSource_ShowingPerkVaultBoyState_RegisterSink

// @f4 0x140a807b0  bscore/bstevent.h:131
namespace ns_BSTEventSource_ShowingVATSCritAnim_RegisterSink {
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
struct BSTEventSource_ShowingVATSCritAnim
{
    BSSpinLock mLock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pPendingUnregistersA;
    uint8_t cNotifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_ShowingVATSCritAnim_RegisterSink(BSTEventSource_ShowingVATSCritAnim* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->mLock, 0);
    if (source->cNotifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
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
        if (list->Find(pSink) == 0xFFFFFFFF)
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
    uint32_t index = source->pPendingUnregistersA.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pPendingUnregistersA.RemoveAt(index);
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
}   // namespace ns_BSTEventSource_ShowingVATSCritAnim_RegisterSink

// @f4 0x140a80960  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_HUDPerkVaultBoyData {
void BSTArray_RemoveFast_HUDPerkVaultBoyData(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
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
}   // namespace ns_BSTArray_RemoveFast_HUDPerkVaultBoyData

// @f4 0x140a809c0  bscore/BSTArray.inl:1146
void BSTArray_RemoveFast_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim(void* storage, uint32_t first, uint32_t count)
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

// @f4 0x140a80a20  bscore/BSTArray.inl:1146
void BSTArray_RemoveFast_BSTValueRequestEvent_ShowingVATSCritAnim(void* storage, uint32_t first, uint32_t count)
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

// @f4 0x140a80a80  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSTEventSink_ShowingDialogueSpeechChallengeAnim {
void BSTArray_RemoveFast_BSTEventSink_ShowingDialogueSpeechChallengeAnim(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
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
}   // namespace ns_BSTArray_RemoveFast_BSTEventSink_ShowingDialogueSpeechChallengeAnim

// @f4 0x140a80ae0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSTEventSink_ShowingVATSCritAnim {
void BSTArray_RemoveFast_BSTEventSink_ShowingVATSCritAnim(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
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
}   // namespace ns_BSTArray_RemoveFast_BSTEventSink_ShowingVATSCritAnim

// @f4 0x140a80b40  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_HUDPerkVaultBoyData {
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void* q, void* blk);
struct BSTObjectArena_Page {
    char cBuffer[0x300];
    BSTObjectArena_Page* pNext;
};
struct BSTObjectArena_HUDPerkVaultBoyData_BSTObjectArenaHeapAlloc_32 {
    BSTObjectArena_Page* pHead;
    BSTObjectArena_Page** ppTail;
    BSTObjectArena_Page* pCurr;
    BSTObjectArena_Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
};
void BSTObjectArena_RemoveHeadPage_HUDPerkVaultBoyData(BSTObjectArena_HUDPerkVaultBoyData_BSTObjectArenaHeapAlloc_32* q, bool abFreeMemory) {
    BSTObjectArena_Page* h = q->pHead;
    BSTObjectArena_Page* pnext = h->pNext;
    if (h == q->pCurr) {
        q->ppTail = &q->pHead;
        q->pCurrAddPos = 0;
        q->pCurrHeadPos = 0;
        q->pCurr = 0;
    } else {
        q->pCurrHeadPos = (char*)pnext;
    }
    if (abFreeMemory) {
        BSTObjectArenaHeapAlloc_Deallocate(q, h);
        q->pHead = pnext;
    } else {
        h->pNext = q->pAvail;
        q->pAvail = q->pHead;
        q->pHead = pnext;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_HUDPerkVaultBoyData

// @f4 0x140a80bc0  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_HUDPerkVaultBoyData_BSTObjectArenaHeapAlloc_32_Reserve {
extern "C" void* BSTObjectArenaHeapAlloc_Allocate(void*, uint32_t sz);
struct BSTObjectArena_Page {
    char cBuffer[0x300];
    BSTObjectArena_Page* pNext;
};
struct BSTObjectArena_HUDPerkVaultBoyData_BSTObjectArenaHeapAlloc_32 {
    BSTObjectArena_Page* pHead;
    BSTObjectArena_Page** ppTail;
    BSTObjectArena_Page* pCurr;
    BSTObjectArena_Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    uint32_t Size;
};
void* BSTObjectArena_HUDPerkVaultBoyData_BSTObjectArenaHeapAlloc_32_Reserve(BSTObjectArena_HUDPerkVaultBoyData_BSTObjectArenaHeapAlloc_32* q) {
    BSTObjectArena_Page* t = q->pCurr;
    if (!t || q->pCurrAddPos == (char*)t + 0x300) {
        BSTObjectArena_Page* blk = q->pAvail;
        if (blk) {
            q->pAvail = blk->pNext;
        } else {
            blk = (BSTObjectArena_Page*)BSTObjectArenaHeapAlloc_Allocate(q, 0x308);
        }
        if (blk) {
            blk->pNext = 0;
            *q->ppTail = blk;
            q->ppTail = &blk->pNext;
        }
        q->pCurr = blk;
        q->pCurrAddPos = (char*)blk;
        if (!q->pCurrHeadPos) {
            q->pCurrHeadPos = (char*)blk;
        }
    }
    void* presult = q->pCurrAddPos;
    q->Size++;
    q->pCurrAddPos += 0x18;
    return presult;
}
}   // namespace ns_BSTObjectArena_HUDPerkVaultBoyData_BSTObjectArenaHeapAlloc_32_Reserve

// @f4 0x140a80c50  bscore/BSTValueEvent.h:367
namespace ns_BSTValueEventSource_HUDPerkVaultBoySwfDisplayEvent_SetValue {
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

// src: reasoned name. A value-event sink or source with a 0x18-byte optional value at +8, a flag at +0x20 and its
// lock at +0x28, seen as its fields.
struct BSTValueEventSource_HUDPerkVaultBoySwfDisplayEvent {
    void* vtable;      // 00
    char OptionalValue_AlignedBuffer[0x18];  // 08  the optional value (its flag is part of it)
    bool OptionalValue_hasValue;      // 20
    char pad21[7];     // 21
    BSSpinLock DataLock;   // 28
};

void BSTOptional_HUDPerkVaultBoyData_SetValue(void* value, const void* event) throw();      // assigns the optional value from the event
void BSTValueEventSource_HUDPerkVaultBoySwfDisplayEvent_BroadcastEvent(BSTValueEventSource_HUDPerkVaultBoySwfDisplayEvent* source) throw();          // sends the new value to the sinks

// src: reasoned name (one instance of the BSTValueEventSource<Event> template; which event is not recorded where
// it can be read). Under the lock, stores the value and sends it to the sinks.
void BSTValueEventSource_HUDPerkVaultBoySwfDisplayEvent_SetValue(BSTValueEventSource_HUDPerkVaultBoySwfDisplayEvent* source, const void* arValue)
{
    BSAutoSpinLock locker(&source->DataLock);
    BSTOptional_HUDPerkVaultBoyData_SetValue(source->OptionalValue_AlignedBuffer, arValue);
    BSTValueEventSource_HUDPerkVaultBoySwfDisplayEvent_BroadcastEvent(source);
}
}   // namespace ns_BSTValueEventSource_HUDPerkVaultBoySwfDisplayEvent_SetValue

// @f4 0x140a80cd0  bscore/bstevent.h:166
namespace ns_BSTEventSource_HUDPerkVaultBoyData_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_HUDPerkVaultBoyData(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
class BSTEventSource {
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink*> pSinksA;
    BSTArray<BSTEventSink*> pPendingRegistersA;
    BSTArray<BSTEventSink*> pPendingUnregistersA;
    uint8_t cNotifying;

    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(mLock);

    if (cNotifying > 0) {
        if (pPendingUnregistersA.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pPendingUnregistersA.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = pSinksA.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_HUDPerkVaultBoyData(&pSinksA, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pPendingRegistersA.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pPendingRegistersA.RemoveFast(regIdx);
    }

    UnlockSpinLock(mLock);
}
}   // namespace ns_BSTEventSource_HUDPerkVaultBoyData_UnregisterSink

// @f4 0x140a80e70  bscore/bstevent.h:166
namespace ns_BSTEventSource_UnregisterSink_HUDPerkVaultBoySwfDisplayEvent {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
class BSTEventSource {
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink*> pSinksA;
    BSTArray<BSTEventSink*> pPendingRegistersA;
    BSTArray<BSTEventSink*> pPendingUnregistersA;
    uint8_t cNotifying;

    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(mLock);

    if (cNotifying > 0) {
        if (pPendingUnregistersA.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pPendingUnregistersA.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = pSinksA.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent(&pSinksA, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pPendingRegistersA.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pPendingRegistersA.RemoveFast(regIdx);
    }

    UnlockSpinLock(mLock);
}
}   // namespace ns_BSTEventSource_UnregisterSink_HUDPerkVaultBoySwfDisplayEvent

// @f4 0x140a81010  bscore/bstevent.h:166
namespace ns_BSTEventSource_ShowingDialogueSpeechChallengeAnim_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSTEventSink_ShowingDialogueSpeechChallengeAnim(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
class BSTEventSource {
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink*> pSinksA;
    BSTArray<BSTEventSink*> pPendingRegistersA;
    BSTArray<BSTEventSink*> pPendingUnregistersA;
    uint8_t cNotifying;

    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(mLock);

    if (cNotifying > 0) {
        if (pPendingUnregistersA.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pPendingUnregistersA.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = pSinksA.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_BSTEventSink_ShowingDialogueSpeechChallengeAnim(&pSinksA, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pPendingRegistersA.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pPendingRegistersA.RemoveFast(regIdx);
    }

    UnlockSpinLock(mLock);
}
}   // namespace ns_BSTEventSource_ShowingDialogueSpeechChallengeAnim_UnregisterSink

// @f4 0x140a811b0  bscore/bstevent.h:166
namespace ns_BSTEventSource_ShowingPerkVaultBoyState_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSTEventSink_ShowingPerkVaultBoyState(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
class BSTEventSource {
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink*> pSinksA;
    BSTArray<BSTEventSink*> pPendingRegistersA;
    BSTArray<BSTEventSink*> pPendingUnregistersA;
    uint8_t cNotifying;

    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(mLock);

    if (cNotifying > 0) {
        if (pPendingUnregistersA.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pPendingUnregistersA.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = pSinksA.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_BSTEventSink_ShowingPerkVaultBoyState(&pSinksA, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pPendingRegistersA.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pPendingRegistersA.RemoveFast(regIdx);
    }

    UnlockSpinLock(mLock);
}
}   // namespace ns_BSTEventSource_ShowingPerkVaultBoyState_UnregisterSink

// @f4 0x140a81350  bscore/bstevent.h:166
namespace ns_BSTEventSource_ShowingVATSCritAnim_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSTEventSink_ShowingVATSCritAnim(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
class BSTEventSource {
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink*> pSinksA;
    BSTArray<BSTEventSink*> pPendingRegistersA;
    BSTArray<BSTEventSink*> pPendingUnregistersA;
    uint8_t cNotifying;

    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(mLock);

    if (cNotifying > 0) {
        if (pPendingUnregistersA.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pPendingUnregistersA.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = pSinksA.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_BSTEventSink_ShowingVATSCritAnim(&pSinksA, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pPendingRegistersA.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pPendingRegistersA.RemoveFast(regIdx);
    }

    UnlockSpinLock(mLock);
}
}   // namespace ns_BSTEventSource_ShowingVATSCritAnim_UnregisterSink

// @f4 0x142a804c0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDPerkVaultBoyModel {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDPerkVaultBoyModel();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDPerkVaultBoyModel() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDPerkVaultBoyModel);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDPerkVaultBoyModel

// @f4 0x142a804f0  bsmain/bspointerhandlemanager.h:614
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_HUDPerkVaultBoyModel {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_HUDPerkVaultBoyModel()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_HUDPerkVaultBoyModel

// @f4 0x142a80500  bsresource/BSResourceEntryDB.h:534
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}

// @f4 0x142a80550  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDPerkVaultBoyModel {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDPerkVaultBoyModel;

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDPerkVaultBoyModel()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDPerkVaultBoyModel);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDPerkVaultBoyModel

// @f4 0x142a80560  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDPerkVaultBoyModel {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDPerkVaultBoyModel;

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDPerkVaultBoyModel()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDPerkVaultBoyModel);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDPerkVaultBoyModel

// @f4 0x142a80570  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_HUDPerkVaultBoyModel[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_HUDPerkVaultBoyModel()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_HUDPerkVaultBoyModel, 0);
}

// @f4 0x142bca800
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

// @f4 0x142bca860
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDPerkVaultBoyModel()
{
}

// @f4 0x142bca870
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDPerkVaultBoyModel {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDPerkVaultBoyModel()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDPerkVaultBoyModel
